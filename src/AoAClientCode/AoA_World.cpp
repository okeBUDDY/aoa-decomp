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

// FUNCTION: 0x4af420
bool CAoAGame::IsSelfShip(CGameShip* pcShip)
{
    if (!pcShip)
        return false;
    return (pcShip->m_dwNetId & 0x80000000) ? true : false;
}

// FUNCTION: 0x4b0470
void CAoAGame::SetupTfcGame(int bTfc)
{
    if (bTfc)
        g_cLog.Printf("setting up TFC game, client-side");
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

// Its static init 0x4b0c90 calls the constructor and registers the atexit
// destructor in one function; ours splits them (_$E209/_$E210), so only the
// destructor is annotated.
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
        Fn4af4c0(pcObj->m_pTeam);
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
