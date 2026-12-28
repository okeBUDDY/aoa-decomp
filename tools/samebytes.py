#!/usr/bin/env python3
"""How many bytes of the linked exe (tools/link.py) equal the original's at the same place.

usage: tools/samebytes.py [-l]      -l lists the places that differ: address, what lies there in our exe, original bytes | ours
Ends with 0 only if the files are identical. Clean-up code of exception frames has no name in the map; it shows as an offset to the last import of MFC42."""
import hashlib, os, sys
import pefile
from version import ROOT
sys.path.insert(0, os.path.join(ROOT, 'tools'))
import exediff

GAP = 16        # differing bytes closer than this are listed as one place
WIDTH = 24      # bytes shown per place


def same(x, y):
    return sum(i == j for i, j in zip(x, y))


def places(a, b):
    """[(first, last + 1)] of the stretches that differ"""
    out = []
    for i, (x, y) in enumerate(zip(a, b)):
        if x == y: continue
        if out and i - out[-1][1] <= GAP: out[-1][1] = i + 1
        else: out.append([i, i + 1])
    return out


def show(orig, ours):
    link = os.path.join(ROOT, 'build', 'link', 'AoAClient')
    exe = exediff.Exe(link + '.exe'); names = exediff.Map(link + '.map')
    for first, last in places(orig, ours):
        what = 'header +%x' % first
        if first >= exe.pe.OPTIONAL_HEADER.SizeOfHeaders:
            at = exe.pe.get_rva_from_offset(first) + exe.base; start = names.item(at)[0]
            what = '%06x %s+%x (%s)' % (at, names.at[start][0][0], at - start, names.at[start][0][1])
        low = first & ~3; high = min((last + 3) & ~3, low + WIDTH)
        print('%4d  %s\n        %s | %s' % (last - first, what, orig[low:high].hex(), ours[low:high].hex()))


def main():
    path = os.path.join(ROOT, 'build', 'link', 'AoAClient.exe')
    if not os.path.exists(path): sys.exit('no build/link/AoAClient.exe: the last tools/link.py failed or never ran')
    made = os.path.getmtime(path)
    newer = [f for d, _, fs in os.walk(os.path.join(ROOT, 'src'), followlinks=True) for f in fs if os.path.getmtime(os.path.join(d, f)) > made]
    if newer: sys.exit('build/link/AoAClient.exe is older than %d files of src/, such as %s: run tools/link.py' % (len(newer), newer[0]))
    ours = open(path, 'rb').read()
    orig = open(os.path.join(ROOT, 'orig', 'AoAClient.exe'), 'rb').read()
    rows = [('file', orig, ours)]
    pes = [pefile.PE(data=d, fast_load=True) for d in (orig, ours)]
    size = pes[0].OPTIONAL_HEADER.SizeOfHeaders
    rows.append(('headers', orig[:size], ours[:size]))
    for a, b in zip(pes[0].sections, pes[1].sections):
        rows.append((a.Name.rstrip(b'\0').decode(), a.get_data(), b.get_data()))
    for name, a, b in rows:
        n = max(len(a), len(b))
        k = same(a, b)
        print('%-8s %8d of %8d bytes equal (%.2f%%), %d differ' % (name, k, n, 100.0 * k / n, n - k))
    if '-l' in sys.argv: show(orig, ours)
    print('IDENTICAL' if orig == ours else 'NOT IDENTICAL', 'sha256', hashlib.sha256(ours).hexdigest())
    return orig != ours


if __name__ == '__main__':
    sys.exit(main())
