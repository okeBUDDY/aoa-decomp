"""The order of the functions for the linker, as a linker script would give it (used by tools/link.py).

Of several equal functions the linker keeps one (/opt:icf), and which one depends on the sizes of all functions of the
project, also of those that it drops. The original's dropped functions are unknown, so its choices can't be repeated from
the source. But the exe shows the order that came out, and the linker takes a list of it with /order. Points to watch:
- /order works after equal functions are joined and knows only the kept one's name, so the list has all names of a group.
- Static functions can't be named (_$E12, the initialisers of globals). But a line "*object" (not in the linker's help) stands for
  all code of that object that no other line names, static functions too, in the object's order. It goes where the object's
  initialisers stand. Initialisers of one object that stand in two places need names of their own, in a copy of the object.
- "*object" takes the object's clean-up code (.text$x) along. So all other objects get such a line too, in link order.
- Listed functions stand in front of all others, so the list ends where the import thunk and UtilCode.lib begin.
The addresses come from build/check_full.log (tools/checkall.sh), the names of the groups from the map of a link without order."""
import os, re, struct
import version
LIB_START = version.BUILD.thunk        # the thunk of HlinkSimpleNavigateToString, UtilCode.lib behind it
STATIC, EXTERNAL = 3, 2     # storage classes of COFF symbols
INITIALISER = re.compile(r'_\$E\d+$')

def functions(log):
    """[(address, symbol, object)] of all functions in front of UtilCode.lib, in the original's order"""
    found = set()
    for l in open(log, errors='replace'):
        m = re.match(r'(?:OK|FAIL)\s+([0-9a-f]{8})\s+\d+\s+(?:\d+\s+)?(\S+)\s+\[src/(.*)\.\w+\]', l)
        if m and int(m[1], 16) < LIB_START: found.add((int(m[1], 16), m[2], os.path.basename(m[3]) + '.obj'))
    return sorted(found)

def runs(funcs):
    """{object: [(first, last) index in funcs]}: initialisers with nothing between them that isn't the object's own"""
    out = {}
    for i, (_, n, o) in enumerate(funcs):
        if not INITIALISER.match(n): continue
        places = out.setdefault(o, [])
        if places and all(f[2] == o for f in funcs[places[-1][0]:i]): places[-1] = places[-1][0], i
        else: places.append((i, i))
    return out

def rename_initialisers(objs, funcs, folder):
    """copies of the objects with initialisers behind the first run: (objects, {(symbol, object): new name})"""
    want = {(n, o) for o, places in runs(funcs).items() for a, b in places[1:] for _, n, _ in funcs[a:b + 1] if INITIALISER.match(n)}
    names, out = {}, []
    os.makedirs(folder, exist_ok=True)
    for path in objs:
        base = os.path.basename(path); changed = False
        data = bytearray(open(path, 'rb').read()); symbols, count = struct.unpack_from('<II', data, 8); i = 0
        while i < count:
            at = symbols + 18 * i; name = bytes(data[at:at + 8]).rstrip(b'\0').decode('latin1')
            if data[at + 16] == STATIC and (name, base) in want:
                new = names[name, base] = '_z%05d' % len(names); changed = True
                data[at:at + 8] = new.encode().ljust(8, b'\0'); data[at + 16] = EXTERNAL
            i += 1 + data[at + 17]
        if changed:
            path = os.path.join(folder, base)
            with open(path, 'wb') as f: f.write(data)
        out.append(path)
    return out, names

def write_list(path, funcs, objs, names, plain):
    """the list for /order; objs are the objects as the linker gets them, plain is the exediff.Map of the link without order"""
    out, rest = {}, list(objs)
    first = {places[0][0]: places[0][1] for places in runs(funcs).values()}; end = -1
    for i, (_, n, o) in enumerate(funcs):
        if i in first:
            end = first[i]
            while rest:                 # the objects before this one, then this one
                obj = rest.pop(0); out['*' + obj.replace('/', '\\')] = 1
                if os.path.basename(obj) == o: break
            else: raise SystemExit('%s: initialisers not in link order' % o)
        if i <= end: continue           # comes with its object's line
        if (n, o) in names: out[names[n, o]] = 1; continue
        places = plain.by_name.get(n)
        if not places: print('not in the exe, so without a place: %s (%s)' % (n, o)); continue
        at = next((a for a, w in places if w.split(':')[-1] == o), places[0][0])
        out[n] = 1; out.update((x, 1) for x, _ in plain.at[at] if not INITIALISER.match(x))
    for obj in rest: out['*' + obj.replace('/', '\\')] = 1
    with open(path, 'w') as f: f.writelines((n[1:] if n[0] == '_' else n) + '\n' for n in out)     # the linker puts the _ back

def restore_map(path, names):
    """the original names of the initialisers in the map"""
    back = {new: old for (old, _), new in names.items()}
    text = open(path, errors='replace').read()
    with open(path, 'w') as f: f.write(re.sub(r'_z\d{5}\b', lambda m: back.get(m[0], m[0]).ljust(len(m[0])), text))
