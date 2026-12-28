#!/usr/bin/env python3
"""Do the calls and virtual tables of our linked exe lead to the same functions as the original's?

usage: tools/callcheck.py [-v]      -v: also what is explained by functions that the linker names only once
Needs build/link/AoAClient.exe with its .map (tools/link.py) and build/check_full.log (tools/checkall.sh).

tools/check.py compares a function's bytes and masks the addresses in it, so a call of another function counts as equal.
Here every call of a matching function, every address of a function that it stores or passes on, and every entry of a virtual table that a matching function names, gives a pair
(target in the original, target in ours). A target that has two partners is a call of the wrong function, or an equal
function that only one of the two exes joined, because in the other one the code differs. Two functions of ours with the
same bytes count as one: which of several equal functions the linker joins depends on all others (tools/linkorder.py)."""
import bisect, os, re, struct, sys
from collections import defaultdict
import pefile
import version

IMAGE = 0x400000
CALLS = (0xE8, 0xE9)                               # call and jmp with a relative address
VTABLE_ENTRIES = 80


def load(path):
    pe = pefile.PE(path, fast_load=True)
    sections = {s.Name.rstrip(b'\0').decode(): (IMAGE + s.VirtualAddress, IMAGE + s.VirtualAddress + s.Misc_VirtualSize) for s in pe.sections}
    return pe.get_memory_mapped_image(), sections


def dword(image, address): return struct.unpack_from('<I', image, address - IMAGE)[0]


def read_map(path):
    names, addresses = {}, {}
    for line in open(path, errors='replace'):
        m = re.match(r' (000\d):([0-9a-f]{8})\s+(\S+)\s+([0-9a-f]{8})\s', line)
        if m:
            names.setdefault(int(m[4], 16), m[3])
            addresses.setdefault(m[3], int(m[4], 16))
    return names, addresses


def matching(log, addresses):
    """[(address in ours, address in the original, size, symbol)]; symbols that several functions have ($E..) tell nothing"""
    found = defaultdict(set)
    names = {}
    for line in open(log, errors='replace'):
        m = re.match(r'(OK|FAIL)\s+([0-9a-f]{8})\s+(\d+)\s+(?:(\d+)\s+)?(\S+)\s+\[(\S+)\]', line)
        if not m: continue
        names.setdefault(int(m[2], 16), m[5])
        if m[1] == 'OK' and m[5] in addresses: found[m[5]].add((int(m[2], 16), int(m[3])))
    return [(addresses[n], *next(iter(f)), n) for n, f in found.items() if len(f) == 1], names


def main():
    root = version.ROOT if hasattr(version, 'ROOT') else '.'
    original, sections = load(os.path.join(root, 'orig', 'AoAClient.exe'))
    ours, our_sections = load(os.path.join(root, 'build', 'link', 'AoAClient.exe'))
    our_names, addresses = read_map(os.path.join(root, 'build', 'link', 'AoAClient.map'))
    functions, names = matching(os.path.join(root, 'build', 'check_full.log'), addresses)
    text, rdata = sections['.text'], sections['.rdata']
    our_text, our_rdata = our_sections['.text'], our_sections['.rdata']
    inside = lambda a, s: s[0] <= a < s[1]
    pairs, tables = defaultdict(list), {}
    for start, address, size, name in functions:
        for at in range(size - 4):
            a, b = address + at, start + at
            if original[a - IMAGE] == ours[b - IMAGE] and original[a - IMAGE] in CALLS:
                ends = a + 5 + struct.unpack_from('<i', original, a - IMAGE + 1)[0], b + 5 + struct.unpack_from('<i', ours, b - IMAGE + 1)[0]
                if inside(ends[0], text) and inside(ends[1], our_text) and not start <= ends[1] < start + size: pairs[ends].append('%s+%X' % (name, at))
            x, y = dword(original, a), dword(ours, b)
            if inside(x, rdata) and inside(y, our_rdata): tables[x, y] = name
            elif inside(x, text) and inside(y, our_text) and y in our_names and not start <= y < start + size: pairs[x, y].append('%s+%X, address' % (name, at))
    for (x, y), name in tables.items():
        if not our_names.get(y, '').startswith('??_7'): continue
        for k in range(VTABLE_ENTRIES):
            ends = dword(original, x + 4 * k), dword(ours, y + 4 * k)
            if k and y + 4 * k in our_names or not (inside(ends[0], text) and inside(ends[1], our_text)): break
            pairs[ends].append('%s[%d]' % (our_names[y], k))
    starts = sorted(our_names)

    def code(address):
        end = starts[min(bisect.bisect_right(starts, address), len(starts) - 1)]
        return ours[address - IMAGE:end - IMAGE].rstrip(b'\x90')

    count = sum(len(p) for p in pairs.values())
    bad = 0
    partners = defaultdict(set), defaultdict(set)
    for o, u in pairs: partners[0][o].add(u); partners[1][u].add(o)
    for (o, u), places in sorted(pairs.items()):
        usual = max(((len(pairs[o, x]), x) for x in partners[0][o]))[1]
        back = max(((len(pairs[x, u]), x) for x in partners[1][u]))[1]
        if usual == u and back == o or o not in names: continue
        if usual != u and code(usual) == code(u): continue
        bad += len(places)
        print('%X %s\n    ours goes to %s, elsewhere to %s' % (o, names.get(o, '(no function of ours)'), our_names.get(u, hex(u)), our_names.get(usual, hex(usual)) if usual != u else names.get(back, hex(back))))
        for p in places[:None if '-v' in sys.argv else 4]: print('    in', p)
    print('%d calls, stored addresses and table entries compared, %d lead to another function' % (count, bad))


if __name__ == '__main__': main()
