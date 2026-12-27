#!/usr/bin/env python3
"""Link all our objects into build/link/AoAClient.exe with the VC6 SP4 linker, as the original was.

usage: tools/link.py [--strict]
Objects are taken from build/obj and compiled where they are missing or old. The order of the objects is tools/link_order.txt.
The resources come out of orig/AoAClient.exe and xaudio.lib out of the folder library
beside the clone (or LIBRARY=...). Nothing of that goes into the repo.
Without --strict the linker writes an exe even if symbols are missing (/FORCE).
Prints the missing and the doubled symbols; the full output is build/link/link.log."""
import os, re, shutil, subprocess, sys, zipfile
from collections import defaultdict
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import check, exeres, mslink

ROOT = check.ROOT
OUT = os.path.join(ROOT, 'build', 'link')
LIBRARY = os.environ.get('LIBRARY') or os.path.join(os.path.dirname(os.path.dirname(os.path.dirname(os.path.realpath(__file__)))), 'library')
XAUDIO = ('toolchain/xaudio/xasdk328c.zip', 'xasdk-3.2.8c/lib/static/mt/xaudio.lib')
OPTIONS = ['/nologo', '/subsystem:windows', '/machine:I386', '/incremental:no', '/release', '/opt:ref', '/opt:icf',
           '/nodefaultlib:libc', '/nodefaultlib:libcmt']
# further libraries come from the /DEFAULTLIB entries in the objects
LIBS = ['urlmon.lib', 'build/link/UtilCode.lib', 'winmm.lib', 'build/link/xaudio.lib']

def tool(name, args):
    """run a tool of the toolchain; the one next to cl, since plain "link" may be the one of coreutils"""
    exe = [os.path.join(os.path.dirname(shutil.which('cl')), name)]
    if name == 'link':      # with Microsoft's qsort instead of Wine's; env.sh sets the path to the linker's dlls
        exe = ['bash', '-c', '. "$0/env.sh"; exec wine "$@"', os.path.dirname(os.path.dirname(exe[0])), mslink.build()]
    rsp = os.path.join(OUT, name + '.rsp')
    with open(rsp, 'w') as f: f.writelines((a if a[0] == '/' else a.replace('/', '\\')) + '\n' for a in args)
    return subprocess.run([*exe, '@build/link/%s.rsp' % name], capture_output=True, text=True, errors='replace').stdout

def objects():
    """the objects in link order, compiled if needed: (those of the exe, those of UtilCode.lib)"""
    lines = [l.strip() for l in open(os.path.join(ROOT, 'tools', 'link_order.txt'))]
    lines = [l for l in lines if l and l[0] != '#']
    names = [l for l in lines if l[0] != '[']
    have = {os.path.relpath(os.path.join(d, f), os.path.join(ROOT, 'src'))
            for d, _, fs in os.walk(os.path.join(ROOT, 'src')) for f in fs if re.search(r'\.c(pp)?$', f)}
    if have != set(names):
        sys.exit('link_order.txt: missing %s, too many %s' % (sorted(have - set(names)), sorted(set(names) - have)))
    compiled = dict(zip(names, check.for_all(lambda n: check.compile_src(os.path.join(ROOT, 'src', n)), names)))
    parts = ([], []); now = parts[0]
    for n in lines:
        if n == '[UtilCode.lib]': now = parts[1]; continue
        obj, err = compiled[n]
        if not obj: sys.exit('COMPILE ERROR %s\n%s' % (n, err))
        now.append(os.path.relpath(obj, ROOT))
    return parts

def main():
    os.chdir(ROOT); os.makedirs(OUT, exist_ok=True)
    os.environ.pop('TMPDIR', None)      # Wine 9 crashes if it is set
    objs, util = objects()
    exeres.main(check.EXE, os.path.join(OUT, 'AoAClient.res'))
    xaudio = os.path.join(OUT, 'xaudio.lib')
    if not os.path.exists(xaudio):
        with zipfile.ZipFile(os.path.join(LIBRARY, XAUDIO[0])) as z, open(xaudio, 'wb') as f: f.write(z.read(XAUDIO[1]))
    exe = os.path.join(OUT, 'AoAClient.exe')
    if os.path.exists(exe): os.remove(exe)
    opts = OPTIONS + ['/map:build\\link\\AoAClient.map', '/out:build\\link\\AoAClient.exe']
    if '--strict' not in sys.argv: opts.append('/force')
    if os.path.exists(os.path.join(OUT, 'UtilCode.lib')): os.remove(os.path.join(OUT, 'UtilCode.lib'))
    log = tool('lib', ['/nologo', '/out:build\\link\\UtilCode.lib'] + util)
    log += tool('link', opts + objs + LIBS + ['build/link/AoAClient.res'])
    with open(os.path.join(OUT, 'link.log'), 'w') as f: f.write(log)
    missing, double, other = defaultdict(list), defaultdict(list), []
    for l in log.splitlines():
        m = re.match(r'(.*?) : error LNK2001: unresolved external symbol (.*)', l)
        if m: missing[m[2]].append(m[1]); continue
        m = re.match(r'(.*?) : (?:error|warning) LNK(?:2005|4006): (.*) already defined in (.*?)(?:; second.*)?$', l)
        if m: double[m[2]].append((m[3], m[1])); continue
        if 'LNK' in l: other.append(l)
    print('%d missing symbols' % len(missing))
    for s, who in sorted(missing.items()): print('  %s  <- %s' % (s, ', '.join(who)))
    print('%d symbols defined more than once' % len(double))
    for s, who in sorted(double.items()): print('  %s  %s' % (s, ', '.join([who[0][0]] + [w[1] for w in who])))
    for l in other: print(l)
    ok = os.path.exists(exe)
    print('%s' % ('%s, %d bytes' % (os.path.relpath(exe, ROOT), os.path.getsize(exe)) if ok else 'NOT LINKED'))
    return 0 if ok and not missing and not double else 1

if __name__ == '__main__':
    sys.exit(main())
