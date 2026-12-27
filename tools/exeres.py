#!/usr/bin/env python3
"""Take the resources out of the original exe and write them as a .res file for the linker.
usage: exeres.py EXE OUT.res      (the output belongs in build/, never in the repo)"""
import struct, sys
import pefile

def ident(e):
    """type or name field of a resource header: a number or a wide string"""
    if e.name is None: return struct.pack('<HH', 0xffff, e.id)
    return e.name.string.decode('utf-8').encode('utf-16-le') + b'\0\0'

def header(kind, name, size, mem, lang):
    ids = kind + name
    ids += b'\0' * (-len(ids) % 4)
    return struct.pack('<II', size, 8 + len(ids) + 16) + ids + struct.pack('<IHHII', 0, mem, lang, 0, 0)

def main(exe, out):
    pe = pefile.PE(exe, fast_load=True)
    pe.parse_data_directories([pefile.DIRECTORY_ENTRY['IMAGE_DIRECTORY_ENTRY_RESOURCE']])
    items = []
    for t in pe.DIRECTORY_ENTRY_RESOURCE.entries:
        for n in t.directory.entries:
            for l in n.directory.entries:
                d = l.data.struct
                items.append((d.OffsetToData, ident(t), ident(n), l.id, pe.get_data(d.OffsetToData, d.Size)))
    items.sort(key=lambda i: i[0])      # the order of the data in the exe
    blob = header(b'\xff\xff\0\0', b'\xff\xff\0\0', 0, 0, 0)
    for _, kind, name, lang, data in items:
        blob += header(kind, name, len(data), 0x30, lang) + data + b'\0' * (-len(data) % 4)
    with open(out, 'wb') as f: f.write(blob)
    print('%d resources, %d bytes' % (len(items), len(blob)))

if __name__ == '__main__':
    if len(sys.argv) != 3: sys.exit(__doc__)
    main(sys.argv[1], sys.argv[2])
