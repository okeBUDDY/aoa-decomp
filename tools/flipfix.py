#!/usr/bin/env python3
"""Settles functions that flip with the number of declarations in front of them (docs/pch.md).

  python3 tools/flipfix.py [CHECK_LOG]      (default build/check_full.log)

For each file with a FAIL in the log it first moves one of the file's own #include rows: the numbers of the names between the
two places change with it. The shortest move counts that brings every function of the file to 0 and leaves as many functions in
the exe's order as before. Then come two rows at once. Only if nothing fits, it adds one system header, then two, in front of
the first #include (the rows marked '// not used here'; an earlier choice is dropped first). Files that nothing settles stay as
they are: there the code itself is different. Rows that were moved stand between // clang-format off and on. The log has to be that of a full check, it also gives the order.
"""
import bisect, itertools, os, random, re, subprocess, sys, tempfile
from concurrent.futures import ThreadPoolExecutor
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import check, layout, marks

HEADERS = '''stddef.h time.h memory.h malloc.h process.h io.h fstream.h search.h setjmp.h errno.h tchar.h math.h conio.h direct.h
fcntl.h signal.h locale.h assert.h limits.h sys/stat.h crtdbg.h dinput.h'''.split()
NOTE = '       // not used here, it only sets the number of declarations (docs/pch.md)'
OLD = re.compile(r'(?m)^#include[^\n]*// not used here, it only[^\n]*\n')
FIRST = re.compile(r'(?m)^#include ')
OPEN = {0x4bd190, 0x4ba380, 0x491fb0}      # known near misses

def failures(src, text, tag, tmp):
    """the functions of src that don't match when it is compiled with this text, None if it doesn't compile"""
    folder = os.path.join(tmp, str(tag)); os.makedirs(folder, exist_ok=True)
    cpp = os.path.join(folder, os.path.basename(src)); obj = os.path.join(folder, 'x.obj')
    open(cpp, 'w', encoding='latin1', newline='').write(text)
    if check.run_cl(src, cpp, obj).returncode: return None
    data = check.Obj(open(obj, 'rb').read(), obj); names = list(dict.fromkeys(check.text_funcs(data))); bad = set()
    for addr, symbol, *_ in marks.marks(text):
        size = check.orig_size(addr); best = None
        for name in ([symbol] if symbol else names):
            try: n, d, *_ = check.objdiff.compare(check.EXE, data, name, addr)
            except KeyError: continue
            if size is not None and n < (size if n == size else (size + 15) & ~15): d += 1
            best = d if best is None else min(best, d)
        if best != 0 and addr not in OPEN: bad.add(addr)
    return bad

def in_order(obj, addrs):
    """how many functions of an object stand in the order of the exe (longest rising row); addrs: name -> address"""
    row = []
    for section in check.Obj(open(obj, 'rb').read(), obj).sections:
        if section.name != '.text': continue
        name = next((n for n in (str(getattr(x, 'name', x)) for x in section.syms) if n[0] not in '$.'), None)
        if name in addrs:
            k = bisect.bisect_left(row, addrs[name]); row[k:k + 1] = [addrs[name]]
    return len(row)

def moves(text):
    """the texts with one #include row at another place, shortest moves first"""
    lines = text.split('\n'); rows = []
    for i, line in enumerate(lines[:80]):
        if re.match(r'#\s*(include|pragma hdrstop)', line): rows.append(i)
        elif rows and line.strip() and not line.startswith(('//', '#')): break
    pairs = [(p, q) for p in range(len(rows)) for q in range(len(rows)) if q not in (p, p - 1)]
    for p, q in sorted(pairs, key=lambda x: abs(x[0] - x[1])):
        new = [lines[i] for i in rows]; row = new.pop(p); new.insert(q, row); out = lines[:]
        for i, line in zip(rows, new): out[i] = line
        yield 'row of %s moved by %d' % (re.sub(r'.*[<"/]([^>"]+)[>"].*', r'\1', row.strip()), q - p), '\n'.join(out)

def main():
    log = sys.argv[1] if len(sys.argv) > 1 else os.path.join(check.ROOT, 'build', 'check_full.log')
    files = []; failed = set(); addrs = {}
    for line in open(log):
        m = re.match(r'(?:OK|FAIL|NONE) +(\w{8}) +\d+ +\d*\s*(\?\S+)', line)
        if m: addrs.setdefault(m.group(2), int(m.group(1), 16))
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
            obj = lambda tag: os.path.join(tmp, str(tag), 'x.obj')
            own = [a for a, *_ in marks.marks(now)]; near = {n: a for n, a in addrs.items() if own and min(own) <= a <= max(own)}
            order = in_order(obj('now'), near) if os.path.exists(obj('now')) else 0
            bad = failures(src, text, 0, tmp); found = () if bad is not None and bad <= noise and in_order(obj(0), near) >= order else None
            if found is None:
                tries = list(itertools.islice(moves(text), 120)); moved = None; pick = random.Random(1)
                for what, new in pick.choices(tries, k=120) if tries else ():       # then two rows
                    second, new = pick.choice(list(moves(new))); tries.append((what + ', ' + second, new))
                for k in range(0, len(tries), 12):
                    part = list(enumerate(tries[k:k + 12]))
                    for (i, (what, new)), bad in zip(part, pool.map(lambda x: failures(src, x[1][1], 'm%d' % x[0], tmp), part)):
                        if moved is None and bad is not None and bad <= noise and in_order(obj('m%d' % i), near) >= order: moved = what, new
                    if moved: break
                if moved:
                    print(rel, moved[0], flush=True); open(src, 'w', encoding='latin1', newline='').write(layout.hold(moved[1])); continue
            for count in (1, 2):
                if found is not None: break
                sets = list(itertools.combinations(HEADERS[:14] if count == 2 else HEADERS, count))
                for s, bad in zip(sets, pool.map(lambda x: failures(src, variant(x[1]), x[0], tmp), enumerate(sets))):
                    if bad is not None and bad <= noise and found is None: found = s
            print(rel, 'not settled' if found is None else 'include ' + ' '.join(found) if found else 'needs none', flush=True)
            if found is not None: open(src, 'w', encoding='latin1', newline='').write(variant(found, NOTE))

if __name__ == '__main__': main()
