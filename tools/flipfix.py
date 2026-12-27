#!/usr/bin/env python3
"""Settles functions that flip with the number of declarations in front of them (docs/pch.md).

  python3 tools/flipfix.py [CHECK_LOG]      (default build/check_full.log)

For each file with a FAIL in the log it tries one system header, then two, in front of the first #include and writes the
first choice that brings every function of the file to 0. An earlier choice (the rows marked '// not used here') is dropped
first. Files that no choice settles stay as they are: there the code itself is different.
"""
import itertools, os, re, subprocess, sys, tempfile
from concurrent.futures import ThreadPoolExecutor
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import check

HEADERS = '''stddef.h time.h memory.h malloc.h process.h io.h fstream.h search.h setjmp.h errno.h tchar.h math.h conio.h direct.h
fcntl.h signal.h locale.h assert.h limits.h sys/stat.h crtdbg.h dinput.h'''.split()
NOTE = '       // not used here, it only sets the number of declarations (docs/pch.md)'
OLD = re.compile(r'(?m)^#include[^\n]*// not used here, it only[^\n]*\n')
FIRST = re.compile(r'(?m)^#include ')
OPEN = {0x4bd190, 0x4ba380, 0x491fb0, 0x533af0}      # known near misses

def failures(src, text, tag, tmp):
    """the functions of src that don't match when it is compiled with this text, None if it doesn't compile"""
    folder = os.path.join(tmp, str(tag)); os.makedirs(folder, exist_ok=True)
    cpp = os.path.join(folder, os.path.basename(src)); obj = os.path.join(folder, 'x.obj')
    open(cpp, 'w', encoding='latin1', newline='').write(text)
    if check.run_cl(src, cpp, obj).returncode: return None
    data = check.Obj(open(obj, 'rb').read(), obj); names = list(dict.fromkeys(check.text_funcs(data))); bad = set()
    for m in check.ANN.finditer(text):
        addr = int(m.group(1), 16); size = check.orig_size(addr); best = None
        for name in ([m.group(2)] if m.group(2) else names):
            try: n, d, *_ = check.objdiff.compare(check.EXE, data, name, addr)
            except KeyError: continue
            if size is not None and n < (size if n == size else (size + 15) & ~15): d += 1
            best = d if best is None else min(best, d)
        if best != 0 and addr not in OPEN: bad.add(addr)
    return bad

def main():
    log = sys.argv[1] if len(sys.argv) > 1 else os.path.join(check.ROOT, 'build', 'check_full.log')
    files = []; failed = set()
    for line in open(log):
        m = re.match(r'FAIL (\S+).*\[(src/.*)\]', line)
        if m: failed.add(int(m.group(1), 16))
        if m and int(m.group(1), 16) not in OPEN and m.group(2) not in files: files.append(m.group(2))
    os.makedirs(check.BUILD, exist_ok=True)
    with tempfile.TemporaryDirectory(dir=os.path.dirname(check.BUILD)) as tmp, ThreadPoolExecutor(4) as pool:
        for rel in files:
            src = os.path.join(check.ROOT, rel); now = open(src, encoding='latin1', newline='').read(); text = OLD.sub('', now)
            # what fails here but not in the log is no flip: short functions without a symbol, which check.py finds another way
            noise = (failures(src, now, 'now', tmp) or set()) - failed
            def variant(headers, note=''):
                return FIRST.sub(lambda m: ''.join('#include <%s>%s\n' % (h, note) for h in headers) + '#include ', text, count=1) if headers else text
            bad = failures(src, text, 0, tmp); found = () if bad is not None and bad <= noise else None
            for count in (1, 2):
                if found is not None: break
                sets = list(itertools.combinations(HEADERS[:14] if count == 2 else HEADERS, count))
                for s, bad in zip(sets, pool.map(lambda x: failures(src, variant(x[1]), x[0], tmp), enumerate(sets))):
                    if bad is not None and bad <= noise and found is None: found = s
            print(rel, 'not settled' if found is None else 'include ' + ' '.join(found) if found else 'needs none', flush=True)
            if found is not None: open(src, 'w', encoding='latin1', newline='').write(variant(found, NOTE))

if __name__ == '__main__': main()
