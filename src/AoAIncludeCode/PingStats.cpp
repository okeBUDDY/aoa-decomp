// CPingStats, a peer's round trip times (0x49C860-0x49C918; the original's file
// and names are unknown).
#include "AoAGame.h"
#include "Str.hpp"
#include "WinTypes.hpp"

// FUNCTION: AOA_2_8_0 0x49C860
// ?Reset@CPingStats@@QAEXXZ
void CPingStats::Reset() {
  memset(this, 0, sizeof(CPingStats));
  m_bFirst = true;
  m_bUnusedB = true;
}

// The average of the last few, worked out once after each new one.
// FUNCTION: AOA_2_8_0 0x49C880
// ?GetPing@CGameNet@@QAEKXZ
DWORD CGameNet::GetPing() {
  if (!m_cPings.m_bAverageKnown) {
    m_cPings.m_bAverageKnown = true;
    int iSum = 0;
    int iCount = 0;
    for (int i = 0; i < PINGS_KEPT; i++) {
      if (m_cPings.m_adwPings[i] > 0u) {
        iSum += m_cPings.m_adwPings[i];
        iCount++;
      }
    }
    if (iCount > 0)
      m_cPings.m_dwAverage = iSum / iCount;
    else
      m_cPings.m_dwAverage = 0u;
  }
  return m_cPings.m_dwAverage;
}

// FUNCTION: AOA_2_8_0 0x49C8D0
// ?Add@CPingStats@@QAEXK@Z
void CPingStats::Add(DWORD dwPing) {
  m_bAverageKnown = false;
  if (m_bFirst) {
    m_dwMin = dwPing;
    m_bFirst = false;
  }
  m_dwLast = dwPing;
  memmove(&m_adwPings[0], &m_adwPings[1], (PINGS_KEPT - 1u) * sizeof(DWORD));
  m_adwPings[PINGS_KEPT - 1u] = dwPing;
  if (dwPing > m_dwMax) m_dwMax = dwPing;
  if (dwPing < m_dwMin && dwPing != 0u) m_dwMin = dwPing;
}
