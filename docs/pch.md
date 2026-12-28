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
- In 2.11.1 the precompiled part ended elsewhere than in 2.9.2, though nothing else differs in the files: in AoA_Client_Comm.cpp the copies of AoAScene.h's
  and GameShip.hpp's functions stand at the end, so their headers were in it; in AoA_StationDlg.cpp GetRequestList (SquadMgr.hpp) stands behind DeleteRequests
  and not behind its first user, so SquadMgr.hpp was in it, with about 128,000 places in front. The headers of MFC alone are longer, so the file had none.
  It compiles without them in all builds.

# The graphics library of 2.9.2

All its files had their headers precompiled: copies of DxSurface.hpp's, DxMat.hpp's and GfxVector.hpp's inlines stand at the end of the objects there,
in 2.8.x behind their first user. So `tools/check.py` compiles these files with `/YX` for 2.9.2 only (version.precompiled), without a `#pragma hdrstop`.
Their `#line` row with the file's name stands behind the includes, since one in front leaves nothing precompiled. GfxMesh.cpp and GfxMeshMdlr.cpp have a `#pragma hdrstop` in
front of the includes: nothing was precompiled there.
A copy stands at the end only if the headers in front of its own are longer than the rest of the file; that is why DxSurface.cpp and DxSmokeEmitter.cpp
include `<comdef.h>`, a guess.

# Files without MFC

Most files include `WinTypes.hpp` (guessed name: windows.h, small CSize and CPoint) and not `StdAfx.h`. The number in the
hidden names of static objects (`$S13`) shows that TargetingAI, DxDynamicMeshMgr, DxFVFGroupMgr and AoA_DamageDisp were built without
afxwin.h, which alone uses 117 numbers. Only the dialog, login and application files, which need MFC classes, still have it.

# Two reloads that swap: the order of a file's own includes

Two reloads in a function can swap with the number of a name (RULES.md: a table of 64 places, symbol number modulo 64). The
original's headers had declarations that we don't know, so our numbers are off by some amount. Moving one `#include` row changes
the numbers of all names between the two places, and one such move nearly always brings the function back. The order found so is
one of several that fit, not proof of the original's.
A common header with a new name moves the numbers again: run `python3 tools/declrows.py` after it, or after a merge. It checks the
files that depend on the number in all builds and corrects their rows marked "it only sets the number of declarations".
`tools/flipfix.py`, for one build after a full check with flips, tries
the file's own rows first and keeps the order of the functions (about 5 seconds per file). Where no move helps, it adds a small
system header, marked "not used here". It leaves alone what has another cause.
Declarations modulo 64: stddef 8, fstream 10, time 11, signal 11, dinput 17, sys/stat 26, setjmp 27, memory 35, locale 35, process 40,
crtdbg 45, search 48, malloc 49, direct 57, io 58, conio 62, errno 3, tchar 2, assert, limits and fcntl 1.

Only about 20 of the 270 files in each build have a function that turns with this number; in the others any number gives the same
code. No single change in a shared header would make the rows "it only sets the number of declarations" needless, so they say
nothing about which headers the original had. A new row belongs in the one file that needs it: in a shared header it moves the
number for every other file, and those then need rows that cancel it.

# Where a header function or copy stands

The compiler always compiles the needed function with the smallest place next. The place comes from the source:

- An inline function has its text position. Written behind its class with `inline`, it keeps that place too.
- The destructor and `??_G` that the compiler makes stand at the class if the class has a written constructor. Without one they
  are made where they are first needed, so late. The same holds for a compiler-made `operator=`; a written one stands in the header.
- Template members: classes in the order of their first instantiation, in passes. A member that plain inline code calls comes in
  the first pass; one that only another template member calls (`Add` through `AddItem`) comes one pass later.
- The MFC headers take about 320,000 places and `<math.h>` about 4,500, so the exe's order shows what the precompiled part held.

## The order of the #include rows and the layout

- `tools/layout.py` puts the layout of .clang-format on the sources and sorts the #include rows. Where only
  some headers have to come first, they stand in a block of their own with a blank row behind it, which clang-format sorts for
  itself; don't close that gap. Only where the order inside the block decides too, the rows stand between `// clang-format off`
  and `on` with the reason: the headers need each other in that order, a function flips, or the functions of the object change
  places. Each was tried sorted (32 .cpp files). Headers whose own rows are held: GfxMesh.hpp, AoA_DamageDisp.hpp.
- An order can fit every function and still call the wrong copy of an inline one (ExplosionHdlr.cpp, 0x507dd0). Only
  `tools/check_refs.py -a` and reccmp show that.
- `tools/flipfix.py` moves rows as before and puts them between off and on.

# List members behind their class in 2.9.2

`CVarArray::Set` and `SetSize` stand behind the class in 2.9.2 (`VarArray.hpp`). The compiler writes the copies of a template's
members in passes: first what plain code calls, one pass later what only another member behind the class calls. In 2.9.2 `Add` comes
in the later pass in files that only call `SetSize`, and the exe's clean-up code, which the linker leaves in the order of each
object, has it at that place. The change turned a few bytes in seven files; a small system header as filler or another place of an
`#include` brought them back.

## Functions at another place in a later build

In 2.8.0 every ordinary function stands in the exe where our source has it. `tools/link.py` gives the linker the order as a list, so
the linked exe doesn't show where a later build differs from that; the object files do. What was found for 2.8.2 and 2.9.2:

- Inline from a later build on. VC6 writes the copy of an inline function right after the function that first needs it, a virtual
  one after the constructor. So these have `inline` at their definition from that build on (`INLINE_FROM_2_9_2`, AoAAssert.hpp): `CShipSystem::SetEnabled` (2.8.2),
  `CPlayer::IsOnline`, `CGameShip::IsPlayer` and `IsOnline`, the constructor of `CVector` from a `D3DVECTOR`,
  `CKeyInfo::operator=` and `CKeyList::FindKeyById` (2.9.2). The original may have had them in the class; in our headers that
  changes the number of declarations and turns functions in other files.
- Joined with an equal function, whose copy the linker kept: `CAOAStationDlg::OnOwnSquadChanged` (2.8.2 and 2.9.2) is the
  same as `OnRequestsChanged`, and `CEntityListView::OnSelfAdded` (2.9.2) comes in front of `OnObjectAllocated`, which has two
  equals behind it. In 2.11.1 the exe holds the copy of `CSquadPopupWin::OnDrawCell` for `CSquadListWin::OnDrawCell` (41CAA0),
  in 2.9.2 the other one. The linker joins ordinary functions only with ordinary ones and inline only with inline ones.
- Moved in that build only, and left where 2.8.0 has them: `CAOAWorld::IsSelfShip` (in 2.8.2 behind `OnEnterSafeZone`) and
  `CAOAWorld::DeflectSelf` (in 2.9.2 in front of `SetPlayerName`). As inline functions nothing of them would be left.
