// The arithmetic of turning towards a direction (0x4E0E80-0x4E1518; the
// original file name is unknown, directory ..\..\Src\AoAAICode).
#include <math.h>
#include "AoAGame.h"
#include "AutoPilot.hpp"
#include "GfxItemBase.hpp"
#include "Str.hpp"
#include "WinTypes.hpp"

extern CAOAWorld* g_pcWorld;  // 0x5E34F4

#define MIN_TURN_ANGLE 0.001745f  // a tenth of a degree
#define TURN_TICK (1.0f / 30.0f)

#define TURN_NEVER 999.0f     // the time a turn takes without turning
#define SLOW_TURN_ANGLE 5.0f  // degrees, nearer than that the ship turns slower
#define SLOW_TURN_PART 10.0f
#define TURN_DONE_ANGLE 0.1f

#define DEGREES_PER_RADIAN 57.29578f

#define RIGHT_ANGLE 90.0f  // degrees
#define HALF_TURN 180.0f

// FUNCTION: AOA_2_8_0 0x4E0E80
// ?GetTurnRate@CTurnMath@@QAEMPBU_D3DVECTOR@@00MMM@Z
float CTurnMath::GetTurnRate(const D3DVECTOR* pvDir, const D3DVECTOR* pvAhead,
                             const D3DVECTOR* pvSide, float fRate, float fAccel,
                             float fMaxRate) {
  float fAhead = ((const CVector*)pvDir)->Dot(*(const CVector*)pvAhead);
  float fSide = ((const CVector*)pvDir)->Dot(*(const CVector*)pvSide);
  float fAngle;
  if (fAhead != 0.0f)
    fAngle = (float)atan(ABS(fSide / fAhead)) * DEGREES_PER_RADIAN;
  else
    fAngle = RIGHT_ANGLE;
  if (fAhead < 0.0f) fAngle = HALF_TURN - fAngle;
  float fStop = ABS(fRate / fAccel);
  float fTime;
  if (fRate != 0.0f)
    fTime = ABS(fAngle / fRate);
  else
    fTime = fStop + 1.0f;
  float fResult = fMaxRate;
  if (ABS(fStop - fTime) < TURN_TICK)
    fResult = fRate;
  else if (ABS(fAngle) < SLOW_TURN_ANGLE)
    fResult = ABS(fAngle) * fMaxRate / SLOW_TURN_PART;
  else if (fStop >= fTime)
    fResult = 0.0f;
  if (fAngle < TURN_DONE_ANGLE) fResult = 0.0f;
  if (fSide < 0.0f) fResult = -fResult;
  return fResult;
}

// FUNCTION: AOA_2_8_0 0x4E1030
// ?TurnShip@CTurnMath@@QAEXPAVCGameShip@@PBU_D3DVECTOR@@@Z
void CTurnMath::TurnShip(CGameShip* pcShip, const D3DVECTOR* pvDir) {
  if (!pcShip) return;
  pcShip->m_sState.SetTurnRateX(GetTurnRate(
      pvDir, &((CGfxItemBase*)pcShip->m_pcGfxObj)->m_cNode.GetMatrix()->m_vDir,
      &((CGfxItemBase*)pcShip->m_pcGfxObj)->m_cNode.GetMatrix()->m_vRight,
      pcShip->m_sState.m_vTurnNow.x / TURN_UNITS,
      pcShip->m_sState.m_sLimits.m_usTurnAccelX / TURN_UNITS,
      pcShip->m_sState.m_sLimits.m_usTurnRateX / TURN_UNITS));
  pcShip->m_sState.SetTurnRateY(GetTurnRate(
      pvDir, &((CGfxItemBase*)pcShip->m_pcGfxObj)->m_cNode.GetMatrix()->m_vDir,
      &((CGfxItemBase*)pcShip->m_pcGfxObj)->m_cNode.GetMatrix()->m_vUp,
      pcShip->m_sState.m_vTurnNow.y / TURN_UNITS,
      pcShip->m_sState.m_sLimits.m_usTurnAccelY / TURN_UNITS,
      pcShip->m_sState.m_sLimits.m_usTurnRateY / TURN_UNITS));
  CGfxKtx* pcNode = &((CGfxItemBase*)pcShip->m_pcGfxObj)->m_cNode;
  m_fAngle =
      (float)acos(((const CVector*)pvDir)
                      ->Dot((const CVector&)pcNode->GetMatrix()->m_vDir));
}

// The server scales how fast turrets turn.
inline float GetTurretScale() { return g_pcWorld->m_fTurretOcv; }

// FUNCTION: AOA_2_8_0 0x4E11A0
// ?TurnFrame@CTurnMath@@QAEXPAVCGfxObj@@ABVCVector@@PBU_D3DVECTOR@@V3@@Z
void CTurnMath::TurnFrame(CGfxObj* pcGfx, const CVector& rvMaxRates,
                          const D3DVECTOR* pvDir, CVector vVelocity) {
  if (!pcGfx) return;
  CModelFrame& rcFrame = ((CGfxItemBase*)pcGfx)->m_cNode.m_cFrame;
  float fLen = vVelocity.GetLenRoot();
  if (fLen > 0.0f) vVelocity.DivideBy(fLen);
  CVector vDir = *(const CVector*)pvDir;
  CVector vCross;

  // about the up axis
  vCross.x = rcFrame.m_vUp.y * vDir.z - rcFrame.m_vUp.z * vDir.y;
  vCross.y = rcFrame.m_vUp.z * vDir.x - rcFrame.m_vUp.x * vDir.z;
  vCross.z = rcFrame.m_vUp.x * vDir.y - rcFrame.m_vUp.y * vDir.x;
  fLen = vCross.GetLenRoot();
  vCross.DivideBy(fLen);
  float fSide = vDir.Dot((CVector&)rcFrame.m_vRight);
  float fAhead = vDir.Dot((CVector&)rcFrame.m_vDir);
  float fAngle = (float)acos(((CVector*)&rcFrame.m_vRight)->Dot(vCross));
  m_fAngle = (float)acos(fAhead);
  float fRate = rvMaxRates.y;
  float fSpeed = rcFrame.m_vSpeed.y;
  float fTime = 0.0f;
  if (fAngle >= MIN_TURN_ANGLE) {
    if (fSpeed != 0.0f)
      fTime = ABS(fAngle / fSpeed);
    else
      fTime = TURN_NEVER;
  }
  if (fAhead >= 0.0f && fTime <= TURN_TICK) fRate *= fAngle;
  if (fAngle < MIN_TURN_ANGLE) fRate = 0.0f;
  if (fSide < 0.0f) fRate = -fRate;
  rcFrame.m_vSpeed.y = GetTurretScale() * fRate;

  // about the right axis
  vCross.x = vDir.y * rcFrame.m_vRight.z - vDir.z * rcFrame.m_vRight.y;
  vCross.y = vDir.z * rcFrame.m_vRight.x - vDir.x * rcFrame.m_vRight.z;
  vCross.z = vDir.x * rcFrame.m_vRight.y - vDir.y * rcFrame.m_vRight.x;
  fLen = vCross.GetLenRoot();
  vCross.DivideBy(fLen);
  fSide = vDir.Dot((CVector&)rcFrame.m_vUp);
  fAngle = (float)acos(((CVector*)&rcFrame.m_vUp)->Dot(vCross));
  fRate = rvMaxRates.x;
  float fSpeed2 = rcFrame.m_vSpeed.x;
  if (fAngle >= MIN_TURN_ANGLE) {
    if (fSpeed2 != 0.0f)
      fTime = ABS(fAngle / fSpeed2);
    else
      fTime = TURN_NEVER;
  }
  if (fAhead >= 0.0f && fTime <= TURN_TICK) fRate *= fAngle;
  if (fAngle < MIN_TURN_ANGLE) fRate = 0.0f;
  if (fSide >= 0.0f) fRate = -fRate;
  rcFrame.SetSpin(GetTurretScale() * fRate, 0.0f, false, 0.0f);
}

// Folded with 0x4C49D0 in the exe.
CTurnMath::CTurnMath() { m_fAngle = 0; }
