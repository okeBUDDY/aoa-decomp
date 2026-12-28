#!/usr/bin/env python3
"""Write an AoAClient player login file (<name>\\<name>_.lgn), format v13, for
any of the builds 2.8.0 to 2.11.1.

See docs/AUTOLOGIN.md. Optionally also writes notify_state.dat, which points
the client at a station server IP and turns autologin on for the next start.
"""
import argparse, os, socket, struct

MAGIC = 0x7058DA7A
VERSION = 0x0001000D
CSTR_TAG = 0x05765768


def cstr(s):
    b = s.encode('latin-1')
    return struct.pack('<II', CSTR_TAG, len(b)) + b + b'\0'


def game_version(s):
    """'2.11.1' as (2, 11, 1)"""
    major, minor, build_no = map(int, s.split('.'))
    return major, minor, build_no


def build(name, password, email, version=(2, 8, 0), flags=0x22FB):
    out = struct.pack('<II', MAGIC, VERSION) + struct.pack('<III', *version)
    out += cstr(name) + cstr(password) + cstr(email)
    out += cstr('') + cstr('') + cstr('')
    out += struct.pack('<I', flags)
    out += cstr('Ym Khtat') + cstr('Primary') + cstr('1024x768')   # +0x8C, +0x80, +0x74
    out += struct.pack('<IIII', 0, 0, 0, 0)               # +0x18..+0x24
    out += struct.pack('<f', 0.5)                         # +0x28
    out += struct.pack('<I', 0)                           # 64-byte records
    out += struct.pack('<I', 0)                           # 8-byte records
    out += cstr('')                                       # +0x98
    out += struct.pack('<f', 0.5)                         # +0xB4
    out += struct.pack('<I', 0)                           # +0xB8
    return out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('name')
    ap.add_argument('password')
    ap.add_argument('email')
    ap.add_argument('--out', default='.', help='client directory (default .)')
    ap.add_argument('--path', help='exact output file (e.g. a drive-root _.lgn)')
    ap.add_argument('--version', type=game_version, default='2.8.0',
                    help='the build that will read the file (default 2.8.0)')
    ap.add_argument('--flags', type=lambda x: int(x, 0), default=0x22FB)
    ap.add_argument('--notify', metavar='IP',
                    help='also write notify_state.dat for this station IP')
    a = ap.parse_args()

    path = a.path or os.path.join(a.out, a.name, a.name + '_.lgn')
    os.makedirs(os.path.dirname(path) or '.', exist_ok=True)
    with open(path, 'wb') as f:
        f.write(build(a.name, a.password, a.email, a.version, a.flags))
    print('wrote', path)

    if a.notify:
        ip = struct.unpack('<i', socket.inet_aton(a.notify))[0]
        npath = os.path.join(a.out, 'notify_state.dat')
        with open(npath, 'w') as f:
            f.write('%d %d 0 0 0 0\n' % (ip, -20001))
        print('wrote', npath)


if __name__ == '__main__':
    main()
