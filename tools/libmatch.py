#!/usr/bin/env python3
"""Finds functions of a static library in an exe by their bytes without the relocated fields.
usage: libmatch.py LIB EXE FROM TO      (addresses in hexadecimal)"""
import sys, struct, re, pefile
def ar_members(data):
    assert data[:8]==b'!<arch>\n'
    p=8; out=[]; longnames=b''
    while p+60<=len(data):
        h=data[p:p+60]; name=h[:16].decode('latin1').strip(); size=int(h[48:58]); body=data[p+60:p+60+size]
        if name=='//': longnames=body
        elif name not in ('/',''):
            if name.startswith('/') and name[1:].isdigit():
                o=int(name[1:]); name=longnames[o:longnames.index(b'\0',o) if b'\0' in longnames[o:] else len(longnames)].decode('latin1')
            out.append((name,body))
        p+=60+size+(size&1)
    return out
def coff_text(obj):
    mach,nsec,_,symptr,nsym,opt,_=struct.unpack_from('<HHIIIHH',obj,0)
    if mach!=0x14c: return []
    res=[]
    # symbol names per section
    strtab=symptr+nsym*18
    names={}
    i=0
    while i<nsym:
        e=obj[symptr+i*18:symptr+i*18+18]
        nm=e[:8]
        if nm[:4]==b'\0\0\0\0':
            o=struct.unpack_from('<I',nm,4)[0]; s=obj[strtab+o:obj.index(b'\0',strtab+o)]
        else: s=nm.rstrip(b'\0')
        val,sec,typ,cls,aux=struct.unpack_from('<IhHBB',e,8)
        if sec>0 and cls==2 and val==0: names.setdefault(sec,s.decode('latin1'))
        i+=1+aux
    for k in range(nsec):
        sh=obj[20+opt+k*40:20+opt+k*40+40]
        nm=sh[:8].rstrip(b'\0').decode('latin1'); size,ptr,rptr,_,nrel=struct.unpack_from('<IIIIH',sh,16); ch=struct.unpack_from('<I',sh,36)[0]
        if not (ch&0x20) or size==0: continue
        b=bytearray(obj[ptr:ptr+size]); mask=[True]*size
        for r in range(nrel):
            va,si,ty=struct.unpack_from('<IIH',obj,rptr+r*10)
            for j in range(4):
                if va+j<size: mask[va+j]=False
        res.append((names.get(k+1,nm),bytes(b),mask))
    return res
def main(lib,exe,lo,hi):
    pe=pefile.PE(exe); base=pe.OPTIONAL_HEADER.ImageBase
    t=[s for s in pe.sections if s.Name.startswith(b'.text')][0]
    tva=base+t.VirtualAddress; tdat=t.get_data()
    data=open(lib,'rb').read()
    tot=0; hit=0; nf=0; nh=0; covered=set(); misses=[]
    for mname,obj in ar_members(data):
        for fname,b,mask in coff_text(obj):
            if len(b)<8: continue
            nf+=1; tot+=len(b)
            pat=b''.join(re.escape(bytes([c])) if m else b'.' for c,m in zip(b,mask))
            ms=[m.start() for m in re.finditer(pat,tdat,re.S)]
            ms=[x for x in ms if lo<=tva+x<hi]
            if ms:
                nh+=1; hit+=len(b)
                for x in ms[:1]: covered.update(range(tva+x,tva+x+len(b)))
            else: misses.append((mname.split('\\')[-1],fname,len(b)))
    print(f'{lib}: functions {nh}/{nf} found, bytes {hit}/{tot}; covered {len(covered)} of range {hi-lo}')
    for m in sorted(misses,key=lambda x:-x[2])[:15]: print('  miss',m)
if __name__=='__main__':
    if len(sys.argv)<5: sys.exit(__doc__)
    main(sys.argv[1],sys.argv[2],int(sys.argv[3],16),int(sys.argv[4],16))
