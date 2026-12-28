#!/usr/bin/env python3
"""Overall decomp progress: matched functions and bytes against all game code.

Game code is every function in docs/functions.txt inside the ranges of
tools/version.py (0x401000-0x56dcc0 in 2.8.0: the game objs; the Xaudio SDK starts at 0x56dcc0, the CRT follows it, and MFC
is a DLL). A function's size runs to the next function's start, without the
padding and without an import's thunk, so its jump tables count too. The sizes in docs/functions.txt are
Ghidra's; they leave out tables and stop early in some functions. The matched set is read from a check.py log (lines starting "OK").

usage: tools/progress.py [check.log]     (default: build/check_full.log)
       tools/check.py | tee build/check_full.log; tools/progress.py
"""
import sys, os, re

from version import ROOT
sys.path.insert(0, os.path.join(ROOT, 'tools'))
import check, objdiff, version

IMPORT_THUNK = version.BUILD.thunk


def main():
    log = sys.argv[1] if len(sys.argv) > 1 else os.path.join(ROOT, 'build', 'check_full.log')
    game = {}
    for l in open(os.path.join(ROOT, 'docs', 'functions.txt')):
        p = l.split()
        if len(p) >= 2:
            a = int(p[0], 16)
            if version.BUILD.holds(a):
                game[a] = int(p[1], 16)
    lines = [m.groups() for m in (re.match(r'(OK  |FAIL|NONE|ERR )\s*([0-9a-f]{8})\s+(\d+)', l) for l in open(log)) if m]
    for _, address, size in lines:      # Ghidra's list lacks a few small ones
        a = int(address, 16)
        if version.BUILD.holds(a): game.setdefault(a, int(size))
    img, base = objdiff.exe_image(check.EXE)
    starts = sorted(game)
    for a, end in zip(starts, starts[1:] + [0]):
        end = min(e for e in [end, *(last for _, last in version.BUILD.ranges)] if e > a)
        code = img[a - base:end - base].rstrip(b'\x90\xcc')
        # the linker put the thunk of one import between two game functions (0x568890)
        if a < IMPORT_THUNK < end and code[IMPORT_THUNK - a:][:2] == b'\xff\x25':
            code = code[:IMPORT_THUNK - a].rstrip(b'\x90\xcc')
        game[a] = len(code) if len(code) != 6 or code[:2] != b'\xff\x25' else 0     # nothing but such a thunk
    game = {a: size for a, size in game.items() if size}
    total_bytes = sum(game.values())
    ok = {}
    written = set()
    for result, address, size in lines:
        a = int(address, 16)
        written.add(a)
        if result == 'OK  ':
            # never more than what was compared (that size is rounded up to 16)
            ok[a] = min(game.get(a, 0), int(size))
    ok_bytes = sum(ok.values())
    print('%d/%d written functions match; %d of %d game functions (%.1f%%), '
          '%d of %d game code bytes (%.1f%%)' % (
              len(ok), len(written), len(ok), len(game), 100.0 * len(ok) / len(game),
              ok_bytes, total_bytes, 100.0 * ok_bytes / total_bytes))


if __name__ == '__main__':
    main()
