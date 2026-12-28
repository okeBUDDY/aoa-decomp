# Functions that are guesses

The game never calls some functions that its source had. The linker dropped them, but it left traces: their texts and
numbers stay in the exe if another function uses the same ones, at the place of the first function that did. So a text in an odd place, an import
met too early or a destructor that nothing near it needs shows that a function stood there, but not its name or its other lines.

Each such function has a comment `// GUESS:` above it that says what it is known from and what is made up. The bodies are the
simplest ones that leave the traces. None of them is in the linked exe. The one guess inside a function that the game runs has a table of its own below.
A guess stays only if every other function still matches and the order of the exe's texts, numbers, functions or imports gets closer to the original's.

## No longer guesses: written after the build of 2001-09-15 (2.7.1)

That build was linked so that it kept the functions that nothing calls. It still has the real ones behind the traces below, and ours are written
after its code. "Equal" says how much of the instruction sequence (registers, offsets and addresses aside) our function compiled for 2.8.0 shares with it. Only their names are ours.
2.8.0 may have had a slightly later text of them; what counts here is that they leave its traces.

| File | Function | In 2.7.1 | Equal | Trace in 2.8.0 |
|---|---|---|---|---|
| `DirectXCode/DxBillboard.cpp` | `CDxBillboardMgr::Remove` | 0x5AD130 | all | the file's name in front of the texts of Update |
| `DirectXCode/DxCapShipMesh.cpp` | the constructor of `SPart` | 0x5B13F0 | 56%; the part has two more lists of numbers there, whose use nothing shows | the clean-up states of the destructor 0x521240: something above it needed ~CGfxList |
| `DirectXCode/DxCapShipMesh.cpp` | `CopyMeshToList` | 0x5B1CC0 | 99% | the assert of a face's GetVertex in front of the texts of SetShip (2.9.2) |
| `DirectXCode/DxErrorString.cpp` | `DxSurfaceString`, `DxCapsString` for the older structures | 0x5FE460, 0x5FEF00 | 98%, all but one | "ZBuffer(%d)" and the words of dwCaps in front of others |
| `DirectXCode/DxErrorString.cpp` | `DxCardString` | 0x600940 | all but one | "%s %s\n" behind the texts of DxCapsString |
| `DirectXCode/DxFVF.cpp` | `CGfxListUncalled::ConvertFrom` | 0x5B95C0 | 72% | "m_uStride", the assert of AddVertices, in front of the texts of MakeFVF |
| `DirectXCode/DxFVF.cpp` | `CGfxListUncalled::AddLineGrid`, `AddFloorGrid` | 0x5BAA50, 0x5BAEB0 | 84%, 85% | "m_cDataArray.GetCount() > 0", the assert of SetVertex, in front of the texts of AddGrid |
| `DirectXCode/DxFVF.cpp` | `CGfxListUncalled::ShiftTexture` | 0x5BC290 | 89% | the assert "GetStride() > 0" |
| `DirectXCode/DxStageStates.cpp` | `GetTextureArgName` and eight more that name states | 0x5ECF80 to 0x5ED830 | not counted for those with a table of jumps; the three filters all | "TEXTURE" in this file's place |
| `DirectXCode/DxTex.cpp` | `CDxTexUncalled::LoadTexMat` | 0x5E9E00 | 96% | "Space4.tga" and "Space4-2.tga" in front of the texts of CreateContentFromRawData (2.9.2). Its argument also shows that a texture keeps the material's texture (CGfxMatStage) at +0x38 |
| `AoADBaseCode/AoA_ObjDBase.cpp` | `CResMgr::LoadDataFile` (from 2.9.2 on) | 0x534320 | not counted | GetFighterNames of 2.9.2 has one clean-up state less than ours without it: something above needed ~CDataStream |
| `GfxCode/GfxBox.cpp` | `HitBoxUnfinished` | 0x56C700 | all | the file's name in front of the texts of HitEllipsoid. It holds only `AOA_ASSERT(false)`, so nothing else about it is known |
| `GfxCode/GfxMesh.cpp` | `CMeshGroup::Read`, `SMeshFace::MeasureSides`, `CGfxMesh::AddFaces` (the last up to 2.8.2 only) | 0x573DE0, 0x574000, 0x575F80 | all, 96%, all | the exe's copy of CVarArray<short>::Add (0x502C70) stands in this object between those for SMeshPlane and SMeshOldVertex; `CMeshGroup::Read` fills such a list |
| `GfxCode/GfxMeshMdlr.cpp` | `BreakIntoSegments` | 0x57C6D0 | 71%; the same steps from start to end, but ours expands more small functions, and a vertex holds its color since 2.8.0 | "pcNewFace", the assert of a face's SetVertex, the numbers -18, 18 and 22 between those of GfxMesh.cpp and GfxObj.cpp |
| `UtilCode/LogFile.cpp` | `RotateLogNames` | 0x60A1A0 | not counted | ".\%s\" in front of "%s%s*%s" |
| `AoAClientCode/ChildView.cpp` | `CChildView::PreCreateWindow` | 0x41DFE0 | not counted | the import LoadCursorA |
| `AoAClientCode/AoA_LoginDlg.cpp` | `AskLogin` | 0x473100 | not counted | the import DialogBoxParamA |
| `AoAClientCode/AoA_LoginDlg.cpp` | `FillAccountForm` | 0x475068, part of a dialog function | not counted | "Other", "Pentium II", "Pentium III", "Friend"; GetTimeZoneInformation is the one of KERNEL32.dll that the import table counts |
| `AoAClientCode/AoA_LoginDlg.cpp` | `SignupDlgProc` | 0x476580 | not counted | the import MultiByteToWideChar |
| `AoAClientCode/AoAWndProc.cpp` | `InitGameWindow` | 0x4774F0 | not counted | the imports CreateWindowExA and RegisterClassA, the seven more of USER32.dll and the one of COMCTL32.dll that the import table counts, and three variables that nothing reads |
| `UtilCode/Comm.cpp` | `SetSendRoom` to `WaitForData`, eight functions | 0x60DFC0 to 0x60E1F5 | not counted | the imports listen, accept, getsockname, select and WSAGetLastError, and the two more of WSOCK32.dll |
| `DirectXCode/DxEffectMgr.cpp` | `GetRandomPart` | 0x5A7090 | not counted | rand is the one of MSVCRT.dll that the import table counts |
| `AoAClientCode/AoA_StationDlg.cpp` | `CAOAStationDlg::Create` | 0x48C790 | all | the import CreateDialogParamA, and the file's name in front of the texts of Activate, from its assert |
| `AoAClientCode/AoA_StationDlg.cpp` | `HideRosterWindow`, `SetRosterColors` | 0x492F50, 0x492F70 | all | the import SetBkColor |
| `AoAClientCode/AoA_UsrLstWin.cpp` | `UserListUnfinished` | 0x43FAD0 | all | "false" of an assert. It holds only that assert, so nothing else about it is known |
| `AoAIncludeCode/TableReader.cpp` | the class `CTableReader` | 0x4E07E0 to 0x4E0A2F | all but one | the import atof. The file is one of those that left nothing else (below). Two more functions of it in 2.7.1 can't have been in 2.8.0 as they were: a text buffer of 256 bytes that they use has no place among the variables there |
| `GfxCode/3dsRdr.cpp` | the walk through a file of 3D Studio, and the reader for the name of a material | 0x590470 to 0x598F00 | a small part of it | the import strchr; "pcMat" between the texts of TgaReader.cpp and GfxDummy.cpp, where 2.7.1 has this file |
| `AoAClientCode/AoA_Scene.cpp` | `CHudDropList` with its constructor and `Setup` | 0x479B90, 0x47AD00 | 87% | "m_pcTexture" of an assert in front of the texts of the scene's constructor, and the copies of ~CDxDropList and of the seven destructors under it (0x449D80 to 0x44A6E0); 2.9.2 runs the same class. Its OnSelect (0x47AF70) is left out |
| `AoAClientCode/AoA_KeyConfig.cpp` | `CKeyWin`, six functions | 0x42B1E0, 0x42B910, 0x42BD00, 0x42C8E0, 0x42D540, 0x42DFE0 | 79% to all; the constructor and SetGfxEngine only in part | "pcKeyMgr" of an assert, "unable to create comm win frame", "Description", "General", and ~CKeyInfo (0x414150) among the functions; ~CKeyView stands in front of its deleting destructor |
| `AoAClientCode/HyBattle.cpp` | `CHyBattle` with its wings, six functions | 0x4A57C0 to 0x4A6220 | 64% to all | "scripts.aoa", "robot_ai.scr", "WARNING CAOAWorld::AddAI bad b", the number 3000; the exe's copy of CRandomGen::Ran1 (0x46A2D0) stands here, and the 4 bytes of Random.hpp's s_lSeedCount |
| `UtilCode/LogFile.cpp` | the constructor of `CLogFile` with a file name | 0x60A800 | not counted | the header line of a new log in front of the text of Close |
| `AoAClientCode/PointProjection.cpp` | `ProjectInts` | 0x4BEB20 | 98% | the number 600 between those of OuterchangeDlg.cpp and MentorGoal.cpp |
| `AoAIncludeCode/ScoreHdlr.cpp` | `ComputeRating`, named by its log text | 0x4E59E0 | 94% | the number 1/3 in front of those of SystemPacker.cpp |
| `AoAAICode/ScriptElement.cpp` | `COldFighterAI::AimGuns` | 0x550F90 | 90% | the number 0.86 in front of those of TimeEvent.cpp; from 2.8.2 on without its random part |
| `AoAClientCode/PracticeDrones.cpp` | `AddEnemy`, `StartWingmen` | 0x4CC020, 0x4CC180 | 87%, 93% | "Wraith", "Phantom", "eagle", "Ghost" in this order in front of the texts of Reset |
| `AoAClientCode/PracticeDrones.cpp` | `EnableAI` (from 2.8.2 on), named by its log text | 0x4CCCB0 | 82% | "robot_ai.scr" between the texts of Reset and OnObjectRemoved |
| `AoAIncludeCode/AoA_World.cpp` | `CollideMissile`, named by its log texts | 0x4FD4A0 | 87% | "::CollideMissile Offline collision" |
| `AoAIncludeCode/ShotPredictor.cpp` | `PredictFromStates` | 0x5235D0 | 83% | the file's name in front of the texts of Predict |
| `AoADBaseCode/AoA_ShipSystem.cpp` | `SetSystemLink` | 0x53D9B0 | 93% | "bLinkFound", the assert of SetLinkData, between "%sPower" and "pcSystem" |
| `AoADBaseCode/AoA_ObjDBase.cpp` | `SOdbRecord::Write`, `GetOdbExt` | 0x5320D0, 0x532810 | 80% | "Sco", "Gob", "Shs", "Msn" in front of the texts of Read |
| `AoADBaseCode/AoA_SceneObj.cpp`, `AoA_ShipSystem.cpp` | `CSceneObj::Write`, `CShipSystemManager::Write` | 0x537860, 0x53E730 | 63%, all | called by the function above; both write the same values in the same order there |
| `GfxCode/ImgFx.cpp` (from 2.9.2 on) | the whole class | 0x58EC10 to 0x58F8A5 | not counted | the graphics library |

## Known by their texts, numbers or an assert

| File | Function | Trace |
|---|---|---|
| `AoAAICode/ScriptElement.cpp` | `WarnDamageMode` (from 2.8.2 on) | "Unhandled case in OnObjDamaged" in front of the file's texts; 2.7.1 has a second fighter AI there whose `OnObjDamaged` (0x551370) ends with it |
| `AoAIncludeCode/AoA_World.cpp` | `AddGuards` | "Mkulat", "Kafic"; not in 2.9.2 |
| `AoADBaseCode/AoA_ShipSystem.cpp`, in 2.9.2 `GunSystemData.cpp` | `SetECMName` | "ECM" behind the texts of DoDamage; in 2.9.2 among those of GunSystemData.cpp |
| `GfxCode/3dsRdr.cpp` | `FindTextureMat` | "Texture" behind "pcMat"; 2.7.1 has no such text in this file. May have stood at the start of GfxDummy.cpp |
| `WinUtilCode/MyDialog.cpp` | `SetListText` | the file's name in front of the texts of OnCtrlCommand. In 2.7.1 five small functions stand there that write a number or a text into a control, none with an assert yet, so one of them may have got one |

Only in 2.9.2, where the texts of the linked exe were compared one by one:

| File | Function | Trace |
|---|---|---|
| `AoAClientCode/AoA_Client_Comm.cpp` | `SyncResources` | the texts of HousekeepResourceSync in front of those of CheckEvents, though only CheckEvents runs it. It may as well have been HousekeepResourceSync itself: written a little shorter, the compiler expands it without the word `inline` and keeps a copy |
| `AoAClientCode/NavDisplay.cpp` | `GetNavImageName` | "VBar", "Base", "NI_Fighter" in front of the texts of LoadImages |
| `AoAClientCode/NavDisplay.cpp` | the constructor of `CNavItem` | its vtable stands in front of the one of CNavDisplay |
| `AoAIncludeCode/AoA_World.cpp` | `SetObjectToBlueTeam` | "blue" behind the functions for "bot" and "red" |
| `DirectXCode/DxDropList.cpp` | `CopyDropFont` | "pcTgtSurface" and "pcFontSurface" of two asserts |

## Known by the order of the library files

The linker takes a file from a library when something first refers to it, also something that it drops later. So the order of the library
files in 2.9.2 shows two references that no function in the exe makes. Which function made them, and in which file, is made up.

| File | Function | Trace |
|---|---|---|
| `AoAClientCode/AoA_RadarDisp.cpp` | `ReportRadarError` | DxReportError.cpp stands in front of DxTextMgr.cpp, so a file from AoA_DamageDisp.cpp to here refers to it |
| `Unrecovered/Unrecovered11.cpp` | `ResetTgaInfo` | TgaReader.cpp stands behind GfxMat.cpp, so a file behind ExplosionHdlr.cpp refers to it |

## Known by the code around them

| File | Function | Trace |
|---|---|---|
| `AoAClientCode/ShipSysBarFrame.cpp` | a second constructor of `CShipSysBarFrame` | the order of the class's two vtables (0x594D34, 0x594DC0), and its deleting destructor in front of the constructor |
| `AoAIncludeCode/AoA_World.cpp` | `ClearSquad` | ~CSquadInfo (0x4B1550) stands in front of UpdateSquadRoster, the first function that needs it |
| `DirectXCode/DxGunHeatDisplay.hpp` | `GetTextPos` | 0x441FB0 matches only with a member more in the class. The functions of this file in 2.7.1 show none that is missing in ours |
| `UtilCode/LinkList.hpp` | `CLinkIDList::MoveNode` | 0x4704F0, 0x4768A0, 0x4D1AA0, 0x4ED550, 0x508520, 0x52FE50 and 0x548F10 match only with a member more in the class |

## Known by the imports

The names of the imports stand in the exe in the order in which the linker first met them, also in functions that it dropped later. And it sorts the
import table by DLL in a way that depends on how many imports of each DLL it saw, so the table shows how many more there were than the exe has, and
mostly where: in 2.8.0 seven of USER32.dll, two of WSOCK32.dll, one each of KERNEL32.dll, MSVCRT.dll and COMCTL32.dll, in 2.9.2 also one of GDI32.dll.
Build 2.7.1 has the real functions behind all of these (above), and with them all names and tables of the four builds stand in the original's order.
What is left are functions known by a name alone, for which 2.7.1 has nothing.

| File | Function | Trace |
|---|---|---|
| `AoAClientCode/CharacterDlg.cpp` (from 2.9.2 on) | `GetPageRect` | GetWindowRect stands in front of EnableWindow, and no import of MFC42.DLL came with it |
| `GfxCode/GdiFont.cpp` (from 2.9.2 on) | `CountCharWidths` | FormatMessageA and LocalFree between the imports of the Xaudio library and of Dx7Api.cpp, and one more of GDI32.dll. Up to 2.8.2 `CGdiFont::Create` has these lines |

## Lines inside a function that the game runs

| File | Function | Line | Trace |
|---|---|---|---|
| `AoAAICode/FighterAI.cpp` | `DoTick` (the trace is in 2.9.2 and 2.11.1) | a log "Aim dist[...]" that is switched off | the order of the sums above it needs about 40 temporaries more than the code shows. 2.9.2 has switched off many logs that 2.8.2 still prints, and such a line leaves no code. That there was such a line is likely, its text is ours |
| `AoAIncludeCode/KeyMgr.cpp` | `CKeyMgr::CKeyMgr` and `ReadLockKeys`, from 2.9.2 on | a log in each that is switched off | which calls VC6 expands in the constructor needs 53 to 62 units more in its own text and 45 or more in `ReadLockKeys` than their code counts. That something was there is certain by that count, that it was a log is likely, the texts are ours |
| `AoAClientCode/CtrlCfgWin.cpp` | `CCtrlCfgWin::CCtrlCfgWin` | `m_iThumb = m_iTrack;` and `m_iRowBacks = m_iFrame;` where a plain `= 0` leaves the same code | the order of two loads in the loop over the buttons of 2.9.2 needs two expressions more above it than plain zeros give. Which two members were set that way is made up. 2.8.0 and 2.8.2 match with either wording |

## Files that left nothing but a count

The tool stamp ("Rich header") of the exe counts the object files that the linker read, by compiler. In 2.8.0 and 2.8.2 it has 10 C++ files
and one C file more than we could recover, in 2.9.2 and 2.11.1 17 C++ files and the C file. No code, data, text or import of most of them is in the exe, so all their
functions were never called, or they were empty like the `StdAfx.cpp` that Visual C++ makes for a project. `src/Unrecovered/` holds files with only a
comment in their place. The count is proven. Names, contents and places are not, except that the C file can't be the first of the project, since the
import tables would then have another order. If another build of the game shows what they were, they should be replaced. That happened to some of the
first ones: in 2.9.2 every file that included the header with the terrain types has its own copy of their names, which showed that the range display and
three actions of the AI scripts were files of their own, and asserts in 2.7.1 name `ImgFx.cpp` and `3dsRdr.cpp`, whose functions the linker of 2.8.0 dropped.
`3dsRdr.cpp` takes the place of one of them in 2.8.0 and 2.8.2. That it was still in the project then is likely: the text "pcMat" stands at its place. `TableReader.cpp`
takes the place of another in all builds, since atof stands at its place. `ImgFx.cpp` can't have been
among the objects linked there as 2.7.1 has it: it refers to OffsetRect and SetRectEmpty, and the import tables count only seven more functions of
USER32.dll, which `InitGameWindow` uses up. In 2.9.2 both would have been in the graphics library, from which nothing takes them.

The asserts of 2.7.1 also show the real names of files that no other build names: `AoA_KeyConfig.cpp`, `AoA_Entities.cpp`, `TargetBase.cpp`,
`GfxMeshMdlr.cpp` and `WinEditBox.cpp`. Our own names for them, which older notes still use, were AoA_KeyWin, GameShip, TargetWindow, FaceInfo and WinTextBox.

## Data that nothing reads

`AoAIncludeCode/PlayerCharacter.cpp` has two tables of 2.9.2, five steps from 0.1 to 0.01 and the names of 36 values. Their contents are
proven, the exe holds them. That they belong to this file is a guess: a character has 36 values (`PLAYER_CHARACTER_VALUES`), and the
tables' place fits every file from `ShipState.cpp` to `ScenarioHdlr.cpp`. `TerrainNames.hpp` holds the names of the terrain types, which
63 files of 2.9.2 carry. Two of them left nothing else in the exe. They stand behind `RobotAI.cpp` and behind
`NavDisplay.cpp`, and `Unrecovered01.cpp` and `Unrecovered11.cpp` stand in for them.

2.9.2 also shows what one more of the unknown files was: a dialog. Its message map and event sink map stand in .rdata behind those of
`AoAMainWnd.cpp`, with 8 bytes of variables that nothing refers to. `Unrecovered12.cpp` stands in for it there, in place of `Unrecovered10.cpp`.

The variables without a start value stand in .bss in an order that the compiler takes from their names. So the exe rules out most names, and
ours were chosen to fit: `g_pcLocale`, `s_uLastTimePos`, `s_cRecentFrameDeltas`, `s_asTransfers`, `s_bTransfersLocked`, `s_cScreenFlash`,
`s_fViewShipSide`, `s_fViewShipUp`, `s_fViewShipBack` and `s_cTypeNames` of 2.9.2. That they are the original's isn't proven. Those called
`..Unused..`, `..Unread..` and `..NotRead..` fill gaps that nothing in the exe refers to; size and place are known, the file only to a few files.

## Files that 2.9.2 no longer has

`AoA_UsrLstWin.cpp`, `AoA_TgtWin.cpp`, `AoA_TgtWinMgr.cpp`, `TgtBracketKinds.cpp` and `GfxTgtBracket.cpp`: nothing in the exe refers to them,
and without them its texts and tables stand in the original's order.

## Text that 2.9.2 no longer runs

`CTerrainObjectHandler::CreateTerrainFromGfxInfo`: in 2.9.2 the cases for turrets and flags do nothing, but which calls VC6 expands in the
rest of the function shows that about as much text as they had in 2.8.2 still stood there. The words are those of 2.8.2, switched off
with a constant (`PLACE_TURRETS_AND_FLAGS`); how the original did it, and the name `Variant`, are guesses.
