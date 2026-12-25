#!/usr/bin/env python3
"""Compare what check.py and check_refs.py leave out for matched functions (after tools/checkall.sh):
  jump   where a label inside the function points: jump table entries lead to the same place as in the exe
  data   the first contents of initialised globals, tables and vtables that matched functions use
  alias  two different globals of one name kind at one address (one of them is probably the wrong one)
usage: tools/check_data.py [-v]     (-v also lists the aliases)
"""
import sys, os, re, struct
from collections import defaultdict
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, 'tools'))
import objdiff
from coff import Obj


def main():
    img, base = objdiff.exe_image(os.path.join(ROOT, 'orig', 'AoAClient.exe'))
    ok = defaultdict(list)
    for l in open(os.path.join(ROOT, 'build', 'check_full.log'), errors='replace'):
        m = re.match(r'OK\s+([0-9a-fA-F]{8})\s+\d+\s+(\S+).*\[src/(.*)\.\w+\]', l)
        if m: ok[m[3]].append((int(m[1], 16), m[2]))
    where, users, objs, home = {}, defaultdict(set), {}, {}
    njump = badjump = 0
    for src, lst in ok.items():
        p = os.path.join(ROOT, 'build', 'obj', src + '.obj')
        ob = objs[src] = Obj(open(p, 'rb').read(), p)
        place = {}
        for sec in ob.sections:
            for s in sec.syms:
                if sec.name.startswith('.text') and objdiff.is_func(s): place[s.name] = (sec, s.value)
                elif not sec.name.startswith('.text'):
                    k = s.name if s.cls == 2 else (src, s.name)
                    if sec.data.strip(b'\0') or sec.relocs: home.setdefault(k, (src, sec, s.value))
        for addr, sym in lst:
            if sym not in place: continue
            sec, off = place[sym]; size = objdiff.func_size(sec, off); wrong = 0
            for rva, si, typ in sec.relocs:
                if not off <= rva < off + size: continue
                s = ob.symbols[si]; add = struct.unpack_from('<i', sec.data, rva)[0]
                v = struct.unpack_from('<I', img, addr + rva - off - base)[0]
                if typ == 6 and s.section == sec.index:
                    njump += 1
                    if off <= s.value + add <= off + size and v != addr + s.value + add - off: wrong += 1
                elif not s.name.startswith(('??_C@', '__real@')) and typ == 6:
                    k = s.name if s.cls == 2 else (src, s.name)
                    where.setdefault(k, (v - add) & 0xffffffff); users[k].add(addr)
            if wrong: badjump += 1; print('jump  %06x %s: %d labels lead elsewhere' % (addr, sym, wrong))
    ndata = baddata = 0
    for k, a in sorted(where.items(), key=lambda t: t[1]):
        if k not in home or not base <= a < base + len(img): continue
        src, sec, val = home[k]
        ends = sorted(x.value for x in sec.syms if x.value > val) + [sec.size]
        end = ends[0]; o = objs[src]; rel = {r: (o.symbols[si], t) for r, si, t in sec.relocs}
        d = sec.data[val:end]; e = img[a - base:a - base + len(d)]
        masked = {i for r in rel for i in range(r, r + 4)}
        diff = [i for i in range(len(d)) if val + i not in masked and i < len(e) and d[i] != e[i]]
        nm = k if isinstance(k, str) else '%s [%s]' % (k[1], k[0]); txt = []
        for r, (s, t) in sorted(rel.items()):               # texts and functions in tables
            if not val <= r < end: continue
            v = struct.unpack_from('<I', img, a + r - val - base)[0]
            if s.name.startswith('??_C@') or s.name.startswith('$SG'):
                h = next((x for x in o.sections if s in x.syms), None)
                if h is None or not base <= v < base + len(img): continue
                ours = h.data[s.value:].split(b'\0')[0]; exe = img[v - base:v - base + 400].split(b'\0')[0]
                if ours != exe: txt.append('+%x exe %r, ours %r' % (r - val, bytes(exe[:60]), bytes(ours[:60])))
            elif s.name in fn and v != fn[s.name]: txt.append('+%x exe %06x, ours %s' % (r - val, v, s.name))
        ndata += 1
        if diff or txt:
            baddata += 1
            print('data  %06x %s: %d of %d bytes differ%s; used by %s' % (a, nm, len(diff), len(d),
                  ', first at +%x' % diff[0] if diff else '', ' '.join('%06x' % x for x in sorted(users[k])[:4])))
            for t in txt[:6]: print('        ' + t)
    at = defaultdict(set)
    for k, a in where.items():
        if isinstance(k, str) and not k.startswith(('??_', '__imp_', '_$')): at[a].add(k)
    al = {a: k for a, k in at.items() if len(k) > 1 and len({x.split('@@')[0].split('@')[0] for x in k}) > 1}
    if '-v' in sys.argv:
        for a, k in sorted(al.items()): print('alias %06x %s' % (a, ' '.join(sorted(k))))
    print('%d labels, %d functions with wrong ones; %d data objects, %d differ; %d addresses with two names'
          % (njump, badjump, ndata, baddata, len(al)))


fn = {}
for l in open(os.path.join(ROOT, 'build', 'check_full.log'), errors='replace'):
    m = re.match(r'(?:OK|FAIL)\s+([0-9a-fA-F]{8})\s+\d+\s+(?:\d+ )?\s*(\S+)', l)
    if m: fn.setdefault(m[2], int(m[1], 16))
main()
