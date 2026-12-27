// CPingStats, a peer's round trip times (0x49c860-0x49c918; the original's file
// and names are unknown).
#include "Str.hpp"
#include "WinTypes.hpp"
#include "AoAGame.h"

// FUNCTION: AOA_2_8_0 0x49c860
// ?Reset@CPingStats@@QAEXXZ
void CPingStats::Reset()
{
    memset(this, 0, sizeof(CPingStats));
    m_bFirst = true;
    m_bUnk24 = true;
}

// The average of the last few, worked out once after each new one.
// FUNCTION: AOA_2_8_0 0x49c880
// ?GetPing@CGameNet@@QAEKXZ
DWORD CGameNet::GetPing()
{
    if (!m_cPings.m_bAverageKnown)
    {
        m_cPings.m_bAverageKnown = true;
        int iSum = 0;
        int iCount = 0;
        for (int i = 0; i < 3; i++)
        {
            if (m_cPings.m_adwPings[i] > 0)
            {
                iSum += m_cPings.m_adwPings[i];
                iCount++;
            }
        }
        if (iCount > 0)
            m_cPings.m_dwAverage = iSum / iCount;
        else
            m_cPings.m_dwAverage = 0;
    }
    return m_cPings.m_dwAverage;
}

// FUNCTION: AOA_2_8_0 0x49c8d0
// ?Add@CPingStats@@QAEXK@Z
void CPingStats::Add(DWORD dwPing)
{
    m_bAverageKnown = false;
    if (m_bFirst)
    {
        m_dwMin = dwPing;
        m_bFirst = false;
    }
    m_dwLast = dwPing;
    memmove(&m_adwPings[0], &m_adwPings[1], 2 * sizeof(DWORD));
    m_adwPings[2] = dwPing;
    if (dwPing > m_dwMax)
        m_dwMax = dwPing;
    if (dwPing < m_dwMin && dwPing != 0)
        m_dwMin = dwPing;
}
