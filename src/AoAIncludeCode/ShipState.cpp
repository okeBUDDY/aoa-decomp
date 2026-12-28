// A ship's flight state (0x4C0E10-0x4C10BF; the original's file and names are
// unknown).
#include "AoAGame.h"
#include "Str.hpp"
#include "Timer.hpp"
#include "WinTypes.hpp"

extern CTimer* g_pcTime;  // 0x5E350C
#include <math.h>

#define KEEP_CONTROLS_TIME 3000u  // ms

// FUNCTION: AOA_2_8_0 0x4C0E10
// ??0SShipState@@QAE@XZ
SShipState::SShipState() { Reset(); }

// FUNCTION: AOA_2_8_0 0x4C0E30
// ?Reset@SShipState@@QAEXXZ
void SShipState::Reset() {
  m_sShake.m_fStrength = 0.0f;
  m_sShake.m_fRate = 0.0f;
  m_sShake.m_fDecay = 0.0f;
  m_sShake.m_fOffsetX = 0.0f;
  m_sShake.m_fOffsetY = 0.0f;
  m_sShake.m_fOffsetZ = 0.0f;
  m_sShake.m_fSwingX = 0.0f;
  m_sShake.m_fSwingY = 0.0f;
  m_sShake.m_fSwingZ = 0.0f;
  m_vRight.x = 1.0f;
  m_vRight.y = 0.0f;
  m_vRight.z = 0.0f;
  m_vDir.x = 0.0f;
  m_vDir.y = 0.0f;
  m_vDir.z = 1.0f;
  m_vUp.x = 0.0f;
  m_vUp.y = 1.0f;
  m_vUp.z = 0.0f;
  m_fSpeed = 0.0f;
  m_vPos.x = 0.0f;
  m_vPos.y = 0.0f;
  m_vPos.z = 0.0f;
  m_vTurnNow.x = 0.0f;
  m_vTurnNow.y = 0.0f;
  m_vTurnNow.z = 0.0f;
  m_vTurnAccel.x = 0.0f;
  m_vTurnAccel.y = 0.0f;
  m_vTurnAccel.z = 0.0f;
  m_vVelocity.x = 0.0f;
  m_vVelocity.y = 0.0f;
  m_vVelocity.z = 0.0f;
  m_vAccel.x = 0.0f;
  m_vAccel.y = 0.0f;
  m_vAccel.z = 0.0f;
  m_fEnginePower = 0.0f;
  m_vServerPos.y = 0.0f;
  m_vServerPos.z = 0.0f;
  m_vServerPos.x = 0.0f;
  m_vServerRight.x = 1.0f;
  m_vServerRight.y = 0.0f;
  m_vServerRight.z = 0.0f;
  m_vServerDir.x = 0.0f;
  m_vServerDir.y = 0.0f;
  m_vServerDir.z = 1.0f;
  m_aafServerAxis[0][0] = 1.0f;
  m_aafServerAxis[1][1] = 1.0f;
  m_aafServerAxis[2][2] = 1.0f;
  m_aafServerAxis[0][1] = 0.0f;
  m_aafServerAxis[0][2] = 0.0f;
  m_aafServerAxis[1][0] = 0.0f;
  m_aafServerAxis[1][2] = 0.0f;
  m_aafServerAxis[2][0] = 0.0f;
  m_aafServerAxis[2][1] = 0.0f;
  m_aafAxis[0][0] = 1.0f;
  m_aafAxis[1][1] = 1.0f;
  m_aafAxis[2][2] = 1.0f;
  m_aafAxis[0][1] = 0.0f;
  m_aafAxis[0][2] = 0.0f;
  m_aafAxis[1][0] = 0.0f;
  m_aafAxis[1][2] = 0.0f;
  m_aafAxis[2][0] = 0.0f;
  m_aafAxis[2][1] = 0.0f;
  m_fTurnX = 0.0f;
  m_fTurnY = 0.0f;
  m_fTurnZ = 0.0f;
  m_vWantVelocity.x = 0.0f;
  m_vWantVelocity.y = 0.0f;
  m_vWantVelocity.z = 0.0f;
  m_dwControls = 0u;
  m_dwTime = 0u;
  m_bUnusedA = false;
  m_bUnusedB = false;
  m_dwPowerupType = 0u;
  m_dwCollisionEnd = 0u;
  m_bUnusedC = false;
  m_sLimits.Clear();
  m_sFlightScale.Reset();
  m_dwDirection = 1u;
}

// FUNCTION: AOA_2_8_0 0x4C0FD0
// ?KeepControls@SShipState@@QAEXXZ
void SShipState::KeepControls() {
  m_dwControlsEnd = g_pcTime->m_dwNow + KEEP_CONTROLS_TIME;
}

// FUNCTION: AOA_2_8_0 0x4C0FF0
// ?SetPos@SShipState@@QAEXMMM@Z
void SShipState::SetPos(float fX, float fY, float fZ) {
  m_vPos.x = fX;
  m_vPos.y = fY;
  m_vPos.z = fZ;
  m_vServerPos.x = fX;
  m_vServerPos.y = fY;
  m_vServerPos.z = fZ;
}

// FUNCTION: AOA_2_8_0 0x4C1020
// ?SetVelocity@SShipState@@QAEXMMM@Z
void SShipState::SetVelocity(float fX, float fY, float fZ) {
  m_vVelocity.x = fX;
  m_vVelocity.y = fY;
  m_vVelocity.z = fZ;
  SetWantVelocity(fX, fY, fZ);
  m_fSpeed = (float)sqrt(fX * fX + fY * fY + fZ * fZ);
}

// FUNCTION: AOA_2_8_0 0x4C1080
// ?DistanceTo@SShipState@@QAEMPAU1@@Z
float SShipState::DistanceTo(SShipState* psOther) {
  float fZ = psOther->m_vPos.z - m_vPos.z;
  float fY = psOther->m_vPos.y - m_vPos.y;
  float fX = psOther->m_vPos.x - m_vPos.x;
  return (float)sqrt(fX * fX + fY * fY + fZ * fZ);
}

#if AOA_VERSION >= AOA_2_9_2
// FUNCTION: AOA_2_9_2 0x4BEA40
// ?DistanceTo@SShipState@@QAEMMMM@Z
float SShipState::DistanceTo(float fX, float fY, float fZ) {
  float fDX = fX - m_vPos.x;
  float fDY = fY - m_vPos.y;
  float fDZ = fZ - m_vPos.z;
  return (float)sqrt(fDX * fDX + fDY * fDY + fDZ * fDZ);
}
#endif
