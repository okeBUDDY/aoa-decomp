#!/usr/bin/env python3
"""List the functions of another build: Ghidra's list, and those that the pairing with 2.8.0 found and Ghidra missed.

usage: tools/versionfuncs.py 2.8.2 GHIDRA_LIST     (lines "address size name", sizes in hexadecimal)
writes docs/versions/2.8.2/functions.txt. A size runs to the next function, without the padding."""
import bisect, os, sys
import pefile
import version

def main():
    build, listed = sys.argv[1:3]
    folder = os.path.join(version.TOP, 'docs', 'versions', build)
    pe = pefile.PE(os.path.join(version.TOP, 'build', 'v' + build, 'orig', 'AoAClient.exe'), fast_load=True)
    text = pe.sections[0]; start = pe.OPTIONAL_HEADER.ImageBase + text.VirtualAddress; code = text.get_data()
    rows = {}
    for l in open(listed):
        address, size, name = l.split(None, 2); rows[int(address, 16)] = int(size, 16), name.strip()
    paired = {int(l.split()[1], 16) for l in open(os.path.join(folder, 'addresses.txt')) if l[0] != '#'}
    starts = sorted(set(rows) | paired)
    missing = len(paired - set(rows))
    for a in paired - set(rows):
        i = bisect.bisect_right(starts, a); end = starts[i] if i < len(starts) else a + 16
        rows[a] = len(code[a - start:end - start].rstrip(b'\x90\xcc')), 'FUN_%08x' % a
    with open(os.path.join(folder, 'functions.txt'), 'w') as f:
        for a in starts: f.write('%08x %6x %s\n' % (a, *rows[a]))
    print('%d functions, %d of them not in the given list' % (len(starts), missing))

if __name__ == '__main__': main()
