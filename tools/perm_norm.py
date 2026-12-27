#!/usr/bin/env python3
"""Normalise function bytes for decomp-permuter and wrap them as an ELF i386 .o.

Both sides get the same treatment so that a byte match (as check.py defines it)
scores 0:
  - every relocated field is zeroed: COFF relocations on our side, base
    relocations (.reloc) on the original's side;
  - rel32 call/jmp/jcc displacements that leave the function are zeroed (on
    our side these are REL32 relocations anyway, on the original's side they
    point at real addresses);
  - trailing int3/nop padding is dropped.
"""
import os, sys, subprocess, tempfile, struct
import capstone, pefile
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
EXE = os.path.join(ROOT, 'orig', 'AoAClient.exe')

def normalise(code, relocs, base=None):
    """relocs: iterable of (offset, width) fields to zero"""
    b = bytearray(code)
    while b and b[-1] in (0xcc, 0x90):
        b.pop()
    n = len(b)
    for off, w in relocs:
        for k in range(w):
            if 0 <= off + k < n:
                b[off + k] = 0
    # The exe has no .reloc, so the original's absolute addresses are found
    # from the instruction encodings (imm32/disp32 values inside the image).
    # Our side has them zeroed by its relocations already, so this is a no-op
    # there. Switch tables after the code are zeroed through their jmp.
    lo, hi = _image_range()
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    md.detail = True
    for i in md.disasm(bytes(b), 0):
        for off, sz in ((i.disp_offset, i.disp_size), (i.imm_offset, i.imm_size)):
            if off and sz == 4:
                v = struct.unpack_from('<I', b, i.address + off)[0]
                if lo <= v < hi:
                    if base is not None and i.mnemonic == 'jmp' and off == i.disp_offset and base <= v < base + n:
                        t = v - base
                        while t + 4 <= n and base <= struct.unpack_from('<I', b, t)[0] < base + n:
                            b[t:t + 4] = b'\0\0\0\0'
                            t += 4
                    b[i.address + off:i.address + off + 4] = b'\0\0\0\0'
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    for i in md.disasm(bytes(b), 0):
        raw = i.bytes
        rel = None
        if raw[0] in (0xe8, 0xe9) and i.size == 5:
            rel = 1
        elif raw[0] == 0x0f and 0x80 <= raw[1] <= 0x8f and i.size == 6:
            rel = 2
        if rel is None:
            continue
        disp = struct.unpack_from('<i', raw, rel)[0]
        tgt = i.address + i.size + disp
        # calls are always relocated on our side (even self-recursion)
        if disp != 0 and (raw[0] == 0xe8 or not (0 <= tgt < n)):
            b[i.address + rel:i.address + rel + 4] = b'\0\0\0\0'
    return bytes(b)

def write_elf(code, out_o):
    with tempfile.NamedTemporaryFile(suffix='.bin', delete=False) as f:
        f.write(code)
        tmp = f.name
    try:
        subprocess.run(['objcopy', '-I', 'binary', '-O', 'elf32-i386', '-B', 'i386',
                        '--rename-section', '.data=.text,alloc,load,readonly,code,contents',
                        tmp, out_o], check=True)
    finally:
        os.remove(tmp)

_range = None
def _image_range():
    global _range
    if _range is None:
        pe = pefile.PE(EXE, fast_load=True)
        base = pe.OPTIONAL_HEADER.ImageBase
        _range = (base, base + pe.OPTIONAL_HEADER.SizeOfImage)
    return _range

_pe = None
def _exe():
    global _pe
    if _pe is None:
        pe = pefile.PE(EXE)
        img = pe.get_memory_mapped_image()
        base = pe.OPTIONAL_HEADER.ImageBase
        rel = set()
        for blk in getattr(pe, 'DIRECTORY_ENTRY_BASERELOC', []):
            for e in blk.entries:
                if e.type == 3:
                    rel.add(e.rva + base)
        _pe = (img, base, rel)
    return _pe

def orig_extent(addr):
    """Ghidra's size, extended over switch tables that follow the code"""
    rows = [l.split() for l in open(os.path.join(ROOT, 'docs', 'versions', '2.8.0', 'functions.txt'))]
    starts = sorted(int(r[0], 16) for r in rows)
    size = {int(r[0], 16): int(r[1], 16) for r in rows}.get(addr)
    nxt = [s for s in starts if s > addr]
    limit = (nxt[0] if nxt else addr + 0x10000) - addr
    if size is None:
        return limit
    img, base, _ = _exe()
    code = img[addr - base:addr - base + limit]
    n = size
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    md.detail = True
    for i in md.disasm(code[:size], 0):
        if i.mnemonic == 'jmp' and i.disp_size == 4:
            t = struct.unpack_from('<I', code, i.address + i.disp_offset)[0] - addr
            while 0 <= t and t + 4 <= limit and addr <= struct.unpack_from('<I', code, t)[0] < addr + limit:
                t += 4
            n = max(n, t)
    while n < limit and n % 16 and code[n] not in (0xcc, 0x90):   # byte index tables
        n += 1
    return min(n, limit)

def orig_code(addr):
    img, base, rel = _exe()
    n = orig_extent(addr)
    code = img[addr - base:addr - base + n]
    relocs = [(a - addr, 4) for a in rel if addr <= a < addr + n]
    return normalise(code, relocs, addr)

def write_target(addr, out_o):
    write_elf(orig_code(addr), out_o)

def obj_code(objf, symbol):
    sys.path.insert(0, os.path.join(ROOT, 'tools'))
    from coff import Obj
    import objdiff
    obj = Obj(open(objf, 'rb').read(), objf)
    sec, off = objdiff.find_func(obj, symbol)
    n = objdiff.func_size(sec, off)
    relocs = []
    for rva, si, typ in sec.relocs:
        if off <= rva < off + n:
            relocs.append((rva - off, 2 if typ == 0xa else 4))
    return normalise(sec.data[off:off + n], relocs)

if __name__ == '__main__':
    # perm_norm.py 0xADDR out.o            -> target
    # perm_norm.py OBJ SYMBOL out.o        -> candidate
    if len(sys.argv) == 3:
        write_target(int(sys.argv[1], 16), sys.argv[2])
    else:
        write_elf(obj_code(sys.argv[1], sys.argv[2]), sys.argv[3])
