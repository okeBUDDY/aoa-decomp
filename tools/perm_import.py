#!/usr/bin/env python3
"""Set up a decomp-permuter directory for one annotated C++ function.

usage: tools/perm_import.py SRC.cpp 0xADDR [outdir]

decomp-permuter (https://github.com/simonlindholm/decomp-permuter) parses C
with pycparser, so the C++ around the function is hidden from it:
  - everything before and after the function goes into
    `#pragma _permuter b64literal` lines, which the permuter pastes back
    verbatim after it has printed the permuted C;
  - the real C++ header is PERM_IGNORE'd and a C-shaped stand-in header is
    PERM_PRETEND'ed;
  - `A::B` / `::B` in the body become `A__B` / `G__B`, with #defines for them
    in the hidden prelude;
  - type names used in the body get PERM_PRETEND typedefs;
  - `#line N` becomes a b64literal pragma so assert line immediates survive;
  - single-line statements the C parser can't take (new/delete, templates,
    references, constructor-style declarations, C++ casts) are PERM_IGNORE'd.
If the result still doesn't parse, edit base.c by hand: `permuter.py DIR
--debug` shows the parse error and the base score.

compile.sh compiles a candidate with VC6 (tools/perm_compile.py) and target.o
holds the original bytes; both are normalised by tools/perm_norm.py and
wrapped as ELF i386 objects so the permuter's x86 objdump scorer can read them.
"""
import sys, os, re, base64, shutil, subprocess
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, 'tools'))
import check
import perm_norm

PERMUTER = os.environ.get('PERMUTER') or os.path.join(os.path.dirname(ROOT), 'ext', 'decomp-permuter')

def b64(text):
    # process_pragmas adds a newline after the decoded text
    if text.endswith('\n'):
        text = text[:-1]
    return '#pragma _permuter b64literal %s\n' % base64.b64encode(text.encode('latin1')).decode()

def find_function(lines, addr):
    """(header_start, body_open, body_end) line indices of the definition after the annotation"""
    ann = re.compile(r'//\s*(?:FUNCTION|TEMPLATE|STUB):\s*AOA_2_8_0\s+0x0*%x\b' % addr, re.I)
    for i, l in enumerate(lines):
        if ann.search(l):
            break
    else:
        raise SystemExit('no mark for 0x%x in file' % addr)
    j = i
    while lines[j].strip().startswith('//') or not lines[j].strip():
        j += 1
    start = j
    k = j
    while '{' not in lines[k]:
        k += 1
    depth = 0
    for m in range(k, len(lines)):
        code = re.sub(r'"(\\.|[^"\\])*"|\'(\\.|[^\'\\])*\'|//.*', '', lines[m])
        depth += code.count('{') - code.count('}')
        if depth == 0:
            return start, k, m
    raise SystemExit('unbalanced braces')

CPP_ONLY = re.compile(r'\bnew\b|\bdelete\b|\w<[\w\s\*,]+>|\b(static|reinterpret|const)_cast\b|\boperator\b|\btemplate\b')

def c_header(header):
    h = ' '.join(header.split())
    h = re.sub(r'\)\s*const\b', ')', h)
    h = h.replace('&', '*')
    m = re.match(r'(.*?)(\w+)::(~?)(\w+)\s*\((.*)\)\s*$', h)
    if not m:                                    # a free function
        m = re.match(r'(.*?)(\w+)\s*\((.*)\)\s*$', h)
        if not m:
            return h.replace('::', '__'), None
        ret = re.sub(r'\b(static|inline|CALLBACK|WINAPI|__cdecl|__stdcall)\b', '', m.group(1)).strip() or 'void'
        return '%s %s(%s)' % (ret, m.group(2), m.group(3).strip() or 'void'), m.group(2)
    ret, cls, tilde, meth, params = m.groups()
    ret = ret.strip() or 'void'
    for kw in ('virtual', 'static', 'inline'):
        ret = re.sub(r'\b%s\b' % kw, '', ret).strip()
    name = '%s__%s%s' % (cls, 'D_' if tilde else '', meth)
    params = params.strip()
    return '%s %s(%s)' % (ret, name, params or 'void'), name

def top_commas(text):
    """escape commas outside parentheses as (,) for a PERM macro argument"""
    out, depth = [], 0
    for ch in text:
        if ch == '(': depth += 1
        elif ch == ')': depth -= 1
        out.append('(,)' if ch == ',' and depth == 0 else ch)
    return ''.join(out)

def convert_body(body, defines):
    out = []
    for line in body:
        s = line.rstrip('\n')
        m = re.match(r'\s*#\s*line\s+(\d+)', s)
        if m:
            out.append(b64('#line %s\n' % m.group(1)))
            continue
        code = re.sub(r'//.*', '', s)
        def scoped(m):
            a, b = m.group(1), m.group(2)
            if a:
                name = '%s__%s' % (a, b); defines[name] = '%s::%s' % (a, b)
            else:
                name = 'G__%s' % b; defines[name] = '::%s' % b
            return name
        code = re.sub(r'(?:\b(\w+))?::(\w+)', scoped, code)
        st = code.strip()
        decl_ctor = re.match(r'^[A-Z]\w*\s+\w+\s*\(.*\)\s*;$', st)   # CStr s("x");
        ref_decl = re.match(r'^(const\s+)?\w+\s*&\s*\w+\s*=', st)
        if st.endswith(';') and (CPP_ONLY.search(st) or decl_ctor or ref_decl) and st.count(';') == 1:
            indent = code[:len(code) - len(code.lstrip())]
            out.append('%sPERM_IGNORE(%s)\n' % (indent, top_commas(st)))
            continue
        out.append(code + '\n')
    return out

WIN_TYPES = set('''BOOL BYTE WORD DWORD UINT INT LONG ULONG SHORT USHORT CHAR UCHAR FLOAT
HWND HDC HFONT HICON HBITMAP HINSTANCE HMODULE HANDLE HRESULT LRESULT WPARAM LPARAM
RECT POINT SIZE LPRECT LPPOINT LPCSTR LPSTR LPCTSTR LPTSTR LPVOID LPCVOID MSG
LARGE_INTEGER CString CRect CPoint CSize CWnd CDialog CComboBox CListCtrl CButton'''.split())

KEYWORDS = set('''break continue default return else case goto sizeof delete new const unsigned signed int char short
long float double void struct union enum static volatile register if while for do switch
this true false NULL'''.split())

def type_names(text):
    """identifiers used as types: in declarations or casts"""
    names = set()
    # declarations: at statement/parameter start, `T* x`, `T x;`, `T x =`, `T x,` `T x)`
    for m in re.finditer(r'(?:^|(?<=[;{}(,]))\s*(?:const\s+)?([A-Za-z_]\w*)\s*(\*+\s*|\s+)([A-Za-z_]\w*)(?=\s*[;=,)\[(])', text, re.M):
        names.add(m.group(1))
    # casts: (T*)x, (T)x
    for m in re.finditer(r'\(\s*([A-Za-z_]\w*)\s*(\**)\s*\)\s*([A-Za-z_(&*-])', text):
        if m.group(2) or m.group(1) in WIN_TYPES or re.match(r'[A-Z]', m.group(1)):
            names.add(m.group(1))
    for w in re.findall(r'\b\w+\b', text):
        if w in WIN_TYPES or w == 'bool':
            names.add(w)
    return names - KEYWORDS

def hungarian(name):
    """C type for an identifier from its Hungarian prefix (parser-side only)"""
    n = name[2:] if name.startswith('m_') else name
    n = n[2:] if n.startswith('g_') else n
    if re.match(r'(pp|pc|p|lp)[A-Z_]', n):
        return 'PermAny*'
    if re.match(r'(sz|pcs|psz|ac)[A-Z_]', n):
        return 'char*'
    if re.match(r'f[A-Z]', n):
        return 'float'
    if re.match(r'(rc|c|s|pt|a|st)[A-Z]', n):
        return 'PermAny'
    return 'int'

def type_model(text, names, fake):
    """PERM_PRETEND declarations that give the permuter's type inference a
    complete (if approximate) model: every class is one struct PermAny that
    has every field the body touches, typed from its Hungarian prefix, and
    every free identifier (implicit members, globals, macros, functions)
    becomes a global of the same guessed type."""
    code = re.sub(r'"(\\.|[^"\\])*"|\'(\\.|[^\'\\])*\'', '0', text)
    code = re.sub(r'#pragma.*', '', code)
    called_ptr = set(m.group(1) for m in re.finditer(r'\b(\w+)\s*\([^()]*(?:\([^()]*\)[^()]*)*\)\s*(->|\.|\[)', code))
    fields, methods = {}, {}
    for m in re.finditer(r'(?:->|\.)\s*([A-Za-z_]\w*)\s*(\()?', code):
        (methods if m.group(2) else fields)[m.group(1)] = True
    locals_ = set(m.group(1) for m in re.finditer(r'(?:^|(?<=[;{}(,]))\s*(?:const\s+)?[A-Za-z_]\w*\s*(?:\*+\s*|\s+)([A-Za-z_]\w*)(?=\s*[;=,)\[])', code, re.M))
    free_fn, free_var = set(), set()
    for m in re.finditer(r'(?<![\w.>])([A-Za-z_]\w*)\b\s*(\()?', code):
        w = m.group(1)
        if w in KEYWORDS or w in names or w in locals_ or w == fake_name(fake) or w.startswith('PERM_'):
            continue
        if re.match(r'\d', w):
            continue
        prev = code[max(0, m.start() - 2):m.start()]
        if prev.endswith('.') or prev.endswith('->'):
            continue
        (free_fn if m.group(2) else free_var).add(w)
    free_var -= free_fn
    def ftype(w):
        return 'PermAny*' if w in called_ptr else 'int'
    indexed = set(re.findall(r'\b(\w+)\s*\[', code))
    def vtype(w):
        t = hungarian(w)
        return 'int*' if w in indexed and not t.endswith('*') else t
    decls = []
    body = ['%s %s;' % (vtype(f), f) for f in sorted(fields) if f not in methods]
    body += ['%s (*%s)();' % (ftype(f), f) for f in sorted(methods)]
    decls.append('struct PermAny { int perm_dummy; %s };' % ' '.join(body))
    decls.append('PermAny* this;')
    decls += ['%s %s;' % (vtype(v), v) for v in sorted(free_var) if v not in ('this', 'true', 'false', 'NULL')]
    decls += ['int true; int false; int NULL;']
    decls += ['%s %s();' % (ftype(f), f) for f in sorted(free_fn)]
    return ''.join('PERM_PRETEND(%s)\n' % top_commas(d) for d in decls)

def fake_name(fake):
    m = re.search(r'(\w+)\s*\(', fake)
    return m.group(1) if m else ''

# Passes that only produce junk we wouldn't keep (no-op arithmetic, removed
# code) or that touch the PERM_PRETEND type model, which VC6 never sees.
WEIGHTS = """
[weight_overrides]
perm_add_mask = 0
perm_xor_zero = 0
perm_mult_zero = 0
perm_dummy_comma_expr = 0
perm_add_self_assignment = 0
perm_duplicate_assignment = 0
perm_pad_var_decl = 0
perm_remove_ast = 0
perm_randomize_external_type = 0
perm_randomize_function_type = 0
perm_float_literal = 0
perm_sameline = 0
perm_inline = 0
perm_alias_array = 0
"""

def main():
    src, addr = os.path.abspath(sys.argv[1]), int(sys.argv[2], 16)
    lines = open(src, encoding='latin1').readlines()
    hs, bo, be = find_function(lines, addr)
    header = ''.join(lines[hs:bo]) + lines[bo].split('{', 1)[0]
    after_brace = lines[bo].split('{', 1)[1]
    fake, fname = c_header(header)
    if not fname:
        raise SystemExit('could not parse header: %s' % header)
    outdir = sys.argv[3] if len(sys.argv) > 3 else os.path.join(ROOT, 'permuter', '%s_%x' % (fname, addr))
    os.makedirs(outdir, exist_ok=True)

    # mangled symbol and current byte diff from the real build
    res = [r for r in check.check_file(src, False) if r[0] == addr]
    if not res or res[0][3] < 0:
        raise SystemExit('function does not compile / no symbol: %r' % res)
    _, symbol, size, diff = res[0]

    defines = {}
    body = convert_body([after_brace] + lines[bo + 1:be] + [lines[be].rsplit('}', 1)[0]], defines)
    names = type_names(fake + ' {\n' + ''.join(body)) - set(defines)
    pre = ''.join(lines[:hs])
    pre += ''.join('#define %s %s\n' % kv for kv in sorted(defines.items()))
    pre += '#line %d\n' % (hs + 1)
    post = '#line %d\n' % (be + 2) + ''.join(lines[be + 1:])
    out = [b64(pre), 'PERM_PRETEND(typedef struct PermAny PermAny;)\n']
    out += ['PERM_PRETEND(typedef %s %s;)\n' % ('int' if n in WIN_TYPES and not n.startswith('C') or n == 'bool' else 'struct PermAny', n)
            for n in sorted(names)]
    out.append(type_model(''.join(body), names, fake))
    # the pretend header takes the opening brace with it: PERM_PRETEND's closing
    # pragma then lands inside the body, where pycparser accepts it
    out.append('PERM_IGNORE(%s {) PERM_PRETEND(%s {)\n' % (top_commas(' '.join(header.split())), top_commas(fake)))
    out += body
    out.append('}\n')
    out.append(b64(post))
    open(os.path.join(outdir, 'base.c'), 'w', encoding='latin1').write(''.join(out))
    open(os.path.join(outdir, 'function.txt'), 'w').write(fname + '\n')

    rel = os.path.relpath(src, ROOT)
    cl = os.path.dirname(shutil.which('cl') or sys.exit('cl is not in PATH, see README "Setup"'))
    with open(os.path.join(outdir, 'compile.sh'), 'w') as f:
        f.write('#!/bin/bash\n# usage: compile.sh in.c -o out.o\n'
                'export PATH=%s:$PATH\n'
                'exec python3 %s "$1" "$3" %s %s\n' % (cl, os.path.join(ROOT, 'tools', 'perm_compile.py'), rel, symbol))
    os.chmod(os.path.join(outdir, 'compile.sh'), 0o755)
    open(os.path.join(outdir, 'settings.toml'), 'w').write('func_name = "%s"\ncompiler_type = "base"\n%s' % (fname, WEIGHTS))
    perm_norm.write_target(addr, os.path.join(outdir, 'target.o'))
    print('%s: %s %s (%d bytes, %d differ now)' % (outdir, symbol, fname, size, diff))
    print('check:  python3 %s/permuter.py %s --debug' % (PERMUTER, outdir))
    print('run:    python3 %s/permuter.py %s -j4' % (PERMUTER, outdir))

if __name__ == '__main__':
    main()
