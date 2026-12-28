#!/usr/bin/env python3
"""Take the pictures and the data of controls out of the original exe, as the files that src/AoAClientCode/AoAClient.rc names.
usage: exeres.py EXE FOLDER      (they are files of the game: the folder belongs in build/, never in the repo)
    icon.ico, cursor102.cur, bitmap123.bmp     by the number of the resource
    dlginit128.bin                             what the controls of dialog 128 start with, among it the skins of the windows"""
import os, struct, sys
import pefile

CURSOR, BITMAP, ICON, GROUP_CURSOR, GROUP_ICON, DLGINIT = 1, 2, 3, 12, 14, 240
FILE_HEADER = 14        # of a .bmp

def resources(exe):
    """{(type, number or name): bytes}"""
    pe = pefile.PE(exe, fast_load=True)
    pe.parse_data_directories([pefile.DIRECTORY_ENTRY['IMAGE_DIRECTORY_ENTRY_RESOURCE']])
    return {(t.id, str(n.name) if n.name else n.id): pe.get_data(l.data.struct.OffsetToData, l.data.struct.Size)
            for t in pe.DIRECTORY_ENTRY_RESOURCE.entries for n in t.directory.entries for l in n.directory.entries}

def picture_file(group, parts, cursor):
    """the .ico or .cur of a group resource. In the exe each picture is a resource of its own, and a cursor has its hot spot in front"""
    kind, count = struct.unpack_from('<2xHH', group)
    head, data = struct.pack('<HHH', 0, kind, count), b''
    for i in range(count):
        width, height, planes, bits, size, number = struct.unpack_from('<HHHHIH', group, 6 + 14 * i)
        part = parts[CURSOR if cursor else ICON, number]
        if cursor: sizes, spot, part = struct.pack('<BBBB', width, height // 2, 0, 0), part[:4], part[4:]
        else: sizes, spot = struct.pack('<HH', width, height), struct.pack('<HH', planes, bits)
        head += sizes + spot + struct.pack('<II', len(part), 6 + 16 * count + len(data))
        data += part
    return head + data

def bitmap_file(data):
    """the .bmp of a bitmap resource, which lacks only the header in front"""
    header, bits, colors = struct.unpack_from('<I10xH16xI', data)
    if bits <= 8: colors = colors or 1 << bits
    return b'BM' + struct.pack('<IHHI', FILE_HEADER + len(data), 0, 0, FILE_HEADER + header + 4 * colors) + data

def main(exe, folder):
    os.makedirs(folder, exist_ok=True)
    all_of = resources(exe)
    for (kind, name), data in all_of.items():
        if kind == GROUP_ICON: file, data = 'icon.ico', picture_file(data, all_of, False)
        elif kind == GROUP_CURSOR: file, data = 'cursor%d.cur' % name, picture_file(data, all_of, True)
        elif kind == BITMAP: file, data = 'bitmap%d.bmp' % name, bitmap_file(data)
        elif kind == DLGINIT: file = 'dlginit%d.bin' % name
        else: continue
        with open(os.path.join(folder, file), 'wb') as f: f.write(data)

if __name__ == '__main__':
    if len(sys.argv) != 3: sys.exit(__doc__)
    main(sys.argv[1], sys.argv[2])
