// FLAGS: /MD /W3 /GX /O2 /Ob2 /DWIN32 /DNDEBUG /D_WINDOWS /D_AFXDLL /D_MBCS
// CAoAGame (AoA_World.cpp). Only the functions recovered so far.
#include "StdAfx.h"
#include "AoAScene.h"
#include "AoAGame.h"
#include "AoAClient.h"
#include "AOAStationDlg.h"
#include "ClientComm.h"

// FUNCTION: 0x4aee60
void CAoAGame::NotifyTracker(DWORD dwArg)
{
    if (m_pcTracker)
        m_pcTracker->Notify(GetSelf(), dwArg, 0);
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
