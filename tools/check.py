#!/usr/bin/env python3
"""Compile annotated sources and check each annotated function against the original exe.

Annotate a function in a .cpp/.c file under src/ with a comment on the line(s) above it:
    // FUNCTION: AOA_2_8_0 0x401100
or, to pin the obj symbol explicitly:
    // FUNCTION: AOA_2_8_0 0x401100
    // ?GetMessageMap@CFoo@@MBEPBUAFX_MSGMAP@@XZ
(the marks of reccmp; all forms are in tools/marks.py)
Without a symbol the checker picks the obj function whose bytes fit that address best.

usage: tools/check.py [-v] [src files...]   (default: every file under src/)
"""
import functools, hashlib, sys, os, re, shutil, subprocess, glob, json, tempfile
from concurrent.futures import ThreadPoolExecutor
from version import ROOT
sys.path.insert(0, os.path.join(ROOT, 'tools'))
from coff import Obj
import objdiff, marks, version

EXE = os.path.join(ROOT, 'orig', 'AoAClient.exe')
BUILD = os.path.join(ROOT, 'build', 'obj')
FLAGS = '/nologo /c /MD /W3 /GX /O2 /Ob2 /DWIN32 /DNDEBUG /D_WINDOWS /D_AFXDLL /D_MBCS'.split()

def file_flags(src):
    """extra per-file flags: a line '// FLAGS: /Ox ...' anywhere in the first 20 lines replaces the defaults"""
    with open(src, encoding='latin1') as f:
        for i, l in enumerate(f):
            if i > 20: break
            m = re.match(r'\s*//\s*FLAGS:\s*(.*)', l)
            if m: return ['/nologo', '/c'] + m.group(1).split() + version.defines(src)
    more = version.defines(src)
    return [f for f in FLAGS if not (f == '/Ob2' and '/Ob1' in more)] + more

SRCDIRS = 'AoAAICode AoAClientCode AoADBaseCode AoAIncludeCode DirectXCode GfxCode UtilCode WinUtilCode'.split()

def run_cl(src, cpp, obj):
    """compile the text in cpp with the flags of src. As in the original, cl runs in a folder two levels down (build/obj)
    and finds the headers through ..\\..\\Src\\FOLDER: these paths are what __FILE__ gives in the asserts of headers"""
    # orig/ holds ActiveSkin.ocx for #import, orig/xaudio the Xaudio SDK's files (docs/XAUDIO.md); tools/stlnames the STL headers by their long names
    inc = ['/I..\\..\\Src\\' + d for d in SRCDIRS] + ['/I..\\..\\orig\\xaudio', '/I..\\..\\orig', '/I..\\..\\tools\\stlnames']
    os.makedirs(BUILD, exist_ok=True)
    path = os.path.relpath(cpp, BUILD)
    if path.startswith('../../src/'): path = '../../Src/' + path[10:]
    # The original was built with /YX, all files sharing one precompiled header. How far it reached in a file hangs on the
    # files compiled before; it shows only in the places of the copies of its headers' inline functions (docs/pch.md).
    # A file with such late copies has a #pragma hdrstop behind the last include that was in it; in the graphics library of 2.9.2 all are.
    pch = os.path.splitext(obj)[0] + '.pch'
    if os.path.exists(pch): os.remove(pch)
    with open(cpp, encoding='latin1') as f: yx = ['/YX', '/Fp' + pch] if version.precompiled(src, f.read()) else []
    r = subprocess.run([version.compiler(src)] + file_flags(src) + yx + inc + ['/Fo' + obj, path.replace('/', '\\')], cwd=BUILD, capture_output=True, text=True, errors='replace')
    if os.path.exists(pch): os.remove(pch)
    return r

COMMENT = re.compile(r'//[^\n]*|/\*.*?\*/|("(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\')', re.S)

@functools.lru_cache(None)
def headers():
    """{lowercase name: paths} of all headers in src/"""
    found = {}
    for p in sorted(glob.glob(os.path.join(ROOT, 'src', '**', '*.[hi]*'), recursive=True)): found.setdefault(os.path.basename(p).lower(), []).append(p)
    return found

@functools.lru_cache(None)
def code(path):
    """a file's text without its comments, but with all its lines, since __LINE__ counts them; and the files it may include"""
    with open(path, encoding='latin1', newline='') as f: text = f.read()
    text = COMMENT.sub(lambda m: m[1] or ' ' + '\n' * m[0].count('\n'), text.replace('\r', ''))
    names = re.findall(r'^[ \t]*#[ \t]*include[ \t]*["<]([^">]+)', text, re.M)
    return text, [p for n in names for p in headers().get(re.split(r'[/\\]', n)[-1].lower(), ())]

@functools.lru_cache(None)
def compiler_key(cl):
    """what else decides an object: the compiler's own files, and how run_cl calls it"""
    folder, key = os.path.dirname(os.path.dirname(os.path.realpath(shutil.which(cl)))), hashlib.sha256()
    for p in sorted(glob.glob(os.path.join(folder, '**', '[Cc][12]*.[Dd][Ll][Ll]'), recursive=True)) + [__file__]:
        key.update(p.encode())
        with open(p, 'rb') as f: key.update(f.read())
    return key.digest()

def compile_kept(src, obj):
    """run_cl for a file of src/, or the object that it gave before for the same code, headers and flags: they are kept in build/kept.
    NO_KEPT=1 compiles everything"""
    key = hashlib.sha256(compiler_key(version.compiler(src))); key.update(repr((file_flags(src), os.path.relpath(src, ROOT))).encode())
    files, todo = {}, [src]
    while todo:
        p = todo.pop()
        if p not in files: files[p], more = code(p); todo += more
    for p in sorted(files): key.update((os.path.relpath(p, ROOT) + '\0' + files[p] + '\0').encode('latin1'))
    # a type library's import writes headers beside the object
    kept = None if os.environ.get('NO_KEPT') or any('#import' in t for t in files.values()) else os.path.join(ROOT, 'build', 'kept', key.hexdigest() + '.obj')
    if kept and os.path.exists(kept):
        shutil.copyfile(kept, obj); os.utime(kept)
        return subprocess.CompletedProcess([], 0, '', '')
    r = run_cl(src, src, obj)
    if kept and r.returncode == 0:
        os.makedirs(os.path.dirname(kept), exist_ok=True)
        with tempfile.NamedTemporaryFile(dir=os.path.dirname(kept), delete=False) as f, open(obj, 'rb') as o: shutil.copyfileobj(o, f)
        os.replace(f.name, kept)
    return r

def compile_src(src):
    rel = os.path.relpath(src, os.path.join(ROOT, 'src'))
    obj = os.path.join(BUILD, os.path.splitext(rel)[0] + '.obj')
    os.makedirs(os.path.dirname(obj), exist_ok=True)
    if os.path.exists(obj) and os.path.getmtime(obj) > max(os.path.getmtime(p) for p in [src] + glob.glob(os.path.join(ROOT, 'src', '**', '*.h*'), recursive=True)):
        return obj, ''
    r = compile_kept(src, obj)
    if r.returncode != 0:
        if os.path.exists(obj): os.remove(obj)
        return None, r.stdout + r.stderr
    return obj, ''

def for_all(one, names):
    """one(name) for many files of src/ that it compiles, several at a time; the results in the order of names"""
    # Without a running wineserver each cl starts one of its own, which takes over two seconds. This one ends by itself.
    env = os.path.join(os.path.dirname(os.path.dirname(os.path.realpath(shutil.which('cl')))), 'env.sh')
    subprocess.run(['bash', '-c', '. "$0"; wineserver -p60; wine cmd /c exit', env], stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
    # files that #import a type library all write the same ActiveSkin.tlh, so they run one after another
    def imports(n):
        with open(os.path.join(ROOT, 'src', n), encoding='latin1') as f: return re.search(r'#include ".*ActiveSkin\.h"|^#import', f.read(), re.M)
    alone = [n for n in names if imports(n)]
    rest = [n for n in names if n not in alone]
    with ThreadPoolExecutor(os.cpu_count()) as pool:
        first = pool.submit(lambda: [one(n) for n in alone])
        results = dict(zip(rest, pool.map(one, rest)))
        results.update(zip(alone, first.result()))
    return [results[n] for n in names]

def text_funcs(obj):
    for sec in obj.sections:
        if not sec.name.startswith('.text') or sec.name.startswith('.text$x'): continue
        for s in sec.syms:
            if objdiff.is_func(s):
                yield s.name

_sizes = None
def orig_size(addr):
    """function size in the original, from functions.txt (Ghidra export)"""
    global _sizes
    if _sizes is None:
        _sizes = {}
        for l in open(os.path.join(ROOT, 'docs', 'functions.txt')):
            p = l.split()
            _sizes[int(p[0], 16)] = int(p[1], 16)
    return _sizes.get(addr)

def best_fits(obj, anns):
    """for each (address, symbol or None) of a source file the function of its object that fits best: [(address, symbol, size, differing bytes)]"""
    cands = list(dict.fromkeys(text_funcs(obj)))
    results = []
    for addr, sym in anns:
        best = None
        for name in ([sym] if sym else cands):
            try:
                n, d, *_ = objdiff.compare(EXE, obj, name, addr)
            except KeyError:
                continue
            osz = orig_size(addr)
            # a size mismatch counts as differing bytes (our size includes no padding).
            # Ours may be longer: Ghidra's size leaves out inline switch tables, and
            # compare() already checked our extra bytes against the exe.
            # Adjustor thunks aren't padded: the exact size is right as well.
            if osz is not None and n != osz: osz = (osz + 15) & ~15
            if osz is not None and n < osz:
                d += osz - n
            score = (d / max(n, osz or 1), d)
            if best is None or score < best[0]:
                best = (score, name, n, d)
        results.append((addr, sym or '?', 0, -1) if best is None else (addr, *best[1:]))
    return results

def check_file(src, verbose):
    anns = [m[:2] for m in marks.read(src)]
    if not anns: return []
    objf, err = compile_src(src)
    if not objf:
        print('COMPILE ERROR', src); print(err); return [(a, 'error', 0, -2) for a, _ in anns]
    results = best_fits(Obj(open(objf, 'rb').read(), objf), anns)
    for addr, name, n, d in results:
        if verbose and d > 0:
            subprocess.run([sys.executable, os.path.join(ROOT, 'tools', 'objdiff.py'), EXE, objf, name, '%x' % addr])
    return results

def main():
    args = [a for a in sys.argv[1:] if not a.startswith('-')]
    verbose = '-v' in sys.argv
    # a path given from elsewhere, such as src/... for build/v2.8.2/tools/check.py, means the file under this folder's src/
    args = [os.path.join(ROOT, 'src', os.path.relpath(os.path.realpath(a), os.path.realpath(os.path.join(ROOT, 'src')))) for a in args]
    files = args or sorted(glob.glob(os.path.join(ROOT, 'src', '**', '*.c*'), recursive=True))
    total = ok = errs = 0; report = []; bad_files = []
    for f in files:
        for addr, name, n, d in check_file(f, verbose):
            total += 1; ok += d == 0
            if d == -2:
                errs += 1
                rel = os.path.relpath(f, ROOT)
                if rel not in bad_files: bad_files.append(rel)
            status = 'OK  ' if d == 0 else ('FAIL' if d > 0 else ('ERR ' if d == -2 else 'NONE'))
            print('%s %08x %5d %4s %s  [%s]' % (status, addr, n, '' if d <= 0 else d, name, os.path.relpath(f, ROOT)))
            report.append({'addr': '%08x' % addr, 'symbol': name, 'size': n, 'diff_bytes': d, 'file': os.path.relpath(f, ROOT)})
    print('\n%d/%d annotated functions match, %d compile errors' % (ok, total, errs))
    for rel in bad_files:
        print('COMPILE ERROR in', rel)
    os.makedirs(os.path.join(ROOT, 'build'), exist_ok=True)
    json.dump(report, open(os.path.join(ROOT, 'build', 'report.json'), 'w'), indent=1)
    # exit 2 if any file failed to compile, 1 if something doesn't match, 0 if all match
    if bad_files: return 2
    return 0 if ok == total else 1

if __name__ == '__main__': sys.exit(main())
