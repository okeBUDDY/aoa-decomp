"""The function marks in src/, in the form of https://github.com/isledecomp/reccmp (docs/annotations.md there):
    // FUNCTION: AOA_2_8_0 0x401100                  right above the function's own text
    // SYNTHETIC: AOA_2_8_0 0x401130                 not written there: the symbol follows on the next line
    // ??_GCFoo@@UAEPAXI@Z
    // FUNCTION: AOA_2_8_0 0x401180 SYMBOL           the same for a symbol that doesn't begin with "?"
    // _memcpy
    // SYNTHETIC: AOA_2_8_0 0x4011a0                 an initialiser of a global object; its number changes with the file, so
    // $E                                      it stays unnamed. check.py takes the function that fits, reccmp can't
SYNTHETIC is made by the compiler, TEMPLATE a copy of a template, STUB is not finished."""
import re
MARK = re.compile(r'^[ \t]*//[ \t]*(FUNCTION|SYNTHETIC|TEMPLATE|LIBRARY|STUB):[ \t]*AOA_2_8_0[ \t]+(0x[0-9a-fA-F]+)([ \t]+SYMBOL|[ \t]+FOLDED)?[ \t]*\r?$'
                  r'(?:\n[ \t]*//[ \t]*([?_@][^\s]*)[ \t]*\r?$)?', re.M)

def marks(text):
    """[(address, symbol or None, kind, offset in the text)]"""
    return [(int(m[2], 16), m[4], m[1], m.start()) for m in MARK.finditer(text)]

def read(path):
    with open(path, encoding='latin1') as f: return marks(f.read())

DATA = re.compile(r'^[ \t]*//[ \t]*(VTABLE|GLOBAL):[ \t]*AOA_2_8_0[ \t]+(0x[0-9a-fA-F]+)', re.M)

def read_data(path):
    """[(address, VTABLE or GLOBAL)]"""
    with open(path, encoding='latin1') as f: return [(int(m[2], 16), m[1]) for m in DATA.finditer(f.read())]
