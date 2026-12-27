#!/usr/bin/env python3
"""Compare the clean-up tables (C++ exception handling) of the matched functions with the exe's (after tools/checkall.sh).
Nothing else looks at them: a function can match although a scope of the original had one way out more (vc6.md).

A function with destructible locals pushes the address of a handler (mov eax, TABLE; jmp ___CxxFrameHandler). The table
holds the number of states, for each state the next one and the code that cleans it up, and the try blocks (the original has
none in any of its 914 tables, so there are no catches and thrown types to compare).
usage: tools/check_eh.py [-v]     (-v prints both tables of a difference)"""
import os, re, struct, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, 'tools'))
import objdiff
from coff import Obj

MAGIC = 0x19930520
PUSH, MOV_EAX, DIR32, REL32 = 0x68, 0xb8, 6, 0x14
LONGEST_ACTION = 64

class Ours:
    """our object: a place is (section, offset)"""
    def __init__(self, obj): self.obj = obj; self.at = {s.index: {r[0]: r for r in s.relocs} for s in obj.sections}
    def dword(self, p): return struct.unpack_from('<I', p[0].data, p[1])[0]
    def pointer(self, p):
        r = self.at[p[0].index].get(p[1])
        if not r: return None
        s = self.obj.symbols[r[1]]
        return (self.obj.sections[s.section - 1], s.value + self.dword(p)) if s.section > 0 else (None, 0)
    def code(self, p):
        """bytes of the clean-up code at p up to its jump or ret, addresses blanked"""
        sec, off = p; data = bytearray(sec.data[off:off + LONGEST_ACTION])
        blank = [k for r, _, t in sec.relocs if off <= r < off + len(data) and t in (DIR32, REL32) for k in range(r - off, r - off + 4)]
        return data, blank

class Theirs:
    def __init__(self, img, base): self.img, self.base = img, base
    def dword(self, p): return struct.unpack_from('<I', self.img, p - self.base)[0]
    def pointer(self, p): return self.dword(p) or None

def shift(p, n): return (p[0], p[1] + n) if isinstance(p, tuple) else p + n

def same_action(ours, theirs, a, b):
    """the first instructions of two clean-up codes, up to a jump, a ret or the end of ours"""
    if (a is None) != (b is None): return False
    if a is None: return True
    data, blank = ours.code(a)
    other = bytearray(theirs.img[b - theirs.base:b - theirs.base + len(data)])
    for k in blank:
        if k < len(data): data[k] = other[k] = 0
    for (x, tx), (y, ty) in zip(objdiff.disasm(bytes(data), 0), objdiff.disasm(bytes(other), 0)):
        if tx != ty: return False
        if tx.startswith(('jmp', 'ret')): return True
    return True

def table(side, p):
    """(states, try blocks) of the table at p: states as (next state, place of the code)"""
    if side.dword(p) != MAGIC: return None
    states, blocks = [], []
    n, tries = side.dword(shift(p, 4)), side.dword(shift(p, 12))
    q = side.pointer(shift(p, 8))
    for i in range(n): states.append((side.dword(shift(q, 8 * i)), side.pointer(shift(q, 8 * i + 4))))
    q = side.pointer(shift(p, 16)) if tries else None
    for i in range(tries): blocks.append(tuple(side.dword(shift(q, 20 * i + 4 * k)) for k in range(4)))
    return states, blocks

def main():
    verbose = '-v' in sys.argv
    img, base = objdiff.exe_image(os.path.join(ROOT, 'orig', 'AoAClient.exe'))
    theirs, objs, done, bad = Theirs(img, base), {}, 0, 0
    for l in open(os.path.join(ROOT, 'build', 'check_full.log'), errors='replace'):
        m = re.match(r'OK\s+([0-9a-fA-F]{8})\s+\d+\s+(\S+).*\[src/(.*)\.\w+\]', l)
        if not m: continue
        addr, name, src = int(m[1], 16), m[2], m[3]
        if src not in objs:
            path = os.path.join(ROOT, 'build', 'obj', src + '.obj')
            objs[src] = Ours(Obj(open(path, 'rb').read(), path))
        ours = objs[src]
        try: sec, off = objdiff.find_func(ours.obj, name)
        except KeyError: continue
        size = objdiff.func_size(sec, off)
        for rva, index, kind in sec.relocs:
            if kind != DIR32 or not off < rva < off + size or sec.data[rva - 1] != PUSH: continue
            handler = ours.pointer((sec, rva))
            if handler[0] is None or not handler[0].name.startswith('.text$x') or handler[0].data[handler[1]] != MOV_EAX: continue
            a = ours.pointer(shift(handler, 1))
            b = theirs.pointer(theirs.dword(addr + rva - off) + 1)
            x, y = table(ours, a), table(theirs, b)
            done += 1
            if x and y and len(x[0]) == len(y[0]) and x[1] == y[1] and all(
                    s[0] == t[0] and same_action(ours, theirs, s[1], t[1]) for s, t in zip(x[0], y[0])): continue
            bad += 1
            print('%08x %s [%s]: %d states, the exe has %d' % (addr, name, src, len(x[0]), len(y[0]) if y else -1))
            if verbose:
                show = lambda t: ' '.join('%d%s' % (struct.unpack('<i', struct.pack('<I', s))[0], '' if c else '-') for s, c in t[0])
                print('    ours %s %s\n    exe  %s %s' % (show(x), x[1], show(y), y[1]))
    print('%d clean-up tables, %d differ' % (done, bad))
    return 1 if bad else 0

if __name__ == '__main__': sys.exit(main())
