// CPerceivedDamage: the hits that the HUD shows (0x495C00-0x495CA2).
// The original file name is not known.
// clang-format off: the headers below need these first
#include "Str.hpp"
#include "WinTypes.hpp"
#include "LogFile.hpp"
// clang-format on
#include "AoAGame.h"

// FUNCTION: AOA_2_8_0 0x495C00
// ?Clear@CPerceivedDamage@@QAEXXZ
void CPerceivedDamage::Clear() {
  m_dwCount = 0u;
  for (int i = 0; i < HITLOG_MAX; i++) m_adwNetIds[i] = 0u;
}

// FUNCTION: AOA_2_8_0 0x495C20
// ?AddEntry@CPerceivedDamage@@QAEXKD@Z
void CPerceivedDamage::AddEntry(DWORD dwNetId, char cGun) {
  for (DWORD i = 0u; i < m_dwCount; i++) {
    if (m_adwNetIds[i] == dwNetId && m_acGuns[i] == cGun) {
      m_abHits[i]++;
      return;
    }
  }
  if (m_dwCount >= HITLOG_MAX) {
    g_cLog.Printf("CPerceivedDamage::AddEntry : too many entries? no way");
    return;
  }
  m_adwNetIds[m_dwCount] = dwNetId;
  m_acGuns[m_dwCount] = cGun;
  m_abHits[m_dwCount] = 1u;
  m_dwCount++;
}
