// The teams of a game with rules and their players (0x4b8fb0-0x4b91f1).
#include "Str.hpp"
#include "WinTypes.hpp"
#include "LogFile.hpp"
#include "AoAGame.h"

// FUNCTION: AOA_2_8_0 0x4b8fb0
// ??0CGameRuleHdlr@@QAE@XZ
CGameRuleHdlr::CGameRuleHdlr()
{
    m_pcTeams = NULL;
    m_dwUnk08 = 0;
    m_dwUnk0c = 0;
    m_dwUnk10 = 0;
    m_dwUnk00 = 0;
    m_bActive = false;
}

// FUNCTION: AOA_2_8_0 0x4b8fd0
// ?RemoveAll@CGameRuleHdlr@@QAEXXZ
void CGameRuleHdlr::RemoveAll()
{
    for (STeam* pcTeam = m_pcTeams; pcTeam; pcTeam = pcTeam->m_pcNext)
    {
        while (pcTeam->m_pcPlayers)
        {
            SPlayer* pcNext = pcTeam->m_pcPlayers->m_pcNext;
            delete pcTeam->m_pcPlayers;
            pcTeam->m_pcPlayers = pcNext;
        }
    }
    while (m_pcTeams)
    {
        STeam* pcNext = m_pcTeams->m_pcNext;
        delete m_pcTeams;
        m_pcTeams = pcNext;
    }
    m_dwUnk08 = 0;
    m_dwUnk0c = 0;
    m_dwUnk10 = 0;
    m_bActive = false;
}

void CGameRuleHdlr::AddTeam(CTeam* pcTeam)
{
    STeam* pcNew = new STeam;
    pcNew->m_pcTeam = pcTeam;
    pcNew->m_pcNext = m_pcTeams;
    m_pcTeams = pcNew;
    g_cLog.Printf("CGameRuleHdlr::AddTeam [%s]", pcTeam->m_szName);
}

// FUNCTION: AOA_2_8_0 0x4b9030
// ?AddToTeam@CGameRuleHdlr@@QAEXPAVCTeam@@PAVCGameShip@@@Z
// The team is made when it is missing.
void CGameRuleHdlr::AddToTeam(CTeam* pcTeam, CGameShip* pcShip)
{
    for (STeam* pcEntry = m_pcTeams; pcEntry; pcEntry = pcEntry->m_pcNext)
    {
        for (SPlayer* pc = pcEntry->m_pcPlayers; pc; pc = pc->m_pcNext)
        {
            if (pc->m_pcShip == pcShip)
            {
                g_cLog.Printf("WARNING CGameRuleHdlr::AddToTeam re-adding [%s]", pcShip->m_szName);
                return;
            }
        }
        if (pcEntry->m_pcTeam == pcTeam)
        {
            SPlayer* pcPlayer = new SPlayer;
            pcPlayer->m_pcShip = pcShip;
            g_cLog.Printf("CGameRuleHdlr::AddToTeam adding [%s] to [%s]", pcShip->m_szName, pcTeam->m_szName);
            CGamePlayer* pcInfo = ((CGameSelf*)pcShip)->m_pPlayer;
            if (!pcInfo)
                g_cLog.Printf("WARNING CGameRuleHdlr::AddToTeam null player info [%s]", pcShip->m_szName);
            else
                pcPlayer->m_lScore = pcInfo->m_lScore;
            pcPlayer->m_pcNext = pcEntry->m_pcPlayers;
            pcEntry->m_pcPlayers = pcPlayer;
            return;
        }
    }
    AddTeam(pcTeam);
    AddToTeam(pcTeam, pcShip);
}

// FUNCTION: AOA_2_8_0 0x4b9140
// ?Remove@CGameRuleHdlr@@QAEXPAVCGameShip@@@Z
// Takes the ship out of every team, and the first team left without players.
void CGameRuleHdlr::Remove(CGameShip* pcShip)
{
    STeam* pcPrevTeam = NULL;
    for (STeam* pcTeam = m_pcTeams; pcTeam; pcTeam = pcTeam->m_pcNext)
    {
        SPlayer* pcPrev = NULL;
        for (SPlayer* pc = pcTeam->m_pcPlayers; pc; pc = pc->m_pcNext)
        {
            if (pc->m_pcShip == pcShip)
            {
                if (pcPrev)
                    pcPrev->m_pcNext = pc->m_pcNext;
                else
                    pcTeam->m_pcPlayers = pc->m_pcNext;
                delete pc;
                break;
            }
            pcPrev = pc;
        }
        if (!pcTeam->m_pcPlayers)
        {
            if (pcPrevTeam)
                pcPrevTeam->m_pcNext = pcTeam->m_pcNext;
            else
                m_pcTeams = pcTeam->m_pcNext;
            delete pcTeam;
            return;
        }
        pcPrevTeam = pcTeam;
    }
}

// FUNCTION: AOA_2_8_0 0x4b91d0
// ?HasTeam@CGameRuleHdlr@@QAE_NPAVCTeam@@@Z
bool CGameRuleHdlr::HasTeam(CTeam* pcTeam)
{
    for (STeam* pc = m_pcTeams; pc; pc = pc->m_pcNext)
    {
        if (pc->m_pcTeam == pcTeam)
            return true;
    }
    return false;
}
