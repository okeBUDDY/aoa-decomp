#!/usr/bin/env python3
"""Compare a function compiled into a COFF .obj with the original exe at a given address.

usage: objdiff.py EXE OBJ SYMBOL ADDR [-b]      (-b shows bytes)
Relocated fields are masked (only the non-relocated bytes must match).
"""
import sys, os, struct, difflib, pefile, capstone
sys.path.insert(0, os.path.dirname(__file__))
from coff import Obj

_pe_cache = {}
SHOW_BYTES = '-b' in sys.argv
def exe_image(exe):
    if exe not in _pe_cache:
        pe = pefile.PE(exe, fast_load=True)
        _pe_cache[exe] = (pe.get_memory_mapped_image(), pe.OPTIONAL_HEADER.ImageBase)
    return _pe_cache[exe]

def is_func(sym):
    return (sym.type >> 4) == 2   # DT_FCN; skips $L labels and other statics

def find_func(obj, symbol):
    for sec in obj.sections:
        for s in sec.syms:
            if s.name == symbol and sec.name.startswith('.text'):
                return sec, s.value
    raise KeyError(symbol)

def func_size(sec, off):
    starts = sorted(set(s.value for s in sec.syms if s.value > off and is_func(s)) | {sec.size})
    return starts[0] - off

def disasm(code, addr, mask=None):
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    out = []
    for i in md.disasm(code, addr):
        o = i.address - addr
        txt = '%s %s' % (i.mnemonic, i.op_str)
        if SHOW_BYTES: txt = '%-16s %s' % (i.bytes.hex(), txt)
        if mask is not None and not all(mask[o:o + i.size]):
            # blank out relocated operands so they compare equal
            b = bytearray(i.bytes)
            for k in range(i.size):
                if not mask[o + k]: b[k] = 0
            txt = '%s <reloc>' % i.mnemonic
        out.append((i.address, txt))
    return out

def compare(exe, obj, symbol, addr):
    img, base = exe_image(exe)
    sec, off = find_func(obj, symbol)
    n = func_size(sec, off)
    data, mask = obj.masked(sec)
    data, mask = data[off:off + n], mask[off:off + n]
    orig = img[addr - base: addr - base + n]
    diffs = sum(1 for k in range(n) if mask[k] and data[k] != orig[k])
    return n, diffs, data, mask, orig

def main():
    if len(sys.argv) < 5: sys.exit(__doc__)
    exe, objf, sym, addr = [a for a in sys.argv[1:] if a != '-b'][:4]
    addr = int(addr, 16)
    obj = Obj(open(objf, 'rb').read(), objf)
    n, diffs, data, mask, orig = compare(exe, obj, sym, addr)
    if diffs == 0:
        print('MATCH %s @%08x (%d bytes)' % (sym, addr, n)); return 0
    print('DIFF %s @%08x: %d/%d bytes differ' % (sym, addr, diffs, n))
    # include a little extra of the original in case ours is shorter
    img, base = exe_image(exe)
    a = ['%s' % t for _, t in disasm(img[addr - base: addr - base + n + 16], addr, None)]
    b = ['%s' % t for _, t in disasm(data, addr, mask)]
    # normalise original reloc operands by masking same positions
    a2 = [t for _, t in disasm(orig, addr, mask)]
    for l in difflib.unified_diff(a2, b, 'orig', 'recomp', lineterm='', n=3):
        print(l)
    return 1

if __name__ == '__main__': sys.exit(main())
