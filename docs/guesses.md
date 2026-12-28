# Functions that are guesses

The game never calls some functions that its source had. The linker dropped them, but it left traces: their texts and
numbers stay in the exe if another function uses the same ones, at the place of the first function that did. So a text in an odd place, an import
met too early or a destructor that nothing near it needs shows that a function stood there, but not its name or its other lines.

Each such function has a comment `// GUESS:` above it that says what it is known from and what is made up. The bodies are the
simplest ones that leave the traces. None of them is in the linked exe, and no function that the game runs contains a guess of this kind.
A guess stays only if every other function still matches and the order of the exe's texts, numbers, functions or imports gets closer to the original's.

## No longer guesses: written after the build of 2001-09-15 (2.7.1)

That build was linked so that it kept the functions that nothing calls. It still has the real ones behind the traces below, and ours are written
after its code. "Equal" says how much of the instruction sequence (registers, offsets and addresses aside) our function compiled for 2.8.0 shares with it. Only their names are ours.
2.8.0 may have had a slightly later text of them; what counts here is that they leave its traces.

| File | Function | In 2.7.1 | Equal | Trace in 2.8.0 |
|---|---|---|---|---|
| `DirectXCode/DxBillboard.cpp` | `CDxBillboardMgr::Remove` | 0x5AD130 | all | the file's name in front of the texts of Update |
| `DirectXCode/DxErrorString.cpp` | `DxSurfaceString`, `DxCapsString` for the older structures | 0x5FE460, 0x5FEF00 | 98%, all but one | "ZBuffer(%d)" and the words of dwCaps in front of others |
| `DirectXCode/DxErrorString.cpp` | `DxCardString` | 0x600940 | all but one | "%s %s\n" behind the texts of DxCapsString |
| `DirectXCode/DxFVF.cpp` | `CGfxListUncalled::ConvertFrom` | 0x5B95C0 | 72% | "m_uStride", the assert of AddVertices, in front of the texts of MakeFVF |
| `DirectXCode/DxFVF.cpp` | `CGfxListUncalled::AddLineGrid`, `AddFloorGrid` | 0x5BAA50, 0x5BAEB0 | 84%, 85% | "m_cDataArray.GetCount() > 0", the assert of SetVertex, in front of the texts of AddGrid |
| `DirectXCode/DxFVF.cpp` | `CGfxListUncalled::ShiftTexture` | 0x5BC290 | 89% | the assert "GetStride() > 0" |
| `DirectXCode/DxStageStates.cpp` | `GetTextureArgName` and eight more that name states | 0x5ECF80 to 0x5ED830 | not counted for those with a table of jumps; the three filters all | "TEXTURE" in this file's place |
| `AoADBaseCode/AoA_ObjDBase.cpp` | `CResMgr::LoadDataFile` (from 2.9.2 on) | 0x534320 | not counted | GetFighterNames of 2.9.2 has one clean-up state less than ours without it: something above needed ~CDataStream |
| `GfxCode/GfxBox.cpp` | `HitBoxUnfinished` | 0x56C700 | all | the file's name in front of the texts of HitEllipsoid. It holds only `AOA_ASSERT(false)`, so nothing else about it is known |

## Known by their texts, numbers or an assert

| File | Function | Trace |
|---|---|---|
| `AoAClientCode/AoA_KeyWin.cpp` | `GetKeyColumnName` | "pcKeyMgr" of an assert, "unable to create comm win frame", "Description", "General", and ~CKeyInfo (0x414150) among the functions; ~CKeyView in front of its deleting destructor shows that the constructor of `CKeyWin` did something, too |
| `AoAClientCode/AoA_StationDlg.cpp` | `ClearListWnd` | the file's name in front of the texts of Activate, so an assert came first |
| `AoAClientCode/AoA_UsrLstWin.cpp` | `CheckRow` | "false" of an assert |
| `AoAClientCode/AoA_Scene.cpp` | `STextureHolder::HasTexture` | "m_pcTexture" of an assert in front of the texts of the constructor |
| `AoAClientCode/HyBattle.cpp` | `AttachRobot` | "scripts.aoa", "robot_ai.scr", "WARNING CAOAWorld::AddAI bad b", the number 3000; the exe's copy of CRandomGen::Ran1 (0x46A2D0) stands here, and the 4 bytes of Random.hpp's s_lSeedCount |
| `AoAClientCode/LoginProc.cpp` | `FillAccountLists` | "Other", "Pentium II", "Pentium III", "Friend" |
| `AoAClientCode/PracticeDrones.cpp` | `AddWingmen` | "eagle", "Phantom", "Wraith" |
| `AoAClientCode/PracticeDrones.cpp` | `EnableAI` (from 2.8.2 on) | "robot_ai.scr" between the texts of Reset and OnObjectRemoved; 2.7.1 has the function at 0x4CCCB0 and calls it `CWingman::EnableAI` in a log text |
| `AoAAICode/ScriptElement.cpp` | `WarnDamageMode` (from 2.8.2 on) | "Unhandled case in OnObjDamaged" in front of the file's texts; 2.7.1 has a second fighter AI there whose `OnObjDamaged` (0x551370) ends with it |
| `AoAClientCode/MentorGoal.cpp` | `IsNearGoal` | the number 600; may have stood in PlayerLoginInfo.cpp or PointProjection.cpp in front of it |
| `AoAIncludeCode/AoA_World.cpp` | `HitOffline` | "::CollideMissile Offline collision" |
| `AoAIncludeCode/AoA_World.cpp` | `AddGuards` | "Mkulat", "Kafic" |
| `AoAIncludeCode/ShotPredictor.cpp` | `GetShotDistance` | the file's name in front of the texts of Predict |
| `AoAIncludeCode/SystemPacker.cpp` | `GetAxisMean` | the number 1/3; may have stood up to six files earlier |
| `AoAAICode/ScriptElement.cpp` | `GetWantedSpeed` | the number 0.86; may have stood in a file beside this one |
| `AoADBaseCode/AoA_ShipSystem.cpp` | `SetSystemLink` | "bLinkFound", the assert of SetLinkData, between "%sPower" and "pcSystem" |
| `AoADBaseCode/AoA_ShipSystem.cpp` | `SetECMName` | "ECM" behind the texts of DoDamage |
| `AoADBaseCode/AoA_ObjDBase.cpp` | `SOdbRecord::Write` | "Sco", "Gob", "Shs", "Msn" in front of the texts of Read |
| `AoADBaseCode/AoA_SceneObj.cpp`, `AoA_ShipSystem.cpp` | `CSceneObj::Write`, `CShipSystemManager::Write` | only by the function above, which has to call something like them |
| `GfxCode/FaceInfo.cpp` | `AddPieceFace` | "pcNewFace", the assert of a face's SetVertex, the numbers -18, 18 and 22, all as in CExplosionHdlr::Break |
| `GfxCode/TgaReader.cpp` | `CheckTextureMat` | "Texture" and "pcMat"; may have stood at the start of GfxDummy.cpp |
| `UtilCode/LogFile.cpp` | `WriteLogStart` | the header line of a new log in front of the text of Close; probably a constructor that took a file name |
| `UtilCode/LogFile.cpp` | `GetFollowingLogName` | ".\%s\" stands in front of "%s%s*%s", so something above GetNextLogName named it, "0123456789" and "%s%s%d%s", but not the pattern |
| `WinUtilCode/MyDialog.cpp` | `SetListText` | the file's name in front of the texts of OnCtrlCommand |

## Known by the code around them

| File | Function | Trace |
|---|---|---|
| `AoAClientCode/AoA_Scene.cpp` | `TryDropLists` | the exe's copies of ~CDxDropList and of the four destructors under it (0x449D80 to 0x44A6E0) stand here, though nothing else in the file destroys a drop list. It brings .text to the original's size |
| `AoAClientCode/ShipSysBarFrame.cpp` | a second constructor of `CShipSysBarFrame` | the order of the class's two vtables (0x594D34, 0x594DC0), and its deleting destructor in front of the constructor |
| `AoAIncludeCode/AoA_World.cpp` | `ClearSquad` | ~SSquadData (0x4B1550) stands in front of SetSquadInfo, the first function that needs it |
| `DirectXCode/DxCapShipMesh.cpp` | the constructor of `SPart` | the clean-up states of the destructor 0x521240: something above it needed ~CGfxList |
| `DirectXCode/DxGunHeatDisplay.hpp` | `GetTextPos` | 0x441FB0 matches only with a member more in the class |
| `GfxCode/GfxMesh.cpp` | `ListCorners` | the exe's copy of CVarArray<short>::Add (0x502C70) stands in this object between those for SMeshPlane and SMeshOldVertex, though nothing in it that runs calls it; something above Read filled a list of short |
| `UtilCode/LinkList.hpp` | `CLinkIDList::MoveNode` | 0x4704F0, 0x4768A0, 0x4D1AA0, 0x4ED550, 0x508520, 0x52FE50 and 0x548F10 match only with a member more in the class |

## Known by the imports

The names of the imports stand in the exe in the order in which the linker first met them, also in functions that it dropped later. And it sorts the
import table by DLL in a way that depends on how many imports of each DLL it saw, so the table shows how many more there were than the exe has, and
mostly where: seven of USER32.dll, two of WSOCK32.dll, one each of KERNEL32.dll and MSVCRT.dll. COMCTL32.dll has its name in the exe, but no import: one
of its functions was seen and dropped too. With these functions all names and all tables stand in the original's order, and the Rich header
counts as many imports (413) and objects without a stamp (9) as the original's. Which functions the ones without a name were is made up.

| File | Function | Trace |
|---|---|---|
| `AoAClientCode/AoAMainWnd.cpp` | `GetArrowCursor` | LoadCursorA; between the end of StationDlg.cpp and here |
| `AoAClientCode/LoginProc.cpp` | `AskLogin` | DialogBoxParamA; between the end of ShipSysMgrWin.cpp and here |
| `AoAClientCode/LoginProc.cpp` | `ToWideText` | MultiByteToWideChar and one more of KERNEL32.dll in front of it; up to the middle of AoA_Scene.cpp |
| `AoAClientCode/AoAWndProc.cpp` | `MakeGameWindow`, `TranslateKeys`, `PaintGameWindow` | CreateWindowExA, RegisterClassA and seven more of USER32.dll; the one of COMCTL32.dll (InitCommonControls) may have stood anywhere. The new Win32 program that Visual C++ 6.0 makes calls just seven functions of it that the exe doesn't import: LoadString, RegisterClassEx, LoadAccelerators, TranslateAccelerator, BeginPaint, EndPaint and PostQuitMessage |
| `AoAClientCode/AoA_StationDlg.cpp` | `MakeSquadMgrWnd` | CreateDialogParamA, between DestroyWindows and InitControls |
| `AoAClientCode/OCHangerDlg.cpp` | `SetListColors` | SetBkColor; from the end of AoA_StationDlg.cpp to here |
| `AoAIncludeCode/AoAComm.cpp` | `ReadInterval` | atof; may have stood up to PingStats.cpp |
| `AoAIncludeCode/Params.cpp` | `GetFirstWord` | strchr, and one more of MSVCRT.dll that may have stood elsewhere, behind strchr up to DxEffectMgr.cpp (2.8.2 shows that; 2.8.0 alone allows any place from MotdDlg.cpp on) |
| `UtilCode/Comm.cpp` | `EndSend`, `SetSendRoom`, `Listen`, `Accept`, `GetLocalAddr`, `HasData` | the exe imports listen, accept, getsockname, select and WSAGetLastError, which it never calls, in this order between the imports of the functions around them, and two more of WSOCK32.dll around WSAGetLastError |

## Files that left nothing but a count

The tool stamp ("Rich header") of the exe counts the object files that the linker read, by compiler. It has 15 C++ files and one
C file more than we could recover. No code, data, text or import of them is in the exe, so all their functions were never called,
or they were empty like the `StdAfx.cpp` that Visual C++ makes for a project. `src/Unrecovered/` holds 16 files with only a comment
in their place. The count is proven. Names, contents and places are not, except that the C file can't be the first of the project,
since the import tables would then have another order. If another build of the game shows what they were, they should be replaced.
