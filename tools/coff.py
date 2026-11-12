"""Minimal COFF object / .lib archive reader for i386 MSVC6 objects."""
import struct

class Section:
    def __init__(s, **kw): s.__dict__.update(kw)

class Symbol:
    def __init__(s, **kw): s.__dict__.update(kw)

class Obj:
    def __init__(self, data, name='?'):
        self.name = name
        self.data = data
        mach, nsec, ts, symptr, nsym, opt, ch = struct.unpack_from('<HHIIIHH', data, 0)
        if mach != 0x14c:
            raise ValueError('not i386 coff: %x' % mach)
        strtab_off = symptr + nsym * 18
        self.strtab = data[strtab_off:]
        def sname(raw):
            if raw[:4] == b'\0\0\0\0':
                off = struct.unpack_from('<I', raw, 4)[0]
                return self.strtab[off:self.strtab.index(b'\0', off)].decode('latin1')
            return raw.rstrip(b'\0').decode('latin1')
        self.sections = []
        for i in range(nsec):
            o = 20 + opt + i * 40
            raw = data[o:o + 8]
            if raw[:1] == b'/':
                off = int(raw[1:].rstrip(b'\0'))
                nm = self.strtab[off:self.strtab.index(b'\0', off)].decode('latin1')
            else:
                nm = raw.rstrip(b'\0').decode('latin1')
            vs, va, size, ptr, rptr, lptr, nrel, nlin, chars = struct.unpack_from('<IIIIIIHHI', data, o + 8)
            body = data[ptr:ptr + size] if ptr else b'\0' * size
            relocs = []
            for r in range(nrel):
                rva, si, typ = struct.unpack_from('<IIH', data, rptr + r * 10)
                relocs.append((rva, si, typ))
            self.sections.append(Section(index=i + 1, name=nm, size=size, data=body, relocs=relocs,
                                         chars=chars, comdat=None, syms=[]))
        self.symbols = {}
        self.symlist = []
        i = 0
        while i < nsym:
            o = symptr + i * 18
            raw = data[o:o + 8]
            val, sec, typ, cls, naux = struct.unpack_from('<IhHBB', data, o + 8)
            nm = sname(raw)
            sym = Symbol(index=i, name=nm, value=val, section=sec, type=typ, cls=cls, aux=data[o + 18:o + 18 + 18 * naux])
            self.symbols[i] = sym
            self.symlist.append(sym)
            if cls == 3 and naux and 0 < sec <= nsec and sym.value == 0 and nm == self.sections[sec - 1].name:
                # section definition aux: length, nrel, nlin, checksum, number, selection
                ln, nr, nl, ck, num, sel = struct.unpack_from('<IHHIHB', sym.aux, 0)
                self.sections[sec - 1].comdat = sel if sel else None
                self.sections[sec - 1].assoc = num
            if 0 < sec <= nsec and cls in (2, 3, 6) and nm != self.sections[sec - 1].name:
                self.sections[sec - 1].syms.append(sym)
            i += 1 + naux

    def masked(self, sec):
        """bytes of section plus a mask (1 = fixed byte) with relocation fields wildcarded"""
        mask = bytearray(b'\1' * sec.size)
        for rva, si, typ in sec.relocs:
            n = 4 if typ in (6, 7, 0x14, 0xb) else 2
            for k in range(n):
                if rva + k < sec.size:
                    mask[rva + k] = 0
        return sec.data, bytes(mask)

def read_lib(path):
    """yield (member_name, Obj) for each COFF object in an archive"""
    data = open(path, 'rb').read()
    assert data[:8] == b'!<arch>\n', path
    pos = 8
    longnames = b''
    idx = 0
    while pos + 60 <= len(data):
        hdr = data[pos:pos + 60]
        name = hdr[:16].decode('latin1').strip()
        size = int(hdr[48:58].decode().strip())
        body = data[pos + 60:pos + 60 + size]
        if name == '//':
            longnames = body
        elif name == '/' :
            pass
        else:
            if name.startswith('/') and name[1:].isdigit():
                off = int(name[1:])
                end = longnames.find(b'\0', off)
                name = longnames[off:end].decode('latin1')
            name = name.rstrip('/')
            if body[:2] == b'\x4c\x01':
                try:
                    yield name, Obj(body, name)
                except Exception:
                    pass
        pos += 60 + size
        if pos & 1:
            pos += 1
