// CTargetFilter (0x4c2520-0x4c2f01; the original's file and names are unknown).
#include "Str.hpp"
#include "WinTypes.hpp"
#include "TargetFilter.hpp"

// FUNCTION: AOA_2_8_0 0x4c2520
// ??0CTargetFilter@@QAE@XZ
CTargetFilter::CTargetFilter()
{
    m_dwFlags = 0;
    m_cTeamTags.SetSimpleCopy(true);
    m_cDisps.SetSimpleCopy(true);
    m_cPlayerIds.SetSimpleCopy(true);
    m_cPlayerIds.SetGrowBy(10);
}

// FUNCTION: AOA_2_8_0 0x4c2590
// ?Clear@CTargetFilter@@QAEXXZ
void CTargetFilter::Clear()
{
    m_dwFlags = 0;
    m_cTeamTags.Remove(-1, -1);
    m_cSquads.Remove(-1, -1);
    m_cDisps.RemoveAll();
    m_cPlayerIds.RemoveAll();
    m_cStationFrom.Free();
}

// FUNCTION: AOA_2_8_0 0x4c2600
// ??4CTargetFilter@@QAEXABV0@@Z
void CTargetFilter::operator=(const CTargetFilter& rcOther)
{
    m_dwFlags = rcOther.m_dwFlags;
    m_cTeamTags = rcOther.m_cTeamTags;
    m_cSquads = rcOther.m_cSquads;
    m_cDisps = rcOther.m_cDisps;
    m_cPlayerIds = rcOther.m_cPlayerIds;
    m_cStationFrom = rcOther.m_cStationFrom;
}

// FUNCTION: AOA_2_8_0 0x4c26e0
// ?HasConditions@CTargetFilter@@QAE_NH@Z
bool CTargetFilter::HasConditions(int iCount)
{
    int iFound = 0;
    DWORD dwFlags = m_dwFlags & ~(FILTER_COMMAND | FILTER_ALL | FILTER_SYSTEM);
    for (unsigned int i = 0; i < 4; i++)
    {
        if (dwFlags & (1 << i))
            iFound++;
    }
    if (iFound >= iCount)
        return true;
    return false;
}

// FUNCTION: AOA_2_8_0 0x4c2710
// ?IsSame@CTargetFilter@@QAE_NPBV1@E@Z
bool CTargetFilter::IsSame(const CTargetFilter* pcOther, BYTE byWhat)
{
    if (byWhat & FILTER_TEAMS)
    {
        if (m_cTeamTags.m_uCount != pcOther->m_cTeamTags.m_uCount)
            return false;
        if (m_cTeamTags.m_uCount && memcmp(m_cTeamTags.m_pacList, pcOther->m_cTeamTags.m_pacList, m_cTeamTags.m_uCount * sizeof(DWORD)) != 0)
            return false;
    }
    if (byWhat & FILTER_SQUADS)
    {
        if (m_cSquads.m_uCount != pcOther->m_cSquads.m_uCount)
            return false;
        if (m_cSquads.m_uCount)
        {
            for (unsigned int i = 0; i < m_cSquads.m_uCount; i++)
            {
                if (!(m_cSquads.m_pacList[i] == pcOther->m_cSquads.m_pacList[i]))
                    return false;
            }
        }
    }
    if (byWhat & FILTER_DISPS)
    {
        if (m_cDisps.m_uCount != pcOther->m_cDisps.m_uCount)
            return false;
        if (m_cDisps.m_uCount && memcmp(m_cDisps.m_pacList, pcOther->m_cDisps.m_pacList, m_cDisps.m_uCount * sizeof(DWORD)) != 0)
            return false;
    }
    if (byWhat & FILTER_PLAYERS)
    {
        if (m_cPlayerIds.m_uCount != pcOther->m_cPlayerIds.m_uCount)
            return false;
        if (m_cPlayerIds.m_uCount && memcmp(m_cPlayerIds.m_pacList, pcOther->m_cPlayerIds.m_pacList, m_cPlayerIds.m_uCount * sizeof(DWORD)) != 0)
            return false;
    }
    if ((byWhat & FILTER_COMMAND) && IsCommandOn() != pcOther->IsCommandOn())
        return false;
    if ((byWhat & FILTER_ALL) && IsAllOn() != pcOther->IsAllOn())
        return false;
    if ((byWhat & FILTER_SYSTEM) && IsSystemOn() != pcOther->IsSystemOn())
        return false;
    return true;
}

// FUNCTION: AOA_2_8_0 0x4c28e0
// ?SetAll@CTargetFilter@@QAEX_N@Z
void CTargetFilter::SetAll(bool bOn)
{
    if (bOn)
        m_bAll = 1;
    else
        m_bAll = 0;
}

// FUNCTION: AOA_2_8_0 0x4c2900
// ?SetCommand@CTargetFilter@@QAEX_N@Z
void CTargetFilter::SetCommand(bool bOn)
{
    if (bOn)
        m_bCommand = 1;
    else
        m_bCommand = 0;
}

// FUNCTION: AOA_2_8_0 0x4c2920
// ?SetSystem@CTargetFilter@@QAEX_N@Z
void CTargetFilter::SetSystem(bool bOn)
{
    if (bOn)
        m_bSystem = 1;
    else
        m_bSystem = 0;
}

// FUNCTION: AOA_2_8_0 0x4c2940
// ?SetStation@CTargetFilter@@QAEX_N@Z
void CTargetFilter::SetStation(bool bOn)
{
    if (bOn)
        m_bStation = 1;
    else
        m_bStation = 0;
}

// FUNCTION: AOA_2_8_0 0x4c2960
// ?AddTeamTag@CTargetFilter@@QAEXK@Z
void CTargetFilter::AddTeamTag(DWORD dwTag)
{
    if (!IsTeamsOn())
        m_cTeamTags.RemoveAll();
    else
    {
        unsigned int uNum = m_cTeamTags.m_uCount;
        for (unsigned int i = 0; i < uNum; i++)
        {
            DWORD dwItem = m_cTeamTags.m_pacList[i];
            if (dwItem == dwTag)
                return;
        }
    }
    m_bTeams = 1;
    unsigned int uIndex = m_cTeamTags.Add(dwTag);
}

// FUNCTION: AOA_2_8_0 0x4c2a90
// ?AddSquad@CTargetFilter@@QAEXABVCStr@@@Z
void CTargetFilter::AddSquad(const CStr& rcName)
{
    if (!IsSquadsOn())
        m_cSquads.Remove(-1, -1);
    else
    {
        const char* pcName = rcName.Str();
        for (unsigned int i = 0; i < m_cSquads.m_uCount; i++)
        {
            if (m_cSquads.m_pacList[i] == pcName)
                return;
        }
    }
    m_bSquads = 1;
    m_cSquads.Add(rcName);
}

// FUNCTION: AOA_2_8_0 0x4c2b70
// ?AddDisp@CTargetFilter@@QAEXK@Z
void CTargetFilter::AddDisp(DWORD dwDisp)
{
    // the wrong bit is tested here first
    if (!IsPlayersOn())
        m_cDisps.RemoveAll();
    else if (IsDispsOn())
    {
        unsigned int uNum = m_cDisps.m_uCount;
        for (unsigned int i = 0; i < uNum; i++)
        {
            DWORD dwItem = m_cDisps.m_pacList[i];
            if (dwItem == dwDisp)
                return;
        }
    }
    m_bDisps = 1;
    m_cDisps.Add(dwDisp);
}

// FUNCTION: AOA_2_8_0 0x4c2cb0
// ?AddPlayerId@CTargetFilter@@QAEXK@Z
void CTargetFilter::AddPlayerId(DWORD dwNetId)
{
    if (!IsPlayersOn())
        m_cPlayerIds.RemoveAll();
    else
    {
        unsigned int uNum = m_cPlayerIds.m_uCount;
        for (unsigned int i = 0; i < uNum; i++)
        {
            DWORD dwItem = m_cPlayerIds.m_pacList[i];
            if (dwItem == dwNetId)
                return;
        }
    }
    m_bPlayers = 1;
    unsigned int uIndex = m_cPlayerIds.Add(dwNetId);
}

// FUNCTION: AOA_2_8_0 0x4c2de0
// ?HasPlayerId@CTargetFilter@@QAE_NK@Z
bool CTargetFilter::HasPlayerId(DWORD dwNetId)
{
    if (IsPlayersOn())
    {
        for (unsigned int i = 0; i < m_cPlayerIds.m_uCount; i++)
        {
            if (m_cPlayerIds.m_pacList[i] == dwNetId)
                return true;
        }
    }
    return false;
}

// FUNCTION: AOA_2_8_0 0x4c2e20
// ?HasTeamTag@CTargetFilter@@QAE_NK@Z
bool CTargetFilter::HasTeamTag(DWORD dwTag)
{
    if (IsTeamsOn())
    {
        for (unsigned int i = 0; i < m_cTeamTags.m_uCount; i++)
        {
            if (m_cTeamTags.m_pacList[i] == dwTag)
                return true;
        }
    }
    return false;
}

// FUNCTION: AOA_2_8_0 0x4c2e50
// ?HasSquad@CTargetFilter@@QAE_NPBD@Z
bool CTargetFilter::HasSquad(const char* pcName)
{
    if (IsSquadsOn())
    {
        for (unsigned int i = 0; i < m_cSquads.m_uCount; i++)
        {
            if (m_cSquads.m_pacList[i] == pcName)
                return true;
        }
    }
    return false;
}

// FUNCTION: AOA_2_8_0 0x4c2ed0
// ?HasDisp@CTargetFilter@@QAE_NK@Z
bool CTargetFilter::HasDisp(DWORD dwDisp)
{
    if (IsDispsOn())
    {
        for (unsigned int i = 0; i < m_cDisps.m_uCount; i++)
        {
            if (m_cDisps.m_pacList[i] == dwDisp)
                return true;
        }
    }
    return false;
}

// Copies of inline code that the linker kept from earlier objs:
// FUNCTION: AOA_2_8_0 0x403620
// ??0CStr@@QAE@XZ
// SYNTHETIC: AOA_2_8_0 0x45ff00
// ??_ECStr@@QAEPAXI@Z
