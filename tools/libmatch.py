"""Find statically-linked library functions in the original exe by masked byte matching."""
import sys, re, pefile
sys.path.insert(0, __import__('os').path.dirname(__file__))
from coff import read_lib, Obj

def load_text(exe):
    pe = pefile.PE(exe)
    s = [s for s in pe.sections if s.Name.startswith(b'.text')][0]
    base = pe.OPTIONAL_HEADER.ImageBase + s.VirtualAddress
    return s.get_data()[:s.Misc_VirtualSize], base

def find_all(text, data, mask, minsz=6):
    # pick the longest fully-fixed run as an anchor
    best = (0, 0); i = 0; n = len(mask)
    while i < n:
        if mask[i]:
            j = i
            while j < n and mask[j]: j += 1
            if j - i > best[1] - best[0]: best = (i, j)
            i = j
        else: i += 1
    a, b = best
    if b - a < min(minsz, n): return []
    anchor = data[a:b]
    hits = []
    p = text.find(anchor)
    while p != -1:
        st = p - a
        if st >= 0 and st + n <= len(text):
            seg = text[st:st + n]
            if all((not mask[k]) or seg[k] == data[k] for k in range(n)):
                hits.append(st)
        p = text.find(anchor, p + 1)
    return hits

def main():
    exe = sys.argv[1]; libs = sys.argv[2:]
    text, base = load_text(exe)
    found = {}
    for lib in libs:
        members = read_lib(lib) if lib.endswith('.lib') else [(lib, Obj(open(lib, 'rb').read(), lib))]
        for mname, obj in members:
            for sec in obj.sections:
                if not sec.name.startswith('.text') or sec.size < 8: continue
                data, mask = obj.masked(sec)
                hits = find_all(text, data, mask)
                if len(hits) == 1:
                    names = [s.name for s in sec.syms if s.value == 0] or [s.name for s in sec.syms] or ['?']
                    found[base + hits[0]] = (sec.size, names[0], lib.split('/')[-1], mname.split('\\')[-1])
    for a in sorted(found):
        sz, nm, lib, m = found[a]
        print('%08x %6x %-12s %-20s %s' % (a, sz, lib, m, nm))

if __name__ == '__main__': main()
