#!/usr/bin/env python3
"""List the functions that check.py calls matching and reccmp calls different.

check.py masks the operands that the linker fills in, so a function can match and still call or name the wrong thing. While
the exe of a build isn't identical, each line here is a function to look at. Those behind "nameless" differ only in an
address that has no name in one of the exes, which mostly means that reccmp lacks a mark.
usage: tools/reccmp_doubts.py       (after tools/checkall.sh and tools/reccmp_build.py of the same build)"""
import os, re, sys
from version import ROOT

def main():
    with open(os.path.join(ROOT, 'build', 'check_full.log'), errors='replace') as f:
        matched = {int(m[1], 16) for m in re.finditer(r'^OK\s+([0-9a-f]{8})', f.read(), re.M)}
    with open(os.path.join(ROOT, 'build', 'reccmp', 'different.txt')) as f:
        rows = [l.rstrip() for l in f if int(l.split()[0], 16) in matched and '[library]' not in l]
    nameless = [l for l in rows if re.search(r'\$E|<OFFSET', l.split(']  ')[-1])]
    print('%d functions match in check.py but not in reccmp, %d of them only through a nameless address' % (len(rows), len(nameless)))
    print('\n'.join(l for l in rows if l not in nameless))
    print('nameless:'); print('\n'.join(nameless))

if __name__ == '__main__': sys.exit(main())
