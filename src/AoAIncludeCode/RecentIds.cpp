// CRecentIds (0x4C3410-0x4C34BD; the original's file and names are unknown).
#include "AoAGame.h"
#include "Str.hpp"
#include "WinTypes.hpp"

// FUNCTION: AOA_2_8_0 0x4C3410
// ??0CRecentIds@@QAE@I@Z
CRecentIds::CRecentIds(unsigned int uMax) {
  m_uMax = uMax;
  m_pdwList = new DWORD[m_uMax];
  for (unsigned int i = 0u; i < m_uMax; i++) m_pdwList[i] = 0u;
  m_uNext = 0u;
}

// FUNCTION: AOA_2_8_0 0x4C3450
// ?Reset@CRecentIds@@QAEXXZ
void CRecentIds::Reset() {
  for (unsigned int i = 0u; i < m_uMax; i++) m_pdwList[i] = 0u;
  m_uNext = 0u;
}

// FUNCTION: AOA_2_8_0 0x4C3470
// ?Add@CRecentIds@@QAE_NK@Z
bool CRecentIds::Add(DWORD dwValue) {
  for (unsigned int i = 0u; i < m_uMax; i++) {
    if (m_pdwList[i] == dwValue) return false;
  }
  if (m_pdwList) {
    m_pdwList[m_uNext] = dwValue;
    m_uNext++;
    if (m_uNext >= m_uMax) m_uNext = 0u;
  }
  return true;
}

// Folded with 0x495F00 in the exe.
CRecentIds::~CRecentIds() { delete[] m_pdwList; }
