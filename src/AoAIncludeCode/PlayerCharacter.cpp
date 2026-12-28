// CPlayerCharacter (0x4C1780 of build 2.9.2; the original's file and names are
// unknown).
#include "PlayerCharacter.hpp"

// FUNCTION: AOA_2_9_2 0x4C1780
// ??0CPlayerCharacter@@QAE@XZ
CPlayerCharacter::CPlayerCharacter() {
  for (int i = 0; i < PLAYER_CHARACTER_VALUES; i++) {
    m_adwUnused[i] = 0u;
    m_adwValues[i] = 0u;
  }
  m_bEmpty = true;
}

// Empty in the original, folded with 0x4010F0.
CPlayerCharacter::~CPlayerCharacter() {}

// FUNCTION: AOA_2_9_2 0x4C17B0
// ?GetValues@CPlayerCharacter@@QBEPBKXZ
const DWORD* CPlayerCharacter::GetValues() const { return m_adwValues; }

// FUNCTION: AOA_2_9_2 0x4C17C0
// ?SetValues@CPlayerCharacter@@QAEXPBK@Z
void CPlayerCharacter::SetValues(const DWORD* pdwValues) {
  if (!pdwValues) return;
  m_bEmpty = false;
  for (int i = 0; i < PLAYER_CHARACTER_VALUES; i++)
    m_adwValues[i] = pdwValues[i];
}
