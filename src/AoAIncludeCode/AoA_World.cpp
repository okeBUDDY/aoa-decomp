// FLAGS: /MD /W3 /GX /O2 /Ob2 /DWIN32 /DNDEBUG /D_WINDOWS /D_AFXDLL /D_MBCS
// CAOAWorld (AoA_World.cpp). Only the functions recovered so far.
#include <stddef.h>       // not used here, it only sets the number of declarations (docs/pch.md)
#include "Str.hpp"
#include "WinTypes.hpp"
#include "AoAScene.h"
#include "AoAGame.h"
#include "GameView.hpp"
#include "GfxObj.hpp"
#include "Random.hpp"
#include "AoAClient.h"
#include "AOAStationDlg.h"
#include "ClientComm.h"
#include "ResMgr.hpp"
#include "PlayerLoginInfo.hpp"
#include "GunSystemData.hpp"
#include "MissileSystemData.hpp"
#include "Timer.hpp"
#include "AoA_Gunshot.hpp"
#include "AIScript.hpp"
#include "ObjectAI.hpp"
#include "Collisions.hpp"
#include "TargetFilter.hpp"
#include "TargetWindow.hpp"
#include "ZoneHandler.hpp"
#include "ChatMsg.h"
#include "SquadTest.hpp"
#include "AoA_GameInfoDisp.hpp"
#pragma hdrstop
#line 29 "D:\\dv\\aoa\\Src\\AoAIncludeCode\\AoA_World.cpp"

extern CResMgr g_cResMgr;          // 0x5e4200
extern CTimer* g_pcTime;           // 0x5e350c
extern CRandom* g_pcRandom;         // 0x5e34ec
// GLOBAL: AOA_2_8_0 0x5e3b60
static SLoadPlayer s_sLastLoadPlayer;   // the last one that LoadPlayer took (placeholder name)

// TEMPLATE: AOA_2_8_0 0x412920
// ?Find@?$CLinkIDList@II@@QAEPAV?$CLinkIDNode@II@@ABI@Z
// TEMPLATE: AOA_2_8_0 0x455e40
// ?DeleteNode@?$CLinkIDNode@II@@QAEXXZ
// TEMPLATE: AOA_2_8_0 0x4b52b0
// ?AddNode@?$CLinkIDList@II@@QAEPAV?$CLinkIDNode@II@@ABI@Z
// TEMPLATE: AOA_2_8_0 0x4b5570
// ??0?$CLinkIDNode@II@@QAE@PAV?$CLinkIDList@II@@ABI@Z
// TEMPLATE: AOA_2_8_0 0x4b5210
// ?GetItem@?$CLinkIDList@II@@QAEPAIABI@Z
// TEMPLATE: AOA_2_8_0 0x4b5240
// ?CanNotify@?$CClassLinker@VCAOAWorld@@@@QAE_NXZ
// TEMPLATE: AOA_2_8_0 0x4b5760
// ?Add@?$CVarArray@USInviteEntry@@@@QAEIIPBUSInviteEntry@@@Z
// TEMPLATE: AOA_2_8_0 0x4b5960
// ?Add@?$CVarArray@USSolicitEntry@@@@QAEIIPBUSSolicitEntry@@@Z
// TEMPLATE: AOA_2_8_0 0x4b4a80
// ??1?$CClassLinker@VCAOAWorld@@@@UAE@XZ
// VTABLE: AOA_2_8_0 0x59dca4
// class CClassLinker<CAOAWorld>
// SYNTHETIC: AOA_2_8_0 0x4b51d0
// ??_G?$CClassLinker@VCAOAWorld@@@@UAEPAXI@Z

// FUNCTION: AOA_2_8_0 0x4a43a0
// ??0CAOAWorld@@QAE@XZ
CAOAWorld::CAOAWorld()
{
    m_fSelfNearRange = 150000.0f;
    m_pcWatchShip = NULL;
    m_lSelfShots = 0;
    m_lWatchShots = 0;
    m_iArenaMinLevel = 0;
    m_fBountyPerSecond = 0.0f;
    m_pParams = NULL;
    m_pcDeathStats = NULL;
    m_vBeforeSpec.x = 0.0f;
    m_vBeforeSpec.y = 0.0f;
    m_vBeforeSpec.z = 0.0f;
    m_dwLockedThrottle = 30000;
    m_dwSavedThrottle = 0;
    m_pcWarningIndicatorNotify = NULL;
    m_ppcNames = NULL;
    m_dwUnkddc84 = 0;
    m_bSelfOnAI = false;
    m_bSoundOn = true;
    m_dwUnkddc78 = 0;
    m_bOffline = false;
    m_bTrackTerrain = false;
    m_szRemotePassword[0] = '\0';
    m_bThrottleLocked = false;
    m_pcSettings = NULL;
    m_pShips = NULL;
    m_pcHitLog = NULL;
    m_pcHitTakenLog = NULL;
    m_pcSquadMgr = NULL;
    m_pPrefs = NULL;
    m_ucMaxPlayers = MAX_PLAYERS;
    m_usMaxObjects = MAX_OBJECTS;
    m_dwUnkddb70 = 2000;
    m_dwUnkddb74 = 2000;
    m_pcTracker = NULL;
    if (!m_acSelf[0].m_pNet)
    {
        CPlayer* pcSelf = &m_acSelf[0];
        pcSelf->Reset();
        m_acSelf[0].m_pNet = new CGameNet;
        CGamePlayer sPlayer;
        memset(&sPlayer, 0, sizeof(sPlayer));
        sprintf(sPlayer.m_szName, "Offline");
        sPlayer.m_dwAccess = 4;
        pcSelf->SetPlayerInfo(&sPlayer);
    }
    m_cUnkddc30.m_uGrowBy = 20;
    strcpy(m_szObjectFile, "AoAObjects.odb");
    strcpy(m_szUnkddbe0, "ym");
    m_psQueuedState = NULL;
    m_pcIgnoreList = NULL;
    m_pIdList = NULL;
    m_psFlight = 0;
    m_pcAllies = NULL;
    m_bServer = false;
    m_pcArena = NULL;
    m_pcteamHdlr = NULL;
    m_pcSpawnHdlr = NULL;
    m_dwNextSecond = g_pcTime->Now();
    m_bMissionRunning = false;
    m_dwMissionSeconds = 0;
    m_pcGameRules = NULL;
    m_bAnnounceLeader = true;
    m_fAIFastFactor = 0.0f;
    m_bUnkddce4 = false;
    m_bUnkddcfc = false;
    m_pcMissions = NULL;
    m_fNearRange = 0.0f;
    m_lMaxPerTeam = 0;
    m_dwUnkddd5c = 0;
    m_iTargetingAIs = 0;
    m_bArenaListSet = false;
    m_apcFlags[0] = NULL;
    m_apcFlags[1] = NULL;
    m_dwNextUpdate = 0;
    m_iLaunchCount = 1;
    m_fTurretOcv = 1.0f;
    m_szPlayerName[0] = '\0';
    m_szSquadName[0] = '\0';
    m_bUnkddd90 = false;
}

#line 7696
// FUNCTION: AOA_2_8_0 0x4a4810
// ?RegisterWarningNotify@CAOAWorld@@QAEXPAVCWarningNotify@@@Z
void CAOAWorld::RegisterWarningNotify(CWarningNotify* pcNotify)
{
#line 306
    AOA_ASSERT(m_pcWarningIndicatorNotify == NULL);
    m_pcWarningIndicatorNotify = pcNotify;
}

#line 310
// FUNCTION: AOA_2_8_0 0x4a4850
// ?UnregisterWarningNotify@CAOAWorld@@QAEXPAVCWarningNotify@@@Z
void CAOAWorld::UnregisterWarningNotify(CWarningNotify* pcNotify)
{
    if (pcNotify && m_pcWarningIndicatorNotify)
    {
#line 318
        AOA_ASSERT(m_pcWarningIndicatorNotify == pcNotify);
        m_pcWarningIndicatorNotify = NULL;
    }
}

// FUNCTION: AOA_2_8_0 0x4a48a0
// ?IsInWarningRange@CAOAWorld@@QAE_NPAUSShipState@@0@Z
bool CAOAWorld::IsInWarningRange(SShipState* psShip, SShipState* psSelf)
{
#define AXIS(row, col) psShip->m_aafAxis[row][col]      // col 0: right, 1: up, 2: forward
    if (psShip->m_dwControls & 0x40)
    {
        float fZ = psSelf->m_vPos.z - psShip->m_vPos.z;
        float fY = psSelf->m_vPos.y - psShip->m_vPos.y;
        float fX = psSelf->m_vPos.x - psShip->m_vPos.x;
        float fAhead = fX * AXIS(0, 2) + (fY * AXIS(1, 2) + fZ * AXIS(2, 2));
        if (fAhead > 0.0f)
        {
            float fMoveZ = psSelf->m_vWantVelocity.z - psShip->m_vVelocity.z;
            float fMoveY = psSelf->m_vWantVelocity.y - psShip->m_vVelocity.y;
            float fMoveX = psSelf->m_vWantVelocity.x - psShip->m_vVelocity.x;
            // when a shot of speed 4500 gets there
            float fTime = fAhead / (4500.0f - (fMoveX * AXIS(0, 2) + (fMoveY * AXIS(1, 2) + fMoveZ * AXIS(2, 2))));
            if ((float)fabs(((fMoveX * AXIS(0, 0) + (fMoveY * AXIS(1, 0) + fMoveZ * AXIS(2, 0))) * fTime +
                             (fX * AXIS(0, 0) + (fY * AXIS(1, 0) + fZ * AXIS(2, 0)))) / fAhead) < m_fWarningSlope &&
                (float)fabs(((0 - (fMoveX * AXIS(0, 1) + fMoveY * AXIS(1, 1) + fMoveZ * AXIS(2, 1))) * fTime +
                             (0 - (fX * AXIS(0, 1) + fY * AXIS(1, 1) + fZ * AXIS(2, 1)))) / fAhead) < m_fWarningSlope)
                return true;
        }
    }
    return false;
#undef AXIS
}

// FUNCTION: AOA_2_8_0 0x4a4a20
// ?IsNearSelf@CAOAWorld@@QAE_NPBU_D3DVECTOR@@@Z
bool CAOAWorld::IsNearSelf(const D3DVECTOR* pvPos)
{
    float fX = (pvPos->x - GetSelf()->m_sState.m_vPos.x) / 10.0f;
    if (fX > 5000.0f)
        return false;
    float fY = (pvPos->y - GetSelf()->m_sState.m_vPos.y) / 10.0f;
    if (fY > 5000.0f)
        return false;
    float fZ = (pvPos->z - GetSelf()->m_sState.m_vPos.z) / 10.0f;
    if (fZ > 5000.0f)
        return false;
    if (fZ * fZ + fY * fY + fX * fX > 25000000.0f)
        return false;
    return true;
}

// FUNCTION: AOA_2_8_0 0x4a4ad0
// ?Init@CAOAWorld@@QAEXXZ
void CAOAWorld::Init()
{
    float fRating1;
    float fRating3;
    float fRating2;
    unsigned int uSize;

    g_cResMgr.GetDataHdlr("AoAObjects.odb");
    if (!m_pcteamHdlr)
        m_pcteamHdlr = new CTeamHdlr;
    if (!m_pParams)
        m_pParams = new CParams;
    m_pParams->Init("params.aoa");
    m_pParams->GetValue("WarningDistToDock", &m_fNearRange);
    m_pParams->GetValue("MINDISTFORBOUNTYCOUNTENABLED", &m_fSelfNearRange);
    m_pParams->GetValue("RATINGCONSTANT_1", &fRating1);
    m_pParams->GetValue("RATINGCONSTANT_2", &fRating2);
    m_pParams->GetValue("RATINGCONSTANT_3", &fRating3);
    m_pcDeathStats = new CScoreHdlr(fRating1, fRating2, fRating3);
    m_pParams->GetValue("BOUNTYACCUMPERSECOND", &m_fBountyPerSecond);
    m_pParams->GetValue("PREDICTORSITEDISTTOFIRINGAT", &m_fWarningSlope);
    m_pParams->GetValue("NUMBEROFTARGETINGWINDOWS", &fRating1);
    m_pParams->GetValue("EWBreakEvenDistance", &m_fEWBreakEvenDist);
    m_pParams->GetValue("EWEFFECTIVENESS", &m_fEWEffectiveness);
    m_pParams->GetValue("MISSILEPREDICTFACTOR", &m_fMissilePredict);
    m_pParams->GetValue("ECMACCELFACTOR", &m_fECMAccel);
    m_pParams->GetValue("ECMEFFECTIVENESS", &m_fECMEffectiveness);
    m_pParams->GetValue("MISSILESELFDESTRUCTLOCKFACTOR", &m_fMissileSelfDestruct);
    m_pParams->GetValue("ObjectAIECMBreakEvenDist", &m_fAIScanWeight);
    m_pParams->GetValue("ObjectAISpeedECMIncreases", &m_fAIFastSpeed);
    m_pParams->GetValue("ObjectAISpeedLockDEgredationFactor", &m_fAIFastFactor);
    m_pParams->GetValue("ScaleECMGuessWith", &m_fGuessRange);
    m_pParams->GetValue("AIBaseAccelFactor", &m_fAIBaseAccelFactor);
    m_fMinLaunchDist = 0.0f;
    m_pParams->GetValue("FlagGameRadius", &m_fStartRange);
    m_pParams->GetValue("FlagsCanCarryAtOnce", &m_iMaxFlags);
    m_pParams->GetValue("CarryFlagTimer", &m_lCarryFlagTime);
    m_pParams->GetValue("TargettingAIProcessCountPerFrame", &m_iTargetingAIs);
    m_pParams->GetValue("MaxPerTeam", &m_lMaxPerTeam);
    if (!m_pcArena)
        m_pcArena = new CAOATarget((BYTE)fRating1);
    if (!m_pcSettings)
        m_pcSettings = new CDataHandler("settings.aoa", 0);
    if (!m_pShips)
        m_pShips = new CTerrainObjectHandler;
    if (!m_pcHitLog)
        m_pcHitLog = new CPerceivedDamage;
    if (!m_pcHitTakenLog)
        m_pcHitTakenLog = new CPerceivedDamage;
    g_cLog.Printf("%s", m_pcSettings->m_acError);
    bool bBad = false;
    if (!m_pcSettings->IsValid())
    {
        g_cLog.Printf("::CAOAWorld settings file datafile not valid");
        bBad = true;
    }
    if (!m_pcSettings->GetEntrySize("aoa_settings", &uSize))
    {
        g_cLog.Printf("::CAOAWorld aoa_settings not in file");
        bBad = true;
    }
    if (uSize != sizeof(CPrefs))
    {
        g_cLog.Printf("::CAOAWorld bad size [%d] expecting [%d]", uSize, sizeof(CPrefs));
        bBad = true;
    }
    if (bBad)
    {
        g_cLog.Printf("::CAOAWorld Settings not valid, writing defaults");
        m_pcSettings->ReadIn("settings.aoa", 1);
        if (m_pPrefs)
        {
            delete m_pPrefs;
            m_pPrefs = NULL;
        }
        m_pPrefs = new CPrefs;
        memset(m_pPrefs, 0, sizeof(CPrefs));
        m_pPrefs->m_ucUnk140 = 10;
        m_pPrefs->m_fUnk144 = 1.0f;
        m_pPrefs->m_ucUnk148 = 5;
        m_pPrefs->m_usUnk14a = 50000;
        m_pPrefs->m_dwUnk14c = 10000;
        m_pPrefs->m_bUnk150 = false;
        m_pPrefs->m_usUnk152 = 5033;
        m_pPrefs->m_usPort = 5033;
        m_pPrefs->m_cServerAddr.S_un.S_addr = 0x423963d8;    // 216.99.57.66
        m_pPrefs->m_bUnk15c = true;
        m_pPrefs->m_bUnk15f = true;
        m_pPrefs->m_bSaveLogin = true;
        m_pPrefs->m_dwUnk164 = 0;
        sprintf(m_pPrefs->m_acMode, "1024x768x16");
        m_pPrefs->m_bUnk15e = true;
        m_pPrefs->m_bUnk160 = false;
        memset(m_pPrefs->m_asOptions, 0, sizeof(m_pPrefs->m_asOptions));
        m_pPrefs->m_asOptions[0].m_bOn = true;
        m_pPrefs->m_asOptions[1].m_bOn = true;
        m_pPrefs->m_asOptions[8].m_bOn = true;
        m_pPrefs->m_asOptions[9].m_bOn = true;
        SPrefOption* psOption = &m_pPrefs->m_asOptions[10];
        psOption->m_bOn = true;
        // The original writes past the end of the options here, into m_acMode.
        m_pPrefs->m_asOptions[19].m_bOn = false;
        m_pPrefs->m_asOptions[20].m_bOn = false;
        ResetHud();
        m_pcSettings->WriteRecord("aoa_settings", m_pPrefs, 1, sizeof(CPrefs), 1, 0);
    }
    else
        m_pPrefs = (CPrefs*)m_pcSettings->GetEntry("aoa_settings", NULL);
    if (!m_pcTracker)
        m_pcTracker = new CCollisions;
    if (!m_acSelf[0].m_pNet)
        m_acSelf[0].m_pNet = new CGameNet;
    if (!m_pcIgnoreList)
    {
        m_pcIgnoreList = new CIgnore;
        m_pcIgnoreList->ReadInIgnoreList("ignore.txt");
    }
    if (!m_pIdList)
        m_pIdList = new CAOAZoneHandler;
    m_psFlight = 0;
    if (!m_pcAllies)
    {
        m_pcAllies = new CAIScriptHdlr;
        m_pcAllies->m_pcGame = this;
    }
    if (!m_pcSpawnHdlr)
        m_pcSpawnHdlr = new CSpawnObjectHdlr;
    m_ucSelfSerial = 0;
    if (!m_pcGameRules)
        m_pcGameRules = new CGameRuleHdlr;
    if (!m_pcMissions)
    {
        m_pcMissions = new CScenarioHdlr;
        m_pcMissions->Init("scenarios.aoa", 0);
    }
    if (g_pcComm)
        g_pcComm->AddChatListener(this);
    m_cArenaList.Empty();
    m_cFoundArenas.Empty();
    m_cTerrain.Set("arena1a");
    m_cBackground.Set("spacebkgd3");
    m_bAllArenas = false;
    m_dwUnkddd78 = 0;
}

// Deletes what a member points to.
template <class T> inline void DeletePtr(T*& rpc)
{
    if (rpc)
    {
        delete rpc;
        rpc = NULL;
    }
}

inline void CAOAWorld::FreeNames()
{
    if (m_ppcNames)
    {
        int i = 0;
        while (*(BYTE*)m_ppcNames[i] != 0xff)
        {
            delete m_ppcNames[i];
            m_ppcNames[i] = NULL;
            i++;
        }
        delete m_ppcNames[i];
        m_ppcNames[i] = NULL;
        delete m_ppcNames;
        m_ppcNames = NULL;
    }
}

// FUNCTION: AOA_2_8_0 0x4a5450
// ??1CAOAWorld@@UAE@XZ
CAOAWorld::~CAOAWorld()
{
    NotifyViews(GAMEVIEW_WORLD_GONE, 0);
    if (g_pcComm)
        g_pcComm->RemoveChatListener(this);
    FreeNames();
    for (unsigned int i = 0; i < m_cTableShips.m_uCount; i++)
    {
        RemoveObject(m_cTableShips[i]);
        delete m_cTableShips[i];
    }
    m_cTableShips.RemoveAll();
    for (i = 0; i < m_cMissions.m_uCount; i++)
        delete[] m_cMissions.m_pList[i];
    m_cMissions.RemoveAll();
    DeletePtr(m_pcSquadMgr);
    DeletePtr(m_pIdList);
    DeletePtr(m_pcIgnoreList);
    if (m_pPrefs)
    {
        delete m_pPrefs;
        m_pPrefs = NULL;
    }
    if (m_pcSettings)
    {
        delete m_pcSettings;
        m_pcSettings = NULL;
    }
    if (m_pcTracker)
    {
        delete m_pcTracker;
        m_pcTracker = NULL;
    }
    if (m_pcHitLog)
    {
        delete m_pcHitLog;
        m_pcHitLog = NULL;
    }
    if (m_pcHitTakenLog)
    {
        delete m_pcHitTakenLog;
        m_pcHitTakenLog = NULL;
    }
    if (m_pShips)
    {
        delete m_pShips;
        m_pShips = NULL;
    }
    if (m_pcAllies)
    {
        delete m_pcAllies;
        m_pcAllies = NULL;
    }
    if (m_pcArena)
    {
        delete m_pcArena;
        m_pcArena = NULL;
    }
    if (m_pcSpawnHdlr)
    {
        delete m_pcSpawnHdlr;
        m_pcSpawnHdlr = NULL;
    }
    if (m_pcDeathStats)
    {
        delete m_pcDeathStats;
        m_pcDeathStats = NULL;
    }
    if (m_pParams)
    {
        delete m_pParams;
        m_pParams = NULL;
    }
    if (m_pcteamHdlr)
    {
        delete m_pcteamHdlr;
        m_pcteamHdlr = NULL;
    }
    if (m_pcGameRules)
    {
        delete m_pcGameRules;
        m_pcGameRules = NULL;
    }
    if (m_pcMissions)
    {
        delete m_pcMissions;
        m_pcMissions = NULL;
    }
}

// FUNCTION: AOA_2_8_0 0x4a59c0
// ?UpdateView@CAOAWorld@@UAEXPAV?$CLinkedView@VCAOAWorld@@@@HH@Z
void CAOAWorld::UpdateView(CLinkedView<CAOAWorld>* pcGenView, int iWhat, int iArg)
{
#line 661
    AOA_ASSERT(pcGenView);
    CGameView* pcView = (CGameView*)pcGenView;
    CGameShip* pShip = (CGameShip*)iArg;
    switch (iWhat)
    {
    case GAMEVIEW_OBJECT_ALLOCATED:
        pcView->OnObjectAllocated(pShip);
        break;
    case GAMEVIEW_SELF_ADDED:
        pcView->OnSelfAdded(pShip, pShip->m_dwNetId == GetSelf()->m_dwNetId);
        break;
    case GAMEVIEW_OBJECT_CREATED:
        pcView->OnObjectCreated(pShip);
        break;
    case GAMEVIEW_OBJECT_NAME:
        pcView->OnObjectNameChanged(pShip, pShip->m_dwNetId == GetSelf()->m_dwNetId);
        break;
    case GAMEVIEW_PLAYER_LOADED:
        pcView->OnPlayerLoaded(pShip, pShip->m_dwNetId == GetSelf()->m_dwNetId);
        break;
    case GAMEVIEW_OBJECT_LOADED:
        pcView->OnObjectLoaded(pShip);
        break;
    case GAMEVIEW_OBJECT_REMOVED:
        pcView->OnObjectRemoved(pShip);
        break;
    case GAMEVIEW_SELF_REMOVED:
        pcView->OnSelfRemoved(pShip, pShip->m_dwNetId == GetSelf()->m_dwNetId);
        break;
    case GAMEVIEW_OBJECT_VESSEL:
        pcView->OnObjectVesselChanged(pShip, pShip->m_dwNetId == GetSelf()->m_dwNetId);
        break;
    case GAMEVIEW_OBJECT_GFX:
        pcView->OnObjectGfxChanged(pShip, pShip->m_dwNetId == GetSelf()->m_dwNetId);
        break;
    case GAMEVIEW_OBJECT_DIED:
        pcView->OnObjectDied(pShip, pShip->m_dwNetId == GetSelf()->m_dwNetId);
        break;
    case GAMEVIEW_KTX_PARAM:
        pcView->OnKtxParamChange(pShip, pShip->m_dwNetId == GetSelf()->m_dwNetId);
        break;
    case GAMEVIEW_SELF_SPECTATES:
        pcView->OnSelfSpectates(pShip, pShip->m_dwNetId == GetSelf()->m_dwNetId);
        break;
    case GAMEVIEW_WORLD_GONE:
        pcView->OnWorldGone();
        break;
    }
}

// FUNCTION: AOA_2_8_0 0x4a5bc0
// ?ProcessZones@CAOAWorld@@QAEXPAVCPlayer@@@Z
void CAOAWorld::ProcessZones(CPlayer* pcSelf)
{
    m_pIdList->ProcessZones(pcSelf);
}

// FUNCTION: AOA_2_8_0 0x4a5be0
// ?ApplyDamageToSystem@CAOAWorld@@QAEXPAUSSystemDamage@@H@Z
void CAOAWorld::ApplyDamageToSystem(SSystemDamage* psDamage, int iCount)
{
    for (int i = 0; i < iCount; i++, psDamage++)
    {
        CGameShip* pcObject = psDamage->m_pcObj;
        if (pcObject == NULL)
        {
            g_cLog.Printf("WARNING (ApplyDamageToSystem) receiving damage info for NULL object.");
            continue;
        }
        CSceneObj* pcSystems = pcObject->m_pcSceneObj;
        if (pcSystems == NULL)
        {
            g_cLog.Printf("WARNING (ApplyDamageToSystem) NULL SceneObj associated with target object(%d).",
                          pcObject->m_szName);
            continue;
        }
        CShipSystem* pcSystem = pcSystems->FindById(psDamage->m_usSystemId);
        if (pcSystem == NULL)
        {
            g_cLog.Printf("WARNING (ApplyDamageToSystem) unable to associate system (%d) on SceneObj.",
                          psDamage->m_usSystemId, pcSystems->m_cTypeName.m_pcStr ? pcSystems->m_cTypeName.m_pcStr : "");
            continue;
        }
        if (pcSystem->m_fLevel > 0.0f)
        {
            float fCracking = psDamage->m_fCracking;
            float fDeharm = psDamage->m_fDeharm;
            float fPercent;
            if (pcSystem->TakeDamage(&fPercent, &fCracking, &fDeharm) && pcSystem->m_fLevel <= 0.0f)
                g_cBeams.OnSystemDestroyed(pcSystem, (CGfxItemBase*)pcSystem->FindLink(0x51870005));
        }
    }
}

// FUNCTION: AOA_2_8_0 0x4a5d10
// ?AddSystemDamage@CAOAWorld@@QAEXABUSSystemDamage@@@Z
void CAOAWorld::AddSystemDamage(const SSystemDamage& rsEntry)
{
    GetSelf()->m_cSystemHits.Add(rsEntry);
}

// FUNCTION: AOA_2_8_0 0x4a5e20
// ?AddInvite@CAOAWorld@@QAEXPAUSSquadInvite@@@Z
void CAOAWorld::AddInvite(SSquadInvite* psInvite)
{
    if (psInvite == NULL)
    {
        g_cLog.Printf("WARNING CAOAWorld::AddInvite null psInvite");
        return;
    }
    psInvite->m_bSeen = false;
    DWORD dwOld = GetSquadMgr()->m_cInvites.GetCount();
    SInviteEntry sEntry;
    sEntry.m_cName.Format("%s", psInvite->m_szName);
    sEntry.m_dwId = psInvite->m_dwId;
    GetSquadMgr()->m_cInvites.Add(sEntry);
    g_cLog.Printf("CAOAWorld::AddInvite %ld of %ld adding %s %ld oldcount[%ld] new[%ld]",
                  psInvite->m_dwIndex, psInvite->m_dwTotal, psInvite->m_szName,
                  psInvite->m_dwId, dwOld, GetSquadMgr()->m_cInvites.GetCount());
}

// FUNCTION: AOA_2_8_0 0x4a6070
// ?AddSolicitation@CAOAWorld@@QAEXPAUSSquadInvite@@@Z
void CAOAWorld::AddSolicitation(SSquadInvite* psInvite)
{
    if (psInvite == NULL)
    {
        g_cLog.Printf("WARNING CAOAWorld::AddSolicitation null psInvite");
        return;
    }
    psInvite->m_bSeen = false;
    DWORD dwOld = GetSquadMgr()->m_cSolicits.GetCount();
    SSolicitEntry sEntry;
    sEntry.m_cName.Format("%s", psInvite->m_szName);
    sEntry.m_dwId = psInvite->m_dwId;
    GetSquadMgr()->m_cSolicits.Add(sEntry);
    g_cLog.Printf("CAOAWorld::AddSolicitation %ld of %ld adding %s %ld oldcount[%ld] new[%ld]",
                  psInvite->m_dwIndex, psInvite->m_dwTotal, psInvite->m_szName,
                  psInvite->m_dwId, dwOld, GetSquadMgr()->m_cSolicits.GetCount());
}

// FUNCTION: AOA_2_8_0 0x4a62c0
// ?SetOffline@CAOAWorld@@QAEX_N@Z
void CAOAWorld::SetOffline(bool bOffline)
{
    m_bOffline = bOffline;
    m_pShips->m_bOffline = bOffline;
    m_bUnkddd90 = !bOffline;
}

// FUNCTION: AOA_2_8_0 0x4a62f0
// ?ResetHud@CAOAWorld@@QAEXXZ
void CAOAWorld::ResetHud()
{
    if (!m_pPrefs)
        return;
    memset(m_pPrefs->m_asOptions, 0, sizeof(m_pPrefs->m_asOptions));
    m_pPrefs->m_asOptions[0].m_bOn = true;
    m_pPrefs->m_asOptions[2].m_bOn = true;
    m_pPrefs->m_asOptions[1].m_bOn = true;
    m_pPrefs->m_asOptions[8].m_bOn = true;
    m_pPrefs->m_asOptions[9].m_bOn = true;
    m_pPrefs->m_asOptions[10].m_bOn = true;
    m_pPrefs->m_asOptions[5].m_bOn = true;
    m_pPrefs->m_asOptions[6].m_bOn = true;
    m_pPrefs->m_asOptions[11].m_bOn = true;
    m_pPrefs->m_asOptions[12].m_bOn = true;
    m_pPrefs->m_asOptions[14].m_bOn = true;
}

// FUNCTION: AOA_2_8_0 0x4a6380
// ?SetSelfThrottle@CAOAWorld@@QAEXGF@Z
void CAOAWorld::SetSelfThrottle(WORD wAccel, short sThrottle)
{
    GetSelf()->m_sState.m_wAccel = wAccel;
    GetSelf()->m_sState.m_sThrottle = sThrottle;
    NotifyViews(GAMEVIEW_KTX_PARAM, (int)GetSelf());
}

// FUNCTION: AOA_2_8_0 0x4a6510
// ?SetSelfTurnRates@CAOAWorld@@QAEXPBUSTurnRates@@@Z
void CAOAWorld::SetSelfTurnRates(const STurnRates* psRates)
{
    if (psRates->m_usAccelX)
    {
        m_acSelf[0].m_sState.m_usTurnAccelX = psRates->m_usAccelX;
        m_acSelf[0].m_sState.m_usTurnRateX = psRates->m_usRateX;
    }
    if (psRates->m_usAccelZ)
    {
        m_acSelf[0].m_sState.m_usTurnAccelZ = psRates->m_usAccelZ;
        m_acSelf[0].m_sState.m_usTurnRateZ = psRates->m_usRateZ;
    }
    if (psRates->m_usAccelY)
    {
        m_acSelf[0].m_sState.m_usTurnAccelY = psRates->m_usAccelY;
        m_acSelf[0].m_sState.m_usTurnRateY = psRates->m_usRateY;
    }
    NotifyViews(GAMEVIEW_KTX_PARAM, (int)&m_acSelf[0]);
}

// FUNCTION: AOA_2_8_0 0x4a66e0
// ?RefillSelf@CAOAWorld@@QAEXH@Z
void CAOAWorld::RefillSelf(int iSelf)
{
    m_acSelf[iSelf].Refill();
}

// TEMPLATE: AOA_2_8_0 0x4b5660
// ?Remove@?$CVarArray@USArenaListEntry@@@@QAEXJJ@Z

// FUNCTION: AOA_2_8_0 0x4a6700
// ?SwapVessel@CAOAWorld@@QAEXPBD@Z
void CAOAWorld::SwapVessel(const char* pcVessel)
{
    if (!pcVessel)
        return;
    CPlayer* pcSelf = GetSelf();
    m_fShieldShare = 0.0f;
    if (pcSelf->m_pcSceneObj)
    {
        CShipSystem* pcShield = pcSelf->m_pcSceneObj->FindByName("Shield");
        if (pcShield)
            m_fShieldShare = pcShield->m_fLevel / pcShield->m_fMax;
    }
    pcSelf->m_fBounty = 0.0f;
    if (pcSelf->m_bInSafeZone)
        g_cLog.Printf("In safezone. changing vessel [%s]", pcVessel);
    else
    {
        g_cLog.Printf("NOT in safezone. changing vessel [%s]", pcVessel);
        pcSelf->m_sState.SetPos((float)g_pcRandom->RandRange(-500, 500), (float)g_pcRandom->RandRange(-500, 500),
                                (float)g_pcRandom->RandRange(-500, 500));
        pcSelf->m_sState.SetVelocity(0.0f, 0.0f, 0.0f);
        if (pcSelf->m_dwKillerTime + 15000 < g_pcTime->m_dwNow)
            pcSelf->GetPlayer()->m_iDeaths++;
        else
            DoHaveDiedTrivia(pcSelf, FindSelfByNetId(pcSelf->m_dwKiller));
    }
    GetAllies()->RemoveObject(pcSelf);
    ChangeObjectVessel(pcSelf, pcVessel, "AoAObjects.odb");
    if (m_fShieldShare != 0.0f && pcSelf->m_pcSceneObj)
    {
        CShipSystem* pcShield = pcSelf->m_pcSceneObj->FindByName("Shield");
        if (pcShield)
            pcShield->SetLevel(pcShield->m_fMax * m_fShieldShare);
    }
}

// FUNCTION: AOA_2_8_0 0x4a6930
// ?SetSelfShip@CAOAWorld@@QAEXPAUSSelfShipData@@@Z
void CAOAWorld::SetSelfShip(SSelfShipData* psData)
{
    CPlayer* pcSelf;
    if (psData->m_bySelf == 0)
    {
        pcSelf = GetSelf();
        m_fShieldShare = 0.0f;
        if (pcSelf->m_pcSceneObj)
        {
            CShipSystem* pcShield = pcSelf->m_pcSceneObj->FindByName("Shield");
            if (pcShield)
                m_fShieldShare = pcShield->m_fLevel / pcShield->m_fMax;
        }
    }
    else
    {
        pcSelf = &m_acSelf[psData->m_bySelf];
        m_fShieldShare = 0.0f;
    }
    m_pcAllies->RemoveObject(pcSelf);
    ChangeObjectVesselCustom(pcSelf, psData);
    if (m_fShieldShare != 0.0f && GetSelf()->m_pcSceneObj)
    {
        CShipSystem* pcShield = GetSelf()->m_pcSceneObj->FindByName("Shield");
        if (pcShield)
            pcShield->m_fLevel = pcShield->m_fMax * m_fShieldShare;
    }
}

// FUNCTION: AOA_2_8_0 0x4a6a00
// ?DoesObjectHaveTurrets@CAOAWorld@@QAE_NPAVCGameShip@@@Z
// True when one of pcObject's gun systems is a turret.
bool CAOAWorld::DoesObjectHaveTurrets(CGameShip* pcObject)
{
    if (!pcObject)
        return false;
    CSceneObj* pcSceneObj = pcObject->m_pcSceneObj;
    if (!pcSceneObj)
    {
        g_cLog.Printf("WARNING ::DoesObjectHaveTurrets pcSceneObj NULL");
        return false;
    }
    for (CShipSystem* pcSys = pcSceneObj->Get(ceSystemGun); pcSys; pcSys = pcSceneObj->GetNext())
    {
        if (((CGunSystemData*)pcSys)->m_dwGunType == ceSystemTurret)
            return true;
    }
    return false;
}

// Makes sure that pcObject has an AI, and each of its turrets too.
// FUNCTION: AOA_2_8_0 0x4a6a60
// ?EnumerateTurrets@CAOAWorld@@QAEXPAVCGameShip@@@Z
void CAOAWorld::EnumerateTurrets(CGameShip* pcObject)
{
    CSceneObj* pcSceneObj = pcObject->m_pcSceneObj;
    if (!pcSceneObj)
    {
        g_cLog.Printf("WARNING ::EnumerateTurrets pcSceneObj NULL");
        return;
    }
    int iClass = pcSceneObj->m_iObjClass;
    if (iClass == OBJCLASS_UNK5002)
    {
        CObjectAI* pcAI = new CObjectAI;
        if (!m_pcAllies->ObjectToAI(pcObject, NULL, pcAI, "gen_idle.scr", "scripts.aoa"))
        {
            g_cLog.Printf("WARNING: EnumerateTurrets(%s) unable to attach main AI", pcObject->m_szName);
            delete pcAI;
            return;
        }
        pcAI->Start();
        if (pcAI->m_pcTargeting)
            pcAI->m_pcTargeting->SetRange(25000);
    }
    for (CShipSystem* pcSystem = pcSceneObj->Get(ceSystemGun); pcSystem; pcSystem = pcSceneObj->GetNext())
    {
        if (((CGunSystemData*)pcSystem)->m_dwGunType == ceSystemTurret)
        {
            CTurretAI* pcAI = new CTurretAI;
            if (!m_pcAllies->ObjectToAI(pcObject, pcSystem, pcAI, "gen_turret.scr", "scripts.aoa"))
                delete pcAI;
        }
    }
}


static inline void SetSimpleDamage(CGameShip* pcShip, bool bSet)
{
    pcShip->m_bSimpleDamage = bSet;
}

// The graphics object that shows a system.
static inline CGfxObj* GetSystemGfx(CShipSystem* pcSystem)
{
    return (CGfxObj*)pcSystem->LookUpLink(0x51870005);
}

// Probably a member of the vector class.
static inline void ScaleVector(CVector& rvVec, float fScale)
{
    rvVec.x *= fScale;
    rvVec.y *= fScale;
    rvVec.z *= fScale;
}

static inline void PlaceState(SShipState* psState, const D3DVECTOR* pvPos)
{
    psState->SetPos(pvPos->x, pvPos->y, pvPos->z);
}

static inline void PlaceLabel(CGfxObj* pcLabel, const D3DVECTOR* pvPos)
{
    pcLabel->SetPos(pvPos->x, pvPos->y, pvPos->z);
}

static inline void SetMaxShield(CGameShip* pcShip, float fMax)
{
    pcShip->m_fMaxShield = fMax;
}

static inline void SetMaxAccuracy(CObjectAI* pcAI, float f)
{
    pcAI->m_fMaxAccuracy = f;
}

static inline void DimLabel(CGfxObj* pcLabel)
{
    pcLabel->SetMargin(45.0f - pcLabel->GetRadius());
}

static inline CGfxKtx* GetModel(CGfxObj* pcLabel)
{
    return &pcLabel->m_cNode;
}

static inline void SubtractPing(SShipState* psState, DWORD dwPing)
{
    psState->m_dwTime -= dwPing / 2;
}

// The length as this function works it out: x first, rounded to float.
struct CLaunchVector : public CVector
{
    void MakeUnit()
    {
        float fLen = (float)sqrt((float)(x * x) + y * y + z * z);
        x /= fLen;
        y /= fLen;
        z /= fLen;
    }
};

#line 2187
// FUNCTION: AOA_2_8_0 0x4a6be0
// ?ObjectToMissile@CAOAWorld@@QAEXPAVCGameShip@@PAUSObjectMissile@@@Z
void CAOAWorld::ObjectToMissile(CGameShip* pcObj, SObjectMissile* psMissile)
{
    if (!pcObj)
    {
        g_cLog.Printf("WARNING ::ObjectToMissile null pcObj");
        return;
    }
    CGameShip* pcObjFiredFrom = FindObject(psMissile->m_dwOwner);
    CGameShip* pcObjFiredAt = FindObject(psMissile->m_dwTarget);
    if (!pcObjFiredFrom)
    {
        g_cLog.Printf("WARNING ::ObjectToMissile null pcObjFiredFrom");
        return;
    }
    if (!pcObjFiredAt)
    {
        g_cLog.Printf("WARNING ::ObjectToMissile null pcObjFiredAt");
        return;
    }
    pcObj->m_pcTargetShip = (CPlayer*)pcObjFiredAt;
    pcObj->m_pcOwner = (CPlayer*)pcObjFiredFrom;
    pcObj->m_bUnk2d4 = false;
    pcObj->m_bReportKill = true;
    pcObj->m_bKeepInSafeZone = true;
    const char* pcType = psMissile->m_szVesselName;
    if (!g_cResMgr.FindObjType(pcType))
    {
        g_cLog.Printf("WARNING: CAOAWorld::ObjectToMissile Invalid missile(%s) type", pcType);
        return;
    }
    ChangeObjectVessel(pcObj, pcType, "AoAObjects.odb");
    CSceneObj* pcSceneObj = pcObj->m_pcSceneObj;
#line 1237
    AOA_ASSERT(pcSceneObj);
    CMissileSystemData* pcMissile = (CMissileSystemData*)pcSceneObj->Get(ceSystemMissile);
    if (!pcMissile)
    {
        g_cLog.Printf("WARNING: Missile system not found for (%s)", pcType);
        return;
    }
    if (pcObj->m_pLabel)
        DimLabel(pcObj->m_pLabel);
    pcObj->m_bMissile = true;
    pcObj->SetLifeTime(pcMissile->GetDC());
    CStr cName;
    cName.Format("M%04d (%s)", (WORD)pcObj->m_dwNetId, pcObjFiredAt->m_szName);
    SetObjectName(pcObj, cName);
    if (pcObjFiredAt == &m_acSelf[0])
        pcObj->SetWindowMode(4);
    else
        pcObj->SetWindowMode(pcObjFiredFrom->GetWindowMode());
    pcObj->m_bFollowsTeam = false;
    pcObj->m_iBlipType = 6;
    SShipState* psState = &pcObj->m_sState;
    pcObj->m_fECCM = pcMissile->m_fF4;
    pcObj->m_bHasECCM = true;
    *psState = pcObjFiredFrom->m_sState;
    memcpy(&pcObj->m_sState.m_sThrottle, &pcSceneObj->m_sLimits.m_usMaxSpeed, 20);
    psState->m_vTurnNow.x = 0;
    psState->m_vTurnNow.y = 0;
    psState->m_vTurnNow.z = 0;
    psState->m_fTurnX = psState->m_fTurnY = psState->m_fTurnZ = 0;
    psState->m_bUnk0fc = false;
    psState->m_bUnk0fd = false;
    psState->m_fEnginePower = 1.0f;
    if (m_bServer)
    {
        psState->m_dwTime = g_pcTime->GetNow();
        if (pcObjFiredFrom->IsPlayer())
            SubtractPing(psState, pcObjFiredFrom->m_dwPing);
    }
    else
        psState->m_dwTime = pcObjFiredFrom->m_sState.m_dwTime;
    CShipSystem* pcMount = pcObjFiredFrom->GetSceneObj()->FindByName(psMissile->m_szSystemName);
    CGfxObj* pcGfx;
    CGfxObj* pcLabel;
    if (pcMount && (pcGfx = GetSystemGfx(pcMount)) != NULL)
    {
        D3DVECTOR* pvPos = pcGfx->GetWorldPos();
        psState->SetPos(pvPos->x, pvPos->y, pvPos->z);
        pcLabel = pcObj->m_pLabel;
        if (pcLabel)
            PlaceLabel(pcLabel, pvPos);
    }
    else
    {
        PlaceState(psState, &pcObjFiredFrom->m_sState.m_vPos);
        pcLabel = pcObj->m_pLabel;
        if (pcLabel)
            PlaceLabel(pcLabel, &psState->m_vPos);
    }
    CDx7Api::SView* pView = g_pcScene->GetViewTarget();
    if (pView && pcLabel && !m_bServer)
    {
        CGfxKtx* pcModel = GetModel(m_acSelf[0].m_pLabel);
        pcLabel->UpdateView(pcModel, pView, false);
    }
    pcObj->SetShieldPercent(1.0f);
    SetMaxShield(pcObj, 1.0f);
    SetSimpleDamage(pcObj, true);
    psState->m_vAccel.x = psState->m_vAccel.y = psState->m_vAccel.z = 0;
    psState->m_vUnk048.x = psState->m_vUnk048.y = psState->m_vUnk048.z = 0;
    if (pcMissile->m_iKind == 4)
    {
        CVector vDir(psState->m_vDir.x, psState->m_vDir.y, psState->m_vDir.z);
        vDir.Normalize();
        ScaleVector(vDir, 100.0f);
        psState->SetVelocity(vDir.x + psState->m_vVelocity.x, vDir.y + psState->m_vVelocity.y, vDir.z + psState->m_vVelocity.z);
        psState->m_wAccel = 0;
        psState->m_dwControls = 0;
        pcObj->Update2(g_pcTime->GetNow());
        CTorpedoAI* pcAI = new CTorpedoAI;
        if (!GetAllies()->ObjectToAI(pcObj, NULL, pcAI, "gen_missile.scr", "scripts.aoa"))
        {
            g_cLog.Printf("PANIC ::ObjectToMissile Ai script handler returned NULL");
            delete pcAI;
            return;
        }
        pcAI->SetTarget(pcObjFiredAt);
        SetMaxAccuracy(pcAI, psMissile->m_fLock / 100.0f);
        pcAI->Launch(pcObj, pcObjFiredAt);
    }
    else
    {
        CVector vDir(pcObj->m_sState.m_vDir.x, pcObj->m_sState.m_vDir.y, pcObj->m_sState.m_vDir.z);
        vDir.Normalize();
        ScaleVector(vDir, (float)pcObj->GetSceneObj()->m_sLimits.m_usAccel);
        psState->m_dwControls = 0x2001;
        psState->m_vAccel.x = vDir.x;
        psState->m_vAccel.y = vDir.y;
        psState->m_vAccel.z = vDir.z;
        vDir.Set(psState->m_vDir.x, psState->m_vDir.y, psState->m_vDir.z);
        ((CLaunchVector&)vDir).MakeUnit();
        ScaleVector(vDir, 500.0f);
        psState->SetVelocity(vDir.x + psState->m_vVelocity.x, vDir.y + psState->m_vVelocity.y, vDir.z + psState->m_vVelocity.z);
        pcObj->Update2(g_pcTime->GetNow());
        CMissileAI* pcMissileAI = new CMissileAI;
        CObjectAI* pcAI = GetAllies()->ObjectToAI(pcObj, NULL, pcMissileAI, "gen_missile.scr", "scripts.aoa");
        if (!pcAI)
        {
            g_cLog.Printf("PANIC ::ObjectToMissile Ai script handler returned NULL");
            delete pcMissileAI;
            return;
        }
        pcAI->SetTarget(pcObjFiredAt);
        pcMissileAI->Launch(psMissile->m_wSystemId);
        SetMaxAccuracy(pcAI, psMissile->m_fLock / 100.0f);
        if (GetWarningNotify() && pcObjFiredAt == &m_acSelf[0])
            GetWarningNotify()->OnMissile(pcObj, g_pcTime->GetNow());
    }
}

// FUNCTION: AOA_2_8_0 0x4a75a0
// ?DoHaveDiedTrivia@CAOAWorld@@QAEXKK@Z
void CAOAWorld::DoHaveDiedTrivia(DWORD dwKilled, DWORD dwKiller)
{
    CGameShip* pcKilled = FindShipByNetId(dwKilled);
    CGameShip* pcKiller = FindShipByNetId(dwKiller);
    if (pcKilled)
    {
        g_cLog.Printf("::DoHaveDiedTrivia valid killed");
        DoHaveDiedTrivia(pcKilled, pcKiller);
    }
    else
        g_cLog.Printf("::DoHaveDiedTrivia invalid killed");
}

// FUNCTION: AOA_2_8_0 0x4a7820
// ?DoHaveDiedTrivia@CAOAWorld@@QAEXPAVCGameShip@@0@Z
void CAOAWorld::DoHaveDiedTrivia(CGameShip* pcKilled, CGameShip* pcKiller)
{
    if (!pcKilled)
        return;
    pcKilled->Refill();
    pcKilled->m_fBounty = 0.0f;
    NotifyViews(GAMEVIEW_OBJECT_DIED, (int)pcKilled);
    if (pcKilled == GetSelf())
    {
        if (pcKiller)
            g_pcComm->SendIHaveDied(pcKiller->m_dwNetId);
        else
            g_pcComm->SendIHaveDied(0);
        m_pcDeathStats->ProcessDeathStats(GetSelf(), GetSelf()->GetPlayer());
        g_cLog.Printf("::DoHaveDiedTrivia before Update View");
        if (FindSelfByNetId(GetSelf()->m_dwKiller))
        {
            char szText[200];
            sprintf(szText, "you have been killed by %s", FindSelfByNetId(GetSelf()->m_dwKiller)->m_szName);
            ShowSceneMessage(szText);
        }
        else
            ShowSceneMessage("you have been killed");
    }
    else
    {
        float fDist = GetSelf()->m_sState.DistanceTo(pcKilled->GetState());
        if (fDist < 5000.0f)
        {
            if (g_pcSound->IsAudible(0x2c, GetSelf()->GetState(), pcKilled->GetState()))
                g_pcSound->Play(0x2c, 0, 1);
            if (fDist < 3000.0f)
                g_pcFlightEngine->Start(&GetSelf()->m_sState.m_sShake, (1.0f - fDist * 0.0002f) * 0.15f, 0.9f, 0.3f);
        }
    }
    if (pcKilled->m_iDormant != -1)
    {
        g_cLog.Printf("TRACE: DoHaveDied (%s) (Dormant)", pcKilled->m_szName);
        if (pcKilled->GetLabel())
            pcKilled->GetLabel()->SetEnabled(false);
        CAOATarget* pcArena = m_pcArena;
        for (BYTE i = 0; i < pcArena->GetEntryCount(); i++)
        {
            if (pcArena->GetEntry(i) == pcKilled)
                pcArena->ResetEntry(true, pcKilled->m_iWindowMode, i);
        }
    }
    else if (pcKilled == GetSelf() || pcKilled->IsPlayer())
    {
        pcKilled->m_sState.SetPos(0.0f, 0.0f, 0.0f);
        pcKilled->m_sState.SetVelocity(0, 0, 0);
    }
}

// FUNCTION: AOA_2_8_0 0x4a7b40
// ?UpdateWarnings@CAOAWorld@@QAEXH@Z
void CAOAWorld::UpdateWarnings(int iArg)
{
    if (m_pcWarningIndicatorNotify == NULL)
        return;
    DWORD i;
    for (i = 0; i < m_ucMaxPlayers; i++)
    {
        CGfxObj* pcLabel = m_acSelf[i].m_pLabel;
        m_acSelf[i].m_bInWarningRange = false;
        if (pcLabel && (DWORD)pcLabel->m_fDist < 20000 &&
            (m_acSelf[i].m_sState.m_dwControls & 0x40))
        {
            m_acSelf[i].m_bInWarningRange = IsInWarningRange(&m_acSelf[i].m_sState, &GetSelf()->m_sState);
            if (m_acSelf[i].m_bInWarningRange)
                m_pcWarningIndicatorNotify->OnShipInRange(&m_acSelf[i]);
        }
    }
    for (i = 0; i < m_usMaxObjects; i++)
    {
        CGfxObj* pcLabel = m_acShips[i].m_pLabel;
        m_acShips[i].m_bInWarningRange = false;
        if (pcLabel && (DWORD)pcLabel->m_fDist < 20000 &&
            (m_acShips[i].m_sState.m_dwControls & 0x40))
        {
            m_acShips[i].m_bInWarningRange = IsInWarningRange(&m_acShips[i].m_sState, &GetSelf()->m_sState);
            if (m_acShips[i].m_bInWarningRange)
                m_pcWarningIndicatorNotify->OnShipInRange(&m_acShips[i]);
        }
    }
}

// FUNCTION: AOA_2_8_0 0x4a7c60
// ?FreeResources@CAOAWorld@@QAEXXZ
void CAOAWorld::FreeResources()
{
    m_pcSettings->WriteRecord("aoa_settings", m_pPrefs, 1, 0x26c, 1, 0);
}

// FUNCTION: AOA_2_8_0 0x4a7c90
// ?GetObjectA@CAOAWorld@@QAEPAVCGameShip@@K_N@Z
CGameShip* CAOAWorld::GetObject(DWORD dwId, bool bOnline)
{
    CPlayer* pcSelf = AddSelf(0, dwId);
    pcSelf->m_bLostServer = bOnline;
    bool bOffline = !bOnline;
    m_bOffline = bOffline;
    m_pShips->m_bOffline = bOffline;
    m_bUnkddd90 = !bOffline;
    return pcSelf;
}

#line 3540
// Compiled from the headers (inlines, template members and deleting destructors).
// FUNCTION: AOA_2_8_0 0x4a7cd0
// ?AllocNewObject@CAOAWorld@@QAEPAVCGameShip@@HJK@Z
CGameShip* CAOAWorld::AllocNewObject(int iType, long lIndex, DWORD dwId)
{
    CGameShip* pcShip;
    if (iType == OBJECT_TARGET)
    {
        pcShip = new CGameShip;
        if (!pcShip)
        {
            g_cLog.Printf("PANIC CAOAWorld::AllocNewObject(target only) new returned NULL");
            return NULL;
        }
        m_cTableShips.Add(pcShip);
        pcShip->m_bLogHits = false;
    }
    else if (iType == OBJECT_TERRAIN)
    {
        pcShip = m_pShips->Add(NULL);
        if (!pcShip)
        {
            g_cLog.Printf("PANIC CAOAWorld::AllocNewObject(terrain) new returned NULL");
            return NULL;
        }
        return pcShip;
    }
    else
    {
        if (!dwId)
        {
            if (lIndex < 0)
                lIndex = FindFreeObject(lIndex);
        }
        else if (lIndex < 0)
            lIndex = (unsigned short)dwId;
        lIndex = (unsigned short)lIndex;
        if (lIndex >= MAX_OBJECTS)
            g_cLog.Printf("WARNING ::AllocNewObject Object %08X out of range", lIndex);
#line 1897
        AOA_ASSERT(lIndex < MAX_OBJECTS);
        pcShip = &m_acShips[lIndex];
        if (pcShip->m_bActive)
        {
            g_cLog.Printf("[WARNING: AllocNewObject] Object is already Active. current tag[%x], Index[%x]",
                          pcShip->GetNetId(), lIndex);
            RemoveObject(&m_acShips[(unsigned short)lIndex]);
        }
    }
    pcShip->Reset();
    m_ucSelfSerial++;
    DWORD dwNetId;
    switch (iType)
    {
    case OBJECT_SHIP:
    case OBJECT_POWERUP:
    case OBJECT_TERRAIN:
    case OBJECT_MISSILE:
        if (dwId)
            dwNetId = dwId;
        else
            dwNetId = ((m_ucSelfSerial | 0x4000) << 16) | lIndex;
        break;
    case OBJECT_TARGET:
        dwNetId = lIndex | (NETID_TABLE | 0x4000);
        break;
    default:
        g_cLog.Printf("PANIC CAOAWorld::AllocNewObject unrecognized [%d]", iType);
        dwNetId = 0;
        break;
    }
    pcShip->m_dwNetId = dwNetId;
    pcShip->Activate();
    CountObject(pcShip);
    switch (iType)
    {
    case OBJECT_TARGET:
        pcShip->SetTerrainType(13);
        pcShip->m_bSolid = false;
        pcShip->SetTerrain(true);
        break;
    case OBJECT_TERRAIN:
        pcShip->SetTerrain(true);
        break;
    case OBJECT_MISSILE:
        pcShip->m_bMissile = true;
        break;
    case OBJECT_POWERUP:
        pcShip->m_bPowerup = true;
        break;
    }
    if (m_pcTracker && iType != OBJECT_TARGET)
        m_pcTracker->OnObjectCreated(pcShip);
    NotifyViews(GAMEVIEW_OBJECT_ALLOCATED, (int)pcShip);
    return pcShip;
}

#line 1301
// FUNCTION: AOA_2_8_0 0x4a81a0
// ?AddSelf@CAOAWorld@@QAEPAVCPlayer@@JK@Z
CPlayer* CAOAWorld::AddSelf(long lIndex, DWORD dwId)
{
    if (!dwId)
    {
        if (lIndex < 0)
        {
            for (unsigned int i = 1; i < MAX_PLAYERS; i++)
            {
                if (!m_acSelf[i].m_bActive)
                {
                    lIndex = i;
                    break;
                }
            }
        }
    }
    else if (lIndex < 0)
        lIndex = (unsigned short)dwId;
    lIndex = (unsigned short)lIndex;
    m_ucSelfSerial++;
    DWORD dwNetId = dwId;
    if (!dwNetId)
        dwNetId = ((short)(m_ucSelfSerial | 0x8000) << 16) | lIndex;
    bool bNew = true;
    if ((unsigned short)lIndex == (unsigned short)m_acSelf[0].m_dwNetId)
    {
        lIndex = 0;
        bNew = false;
    }
    else
    {
#line 2016
        AOA_ASSERT(lIndex < MAX_PLAYERS);
    }
    CPlayer* pcSelf = &m_acSelf[lIndex];
    if (pcSelf->m_bActive && lIndex)
    {
        g_cLog.Printf("[WARNING: AllocNewPlayer]  Player is already Active. Current tag[%x], New tag[%x]", pcSelf->m_dwNetId, dwNetId);
        RemoveSelf((BYTE)lIndex);
    }
    if (bNew)
        pcSelf->Reset();
    pcSelf->m_dwNetId = dwNetId;
    pcSelf->Activate();
    if ((BYTE)pcSelf->m_dwNetId >= m_ucMaxPlayers)
        m_ucMaxPlayers = (BYTE)pcSelf->m_dwNetId + 1;
    if (m_pcTracker)
        m_pcTracker->OnObjectCreated(pcSelf);
    g_cLog.Printf("[AllocNewPlayer]: New Player (wanted 0x%08X) Tag[%d][0x%08X] [%s]", dwId, lIndex, pcSelf->m_dwNetId, pcSelf->m_szName);
    NotifyViews(GAMEVIEW_SELF_ADDED, (int)pcSelf);
    return pcSelf;
}

// FUNCTION: AOA_2_8_0 0x4a8490
// ?SetObjectName@CAOAWorld@@QAEXPAVCGameShip@@PBD@Z
void CAOAWorld::SetObjectName(CGameShip* pcShip, const char* pcName)
{
    if (pcShip && pcName)
    {
        pcShip->SetName(pcName, 0);
        NotifyViews(GAMEVIEW_OBJECT_NAME, (int)pcShip);
    }
}

// FUNCTION: AOA_2_8_0 0x4a8630
// ?SetObjectDormant@CAOAWorld@@QAEXPAVCGameShip@@H@Z
void CAOAWorld::SetObjectDormant(CGameShip* pcObj, int iState)
{
    if (!pcObj)
    {
        g_cLog.Printf("WARNING -- CAOAWorld::SetObjectDormant null pcObj");
        return;
    }
    pcObj->m_iDormant = iState;
    if (m_bServer)
    {
        for (int i = 1; i < m_ucMaxPlayers; i++)
        {
            if (m_acSelf[i].IsChatEnabled())
                g_pcComm->SendDisableObject(i, (unsigned short)pcObj->m_dwNetId, iState);
        }
    }
    else
        g_pcComm->SendShipKilled(0, pcObj);
}

// FUNCTION: AOA_2_8_0 0x4a86e0
// ?LoadPlayer@CAOAWorld@@QAEPAVCPlayer@@PAUSLoadPlayer@@@Z
CPlayer* CAOAWorld::LoadPlayer(SLoadPlayer* psPlayer)
{
    if (memcmp(&s_sLastLoadPlayer, psPlayer, sizeof(SLoadPlayer)) == 0)
    {
        g_cLog.Printf("WARNING: multiple load for player [%s].", psPlayer->m_cPlayer.m_szName);
        CPlayer* pcOld = FindSelfByNetId(psPlayer->m_dwNetId);
        if (pcOld && pcOld->m_bActive)
            return pcOld;
    }
    CPlayer* pcOld = FindSelfByNetId(psPlayer->m_dwNetId);
    if (pcOld && pcOld != GetSelf() && strcmp(psPlayer->m_cPlayer.m_szName, pcOld->m_szName) == 0)
    {
        g_cLog.Printf("WARNING<2>: multiple load for player [%s].", psPlayer->m_cPlayer.m_szName);
        return pcOld;
    }
    CPlayer* pcPlayer = AddSelf(psPlayer->m_dwNetId & 0xffff, psPlayer->m_dwNetId);
    m_pcAllies->RemoveObject(pcPlayer);
    if (psPlayer->m_bHasPlayer)
        pcPlayer->SetPlayerInfo(&psPlayer->m_cPlayer);
    pcPlayer->m_sState.SetPos(psPlayer->m_fX, psPlayer->m_fY, psPlayer->m_fZ);
    if (psPlayer->m_dwTeamTag)
        SetObjectTeam(pcPlayer, psPlayer->m_szTeam, psPlayer->m_dwTeamTag);
    pcPlayer->m_iOwnTeamSlot = psPlayer->m_ucOwnTeamSlot;
    pcPlayer->m_iOtherTeamSlot = psPlayer->m_ucOtherTeamSlot;
    pcPlayer->SetModeByTeam(GetSelf()->m_pTeam);
    g_pcComm->SetSquad(psPlayer->m_cPlayer.m_dwSquad);
    DWORD dwUnk08 = g_cLoginInfo.GetPlayerBlipType(psPlayer->m_cPlayer.m_dwId);
    if (dwUnk08)
        pcPlayer->m_iBlipType = dwUnk08;
    s_sLastLoadPlayer = *psPlayer;
    ChangeObjectVessel(pcPlayer, psPlayer->m_szVesselName, psPlayer->m_szDataBaseName);
    pcPlayer->m_bSimpleDamage = false;
    NotifyViews(GAMEVIEW_PLAYER_LOADED, (int)pcPlayer);
    g_cLog.Printf("[LoadPlayer complete] [%s] pcPlayer:0x%08X  tag:0x%08X", pcPlayer->GetName(), pcPlayer, pcPlayer->GetNetId());
    return pcPlayer;
}

// FUNCTION: AOA_2_8_0 0x4a8a80
// ?LoadObject@CAOAWorld@@QAEPAVCGameShip@@PAUSLoadObject@@@Z
CGameShip* CAOAWorld::LoadObject(SLoadObject* psObject)
{
    CGameShip* pcShip;
    if (!psObject)
        return NULL;
    if (psObject->m_dwNetId)
    {
        CGameShip* pcOld = FindObject(psObject->m_dwNetId);
        if (pcOld && pcOld->m_bActive)
            return pcOld;
    }
    if (psObject->m_dwNetId)
    {
        pcShip = AllocNewObject(OBJECT_SHIP, -1, psObject->m_dwNetId);
        if (pcShip != GetShip((unsigned short)psObject->GetNetId()))
            g_cLog.Printf("WARNING CAOAWorld::LoadObject [%s][0x%08X]->[0x%08X]?! DID NOT GET MY INDEX",
                          psObject->m_szName, psObject->m_dwNetId, pcShip->GetNetId());
    }
    else
        pcShip = AllocNewObject(OBJECT_SHIP, -1, 0);
    m_pcAllies->RemoveObject(pcShip);
    SetObjectName(pcShip, psObject->m_szName);
    pcShip->SetLifeTime(psObject->m_dwTime);
    pcShip->m_sState.SetPos(psObject->m_fX, psObject->m_fY, psObject->m_fZ);
    pcShip->m_sState.SetVelocity(0, 0, 0);
    pcShip->SetTerrainType(psObject->m_iTerrainType);
    if (psObject->m_dwTeamTag)
        m_pcteamHdlr->ObjectToTeam(pcShip, psObject->m_szTeam, psObject->m_dwTeamTag);
    else
        SetObjectToNumberTeam(pcShip, 8000);
    pcShip->SetOwnTeamSlot(psObject->m_ucOwnTeamSlot);
    pcShip->SetOtherTeamSlot(psObject->m_ucOtherTeamSlot);
    pcShip->SetModeByTeam(GetSelf()->GetTeam());
    if (psObject->m_bTarget)
        m_pcArena->SetTarget(pcShip, 0xff);
    pcShip->m_dwDeathType = 4;
    if (psObject->m_iTerrainType != 14)
    {
        pcShip->SetTerrain(true);
        switch (psObject->m_iTerrainType)
        {
        case 8:
            pcShip->SetWindowSlot(1);
            pcShip->SetBlipType(3);
            break;
        case 1:
            m_pcAllies->ObjectToAI(pcShip, NULL, new CTurretAI, "gen_turret.scr", "scripts.aoa");
            pcShip->m_iDormant = -1;
            pcShip->m_dwDeathType = 3;
            pcShip->m_bReportKill = true;
            pcShip->SetBlipType(11);
            break;
        case 9:
            pcShip->m_bSnapToServer = true;
            pcShip->SetBlipType(5);
            break;
        case 10:
            pcShip->m_bSnapToServer = true;
            pcShip->SetBlipType(8);
            break;
        case 7:
            pcShip->m_sState.m_vServerPos.x = psObject->m_vGateExit.x;
            pcShip->m_sState.m_vServerPos.y = psObject->m_vGateExit.y;
            pcShip->m_sState.m_vServerPos.z = psObject->m_vGateExit.z;
            break;
        }
    }
    pcShip->m_pcOwner = (CPlayer*)FindObject(psObject->m_dwOwnerId);
    ChangeObjectVessel(pcShip, psObject->m_szVesselName, psObject->m_szDataBaseName);
    NotifyViews(GAMEVIEW_OBJECT_LOADED, (int)pcShip);
    return pcShip;
}

// FUNCTION: AOA_2_8_0 0x4a90b0
// ?OnObjectCreated@CAOAWorld@@QAEXPAVCGameShip@@@Z
void CAOAWorld::OnObjectCreated(CGameShip* pcObject)
{
    NotifyViews(GAMEVIEW_OBJECT_CREATED, (int)pcObject);
    if (m_pcTracker)
        m_pcTracker->OnObjectCreated(pcObject);
}

// FUNCTION: AOA_2_8_0 0x4a9240
// ?GetECMShift@CAOAWorld@@QAEMMMMMM@Z
float CAOAWorld::GetECMShift(float fBase, float fA, float fB, float fUnused, float fWeight)
{
    if (fWeight == -1.0f)
        fWeight = m_fEWBreakEvenDist;
    float fT = fWeight / (fBase + fWeight);
    return (fT * fA - (1.0f - fT) * fB) * m_fEWEffectiveness;
}

// FUNCTION: AOA_2_8_0 0x4a9290
// ?GetECCMRange@CAOAWorld@@QAEMMMMM@Z
float CAOAWorld::GetECCMRange(float fBase, float fScale, float fUnused, float fWeight)
{
    if (fWeight == -1.0f)
        fWeight = m_fEWBreakEvenDist;
    return (fBase + fWeight) / fWeight * fScale - fScale;
}

// FUNCTION: AOA_2_8_0 0x4a92d0
// ?RemoveSelf@CAOAWorld@@QAEXE@Z
void CAOAWorld::RemoveSelf(BYTE ucSelf)
{
    CPlayer* pcSelf = &m_acSelf[ucSelf];
    g_cLog.Printf("[RemovePlayer]: Player Tag[0x%x]", pcSelf->m_dwNetId);
    NotifyViews(GAMEVIEW_SELF_REMOVED, (int)pcSelf);
    ReleaseShip(pcSelf);
    OnEnterSafeZone(pcSelf);
    pcSelf->Reset();
    if (pcSelf->GetLabel())
        pcSelf->GetLabel()->Clear();
    if (m_ucMaxPlayers == ucSelf + 1)
    {
        for (; ucSelf > 0; ucSelf--)
        {
            if (m_acSelf[ucSelf].m_bActive)
                break;
        }
        m_ucMaxPlayers = ucSelf + 1;
    }
}

// FUNCTION: AOA_2_8_0 0x4a9460
// ?RemoveShip@CAOAWorld@@QAEXG@Z
void CAOAWorld::RemoveShip(unsigned short usNetId)
{
    RemoveObject(&m_acShips[usNetId]);
}

static inline void ResetShip(CGameShip* pcShip)
{
    pcShip->Reset();
}

// FUNCTION: AOA_2_8_0 0x4a9490
// ?RemoveObject@CAOAWorld@@QAEXPAVCGameShip@@@Z
void CAOAWorld::RemoveObject(CGameShip* pcShip)
{
    if (pcShip->m_bMissile || m_pcAllies->FindParams(pcShip))
        NotifyViews(GAMEVIEW_OBJECT_DIED, (int)pcShip);
    NotifyViews(GAMEVIEW_OBJECT_REMOVED, (int)pcShip);
    if (GetWarningNotify() && pcShip->m_bMissile && pcShip->m_pcTargetShip == GetSelf())
        GetWarningNotify()->OnShipGone(pcShip);
    ReleaseShip(pcShip);
    GetSpawnHdlr()->ClearSpawnedObject(pcShip);
    ResetShip(pcShip);
    if (pcShip->m_pLabel)
        pcShip->m_pLabel->Clear();

    unsigned short usShip = (unsigned short)pcShip->m_dwNetId;
    if (m_usMaxObjects == usShip + 1)
    {
        for (; usShip > 0; usShip--)
        {
            if (m_acShips[usShip].m_bActive)
                break;
        }
        m_usMaxObjects = usShip + 1;
    }
}

// FUNCTION: AOA_2_8_0 0x4a96b0
// ?RemoveObjects@CAOAWorld@@QAEXPBK@Z
void CAOAWorld::RemoveObjects(const DWORD* pdwIds)
{
    int i = 0;
    const DWORD* pdwId = pdwIds;
    for (; i < 100; i++, pdwId++)
    {
        if (*pdwId == 0)
            return;
        CGameShip* pcShip = FindShipByNetId(*pdwId);
        if (pcShip != NULL)
            RemoveObject(pcShip);
    }
}

// FUNCTION: AOA_2_8_0 0x4a9800
// ?AddBotShip@CAOAWorld@@QAEPAVCGameShip@@PBD00MMM@Z
CGameShip* CAOAWorld::AddBotShip(const char* pcName, const char* szVesselName, const char* szDataBaseName,
                                float fX, float fY, float fZ)
{
    CGameShip* pcShip = AllocNewObject(OBJECT_SHIP, 0, 0);
    pcShip->m_dwDeathType = 3;
    pcShip->m_iBlipType = 11;
    pcShip->m_fMaxShield = 10.0f;
    pcShip->SetShieldPercent(10.0f);
    SetObjectToBotTeam(pcShip);
    pcShip->m_iOwnTeamSlot = 0;
    pcShip->m_iOtherTeamSlot = 3;
    pcShip->m_sState.SetPos(fX, fY, fZ);
    pcShip->m_bUnk2e4 = false;
    pcShip->SetModeByTeam(GetSelf()->m_pTeam);
    pcShip->Activate();
    pcShip->SetName(pcName, 1);
    ChangeObjectVessel(pcShip, szVesselName, szDataBaseName);
    UpdateWarnings(1);
    return pcShip;
}

// FUNCTION: AOA_2_8_0 0x4a9980
// ?SetMentorMode@CAOAWorld@@QAEX_N@Z
void CAOAWorld::SetMentorMode(bool bOn)
{
    if (m_acSelf[0].IsChatEnabled())
        g_pcComm->SendSetMentorMode(0, m_acSelf[0].m_dwNetId, bOn);
}

// FUNCTION: AOA_2_8_0 0x4a99c0
// ?SpawnMentor@CAOAWorld@@QAEXPBD0MMM@Z
void CAOAWorld::SpawnMentor(const char* pcName, const char* pcType, float fX, float fY, float fZ)
{
    if (GetSelf()->IsChatEnabled())
    {
        g_pcComm->SendSpawnMentorAI(0, pcName, pcType, fX, fY, fZ);
        return;
    }
    OnEnterSafeZone(GetSelf());
    CGameShip* pcShip = AddAI(pcType, fX, fY, fZ, NULL);
    pcShip->m_pcOwner = GetSelf();
    pcShip->SetName(pcName, true);
    SetObjectToBotTeam(pcShip);
}

static inline void SetTargetingGfx(CGameShip* pcShip, CGfxObj* pcGfx)
{
    if (pcShip->m_pcAI && pcGfx && pcShip->m_pcAI->m_pcTargeting)
        pcShip->m_pcAI->m_pcTargeting->SetGfxObj(pcGfx);
}

// FUNCTION: AOA_2_8_0 0x4a9ac0
// ?ChangeObjectGfx@CAOAWorld@@QAE_NPAVCGameShip@@PBD@Z
bool CAOAWorld::ChangeObjectGfx(CGameShip* pcShip, const char* pcName)
{
    CGfxObj* pcGfx = pcShip->GetLabel();
    if (!pcGfx || pcGfx->m_cName != pcName)
    {
        if (!pcShip->ChangeGfxObj(pcName))
        {
            g_cLog.Printf("WARNING: CAOAWorld::ChangeObjectGfx(...) unable to locate GfxObj [%s]", pcName);
            g_cLog.Printf("SAFETY: assigning safety GfxObj [%s]", "ym");
            if (!ChangeObjectGfx(pcShip, "ym"))
            {
                g_cLog.Printf("WARNING: GfxObj safety failed!!");
                return false;
            }
            return true;
        }
        NotifyViews(GAMEVIEW_OBJECT_GFX, (int)pcShip);
    }
    else
    {
        if (!pcShip->GetLabel()->GetMeshLink())
            NotifyViews(GAMEVIEW_OBJECT_GFX, (int)pcShip);
    }
    pcShip->Update2(0);
    pcGfx = pcShip->GetLabel();
    pcShip->GetSceneObj()->SetGfxObj(pcGfx);
    SetTargetingGfx(pcShip, pcGfx);
    return true;
}

// FUNCTION: AOA_2_8_0 0x4a9d60
// ?ChangeObjectVesselCustom@CAOAWorld@@QAE_NPAVCPlayer@@PAUSSelfShipData@@@Z
bool CAOAWorld::ChangeObjectVesselCustom(CPlayer* pcObject, SSelfShipData* psConfig)
{
    if (!psConfig)
    {
        g_cLog.Printf("CAOAWorld::ChangeObjectVesselCustom psConfig NULL");
        return false;
    }
    if (!pcObject)
    {
        g_cLog.Printf("CAOAWorld::ChangeObjectVesselCustom pcObject NULL");
        return false;
    }
    if (!PreLoadObjectVessel(pcObject, psConfig->m_szVesselName, psConfig->m_szDataBaseName))
        return false;
    CSceneObj* pcSystems = pcObject->m_pcSceneObj;
    if (!pcSystems)
    {
        g_cLog.Printf("CAOAWorld::ChangeObjectVesselCustom null SceneObject");
        return false;
    }
    unsigned int i;
    for (i = 0; i < SSelfShipData::ITEMS; i++)
    {
        if (psConfig->m_asItems[i].m_wId)
        {
            CShipSystem* pcSystem = pcSystems->GetAt(psConfig->m_asItems[i].m_bySystem);
            if (pcSystem->m_iType == ceSystemRackMount)
                ((CMountSystemData*)pcSystem)->RemoveSlots();
        }
    }
    for (i = 0; i < SSelfShipData::ITEMS; i++)
    {
        m_fShieldPods = 0;
        m_fECMPods = 0;
        m_fScannerPods = 0;
        if (psConfig->m_asItems[i].m_wId)
        {
            g_cLog.Printf("CAOAWorld::ChangeObjectVesselCustom %ld: [0x%04X]:[%d]", i, psConfig->m_asItems[i].m_wId,
                          psConfig->m_asItems[i].m_bySystem);
            CShipSystem* pcSystem = pcSystems->GetAt(psConfig->m_asItems[i].m_bySystem);
            if (!pcSystem)
                g_cLog.Printf("WARNING CAOAWorld::ChangeObjectVesselCustom no System %ld: [0x%04X]:[%d]", i,
                              psConfig->m_asItems[i].m_wId, psConfig->m_asItems[i].m_bySystem);
            else if (psConfig->m_asItems[i].m_wId & 0x8000)
            {
                CShipSystem* pcSrc = g_cResMgr.FindSystem(psConfig->m_asItems[i].m_wId);
                if (pcSrc)
                {
                    if (pcSrc->m_iType != ceSystemGun)
                        pcSystem->CopyFrom(pcSrc, true);
                    else
                    {
                        pcSystem->CopyFrom(pcSrc, true);
                        ((CGunSystemData*)pcSystem)->CopyGun((CGunSystemData*)pcSrc);
                    }
                }
            }
            else if ((psConfig->m_asItems[i].m_wId & 0x4000) && pcSystem->m_iType == ceSystemRackMount)
            {
                CSceneObj* psType = g_cResMgr.FindObjType(psConfig->m_asItems[i].m_wId);
                ((CMountSystemData*)pcSystem)->AddSlot(psType);
                PreProcessPodAttach(pcObject, psType);
            }
            else
                g_cLog.Printf("PANIC CAOAWorld::ChangeObjectVesselCustom no match %ld: [0x%04X]:[%d]", i,
                              psConfig->m_asItems[i].m_wId, psConfig->m_asItems[i].m_bySystem);
        }
    }
    return ApplyObjectVessel(pcObject);
}

// FUNCTION: AOA_2_8_0 0x4aa140
// ?ChangeObjectVessel@CAOAWorld@@QAE_NPAVCGameShip@@PBD1@Z
bool CAOAWorld::ChangeObjectVessel(CGameShip* pcObject, const char* szVesselName, const char* szDataBaseName)
{
    if (!pcObject)
    {
        g_cLog.Printf("CAOAWorld::ChangeObjectVessel pcObject NULL");
        return false;
    }
    if (!szVesselName)
    {
        g_cLog.Printf("CAOAWorld::ChangeObjectVessel szVesselName NULL");
        return false;
    }
    if (!szDataBaseName)
    {
        g_cLog.Printf("CAOAWorld::ChangeObjectVessel szDataBaseName NULL");
        return false;
    }
    if (!PreLoadObjectVessel(pcObject, szVesselName, szDataBaseName))
        return false;
    return ApplyObjectVessel(pcObject);
}

// FUNCTION: AOA_2_8_0 0x4aa1d0
// ?SetParam@CAOAWorld@@QAEXPAUSGameParam@@@Z
void CAOAWorld::SetParam(SGameParam* psParam)
{
    if (!psParam)
        return;
    int iLen = strlen(psParam->m_acName);
    for (int i = 0; i < iLen; i++)
        psParam->m_acName[i] = (char)tolower(psParam->m_acName[i]);
    if (strncmp(psParam->m_acName, "launchcount", iLen) == 0)
        m_iLaunchCount = (int)psParam->m_fValue;
    else if (strncmp(psParam->m_acName, "minlaunchdist", iLen) == 0)
        m_fMinLaunchDist = psParam->m_fValue;
    else if (strncmp(psParam->m_acName, "turretocv", iLen) == 0)
        m_fTurretOcv = psParam->m_fValue / 100.0f;
    else
        g_cLog.Printf("CAOAWorld::SetParam [%s] to [%f] NOT UNDERSTOOD", psParam->m_acName, psParam->m_fValue);
    g_cLog.Printf("CAOAWorld::SetParam [%s] to [%f]", psParam->m_acName, psParam->m_fValue);
}

// FUNCTION: AOA_2_8_0 0x4aa2c0
// ?WriteArenaMessage@CAOAWorld@@QAEXPBD@Z
void CAOAWorld::WriteArenaMessage(const char* pcText)
{
    g_cLog.Printf("CAOAWorld::WriteArenaMessage [%s]", pcText);
    ShowSceneMessage(pcText);
}

// FUNCTION: AOA_2_8_0 0x4aa2f0
// ?AddAI@CAOAWorld@@QAEPAVCGameShip@@PBDMMM0@Z
CGameShip* CAOAWorld::AddAI(const char* pcType, float fX, float fY, float fZ, const char* pcScript)
{
    g_cLog.Printf("CAOAWorld::AddAI [%s].. ", pcType);
    SLoadObject sObject;
    strcpy(sObject.m_szVesselName, pcType);
    strcpy(sObject.m_szDataBaseName, "AoAObjects.odb");
    strcpy(sObject.m_szName, "Testing");
    sObject.m_dwNetId = 0;
    sObject.m_iTerrainType = 14;
    sObject.m_dwTime = 0;
    sObject.m_dwTeamTag = 0;
    sObject.m_ucOwnTeamSlot = 0;
    sObject.m_ucOtherTeamSlot = 3;
    sObject.m_fX = fX;
    sObject.m_fY = fY;
    sObject.m_fZ = fZ;
    sObject.m_dwOwnerId = 0;
    CGameShip* pcShip = LoadObject(&sObject);
    if (pcShip->m_pcSceneObj)
    {
        CShipSystem* pcShield = pcShip->m_pcSceneObj->FindByName("Shield");
        if (pcShield)
        {
            float fMax = pcShield->m_fMax;
            pcShip->SetShieldPercent(fMax);
            pcShip->m_fMaxShield = pcShield->m_fMax;
        }
        for (CShipSystem* pcSystem = pcShip->m_pcSceneObj->Get(ceSystemGun); pcSystem; pcSystem = pcShip->m_pcSceneObj->GetNext())
            ((CGunSystemData*)pcSystem)->SetTriggered(true);
    }
    else
        g_cLog.Printf("WARNING CAOAWorld::AddAI no scene object!!!");
    CObjectAI* pcAI;
    CObjectAI* pcAttached;
    if (pcScript)
    {
        pcAI = new CScriptedAI;
        pcAttached = m_pcAllies->ObjectToAI(pcShip, NULL, pcAI, pcScript, "scripts.aoa");
    }
    else
    {
        pcAI = new CRobotAI;
        pcAttached = m_pcAllies->ObjectToAI(pcShip, NULL, pcAI, "robot_ai.scr", "scripts.aoa");
    }
    if (pcAttached)
    {
        pcAI->m_vHome.x = fX;
        pcAI->m_vHome.y = fY;
        pcAI->m_vHome.z = fZ;
        pcShip->m_dwDeathType = 0;
        pcShip->m_bAITarget = true;
    }
    else
    {
        g_cLog.Printf("WARNING CAOAWorld::AddAI bad b");
        if (pcAI)
            delete pcAI;
    }
    return pcShip;
}

// What a pod adds to the ship that carries it: its first system's values, or a gun.
// FUNCTION: AOA_2_8_0 0x4aa590
// ?PreProcessPodAttach@CAOAWorld@@QAEXPAVCPlayer@@PAVCSceneObj@@@Z
void CAOAWorld::PreProcessPodAttach(CPlayer* pcObject, CSceneObj* psType)
{
    if (!pcObject || !psType)
        return;
    CSceneObj* pcSceneObj = pcObject->m_pcSceneObj;
    if (!pcSceneObj)
    {
        g_cLog.Printf("WARNING CAOAWorld::PreProcessPodAttach null SceneObj");
        return;
    }
    CShipSystem* pcPod = psType->GetAt(0);
    if (!pcPod)
    {
        g_cLog.Printf("WARNING CAOAWorld::PreProcessPodAttach null I");
        return;
    }
    SShipSystemDef sDef;
    pcPod->GetDefinition(&sDef);
    switch (psType->m_iObjClass)
    {
    case OBJCLASS_SCANNER_POD:
    {
        CShipSystem* pcSystem = pcSceneObj->Get(ceSystemScanner);
        if (!pcSystem)
        {
            g_cLog.Printf("WARNING CAOAWorld::PreProcessPodAttach ceSystemScanner not found");
            return;
        }
        m_fScannerPods += 1.0f;
        pcSystem->m_fCapacity += pcPod->m_fCapacity / m_fScannerPods;
        pcSystem->m_fMaxRate += pcPod->m_fMaxRate / m_fScannerPods;
        break;
    }
    case OBJCLASS_ECM_POD:
    {
        CShipSystem* pcSystem = pcSceneObj->Get(ceSystemECM);
        if (!pcSystem)
        {
            g_cLog.Printf("WARNING CAOAWorld::PreProcessPodAttach ceSystemECM not found");
            return;
        }
        m_fECMPods += 1.0f;
        pcSystem->m_fCapacity += pcPod->m_fCapacity / m_fECMPods;
        pcSystem->m_fMaxRate += pcPod->m_fMaxRate / m_fECMPods;
        break;
    }
    case OBJCLASS_POWER_POD:
    {
        CShipSystem* pcSystem = pcSceneObj->GetNthUntyped(0);
        if (!pcSystem)
        {
            g_cLog.Printf("WARNING CAOAWorld::PreProcessPodAttach power system not found");
            return;
        }
        pcSystem->m_fCapacity += pcPod->m_fCapacity;
        pcSystem->m_fMaxRate += pcPod->m_fMaxRate;
        break;
    }
    case OBJCLASS_SHIELD_POD:
    {
        CShipSystem* pcSystem = pcSceneObj->Get(ceSystemShield);
        if (!pcSystem)
        {
            g_cLog.Printf("WARNING CAOAWorld::PreProcessPodAttach ceSystemShield not found");
            return;
        }
        m_fShieldPods += 1.0f;
        pcSystem->m_fCapacity += pcPod->m_fCapacity / m_fShieldPods;
        pcSystem->m_fMaxRate += pcPod->m_fMaxRate / m_fShieldPods;
        break;
    }
    case OBJCLASS_GUN_POD:
    {
        CShipSystem* pcSystem = pcSceneObj->AddSystemDef(CStr("Gun Pod"), &sDef);
        if (pcSystem && pcSystem->IsGunSystem())
            ((CGunSystemData*)pcSystem)->m_iShotsLeft = 100;
        break;
    }
    case OBJCLASS_CANNON_POD:
    {
        CShipSystem* pcSystem = pcSceneObj->AddSystemDef(CStr("Cannnon Pod"), &sDef);
        if (pcSystem && pcSystem->IsGunSystem())
            ((CGunSystemData*)pcSystem)->m_iShotsLeft = 100;
        break;
    }
    case OBJCLASS_ENERGY_POD:
        pcSceneObj->m_fMaxRepair += pcPod->m_fMax;
        break;
    case 0x5000:
    case 0x5001:
    case 0x5002:
    case 0x5003:
    case 0x5004:
    case 0x5005:
    case 0x5006:
    case 0x5007:
    case 0x5008:
    case 0x5009:
    case 0x500d:
    case 0x500e:
    case 0x5010:
    case 0x5011:
    case 0x5012:
    case 0x5015:
    case 0x5016:
    case 0x5017:
    case 0x5018:
    case 0x5019:
        break;
    default:
        g_cLog.Printf("WARNING CAOAWorld::PreProcessPodAttach Unhandled [%d]", psType->m_iObjClass);
        break;
    }
}

#line 1696
// FUNCTION: AOA_2_8_0 0x4aa8c0
// ?PreLoadObjectVessel@CAOAWorld@@QAE_NPAVCGameShip@@PBD1@Z
bool CAOAWorld::PreLoadObjectVessel(CGameShip* pcObject, const char* szVesselName, const char* szDataBaseName)
{
    CGameShip* pcShip = pcObject;
    pcShip->m_iShields = 0;
    if (!g_cResMgr.FindObjType(szVesselName))
    {
        g_cLog.Printf("WARNING: [ChangeObjectVessel] unable to find scene object [%s] in [%s]", szVesselName,
                      szDataBaseName);
        if (!pcShip->m_pcSceneObj)
        {
            g_cLog.Printf("PANIC CAOAWorld::PreLoadObjectVessel pcObject->m_pcSceneObj null <1>");
            return false;
        }
        if (pcShip->m_pcSceneObj->m_cTypeName.IsEmpty())
        {
            g_cLog.Printf("SAFETY: Invalid initial Vessel, setting default");
            CSceneObj* pcTemp = g_cResMgr.FindObjType("ym");
#line 3293
            AOA_ASSERT(pcTemp);
            ChangeObjectVessel(pcObject, pcTemp->m_cTypeName.Str(), szDataBaseName);
        }
        return false;
    }
    CSceneObj* psType = g_cResMgr.FindObjType(szVesselName);
    if (!psType)
        return false;
    if (!pcShip->m_pcSceneObj)
    {
        g_cLog.Printf("PANIC CAOAWorld::PreLoadObjectVessel pcObject->m_pcSceneObj null <2>");
        return false;
    }
    pcShip->m_pcSceneObj->Reset();
    pcShip->m_pcSceneObj->CopyFrom(psType, 1);
    // throttle and turn rates, up to the hit shake
    memcpy(&pcShip->m_sState.m_sThrottle, &pcShip->m_pcSceneObj->m_sLimits.m_usMaxSpeed, 20);
    pcShip->SetVesselNames(pcShip->m_pcSceneObj->GetTypeName(), szDataBaseName);
    if (pcShip == GetSelf())
        g_cLog.Printf("CAOAWorld::LoadObjectVessel setting self");
    RechargeShip(pcShip);
    ChangeObjectGfx(pcShip, pcShip->m_pcSceneObj->m_cGfxName.Str());
    return true;
}

static inline void FillShield(CGameShip* pcShip)
{
    pcShip->SetShieldPercent(100.0f);
}

// FUNCTION: AOA_2_8_0 0x4aaaf0
// ?ApplyObjectVessel@CAOAWorld@@QAE_NPAVCGameShip@@@Z
bool CAOAWorld::ApplyObjectVessel(CGameShip* pcObject)
{
    CGameShip* pcShip = pcObject;
    NotifyViews(GAMEVIEW_OBJECT_VESSEL, (int)pcShip);
    EnumerateTurrets(pcShip);
    if (pcShip != GetSelf())
    {
        if (!m_bServer)
        {
            SetSimpleDamage(pcShip, pcShip->GetSceneObj()->m_iObjClass != OBJCLASS_UNK5002);
            FillShield(pcShip);
        }
        if (pcShip->GetSceneObj())
        {
            CShipSystem* pcShield = pcShip->GetSceneObj()->FindByName("Shield");
            if (pcShield)
            {
                pcShip->SetShieldPercent(pcShield->GetLevel());
                return true;
            }
        }
    }
    else
        SetSimpleDamage(pcShip, false);
    return true;
}

// FUNCTION: AOA_2_8_0 0x4aac20
// ?ReleaseShip@CAOAWorld@@QAEXPAVCGameShip@@@Z
void CAOAWorld::ReleaseShip(CGameShip* pcShip)
{
    if (!pcShip)
        return;
    unsigned short i;
    for (i = 0; i < m_usMaxObjects; i++)
    {
        if (&m_acShips[i] != pcShip && m_acShips[i].m_psMission)
            ClearNeighbours(&m_acShips[i]);
    }
    for (i = 0; i < m_ucMaxPlayers; i++)
    {
        if (&m_acSelf[i] != pcShip && m_acSelf[i].m_psMission)
            ClearNeighbours(&m_acSelf[i]);
    }
    m_pcAllies->RemoveObject(pcShip);
    FindNewTeamLeader(pcShip->m_pTeam, pcShip);
    m_pcteamHdlr->Remove(pcShip);
    const bool& rbSelf = (pcShip->m_dwNetId & NETID_SELF) ? true : false;
    if (rbSelf)
        m_pcGameRules->Remove(pcShip);
    if (m_pcTracker)
        m_pcTracker->OnObjectGone(pcShip);
    CGameShip* pcOther = pcShip->m_pcFlag;
    if (pcOther)
    {
        pcShip->m_pcFlag = NULL;
        pcShip->m_iCarryTime = -1;
        SetObjectToBotTeam(pcOther);
        PickStartPos(pcOther);
        g_pcComm->SendTransferFlag(pcOther->m_dwNetId, 0, 1, 1, pcOther->m_sState.m_vPos.x, pcOther->m_sState.m_vPos.y,
                                pcOther->m_sState.m_vPos.z);
    }
    for (char c = 0; c < m_ucMaxPlayers; c++)
    {
        if (m_acSelf[c].m_pcTargetShip == pcShip)
            m_acSelf[c].m_pcTargetShip = NULL;
    }
    pcShip->FreeMission();
}

// FUNCTION: AOA_2_8_0 0x4aae40
// ?ProcessUserCommand@CAOAWorld@@QAE_NPBDPAUSChatMsg@@@Z
bool CAOAWorld::ProcessUserCommand(const char* pcText, SChatMsg* psMsg)
{
    if (!psMsg)
        return false;
    if (!ParseChatLine(pcText, psMsg))
        return false;
    if (psMsg->m_iTextSize > 0xff)
        return false;
    SChatLineMsg sLine;
    if (psMsg->m_cTarget.IsCommandOn())
    {
        ProcessAsCommand(pcText);
        return true;
    }
    if (psMsg->m_cTarget.IsAllOn())
        sLine.m_wFlags = 1;
    else
    {
        unsigned int uTargets = 0;
        unsigned int j;
        if (psMsg->m_cTarget.IsPlayersOn())
        {
            sLine.m_bPlayers = true;
            if (!psMsg->m_cToName.IsEmpty())
            {
                CPlayer* pcSelf = FindSelfByName(psMsg->m_cToName, true);
                if (pcSelf)
                {
                    psMsg->m_cTarget.AddPlayerId(pcSelf->m_dwNetId);
                    psMsg->m_cToName = pcSelf->m_szName;
                }
            }
            for (unsigned int i = 0; i < psMsg->m_cTarget.m_cPlayerIds.m_uCount; i++)
            {
                CPlayer* pcSelf = FindSelfByNetId(psMsg->m_cTarget.m_cPlayerIds.m_pacList[i]);
                if (pcSelf && pcSelf->m_bActive)
                {
                    sLine.AddTarget((BYTE)pcSelf->m_dwNetId);
                    uTargets++;
                }
            }
        }
        if (psMsg->m_cTarget.IsDispsOn())
        {
            sLine.m_bDisps = true;
            unsigned int uCount = psMsg->m_cTarget.m_cDisps.m_uCount;
            if (!uCount)
                return false;
            for (BYTE i = 0; i < m_ucMaxPlayers; i++)
            {
                if (!m_acSelf[i].m_bActive)
                    continue;
                for (j = 0; j < uCount; j++)
                    if (m_acSelf[i].m_iWindowMode == (int)psMsg->m_cTarget.m_cDisps.m_pacList[j])
                    {
                        sLine.AddTarget(i);
                        uTargets++;
                    }
            }
        }
        if (psMsg->m_cTarget.IsTeamsOn())
        {
            sLine.m_bTeams = true;
            unsigned int uCount = psMsg->m_cTarget.m_cTeamTags.m_uCount;
            if (!uCount)
                return false;
            for (BYTE i = 0; i < m_ucMaxPlayers; i++)
            {
                if (!m_acSelf[i].m_bActive || !m_acSelf[i].m_pTeam)
                    continue;
                DWORD dwTag = m_acSelf[i].m_pTeam->m_dwTag;
                for (j = 0; j < uCount; j++)
                    if (dwTag == psMsg->m_cTarget.m_cTeamTags.m_pacList[j])
                    {
                        sLine.AddTarget(i);
                        uTargets++;
                    }
            }
        }
        if (psMsg->m_cTarget.IsSquadsOn())
            sLine.m_bSquads = true;
        if (!uTargets)
        {
            g_cLog.Printf("[ProcessUserCommand] No Valid msg target.");
            return false;
        }
        sLine.m_usTargets = uTargets;
        psMsg->m_iTargets = uTargets;
    }
    strcpy(sLine.m_acText, pcText + psMsg->m_iTextStart);
    g_pcComm->SendChatLine(&sLine, 0);
    return true;
}

// The power ups by type: their database, vessel and name.
// GLOBAL: AOA_2_8_0 0x5d1fe0
const char* g_apcPowerUpDatabase[] =
{
    "AoAObjects.odb", "AoAObjects.odb", "AoAObjects.odb", "AoAObjects.odb", "AoAObjects.odb", ""
};
// GLOBAL: AOA_2_8_0 0x5d1ff8
const char* g_apcPowerUpVessel[] =
{
    "PowerUp1", "PowerUp1", "PowerUp1", "PowerUp1", "PowerUp1", ""
};
// GLOBAL: AOA_2_8_0 0x5d2010
const char* g_apcPowerUpName[] =
{
    "Missile Power Up", "Shield Power +5", "Shield Power +10", "Shield Power +20", "Repair Power Up", ""
};

// The commands that ProcessAsCommand knows, in the order of the CMD_ values.
// Players may shorten them. They need at least m_dwLevel as their account's level.
struct SAsCommand
{
    char  m_szName[0x20];               // +0x00
    DWORD m_dwLevel;                    // +0x20
};
enum
{
    CMD_REMOTEPASSWORD,
    CMD_RESETCOMM,
    CMD_NODAM,
    CMD_ADAM,
    CMD_EDITT,
    CMD_APLAIN,
    CMD_READT,
    CMD_DELT,
    CMD_WRITET,
    CMD_ALIGNT,
    CMD_CLEART,
    CMD_QT,
    CMD_AGUN,
    CMD_CLEARGUN,
    CMD_ANAME,
    CMD_TURNT,
    CMD_ASAFE,
    CMD_ATURRET,
    CMD_AOBJ,
    CMD_DEATHT,
    CMD_AHEAT,
    CMD_ARAD,
    CMD_ST,
    CMD_RELT,
    CMD_MUTE,
    CMD_IGNORE,
    CMD_APOWERUP,
    CMD_AWARP,
    CMD_ALINK,
    CMD_AFLAG,
    CMD_AUTO,
    CMD_SQUADCREATE,
    CMD_SQUADINVITE,
    CMD_SQUADUNINVITE,
    CMD_SQUADDISBAND,
    CMD_SQUADACCEPTINVITE,
    CMD_SQUADDENYINVITE,
    CMD_SQUADDENYALLINVITES,
    CMD_SQUADUNDENYALLINVITES,
    CMD_SQUADDENYSOLICITATION,
    CMD_SQUADDENYALLSOLICITATIONS,
    CMD_SQUADUNDENYALLSOLICITATIONS,
    CMD_SQUADSETLEADER,
    CMD_SQUADLEAVE,
    CMD_SQUADKICK,
    CMD_SQUADACCEPTSOLICIT,
    CMD_SQUADSOLICITINVITE,
    CMD_SQUADUNSOLICITINVITE,
    CMD_WAYPOINT,
    CMD_SCRIPTLOAD,
    CMD_MYSC,
    CMD_MSET,
    CMD_SQUADJOIN,
    CMD_SCTEST,
    CMD_MOOD,
    CMD_MUSICVOL,
    CMD_LOCALAI,
    CMD_NOMOVE,
    CMD_MOTD,
    CMD_OBJAT,
    CMD_GETMOTDLIST,
    CMD_DELETEMOTD,
    CMD_ADDMOTD,
    CMD_RENUMBERMOTD,
    CMD_SHOTTRACK,
    CMD_SQUADDELETE,
    CMD_SQUADLIST,
    CMD_SQUADRETIRE,
    CMD_SQUADPURGE,
    CMD_LOCALSTAT,
    CMD_MP3,
    CMD_CLIP,
    CMD_DOCK,
    CMD_SCENE,
    CMD_MDOCK,
    CMD_MWARP,
    CMD_MTRAN,
    CMD_DMARK,
    CMD_NAV,
    CMD_NEXT,
    CMD_TESTSQUADS,
    CMD_NEWSCENE,
    CMD_GETROSTER,
    CMD_MISSIONJOIN,
    CMD_MISSIONLIST,
    CMD_MISSIONLOAD,
};
// GLOBAL: AOA_2_8_0 0x5d2028
static SAsCommand g_asCommands[] =     // (placeholder name)
{
    { "REMOTEPASSWORD", 2 },
    { "RESETCOMM", 2 },
    { "NODAM", 2 },
    { "ADAM", 0 },
    { "EDITT", 3 },
    { "APLAIN", 0 },
    { "READT", 0 },
    { "DELT", 0 },
    { "WRITET", 0 },
    { "ALIGNT", 0 },
    { "CLEART", 0 },
    { "QT", 0 },
    { "AGUN", 0 },
    { "CLEARGUN", 0 },
    { "ANAME", 0 },
    { "TURNT", 0 },
    { "ASAFE", 0 },
    { "ATURRET", 0 },
    { "AOBJ", 0 },
    { "DEATHT", 0 },
    { "AHEAT", 0 },
    { "ARAD", 0 },
    { "ST", 0 },
    { "RELT", 0 },
    { "MUTE", 0 },
    { "IGNORE", 0 },
    { "APOWERUP", 0 },
    { "AWARP", 0 },
    { "ALINK", 0 },
    { "AFLAG", 0 },
    { "AUTO", 0 },
    { "SQUADCREATE", 2 },
    { "SQUADINVITE", 2 },
    { "SQUADUNINVITE", 2 },
    { "SQUADDISBAND", 2 },
    { "SQUADACCEPTINVITE", 2 },
    { "SQUADDENYINVITE", 2 },
    { "SQUADDENYALLINVITES", 2 },
    { "SQUADUNDENYALLINVITES", 2 },
    { "SQUADDENYSOLICITATION", 2 },
    { "SQUADDENYALLSOLICITATIONS", 2 },
    { "SQUADUNDENYALLSOLICITATIONS", 2 },
    { "SQUADSETLEADER", 2 },
    { "SQUADLEAVE", 2 },
    { "SQUADKICK", 2 },
    { "SQUADACCEPTSOLICIT", 2 },
    { "SQUADSOLICITINVITE", 2 },
    { "SQUADUNSOLICITINVITE", 2 },
    { "WAYPOINT", 2 },
    { "SCRIPTLOAD", 2 },
    { "MYSC", 3 },
    { "MSET", 3 },
    { "SQUADJOIN", 2 },
    { "SCTEST", 4 },
    { "MOOD", 0 },
    { "MUSICVOL", 0 },
    { "LOCALAI", 0 },
    { "NOMOVE", 3 },
    { "MOTD", 0 },
    { "OBJAT", 4 },
    { "GETMOTDLIST", 3 },
    { "DELETEMOTD", 3 },
    { "ADDMOTD", 3 },
    { "RENUMBERMOTD", 3 },
    { "SHOTTRACK", 3 },
    { "SQUADDELETE", 2 },
    { "SQUADLIST", 2 },
    { "SQUADRETIRE", 1 },
    { "SQUADPURGE", 3 },
    { "LOCALSTAT", 2 },
    { "MP3", 0 },
    { "CLIP", 3 },
    { "DOCK", 0 },
    { "SCENE", 4 },
    { "MDOCK", 4 },
    { "MWARP", 4 },
    { "MTRAN", 4 },
    { "DMARK", 4 },
    { "NAV", 4 },
    { "NEXT", 4 },
    { "TESTSQUADS", 4 },
    { "NEWSCENE", 4 },
    { "GETROSTER", 4 },
    { "MISSIONJOIN", 0 },
    { "MISSIONLIST", 0 },
    { "MISSIONLOAD", 0 },
    { "nul", 0 },
};

// The names of the parameters with the passwords of the special ranks. Nothing in the exe reads them (placeholder names).
static char* s_apcRankPasswords[] =     // 0x5d2c64
{
    "CommandPasswordCoach", "CommandPasswordRef", "CommandPasswordMod",
    "CommandPasswordSuperMod", "LAST", ""
};
static int s_iUnk5d2c7c = 1;            // 0x5d2c7c
char* GetWord(int iWord, const char* pcLine, char* pcWord, unsigned int uMax);   // 0x56d690
#define MAX_CANDIDATES 10
#define MAX_ARGS       4
#define MAX_ARG_LEN    120

// Marks a place in the target window (the log texts' name).
inline void CAOAWorld::AddTargetOnlyObject(const char* pcVessel, const char* pcName, float fX, float fY, float fZ)
{
    if (!pcVessel || !pcName)
    {
        g_cLog.Printf("WARNING CAOAWorld::AddTargetOnlyObject null name");
        return;
    }
    CGameShip* pcShip = AllocNewObject(OBJECT_TARGET, m_cTableShips.GetCount(), 0);
    if (!pcShip)
    {
        g_cLog.Printf("WARNING CAOAWorld::AddTargetOnlyObject Could not get Object [%s][%s]", pcName, pcVessel);
        return;
    }
    ChangeObjectGfx(pcShip, pcVessel);
    pcShip->m_sState.SetPos(fX, fY, fZ);
    g_cLog.Printf("CAOAWorld::AddTargetOnlyObject [%s][%s]:0x%08X", pcName, pcVessel, pcShip->GetNetId());
}

// Loads other terrain (the log texts' name).
inline void CAOAWorld::SwitchToNewScene(const char* pcScene)
{
    if (!pcScene)
        return;
    g_cLog.Printf("CAOAWorld::SwitchToNewScene Switching to scene- %s", pcScene);
    CTerrainObjectHandler* pcShips = m_pShips;
    if (!pcShips)
    {
        g_cLog.Printf("CAOAWorld::SwitchToNewScene Null terrain handler");
        return;
    }
    pcShips->Clear();
    pcShips->CreateTerrainFromGfxInfo((CGfxItemBase*)g_cResMgr.Load(pcScene), NULL);
}

// FUNCTION: AOA_2_8_0 0x4ab250
// ?ProcessAsCommand@CAOAWorld@@QAEXPBD@Z
void CAOAWorld::ProcessAsCommand(const char* pcText)
{
    char acLine[256];
    memset(acLine, 0, sizeof(acLine));
    strcpy(acLine, pcText);
    if (acLine[0] != '@' && acLine[0] != '/')
    {
        g_cLog.Printf("[WARNING: ProcessAsCommand] [%s] missing '@' or '/'", acLine);
        return;
    }
    int i;
    for (i = 1; acLine[i] != ' ' && acLine[i] != '\0'; i++)
        acLine[i] = toupper(acLine[i]);
    if (strlen(acLine + 1) < 2)
        return;
    int iLen = strlen(GetWord(0, acLine + 1, NULL, 0x400));
    int iFound = 0;
    if (!GetSelf()->GetPlayer())
    {
        g_cLog.Printf("WARNING CAOAWorld::ProcessAsCommand self player info null");
        return;
    }
    g_cLog.Printf("CAOAWorld::ProcessAsCommand [%s] len[%d] max<%d>", acLine + 1, iLen, MAX_CANDIDATES);
    int aiFound[MAX_CANDIDATES];
    for (i = 0; strcmp(g_asCommands[i].m_szName, "nul") != 0; i++)
    {
        if (strncmp(g_asCommands[i].m_szName, GetWord(0, acLine + 1, NULL, 0x400), iLen) == 0 &&
            CanUse(g_asCommands[i].m_dwLevel))
        {
            aiFound[iFound++] = i;
            if (iFound >= MAX_CANDIDATES)
                break;
        }
    }
    if (!iFound)
    {
        g_pcComm->SendRemoteCommand(acLine + 1, m_szRemotePassword, 0);
        return;
    }
    if (iFound > 1)
    {
        char acMessage[256];
        sprintf(acMessage, "\"%s\" ambiguous, candidates are:", GetWord(0, acLine + 1, NULL, 0x400));
        for (i = 0; i < iFound; i++)
        {
            strcat(acMessage, " ");
            strcat(acMessage, g_asCommands[aiFound[i]].m_szName);
        }
        CTargetFilter cFilter;
        cFilter.SetSystem(true);
        g_pcScene->MessageFrom(0, &cFilter, acMessage);
        return;
    }
    // the command itself counts as the first argument
    char acArg0[MAX_ARG_LEN] = "";
    char acArg1[MAX_ARG_LEN] = "";
    char acArg2[MAX_ARG_LEN] = "";
    char acArg3[MAX_ARG_LEN] = "";
    char acText[MAX_ARG_LEN];
    int aiArgs[MAX_ARGS];
    float afArgs[MAX_ARGS];
    float fValue;
    i = strlen(GetWord(0, acLine + 1, NULL, 0x400)) + 1;
    while (i < (int)strlen(acLine) && isspace(acLine[i]))
        i++;
    strcpy(acText, acLine + i);
    int iArgs = 0;
    memset(aiArgs, MAX_ARGS, sizeof(aiArgs));
    memset(afArgs, MAX_ARGS, sizeof(afArgs));
    if (*GetWord(0, acLine + 1, acArg0, MAX_ARG_LEN - 1))
    {
        aiArgs[0] = atoi(acArg0);
        afArgs[0] = (float)atof(acArg0);
        iArgs = 1;
    }
    if (*GetWord(1, acLine + 1, acArg1, MAX_ARG_LEN - 1))
    {
        aiArgs[1] = atoi(acArg1);
        afArgs[1] = (float)atof(acArg1);
        iArgs = 2;
    }
    if (*GetWord(2, acLine + 1, acArg2, MAX_ARG_LEN - 1))
    {
        aiArgs[2] = atoi(acArg2);
        afArgs[2] = (float)atof(acArg2);
        iArgs = 3;
    }
    if (*GetWord(3, acLine + 1, acArg3, MAX_ARG_LEN - 1))
    {
        aiArgs[3] = atoi(acArg3);
        afArgs[3] = (float)atof(acArg3);
        iArgs = 4;
    }
    char acUpper[100];
    CGameShip* pcShip = NULL;
    for (i = 0; i < (int)strlen(acArg1); i++)
        acUpper[i] = toupper(acArg1[i]);
    acUpper[i] = '\0';
    if (i)
    {
        int j;
        for (j = 0; j < GetSelfCount(); j++)
        {
            if (m_acSelf[j].m_bActive && strncmp(m_acSelf[j].m_szUpperName, acUpper, i) == 0)
            {
                pcShip = &m_acSelf[j];
                break;
            }
        }
        if (!pcShip)
        {
            for (j = 0; j < MAX_OBJECTS; j++)
                if (GetShip(j)->m_bActive && strncmp(GetShip(j)->m_szUpperName, acUpper, i) == 0)
                    break;
        }
    }
    CGameShip* pcShip2 = NULL;
    for (i = 0; i < (int)strlen(acArg2); i++)
        acUpper[i] = toupper(acArg2[i]);
    acUpper[i] = '\0';
    if (i)
    {
        int j;
        for (j = 0; j < GetSelfCount(); j++)
        {
            if (m_acSelf[j].m_bActive && strncmp(m_acSelf[j].m_szUpperName, acUpper, i) == 0)
            {
                pcShip2 = &m_acSelf[j];
                break;
            }
        }
        if (!pcShip2)
        {
            for (j = 0; j <= MAX_OBJECTS; j++)
                if (GetShip(j)->m_bActive && strncmp(GetShip(j)->m_szUpperName, acUpper, i) == 0)
                    break;
        }
    }
    CStr cText;
    SSquadData* pcSquad;
    FILE* pFile;
    switch (aiFound[0])
    {
    case CMD_REMOTEPASSWORD:
        if (iArgs >= 2)
        {
            strcpy(m_szRemotePassword, acText);
            g_pcComm->SendRemotePassword(0, m_szRemotePassword, 0, 0);
        }
        else if (iArgs == 1)
            g_pcComm->SendRemoteLogout(0, 0);
        break;
    case CMD_RESETCOMM:
        g_cLog.Printf("Resetting comm Stats");
        break;
    case CMD_NODAM:
        ToggleInvulnerable();
        break;
    case CMD_ADAM:
        if (m_bTrackTerrain)
            m_pShips->SetDamage(&GetSelf()->m_sState, aiArgs[0]);
        break;
    case CMD_EDITT:
        if (m_bTrackTerrain)
        {
            m_bTrackTerrain = false;
            g_pcFlightEngine->m_fSkewDivisor = 4.0f;
            ShowSceneMessage("you are no longer in edit mode");
        }
        else if (!m_bOffline && GetSelf()->GetPlayer()->GetAccess() <= 2)
            ShowSceneMessage("edit mode not allowed -management");
        else
        {
            m_bTrackTerrain = true;
            g_pcFlightEngine->m_fSkewDivisor = 1.0f;
            ShowSceneMessage("you are in edit mode");
        }
        break;
    case CMD_APLAIN:
        if (m_bTrackTerrain)
        {
            g_cLog.Printf("Loading terrain object [%s]", acText);
            m_pShips->AddObjectAt("AoAObjects.odb", acText, &GetSelf()->m_sState, 0, true);
        }
        break;
    case CMD_READT:
        g_cLog.Printf("Reading terrain map from file [%s]", acText);
        m_pShips->ReadInTerrain(acText);
        break;
    case CMD_DELT:
        if (m_bTrackTerrain)
            m_pShips->Destroy(&GetSelf()->m_sState);
        break;
    case CMD_WRITET:
        if (m_bTrackTerrain)
            m_pShips->WriteOutTerrain(acText);
        break;
    case CMD_ALIGNT:
        if (m_bTrackTerrain)
            m_pShips->Align(&GetSelf()->m_sState);
        break;
    case CMD_CLEART:
        if (m_bTrackTerrain)
        {
            g_cLog.Printf("Clearing terrain");
            m_pShips->Clear();
        }
        break;
    case CMD_QT:
        if (m_bTrackTerrain)
        {
            CGameShip* pcTerrain = m_pShips->FindTerrain(&GetSelf()->m_sState);
            if (pcTerrain)
            {
                g_cLog.Printf("[%s] queued", pcTerrain->m_szName);
                m_psQueuedState = &pcTerrain->m_sState;
            }
            else
                g_cLog.Printf("No object found");
        }
        break;
    case CMD_ANAME:
        if (m_bTrackTerrain)
            m_pShips->SetName(&GetSelf()->m_sState, acText);
        break;
    case CMD_TURNT:
        if (m_bTrackTerrain)
        {
            g_cLog.Printf("Setting type of terrain to %d", aiArgs[0]);
            m_pShips->SetTurnRate(&GetSelf()->m_sState, aiArgs[0]);
        }
        break;
    case CMD_ASAFE:
        if (m_bTrackTerrain)
        {
            fValue = GetSelf()->m_sState.m_vServerPos.x;
            GetSelf()->m_sState.m_vServerPos.x = afArgs[1];
            m_pShips->AddObjectAt("AoAObjects.odb", acArg0, &GetSelf()->m_sState, 2, true);
            GetSelf()->m_sState.m_vServerPos.x = fValue;
        }
        break;
    case CMD_ATURRET:
        if (m_bTrackTerrain)
        {
            g_cLog.Printf("Loading turret [%s] gun[%d] turn[%d]", acArg0, aiArgs[1], aiArgs[2]);
            CGameShip* pcTurret = m_pShips->AddObjectAt("AoAObjects.odb", "TurretA", &GetSelf()->m_sState, 1, true);
            SetObjectName(pcTurret, acArg0);
            m_pShips->SetTurnRate(&GetSelf()->m_sState, aiArgs[2]);
        }
        break;
    case CMD_AOBJ:
        if (m_bTrackTerrain)
        {
            g_cLog.Printf("Loading terrain object [%s]", acText);
            m_pShips->AddObjectAt("AoAObjects.odb", acText, &GetSelf()->m_sState, 3, true);
        }
        break;
    case CMD_DEATHT:
        if (m_bTrackTerrain)
            m_pShips->SetDeathType(&GetSelf()->m_sState, aiArgs[0]);
        break;
    case CMD_AHEAT:
        if (m_bTrackTerrain)
        {
            fValue = GetSelf()->m_sState.m_vServerPos.x;
            GetSelf()->m_sState.m_vServerPos.x = afArgs[1];
            m_pShips->AddObjectAt("AoAObjects.odb", acArg0, &GetSelf()->m_sState, 4, true);
            GetSelf()->m_sState.m_vServerPos.x = fValue;
        }
        break;
    case CMD_ARAD:
        if (m_bTrackTerrain)
        {
            fValue = GetSelf()->m_sState.m_vServerPos.x;
            GetSelf()->m_sState.m_vServerPos.x = afArgs[1];
            m_pShips->AddObjectAt("AoAObjects.odb", acArg0, &GetSelf()->m_sState, 5, true);
            GetSelf()->m_sState.m_vServerPos.x = fValue;
        }
        break;
    case CMD_RELT:
        g_cLog.Printf("Object released");
        m_psFlight = NULL;
        break;
    case CMD_MUTE:
        if (m_bSoundOn)
        {
            m_bSoundOn = false;
            g_pcSound->SetMuted(true);
        }
        else
        {
            m_bSoundOn = true;
            g_pcSound->SetMuted(false);
        }
        break;
    case CMD_IGNORE:
        if (strlen(acText))
        {
            if (pcShip)
                strcpy(acText, pcShip->m_szName);
            if (m_pcIgnoreList->IsIgnored(acText))
            {
                m_pcIgnoreList->Remove(acText);
                cText.Format("[%s] removed from ignore list", acText);
                ShowSceneMessage(cText.Str());
            }
            else
            {
                m_pcIgnoreList->AddToIgnoreList(acText);
                cText.Format("[%s] added to ignore list", acText);
                ShowSceneMessage(cText.Str());
            }
            m_pcIgnoreList->WriteOutIgnoreList("ignore.txt");
        }
        else
            ShowSceneMessage("Please specify a player to ignore");
        break;
    case CMD_AUTO:
        if (m_pcAllies->FindParams(GetSelf()))
        {
            m_pcAllies->RemoveObject(GetSelf());
            m_bSelfOnAI = false;
        }
        else
        {
            m_pcAllies->ObjectToAI(GetSelf(), NULL, new CRobotAI, "robot_ai.scr", "scripts.aoa");
            m_bSelfOnAI = true;
        }
        break;
    case CMD_SQUADCREATE:
        GetSquadMgr()->CreateSquad(GetSelf()->m_szName, acText, "---");
        break;
    case CMD_SQUADINVITE:
        if (strlen(acText))
        {
            if (pcShip)
                strcpy(acText, pcShip->m_szName);
            if (!GetSelf()->GetPlayer()->m_dwSquad)
            {
                ShowSceneMessage("You are not in a squad");
                g_cLog.Printf("You are not in a squad");
            }
            if (!(GetSelf()->GetPlayer()->m_dwFlags & PLAYER_SQUAD_LEADER))
            {
                ShowSceneMessage("You are not the squad leader");
                g_cLog.Printf("You are not the squad leader");
                break;
            }
            pcSquad = GetSquadMgr()->FindSquadById(GetSelf()->GetPlayer()->m_dwSquad);
            if (!pcSquad)
            {
                g_cLog.Printf("PANIC -- CAOAWorld::ProcessAsCommand SQUADINVITE could not get squad [%ld] for [%s]",
                              GetSelf()->GetPlayer()->m_dwSquad, GetSelf()->m_szName);
                ShowSceneMessage("Squad not in database <panic>");
                g_cLog.Printf("Squad not in database <panic>");
            }
            else
                GetSquadMgr()->InviteToSquad(acText, pcSquad->m_cName.Str());
        }
        else
            ShowSceneMessage("Please specify a player to invite");
        break;
    case CMD_SQUADUNINVITE:
        if (strlen(acText))
        {
            if (pcShip)
                strcpy(acText, pcShip->m_szName);
            if (!GetSelf()->GetPlayer()->m_dwSquad)
            {
                ShowSceneMessage("You are not in a squad");
                g_cLog.Printf("You are not in a squad");
            }
            if (!(GetSelf()->GetPlayer()->m_dwFlags & PLAYER_SQUAD_LEADER))
            {
                ShowSceneMessage("You are not the squad leader");
                g_cLog.Printf("You are not the squad leader");
                break;
            }
            pcSquad = GetSquadMgr()->FindSquadById(GetSelf()->GetPlayer()->m_dwSquad);
            if (!pcSquad)
            {
                g_cLog.Printf("PANIC -- CAOAWorld::ProcessAsCommand SQUADUNINVITE could not get squad [%ld] for [%s]",
                              GetSelf()->GetPlayer()->m_dwSquad, GetSelf()->m_szName);
                ShowSceneMessage("Squad not in database <panic>");
                g_cLog.Printf("Squad not in database <panic>");
            }
            else
                GetSquadMgr()->UnInviteToSquad(acText, pcSquad->m_cName.Str());
        }
        else
            ShowSceneMessage("Please specify a player to Un-invite");
        break;
    case CMD_SQUADDELETE:
    case CMD_SQUADRETIRE:
    case CMD_SQUADDISBAND:
        if (!GetSelf()->GetPlayer()->m_dwSquad)
        {
            ShowSceneMessage("You are not in a squad");
            g_cLog.Printf("You are not in a squad");
        }
        if (!(GetSelf()->GetPlayer()->m_dwFlags & PLAYER_SQUAD_LEADER))
        {
            ShowSceneMessage("You are not the squad leader");
            g_cLog.Printf("You are not the squad leader");
            break;
        }
        pcSquad = GetSquadMgr()->FindSquadById(GetSelf()->GetPlayer()->m_dwSquad);
        if (!pcSquad)
        {
            g_cLog.Printf("PANIC -- CAOAWorld::ProcessAsCommand SQUADDISBAND could not get squad [%ld] for [%s]",
                          GetSelf()->GetPlayer()->m_dwSquad, GetSelf()->m_szName);
            ShowSceneMessage("Squad not in database <panic>");
            g_cLog.Printf("Squad not in database <panic>");
        }
        else
            GetSquadMgr()->RetireSquad(pcSquad->m_cName.Str());
        break;
    case CMD_SQUADPURGE:
        if (!GetSelf()->GetPlayer()->m_dwSquad)
        {
            ShowSceneMessage("You are not in a squad");
            g_cLog.Printf("You are not in a squad");
        }
        if (!(GetSelf()->GetPlayer()->m_dwFlags & PLAYER_SQUAD_LEADER))
        {
            ShowSceneMessage("You are not the squad leader");
            g_cLog.Printf("You are not the squad leader");
            break;
        }
        pcSquad = GetSquadMgr()->FindSquadById(GetSelf()->GetPlayer()->m_dwSquad);
        if (!pcSquad)
        {
            g_cLog.Printf("PANIC -- CAOAWorld::ProcessAsCommand SQUADPURGE could not get squad [%ld] for [%s]",
                          GetSelf()->GetPlayer()->m_dwSquad, GetSelf()->m_szName);
            ShowSceneMessage("Squad not in database <panic>");
            g_cLog.Printf("Squad not in database <panic>");
        }
        else
            GetSquadMgr()->PurgeSquad(pcSquad->m_cName.Str());
        break;
    case CMD_SQUADJOIN:
    case CMD_SQUADACCEPTINVITE:
        if (strlen(acText))
        {
            if (!GetSquadMgr()->m_cInvites.GetCount())
            {
                ShowSceneMessage("You have not been invited to any squads");
                g_cLog.Printf("You have not been invited to any squads");
            }
            else
            {
                for (i = 0; i < (int)GetSquadMgr()->m_cInvites.GetCount(); i++)
                {
                    if (GetSquadMgr()->m_cInvites[i].m_cName.CompareWild(acText, false))
                    {
                        GetSquadMgr()->AcceptInvitation(GetSelf()->m_szName, acText);
                        goto done;
                    }
                }
                cText.Format("You have not been invited to squad [%s]", acText);
                ShowSceneMessage(cText.Str());
                g_cLog.Printf(cText.Str());
            }
        }
        else
            ShowSceneMessage("Please specify a squad to accept invite to");
        break;
    case CMD_SQUADDENYINVITE:
        if (GetSquadMgr()->m_cInvites.GetCount())
        {
            for (i = 0; i < (int)GetSquadMgr()->m_cInvites.GetCount(); i++)
            {
                if (GetSquadMgr()->m_cInvites[i].m_cName.CompareWild(acText, false))
                {
                    GetSquadMgr()->DenyInvite(GetSelf()->m_szName, acText);
                    goto done;
                }
            }
            cText.Format("You have not been invited to squad [%s]", acText);
            ShowSceneMessage(cText.Str());
            g_cLog.Printf(cText.Str());
        }
        else
        {
            ShowSceneMessage("You have not been invited to any squads");
            g_cLog.Printf("You have not been invited to any squads");
        }
        break;
    case CMD_SQUADDENYALLINVITES:
        GetSquadMgr()->DenyAllInvites(GetSelf()->m_szName);
        break;
    case CMD_SQUADUNDENYALLINVITES:
        GetSquadMgr()->UndenyAllInvites(GetSelf()->m_szName);
        break;
    case CMD_SQUADDENYSOLICITATION:
        if (strlen(acText))
        {
            if (pcShip)
                strcpy(acText, pcShip->m_szName);
            if (!(GetSelf()->GetPlayer()->m_dwFlags & PLAYER_SQUAD_LEADER))
            {
                ShowSceneMessage("You are not the squad leader");
                g_cLog.Printf("You are not the squad leader");
            }
            else
            {
                if (!GetSquadMgr()->m_cSolicits.GetCount())
                {
                    ShowSceneMessage("Your squad has not been solicted by any players");
                    g_cLog.Printf("Your squad has not been solicted by any players");
                    break;
                }
                pcSquad = GetSquadMgr()->FindSquadById(GetSelf()->GetPlayer()->m_dwSquad);
                if (!pcSquad)
                    g_cLog.Printf("PANIC -- 4 CAOAWorld::ProcessAsCommand could not get squad [%ld] for [%s]",
                                  GetSelf()->GetPlayer()->m_dwSquad, GetSelf()->m_szName);
                else
                {
                    for (i = 0; i < (int)GetSquadMgr()->m_cSolicits.GetCount(); i++)
                    {
                        if (GetSquadMgr()->m_cSolicits[i].m_cName.CompareWild(acText, false))
                        {
                            GetSquadMgr()->DenySolicitation(acText, pcSquad->m_cName.Str());
                            goto done;
                        }
                    }
                }
                cText.Format("You have not been solicited by %s", acText);
                ShowSceneMessage(cText.Str());
                g_cLog.Printf(cText.Str());
            }
        }
        else
            ShowSceneMessage("Please specify the player who's solicitation you wish to deny");
        break;
    case CMD_SQUADDENYALLSOLICITATIONS:
        if (!GetSelf()->GetPlayer()->m_dwSquad)
        {
            ShowSceneMessage("You are not in a squad");
            g_cLog.Printf("You are not in a squad");
        }
        if (!(GetSelf()->GetPlayer()->m_dwFlags & PLAYER_SQUAD_LEADER))
        {
            ShowSceneMessage("You are not the squad leader");
            g_cLog.Printf("You are not the squad leader");
            break;
        }
        pcSquad = GetSquadMgr()->FindSquadById(GetSelf()->GetPlayer()->m_dwSquad);
        if (!pcSquad)
        {
            g_cLog.Printf("PANIC -- 5 CAOAWorld::ProcessAsCommand could not get squad [%ld] for [%s]",
                          GetSelf()->GetPlayer()->m_dwSquad, GetSelf()->m_szName);
        }
        else
            GetSquadMgr()->DenyAllSolicitations(pcSquad->m_cName.Str());
        break;
    case CMD_SQUADUNDENYALLSOLICITATIONS:
        if (!GetSelf()->GetPlayer()->m_dwSquad)
        {
            ShowSceneMessage("You are not in a squad");
            g_cLog.Printf("You are not in a squad");
        }
        if (!(GetSelf()->GetPlayer()->m_dwFlags & PLAYER_SQUAD_LEADER))
        {
            ShowSceneMessage("You are not the squad leader");
            g_cLog.Printf("You are not the squad leader");
            break;
        }
        pcSquad = GetSquadMgr()->FindSquadById(GetSelf()->GetPlayer()->m_dwSquad);
        if (!pcSquad)
        {
            g_cLog.Printf("PANIC -- 2 CAOAWorld::ProcessAsCommand could not get squad [%ld] for [%s]",
                          GetSelf()->GetPlayer()->m_dwSquad, GetSelf()->m_szName);
        }
        else
            GetSquadMgr()->UndenyAllSolicitations(pcSquad->m_cName.Str());
        break;
    case CMD_SQUADSETLEADER:
        if (strlen(acText))
        {
            if (pcShip)
                strcpy(acText, pcShip->m_szName);
            if (!GetSelf()->GetPlayer()->m_dwSquad)
            {
                ShowSceneMessage("You are not in a squad");
                g_cLog.Printf("You are not in a squad");
            }
            if (!(GetSelf()->GetPlayer()->m_dwFlags & PLAYER_SQUAD_LEADER))
            {
                ShowSceneMessage("You are not the squad leader");
                g_cLog.Printf("You are not the squad leader");
                break;
            }
            pcSquad = GetSquadMgr()->FindSquadById(GetSelf()->GetPlayer()->m_dwSquad);
            if (!pcSquad)
            {
                g_cLog.Printf("PANIC -- 2 CAOAWorld::ProcessAsCommand could not get squad [%ld] for [%s]",
                              GetSelf()->GetPlayer()->m_dwSquad, GetSelf()->m_szName);
            }
            else
                GetSquadMgr()->SetSquadLeader(acText, pcSquad->m_cName.Str());
        }
        else
            ShowSceneMessage("Please specify a player to be the new leader");
        break;
    case CMD_SQUADLEAVE:
        if (!GetSelf()->GetPlayer()->m_dwSquad)
        {
            ShowSceneMessage("You are not in a squad");
            g_cLog.Printf("You are not in a squad");
            break;
        }
        pcSquad = GetSquadMgr()->FindSquadById(GetSelf()->GetPlayer()->m_dwSquad);
        if (!pcSquad)
        {
            g_cLog.Printf("PANIC -- 2 CAOAWorld::ProcessAsCommand could not get squad [%ld] for [%s]",
                          GetSelf()->GetPlayer()->m_dwSquad, GetSelf()->m_szName);
        }
        else
            GetSquadMgr()->LeaveSquad(GetSelf()->m_szName, pcSquad->m_cName.Str());
        break;
    case CMD_SQUADKICK:
        if (strlen(acText))
        {
            if (pcShip)
                strcpy(acText, pcShip->m_szName);
            if (!GetSelf()->GetPlayer()->m_dwSquad)
            {
                ShowSceneMessage("You are not in a squad");
                g_cLog.Printf("You are not in a squad");
            }
            if (!(GetSelf()->GetPlayer()->m_dwFlags & PLAYER_SQUAD_LEADER))
            {
                ShowSceneMessage("You are not the squad leader");
                g_cLog.Printf("You are not the squad leader");
                break;
            }
            pcSquad = GetSquadMgr()->FindSquadById(GetSelf()->GetPlayer()->m_dwSquad);
            if (!pcSquad)
            {
                g_cLog.Printf("PANIC -- 3 CAOAWorld::ProcessAsCommand could not get squad [%ld] for [%s]",
                              GetSelf()->GetPlayer()->m_dwSquad, GetSelf()->m_szName);
            }
            else
                GetSquadMgr()->ExpelMember(acText, pcSquad->m_cName.Str());
        }
        else
            ShowSceneMessage("Please specifiy a player to kick");
        break;
    case CMD_SQUADACCEPTSOLICIT:
        if (strlen(acText))
        {
            if (pcShip)
                strcpy(acText, pcShip->m_szName);
            if (!GetSelf()->GetPlayer()->m_dwSquad)
            {
                ShowSceneMessage("You are not in a squad");
                g_cLog.Printf("You are not in a squad");
            }
            if (!(GetSelf()->GetPlayer()->m_dwFlags & PLAYER_SQUAD_LEADER))
            {
                ShowSceneMessage("You are not the squad leader");
                g_cLog.Printf("You are not the squad leader");
            }
            else
            {
                pcSquad = GetSquadMgr()->FindSquadById(GetSelf()->GetPlayer()->m_dwSquad);
                if (!pcSquad)
                {
                    g_cLog.Printf("PANIC -- 4 CAOAWorld::ProcessAsCommand could not get squad [%ld] for [%s]",
                                  GetSelf()->GetPlayer()->m_dwSquad, GetSelf()->m_szName);
                }
                else
                    GetSquadMgr()->AcceptSolicitation(acText, pcSquad->m_cName.Str());
            }
        }
        else
            ShowSceneMessage("Please specifiy a player to accept");
        break;
    case CMD_SQUADSOLICITINVITE:
        if (strlen(acText))
        {
            GetSquadMgr()->SolicitInvitation(GetSelf()->m_szName, acText);
        }
        else
            ShowSceneMessage("Please specifiy a squad to solicit");
        break;
    case CMD_SQUADUNSOLICITINVITE:
        if (strlen(acText))
        {
            GetSquadMgr()->UnSolicitInvitation(GetSelf()->m_szName, acText);
        }
        else
            ShowSceneMessage("Please specifiy a squad to un-solicit");
        break;
    case CMD_WAYPOINT:
        pFile = fopen("arena1_waypoints.txt", "a");
        if (pFile)
        {
            fprintf(pFile, "%s %f %f %f\n", acText, GetSelf()->m_sState.m_vPos.x, GetSelf()->m_sState.m_vPos.y,
                    GetSelf()->m_sState.m_vPos.z);
            fclose(pFile);
        }
        break;
    case CMD_MSET:
        i = atoi(acArg0);
        g_cLog.Printf("going to try and give %d %s's to myself", i, acText);
        LoadObjectMissiles(GetSelf(), acText, i);
        break;
    case CMD_MOOD:
        i = atoi(acText);
        g_cLog.Printf("Setting mood [%d]", i);
        g_pcScene->SetMusicMood(i);
        break;
    case CMD_MUSICVOL:
        i = atoi(acText);
        g_cLog.Printf("Setting music volume [%d]", i);
        g_pcSound->SetVolume(0x38, i);
        break;
    case CMD_LOCALAI:
        AddAI(acText, GetSelf()->m_sState.m_vPos.x, GetSelf()->m_sState.m_vPos.y,
              GetSelf()->m_sState.m_vPos.z + 1000.0f, NULL);
        break;
    case CMD_NOMOVE:
        if (GetSelf()->m_bImmobile)
        {
            GetSelf()->m_bImmobile = false;
            ShowSceneMessage("you are no longer immobile");
        }
        else
        {
            GetSelf()->m_bImmobile = true;
            ShowSceneMessage("you are immobile");
        }
        break;
    case CMD_MOTD:
        if ((int)g_pcComm->m_pcMsgQueue->m_dwTotal > 0)
        {
            sprintf(acArg0, "%d of %d messages received", g_pcComm->m_pcMsgQueue->m_cMessages.GetCount(),
                    g_pcComm->m_pcMsgQueue->m_dwTotal);
            ShowSceneMessage(acArg0);
            for (i = 0; i < (int)g_pcComm->GetMsgQueue()->m_cMessages.GetCount(); i++)
            {
                CTargetFilter cFilter;
                cFilter.SetSystem(true);
                g_pcScene->MessageFrom(0, &cFilter, g_pcComm->GetMsgQueue()->GetMessage(i).Str());
            }
        }
        else
        {
            CTargetFilter cFilter;
            cFilter.SetSystem(true);
            g_pcScene->MessageFrom(0, &cFilter, "no messages");
        }
        break;
    case CMD_OBJAT:
        {
            SLoadObject sObject;
            memset(&sObject, 0, sizeof(sObject));
            strcpy(sObject.m_szVesselName, acArg1);
            strcpy(sObject.m_szDataBaseName, "AoAObjects.odb");
            strcpy(sObject.m_szName, "TurretTest");
            sObject.m_fX = GetSelf()->m_sState.m_vPos.x;
            sObject.m_fY = GetSelf()->m_sState.m_vPos.y;
            sObject.m_fZ = GetSelf()->m_sState.m_vPos.z + 2000.0f;
            LoadObject(&sObject);
        }
        break;
    case CMD_GETMOTDLIST:
        g_pcComm->SendGetMOTDList();
        break;
    case CMD_DELETEMOTD:
        i = atoi(acText);
        if (i)
            g_pcComm->SendDeleteMOTD(i);
        else
            ShowSceneMessage("Invalid MOTD Index");
        break;
    case CMD_ADDMOTD:
        g_pcComm->SendAddMOTD(acText);
        break;
    case CMD_RENUMBERMOTD:
        g_pcComm->SendRenumberMOTD();
        break;
    case CMD_SHOTTRACK:
        if (pcShip)
        {
            m_pcWatchShip = pcShip;
            m_lSelfShots = 0;
            m_lWatchShots = 0;
            cText.Format("Shot tracking [%s]", pcShip->m_szName);
            ShowSceneMessage(cText.Str());
        }
        else
        {
            m_pcWatchShip = NULL;
            ShowSceneMessage("Shot track disabled");
        }
        break;
    case CMD_SQUADLIST:
        if (strlen(acText))
        {
            GetSquadMgr()->RequestSquadList(acText);
        }
        else
            ShowSceneMessage("Please specifiy a squad to list");
        break;
    case CMD_LOCALSTAT:
        if (pcShip)
        {
            cText.Format("{L} %s: 0x%08X [x%.1f 0x%08X]", pcShip->m_szName, pcShip->GetNetId(),
                         pcShip->m_sState.m_vPos.x, *(DWORD*)&pcShip->m_sState.m_vPos.x);
            ShowSceneMessage(cText.Str());
        }
        break;
    case CMD_MP3:
        g_pcSound->InputOpen(acText);
        g_pcSound->XaudioPlayer::Play();
        break;
    case CMD_CLIP:
        if (GetSelf()->m_bClipping)
        {
            GetSelf()->m_bClipping = false;
            ShowSceneMessage("you are no longer clipping");
        }
        else
        {
            GetSelf()->m_bClipping = true;
            ShowSceneMessage("you are clipping");
        }
        break;
    case CMD_DOCK:
        if (GetSelf()->m_bDocked)
            ShowSceneMessage("You are already docked");
        else
        {
            fValue = 0.0f;
            CGameShip* pcDock = NULL;
            for (i = 0; i < GetShipCount(); i++)
            {
                if ((m_acShips[i].m_iTerrainType == TERRAIN_DOCK || m_acShips[i].m_iTerrainType == TERRAIN_CUBE) && m_acShips[i].m_iDormant == -1 &&
                    m_acShips[i].m_pLabel && (fValue == 0.0f || m_acShips[i].m_pLabel->m_fDist < fValue))
                {
                    fValue = m_acShips[i].m_pLabel->m_fDist;
                    pcDock = &m_acShips[i];
                }
            }
            if (pcDock)
                g_pcScene->SetPilotTarget(pcDock);
        }
        break;
    case CMD_SCENE:
        cText.Format("[%d] objects", GetShipCount());
        ShowSceneMessage(cText);
        break;
    case CMD_MDOCK:
        pFile = fopen("docks.dat", "a");
        if (pFile)
        {
            fprintf(pFile, "{ %.0f, %.0f, %.0f, %ff, %ff, %ff, %ff, %ff, %ff, \"%s\" },\n",
                    GetSelf()->m_sState.m_vPos.x, GetSelf()->m_sState.m_vPos.y,
                    GetSelf()->m_sState.m_vPos.z, GetSelf()->m_sState.m_vDir.x,
                    GetSelf()->m_sState.m_vDir.y, GetSelf()->m_sState.m_vDir.z, GetSelf()->m_sState.m_vRight.x,
                    GetSelf()->m_sState.m_vRight.y, GetSelf()->m_sState.m_vRight.z, acText);
            fclose(pFile);
        }
        else
            g_cLog.Printf("Could not open the dock file");
        break;
    case CMD_MWARP:
        pFile = fopen("warps.dat", "a");
        if (pFile)
        {
            fprintf(pFile, "{ %.0f, %.0f, %.0f, %.0f, %.0f, %.0f, \"%s\" },\n", m_fMarkX, m_fMarkY, m_fMarkZ,
                    GetSelf()->m_sState.m_vPos.x, GetSelf()->m_sState.m_vPos.y,
                    GetSelf()->m_sState.m_vPos.z, acText);
            fclose(pFile);
        }
        else
            g_cLog.Printf("Could not open the warps file");
        break;
    case CMD_MTRAN:
        pFile = fopen("trans.dat", "a");
        if (pFile)
        {
            fprintf(pFile, "{ %.0f, %.0f, %.0f, \"%s\" },\n", GetSelf()->m_sState.m_vPos.x, GetSelf()->m_sState.m_vPos.y,
                    GetSelf()->m_sState.m_vPos.z, acText);
            fclose(pFile);
        }
        else
            g_cLog.Printf("Could not open the dock file");
        break;
    case CMD_DMARK:
        m_fMarkX = GetSelf()->m_sState.m_vPos.x;
        m_fMarkY = GetSelf()->m_sState.m_vPos.y;
        m_fMarkZ = GetSelf()->m_sState.m_vPos.z;
        ShowSceneMessage("Mark Dropped");
        break;
    case CMD_NAV:
        AddTargetOnlyObject("Buoy", acText, GetSelf()->m_sState.m_vPos.x, GetSelf()->m_sState.m_vPos.y,
                            GetSelf()->m_sState.m_vPos.z);
        break;
    case CMD_NEXT:
        m_pcArena->TargetNextTableShip();
        break;
    case CMD_TESTSQUADS:
        (new CTestSquads)->Run();
        break;
    case CMD_NEWSCENE:
        SwitchToNewScene("test");
        break;
    case CMD_GETROSTER:
        g_pcComm->SetSquad(aiArgs[1]);
        break;
    case CMD_MISSIONJOIN:
        for (i = 0; i < (int)m_cMissions.m_uCount; i++)
        {
            for (iFound = 0; iFound < (int)m_cMissions.m_pList[i]->m_cGroups.GetCount(); iFound++)
            {
                if (m_cMissions.m_pList[i]->m_cGroups[iFound].m_cName.Compare(acText, true))
                {
                    g_cLog.Printf("JOINMISSION- joining group [%s]", acText);
                    LoadMissionGroupPlayerMembers(GetSelf(), m_cMissions.m_pList[i], &m_cMissions.m_pList[i]->m_cGroups[iFound]);
                    i = m_cMissions.m_uCount;
                    break;
                }
            }
        }
        break;
    case CMD_MISSIONLIST:
        {
            CTargetFilter cFilter;
            cFilter.SetAll(true);
            g_pcScene->MessageFrom(0, &cFilter, m_pcMissions->GetNameList());
        }
        break;
    case CMD_MISSIONLOAD:
        g_cLog.Printf("%s", m_bServer ? "true" : "false");
        if (m_bOffline)
            LoadMission(acText, 0);
        else
            g_pcComm->SendRemoteCommand(acLine + 1, m_szRemotePassword, 0);
        break;
    }
done:;
}

// FUNCTION: AOA_2_8_0 0x4aedf0
// ?UpdateTerrain@CAOAWorld@@QAEXXZ
void CAOAWorld::UpdateTerrain()
{
    if (!m_bTrackTerrain)
        return;
    if (m_pShips->FindTerrain(&GetSelf()->m_sState) == m_pcTerrain)
        return;
    m_pcTerrain = m_pShips->FindTerrain(&GetSelf()->m_sState);
    if (m_pcTerrain)
        g_cLog.Printf("Selected new: [%s]", m_pcTerrain->m_szName);
    else
        g_cLog.Printf("No terrain selected");
}

// FUNCTION: AOA_2_8_0 0x4aee60
// ?NotifyTracker@CAOAWorld@@QAEXK@Z
void CAOAWorld::NotifyTracker(DWORD dwArg)
{
    if (m_pcTracker)
        m_pcTracker->Notify(GetSelf(), (CGameShip*)dwArg, 0.0f);
}

// FUNCTION: AOA_2_8_0 0x4aee90
// ?Update@CAOAWorld@@QAEXXZ
void CAOAWorld::Update()
{
    if (m_pcTracker)
        m_pcTracker->Update();
    CGameShip* pcTarget = g_pcScene->m_pcPilot->m_pTarget;
    if (pcTarget && pcTarget->m_iTerrainType == 11)
        g_pcScene->SetPilotRange(10.0f);
    bool bDocked = GetSelf()->m_bDocked;
    if (bDocked && !pcTarget)
    {
        // the body of UnDockObject, repeated here
        CGameShip* pcObj = GetSelf();
        if (!pcObj)
            g_cLog.Printf("WARNING CAOAWorld::UnDockObject NULL pcObj");
        else if (pcObj->m_bDocked)
            pcObj->m_bDocked = false;
        ShowSceneMessage("Undocked shields re-energized");
        return;
    }
    if (pcTarget && pcTarget->m_pLabel && pcTarget->m_pLabel->m_fDist < 1500.0f &&
        pcTarget->m_iTerrainType == 11 && !bDocked)
    {
        if (GetSelf()->m_sState.m_fSpeed > 1000.0f)
        {
            ShowSceneMessage("You are travelling to fast to dock");
            return;
        }
        DockObject(GetSelf(), pcTarget);
        ShowSceneMessage("Docked, You may change ships without penalty");
        GetSelf()->m_bRefitted = false;
        g_pcSound->PlayBuffer(0x36, 0);
        return;
    }
    if (pcTarget && pcTarget->m_pLabel && pcTarget->m_pLabel->m_fDist < 1500.0f &&
        pcTarget->m_iTerrainType == 12 && !bDocked)
    {
        g_pcComm->SendQuitToStation(GetSelf(), pcTarget->m_szName);
        return;
    }
    for (unsigned short i = 0; i < m_usMaxObjects; i++)
    {
        if (m_acShips[i].m_iTerrainType == 11 && m_acShips[i].m_pLabel &&
            m_acShips[i].m_pLabel->m_fDist < m_fNearRange && m_acShips[i].m_iDormant == -1)
        {
            if (!m_acShips[i].m_bNearNotified)
            {
                ShowSceneMessage("Near Dock, command: /dock to resupply");
                m_acShips[i].m_bNearNotified = true;
            }
        }
        else if (m_acShips[i].m_iTerrainType == 12 && m_acShips[i].m_pLabel &&
                 m_acShips[i].m_pLabel->m_fDist < m_fNearRange && m_acShips[i].m_iDormant == -1)
        {
            if (!m_acShips[i].m_bNearNotified)
            {
                ShowSceneMessage("Near Resupply Center, command: /dock to Enter Station");
                m_acShips[i].m_bNearNotified = true;
            }
        }
        else
            m_acShips[i].m_bNearNotified = false;
    }
}

// FUNCTION: AOA_2_8_0 0x4af0e0
// ?SetObjectTeam@CAOAWorld@@QAEXPAVCGameShip@@PBDK@Z
void CAOAWorld::SetObjectTeam(CGameShip* pcShip, const char* pcTeam, DWORD dwTag)
{
    if (pcShip && pcTeam)
    {
        SObjectTeam sRequest;
        sRequest.SetObject(pcShip->m_dwNetId);
        sRequest.SetTeam(pcTeam, dwTag);
        sRequest.m_bEnabled = true;
        ObjectToTeam(&sRequest);
    }
}

// FUNCTION: AOA_2_8_0 0x4af150
// ?SetObjectTeam@CAOAWorld@@QAEXPAVCGameShip@@PBUSTeamName@@@Z
void CAOAWorld::SetObjectTeam(CGameShip* pcShip, const STeamName* pTeam)
{
    if (pcShip && pTeam)
    {
        SObjectTeam sRequest;
        sRequest.m_dwObjectId = pcShip->m_dwNetId;
        sRequest.SetTeam(pTeam->m_szName, pTeam->m_dwTag);
        sRequest.m_bEnabled = true;
        ObjectToTeam(&sRequest);
    }
}

// FUNCTION: AOA_2_8_0 0x4af1c0
// ?ObjectToTeam@CAOAWorld@@QAEXPAUSObjectTeam@@@Z
void CAOAWorld::ObjectToTeam(SObjectTeam* pRequest)
{
    DWORD dwId = pRequest->m_dwObjectId;
    CGameShip* pcObj = NULL;
    pRequest->m_bFound = false;
    if (dwId)
    {
        if (dwId & 0x80000000)
        {
            for (DWORD i = 0; i < m_ucMaxPlayers; i++)
                if (m_acSelf[i].m_dwNetId == dwId)
                {
                    pcObj = &m_acSelf[i];
                    break;
                }
        }
        else if (dwId & 0x40000000)
        {
            for (DWORD i = 0; i < m_usMaxObjects; i++)
                if (m_acShips[i].m_dwNetId == dwId)
                {
                    pcObj = &m_acShips[i];
                    break;
                }
        }
        else if (dwId & 0x20000000)
        {
            for (pcObj = m_pShips->m_pFirst; pcObj; pcObj = pcObj->m_pNext)
                if (pcObj->m_dwNetId == dwId)
                    break;
        }
        else if (dwId & 0x10000000)
        {
            for (DWORD i = 0; i < m_cTableShips.m_uCount; i++)
                if (m_cTableShips.m_pacList[i]->m_dwNetId == dwId)
                {
                    pcObj = m_cTableShips.m_pacList[i];
                    break;
                }
        }
    }
    if (!pcObj)
    {
        g_cLog.Printf("WARNING ::ObjectToTeam Did not match tag 0x%08X", dwId);
        return;
    }

    CTeam* pcTeam = m_pcteamHdlr->FindByTag(pRequest->m_dwTeamTag);
    pcObj->SetEnabled(pRequest->m_bEnabled != false);
    if (pcObj->m_pTeam && pcTeam == pcObj->m_pTeam)
        return;
    FindNewTeamLeader(pcObj->m_pTeam, pcObj);
    m_pcteamHdlr->Remove(pcObj);
    if (IsSelfShip(pcObj))
        m_pcGameRules->Remove(pcObj);
    if (!pcTeam)
    {
        pcTeam = m_pcteamHdlr->Create(pRequest->m_szTeam, pRequest->m_dwTeamTag);
        m_pcteamHdlr->ObjectToTeam(pcObj, pcTeam);
        FindNewTeamLeader(pcObj->m_pTeam, NULL);
    }
    else
    {
        m_pcteamHdlr->ObjectToTeam(pcObj, pcTeam);
        if (!pcTeam->m_pcOwner)
            FindNewTeamLeader(pcObj->m_pTeam, NULL);
    }
    if (m_pcGameRules->m_bActive && m_pcGameRules->HasTeam(pcTeam))
    {
        const bool& rbSelf = (pcObj->m_dwNetId & NETID_SELF) ? true : false;
        if (rbSelf)
            m_pcGameRules->AddToTeam(pcTeam, pcObj);
    }
    pcObj->SetModeByTeam(GetSelf()->m_pTeam);
    if (m_bServer)
        m_pShips->UpdateTurretGroups();
    if (pcObj == GetSelf())
        SetAllAttitudesByTeam(pcObj->m_pTeam);
}

#pragma auto_inline(off)
// FUNCTION: AOA_2_8_0 0x4af420
// ?IsSelfShip@CAOAWorld@@QAE_NPAVCGameShip@@@Z
bool CAOAWorld::IsSelfShip(CGameShip* pcShip)
{
    if (!pcShip)
        return false;
    return (pcShip->m_dwNetId & 0x80000000) ? true : false;
}

#pragma auto_inline(on)

// FUNCTION: AOA_2_8_0 0x4af440
// ?SetObjectToBotTeam@CAOAWorld@@QAEXPAVCGameShip@@@Z
void CAOAWorld::SetObjectToBotTeam(CGameShip* pcShip)
{
    const CTeam* pTeam = m_pcteamHdlr->Find("bot");
    SObjectTeam sRequest;
    sRequest.m_dwObjectId = pcShip->m_dwNetId;
    strcpy(sRequest.m_szTeam, "bot");
    sRequest.m_bEnabled = true;
    if (!pTeam)
        sRequest.m_dwTeamTag = 0;
    else
        sRequest.m_dwTeamTag = pTeam->m_dwTag;
    ObjectToTeam(&sRequest);
}

// FUNCTION: AOA_2_8_0 0x4af4c0
// ?SetAllAttitudesByTeam@CAOAWorld@@QAEXPAVCTeam@@@Z
void CAOAWorld::SetAllAttitudesByTeam(CTeam* pcTeam)
{
    if (!pcTeam)
    {
        g_cLog.Printf("WARNING CAOAWorld::SetAllAttitudesByTeam T NULL");
        return;
    }
    unsigned int i;
    for (i = 1; i < m_ucMaxPlayers; i++)
    {
        if (m_acSelf[i].m_bActive)
            m_acSelf[i].SetModeByTeam(pcTeam);
    }
    for (i = 0; i < m_usMaxObjects; i++)
    {
        CGameShip* pcShip = &m_acShips[i];
        if (pcShip->m_bActive && pcShip->m_bFollowsTeam)
        {
            if ((!m_pcAllies->FindParams(pcShip) || pcShip->m_iTerrainType == 1) &&
                pcShip->m_iTerrainType != 6)
                pcShip->SetModeByTeam(pcTeam);
        }
    }
}

// FUNCTION: AOA_2_8_0 0x4af590
// ?OnEnterSafeZone@CAOAWorld@@QAEXPAVCPlayer@@@Z
void CAOAWorld::OnEnterSafeZone(CPlayer* pcSelf)
{
    for (unsigned short i = 0; i < m_usMaxObjects; i++)
    {
        CGameShip* pcShip = GetShip(i);
        if (pcShip->m_pcOwner == pcSelf && pcShip->m_bKeepInSafeZone == false)
        {
            pcShip->m_bDead = true;
            if (m_bServer)
            {
                for (BYTE j = 1; j < m_ucMaxPlayers; j++)
                {
                    g_pcComm->SendRemoveObject(j, i);
                }
            }
            else
            {
                g_pcComm->SendShipKilled(0, pcShip);
            }
        }
    }
}

// FUNCTION: AOA_2_8_0 0x4af660
// ?ProcessHitFlag@CAOAWorld@@QAEXPAUSHitFlag@@@Z
void CAOAWorld::ProcessHitFlag(SHitFlag* psHit)
{
    CGameShip* pcFlag = FindObject(psHit->m_dwFlag);
    CGameShip* pcHolder = FindObject(psHit->m_dwHolder);
    if (!pcFlag)
    {
        g_cLog.Printf("CAOAWorld::ProcessHitFlag O Null");
        return;
    }
    if (!pcHolder)
    {
        g_cLog.Printf("CAOAWorld::ProcessHitFlag H Null");
        return;
    }
    CStr cText;
    long lTime;
    switch (pcFlag->m_iTerrainType)
    {
    case 9:
        if (g_pcSound->IsAudible(0x2e, &GetSelf()->m_sState, &pcFlag->m_sState))
            g_pcSound->Play(0x2e, 0, 1);
        if (psHit->m_bSameTeam)
        {
            cText.Format("Flag [%s] Picked up by your team [%s]", pcFlag->m_szName, pcHolder->m_szName);
            pcFlag->SetWindowMode(1);
            ShowSceneMessage(cText.Str());
        }
        else
            pcFlag->SetWindowMode(2);
        pcHolder->m_pcFlag = pcFlag;
        lTime = m_lCarryFlagTime;
        pcHolder->m_iCarryTime = lTime;
        break;
    case 10:
        if (g_pcSound->IsAudible(0x2e, &m_acSelf[0].m_sState, &pcFlag->m_sState))
            g_pcSound->Play(0x2e, 0, 1);
        if (pcFlag->GetTeam() != pcHolder->GetTeam())
        {
            cText.Format("[%s] Picked up by [%s]", pcFlag->m_szName, pcHolder->m_szName);
            ShowSceneMessage(cText.Str());
            pcHolder->m_pcFlag = pcFlag;
            if (pcFlag->GetTeam() == m_apcFlags[1]->m_pTeam)
                m_apcFlagCarriers[1] = pcHolder;
            else if (pcFlag == m_apcFlags[0])
                m_apcFlagCarriers[0] = pcHolder;
        }
        else
        {
            cText.Format("[%s] has been reset", pcFlag->m_szName);
            ShowSceneMessage(cText.Str());
        }
        break;
    default:
        if (g_pcSound->IsAudible(0x2a, &GetSelf()->m_sState, &pcFlag->m_sState))
            g_pcSound->Play(0x2a, 0, 1);
        if (psHit->m_bSameTeam)
        {
            cText.Format("Flag [%s] has been claimed by your team [%s]", pcFlag->m_szName, pcHolder->m_szName);
            pcFlag->SetWindowMode(1);
            ShowSceneMessage(cText.Str());
        }
        else
            pcFlag->SetWindowMode(2);
        break;
    }
}

// FUNCTION: AOA_2_8_0 0x4afb60
// ?CheckSelfNear@CAOAWorld@@QAEXXZ
void CAOAWorld::CheckSelfNear()
{
    if (m_bServer)
        return;
    GetSelf()->m_bSelfNear = false;
    for (BYTE i = 0; i < m_ucMaxPlayers; i++)
    {
        if (m_acSelf[i].m_bActive &&
            GetSelf()->m_sState.DistanceTo(&m_acSelf[i].m_sState) < m_fSelfNearRange)
        {
            GetSelf()->m_bSelfNear = true;
            return;
        }
    }
}

// FUNCTION: AOA_2_8_0 0x4afbf0
// ?ToggleInvulnerable@CAOAWorld@@QAEXXZ
void CAOAWorld::ToggleInvulnerable()
{
    if (GetSelf()->m_bInvulnerable)
    {
        GetSelf()->m_bInvulnerable = false;
        ShowSceneMessage("you are no longer invulnerable");
    }
    else
    {
        GetSelf()->m_bInvulnerable = true;
        ShowSceneMessage("you are invulnerable");
    }
}

// FUNCTION: AOA_2_8_0 0x4afc30
// ?PlayLockWarning@CAOAWorld@@QAEHXZ
int CAOAWorld::PlayLockWarning()
{
    int iCount = 0;
    float fNearest = 2e9f;
    for (unsigned short i = 0; i < m_usMaxObjects; i++)
    {
        CGameShip* pcShip = &m_acShips[i];
        if (pcShip->m_bActive && pcShip->m_bMissile && pcShip->m_pcTargetShip == GetSelf())
        {
            iCount++;
            float fDist = (float)sqrt((pcShip->m_sState.m_vPos.x - GetSelf()->m_sState.m_vPos.x) * (pcShip->m_sState.m_vPos.x - GetSelf()->m_sState.m_vPos.x) +
                                       (pcShip->m_sState.m_vPos.y - GetSelf()->m_sState.m_vPos.y) * (pcShip->m_sState.m_vPos.y - GetSelf()->m_sState.m_vPos.y) +
                                       (pcShip->m_sState.m_vPos.z - GetSelf()->m_sState.m_vPos.z) * (pcShip->m_sState.m_vPos.z - GetSelf()->m_sState.m_vPos.z));
            if (fDist < fNearest)
                fNearest = fDist;
        }
    }
    if (iCount != 0)
    {
        g_pcSound->Play(3, 0, 1);
        float fDelay = fNearest * 0.04f;
        if (fDelay < 100.0f)
            fDelay = 100.0f;
        else if (fDelay > 1000.0f)
            fDelay = 1000.0f;
        return (int)fDelay;
    }
    return 500;
}

// FUNCTION: AOA_2_8_0 0x4afd40
// ?ProcessEnterPrivMode@CAOAWorld@@QAEXPAUSEnterPrivMode@@@Z
void CAOAWorld::ProcessEnterPrivMode(SEnterPrivMode* psEnter)
{
    if (!psEnter)
    {
        g_cLog.Printf("WARNING CAOAWorld::ProcessEnterPrivMode null psEnter");
        return;
    }
    DWORD dwId = psEnter->m_dwObjectId;
    if (dwId && (dwId & 0x80000000))
    {
        CPlayer* pcSelf = FindSelf(dwId);
        if (pcSelf)
            pcSelf->m_bPrivMode = true;
    }
}

// FUNCTION: AOA_2_8_0 0x4afdc0
// ?ProcessExitPrivMode@CAOAWorld@@QAEXPAUSExitPrivMode@@@Z
void CAOAWorld::ProcessExitPrivMode(SExitPrivMode* psExit)
{
    if (!psExit)
    {
        g_cLog.Printf("WARNING CAOAWorld::ProcessEnterPrivMode null psExit");
        return;
    }
    DWORD dwId = psExit->m_dwObjectId;
    if (dwId && (dwId & 0x80000000))
    {
        CPlayer* pcSelf = FindSelf(dwId);
        if (pcSelf)
            pcSelf->m_bPrivMode = false;
    }
}

// FUNCTION: AOA_2_8_0 0x4afe40
// ?PickStartPos@CAOAWorld@@QAEXPAVCGameShip@@@Z
void CAOAWorld::PickStartPos(CGameShip* pcShip)
{
    bool bTaken;
    do
    {
        bTaken = false;
        pcShip->m_iCarryTime = 2000;
        pcShip->GetState()->SetPos(g_pcRandom->RandRange(-m_fStartRange, m_fStartRange) + m_vStart.x,
                                   g_pcRandom->RandRange(-m_fStartRange, m_fStartRange) + m_vStart.y,
                                   g_pcRandom->RandRange(-m_fStartRange, m_fStartRange) + m_vStart.z);
        for (CGameShip* pcOther = m_pShips->m_pFirst; pcOther; pcOther = pcOther->GetNext())
        {
            if (pcOther->GetLabel())
            {
                float fRadius = pcOther->GetLabel()->m_fRadius;
                if (pcShip->GetState()->DistanceTo(pcOther->GetState()) < fRadius * 1.5f)
                {
                    bTaken = true;
                    break;
                }
            }
        }
    } while (bTaken);
}

// FUNCTION: AOA_2_8_0 0x4b0010
// ?ProcessTransferFlag@CAOAWorld@@QAEXPAUSTransferFlag@@@Z
void CAOAWorld::ProcessTransferFlag(STransferFlag* psTransfer)
{
    CGameShip* pcFlag = FindShipByNetId(psTransfer->m_dwFlag);
    CGameShip* pcHolder = FindShipByNetId(psTransfer->m_dwHolder);
    if (!pcFlag)
    {
        g_cLog.Printf("CAOAWorld::ProcessTransferFlag F Null");
        return;
    }
    pcFlag->SetEnabled(psTransfer->m_bShow != 0);
    if (!psTransfer->m_bShow)
    {
        for (BYTE i = 0; i < m_pcArena->m_ucEntries; i++)
        {
            if (m_pcArena->GetEntry(i) == pcFlag)
            {
                if (pcHolder == GetSelf())
                    m_pcArena->SetTarget(NULL, i);
                else if (pcHolder)
                    m_pcArena->SetTarget(pcHolder, i);
            }
        }
    }
    float fX = psTransfer->m_fX;
    pcFlag->m_sState.SetPos(fX, fX, fX);
    for (char c = 0; c < m_ucMaxPlayers; c++)
    {
        if (m_acSelf[c].m_pcFlag == pcFlag)
        {
            m_acSelf[c].m_pcFlag = NULL;
            m_acSelf[c].m_iCarryTime = -1;
        }
    }
    if (pcHolder)
    {
        SHitFlag sHit;
        sHit.m_dwFlag = psTransfer->m_dwFlag;
        sHit.m_bSameTeam = pcHolder->m_pTeam == pcFlag->m_pTeam;
        sHit.m_dwHolder = psTransfer->m_dwHolder;
        ProcessHitFlag(&sHit);
        if (psTransfer->m_bToTeam)
        {
            CTeam* pcTeam = pcHolder->m_pTeam;
            if (pcTeam)
            {
                SObjectTeam sTeam;
                sTeam.m_dwObjectId = pcFlag->m_dwNetId;
                sTeam.m_dwTeamTag = pcTeam->m_dwTag;
                strcpy(sTeam.m_szTeam, pcTeam->m_szName);
                sTeam.m_bEnabled = true;
                ObjectToTeam(&sTeam);
            }
        }
    }
    else if (psTransfer->m_bToTeam)
    {
        CTeam* pcTeam = m_pcteamHdlr->Find("bot");
        SObjectTeam sTeam;
        sTeam.m_dwObjectId = pcFlag->m_dwNetId;
        strcpy(sTeam.m_szTeam, "bot");
        sTeam.m_bEnabled = true;
        if (!pcTeam)
            sTeam.m_dwTeamTag = 0;
        else
            sTeam.m_dwTeamTag = pcTeam->m_dwTag;
        ObjectToTeam(&sTeam);
    }
}

// FUNCTION: AOA_2_8_0 0x4b0470
// ?SetupTfcGame@CAOAWorld@@QAEXH@Z
void CAOAWorld::SetupTfcGame(int bTfc)
{
    if (bTfc)
        g_cLog.Printf("setting up TFC game, client-side");
}

// FUNCTION: AOA_2_8_0 0x4b0490
// ?PlayerSquadTransfer@CAOAWorld@@QAEXPAUSPlayerSquadTransfer@@@Z
void CAOAWorld::PlayerSquadTransfer(SPlayerSquadTransfer* psPlayerSquadTransfer)
{
    if (!psPlayerSquadTransfer)
    {
        g_cLog.Printf("CAOAWorld::PlayerSquadTransfer null psPlayerSquadTransfer");
        return;
    }
    g_cLog.Printf("CAOAWorld::PlayerSquadTransfer");
    for (int i = 0; i < m_ucMaxPlayers; i++)
    {
        CPlayer* pcSelf = &m_acSelf[i];
        if (pcSelf->m_bActive && pcSelf->m_pPlayer &&
            pcSelf->m_pPlayer->m_dwId == psPlayerSquadTransfer->m_dwPlayer)
        {
            pcSelf->m_pPlayer->m_dwSquad = psPlayerSquadTransfer->m_dwSquad;
            pcSelf->m_pPlayer->m_dwFlags &= ~PLAYER_SQUAD_LEADER;
            if (psPlayerSquadTransfer->m_dwSquad)
            {
                g_pcComm->SetSquad(psPlayerSquadTransfer->m_dwSquad);
                if (psPlayerSquadTransfer->m_dwLeader == pcSelf->m_pPlayer->m_dwId)
                    pcSelf->m_pPlayer->m_dwFlags |= PLAYER_SQUAD_LEADER;
            }
            break;
        }
    }
    if (psPlayerSquadTransfer->m_dwPlayer == GetSelf()->m_pPlayer->m_dwId)
        g_pcComm->SendRequestSquadListByPlayer();
}

// FUNCTION: AOA_2_8_0 0x4b0570
// ?DockObject@CAOAWorld@@QAEXPAVCPlayer@@PAVCGameShip@@@Z
void CAOAWorld::DockObject(CPlayer* pcObj, CGameShip* pcDockingWith)
{
    if (!pcObj)
    {
        g_cLog.Printf("WARNING CAOAWorld::DockObject NULL pcObj");
        return;
    }
    if (!pcDockingWith)
    {
        g_cLog.Printf("WARNING CAOAWorld::DockObject NULL pcDockingWith");
        return;
    }
    if (pcObj->m_bDocked)
        return;
    pcObj->m_sState.SetVelocity(0, 0, 0);
    pcObj->m_bDocked = true;
    switch (pcDockingWith->m_iTerrainType)
    {
    case 11:
        break;
    case 12:
        g_pcComm->SendQuitToStation(pcObj, pcDockingWith->m_szName);
        break;
    default:
        g_cLog.Printf("CAOAWorld::DockObject Docking with unknown object [0x%08X:%s]:%d",
                      pcDockingWith->m_dwNetId, pcDockingWith->m_szName, pcDockingWith->m_iTerrainType);
        break;
    }
}

// FUNCTION: AOA_2_8_0 0x4b0620
// ?UnDockObject@CAOAWorld@@QAEXPAVCGameShip@@@Z
void CAOAWorld::UnDockObject(CGameShip* pcObj)
{
    if (!pcObj)
    {
        g_cLog.Printf("WARNING CAOAWorld::UnDockObject NULL pcObj");
        return;
    }
    if (pcObj->m_bDocked)
        pcObj->m_bDocked = false;
}

// FUNCTION: AOA_2_8_0 0x4b0660
// ?SetArenaList@CAOAWorld@@QAEXPAUSArenaListEntry@@I@Z
void CAOAWorld::SetArenaList(SArenaListEntry* psEntries, unsigned int uCount)
{
    m_cArenaList.Empty();
    m_bAllArenas = false;
    for (unsigned int i = 0; i < uCount; i++)
    {
        if (!strcmp(psEntries[i].m_szName, "_all"))
        {
            m_bAllArenas = true;
            m_bArenaListSet = true;
            return;
        }
        m_cArenaList.Add(1, &psEntries[i]);
    }
    m_bArenaListSet = true;
}

// FUNCTION: AOA_2_8_0 0x4b0860
// ?FindArenas@CAOAWorld@@QAEPAV?$CVarArray@USArenaListEntry@@@@AAVCStr@@@Z
CVarArray<SArenaListEntry>* CAOAWorld::FindArenas(CStr& rcServer)
{
    m_cFoundArenas.Empty();
    for (unsigned int i = 0; i < m_cArenaList.m_uCount; i++)
    {
        if (rcServer.Compare(m_cArenaList[i].m_szServer, true))
            m_cFoundArenas.Add(m_cArenaList[i]);
    }
    return m_cFoundArenas.m_uCount ? &m_cFoundArenas : NULL;
}

// FUNCTION: AOA_2_8_0 0x4b09f0
// ?GetTableShip@CAOAWorld@@QAEPAVCGameShip@@K@Z
CGameShip* CAOAWorld::GetTableShip(DWORD i)
{
    if (i < m_cTableShips.m_uCount)
        return m_cTableShips.m_pacList[i];
    return NULL;
}

// FUNCTION: AOA_2_8_0 0x4b0a10
// ?SetObjectToNumberTeam@CAOAWorld@@QAEXPAVCGameShip@@H@Z
void CAOAWorld::SetObjectToNumberTeam(CGameShip* pcShip, int iNumber)
{
    char szTeam[32];
    for (; iNumber < 9999; iNumber++)
    {
        sprintf(szTeam, "%d", iNumber);
        if (!m_pcteamHdlr->Find(szTeam))
        {
            SetObjectTeam(pcShip, szTeam, 0);
            return;
        }
    }
}

// FUNCTION: AOA_2_8_0 0x4b0ad0
// ?FindNewTeamLeader@CAOAWorld@@QAEXPAVCTeam@@PAVCGameShip@@@Z
void CAOAWorld::FindNewTeamLeader(CTeam* pcTeam, CGameShip* pcOld)
{
    if (!IsServer() || !pcTeam)
        return;
    if (pcOld && pcOld != pcTeam->m_pcOwner)
        return;
    pcTeam->m_pcOwner = NULL;
    for (DWORD i = 1; i < GetSelfCount(); i++)
    {
        CPlayer* pcSelf = &m_acSelf[i];
        if (pcSelf->m_bActive && pcSelf->m_pTeam == pcTeam && pcSelf != pcOld)
        {
            pcTeam->m_pcOwner = pcSelf;
            g_cLog.Printf("CAOAWorld::FindNewTeamLeader new leader of team [%s] is [%s]", pcTeam->m_szName,
                          pcSelf->m_szName);
            if (m_bAnnounceLeader)
            {
                CStr cMsg;
                cMsg.Format("You are now Wingleader of %s", pcTeam->m_szName);
                g_pcComm->SystemMessage(cMsg.Str(), (BYTE)pcSelf->m_dwNetId);
                cMsg.Format("%s is now Wingleader of %s", pcSelf->m_szName, pcTeam->m_szName);
                for (BYTE j = 1; j < GetSelfCount(); j++)
                {
                    if (m_acSelf[j].m_bActive && j != i)
                        g_pcComm->AttentionMessage(cMsg.Str(), j);
                }
            }
            return;
        }
    }
}

// The static init (ctor inlined + atexit) and its atexit destructor.
// SYNTHETIC: AOA_2_8_0 0x4b0c90
// $E
// SYNTHETIC: AOA_2_8_0 0x4b0cb0
// $E
// GLOBAL: AOA_2_8_0 0x5e3d58
static CTeam s_cErrTeam;
DWORD g_dwUnused1;          // 0x5e3d90 nothing in the exe refers to it (placeholder name)

// FUNCTION: AOA_2_8_0 0x4b0cc0
// ?GetTeamByTeamTag@CAOAWorld@@QAEPAVCTeam@@K@Z
CTeam* CAOAWorld::GetTeamByTeamTag(DWORD dwTag)
{
    if (!m_pcteamHdlr)
    {
        g_cLog.Printf("PANIC -- CAOAWorld::GetTeamByTeamTag m_pcteamHdlr NULL");
        return NULL;
    }
    CTeam* pTeam = m_pcteamHdlr->FindByTag(dwTag);
    if (pTeam)
        return pTeam;
    s_cErrTeam.m_dwTag = dwTag;
    strcpy(s_cErrTeam.m_szName, "-ERR-");
    s_cErrTeam.m_pcOwner = GetSelf();
    return &s_cErrTeam;
}

// FUNCTION: AOA_2_8_0 0x4b0d40
// ?SetupSpecMode@CAOAWorld@@QAEXPAVCPlayer@@PAVCGameShip@@_N@Z
void CAOAWorld::SetupSpecMode(CPlayer* pcSelf, CGameShip* pcTarget, bool bOn)
{
    if (!pcSelf)
    {
        g_cLog.Printf("(Error) CAOAWorld::SetupSpecMode, player entering spec mode is NULL.");
        return;
    }
    bool bOwn = !m_bServer && GetSelf() == pcSelf;
    if (bOwn)
    {
        if (!pcSelf->m_bChaseTarget && !pcSelf->m_bInSafeZone)
        {
            // it dies, to whoever hit it in the last 15 seconds
            if (pcSelf->m_dwKillerTime + 15000 < g_pcTime->m_dwNow)
            {
                if (pcSelf->m_pPlayer)
                    pcSelf->m_pPlayer->m_iDeaths++;
            }
            else
                DoHaveDiedTrivia(pcSelf, FindSelfByNetId(pcSelf->m_dwKiller));
        }
    }

    if (!pcTarget)
        bOn = false;
    else if (bOwn)
    {
        if (pcSelf->m_pTarget == pcTarget)
        {
            pcTarget = NULL;
            bOn = false;
        }
        else if (pcSelf->m_bChaseTarget)
        {
            SetupSpecMode(GetSelf(), NULL, false);
            bOn = true;
        }
    }

    if (pcSelf->m_bInSafeZone)
    {
        if (bOwn)
            m_vBeforeSpec.Set(pcSelf->m_sState.m_vPos.x, pcSelf->m_sState.m_vPos.y, pcSelf->m_sState.m_vPos.z);
        else
            m_vBeforeSpec.Set(0, 0, 0);
    }
    pcSelf->SetChaseTarget(bOn);
    pcSelf->SetEnabled(!bOn);
    pcSelf->m_pTarget = pcTarget;
    pcSelf->m_sState.SetPos(0, 0, 0);
    pcSelf->m_sState.SetVelocity(0, 0, 0);
    if (bOn)
    {
        g_pcSound->Stop(8);
        if (pcSelf == GetSelf())
            g_pcComm->SendSpecMode(0, bOn, pcTarget->m_dwNetId, GetSelf());
        pcSelf->m_fUnk358 = 3000.0f;
    }
    else
    {
        if (pcSelf == GetSelf())
            g_pcComm->SendSpecMode(0, false, 0, GetSelf());
        pcSelf->m_sState.SetPos(m_vBeforeSpec.x, m_vBeforeSpec.y, m_vBeforeSpec.z);
        // at rest, and the attitude from the server is the present one
        pcSelf->m_sState.m_vTurnNow.x = 0;
        pcSelf->m_sState.m_vTurnNow.y = 0;
        pcSelf->m_sState.m_vTurnNow.z = 0;
        pcSelf->m_sState.m_vUnk048.x = 0;
        pcSelf->m_sState.m_vUnk048.y = 0;
        pcSelf->m_sState.m_vUnk048.z = 0;
        pcSelf->m_sState.m_fTurnX = 0;
        pcSelf->m_sState.m_fTurnY = 0;
        pcSelf->m_sState.m_fTurnZ = 0;
        pcSelf->m_sState.m_aafServerAxis[0][0] = pcSelf->m_sState.m_aafAxis[0][0];
        pcSelf->m_sState.m_aafServerAxis[0][1] = pcSelf->m_sState.m_aafAxis[0][1];
        pcSelf->m_sState.m_aafServerAxis[0][2] = pcSelf->m_sState.m_aafAxis[0][2];
        pcSelf->m_sState.m_aafServerAxis[1][0] = pcSelf->m_sState.m_aafAxis[1][0];
        pcSelf->m_sState.m_aafServerAxis[1][1] = pcSelf->m_sState.m_aafAxis[1][1];
        pcSelf->m_sState.m_aafServerAxis[1][2] = pcSelf->m_sState.m_aafAxis[1][2];
        pcSelf->m_sState.m_aafServerAxis[2][0] = pcSelf->m_sState.m_aafAxis[2][0];
        pcSelf->m_sState.m_aafServerAxis[2][1] = pcSelf->m_sState.m_aafAxis[2][1];
        pcSelf->m_sState.m_aafServerAxis[2][2] = pcSelf->m_sState.m_aafAxis[2][2];
        pcSelf->m_sState.m_vServerRight.x = pcSelf->m_sState.m_vRight.x;
        pcSelf->m_sState.m_vServerRight.y = pcSelf->m_sState.m_vRight.y;
        pcSelf->m_sState.m_vServerRight.z = pcSelf->m_sState.m_vRight.z;
        pcSelf->m_sState.m_vServerDir.x = pcSelf->m_sState.m_vDir.x;
        pcSelf->m_sState.m_vServerDir.y = pcSelf->m_sState.m_vDir.y;
        pcSelf->m_sState.m_vServerDir.z = pcSelf->m_sState.m_vDir.z;
    }

    for (BYTE i = 0; i < m_pcArena->m_ucEntries; i++)
    {
        CGameShip* pcEntry = m_pcArena->GetEntry(i);
        if (pcEntry)
        {
            int iMode = pcEntry->m_iWindowMode;
            if (!m_pcArena->IsTargetable(pcEntry, iMode))
                m_pcArena->ResetEntry(true, iMode, i);
        }
    }
    NotifyViews(GAMEVIEW_SELF_SPECTATES, (int)pcSelf);
}

// FUNCTION: AOA_2_8_0 0x4b1210
// ?SetSelfPlayerInfo@CAOAWorld@@QAEXPAUSPlayerInfoMsg@@@Z
void CAOAWorld::SetSelfPlayerInfo(SPlayerInfoMsg* psMsg)
{
    GetSelf()->SetPlayerInfo(&psMsg->m_cPlayer);
}

// FUNCTION: AOA_2_8_0 0x4b1230
// ?IncShotsFired@CAOAWorld@@QAEXXZ
void CAOAWorld::IncShotsFired()
{
    CGamePlayer* pPlayer = GetSelf()->m_pPlayer;
    if (pPlayer)
        pPlayer->m_dwShotsFired++;
}

// FUNCTION: AOA_2_8_0 0x4b1240
// ?IncShotsHit@CAOAWorld@@QAEXXZ
void CAOAWorld::IncShotsHit()
{
    CGamePlayer* pPlayer = GetSelf()->m_pPlayer;
    if (pPlayer)
        pPlayer->m_dwShotsHit++;
}

// FUNCTION: AOA_2_8_0 0x4b1250
// ?ShiftScore@CAOAWorld@@QAEXKJ@Z
void CAOAWorld::ShiftScore(DWORD dwId, long lShift)
{
    CPlayer* pcSelf = NULL;
    if (dwId && (dwId & 0x80000000))
        pcSelf = FindSelf(dwId);
    if (!pcSelf)
    {
        g_cLog.Printf("Self Tag: [0x%x]", GetSelf()->m_dwNetId);
        g_cLog.Printf("WARNING ::ShiftScore Could not locate [0x%08X]", dwId);
        return;
    }
    if (!pcSelf->m_pPlayer)
    {
        g_cLog.Printf("WARNING ::ShiftScore null player info");
        return;
    }
    long lOld = pcSelf->m_pPlayer->m_lScore;
    pcSelf->m_pPlayer->m_lScore = lShift + lOld;
    g_cLog.Printf("%s's score shift old[%d] new[%d]", pcSelf->m_szName, lOld,
                  pcSelf->m_pPlayer->m_lScore);
}

// FUNCTION: AOA_2_8_0 0x4b1330
// ?ProcessTurretGroupStatus@CAOAWorld@@QAEXPAUSTurretGroupStatus@@@Z
void CAOAWorld::ProcessTurretGroupStatus(STurretGroupStatus* psMsg)
{
    for (int i = 0; i < 50; i++)
    {
        DWORD dwId = psMsg->m_adwObjects[i];
        if (!dwId)
            return;
        CGameShip* pcShip = FindShipByNetId(dwId);
        if (!pcShip)
        {
            g_cLog.Printf("CAOAWorld::ProcessTurretGroupStatus could not locate object [0x%08X]", dwId);
            continue;
        }
        pcShip->m_iDormant = psMsg->m_dwDormant ? -1 : 0;
        if (psMsg->m_dwDormant)
        {
            CTeam* pcTeam = m_pcteamHdlr->Find(psMsg->m_szTeam);
            if (!pcTeam)
                SetObjectTeam(pcShip, psMsg->m_szTeam, 0);
            else
                SetObjectTeam(pcShip, (STeamName*)pcTeam);
        }
    }
}

// FUNCTION: AOA_2_8_0 0x4b16e0
// ?SetSquadInfo@CAOAWorld@@QAEXPAUSSquadInfo@@PAUSSquadInfoMember@@I@Z
void CAOAWorld::SetSquadInfo(SSquadInfo* psInfo, SSquadInfoMember* psMembers, unsigned int uCount)
{
    if (!psInfo || !psMembers)
        return;
    SSquadData sSquad;
    sSquad.SetId(psInfo->m_dwId);
    sSquad.AddMember(psInfo->m_dwLeader);
    sSquad.SetLeader(psInfo->m_dwLeader);
    sSquad.SetName(psInfo->m_acName);
    for (unsigned int i = 0; i < uCount; i++)
        if (psMembers[i].m_dwId != psInfo->m_dwLeader)
            sSquad.AddMember(psMembers[i].m_dwId);
    GetSquadMgr()->UpdateSquad(&sSquad);
}

// FUNCTION: AOA_2_8_0 0x4b19a0
// ?SetNewSquadLeader@CAOAWorld@@QAEXPAUSNewSquadLeader@@@Z
void CAOAWorld::SetNewSquadLeader(SNewSquadLeader* psNewSquadLeader)
{
    if (!psNewSquadLeader)
    {
        g_cLog.Printf("CAOAWorld::SetNewSquadLeader null psNewSquadLeader");
        return;
    }
    for (BYTE i = 0; i < m_ucMaxPlayers; i++)
    {
        CPlayer* pcSelf = &m_acSelf[i];
        if (pcSelf->m_bActive)
        {
            CGamePlayer* pPlayer = pcSelf->m_pPlayer;
            if (pPlayer && pPlayer->m_dwSquad == psNewSquadLeader->m_dwSquad)
            {
                if (pPlayer->m_dwId == psNewSquadLeader->m_dwOldLeader)
                    pPlayer->m_dwFlags &= ~PLAYER_SQUAD_LEADER;
                else if (pPlayer->m_dwId == psNewSquadLeader->m_dwNewLeader)
                    pPlayer->m_dwFlags |= PLAYER_SQUAD_LEADER;
            }
        }
    }
    m_pcSquadMgr->SetLeader(psNewSquadLeader->m_dwSquad, psNewSquadLeader->m_dwNewLeader);
    m_pcSquadMgr->NotifyLeaderChanged();
}

// FUNCTION: AOA_2_8_0 0x4b1a60
// ?SetSquadLeader@CAOAWorld@@QAEXKK@Z
void CAOAWorld::SetSquadLeader(DWORD dwSquad, DWORD dwLeader)
{
    for (char i = 0; i < m_ucMaxPlayers; i++)
    {
        if (m_acSelf[i].m_bActive)
        {
            CGamePlayer* pPlayer = m_acSelf[i].m_pPlayer;
            if (pPlayer && pPlayer->m_dwSquad == dwSquad)
            {
                if (pPlayer->m_dwId == dwLeader)
                    pPlayer->m_dwFlags |= PLAYER_SQUAD_LEADER;
                else
                    pPlayer->m_dwFlags &= ~PLAYER_SQUAD_LEADER;
            }
        }
    }
}

// FUNCTION: AOA_2_8_0 0x4b1ad0
// ?SetHeldInZone@CAOAWorld@@QAEXPAUSHeldInZone@@@Z
void CAOAWorld::SetHeldInZone(SHeldInZone* psFlag)
{
    DWORD dwId = psFlag->m_dwObjectId;
    CGameShip* pcObj = NULL;
    if (!dwId)
        return;
    if (dwId & 0x80000000)
    {
        for (DWORD i = 0; i < m_ucMaxPlayers; i++)
            if (m_acSelf[i].m_dwNetId == dwId)
            {
                pcObj = &m_acSelf[i];
                break;
            }
    }
    else if (dwId & 0x40000000)
    {
        for (DWORD i = 0; i < m_usMaxObjects; i++)
            if (m_acShips[i].m_dwNetId == dwId)
            {
                pcObj = &m_acShips[i];
                break;
            }
    }
    else if (dwId & 0x20000000)
    {
        for (pcObj = m_pShips->m_pFirst; pcObj; pcObj = pcObj->m_pNext)
            if (pcObj->m_dwNetId == dwId)
                break;
    }
    else if (dwId & 0x10000000)
    {
        for (DWORD i = 0; i < m_cTableShips.m_uCount; i++)
            if (m_cTableShips.m_pacList[i]->m_dwNetId == dwId)
            {
                pcObj = m_cTableShips.m_pacList[i];
                break;
            }
    }
    if (pcObj)
        pcObj->m_bHeldInZone = psFlag->m_bFlag != 0;
}

#line 771
// FUNCTION: AOA_2_8_0 0x4b1c00
// ?GetSquadMgr@CAOAWorld@@QAEPAVCSquadMgr@@XZ
CSquadMgr* CAOAWorld::GetSquadMgr()
{
    if (m_pcSquadMgr == NULL)
    {
        m_pcSquadMgr = new CSquadMgr;
#line 7690
        AOA_ASSERT(m_pcSquadMgr);
        m_pcSquadMgr->SetLinker(this, 0);
    }
    return m_pcSquadMgr;
}

// FUNCTION: AOA_2_8_0 0x4b1cb0
// ?StartMission@CAOAWorld@@QAEXPADI@Z
void CAOAWorld::StartMission(char* szBuffer, unsigned int uSize)
{
    CMission* pcMission = new CMission(0);
    CDataStream cStream(0);
    cStream.SetBuffer(szBuffer, uSize);
    pcMission->Read(cStream);
    cStream.Free();
    StartMission(pcMission);
}

// FUNCTION: AOA_2_8_0 0x4b1e80
// ?LoadMission@CAOAWorld@@QAEXPBDK@Z
void CAOAWorld::LoadMission(const char* pcName, DWORD dwUnused)
{
    m_bMissionRunning = false;
    if (!m_bServer && !IsOffline())
    {
        g_cLog.Printf("CLIENT- Loading mission [%s]", pcName);
        g_pcComm->Send(pcName, 0, 1, 0);
        return;
    }
    g_cLog.Printf("SERVER- Loading mission [%s]", pcName);
    CMission* pcMission = new CMission(0);
    if (!m_pcMissions->GetScenario(pcName, pcMission))
    {
        g_cLog.Printf("CAOAWorld::LoadMission [%s] not found", pcName);
        delete pcMission;
        return;
    }
    StartMission(pcMission);
}

// FUNCTION: AOA_2_8_0 0x4b1fa0
// ?StartMission@CAOAWorld@@QAEXPAVCMission@@@Z
void CAOAWorld::StartMission(CMission* pcMission)
{
    if (!pcMission)
        return;
    m_pcMission = pcMission;
    m_pcMissions->SetScenario(pcMission->m_cName.Str(), pcMission);
    for (unsigned int i = 0; i < pcMission->m_cGroups.m_uCount; i++)
    {
        SMissionGroup* psGroup = &pcMission->m_cGroups.m_pacList[i];
        switch (pcMission->m_cGroups[i].m_iType)
        {
        case MISSIONGROUP_PLAYERS:
            if (!m_bServer && !GetSelf()->m_dwGroup)
            {
                CVarArray<SMissionMember>& rcMembers = psGroup->m_cMembers;
                for (unsigned int j = 0; j < rcMembers.m_uCount; j++)
                {
                    if (strcmp(rcMembers.m_pacList[j].m_cName.Str(), GetSelf()->GetPlayer()->m_szName) == 0)
                        LoadMissionGroupPlayerMembers(GetSelf(), m_pcMission, psGroup);
                }
            }
            break;
        case MISSIONGROUP_SQUAD:
            LoadMissionGroupSquadMembers(psGroup, pcMission->m_dwUnk24);
            break;
        case MISSIONGROUP_BOTS:
            LoadMissionGroupBots(psGroup, pcMission->m_dwUnk24);
            break;
        default:
            g_cLog.Printf("CAOAWorld::LoadMission unhandled default [%d]", psGroup->m_iType);
            break;
        }
    }
    m_cMissions.Add(pcMission);
}

// FUNCTION: AOA_2_8_0 0x4b21a0
// ?SetPlayerName@CAOAWorld@@QAEXPBD@Z
void CAOAWorld::SetPlayerName(const char* pcName)
{
    strcpy(m_szPlayerName, pcName);
}

// FUNCTION: AOA_2_8_0 0x4b21d0
// ?SetSquadName@CAOAWorld@@QAEXPBD@Z
void CAOAWorld::SetSquadName(const char* pcName)
{
    strcpy(m_szSquadName, pcName);
}

// FUNCTION: AOA_2_8_0 0x4b2200
// ?TrackObject@CAOAWorld@@QAEXKK@Z
void CAOAWorld::TrackObject(DWORD dwId, DWORD dwArg)
{
    if (m_pcTracker)
        m_pcTracker->Track(FindShipByNetId(dwId), GetSelf(), (CVector*)dwArg);
}

// FUNCTION: AOA_2_8_0 0x4b2340
// ?RechargeShip@CAOAWorld@@QAEXPAVCGameShip@@@Z
void CAOAWorld::RechargeShip(CGameShip* pcShip)
{
    CSceneObj* pcSystems = pcShip->m_pcSceneObj;
    if (!pcSystems)
        return;
    for (CPtrDNode<CShipSystem>* pcNode = pcSystems->m_cSystems.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
    {
        CShipSystem* pcSystem = pcNode->m_pcItem;
        if (pcSystem->IsGunSystem())
        {
            pcSystem->m_fDrawnPower = pcSystem->GetMinPower();
            ((CGunSystemData*)pcSystem)->m_iShotsLeft = -1;
        }
        pcSystem->SetEnabled(true);
        pcSystem->m_fLevel = pcSystem->GetMax();
    }
    CMountSystemData* pcMount = (CMountSystemData*)pcSystems->GetFirstMount(OBJCLASS_MISSILE);
    if (pcMount)
    {
        pcMount->m_bArmed = true;
        CMountSlot* pcSlot = pcMount->FindSlot(OBJCLASS_MISSILE);
        if (pcSlot)
        {
            pcSlot->m_iSelected = 1;
            pcSlot->m_bChanged = true;
        }
    }
}

// FUNCTION: AOA_2_8_0 0x4b23d0
// ?UpdateTimers@CAOAWorld@@QAEXXZ
void CAOAWorld::UpdateTimers()
{
    m_pcAllies->Update(30);
    if (g_pcTime->m_dwNow > m_dwNextSecond)
    {
        m_dwNextSecond += 1000;
        if (m_bMissionRunning)
            m_dwMissionSeconds++;
        SAlliesTick sTick;
        sTick.m_dwUnk00 = 0;
        sTick.m_dwTime = g_pcTime->m_dwNow;
        m_pcAllies->ProcessEvent(&sTick);
    }
    if (g_pcTime->m_dwNow > m_dwNextUpdate)
    {
        m_dwNextUpdate = g_pcTime->m_dwNow + 1500;
        UpdateMissions();
    }
}

// FUNCTION: AOA_2_8_0 0x4b2460
// ?UpdateMissions@CAOAWorld@@QAEXXZ
void CAOAWorld::UpdateMissions()
{
    for (unsigned int i = 0; i < m_cMissions.m_uCount; i++)
    {
        CMission* pcMission = m_cMissions.m_pList[i];
        int j;
        for (j = 0; j < (int)pcMission->m_cGroups.GetCount(); j++)
        {
            UpdateMissionGroup(pcMission, &pcMission->m_cGroups.m_pacList[j]);
        }
        for (j = 0; j < (int)pcMission->m_cShips.GetCount(); j++)
        {
            UpdateMissionShip(pcMission, pcMission->m_cShips.m_pacList[j]);
        }
    }
}

// SYNTHETIC: AOA_2_8_0 0x4a47f0
// ??_GCAOAWorld@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x4b5270
// ?GetKind@CScriptedAI@@UAEHXZ
// FUNCTION: AOA_2_8_0 0x4b5260
// ?SetTarget@CObjectAI@@UAEXPAVCGameShip@@@Z
// SYNTHETIC: AOA_2_8_0 0x4b5280
// ??_GCScriptedAI@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x4b52a0
// ??1CScriptedAI@@UAE@XZ
// SYNTHETIC: AOA_2_8_0 0x4b5440
// ??_G?$CLinkIDNode@II@@UAEPAXI@Z
// VTABLE: AOA_2_8_0 0x59dd94
// class CLinkIDNode<unsigned int, unsigned int>
// SYNTHETIC: AOA_2_8_0 0x4b51f0
// ??_G?$CClassLinker@USSquadData@@@@UAEPAXI@Z
// VTABLE: AOA_2_8_0 0x59dd78
// class CClassLinker<SSquadData>

// What the text window's last page says until missions bring their own.
#define MISSION_TEXT \
    "Outline\n" \
    "While scouring Hyrunian positions in the Great October Offensive of 2496AD, a Zethi Strike Carrier " \
    "has been pulled off of the front line to perform security sweeps in systems abandoned by the " \
    "retreating Hyrunians. Upon reaching a cluster of asteroids in system M3625, the CVS Quinzaratt " \
    "detected unusual emissions from what appeared to be an abandoned mining outpost. Fearful of a trap, " \
    "the Zethi commander has dispatched a full squadron to scout and secure the facility ahead of the " \
    "Quinzaratt. Unknown to the Zethi, this facility is one of several Federation listening posts " \
    "scattered throughout the sector and it is currently occupied by a squadron of Hyrunian attack " \
    "fighters that have been cut off from the main Federation Fleet. Cornered, short on supplies and " \
    "desperate, the Hyrunians have elected to make a last stand.\n" \
    "Zethi\n" \
    "Units: 1 ZCVS Quinzaratt; 15 Kafic and 5 Janha Vari fighters.\n" \
    "Goal: Penetrate the facility and neutralize any defenses. Destroy any opposition encountered and " \
    "protect the ZCVS.\n" \
    "Tactics: Anticipating trouble, the Commander has reinforced the squadron with a squad of Janha Vari " \
    "superiority fighters. Go for the Mkulats and keep them from attacking the ZCVS Quinzaratt.\n" \
    "Hyrunian\n" \
    "Units: 1 Listening Post concealed in asteroid base. 20 Mkulat fighters.\n" \
    "Goal Destroy as many of the enemy fighters as possible and inflict damage on the enemy carrier.\n" \
    "Tactics: Make no doubt, this is a suicide run. Some of the fighters need to keep the Zethi fighters " \
    "busy while enough of the force slips through to hit the Zethi carrier before it can close on the " \
    "base. Concentrate on your attack run, but make sure you are lined up. You are cut off and out of " \
    "supply, so you cannot reload and attack again - one shot is all you get.\n" \
    "Victory ConditionsTotal Zethi Victory/ Total Hyrunian Defeat\t Quinzaratt 20%% - DamagedModerate " \
    "Zethi Victory/ Moderate Hyrunian Defeat  Quinzaratt 30% DamagedMinor Zethi Victory/ Minor Hyrunian " \
    "Defeat  Quinzaratt 40%% DamagedMinor Zethi Defeat/ Minor Hyrunian Victory\t Quinzaratt 60%% " \
    "DamagedModerate Zethi Defeat / Moderate Hyrunian Victory  Quinzaratt 70%% DamagedTotal Zethi Defeat " \
    "/ Total Hyrunian Victory  Quinzaratt 80%% + Damaged"

// FUNCTION: AOA_2_8_0 0x4b24f0
// ?LoadMissionGroupPlayerMembers@CAOAWorld@@QAEXPAVCPlayer@@PAVCMission@@PAUSMissionGroup@@@Z
void CAOAWorld::LoadMissionGroupPlayerMembers(CPlayer* pcSelf, CMission* pcMission, SMissionGroup* psGroup)
{
    if (!pcSelf || !pcMission || !psGroup)
    {
        g_cLog.Printf("WARNING CAOAWorld::PlayerToMissionGroup null arg");
        return;
    }
    SShipMission sData;
    sData.m_pcMission = m_pcMission;
    sData.m_psGroup = psGroup;
    pcSelf->SetMission(&sData);
    CTeam* pcTeam = m_pcteamHdlr->Find(psGroup->m_cTeam.GetBuffer());
    if (pcTeam)
    {
        SObjectTeam sRequest;
        sRequest.SetObject(pcSelf->m_dwNetId);
        sRequest.m_dwTeamTag = pcTeam->m_dwTag;
        strcpy(sRequest.m_szTeam, pcTeam->m_szName);
        sRequest.m_bEnabled = true;
        ObjectToTeam(&sRequest);
    }
    if (psGroup->m_cWaypoints.GetCount() == 0)
        g_cLog.Printf("WARNING CAOAWorld::LoadMissionGroupPlayerMembers no waypoints [%s]", psGroup->m_cName.Str());
    else
        pcSelf->m_sState.SetPos((float)(int)psGroup->m_cWaypoints.m_pacList[0].m_dwX,
                                (float)(int)psGroup->m_cWaypoints.m_pacList[0].m_dwY,
                                (float)(int)psGroup->m_cWaypoints.GetList()[0].m_dwZ);
    m_pcMission->AddShip(pcSelf, psGroup->m_cName.Str());
    int iMission = pcMission->m_dwUnk24;
    SetShipGroup((SShipGroup*)psGroup, iMission, pcSelf);
    if (pcSelf == GetSelf())
    {
        CGameInfoDisp* pcWin = g_pcScene->m_pcTextPages;
        char* pcText = new char[64000];
        strcpy(pcText, "-- PRESS F1 TO TOGGLE THIS SCREEN --\n\n");
        strcat(pcText, MISSION_TEXT);
        pcWin->SetPageText(pcText, 3);
        pcWin->ToggleVisible();
        pcWin->ShowPage(3);
        delete[] pcText;
    }
}

// Looks up the entries that psEntry watches, once, and sums their ships' damage.
// FUNCTION: AOA_2_8_0 0x4b2740
// ?UpdateMissionGroup@CAOAWorld@@QAEXPAVCMission@@PAUSMissionGroup@@@Z
void CAOAWorld::UpdateMissionGroup(CMission* pcMission, SMissionGroup* psEntry)
{
    if (!pcMission || !psEntry)
        return;
    for (unsigned int i = 0; i < psEntry->m_cGoals.m_uCount; i++)
    {
        SMissionGoal* psItem = &psEntry->m_cGoals.m_pacList[i];
        if (!psItem->m_bLookedUp)
        {
            psItem->m_bLookedUp = true;
            for (unsigned int j = 0; j < pcMission->m_cGroups.m_uCount; j++)
            {
                if (!strcmp(pcMission->m_cGroups.m_pacList[j].m_cName.Str(), psItem->m_cName.Str()))
                {
                    psItem->m_psTarget = &pcMission->m_cGroups.m_pacList[j];
                    psItem->m_fDamage = 0.0f;
                    for (unsigned int k = 0; k < psItem->m_psTarget->m_cShips.m_uCount; k++)
                        psItem->m_fDamage += psItem->m_psTarget->m_cShips.m_pacList[k]->GetDamageLevel();
                    break;
                }
            }
        }
        if (psItem->m_psTarget && (psItem->m_dwUnk68 || psItem->m_dwUnk6c))
        {
            float fDamage = 0.0f;
            float fShips = 0.0f;
            // the original counts with the outer loop's variable here
            for (i = 0; i < psItem->m_psTarget->m_cShips.m_uCount; i++)
            {
                fDamage += psItem->m_psTarget->m_cShips.m_pacList[i]->GetDamageLevel();
                fShips += 1.0f;
            }
        }
    }
}

// Where the ships of a formation fly, off their leader (placeholder names).
// GLOBAL: AOA_2_8_0 0x59d3f8
static const double s_adFormations[3][30][3] =
{
    {
        { 0.0, 0.0, 0.0 },
    },
    {
        { 0.0, 0.0, 0.0 },
        { -0.33, 0.0, 0.0 },
        { 0.33, 0.0, 0.0 },
        { 0.0, -0.33, 0.0 },
        { 0.0, 0.33, 0.0 },
        { -0.66, 0.0, 0.0 },
        { 0.66, 0.0, 0.0 },
        { 0.0, -0.66, 0.0 },
        { 0.0, 0.66, 0.0 },
        { -1.0, 0.0, 0.0 },
        { 1.0, 0.0, 0.0 },
        { 0.0, -1.0, 0.0 },
        { 0.0, 1.0, 0.0 },
    },
    {
        { 0.0, 0.0, 0.0 },
        { 0.0, 0.0, -0.1 },
        { 0.0, 0.0, -0.2 },
        { 0.0, 0.0, -0.3 },
        { 0.0, 0.0, -0.4 },
        { 0.0, 0.0, -0.5 },
        { 0.0, 0.0, -0.6 },
        { 0.0, 0.0, -0.7 },
        { 0.0, 0.0, -0.8 },
        { 0.0, 0.0, -0.9 },
        { 0.0, 0.0, -1.0 },
    },
};

// FUNCTION: AOA_2_8_0 0x4b28f0
// ?UpdateMissionShip@CAOAWorld@@QAEXPAVCMission@@PAVCGameShip@@@Z
void CAOAWorld::UpdateMissionShip(CMission* pcMission, CGameShip* pcShip)
{
    if (!pcMission || !pcShip)
        return;
    SShipMission* psData = pcShip->m_psMission;
    if (!psData || !psData->m_psGroup || pcShip == GetSelf())
        return;
    CAutoPilot* pcPilot = pcShip->GetAutoPilot();
    if (strncmp(pcShip->m_szName, "Zkol", 4) == 0 && m_pcAllies->FindParams(pcShip))
    {
        g_cLog.Printf("engaged!");
        return;
    }
    int iFormation = pcShip->m_iFormation;
    int iSlot = pcShip->m_iFormationSlot;
    float fSpacing = pcShip->m_fSpacing;
    if (iFormation && psData->m_psGroup->m_pcLeader && psData->m_psGroup->m_pcLeader != pcShip)
    {
        pcPilot->SetTarget(psData->m_psGroup->m_pcLeader);
        pcPilot->SetOffset((float)s_adFormations[iFormation][iSlot][0] * fSpacing,
                           (float)s_adFormations[iFormation][iSlot][1] * fSpacing,
                           (float)s_adFormations[iFormation][iSlot][2] * fSpacing);
        return;
    }
    if (psData->m_iWaypoint == -1)
    {
        if (psData->m_psGroup->m_cWaypoints.GetCount() < 2)
        {
            g_cLog.Printf("Too few waypoints for [%s] processing group [%s]", pcShip->m_szName,
                          psData->m_psGroup->m_cName.Str());
            return;
        }
        int iSpeed = psData->m_psGroup->m_cWaypoints[1].m_dwSpeed;
        if (iSpeed == 0)
            iSpeed = 64000;
        pcPilot->SetSpeed((float)iSpeed);
        pcPilot->SetPos((float)(int)psData->m_psGroup->m_cWaypoints[1].m_dwX,
                        (float)(int)psData->m_psGroup->m_cWaypoints[1].m_dwY,
                        (float)(int)psData->m_psGroup->m_cWaypoints[1].m_dwZ);
        pcPilot->Update(pcShip);
        psData->m_psGroup->m_cWaypoints[0].m_fSwitchDist = pcPilot->GetDist() * 0.5f;
        psData->m_psGroup->m_cWaypoints[0].m_fLastDist = pcPilot->GetDist();
        psData->m_iWaypoint = 1;
    }
    if (psData->m_iWaypoint < (int)psData->m_psGroup->m_cWaypoints.GetCount() &&
        pcPilot->GetDist() < psData->m_psGroup->m_cWaypoints[psData->m_iWaypoint - 1].m_fSwitchDist &&
        pcPilot->GetDist() > psData->m_psGroup->m_cWaypoints[psData->m_iWaypoint - 1].m_fLastDist)
    {
        psData->m_iWaypoint++;
        if (psData->m_iWaypoint >= (int)psData->m_psGroup->m_cWaypoints.GetCount())
            return;
        int iSpeed = psData->m_psGroup->m_cWaypoints[psData->m_iWaypoint].m_dwSpeed;
        if (iSpeed == 0)
            iSpeed = 64000;
        pcPilot->SetSpeed((float)iSpeed);
        pcPilot->SetPos((float)(int)psData->m_psGroup->m_cWaypoints[psData->m_iWaypoint].m_dwX,
                        (float)(int)psData->m_psGroup->m_cWaypoints[psData->m_iWaypoint].m_dwY,
                        (float)(int)psData->m_psGroup->m_cWaypoints[psData->m_iWaypoint].m_dwZ);
        int iRange = psData->m_psGroup->m_cWaypoints[psData->m_iWaypoint].m_dwStop ? 0 : -10000;
        pcPilot->SetRange((float)iRange);
        pcPilot->Update(pcShip);
        psData->m_psGroup->m_cWaypoints[psData->m_iWaypoint - 1].m_fSwitchDist = pcPilot->GetDist() * 0.5f;
        psData->m_psGroup->m_cWaypoints[psData->m_iWaypoint - 1].m_fLastDist = pcPilot->GetDist();
    }
    else if (psData->m_iWaypoint < (int)psData->m_psGroup->m_cWaypoints.GetCount())
        psData->m_psGroup->m_cWaypoints[psData->m_iWaypoint - 1].m_fLastDist = pcPilot->GetDist();
}

// Which of the own ship's guns are firing, one bit per gun.
extern DWORD g_dwGunsFiring;       // 0x5e4284 (GunSystemData.cpp)

// Stores the own ship's control bits; when the fire bit is off the peer's
// firing state is reset and the server told.
static inline void SetSelfControls(CPlayer* pcSelf, DWORD dwBits)
{
    pcSelf->m_sState.m_dwControls |= dwBits;
    if (!(pcSelf->m_sState.m_dwControls & 0x40) && pcSelf->IsChatEnabled())
    {
        pcSelf->m_pNet->m_psFire->m_adwNext[UPDATE_ANY] = 0;
        pcSelf->m_pNet->m_psFire->m_adwNext[UPDATE_CONTROLS] = 0;
        g_pcComm->SetNextEvent(3);
    }
}

// FUNCTION: AOA_2_8_0 0x4b2c10
// ?SetSelfGunState@CAOAWorld@@QAEXH_N@Z
void CAOAWorld::SetSelfGunState(int iGun, bool bOn)
{
    CPlayer* pcSelf = GetSelf();
    CSceneObj* pcSystems = pcSelf->m_pcSceneObj;
    if (iGun < 0)
    {
        g_dwGunsFiring = 0;
        iGun = pcSystems->GetCurrentValue();
    }
    if (pcSelf->m_bInSafeZone)
        ShowSceneMessage("SHOTS FROM SAFEZONE DO NO DAMAGE");
    if (bOn)
        g_dwGunsFiring |= 1 << iGun;
    else
        g_dwGunsFiring &= ~(1 << iGun);
    pcSystems->SetGunState(iGun, bOn);
    if (g_dwGunsFiring)
    {
        if (pcSelf->m_bInSafeZone)
            pcSelf->m_sState.m_dwControls |= 0x20000;
        else
            SetSelfControls(pcSelf, 0x40);
    }
    else
        pcSelf->m_sState.m_dwControls &= ~0x20040;
    if (bOn)
        g_pcComm->SetNextEvent(0x15);
}

// FUNCTION: AOA_2_8_0 0x4b2d30
// ?FindSelfByName@CAOAWorld@@QAEPAVCPlayer@@VCStr@@_N@Z
CPlayer* CAOAWorld::FindSelfByName(CStr cName, bool bWild)
{
    if (bWild)
        cName += "*";
    for (BYTE i = 0; i < m_ucMaxPlayers; i++)
    {
        if (bWild && cName.CompareWild(m_acSelf[i].m_szName, false))
            return &m_acSelf[i];
        if (cName.Compare(m_acSelf[i].m_szName, false))
            return &m_acSelf[i];
    }
    return NULL;
}

// FUNCTION: AOA_2_8_0 0x4b2f00
// ?FindSelfById@CAOAWorld@@QAEPAVCPlayer@@K@Z
CPlayer* CAOAWorld::FindSelfById(DWORD dwId)
{
    if (dwId)
    {
        for (BYTE i = 0; i < m_ucMaxPlayers; i++)
        {
            CGamePlayer* pPlayer = m_acSelf[i].m_pPlayer;
            if (pPlayer && pPlayer->m_dwId == dwId)
                return &m_acSelf[i];
        }
    }
    return NULL;
}

// FUNCTION: AOA_2_8_0 0x4b2f80
// ?FindObjectByName@CAOAWorld@@QAEPAVCGameShip@@PBD@Z
CGameShip* CAOAWorld::FindObjectByName(const char* szName)
{
    if (!szName)
    {
        g_cLog.Printf("WARNING ::FindObjectByName NULL szName");
        return NULL;
    }
    for (unsigned int i = 0; i < m_usMaxObjects; i++)
    {
        if (strcmp(m_acShips[i].m_szName, szName) == 0)
            return &m_acShips[i];
    }
    return NULL;
}

// Moves pcShip on: projected for pcViewer when there is a view, else only
// brought up to the timer's time.
static inline void UpdateUnseenShip(CGameShip* pcShip, CPlayer* pcViewer, DWORD dwFrameTime,
                                    CDx7Api::SView* pView)
{
    if (!pView || pView->m_fViewDist == 0.0f)
        pcShip->Update2(g_pcTime->m_dwNow);
    else
    {
        pcShip->Update(dwFrameTime);
        pcShip->Project(pcViewer, pView, false);
    }
}

// FUNCTION: AOA_2_8_0 0x4b3030
// ?UpdateActiveTerrain@CAOAWorld@@QAEXKPAUSView@CDx7Api@@@Z
void CAOAWorld::UpdateActiveTerrain(DWORD dwFrameTime, CDx7Api::SView* pView)
{
    CPlayer* pcSelf = GetSelf();
    for (unsigned int i = 0; i < m_cTableShips.m_uCount; i++)
    {
        if (!pView || pView->m_fViewDist == 0.0f)
            m_cTableShips.m_pacList[i]->Update2(g_pcTime->m_dwNow);
        else
        {
            m_cTableShips.m_pacList[i]->Update(dwFrameTime);
            m_cTableShips.m_pacList[i]->Project(pcSelf, pView, false);
        }
    }
    if (m_pShips)
    {
        for (CGameShip* pcShip = m_pShips->m_pFirst; pcShip; pcShip = pcShip->m_pNext)
        {
            switch (pcShip->m_iTerrainType)
            {
            case 0:
            case 1:
            case 3:
            case 6:
            case 7:
            case 8:
                UpdateUnseenShip(pcShip, pcSelf, dwFrameTime, pView);
                break;
            case 2:
            case 4:
            case 5:
            case 0xb:
            case 0xc:
            case 0xd:
                break;
            default:
                g_cLog.Printf("WARNING ::UpdateActiveTerrain Impossible default [%d]", pcShip->m_iTerrainType);
                break;
            }
        }
    }
}

#line 2990
// FUNCTION: AOA_2_8_0 0x4b3160
// ?LaunchActiveMissiles@CAOAWorld@@QAEIPAVCGameShip@@@Z
// Fires a missile from each mount that is ready at the ship's target. Returns
// how many were fired.
unsigned int CAOAWorld::LaunchActiveMissiles(CGameShip* pcShip)
{
    unsigned int uTotal = 0;
    if (!pcShip || !pcShip->GetLabel())
        return 0;
    if (pcShip->m_bInSafeZone)
    {
        ShowSceneMessage("Cannot launch from safezone");
        return 0;
    }
    if (pcShip->m_bChaseTarget)
        return 0;
    CAOATarget* pcArena;
    pcArena = m_pcArena;
    bool bSelf = pcShip == GetSelf();
    CGameShip* pcTgt;
    if (bSelf)
        pcTgt = pcArena->GetFocusShip();
    else
        pcTgt = pcShip->m_pcTargetShip;
    if (!pcTgt)
    {
        g_cLog.Printf("CAOAWorld::LaunchActiveMissiles NULL target");
        return 0;
    }
    if (!pcTgt->GetLabel())
    {
        g_cLog.Printf("WARNING CAOAWorld::LaunchActiveMissiles NULL pcTgt->GetGfxObj()");
        return 0;
    }
    CShipSystem* pcTgtSystem = NULL;
    if (bSelf)
    {
        if (pcTgt->m_iWindowMode == 1 || pcTgt->m_iWindowMode == 5)
        {
            ShowSceneMessage("Cannot launch at Friendly/Allied");
            return 0;
        }
        pcTgtSystem = pcArena->GetWindow(pcArena->GetCurWindow())->GetSystem();
    }
    if (pcShip == GetSelf() && !pcTgt->GetLabel()->m_bInView)
    {
        ShowSceneMessage("Target not visibile");
        return 0;
    }
    CSceneObj* pcSystems = pcShip->m_pcSceneObj;
    pcSystems->GetFirstMount(OBJCLASS_MISSILE);
    if (!pcSystems->HasMissiles())
    {
        g_cLog.Printf("WARNING (CAOAWorld::LaunchActiveMissiles) detecting NO active missile. Selecting first available...");
        if (!pcSystems->ReloadMissile())
        {
            g_cLog.Printf("WARNING (CAOAWorld::LaunchActiveMissiles) launchable missiles is NOT available.");
            return 0;
        }
    }
    SFireMissile sFire;
    bool bMore = false;
    CMountSystemData* pcMount;
    for (pcMount = (CMountSystemData*)pcSystems->GetFirstMount(OBJCLASS_MISSILE); pcMount;
         pcMount = (CMountSystemData*)pcSystems->GetNextMount())
    {
        if (!pcMount->m_bArmed)
            continue;
        int iLaunched = 0;
        for (CMountSlot* pcAttachment = pcMount->FindSlot(OBJCLASS_MISSILE); pcAttachment;
             pcAttachment = pcMount->GetNextSlot())
        {
            CSceneObj* psType = g_cResMgr.FindObjType(pcAttachment->m_cName.Str());
            if (!psType)
            {
                g_cLog.Printf("WARNING: CAOAWorld::LaunchActiveMissiles Invalid missile(%s) type", pcAttachment->m_cName.Str());
                continue;
            }
            int iCount = pcAttachment->GetCount();
            if (iCount > 1)
            {
                g_cLog.Printf("WARNING CAOAWorld::LaunchActiveMissiles <!1> not meant to happen yet, had [%d]", iCount);
                iCount = 1;
            }
            unsigned int uNewTotal = uTotal + iCount;
            if (uNewTotal >= 0x10)
            {
                g_cLog.Printf("WARNING CAOAWorld::LaunchActiveMissiles Total missile launch count[%ld] exceeds max limit[%d]", uNewTotal, 0x10);
                continue;
            }
            if (iCount == 0)
            {
                g_cLog.Printf("WARNING CAOAWorld::LaunchActiveMissiles launch count[%d] from attachment(%s) available(%d)",
                              iCount, pcAttachment->m_cName.Str(), pcAttachment->GetLoaded());
                continue;
            }
            CMissileSystemData* pcMissile = (CMissileSystemData*)psType->Get(ceSystemMissile);
            if (!pcMissile)
            {
                g_cLog.Printf("WARNING CAOAWorld::LaunchActiveMissiles pcMissile null");
                continue;
            }
            DWORD dwReady = pcMount->GetLaunchTime() + pcMount->GetReloadTime();
            if (bSelf)
            {
                if (pcMount->m_dwLaunchTime && dwReady > g_pcTime->m_dwNow)
                {
                    g_pcSound->Play(0x11, false, true);
                    CStr cText;
                    cText.Format("Rack has not recycled [%.1f seconds remain]", (dwReady - g_pcTime->m_dwNow) / 1000.0f);
                    ShowSceneMessage(cText);
                    continue;
                }
                DWORD dwNeeded = pcMissile->m_dwAccuracy;
                if (pcArena->GetPercentLock(0xff) < dwNeeded)
                {
                    g_pcSound->Play(0x11, false, true);
                    ShowSceneMessage("Insufficient missile lock level");
                    continue;
                }
                CGfxObj* pcGfx = pcTgt->GetLabel();
                if (pcTgtSystem && GetGfxLink(pcTgtSystem))
                    pcGfx = GetGfxLink(pcTgtSystem);
                if (pcGfx)
                {
                    D3DVECTOR* pvFrom = pcShip->GetLabel()->GetWorldPos();
                    D3DVECTOR* pvTo = pcGfx->GetWorldPos();
                    float fX = pvTo->x - pvFrom->x;
                    float fY = pvTo->y - pvFrom->y;
                    float fZ = pvTo->z - pvFrom->z;
                    int iDist = (int)sqrtf(fX * fX + fY * fY + fZ * fZ);
                    iDist -= (int)pcGfx->m_fRadius;
                    if (iDist < (int)(m_fMinLaunchDist != 0.0f ? m_fMinLaunchDist : (float)pcMissile->m_dwMinRange))
                    {
                        g_pcSound->Play(0x11, false, true);
                        ShowSceneMessage("Too close for missile launch");
                        continue;
                    }
                }
                sFire.m_fLock = pcArena->GetPercentLock(0xff);
            }
            else
                sFire.m_fLock = 100.0f;
            sFire.m_dwTarget = pcTgt->m_dwNetId;
            sFire.m_dwOwner = pcShip->m_dwNetId;
            sFire.m_iCount = iCount;
#line 9045
            AOA_ASSERT(pcAttachment->GetName().GetASCIILength() <= SFireMissile::ceMaxNameSize);
            pcAttachment->GetName().GetASCII(sFire.m_szVesselName);
#line 9048
            AOA_ASSERT(pcMount->GetName().GetASCIILength() <= SFireMissile::ceMaxNameSize);
            pcMount->GetName().GetASCII(sFire.m_szSystemName);
            if (!pcShip->m_bInvulnerable || m_iLaunchCount)
            {
                if (pcAttachment->AddCount(-iCount) <= 0)
                {
                    if (pcMount->CycleMissileSlot(true))
                        bMore = true;
                    else
                        pcMount->m_bArmed = false;
                }
                else
                    bMore = true;
            }
            if (pcTgtSystem)
            {
                if (pcTgtSystem->m_dwId > 0x1000)
                {
                    g_cLog.Printf("WARNING (LaunchActiveMissiles) Tgt(%s) sel system ID is too high (%d)", pcTgt->m_szName, pcTgtSystem->m_dwId);
                    sFire.m_wSystemId = 0;
                }
                sFire.m_wSystemId = (WORD)pcTgtSystem->m_dwId;
            }
            else
                sFire.m_wSystemId = 0;
            memset(sFire.m_adwIds, 0, sizeof(sFire.m_adwIds));
            if (bSelf && pcShip->IsChatEnabled())
                g_pcComm->SendFireMissile(&sFire, 0);
            else
                OnReceiveMissileLaunch(&sFire);
            iLaunched += iCount;
            uTotal = uNewTotal;
        }
        if (iLaunched)
            pcMount->m_dwLaunchTime = g_pcTime->m_dwNow;
    }
    if (!bMore)
    {
        // nothing is ready any more: arm the first slot that still has some
        for (pcMount = (CMountSystemData*)pcSystems->GetFirstMount(OBJCLASS_MISSILE); pcMount && !bMore;
             pcMount = (CMountSystemData*)pcSystems->GetNextMount())
        {
            for (CMountSlot* pcSlot = pcMount->FindSlot(OBJCLASS_MISSILE); pcSlot; pcSlot = pcMount->GetNextSlot())
            {
                if (pcSlot->m_iLoaded)
                {
                    pcMount->m_bArmed = true;
                    pcSlot->m_iSelected = 1;
                    pcSlot->m_bChanged = true;
                    bMore = true;
                    break;
                }
            }
        }
    }
    if (bSelf && uTotal)
    {
        pcArena->SetPercentLock(0.0f, 0xff);
        pcArena->SetWindowFlag(0, 0xff);
    }
    return uTotal;
}

// FUNCTION: AOA_2_8_0 0x4b39c0
// ?OnReceiveMissileLaunch@CAOAWorld@@QAEXPAUSObjectMissile@@@Z
void CAOAWorld::OnReceiveMissileLaunch(SObjectMissile* psLaunch)
{
    CGameShip* pcFrom;
    if (psLaunch->m_dwOwner == GetSelf()->m_dwNetId)
    {
        pcFrom = GetSelf();
        g_pcSound->SetVolume(2, 0xff);
        g_pcSound->SetPan(2, 0);
        g_pcSound->Play(2, 0, 1);
    }
    else
    {
        pcFrom = FindShipByNetId(psLaunch->m_dwOwner);
        if (!pcFrom)
        {
            g_cLog.Printf("WARNING CAOAWorld::OnReceiveMissileLaunch pcFrom was null");
            return;
        }
        if (g_pcSound->IsAudible(2, &GetSelf()->m_sState, &pcFrom->m_sState))
            g_pcSound->Play(2, 0, 1);
    }
    CGameShip* pcTgt;
    if (psLaunch->m_dwTarget == GetSelf()->m_dwNetId)
        pcTgt = GetSelf();
    else
        pcTgt = FindShipByNetId(psLaunch->m_dwTarget);
    if (!pcTgt)
    {
        g_cLog.Printf("WARNING CAOAWorld::OnReceiveMissileLaunch pcTgt was null");
        return;
    }
    if (!pcTgt->m_bActive)
    {
        g_cLog.Printf("WARNING CAOAWorld::OnReceiveMissileLaunch pcTgt was not active");
        return;
    }
    if (!pcFrom->m_bActive)
    {
        g_cLog.Printf("WARNING CAOAWorld::OnReceiveMissileLaunch pcFrom was not active");
        return;
    }
    for (int i = 0; i < psLaunch->m_iCount; i++)
    {
        CGameShip* pcMissile = AllocNewObject(OBJECT_MISSILE, -1, psLaunch->m_adwIds[i]);
        if (!pcMissile)
            g_cLog.Printf("WARNING ::ReceiveFireMissile caused null pcMissile # [0x%08X]", psLaunch->m_adwIds[i]);
        else
            ObjectToMissile(pcMissile, psLaunch);
    }
}
// FUNCTION: AOA_2_8_0 0x4b3d30
// ?LoadObjectMissiles@CAOAWorld@@QAEXPAVCGameShip@@PBDH@Z
void CAOAWorld::LoadObjectMissiles(CGameShip* pcObject, const char* pcType, int iCount)
{
    CSceneObj* psType = g_cResMgr.FindObjType(pcType);
    if (!psType)
    {
        g_cLog.Printf("ERROR[LoadObjectMissiles]: Unable to find missile object type (%s).", pcType);
        return;
    }
    if (psType->m_iObjClass != OBJCLASS_MISSILE)
    {
        g_cLog.Printf("WARNING[LoadObjectMissiles]: Missile(%s) is not a valid missile object.", pcType);
        return;
    }
    CSceneObj* pcSystems = pcObject->m_pcSceneObj;
    for (CMountSystemData* pcMount = (CMountSystemData*)pcSystems->GetFirstMount(OBJCLASS_MISSILE); pcMount;
         pcMount = (CMountSystemData*)pcSystems->GetNextMount())
    {
        // the original passes the ship's systems here, not psType
        CMountSlot* pcSlot = pcMount->FindFreeSlot(pcSystems);
        if (pcSlot)
        {
            pcSlot->SetType(psType);
            pcSlot->m_iCount = iCount;
            pcSlot->m_bChanged = true;
            pcSlot->SetCount(iCount);
            return;
        }
    }
}

// FUNCTION: AOA_2_8_0 0x4b3de0
// ?LoadMissionGroupSquadMembers@CAOAWorld@@QAEXPAUSMissionGroup@@K@Z
void CAOAWorld::LoadMissionGroupSquadMembers(SMissionGroup* psGroup, DWORD dwArg)
{
    if (m_bServer || GetSelf()->m_dwGroup)
        return;
    CGamePlayer* pcPlayer = GetSelf()->m_pPlayer;
    SSquadData* psSquad = GetSquadMgr()->FindSquadById(pcPlayer->m_dwSquad);
    if (!psSquad)
        return;
    CPlayer* pcSelf = GetSelf();
    for (unsigned int i = 0; i < psGroup->m_cMembers.m_uCount; i++)
    {
        if (strcmp(psSquad->m_cName.Str(), psGroup->m_cMembers.m_pacList[i].m_cSquad.Str()) == 0)
        {
            CTeam* pcTeam = m_pcteamHdlr->Find(psGroup->m_cTeam.m_pcStr);
            SetObjectTeam(pcSelf, (STeamName*)pcTeam);
            if (psGroup->m_cWaypoints.m_uCount == 0)
                g_cLog.Printf("WARNING CAOAWorld::LoadMissionGroupSquadMembers no waypoints [%s]",
                              psGroup->m_cName.Str());
            else
                pcSelf->m_sState.SetPos((float)(int)psGroup->m_cWaypoints.m_pacList[0].m_dwX,
                                           (float)(int)psGroup->m_cWaypoints.m_pacList[0].m_dwY,
                                           (float)(int)psGroup->m_cWaypoints.m_pacList[0].m_dwZ);
            SShipMission sData;
            sData.m_pcMission = m_pcMission;
            sData.m_psGroup = psGroup;
            pcSelf->SetMission(&sData);
            m_pcMission->AddShip(pcSelf, psGroup->m_cName.Str());
            SetShipGroup((SShipGroup*)psGroup, dwArg, pcSelf);
        }
    }
}

// FUNCTION: AOA_2_8_0 0x4b40d0
// ?LoadMissionGroupBots@CAOAWorld@@QAEXPAUSMissionGroup@@K@Z
void CAOAWorld::LoadMissionGroupBots(SMissionGroup* psGroup, DWORD dwArg)
{
    if (!m_bServer && !m_bOffline)
        return;
    float fZ = 0.0f;
    SLoadObject sObject;
    memset(&sObject, 0, sizeof(sObject));
    strcpy(sObject.m_szDataBaseName, "AoAObjects.odb");
    psGroup->m_pcLeader = NULL;
    for (unsigned int i = 0; i < psGroup->m_cMembers.m_uCount; i++)
    {
        strcpy(sObject.m_szName, psGroup->m_cMembers.m_pacList[i].m_cShipName.Str());
        strcpy(sObject.m_szVesselName, psGroup->m_cMembers.m_pacList[i].m_cVessel.Str());
        if (psGroup->m_cWaypoints.m_uCount == 0)
        {
            sObject.m_fX = 0.0f;
            sObject.m_fY = 0.0f;
            sObject.m_fZ = fZ;
        }
        else
        {
            if (strncmp(sObject.m_szName, "Zethi Defect", 12) == 0)
            {
                sObject.m_fX = (float)(int)psGroup->m_cWaypoints.m_pacList[0].m_dwX;
                sObject.m_fY = (float)(int)psGroup->m_cWaypoints.m_pacList[0].m_dwY + 40000.0f;
                sObject.m_fZ = (float)(int)psGroup->m_cWaypoints.m_pacList[0].m_dwZ + fZ;
            }
            else
            {
                sObject.m_fX = (float)(int)psGroup->m_cWaypoints.m_pacList[0].m_dwX;
                sObject.m_fY = (float)(int)psGroup->m_cWaypoints.m_pacList[0].m_dwY;
                sObject.m_fZ = (float)(int)psGroup->m_cWaypoints.m_pacList[0].m_dwZ + fZ;
            }
        }
        sObject.m_ucOwnTeamSlot = 0;
        sObject.m_ucOtherTeamSlot = 3;
        sObject.m_iTerrainType = 14;
        CGameShip* pcShip = LoadObject(&sObject);
        fZ += 1000.0f;
        for (int j = 1; j < GetSelfCount(); j++)
        {
            CPlayer* pcSelf = &m_acSelf[j];
            if (pcSelf->IsChatEnabled() && pcSelf->m_bActive)
                g_pcComm->SendLoadObject(j, pcShip, 0);
        }
        SShipMission sData;
        sData.m_pcMission = m_pcMission;
        sData.m_psGroup = psGroup;
        pcShip->SetMission(&sData);
        pcShip->m_bAITarget = true;
        CTeam* pcTeam = m_pcteamHdlr->Find("bot");
        SObjectTeam sTeam;
        sTeam.m_dwObjectId = pcShip->m_dwNetId;
        strcpy(sTeam.m_szTeam, "bot");
        sTeam.m_bEnabled = true;
        if (!pcTeam)
            sTeam.m_dwTeamTag = 0;
        else
            sTeam.m_dwTeamTag = pcTeam->m_dwTag;
        ObjectToTeam(&sTeam);
        m_pcMission->AddShip(pcShip, psGroup->m_cName.Str());
        if (psGroup->m_cMembers.m_uCount > 1)
        {
            if (i > 0)
            {
                pcShip->m_iFormation = 1;
                pcShip->m_iFormationSlot = i;
                pcShip->m_fSpacing = 500.0f;
            }
            else
                psGroup->m_pcLeader = pcShip;
        }
        SetShipGroup((SShipGroup*)psGroup, dwArg, pcShip);
    }
}

// FUNCTION: AOA_2_8_0 0x4b4490
// ?SetShipGroup@CAOAWorld@@QAEXPAUSShipGroup@@KPAVCGameShip@@@Z
void CAOAWorld::SetShipGroup(SShipGroup* psGroup, DWORD dwArg, CGameShip* pcShip)
{
    if (!psGroup || !pcShip)
        return;
    pcShip->SetGroup((DWORD)psGroup, dwArg);
    unsigned short i;
    for (i = 0; i < m_usMaxObjects; i++)
    {
        if (m_acShips[i].m_dwGroup && ((SShipGroup*)m_acShips[i].m_dwGroup)->m_dwId == psGroup->m_dwId &&
            &m_acShips[i] != pcShip)
        {
            m_acShips[i].GetMission()->m_cNeighbours.Add(pcShip);
            pcShip->GetMission()->m_cNeighbours.Add(&m_acShips[i]);
        }
    }
    for (i = 1; i < m_ucMaxPlayers; i++)
    {
        if (m_acSelf[i].m_dwGroup && ((SShipGroup*)m_acSelf[i].m_dwGroup)->m_dwId == psGroup->m_dwId &&
            &m_acSelf[i] != pcShip)
        {
            m_acSelf[i].GetMission()->m_cNeighbours.Add(pcShip);
            pcShip->GetMission()->m_cNeighbours.Add(&m_acSelf[i]);
        }
    }
}

// Takes pcShip off its neighbours' lists and empties its own.
// FUNCTION: AOA_2_8_0 0x4b46b0
// ?ClearNeighbours@CAOAWorld@@QAEXPAVCGameShip@@@Z
void CAOAWorld::ClearNeighbours(CGameShip* pcShip)
{
    if (!pcShip || !pcShip->m_psMission)
        return;
    for (unsigned int i = 0; i < pcShip->m_psMission->m_cNeighbours.m_uCount; i++)
    {
        SShipMission* psOther = pcShip->m_psMission->m_cNeighbours.m_pacList[i]->m_psMission;
        if (psOther)
        {
            for (unsigned int j = 0; j < psOther->m_cNeighbours.m_uCount; j++)
            {
                if (psOther->m_cNeighbours.m_pacList[j] == pcShip)
                {
                    psOther->m_cNeighbours.Remove(j, j);
                    break;
                }
            }
        }
    }
    pcShip->m_psMission->m_cNeighbours.Remove(-1, -1);
}

// FUNCTION: AOA_2_8_0 0x4b47e0
// ?ProcessWingTarget@CAOAWorld@@QAEXPAUSWingTarget@@@Z
void CAOAWorld::ProcessWingTarget(SWingTarget* psTarget)
{
    CTargetFilter cFilter;
    cFilter.SetAll(true);
    if (GetSelf()->GetTeam()->GetOwner())
        g_cLog.Printf("My WingLeader is %s", GetSelf()->GetTeam()->m_pcOwner->GetName());
    else
        g_cLog.Printf("My WingLeader is NULL");
    if (FindPlayer(psTarget->m_dwFrom))
        g_cLog.Printf("Dude giving me orders is %s", FindPlayer(psTarget->m_dwFrom)->GetName());
    else
        g_cLog.Printf("Dude giving me orders is NULL");
    if (FindPlayer(psTarget->m_dwFrom) == GetSelf()->GetTeam()->GetOwner())
    {
        switch (psTarget->m_byOrder)
        {
        default:
            g_pcScene->MessageFrom(psTarget->m_dwFrom, &cFilter, "Do something you don't know how to do.");
            break;
        case SWingTarget::ORDER_ATTACK:
            g_pcScene->MessageFrom(psTarget->m_dwFrom, &cFilter, "Make yourself useful, kill somebody.");
            break;
        case SWingTarget::ORDER_FORM_UP:
            g_pcScene->MessageFrom(psTarget->m_dwFrom, &cFilter, "Get up on my wing bitch!");
            break;
        }
    }
    else
        g_pcScene->MessageFrom(psTarget->m_dwFrom, &cFilter, "I'm not your leader, but do what I say anyway");
}

// Empty in the original, folded with 0x4010f0.
void CAOAWorld::LoadTune(char* pcFile)
{
}
