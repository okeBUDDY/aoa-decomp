# How the original's code came about: lessons on Visual C++ 6

What decides the machine code of a function besides what it does. Each point was found on functions of `AoAClient.exe` and checked by a match. The compiler
itself was read too (c1xx.dll and c2.dll); the exact rules, with numbers, are in notes of
their own that are not in this repo ("RULES" below). Include order and precompiled headers have their own page, [pch.md](pch.md).

## Build

- The game's folders are built with `/MD /GX /O2 /Ob2`. `UtilCode` was a static library of its own, without `/MD` and with the asserts compiled out; its files carry a `// FLAGS:` line. There the CRT is called through an import thunk, not through `[__imp_x]`.
- `/Ob2` is needed. It also joins the constructor call and the `atexit` of a global object in one function; with `/Ob1` they are two.
- cl.exe sometimes dies under Wine and leaves its caller waiting. Give long runs a timeout. Files that import `ActiveSkin.ocx` can fail when compiled side by side.

## What is expanded inline (RULES 1)

- Every function has a size, counted on its source before any optimization. The caller's budget is twice its own size, at least 1,000 and at most 35,000. A callee of size 40 or less is free, a larger one is taken off the budget.
- A call inside an expanded function gets only its share: the budget divided by the calls that are left. So a call one level down stays a call where more calls follow it, and a direct one is expanded.
- Wordings with the same code can differ in size: `x != 0` for `x`, `x = x - y` for `x -= y`, braces around a single statement. In a long function that can move one call in or out.
- A function without the word `inline`, outside its class, is expanded only up to size 174. A `static` function that the file uses once is expanded at any size and leaves no copy.
- A callee that needs clean-up on an exception is expanded only in callers that have an exception frame themselves.
- Where the exe calls something that our build expands, or the other way round, look for a small helper, accessor or setter in between. `cList.Add(rcItem)` and `cList.Add(1, &rcItem)`, `SetPosSize` and `SetOrigin` + `SetSize`, `GetCount()` and `m_uCount` are different sources.
- That is why the source has so many small `static inline` functions, some with one line and one caller. The exe holds no names for them. It shows them by what they change around them: a call that stays a call, a register, a stack slot, the order of two loads. Writing such a helper out by hand in its caller usually loses the match, so try it with `tools/check.py` first. Their names and comments are ours.
- `#pragma auto_inline(off)` is a last resort. Three functions of the game still have it (see the README's status).

## Registers, stack and the order of operands (RULES 2 to 6)

- Variables get registers by weight, that is by their uses and the loops around them. A value read twice through an accessor, or kept in a named local, changes the weights. If a long function differs only in its registers, compare what the first differing register holds.
- Temporaries take eax, ecx and edx in turn, from the top of the function on. One temporary too many or too few turns all that follow, so the cause is just above the first difference.
- The stack slot depends on size and number of uses, not on the order of declaration. One variable used for two loops weighs more than two.
- The operands of a sum or product are sorted by a key. Among its parts are the numbers that VC6 gives to expressions and variables, so a different wording far above can swap two loads.
- Two loads can also swap with the number of declarations in front of the function; the pattern repeats every 64. `tools/flipfix.py` settles such functions.
- `cList[i]`, `cList.m_pacList[i]` and `cList.GetList()[i]` give different address sums.

## Order of instructions (RULES 7)

- VC6 reorders stretches of up to 80 instructions, the longest chain of dependent ones first. The order of independent statements in the source still settles ties, above all in constructors.
- Stores don't move across a call, also not across the hidden one that converts a float to an int.
- A store through a named pointer or reference, or through a setter that uses its object twice, holds back the loads and stores behind it.

## Tests, branches and loops (RULES 8, 9, 20, 26 to 28)

- `if (x) return true; return false;`, `return x;` and `return a || b;` give different code; `sete` followed by `test` is an inline function that returns a comparison.
- `if (a <= b) x; else y;` and `if (a > b) y; else x;` differ in the order of their blocks.
- One shared `return` and several are told apart by the copies of the closing code. A register pushed late means that everything after the first test was one inline function.
- The order of a switch's cases shows in its jump table. An empty case (`case X: break;`) disappears and changes the shape; a case that returns doesn't. `cmp x, 2` / `cmp x, 1` are ifs, `dec x` chains are a switch.
- `for (;;)` turns its loop round, `while (1)` doesn't. A plain loop that fills becomes `rep stos`.
- `x * 2` is `shl` when read from memory in the same expression and `add` or `lea` when it was in a variable.

## Structures, bools and bit fields

- A structure copied through a written `operator=` is moved member by member, a plain one with `rep movs`. The compiler's own copy operator in the exe therefore names a class's real members.
- A float copied with `fld`/`fstp` went through an inline accessor; a plain copy uses `mov`.
- Bit fields that are set in one go were set through one helper; single statements are merged where VC6 can.
- `(iPitch - iWidth) * sizeof(DWORD)` is unsigned, and `x / sizeof(WORD)` then uses `shr`.

## Floats (RULES 7, 16 and 34)

- `x / 10.0f` and `x * 0.1f` give the same instruction, but the exe holds each constant once per form, so it shows which one the source had.
- Brackets around a product, `(a * b) + (c * d)`, make a float copy: no code, but the instructions near it move. Without brackets VC6 may reorder the sum.
- A float put in a named local, or passed by value to an inline function, counts in the same way.

## Constructors, destructors and exception frames (RULES 12 and 13)

- What stands in front of the vtable store belongs to the initializer list, what follows it to the body.
- A destructor that stores no vtable at its start was made by the compiler; one that does was written, even if empty.
- The exception table counts the objects of a function, also those whose code has vanished. A state that is skipped in a constructor is a base or member whose own constructor was expanded.
- `<memory>`, `<new>` and every STL header declare `operator delete` as `throw()`. In files that include one, the state stores around a `delete` are missing. So the exe shows which files did.
- The clean-up code in the table names stack slots (`[ebp-10h]`) even where the object lives in registers. The slot counts the variables of the function and of everything expanded in it, so a function can match while its table shows a variable too many or too few in our text; `tools/check_eh.py` compares them. Seven tables showed that `CVarArray::Remove` uses one variable for both of its counts.
- An early `return` in a function with a destructible local or parameter keeps the exception frame; with a single exit it can vanish.

## What the linker does

- It joins inline and template functions with equal code (`/OPT:ICF`), so one address serves every element type of the same size: `~CVarArray` of any 4-byte type is 0x4837b0. Check the callers before naming such a function. Ordinary functions are not joined with them.
- It drops functions that nothing calls, but their strings stay in `.data`. A string in an odd place shows a dropped function.
- Variables without a start value lie in the order of a hash of their name, those with one in the order of the source. That tests a guess at a name.
- A function made from a header lies between the ordinary functions that surround its first use, which gives the original's include order ([pch.md](pch.md)).
- Under Wine the linker's sort of equal elements differs from Microsoft's; `tools/mslink.py` corrects that.

## MFC and ActiveX

- Calls to a base class are qualified (`CWnd::DefWindowProc(..)`); without that VC6 calls through the vtable.
- `IMPLEMENT_DYNAMIC` and `BEGIN_MESSAGE_MAP` match as the AppWizard writes them. The map's entries keep the order of the source.
- `CMyDialog` (WinUtilCode) adds its virtual functions behind those of `CDialog`, from slot 54 on.
- The skin's classes come from `#import "ActiveSkin.ocx" no_namespace` (`src/AoAClientCode/ActiveSkin.h`); check.py puts `orig/` on the include path for it.

## Traps when comparing

- check.py hides call targets, strings and numbers. `check_refs.py`, `strcheck.py` and `check_data.py` compare those, and reccmp sees what the linker made of it. Only reccmp notices a virtual function with a wrong name.
- A plain number that equals an address in the code, such as the color `RGB(0, 255, 64)` = 0x40ff00, is a false difference in reccmp.
- An assert's line number is one byte or two of the code: such a difference is a row too many or too few above it, and `tools/layout.py` repairs it.
- Ghidra's function list misses functions that only a vtable refers to and splits some switches. `docs/versions/2.8.0/functions.txt` is corrected for those found.
