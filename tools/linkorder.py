"""The order of the functions for the linker, as a linker script would give it (used by tools/link.py).

Of several equal functions the linker keeps one (/opt:icf), and which one depends on the sizes of all functions of the
project, also of those that it drops. The original's dropped functions are unknown, so its choices can't be repeated from
the source. But the exe shows the order that came out, and the linker takes a list of it with /order. Points to watch:
- /order works after equal functions are joined and knows only the kept one's name, so the list has all names of a group.
- Static functions can't be named (_$E12, the initialisers of globals). But a line "*object" (not in the linker's help) stands for
  all code of that object that no other line names, static functions too, in the object's order. It goes where the object's
  initialisers stand. Initialisers of one object that stand in two places need names of their own, in a copy of the object.
- The linker joins no static function with an equal one. The few that the source has get a section group of their own in a copy of
  the object: a line "&.text$00" stands for all code of that group, and the linker drops the "$00".
  It has to come in front of the object's own line, so the initialisers of such an object get names too.
- "*object" takes the object's clean-up code (.text$x) along. So all other objects get such a line too, in link order.
- Listed functions stand in front of all others, so the list ends where the import thunk and UtilCode.lib begin.
- In 2.9.2 the library with the game's older graphics code follows behind Xaudio's, with equal functions of its own, so there the
  list goes on to its end. "*object" doesn't work for members of a library, so its initialisers all get names of their own. The
  code of Xaudio's objects isn't split into functions, so it can only be listed as a section group too: the link gets a copy of
  xaudio.lib whose code sections are called .text$q.
The addresses come from build/check_full.log (tools/checkall.sh), the names of the groups from the map of a link without order."""
import os, re, struct
import version
LIB_START = version.BUILD.thunk        # the thunk of HlinkSimpleNavigateToString, UtilCode.lib behind it
STATIC, EXTERNAL = 3, 2     # storage classes of COFF symbols
INITIALISER = re.compile(r'_\$E\d+$')

def functions(log, start=0, end=LIB_START):
    """[(address, symbol, object)] of all functions from start to end, in the original's order"""
    found = set()
    for l in open(log, errors='replace'):
        m = re.match(r'(?:OK|FAIL)\s+([0-9a-f]{8})\s+\d+\s+(?:\d+\s+)?(\S+)\s+\[src/(.*)\.\w+\]', l)
        if m and start <= int(m[1], 16) < end: found.add((int(m[1], 16), m[2], os.path.basename(m[3]) + '.obj'))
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

def statics(data):
    """[(place in data, name)] of the static symbols of an object"""
    out = []; symbols, count = struct.unpack_from('<II', data, 8); i = 0; texts = symbols + 18 * count
    while i < count:
        at = symbols + 18 * i; name = bytes(data[at:at + 8]).rstrip(b'\0')
        if data[at:at + 4] == b'\0\0\0\0':     # a long name, in the table of texts
            start = texts + struct.unpack_from('<I', data, at + 4)[0]; name = data[start:data.index(0, start)]
        if data[at + 16] == STATIC: out.append((at, name.decode('latin1')))
        i += 1 + data[at + 17]
    return out

def rename_statics(objs, funcs, names, folder):
    """objs, with copies of those that need it. names[symbol, object] gets the list's line for a static function: a name of its own for
    an initialiser, a section group of its own for others, which with a name would be joined with equal ones. An object keeps its
    initialisers as they are if they stand in one place and it has no such others. funcs: None renames all initialisers and no others"""
    out = []; places = runs(funcs or []); known = {f[1:] for f in funcs or []}
    os.makedirs(folder, exist_ok=True)
    for path in objs:
        base = os.path.basename(path)
        with open(path, 'rb') as f: data = bytearray(f.read())
        found = [(at, n) for at, n in statics(data) if (n, base) in known or funcs is None and INITIALISER.match(n)]
        if funcs is not None and all(INITIALISER.match(n) for _, n in found):
            later = {n for a, b in places.get(base, [])[1:] for _, n, _ in funcs[a:b + 1]}
            found = [(at, n) for at, n in found if n in later]
        for at, name in found:
            if INITIALISER.match(name):
                new = names[name, base] = '_z%05d' % len(names)
                data[at:at + 8] = new.encode().ljust(8, b'\0'); data[at + 16] = EXTERNAL
            else:
                new = '.text$%02d' % sum(n[0] == '&' for n in names.values()); names[name, base] = '&' + new
                section = 20 + 40 * (struct.unpack_from('<h', data, at + 12)[0] - 1); data[section:section + 8] = new.encode()
        if found:
            path = os.path.join(folder, base)
            with open(path, 'wb') as f: f.write(data)
        out.append(path)
    return out

def rename_code_sections(lib, out):
    """copy the library lib to out, with .text$q in place of .text as the name of the members' code sections"""
    with open(lib, 'rb') as f: data = bytearray(f.read())
    pos = 8
    while pos < len(data):
        size, body = int(data[pos + 48:pos + 58]), pos + 60
        if data[pos:pos + 1] != b'/' or data[pos + 1:pos + 2].isdigit():      # else the library's own tables
            count, options = struct.unpack_from('<H', data, body + 2)[0], struct.unpack_from('<H', data, body + 16)[0]
            for at in range(body + 20 + options, body + 20 + options + 40 * count, 40):
                if data[at:at + 8] == b'.text\0\0\0': data[at:at + 8] = b'.text$q\0'
        pos = body + size + size % 2
    with open(out, 'wb') as f: f.write(data)

def library_lines(log, names, plain):
    """the list's lines from the import thunk to the end of the last library of the game's own code; its functions may be in several"""
    lines, funcs = {}, functions(log, LIB_START, 1 << 32)
    group = lambda a: [n for n, _ in plain.at[a] if not INITIALISER.match(n)]
    def add(first, last):
        for a, n, o in funcs:
            if not first <= a < last: continue
            if INITIALISER.match(n):    # all of the object at its first one, in the object's order
                lines.update((new, 1) for (_, obj), new in names.items() if obj == o); continue
            places = plain.by_name.get(n)
            if not places: print('not in the exe, so without a place: %s (%s)' % (n, o)); continue
            lines[n] = 1; lines.update((x, 1) for x in group(next((a for a, w in places if w.split(':')[-1] == o), places[0][0])))
    lines.update((n, 1) for a in sorted(plain.at) for n, w in plain.at[a] if w.startswith('urlmon:') and 'Hlink' in n and '__imp_' not in n)
    add(LIB_START, version.BUILD.game_end); lines['&.text$q'] = 1; add(version.BUILD.game_end, 1 << 32)
    return lines

def write_list(path, funcs, objs, names, plain, more=()):
    """the list for /order; objs are the objects as the linker gets them, plain is the exediff.Map of the link without order;
    more are the lines for the libraries"""
    out, rest = {}, list(objs)
    first = {places[0][0]: places[0][1] for places in runs(funcs).values() if funcs[places[0][0]][1:] not in names}; end = -1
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
    out.update((l, 1) for l in more if l not in out)
    with open(path, 'w') as f: f.writelines((n[1:] if n[0] == '_' else n) + '\n' for n in out)     # the linker puts the _ back

def restore_map(path, names):
    """the original names of the initialisers in the map"""
    back = {new: old for (old, _), new in names.items()}
    text = open(path, errors='replace').read()
    with open(path, 'w') as f: f.write(re.sub(r'_z\d{5}\b', lambda m: back.get(m[0], m[0]).ljust(len(m[0])), text))
