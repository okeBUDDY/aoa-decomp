#!/usr/bin/env python3
"""Build the exe with debug information and set up https://github.com/isledecomp/reccmp for it.

usage: tools/reccmp_build.py [reccmp arguments]     e.g.  --verbose 0x4bd190   --html report.html
File names in the arguments are relative to build/reccmp. Without arguments it writes report.json and different.txt
there: every function and vtable that reccmp calls different, the source file and the first difference.
All files are compiled again with /Z7 into build/reccmp/obj (only those that are older than their sources) and linked
with a PDB. /Z7 changes no function's code, only the order of a few functions, so build/link/AoAClient.exe stays the
one for exediff.py. Then reccmp-reccmp runs with the arguments. The other reccmp-* programs work in build/reccmp:
    cd build/reccmp; reccmp-vtable --target AOA_2_8_0; reccmp-datacmp --target AOA_2_8_0; reccmp-stackcmp --target AOA_2_8_0 0x533af0

build/reccmp/marks.csv tells reccmp what the marks in src/ can't:
- for 2.8.2 and 2.9.2 (run it as build/v2.8.2/tools/reccmp_build.py, target AOA_2_8_2) the address of every function that
  2.8.0 has too: the mark in src/ has that of 2.8.0, docs/versions/ the other one;
- where the linker folded equal functions, the name that the PDB kept for the address;
- the addresses of library functions, vtables and global data. They come from the matched functions: an operand at the same place in both
  exes names the same object. If an address gets two objects, the more
  frequent one is taken; all of these are listed in build/reccmp/two_objects.txt.
It needs build/check_full.log (tools/checkall.sh). RECCMP=... is the folder with the reccmp programs."""
import bisect, glob, json, os, re, struct, subprocess, sys, time
from collections import Counter, defaultdict
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import capstone
import check, link, marks, objdiff, version
from coff import Obj

ROOT = check.ROOT
OUT = os.path.join(ROOT, 'build', 'reccmp')
TOP = version.TOP       # reccmp-project.yml has all builds
VENV = os.environ.get('RECCMP_VENV') or os.path.join(os.path.dirname(TOP), 'ext', 'reccmp-venv')       # as in tools/setup.sh
BIN = os.environ.get('RECCMP') or os.path.join(VENV, 'bin')

def compile_all():
    names = [l for l in version.link_order()[0] if l[0] != '[']
    newest = max(os.path.getmtime(p) for p in glob.glob(os.path.join(ROOT, 'src', '**', '*.h*'), recursive=True))
    plain = check.file_flags
    check.file_flags = lambda src: plain(src) + ['/Z7']
    def one(n):
        src, obj = os.path.join(ROOT, 'src', n), os.path.join(OUT, 'obj', os.path.splitext(n)[0] + '.obj')
        if os.path.exists(obj) and os.path.getmtime(obj) > max(newest, os.path.getmtime(src)): return None
        os.makedirs(os.path.dirname(obj), exist_ok=True)
        r = check.run_cl(src, src, obj)
        if r.returncode:
            if os.path.exists(obj): os.remove(obj)
            return n + '\n' + r.stdout
    bad = [r for r in check.for_all(one, names) if r]
    if bad: sys.exit('COMPILE ERROR ' + '\n'.join(bad))

def link_exe():
    """as in link.py, with a PDB"""
    link.main()     # makes the resources and xaudio.lib, and says what is missing
    objs, own = [], {}; now = objs
    for l in version.link_order()[0]:
        if l[0] == '[': now = own[l[1:-1]] = []
        else: now.append('build/reccmp/obj/%s.obj' % os.path.splitext(l)[0])
    log = link.libraries(own, 'reccmp')
    pdb = os.path.join(OUT, 'AoAClient.pdb')
    if os.path.exists(pdb): os.remove(pdb)     # the linker would keep the types of the last build in it
    opts = ['/debug', '/debugtype:cv', '/pdb:build\\reccmp\\AoAClient.pdb', '/map:build\\reccmp\\AoAClient.map', '/out:build\\reccmp\\AoAClient.exe']
    if version.since('2.9.2'): opts.append('/force:unresolved')      # not all of it is written; link.main() names what is missing
    libs = ['build/reccmp/' + os.path.basename(l) if os.path.basename(l) in own else l for l in link.LIBS]
    log += link.tool('link', link.OPTIONS + opts + objs + libs + ['build/link/AoAClient.res'])
    if re.search(' error ' if not version.since('2.9.2') else r' error (?!LNK2001)', log): sys.exit(log)

def write_yml():
    with open(os.path.join(TOP, 'reccmp-user.yml'), 'w') as f:
        f.write('targets:\n')
        for n in version.BUILDS:
            exe = os.path.join(TOP, 'build', 'v' + n, 'orig', 'AoAClient.exe')
            if os.path.exists(exe): f.write('  %s:\n    path: %s\n' % (version.target(n), exe))
    with open(os.path.join(OUT, 'reccmp-build.yml'), 'w') as f:
        f.write('project: %s\ntargets:\n  %s:\n    path: AoAClient.exe\n    pdb: AoAClient.pdb\n' % (TOP, version.TARGET))

PDB_NAMES = """
import sys
from reccmp.cvdump import HybridCvdump, CvdumpAnalysis
from reccmp.formats import detect_image
exe = detect_image(filepath=__import__('pathlib').Path(sys.argv[1]))
d = HybridCvdump(sys.argv[2]).lines().globals().publics().symbols().section_contributions().modules().types().run()
for n in CvdumpAnalysis(d, exe).nodes:
    if n.name() is not None or n.node_type is not None: print('%x\\t%s\\t%s\\t%s' % (n.addr, n.node_type.name if n.node_type else '', n.decorated_name or '', n.name() or ''))
"""

def map_symbols():
    """symbol -> addresses in our exe; static functions stand in the map as well"""
    out = defaultdict(set)
    with open(os.path.join(OUT, 'AoAClient.map'), errors='replace') as f:
        for l in f:
            m = re.match(r' [0-9a-f]{4}:[0-9a-f]{8}\s+(\S+)\s+([0-9a-f]{8})\s', l)
            if m: out[m[1]].add(int(m[2], 16))
    return out

def follow(pairs, back, pdb, there, ours, data, calls, game):
    """Adds what only another object names: the entries of the message and event maps, the functions that set up variables, and what library functions use."""
    (img, base), (our, ourbase) = there, ours
    places = sorted(pdb) + [ourbase + len(our)]; todo = list(pairs); end = next(x for x in pdb if pdb[x][1] == '___xc_z'); code = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32); code.detail = True
    def values(data, start, a, size):
        for i in code.disasm(bytes(data[a - start:a - start + size]), a):
            yield i.mnemonic, i.mnemonic == 'call' or i.mnemonic[0] == 'j', [o.imm if o.type == capstone.x86.X86_OP_IMM else o.mem.disp if o.type == capstone.x86.X86_OP_MEM else 0 for o in i.operands]
    while todo:
        a = todo.pop(); b = pairs[a].most_common(1)[0][0]; n = pdb.get(b)
        if not n: continue
        size = (end if n[1] == '___xc_a' else places[bisect.bisect(places, b)]) - b; found = []
        if re.match(r'\?_?(message|eventsink)(Map|Entries)@|___xc_a$', n[1]):
            for at in range(0, size, 4):
                x, y = (struct.unpack_from('<I', i, p + at - q)[0] for i, p, q in ((img, a, base), (our, b, ourbase)))
                if y in pdb and (y >= data or n[1] == '___xc_a'): found.append((x, y))
        elif b < data and b not in game:
            for (m, jump, xs), (m2, _, ys) in zip(values(img, base, a, size), values(our, ourbase, b, size)):
                if m != m2 or len(xs) != len(ys): break
                named = [(x, y) for x, y in zip(xs, ys) if y in pdb and (n[2][:2] == '$E' or pdb[y][1][:4] != '??_7')]; found += named
                if jump: calls.update(x for x, y in named if y < data)
        for x, y in found:
            if not base <= x < base + len(img): continue
            if x not in pairs: todo.append(x)
            pairs[x][y] += 1; back[y][x] += 1

def write_csv(skip=True):
    """what the marks in the source don't say -> marks.csv; without skip nothing is written and the rows of vtables and variables are given back, with the files that use them"""
    r = subprocess.run([os.path.join(BIN, 'python'), '-c', PDB_NAMES, os.path.join(OUT, 'AoAClient.exe'), os.path.join(OUT, 'AoAClient.pdb')], capture_output=True, text=True)
    if r.returncode: sys.exit(r.stderr)
    pdb = {int(p[0], 16): p[1:] for p in (l.split('\t') for l in r.stdout.splitlines())}
    where = map_symbols()
    img, base = objdiff.exe_image(check.EXE)
    our, ourbase = objdiff.exe_image(os.path.join(OUT, 'AoAClient.exe'))
    own = {int(m[2], 16) for f in glob.glob(os.path.join(ROOT, 'src', '**', '*.*'), recursive=True) for m in marks.pattern(version.TARGET).finditer(open(f, encoding='latin1').read())}
    calls, rows, used, objs = set(), {}, defaultdict(set), {}
    users = defaultdict(set)    # address there -> files with functions that name it
    pairs, back = defaultdict(Counter), defaultdict(Counter)    # address there <-> address in ours, with the number of places
    for l in open(os.path.join(ROOT, 'build', 'check_full.log'), errors='replace'):
        m = re.match(r'(OK  |FAIL) ([0-9a-f]{8})\s+\d+\s+(?:\d+ )?\s*(\S+)  \[src/(.*)\.\w+\]', l)
        if not m or len(where.get(m[3], ())) != 1: continue
        orig, (here,) = int(m[2], 16), where[m[3]]
        used[here].add((orig, m[3]))
        if m[1] == 'FAIL': continue
        if m[4] not in objs:
            path = os.path.join(OUT, 'obj', m[4] + '.obj')
            if not os.path.exists(path): continue    # a file of another build, not linked in this one
            o = Obj(open(path, 'rb').read(), path)
            objs[m[4]] = o, {s.name: (sec, s.value) for sec in o.sections if sec.name.startswith('.text') for s in sec.syms if objdiff.is_func(s)}
        o, place = objs[m[4]]
        if m[3] not in place: continue
        sec, off = place[m[3]]; size = objdiff.func_size(sec, off)
        for rva, si, typ in sec.relocs:
            if not off <= rva < off + size or o.symbols[si].name.startswith('$'): continue
            add = struct.unpack_from('<i', sec.data, rva)[0]
            a, b = (struct.unpack_from('<I', i, x + rva - off - y)[0] - add & 0xffffffff for i, x, y in ((img, orig, base), (our, here, ourbase)))
            if typ == 0x14: a, b = a + orig + rva - off + 4 & 0xffffffff, b + here + rva - off + 4 & 0xffffffff; calls.add(a)
            pairs[a][b] += 1; back[b][a] += 1; users[a].add(os.path.basename(m[4]).lower())
    def header(i, at): return struct.unpack_from('<I', i, struct.unpack_from('<I', i, 60)[0] + at)[0]
    rdata = ourbase + header(our, 48)               # BaseOfData: code lies in front of it
    a, b = base + header(img, 40), ourbase + header(our, 40)    # the entry point, which nothing calls
    calls.add(a); pairs[a][b] += 1; back[b][a] += 1
    follow(pairs, back, pdb, (img, base), (our, ourbase), rdata, calls, used)
    left, marked = [], {o for l in used.values() for o, _ in l}
    for a, bs in pairs.items():
        b = bs.most_common(1)[0][0]; n = pdb.get(b)
        if not n or n[0] == 'FLOAT' or a in marked or not n[1] and re.match(r'\$E\d', n[2]) or n[0] == 'STRING' and our[b - ourbase] >= 32: continue
        if len(bs) > 1 or len(back[b]) > 1:
            left.append('  %x %s: %s' % (a, n[1] or n[2], ', '.join('%x' % x for x in list(bs) + list(back[b]))))
            if back[b].most_common(1)[0][0] != a: continue
        rows[a] = 'library' if a in calls or n[0] == 'FUNCTION' or b < rdata else 'vtable' if n[1].startswith('??_7') else n[0].lower() if n[0] in ('STRING', 'WIDECHAR') else 'global', n[1], '' if n[1] else n[2]
    for here, origs in used.items():
        n = pdb.get(here)
        if n and n[1] and len({o for o, _ in origs}) == 1:
            for orig, sym in origs:
                if sym != n[1]: rows[orig] = 'function', n[1], ''
    if version.NAME != '2.8.0':       # reccmp reads only the marks with this build's name
        for here, origs in used.items():
            n = pdb.get(here)
            if not n or not n[1] and re.match(r'\$E\d', n[2]) or len({o for o, _ in origs}) > 1: continue
            for orig, _ in origs:
                if orig not in own: rows[orig] = 'function', n[1], '' if n[1] else n[2]
    if not skip:
        return {a: rows[a] + (users[a],) for a in rows if rows[a][0] in ('vtable', 'global')}
    said = {a for f in glob.glob(os.path.join(ROOT, 'src', '**', '*.*'), recursive=True) for a, _ in marks.read_data(f)}
    rows = {a: r for a, r in rows.items() if a not in said}
    with open(os.path.join(OUT, 'marks.csv'), 'w') as f:
        f.write('address|type|symbol|name\n')
        f.writelines('%x|%s|%s|%s\n' % ((a,) + rows[a]) for a in sorted(rows))
    kinds = [r[0] for r in rows.values()]
    print('marks.csv: %d folded functions, %d library functions, %d vtables, %d variables; %d addresses with two objects' % tuple([kinds.count(k) for k in ('function', 'library', 'vtable', 'global')] + [len(left)]))
    with open(os.path.join(OUT, 'two_objects.txt'), 'w') as f: f.writelines(l + '\n' for l in left)

def different():
    """report.json -> different.txt"""
    files = {a: os.path.relpath(f, ROOT) for f in glob.glob(os.path.join(ROOT, 'src', '**', '*.*'), recursive=True) for a, *_ in marks.read(f) + marks.read_data(f)}
    with open('report.json') as f: rows = [x for x in json.load(f)['data'] if x['matching'] < 1]
    count = Counter()
    with open('different.txt', 'w') as f:
        for x in sorted(rows, key=lambda x: (x['type'] != 1, files.get(int(x['address'], 16), '~'), int(x['address'], 16))):
            parts = [b for h in x.get('diff') or [] for b in h[1] if 'orig' in b]
            sides = [[re.sub(r'\$E[\d()]+', '$E', l[1]) for b in parts for l in b[k] or []] for k in ('orig', 'recomp')]
            if parts and sides[0] == sides[1]: count['numbers'] += 1; continue     # only the compiler's numbers of $E functions
            first = ' | '.join((parts[0][k] or [['', '-']])[0][1].split(' \t')[0] for k in ('orig', 'recomp')) if parts else ''
            file = files.get(int(x['address'], 16), 'library')
            f.write('%s %5.1f%% %s  [%s]  %s\n' % (x['address'], 100 * x['matching'], x['name'], file, first))
            count['vtable' if x['type'] != 1 else 'library' if file == 'library' else 'game'] += 1
    print('build/reccmp/different.txt: %d functions and %d vtables; %d functions of the libraries; left out %d that differ in the number of a $E function only' % (count['game'], count['vtable'], count['library'], count['numbers']))

def main():
    os.chdir(ROOT); os.makedirs(OUT, exist_ok=True); os.environ.pop('TMPDIR', None)
    compile_all(); link_exe(); write_yml(); write_csv()
    os.chdir(OUT); sys.stdout.flush()
    code = subprocess.run([os.path.join(BIN, 'reccmp-reccmp'), '--target', version.TARGET, '--no-daemon'] + (sys.argv[1:] or ['--silent', '--json', 'report.json'])).returncode
    if not sys.argv[1:] and not code: different()
    return code

if __name__ == '__main__': sys.exit(main())
