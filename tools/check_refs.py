#!/usr/bin/env python3
"""Check what matched functions refer to. check.py masks relocated operands, so a function can match
while calling the wrong function or using the wrong global. Every reference in a matched function gives
its symbol an address in the original exe; this lists the symbols that get more than one address.

usage: tools/check_refs.py [-a] [check log]     (after tools/checkall.sh; -a also lists data symbols)
"""
import sys, os, re, glob, struct
from collections import defaultdict
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, 'tools'))
import objdiff
from coff import Obj

def main():
    args = [a for a in sys.argv[1:] if a != '-a']
    show_data = '-a' in sys.argv
    log = args[0] if args else os.path.join(ROOT, 'build', 'check_full.log')
    img, base = objdiff.exe_image(os.path.join(ROOT, 'orig', 'AoAClient.exe'))
    ok = defaultdict(list)      # source file -> [(address, symbol)]
    where = {}                  # symbol -> annotated address
    for l in open(log, errors='replace'):
        m = re.match(r'OK\s+([0-9a-fA-F]{8})\s+\d+\s+(\S+).*\[src/(.*)\.\w+\]', l)
        if m:
            ok[m[3]].append((int(m[1], 16), m[2]))
            where[m[2]] = int(m[1], 16)
    refs = defaultdict(lambda: defaultdict(set))    # symbol -> address -> functions
    funcs = set()
    count = 0
    for src, lst in ok.items():
        path = os.path.join(ROOT, 'build', 'obj', src + '.obj')
        ob = Obj(open(path, 'rb').read(), path)
        place = {s.name: (sec, s.value) for sec in ob.sections if sec.name.startswith('.text')
                 for s in sec.syms if objdiff.is_func(s)}
        for addr, sym in lst:
            if sym not in place: continue
            sec, off = place[sym]
            size = objdiff.func_size(sec, off)
            for rva, si, typ in sec.relocs:
                if not off <= rva < off + size: continue
                s = ob.symbols[si]
                if s.name.startswith(('$', '.', '__real@', '??_C@')): continue
                addend = struct.unpack_from('<i', sec.data, rva)[0]
                at = addr + rva - off
                val = struct.unpack_from('<I', img, at - base)[0]
                target = ((val + at + 4 if typ == 0x14 else val) - addend) & 0xffffffff
                name = s.name if s.cls == 2 else '%s [%s]' % (s.name, src)
                refs[name][target].add((addr, sym))
                if typ == 0x14 or name in where: funcs.add(name)
                count += 1
    bad = 0
    for name in sorted(refs, key=lambda n: (n not in funcs, n)):
        if name not in funcs and not show_data: continue
        targets = refs[name]
        home = where.get(name)
        if len(targets) == 1 and (home is None or home in targets): continue
        bad += 1
        print('%s%s' % (name, ' (annotated at 0x%06x)' % home if home else ''))
        for t in sorted(targets, key=lambda t: -len(targets[t])):
            if t == home and len(targets) > 1: continue
            l = sorted(targets[t])
            print('    0x%06x from %d: %s' % (t, len(l), ' '.join('0x%06x' % a for a, _ in l[:6])))
    print('%d references checked, %d symbols with conflicting addresses' % (count, bad))

main()
