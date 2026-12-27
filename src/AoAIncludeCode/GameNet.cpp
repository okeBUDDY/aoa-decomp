// CGameNet, the network side of a peer (0x4C2350-0x4C2518; the original's file
// and names are unknown).
#include "AoAGame.h"
#include "Str.hpp"
#include "Timer.hpp"
#include "WinTypes.hpp"

extern CTimer* g_pcTime;  // 0x5E350C

// FUNCTION: AOA_2_8_0 0x4C2350
// ??0CGameNet@@QAE@XZ
CGameNet::CGameNet() {
  m_psSent = NULL;
  m_dwLastHeard = 0u;
  Reset();
}

// FUNCTION: AOA_2_8_0 0x4C23C0
// ??1CGameNet@@QAE@XZ
CGameNet::~CGameNet() { SAFE_DELETE(m_psSent); }

// FUNCTION: AOA_2_8_0 0x4C23F0
// ?Reset@CGameNet@@QAEXXZ
void CGameNet::Reset() {
  m_cServer.m_cAddr.sin_family = AF_INET;
  m_cServer.m_cAddr.sin_addr.s_addr = htonl(INADDR_ANY);
  m_cPings.Reset();
  Touch();
  m_dwUnusedC = 0u;
  m_dwLastHeard = 0u;
}

// FUNCTION: AOA_2_8_0 0x4C2440
// ?StartUpdates@CGameNet@@QAEXPAK@Z
void CGameNet::StartUpdates(DWORD* pdwIntervals) {
  if (!m_psSent) m_psSent = new SSentState;
  m_psSent->m_pdwIntervals = pdwIntervals;
}

// FUNCTION: AOA_2_8_0 0x4C24E0
// ?SetLastHeard@CGameNet@@QAEXK@Z
void CGameNet::SetLastHeard(DWORD dwTime) {
  if (dwTime > m_dwLastHeard) m_dwLastHeard = dwTime;
}

// FUNCTION: AOA_2_8_0 0x4C2500
// ?Touch@CGameNet@@QAEXXZ
void CGameNet::Touch() { SetLastHeard(g_pcTime->m_dwNow); }
