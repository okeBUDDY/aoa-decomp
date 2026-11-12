#!/usr/bin/env python3
"""Write an AoAClient 2.8.0 player login file (<name>\\<name>_.lgn), format v13.

See docs/AUTOLOGIN.md. Optionally also writes notify_state.dat, which points
the client at a station server IP and turns autologin on for the next start.
"""
import argparse, os, socket, struct

MAGIC = 0x7058da7a
VERSION = 0x0001000D
CSTR_TAG = 0x05765768


def cstr(s):
    b = s.encode('latin-1')
    return struct.pack('<II', CSTR_TAG, len(b)) + b + b'\0'


def build(name, password, email, build_no=0, flags=0x22fb):
    out = struct.pack('<III', MAGIC, VERSION, 2) + struct.pack('<II', 8, build_no)
    out += cstr(name) + cstr(password) + cstr(email)
    out += cstr('') + cstr('') + cstr('')
    out += struct.pack('<I', flags)
    out += cstr('Ym Khtat') + cstr('Primary') + cstr('1024x768')   # +0x8c, +0x80, +0x74
    out += struct.pack('<IIII', 0, 0, 0, 0)               # +0x18..+0x24
    out += struct.pack('<f', 0.5)                         # +0x28
    out += struct.pack('<I', 0)                           # 64-byte records
    out += struct.pack('<I', 0)                           # 8-byte records
    out += cstr('')                                       # +0x98
    out += struct.pack('<f', 0.5)                         # +0xb4
    out += struct.pack('<I', 0)                           # +0xb8
    return out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('name')
    ap.add_argument('password')
    ap.add_argument('email')
    ap.add_argument('--out', default='.', help='client directory (default .)')
    ap.add_argument('--path', help='exact output file (e.g. a drive-root _.lgn)')
    ap.add_argument('--build', type=int, default=0)
    ap.add_argument('--flags', type=lambda x: int(x, 0), default=0x22fb)
    ap.add_argument('--notify', metavar='IP',
                    help='also write notify_state.dat for this station IP')
    a = ap.parse_args()

    path = a.path or os.path.join(a.out, a.name, a.name + '_.lgn')
    os.makedirs(os.path.dirname(path) or '.', exist_ok=True)
    with open(path, 'wb') as f:
        f.write(build(a.name, a.password, a.email, a.build, a.flags))
    print('wrote', path)

    if a.notify:
        ip = struct.unpack('<i', socket.inet_aton(a.notify))[0]
        npath = os.path.join(a.out, 'notify_state.dat')
        with open(npath, 'w') as f:
            f.write('%d %d 0 0 0 0\n' % (ip, -20001))
        print('wrote', npath)


if __name__ == '__main__':
    main()
