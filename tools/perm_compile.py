#!/usr/bin/env python3
"""decomp-permuter compile step: VC6-compile a candidate and emit the function as ELF.

usage: perm_compile.py CANDIDATE.c OUT.o SRC_REL_PATH SYMBOL
The candidate (C++ despite the .c name) is compiled in place of SRC_REL_PATH with
that file's FLAGS and include paths, then SYMBOL's bytes are normalised
(tools/perm_norm.py) and written to OUT.o.
"""
import sys, os, shutil, subprocess, tempfile
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, 'tools'))
import perm_norm
from check import file_flags

def main():
    cand, out_o, rel, symbol = sys.argv[1:5]
    src = os.path.join(ROOT, rel)
    tmproot = os.path.join(ROOT, 'build', 'perm_tmp')
    os.makedirs(tmproot, exist_ok=True)
    d = tempfile.mkdtemp(dir=tmproot)
    try:
        cpp = os.path.join(d, os.path.basename(src))
        shutil.copy(cand, cpp)
        obj = os.path.join(d, 'out.obj')
        inc = ['/I' + os.path.join(ROOT, 'orig', 'xaudio'), '/I' + os.path.join(ROOT, 'src'), '/I' + os.path.dirname(src), '/I' + os.path.join(ROOT, 'orig'),
               '/I' + os.path.join(ROOT, 'tools', 'stlnames')]
        r = subprocess.run(['cl'] + file_flags(src) + inc + ['/Fo' + obj, os.path.relpath(cpp, ROOT)],
                           cwd=ROOT, capture_output=True, text=True, errors='replace')
        if r.returncode != 0 or not os.path.exists(obj):
            sys.stderr.write(r.stdout + r.stderr)
            return 1
        perm_norm.write_elf(perm_norm.obj_code(obj, symbol), out_o)
        return 0
    finally:
        shutil.rmtree(d, ignore_errors=True)

if __name__ == '__main__':
    sys.exit(main())
