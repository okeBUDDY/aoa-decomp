#!/usr/bin/env python3
"""Compare our linked exe (tools/link.py) with the original, section by section.

usage: tools/exediff.py [-n COUNT] [-a]     -n: how many differences to name per kind (default 10), -a: all
Needs build/link/AoAClient.exe with its .map, and build/check_full.log from tools/checkall.sh.

How it knows what belongs together: matched functions have the same code, so each address in one names
the same thing as the address at the same place of the other. That gives pairs (original, ours) for
globals, strings, constants and vtables; the pointers in these give further pairs. An item is "in order"
if it belongs to the longest run of items that lie in the same order in both files."""
import bisect, os, re, struct, sys
from collections import Counter, defaultdict
import pefile
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, 'tools'))
import objdiff
from coff import Obj
LINK = os.path.join(ROOT, 'build', 'link')
GAME_END = 0x56dcc0     # Xaudio, MFC and the runtime follow
SHOW = 10

def longest_run(values):
    """indices of a longest increasing subsequence"""
    tops, at, prev = [], [], [None] * len(values)
    for i, v in enumerate(values):
        k = bisect.bisect_left(tops, v)
        tops[k:k + 1] = [v]; at[k:k + 1] = [i]
        prev[i] = at[k - 1] if k else None
    run, i = set(), at[-1] if at else None
    while i is not None: run.add(i); i = prev[i]
    return run

class Exe:
    def __init__(self, path):
        self.pe = pefile.PE(path); self.base = self.pe.OPTIONAL_HEADER.ImageBase
        self.img = self.pe.get_memory_mapped_image()
        self.secs = [(s.Name.rstrip(b'\0').decode(), self.base + s.VirtualAddress, s.Misc_VirtualSize) for s in self.pe.sections]
        self.img = self.img.ljust(max(a + n for _, a, n in self.secs) - self.base, b'\0')
    def bytes(self, a, n): return self.img[a - self.base:a - self.base + n]
    def dword(self, a): return struct.unpack('<I', self.bytes(a, 4))[0]
    def section(self, a):
        for name, start, size in self.secs:
            if start <= a < start + size: return name

class Map:
    """the linker's map: what lies where in our exe"""
    def __init__(self, path):
        self.by_name, self.at, self.parts = defaultdict(list), defaultdict(list), []
        for l in open(path, errors='replace'):
            m = re.match(r' ([0-9a-f]{4}):([0-9a-f]{8}) ([0-9a-f]{8})H (\S+)', l)
            if m: self.parts.append((int(m[1], 16), int(m[2], 16), int(m[3], 16), m[4])); continue
            m = re.match(r' ([0-9a-f]{4}):[0-9a-f]{8}\s+(\S+)\s+([0-9a-f]{8}) (?:[f ] )?(?:[i ] )?\s*(\S.*)?$', l)
            if m and m[1] != '0000':
                a = int(m[3], 16); self.by_name[m[2]].append((a, m[4] or '')); self.at[a].append((m[2], m[4] or ''))
        self.starts = sorted(self.at)
    def item(self, a):
        """start and end of the item that holds address a"""
        i = bisect.bisect_right(self.starts, a) - 1
        return self.starts[i], self.starts[i + 1] if i + 1 < len(self.starts) else self.starts[i] + 4

def show(title, lines):
    print('  %s: %d' % (title, len(lines)))
    for l in lines[:SHOW]: print('      ' + l)
    if len(lines) > SHOW: print('      ... %d more' % (len(lines) - SHOW))

def compare_header(o, u):
    print('HEADER')
    for part, skip in ((lambda p: p.FILE_HEADER, ()), (lambda p: p.OPTIONAL_HEADER, ())):
        a, b = part(o.pe).dump_dict(), part(u.pe).dump_dict()
        for k in a:
            if k in ('Structure', 'Flags'): continue
            x, y = a[k]['Value'], b[k]['Value']
            if x != y: print('  %-24s original %s, ours %s' % (k, *(hex(v) if isinstance(v, int) else v for v in (x, y))))
    for (n, a, s), (_, b, t) in zip(o.secs, u.secs):
        print('  %-8s original %06x size %06x, ours %06x size %06x (%+d bytes)' % (n, a, s, b, t, t - s))
    def rich(e):
        v = e.pe.parse_rich_header()['values']; return Counter({(v[i] >> 16, v[i] & 0xffff): v[i + 1] for i in range(0, len(v), 2)})
    a, b = rich(o), rich(u)
    print('  tools stamp (Rich): %d of %d entries equal' % (sum(a[k] == b[k] for k in a), len(a)))
    for k in a | b:
        if a[k] != b[k]: print('      kind %#x build %d: original %d, ours %d' % (*k, a[k], b[k]))

def compare_imports(o, u):
    print('IMPORTS')
    def table(e): return [(d.dll.decode(), [(i.name or b'#%d' % i.ordinal).decode() for i in d.imports]) for d in e.pe.DIRECTORY_ENTRY_IMPORT]
    a, b = table(o), table(u); db = dict(b)
    print('  DLLs in the same order: %s' % ([d for d, _ in a] == [d for d, _ in b]))
    same = sum(len(set(f) & set(db.get(d, ()))) for d, f in a)
    print('  functions: %d of %d present' % (same, sum(len(f) for _, f in a)))
    for d, f in a:
        g = db.get(d, [])
        if set(f) != set(g): print('  %s: missing %s, too many %s' % (d, sorted(set(f) - set(g)), sorted(set(g) - set(f))))
        both = [x for x in f if x in g]; h = [g.index(x) for x in both]
        if h != sorted(h): print('  %s: %d of %d in another order' % (d, len(h) - len(longest_run(h)), len(h)))

def compare_resources(o, u):
    print('RESOURCES')
    a, b = o.secs[-1], u.secs[-1]
    x, y = bytearray(o.bytes(a[1], a[2])), bytearray(u.bytes(b[1], b[2]))
    def rebase(e, sec, data):       # the data entries hold addresses of the section
        for t in e.pe.DIRECTORY_ENTRY_RESOURCE.entries:
            for n in t.directory.entries:
                for l in n.directory.entries:
                    at = l.data.struct.get_file_offset() - e.pe.sections[-1].PointerToRawData
                    struct.pack_into('<I', data, at, l.data.struct.OffsetToData + e.base - sec[1])
    rebase(o, a, x); rebase(u, b, y)
    n = sum(p != q for p, q in zip(x, y)) + abs(len(x) - len(y))
    print('  %d bytes, %d differ%s' % (len(x), n, ', first at +%#x' % next(i for i, (p, q) in enumerate(zip(x, y)) if p != q) if n else ''))

def main():
    global SHOW
    if '-a' in sys.argv: SHOW = 1 << 30
    if '-n' in sys.argv: SHOW = int(sys.argv[sys.argv.index('-n') + 1])
    o = Exe(os.path.join(ROOT, 'orig', 'AoAClient.exe')); u = Exe(os.path.join(LINK, 'AoAClient.exe'))
    mp = Map(os.path.join(LINK, 'AoAClient.map'))
    compare_header(o, u); compare_imports(o, u); compare_resources(o, u)

    print('CODE (.text)')
    funcs, gone, work = [], [], []     # (original, ours, name, object, matched)
    for l in open(os.path.join(ROOT, 'build', 'check_full.log'), errors='replace'):
        m = re.match(r'(OK|FAIL)\s+([0-9a-f]{8})\s+(\d+)\s+(?:(\d+)\s+)?(\S+)\s+\[src/(.*)\.\w+\]', l)
        if not m: continue
        oa, name, src = int(m[2], 16), m[5], m[6]; short = src.split('/')[-1] + '.obj'
        places = mp.by_name.get(name)
        if not places: gone.append('%06x %s (%s)' % (oa, name, src)); continue
        # a static function is found in its own object, others where the linker kept them
        ua = next((a for a, w in places if w.split(':')[-1] == short), places[0][0])
        funcs.append((oa, ua, name, src, m[1] == 'OK')); 
    funcs.sort()
    run = longest_run([f[1] for f in funcs])
    print('  functions of the game: %d, in order %d (%.1f%%), at the original address %d' % (
        len(funcs) + len(gone), len(run), 100.0 * len(run) / (len(funcs) + len(gone)), sum(f[0] == f[1] for f in funcs)))
    show('not in our exe (nothing calls them there)', gone)
    show('in another place', ['%06x %s: ours %06x in %s, written in %s' % (f[0], f[2], f[1], mp.at[f[1]][0][1], f[3])
                              for i, f in enumerate(funcs) if i not in run])
    # which of several equal copies the linker keeps depends on all functions, also the unused ones (mslink.py)
    print('  of these, equal functions of which another object\'s copy was kept: %d' % sum(
        i not in run and mp.at[f[1]][0][1].split(':')[-1] != f[3].split('/')[-1] + '.obj' for i, f in enumerate(funcs)))
    ours = {f[1] for f in funcs}; lo, hi = u.secs[0][1], max(f[1] for f in funcs)
    show('only in our exe', ['%06x %s (%s)' % (a, *mp.at[a][0]) for a in mp.starts
                             if lo <= a <= hi and a not in ours and mp.at[a][0][1] and ':' not in mp.at[a][0][1]])
    by = defaultdict(set)
    for f in funcs: by[f[1]].add(f[0])
    show('one in ours, several in the original', ['%s: %s' % (mp.at[a][0][0], ' '.join('%06x' % x for x in sorted(s))) for a, s in by.items() if len(s) > 1])

    # addresses in matched functions
    pairs, objs = defaultdict(Counter), {}      # our item -> original start -> how often
    todo = []
    def pair(oa, ua):
        if o.section(oa) != u.section(ua) or u.section(ua) not in ('.rdata', '.data'): return
        start, _ = mp.item(ua); key = (start, oa - (ua - start))
        if not pairs[start][key[1]]: todo.append(key)
        pairs[start][key[1]] += 1
    where = {os.path.splitext(f)[0]: os.path.join(d, f) for d, _, fs in os.walk(os.path.join(ROOT, 'build', 'obj')) for f in fs if f.endswith('.obj')}
    unlike = []
    for oa, ua, name, src, ok in funcs:
        # the linker keeps the copy of the first object that has the function (or one that it folded into)
        name, owner = next((x for x in mp.at[ua] if x[0] == name), mp.at[ua][0]); owner = owner.split(':')[-1][:-4]
        if owner not in objs:
            p = where[owner]; ob = Obj(open(p, 'rb').read(), p)
            objs[owner] = {s.name: (sec, s.value) for sec in ob.sections if sec.name.startswith('.text') for s in sec.syms if objdiff.is_func(s)}
        if name not in objs[owner]: continue
        sec, off = objs[owner][name]; size = objdiff.func_size(sec, off)
        x, y = bytearray(o.bytes(oa, size)), bytearray(u.bytes(ua, size))
        refs = [(at - off, typ) for at, _, typ in sec.relocs if off <= at < off + size]
        for at, _ in refs: x[at:at + 4] = y[at:at + 4] = bytes(4)
        if x != y:
            unlike.append('%06x %s: %d bytes (copy of %s)%s' % (oa, name, sum(p != q for p, q in zip(x, y)), owner, '' if ok else ', open function')); continue
        for at, typ in refs:
            if typ == 6: pair(o.dword(oa + at), u.dword(ua + at))
    show('other code in the linked copy', unlike)
    lo_o, hi_o = o.secs[0][1], o.secs[2][1] + o.secs[2][2]
    lo_u, hi_u = u.secs[0][1], u.secs[2][1] + u.secs[2][2]
    content = {}
    while todo:
        ua, oa = todo.pop()
        if mp.at[ua][0][0].startswith('__imp_'): continue
        end = mp.item(ua)[1]; n = end - ua; bad = None
        x, y = o.bytes(oa, n), u.bytes(ua, n)
        for i in range(0, n):
            if i % 4 == 0 and i + 4 <= n and len(x) == n:
                p, q = struct.unpack_from('<I', x, i)[0], struct.unpack_from('<I', y, i)[0]
                if p != q and lo_o <= p < hi_o and lo_u <= q < hi_u: pair(p, q); continue
            if i % 4 and i - i % 4 + 4 <= n:
                p, q = struct.unpack_from('<I', x, i - i % 4)[0], struct.unpack_from('<I', y, i - i % 4)[0]
                if lo_o <= p < hi_o and lo_u <= q < hi_u: continue
            if x[i:i + 1] != y[i:i + 1]: bad = i; break
        content[ua, oa] = bad
    def kind(a):
        n = mp.at[a][0][0]
        return ('string' if n.startswith('??_C@') else 'constant' if n.startswith('__real@') else 'vtable' if n.startswith('??_7')
                else 'exception table' if n.startswith('__ehfuncinfo') else 'import' if n.startswith('__imp_') else 'other')
    def text(a):
        n = mp.at[a][0][0]
        if not n.startswith('??_C@'): return n
        s = u.bytes(a, 40).split(b'\0')[0].decode('latin1'); return repr(s)
    for name, start, size in u.secs[1:3]:
        print('DATA (%s)' % name)
        items = sorted((c.most_common(1)[0][0], a) for a, c in pairs.items() if start <= a < start + size)
        run = longest_run([a for _, a in items]); count = Counter(); good = Counter()
        for i, (oa, a) in enumerate(items): count[kind(a)] += 1; good[kind(a)] += i in run
        print('  items known from both sides: %d, in order %d; at the original address %d' % (len(items), len(run), sum(x == y for x, y in items)))
        for k, n in count.most_common(): print('      %-16s %5d, in order %5d' % (k, n, good[k]))
        show('in another place', ['%06x %s: ours %06x (%s)' % (oa, text(a), a, mp.at[a][0][1]) for i, (oa, a) in enumerate(items) if i not in run])
        show('other contents', ['%06x %s: from byte %d on (%s)' % (oa, text(a), content[a, oa], mp.at[a][0][1]) for oa, a in items if content.get((a, oa)) is not None])
        show('one in ours, several in the original', ['%s: %s' % (text(a), ' '.join('%06x' % x for x in sorted(c))) for a, c in sorted(pairs.items()) if start <= a < start + size and len(c) > 1])
        total = [a for a in mp.starts if start <= a < start + size and ':' not in mp.at[a][0][1]]
        print('  items of ours that no matched function leads to: %d of %d' % (sum(a not in pairs for a in total), len(total)))

if __name__ == '__main__':
    main()
