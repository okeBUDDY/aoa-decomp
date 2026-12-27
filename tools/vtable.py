#!/usr/bin/env python3
"""Dump an MFC class vtable and its message map: vtable.py VTABLE_ADDR [NSLOTS]"""
import sys, os, struct, pefile
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
pe = pefile.PE(os.path.join(ROOT, 'orig', 'AoAClient.exe')); img = pe.get_memory_mapped_image(); B = 0x400000
names = {}
for l in open(os.path.join(ROOT, 'docs', 'versions', '2.8.0', 'functions.txt')):
    a, s, n = l.split(None, 2); names[int(a, 16)] = n.strip()
def dw(a): return struct.unpack_from('<I', img, a - B)[0]
WM = {0x1: 'WM_CREATE', 0x2: 'WM_DESTROY', 0x5: 'WM_SIZE', 0x7: 'WM_SETFOCUS', 0xf: 'WM_PAINT', 0x10: 'WM_CLOSE', 0x14: 'WM_ERASEBKGND',
      0x111: 'WM_COMMAND', 0x113: 'WM_TIMER', 0x200: 'WM_MOUSEMOVE', 0x201: 'WM_LBUTTONDOWN', 0x202: 'WM_LBUTTONUP', 0x100: 'WM_KEYDOWN',
      0x6: 'WM_ACTIVATE', 0x1c: 'WM_ACTIVATEAPP', 0x110: 'WM_INITDIALOG', 0x4e: 'WM_NOTIFY', 0x86: 'WM_NCACTIVATE', 0x20: 'WM_SETCURSOR',
      0x84: 'WM_NCHITTEST', 0x312: 'WM_HOTKEY', 0x82: 'WM_NCDESTROY', 0x46: 'WM_WINDOWPOSCHANGING', 0x47: 'WM_WINDOWPOSCHANGED',
      0x18: 'WM_SHOWWINDOW', 0x3: 'WM_MOVE', 0x133: 'WM_CTLCOLOREDIT', 0x138: 'WM_CTLCOLORSTATIC', 0x135: 'WM_CTLCOLORBTN', 0x136: 'WM_CTLCOLORDLG'}
vt = int(sys.argv[1], 16); n = int(sys.argv[2]) if len(sys.argv) > 2 else 64
text_end = 0x592000
print('vtable %08x' % vt)
mm = None
for i in range(n):
    v = dw(vt + 4 * i)
    if not (0x401000 <= v < text_end): break
    tag = 'game' if v < 0x583fbc else 'mfc'
    if tag == 'game': print('  [%2d] %08x %s' % (i, v, names.get(v, '')))
    if i == 12 and img[v - B] == 0xb8: mm = dw(v + 1)
seen = set()
while mm and mm not in seen:
    seen.add(mm)
    base_fn, entries = dw(mm), dw(mm + 4)
    print('message map %08x (entries %08x)' % (mm, entries))
    e = entries
    while True:
        msg, code, idf, idl, sig, pfn = struct.unpack_from('<6I', img, e - B)
        if sig == 0 and msg == 0: break
        if pfn < 0x583fbc:
            print('  %-14s code=%x id=%x-%x sig=%d -> %08x %s' % (WM.get(msg, hex(msg)), code, idf, idl, sig, pfn, names.get(pfn, '')))
        e += 24
    # base class map via the getter (mov eax, imm32; ret)
    mm = dw(base_fn + 1) if base_fn < 0x583fbc and img[base_fn - B] == 0xb8 else None
