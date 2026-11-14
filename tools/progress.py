#!/usr/bin/env python3
"""Overall decomp progress: matched functions and bytes against all game code.

Game code is every function in docs/versions/2.8.0/functions.txt inside 0x401000-0x56dcc0
(the game objs; the Xaudio SDK starts at 0x56dcc0, the CRT follows it, and MFC
is a DLL). The matched set is read from a check.py log (lines starting "OK").

usage: tools/progress.py [check.log]     (default: build/check_full.log)
       tools/check.py | tee build/check_full.log; tools/progress.py
"""
import sys, os, re

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
GAME_LO, GAME_HI = 0x401000, 0x56dcc0


def main():
    log = sys.argv[1] if len(sys.argv) > 1 else os.path.join(ROOT, 'build', 'check_full.log')
    game = {}
    for l in open(os.path.join(ROOT, 'docs', 'versions', '2.8.0', 'functions.txt')):
        p = l.split()
        if len(p) >= 2:
            a = int(p[0], 16)
            if GAME_LO <= a < GAME_HI:
                game[a] = int(p[1], 16)
    total_bytes = sum(game.values())
    ok = {}
    written = set()
    for l in open(log):
        m = re.match(r'(OK  |FAIL|NONE|ERR )\s*([0-9a-f]{8})\s+(\d+)', l)
        if not m:
            continue
        a = int(m.group(2), 16)
        written.add(a)
        if m.group(1) == 'OK  ':
            # size from the original's function table, so folded/ICF copies count once
            ok[a] = game.get(a, int(m.group(3)))
    ok_bytes = sum(ok.values())
    print('%d/%d written functions match; %d of %d game functions (%.1f%%), '
          '%d of %d game code bytes (%.1f%%)' % (
              len(ok), len(written), len(ok), len(game), 100.0 * len(ok) / len(game),
              ok_bytes, total_bytes, 100.0 * ok_bytes / total_bytes))


if __name__ == '__main__':
    main()
