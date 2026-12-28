// CFlightEngine, which also predicts how ships move (0x48D3E0-0x490B00; the
// original's file and names are unknown).

// the headers below need these first
#include <math.h>
#include "LogFile.hpp"
#include "Str.hpp"
#include "WinTypes.hpp"

#include "AoAGame.h"
#include "GfxMatrix.hpp"
#include "TerrainNames.hpp"
#if AOA_VERSION >= AOA_2_8_2
#include "GfxObj.hpp"
#endif
#include "Random.hpp"

#define NO_WAY_SQ 0.001f   // controls that cancel each other out
#define SHAKE_ANGLE 45     // degrees at full strength
#define TURN_STEP 0.0031f  // a turn rate's unit in radians per second

// An angle between two bounds in degrees, for a shake of some strength.
static inline int RandBetween(int iFrom, int iTo) {
  return (int)((iTo - iFrom + 1) * g_pcRandom->Ran1() + iFrom);
}
// A random angle in radians.
static inline float ShakeAngle(float fStrength, int iFrom, int iTo) {
  int iAngle = RandBetween(iFrom, iTo);
  return iAngle * fStrength * DEGREE;
}

// The controls that move a ship besides CONTROL_FORWARD
#define CONTROL_OTHERS \
  (CONTROL_HOLD | CONTROL_BACK | CONTROL_BRAKE | CONTROL_MOVE_ASIDE)

// Vector helpers of this file, with the terms in order
static inline float DotInOrder(const D3DVECTOR& rvA, const D3DVECTOR& rvB) {
  return rvA.x * rvB.x + rvA.y * rvB.y + rvA.z * rvB.z;
}
// The length of a vector, x first.
static inline float GetLenXyz(const D3DVECTOR& rvVec) {
  return sqrtf(SQ(rvVec.x) + SQ(rvVec.y) + SQ(rvVec.z));
}

// What a ship's state keeps from its position on. (The original works on the
// axes through a pointer to something before them; which part of the state is a
// guess.)
struct SShipMotion {
  D3DVECTOR m_avVectors[5];  // position, turning, velocity
  float m_fEngineOutput;
  D3DVECTOR m_vTargetPos;
  D3DVECTOR m_vRight;  // as the server sent them
  D3DVECTOR m_vDir;
  float m_aafTargetAxis[3][3];
  float m_aafAxis[3][3];
};

#define SHAKE_ROLL_PART 0.3f  // a ship rolls less than it turns
#define SHAKE_OVER 0.00001f   // so weak it ends
#define SHAKE_SPEED 3.0f
#define SHAKE_FADE 10.0f  // times the shake's own rate

// how a ship is brought to where the server has it, before the server says so
#define DEFAULT_ROTATION_PART 0.1f
#define DEFAULT_POSITION_PART 0.02f
#define DEFAULT_MAX_POS_ERROR 4500.0f
#define DEFAULT_SKEW_DIVISOR 4.0f
// the part of the error that goes at once while the state is only carried on
#define CARRY_ON_PART 0.005f
// a ship farther off than this part of its distance and so much more jumps
#define JUMP_DIST_PART 0.35
#define JUMP_LEAST_DIST 500.0
#define PING_MOST 900.0f  // ms, a longer one counts as this
#define PING_MOST_SECONDS 0.9f
#define PING_LEAST 50.0f
#define PING_LEAST_SECONDS 0.05f
#define STRAIGHT_SLACK 0.01f  // so little difference is flying straight on
// Turns the ship's speed toward the wanted one; only 2.8.0 does it this way
#define STEER_ALONG_GOAL 0
// While a torpedo is armed the ship flies slowly and nearly straight
#define TORPEDO_RUN_TURN_DIVISOR 10
#define TORPEDO_RUN_ACCEL_DIVISOR 5.0f

// FUNCTION: AOA_2_8_0 0x48D3E0
CFlightEngine::CFlightEngine() {
  m_fRotation = DEFAULT_ROTATION_PART;
  m_fPosition = DEFAULT_POSITION_PART;
  m_fMaxPosError = DEFAULT_MAX_POS_ERROR;
  m_fSkewDivisor = DEFAULT_SKEW_DIVISOR;
  m_bUnusedA = false;
  m_bUnusedB = false;
}

// FUNCTION: AOA_2_8_0 0x48D410
void CFlightEngine::SetCorrection(SCorrection sCorrection) {
  m_fRotation = sCorrection.m_fRotation;
  m_fPosition = sCorrection.m_fPosition;
  m_fMaxPosError = sCorrection.m_fMaxPosError;
  m_fSkewDivisor = sCorrection.m_fSkewDivisor;
}

// How far the own ship turns in this frame, in radians; the mouse look goes
// back by as much
// GLOBAL: AOA_2_8_0 0x5E3934
float g_fFrameYaw = 0.0f;
// GLOBAL: AOA_2_8_0 0x5E3938
float g_fFramePitch = 0.0f;

// The server sets these two (cePacketMissileManuever), but nothing reads them,
// in build 2.0.0 already.
// GLOBAL: AOA_2_8_0 0x5CEB44
float g_fMissileManueverA = 1.0f;
// GLOBAL: AOA_2_8_0 0x5CEB48
float g_fMissileManueverB = 1.0f;
// GLOBAL: AOA_2_8_0 0x5CEB4C
static float s_fSlidePart = 0.2f;  // of the acceleration, to the sides

// Whether two vectors are equal in all parts, and the opposite.
static inline bool Same(const D3DVECTOR& rvA, const D3DVECTOR& rvB) {
  if (rvA.x == rvB.x && rvA.y == rvB.y && rvA.z == rvB.z) return true;
  return false;
}

static inline bool Differs(const D3DVECTOR& rvA, const D3DVECTOR& rvB) {
  return !Same(rvA, rvB);
}

// How strong the ship's shake is.
static inline float GetStrength(SShipState* psState) {
  return psState->m_sShake.m_fStrength;
}
// Splits v into its parts along the three axes of a frame
static inline void ToAxes(CFrame* pcFrame, const CVector& v, float& fRight,
                          float& fUp, float& fAhead) {
  fAhead = v.x * pcFrame->m_vDir.x + v.y * pcFrame->m_vDir.y +
           v.z * pcFrame->m_vDir.z;
  fUp =
      v.x * pcFrame->m_vUp.x + v.y * pcFrame->m_vUp.y + v.z * pcFrame->m_vUp.z;
  fRight = v.x * pcFrame->m_vRight.x + v.y * pcFrame->m_vRight.y +
           v.z * pcFrame->m_vRight.z;
}
static inline void SetSpeed(SShipState* psState, const D3DVECTOR& v) {
  psState->m_vVelocity.x = v.x;
  psState->m_vVelocity.y = v.y;
  psState->m_vVelocity.z = v.z;
}
static inline void VClear(D3DVECTOR& r) { r.x = r.y = r.z = 0.0f; }
static inline void VCopy(D3DVECTOR& r, const D3DVECTOR& a) {
  r.x = a.x;
  r.y = a.y;
  r.z = a.z;
}
static inline void VDiv(D3DVECTOR& r, const D3DVECTOR& a, float f) {
  r.x = a.x / f;
  r.y = a.y / f;
  r.z = a.z / f;
}

static inline void VCross(D3DVECTOR& r, const D3DVECTOR& a,
                          const D3DVECTOR& b) {
  r.x = a.y * b.z - a.z * b.y;
  r.y = a.z * b.x - a.x * b.z;
  r.z = a.x * b.y - a.y * b.x;
}

// A vector divided by a number, as a new vector.
static inline CVector operator/(const CVector& rvVec, float fScale) {
  CVector vResult;
  vResult.Set(rvVec.x / fScale, rvVec.y / fScale, rvVec.z / fScale);
  return vResult;
}

// The size of a number without its sign.
static inline float Abs(float f) { return f > 0.0f ? f : -f; }

// The part of a speed across a direction, from the whole speed and the part
// along it
static inline float GetSide(float fSpeed, float fAlong) {
  float fRest = fSpeed * fSpeed - fAlong * fAlong;
  float fSide = 0.0f;
  if (fRest > 0.0f) fSide = (float)sqrt(fRest);
  return fSide;
}

// A change of speed along one axis, but not more than the engines can do
static inline void LimitInto(float& rfLimited, const float& rfWanted,
                             float fMost) {
  rfLimited = rfWanted;
  if (ABS(rfLimited) > fMost) rfLimited = rfLimited < 0.0f ? -fMost : fMost;
}

// Brings the ship's place nearer to the server's
static inline void NearServer(SShipState* psState, float fPart) {
  if (psState->m_vPos.x != psState->m_vTargetPos.x)
    psState->m_vPos.x += (psState->m_vTargetPos.x - psState->m_vPos.x) * fPart;
  if (psState->m_vPos.y != psState->m_vTargetPos.y)
    psState->m_vPos.y += (psState->m_vTargetPos.y - psState->m_vPos.y) * fPart;
  if (psState->m_vPos.z != psState->m_vTargetPos.z)
    psState->m_vPos.z += (psState->m_vTargetPos.z - psState->m_vPos.z) * fPart;
}

// The ship wants the speed that it has
static inline void KeepSpeed(SShipState* psState) {
  psState->m_vTargetVelocity.x = psState->m_vVelocity.x;
  psState->m_vTargetVelocity.y = psState->m_vVelocity.y;
  psState->m_vTargetVelocity.z = psState->m_vVelocity.z;
}

// As GetSide, but 0 where the ship flies straight along the direction
static inline float GetSideOf(float fSpeed, float fAlong) {
  float fRest = fSpeed * fSpeed - fAlong * fAlong;
  float fSide = 0.0f;
  if (fRest > 0.0f && Abs(fAlong - fSpeed) > STRAIGHT_SLACK)
    fSide = (float)sqrt(fRest);
  return fSide;
}

// Rocks the ship for a while after a hit
static inline void Shake(SShipState* psState, float fTime, float& fPitch,
                         float& fYaw, float& fRoll) {
  float fSwing = fTime * psState->m_sShake.m_fStrength * SHAKE_SPEED;
  if (psState->m_sShake.m_fOffsetX > 0.0f) {
    fPitch += fSwing;
    psState->m_sShake.m_fSwingX += fSwing;
    if (psState->m_sShake.m_fSwingX > psState->m_sShake.m_fOffsetX)
      psState->m_sShake.m_fOffsetX =
          ShakeAngle(psState->m_sShake.m_fStrength, -SHAKE_ANGLE, 0);
  } else {
    fPitch = fPitch - fSwing;
    psState->m_sShake.m_fSwingX -= fSwing;
    if (psState->m_sShake.m_fSwingX < psState->m_sShake.m_fOffsetX)
      psState->m_sShake.m_fOffsetX =
          ShakeAngle(psState->m_sShake.m_fStrength, 0, SHAKE_ANGLE);
  }

  if (psState->m_sShake.m_fOffsetY > 0.0f) {
    fYaw += fSwing;
    psState->m_sShake.m_fSwingY += fSwing;
    if (psState->m_sShake.m_fSwingY > psState->m_sShake.m_fOffsetY)
      psState->m_sShake.m_fOffsetY =
          ShakeAngle(psState->m_sShake.m_fStrength, -SHAKE_ANGLE, 0);
  } else {
    fYaw -= fSwing;
    psState->m_sShake.m_fSwingY -= fSwing;
    if (psState->m_sShake.m_fSwingY < psState->m_sShake.m_fOffsetY)
      psState->m_sShake.m_fOffsetY =
          ShakeAngle(psState->m_sShake.m_fStrength, 0, SHAKE_ANGLE);
  }

  if (psState->m_sShake.m_fOffsetZ > 0.0f) {
    fRoll += fSwing * SHAKE_ROLL_PART;
    psState->m_sShake.m_fSwingZ += fSwing * SHAKE_ROLL_PART;
    if (psState->m_sShake.m_fSwingZ > psState->m_sShake.m_fOffsetZ)
      psState->m_sShake.m_fOffsetZ =
          ShakeAngle(psState->m_sShake.m_fStrength, -SHAKE_ANGLE, 0);
  } else {
    fRoll -= fSwing * SHAKE_ROLL_PART;
    psState->m_sShake.m_fSwingZ -= fSwing * SHAKE_ROLL_PART;
    if (psState->m_sShake.m_fSwingZ < psState->m_sShake.m_fOffsetZ)
      psState->m_sShake.m_fOffsetZ =
          ShakeAngle(psState->m_sShake.m_fStrength, 0, SHAKE_ANGLE);
  }

  psState->m_sShake.m_fStrength -=
      (psState->m_sShake.m_fDecay * psState->m_sShake.m_fStrength) * fTime *
      SHAKE_FADE;
  if (psState->m_sShake.m_fStrength < SHAKE_OVER)
    psState->m_sShake.m_fStrength = 0.0f;
}

// A square root that takes nothing below zero
static inline float RootOf(float f) {
  float fRoot = f <= 0.0f ? 0.0f : (float)sqrt(f);
  return fRoot;
}

// Moves a ship on to the present: its speed by the controls, or toward the
// speed that the server gave, then its position, its turning and its attitude.
// FUNCTION: AOA_2_8_0 0x48D430
// ?ProcessKinetics@CFlightEngine@@QAEXPAUSShipState@@M_NM@Z
// FUNCTION: AOA_2_8_2 0x48E090
// ?ProcessKinetics@CFlightEngine@@QAEXPAVCGameShip@@M_NM@Z
// FUNCTION: AOA_2_9_2 0x48ADC0
// ?ProcessKinetics@CFlightEngine@@QAEXPAVCGameShip@@M_NM@Z
#if AOA_VERSION >= AOA_2_8_2
void CFlightEngine::ProcessKinetics(CGameShip* pcShip, float fPing,
                                    bool bCarryOn, float fDist) {
#else
void CFlightEngine::ProcessKinetics(SShipState* psState, float fPing,
                                    bool bCarryOn, float fDist) {
#endif
  float fAngle;
  float fSin;
  float fCos;
  float fOld;
  if (fPing > PING_MOST)
    fPing = PING_MOST_SECONDS;
  else if (fPing < PING_LEAST)
    fPing = PING_LEAST_SECONDS;
  else
    fPing /= MS_PER_SECOND_F;

  // the time since the last call, in seconds
#if AOA_VERSION >= AOA_2_8_2
  SShipState* psState = &pcShip->m_sState;
#endif
  DWORD dwNow = g_cFrameStats.m_dwTime;
  float fTime;
  if (psState->m_dwTime)
    fTime = (dwNow - psState->m_dwTime) / MS_PER_SECOND_F;
  else
    fTime = 0.0f;
  psState->m_dwTime = dwNow;

  // a ship that neither moves nor turns needs nothing
#if AOA_VERSION >= AOA_2_9_2  // the same, worded otherwise
  if (!psState->m_dwControls && psState->m_vVelocity.x == 0.0f &&
#else
  DWORD dwControls = psState->m_dwControls;
  if (!dwControls && psState->m_vVelocity.x == 0.0f &&
#endif
      psState->m_vVelocity.y == 0.0f && psState->m_vVelocity.z == 0.0f &&
      psState->m_vTargetVelocity.x == 0.0f &&
      psState->m_vTargetVelocity.y == 0.0f &&
      psState->m_vTargetVelocity.z == 0.0f && psState->m_fTargetPitch == 0.0f &&
      psState->m_fTargetYaw == 0.0f && psState->m_fTargetRoll == 0.0f &&
      psState->m_vTurnRate.y == 0.0f && psState->m_vTurnRate.x == 0.0f &&
      psState->m_vTurnRate.z == 0.0f &&
#if AOA_VERSION >= AOA_2_8_2
      GetStrength(psState) == 0.0f)
#else
      psState->m_sShake.m_fStrength == 0.0f)
#endif
    return;

  SFlightLimits* psLimits = &psState->m_sLimits;
  float fAccel = ((psLimits->m_usMaxAccel * fTime) * psState->m_fEngineOutput) *
                 psState->m_sFlightScale.m_fAccel;
  float fMaxSpeed = psLimits->m_usMaxSpeed;
#if AOA_VERSION >= AOA_2_9_2
  bool bTorpedoRun = false;
  CSceneObj* pcSceneObj = pcShip->GetSceneObj();
  if (pcSceneObj && pcSceneObj->m_bArming && pcSceneObj->m_iArmTime >= 0) {
    bTorpedoRun = true;
    fMaxSpeed = g_pcWorld->m_fTorpedoRunSpeed;
    if (psState->m_fTargetRoll >
        psLimits->m_usMaxRollRate / TORPEDO_RUN_TURN_DIVISOR)
      psState->m_fTargetRoll =
          psLimits->m_usMaxRollRate / TORPEDO_RUN_TURN_DIVISOR;
    if (psState->m_fTargetRoll <
        psLimits->m_usMaxRollRate / -TORPEDO_RUN_TURN_DIVISOR)
      psState->m_fTargetRoll =
          psLimits->m_usMaxRollRate / -TORPEDO_RUN_TURN_DIVISOR;
    if (psState->m_fTargetPitch >
        psLimits->m_usMaxPitchRate / TORPEDO_RUN_TURN_DIVISOR)
      psState->m_fTargetPitch =
          psLimits->m_usMaxPitchRate / TORPEDO_RUN_TURN_DIVISOR;
    if (psState->m_fTargetPitch <
        psLimits->m_usMaxPitchRate / -TORPEDO_RUN_TURN_DIVISOR)
      psState->m_fTargetPitch =
          psLimits->m_usMaxPitchRate / -TORPEDO_RUN_TURN_DIVISOR;
    if (psState->m_fTargetYaw >
        psLimits->m_usMaxYawRate / TORPEDO_RUN_TURN_DIVISOR)
      psState->m_fTargetYaw =
          psLimits->m_usMaxYawRate / TORPEDO_RUN_TURN_DIVISOR;
    if (psState->m_fTargetYaw <
        psLimits->m_usMaxYawRate / -TORPEDO_RUN_TURN_DIVISOR)
      psState->m_fTargetYaw =
          psLimits->m_usMaxYawRate / -TORPEDO_RUN_TURN_DIVISOR;
    fAccel /= TORPEDO_RUN_ACCEL_DIVISOR;
  }
#endif
  CVector vVel(psState->m_vVelocity.x, psState->m_vVelocity.y,
               psState->m_vVelocity.z);
#if AOA_VERSION >= AOA_2_9_2
  CVector vVelBefore = vVel;
#endif
  CVector vDir(psState->m_vDir.x, psState->m_vDir.y, psState->m_vDir.z);
  CVector vRight(psState->m_vRight.x, psState->m_vRight.y, psState->m_vRight.z);
  CVector vUp;
  vUp.Set(0.0f, 0.0f, 0.0f);
  CVector vAside;
  vAside.x = vAside.y = vAside.z = 0.0f;
  CVector vOrth;
  VCross(vUp, vDir, vRight);
  float fSpeed = vVel.GetLenRoot();
  float fLimit = fMaxSpeed;
  float fSlide = s_fSlidePart * fAccel;
  float fSpeedSq;
  float fNow;
  float fPart;
  float fSpeedNow;
  float fGoal;
  float fDot;
  float fLength;
  float fSide;
  float fMovAxisSqMag;
  float fOrthUpSqMag;
  float fDotAhead;
  float fDotGoal;
  float fSideGoal;
  float fLengthAhead;
  float fLengthGoal;
  float fLengthPos;
  float fPartPos;
  float fPartTurn;
  bool bMoved = false;
  bool bTurned = false;
  bool bBraked = false;
#if AOA_VERSION >= AOA_2_9_2
  DWORD dwControls = psState->m_dwControls;
#endif

  // Braking, also when the ship is faster than it may be: the velocity gets
  // shorter and keeps its direction
  if ((dwControls & CONTROL_BRAKE) || (dwControls & CONTROL_TOO_FAST)) {
    bBraked = true;
    fSpeedSq = vVel.Dot(vVel);
    if (fSpeedSq != 0.0f) {
      fNow = RootOf(fSpeedSq);
      if (fAccel < fNow) {
        float fKeep = (fNow - fAccel) / fNow;
        vVel.x *= fKeep;
        vVel.y *= fKeep;
        vVel.z *= fKeep;
      } else {
        vVel.Clear();
      }
      VCopy(psState->m_vVelocity, vVel);
      KeepSpeed(psState);
    }
  }

  // (the original has the same slip in the test of the other controls)
  if (dwControls && !bBraked &&
      ((dwControls & CONTROL_FORWARD) | CONTROL_OTHERS)) {
    bool bMove = false;
    bool bStrafe = false;
    CVector vAlong;
    VClear(vAlong);
    CVector vMove;
    CVector vOrth;
    VClear(vMove);
    vMove.Clear();
    vOrth.Clear();
    // sideways and up or down: vMove is the way to go
    if (dwControls & CONTROL_LEFT) {
      bMove = bStrafe = true;
#if AOA_VERSION >= AOA_2_8_2  // the same, worded otherwise
      vMove -= vRight;
#else
      vMove.Set(-vRight.x, -vRight.y, -vRight.z);
#endif
      VCopy(vOrth, vUp);
    }
    if (dwControls & CONTROL_RIGHT) {
      bMove = bStrafe = true;
      vMove += vRight;
      vOrth += vUp;
    }
    if (dwControls & CONTROL_UP) {
      bStrafe = true;
      bMove = true;
      vMove += vUp;
      vOrth += vRight;
    }
    if (dwControls & CONTROL_DOWN) {
      bMove = bStrafe = true;
      vMove -= vUp;
      vOrth += vRight;
    }
    fMovAxisSqMag = DotInOrder(vMove, vMove);
    fOrthUpSqMag = DotInOrder(vOrth, vOrth);
    if (bMove && (fMovAxisSqMag < NO_WAY_SQ || fOrthUpSqMag < NO_WAY_SQ))
      bMove = false;
    bMoved = bMove;
    if (bMove) {
      if (fMovAxisSqMag > 0.0f) {
        fLength = (float)sqrt(fMovAxisSqMag);
        vMove /= fLength;
      } else
        g_cLog.Printf(
            "PANIC-- CFlightEngine::2.ProcessKinetics fMovAxisSqMag [%f]",
            fMovAxisSqMag);
      if (fOrthUpSqMag > 0.0f) {
        fLength = (float)sqrt(fOrthUpSqMag);
        vOrth /= fLength;
      } else
        g_cLog.Printf(
            "PANIC-- CFlightEngine::2.ProcessKinetics fOrthUpSqMag [%f]",
            fOrthUpSqMag);
      if (fSpeed != 0.0f) {
        VDiv(vAlong, vVel, fSpeed);
        CVector vAside;
        vAside.Clear();
        vAside.Cross(vAlong, vMove);
#if AOA_VERSION >= AOA_2_9_2  // the same, worded otherwise
        fLength = vAside.GetLenRoot();
#else
        fLength = vAside.GetLenDot();
#endif
        if (fLength != 0.0f) {
          vOrth = vAside / fLength;
        }
      }
      // speed up along vMove, but not beyond the maximum
      fDot = DotProduct(vMove, vVel);
      fPart = fSlide;
      if (Abs(fDot + fSlide) > fMaxSpeed) {
        if (Abs(fDot) > fMaxSpeed)
          fPart = -fSlide;
        else
          fPart = fMaxSpeed - Abs(fDot);
        if (fDot < 0.0f) fPart = -fPart;
      }
      vVel += vMove * fPart;
      fSpeed = vVel.GetLenRoot();
    }

    bMove = false;
    vOrth.Set(0.0f, 0.0f, 0.0f);
    vMove.Clear();
    // the same forward and back, or on at the held speed
    if (dwControls & CONTROL_FORWARD) {
      VCopy(vMove, vDir);
      VCopy(vOrth, vUp);
      bTurned = bMove = true;
    }
    if (dwControls & CONTROL_BACK) {
      bMove = true;
      bTurned = true;
      vMove -= vDir;
      vOrth += vUp;
    }
#if AOA_VERSION >= AOA_2_9_2
    if ((dwControls & CONTROL_HOLD) || bTorpedoRun) {
#else
    if (dwControls & CONTROL_HOLD) {
#endif
      vOrth += vUp;
      if (!bMove && !(dwControls & CONTROL_BRAKE)) {
        bMove = true;
        if ((float)(int)psState->m_dwDirection > 0.0f) {
          vMove += vDir;
        } else {
          vMove -= vDir;
        }
        if (psState->m_fSpeed < fMaxSpeed) fLimit = psState->m_fSpeed;
      }
    }
    fPart = DotInOrder(vMove, vMove);
    fOrthUpSqMag = DotProduct(vOrth, vOrth);
    if (bMove && (fPart < NO_WAY_SQ || fOrthUpSqMag < NO_WAY_SQ)) bMove = false;
    bMoved |= bMove;
    if (bMove) {
      if (fPart > 0.0f) {
        fLengthAhead = (float)sqrt(fPart);
        vMove /= fLengthAhead;
      } else
        g_cLog.Printf(
            "PANIC-- CFlightEngine::ProcessKinetics fMovAxisSqMag [%f]", fPart);
      if (fOrthUpSqMag > 0.0f) {
        fLengthAhead = (float)sqrt(fOrthUpSqMag);
        vOrth /= fLengthAhead;
      } else
        g_cLog.Printf(
            "PANIC-- CFlightEngine::ProcessKinetics fOrthUpSqMag [%f]",
            fOrthUpSqMag);
      if (fSpeed != 0.0f) {
        CVector vAlong = vVel / fSpeed;
        vAside.Cross(vAlong, vMove);
        fLengthAhead = GetLenXyz(vAside);
        if (fLengthAhead != 0.0f) {
          vOrth = vAside / fLengthAhead;
        }
      }
      // take away the speed across vMove (unless the pilot slides on purpose),
      // then speed up along it
      CVector vDrift;
      VCross(vDrift, vOrth, vMove);
#if AOA_VERSION >= AOA_2_9_2  // the same, worded otherwise
      fLengthAhead = vDrift.GetLenRoot();
#else
      fLengthAhead = vDrift.GetLenDot();
#endif
      vDrift /= fLengthAhead;
      fDotAhead = DotInOrder(vMove, vVel);
      fSide = GetSide(fSpeed, fDotAhead);
      if (fSide >= fAccel)
        fPart = fAccel;
      else
        fPart = fSide;
      if (fPart != 0.0f && !bStrafe) {
        if (vVel.Dot(vDrift) <= 0.0f) {
          vVel += vDrift * fPart;
        } else {
          CVector vStep;
          vStep = vDrift * fPart;
          vVel -= vStep;
        }
      }
      fPart = fAccel;
      if (Abs(fDotAhead + fAccel) > fLimit) {
        if (Abs(fDotAhead) > fLimit)
          fPart = -fAccel;
        else
          fPart = fLimit - Abs(fDotAhead);
        if (fDotAhead < 0.0f) fPart = -fPart;
      }
      vVel += vMove * fPart;
    }
    if (bMoved) {
#if AOA_VERSION >= AOA_2_9_2  // the same, worded otherwise
      SetSpeed(psState, vVel);
#else
      VCopy(psState->m_vVelocity, vVel);
#endif
      VCopy(psState->m_vTargetVelocity, psState->m_vVelocity);
    }
  }

  // toward the speed that the server gave
  vVel.Set(psState->m_vVelocity.x, psState->m_vVelocity.y,
           psState->m_vVelocity.z);
  CVector vGoal(psState->m_vTargetVelocity.x, psState->m_vTargetVelocity.y,
                psState->m_vTargetVelocity.z);
  bool bChange = Differs(vVel, vGoal);
  if (bChange && !bBraked) {
#if AOA_VERSION >= AOA_2_8_2
#if AOA_VERSION >= AOA_2_9_2  // the same, worded otherwise
    CVector vDiff = vGoal - vVel;
#else
    CVector vDiff;
    vDiff = vGoal - vVel;
#endif
    // 2.8.0's way to steer is switched off here. It leaves no code, but the
    // order of many operands in this function shows that it was still there.
    // (Its words in 2.9.2 are a guess: only the number of variables shows.)
    if (STEER_ALONG_GOAL) {
#endif
      fSpeedNow = GetLenXyz(vVel);
      fGoal = GetLenXyz(vGoal);
      if (fGoal != 0.0f) {
        VDiv(vGoal, vGoal, fGoal);
      } else if (fSpeedNow != 0.0f) {
#if AOA_VERSION >= AOA_2_9_2  // the same, worded otherwise
        VCopy(vGoal, vVel);
        vGoal /= fSpeedNow;
#else
      vGoal = vVel / fSpeedNow;
#endif
      }
      CVector vNormal;
      vNormal.Cross(vVel, vGoal);
      fLengthGoal = GetLenXyz(vNormal);
      vOrth = vNormal / fLengthGoal;
      CVector vDrift;
      VCross(vDrift, vOrth, vGoal);
      fLengthGoal = GetLenXyz(vDrift);
      vDrift /= fLengthGoal;
      fDotGoal = vGoal.Dot(vVel);
      fSideGoal = GetSideOf(fSpeedNow, fDotGoal);
      if (fSideGoal >= fAccel)
        fNow = fAccel;
      else
        fNow = fSideGoal;
      if (fNow != 0.0f && fGoal > 0.0f) {
        if (vDrift.Dot(vVel) <= 0.0f) {
          vVel += vDrift * fNow;
#if AOA_VERSION >= AOA_2_9_2  // the same, worded otherwise
        } else {
          CVector vStep;
          vStep = vDrift * fNow;
          vVel -= vStep;
        }
#else
      } else
        vVel -= vDrift * fNow;
#endif
      }
      if (fGoal > fLimit) fGoal = fLimit;
      fPart = fAccel;
      if (ABS(fDotGoal + fAccel) > fGoal) {
#if AOA_VERSION >= AOA_2_9_2
        if (ABS(fDotGoal) > fGoal) {
          fPart = ABS(fDotGoal) > fAccel ? -fAccel : -ABS(fDotGoal);
        } else
          fPart = fGoal - ABS(fDotGoal);
#else
      fPart = Abs(fDotGoal);
      if (fPart > fGoal) {
        if (fPart > fAccel) fPart = fAccel;
        fPart = -fPart;
      } else
        fPart = fGoal - fPart;
#endif
        if (fDotGoal < 0.0f) fPart = -fPart;
#if AOA_VERSION >= AOA_2_9_2
        if (ABS(fPart) > fAccel) fPart = fPart < 0.0f ? -fAccel : fAccel;
#endif
      }
      if (fPart == 0.0f && fNow == 0.0f) {
        psState->m_vTargetVelocity.x = psState->m_vVelocity.x;
        psState->m_vTargetVelocity.y = psState->m_vVelocity.y;
        psState->m_vTargetVelocity.z = psState->m_vVelocity.z;
      } else {
        vVel += vGoal * fPart;
        psState->m_vVelocity.x = vVel.x;
        psState->m_vVelocity.y = vVel.y;
        psState->m_vVelocity.z = vVel.z;
      }
#if AOA_VERSION >= AOA_2_8_2
    }
    float fWay = vGoal.GetLenRoot();
    if (fWay != 0.0f) {
      // the difference in the ship's own axes, of which no more than the
      // engines can do in this time is made up along each
      CGfxObj* pcGfxObj = pcShip->m_pcGfxObj;
      float fRight, fUp, fAhead;
      ToAxes(pcGfxObj->m_cNode.GetMatrix(), vDiff, fRight, fUp, fAhead);
#if AOA_VERSION >= AOA_2_9_2
      float fRightPart = fRight;
      float fRightStep;
      LimitInto(fRightStep, fRightPart, fSlide);
      vVel += vRight * fRightStep;
      float fUpPart = fUp;
      float fUpStep;
      LimitInto(fUpStep, fUpPart, fSlide);
      vVel += vUp * fUpStep;
      float fAheadPart = fAhead;
      float fAheadStep;
      LimitInto(fAheadStep, fAheadPart, fAccel);
      vVel += vDir * fAheadStep;
#else
      if (ABS(fRight) > fSlide) fRight = fRight < 0.0f ? -fSlide : fSlide;
      vVel += vRight * fRight;
      if (ABS(fUp) > fSlide) fUp = fUp < 0.0f ? -fSlide : fSlide;
      vVel += vUp * fUp;
      if (ABS(fAhead) > fAccel) fAhead = fAhead < 0.0f ? -fAccel : fAccel;
      vVel += vDir * fAhead;
#endif
      VCopy(psState->m_vVelocity, vVel);
    } else {
      float fNowSq = vVel.Dot(vVel);
      if (fNowSq != 0.0f) {
        fPart = RootOf(fNowSq);
        fNow = fPart;
        if (fAccel < fNow) {
          float fKeep = (fNow - fAccel) / fNow;
          vVel.x *= fKeep;
          vVel.y *= fKeep;
          vVel.z *= fKeep;
        } else {
          vVel.Clear();
        }
        SetSpeed(psState, vVel);
        VCopy(psState->m_vTargetVelocity, psState->m_vVelocity);
      }
    }
#endif
  }
  if (bTurned || bChange || bBraked) {
    float& rfSpeed = psState->m_fSpeed;
    rfSpeed = vVel.GetLen();
    psState->m_dwDirection = 1u;
  }

  // move the ship and the server's idea of its position by the same way
  if (psState->m_vVelocity.x != 0.0f) {
    float fMove = fTime * psState->m_vVelocity.x;
    psState->m_vPos.x += fMove;
    psState->m_vTargetPos.x += fMove;
  }
  if (psState->m_vVelocity.y != 0.0f) {
    float fMove = fTime * psState->m_vVelocity.y;
    psState->m_vPos.y += fMove;
    psState->m_vTargetPos.y += fMove;
  }
  if (psState->m_vVelocity.z != 0.0f) {
    float fMove = fTime * psState->m_vVelocity.z;
    psState->m_vPos.z += fMove;
    psState->m_vTargetPos.z += fMove;
  }
#if AOA_VERSION >= AOA_2_9_2
  CVector vAccel = vVel;
  vAccel.x -= vVelBefore.x;
  vAccel.y -= vVelBefore.y;
  vAccel.z -= vVelBefore.z;
  vAccel /= fTime;
  psState->m_vAccel.x = vAccel.x;
  psState->m_vAccel.y = vAccel.y;
  psState->m_vAccel.z = vAccel.z;
#endif
  // draw the position nearer to the server's, or jump there when it is too far
  // away
  if (!bCarryOn) {
    fLengthPos = SQ(psState->m_vPos.x - psState->m_vTargetPos.x) +
                 SQ(psState->m_vPos.y - psState->m_vTargetPos.y) +
                 SQ(psState->m_vPos.z - psState->m_vTargetPos.z);
    if (fLengthPos > 0.0f) {
      fLengthPos = (float)sqrt(fLengthPos);
      fPartPos = (1.0f - fPing) * m_fPosition;
      if ((fDist > 0.0f &&
           fLengthPos > fDist * JUMP_DIST_PART + JUMP_LEAST_DIST) ||
          fLengthPos > m_fMaxPosError) {
#if AOA_VERSION >= AOA_2_9_2  // the same, worded otherwise
        VCopy(psState->m_vPos, psState->m_vTargetPos);
#else
        psState->m_vPos.x = psState->m_vTargetPos.x;
        psState->m_vPos.y = psState->m_vTargetPos.y;
        psState->m_vPos.z = psState->m_vTargetPos.z;
#endif
      } else {
        NearServer(psState, fPartPos);
      }
    }
  } else {
    NearServer(psState, CARRY_ON_PART);
  }

  // too fast: the next call brakes
  if ((float)sqrt((float)SQ(psState->m_vVelocity.x) +
                  ((float)SQ(psState->m_vVelocity.z) +
                   SQ(psState->m_vVelocity.y))) > fMaxSpeed &&
      !bCarryOn)
    psState->m_dwControls |= CONTROL_TOO_FAST;
  else
    psState->m_dwControls &= ~CONTROL_TOO_FAST;

  // let the turn get nearer to the one asked for, but not right after a
  // collision
  if (psState->m_dwControlsDisabledUntil < dwNow &&
      !(dwControls & CONTROL_KEEP_TURN)) {
    float fRateX = psLimits->m_usMaxYawAccel;
    if ((float)fabs(psState->m_vTurnRate.x - psState->m_fTargetYaw) <
        fRateX * fTime)
      psState->m_vTurnRate.x = psState->m_fTargetYaw;
    else if (psState->m_vTurnRate.x > psState->m_fTargetYaw)
      psState->m_vTurnRate.x -= fRateX * psState->m_fEngineOutput * fTime;
    else
      psState->m_vTurnRate.x += fRateX * psState->m_fEngineOutput * fTime;

    float fRateY = psLimits->m_usMaxPitchAccel;
    if ((float)fabs(psState->m_vTurnRate.y - psState->m_fTargetPitch) <
        fRateY * fTime)
      psState->m_vTurnRate.y = psState->m_fTargetPitch;
    else if (psState->m_vTurnRate.y > psState->m_fTargetPitch)
      psState->m_vTurnRate.y -= fRateY * psState->m_fEngineOutput * fTime;
    else
      psState->m_vTurnRate.y += fRateY * psState->m_fEngineOutput * fTime;

    float fRateZ = psLimits->m_usMaxRollAccel;
    if ((float)fabs(psState->m_vTurnRate.z - psState->m_fTargetRoll) <
        fRateZ * fTime)
      psState->m_vTurnRate.z = psState->m_fTargetRoll;
    else if (psState->m_vTurnRate.z > psState->m_fTargetRoll)
      psState->m_vTurnRate.z -= fRateZ * psState->m_fEngineOutput * fTime;
    else
      psState->m_vTurnRate.z += fRateZ * psState->m_fEngineOutput * fTime;
  }

  // The turn of this frame as two axes, right (fSide) and nose (fNose), in the
  // ship's own system
  float fSideX = 1.0f;
  float fSideY = 0.0f;
  float fSideZ = 0.0f;
  float fNoseX = 0.0f;
  float fNoseY = 0.0f;
  float fNoseZ = 1.0f;
  float fScale = fTime * TURN_STEP;
#if AOA_VERSION >= AOA_2_9_2
  float fYaw;
  float fPitch;
  float fRoll;
  if (bTorpedoRun) {
    fPitch = (fScale * psState->m_vTurnRate.y) / TORPEDO_RUN_TURN_DIVISOR;
    fYaw = (fScale * psState->m_vTurnRate.x) / TORPEDO_RUN_TURN_DIVISOR;
    fRoll = (fScale * psState->m_vTurnRate.z) / TORPEDO_RUN_TURN_DIVISOR;
  } else {
    fPitch = fScale * psState->m_vTurnRate.y;
    fYaw = fScale * psState->m_vTurnRate.x;
    fRoll = fScale * psState->m_vTurnRate.z;
  }
  fYaw *= psState->m_sFlightScale.m_fTurn;
  fPitch *= psState->m_sFlightScale.m_fTurn;
  fRoll *= psState->m_sFlightScale.m_fTurn;
#elif AOA_VERSION >= AOA_2_8_2
  float fYaw =
      (fScale * psState->m_vTurnRate.x) * psState->m_sFlightScale.m_fTurn;
  float fPitch =
      (fScale * psState->m_vTurnRate.y) * psState->m_sFlightScale.m_fTurn;
#else
  float fYaw =
      fScale * psState->m_vTurnRate.x * psState->m_sFlightScale.m_fTurn;
  float fPitch =
      fScale * psState->m_vTurnRate.y * psState->m_sFlightScale.m_fTurn;
#endif
#if AOA_VERSION < AOA_2_9_2
  float fRoll =
      (fScale * psState->m_vTurnRate.z) * psState->m_sFlightScale.m_fTurn;
#endif
  g_fFrameYaw = fYaw;
  g_fFramePitch = fPitch;
  if (psState->m_sShake.m_fStrength > 0.0f) {
    Shake(psState, fTime, fPitch, fYaw, fRoll);
  }
  bool bTurn = false;
  if (fRoll != 0.0f) {
    bTurn = true;
#if AOA_VERSION >= AOA_2_9_2  // the same, worded otherwise
    fSideX = (float)cos(-fRoll);
    fSideY = (float)sin(-fRoll);
#else
    fAngle = -fRoll;
    fSideX = (float)cos(fAngle);
    fSideY = (float)sin(fAngle);
#endif
  }
  if (fYaw != 0.0f) {
    bTurn = true;
    fNoseZ = (float)cos(fYaw);
    fNoseX = (float)sin(fYaw);
    fSideZ = -(fNoseX * fSideX);
    fSideX = fNoseZ * fSideX;
  }
  if (fPitch != 0.0f) {
    bTurn = true;
    fAngle = -fPitch;
    fCos = (float)cos(fAngle);
    fSin = (float)sin(fAngle);
    fOld = fSideY;
    fSideY = fCos * fSideY - fSin * fSideZ;
    fSideZ = fSin * fOld + fCos * fSideZ;
    fNoseY = -(fSin * fNoseZ);
    fNoseZ = fCos * fNoseZ;
  }

  // bring the attitude nearer to the server's
  bool bApart = memcmp(psState->m_aafTargetAxis, psState->m_aafAxis,
                       sizeof(psState->m_aafAxis)) != 0;
  SShipMotion* psMotion = (SShipMotion*)&psState->m_vPos;
  if (bApart) {
    fPartTurn = m_fRotation;
    psMotion->m_aafAxis[0][0] +=
        (psMotion->m_aafTargetAxis[0][0] - psMotion->m_aafAxis[0][0]) *
        fPartTurn;
    psMotion->m_aafAxis[1][0] +=
        (psMotion->m_aafTargetAxis[1][0] - psMotion->m_aafAxis[1][0]) *
        fPartTurn;
    psMotion->m_aafAxis[2][0] +=
        (psMotion->m_aafTargetAxis[2][0] - psMotion->m_aafAxis[2][0]) *
        fPartTurn;
    psMotion->m_aafAxis[0][1] +=
        (psMotion->m_aafTargetAxis[0][1] - psMotion->m_aafAxis[0][1]) *
        fPartTurn;
    psMotion->m_aafAxis[1][1] +=
        (psMotion->m_aafTargetAxis[1][1] - psMotion->m_aafAxis[1][1]) *
        fPartTurn;
    psMotion->m_aafAxis[2][1] +=
        (psMotion->m_aafTargetAxis[2][1] - psMotion->m_aafAxis[2][1]) *
        fPartTurn;
    psMotion->m_aafAxis[0][2] +=
        (psMotion->m_aafTargetAxis[0][2] - psMotion->m_aafAxis[0][2]) *
        fPartTurn;
    psMotion->m_aafAxis[1][2] +=
        (psMotion->m_aafTargetAxis[1][2] - psMotion->m_aafAxis[1][2]) *
        fPartTurn;
    psMotion->m_aafAxis[2][2] +=
        (psMotion->m_aafTargetAxis[2][2] - psMotion->m_aafAxis[2][2]) *
        fPartTurn;
  }
  // then turn both, the ship's and the server's
  if (bTurn || bApart) {
    psState->m_vRight.x = fSideX * psMotion->m_aafAxis[0][0] +
                          fSideY * psMotion->m_aafAxis[0][1] +
                          fSideZ * psMotion->m_aafAxis[0][2];
    psState->m_vRight.y = fSideX * psMotion->m_aafAxis[1][0] +
                          fSideY * psMotion->m_aafAxis[1][1] +
                          fSideZ * psMotion->m_aafAxis[1][2];
    psState->m_vRight.z = fSideX * psMotion->m_aafAxis[2][0] +
                          fSideY * psMotion->m_aafAxis[2][1] +
                          fSideZ * psMotion->m_aafAxis[2][2];
    psState->m_vDir.x = fNoseX * psMotion->m_aafAxis[0][0] +
                        fNoseY * psMotion->m_aafAxis[0][1] +
                        fNoseZ * psMotion->m_aafAxis[0][2];
    psState->m_vDir.y = fNoseX * psMotion->m_aafAxis[1][0] +
                        fNoseY * psMotion->m_aafAxis[1][1] +
                        fNoseZ * psMotion->m_aafAxis[1][2];
    psState->m_vDir.z = fNoseX * psMotion->m_aafAxis[2][0] +
                        fNoseY * psMotion->m_aafAxis[2][1] +
                        fNoseZ * psMotion->m_aafAxis[2][2];
    FixAxes(psState);
    psState->m_vTargetRight.x = fSideX * psMotion->m_aafTargetAxis[0][0] +
                                fSideY * psMotion->m_aafTargetAxis[0][1] +
                                fSideZ * psMotion->m_aafTargetAxis[0][2];
    psState->m_vTargetRight.y = fSideX * psMotion->m_aafTargetAxis[1][0] +
                                fSideY * psMotion->m_aafTargetAxis[1][1] +
                                fSideZ * psMotion->m_aafTargetAxis[1][2];
    psState->m_vTargetRight.z = fSideX * psMotion->m_aafTargetAxis[2][0] +
                                fSideY * psMotion->m_aafTargetAxis[2][1] +
                                fSideZ * psMotion->m_aafTargetAxis[2][2];
    psState->m_vTargetDir.x = fNoseX * psMotion->m_aafTargetAxis[0][0] +
                              fNoseY * psMotion->m_aafTargetAxis[0][1] +
                              fNoseZ * psMotion->m_aafTargetAxis[0][2];
    psState->m_vTargetDir.y = fNoseX * psMotion->m_aafTargetAxis[1][0] +
                              fNoseY * psMotion->m_aafTargetAxis[1][1] +
                              fNoseZ * psMotion->m_aafTargetAxis[1][2];
    psState->m_vTargetDir.z = fNoseX * psMotion->m_aafTargetAxis[2][0] +
                              fNoseY * psMotion->m_aafTargetAxis[2][1] +
                              fNoseZ * psMotion->m_aafTargetAxis[2][2];
    FixTargetAxes(psState);
  }
}

// Moves the ship on by a time in milliseconds: position, turn rates, shake and
// attitude.
// FUNCTION: AOA_2_8_0 0x48F2F0
// ?Advance@CFlightEngine@@QAEXPAUSShipState@@M@Z
void CFlightEngine::Advance(SShipState* psState, float fTime) {
  // the way in this time, for the ship's own place and the server's
  fTime /= MS_PER_SECOND_F;
  float fMove = psState->m_vVelocity.x * fTime;
  psState->m_vPos.x += fMove;
  psState->m_vTargetPos.x += fMove;
  fMove = psState->m_vVelocity.y * fTime;
  psState->m_vPos.y += fMove;
  psState->m_vTargetPos.y += fMove;
  fMove = psState->m_vVelocity.z * fTime;
  psState->m_vPos.z += fMove;
  psState->m_vTargetPos.z += fMove;
  float fRightX = 1.0f;
  float fRightY = 0.0f;
  float fRightZ = 0.0f;
  float fDirX = 0.0f;
  float fDirY = 0.0f;
  float fDirZ = 1.0f;

  // each turn rate goes toward the wanted one, as fast as the ship can
  float fDiffX = psState->m_vTurnRate.x - psState->m_fTargetYaw;
  fDiffX = ABS(fDiffX);
  float fStepX = psState->m_sLimits.m_usMaxYawAccel * fTime;
  if (fDiffX < fStepX)
    psState->m_vTurnRate.x = psState->m_fTargetYaw;
  else if (psState->m_vTurnRate.x > psState->m_fTargetYaw)
    psState->m_vTurnRate.x -= fStepX;
  else
    psState->m_vTurnRate.x += fStepX;

  float fDiffY = psState->m_vTurnRate.y - psState->m_fTargetPitch;
  fDiffY = ABS(fDiffY);
  float fStepY = psState->m_sLimits.m_usMaxPitchAccel * fTime;
  if (fDiffY < fStepY)
    psState->m_vTurnRate.y = psState->m_fTargetPitch;
  else if (psState->m_vTurnRate.y > psState->m_fTargetPitch)
    psState->m_vTurnRate.y -= fStepY;
  else
    psState->m_vTurnRate.y += fStepY;

  float fDiffZ = psState->m_vTurnRate.z - psState->m_fTargetRoll;
  fDiffZ = ABS(fDiffZ);
  float fStepZ = psState->m_sLimits.m_usMaxRollAccel * fTime;
  if (fDiffZ < fStepZ)
    psState->m_vTurnRate.z = psState->m_fTargetRoll;
  else if (psState->m_vTurnRate.z > psState->m_fTargetRoll)
    psState->m_vTurnRate.z -= fStepZ;
  else
    psState->m_vTurnRate.z += fStepZ;

  // the angles of this step
  float fScale = fTime * TURN_STEP;
  float fPitch = fScale * psState->m_vTurnRate.y;
  float fYaw = fScale * psState->m_vTurnRate.x;
  float fRoll = fScale * psState->m_vTurnRate.z;
  if (psState->m_sShake.m_fStrength > 0.0f)
    Shake(psState, fTime, fPitch, fYaw, fRoll);

  // turn the ship's right side and nose by them: roll, yaw, then pitch
  float fAngle, fSin, fCos, fOld;
  if (fRoll != 0.0f) {
    fAngle = -fRoll;
    fRightX = (float)cos(fAngle);
    fRightY = (float)sin(fAngle);
  }
  if (fYaw != 0.0f) {
    fDirZ = (float)cos(fYaw);
    fDirX = (float)sin(fYaw);
    fRightZ = -(fDirX * fRightX);
    fRightX = fDirZ * fRightX;
  }
  if (fPitch != 0.0f) {
    fAngle = -fPitch;
    fCos = (float)cos(fAngle);
    fSin = (float)sin(fAngle);
    fOld = fRightY;
    fRightY = fCos * fRightY - fSin * fRightZ;
    fRightZ = fSin * fOld + fCos * fRightZ;
    fDirY = -(fSin * fDirZ);
    fDirZ = fCos * fDirZ;
  }

  // from the ship's axes into those of the world
  psState->m_vTargetRight.x = fRightX * psState->m_aafTargetAxis[0][0] +
                              fRightY * psState->m_aafTargetAxis[0][1] +
                              fRightZ * psState->m_aafTargetAxis[0][2];
  psState->m_vTargetRight.y = fRightX * psState->m_aafTargetAxis[1][0] +
                              fRightY * psState->m_aafTargetAxis[1][1] +
                              fRightZ * psState->m_aafTargetAxis[1][2];
  psState->m_vTargetRight.z = fRightX * psState->m_aafTargetAxis[2][0] +
                              fRightY * psState->m_aafTargetAxis[2][1] +
                              fRightZ * psState->m_aafTargetAxis[2][2];
  psState->m_vTargetDir.x = fDirX * psState->m_aafTargetAxis[0][0] +
                            fDirY * psState->m_aafTargetAxis[0][1] +
                            fDirZ * psState->m_aafTargetAxis[0][2];
  psState->m_vTargetDir.y = fDirX * psState->m_aafTargetAxis[1][0] +
                            fDirY * psState->m_aafTargetAxis[1][1] +
                            fDirZ * psState->m_aafTargetAxis[1][2];
  psState->m_vTargetDir.z = fDirX * psState->m_aafTargetAxis[2][0] +
                            fDirY * psState->m_aafTargetAxis[2][1] +
                            fDirZ * psState->m_aafTargetAxis[2][2];
  UpdateTargetAxes(psState);
}

// The size of a number, through fabs().
static inline float AbsFloat(float f) { return (float)fabs(f); }

// Works out the attitude matrix from the ship's nose and right side.
// FUNCTION: AOA_2_8_0 0x48FBA0
// ?UpdateAxes@CFlightEngine@@QAEXPAUSShipState@@@Z
// FUNCTION: AOA_2_9_2 0x48D750
// ?UpdateAxes@CFlightEngine@@SAXPAUSShipState@@@Z
void CFlightEngine::UpdateAxes(SShipState* psState) {
  float fSin1, fCos1;  // about the X axis: the nose goes to Y = 0
  float fSin2, fCos2;  // about Y: the nose goes to X = 0
  float fSin3, fCos3;  // about Z: the right side goes to Y = 0
  float fAbsY = AbsFloat(psState->m_vDir.y);
  float fAbsZ = AbsFloat(psState->m_vDir.z);
  if (0.0f == psState->m_vDir.y) {
    if (0.0f > psState->m_vDir.z) {
      fSin1 = 0.0f;
      fCos1 = -1.0f;
    } else {
      fSin1 = 0.0f;
      fCos1 = 1.0f;
    }
  } else if (0.0f == psState->m_vDir.z) {
    fSin1 = 0.0f < psState->m_vDir.y ? 1.0f : -1.0f;
    fCos1 = 0.0f;
  } else if (0.0f < psState->m_vDir.y) {
    if (0.0f < psState->m_vDir.z) {
      fAbsY = (float)atan2(fAbsY, fAbsZ);
      fSin1 = (float)sin(fAbsY);
      fCos1 = (float)cos(fAbsY);
    } else {
      fAbsY = (float)atan2(fAbsY, fAbsZ);
      fSin1 = (float)sin(fAbsY);
      fCos1 = -(float)cos(fAbsY);
    }
  } else {
    if (0.0f > psState->m_vDir.z) {
      fAbsY = (float)atan2(fAbsY, fAbsZ);
      fSin1 = (float)-sin(fAbsY);
      fCos1 = -(float)cos(fAbsY);
    } else {
      fAbsY = (float)atan2(fAbsY, fAbsZ);
      fSin1 = (float)-sin(fAbsY);
      fCos1 = (float)cos(fAbsY);
    }
  }

  float fX = psState->m_vDir.x;
  float fZ = (float)(fCos1 * psState->m_vDir.z) + fSin1 * psState->m_vDir.y;
  float fAbsX = (float)fabs(psState->m_vDir.x);
  fAbsZ = (float)fabs(fZ);
  if (fX == 0.0f) {
    fSin2 = 0.0f;
    fCos2 = 1.0f;
  } else if (fX > 0.0f) {
    if (fZ == 0.0f) {
      fSin2 = -1.0f;
      fCos2 = 0.0f;
    } else {
      fAbsY = (float)atan2(fAbsX, fAbsZ);
      fSin2 = -(float)sin(fAbsY);
      fCos2 = (float)cos(fAbsY);
    }
  } else {
    if (fZ == 0.0f) {
      fSin2 = 1.0f;
      fCos2 = 0.0f;
    } else {
      fAbsY = (float)atan2(fAbsX, fAbsZ);
      fSin2 = (float)sin(fAbsY);
      fCos2 = (float)cos(fAbsY);
    }
  }

  fX = (float)(fSin2 * psState->m_vRight.y * fSin1) +
       fSin2 * fCos1 * psState->m_vRight.z + fCos2 * psState->m_vRight.x;
  float fY = fCos1 * psState->m_vRight.y - fSin1 * psState->m_vRight.z;
  fAbsX = (float)fabs(fX);
  fAbsY = (float)fabs(fY);
  if (fY == 0.0f) {
    if (fX > 0.0f) {
      fSin3 = 0.0f;
      fCos3 = 1.0f;
    } else {
      fSin3 = 0.0f;
      fCos3 = -1.0f;
    }
  } else if (fY > 0.0f) {
    if (fX == 0.0f) {
      fSin3 = -1.0f;
      fCos3 = 0.0f;
    } else {
      if (fX >= 0.0f) {
        fAbsY = (float)atan2(fAbsY, fAbsX);
        fSin3 = (float)-sin(fAbsY);
        fCos3 = (float)cos(fAbsY);
      } else {
        fAbsY = (float)atan2(fAbsY, fAbsX);
        fSin3 = (float)-sin(fAbsY);
        fCos3 = -(float)cos(fAbsY);
      }
    }
  } else {
    if (fX == 0.0f) {
      fSin3 = 1.0f;
      fCos3 = 0.0f;
    } else {
      if (fX < 0.0f) {
        fAbsY = (float)atan2(fAbsY, fAbsX);
        fSin3 = (float)sin(fAbsY);
        fCos3 = (float)-cos(fAbsY);
      } else {
        fAbsY = (float)atan2(fAbsY, fAbsX);
        fSin3 = (float)sin(fAbsY);
        fCos3 = (float)cos(fAbsY);
      }
    }
  }

  psState->m_aafAxis[0][0] = fCos3 * fCos2;
  psState->m_aafAxis[0][1] = fSin3 * fCos2;
  psState->m_aafAxis[0][2] = -fSin2;
  psState->m_aafAxis[1][0] = fCos3 * fSin2 * fSin1 - fSin3 * fCos1;
  psState->m_aafAxis[1][1] = fSin3 * fSin2 * fSin1 + fCos3 * fCos1;
  psState->m_aafAxis[1][2] = fCos2 * fSin1;
  psState->m_aafAxis[2][0] = fCos3 * fSin2 * fCos1 + fSin3 * fSin1;
  psState->m_aafAxis[2][1] = fSin3 * fSin2 * fCos1 - fCos3 * fSin1;
  psState->m_aafAxis[2][2] = fCos2 * fCos1;
}

// The same for the nose and right side that the server sent.
// FUNCTION: AOA_2_8_0 0x48FEF0
// ?UpdateTargetAxes@CFlightEngine@@QAEXPAUSShipState@@@Z
// FUNCTION: AOA_2_9_2 0x48DA90
// ?UpdateTargetAxes@CFlightEngine@@SAXPAUSShipState@@@Z
void CFlightEngine::UpdateTargetAxes(SShipState* psState) {
  float fAngle;
  float fSin1, fCos1;  // about the X axis: the nose goes to Y = 0
  float fSin2, fCos2;  // about Y: the nose goes to X = 0
  float fSin3, fCos3;  // about Z: the right side goes to Y = 0
  float fAbsY = psState->m_vTargetDir.y > 0.0f ? psState->m_vTargetDir.y
                                               : -psState->m_vTargetDir.y;
  float fAbsZ = psState->m_vTargetDir.z > 0.0f ? psState->m_vTargetDir.z
                                               : -psState->m_vTargetDir.z;
  if (psState->m_vTargetDir.y == 0.0f) {
    if (psState->m_vTargetDir.z < 0.0f) {
      fSin1 = 0.0f;
      fCos1 = -1.0f;
    } else {
      fSin1 = 0.0f;
      fCos1 = 1.0f;
    }
  } else if (psState->m_vTargetDir.z == 0.0f) {
    fSin1 = psState->m_vTargetDir.y > 0.0f ? 1.0f : -1.0f;
    fCos1 = 0.0f;
  } else if (psState->m_vTargetDir.y > 0.0f) {
    if (psState->m_vTargetDir.z <= 0.0f) {
      fAngle = (float)atan2(fAbsY, fAbsZ);
      fSin1 = (float)sin(fAngle);
      fCos1 = -(float)cos(fAngle);
    } else {
      fAngle = (float)atan2(fAbsY, fAbsZ);
      fSin1 = (float)sin(fAngle);
      fCos1 = (float)cos(fAngle);
    }
  } else {
    if (psState->m_vTargetDir.z < 0.0f) {
      fAngle = (float)atan2(fAbsY, fAbsZ);
      fSin1 = -(float)sin(fAngle);
      fCos1 = (float)-cos(fAngle);
    } else {
      fAngle = (float)atan2(fAbsY, fAbsZ);
      fSin1 = -(float)sin(fAngle);
      fCos1 = (float)cos(fAngle);
    }
  }

  float fX = psState->m_vTargetDir.x;
  float fZ = (float)(fCos1 * psState->m_vTargetDir.z) +
             fSin1 * psState->m_vTargetDir.y;
  float fAbsX = ABS(psState->m_vTargetDir.x);
  fAbsZ = ABS(fZ);
  if (fX == 0.0f) {
    fSin2 = 0.0f;
    fCos2 = 1.0f;
  } else if (fX > 0.0f) {
    if (fZ == 0.0f) {
      fSin2 = -1.0f;
      fCos2 = 0.0f;
    } else {
      fAngle = (float)atan2(fAbsX, fAbsZ);
      fSin2 = -(float)sin(fAngle);
      fCos2 = (float)cos(fAngle);
    }
  } else {
    if (fZ == 0.0f) {
      fSin2 = 1.0f;
      fCos2 = 0.0f;
    } else {
      fAngle = (float)atan2(fAbsX, fAbsZ);
      fSin2 = (float)sin(fAngle);
      fCos2 = (float)cos(fAngle);
    }
  }

  fX = (float)(fSin2 * fCos1 * psState->m_vTargetRight.z) +
       fCos2 * psState->m_vTargetRight.x +
       fSin2 * psState->m_vTargetRight.y * fSin1;
  float fY =
      fCos1 * psState->m_vTargetRight.y - fSin1 * psState->m_vTargetRight.z;
  fAbsX = ABS(fX);
  fAbsY = ABS(fY);
  if (fY == 0.0f) {
    if (fX > 0.0f) {
      fSin3 = 0.0f;
      fCos3 = 1.0f;
    } else {
      fSin3 = 0.0f;
      fCos3 = -1.0f;
    }
  } else if (fY > 0.0f) {
    if (fX == 0.0f) {
      fSin3 = -1.0f;
      fCos3 = 0.0f;
    } else {
      if (fX >= 0.0f) {
        fAngle = (float)atan2(fAbsY, fAbsX);
        fSin3 = (float)-sin(fAngle);
        fCos3 = (float)cos(fAngle);
      } else {
        fAngle = (float)atan2(fAbsY, fAbsX);
        fSin3 = (float)-sin(fAngle);
        fCos3 = -(float)cos(fAngle);
      }
    }
  } else {
    if (fX == 0.0f) {
      fSin3 = 1.0f;
      fCos3 = 0.0f;
    } else {
      if (fX < 0.0f) {
        fAngle = (float)atan2(fAbsY, fAbsX);
        fSin3 = (float)sin(fAngle);
        fCos3 = -(float)cos(fAngle);
      } else {
        fAngle = (float)atan2(fAbsY, fAbsX);
        fSin3 = (float)sin(fAngle);
        fCos3 = (float)cos(fAngle);
      }
    }
  }

  psState->m_aafTargetAxis[0][0] = fCos3 * fCos2;
  psState->m_aafTargetAxis[0][1] = fSin3 * fCos2;
  psState->m_aafTargetAxis[0][2] = -fSin2;
  psState->m_aafTargetAxis[1][0] = fCos3 * fSin2 * fSin1 - fSin3 * fCos1;
  psState->m_aafTargetAxis[1][1] = fSin3 * fSin2 * fSin1 + fCos3 * fCos1;
  psState->m_aafTargetAxis[1][2] = fCos2 * fSin1;
  psState->m_aafTargetAxis[2][0] = fCos3 * fSin2 * fCos1 + fSin3 * fSin1;
  psState->m_aafTargetAxis[2][1] = fSin3 * fSin2 * fCos1 - fCos3 * fSin1;
  psState->m_aafTargetAxis[2][2] = fCos2 * fCos1;
}

#if AOA_VERSION >= AOA_2_9_2
// FUNCTION: AOA_2_9_2 0x48DE80
// ?UpdateUp@CFlightEngine@@SAXPAUSShipState@@@Z
void CFlightEngine::UpdateUp(SShipState* psState) {
  psState->m_vUp.x = (psState->m_vRight.y * psState->m_vDir.z) -
                     (psState->m_vRight.z * psState->m_vDir.y);
  psState->m_vUp.y = (psState->m_vRight.z * psState->m_vDir.x) -
                     (psState->m_vRight.x * psState->m_vDir.z);
  psState->m_vUp.z = (psState->m_vRight.x * psState->m_vDir.y) -
                     (psState->m_vRight.y * psState->m_vDir.x);
}
#endif

// Starts a shake. The two branches stand the wrong way round, in the exe too:
// one that runs is replaced, not made stronger.
// FUNCTION: AOA_2_8_0 0x4902E0
// ?StartShake@CFlightEngine@@QAEXPAUSShake@@MMM@Z
void CFlightEngine::StartShake(SShake* psShake, float fStrength, float fRate,
                               float fDecay) {
  if (psShake->m_fStrength > 0.0f) {
    psShake->m_fStrength = fStrength;
    psShake->m_fRate = fRate;
    psShake->m_fDecay = fDecay;
  } else {
    if (fStrength > psShake->m_fStrength) psShake->m_fStrength = fStrength;
    if (fRate > psShake->m_fRate) psShake->m_fRate = fRate;
    if (fDecay < psShake->m_fDecay || psShake->m_fDecay == 0.0f)
      psShake->m_fDecay = fDecay;
  }
  psShake->m_fOffsetX =
      ShakeAngle(psShake->m_fStrength, -SHAKE_ANGLE, SHAKE_ANGLE);
  psShake->m_fOffsetY =
      ShakeAngle(psShake->m_fStrength, -SHAKE_ANGLE, SHAKE_ANGLE);
  psShake->m_fOffsetZ =
      ShakeAngle(psShake->m_fStrength, -SHAKE_ANGLE, SHAKE_ANGLE);
}

// The cosine of the angle between the noses of two ships.
// FUNCTION: AOA_2_8_0 0x490530
// ?GetNoseCosine@CFlightEngine@@QAEMPAUSShipState@@0@Z
float CFlightEngine::GetNoseCosine(SShipState* psFrom, SShipState* psTo) {
  return psFrom->m_vDir.x * psTo->m_vDir.x + psFrom->m_vDir.y * psTo->m_vDir.y +
         psFrom->m_vDir.z * psTo->m_vDir.z;
}

// Works out the attitude from the nose and the right side, and makes the axes
// one long and square to each other.
// FUNCTION: AOA_2_8_0 0x490560
// ?FixAxes@CFlightEngine@@SAXPAUSShipState@@@Z
void CFlightEngine::FixAxes(SShipState* psState) {
  float fLength;
  SShipMotion* psMotion = (SShipMotion*)&psState->m_vPos;
  // the nose and the right side as they are
  psMotion->m_aafAxis[0][2] = psState->m_vDir.x;
  psMotion->m_aafAxis[1][2] = psState->m_vDir.y;
  psMotion->m_aafAxis[2][2] = psState->m_vDir.z;
  psMotion->m_aafAxis[0][0] = psState->m_vRight.x;
  psMotion->m_aafAxis[1][0] = psState->m_vRight.y;
  psMotion->m_aafAxis[2][0] = psState->m_vRight.z;

  // up stands upright on both
  psMotion->m_aafAxis[0][1] =
      psMotion->m_aafAxis[2][0] * psMotion->m_aafAxis[1][2] -
      psMotion->m_aafAxis[1][0] * psMotion->m_aafAxis[2][2];
  psMotion->m_aafAxis[1][1] =
      psMotion->m_aafAxis[0][0] * psMotion->m_aafAxis[2][2] -
      psMotion->m_aafAxis[2][0] * psMotion->m_aafAxis[0][2];
  psMotion->m_aafAxis[2][1] =
      psMotion->m_aafAxis[1][0] * psMotion->m_aafAxis[0][2] -
      psMotion->m_aafAxis[1][2] * psMotion->m_aafAxis[0][0];
  fLength = psMotion->m_aafAxis[0][1] * psMotion->m_aafAxis[0][1] +
            psMotion->m_aafAxis[1][1] * psMotion->m_aafAxis[1][1] +
            psMotion->m_aafAxis[2][1] * psMotion->m_aafAxis[2][1];
  if (fLength != 1.0f) {
    fLength = (float)sqrt(fLength);
    psMotion->m_aafAxis[0][1] /= fLength;
    psMotion->m_aafAxis[1][1] /= fLength;
    psMotion->m_aafAxis[2][1] /= fLength;
  }

  // the right side upright on up and the nose
  psMotion->m_aafAxis[0][0] =
      psMotion->m_aafAxis[1][1] * psMotion->m_aafAxis[2][2] -
      psMotion->m_aafAxis[1][2] * psMotion->m_aafAxis[2][1];
  psMotion->m_aafAxis[1][0] =
      psMotion->m_aafAxis[2][1] * psMotion->m_aafAxis[0][2] -
      psMotion->m_aafAxis[0][1] * psMotion->m_aafAxis[2][2];
  psMotion->m_aafAxis[2][0] =
      psMotion->m_aafAxis[1][2] * psMotion->m_aafAxis[0][1] -
      psMotion->m_aafAxis[0][2] * psMotion->m_aafAxis[1][1];
  fLength = psMotion->m_aafAxis[0][0] * psMotion->m_aafAxis[0][0] +
            psMotion->m_aafAxis[1][0] * psMotion->m_aafAxis[1][0] +
            psMotion->m_aafAxis[2][0] * psMotion->m_aafAxis[2][0];
  if (fLength != 1.0f) {
    fLength = (float)sqrt(fLength);
    psMotion->m_aafAxis[0][0] /= fLength;
    psMotion->m_aafAxis[1][0] /= fLength;
    psMotion->m_aafAxis[2][0] /= fLength;
  }

  // and the nose upright on the new two
  psMotion->m_aafAxis[0][2] =
      psMotion->m_aafAxis[2][1] * psMotion->m_aafAxis[1][0] -
      psMotion->m_aafAxis[2][0] * psMotion->m_aafAxis[1][1];
  psMotion->m_aafAxis[1][2] =
      psMotion->m_aafAxis[2][0] * psMotion->m_aafAxis[0][1] -
      psMotion->m_aafAxis[2][1] * psMotion->m_aafAxis[0][0];
  psMotion->m_aafAxis[2][2] =
      psMotion->m_aafAxis[1][1] * psMotion->m_aafAxis[0][0] -
      psMotion->m_aafAxis[1][0] * psMotion->m_aafAxis[0][1];
  fLength = psMotion->m_aafAxis[0][2] * psMotion->m_aafAxis[0][2] +
            psMotion->m_aafAxis[1][2] * psMotion->m_aafAxis[1][2] +
            psMotion->m_aafAxis[2][2] * psMotion->m_aafAxis[2][2];
  if (fLength != 1.0f) {
    fLength = (float)sqrt(fLength);
    psMotion->m_aafAxis[0][2] /= fLength;
    psMotion->m_aafAxis[1][2] /= fLength;
    psMotion->m_aafAxis[2][2] /= fLength;
  }
}

// Makes the server's axes for a ship a proper matrix again: from its direction
// and right vector it calculates up, right and direction anew, each at a right
// angle to the other two and of length 1.
// FUNCTION: AOA_2_8_0 0x4907D0
// ?FixTargetAxes@CFlightEngine@@SAXPAUSShipState@@@Z
void CFlightEngine::FixTargetAxes(SShipState* psState) {
  float fLength;
  SShipMotion* psMotion = (SShipMotion*)&psState->m_vPos;
  psMotion->m_aafTargetAxis[0][2] = psState->m_vTargetDir.x;
  psMotion->m_aafTargetAxis[1][2] = psState->m_vTargetDir.y;
  psMotion->m_aafTargetAxis[2][2] = psState->m_vTargetDir.z;
  psMotion->m_aafTargetAxis[0][0] = psState->m_vTargetRight.x;
  psMotion->m_aafTargetAxis[1][0] = psState->m_vTargetRight.y;
  psMotion->m_aafTargetAxis[2][0] = psState->m_vTargetRight.z;

  psMotion->m_aafTargetAxis[0][1] =
      psMotion->m_aafTargetAxis[2][0] * psMotion->m_aafTargetAxis[1][2] -
      psMotion->m_aafTargetAxis[1][0] * psMotion->m_aafTargetAxis[2][2];
  psMotion->m_aafTargetAxis[1][1] =
      psMotion->m_aafTargetAxis[0][0] * psMotion->m_aafTargetAxis[2][2] -
      psMotion->m_aafTargetAxis[2][0] * psMotion->m_aafTargetAxis[0][2];
  psMotion->m_aafTargetAxis[2][1] =
      psMotion->m_aafTargetAxis[1][0] * psMotion->m_aafTargetAxis[0][2] -
      psMotion->m_aafTargetAxis[1][2] * psMotion->m_aafTargetAxis[0][0];
  fLength = psMotion->m_aafTargetAxis[0][1] * psMotion->m_aafTargetAxis[0][1] +
            psMotion->m_aafTargetAxis[1][1] * psMotion->m_aafTargetAxis[1][1] +
            psMotion->m_aafTargetAxis[2][1] * psMotion->m_aafTargetAxis[2][1];
  if (fLength != 1.0f) {
    fLength = (float)sqrt(fLength);
    psMotion->m_aafTargetAxis[0][1] /= fLength;
    psMotion->m_aafTargetAxis[1][1] /= fLength;
    psMotion->m_aafTargetAxis[2][1] /= fLength;
  }

  psMotion->m_aafTargetAxis[0][0] =
      psMotion->m_aafTargetAxis[1][1] * psMotion->m_aafTargetAxis[2][2] -
      psMotion->m_aafTargetAxis[1][2] * psMotion->m_aafTargetAxis[2][1];
  psMotion->m_aafTargetAxis[1][0] =
      psMotion->m_aafTargetAxis[2][1] * psMotion->m_aafTargetAxis[0][2] -
      psMotion->m_aafTargetAxis[0][1] * psMotion->m_aafTargetAxis[2][2];
  psMotion->m_aafTargetAxis[2][0] =
      psMotion->m_aafTargetAxis[1][2] * psMotion->m_aafTargetAxis[0][1] -
      psMotion->m_aafTargetAxis[0][2] * psMotion->m_aafTargetAxis[1][1];
  fLength = psMotion->m_aafTargetAxis[0][0] * psMotion->m_aafTargetAxis[0][0] +
            psMotion->m_aafTargetAxis[1][0] * psMotion->m_aafTargetAxis[1][0] +
            psMotion->m_aafTargetAxis[2][0] * psMotion->m_aafTargetAxis[2][0];
  if (fLength != 1.0f) {
    fLength = (float)sqrt(fLength);
    psMotion->m_aafTargetAxis[0][0] /= fLength;
    psMotion->m_aafTargetAxis[1][0] /= fLength;
    psMotion->m_aafTargetAxis[2][0] /= fLength;
  }

  psMotion->m_aafTargetAxis[0][2] =
      psMotion->m_aafTargetAxis[2][1] * psMotion->m_aafTargetAxis[1][0] -
      psMotion->m_aafTargetAxis[2][0] * psMotion->m_aafTargetAxis[1][1];
  psMotion->m_aafTargetAxis[1][2] =
      psMotion->m_aafTargetAxis[2][0] * psMotion->m_aafTargetAxis[0][1] -
      psMotion->m_aafTargetAxis[2][1] * psMotion->m_aafTargetAxis[0][0];
  psMotion->m_aafTargetAxis[2][2] =
      psMotion->m_aafTargetAxis[1][1] * psMotion->m_aafTargetAxis[0][0] -
      psMotion->m_aafTargetAxis[1][0] * psMotion->m_aafTargetAxis[0][1];
  fLength = psMotion->m_aafTargetAxis[0][2] * psMotion->m_aafTargetAxis[0][2] +
            psMotion->m_aafTargetAxis[1][2] * psMotion->m_aafTargetAxis[1][2] +
            psMotion->m_aafTargetAxis[2][2] * psMotion->m_aafTargetAxis[2][2];
  if (fLength != 1.0f) {
    fLength = (float)sqrt(fLength);
    psMotion->m_aafTargetAxis[0][2] /= fLength;
    psMotion->m_aafTargetAxis[1][2] /= fLength;
    psMotion->m_aafTargetAxis[2][2] /= fLength;
  }
}

// Folded with 0x448020 in the exe.
CFlightEngine::~CFlightEngine() {}
