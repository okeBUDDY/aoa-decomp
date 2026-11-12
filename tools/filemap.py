#!/usr/bin/env python3
"""List the __FILE__ strings in the exe and the code addresses that reference them.
Gives a rough map of which source file (obj) owns which address range."""
import os, re, struct, pefile
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
pe = pefile.PE(os.path.join(ROOT, 'orig', 'AoAClient.exe')); img = pe.get_memory_mapped_image(); base = 0x400000
text = img[0x1000:0x1000 + 0x190f52]
rows = []
for m in re.finditer(rb'(?:[A-Za-z]:\\|\.\.\\|[A-Za-z]+Code\\)[\x20-\x7e]+?\.(?:cpp|hpp|h|c)\x00', img):
    va = base + m.start(); s = m.group()[:-1].decode()
    refs = [0x401000 + r.start() for r in re.finditer(re.escape(struct.pack('<I', va)), text)]
    rows.append((min(refs) if refs else 0, max(refs) if refs else 0, len(refs), s))
print('# first_ref  last_ref  nrefs  __FILE__ string (headers are referenced from many objs)')
for r in sorted(rows):
    print('%08x %08x %4d  %s' % r)
