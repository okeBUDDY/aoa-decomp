"""The builds of the game that this tree can make.

src/ holds one text for all of them. Where they differ it says "#if AOA_VERSION >= AOA_2_8_2"; the macros stand on
cl's command line (DEFINES), so compile only through these scripts. Names have underscores where no dot may stand, in C++
and in the marks; everywhere else, also on the scripts' command lines, a build is called 2.8.2.
Each build has a folder of its own, build/v2.8.2, made by tools/newversion.sh: its original exe in orig/, links to src/ and tools/,
and as docs/ a link to docs/versions/2.8.2, where its lists are. Every script run through that folder (build/v2.8.2/tools/check.py)
works on that build; run from the repo itself (tools/check.py) it works on 2.8.0.
The addresses of a build's functions are in its docs/addresses.txt, beside those of 2.8.0 that the marks in src/ have:
    00401100 00401120          the function at 0x401100 of 2.8.0 is the one at 0x401120 here
A function that 2.8.0 doesn't have is marked in src/ with the build: // FUNCTION: AOA_2_8_2 0x401120"""
import os, shutil, sys
TOP = os.path.dirname(os.path.dirname(os.path.realpath(__file__)))      # the repo

def build_folder():
    """the folder of the build that is worked on: the one through which this file or the script was named, or the one we stand in.
    Python follows links when it looks for modules, so __file__ alone doesn't tell"""
    for path in os.path.dirname(os.path.dirname(os.path.abspath(__file__))), os.path.dirname(os.path.dirname(os.path.abspath(sys.argv[0]))), os.getcwd():
        if os.path.exists(os.path.join(path, 'orig', 'version')): return path
    return os.path.join(TOP, 'build', 'v2.8.0')

ROOT = build_folder()

class Build:
    def __init__(self, name, thunk, *ranges):
        self.name, self.thunk, self.ranges = name, thunk, ranges
        self.game_end = ranges[0][1]
    def holds(self, address):
        """is it code of the game?"""
        return any(first <= address < end for first, end in self.ranges)

# folder in games/ of the library; the import thunk in front of UtilCode.lib; the ranges of game code. Xaudio, MFC and the runtime
# follow behind the first; in 2.9.2 much of GfxCode and DirectXCode is in libraries of its own, which stand behind Xaudio
BUILDS = {b.name: b for b in (
    Build('2.8.0', 0x568890, (0x401000, 0x56dcc0)),
    Build('2.8.2', 0x569cc0, (0x401000, 0x56eeb0)),
    Build('2.9.2', 0x5262a0, (0x401000, 0x52b9f0), (0x541cb0, 0x57cf48)),
    Build('2.11.1', 0x5262c0, (0x401000, 0x52ba10), (0x541cd0, 0x57cf18)))}

def build_name():
    with open(os.path.join(ROOT, 'orig', 'version')) as f: return f.read().strip()

def number(name):
    """a number that grows with the version: 2.11.1 is 21101"""
    major, minor, build = map(int, name.split('.'))
    return (major * 100 + minor) * 100 + build

def since(name):
    """is the build that is worked on this one or a later one?"""
    return number(NAME) >= number(name)

def target(name):
    """the build's name in C++, in the marks and for reccmp: AOA_2_9_2"""
    return 'AOA_' + name.replace('.', '_')

NAME = build_name()
BUILD = BUILDS.get(NAME)
TARGET = target(NAME)
# Files that 2.9.2 took from its library of graphics code. That was built without asserts: their texts are gone from the exe.
LIBRARY_2_9_2 = '''Dx3DSurface Dx7Api DxBox DxCam DxDynamicMeshMgr DxEffectMgr DxErrorString DxFVF DxFVFBlock DxFVFGroupMgr DxGamma DxImageMgr DxLight
DxMat DxMatrix DxMesh DxObj DxPoster DxRenderStates DxReportError DxSmokeEmitter DxSmokeShape DxStageStates DxSurface DxTex DxTextMgr
ChaseView GdiFont GfxBox GfxBoxItem GfxDummy GfxDummyPhysics GfxFrame GfxItemBase GfxKtx GfxLight GfxLinePath GfxMat GfxMatrix GfxMesh GfxMeshMdlr
GfxObj GfxSpline ImgFx Joystick TgaReader 3dsRdr'''.split()

# All files of GfxCode.lib were still the objects that service pack 4 had made: the exe's stamp counts 18 such C++ objects,
# as many as the exe took from that library.
# <xtree> has a lock more since service pack 5, and that decides what is expanded in the range erase of GfxDummy's map (0x54E270).
SP4_2_9_2 = '''ChaseView GdiFont GfxBox GfxBoxItem GfxDummy GfxDummyPhysics GfxFrame GfxItemBase GfxKtx GfxLight GfxLinePath GfxMat
GfxMatrix GfxMesh GfxMeshMdlr GfxObj GfxSpline ImgFx TgaReader 3dsRdr'''.split()

DEFINES = ['/D%s=%d' % (target(n), number(n)) for n in BUILDS] + ['/DAOA_VERSION=' + target(NAME)]

def precompiled(src, text):
    """whether a source file is compiled with /YX (docs/pch.md): those with a #pragma hdrstop, and all of the graphics library in 2.9.2 only"""
    if os.path.splitext(os.path.basename(src))[0] in LIBRARY_2_9_2: return since('2.9.2')
    return '\n#pragma hdrstop' in text

def link_order():
    """the rows of tools/link_order.txt for this build, or of its own docs/link_order.txt, and the names of all files in it. ">= 2.8.2" or "< 2.9.2" behind a file's
    name says which builds have it"""
    rows, names = [], set()
    own = os.path.join(ROOT, 'docs', 'link_order.txt')      # for a build with another order
    for l in open(own if os.path.exists(own) else os.path.join(ROOT, 'tools', 'link_order.txt')):
        if not l.strip() or l[0] == '#': continue
        if l[0] == '[': rows.append(l.strip()); continue
        name, *when = l.split(); names.add(name)
        if when and when[0] not in ('>=', '<'): raise SystemExit('link_order.txt: %s' % l)
        if not when or (number(NAME) >= number(when[1])) == (when[0] == '>='): rows.append(name)
    return rows, names

def libraries():
    """the libraries behind the objects, in the linker's order"""
    return ['urlmon.lib', 'build/link/UtilCode.lib', 'winmm.lib', 'build/link/xaudio.lib'] + ['build/link/GfxCode.lib', 'build/link/DirectXCode.lib'] * (since('2.9.2'))

def old_libraries():
    """the import libraries that were in the format from before VC6 when the exe was linked (tools/link.py makes them)"""
    return ['wsock32.lib'] if since('2.9.2') else []

def later_guid_library():
    """whether the exe was linked with the dxguid.lib of a DirectX SDK later than 7 (tools/link.py makes a stand-in)"""
    return since('2.9.2')

def defines(src):
    """the macros on cl's command line for a source file"""
    name = os.path.splitext(os.path.basename(src))[0]
    return DEFINES + (['/DAOA_NO_ASSERT', '/DAOA_GFX_LIBRARY', '/Ob1', '/ML'] if since('2.9.2') and name in LIBRARY_2_9_2 else [])

def places():
    """{address in 2.8.0: address in this build}, None for 2.8.0 itself"""
    if NAME == '2.8.0': return None
    with open(os.path.join(ROOT, 'docs', 'addresses.txt')) as f:
        return {int(l.split()[0], 16): int(l.split()[1], 16) for l in f if l.strip() and l[0] != '#'}

def base():
    """({its macro}, {address there: address here}) of the build before, whose own marks count here too; None where there is none"""
    if NAME != '2.11.1': return None
    with open(os.path.join(ROOT, 'docs', 'from-2.9.2.txt')) as f:
        return target('2.9.2'), {int(l.split()[0], 16): int(l.split()[1], 16) for l in f if l.strip() and l[0] != '#'}

def compiler(src):
    """the cl for a source file: that of service pack 4 for the few of 2.9.2 that need it, from the folder vc6sp4 beside vc6sp5; else the one in PATH"""
    cl = shutil.which('cl')
    if since('2.9.2') and cl and os.path.splitext(os.path.basename(src))[0] in SP4_2_9_2:
        old = os.path.join(os.path.dirname(os.path.dirname(os.path.dirname(cl))), 'vc6sp4', 'bin', 'cl')
        if os.path.exists(old): return old
    return 'cl'
