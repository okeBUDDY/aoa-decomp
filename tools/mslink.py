#!/usr/bin/env python3
"""Give the VC6 linker Microsoft's own qsort, since Wine's treats equal elements differently.

usage: tools/mslink.py      writes build/link/mslink.exe (tools/link.py does it by itself)

With /opt:icf the linker puts all functions of all objects and libraries, used or not, in one list,
sorts it by size and number of relocations with qsort, and of equal functions keeps the one that then
stands first. qsort is not stable, so the kept copy depends on the sort's inner steps: link.exe takes
qsort from msvcrt.dll, and under Wine that is another one than the original's. The routine here is
compiled from the VC6 runtime source (vc98/crt/src/qsort.c), put into a section of its own, and every
use of the imported qsort is led there."""
import os, shutil, struct, subprocess, sys
import pefile
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
OUT = os.path.join(ROOT, 'build', 'link')
NAME = '_ms_qsort'

def routine():
    """(code, entry point) of qsort, with the calls between its functions filled in"""
    vc98 = os.path.join(os.path.dirname(os.path.dirname(shutil.which('cl'))), 'vc98')
    src = open(os.path.join(vc98, 'crt', 'src', 'qsort.c'), errors='replace').read()
    with open(os.path.join(OUT, 'msqsort.c'), 'w') as f: f.write(src.replace('#include <cruntime.h>', ''))
    r = subprocess.run(['cl', '/nologo', '/c', '/O2', '/Dqsort=ms_qsort', '/Fomsqsort.obj', 'msqsort.c'], cwd=OUT, capture_output=True, text=True)
    obj = open(os.path.join(OUT, 'msqsort.obj'), 'rb').read() if r.returncode == 0 else sys.exit(r.stdout)
    count, symbols, n = struct.unpack_from('<H4xII', obj, 2); strings = symbols + 18 * n
    code, at, relocs = bytearray(), {}, []
    for i in range(count):
        h = 20 + 40 * i
        if not obj[h:h + 5] == b'.text': continue
        size, raw, rel, _, nrel = struct.unpack_from('<IIIIH', obj, h + 16)
        at[i + 1] = len(code); relocs += [(i + 1, rel + 10 * k) for k in range(nrel)]
        code += obj[raw:raw + size].ljust((size + 15) & ~15, b'\x90')
    def place(index):
        value, section = struct.unpack_from('<Ih', obj, symbols + 18 * index + 8)
        return at[section] + value
    for section, r in relocs:
        va, index, kind = struct.unpack_from('<IIH', obj, r)
        if kind != 0x14: sys.exit('msqsort.obj: relocation type %x' % kind)
        p = at[section] + va
        struct.pack_into('<i', code, p, place(index) - (p + 4) + struct.unpack_from('<i', code, p)[0])
    for i in range(n):
        s = obj[symbols + 18 * i:][:8]
        if s[:4] == b'\0\0\0\0': q = strings + struct.unpack('<4xI', s)[0]; s = obj[q:obj.index(b'\0', q)]
        if s.rstrip(b'\0').decode('latin1') == NAME: return bytes(code), place(i)
    sys.exit('msqsort.obj: no ' + NAME)

def build():
    """path of the patched linker, made if it is not there"""
    out = os.path.join(OUT, 'mslink.exe')
    if os.path.exists(out): return out
    os.makedirs(OUT, exist_ok=True)
    link = os.path.join(os.path.dirname(os.path.dirname(shutil.which('cl'))), 'vc98', 'bin', 'link.exe')
    pe = pefile.PE(link); base = pe.OPTIONAL_HEADER.ImageBase
    slot = next(i.address for d in pe.DIRECTORY_ENTRY_IMPORT for i in d.imports if i.name == b'qsort')
    code, entry = routine()
    data = bytearray(open(link, 'rb').read()); last = pe.sections[-1]
    va = (last.VirtualAddress + max(last.Misc_VirtualSize, last.SizeOfRawData) + 0xfff) & ~0xfff
    data += bytes(-len(data) % 0x1000); raw = len(data); data += code.ljust(0x1000, b'\0')
    header = last.get_file_offset() + 40
    if any(data[header:header + 40]): sys.exit('link.exe: no room for a section header')
    struct.pack_into('<8sIIIIIIHHI', data, header, b'.qsort', 0x1000, va, 0x1000, raw, 0, 0, 0, 0, 0x60000020)
    struct.pack_into('<H', data, pe.FILE_HEADER.get_file_offset() + 2, len(pe.sections) + 1)
    struct.pack_into('<I', data, pe.OPTIONAL_HEADER.get_file_offset() + 56, va + 0x1000)
    text = pe.sections[0]; used = struct.pack('<I', slot); uses = 0; k = -1
    while True:
        k = data.find(used, k + 1)
        if k < 0: break
        here = base + text.VirtualAddress + k - 2 - text.PointerToRawData; target = base + va + entry
        if data[k - 2:k] == b'\xff\x15': data[k - 2:k + 4] = b'\xe8' + struct.pack('<i', target - (here + 5)) + b'\x90'    # call [slot]
        elif data[k - 2:k] == b'\x8b\x35': data[k - 2:k + 4] = b'\xbe' + struct.pack('<I', target) + b'\x90'               # mov esi, [slot]
        else: sys.exit('link.exe: unknown use of qsort at %x' % here)
        uses += 1
    if uses != 16: sys.exit('link.exe: %d uses of qsort instead of 16, not the SP4 linker?' % uses)
    with open(out, 'wb') as f: f.write(data)
    return out

if __name__ == '__main__':
    print(build())
