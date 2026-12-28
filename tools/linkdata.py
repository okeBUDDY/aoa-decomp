#!/usr/bin/env python3
"""linkdata.py [reals] : what still differs in the data of the linked exe (tools/link.py first, and a full tools/checkall.sh).

Without argument:
  words   .rdata and .data word by word, addresses masked, the import tables and the exception tables left out. A line is a run of words that
          only the original (O) or only ours (U) has, with the item of ours at that place. This finds wrong numbers in tables, and files,
          functions or variables that stand elsewhere, which tools/check.py can't see.
  places  the variables without a start value (.bss) whose distance to the original's place differs from that of the one in front. Their order
          comes from a hash of their names: ascending ((h >> 16) ^ h) % 1024 with h = (h >> 4) + h * 4 + c for each character; those with
          "= 0" follow in source order.
  reals   floating point numbers whose name in our objects stands for two places of the original, or the other way round: VC6 names x / 20.0f and
          x * 0.05f differently, so such a line tells which form each function had."""
import difflib, os, re, struct, sys
from collections import Counter, defaultdict
import coff, objdiff
from version import ROOT
from exediff import Exe, Map

LINK = os.path.join(ROOT, 'build', 'link')
OBJ = {f[:-4]: os.path.join(d, f) for d, _, fs in os.walk(os.path.join(ROOT, 'build', 'obj')) for f in fs if f.endswith('.obj')}

def functions():
    """{object: [(address in the original, name)]} of the matched functions"""
    rows = defaultdict(list)
    for l in open(os.path.join(ROOT, 'build', 'check_full.log'), errors='replace'):
        m = re.match(r'OK\s+([0-9a-f]{8})\s+\d+\s+(?:\d+\s+)?(\S+)\s+\[src/(.*)\.\w+\]', l)
        if m: rows[m[3].split('/')[-1]].append((int(m[1], 16), m[2]))
    return rows

def references(orig):
    """every address in a matched function: object, its symbol, function, offset there, and the original's address"""
    objs, out = {}, []
    for src, rows in functions().items():
        ob = objs[src] = coff.Obj(open(OBJ[src], 'rb').read(), src)
        at = {s.name: (sec, s.value) for sec in ob.sections if sec.name.startswith('.text') for s in sec.syms if objdiff.is_func(s)}
        for a, name in rows:
            if name not in at: continue
            sec, off = at[name]; size = objdiff.func_size(sec, off)
            for rva, si, typ in sec.relocs:
                if off <= rva < off + size and typ == 6:
                    add = struct.unpack_from('<I', sec.data, rva)[0]
                    out.append((src, ob.symbols[si], name, rva - off, orig.dword(a + rva - off) - add))
    return objs, out

def words(o, u, mp):
    lo, hi = o.secs[0][1], o.secs[2][1] + o.secs[2][2]
    def cut(e, name):
        _, start, size = next(s for s in e.secs if s[0] == name); end = start + size
        if name == '.rdata':        # behind the imports, up to the first exception table
            b = e.bytes(start, size); end = start + b.index(struct.pack('<I', 0x19930520)); start = first_item
        n = (end - start) // 4
        return start, [-1 if lo <= v < hi else v for v in struct.unpack('<%dI' % n, e.bytes(start, 4 * n))]
    def text(w): return ''.join('<p>' if v == -1 else ''.join(chr(c) if 31 < c < 127 else '.' for c in struct.pack('<I', v)) for v in w)[:100]
    first_item = min(a for a in mp.starts if u.section(a) == '.rdata' and not mp.at[a][0][0].startswith('__imp_')
                     and mp.at[a][0][1].endswith('.obj') and ':' not in mp.at[a][0][1])
    for name in ('.rdata', '.data'):
        (oa, x), (ua, y) = cut(o, name), cut(u, name); n = 0
        for tag, i, j, k, l in difflib.SequenceMatcher(None, x, y, True).get_opcodes():
            if tag == 'equal': continue
            n += 1; start = mp.item(ua + 4 * k)[0]; item = mp.at[start][0]
            print('  O %x..%x [%s] U %x..%x [%s] %s+%x (%s)' % (oa + 4 * i, oa + 4 * j, text(x[i:j]), ua + 4 * k, ua + 4 * l, text(y[k:l]),
                                                                item[0][:60], ua + 4 * k - start, item[1]))
        print('%s: %d differing places' % (name, n))

def places(o, u, mp, objs, refs):
    seen = defaultdict(Counter)
    for src, s, _, _, a in refs: seen[s.name if s.cls == 2 else (src, s.name)][a] += 1
    base = defaultdict(Counter)     # where the linker put each object's .bss
    for src, ob in objs.items():
        for sec in ob.sections:
            if not sec.name.startswith('.text'): continue
            for f in filter(objdiff.is_func, sec.syms):
                ua = [a for a, w in mp.by_name.get(f.name, []) if w.split(':')[-1] == src + '.obj']
                for rva, si, typ in sec.relocs if ua else ():
                    s = ob.symbols[si]
                    if typ == 6 and f.value <= rva < f.value + objdiff.func_size(sec, f.value) and 0 < s.section <= len(ob.sections) \
                            and ob.sections[s.section - 1].name == '.bss':
                        base[src, s.section][u.dword(ua[0] + rva - f.value) - struct.unpack_from('<I', sec.data, rva)[0] - s.value] += 1
    rows = []
    for (src, k), b in base.items():
        for s in objs[src].sections[k - 1].syms:
            w = seen.get(s.name if s.cls == 2 else (src, s.name))
            rows.append((b.most_common(1)[0][0] + s.value, src, s.name, w and w.most_common(1)[0][0]))
    last, quiet, n = None, [], 0
    for a, src, name, oa in sorted(rows, key=lambda r: r[0]):
        if oa is None: quiet.append((a, src, name)); continue
        if last is not None and oa - a != last:
            n += 1
            for q in quiet[-2:]: print('    (ours %x %s %s: nothing refers to it)' % q)
            print('  ours %x, original %x (%+d, in front %+d) %s %s' % (a, oa, oa - a, last, src, name[:90]))
        last, quiet = oa - a, []
    print('.bss: %d differing places of %d variables' % (n, len(rows)))

def reals(refs):
    by_name, by_place = defaultdict(lambda: defaultdict(list)), defaultdict(lambda: defaultdict(list))
    for src, s, f, at, a in refs:
        if s.name.startswith('__real@'):
            w = '%s+%x (%s)' % (f[:45], at, src); by_name[s.name][a].append(w); by_place[a][s.name].append(w)
    for head, table in ('%s: one name, several places', by_name), ('%s: one place, several names', by_place):
        for k, d in sorted(table.items()):
            if len(d) < 2: continue
            print(head % (k if isinstance(k, str) else '%x' % k))
            for x, w in sorted(d.items()): print('    %s x%d: %s' % (x if isinstance(x, str) else '%x' % x, len(w), ', '.join(w[:4])))

def main():
    o = Exe(os.path.join(ROOT, 'orig', 'AoAClient.exe'))
    objs, refs = references(o)
    if 'reals' in sys.argv: return reals(refs)
    u, mp = Exe(os.path.join(LINK, 'AoAClient.exe')), Map(os.path.join(LINK, 'AoAClient.map'))
    words(o, u, mp); places(o, u, mp, objs, refs); reals(refs)

if __name__ == '__main__':
    main()
