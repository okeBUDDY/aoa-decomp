#!/usr/bin/env python3
"""tools/checkdefines.py [ROOT]: reports constants whose name isn't unique, which no compiler and no comparison with the exe shows:
  several values   a #define name with different values in different files
  repeats header   a .cpp that defines a name again that a header of ours has; it quietly changes every use in that file
A suffix u and the case of hex digits make no difference. src/Xaudio has only marks and is left out. The exit code is 1 if there is something to report."""
import glob,os,re,sys
from collections import defaultdict
# Names of the Windows and DirectX headers: each file has to set them itself, in front of the #include.
ALLOWED={'DIRECTINPUT_VERSION','D3D_OVERLOADS','STRICT','INITGUID'}
DEFINE=re.compile(r'^[ \t]*#[ \t]*define[ \t]+(\w+)(\([^)]*\))?((?:.*\\\n)*.*)',re.M)
def norm(v):
    v=re.sub(r'/\*.*?\*/|//.*','',v.replace('\\\n',' '),flags=re.S)
    v=re.sub(r'\b(0x[0-9a-f]+|\d+)u\b',r'\1',v,flags=re.I)
    return ' '.join(re.sub(r'\b0x[0-9a-f]+',lambda m:'0x'+(m[0][2:].lstrip('0') or '0').upper(),v,flags=re.I).split())
def main():
    root=sys.argv[1] if len(sys.argv)>1 else os.path.join(os.path.dirname(os.path.abspath(__file__)),'..')
    names=defaultdict(dict)                      # name: {file: (line, value)}
    for f in sorted(glob.glob(root+'/src/**/*',recursive=True)):
        if not f.endswith(('.cpp','.hpp','.h')) or '/Xaudio/' in f: continue
        t=open(f,encoding='latin-1').read(); short=os.path.relpath(f,root)
        for m in DEFINE.finditer(t):
            v=norm((m[2] or '')+m[3])
            if v and m[1] not in ALLOWED: names[m[1]].setdefault(short,(t.count('\n',0,m.start())+1,v))
    bad=0
    for name,d in sorted(names.items()):
        headers=[f for f in d if not f.endswith('.cpp')]
        if len({v for _,v in d.values()})>1: what='several values'
        elif headers and len(d)>len(headers): what='repeats header'
        else: continue
        bad+=1; print(f'{name}: {what}')
        for f,(n,v) in d.items(): print(f'  {f}:{n}: {v[:80]}')
    print(f'{len(names)} constants and macros, {bad} without a name of their own')
    return 1 if bad else 0
if __name__=='__main__': sys.exit(main())
