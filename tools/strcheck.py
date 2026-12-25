#!/usr/bin/env python3
"""tools/strcheck.py (after tools/checkall.sh): for every function that matches (build/check_full.log), compares the text of the string and float constants that it uses with the exe's.
check.py masks these addresses, so a wrong letter in a string still counts as a match. Near misses are compared by the texts that only one side has."""
import sys,os,re,struct
from collections import defaultdict
R=os.getcwd(); sys.path.insert(0,R+'/tools')
import objdiff,check; from coff import Obj
IMG,IB=objdiff.exe_image(R+'/orig/AoAClient.exe'); IMG=bytes(IMG); L=defaultdict(list)
for l in open(R+'/build/check_full.log',errors='replace'):
    m=re.match(r'(OK|FAIL)\s+([0-9a-fA-F]{8})\s+\d+\s+(.*)\[src/(.*)\.\w+\]',l)
    if m: L[m[4]].append((m[1],int(m[2],16),[w for w in m[3].split() if not w.isdigit()][0]))
BAD=set()
isfile=lambda b:re.search(rb'\.(cpp|hpp|h|c)$',b,re.I); n=bad=0
def eq(a,b): return a==b or isfile(a) and isfile(b) and re.split(rb'[\\/]',a)[-1].lower()==re.split(rb'[\\/]',b)[-1].lower()
for src,F in sorted(L.items()):
    try: ob=Obj(open(R+'/build/obj/'+src+'.obj','rb').read(),src)
    except Exception: print('no object',src); continue
    own={id(s):x for x in ob.sections for s in x.syms}; pl={s.name:(x,s.value) for x in ob.sections if x.name.startswith('.text') for s in x.syms if objdiff.is_func(s)}
    for ok,ad,sy in F:
        if sy not in pl: continue
        x,o=pl[sy]; z=objdiff.func_size(x,o); mine=set()
        for rva,si,ty in x.relocs:
            s=ob.symbols[si]
            if not o<=rva<o+z or ty!=6 or not s.name.startswith(('??_C@','__real@')) or id(s) not in own: continue
            d=own[id(s)].data[s.value:]; real=s.name.startswith('__real'); a=struct.unpack_from('<i',x.data,rva)[0]; d=d[a:]
            if real: t=bytes(d[:int(s.name[7])])
            else: t=bytes(d).split(b'\0')[0]
            if ok=='OK':
                v=struct.unpack_from('<I',IMG,ad+rva-o-IB)[0]-IB; e=IMG[v:v+len(t)] if real else IMG[v:].split(b'\0',1)[0] if False else (IMG[v:v+len(t)] if real else IMG[v:IMG.index(b'\0',v)]); n+=1
                if not eq(e,t): bad+=1; BAD.add(ad); print('%06x %s: exe %r, ours %r'%(ad,sy.split('@@')[0].strip('?'),e,t))
            elif not real and not isfile(t): mine.add(t)
        if ok=='FAIL':
            e=set(); q=check.orig_size(ad) or 0; b=IMG[ad-IB:ad-IB+q]
            for k in range(len(b)-3):
                v=struct.unpack_from('<I',b,k)[0]
                if 0x5bc000<=v<0x5e6000:
                    s=IMG[v-IB:IMG.index(b'\0',v-IB)]
                    if len(s)>3 and all(c in b'\r\n\t' or 32<=c<127 for c in s) and not isfile(s) : e.add(s)
            for t in mine:
                if len(t)>3 and t not in e: bad+=1; print('%06x %s near miss, only ours: %r'%(ad,sy.split('@@')[0].strip('?'),t))
print(n,'constants compared,',bad,'differ; matching functions with a wrong text or number:',len(BAD))
