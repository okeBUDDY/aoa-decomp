// The teams of the game (0x4c9940-0x4c9d9a). The class names in the log texts are
// CTeamHdlr's; the header still calls it CTeamList.
#include "Str.hpp"
#include "WinTypes.hpp"
#include "LogFile.hpp"
#include "AoAGame.h"

// FUNCTION: AOA_2_8_0 0x4c9940
CTeam::CTeam()
{
    strcpy(m_szName, "--");
    m_dwTag = 0;
    m_pcNext = NULL;
    m_iShips = 0;
    m_pcOwner = NULL;
    m_pcMembers = NULL;
    m_bUnk24 = false;
}

// FUNCTION: AOA_2_8_0 0x4c9980
CTeam::~CTeam()
{
    while (m_pcMembers)
    {
        STeamMember* pcNext = m_pcMembers->m_pcNext;
        delete m_pcMembers;
        m_pcMembers = pcNext;
    }
}

// FUNCTION: AOA_2_8_0 0x4c99b0
CTeamList::CTeamList()
{
    m_pcFirst = NULL;
    m_dwLastTag = 0;
}

// FUNCTION: AOA_2_8_0 0x4c99c0
CTeamList::~CTeamList()
{
    while (m_pcFirst)
        Delete(m_pcFirst);
}

// FUNCTION: AOA_2_8_0 0x4c9a30
CTeam* CTeamList::Create(const char* pcName, DWORD dwTag)
{
    CTeam* pcTeam = NULL;
    for (CTeam* pc = m_pcFirst; pc; pc = pc->m_pcNext)
    {
        if (pc->m_dwTag == dwTag)
        {
            pcTeam = pc;
            break;
        }
    }
    if (!pcTeam)
    {
        pcTeam = new CTeam;
        pcTeam->m_pcNext = m_pcFirst;
        m_pcFirst = pcTeam;
    }
    if (strlen(pcName) > sizeof(pcTeam->m_szName) - 1)
    {
        strncpy(pcTeam->m_szName, pcName, sizeof(pcTeam->m_szName));
        pcTeam->m_szName[sizeof(pcTeam->m_szName) - 1] = 0;
    }
    else
        strcpy(pcTeam->m_szName, pcName);
    for (pc = m_pcFirst; pc; pc = pc->m_pcNext)
        if (pc->m_dwTag > m_dwLastTag)
            m_dwLastTag = pc->m_dwTag + 1;
    if (dwTag)
        pcTeam->m_dwTag = dwTag;
    else
        pcTeam->m_dwTag = ++m_dwLastTag;
    return pcTeam;
}

// FUNCTION: AOA_2_8_0 0x4c9b40
void CTeamList::Remove(CGameShip* pcShip)
{
    if (!pcShip)
        return;
    CTeam* pcTeam = pcShip->m_pTeam;
    if (!pcTeam)
        return;
    pcTeam->m_iShips--;
    pcShip->m_pTeam = NULL;
    if (pcTeam->m_iShips <= 0)
        Delete(pcTeam);
}

// FUNCTION: AOA_2_8_0 0x4c9bd0
CTeam* CTeamList::Add(CGameShip* pcShip, CTeam* pcTeam)
{
    if (!pcTeam)
    {
        g_cLog.Printf("WARNING CTeamHdlr::ObjectToTeam1 T NULL");
        return NULL;
    }
    if (!pcShip)
        return NULL;
    for (CTeam* pc = m_pcFirst; pc; pc = pc->m_pcNext)
        if (pcTeam->m_dwTag == pc->m_dwTag && pcTeam != pc)
            g_cLog.Printf("PANIC--CTeamHdlr::ObjectToTeam [%s] has same tag as [%s] : %d", pc->m_szName, pcTeam->m_szName, pc->m_dwTag);
    CTeam* pcOld = pcShip->m_pTeam;
    if (pcOld)
    {
        pcOld->m_iShips--;
        pcShip->m_pTeam = NULL;
        if (pcOld->m_iShips <= 0)
            Delete(pcOld);
    }
    pcTeam->m_iShips++;
    pcShip->m_pTeam = pcTeam;
    return pcTeam;
}

// FUNCTION: AOA_2_8_0 0x4c9cd0
CTeam* CTeamList::ObjectToTeam(CGameShip* pcShip, const char* pcName, DWORD dwTag)
{
    if (!pcShip)
        return NULL;
    CTeam* pcTeam = Create(pcName, dwTag);
    if (!pcTeam)
    {
        g_cLog.Printf("WARNING CTeamHdlr::ObjectToTeam3 T NULL");
        return NULL;
    }
    return Add(pcShip, pcTeam);
}

// FUNCTION: AOA_2_8_0 0x4c9d20
CTeam* CTeamList::Find(const char* pcName)
{
    if (pcName)
        for (CTeam* pc = m_pcFirst; pc; pc = pc->m_pcNext)
            if (!strcmp(pc->m_szName, pcName))
                return pc;
    return NULL;
}

// FUNCTION: AOA_2_8_0 0x4c9d80
CTeam* CTeamList::FindByTag(DWORD dwTag)
{
    for (CTeam* pc = m_pcFirst; pc; pc = pc->m_pcNext)
        if (pc->m_dwTag == dwTag)
            return pc;
    return NULL;
}
