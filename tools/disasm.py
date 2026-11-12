#!/usr/bin/env python3
"""Disassemble the original exe: dis.py ADDR [LEN]  (LEN defaults to the Ghidra function size)"""
import sys, os, pefile, capstone
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
pe = pefile.PE(os.path.join(ROOT, 'orig', 'AoAClient.exe')); img = pe.get_memory_mapped_image(); base = 0x400000
a = int(sys.argv[1], 16)
if len(sys.argv) > 2: n = int(sys.argv[2], 16)
else:
    n = 0x40
    for l in open(os.path.join(ROOT, 'docs', 'versions', '2.8.0', 'functions.txt')):
        p = l.split()
        if int(p[0], 16) == a: n = int(p[1], 16); break
md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
for i in md.disasm(img[a - base:a - base + n], a):
    print('%08x  %-22s %s %s' % (i.address, i.bytes.hex(), i.mnemonic, i.op_str))
