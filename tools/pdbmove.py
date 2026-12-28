"""Make a debug file (.pdb) fit the exe without debug information (used by tools/reccmp_build.py).

The original has no debug information, and neither has build/link/AoAClient.exe. With /debug the linker puts a directory of 28 bytes
into .rdata, so all that follows there moves by 28 to 40 bytes. Everything else stands at the same place. So the names of a debug
link are right for the exe without it, once the places in .rdata are corrected. Only the .pdb is changed, never an exe.
The two maps tell by how much each symbol moved. A file of the 2.00 format is made of streams, each a list of pages:
3 is the module list with the pieces of the sections, one stream per module has its symbols, one has the public and global symbols."""
import bisect, re, struct
MAGIC = b'Microsoft C/C++ program database 2.00\r\n\x1aJG\0\0'
RDATA = 2                               # number of the section
PLACE_FIRST = {0x201, 0x202, 0x203}     # symbols (local, global, public) with the place at once behind the kind, then the type
TYPE_FIRST = {0x1007, 0x1008, 0x1009}   # the same with a type of 32 bits in front of the place
NAME_BEHIND = {0x400, 0x401, 0x403}      # references to a module's symbols: the name follows behind the size given
DBI, DBI_HEADER, MODULE_HEADER, PIECE = 3, 64, 64, 28

def places(path):
    """{(name, object, number of its occurrence): place} of what a map has in .rdata"""
    out = {}; seen = {}
    for l in open(path, errors='replace'):
        m = re.match(r' 0002:([0-9a-f]{8})\s+(\S+)\s+[0-9a-f]{8} (?:[f ] )?(?:[i ] )?\s*(\S.*)?$', l)
        if not m: continue
        key = m[2], (m[3] or '').strip(); seen[key] = seen.get(key, 0) + 1
        out[key + (seen[key],)] = int(m[1], 16)
    return out

def mover(debug_map, plain_map):
    """a function that gives the place in the exe without debug information for one in .rdata of the other"""
    there, here = places(debug_map), places(plain_map)
    pairs = sorted((there[k], here[k]) for k in there.keys() & here.keys()); starts = [a for a, _ in pairs]
    def move(place):
        a, b = pairs[max(bisect.bisect_right(starts, place) - 1, 0)]
        return place + b - a
    return move

class Streams:
    def __init__(self, data):
        self.data = data = bytearray(data)
        if not data.startswith(MAGIC): raise SystemExit('not a debug file of the 2.00 format')
        self.page, _, _, size, _ = struct.unpack_from('<IHHII', data, len(MAGIC))
        root = self.join(struct.unpack_from('<%dH' % self.count(size), data, len(MAGIC) + 16), size)
        number = struct.unpack_from('<H', root)[0]; at = 4 + 8 * number; self.streams = []
        for i in range(number):
            size = struct.unpack_from('<I', root, 4 + 8 * i)[0]; size = 0 if size == 0xffffffff else size
            self.streams.append((size, struct.unpack_from('<%dH' % self.count(size), root, at))); at += 2 * self.count(size)
    def count(self, size): return (size + self.page - 1) // self.page
    def join(self, pages, size): return bytearray(b''.join(self.data[p * self.page:(p + 1) * self.page] for p in pages)[:size])
    def read(self, i): return self.join(self.streams[i][1], self.streams[i][0])
    def write(self, i, content):
        for n, p in enumerate(self.streams[i][1]):
            part = content[n * self.page:(n + 1) * self.page]
            self.data[p * self.page:p * self.page + len(part)] = part

def move_symbols(data, at, end, move):
    """correct the places of the symbols in data[at:end]; returns how many there were in .rdata"""
    count = 0
    while at + 4 <= end:
        size, kind = struct.unpack_from('<HH', data, at)
        place = at + 4 if kind in PLACE_FIRST else at + 8 if kind in TYPE_FIRST else None
        if place:
            value, section = struct.unpack_from('<IH', data, place)
            if section == RDATA: struct.pack_into('<I', data, place, move(value)); count += 1
        at += size + 2
        if kind in NAME_BEHIND: at += 1 + data[at]
        at = at + 3 & ~3                # each begins at a multiple of 4
    if at != end: raise SystemExit('symbols of the debug file not understood')
    return count

def convert(pdb, out, move):
    """write the debug file pdb to out with the places of the exe without debug information"""
    with open(pdb, 'rb') as f: s = Streams(f.read())
    dbi = s.read(DBI)
    symbols, modules, pieces = struct.unpack_from('<H', dbi, 20)[0], *struct.unpack_from('<II', dbi, 24)
    at = DBI_HEADER; end = at + modules; count = 0
    while at < end:
        stream, size = struct.unpack_from('<HI', dbi, at + 34)
        names = dbi.index(0, dbi.index(0, at + MODULE_HEADER) + 1) + 1
        at += (names - at + 3) // 4 * 4
        if stream == 0xffff or not size: continue
        content = s.read(stream); count += move_symbols(content, 4, size, move); s.write(stream, content)
    content = s.read(symbols); count += move_symbols(content, 0, len(content), move); s.write(symbols, content)
    for at in range(end + 4, end + pieces, PIECE):      # behind a version number
        section, place = struct.unpack_from('<H2xI', dbi, at)
        if section == RDATA: struct.pack_into('<I', dbi, at + 4, move(place)); count += 1
    s.write(DBI, dbi)
    with open(out, 'wb') as f: f.write(s.data)
    return count
