// Steers a ship or a missile (0x4E3E90-0x4E4D36; the original file name is
// unknown, directory ..\..\Src\AoAAICode).

// the headers below need these first
#include <math.h>
#if AOA_VERSION >= AOA_2_9_2
#include <string>
#endif
#include "AoAGame.h"
#include "Str.hpp"
#include "WinTypes.hpp"

#include "AutoPilot.hpp"
#include "GfxItemBase.hpp"
#include "GfxTxtWin.hpp"
#include "Timer.hpp"

extern CTimer* g_pcTime;                             // 0x5E350C
float SolveQuadratic(float fA, float fB, float fC);  // SolveQuadratic.cpp

// still closing in this slowly counts as having arrived
#define ARRIVED_SPEED 40.0f
#define VELOCITY_KEEP_TIME 500u  // ms, the velocity is read again after that
// s, from there on the target's speed is matched only in part
#define LONG_LEAD_TIME 2.5f
// how fast the lead comes to its full with the distance
#define LEAD_GROWTH 0.000125f
// s, the way to a target nearer than that is not led
#define LEAST_LEAD_TIME 0.4f
#define NO_WAY_LEFT 10.0f
#define NEXT_GOAL_DIST 1000.0f  // so near to a goal it goes on to the next one

// how near to its target it wants to get
#define AUTOPILOT_DEFAULT_RANGE 1000.0f
#define ROLL_LIKE_ANGLE DEGREE  // it flies towards the target then
#define TURN_LEAST_SPEED 50.0f  // so slow it does not turn the way it flies

// FUNCTION: AOA_2_8_0 0x4E3E90
// ??0CAutoPilot@@QAE@XZ
CAutoPilot::CAutoPilot() : m_cGoals(true) {
  m_fRange = AUTOPILOT_DEFAULT_RANGE;
  m_fDist = 0;
  m_fClosing = 0;
  m_fEta = 0;
  m_fStopTime = 0;
  m_fWantSpeed = 0;
  m_bClosing = false;
  m_bAccelerate = false;
  m_bMeet = false;
  m_bMatch = false;
  m_fTargetSize = 0;
  m_bOn = false;
  m_fDistLeft = 0;
#if AOA_VERSION >= AOA_2_8_2
  m_bRollLikeTarget = false;
#endif
  m_uFirstRow = 0u;
  m_fLastTargetSpeed = 0;
  m_bBrake = false;
  m_vOffset.x = 0;
  m_vOffset.y = 0;
  m_vOffset.z = 0;
  m_bFromEdge = true;
  m_pcTarget = NULL;
  m_dwTime = 0u;
  m_vVelocity.x = 0;
  m_vVelocity.y = 0;
  m_vVelocity.z = 0;
  m_fSpeed = MAX_THROTTLE;
  m_iGoal = 0;
  m_vMatch.x = 0;
  m_vMatch.y = 0;
  m_vMatch.z = 0;
  m_pcWindow = NULL;
}

// FUNCTION: AOA_2_8_0 0x4E3F70
// ?SetRange@CAutoPilot@@QAEXM@Z
void CAutoPilot::SetRange(float fRange) { m_fRange = fRange; }

// The radius of the sphere around a model.
inline float GetRadius(CGfxItemBase* pcGfx) { return pcGfx->m_fRadius; }

// FUNCTION: AOA_2_8_0 0x4E3F80
// ?SetTarget@CAutoPilot@@QAEXPAVCGameShip@@@Z
// FUNCTION: AOA_2_9_2 0x4E35F0
// ?SetTarget@CAutoPilot@@QAE_NPAVCGameShip@@@Z
// FUNCTION: AOA_2_8_2 0x4E4BA0
// ?SetTarget@CAutoPilot@@QAE_NPAVCGameShip@@@Z
#if AOA_VERSION >= AOA_2_8_2
bool CAutoPilot::SetTarget(CGameShip* pcTarget) {
  if (m_pcTarget == pcTarget) return false;
#else
void CAutoPilot::SetTarget(CGameShip* pcTarget) {
  if (m_pcTarget == pcTarget) return;
#endif
  m_pcTarget = pcTarget;
  CGfxItemBase* pcGfx =
      (CGfxItemBase*)(pcTarget ? pcTarget->GetGfxObj() : NULL);
  if (pcGfx)
    m_fTargetSize = GetRadius(pcGfx);
  else
    m_fTargetSize = 0;
  m_bOn = pcTarget != NULL;
  m_dwTime = 0u;
  m_fLastTargetSpeed = 0;
#if AOA_VERSION >= AOA_2_8_2
  return true;
#endif
}

#if AOA_VERSION >= AOA_2_8_2
// Takes over the points that another pilot flies to.
// FUNCTION: AOA_2_9_2 0x4E3650
// ?CopyGoals@CAutoPilot@@QAEXPBV1@@Z
// FUNCTION: AOA_2_8_2 0x4E4C00
// ?CopyGoals@CAutoPilot@@QAEXPBV1@@Z
void CAutoPilot::CopyGoals(const CAutoPilot* pcFrom) {
  m_cGoals = pcFrom->m_cGoals;
  m_iGoal = pcFrom->m_iGoal;
}
#endif

// FUNCTION: AOA_2_8_0 0x4E3FD0
// ?SetActive@CAutoPilot@@QAEX_NPAVCGameShip@@@Z
void CAutoPilot::SetActive(bool bOn, CGameShip* pcShip) {
  m_bOn = bOn;
  if (!bOn && pcShip) {
    if (pcShip->m_sState.m_dwControls & CONTROL_HOLD)
      pcShip->m_sState.m_dwControls &= ~CONTROL_HOLD;
    pcShip->m_sState.m_dwControls &=
        ~(CONTROL_FORWARD | CONTROL_YAW | CONTROL_PITCH | CONTROL_BACK |
          CONTROL_BRAKE | CONTROL_MOVE_ASIDE);
    pcShip->m_sState.m_vTargetVelocity.x = pcShip->m_sState.m_vVelocity.x;
    pcShip->m_sState.m_vTargetVelocity.y = pcShip->m_sState.m_vVelocity.y;
    pcShip->m_sState.m_vTargetVelocity.z = pcShip->m_sState.m_vVelocity.z;
    pcShip->m_sState.m_fTargetPitch = pcShip->m_sState.m_vTurnRate.y;
    pcShip->m_sState.m_fTargetYaw = pcShip->m_sState.m_vTurnRate.x;
    pcShip->m_sState.m_fTargetRoll = pcShip->m_sState.m_vTurnRate.z;
  }
}

// FUNCTION: AOA_2_8_0 0x4E4050
// ?SetPos@CAutoPilot@@QAEXMMM@Z
// FUNCTION: AOA_2_9_2 0x4E3730
// ?SetPos@CAutoPilot@@QAE_NMMM@Z
// FUNCTION: AOA_2_8_2 0x4E4CF0
// ?SetPos@CAutoPilot@@QAE_NMMM@Z
#if AOA_VERSION >= AOA_2_8_2
bool CAutoPilot::SetPos(float fX, float fY, float fZ) {
  bool bNew = false;
  if (m_vGoal.x != fX || m_vGoal.y != fY || m_vGoal.z != fZ) {
    m_pcTarget = NULL;
    m_vGoal.Set(fX, fY, fZ);
    m_fTargetSize = 0;
    m_fLastTargetSpeed = 0;
    m_dwTime = 0u;
    m_cGoals.SetSize(1u);
    m_cGoals.m_pacList[0] = m_vGoal;
    m_iGoal = 0;
    bNew = true;
  } else {
    if (!m_cGoals.GetCount()) {
      m_cGoals.SetSize(1u);
      m_cGoals.m_pacList[0] = m_vGoal;
      m_iGoal = 0;
    }
  }
  m_bOn = true;
  return bNew;
}
#else
void CAutoPilot::SetPos(float fX, float fY, float fZ) {
  if (m_vGoal.x == fX && m_vGoal.y == fY && m_vGoal.z == fZ) return;
  m_pcTarget = NULL;
  m_vGoal.Set(fX, fY, fZ);
  m_fTargetSize = 0;
  m_bOn = true;
  m_fLastTargetSpeed = 0;
  m_dwTime = 0u;
  m_cGoals.SetSize(1u);
  m_cGoals.m_pacList[0] = m_vGoal;
  m_iGoal = 0;
}
#endif

// FUNCTION: AOA_2_8_0 0x4E4100
// ?HasArrived@CAutoPilot@@QAE_NM@Z
bool CAutoPilot::HasArrived(float fRange) {
  if (m_fClosing <= ARRIVED_SPEED && ABS(m_fDistLeft) < fRange) return true;
  return false;
}

// The dot product, with its terms from z to x.
inline float DotBack(const CVector& rvA, const CVector& rvB) {
  return rvA.z * rvB.z + rvA.y * rvB.y + rvA.x * rvB.x;
}

// The same with the first product apart
inline float DotFirstApart(const CVector& rvA, const CVector& rvB) {
  return (float)(rvA.x * rvB.x) + rvA.y * rvB.y + rvA.z * rvB.z;
}

// Turns a vector from the given axes, or from those of a frame, into the world.
inline void ToWorld(const CVector& rvRight, const CVector& rvUp,
                    const CVector& rvDir, CVector& rv) {
#if AOA_VERSION >= AOA_2_9_2
  float fZ = ((rvUp.z * rv.y) + (rvDir.z * rv.z)) + (rvRight.z * rv.x);
  float fY = ((rvUp.y * rv.y) + (rvDir.y * rv.z)) + (rvRight.y * rv.x);
  rv.x = ((rvUp.x * rv.y) + (rvDir.x * rv.z)) + (rvRight.x * rv.x);
#else
  float fZ = (rvRight.z * rv.x + rvUp.z * rv.y) + rvDir.z * rv.z;
  float fY = (rvRight.y * rv.x + rvDir.y * rv.z) + rvUp.y * rv.y;
  rv.x = (rvRight.x * rv.x + rvDir.x * rv.z) + rvUp.x * rv.y;
#endif
  rv.y = fY;
  rv.z = fZ;
}

// The same for a model's frame; the vector is changed in its place.
inline void ToWorld(const CFrame* pcAxes, CVector* pv) {
  float fZ = pcAxes->m_vRight.z * pv->x + pcAxes->m_vUp.z * pv->y +
             pcAxes->m_vDir.z * pv->z;
  float fY = pcAxes->m_vRight.y * pv->x + pcAxes->m_vUp.y * pv->y +
             pcAxes->m_vDir.y * pv->z;
  float fX = pcAxes->m_vRight.x * pv->x + pcAxes->m_vUp.x * pv->y +
             pcAxes->m_vDir.x * pv->z;
  pv->x = fX;
  pv->y = fY;
  pv->z = fZ;
}

// the way to the goal; its squares are added up in another order than in
// GetLengthSq
static inline float GetWaySquare(const CVector& rvWay) {
  return (float)(rvWay.x * rvWay.x) + rvWay.y * rvWay.y + rvWay.z * rvWay.z;
}

// FUNCTION: AOA_2_8_0 0x4E4140
// ?Steer@CAutoPilot@@QAEXPAVCGfxObj@@M0@Z
void CAutoPilot::Steer(CGfxObj* pcGfxObj, float fAccel,
                       CGfxObj* pcTargetGfxObj) {
  CGfxItemBase* pcTarget = (CGfxItemBase*)pcTargetGfxObj;
  m_bBrake = false;
  m_bAccelerate = false;
  m_bMatch = false;
  // the ship's velocity is read anew only now and then
  if (!m_dwTime || m_dwTime + VELOCITY_KEEP_TIME < g_pcTime->GetNow()) {
    m_vVelocity = ((CGfxItemBase*)pcGfxObj)->m_cNode.m_vVelocity;
    m_dwTime = g_pcTime->GetNow();
  }
  // the way to the goal: the target with the offset, or a fixed point
  CVector vTarget(0, 0, 0);
  if (pcTarget) vTarget = pcTarget->m_cNode.m_vVelocity;
  float fSpeed = sqrtf(m_vVelocity.GetLengthSq());
  CVector vOffset = m_vOffset;
  float fTargetSpeed = sqrtf(DotBack(vTarget, vTarget));
  if (pcTarget) {
    if (fTargetSpeed != 0.0f) {
      // the offset is in axes along the target's way
      CMatrix cAxes(true);
      CVector& rvDir = (CVector&)cAxes.m_vDir;
      CVector* pvUp = (CVector*)&cAxes.m_vUp;
      CVector& rvRight = (CVector&)cAxes.m_vRight;
      rvDir = vTarget;
      rvDir /= fTargetSpeed;
      pvUp->x = rvDir.x;
      pvUp->y = rvDir.z;
      pvUp->z = -rvDir.y;
      rvRight.Cross(cAxes.m_vUp, rvDir);
      ToWorld(rvRight, (CVector&)cAxes.m_vUp, rvDir, vOffset);
    } else
      ToWorld(pcTarget->m_cNode.GetMatrix(), &vOffset);
    m_vWay.SetDiff(pcTarget->m_cNode.GetPos(),
                   ((CGfxItemBase*)pcGfxObj)->m_cNode.GetPos());
  } else
    m_vWay.SetDiff(m_vGoal, ((CGfxItemBase*)pcGfxObj)->m_cNode.GetPos());
  m_vWay += vOffset;
  float fDist = sqrtf(GetWaySquare(m_vWay));
  m_fDist = fDist;
  if (fDist == 0.0f) {
    m_bMatch = true;
    m_fWantSpeed = 0;
    m_fLastTargetSpeed = 0;
    return;
  }

  // where to fly: to the target, or ahead of it
  float fOffWay = 0.0f;
  float fFactor = 0.0f;
  m_vMatch = vTarget;
  float fLead = 0.0f;
  if (fTargetSpeed != 0.0f && m_bMeet) {
    // meet the target on its way
    CVector vBack;
    vBack = -m_vWay;
    float fAlong = DotFirstApart(vBack, vTarget) / fTargetSpeed;
    float fSq = fDist * fDist - fAlong * fAlong;
    if (fSq > 0.0f)
      fOffWay = (float)sqrt(fSq);
    else
      fOffWay = 0.0f;
    float fScale = fAlong / fTargetSpeed;
    CVector vWay = vTarget * fScale + m_vWay;
    float fX = vWay.x;
    float fY = vWay.y;
    float fZ = vWay.z;
    float fClosing;
    if (fOffWay != 0.0f)
      fClosing =
          ((fY * m_vVelocity.y + fZ * m_vVelocity.z) + fX * m_vVelocity.x) /
          fOffWay;
    else
      fClosing = fSpeed;
    fLead = SolveQuadratic(fAccel * 0.5f, fClosing, -fOffWay) * 2.0f;
    if (fLead >= LEAST_LEAD_TIME) {
      CVector vLead = vTarget * fLead;
      fFactor = 1.0f - (float)exp(fOffWay * -LEAD_GROWTH);
      m_vWay += vLead * fFactor;
    }
  }
  // the direction, and how much of the target's velocity to take over
  float fLen = sqrtf(m_vWay.GetLengthSq());
  m_fDist = fLen;
  if (fLen == 0.0f) return;
  m_vDir = m_vWay;
  m_vWay /= fLen;
  float fMatch = fLead > LONG_LEAD_TIME ? 1.0f - fFactor : 1.0f;
  m_vMatch *= fMatch;
  // how long it takes to get to that velocity
  float fWant = sqrtf(m_vMatch.GetLengthSq());
  float fClose = DotBack(m_vWay, m_vVelocity);
  float fTargetClose = vTarget.Dot(m_vWay);
  float fMatchTime;
  if (fWant != 0.0f) {
    float fAlong = DotBack(m_vMatch, m_vVelocity) / fWant;
    fWant -= fAlong;
    fMatchTime = ABS(fWant) / fAccel;
  } else
    fMatchTime = SolveQuadratic(fAccel * 0.5f, fClose, m_fDist * 0.5f) * 2.0f;
  // how far it still is, how fast the ship comes nearer, and when it will be
  // there
  float fSpeedUp = fTargetSpeed - m_fLastTargetSpeed;
  m_fDistLeft = m_fDist - m_fRange;
  if (m_bFromEdge)
    m_fDistLeft -= ((CGfxItemBase*)pcGfxObj)->m_fRadius + m_fTargetSize;
  float fRelative = fClose - fTargetClose;
  m_fClosing = fRelative;
  // the time to stop, and the time until we are there
  float fStop = fSpeed / fAccel;
  float fTargetStop = fTargetSpeed / fAccel;
  m_fStopTime = fStop;
  float fRelStop = fRelative / fAccel;
  float fEta;
  if (fRelative != 0.0f)
    fEta = m_fDistLeft / fRelative;
  else
    fEta = -1.0f;
  m_fEta = fEta;
  // the way that braking takes
  float fBrake =
      (float)(fRelStop * fRelStop) * fAccel * 0.125f + fRelStop * fClose * 0.5f;
  // speed up, or match the target's speed; at the end of a leg go on to the
  // next goal
  if (m_fDistLeft > NO_WAY_LEFT) {
    if (fEta > 0.0f && fEta < fMatchTime)
      m_bMatch = true;
    else if (fEta < 0.0f || (fSpeedUp < 0.0f && fStop < fTargetStop) ||
             fBrake < m_fDistLeft)
      m_bAccelerate = true;
    else {
      m_bMatch = true;
      if (m_fDistLeft < NEXT_GOAL_DIST &&
          m_iGoal < (int)m_cGoals.GetCount() - 1) {
        m_iGoal++;
        m_vGoal = m_cGoals[m_iGoal];
      }
    }
  } else {
    m_bMatch = true;
    if (m_fDistLeft > 0.0f && fSpeed > TURN_LEAST_SPEED) m_vDir = m_vVelocity;
  }
  // the speed that goes with it
  m_bClosing = fRelative > 0.0f;
  m_fWantSpeed = m_fSpeed;
  if (m_bAccelerate) {
    float fSq = fAccel * m_fDistLeft * 2.0f + fSpeed * fSpeed;
    if (fSq >= 0.0f)
      m_fWantSpeed = (float)sqrt(fSq);
    else
      m_fWantSpeed = 0;
  } else if (m_bBrake)
    m_fWantSpeed = 0;
  else
    m_fWantSpeed = fTargetClose;
  // show the numbers for testing
  if (m_pcWindow) {
    unsigned int uRow = m_uFirstRow;
    CStr cText;
    cText.Format("A(%d) B(%d) M(%d)", m_bAccelerate, m_bBrake, m_bMatch);
    m_pcWindow->SetRow(uRow++, cText.m_pcStr);
    cText.Format("Eti(%.1f) Match(%.1f) Meet(%.1f)", m_fEta, fMatchTime,
                 fRelStop);
    m_pcWindow->SetRow(uRow++, cText.m_pcStr);
    cText.Format("CS(%.1f) Sm(%.1f) Fac(%.2f)", m_fClosing / UNITS_PER_METER_F,
                 fClose / UNITS_PER_METER_F, fFactor);
    m_pcWindow->SetRow(uRow++, cText.m_pcStr);
    cText.Format("Dist(%.1f) Dp(%.1f) DE(%.1f)", m_fDist / UNITS_PER_METER_F,
                 fOffWay / UNITS_PER_METER_F, fBrake / UNITS_PER_METER_F);
#if AOA_VERSION >= AOA_2_9_2
    m_pcWindow->SetRow(uRow, cText.m_pcStr);
    uRow++;
#else
    m_pcWindow->SetRow(uRow++, cText.m_pcStr);
#endif
    cText.Format("Speed  %.1f  %.1f  Match %.1f)", fSpeed / UNITS_PER_METER_F,
                 fTargetSpeed / UNITS_PER_METER_F, fMatchTime);
    m_pcWindow->SetRow(uRow, cText.m_pcStr);
  }
  m_fLastTargetSpeed = fTargetSpeed;
}

#if AOA_VERSION >= AOA_2_9_2
// GLOBAL: AOA_2_9_2 0x5E7CAC
bool g_bPilotAllowed = false;
#endif

// FUNCTION: AOA_2_8_0 0x4E4BB0
// ?Update@CAutoPilot@@QAEXPAVCGameShip@@@Z
void CAutoPilot::Update(CGameShip* pcShip) {
#if AOA_VERSION >= AOA_2_9_2
  if (!m_bOn || !g_bPilotAllowed) return;
#else
  if (!m_bOn) return;
#endif
  CGfxObj* pcGfx = pcShip->m_pcGfxObj;
  CGfxObj* pcTargetGfx = m_pcTarget ? m_pcTarget->m_pcGfxObj : NULL;
  if (!pcGfx) return;
  Steer(pcGfx,
        pcShip->m_sState.m_sLimits.m_usMaxAccel *
            pcShip->m_sState.m_fEngineOutput,
        pcTargetGfx);
  m_cTurn.TurnShip(pcShip, &m_vDir);
#if AOA_VERSION >= AOA_2_8_2
  if (m_bRollLikeTarget && m_pcTarget && m_cTurn.m_fAngle < ROLL_LIKE_ANGLE)
    m_cTurn.RollLike(pcShip, m_pcTarget);
#endif
  if (!m_bMatch && m_bAccelerate && !m_bBrake) {
    CVector vDir = m_vDir;
    float fLen = vDir.GetLenDot();
    if (fLen != 0.0f) vDir *= m_fWantSpeed / fLen;
    pcShip->m_sState.m_vTargetVelocity.x = vDir.x;
    pcShip->m_sState.m_vTargetVelocity.y = vDir.y;
    pcShip->m_sState.m_vTargetVelocity.z = vDir.z;
    pcShip->m_sState.m_sLimits.m_usMaxSpeed = (unsigned short)m_fSpeed;
    pcShip->m_sState.m_dwControls &= ~(CONTROL_HOLD | CONTROL_BRAKE);
    pcShip->m_sState.m_dwControls |= CONTROL_FORWARD;
  } else {
    pcShip->m_sState.m_dwControls &=
        ~(CONTROL_FORWARD | CONTROL_HOLD | CONTROL_BRAKE);
    if (m_pcTarget) {
      pcShip->m_sState.m_vTargetVelocity.x = m_vMatch.x;
      pcShip->m_sState.m_vTargetVelocity.y = m_vMatch.y;
      pcShip->m_sState.m_vTargetVelocity.z = m_vMatch.z;
    } else {
      pcShip->m_sState.m_vTargetVelocity.x = 0;
      pcShip->m_sState.m_vTargetVelocity.y = 0;
      pcShip->m_sState.m_vTargetVelocity.z = 0;
    }
  }
}
