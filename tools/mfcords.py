#!/usr/bin/env python3
"""Dump ordinal -> decorated name from an import library (e.g. MFC42.LIB).
Usage: mfcords.py LIB [ORDINAL...]"""
import sys, struct

def ordinals(path):
    data = open(path, 'rb').read()
    pos, out = 8, {}
    while pos + 60 <= len(data):
        size = int(data[pos + 48:pos + 58].decode().strip() or 0)
        body = data[pos + 60:pos + 60 + size]
        if len(body) >= 20 and body[:4] == b'\0\0\xff\xff':
            ordhint, typ = struct.unpack_from('<HH', body, 16)
            name = body[20:].split(b'\0')[0].decode('latin1')
            if (typ >> 2) & 7 == 0:          # import by ordinal
                out[ordhint] = name
        pos += 60 + size + (size & 1)
    return out

if __name__ == '__main__':
    if len(sys.argv) < 2: sys.exit(__doc__)
    m = ordinals(sys.argv[1])
    if len(sys.argv) > 2:
        for o in sys.argv[2:]:
            print(o, m.get(int(o), '?'))
    else:
        for o in sorted(m):
            print(o, m[o])

def thunk_names(exe, lib):
    """Map each MFC42 import thunk (jmp [iat]) address in the exe to its name."""
    import pefile
    pe = pefile.PE(exe); base = pe.OPTIONAL_HEADER.ImageBase
    m = ordinals(lib)
    iat = {}
    for e in pe.DIRECTORY_ENTRY_IMPORT:
        for i in e.imports:
            iat[i.address] = m.get(i.ordinal, '?') if i.ordinal else (i.name or b'').decode()
    text = [s for s in pe.sections if s.Name.startswith(b'.text')][0]
    data = text.get_data(); va = base + text.VirtualAddress
    out = {}
    for off in range(0, len(data) - 6):
        if data[off] == 0xff and data[off + 1] == 0x25:
            t = struct.unpack_from('<I', data, off + 2)[0]
            if t in iat and va + off >= 0x583f00:
                out[va + off] = iat[t]
    return out
