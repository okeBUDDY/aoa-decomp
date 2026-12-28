#!/usr/bin/env python3
"""Find the right address of functions that match but refer to something else than their source says.

check.py masks operands, so of two functions with the same code it takes either; the table of another build
(docs/versions/) can then have them swapped. For each matched function with a reference that disagrees with the rest of the
program (see check_refs.py) this looks through the exe for the same code whose references all agree, and prints
    symbol  address now -> addresses that fit
usage: tools/find_twin.py [check log]       (after tools/checkall.sh)"""
import os, re, struct, sys
from collections import Counter, defaultdict
from version import ROOT
sys.path.insert(0, os.path.join(ROOT, 'tools'))
import objdiff
from coff import Obj

REL32 = 0x14
UNNAMED = ('$', '.', '__real@', '??_C@')

def matched(log):
    """[(address, symbol, source file)]"""
    row = re.compile(r'OK\s+([0-9a-fA-F]{8})\s+\d+\s+(\S+).*\[src/(.*)\.\w+\]')
    return [(int(m[1], 16), m[2], m[3]) for m in map(row.match, open(log, errors='replace')) if m]

def main():
    log = sys.argv[1] if len(sys.argv) > 1 else os.path.join(ROOT, 'build', 'check_full.log')
    img, base = objdiff.exe_image(os.path.join(ROOT, 'orig', 'AoAClient.exe'))
    img = bytes(img)
    home, votes, functions, objects = defaultdict(set), defaultdict(Counter), [], {}
    def target(at, kind, addend):
        value = struct.unpack_from('<I', img, at - base)[0]
        return (value + (at + 4 if kind == REL32 else 0) - addend) & 0xffffffff
    for address, symbol, source in matched(log):
        home[symbol].add(address)
        if source not in objects:
            path = os.path.join(ROOT, 'build', 'obj', source + '.obj'); ob = Obj(open(path, 'rb').read(), path)
            objects[source] = ob, {s.name: (sec, s.value) for sec in ob.sections if sec.name.startswith('.text')
                                   for s in sec.syms if objdiff.is_func(s)}
        ob, place = objects[source]
        if symbol not in place: continue
        sec, start = place[symbol]; size = objdiff.func_size(sec, start); refs, masked = [], []
        for rva, index, kind in sec.relocs:
            if not start <= rva < start + size: continue
            masked.append(rva - start); s = ob.symbols[index]
            if s.name.startswith(UNNAMED): continue
            name = s.name if s.cls == 2 else '%s [%s]' % (s.name, source)
            refs.append((rva - start, kind, struct.unpack_from('<i', sec.data, rva)[0], name))
        for at, kind, addend, name in refs: votes[name][target(address + at, kind, addend)] += 1
        functions.append((address, symbol, bytes(sec.data[start:start + size]), masked, refs))
    def agrees(address, refs, but=None):
        """do all references lead where the marks or the other functions say?"""
        for at, kind, addend, name in refs:
            t = target(address + at, kind, addend)
            if t in home.get(name, ()): continue
            if name in home: return False
            others = votes[name].copy()
            if but is not None: others[target(but + at, kind, addend)] -= 1
            best = others.most_common(1)
            if best and best[0][1] > 0 and best[0][0] != t: return False
        return True
    for address, symbol, code, masked, refs in functions:
        if agrees(address, refs, address): continue
        parts, last = [], 0
        for at in sorted(masked): parts.append(re.escape(code[last:at])); last = at + 4
        parts.append(re.escape(code[last:]))
        fits = [base + m.start() for m in re.finditer(b'(?=' + b'.{4}'.join(parts) + b')', img, re.S)]
        good = [a for a in fits if a % 16 == address % 16 and agrees(a, refs, address)]
        print('%s  %x -> %s' % (symbol, address, ' '.join('%x' % a for a in good[:6]) or 'none of %d' % len(fits)))

if __name__ == '__main__': main()
