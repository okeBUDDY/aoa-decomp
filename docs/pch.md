# Precompiled headers and the order of functions

The original was built with `/YX` (automatic precompiled headers, one file for the whole project). Signs:
- Copies of inline functions of some headers stand far behind their first user or at the end of the file. The compiler does that
  only for headers that were in a precompiled header (compiler/RULES.md section 66: it always compiles the needed function whose
  body lies first, and the bodies of the precompiled part keep their old places).
- Variables without a start value stand in the hash order of their names. With `/Yu` their order would be the source order turned round.

How far the precompiled part reached in a file hangs on the files that were compiled before it, so it can't be derived; the exe shows it.
- `tools/check.py` compiles a file with `/YX` if it has a `#pragma hdrstop`. That row stands behind the last include that was in the
  precompiled part (found by trying every place and scoring the order of the functions).
- In all other files nothing shows, so they are compiled without: at most system headers were in it.
- A `#line` row in front of the includes switches `/YX` off. In files with `#pragma hdrstop` it stands behind the includes.

# Files without MFC

Most files include `WinTypes.hpp` (guessed name: windows.h, small CSize and CPoint) and not `StdAfx.h`. The number in the
hidden names of static objects (`$S13`) shows that TargetingAI, DxDynamicMeshMgr, DxFVFGroupMgr and AoA_DamageDisp were built without
afxwin.h, which alone uses 117 numbers. Only the dialog, login and application files, which need MFC classes, still have it.

# Includes marked "not used here"

Two reloads in a function can swap with the number of declarations in front of it (RULES.md: a table of 64 places, symbol number modulo 64).
The original's headers had declarations that we don't know. The files where it matters therefore include one small system header more.
Which one fits changes whenever a common header gets a new member: run `python3 tools/flipfix.py` after a full check with flips, it
finds the headers anew (about 5 seconds per file) and leaves alone what has another cause.
Declarations modulo 64: stddef 8, fstream 10, time 11, signal 11, dinput 17, sys/stat 26, setjmp 27, memory 35, locale 35, process 40,
crtdbg 45, search 48, malloc 49, direct 57, io 58, conio 62, errno 3, tchar 2, assert, limits and fcntl 1.

# Where a header function or copy stands

The compiler always compiles the needed function with the smallest place next. The place comes from the source:

- An inline function has its text position. Written behind its class with `inline`, it keeps that place too.
- The destructor and `??_G` that the compiler makes stand at the class if the class has a written constructor. Without one they
  are made where they are first needed, so late. The same holds for a compiler-made `operator=`; a written one stands in the header.
- Template members: classes in the order of their first instantiation, in passes. A member that plain inline code calls comes in
  the first pass; one that only another template member calls (`Add` through `AddItem`) comes one pass later.
- The MFC headers take about 320,000 places and `<math.h>` about 4,500, so the exe's order shows what the precompiled part held.
