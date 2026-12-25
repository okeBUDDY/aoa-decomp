// FLAGS: /MD /W3 /GX /O2 /Ob2 /DWIN32 /DNDEBUG /D_WINDOWS /D_AFXDLL /D_MBCS
// CAoAGame (AoA_World.cpp). Only the functions recovered so far.
#define LINKLIST_DEFINE_FIND
#define LINKLIST_DEFINE_ADDID
#include "StdAfx.h"
#include "AoAScene.h"
#include "AoAGame.h"
#include "../UtilCode/Random.hpp"
#include "AoAClient.h"
#include "AOAStationDlg.h"
#include "ClientComm.h"
#include "../AoAIncludeCode/ResMgr.hpp"
#include "../AoAIncludeCode/PlayerLoginInfo.hpp"
#include "../AoADBaseCode/GunSystemData.hpp"
#include "../AoADBaseCode/TunedSystemData.hpp"
#include "../UtilCode/Timer.hpp"
#include "../AoAIncludeCode/AoA_Gunshot.hpp"
#include "../AoAAICode/AIScript.hpp"

extern CResMgr g_cResMgr;          // 0x5e4200
extern CTimer* g_pTimer;           // 0x5e350c
extern CRandom* g_pRandom;         // 0x5e34ec
static SLoadPlayer g_sLastPlayer;     // 0x5e3b60 the last one that LoadPlayer took (placeholder name)

// FUNCTION: 0x4aee60
void CAoAGame::NotifyTracker(DWORD dwArg)
{
    if (m_pcTracker)
        m_pcTracker->Notify(GetSelf(), dwArg, 0);
}

// FUNCTION: 0x4b2200
void CAoAGame::TrackObject(DWORD dwId, DWORD dwArg)
{
    if (m_pcTracker)
        m_pcTracker->Track(FindShipByNetId(dwId), GetSelf(), dwArg);
}

// FUNCTION: 0x4a8630 ?SetObjectDormant@CAoAGame@@QAEXPAVCGameShip@@H@Z
void CAoAGame::SetObjectDormant(CGameShip* pcObj, int iState)
{
    if (!pcObj)
    {
        g_cLog.Printf("WARNING -- CAOAWorld::SetObjectDormant null pcObj");
        return;
    }
    pcObj->m_iUnk1c0 = iState;
    if (m_bUnkddb00)
    {
        for (int i = 1; i < m_ucGameType; i++)
        {
            if (m_acSelf[i].IsChatEnabled())
                g_pClientComm->SendObjectDormant(i, (unsigned short)pcObj->m_dwNetId, iState);
        }
    }
    else
        g_pClientComm->SendShipKilled(0, pcObj);
}

// FUNCTION: 0x4b2340 ?RechargeShip@CAoAGame@@QAEXPAVCGameShip@@@Z
void CAoAGame::RechargeShip(CGameShip* pcShip)
{
    CObjectSystems* pcSystems = pcShip->m_pcSystems;
    if (!pcSystems)
        return;
    for (CPtrDNode<CShipSystem>* pcNode = pcSystems->m_cSystems.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
    {
        CShipSystem* pcSystem = pcNode->m_pcItem;
        if (pcSystem->IsGunSystem())
        {
            pcSystem->m_f80 = pcSystem->GetF78();
            ((CGunShipSystem*)pcSystem)->m_iF4 = -1;
        }
        pcSystem->SetEnabled(true);
        pcSystem->m_fLevel = pcSystem->GetMax();
    }
    CMountShipSystem* pcMount = (CMountShipSystem*)pcSystems->GetFirstMount(OBJCLASS_MISSILE);
    if (pcMount)
    {
        pcMount->m_bUnkDD = true;
        CMountSlot* pcSlot = pcMount->FindSlot(OBJCLASS_MISSILE);
        if (pcSlot)
        {
            pcSlot->m_iUnk4c = 1;
            pcSlot->m_bChanged = true;
        }
    }
}

// Which of the own ship's guns are firing, one bit per gun.
DWORD g_dwGunsFiring;              // 0x5e4284

// Stores the own ship's control bits; when the fire bit is off the peer's
// firing state is reset and the server told.
static inline void SetSelfControls(CGameSelf* pcSelf, DWORD dwBits)
{
    pcSelf->m_sState.m_dwControls |= dwBits;
    if (!(pcSelf->m_sState.m_dwControls & 0x40) && pcSelf->IsChatEnabled())
    {
        pcSelf->m_pNet->m_psFire->m_dwUnk138 = 0;
        pcSelf->m_pNet->m_psFire->m_dwUnkA0 = 0;
        g_pClientComm->Unknown48b5f0(3);
    }
}

// FUNCTION: 0x4b2c10 ?SetSelfGunState@CAoAGame@@QAEXH_N@Z
void CAoAGame::SetSelfGunState(int iGun, bool bOn)
{
    CGameSelf* pcSelf = GetSelf();
    CObjectSystems* pcSystems = pcSelf->m_pcSystems;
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
        g_pClientComm->Unknown48b5f0(0x15);
}

// FUNCTION: 0x4b0660 ?SetArenaList@CAoAGame@@QAEXPAUSArenaListEntry@@I@Z
void CAoAGame::SetArenaList(SArenaListEntry* psEntries, unsigned int uCount)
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

// FUNCTION: 0x4b0a10 ?SetObjectToNumberTeam@CAoAGame@@QAEXPAVCGameShip@@H@Z
void CAoAGame::SetObjectToNumberTeam(CGameShip* pcShip, int iNumber)
{
    char szTeam[32];
    for (; iNumber < 9999; iNumber++)
    {
        sprintf(szTeam, "%d", iNumber);
        if (!m_pTeams->Find(szTeam))
        {
            SetObjectTeam(pcShip, szTeam, 0);
            return;
        }
    }
}

// Moves pcShip on: projected for pcViewer when there is a view, else only
// brought up to the timer's time.
static inline void UpdateUnseenShip(CGameShip* pcShip, CGameSelf* pcViewer, DWORD dwFrameTime,
                                    CDx7Api::SView* pView)
{
    if (!pView || pView->m_fUnk98 == 0.0f)
        pcShip->Update2(g_pTimer->m_dwNow);
    else
    {
        pcShip->Update(dwFrameTime);
        pcShip->Project(pcViewer, pView, 0);
    }
}

// FUNCTION: 0x4b3030 ?UpdateActiveTerrain@CAoAGame@@QAEXKPAUSView@CDx7Api@@@Z
void CAoAGame::UpdateActiveTerrain(DWORD dwFrameTime, CDx7Api::SView* pView)
{
    CGameSelf* pcSelf = GetSelf();
    for (unsigned int i = 0; i < m_cTableShips.m_uCount; i++)
    {
        if (!pView || pView->m_fUnk98 == 0.0f)
            m_cTableShips.m_pacList[i]->Update2(g_pTimer->m_dwNow);
        else
        {
            m_cTableShips.m_pacList[i]->Update(dwFrameTime);
            m_cTableShips.m_pacList[i]->Project(pcSelf, pView, 0);
        }
    }
    if (m_pShips)
    {
        for (CGameShip* pcShip = m_pShips->m_pFirst; pcShip; pcShip = pcShip->m_pNext)
        {
            switch (pcShip->m_iUnk1d8)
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
                g_cLog.Printf("WARNING ::UpdateActiveTerrain Impossible default [%d]", pcShip->m_iUnk1d8);
                break;
            }
        }
    }
}

// FUNCTION: 0x4b23d0 ?UpdateTimers@CAoAGame@@QAEXXZ
void CAoAGame::UpdateTimers()
{
    m_pcAllies->Update(30);
    if (g_pTimer->m_dwNow > m_dwUnkddcc8)
    {
        m_dwUnkddcc8 += 1000;
        if (m_bMissionRunning)
            m_dwUnkddcd0++;
        SAlliesTick sTick;
        sTick.m_dwUnk00 = 0;
        sTick.m_dwTime = g_pTimer->m_dwNow;
        m_pcAllies->ProcessEvent(&sTick);
    }
    if (g_pTimer->m_dwNow > m_dwNextUpdate)
    {
        m_dwNextUpdate = g_pTimer->m_dwNow + 1500;
        Update4b2460();
    }
}

#pragma auto_inline(off)
// FUNCTION: 0x4b2460 ?Update4b2460@CAoAGame@@QAEXXZ
void CAoAGame::Update4b2460()
{
    for (unsigned int i = 0; i < m_cMissions.m_uCount; i++)
    {
        CMission* pcMission = m_cMissions.m_pList[i];
        int j;
        for (j = 0; j < (int)pcMission->m_cGroups.m_uCount; j++)
            Update4b2740(pcMission, &pcMission->m_cGroups.m_pacList[j]);
        for (j = 0; j < (int)pcMission->m_cShips.m_uCount; j++)
            Update4b28f0(pcMission, pcMission->m_cShips.m_pacList[j]);
    }
}
#pragma auto_inline(on)

// FUNCTION: 0x4a7b40 ?Update4a7b40@CAoAGame@@QAEXH@Z
void CAoAGame::Update4a7b40(int iArg)
{
    if (m_pcWarningIndicatorNotify == NULL)
        return;
    DWORD i;
    for (i = 0; i < m_ucGameType; i++)
    {
        CGameShipLabel* pcLabel = m_acSelf[i].m_pLabel;
        m_acSelf[i].m_bInWarningRange = false;
        if (pcLabel && (DWORD)pcLabel->m_fUnk168 < 20000 &&
            (m_acSelf[i].m_sState.m_dwControls & 0x40))
        {
            m_acSelf[i].m_bInWarningRange = IsInWarningRange(&m_acSelf[i].m_sState, &GetSelf()->m_sState);
            if (m_acSelf[i].m_bInWarningRange)
                m_pcWarningIndicatorNotify->OnShipInRange(&m_acSelf[i]);
        }
    }
    for (i = 0; i < m_usLimit; i++)
    {
        CGameShipLabel* pcLabel = m_acShips[i].m_pLabel;
        m_acShips[i].m_bInWarningRange = false;
        if (pcLabel && (DWORD)pcLabel->m_fUnk168 < 20000 &&
            (m_acShips[i].m_sState.m_dwControls & 0x40))
        {
            m_acShips[i].m_bInWarningRange = IsInWarningRange(&m_acShips[i].m_sState, &GetSelf()->m_sState);
            if (m_acShips[i].m_bInWarningRange)
                m_pcWarningIndicatorNotify->OnShipInRange(&m_acShips[i]);
        }
    }
}

// FUNCTION: 0x4aee90
void CAoAGame::Update()
{
    if (m_pcTracker)
        m_pcTracker->Update();
    CGameShip* pcTarget = g_pScene->m_pcPilot->m_pTarget;
    if (pcTarget && pcTarget->m_iUnk1d8 == 11)
        g_pScene->Fn4554d0(10.0f);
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
    if (pcTarget && pcTarget->m_pLabel && pcTarget->m_pLabel->m_fUnk168 < 1500.0f &&
        pcTarget->m_iUnk1d8 == 11 && !bDocked)
    {
        if (GetSelf()->m_sState.m_fSpeed > 1000.0f)
        {
            ShowSceneMessage("You are travelling to fast to dock");
            return;
        }
        DockObject(GetSelf(), pcTarget);
        ShowSceneMessage("Docked, You may change ships without penalty");
        GetSelf()->m_bUnk394 = false;
        g_pSound->Fn4937e0(0x36, 0);
        return;
    }
    if (pcTarget && pcTarget->m_pLabel && pcTarget->m_pLabel->m_fUnk168 < 1500.0f &&
        pcTarget->m_iUnk1d8 == 12 && !bDocked)
    {
        g_pClientComm->RequestResupply(GetSelf(), pcTarget->m_szName);
        return;
    }
    for (unsigned short i = 0; i < m_usLimit; i++)
    {
        if (m_acShips[i].m_iUnk1d8 == 11 && m_acShips[i].m_pLabel &&
            m_acShips[i].m_pLabel->m_fUnk168 < m_fNearRange && m_acShips[i].m_iUnk1c0 == -1)
        {
            if (!m_acShips[i].m_bNearNotified)
            {
                ShowSceneMessage("Near Dock, command: /dock to resupply");
                m_acShips[i].m_bNearNotified = true;
            }
        }
        else if (m_acShips[i].m_iUnk1d8 == 12 && m_acShips[i].m_pLabel &&
                 m_acShips[i].m_pLabel->m_fUnk168 < m_fNearRange && m_acShips[i].m_iUnk1c0 == -1)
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

// FUNCTION: 0x4afbf0
void CAoAGame::ToggleInvulnerable()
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

// FUNCTION: 0x4afc30 ?PlayLockWarning@CAoAGame@@QAEHXZ
int CAoAGame::PlayLockWarning()
{
    int iCount = 0;
    float fNearest = 2e9f;
    for (unsigned short i = 0; i < m_usLimit; i++)
    {
        CGameShip* pcShip = &m_acShips[i];
        if (pcShip->m_bUnk223 && pcShip->m_bUnk1ed && pcShip->m_pcUnk2bc == GetSelf())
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
        g_pSound->Play(3, 0, 1);
        float fDelay = fNearest * 0.04f;
        if (fDelay < 100.0f)
            fDelay = 100.0f;
        else if (fDelay > 1000.0f)
            fDelay = 1000.0f;
        return (int)fDelay;
    }
    return 500;
}

// FUNCTION: 0x4af0e0
void CAoAGame::SetObjectTeam(CGameShip* pcShip, const char* pcTeam, DWORD dwTag)
{
    if (pcShip && pcTeam)
    {
        SObjectTeam sRequest;
        sRequest.m_dwObjectId = pcShip->m_dwNetId;
        sRequest.m_dwTeamTag = dwTag;
        strcpy(sRequest.m_szTeam, pcTeam);
        sRequest.m_bUnk2d = true;
        ObjectToTeam(&sRequest);
    }
}

// FUNCTION: 0x4af150
void CAoAGame::SetObjectTeam(CGameShip* pcShip, const STeamName* pTeam)
{
    if (pcShip && pTeam)
    {
        SObjectTeam sRequest;
        sRequest.m_dwObjectId = pcShip->m_dwNetId;
        sRequest.m_dwTeamTag = pTeam->m_dwTag;
        strcpy(sRequest.m_szTeam, pTeam->m_szName);
        sRequest.m_bUnk2d = true;
        ObjectToTeam(&sRequest);
    }
}

#pragma auto_inline(off)
// FUNCTION: 0x4af420
bool CAoAGame::IsSelfShip(CGameShip* pcShip)
{
    if (!pcShip)
        return false;
    return (pcShip->m_dwNetId & 0x80000000) ? true : false;
}

#pragma auto_inline(on)

// FUNCTION: 0x4b0470
void CAoAGame::SetupTfcGame(int bTfc)
{
    if (bTfc)
        g_cLog.Printf("setting up TFC game, client-side");
}

// FUNCTION: 0x4b0570
void CAoAGame::DockObject(CGameSelf* pcSelf, CGameShip* pcDock)
{
    if (!pcSelf)
    {
        g_cLog.Printf("WARNING CAOAWorld::DockObject NULL pcObj");
        return;
    }
    if (!pcDock)
    {
        g_cLog.Printf("WARNING CAOAWorld::DockObject NULL pcDockingWith");
        return;
    }
    if (pcSelf->m_bDocked)
        return;
    pcSelf->m_sState.SetVelocity(0, 0, 0);
    pcSelf->m_bDocked = true;
    switch (pcDock->m_iUnk1d8)
    {
    case 11:
        break;
    case 12:
        g_pClientComm->RequestResupply(pcSelf, pcDock->m_szName);
        break;
    default:
        g_cLog.Printf("CAOAWorld::DockObject Docking with unknown object [0x%08X:%s]:%d",
                      pcDock->m_dwNetId, pcDock->m_szName, pcDock->m_iUnk1d8);
        break;
    }
}

// FUNCTION: 0x4b0620
void CAoAGame::UnDockObject(CGameShip* pcObj)
{
    if (!pcObj)
    {
        g_cLog.Printf("WARNING CAOAWorld::UnDockObject NULL pcObj");
        return;
    }
    if (pcObj->m_bDocked)
        pcObj->m_bDocked = false;
}

// FUNCTION: 0x4b09f0
CGameShip* CAoAGame::GetTableShip(DWORD i)
{
    if (i < m_cTableShips.m_uCount)
        return m_cTableShips.m_pacList[i];
    return NULL;
}

// FUNCTION: 0x4b1230
void CAoAGame::IncPlayerUnk3c()
{
    CGamePlayer* pPlayer = GetSelf()->m_pPlayer;
    if (pPlayer)
        pPlayer->m_dwUnk3c++;
}

// FUNCTION: 0x4b1240
void CAoAGame::IncPlayerUnk40()
{
    CGamePlayer* pPlayer = GetSelf()->m_pPlayer;
    if (pPlayer)
        pPlayer->m_dwUnk40++;
}

// FUNCTION: 0x4aa1d0
void CAoAGame::SetParam(SGameParam* psParam)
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
        m_fTurretOcv = psParam->m_fValue * 0.01f;
    else
        g_cLog.Printf("CAOAWorld::SetParam [%s] to [%f] NOT UNDERSTOOD", psParam->m_acName, psParam->m_fValue);
    g_cLog.Printf("CAOAWorld::SetParam [%s] to [%f]", psParam->m_acName, psParam->m_fValue);
}

// FUNCTION: 0x4aedf0
void CAoAGame::UpdateTerrain()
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

// FUNCTION: 0x4b1a60
void CAoAGame::MarkPlayer(DWORD dwGroup, DWORD dwId)
{
    for (char i = 0; i < m_ucGameType; i++)
    {
        if (m_acSelf[i].m_bUnk223)
        {
            CGamePlayer* pPlayer = m_acSelf[i].m_pPlayer;
            if (pPlayer && pPlayer->m_dwUnk38 == dwGroup)
            {
                if (pPlayer->m_dwId == dwId)
                    pPlayer->m_dwFlags |= 4;
                else
                    pPlayer->m_dwFlags &= ~4;
            }
        }
    }
}

// FUNCTION: 0x4b1210
void CAoAGame::SetSelfPlayerInfo(SPlayerInfoMsg* psMsg)
{
    GetSelf()->SetPlayerInfo(&psMsg->m_cPlayer);
}

// FUNCTION: 0x4af440
void CAoAGame::SetObjectToBotTeam(CGameShip* pcShip)
{
    const CTeam* pTeam = m_pTeams->Find("bot");
    SObjectTeam sRequest;
    sRequest.m_dwObjectId = pcShip->m_dwNetId;
    strcpy(sRequest.m_szTeam, "bot");
    sRequest.m_bUnk2d = true;
    if (!pTeam)
        sRequest.m_dwTeamTag = 0;
    else
        sRequest.m_dwTeamTag = pTeam->m_dwTag;
    ObjectToTeam(&sRequest);
}

// FUNCTION: 0x4a9980 ?SetMentorMode@CAoAGame@@QAEX_N@Z
void CAoAGame::SetMentorMode(bool bOn)
{
    if (m_acSelf[0].IsChatEnabled())
        g_pClientComm->SendSetMentorMode(0, m_acSelf[0].m_dwNetId, bOn);
}

// FUNCTION: 0x4a99c0 ?SpawnMentor@CAoAGame@@QAEXPBD0MMM@Z
void CAoAGame::SpawnMentor(const char* pcName, const char* pcType, float fX, float fY, float fZ)
{
    if (GetSelf()->IsChatEnabled())
    {
        g_pClientComm->SendSpawnMentor(0, pcName, pcType, fX, fY, fZ);
        return;
    }
    OnEnterSafeZone(GetSelf());
    CGameShip* pcShip = AddAI(pcType, fX, fY, fZ, NULL);
    pcShip->m_pcOwner = GetSelf();
    pcShip->SetName(pcName, true);
    SetObjectToBotTeam(pcShip);
}

// FUNCTION: 0x4afd40
void CAoAGame::ProcessEnterPrivMode(SEnterPrivMode* psEnter)
{
    if (!psEnter)
    {
        g_cLog.Printf("WARNING CAOAWorld::ProcessEnterPrivMode null psEnter");
        return;
    }
    DWORD dwId = psEnter->m_dwObjectId;
    if (dwId && (dwId & 0x80000000))
    {
        CGameSelf* pcSelf = FindSelf(dwId);
        if (pcSelf)
            pcSelf->m_bPrivMode = true;
    }
}

// FUNCTION: 0x4afdc0
void CAoAGame::ProcessExitPrivMode(SExitPrivMode* psExit)
{
    if (!psExit)
    {
        g_cLog.Printf("WARNING CAOAWorld::ProcessEnterPrivMode null psExit");
        return;
    }
    DWORD dwId = psExit->m_dwObjectId;
    if (dwId && (dwId & 0x80000000))
    {
        CGameSelf* pcSelf = FindSelf(dwId);
        if (pcSelf)
            pcSelf->m_bPrivMode = false;
    }
}

// The static init (ctor inlined + atexit) and its atexit destructor.
// FUNCTION: 0x4b0c90
// FUNCTION: 0x4b0cb0
static CTeam s_cErrTeam;    // 0x5e3d58

// FUNCTION: 0x4b0cc0
CTeam* CAoAGame::GetTeamByTeamTag(DWORD dwTag)
{
    if (!m_pTeams)
    {
        g_cLog.Printf("PANIC -- CAOAWorld::GetTeamByTeamTag m_pcteamHdlr NULL");
        return NULL;
    }
    CTeam* pTeam = m_pTeams->FindByTag(dwTag);
    if (pTeam)
        return pTeam;
    s_cErrTeam.m_dwTag = dwTag;
    strcpy(s_cErrTeam.m_szName, "-ERR-");
    s_cErrTeam.m_pcOwner = GetSelf();
    return &s_cErrTeam;
}

// FUNCTION: 0x4af1c0
void CAoAGame::ObjectToTeam(SObjectTeam* pRequest)
{
    DWORD dwId = pRequest->m_dwObjectId;
    CGameShip* pcObj = NULL;
    pRequest->m_bFound = false;
    if (dwId)
    {
        if (dwId & 0x80000000)
        {
            for (DWORD i = 0; i < m_ucGameType; i++)
                if (m_acSelf[i].m_dwNetId == dwId)
                {
                    pcObj = &m_acSelf[i];
                    break;
                }
        }
        else if (dwId & 0x40000000)
        {
            for (DWORD i = 0; i < m_usLimit; i++)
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

    CTeam* pcTeam = m_pTeams->FindByTag(pRequest->m_dwTeamTag);
    pcObj->Fn49f1a0(pRequest->m_bUnk2d != false);
    if (pcObj->m_pTeam && pcTeam == pcObj->m_pTeam)
        return;
    FindNewTeamLeader(pcObj->m_pTeam, pcObj);
    m_pTeams->Remove(pcObj);
    if (IsSelfShip(pcObj))
        m_pcTeamView->Fn4b9140(pcObj);
    if (!pcTeam)
    {
        pcTeam = m_pTeams->Create(pRequest->m_szTeam, pRequest->m_dwTeamTag);
        m_pTeams->Add(pcObj, pcTeam);
        FindNewTeamLeader(pcObj->m_pTeam, NULL);
    }
    else
    {
        m_pTeams->Add(pcObj, pcTeam);
        if (!pcTeam->m_pcOwner)
            FindNewTeamLeader(pcObj->m_pTeam, NULL);
    }
    if (m_pcTeamView->m_bActive && m_pcTeamView->Fn4b91d0(pcTeam))
    {
        // the original stores this flag to the stack before testing it
        volatile bool bSelf = (pcObj->m_dwNetId & 0x80000000) ? true : false;
        if (bSelf)
            m_pcTeamView->Fn4b9030(pcTeam, pcObj);
    }
    pcObj->Fn49eea0(GetSelf()->m_pTeam);
    if (m_bUnkddb00)
        m_pShips->Fn49a250();
    if (pcObj == GetSelf())
        SetAllAttitudesByTeam(pcObj->m_pTeam);
}

// FUNCTION: 0x4b21a0
void CAoAGame::SetPlayerName(const char* pcName)
{
    strcpy(m_szPlayerName, pcName);
}

// FUNCTION: 0x4b21d0
void CAoAGame::SetSquadName(const char* pcName)
{
    strcpy(m_szSquadName, pcName);
}

// FUNCTION: 0x4b1c00
CGameListenerList* CAoAGame::GetListenerList()
{
    if (m_pcSquadMgr == NULL)
    {
        m_pcSquadMgr = new CGameListenerList;
#line 7690
        AOA_ASSERT(m_pcSquadMgr);
        m_pcSquadMgr->SetLinker(this, 0);
    }
    return m_pcSquadMgr;
}

// FUNCTION: 0x4a4810
void CAoAGame::RegisterWarningNotify(CWarningNotify* pcNotify)
{
#line 306
    AOA_ASSERT(m_pcWarningIndicatorNotify == NULL);
    m_pcWarningIndicatorNotify = pcNotify;
}

// FUNCTION: 0x4a4850
void CAoAGame::UnregisterWarningNotify(CWarningNotify* pcNotify)
{
    if (pcNotify && m_pcWarningIndicatorNotify)
    {
#line 318
        AOA_ASSERT(m_pcWarningIndicatorNotify == pcNotify);
        m_pcWarningIndicatorNotify = NULL;
    }
}

// FUNCTION: 0x4a4a20 ?IsNearSelf@CAoAGame@@QAE_NPBU_D3DVECTOR@@@Z
bool CAoAGame::IsNearSelf(const D3DVECTOR* pvPos)
{
    float fX = (pvPos->x - GetSelf()->m_sState.m_vPos.x) * 0.1f;
    if (fX > 5000.0f)
        return false;
    float fY = (pvPos->y - GetSelf()->m_sState.m_vPos.y) * 0.1f;
    if (fY > 5000.0f)
        return false;
    float fZ = (pvPos->z - GetSelf()->m_sState.m_vPos.z) * 0.1f;
    if (fZ > 5000.0f)
        return false;
    if (fZ * fZ + fY * fY + fX * fX > 25000000.0f)
        return false;
    return true;
}

// FUNCTION: 0x4a6380 ?SetSelfThrottle@CAoAGame@@QAEXGF@Z
void CAoAGame::SetSelfThrottle(WORD wUnk10e, short sThrottle)
{
    GetSelf()->m_sState.m_wUnk10e = wUnk10e;
    GetSelf()->m_sState.m_sThrottle = sThrottle;
    NotifyViews(GAMEVIEW_SELF_CONTROLS, (int)GetSelf());
}

// FUNCTION: 0x4a6510 ?SetSelfTurnRates@CAoAGame@@QAEXPBUSTurnRates@@@Z
void CAoAGame::SetSelfTurnRates(const STurnRates* psRates)
{
    if (psRates->m_usUnkX)
    {
        m_acSelf[0].m_sState.m_usTurnUnkX = psRates->m_usUnkX;
        m_acSelf[0].m_sState.m_usTurnRateX = psRates->m_usRateX;
    }
    if (psRates->m_usUnkZ)
    {
        m_acSelf[0].m_sState.m_usTurnUnkZ = psRates->m_usUnkZ;
        m_acSelf[0].m_sState.m_usTurnRateZ = psRates->m_usRateZ;
    }
    if (psRates->m_usUnkY)
    {
        m_acSelf[0].m_sState.m_usTurnUnkY = psRates->m_usUnkY;
        m_acSelf[0].m_sState.m_usTurnRateY = psRates->m_usRateY;
    }
    NotifyViews(GAMEVIEW_SELF_CONTROLS, (int)&m_acSelf[0]);
}

// FUNCTION: 0x4a9240 ?Blend4a9240@CAoAGame@@QAEMMMMMM@Z
float CAoAGame::Blend4a9240(float fBase, float fA, float fB, float fUnused, float fWeight)
{
    if (fWeight == -1.0f)
        fWeight = m_fBlendDefault;
    float fT = fWeight / (fBase + fWeight);
    return (fT * fA - (1.0f - fT) * fB) * m_fBlendScale;
}

// FUNCTION: 0x4a9290 ?Blend4a9290@CAoAGame@@QAEMMMMM@Z
float CAoAGame::Blend4a9290(float fBase, float fScale, float fUnused, float fWeight)
{
    if (fWeight == -1.0f)
        fWeight = m_fBlendDefault;
    return (fBase + fWeight) / fWeight * fScale - fScale;
}

// FUNCTION: 0x4a90b0 ?OnObjectCreated@CAoAGame@@QAEXPAVCGameObj@@@Z
void CAoAGame::OnObjectCreated(CGameObj* pcObject)
{
    NotifyViews(GAMEVIEW_OBJECT_CREATED, (int)pcObject);
    if (m_pcTracker)
        m_pcTracker->OnObjectCreated(pcObject);
}

// FUNCTION: 0x4a9460 ?RemoveShip@CAoAGame@@QAEXG@Z
void CAoAGame::RemoveShip(unsigned short usNetId)
{
    RemoveObject(&m_acShips[usNetId]);
}

// FUNCTION: 0x4a96b0 ?RemoveObjects@CAoAGame@@QAEXPBK@Z
void CAoAGame::RemoveObjects(const DWORD* pdwIds)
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

// FUNCTION: 0x4a5be0 ?ApplyDamageToSystem@CAoAGame@@QAEXPAUSSystemDamage@@H@Z
void CAoAGame::ApplyDamageToSystem(SSystemDamage* psDamage, int iCount)
{
    for (int i = 0; i < iCount; i++, psDamage++)
    {
        CGameShip* pcObject = psDamage->m_pcObject;
        if (pcObject == NULL)
        {
            g_cLog.Printf("WARNING (ApplyDamageToSystem) receiving damage info for NULL object.");
            continue;
        }
        CObjectSystems* pcSystems = pcObject->m_pcSystems;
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
            float fDamage = psDamage->m_fDamage;
            float fArg3 = psDamage->m_fArg3;
            float fPercent;
            if (pcSystem->TakeDamage(&fPercent, &fDamage, &fArg3) && pcSystem->m_fLevel <= 0.0f)
                g_cBeams.OnSystemDestroyed(pcSystem, pcSystem->FindLink(0x51870005));
        }
    }
}

// FUNCTION: 0x4a59c0
void CAoAGame::NotifyView(IGenView* pcGenView, int iEvent, CGameShip* pShip)
{
#line 661
    AOA_ASSERT(pcGenView);
    switch (iEvent)
    {
    case 1:
        pcGenView->OnEvent1(pShip);
        break;
    case 2:
        pcGenView->OnEvent2(pShip, pShip->m_dwNetId == GetSelf()->m_dwNetId);
        break;
    case 3:
        pcGenView->OnEvent3(pShip);
        break;
    case 6:
        pcGenView->OnEvent6(pShip, pShip->m_dwNetId == GetSelf()->m_dwNetId);
        break;
    case 4:
        pcGenView->OnEvent4(pShip, pShip->m_dwNetId == GetSelf()->m_dwNetId);
        break;
    case 5:
        pcGenView->OnEvent5(pShip);
        break;
    case 7:
        pcGenView->OnEvent7(pShip);
        break;
    case 8:
        pcGenView->OnEvent8(pShip, pShip->m_dwNetId == GetSelf()->m_dwNetId);
        break;
    case 9:
        pcGenView->OnEvent9(pShip, pShip->m_dwNetId == GetSelf()->m_dwNetId);
        break;
    case 10:
        pcGenView->OnEvent10(pShip, pShip->m_dwNetId == GetSelf()->m_dwNetId);
        break;
    case 11:
        pcGenView->OnEvent11(pShip, pShip->m_dwNetId == GetSelf()->m_dwNetId);
        break;
    case 12:
        pcGenView->OnEvent12(pShip, pShip->m_dwNetId == GetSelf()->m_dwNetId);
        break;
    case 13:
        pcGenView->OnEvent13(pShip, pShip->m_dwNetId == GetSelf()->m_dwNetId);
        break;
    case 14:
        pcGenView->OnEvent14();
        break;
    }
}

// FUNCTION: 0x4a5e20 ?AddInvite@CAoAGame@@QAEXPAUSSquadInvite@@@Z
void CAoAGame::AddInvite(SSquadInvite* psInvite)
{
    if (psInvite == NULL)
    {
        g_cLog.Printf("WARNING CAOAWorld::AddInvite null psInvite");
        return;
    }
    psInvite->m_bSeen = false;
    DWORD dwOld = GetListenerList()->m_cInvites.GetCount();
    SInviteEntry sEntry;
    sEntry.m_cName.Format("%s", psInvite->m_szName);
    sEntry.m_dwId = psInvite->m_dwId;
    GetListenerList()->m_cInvites.Add(sEntry);
    g_cLog.Printf("CAOAWorld::AddInvite %ld of %ld adding %s %ld oldcount[%ld] new[%ld]",
                  psInvite->m_dwIndex, psInvite->m_dwTotal, psInvite->m_szName,
                  psInvite->m_dwId, dwOld, GetListenerList()->m_cInvites.GetCount());
}

// FUNCTION: 0x4a6070 ?AddSolicitation@CAoAGame@@QAEXPAUSSquadInvite@@@Z
void CAoAGame::AddSolicitation(SSquadInvite* psInvite)
{
    if (psInvite == NULL)
    {
        g_cLog.Printf("WARNING CAOAWorld::AddSolicitation null psInvite");
        return;
    }
    psInvite->m_bSeen = false;
    DWORD dwOld = GetListenerList()->m_cSolicits.GetCount();
    SSolicitEntry sEntry;
    sEntry.m_cName.Format("%s", psInvite->m_szName);
    sEntry.m_dwId = psInvite->m_dwId;
    GetListenerList()->m_cSolicits.Add(sEntry);
    g_cLog.Printf("CAOAWorld::AddSolicitation %ld of %ld adding %s %ld oldcount[%ld] new[%ld]",
                  psInvite->m_dwIndex, psInvite->m_dwTotal, psInvite->m_szName,
                  psInvite->m_dwId, dwOld, GetListenerList()->m_cSolicits.GetCount());
}

// FUNCTION: 0x4af4c0
void CAoAGame::SetAllAttitudesByTeam(CTeam* pcTeam)
{
    if (!pcTeam)
    {
        g_cLog.Printf("WARNING CAOAWorld::SetAllAttitudesByTeam T NULL");
        return;
    }
    unsigned int i;
    for (i = 1; i < m_ucGameType; i++)
    {
        if (m_acSelf[i].m_bUnk223)
            m_acSelf[i].Fn49eea0(pcTeam);
    }
    for (i = 0; i < m_usLimit; i++)
    {
        CGameShip* pcShip = &m_acShips[i];
        if (pcShip->m_bUnk223 && pcShip->m_bUnk304)
        {
            if ((!m_pcAllies->FindParams(pcShip) || pcShip->m_iUnk1d8 == 1) &&
                pcShip->m_iUnk1d8 != 6)
                pcShip->Fn49eea0(pcTeam);
        }
    }
}

// The original calls it out of line (SpawnMentor).
#pragma auto_inline(off)
// FUNCTION: 0x4af590 ?OnEnterSafeZone@CAoAGame@@QAEXPAVCGameSelf@@@Z
void CAoAGame::OnEnterSafeZone(CGameSelf* pcSelf)
{
    for (unsigned short i = 0; i < m_usLimit; i++)
    {
        CGameShip* pcShip = GetShip(i);
        if (pcShip->m_pcOwner == pcSelf && !pcShip->m_bUnk30e)
        {
            pcShip->m_bDead = true;
            if (m_bUnkddb00)
            {
                for (BYTE j = 1; j < m_ucGameType; j++)
                    g_pClientComm->SendShipRemoved(j, i);
            }
            else
                g_pClientComm->SendShipKilled(0, pcShip);
        }
    }
}
#pragma auto_inline(on)

// FUNCTION: 0x4b19a0
void CAoAGame::SetNewSquadLeader(SNewSquadLeader* psNewSquadLeader)
{
    if (!psNewSquadLeader)
    {
        g_cLog.Printf("CAOAWorld::SetNewSquadLeader null psNewSquadLeader");
        return;
    }
    for (BYTE i = 0; i < m_ucGameType; i++)
    {
        CGameSelf* pcSelf = &m_acSelf[i];
        if (pcSelf->m_bUnk223)
        {
            CGamePlayer* pPlayer = pcSelf->m_pPlayer;
            if (pPlayer && pPlayer->m_dwUnk38 == psNewSquadLeader->m_dwSquad)
            {
                if (pPlayer->m_dwId == psNewSquadLeader->m_dwOldLeader)
                    pPlayer->m_dwFlags &= ~4;
                else if (pPlayer->m_dwId == psNewSquadLeader->m_dwNewLeader)
                    pPlayer->m_dwFlags |= 4;
            }
        }
    }
    m_pcSquadMgr->SetLeader(psNewSquadLeader->m_dwSquad, psNewSquadLeader->m_dwNewLeader);
    m_pcSquadMgr->Refresh();
}

// FUNCTION: 0x4afb60
void CAoAGame::CheckSelfNear()
{
    if (m_bUnkddb00)
        return;
    GetSelf()->m_bSelfNear = false;
    for (BYTE i = 0; i < m_ucGameType; i++)
    {
        if (m_acSelf[i].m_bUnk223 &&
            GetSelf()->m_sState.DistanceTo(&m_acSelf[i].m_sState) < m_fSelfNearRange)
        {
            GetSelf()->m_bSelfNear = true;
            return;
        }
    }
}

// FUNCTION: 0x4b1ad0
void CAoAGame::SetObjectFlag185(SObjectFlag* psFlag)
{
    DWORD dwId = psFlag->m_dwObjectId;
    CGameShip* pcObj = NULL;
    if (!dwId)
        return;
    if (dwId & 0x80000000)
    {
        for (DWORD i = 0; i < m_ucGameType; i++)
            if (m_acSelf[i].m_dwNetId == dwId)
            {
                pcObj = &m_acSelf[i];
                break;
            }
    }
    else if (dwId & 0x40000000)
    {
        for (DWORD i = 0; i < m_usLimit; i++)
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
        pcObj->m_bUnk185 = psFlag->m_bFlag != 0;
}

// FUNCTION: 0x4b1250
void CAoAGame::ShiftScore(DWORD dwId, long lShift)
{
    CGameSelf* pcSelf = NULL;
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

// FUNCTION: 0x4b0490
void CAoAGame::PlayerSquadTransfer(SPlayerSquadTransfer* psPlayerSquadTransfer)
{
    if (!psPlayerSquadTransfer)
    {
        g_cLog.Printf("CAOAWorld::PlayerSquadTransfer null psPlayerSquadTransfer");
        return;
    }
    g_cLog.Printf("CAOAWorld::PlayerSquadTransfer");
    for (int i = 0; i < m_ucGameType; i++)
    {
        CGameSelf* pcSelf = &m_acSelf[i];
        if (pcSelf->m_bUnk223 && pcSelf->m_pPlayer &&
            pcSelf->m_pPlayer->m_dwId == psPlayerSquadTransfer->m_dwPlayer)
        {
            pcSelf->m_pPlayer->m_dwUnk38 = psPlayerSquadTransfer->m_dwSquad;
            pcSelf->m_pPlayer->m_dwFlags &= ~4;
            if (psPlayerSquadTransfer->m_dwSquad)
            {
                g_pClientComm->SetSquad(psPlayerSquadTransfer->m_dwSquad);
                if (psPlayerSquadTransfer->m_dwLeader == pcSelf->m_pPlayer->m_dwId)
                    pcSelf->m_pPlayer->m_dwFlags |= 4;
            }
            break;
        }
    }
    if (psPlayerSquadTransfer->m_dwPlayer == GetSelf()->m_pPlayer->m_dwId)
        g_pClientComm->Fn48af90();
}

// FUNCTION: 0x4b1e80
void CAoAGame::LoadMission(const char* pcName, DWORD dwUnused)
{
    m_bMissionRunning = false;
    if (!m_bUnkddb00 && !m_bUnkddb5d)
    {
        g_cLog.Printf("CLIENT- Loading mission [%s]", pcName);
        g_pClientComm->Send(pcName, 0, 1, 0);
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

// FUNCTION: 0x4a62f0
void CAoAGame::ResetHud()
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

// FUNCTION: 0x4a6930
void CAoAGame::SetSelfShip(SSelfShipData* psData)
{
    CGameSelf* pcSelf;
    if (psData->m_bySelf == 0)
    {
        pcSelf = GetSelf();
        m_fShieldShare = 0.0f;
        if (pcSelf->m_pcSystems)
        {
            CShipSystem* pcShield = pcSelf->m_pcSystems->FindByName("Shield");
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
    if (m_fShieldShare != 0.0f && GetSelf()->m_pcSystems)
    {
        CShipSystem* pcShield = GetSelf()->m_pcSystems->FindByName("Shield");
        if (pcShield)
            pcShield->m_fLevel = pcShield->m_fMax * m_fShieldShare;
    }
}

// FUNCTION: 0x4a6a00
// True when one of pcSceneObj's gun systems (group 12) is a turret (kind 0x11).
bool CAoAGame::DoesObjectHaveTurrets(CGameShip* pcSceneObj)
{
    if (!pcSceneObj)
        return false;
    CObjectSystems* pcSystems = pcSceneObj->m_pcSystems;
    if (!pcSystems)
    {
        g_cLog.Printf("WARNING ::DoesObjectHaveTurrets pcSceneObj NULL");
        return false;
    }
    for (CShipSystem* pcSys = pcSystems->Get(12); pcSys; pcSys = pcSystems->GetNext())
    {
        if (((CGunShipSystem*)pcSys)->m_dw160 == 0x11)
            return true;
    }
    return false;
}

// FUNCTION: 0x4aa140
bool CAoAGame::ChangeObjectVessel(CGameObj* pcObject, const char* szVesselName, const char* szDataBaseName)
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
    if (!LoadObjectVessel(pcObject, szVesselName, szDataBaseName))
        return false;
    return ApplyObjectVessel(pcObject);
}

// FUNCTION: 0x4b2f00
CGameSelf* CAoAGame::FindSelfById(DWORD dwId)
{
    if (dwId)
    {
        for (BYTE i = 0; i < m_ucGameType; i++)
        {
            CGamePlayer* pPlayer = m_acSelf[i].m_pPlayer;
            if (pPlayer && pPlayer->m_dwId == dwId)
                return &m_acSelf[i];
        }
    }
    return NULL;
}

// FUNCTION: 0x4b2f80
CGameShip* CAoAGame::FindObjectByName(const char* szName)
{
    if (!szName)
    {
        g_cLog.Printf("WARNING ::FindObjectByName NULL szName");
        return NULL;
    }
    for (unsigned int i = 0; i < m_usLimit; i++)
    {
        if (strcmp(m_acShips[i].m_szName, szName) == 0)
            return &m_acShips[i];
    }
    return NULL;
}
// FUNCTION: 0x4b3d30
void CAoAGame::LoadObjectMissiles(CGameShip* pcObject, const char* pcType, int iCount)
{
    SObjTypeRec* psType = g_cResMgr.FindObjType(pcType);
    if (!psType)
    {
        g_cLog.Printf("ERROR[LoadObjectMissiles]: Unable to find missile object type (%s).", pcType);
        return;
    }
    if (psType->m_iClass != OBJCLASS_MISSILE)
    {
        g_cLog.Printf("WARNING[LoadObjectMissiles]: Missile(%s) is not a valid missile object.", pcType);
        return;
    }
    CObjectSystems* pcSystems = pcObject->m_pcSystems;
    for (CMountShipSystem* pcMount = (CMountShipSystem*)pcSystems->GetFirstMount(OBJCLASS_MISSILE); pcMount;
         pcMount = (CMountShipSystem*)pcSystems->GetNextMount())
    {
        // the original passes the ship's systems here, not psType
        CMountSlot* pcSlot = pcMount->FindFreeSlot((SObjTypeRec*)pcSystems);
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


// Inline cost of a caller: VC6 shares one budget between all the inline calls of a function,
// so a function with many small accessor calls gets the big helpers out of line. SameShip
// generates no code; INLINE_SITES_8 stands for accessor calls of the original that are not
// recovered (7 to 12 of them give ApplyObjectVessel, 6 to 8 DoHaveDiedTrivia).
static inline CGameShip* SameShip(CGameShip* pcShip) { return pcShip; }
#define INLINE_SITES_3(p) SameShip(SameShip(SameShip(p)))
#define INLINE_SITES_4(p) SameShip(SameShip(SameShip(SameShip(p))))
#define INLINE_SITES_8(p) INLINE_SITES_4(INLINE_SITES_4(p))

// FUNCTION: 0x4aaaf0 ?ApplyObjectVessel@CAoAGame@@QAE_NPAVCGameObj@@@Z
bool CAoAGame::ApplyObjectVessel(CGameObj* pcObject)
{
    CGameShip* pcShip = (CGameShip*)pcObject;
    NotifyViews(GAMEVIEW_OBJECT_VESSEL, (int)pcShip);
    PrepareObject(pcShip);
    if (pcShip != GetSelf())
    {
        if (!m_bUnkddb00)
        {
            pcShip->m_bUnk1d4 = pcShip->m_pcSystems->m_iObjClass != OBJCLASS_UNK5002;
            pcShip->SetShieldPercent(100.0f);
        }
        if (pcShip->m_pcSystems)
        {
            CShipSystem* pcShield = pcShip->m_pcSystems->FindByName("Shield");
            if (pcShield)
            {
                INLINE_SITES_8(pcShip)->SetShieldPercent(pcShield->GetLevel());
                return true;
            }
        }
    }
    else
        pcShip->m_bUnk1d4 = false;
    return true;
}

// FUNCTION: 0x4a7c90 ?GetObjectA@CAoAGame@@QAEPAVCGameObj@@K_N@Z
CGameObj* CAoAGame::GetObject(DWORD dwId, bool bOnline)
{
    CGameSelf* pcSelf = AddSelf(0, dwId);
    pcSelf->m_bLostServer = bOnline;
    bool bOffline = !bOnline;
    m_bUnkddb5d = bOffline;
    m_pShips->m_bOffline = bOffline;
    m_ucUnkddd90 = !bOffline;
    return (CGameObj*)pcSelf;
}

// FUNCTION: 0x4a81a0 ?AddSelf@CAoAGame@@QAEPAVCGameSelf@@JK@Z
CGameSelf* CAoAGame::AddSelf(long lIndex, DWORD dwId)
{
    if (!dwId)
    {
        if (lIndex < 0)
        {
            for (unsigned int i = 1; i < MAX_PLAYERS; i++)
            {
                if (!m_acSelf[i].m_bUnk223)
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
    CGameSelf* pcSelf = &m_acSelf[lIndex];
    if (pcSelf->m_bUnk223 && lIndex)
    {
        g_cLog.Printf("[WARNING: AllocNewPlayer]  Player is already Active. Current tag[%x], New tag[%x]", pcSelf->m_dwNetId, dwNetId);
        RemoveSelf((BYTE)lIndex);
    }
    if (bNew)
        pcSelf->Unknown1();
    pcSelf->m_dwNetId = dwNetId;
    pcSelf->Unknown2();
    if ((BYTE)pcSelf->m_dwNetId >= m_ucGameType)
        m_ucGameType = (BYTE)pcSelf->m_dwNetId + 1;
    if (m_pcTracker)
        m_pcTracker->OnObjectCreated((CGameObj*)pcSelf);
    g_cLog.Printf("[AllocNewPlayer]: New Player (wanted 0x%08X) Tag[%d][0x%08X] [%s]", dwId, lIndex, pcSelf->m_dwNetId, pcSelf->m_szName);
    NotifyViews(GAMEVIEW_SELF_ADDED, (int)pcSelf);
    return pcSelf;
}

// FUNCTION: 0x4a48a0 ?IsInWarningRange@CAoAGame@@QAE_NPAUSShipState@@0@Z
bool CAoAGame::IsInWarningRange(SShipState* psShip, SShipState* psSelf)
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
            float fMoveZ = psSelf->m_vUnk0e8.z - psShip->m_vUnk054.z;
            float fMoveY = psSelf->m_vUnk0e8.y - psShip->m_vUnk054.y;
            float fMoveX = psSelf->m_vUnk0e8.x - psShip->m_vUnk054.x;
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

// FUNCTION: 0x4a5bc0 ?Update4a5bc0@CAoAGame@@QAEXPAVCGameSelf@@@Z
void CAoAGame::Update4a5bc0(CGameSelf* pcSelf)
{
    m_pIdList->ProcessZones(pcSelf);
}

// FUNCTION: 0x4a5d10 ?AddSelfEntry@CAoAGame@@QAEXABUSShipListEntry@@@Z
void CAoAGame::AddSelfEntry(const SShipListEntry& rsEntry)
{
    GetSelf()->m_cUnk33c.Add(rsEntry);
}

// FUNCTION: 0x4a62c0 ?SetUnk4a62c0@CAoAGame@@QAEX_N@Z
void CAoAGame::SetUnk4a62c0(bool bOffline)
{
    m_bUnkddb5d = bOffline;
    m_pShips->m_bOffline = bOffline;
    m_ucUnkddd90 = !bOffline;
}

// FUNCTION: 0x4a66e0 ?RefillSelf@CAoAGame@@QAEXH@Z
void CAoAGame::RefillSelf(int iSelf)
{
    m_acSelf[iSelf].Refill();
}

// Makes sure that pcShip has an AI, and each of its turrets too.
// FUNCTION: 0x4a6a60 ?PrepareObject@CAoAGame@@QAEXPAVCGameShip@@@Z
void CAoAGame::PrepareObject(CGameShip* pcShip)
{
    CObjectSystems* pcSystems = pcShip->m_pcSystems;
    if (!pcSystems)
    {
        g_cLog.Printf("WARNING ::EnumerateTurrets pcSceneObj NULL");
        return;
    }
    int iClass = pcSystems->m_iObjClass;
    if (iClass == OBJCLASS_UNK5002)
    {
        CObjectAI* pcAI = new CObjectAI;
        if (!m_pcAllies->ObjectToAI(pcShip, NULL, pcAI, "gen_idle.scr", "scripts.aoa"))
        {
            g_cLog.Printf("WARNING: EnumerateTurrets(%s) unable to attach main AI", pcShip->m_szName);
            delete pcAI;
            return;
        }
        pcAI->Start();
        if (pcAI->m_pcTargeting)
            pcAI->m_pcTargeting->SetRange(25000);
    }
    for (CShipSystem* pcSystem = pcSystems->Get(12); pcSystem; pcSystem = pcSystems->GetNext())
    {
        if (((CGunShipSystem*)pcSystem)->m_dw160 == 17)
        {
            CTurretAI* pcAI = new CTurretAI;
            if (!m_pcAllies->ObjectToAI(pcShip, pcSystem, pcAI, "gen_turret.scr", "scripts.aoa"))
                delete pcAI;
        }
    }
}

// The graphics object that shows a system.
static inline CGameShipLabel* GetSystemGfx(CShipSystem* pcSystem)
{
    return (CGameShipLabel*)pcSystem->FindLink(0x51870005);
}

// Probably a member of the vector class.
static inline void ScaleVector(CVector& rvVec, float fScale)
{
    rvVec.x *= fScale;
    rvVec.y *= fScale;
    rvVec.z *= fScale;
}

// Near miss (27 bytes): esi and edi are swapped between pcObjFiredAt and pcType, and the
// owner's time is copied through ecx instead of eax.
// FUNCTION: 0x4a6be0 ?ObjectToMissile@CAoAGame@@QAEXPAVCGameShip@@PAUSObjectMissile@@@Z
void CAoAGame::ObjectToMissile(CGameShip* pcObj, SObjectMissile* psMissile)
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
    pcObj->m_pcUnk2bc = (CGameSelf*)pcObjFiredAt;
    pcObj->m_pcOwner = (CGameSelf*)pcObjFiredFrom;
    pcObj->m_bUnk2d4 = false;
    pcObj->m_bUnk30c = true;
    pcObj->m_bUnk30e = true;
    const char* pcType = psMissile->m_szVesselName;
    if (!g_cResMgr.FindObjType(pcType))
    {
        g_cLog.Printf("WARNING: CAOAWorld::ObjectToMissile Invalid missile(%s) type", pcType);
        return;
    }
    ChangeObjectVessel((CGameObj*)pcObj, pcType, "AoAObjects.odb");
    CObjectSystems* pcSceneObj = pcObj->m_pcSystems;
#line 1237
    AOA_ASSERT(pcSceneObj);
    CTunedShipSystem* pcMissile = (CTunedShipSystem*)pcSceneObj->Get(SHIPSYS_TYPE_MISSILE);
    if (!pcMissile)
    {
        g_cLog.Printf("WARNING: Missile system not found for (%s)", pcType);
        return;
    }
    if (pcObj->m_pLabel)
        pcObj->m_pLabel->SetUnk254(45.0f - pcObj->m_pLabel->GetUnk164());
    pcObj->m_bUnk1ed = true;
    pcObj->SetUnk2c4(pcMissile->GetDC());
    CStr cName;
    cName.Format("M%04d (%s)", (WORD)pcObj->m_dwNetId, pcObjFiredAt->m_szName);
    SetObjectName(pcObj, cName);
    if (pcObjFiredAt == &m_acSelf[0])
        pcObj->SetWindowMode(4);
    else
        pcObj->SetWindowMode(pcObjFiredFrom->GetWindowMode());
    pcObj->m_bUnk304 = false;
    pcObj->m_iUnk1b4 = 6;
    SShipState* psState = &pcObj->m_sState;
    pcObj->m_fUnk210 = pcMissile->m_fF4;
    pcObj->m_bUnk215 = true;
    *psState = pcObjFiredFrom->m_sState;
    memcpy(&pcObj->m_sState.m_sThrottle, &pcSceneObj->m_sLimits.m_usMaxSpeed, 20);
    psState->m_vUnk03c.x = 0;
    psState->m_vUnk03c.y = 0;
    psState->m_vUnk03c.z = 0;
    psState->m_fTurnX = psState->m_fTurnY = psState->m_fTurnZ = 0;
    psState->m_bUnk0fc = false;
    psState->m_bUnk0fd = false;
    psState->m_fUnk06c = 1.0f;
    if (m_bUnkddb00)
    {
        psState->m_dwTime = g_pTimer->GetNow();
        if (pcObjFiredFrom->Unknown3())
            psState->m_dwTime -= pcObjFiredFrom->m_dwPing / 2;
    }
    else
        psState->m_dwTime = pcObjFiredFrom->m_sState.m_dwTime;
    CShipSystem* pcMount = pcObjFiredFrom->m_pcSystems->FindByName(psMissile->m_szSystemName);
    CGameShipLabel* pcGfx;
    CGameShipLabel* pcLabel;
    if (pcMount && (pcGfx = GetSystemGfx(pcMount)) != NULL)
    {
        D3DVECTOR* pvPos = pcGfx->GetWorldPos();
        psState->SetPos(pvPos->x, pvPos->y, pvPos->z);
        pcLabel = pcObj->m_pLabel;
        if (pcLabel)
            pcLabel->SetPos(pvPos->x, pvPos->y, pvPos->z);
    }
    else
    {
        psState->SetPos(pcObjFiredFrom->m_sState.m_vPos.x, pcObjFiredFrom->m_sState.m_vPos.y,
                        pcObjFiredFrom->m_sState.m_vPos.z);
        pcLabel = pcObj->m_pLabel;
        if (pcLabel)
            pcLabel->SetPos(psState->m_vPos.x, psState->m_vPos.y, psState->m_vPos.z);
    }
    CDx7Api::SView* pView = g_pScene->GetViewTarget();
    if (pView && pcLabel && !m_bUnkddb00)
    {
        CShipModel* pcModel = &m_acSelf[0].m_pLabel->m_cModel;
        pcLabel->Project(pcModel, pView, 0);
    }
    INLINE_SITES_8(INLINE_SITES_8(INLINE_SITES_8(pcObj)))->SetShieldPercent(1.0f);
    pcObj->m_fMaxShield = 1.0f;
    pcObj->m_bUnk1d4 = true;
    psState->m_vUnk060.x = psState->m_vUnk060.y = psState->m_vUnk060.z = 0;
    psState->m_vUnk048.x = psState->m_vUnk048.y = psState->m_vUnk048.z = 0;
    if (pcMissile->m_iKind == 4)
    {
        CVector vDir(psState->m_vDir.x, psState->m_vDir.y, psState->m_vDir.z);
        vDir.Normalize();
        ScaleVector(vDir, 100.0f);
        psState->SetVelocity(vDir.x + psState->m_vUnk054.x, vDir.y + psState->m_vUnk054.y, vDir.z + psState->m_vUnk054.z);
        psState->m_wUnk10e = 0;
        psState->m_dwControls = 0;
        pcObj->Update2(g_pTimer->GetNow());
        CDumbMissileAI* pcAI = new CDumbMissileAI;
        if (!GetAllies()->ObjectToAI(pcObj, NULL, pcAI, "gen_missile.scr", "scripts.aoa"))
        {
            g_cLog.Printf("PANIC ::ObjectToMissile Ai script handler returned NULL");
            delete pcAI;
            return;
        }
        pcAI->SetTarget(pcObjFiredAt);
        pcAI->m_fMaxAccuracy = psMissile->m_fUnk00 * 0.01f;
        pcAI->Launch(pcObj, pcObjFiredAt);
    }
    else
    {
        CVector vDir(pcObj->m_sState.m_vDir.x, pcObj->m_sState.m_vDir.y, pcObj->m_sState.m_vDir.z);
        vDir.Normalize();
        ScaleVector(vDir, (float)pcObj->GetSystems()->m_sLimits.m_usUnk02);
        psState->m_dwControls = 0x2001;
        psState->m_vUnk060.x = vDir.x;
        psState->m_vUnk060.y = vDir.y;
        psState->m_vUnk060.z = vDir.z;
        vDir.Set(psState->m_vDir.x, psState->m_vDir.y, psState->m_vDir.z);
        vDir.Normalize();
        ScaleVector(vDir, 500.0f);
        psState->SetVelocity(vDir.x + psState->m_vUnk054.x, vDir.y + psState->m_vUnk054.y, vDir.z + psState->m_vUnk054.z);
        pcObj->Update2(g_pTimer->GetNow());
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
        pcAI->m_fMaxAccuracy = psMissile->m_fUnk00 * 0.01f;
        if (m_pcWarningIndicatorNotify && pcObjFiredAt == &m_acSelf[0])
            m_pcWarningIndicatorNotify->OnMissile(pcObj, g_pTimer->GetNow());
    }
}

// FUNCTION: 0x4b0d40 ?SetTarget@CAoAGame@@QAEXPAVCGameSelf@@PAVCGameShip@@_N@Z
void CAoAGame::SetTarget(CGameSelf* pcSelf, CGameShip* pcTarget, bool bOn)
{
    if (!pcSelf)
    {
        g_cLog.Printf("(Error) CAOAWorld::SetupSpecMode, player entering spec mode is NULL.");
        return;
    }
    bool bOwn = !m_bUnkddb00 && GetSelf() == pcSelf;
    if (bOwn)
    {
        if (!pcSelf->m_bChaseTarget && !pcSelf->m_bInSafeZone)
        {
            // it dies, to whoever hit it in the last 15 seconds
            if (pcSelf->m_dwUnk2cc + 15000 < g_pTimer->m_dwNow)
            {
                if (pcSelf->m_pPlayer)
                    pcSelf->m_pPlayer->m_iDeaths++;
            }
            else
                DoHaveDiedTrivia(pcSelf, FindSelfByNetId(pcSelf->m_dwUnk2c8));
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
            SetTarget(GetSelf(), NULL, false);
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
    pcSelf->Fn49f1a0(!bOn);
    pcSelf->m_pTarget = pcTarget;
    pcSelf->m_sState.SetPos(0, 0, 0);
    pcSelf->m_sState.SetVelocity(0, 0, 0);
    if (bOn)
    {
        g_pSound->Stop(8);
        if (pcSelf == GetSelf())
            g_pClientComm->SendSpecMode(0, bOn, pcTarget->m_dwNetId, GetSelf());
        pcSelf->m_fUnk358 = 3000.0f;
    }
    else
    {
        if (pcSelf == GetSelf())
            g_pClientComm->SendSpecMode(0, false, 0, GetSelf());
        pcSelf->m_sState.SetPos(m_vBeforeSpec.x, m_vBeforeSpec.y, m_vBeforeSpec.z);
        // at rest, and the attitude of a moment ago is the present one
        pcSelf->m_sState.m_vUnk03c.x = 0;
        pcSelf->m_sState.m_vUnk03c.y = 0;
        pcSelf->m_sState.m_vUnk03c.z = 0;
        pcSelf->m_sState.m_vUnk048.x = 0;
        pcSelf->m_sState.m_vUnk048.y = 0;
        pcSelf->m_sState.m_vUnk048.z = 0;
        pcSelf->m_sState.m_fTurnX = 0;
        pcSelf->m_sState.m_fTurnY = 0;
        pcSelf->m_sState.m_fTurnZ = 0;
        pcSelf->m_sState.m_aafUnk094[0][0] = pcSelf->m_sState.m_aafAxis[0][0];
        pcSelf->m_sState.m_aafUnk094[0][1] = pcSelf->m_sState.m_aafAxis[0][1];
        pcSelf->m_sState.m_aafUnk094[0][2] = pcSelf->m_sState.m_aafAxis[0][2];
        pcSelf->m_sState.m_aafUnk094[1][0] = pcSelf->m_sState.m_aafAxis[1][0];
        pcSelf->m_sState.m_aafUnk094[1][1] = pcSelf->m_sState.m_aafAxis[1][1];
        pcSelf->m_sState.m_aafUnk094[1][2] = pcSelf->m_sState.m_aafAxis[1][2];
        pcSelf->m_sState.m_aafUnk094[2][0] = pcSelf->m_sState.m_aafAxis[2][0];
        pcSelf->m_sState.m_aafUnk094[2][1] = pcSelf->m_sState.m_aafAxis[2][1];
        pcSelf->m_sState.m_aafUnk094[2][2] = pcSelf->m_sState.m_aafAxis[2][2];
        pcSelf->m_sState.m_vUnk07c.x = pcSelf->m_sState.m_vRight.x;
        pcSelf->m_sState.m_vUnk07c.y = pcSelf->m_sState.m_vRight.y;
        pcSelf->m_sState.m_vUnk07c.z = pcSelf->m_sState.m_vRight.z;
        pcSelf->m_sState.m_vUnk088.x = pcSelf->m_sState.m_vDir.x;
        pcSelf->m_sState.m_vUnk088.y = pcSelf->m_sState.m_vDir.y;
        pcSelf->m_sState.m_vUnk088.z = pcSelf->m_sState.m_vDir.z;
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

// FUNCTION: 0x4a75a0 ?DoHaveDiedTrivia@CAoAGame@@QAEXKK@Z
void CAoAGame::DoHaveDiedTrivia(DWORD dwKilled, DWORD dwKiller)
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

// FUNCTION: 0x4a7820 ?DoHaveDiedTrivia@CAoAGame@@QAEXPAVCGameShip@@0@Z
void CAoAGame::DoHaveDiedTrivia(CGameShip* pcKilled, CGameShip* pcKiller)
{
    if (!pcKilled)
        return;
    pcKilled->Refill();
    pcKilled->m_fBounty = 0.0f;
    NotifyViews(GAMEVIEW_OBJECT_DIED, (int)pcKilled);
    if (pcKilled == GetSelf())
    {
        if (pcKiller)
            g_pClientComm->SendIHaveDied(pcKiller->m_dwNetId);
        else
            g_pClientComm->SendIHaveDied(0);
        m_pcDeathStats->ProcessDeathStats(GetSelf(), GetSelf()->m_pPlayer);
        g_cLog.Printf("::DoHaveDiedTrivia before Update View");
        if (FindSelfByNetId(GetSelf()->m_dwUnk2c8))
        {
            char szText[200];
            sprintf(szText, "you have been killed by %s", FindSelfByNetId(GetSelf()->m_dwUnk2c8)->m_szName);
            ShowSceneMessage(szText);
        }
        else
            ShowSceneMessage("you have been killed");
    }
    else
    {
        float fDist = GetSelf()->m_sState.DistanceTo(&pcKilled->m_sState);
        if (fDist < 5000.0f)
        {
            if (g_pSound->IsAudible(0x2c, &GetSelf()->m_sState, &pcKilled->m_sState))
                g_pSound->Play(0x2c, 0, 1);
            if (fDist < 3000.0f)
                g_pcShakeMgr->Start(&GetSelf()->m_sState.m_sShake, (1.0f - fDist * 0.0002f) * 0.15f, 0.9f, 0.3f);
        }
    }
    if (pcKilled->m_iUnk1c0 != -1)
    {
        g_cLog.Printf("TRACE: DoHaveDied (%s) (Dormant)", pcKilled->m_szName);
        if (pcKilled->m_pLabel)
            pcKilled->m_pLabel->Unknown4f9320(false);
        CArenaInfo* pcArena = m_pcArena;
        for (BYTE i = 0; i < pcArena->m_ucEntries; i++)
        {
            if (pcArena->GetEntry(i) == pcKilled)
                pcArena->ResetEntry(true, pcKilled->m_iWindowMode, i);
        }
    }
    else if (pcKilled == GetSelf() || pcKilled->Unknown3())
    {
        INLINE_SITES_8(pcKilled)->m_sState.SetPos(0.0f, 0.0f, 0.0f);
        pcKilled->m_sState.SetVelocity(0, 0, 0);
    }
}

// FUNCTION: 0x4a7c60 ?FreeResources@CAoAGame@@QAEXXZ
void CAoAGame::FreeResources()
{
    m_pcSettings->WriteRecord("aoa_settings", m_pPrefs, 1, 0x26c, 1, 0);
}

// FUNCTION: 0x4a8490 ?SetObjectName@CAoAGame@@QAEXPAVCGameShip@@PBD@Z
void CAoAGame::SetObjectName(CGameShip* pcShip, const char* pcName)
{
    if (pcShip && pcName)
    {
        pcShip->SetName(pcName, 0);
        NotifyViews(GAMEVIEW_OBJECT_NAME, (int)pcShip);
    }
}

// FUNCTION: 0x4a92d0 ?RemoveSelf@CAoAGame@@QAEXE@Z
void CAoAGame::RemoveSelf(BYTE ucSelf)
{
    CGameSelf* pcSelf = &m_acSelf[ucSelf];
    g_cLog.Printf("[RemovePlayer]: Player Tag[0x%x]", pcSelf->m_dwNetId);
    NotifyViews(GAMEVIEW_SELF_REMOVED, (int)pcSelf);
    ReleaseShip(pcSelf);
    OnEnterSafeZone(pcSelf);
    pcSelf->Unknown1();
    if (pcSelf->GetLabel())
        pcSelf->GetLabel()->Reset();
    if (m_ucGameType == ucSelf + 1)
    {
        for (; ucSelf > 0; ucSelf--)
        {
            if (m_acSelf[ucSelf].m_bUnk223)
                break;
        }
        m_ucGameType = ucSelf + 1;
    }
}

// FUNCTION: 0x4aa2c0 ?WriteArenaMessage@CAoAGame@@QAEXPBD@Z
void CAoAGame::WriteArenaMessage(const char* pcText)
{
    g_cLog.Printf("CAOAWorld::WriteArenaMessage [%s]", pcText);
    ShowSceneMessage(pcText);
}

// FUNCTION: 0x4b0860 ?FindArenas@CAoAGame@@QAEPAV?$CVarArray@USArenaListEntry@@@@AAVCStr@@@Z
CVarArray<SArenaListEntry>* CAoAGame::FindArenas(CStr& rcServer)
{
    m_cFoundArenas.Empty();
    for (unsigned int i = 0; i < m_cArenaList.m_uCount; i++)
    {
        if (rcServer.Compare(m_cArenaList.m_pacList[i].m_szServer, true))
            m_cFoundArenas.Add(1, &m_cArenaList.m_pacList[i]);
    }
    return m_cFoundArenas.m_uCount ? &m_cFoundArenas : NULL;
}

// FUNCTION: 0x4b1330 ?ProcessTurretGroupStatus@CAoAGame@@QAEXPAUSTurretGroupStatus@@@Z
void CAoAGame::ProcessTurretGroupStatus(STurretGroupStatus* psMsg)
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
        pcShip->m_iUnk1c0 = psMsg->m_dwDormant ? -1 : 0;
        if (psMsg->m_dwDormant)
        {
            CTeam* pcTeam = m_pTeams->Find(psMsg->m_szTeam);
            if (!pcTeam)
                SetObjectTeam(pcShip, psMsg->m_szTeam, 0);
            else
                SetObjectTeam(pcShip, (STeamName*)pcTeam);
        }
    }
}

// Looks up the entries that psEntry watches, once, and sums their ships' damage.
// FUNCTION: 0x4b2740 ?Update4b2740@CAoAGame@@QAEXPAVCMission@@PAUSMissionGroup@@@Z
void CAoAGame::Update4b2740(CMission* pcMission, SMissionGroup* psEntry)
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

// Takes pcShip off its neighbours' lists and empties its own.
// FUNCTION: 0x4b46b0 ?ClearNeighbours@CAoAGame@@QAEXPAVCGameShip@@@Z
void CAoAGame::ClearNeighbours(CGameShip* pcShip)
{
    if (!pcShip || !pcShip->m_psUnk328)
        return;
    for (unsigned int i = 0; i < pcShip->m_psUnk328->m_cNeighbours.m_uCount; i++)
    {
        SShipUnk328* psOther = pcShip->m_psUnk328->m_cNeighbours.m_pacList[i]->m_psUnk328;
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
    pcShip->m_psUnk328->m_cNeighbours.Remove(-1, -1);
}

// FUNCTION: 0x4a9800 ?AddBotShip@CAoAGame@@QAEPAVCGameShip@@PBD00MMM@Z
CGameShip* CAoAGame::AddBotShip(const char* pcName, const char* szVesselName, const char* szDataBaseName,
                                float fX, float fY, float fZ)
{
    CGameShip* pcShip = AllocNewObject(OBJECT_SHIP, 0, 0);
    pcShip->m_dwUnk1e0 = 3;
    pcShip->m_iUnk1b4 = 11;
    pcShip->m_fMaxShield = 10.0f;
    pcShip->SetShieldPercent(10.0f);
    SetObjectToBotTeam(pcShip);
    pcShip->m_iOwnTeamSlot = 0;
    pcShip->m_iOtherTeamSlot = 3;
    pcShip->m_sState.SetPos(fX, fY, fZ);
    pcShip->m_bUnk2e4 = false;
    pcShip->Fn49eea0(GetSelf()->m_pTeam);
    pcShip->Unknown2();
    pcShip->SetName(pcName, 1);
    ChangeObjectVessel((CGameObj*)pcShip, szVesselName, szDataBaseName);
    Update4a7b40(1);
    return pcShip;
}

// FUNCTION: 0x4aa8c0 ?LoadObjectVessel@CAoAGame@@QAE_NPAVCGameObj@@PBD1@Z
bool CAoAGame::LoadObjectVessel(CGameObj* pcObject, const char* szVesselName, const char* szDataBaseName)
{
    CGameShip* pcShip = (CGameShip*)pcObject;
    pcShip->m_iShields = 0;
    if (!g_cResMgr.FindObjType(szVesselName))
    {
        g_cLog.Printf("WARNING: [ChangeObjectVessel] unable to find scene object [%s] in [%s]", szVesselName,
                      szDataBaseName);
        if (!pcShip->m_pcSystems)
        {
            g_cLog.Printf("PANIC CAOAWorld::PreLoadObjectVessel pcObject->m_pcSceneObj null <1>");
            return false;
        }
        if (pcShip->m_pcSystems->m_cTypeName.IsEmpty())
        {
            g_cLog.Printf("SAFETY: Invalid initial Vessel, setting default");
            SObjTypeRec* pcTemp = g_cResMgr.FindObjType("ym");
#line 3293
            AOA_ASSERT(pcTemp);
            ChangeObjectVessel(pcObject, pcTemp->m_cName.Str(), szDataBaseName);
        }
        return false;
    }
    SObjTypeRec* psType = g_cResMgr.FindObjType(szVesselName);
    if (!psType)
        return false;
    if (!pcShip->m_pcSystems)
    {
        g_cLog.Printf("PANIC CAOAWorld::PreLoadObjectVessel pcObject->m_pcSceneObj null <2>");
        return false;
    }
    pcShip->m_pcSystems->Reset();
    pcShip->m_pcSystems->CopyFrom(psType, 1);
    // throttle and turn rates, up to the hit shake
    memcpy(&pcShip->m_sState.m_sThrottle, &pcShip->m_pcSystems->m_sLimits.m_usMaxSpeed, 20);
    pcShip->SetUnk2a4(pcShip->m_pcSystems->GetTypeName(), szDataBaseName);
    if (pcShip == GetSelf())
        g_cLog.Printf("CAOAWorld::LoadObjectVessel setting self");
    RechargeShip(pcShip);
    ChangeObjectGfx(pcShip, pcShip->m_pcSystems->m_cGfxName.Str());
    return true;
}

// FUNCTION: 0x4aac20 ?ReleaseShip@CAoAGame@@QAEXPAVCGameShip@@@Z
void CAoAGame::ReleaseShip(CGameShip* pcShip)
{
    if (!pcShip)
        return;
    unsigned short i;
    for (i = 0; i < m_usLimit; i++)
    {
        if (&m_acShips[i] != pcShip && m_acShips[i].m_psUnk328)
            ClearNeighbours(&m_acShips[i]);
    }
    for (i = 0; i < m_ucGameType; i++)
    {
        if (&m_acSelf[i] != pcShip && m_acSelf[i].m_psUnk328)
            ClearNeighbours(&m_acSelf[i]);
    }
    m_pcAllies->RemoveObject((CGameSelf*)pcShip);
    FindNewTeamLeader(pcShip->m_pTeam, pcShip);
    m_pTeams->Remove(pcShip);
    volatile bool bSelf = (pcShip->m_dwNetId & NETID_SELF) ? true : false;
    if (bSelf)
        m_pcTeamView->Fn4b9140(pcShip);
    if (m_pcTracker)
        m_pcTracker->OnObjectGone(pcShip);
    CGameShip* pcOther = (CGameShip*)pcShip->m_dwUnk314;
    if (pcOther)
    {
        pcShip->m_dwUnk314 = 0;
        pcShip->m_iUnk1c4 = -1;
        SetObjectToBotTeam(pcOther);
        PickStartPos(pcOther);
        g_pClientComm->Fn48cea0(pcOther->m_dwNetId, 0, 1, 1, pcOther->m_sState.m_vPos.x, pcOther->m_sState.m_vPos.y,
                                pcOther->m_sState.m_vPos.z);
    }
    for (char c = 0; c < m_ucGameType; c++)
    {
        if (m_acSelf[c].m_pcUnk2bc == pcShip)
            m_acSelf[c].m_pcUnk2bc = NULL;
    }
    pcShip->FreeUnk328();
}

// Near miss: the original widens the self count again in each turn of the outer loop, which gives
// other registers to this and pcOld.
// FUNCTION: 0x4b0ad0 ?FindNewTeamLeader@CAoAGame@@QAEXPAVCTeam@@PAVCGameShip@@@Z
void CAoAGame::FindNewTeamLeader(CTeam* pcTeam, CGameShip* pcOld)
{
    if (!m_bUnkddb00 || !pcTeam)
        return;
    if (pcOld && pcOld != pcTeam->m_pcOwner)
        return;
    pcTeam->m_pcOwner = NULL;
    for (DWORD i = 1; i < m_ucGameType; i++)
    {
        CGameSelf* pcSelf = &m_acSelf[i];
        if (pcSelf->m_bUnk223 && pcSelf->m_pTeam == pcTeam && pcSelf != pcOld)
        {
            pcTeam->m_pcOwner = pcSelf;
            g_cLog.Printf("CAOAWorld::FindNewTeamLeader new leader of team [%s] is [%s]", pcTeam->m_szName,
                          pcSelf->m_szName);
            if (m_bAnnounceLeader)
            {
                CStr cMsg;
                cMsg.Format("You are now Wingleader of %s", pcTeam->m_szName);
                g_pClientComm->SystemMessage(cMsg.Str(), (BYTE)pcSelf->m_dwNetId);
                cMsg.Format("%s is now Wingleader of %s", pcSelf->m_szName, pcTeam->m_szName);
                for (BYTE j = 1; j < GetSelfCount(); j++)
                {
                    if (m_acSelf[j].m_bUnk223 && j != i)
                        g_pClientComm->AttentionMessage(cMsg.Str(), j);
                }
            }
            return;
        }
    }
}

// FUNCTION: 0x4b1cb0 ?StartMission@CAoAGame@@QAEXPADI@Z
void CAoAGame::StartMission(char* szBuffer, unsigned int uSize)
{
    CMission* pcMission = new CMission(0);
    CDataStream cStream(0);
    cStream.SetBuffer(szBuffer, uSize);
    pcMission->Read(cStream);
    cStream.Free();
    StartMission(pcMission);
}

// FUNCTION: 0x4b2d30 ?FindSelfByName@CAoAGame@@QAEPAVCGameSelf@@VCStr@@_N@Z
CGameSelf* CAoAGame::FindSelfByName(CStr cName, bool bWild)
{
    if (bWild)
        cName += "*";
    for (BYTE i = 0; i < m_ucGameType; i++)
    {
        if (bWild && cName.CompareWild(m_acSelf[i].m_szName, false))
            return &m_acSelf[i];
        if (cName.Compare(m_acSelf[i].m_szName, false))
            return &m_acSelf[i];
    }
    return NULL;
}

// FUNCTION: 0x4b4490 ?SetShipGroup@CAoAGame@@QAEXPAUSShipGroup@@KPAVCGameShip@@@Z
void CAoAGame::SetShipGroup(SShipGroup* psGroup, DWORD dwArg, CGameShip* pcShip)
{
    if (!psGroup || !pcShip)
        return;
    pcShip->SetUnk320((DWORD)psGroup, dwArg);
    unsigned short i;
    for (i = 0; i < m_usLimit; i++)
    {
        if (m_acShips[i].m_dwUnk320 && ((SShipGroup*)m_acShips[i].m_dwUnk320)->m_dwId == psGroup->m_dwId &&
            &m_acShips[i] != pcShip)
        {
            m_acShips[i].m_psUnk328->m_cNeighbours.Add(pcShip);
            pcShip->m_psUnk328->m_cNeighbours.Add(&m_acShips[i]);
        }
    }
    for (i = 1; i < m_ucGameType; i++)
    {
        if (m_acSelf[i].m_dwUnk320 && ((SShipGroup*)m_acSelf[i].m_dwUnk320)->m_dwId == psGroup->m_dwId &&
            &m_acSelf[i] != pcShip)
        {
            m_acSelf[i].m_psUnk328->m_cNeighbours.Add(pcShip);
            INLINE_SITES_4(pcShip)->m_psUnk328->m_cNeighbours.Add(&m_acSelf[i]);
        }
    }
}

// FUNCTION: 0x4a9490 ?RemoveObject@CAoAGame@@QAEXPAVCGameShip@@@Z
void CAoAGame::RemoveObject(CGameShip* pcShip)
{
    if (pcShip->m_bUnk1ed || m_pcAllies->FindParams(pcShip))
        NotifyViews(GAMEVIEW_OBJECT_DIED, (int)pcShip);
    NotifyViews(7, (int)pcShip);
    if (m_pcWarningIndicatorNotify && pcShip->m_bUnk1ed && pcShip->m_pcUnk2bc == GetSelf())
        m_pcWarningIndicatorNotify->OnShipGone(pcShip);
    ReleaseShip(INLINE_SITES_4(pcShip));
    m_pcSpawnHdlr->ClearSpawnedObject(pcShip);
    pcShip->Unknown1();
    if (pcShip->m_pLabel)
        pcShip->m_pLabel->Reset();

    unsigned short usShip = (unsigned short)pcShip->m_dwNetId;
    if (m_usLimit == usShip + 1)
    {
        for (; usShip > 0; usShip--)
        {
            if (m_acShips[usShip].m_bUnk223)
                break;
        }
        m_usLimit = usShip + 1;
    }
}

// FUNCTION: 0x4afe40 ?PickStartPos@CAoAGame@@QAEXPAVCGameShip@@@Z
void CAoAGame::PickStartPos(CGameShip* pcShip)
{
    bool bTaken;
    do
    {
        bTaken = false;
        pcShip->m_iUnk1c4 = 2000;
        pcShip->GetState()->SetPos(g_pRandom->RandRange(-m_fStartRange, m_fStartRange) + m_vStart.x,
                                   g_pRandom->RandRange(-m_fStartRange, m_fStartRange) + m_vStart.y,
                                   g_pRandom->RandRange(-m_fStartRange, m_fStartRange) + m_vStart.z);
        for (CGameShip* pcOther = m_pShips->m_pFirst; pcOther; pcOther = pcOther->GetNext())
        {
            if (pcOther->GetLabel())
            {
                float fRadius = pcOther->GetLabel()->m_fUnk164;
                if (pcShip->GetState()->DistanceTo(pcOther->GetState()) < fRadius * 1.5f)
                {
                    bTaken = true;
                    break;
                }
            }
        }
    } while (bTaken);
}

// Near miss: 56 instructions, from the order of the group list growth at the end.
// FUNCTION: 0x4b1fa0 ?StartMission@CAoAGame@@QAEXPAVCMission@@@Z
void CAoAGame::StartMission(CMission* pcMission)
{
    if (!pcMission)
        return;
    m_pcMission = pcMission;
    m_pcMissions->SetScenario(pcMission->m_cName.Str(), pcMission);
    for (unsigned int i = 0; i < pcMission->m_cGroups.m_uCount; i++)
    {
        SMissionGroup* psGroup = &pcMission->m_cGroups.m_pacList[i];
        switch (psGroup->m_iType)
        {
        case MISSIONGROUP_PLAYERS:
            if (!m_bUnkddb00 && !GetSelf()->m_dwUnk320)
            {
                for (unsigned int j = 0; j < psGroup->m_cMembers.m_uCount; j++)
                {
                    if (strcmp(psGroup->m_cMembers.m_pacList[j].m_cName.Str(), GetSelf()->GetPlayer()->m_szName) == 0)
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

// Compiled from the headers (inlines, template members and deleting destructors).
// Near miss: the original calls the pending node's constructor, ours expands it.
// FUNCTION: 0x4a7cd0 ?AllocNewObject@CAoAGame@@QAEPAVCGameShip@@HJK@Z
CGameShip* CAoAGame::AllocNewObject(int iType, long lIndex, DWORD dwId)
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
        pcShip->m_bUnk1b8 = false;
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
            {
                for (unsigned int i = 1; i < MAX_OBJECTS; i++)
                {
                    if (!m_acShips[i].m_bUnk223 && !m_acShips[i].m_bUnk1ec)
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
        if (lIndex >= MAX_OBJECTS)
            g_cLog.Printf("WARNING ::AllocNewObject Object %08X out of range", lIndex);
#line 1897
        AOA_ASSERT(lIndex < MAX_OBJECTS);
        pcShip = &m_acShips[lIndex];
        if (pcShip->m_bUnk223)
        {
            g_cLog.Printf("[WARNING: AllocNewObject] Object is already Active. current tag[%x], Index[%x]",
                          pcShip->m_dwNetId, lIndex);
            RemoveObject(&m_acShips[(unsigned short)lIndex]);
        }
    }
    pcShip->Unknown1();
    m_ucSelfSerial++;
    DWORD dwNetId;
    switch (iType)
    {
    case OBJECT_SHIP:
    case OBJECT_UNK1:
    case OBJECT_TERRAIN:
    case OBJECT_UNK3:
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
    pcShip->Unknown2();
    unsigned short usIndex = (unsigned short)pcShip->m_dwNetId;
    if ((unsigned short)(usIndex & 0xfff) >= m_usLimit)
        m_usLimit = usIndex + 1;
    switch (iType)
    {
    case OBJECT_TARGET:
        pcShip->SetTerrainType(13);
        pcShip->m_bUnk2d9 = false;
        pcShip->SetUnk1ec(true);
        break;
    case OBJECT_TERRAIN:
        pcShip->SetUnk1ec(true);
        break;
    case OBJECT_UNK3:
        pcShip->m_bUnk1ed = true;
        break;
    case OBJECT_UNK1:
        pcShip->m_bUnk1f0 = true;
        break;
    }
    if (m_pcTracker && iType != OBJECT_TARGET)
        m_pcTracker->OnObjectCreated((CGameObj*)pcShip);
    NotifyViews(GAMEVIEW_OBJECT_ALLOCATED, (int)pcShip);
    return pcShip;
}

// FUNCTION: 0x4a86e0 ?LoadPlayer@CAoAGame@@QAEPAVCGameSelf@@PAUSLoadPlayer@@@Z
CGameSelf* CAoAGame::LoadPlayer(SLoadPlayer* psPlayer)
{
    if (memcmp(&g_sLastPlayer, psPlayer, sizeof(SLoadPlayer)) == 0)
    {
        g_cLog.Printf("WARNING: multiple load for player [%s].", psPlayer->m_cPlayer.m_szName);
        CGameSelf* pcOld = FindSelfByNetId(psPlayer->m_dwNetId);
        if (pcOld && pcOld->m_bUnk223)
            return pcOld;
    }
    CGameSelf* pcOld = FindSelfByNetId(psPlayer->m_dwNetId);
    if (pcOld && pcOld != GetSelf() && strcmp(psPlayer->m_cPlayer.m_szName, pcOld->m_szName) == 0)
    {
        g_cLog.Printf("WARNING<2>: multiple load for player [%s].", psPlayer->m_cPlayer.m_szName);
        return pcOld;
    }
    CGameSelf* pcSelf = AddSelf(psPlayer->m_dwNetId & 0xffff, psPlayer->m_dwNetId);
    m_pcAllies->RemoveObject(pcSelf);
    if (psPlayer->m_bHasPlayer)
        pcSelf->SetPlayerInfo(&psPlayer->m_cPlayer);
    pcSelf->m_sState.SetPos(psPlayer->m_fX, psPlayer->m_fY, psPlayer->m_fZ);
    if (psPlayer->m_dwTeamTag)
        SetObjectTeam(pcSelf, psPlayer->m_szTeam, psPlayer->m_dwTeamTag);
    pcSelf->m_iOwnTeamSlot = psPlayer->m_ucOwnTeamSlot;
    pcSelf->m_iOtherTeamSlot = psPlayer->m_ucOtherTeamSlot;
    pcSelf->Fn49eea0(GetSelf()->m_pTeam);
    g_pClientComm->SetSquad(psPlayer->m_cPlayer.m_dwUnk38);
    DWORD dwUnk08 = g_cLoginInfo.GetPlayerUnk08(psPlayer->m_cPlayer.m_dwId);
    if (dwUnk08)
        pcSelf->m_iUnk1b4 = dwUnk08;
    g_sLastPlayer = *psPlayer;
    ChangeObjectVessel((CGameObj*)pcSelf, psPlayer->m_szVesselName, psPlayer->m_szDataBaseName);
    pcSelf->m_bUnk1d4 = false;
    NotifyViews(GAMEVIEW_PLAYER_LOADED, (int)pcSelf);
    g_cLog.Printf("[LoadPlayer complete] [%s] pcPlayer:0x%08X  tag:0x%08X", pcSelf->GetName(), pcSelf, pcSelf->GetNetId());
    return pcSelf;
}

// Near miss: the original leaves the view update for the name and SetObjectTeam out of line.
// FUNCTION: 0x4a8a80 ?LoadObject@CAoAGame@@QAEPAVCGameShip@@PAUSLoadObject@@@Z
CGameShip* CAoAGame::LoadObject(SLoadObject* psObject)
{
    CGameShip* pcShip;
    if (!psObject)
        return NULL;
    if (psObject->m_dwNetId)
    {
        CGameShip* pcOld = FindShipByNetId(psObject->m_dwNetId);
        if (pcOld && pcOld->m_bUnk223)
            return pcOld;
    }
    if (psObject->m_dwNetId)
    {
        pcShip = AllocNewObject(OBJECT_SHIP, -1, psObject->m_dwNetId);
        if (pcShip != GetShip((unsigned short)psObject->m_dwNetId))
            g_cLog.Printf("WARNING CAOAWorld::LoadObject [%s][0x%08X]->[0x%08X]?! DID NOT GET MY INDEX",
                          psObject->m_szName, psObject->m_dwNetId, pcShip->m_dwNetId);
    }
    else
        pcShip = AllocNewObject(OBJECT_SHIP, -1, 0);
    m_pcAllies->RemoveObject((CGameSelf*)pcShip);
    SetObjectName(pcShip, psObject->m_szName);
    pcShip->SetUnk2c4(psObject->m_dwTime);
    pcShip->m_sState.SetPos(psObject->m_fX, psObject->m_fY, psObject->m_fZ);
    pcShip->m_sState.SetVelocity(0, 0, 0);
    pcShip->SetTerrainType(psObject->m_iTerrainType);
    if (psObject->m_dwTeamTag)
        m_pTeams->ObjectToTeam(pcShip, psObject->m_szTeam, psObject->m_dwTeamTag);
    else
        SetObjectToNumberTeam(pcShip, 8000);
    pcShip->m_iOwnTeamSlot = psObject->m_ucOwnTeamSlot;
    pcShip->m_iOtherTeamSlot = psObject->m_ucOtherTeamSlot;
    pcShip->Fn49eea0(GetSelf()->m_pTeam);
    if (psObject->m_bTarget)
        m_pcArena->SetTarget(pcShip, 0xff);
    pcShip->m_dwUnk1e0 = 4;
    if (psObject->m_iTerrainType != 14)
    {
        pcShip->m_bUnk1ec = true;
        switch (psObject->m_iTerrainType)
        {
        case 8:
            pcShip->SetWindowSlot(1);
            pcShip->m_iUnk1b4 = 3;
            break;
        case 1:
            m_pcAllies->ObjectToAI(pcShip, NULL, new CTurretAI, "gen_turret.scr", "scripts.aoa");
            pcShip->m_iUnk1c0 = -1;
            pcShip->m_dwUnk1e0 = 3;
            pcShip->m_bUnk30c = true;
            pcShip->m_iUnk1b4 = 11;
            break;
        case 9:
            pcShip->m_bUnk310 = true;
            pcShip->m_iUnk1b4 = 5;
            break;
        case 10:
            pcShip->m_bUnk310 = true;
            pcShip->m_iUnk1b4 = 8;
            break;
        case 7:
            pcShip->m_sState.m_vUnk070 = psObject->m_vUnk9e;
            break;
        }
    }
    pcShip->m_pcOwner = (CGameSelf*)FindShipByNetId(psObject->m_dwOwnerId);
    ChangeObjectVessel((CGameObj*)pcShip, psObject->m_szVesselName, psObject->m_szDataBaseName);
    NotifyViews(GAMEVIEW_OBJECT_LOADED, (int)pcShip);
    return pcShip;
}

// FUNCTION: 0x4a9ac0 ?ChangeObjectGfx@CAoAGame@@QAE_NPAVCGameShip@@PBD@Z
bool CAoAGame::ChangeObjectGfx(CGameShip* pcShip, const char* pcName)
{
    CGameShipLabel* pcGfx = pcShip->m_pLabel;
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
        if (!pcGfx->GetLinker()->FindLink(0x51870007))
            NotifyViews(GAMEVIEW_OBJECT_GFX, (int)pcShip);
    }
    INLINE_SITES_3(pcShip)->Update2(0);
    pcGfx = pcShip->m_pLabel;
    pcShip->m_pcSystems->SetGfxObj(pcGfx);
    if (pcShip->m_pcAI && pcGfx && pcShip->m_pcAI->m_pcTargeting)
        pcShip->m_pcAI->m_pcTargeting->SetGfxObj(pcGfx);
    return true;
}

// FUNCTION: 0x4a9d60 ?ChangeObjectVesselCustom@CAoAGame@@QAE_NPAVCGameSelf@@PAUSSelfShipData@@@Z
bool CAoAGame::ChangeObjectVesselCustom(CGameSelf* pcObject, SSelfShipData* psConfig)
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
    if (!LoadObjectVessel((CGameObj*)pcObject, psConfig->m_szVesselName, psConfig->m_szDataBaseName))
        return false;
    CObjectSystems* pcSystems = pcObject->m_pcSystems;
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
            if (pcSystem->m_iType == 20)
                ((CMountShipSystem*)pcSystem)->RemoveSlots();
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
                    if (pcSrc->m_iType != 12)
                        pcSystem->CopyFrom(pcSrc, true);
                    else
                    {
                        pcSystem->CopyFrom(pcSrc, true);
                        ((CGunShipSystem*)pcSystem)->CopyGun((CGunShipSystem*)pcSrc);
                    }
                }
            }
            else if ((psConfig->m_asItems[i].m_wId & 0x4000) && pcSystem->m_iType == 20)
            {
                SObjTypeRec* psType = g_cResMgr.FindObjType(psConfig->m_asItems[i].m_wId);
                ((CMountShipSystem*)pcSystem)->AddSlot(psType);
                PreProcessPodAttach(pcObject, psType);
            }
            else
                g_cLog.Printf("PANIC CAOAWorld::ChangeObjectVesselCustom no match %ld: [0x%04X]:[%d]", i,
                              psConfig->m_asItems[i].m_wId, psConfig->m_asItems[i].m_bySystem);
        }
    }
    return ApplyObjectVessel((CGameObj*)pcObject);
}

// What a pod adds to the ship that carries it: its first system's values, or a gun.
// FUNCTION: 0x4aa590 ?PreProcessPodAttach@CAoAGame@@QAEXPAVCGameSelf@@PAUSObjTypeRec@@@Z
void CAoAGame::PreProcessPodAttach(CGameSelf* pcObject, SObjTypeRec* psType)
{
    if (!pcObject || !psType)
        return;
    CObjectSystems* pcSceneObj = pcObject->m_pcSystems;
    if (!pcSceneObj)
    {
        g_cLog.Printf("WARNING CAOAWorld::PreProcessPodAttach null SceneObj");
        return;
    }
    CShipSystem* pcPod = psType->GetSystems()->GetAt(0);
    if (!pcPod)
    {
        g_cLog.Printf("WARNING CAOAWorld::PreProcessPodAttach null I");
        return;
    }
    SShipSystemDef sDef;
    pcPod->GetDefinition(&sDef);
    switch (psType->m_iClass)
    {
    case OBJCLASS_SCANNER_POD:
    {
        CShipSystem* pcSystem = pcSceneObj->Get(7);
        if (!pcSystem)
        {
            g_cLog.Printf("WARNING CAOAWorld::PreProcessPodAttach ceSystemScanner not found");
            return;
        }
        m_fScannerPods += 1.0f;
        pcSystem->m_f70 += pcPod->m_f70 / m_fScannerPods;
        pcSystem->m_f74 += pcPod->m_f74 / m_fScannerPods;
        break;
    }
    case OBJCLASS_ECM_POD:
    {
        CShipSystem* pcSystem = pcSceneObj->Get(8);
        if (!pcSystem)
        {
            g_cLog.Printf("WARNING CAOAWorld::PreProcessPodAttach ceSystemECM not found");
            return;
        }
        m_fECMPods += 1.0f;
        pcSystem->m_f70 += pcPod->m_f70 / m_fECMPods;
        pcSystem->m_f74 += pcPod->m_f74 / m_fECMPods;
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
        pcSystem->m_f70 += pcPod->m_f70;
        pcSystem->m_f74 += pcPod->m_f74;
        break;
    }
    case OBJCLASS_SHIELD_POD:
    {
        CShipSystem* pcSystem = pcSceneObj->Get(4);
        if (!pcSystem)
        {
            g_cLog.Printf("WARNING CAOAWorld::PreProcessPodAttach ceSystemShield not found");
            return;
        }
        m_fShieldPods += 1.0f;
        pcSystem->m_f70 += pcPod->m_f70 / m_fShieldPods;
        pcSystem->m_f74 += pcPod->m_f74 / m_fShieldPods;
        break;
    }
    case OBJCLASS_GUN_POD:
    {
        CShipSystem* pcSystem = pcSceneObj->AddSystemDef(CStr("Gun Pod"), &sDef);
        if (pcSystem && pcSystem->IsGunSystem())
            ((CGunShipSystem*)pcSystem)->m_iF4 = 100;
        break;
    }
    case OBJCLASS_CANNON_POD:
    {
        CShipSystem* pcSystem = pcSceneObj->AddSystemDef(CStr("Cannnon Pod"), &sDef);
        if (pcSystem && pcSystem->IsGunSystem())
            ((CGunShipSystem*)pcSystem)->m_iF4 = 100;
        break;
    }
    case OBJCLASS_ENERGY_POD:
        pcSceneObj->m_f84 += pcPod->m_fMax;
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
        g_cLog.Printf("WARNING CAOAWorld::PreProcessPodAttach Unhandled [%d]", psType->m_iClass);
        break;
    }
}

// FUNCTION: 0x412920 ?Find@?$CLinkIDList@II@@QAEPAV?$CLinkIDNode@II@@ABI@Z
// FUNCTION: 0x455e40 ?DeleteNode@?$CLinkIDNode@II@@QAEXXZ
// FUNCTION: 0x4b52b0 ?AddNode@?$CLinkIDList@II@@QAEPAV?$CLinkIDNode@II@@ABI@Z
// FUNCTION: 0x4b5570 ??0?$CLinkIDNode@II@@QAE@PAV?$CLinkIDList@II@@ABI@Z
// FUNCTION: 0x4b5210 ?GetItem@?$CLinkIDList@II@@QAEPAIABI@Z
// FUNCTION: 0x4b5240 ?CanNotify@?$CClassLinker@VCAoAGame@@@@QAE_NXZ
// FUNCTION: 0x4b5760 ?Add@?$CVarArray@USInviteEntry@@@@QAEIIPBUSInviteEntry@@@Z
// FUNCTION: 0x4b5960 ?Add@?$CVarArray@USSolicitEntry@@@@QAEIIPBUSSolicitEntry@@@Z
// FUNCTION: 0x4b4a80 ??1?$CClassLinker@VCAoAGame@@@@UAE@XZ
// FUNCTION: 0x4b51d0 ??_G?$CClassLinker@VCAoAGame@@@@UAEPAXI@Z
