// How loaded missiles slow a ship's acceleration and turning
// (0x4C1100-0x4C11F0; the original's file and names are unknown).
#include "AoAGame.h"
#include "Str.hpp"
#include "WinTypes.hpp"

// Not used by anything.
// SYNTHETIC: AOA_2_8_0 0x4C10C0
// $E
// GLOBAL: AOA_2_8_0 0x5E3DA8
SFlightScale g_sTurnFactor;

// FUNCTION: AOA_2_8_0 0x4C1100
// ??0SFlightScale@@QAE@XZ
SFlightScale::SFlightScale() {
  m_fAccel = 1.0f;
  m_fTurn = 1.0f;
  m_fMaxAccel = 1.0f;
  m_fMaxTurn = 1.0f;
  m_fMinAccel = 0.0f;
  m_fMinTurn = 0.0f;
}

// FUNCTION: AOA_2_8_0 0x4C1120
// ?Reset@SFlightScale@@QAEXXZ
void SFlightScale::Reset() {
  m_fAccel = 1.0f;
  m_fTurn = 1.0f;
  m_fMaxAccel = 1.0f;
  m_fMaxTurn = 1.0f;
  m_fMinAccel = 0.0f;
  m_fMinTurn = 0.0f;
}

// FUNCTION: AOA_2_8_0 0x4C1140
// ?SetTurn@SFlightScale@@QAEXM@Z
void SFlightScale::SetTurn(float fTurn) {
  if (fTurn >= m_fMinTurn && fTurn <= m_fMaxTurn) m_fTurn = fTurn;
}

// FUNCTION: AOA_2_8_0 0x4C1170
// ?CalcAccel@SFlightScale@@QAEMHHM@Z
float SFlightScale::CalcAccel(int iCount, int iHeavy, float fPart) {
  m_fAccel = m_fMaxAccel;
  for (unsigned int i = 0u; i < (unsigned int)iCount; i++) {
    float fLoss;
    if (i < (unsigned int)iHeavy)
      fLoss = (iHeavy - i) * fPart;
    else
      fLoss = fPart;
    m_fAccel *= 1.0f - fLoss;
  }
  if (m_fAccel < m_fMinAccel)
    m_fAccel = m_fMinAccel;
  else if (m_fAccel > m_fMaxAccel)
    m_fAccel = m_fMaxAccel;
  return m_fAccel;
}
