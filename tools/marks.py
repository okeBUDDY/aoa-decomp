"""The function marks in src/, in the form of https://github.com/isledecomp/reccmp (docs/annotations.md there):
    // FUNCTION: AOA_2_8_0 0x401100                  right above the function's own text
    // SYNTHETIC: AOA_2_8_0 0x401130                 not written there: the symbol follows on the next line
    // ??_GCFoo@@UAEPAXI@Z
    // FUNCTION: AOA_2_8_0 0x401180 SYMBOL           the same for a symbol that doesn't begin with "?"
    // _memcpy
    // SYNTHETIC: AOA_2_8_0 0x4011a0                 an initialiser of a global object; its number changes with the file, so
    // $E                                      it stays unnamed. check.py takes the function that fits, reccmp can't
A mark of another build (// FUNCTION: AOA_2_8_2 0x401120, see tools/version.py) may stand below it, in front of the symbol.
SYNTHETIC is made by the compiler, TEMPLATE a copy of a template, STUB is not finished."""
import re
import version
KIND = r'(FUNCTION|SYNTHETIC|TEMPLATE|LIBRARY|STUB):[ \t]*'
OTHER = r'(?:\n[ \t]*//[ \t]*(?:FUNCTION|SYNTHETIC|TEMPLATE|LIBRARY|STUB):[ \t]*AOA_\w+[ \t]+0x[^\n]*)*'     # marks of other builds in between
def pattern(target):
    return re.compile(r'^[ \t]*//[ \t]*' + KIND + target + r'[ \t]+(0x[0-9a-fA-F]+)([ \t]+SYMBOL|[ \t]+FOLDED)?[ \t]*\r?$' + OTHER +
                      r'(?:\n[ \t]*//[ \t]*([?_@][^\s]*)[ \t]*\r?$)?', re.M)
MARK = pattern(version.target('2.8.0'))

def marks(text):
    """[(address, symbol or None, kind, offset in the text)]"""
    return [(int(m[2], 16), m[4], m[1], m.start()) for m in MARK.finditer(text)]

def read(path):
    """the marks of the build that is worked on: those of 2.8.0 with this build's addresses, and its own"""
    with open(path, encoding='latin1') as f: text = f.read()
    found, places = marks(text), version.places()
    if places is None: return found
    own = [(int(m[2], 16), m[4], m[1], m.start()) for m in pattern(version.TARGET).finditer(text)]
    if version.base():
        name, there = version.base()
        own += [(there[int(m[2], 16)], m[4], m[1], m.start()) for m in pattern(name).finditer(text) if int(m[2], 16) in there]
    return sorted([(places[a], *rest) for a, *rest in found if a in places] + own, key=lambda m: m[3])

DATA = re.compile(r'^[ \t]*//[ \t]*(VTABLE|GLOBAL):[ \t]*' + version.TARGET + r'[ \t]+(0x[0-9a-fA-F]+)', re.M)

def read_data(path):
    """[(address, VTABLE or GLOBAL)] marked for the build that is worked on"""
    with open(path, encoding='latin1') as f: return [(int(m[2], 16), m[1]) for m in DATA.finditer(f.read())]
