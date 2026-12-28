#!/usr/bin/env python3
"""Keeps the #include rows right that only set the number of declarations (docs/pch.md), for all builds at once.

  tools/declrows.py [-n] [--anew] [FILE.cpp ...]      run in the repo, with cl of either service pack in PATH

VC6 orders some register reloads by the number of names declared in front, modulo 64, so any change of a shared header can turn a
function in another file. This compiles the files that depend on the number (those with such a row, KNOWN, and those with a FAIL in
build/v*/build/check_full.log) in every build that has a folder build/vVERSION. For each file in which a function turned it drops
the file's rows, tries every header of HEADERS in their place in every build, and writes the fewest rows that fit all builds. If no
header fits a build, it counts with 0 to 63 stand-in names which numbers do: with some it takes two headers that add up to one of
them; with none the number isn't the cause, and the file stays as it is.
-n      only report, change nothing
--anew  work out the rows of all given files again, also where they fit; drops those that are no longer needed
"""
import glob, hashlib, itertools, json, os, re, shutil, subprocess, sys, tempfile, threading
from concurrent.futures import ThreadPoolExecutor
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import check, marks, version

# the names that a header adds, modulo 64; 64 for none
HEADERS = {'assert.h': 1, 'tchar.h': 2, 'errno.h': 3, 'stddef.h': 8, 'time.h': 11, 'dinput.h': 17, 'sys/stat.h': 26, 'setjmp.h': 27,
           'memory.h': 35, 'process.h': 40, 'crtdbg.h': 45, 'search.h': 48, 'malloc.h': 49, 'mgmtapi.h': 55, 'direct.h': 57,
           'io.h': 58, 'conio.h': 62}
# files without such a row that have functions which turn with the number in at least one build
KNOWN = '''AoAAICode/TargetingAI AoAClientCode/AoA_Client_Comm AoAClientCode/AoA_GameInfoDisp AoAClientCode/AoA_Gfx AoAClientCode/AoA_PrefChange
AoAClientCode/AoA_StationDlg AoAClientCode/MentorDisplay AoAClientCode/OCStoreDlg AoAClientCode/PracticeDrones AoAClientCode/UserListDx
AoAIncludeCode/SquadMgr AoADBaseCode/AoA_MissionData AoADBaseCode/AoA_ShipSystem AoAIncludeCode/AoA_World AoAIncludeCode/KeyMgr AoAIncludeCode/aoa_sound
DirectXCode/DxDynamicMeshMgr DirectXCode/DxEffectMgr DirectXCode/DxFVF DirectXCode/DxGunHeatDisplay DirectXCode/DxSurface DirectXCode/DxTextMgr
GfxCode/ExplosionHdlr GfxCode/GfxMat GfxCode/GfxMesh GfxCode/GfxTxtWin GfxCode/GfxWinTable'''.split()
NOTE = '  // not used here, it only sets the number of declarations (docs/pch.md)'
ROW = re.compile(r'(?m)^#include[^\n]*// not used here, it only sets the number of declarations[^\n]*\n')
PLACE = '//@ROWS@\n'

def read(path):
    with open(path, encoding='latin1', newline='') as f: return f.read()

def rows(headers): return ''.join('#include <%s>%s\n' % (h, NOTE) for h in headers)

def without_rows(text):
    """the text with PLACE instead of its first row, outside of the #if around it, and without the other rows"""
    if ROW.search(text): text = ROW.sub('', ROW.sub(PLACE, text, count=1))
    else:
        start = re.search(r'(?m)^#include ', text).start()
        while (before := text.rfind('\n', 0, start - 1) + 1) < start and text.startswith('#if', before): start = before
        return text[:start] + PLACE + text[start:]
    while True:     # branches and blocks with nothing left in them
        new = re.sub(r'(?m)^#(?:elif|else)[^\n]*\n(%s)?(?=#endif)' % PLACE, r'\1', text)
        new = re.sub(r'(?m)^#if[^\n]*\n(%s)?#endif[^\n]*\n' % PLACE, r'\1', new)
        new = re.sub(r'(?m)^%s(#endif[^\n]*\n)' % PLACE, r'\1' + PLACE, new)
        if new == text: return text
        text = new

def compile_all():
    """the part that runs in a build's folder: reads [[file, text]] and prints for each the functions that differ from the exe, and a
    key for the order of all functions; None if the text doesn't compile"""
    jobs = json.load(sys.stdin); one_at_a_time = threading.Lock()       # files that #import write the same ActiveSkin.tlh
    os.makedirs(check.BUILD, exist_ok=True)
    with tempfile.TemporaryDirectory(dir=os.path.dirname(check.BUILD)) as tmp:
        def one(job):
            number, (name, text) = job
            folder = os.path.join(tmp, str(number)); os.makedirs(folder)
            src = os.path.join(check.ROOT, 'src', name); cpp = os.path.join(folder, os.path.basename(name)); obj = os.path.join(folder, 'x.obj')
            with open(cpp, 'w', encoding='latin1', newline='') as f: f.write(text)
            if 'ActiveSkin.h' in text:
                with one_at_a_time: failed = check.run_cl(src, cpp, obj).returncode
            else: failed = check.run_cl(src, cpp, obj).returncode
            if failed: return None
            with open(obj, 'rb') as f: data = check.Obj(f.read(), obj)
            shutil.rmtree(folder)
            # VC6 orders the adjustor thunks of deleting destructors by the path of the file too
            order = hashlib.md5('\n'.join(n for n in check.text_funcs(data) if not re.match(r'\?\?_E.*@@W', n)).encode()).hexdigest()
            return ['%x' % addr for addr, _, _, differ in check.best_fits(data, [m[:2] for m in marks.read(src)]) if differ], order
        with ThreadPoolExecutor(os.cpu_count()) as pool: json.dump(list(pool.map(one, enumerate(jobs))), sys.stdout)

class Compiler:
    """compiles texts in the folder of each build, with the service pack that the build needs"""
    def __init__(self):
        cl = shutil.which('cl')
        if not cl: sys.exit('cl not found: put the toolchain bin directory on PATH (see tools/setup.sh)')
        beside = os.path.dirname(os.path.dirname(os.path.dirname(os.path.realpath(cl))))
        self.path = {}; self.done = {}
        for name in version.BUILDS:
            if not os.path.exists(os.path.join(version.TOP, 'build', 'v' + name, 'orig', 'version')): continue
            folder = os.path.join(beside, 'vc6sp5' if version.number(name) >= version.number('2.9.2') else 'vc6sp4', 'bin')
            if not os.path.exists(folder): sys.exit('%s needs the toolchain %s' % (name, folder))
            self.path[name] = folder
        self.builds = list(self.path)
        if len(self.builds) < len(version.BUILDS): print('only for %s: tools/newversion.sh makes the other folders' % ' '.join(self.builds))
        subprocess.run(['bash', '-c', '. "$0"; wineserver -p60; wine cmd /c exit', os.path.join(os.path.dirname(folder), 'env.sh')],
                       stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
    def run(self, jobs):
        """jobs: [(build, file, text)]; their results, each compiled once"""
        for build in self.builds:
            new = list(dict.fromkeys((f, t) for b, f, t in jobs if b == build and (b, f, t) not in self.done))
            if not new: continue
            env = dict(os.environ, PATH=self.path[build] + ':' + os.environ['PATH']); env.pop('TMPDIR', None)
            r = subprocess.run([sys.executable, os.path.join(version.TOP, 'build', 'v' + build, 'tools', 'declrows.py'), '--worker'],
                               input=json.dumps(new), capture_output=True, text=True, env=env)
            if r.returncode: sys.exit(r.stderr)
            self.done.update(((build, *job), result) for job, result in zip(new, json.loads(r.stdout)))
        return [self.done[j] for j in jobs]

def condition(builds, first, last):
    """the #if for the builds from first to last (numbers in builds), None for all"""
    lower, upper = 'AOA_VERSION >= ' + version.target(builds[first]), None if last == len(builds) - 1 else 'AOA_VERSION < ' + version.target(builds[last + 1])
    if first == last and first and upper: return 'AOA_VERSION == ' + version.target(builds[first])
    return ' && '.join(x for x in (lower if first else None, upper) if x) or None

def write(text, builds, choice):
    """the text with the rows of each build at PLACE"""
    out = ''; first = 0
    for headers, group in itertools.groupby(choice):
        last = first + len(list(group)) - 1; when = condition(builds, first, last)
        if headers: out += '#if %s\n%s#endif\n' % (when, rows(headers)) if when else rows(headers)
        first = last + 1
    return text.replace(PLACE, out)

def fitting(compiler, name, text, order):
    """{build: the lists of headers with which all functions of the file match, best first}; [] where no number fits"""
    fits = {}
    def attempt(build, lists):
        # The rows stand in an #if as they will later, so that the lines below keep their numbers.
        texts = [text.replace(PLACE, '#if 1\n%s#endif\n' % rows(h) if h else '') for h in lists]
        good = [(h, r[1] == order[build]) for h, r in zip(lists, compiler.run([(build, name, t) for t in texts])) if r and not r[0]]
        return [h for h, same in good if same] or [h for h, _ in good]
    for build in compiler.builds:
        fits[build] = attempt(build, [()] + [(h,) for h in HEADERS])
        if fits[build]: continue
        numbers = range(64)
        probes = [text.replace(PLACE, ' '.join('extern int declared%d;' % i for i in range(n)) + '\n') for n in numbers]
        right = [n for n, r in zip(numbers, compiler.run([(build, name, t) for t in probes])) if r and not r[0]]
        print('  %s: no single header; the numbers that fit: %s' % (build, ' '.join(map(str, right)) or 'none, so the cause is another one'), flush=True)
        if right: fits[build] = attempt(build, [p for p in itertools.combinations(HEADERS, 2) if (HEADERS[p[0]] + HEADERS[p[1]]) % 64 in right])
    return fits

def fewest(builds, fits, now):
    """one list of headers for each build, with the fewest blocks of rows, then the fewest rows, then as many as possible of the present ones"""
    best = {(): (0, 0, 0)}
    for build in builds:
        new = {}
        for choice, (blocks, count, others) in best.items():
            for h in fits[build]:
                changed = not choice or choice[-1] != h
                cost = blocks + (changed and h != ()), count + (len(h) if changed else 0), others + any(x not in now for x in h)
                key = choice + (h,)
                # only the last list matters for what follows
                same = next((k for k in new if k[-1] == h), None)
                if same is None or cost < new[same]:
                    if same: del new[same]
                    new[key] = cost
        best = new
    return min(best, key=best.get)

def main():
    if sys.argv[1:] == ['--worker']: return compile_all()
    source = os.path.join(version.TOP, 'src'); compiler = Compiler(); builds = compiler.builds
    names = [os.path.relpath(os.path.realpath(a), source) for a in sys.argv[1:] if a[0] != '-']
    if not names:
        names = [os.path.relpath(p, source) for p in glob.glob(source + '/*/*.cpp') if ROW.search(read(p))] + [k + '.cpp' for k in KNOWN]
        for log in glob.glob(version.TOP + '/build/v*/build/check_full.log'): names += re.findall(r'(?m)^FAIL.*\[src/(.*\.cpp)\]', read(log))
        names = sorted(set(names))
    texts = {n: read(os.path.join(source, n)) for n in names}
    state = iter(compiler.run([(b, n, texts[n]) for n in names for b in builds])); open_files = 0
    for name in names:
        results = {b: next(state) for b in builds}; turned = {b: r[0] if r else ['does not compile'] for b, r in results.items() if not r or r[0]}
        for build, functions in turned.items(): print('%s, %s: %s' % (name, build, ' '.join(functions)), flush=True)
        if not turned and not ('--anew' in sys.argv and ROW.search(texts[name])): continue
        bare = without_rows(texts[name]); fits = fitting(compiler, name, bare, {b: r and r[1] for b, r in results.items()})
        if not all(fits.values()): print('  not settled'); open_files += 1; continue
        choice = fewest(builds, fits, re.findall(r'#include <([^>]+)>', ''.join(ROW.findall(texts[name])))); new = write(bare, builds, choice)
        for build, headers, result, before in zip(builds, choice, compiler.run([(b, name, new) for b in builds]), results.values()):
            if not result or result[0]: print('  %s: %s still differs with %s' % (build, result and ' '.join(result[0]), headers)); fits = None
            elif before and before[1] != result[1]: print('  %s: the functions stand in another order now; compare the linked exe' % build)
        if not fits: print('  not settled'); open_files += 1; continue
        if new == texts[name]: continue
        print('  %s %s' % (name, ', '.join('%s: %s' % (b, ' + '.join(h) or 'no row') for b, h in zip(builds, choice))), flush=True)
        if '-n' not in sys.argv:
            with open(os.path.join(source, name), 'w', encoding='latin1', newline='') as f: f.write(new)
    print('%d files checked in %d builds, %d not settled' % (len(names), len(builds), open_files))
    return 1 if open_files else 0

if __name__ == '__main__': sys.exit(main())
