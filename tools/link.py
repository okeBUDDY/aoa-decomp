#!/usr/bin/env python3
"""Link all our objects into build/link/AoAClient.exe with the VC6 SP4 linker, as the original was.

usage: tools/link.py [--strict] [--plain]
Objects are taken from build/obj and compiled where they are missing or old. The order of the objects is tools/link_order.txt (2.9.2: docs/versions/2.9.2/link_order.txt).
The resources come out of orig/AoAClient.exe and xaudio.lib out of the folder library
beside the clone (or LIBRARY=...). Nothing of that goes into the repo.
The functions, those of the libraries too, are put in the original's order (tools/linkorder.py) if build/check_full.log is there, unless --plain is given.
Without --strict the linker writes an exe even if symbols are missing (/FORCE).
The exe gets the original's build time, so two links of the same objects are equal byte for byte.
Prints the missing and the doubled symbols; the full output is build/link/link.log."""
import array, glob, os, re, shutil, struct, subprocess, sys, zipfile
from collections import defaultdict
import pefile
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import check, exediff, exeres, linkorder, mslink, version

ROOT = check.ROOT
OUT = os.path.join(ROOT, 'build', 'link')
LIBRARY = os.environ.get('LIBRARY') or os.path.join(os.path.dirname(os.path.dirname(os.path.dirname(os.path.realpath(__file__)))), 'library')
XAUDIO = ('toolchain/xaudio/xasdk328c.zip', 'xasdk-3.2.8c/lib/static/mt/xaudio.lib')
OPTIONS = ['/nologo', '/subsystem:windows', '/machine:I386', '/incremental:no', '/release', '/opt:ref', '/opt:icf',
           '/nodefaultlib:libc', '/nodefaultlib:libcmt']
# further libraries come from the /DEFAULTLIB entries in the objects
LIBS = version.libraries()
ALIGN_MASK, ALIGN_4, ALIGN_8 = 0xF00000, 0x300000, 0x400000     # of a section's flags
LATER_GUID_STAMP = 0x1D << 16 | 9178                            # kind of tool and its build

def tool(name, args):
    """run a tool of the toolchain; the one next to cl, since plain "link" may be the one of coreutils"""
    exe = [os.path.join(os.path.dirname(shutil.which('cl')), name)]
    if name == 'link':      # with Microsoft's qsort instead of Wine's; env.sh sets the path to the linker's dlls
        exe = ['bash', '-c', '. "$0/env.sh"; exec wine "$@"', os.path.dirname(os.path.dirname(exe[0])), mslink.build()]
    rsp = os.path.join(OUT, name + '.rsp')
    with open(rsp, 'w') as f: f.writelines((a if a[0] == '/' else a.replace('/', '\\')) + '\n' for a in args)
    return subprocess.run([*exe, '@build/link/%s.rsp' % name], capture_output=True, text=True, errors='replace').stdout

def objects():
    """the objects in link order, compiled if needed: (those of the exe, {library: its objects})"""
    lines, known = version.link_order()
    names = [l for l in lines if l[0] != '[']
    have = {os.path.relpath(os.path.join(d, f), os.path.join(ROOT, 'src'))
            for d, _, fs in os.walk(os.path.join(ROOT, 'src')) for f in fs if re.search(r'\.c(pp)?$', f)}
    if have != known:
        sys.exit('link_order.txt: missing %s, too many %s' % (sorted(have - known), sorted(known - have)))
    compiled = dict(zip(names, check.for_all(lambda n: check.compile_src(os.path.join(ROOT, 'src', n)), names)))
    exe, libs = [], {}; now = exe
    for n in lines:
        if n[0] == '[': now = libs[n[1:-1]] = []; continue
        obj, err = compiled[n]
        if not obj: sys.exit('COMPILE ERROR %s\n%s' % (n, err))
        now.append(os.path.relpath(obj, ROOT))
    return exe, libs

def libraries(libs, folder):
    """put the objects of our own libraries together in build/FOLDER; returns what lib.exe says"""
    log = ''
    for name, objs in libs.items():
        path = os.path.join(ROOT, 'build', folder, name)
        if os.path.exists(path): os.remove(path)
        log += tool('lib', ['/nologo', '/out:build\\%s\\%s' % (folder, name)] + objs)
    return log

def old_import_library(name):
    """make build/link/NAME, the toolchain's import library NAME in the format from before VC6, whose members are whole objects.
    The tool stamp of 2.9.2 counts 29 objects without a compiler's mark more than the newer format gives, and lib.exe marks
    its own, so the marks are cleared."""
    out = os.path.join(OUT, name)
    if os.path.exists(out): return
    with open(next(f for f in glob.glob(os.path.join(os.path.dirname(os.path.dirname(shutil.which('cl'))), 'vc98', 'lib', '*'))
                   if os.path.basename(f).lower() == name), 'rb') as f: data = f.read()
    lines, dll, pos = [], None, 8
    while pos < len(data):
        size = int(data[pos + 48:pos + 58]); body = data[pos + 60:pos + 60 + size]; pos += 60 + size + size % 2
        if body[:4] != b'\0\0\xff\xff': continue        # not a short import entry
        number, kind = struct.unpack_from('<HH', body, 16)
        symbol, dll = [s.decode() for s in body[20:].split(b'\0')[:2]]
        by_name = kind >> 2 & 7                             # 0: the DLL is asked for the ordinal
        lines.append('  %s%s%s\n' % (symbol.lstrip('_'), '' if by_name else ' @%d NONAME' % number, ' DATA' if kind & 3 == 1 else ''))
    with open(os.path.join(OUT, 'old.def'), 'w') as f: f.write('LIBRARY %s\nEXPORTS\n' % dll + ''.join(lines))
    log = tool('lib', ['/nologo', '/machine:I386', '/link50compat', '/def:build\\link\\old.def', '/out:build\\link\\' + name])
    if not os.path.exists(out): sys.exit('lib.exe made no %s: %s' % (name, log))
    with open(out, 'rb') as f: data = f.read()
    with open(out, 'wb') as f: f.write(re.sub(rb'(@comp\.id)....', rb'\1\0\0\0\0', data, flags=re.S))

def later_guid_library(name):
    """make build/link/NAME, a stand-in for the dxguid.lib of a DirectX SDK later than 7, which we don't have. The exe shows what was
    different in its one object: a stamp of compiler 1D build 9178, which 7's lacks, and ids aligned to 4 bytes, not 8. The ids that
    the game takes from it are the same."""
    out = os.path.join(OUT, name)
    if os.path.exists(out): return
    with open(os.path.join(os.path.dirname(os.path.dirname(shutil.which('cl'))), 'dx7sdk', 'lib', name), 'rb') as f: data = f.read()
    pos = 8
    while data[pos:pos + 2] in (b'/ ', b'//'):              # the library's own tables
        size = int(data[pos + 48:pos + 58]); pos += 60 + size + size % 2
    size = int(data[pos + 48:pos + 58]); body = bytearray(data[pos + 60:pos + 60 + size])
    if data[pos + 60 + size + size % 2:]: sys.exit('%s has more than one object' % name)
    sections, symbols, count, option_size = struct.unpack_from('<2xH4xIIH', body)
    for i in range(sections):
        flags = 20 + option_size + 40 * i + 36
        value, = struct.unpack_from('<I', body, flags)
        if value & ALIGN_MASK == ALIGN_8: struct.pack_into('<I', body, flags, value & ~ALIGN_MASK | ALIGN_4)
    end = symbols + 18 * count
    body[end:end] = struct.pack('<8sIhHBB', b'@comp.id', LATER_GUID_STAMP, -1, 0, 3, 0)     # an absolute, static symbol
    struct.pack_into('<I', body, 12, count + 1)
    header = data[pos:pos + 48] + b'%-10d' % len(body) + data[pos + 58:pos + 60]
    with open(out, 'wb') as f: f.write(data[:pos] + header + body + b'\n' * (len(body) % 2))

def stamp(path):
    """give the exe the original's build time (2002-01-03 09:53:12 UTC) and the checksum that goes with it"""
    exe = pefile.PE(check.EXE, fast_load=True)
    data = bytearray(open(path, 'rb').read())
    header = struct.unpack_from('<I', data, 0x3c)[0]
    struct.pack_into('<I', data, header + 8, exe.FILE_HEADER.TimeDateStamp)
    struct.pack_into('<I', data, header + 88, 0)
    total = sum(array.array('H', bytes(data) + b'\0' * (len(data) % 2)))
    while total >> 16: total = (total & 0xffff) + (total >> 16)
    struct.pack_into('<I', data, header + 88, total + len(data))
    with open(path, 'wb') as f: f.write(data)

def in_order(exe, opts, objs, libs, folder='link', libraries_behind=LIBS):
    """link once more, with the functions in the original's order; folder in build/ has the exe and the map of the link without order"""
    log = os.path.join(ROOT, 'build', 'check_full.log'); out = os.path.join(ROOT, 'build', folder); map_file = os.path.join(out, 'AoAClient.map')
    if not os.path.exists(log): print('no build/check_full.log (tools/checkall.sh): functions not put in order'); return True
    funcs = linkorder.functions(log)
    names, more, libs_now, plain = {}, (), libraries_behind, exediff.Map(map_file); copies = os.path.join('build', folder, 'renamed')
    objs = linkorder.rename_statics(objs, funcs, names, copies)
    if len(libs) > 1:       # own libraries behind Xaudio's
        libraries({name: linkorder.rename_statics(members, None, names, copies) for name, members in libs.items()}, folder)
        linkorder.rename_code_sections(os.path.join(OUT, 'xaudio.lib'), os.path.join(OUT, 'xaudioq.lib'))
        libs_now = [l.replace('xaudio.lib', 'xaudioq.lib') for l in libraries_behind]
        more = linkorder.library_lines(log, names, plain)
    linkorder.write_list(os.path.join(out, 'order.txt'), funcs, objs, names, plain, more)
    os.remove(exe)
    said = tool('link', opts + ['/order:@build\\%s\\order.txt' % folder] + objs + libs_now + ['build/link/AoAClient.res'])
    for l in said.splitlines():
        if 'LNK' in l and 'LNK4089' not in l and 'LNK4097' not in l: print(l)      # 4097: a "*object" line and a name, the name counts
    if not os.path.exists(exe): return False
    linkorder.restore_map(map_file, names)
    return True

def main():
    os.chdir(ROOT); os.makedirs(OUT, exist_ok=True)
    os.environ.pop('TMPDIR', None)      # Wine 9 crashes if it is set
    objs, libs = objects()
    exeres.main(check.EXE, os.path.join(OUT, 'AoAClient.res'))
    xaudio = os.path.join(OUT, 'xaudio.lib')
    if not os.path.exists(xaudio):
        with zipfile.ZipFile(os.path.join(LIBRARY, XAUDIO[0])) as z, open(xaudio, 'wb') as f: f.write(z.read(XAUDIO[1]))
    exe = os.path.join(OUT, 'AoAClient.exe')
    if os.path.exists(exe): os.remove(exe)
    opts = OPTIONS + ['/map:build\\link\\AoAClient.map', '/out:build\\link\\AoAClient.exe']
    if '--strict' not in sys.argv: opts.append('/force')
    for name in version.old_libraries(): old_import_library(name); opts.append('/libpath:build\\link')
    if version.later_guid_library(): later_guid_library('dxguid.lib')
    log = libraries(libs, 'link')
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
    if ok and '--plain' not in sys.argv: ok = in_order(exe, opts, objs, libs)
    if ok: stamp(exe)
    print('%s' % ('%s, %d bytes' % (os.path.relpath(exe, ROOT), os.path.getsize(exe)) if ok else 'NOT LINKED'))
    return 0 if ok and not missing and not double else 1

if __name__ == '__main__':
    sys.exit(main())
