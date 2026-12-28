# Names that are ours

The exe holds no symbols. A name in the source is the original's only where the exe shows it: in the text of an assert, in a message of
the log, in a file name of an assert or in the names of dialogs and commands. The comment at the class or file says so where that is the
case. All other names are ours and say what the thing does in the code. Where the code alone doesn't tell, they rest on:

- the data files: the field names of scripts (AIScriptHdlr.cpp), parameters (Params.cpp), the object database and the mission Curt3
- the packets: what the station and the server send
- the captions of dialogs, buttons and keys

g_..Unused.. and g_..Unread.. are places in .data and .bss that nothing in the exe reads; their numbers have no meaning.

## Files in which all names are ours

Except those that the comment at the head of the file, or at a class, calls the original's.

- AoAAICode/AIActions.hpp
- AoAAICode/AIScript.hpp
- AoAAICode/AutoPilot.hpp
- AoAAICode/SolveQuadratic.cpp
- AoAAICode/TargetingAI.hpp
- AoAAICode/WingmanAI.cpp
- AoAAICode/WingmanAI.hpp
- AoAClientCode/AoAGame.h
- AoAClientCode/AoAGfxChatWin.cpp
- AoAClientCode/AoAGfxChatWin.hpp
- AoAClientCode/AoAMainWnd.cpp
- AoAClientCode/AoAMainWnd.h
- AoAClientCode/AoA_DamageDisp.cpp
- AoAClientCode/AoA_DamageDisp.hpp
- AoAClientCode/AoA_GameInfoDisp.cpp
- AoAClientCode/AoA_GameInfoDisp.hpp
- AoAClientCode/AoA_Grid.hpp
- AoAClientCode/AoA_InfoWin.cpp
- AoAClientCode/AoA_InfoWin.hpp
- AoAClientCode/AoA_Input_Proc.hpp
- AoAClientCode/AoA_KeyWin.cpp
- AoAClientCode/AoA_PrefChange.hpp
- AoAClientCode/AoA_RadarDisp.cpp
- AoAClientCode/AoA_RadarDisp.hpp
- AoAClientCode/AoA_RangeDisp.cpp
- AoAClientCode/AoA_SquadListWin.cpp
- AoAClientCode/AoA_SquadListWin.hpp
- AoAClientCode/AoA_TgtWin.cpp
- AoAClientCode/AoA_TgtWin.hpp
- AoAClientCode/AoA_TgtWinMgr.hpp
- AoAClientCode/AoA_UsrLstWin.cpp
- AoAClientCode/AoA_UsrLstWin.hpp
- AoAClientCode/AoA_WeaponGroup.cpp
- AoAClientCode/AoA_WeaponGroup.hpp
- AoAClientCode/ArenaInfo.cpp
- AoAClientCode/ChatMsg.h
- AoAClientCode/CtrlCfgWin.hpp
- AoAClientCode/FighterSelectWin.hpp
- AoAClientCode/GameShip.cpp
- AoAClientCode/GroupCommWin.cpp
- AoAClientCode/GroupCommWin.hpp
- AoAClientCode/JoyCfgWinDx.hpp
- AoAClientCode/LoginDlg.h
- AoAClientCode/MentorText.hpp
- AoAClientCode/MotdDlg.cpp
- AoAClientCode/MotdDlg.hpp
- AoAClientCode/OCBankDlg.cpp
- AoAClientCode/OCBankDlg.hpp
- AoAClientCode/OCHdlr.cpp
- AoAClientCode/OptionsDisplay.hpp
- AoAClientCode/OuterchangeDlg.cpp
- AoAClientCode/OuterchangeDlg.hpp
- AoAClientCode/PointProjection.hpp
- AoAClientCode/PracticeDrones.hpp
- AoAClientCode/ShipSysBar.cpp
- AoAClientCode/ShipSysBar.hpp
- AoAClientCode/ShipSysBarFrame.cpp
- AoAClientCode/ShipSysBarFrame.hpp
- AoAClientCode/ShipSysMgrWin.cpp
- AoAClientCode/ShipSysMgrWin.hpp
- AoAClientCode/SpeedDisplay.hpp
- AoAClientCode/SquadMessagesDlg.h
- AoAClientCode/SquadRosterDlg.h
- AoAClientCode/SquadTest.hpp
- AoAClientCode/SquadTreatyDlg.h
- AoAClientCode/SquadsDlg.h
- AoAClientCode/StarMap.hpp
- AoAClientCode/StationDlg.h
- AoAClientCode/SysPowerBar.cpp
- AoAClientCode/SysPowerBar.hpp
- AoAClientCode/TgtBracketKinds.hpp
- AoAClientCode/TimeWinDx.hpp
- AoADBaseCode/AoA_MissionData.hpp
- AoADBaseCode/AoA_ObjDBase.cpp
- AoADBaseCode/AoA_ShipSystem.hpp
- AoADBaseCode/GunSystemData.hpp
- AoADBaseCode/MissileSystemData.cpp
- AoADBaseCode/MissileSystemData.hpp
- AoAIncludeCode/AoA_DispMgr.hpp
- AoAIncludeCode/Collisions.hpp
- AoAIncludeCode/FlagPlace.hpp
- AoAIncludeCode/Formation.hpp
- AoAIncludeCode/GameView.hpp
- AoAIncludeCode/MissionProcessHdlr.cpp
- AoAIncludeCode/MissionProcessHdlr.hpp
- AoAIncludeCode/MusicEngine.hpp
- AoAIncludeCode/PlayerCharacter.cpp
- AoAIncludeCode/PlayerCharacter.hpp
- AoAIncludeCode/ResMgr.hpp
- AoAIncludeCode/SceneEntityList.hpp
- AoAIncludeCode/ShipTurnFactor.cpp
- AoAIncludeCode/SoundNames.hpp
- AoAIncludeCode/TargetWindow.hpp
- AoAIncludeCode/WingmanHdlr.cpp
- AoAIncludeCode/WingmanHdlr.hpp
- AoAIncludeCode/formation.cpp
- DirectXCode/Dx7Api.hpp
- DirectXCode/DxBillboard.hpp
- DirectXCode/DxBox.hpp
- DirectXCode/DxCam.hpp
- DirectXCode/DxCapShipMesh.hpp
- DirectXCode/DxCenterAim.hpp
- DirectXCode/DxDynamicMeshMgr.hpp
- DirectXCode/DxErrorString.hpp
- DirectXCode/DxFVF.hpp
- DirectXCode/DxFVFGroupMgr.hpp
- DirectXCode/DxGamma.hpp
- DirectXCode/DxGunHeatDisplay.hpp
- DirectXCode/DxGunshot.hpp
- DirectXCode/DxImageInfo.hpp
- DirectXCode/DxLight.hpp
- DirectXCode/DxMat.hpp
- DirectXCode/DxMatrix.cpp
- DirectXCode/DxMesh.hpp
- DirectXCode/DxMslDisplay.hpp
- DirectXCode/DxObj.hpp
- DirectXCode/DxPoster.hpp
- DirectXCode/DxQuad.hpp
- DirectXCode/DxRoundBox.hpp
- DirectXCode/DxShotHit.hpp
- DirectXCode/DxSmokeEmitter.hpp
- DirectXCode/DxSurface.hpp
- DirectXCode/DxTextInfo.hpp
- DirectXCode/DxTgtIcon.hpp
- DirectXCode/DxTgtShipWin.hpp
- DirectXCode/DxTgtWin.hpp
- DirectXCode/DxTrails.hpp
- DirectXCode/DxWaveCube.hpp
- DirectXCode/DxWin.hpp
- GfxCode/ChaseView.hpp
- GfxCode/ExplosionHdlr.hpp
- GfxCode/FaceInfo.hpp
- GfxCode/GameWndMgr.cpp
- GfxCode/GameWndMgr.hpp
- GfxCode/GammaWin.hpp
- GfxCode/GdiFont.hpp
- GfxCode/GfxBox.hpp
- GfxCode/GfxDropList.hpp
- GfxCode/GfxDummy.cpp
- GfxCode/GfxDummy.hpp
- GfxCode/GfxItemBase.hpp
- GfxCode/GfxKtx.hpp
- GfxCode/GfxLight.hpp
- GfxCode/GfxLinePath.hpp
- GfxCode/GfxMat.cpp
- GfxCode/GfxMat.hpp
- GfxCode/GfxMesh.hpp
- GfxCode/GfxObj.cpp
- GfxCode/GfxObj.hpp
- GfxCode/GfxSpline.hpp
- GfxCode/GfxTgtBracket.hpp
- GfxCode/GfxWin.hpp
- GfxCode/GfxWinBase.hpp
- GfxCode/GfxWinTable.hpp
- GfxCode/WinBtn.cpp
- GfxCode/WinDropList.hpp
- GfxCode/WinSlider.cpp
- GfxCode/WinTable.hpp
- GfxCode/WinTextBox.cpp
- UtilCode/AoAAssert.hpp
- UtilCode/ClassLinker.hpp
- UtilCode/Comm.hpp
- UtilCode/Compress.hpp
- UtilCode/IDQueue.hpp
- UtilCode/IndexList.hpp
- UtilCode/LifeLinker.hpp
- UtilCode/LogFile.hpp
- UtilCode/MultiConfig.hpp
- UtilCode/Mutex.hpp
- UtilCode/NamedValues.hpp
- UtilCode/RadixSort.hpp
- UtilCode/Random.hpp
- UtilCode/Rect.hpp
- UtilCode/RefPtr.hpp
- UtilCode/SockAddr.hpp
- UtilCode/Str.hpp
- UtilCode/StrUtil.cpp
- UtilCode/Timer.hpp
- UtilCode/UpdateCounter.hpp
- WinUtilCode/MyDialog.hpp
- WinUtilCode/RichTextWnd.hpp

## Single names in other files

Classes, structures, functions and variables whose neighbours have the original's names or ones made from them. The address is that of the
function or variable in the exe; members, constants and what was expanded inline have none.

AoAAICode/AIScriptHdlr.cpp

- SetPoint()

AoAAICode/AutoPilot.cpp

- DotFirstApart()

AoAAICode/ObjectAI.cpp

- DotByValue()

AoAAICode/ObjectAI.hpp

- SAIParams
- CObjectAI::TickJink()
- CObjectAI::GetThreat() 0x4E5AA0
- CObjectAI::TurnTo() 0x4E5B60
- CObjectAI::m_bOnTarget
- CObjectAI::m_fECMRatio
- CObjectAI::m_fAccuracy
- CObjectAI::m_fBreakEvenDist
- CObjectAI::m_fFastSpeed
- CObjectAI::m_fFastFactor
- CScriptedAI
- CTorpedoAI 0x59FA24
- CMissileAI::Launch() 0x4E5110
- CRobotAI 0x59E75C
- CRobotAI::Jink() 0x4E6B10
- CObjectAI::m_bTeamChosen (2.9.2)

AoAAICode/RobotAI.cpp

- RandRoll()

AoAAICode/TargetingAI.hpp

- CTargetingAI::DropSeekers()

AoAClientCode/AOALoginDlg.h

- g_bUpdateAborted

AoAClientCode/AoAChatDlg.cpp


AoAClientCode/AoAGame.h

- CPingStats
- CPingStats::Reset() 0x49C860
- CPingStats::Add() 0x49C8D0
- CPingStats::m_dwMin
- SIntVector
- SSentState
- SSentState::Reset() 0x495EC0
- CGameNet::Reset() 0x4C23F0
- CGameNet::StartUpdates() 0x4C2440
- CGameNet::Touch() 0x4C2500
- CPerceivedDamage::Clear() 0x495C00
- CONTROL_FORWARD
- CFlightEngine::SetCorrection() 0x48D410
- CFlightEngine::UpdateAxes() 0x48FBA0
- CFlightEngine::FixAxes() 0x490560
- CFlightEngine::GetNoseCosine() 0x490530
- SFlightScale
- SFlightScale::Reset() 0x4C1120
- SShipState::Reset() 0x4C0E30
- SShipState::KeepControls() 0x4C0FD0
- SShipState::SetDirRight()
- SShipState::SetTurnRateX()
- SShipState::m_dwControlsEnd
- SShipMission
- SShipMission::m_cNeighbours
- SSystemDamage
- DAMAGELIST_START_ROOM
- CGameShip
- CGameShip::SetChaseTarget() 0x49CE10
- CGameShip::Refill() 0x49E060
- CGameShip::SetShieldPercent() 0x49F1C0
- CGameShip::m_pcParent
- CGameShip::m_pcFlag
- CGameShip::m_fSpacing
- CRecentIds
- CRecentIds::Reset() 0x4C3450
- CPlayer::m_ucLastSender
- CPlayer::m_bPlayerInfoSet
- CTerrainObjectHandler::Clear() 0x498520
- CTerrainObjectHandler::AddObjectAt() 0x49A100
- CTerrainObjectHandler::Destroy() 0x49A1A0
- CTerrainObjectHandler::Add() 0x49A9B0
- CTerrainObjectHandler::BuildGroups() 0x49A7C0
- CTerrainObjectHandler::AddArenaObjects() 0x49AC30
- CTerrainObjectHandler::m_dwNextId
- CAOATarget::TargetNearest() 0x4A2890
- CAOATarget::UpdateLocks() 0x4A2B50
- CAOATarget::TargetNextTableShip() 0x4A2DE0
- CAOATarget::FindPrevTarget() 0x4A3C40
- CAOATarget::SetWindowShip() 0x4A36A0
- CAOATarget::FindTarget() 0x4A3850
- CAOATarget::ResetWindows() 0x4A3340
- STurnRates
- STeamMember
- CTeam
- CTeamHdlr::Delete() 0x4E9180
- CGameRuleHdlr
- CScenarioHdlr
- SArenaListEntry
- SArenaListEntry::m_szServer
- CIgnore::Remove() 0x4957D0
- SSpawnedObject
- SSpawner
- CSpawnObjectHdlr::RemoveAll() 0x4C49E0
- CSpawnObjectHdlr::Add() 0x4C4A20
- SLoadPlayer
- SLoadObject
- SShotStats
- CScoreHdlr::GetChecksum() 0x495D10
- STurretGroupStatus
- SPlayerSquadTransfer
- SHeldInZone
- SNewSquadLeader
- CGrowList
- SWingTarget
- SHitFlag
- CAOAWorld::FreeNames()
- CAOAWorld::SetTorpedoRunSpeed() (2.9.2; the parameter's name is the original's)
- CAOAWorld::Init() 0x4A4AD0
- CAOAWorld::SetHeldInZone() 0x4B1AD0
- CAOAWorld::ShakeSelf() 0x4AEE60
- CAOAWorld::DeflectSelf() 0x4B2200
- CAOAWorld::SetSquadInfo() 0x4B16E0
- CAOAWorld::AddAI() 0x4AA2F0
- CAOAWorld::SpawnMentor() 0x4A99C0
- CAOAWorld::SetObjectToNumberTeam() 0x4B0A10
- CAOAWorld::SetSelfGunState() 0x4B2C10
- CAOAWorld::RechargeShip() 0x4B2340
- CAOAWorld::UpdateTimers() 0x4B23D0
- CAOAWorld::IsNearSelf() 0x4A4A20
- CAOAWorld::PlayLockWarning() 0x4AFC30
- CAOAWorld::RefillSelf() 0x4A66E0
- CAOAWorld::AddSystemDamage() 0x4A5D10
- CAOAWorld::FindArenas() 0x4B0860
- CAOAWorld::LoadMissionGroupBots() 0x4B40D0
- CAOAWorld::ReleaseShip() 0x4AAC20
- CAOAWorld::AddBotShip() 0x4A9800
- CAOAWorld::SetShipGroup() 0x4B4490
- CAOAWorld::ClearNeighbours() 0x4B46B0
- CAOAWorld::SetSelfThrust() 0x4A6380
- CAOAWorld::RemoveObject() 0x4A9490
- CAOAWorld::RemoveObjects() 0x4A96B0
- CAOAWorld::IsInWarningRange() 0x4A48A0
- CAOAWorld::SetObjectName() 0x4A8490
- CAOAWorld::LoadTune() 0x4010F0
- CAOAWorld::SetSelfShip() 0x4A6930
- CAOAWorld::GetECMShift() 0x4A9240
- CAOAWorld::ResetHud() 0x4A62F0
- CAOAWorld::GetSelfByIndex()
- CAOAWorld::m_fShieldPods
- CAOAWorld::m_fWarningSlope
- CAOAWorld::m_fECMEffectiveness
- CAOAWorld::m_pcMissions
- CAOAWorld::m_ppcNames
- CAOAWorld::m_pcSettings
- CAOAWorld::m_szObjectFile
- CAOAWorld::m_pcHitLog
- CAOAWorld::m_pcHitTakenLog
- CAOAWorld::m_pcIgnoreList
- CAOAWorld::m_pcScores
- CAOAWorld::m_fBountyPerSecond
- CAOAWorld::m_pcWatchShip
- CAOAWorld::m_fSelfNearRange
- CAOAWorld::m_bMissionRunning
- CAOAWorld::m_pcGameRules
- CAOAWorld::m_bAnnounceLeader
- CAOAWorld::m_fStartRange
- CAOAWorld::m_vStart
- CAOAWorld::m_apcFlags
- CAOAWorld::m_pcMission

AoAClientCode/AoAScene.h

- CAOAScene::Quit() 0x450DB0
- CAOAScene::EndGame()
- CAOAScene::SaveSettings() 0x450F00
- CAOAScene::SaveShipSettings() 0x452E80
- CAOAScene::SaveKeymaps() 0x453680
- CAOAScene::LoadKeymaps() 0x4539D0
- CAOAScene::DrawFlight() 0x44D690
- CAOAScene::UpdateShips()
- CAOAScene::SetPilotTarget() 0x4553B0
- CAOAScene::SaveLoginInfo() 0x455950
- CAOAScene::CheckLoginName() 0x455500
- CAOAScene::IsPilotOn() 0x4554F0
- CAOAScene::StartWakeupTimer() 0x454C30
- CAOAScene::GetEntry()
- CAOAScene::SetDefaultKeys() 0x451910

AoAClientCode/AoAWndProc.cpp

- InitGameWindow() (2.7.1: 0x4774F0)
- g_hSightCursor 0x5E34DC
- g_hPrevActive 0x5E34E4
- g_hCursorArrow 0x5E34E8
- g_pabShiftHeap

AoAClientCode/AoA_Client_Comm.cpp

- RefreshUpdateWnd() 0x445AB0
- s_cSystemDamage 0x5E2E98

AoAClientCode/AoA_DamageDisp.hpp

- CDamageDisp::SetRow()

AoAClientCode/AoA_Gfx.cpp

- CreateLayeredText()
- SetView()
- GetItemFrame()

AoAClientCode/AoA_Gfx.hpp

- SPlacedImage::MoveTo() 0x43A260
- SMarkSides
- g_fGfxFov 0x5E2F58
- CAOAGfx::ClearPicture() 0x43FAC0
- CAOAGfx::UpdateView() 0x43E310
- CAOAGfx::FindShipAt() 0x440470
- CAOAGfx::DrawShipTexts() 0x43C260
- CAOAGfx::AddZone() 0x441090
- CAOAGfx::DrawZones() 0x4411F0
- CAOAGfx::SetAlwaysShown() 0x43B350
- CAOAGfx::ExtendRange() 0x43CBE0
- CAOAGfx::ShowFps() 0x440F60
- CAOAGfx::ResetProjection() 0x43E280
- CAOAGfx::GetPickedShip() 0x440570
- CAOAGfx::UpdateShipName() 0x43B140
- CAOAGfx::AddShip() 0x43AEB0
- CAOAGfx::GetShipTag()
- CAOAGfx::FindShipTag()

AoAClientCode/AoA_Grid.hpp

- CGridView::AllocPoints()

AoAClientCode/AoA_Scene.cpp

- CAOAScene::SwitchToNewNebulae()
- g_dwUnused12 0x5E35B4
- g_dwUnread10 0x5E3534
- s_fSeeRangeSq 0x5E35B0
- CShipVector
- s_bShipFlag 0x5C6D8E
- s_bPicked

AoAClientCode/ArenaInfo.cpp

- ClampByte()

AoAClientCode/ChatListener.h

- IChatListener::OnRequestDone() 0x403870

AoAClientCode/ChatMsg.h

- ParseChatLine() 0x49FFC0

AoAClientCode/ClientComm.h

- SPositionStatus
- STargetSlots
- SNameEntry
- CDataFileNames::AddName() 0x495B80
- SSquadInvite
- CClientComm::SendPings()
- CRemoteMsgQueue::GetTotal() (2.9.2)
- CClientComm::Init() 0x432F30
- CClientComm::SetSquad() 0x433430
- CClientComm::ReceiveTreatiesTo() 0x4361F0
- CClientComm::ReceiveDownloadList() 0x436790
- CClientComm::ReceivePrivateChat() 0x437020
- CClientComm::FreeRecs()
- CClientComm::ReceivePositionUpdate() 0x437A00
- CClientComm::ReceiveLoadPlayer() 0x438300
- CClientComm::SendPositionUpdate() 0x437DC0
- CClientComm::NeedsDownload() 0x438AC0

AoAClientCode/LoginDlg.h

- CLoginUI::CreateFont()

AoAClientCode/LoginProc.cpp


AoAClientCode/OCBankDlg.hpp

- COCBankDlg::Transfer()

AoAClientCode/OCHdlr.hpp

- IOCNotify

AoAClientCode/OuterchangeDlg.hpp

- COCProgressDlg::OnStep() 0x47AD80

AoAClientCode/ShipSysMgrWin.hpp

- CShipSysMgrWin::CheckBar() 0x430750
- CShipSysMgrWin::AddToOrder()

AoAClientCode/UserListDx.cpp

- g_dwUnused3 0x5E3928

AoAClientCode/UserListDx.hpp

- SUserSize
- CUserListDx::SetPanelTex()
- CUserListDx::SetPartPosition()

AoADBaseCode/AoA_MissionData.hpp

- SMissionWaypoint::m_fSwitchDist
- SMissionGroup::m_pcLeader
- CMission::AddShip() 0x4CBC50
- SMissionWaypoint::m_cTargetGroup
- CMission::FindGroup() 2.9.2: 0x4C91E0
- CMission::RemoveShip() 2.9.2: 0x4CA300

AoADBaseCode/AoA_SceneObj.hpp

- CSceneObjName
- SObjectReserved
- CSceneObj::Reset() 0x4D03C0
- CSceneObj::ReadOld() 0x4D08E0
- CSceneObj::WriteConfig() 0x4D0EA0
- CSceneObj::LoadSystemTypes() 0x4D1490
- CSceneObj::SetGfxObj() 0x4D03A0
- CSceneObj::CopyFrom() 0x4D0270
- CSceneObj::CycleMissiles() 0x4D1580
- CSceneObj::HitTest() 0x4D16D0

AoADBaseCode/AoA_ShipSystem.cpp

- MakeSystem()
- HasGuns()

AoADBaseCode/AoA_ShipSystem.hpp

- OBJCLASS_UNUSED_5005
- ceSystemOtherGun
- SSystemConfigEntry
- CSystemConfig
- SSystemItem
- CShipSystem::LinkItem()
- CShipSystem::SoakDamage()
- CShipSystem::ReadOldBlock() 0x4D39F0
- CShipSystem::AddTypeName() 0x4D3CA0
- CShipSystem::IsActive() 0x4F0BC0
- CMountSystemData
- CMountSystemData::FindSlotOfType() 0x4DF8B0
- CMountSystemData::RemoveSlots() 0x4DF9A0
- CMountSystemData::MoveSlot() 0x4DFAC0
- CMountSystemData::AddSlot() 0x4DF640
- CMountSystemData::CycleMissileSlot() 0x4DFD50
- SMainSystems
- CShipSystemManager::ReadOld() 0x4D5440
- CShipSystemManager::WriteWeaponConfig() 0x4D8FB0
- CShipSystemManager::ReadWeaponConfig() 0x4D9310
- CShipSystemManager::MoveSystem() 0x4D86A0
- CShipSystemManager::SetGunGroup() 0x4D9A10
- CShipSystemManager::LinkGfxItems() 0x4D9BD0
- CShipSystemManager::Init()
- CShipSystemManager::UpdateGunGroup()
- CShipSystemManager::GetSystemItem()
- CShipSystemManager::CalcMuzzleSpeed()
- CShipSystemManager::CopyFrom() 0x4D4E70
- CShipSystemManager::RemoveAllSystems() 0x4D4D10
- CShipSystemManager::TickSystems() 0x4D5910
- CShipSystemManager::TickPower() 0x4D5AA0
- CShipSystemManager::RepairSystems() 0x4D8A20
- CShipSystemManager::DamageSystems() 2.9.2

AoADBaseCode/GunSystemData.cpp

- g_adwUnused5 0x5E4288

AoADBaseCode/GunSystemData.hpp

- CGunSystemData::IsReloaded() 0x4DD2F0
- CGunSystemData::ResetReload() 0x4DD440
- CGunSystemData::RandomizeReload() 0x4DD100
- CGunSystemData::SetBit()
- CGunSystemData::Write() 0x4DC890
- CGunSystemData::GetSentRate()
- CGunSystemData::CopyGun()

AoADBaseCode/MissileSystemData.hpp

- CMissileSystemData::m_dwAccuracy
- CMissileSystemData::m_dwMinRange
- CMissileSystemData::m_dwFuseRange

AoAIncludeCode/AoAComm.cpp

- CAOAComm::SendConfirm()

AoAIncludeCode/AoAComm.h

- CAOAComm::Init() 0x4876A0
- CAOAComm::SetSquad()
- CAOAComm::SendToPeer() 0x4883F0
- CAOAComm::RetryMessages() 0x488CF0
- CAOAComm::ZeroOutOfRange() 0x489860
- CAOAComm::ReceivePing() 0x489900
- CAOAComm::ReceiveStationChat() 0x48CA40
- CAOAComm::SetNextEvent() 0x48B5F0
- CAOAComm::ClearEvent() 0x48B630
- CAOAComm::SendStationPing() 0x48C950
- CAOAComm::OnLoadStep()
- CAOAComm::SetCommParam() 0x565840
- CAOAComm::SendDeleteMOTD() 0x48BF40
- CAOAComm::SendRenumberMOTD() 0x48C040
- CAOAComm::SendRemoteCommand() 0x489B00
- CAOAComm::SendChatLine() 0x48B540
- CAOAComm::SendTurretStatus() 0x48BB40
- CAOAComm::AskWingmanTarget() 0x48BC10
- CAOAComm::SendShipKilled() 0x48BC80
- CAOAComm::SendRemotePassword() 0x48BDD0
- CAOAComm::SendRemoteLogout() 0x48BE80
- CAOAComm::RequestObject() 0x48C510
- CAOAComm::SendPlayerInfo() 0x48C660
- CAOAComm::SendTransferFlag() 0x48CEA0
- CAOAComm::SendDeleteSquadMessage() 0x48AF30
- CAOAComm::FireMissile()
- CAOAComm::SendLoadMission() 2.9.2: 0x489970
- CAOAComm::SendUnloadMission() 2.9.2: 0x489A10

AoAIncludeCode/AoA_Gunshot.cpp

- s_apcShotNames
- g_adwUnused3 0x5E3940

AoAIncludeCode/AoA_Gunshot.hpp

- CGunshotItem
- CBeamHdlr 0x5E3DA4
- CBeamHdlr::OnSystemDestroyed() 0x4B8E80
- CBeamHdlr::OnMissileHit() 0x402060
- CGunshotNotify::OnHit()

AoAIncludeCode/AoA_World.cpp

- ArmTorpedo(), DisarmTorpedo() (2.9.2)
- s_sLastLoadPlayer 0x5E3B60
- s_apcRankPasswords 0x5D2C64
- g_dwUnused1 0x5E3D90

AoAIncludeCode/SquadMgr.cpp

- ReadIds() (2.9.2)

AoAIncludeCode/Collisions.cpp

- Subtract()

AoAIncludeCode/Collisions.hpp

- CCollisions::UpdateMissiles() 0x4B6610
- CCollisions::DeflectShip() 0x4B6DE0
- CCollisions::DoShieldReflection() 0x4B79A0
- CCollisions::OnObjectGone() 0x4B6030
- CCollisions::CollideObjects(), CollideWithStopWarp() (2.9.2)

AoAIncludeCode/FlightEngine.cpp

- DotInOrder()
- LimitInto()
- TORPEDO_RUN_TURN_DIVISOR
- TORPEDO_RUN_ACCEL_DIVISOR

AoAIncludeCode/Joystick.hpp

- CInputDx::SetWindow() 0x565840
- CInputDx::Free() 0x565AC0

AoAIncludeCode/KeyInfo.hpp

- CKeyInfo::CopyBinding() 0x4B9AC0
- CKeyInfo::Unmap()

AoAIncludeCode/KeyMgr.cpp

- CKeyList::FindMatch()

AoAIncludeCode/KeyMgr.hpp

- CActionName
- CKeyList
- CKeyList::RemoveKey()
- CKeyMgr::ShowHeldKeys() 0x4BEFB0
- CKeyMgr::UseDefaults() 0x4BEDB0
- CKeyMgr::BindKey() 0x4BB530
- CKeyMgr::KeyToText() 0x4BBD70
- CKeyMgr::AddKey() 0x4BAD70
- CKeyMgr::CKeyEvents
- CKeyMgr::m_pcHelpWin
- CKeyMgr::m_pcHelpBox

AoAIncludeCode/Params.cpp

- GetWord() 0x56D690

AoAIncludeCode/Params.hpp

- CParams::m_bLoaded

AoAIncludeCode/PlayerLoginInfo.hpp

- SPlayerMark::m_dwDisposition
- CPlayerLoginInfo::GetPlayerDisposition() 0x47B2C0
- CPlayerLoginInfo::GetPlayerBlipType() 0x47B320

AoAIncludeCode/ResMgr.hpp

- IOdbListener
- CResMgr::GetFighterNames() 0x4CEEC0
- CResMgr::FindObjType() 0x4CF160
- CResMgr::FindSystem() 0x4CF670
- CResMgr::AddRecord() 0x4CE660
- CResMgr::GetType() 0x4CE8E0
- CResMgr::FindRecord()
- CResMgr::LoadDataFile() (2.9.2)

AoAIncludeCode/SceneEntityList.cpp


AoAIncludeCode/ShotPredictor.hpp

- SShotPrediction

AoAIncludeCode/TargetWindow.cpp

- CTargetWindow::ListSystems()
- AsVessel()

AoAIncludeCode/TargetWindow.hpp

- CTargetWindow::Select() 0x4C9580

AoAIncludeCode/aoa_sound.cpp


AoAIncludeCode/aoa_sound.hpp

- CAOASound::SetMuted() 0x493570
- CAOASound::StartStreams() 0x4935E0
- CAOASound::CreateBuffer() 0x493C40
- CAOASound::Stop() 0x493F30
- CAOASound::Play() 0x493FE0
- CAOASound::SetVolume() 0x494290
- CAOASound::SetPan() 0x494370
- CAOASound::FindLayer() 0x494660
- CAOASound::IsReady() 0x494770
- CAOASound::LogError() 0x4949F0
- CAOASound::OpenData() 0x494C00
- CAOASound::OnTranslated() 0x494D10

DirectXCode/Dx3DSurface.hpp

- CDxStageStates::Get()

DirectXCode/Dx7Api.cpp

- GetDisplayBits()

DirectXCode/Dx7Api.hpp

- CDxImageMgr
- SDxFrameUse
- SDxBlockReq
- SDxBlockReq::fFit
- SDxTexKind
- CDxTexView::OnFrameAlloc()
- CDxTexView::SetTexture() 0x54E9C0
- CDxTexView::RemoveFrames() 0x54EE40
- CDxTexView::AddFrame() 0x54EDA0
- CDxTexView::m_cName
- CDxTex::AllocTexture() 0x54FB20
- CDxTex::AllocCompatibleTexture() 0x54FF70
- CDxTex::CreateContentFromRawData() 0x550300
- CDxTex::SetBumpMap() 0x550780
- CDxTex::IsUsedBy()
- CDxTex::FindFreeBlocks() 0x550950
- CDxTex::SetName() 0x54F420
- CDxTex::Detach() 0x54F4C0
- CDxTex::Fits() 0x54F990
- CDxTex::FindBlock() 0x54F880
- CDxTex::AllocBlock() 0x54F710
- CDxTex::FindUse() 0x550F60
- CDxTex::AddUse() 0x54F830
- CDxTex::Alloc() 0x54FA50
- CDxTex::FreeUse() 0x54FAB0
- CDxTex::GetUse() 0x54FAF0
- CDxTex::m_cUses
- CDxTextItem
- SDxTextDraw
- CDxTextMgr::FindText()
- CDxTextMgr::SLayer
- CDx3DDeviceList
- CDx7Api::SView
- SDxSettings

DirectXCode/DxBillboard.cpp

- GetUp()

DirectXCode/DxBox.cpp

- CopyList()

DirectXCode/DxCapShipMesh.hpp

- CDxCapShipMesh::ceDummyShield

DirectXCode/DxDynamicMeshMgr.cpp

- GetSpaceDiagonal()
- DeleteAt()

DirectXCode/DxEffectMgr.cpp

- SetAxesOf()
- EndsInSlash(), IsSubDir(), LoadFxFile() (2.9.2)
- CGfxSfxMgr (2.9.2): AddEmitter(), RemoveEmitter(), AddGroup(), LoadDir(), FindFile()

DirectXCode/DxMesh.cpp

- GetAxes()
- GetPrev()

DirectXCode/DxMesh.hpp

- CDxMeshMgr::ProjectBumpTextures() 0x538AB0

DirectXCode/DxMslDisplay.cpp

- RemoveTexture()

DirectXCode/DxRoundBox.hpp

- CDxRoundBox::Build() 0x51E280

DirectXCode/DxSmokeEmitter.hpp

- CFxMatrix
- RemoveOldParticles(), ReadOther(), SetId(), GetMostWidth() (2.9.2)

DirectXCode/DxSmokeShape.cpp

- ReadVersion()

DirectXCode/DxSurface.hpp

- CDxSurface::SetFormat() 0x548810
- CDxSurface::Allocate() 0x548F10
- CDxSurface::CreateFrom() 0x54A250
- CDxSurface::FillBumpMap() 0x54DC80
- CDxSurface::CreateLike() 0x54A0D0
- CDxSurface::Load() 0x54A540

DirectXCode/DxTex.cpp

- g_cDxTexSurface 0x607900
- DetachAll() 0x54F4C0

DirectXCode/DxTgtShipWin.cpp

- TurnBackAll()
- GetMeshId()

DirectXCode/DxTgtWin.cpp

- GetText()
- ReadRect()
- HUD_ARCHIVE
- LOCK_TEXT_COLOR
- SKIN_LOCK_TEXT_COLOR

DirectXCode/DxTrails.hpp

- STrailInfo
- CTrailNode

DirectXCode/DxUnusedPoster.cpp

- g_cUnusedPoster

DirectXCode/DxWin.hpp

- SDxBtnColor
- CDxWinTable::BACK_NONE
- CDxWinTable::SetBack() 0x562450
- CDxEditBox::SetFont() 0x527130
- CDxDropList::SetFont() 0x524290

GfxCode/FaceInfo.cpp

- GetIndex()

GfxCode/GameWndMgr.hpp

- CGameWndMgr::m_pcGrabWin

GfxCode/GdiFont.hpp

- CGdiText 0x50A7F0

GfxCode/GfxColor.hpp

- CColor::ScaleRGB() (2.8.2, 2.9.2)

GfxCode/GfxDummy.cpp

- GFXDUMMY_DATAID

GfxCode/GfxItemBase.hpp

- CGfxItemBase::GetTopParent() 0x4B8F90
- CGfxBoxItem 0x4F8A70
- CGfxItemBase::CheckSize() (2.9.2)

GfxCode/GfxKtx.hpp

- CGfxKtx::EType

GfxCode/GfxLinePath.cpp

- GFXLINEPATH_VERSION
- MIN_BEND_LEN

GfxCode/GfxMatrix.hpp

- CFrame
- CFrame::TurnAxis() 0x53D690
- CMatrix
- CMatrix::RotateAbout(), CMatrix::SetZero() (2.9.2)

GfxCode/GfxMesh.cpp

- g_dwUnused2 0x5E41F0
- GFXMESH_DATAID

GfxCode/GfxMesh.hpp

- SGfxTouch
- CGfxMesh::Touches() 0x501280

GfxCode/GfxObj.cpp

- MESH_TEST_SIZE
- CopyItem()

GfxCode/GfxObj.hpp

- CGfxObj::Touches() 0x505130
- CGfxObj::TouchesMeshes() 0x505390

GfxCode/GfxSlider.hpp

- CGfxSlider::m_sLight

GfxCode/GfxVector.hpp

- CVector
- CVector::NormalizeNonZero()
- CVector::NormalizeSafe()

GfxCode/GfxWinBase.cpp

- IsUnder()
- SkipData()

GfxCode/GfxWinBase.hpp

- CGfxWinSurface
- SGfxWinState
- CGfxWinBase::IsHit()

GfxCode/GfxWinTable.cpp

- ToRect()
- MeasureText()
- CGfxWinTable::PickCell()

GfxCode/WinTable.cpp

- DrawCell()

UtilCode/ClassLinker.hpp

- CClassLinker 0x59E004

UtilCode/Comm.hpp

- CComm::Listen()

UtilCode/Compress.hpp

- CCompress::Expand() 0x56CC00

UtilCode/DataFile.hpp

- CDataFile::Open() 0x56A5D0
- CDataFile::Reset()
- CDataFile::Close() 0x56A8E0
- CDataFile::Write() 0x56A890
- CDataFile::GetCrc() 0x56A900
- CDataFile::m_cLine

UtilCode/DataHandler.hpp

- CDataHandler::GetEntry() 0x56B470
- CDataHandler::GetEntryCrc() 0x56B880
- CDataHandler::GetEntryInfo() 0x56AAD0
- CDataHandler::FindEntry() 0x56AB20
- CDataHandler::UpdateCrc() 0x56B6B0
- CDataHandler::GetEntrySize() 0x56B940
- CDataHandler::Find() 0x56BAD0
- CDataHandler::m_acError

UtilCode/DataStream.hpp

- CDataStream::SkipBlock()
- CDataStream::GetReadPtr() 0x449800
- CDataStream::GetReadLeft()
- CDataStream::WriteString()
- CDataStream::ReadString()
- CDataStream::ReadFile()
- CDataStream::BeginBlock() 0x4499E0

UtilCode/LifeLinker.hpp

- CLifeLinkItem 0x59DFF0

UtilCode/LinkList.hpp

- CLinkIDList
- CLinkIDList::AddItem() 0x4C97D0

UtilCode/LogFile.cpp

- OpenFile()

UtilCode/MultiConfig.hpp

- CMultiConfig::GetOrMakeConfig() 0x456AA0

UtilCode/Mutex.hpp

- CMutexLock

UtilCode/PtrDList.hpp

- CPtrDNode
- CPtrDataList
- CPtrDataList::GetNodeAt() 0x422490
- CPtrDataList::GetNodeItem()

UtilCode/Rect.hpp

- SRect::IsSet()

UtilCode/Str.hpp

- CStr::MakeLower()
- CStr::CountLength()
- CStr::Set() 0x5688A0
- CStr::GetASCII()
- IsStrEmpty()

UtilCode/StrUtil.cpp


UtilCode/Timer.cpp

- g_adwUnused1

UtilCode/VarArray.hpp

- CVarArray::Set() 0x4CDD20

UtilCode/XYZ.hpp

- SFloatPair
- CMatrix_f

WinUtilCode/MyDialog.hpp

- SEditInfo 0x5671E0
- CMyDialog::CancelEdit()

WinUtilCode/RichTextWnd.hpp

- CRichTextWnd::AddLink() 0x5667F0
