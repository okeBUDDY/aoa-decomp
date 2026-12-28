#!/usr/bin/env python3
"""Puts the layout of .clang-format on the sources: python3 tools/layout.py [-n] [FILES]     (default: all of src/)

Four things that clang-format alone gets wrong:
- An assert stores __LINE__. Its number comes from the #line row right above it, else from the same assert in the commit where the
  branch left main (so new rows above it do no harm), else from where it stands. #line rows with a number only are made here;
  rows that name a file stay where they are. "#line LINE_IN(80, 80, 83)", for builds with other lines, counts as line 80 and stays.
- A text in AOA_ASSERT(..) is compiled as it stands, blanks and hexadecimal digits too. Where the format would change it, the
  assert stands between "// clang-format off" and "on".
- The marks of reccmp (tools/marks.py) stay as they are.
- Hexadecimal digits are uppercase, in the comments too; not in texts, asserts and mangled names.
The order of #include rows between "// clang-format off" and "on" is kept. src/Xaudio includes the SDK's source and is left alone.
A long comment behind a declaration goes above it where the format would break "TYPE NAME;" in two instead.
-n only lists the files that would change. clang-format 23.1.8 (pip install clang-format==23.1.8), or its path in CLANG_FORMAT."""
import difflib, glob, os, re, shutil, subprocess, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
VENV = os.environ.get('CLANG_FORMAT_VENV') or os.path.join(os.path.dirname(ROOT), 'ext', 'cf-venv')     # as in tools/setup.sh
CF = os.environ.get('CLANG_FORMAT') or shutil.which('clang-format', path=os.path.join(VENV, 'bin')) or 'clang-format'
OFF, ON = '// clang-format off', '// clang-format on'
TOKEN = re.compile(r'//(?:\\\n|[^\n])*|/\*.*?\*/|"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'|0[xX][0-9a-fA-F]+[uUlL]*|\.?\d(?:[\w.]|(?<=[eE])[+-])*|[A-Za-z_]\w*|\\\n|\s+|.', re.S)
LINE = re.compile(r'[ \t]*#[ \t]*line[ \t]+(\d+)[ \t]*("[^\n]*)?$')
MOVED = re.compile(r'(?m)^[ \t]*#[ \t]*line[ \t]+(LINE_IN(?:_4)?\((\d+),[^)\n]*\))[ \t]*$')     # AoAAssert.hpp; the first number is that of 2.8.0
SENSITIVE = {'__LINE__', 'AOA_ASSERT', 'AOA_WARN_IF_NOT', 'DX_ASSERT_LOG', 'CHECK_SOUND', 'CHECK_SOUND_RETURN'}     # the macros that use __LINE__

def tokens(text):
    """[(token, offset)] with comments and blanks"""
    return [(m[0], m.start()) for m in TOKEN.finditer(text)]

def close(toks, i):
    """the place of the bracket that closes the first one behind token i"""
    depth = 0
    for k in range(i + 1, len(toks)):
        if toks[k][0] == '(': depth += 1
        elif toks[k][0] == ')':
            depth -= 1
            if not depth: return k
    raise ValueError('open bracket')

def hold(text, why='the order decides how VC6 compiles the file (docs/pch.md)'):
    """puts the #include rows at the top of a file between off and on, all of them"""
    rows = text.split('\n'); inc = [i for i, l in enumerate(rows[:90]) if re.match(r'#[ \t]*include', l)]
    end = next((i for i, l in enumerate(rows) if inc and i > inc[0] and l.strip() and not l.startswith(('//', '#'))), len(rows))
    inc = [i for i in inc if i < end]
    if not inc: return text
    part = [l for l in rows[inc[0]:inc[-1] + 1] if not l.startswith((OFF, ON))]; a, b = inc[0], inc[-1] + 1
    if a and rows[a - 1].startswith(OFF): a -= 1
    if b < len(rows) and rows[b] == ON: b += 1
    return '\n'.join(rows[:a] + [OFF + ': ' + why] + part + [ON] + rows[b:])

def defines(text):
    """the places of the #define rows with what follows them"""
    return [(m.start(), m.end()) for m in re.finditer(r'(?m)^[ \t]*#[ \t]*define\b(?:[^\n]*\\\n)*[^\n]*', text)]

def uses(text, toks=None):
    """[(row, column of the token, token index)] of what stores a line number, outside of #define"""
    toks = toks or tokens(text); skip = defines(text); out = []; row = 0; last = 0; end = -1
    for i, (t, o) in enumerate(toks):
        if t in SENSITIVE and not any(a <= o < b for a, b in skip) and i > end:
            if t == '__LINE__': k = i
            else: k = end = close(toks, i)                 # VC6 takes the row of the closing bracket
            row += text.count('\n', last, toks[k][1]); last = toks[k][1]; out.append((row, i, k))
    return out

def plain(text):
    """#line rows with decimal numbers, and the file's name only where it changes"""
    out = []; name = None; text = MOVED.sub(r'#line \2', text)
    for l in text.split('\n'):
        m = re.match(r'[ \t]*#[ \t]*line[ \t]+(\w+)[ \t]*("[^"\n]*")?[ \t]*$', l)
        if m:
            l = '#line %d' % int(m[1], 0)
            if m[2] and m[2] != name: l += ' ' + m[2]; name = m[2]
        out.append(l)
    return '\n'.join(out)

def numbers(text):
    """the effective line of each row"""
    out = []; n = 1
    for l in text.split('\n'):
        m = LINE.match(l); out.append(n); n = int(m[1]) if m else n + 1
    return out

def git(*args):
    r = subprocess.run(['git', '-C', ROOT] + list(args), capture_output=True)
    return r.stdout.decode('latin1') if not r.returncode else ''

def wanted(text, path):
    """the line that each use of __LINE__ should have"""
    def keys(text, toks, use): return [re.sub(r'[\\\s]+', '', ''.join(t for t, _ in toks[i:k + 1])).lower() for _, i, k in use]
    toks = tokens(text); use = uses(text, toks); num = numbers(text); want = [num[r] for r, _, _ in use]
    old = plain(git('show', (git('merge-base', 'HEAD', 'origin/main').strip() or 'HEAD') + ':' + path).replace('\r\n', '\n')) if use else ''
    if not old: return want
    rows = text.split('\n'); otoks = tokens(old); ouse = uses(old, otoks); onum = numbers(old)
    for a, b, n in difflib.SequenceMatcher(None, keys(text, toks, use), keys(old, otoks, ouse), autojunk=False).get_matching_blocks():
        for j in range(n):
            r = text.count('\n', 0, toks[use[a + j][1]][1]); own = r and LINE.match(rows[r - 1])
            if not (own and not own[2]): want[a + j] = onum[ouse[b + j][0]]
    return want

def upper(text):
    """hexadecimal digits in uppercase"""
    out = []; toks = tokens(text); keep = -1
    for i, (t, o) in enumerate(toks):
        if t in SENSITIVE and t != '__LINE__' and i > keep:
            try: keep = close(toks, i)
            except ValueError: pass
        if i > keep:
            if re.match(r'0[xX]', t): t = '0x' + re.match(r'0[xX]([0-9a-fA-F]+)', t)[1].upper() + re.match(r'0[xX][0-9a-fA-F]+(.*)', t)[1]
            elif t.startswith(('//', '/*')) and not re.match(r'//[ \t]*[?_@$]', t):
                t = re.sub(r'\b0[xX]([0-9a-fA-F]+)\b', lambda m: '0x' + m[1].upper(), t)
        out.append(t)
    return ''.join(out)

def texts(text):
    """the texts of the asserts as the preprocessor makes them"""
    toks = tokens(text); out = []
    for _, i, k in uses(text, toks):
        if toks[i][0] != '__LINE__':
            exp = ''.join(t for t, _ in toks[i + 1:k]).strip()[1:]
            out.append(re.sub(r'(?:\\\n|\s)+', ' ', exp).strip())
    return out

KEEP = re.compile(r'[ \t]*//[ \t]*((FUNCTION|SYNTHETIC|TEMPLATE|LIBRARY|STUB|VTABLE|GLOBAL|FLAGS|NEAR MISS)\b|[?_@$]\S*[ \t]*$|clang-format|[-*] |[-=]{4}|$)')

def wrap(text, width=80):
    """breaks comment rows that are too long. clang-format would push their ends into the row below, also into a mark"""
    out = []; rows = text.split('\n'); i = 0; off = False
    while i < len(rows):
        l = rows[i]; i += 1; off = l.strip().startswith(OFF) or off and l.strip() != ON
        if off: out.append(l); continue
        m = re.match(r'([ \t]*//[ \t]*)(.*)$', l)
        if not m or len(l) <= width or re.match(r'[ \t]*//[ \t]*[?_@$]\S*[ \t]*$', l): out.append(l); continue
        head = m[1]; hang = head + '  ' if re.match(r'[-*] ', m[2]) else head; words = m[2].split(' '); cur = head + words.pop(0)
        while words:
            if len(cur) + 1 + len(words[0]) <= width: cur += ' ' + words.pop(0)
            else: out.append(cur); cur = hang + words.pop(0)
        # the end goes on in the next row if that one belongs to the same sentence
        n = re.match(r'([ \t]*//[ \t]*)(\S.*)$', rows[i]) if i < len(rows) else None
        if n and n[1] == hang and not KEEP.match(rows[i]) and not (re.search(r'[.:;]$', cur) and not n[2][0].islower()): rows[i] = cur + ' ' + n[2]
        else: out.append(cur)
    return '\n'.join(out)

def run(text, path, sort=True):
    with open(os.path.join(ROOT, '.clang-format')) as f: style = ', '.join(l.strip() for l in f if ':' in l)
    text = clang(wrap(clang(text, path, ['--sort-includes=0', '--style={%s, ReflowComments: Never}' % style])), path, [] if sort else ['--sort-includes=0'])
    new = join(text)
    return text if new == text else run(new, path, sort)

SPLIT = re.compile(r'(?m)^([ \t]*)((?:(?:static|extern|unsigned|const|volatile|class|struct) )*[A-Za-z_]\w*[*&]*)\n[ \t]*([^\s;(){}#/][^\n;(){}#/]*;)[ \t]+(//[^\n]*(?:\n[ \t]+//[^\n]*)*)')

DEFINE = re.compile(r'(?m)^(#define \w+)[ \t]*\\\n[ \t]*([^\n\\]*?)[ \t]+(//[^\n]*(?:\n[ \t]+//[^\n]*)*)$')

def join(text):
    """puts the comment behind a declaration or #define above it, where the format breaks that in two for its sake"""
    text = DEFINE.sub(lambda m: re.sub(r'\n[ \t]+', '\n', m[3]) + '\n' + m[1] + ' ' + m[2], text)
    while 1:
        m = next((m for m in SPLIT.finditer(text) if m[2] not in ('else', 'do', 'return', 'public', 'private')), None)
        if not m: return text
        at = m.start(); note = [m[4].split('\n')[0]]; far = text.rfind('\n', 0, m.start(4)); col = m.start(4) - far; end = m.start(4) + len(note[0])
        for l in text[end + 1:m.end()].split('\n') if end < m.end() else ():     # only the rows that go on below the comment itself
            if l.index('//') + 1 != col: break
            note.append(l.strip()); end += 1 + len(l)
        while 1:                                                    # above the marks, which stand right in front
            prev = text.rfind('\n', 0, at - 1) + 1
            if not at or not re.match(r'[ \t]*//[ \t]*((GLOBAL|VTABLE|FUNCTION|SYNTHETIC|TEMPLATE|STUB):|[?_@$])', text[prev:at]): break
            at = prev
        text = text[:at] + ''.join(m[1] + n + '\n' for n in note) + text[at:m.start()] + m[1] + m[2] + ' ' + m[3] + text[end:]

def clang(text, path, style):
    r = subprocess.run([CF, '--assume-filename=' + path] + style, input=text.encode('latin1'), capture_output=True, cwd=ROOT)
    if r.returncode: raise SystemExit(path + ': ' + r.stderr.decode('latin1'))
    return r.stdout.decode('latin1')

def layout(text, path, sort=True):
    text = text.replace('\r\n', '\n'); moved = {int(m[2]): m[1] for m in MOVED.finditer(text)}
    text = plain(text); want = wanted(text, path)
    text = upper(text)
    text = '\n'.join(l for l in text.split('\n') if not (LINE.match(l) and not LINE.match(l)[2]))
    before = texts(text); new = run(text, path, sort)
    if texts(new) != before:                                        # keep those asserts as they were written
        toks = tokens(text); a, b = texts(new), before; j = 0; out = text; add = []
        for row, i, k in uses(text, toks):
            if toks[i][0] == '__LINE__': continue
            if a[j] != b[j]: add.append((toks[i][1], toks[k][1] + 1))
            j += 1
        for s, e in reversed(add):
            s = out.rfind('\n', 0, s) + 1; e = out.find('\n', e)
            if OFF not in out[max(0, s - 60):s]: out = out[:s] + OFF + ': the text is compiled\n' + out[s:e] + '\n' + ON + out[e:]
        text = out; new = run(text, path, sort)
        new = re.sub(r'(?m)^( *)(%s.*\n) *' % re.escape(OFF + ': the text is compiled'), r'\1\2\1', new)
        if texts(new) != before: raise SystemExit(path + ': the text of an assert changes')
    new = lines(new, want, path, moved)
    left = set(moved) - {int(m) for m in re.findall(r'(?m)^#line (\d+)$', new)}
    if left: raise SystemExit('%s: no place for LINE_IN of line %s' % (path, sorted(left)))
    return re.sub(r'(?m)^#line (\d+)$', lambda m: '#line ' + moved.get(int(m[1]), m[1]), new)

def lines(text, want, path, moved=()):
    """sets the #line rows; the numbers in moved get one even where the count is right without"""
    toks = tokens(text); use = uses(text, toks); rows = text.split('\n')
    if len(use) != len(want): raise SystemExit('%s: %d uses of __LINE__, before %d' % (path, len(use), len(want)))
    depth = [0]; d = 0                                              # open brackets at the start of each row
    for t, o in toks:
        if t in '([' : d += 1
        elif t in ')]': d -= 1
        depth += [d] * t.count('\n')
    n = 1; out = []; at = {}
    for (r, _, _), w in zip(use, want): at.setdefault(r, w)
    starts = {}
    for r, w in at.items():
        s = r
        while s and depth[s] > 0: s -= 1
        starts.setdefault(s, []).append((r, w))
    level = []                              # open #if blocks but a header's guard (None), true: with a #line in it
    pending = None                                                  # a row with a file name whose number nothing has used yet
    for i, l in enumerate(rows):
        for r, w in starts.get(i, ())[:1] if i in starts else ():
            if n is None: out.append('#line %d' % (w - (r - i))); n = w - (r - i)
            elif n + r - i != w or w - (r - i) in moved:
                if w - (r - i) in moved: out.append('#line %d' % (w - (r - i)))
                elif pending is not None:
                    k, base = pending; new = int(LINE.match(out[k])[1]) + w - (n + r - i)
                    if new > 0: out[k] = re.sub(r'(line[ \t]+)\d+', lambda m: m[1] + str(new), out[k], count=1)
                    else: out.append('#line %d' % (w - (r - i)))
                else: out.append('#line %d' % (w - (r - i)))
                n = w - (r - i)
            pending = None
        m = LINE.match(l); out.append(l)
        if m:
            n = int(m[1]); level = [v if v is None else True for v in level]; pending = (len(out) - 1, n) if m[2] and i > 1 and not any(level) else None
        elif n is not None: n += 1
        if re.match(r'[ \t]*#[ \t]*if', l): level.append(None if re.match(r'#ifndef \w+_H(PP)?_*$', l) else False)
        elif re.match(r'[ \t]*#[ \t]*endif', l) and level.pop(): n = None; pending = None
    new = '\n'.join(out); num = numbers(new); got = [num[r] for r, _, _ in uses(new)]
    if got != want: raise SystemExit('%s: the lines of the asserts differ: %s' % (path, [(a, b) for a, b in zip(want, got) if a != b][:5]))
    return new

def main():
    args = [a for a in sys.argv[1:] if a[0] != '-']
    files = args or sorted(f for f in glob.glob(os.path.join(ROOT, 'src', '**', '*.*'), recursive=True) if re.search(r'\.(cpp|hpp|h)$', f))
    for f in files:
        f = os.path.abspath(f); rel = os.path.relpath(f, ROOT)
        if rel.startswith('src/Xaudio'): continue
        old = open(f, encoding='latin1', newline='').read(); new = layout(old, rel, '-s' not in sys.argv)
        if new != old:
            if '-n' in sys.argv: print(rel)
            else: open(f, 'w', encoding='latin1', newline='').write(new)

if __name__ == '__main__': main()
