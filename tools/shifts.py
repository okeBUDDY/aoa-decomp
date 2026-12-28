#!/usr/bin/env python3
"""Open functions that differ from the exe only in numbers: member offsets, sizes, constants, string lengths.

Between two builds of the game a class that gained a member changes every function which reads a member behind it.
Such functions need no work of their own: when the class is right they match. The first list shows, for each function
whose instructions are the exe's but for numbers, the pairs ours->exe's with how often each stands there. The second one
adds up the pairs, those that explain the most functions first. A pair of offsets that differ by the same amount as
others of the class is a member too many or too few in front of them; a pair that stands alone is mostly a constant.

usage: [build/v2.9.2/]tools/shifts.py [-s] [text of a path or of a function's name]      -s: the second list only
       reads build/check_full.log and build/obj as the last full check left them
"""
import sys, os, re, collections

from version import ROOT
sys.path.insert(0, os.path.join(ROOT, 'tools'))
import capstone
import objdiff
from coff import Obj

EXE = os.path.join(ROOT, 'orig', 'AoAClient.exe')
NUMBER = re.compile(r'\b(?:0x[0-9a-f]+|\d+)\b')
CODE = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)


def instructions(code, mask):
    """(text without numbers, numbers) of each instruction; operands that the linker fills in don't count"""
    out = []
    for i in CODE.disasm(bytes(code), 0):
        if i.mnemonic == 'nop' or not all(mask[i.address:i.address + i.size]):
            out.append((i.mnemonic, ()))
        elif i.mnemonic.startswith('j') or i.mnemonic == 'call':     # a jump over code of another length
            out.append((i.mnemonic, ()))
        else:
            # a member at offset 0 is written without a number
            text = re.sub(r'\[(e..)\]', r'[\1 + 0]', i.op_str).replace(' - ', ' + -')
            out.append((i.mnemonic + ' ' + NUMBER.sub('N', text.replace('-', '')), tuple(NUMBER.findall(text))))
    return out


def main():
    args = [a for a in sys.argv[1:] if a != '-s']
    objs, total, seen, count = {}, collections.defaultdict(set), collections.Counter(), 0
    for line in open(os.path.join(ROOT, 'build', 'check_full.log')):
        m = re.match(r'FAIL ([0-9a-f]{8}) +(\d+) +(\d+) (\S+)  \[(.*)\]', line)
        if not m or args and not any(a in m[4] or a in m[5] for a in args): continue
        address, name, path = int(m[1], 16), m[4], m[5]
        objf = os.path.join(ROOT, 'build', 'obj', os.path.splitext(path)[0][4:] + '.obj')
        if objf not in objs: objs[objf] = Obj(open(objf, 'rb').read(), objf)
        size, _, data, mask, _ = objdiff.compare(EXE, objs[objf], name, address)
        image, base = objdiff.exe_image(EXE)
        ours = instructions(data, mask)
        # the exe's code may be longer by some bytes (an offset above 127), and its relocated operands stand elsewhere
        theirs = []
        for i, (text, numbers) in zip(CODE.disasm(bytes(image[address - base:address - base + size * 2 + 64]), 0), ours):
            theirs.append((i, text, numbers))
        pairs, same = collections.Counter(), len(theirs) == len(ours)
        for i, text, numbers in theirs:
            if ' ' not in text and not numbers:
                same = i.mnemonic == text
            else:
                (other, values), = instructions(i.bytes, [1] * i.size) or [('', ())]
                same = other == text and len(values) == len(numbers)
                if same: pairs.update((a, b) for a, b in zip(numbers, values) if a != b)
            if not same: break
        if not same: continue
        count += 1
        if '-s' not in sys.argv:
            print('%08x %-60s %s' % (address, name[:60], '  '.join('%s->%s x%d' % (*p, n) for p, n in pairs.most_common(8))))
        for p in pairs: total[p].add((address, path)); seen[p] += pairs[p]
    print('\n%d functions differ in numbers only. Pairs that stand in more than one function:' % count)
    for p, where in sorted(total.items(), key=lambda x: -len(x[1])):
        if len(where) > 1: print('%4d functions, %4d places  %s->%s  %s' % (len(where), seen[p], *p, ' '.join('%08x' % a for a, _ in sorted(where)[:6])))


if __name__ == '__main__': main()
