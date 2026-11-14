// FLAGS: /MD /W3 /GX /O2 /Ob2 /DWIN32 /DNDEBUG /D_WINDOWS /D_AFXDLL /D_MBCS
// CAoAGame (AoA_World.cpp). Only the functions recovered so far.
#define LINKLIST_DEFINE_FIND
#include "StdAfx.h"
#include "AoAScene.h"
#include "AoAGame.h"
#include "AoAClient.h"
#include "AOAStationDlg.h"
#include "ClientComm.h"
#include "../AoAIncludeCode/ResMgr.hpp"
#include "../AoADBaseCode/GunSystemData.hpp"
#include "../UtilCode/Timer.hpp"
#include "../AoAIncludeCode/AoA_Gunshot.hpp"

extern CResMgr g_cResMgr;          // 0x5e4200
extern CTimer* g_pTimer;           // 0x5e350c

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
    CShipSystems* pcSystems = pcShip->m_pcSystems;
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
    CShipSystems* pcSystems = pcSelf->m_pcSystems;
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

// Asks for pcShip to join the new team pcTeam (no tag yet).
static inline void RequestNewTeam(CAoAGame* pcGame, CGameShip* pcShip, const char* pcTeam)
{
    if (pcShip && pcTeam)
    {
        SObjectTeam sRequest;
        sRequest.m_dwObjectId = pcShip->m_dwNetId;
        sRequest.m_dwTeamTag = 0;
        strcpy(sRequest.m_szTeam, pcTeam);
        sRequest.m_bUnk2d = true;
        pcGame->ObjectToTeam(&sRequest);
    }
}

// FUNCTION: 0x4b0660 ?SetArenaList@CAoAGame@@QAEXPAUSArenaListEntry@@I@Z
// Near miss: the original loads psEntry after the uCount test (ours before),
// and the inlined CVarArray::Add's element copy loop computes the source as
// list + offset where ours adds the other way round.
void CAoAGame::SetArenaList(SArenaListEntry* psEntries, unsigned int uCount)
{
    unsigned int i = 0;
    m_cArenaList.Empty();
    m_bAllArenas = false;
    SArenaListEntry* psEntry;
    for (psEntry = psEntries; i < uCount; i++)
    {
        if (!strcmp(psEntry->m_szName, "_all"))
        {
            m_bAllArenas = true;
            m_bArenaListSet = true;
            return;
        }
        m_cArenaList.Add(1, psEntry);
        psEntry++;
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
            RequestNewTeam(this, pcShip, szTeam);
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
    for (unsigned int i = 0; i < m_dwTableShips; i++)
    {
        if (!pView || pView->m_fUnk98 == 0.0f)
            m_ppShipTable[i]->Update2(g_pTimer->m_dwNow);
        else
        {
            m_ppShipTable[i]->Update(dwFrameTime);
            m_ppShipTable[i]->Project(pcSelf, pView, 0);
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
        m_pcAllies->OnSecond(&sTick);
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
    for (unsigned int i = 0; i < m_cGroups.m_uCount; i++)
    {
        SGameGroup* psGroup = m_cGroups.m_pList[i];
        int j;
        for (j = 0; j < (int)psGroup->m_cEntries.m_uCount; j++)
            Update4b2740(psGroup, &psGroup->m_cEntries.m_pacList[j]);
        for (j = 0; j < (int)psGroup->m_cShips.m_uCount; j++)
            Update4b28f0(psGroup, psGroup->m_cShips.m_pacList[j]);
    }
}
#pragma auto_inline(on)

// FUNCTION: 0x4a7b40 ?Update4a7b40@CAoAGame@@QAEXH@Z
// Near miss: the original's loop pointer is &ship.m_sState.m_dwControls
// (every field is addressed from +0xf4); ours is based on m_pLabel. The
// logic and branch layout are otherwise the same.
void CAoAGame::Update4a7b40(int iArg)
{
    if (m_pcWarningIndicatorNotify == NULL)
        return;
    DWORD i;
    for (i = 0; i < m_ucGameType; i++)
    {
        m_acSelf[i].m_bInWarningRange = false;
        if (m_acSelf[i].m_pLabel && (DWORD)m_acSelf[i].m_pLabel->m_fUnk168 < 20000 &&
            (m_acSelf[i].m_sState.m_dwControls & 0x40))
        {
            m_acSelf[i].m_bInWarningRange = IsInWarningRange(&m_acSelf[i].m_sState, &GetSelf()->m_sState);
            if (m_acSelf[i].m_bInWarningRange)
                m_pcWarningIndicatorNotify->OnShipInRange(&m_acSelf[i]);
        }
    }
    for (i = 0; i < m_usLimit; i++)
    {
        m_acShips[i].m_bInWarningRange = false;
        if (m_acShips[i].m_pLabel && (DWORD)m_acShips[i].m_pLabel->m_fUnk168 < 20000 &&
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
    CGameShip* pcTarget = g_pScene->m_pcMissileAI->m_pTarget;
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
            float fX = pcShip->m_sState.m_vPos.x - GetSelf()->m_sState.m_vPos.x;
            float fY = pcShip->m_sState.m_vPos.y - GetSelf()->m_sState.m_vPos.y;
            float fZ = pcShip->m_sState.m_vPos.z - GetSelf()->m_sState.m_vPos.z;
            float fDist = (float)sqrt(fZ * fZ + fY * fY + fX * fX);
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
    if (i < m_dwTableShips)
        return m_ppShipTable[i];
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

// FUNCTION: 0x4a99c0 ?SpawnMentor@CAoAGame@@QAEXPBD0KKK@Z
void CAoAGame::SpawnMentor(const char* pcName, const char* pcType, DWORD dwArg3, DWORD dwArg4, DWORD dwArg5)
{
    if (GetSelf()->IsChatEnabled())
    {
        g_pClientComm->SendSpawnMentor(0, pcName, pcType, dwArg3, dwArg4, dwArg5);
        return;
    }
    OnEnterSafeZone(GetSelf());
    CGameShip* pcShip = AddAI(pcType, dwArg3, dwArg4, dwArg5, NULL);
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
            for (DWORD i = 0; i < m_dwTableShips; i++)
                if (m_ppShipTable[i]->m_dwNetId == dwId)
                {
                    pcObj = m_ppShipTable[i];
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
    Fn4b0ad0(pcObj->m_pTeam, pcObj);
    m_pTeams->Remove(pcObj);
    if (IsSelfShip(pcObj))
        m_pcTeamView->Fn4b9140(pcObj);
    if (!pcTeam)
    {
        pcTeam = m_pTeams->Create(pRequest->m_szTeam, pRequest->m_dwTeamTag);
        m_pTeams->Add(pcObj, pcTeam);
        Fn4b0ad0(pcObj->m_pTeam, NULL);
    }
    else
    {
        m_pTeams->Add(pcObj, pcTeam);
        if (!pcTeam->m_pcOwner)
            Fn4b0ad0(pcObj->m_pTeam, NULL);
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
        m_pcSquadMgr->Init(this, 0);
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
// Near miss (12 bytes): the original stores the throttle before loading
// m_dwUnk3c; ours schedules that store after the test.
void CAoAGame::SetSelfThrottle(WORD wUnk10e, short sThrottle)
{
    m_acSelf[0].m_sState.m_wUnk10e = wUnk10e;
    m_acSelf[0].m_sState.m_sThrottle = sThrottle;
    NotifyViews(GAMEVIEW_SELF_CONTROLS, (int)&m_acSelf[0]);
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
        CShipSystems* pcSystems = pcObject->m_pcSystems;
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
                          psDamage->m_usSystemId, pcSystems->m_pcName ? pcSystems->m_pcName : "");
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
    GetListenerList()->m_cInvites.Add(1, &sEntry);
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
    GetListenerList()->m_cSolicits.Add(1, &sEntry);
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
            if ((!m_pcAllies->IsAllied(pcShip) || pcShip->m_iUnk1d8 == 1) &&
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
        for (DWORD i = 0; i < m_dwTableShips; i++)
            if (m_ppShipTable[i]->m_dwNetId == dwId)
            {
                pcObj = m_ppShipTable[i];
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
    if (!m_pcMissions->Load(pcName, pcMission))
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
    m_pcAllies->OnSelfShip(pcSelf);
    ApplyShipUpdate(pcSelf, psData);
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
    CShipSystems* pcSystems = pcSceneObj->m_pcSystems;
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
    CShipSystems* pcSystems = pcObject->m_pcSystems;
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


// FUNCTION: 0x4aaaf0 ?ApplyObjectVessel@CAoAGame@@QAE_NPAVCGameObj@@@Z
// Near miss: the original calls the pending-list helpers inside NotifyViews
// out of line (Find 0x412920, DeleteNode 0x455e40, RemoveAll 0x5293c0,
// GetItem 0x4b5210); ours inlines them (inline budget, as in RemoveSelf and
// RemoveObject 0x4a9490).
bool CAoAGame::ApplyObjectVessel(CGameObj* pcObject)
{
    CGameShip* pcShip = (CGameShip*)pcObject;
    NotifyViews(GAMEVIEW_OBJECT_VESSEL, (int)pcShip);
    PrepareObject(pcShip);
    if (pcShip == &m_acSelf[0])
    {
        pcShip->m_bUnk1d4 = false;
        return true;
    }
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
            pcShip->SetShieldPercent(pcShield->m_fLevel);
            return true;
        }
    }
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
