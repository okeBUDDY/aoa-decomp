#line 2 "D:\\dv\\aoa\\src\\AoAAICode\\FighterAI.cpp"
#if AOA_VERSION >= AOA_2_9_2
#line 2 "C:\\dv\\aoa\\src\\AoAAICode\\FighterAI.cpp"
#endif
// Flies a computer player's fighter after one ship and shoots at it (0x4E3F00-
// 0x4E49FB of 2.8.2, D:\dv\aoa\src\AoAAICode\FighterAI.cpp). 2.8.0 has nothing
// of it.
#if AOA_VERSION >= AOA_2_8_2

#include <new>  // its operator delete throws nothing

// the headers below need these first
#include "LogFile.hpp"
#include "Str.hpp"
#include "WinTypes.hpp"

#include <math.h>
#include "AoAGame.h"
#include "AutoPilot.hpp"
#include "FighterAI.hpp"
#include "GfxItemBase.hpp"
#include "GunSystemData.hpp"
#include "Random.hpp"
#include "TerrainNames.hpp"

extern CAOAWorld* g_pcWorld;  // 0x5E34F4
extern CRandom* g_pcRandom;   // 0x5E34EC

#define THINK_WAIT 20u           // ms
#define ACQUIRE_RANGE_SQ 1.0E7f  // squared
// How often it goes on with what it does instead of dodging
#define STAY_ATTACKING_PERCENT 40u
#define STAY_CHASING_PERCENT 30u
#define STAY_RETREATING_PERCENT 95u
#define PATH_MIN_BEND 0.52359878f  // 30 degrees
#define PATH_MAX_SPAN 99999999u
#define PATH_MIN_LINE_LEN 20.0f
#define PATH_MAX_LINE_LEN 1.0E8f  // so long that none is too long
#define PATH_MAX_AGE 10000u       // ms
#define DEFAULT_SHOT_SPEED 4600.0f
#define PILOT_RANGE 6250.0f
#define NEVER -9999999.0f  // no time of arrival
// How far it aims beside the prey while that is in the range of a warning: more
// the farther away it is, and somewhere else each second
#define MISS_WAIT 1000u    // ms
#define MISS_FORGET 2000u  // ms after which it aims well again
#define MISS_FAR_DIST 25000.0f
#define MISS_PER_DIST 0.00016f
#define MISS_FAR 4.0f
#define MISS_LEAST 8.0f
#define MISS_UNIT 2000.0f
// It only aims ahead when it is there within so many seconds
#define AIM_TIME_PASSED -2.0f
#define AIM_TIME_LEFT 3.0f
// the nearer the prey, the larger the angle at which it fires, as a turret does
#define NEAR_DIST 15000.0f
#define NEAR_ANGLE 0.174532f  // 10 degrees
#define FAR_ANGLE 0.034906f   // 2 degrees

// FUNCTION: AOA_2_9_2 0x4E28E0
// ??0CFighterAI@@QAE@XZ
// FUNCTION: AOA_2_8_2 0x4E3F00
// ??0CFighterAI@@QAE@XZ
// FUNCTION: AOA_2_8_2 0x4E4100
// FUNCTION: AOA_2_9_2 0x4E2B30
// ?GetKind@CFighterAI@@UAEHXZ
// SYNTHETIC: AOA_2_8_2 0x4E4110
// SYNTHETIC: AOA_2_9_2 0x4E2B40
// ??_GCFighterAI@@UAEPAXI@Z
// FUNCTION: AOA_2_8_2 0x4E4130
// ??1CGfxLinePath@@QAE@XZ
// FUNCTION: AOA_2_8_2 0x4E4160
// FUNCTION: AOA_2_9_2 0x4E2B60
// ??1CFighterAI@@UAE@XZ
CFighterAI::CFighterAI() {
  m_bUnusedB = false;
  m_bUnusedC = false;
  m_adwUnusedA[0] = 0u;
  m_adwUnusedA[1] = 0u;
  m_adwUnusedA[2] = 0u;
  m_adwUnusedE[0] = 0u;
  m_adwUnusedE[1] = 0u;
  m_adwUnusedE[2] = 0u;
  m_sParams.m_fMaxAcquireRangeSq = ACQUIRE_RANGE_SQ;
  m_cMode = FIGHTER_CHASE;
  m_dwUnusedTimeA = 60000u;
  m_dwUnusedTimeB = 5000u;
  m_dwUnusedTimeC = 1000u;
  m_dwUnusedTimeD = 1000u;
  m_dwUnusedTimeE = 30000u;
  m_dwUnusedTimeF = 5000u;
  m_dwUnusedTimeG = 1500u;
  m_dwUnusedTimeH = 30000u;
  m_dwUnusedTimeI = 500u;
  m_dwUnusedTimeJ = 500u;
  m_dwUnusedTimeK = 30000u;
  m_dwThinkTime = 0u;
  m_dwUnusedL = 0u;
  m_dwThinkWait = THINK_WAIT;
  m_adwUnusedM[0] = 100000u;
  m_adwUnusedM[1] = 100000u;
  m_adwUnusedM[2] = 100000u;
  m_adwUnusedM[3] = 100000u;
  m_dwUnusedF = 300000u;
  m_fUnusedN = 0.01f;
  m_dwStayAttacking = STAY_ATTACKING_PERCENT;
  m_dwStayChasing = STAY_CHASING_PERCENT;
  m_dwStayRetreating = STAY_RETREATING_PERCENT;
  m_dwUnusedP = 0u;
  m_dwUnusedR = 4000u;
  m_dwUnusedQ = 1u;
  m_cPath.SetMaxAge(PATH_MAX_AGE);
  m_cPath.SetLimits(PATH_MIN_BEND, PATH_MAX_SPAN);
  m_cPath.SetLineLengths(PATH_MIN_LINE_LEN, PATH_MAX_LINE_LEN);
  m_pcPrey = NULL;
  m_dwMissTime = 0u;
  m_vMiss.Clear();
}

// a dot product, the height last
static inline float GetDot(const CVector& rvA, const CVector& rvB) {
#if AOA_VERSION >= AOA_2_9_2
  return rvA.y * rvB.y + (rvA.x * rvB.x + rvA.z * rvB.z);
#else
  return rvA.y * rvB.y + ((rvA.x * rvB.x) + rvA.z * rvB.z);
#endif
}

// FUNCTION: AOA_2_8_2 0x4E41A0
// FUNCTION: AOA_2_9_2 0x4E2BB0
// ?DoTick@CFighterAI@@UAEXXZ
void CFighterAI::DoTick() {
  DWORD dwNow = g_cFrameStats.m_dwTime;
  CGameShip* pcShip = m_pcObjControlling;
  if (dwNow - m_dwThinkTime < m_dwThinkWait) return;
  if (!pcShip) return;
  CGfxItemBase* pcGfx = (CGfxItemBase*)pcShip->GetGfxObj();
#if AOA_VERSION >= AOA_2_9_2
  if (m_pcPrey && m_pcPrey->m_bActive) {
#else
  if (m_pcPrey) {
#endif
    CGfxItemBase* pcPreyGfx = (CGfxItemBase*)m_pcPrey->GetGfxObj();
    m_sShot.Clear();
    float fSpeed = pcShip->GetSceneObj()->UpdateMuzzleSpeed();
    if (fSpeed == 0.0f) fSpeed = DEFAULT_SHOT_SPEED;
    m_cPredictor.Predict(&m_sShot, pcGfx, pcPreyGfx, fSpeed);

    // how fast it comes nearer to the prey
    SLinePathPoint* pPathPoint =
        m_cPath.AddPoint(*(CVector*)pcPreyGfx->GetWorldPos(), dwNow);
#line LINE_IN(126, 126, 131)
    AOA_ASSERT(pPathPoint);
    CVector vDir;
    vDir.SetDiff(pPathPoint->m_vPos, *(CVector*)pcGfx->GetWorldPos());
    float fDist = vDir.NormalizeNonZero();
    float fTime = NEVER;  // seconds to the prey
    CVector vPreySpeed = pcPreyGfx->m_cNode.m_vVelocity;
    CVector vSpeed = pcGfx->m_cNode.m_vVelocity;
#if AOA_VERSION >= AOA_2_9_2
    float fClosing = vSpeed.Dot(vDir) - GetDot(vPreySpeed, vDir);
#else
    float fClosing = GetDot(vDir, vSpeed) - GetDot(vDir, vPreySpeed);
#endif
    if (fClosing != 0.0f) {
      if (pcPreyGfx->GetRadius() + pcGfx->GetRadius() < fDist)
        fTime =
            (fDist - pcGfx->GetRadius() - pcPreyGfx->GetRadius()) / fClosing;
      else
        fTime = fDist / fClosing;
    }

    CAutoPilot* pcPilot = pcShip->GetAutoPilot();
    if (pcPilot->SetTarget(m_pcPrey) == true) {
      pcPilot->SetRange(PILOT_RANGE);
      pcPilot->SetOffset(0, 0, 0);
    }
    if (g_pcWorld->IsInWarningRange(&m_pcPrey->m_sState, &pcShip->m_sState)) {
      if (!m_dwMissTime || dwNow - m_dwMissTime > MISS_WAIT) {
        DWORD dwMiss = (DWORD)(((fDist < MISS_FAR_DIST ? fDist * MISS_PER_DIST
                                                       : MISS_FAR) +
                                MISS_LEAST) *
                               MISS_UNIT);
        float fHalf = dwMiss * 0.5f;
        m_vMiss.x = g_pcRandom->RandUpTo(dwMiss) - fHalf;
        m_vMiss.z = g_pcRandom->RandUpTo(dwMiss) - fHalf;
        m_vMiss.y = g_pcRandom->RandUpTo(dwMiss) - fHalf;
        m_dwMissTime = dwNow;
      }
    } else if (m_dwMissTime && dwNow - m_dwMissTime > MISS_FORGET)
      m_vMiss.Clear();

    if (fDist > MISS_FAR_DIST &&
        (fTime < AIM_TIME_PASSED || fTime > AIM_TIME_LEFT)) {
      pcPilot->SetOffset(m_vMiss.x, m_vMiss.y, m_vMiss.z);
    } else {
      if (m_sShot.GetResult() != SShotPrediction::SHOT_NONE) {
        CVector vAim = m_sShot.GetPos();
        vAim.x += m_vMiss.x;
        vAim.y += m_vMiss.y;
        vAim.z += m_vMiss.z;
        pcPreyGfx->ToLocalPos(&vAim.x, &vAim.y, &vAim.z);
        pcPilot->SetOffset(vAim.x, vAim.y, vAim.z);
        float fAngle =
            (float)acos(vDir.Dot((CVector&)pcGfx->m_cNode.m_cFrame.m_vDir));
#if AOA_VERSION >= AOA_2_9_2
        // GUESS: something here takes about 40 temporaries and leaves no code
        // (the order of the sums above shows it), like the logs that other
        // files of this build have switched off. The text is ours.
        if (false)
          g_cLog.Printf(
              "Aim dist[%.2f] time[%.2f] closing[%.2f] angle[%.2f] "
              "at[%.2f,%.2f,%.2f] miss[%.2f,%.2f,%.2f] speed[%.2f]",
              fDist, fTime, fClosing, fAngle, vAim.x, vAim.y, vAim.z, m_vMiss.x,
              m_vMiss.y, m_vMiss.z, fSpeed);
#endif
        float fNear = (NEAR_DIST - fDist) * (1.0f / NEAR_DIST);
        if (fNear < 0.0f) fNear = 0.0f;
        if (fAngle < fNear * NEAR_ANGLE + (FAR_ANGLE - fNear * FAR_ANGLE)) {
          pcShip->m_sState.m_dwControls |= CONTROL_FIRE;
          pcShip->m_bSequentialFire = true;
          CGunSystemData* pcGun;
          for (pcGun = (CGunSystemData*)pcShip->GetSceneObj()->Get(ceSystemGun);
               pcGun;
               pcGun = (CGunSystemData*)pcShip->GetSceneObj()->GetNext()) {
            pcGun->SetRate(pcGun->m_fMaxChargePerSec / pcGun->m_fMaxCharge);
            if (!pcGun->IsTriggered()) pcGun->SetTriggered(true);
          }
        } else
          pcShip->m_sState.m_dwControls &= ~CONTROL_FIRE;
      } else {
        pcPilot->SetOffset(m_vMiss.x, m_vMiss.y, m_vMiss.z);
        pcShip->m_sState.m_dwControls &= ~CONTROL_FIRE;
      }
    }
#if AOA_VERSION >= AOA_2_9_2
  } else {
    m_pcPrey = AquireHostileTarget();
#endif
  }
  m_dwThinkTime = dwNow;
}

// FUNCTION: AOA_2_8_2 0x4E47C0
// FUNCTION: AOA_2_9_2 0x4E3210
// ?SetPrey@CFighterAI@@QAEXPAVCGameShip@@@Z
void CFighterAI::SetPrey(CGameShip* pcPrey) {
  if (m_pcPrey != pcPrey) {
    m_cPath.Clear();
    m_pcPrey = pcPrey;
  }
}

// When its own ship is hit it may give up what it was doing. Nothing calls this
// or acts on the mode. log text: "OnObjDamaged"
// FUNCTION: AOA_2_8_2 0x4E47F0
// FUNCTION: AOA_2_9_2 0x4E3240
// ?OnUnusedEvent@CFighterAI@@UAEXK@Z
void CFighterAI::OnUnusedEvent(DWORD dwUnused) {
  if ((CGameShip*)dwUnused != m_pcObjControlling) return;
  switch (m_cMode) {
    case FIGHTER_ATTACK:
      if ((DWORD)g_pcRandom->RandRange(0, FULL_PERCENT) > m_dwStayAttacking)
        m_cMode = FIGHTER_DODGE;
      break;
    case FIGHTER_CHASE:
      if ((DWORD)g_pcRandom->RandRange(0, FULL_PERCENT) > m_dwStayChasing)
        m_cMode = FIGHTER_DODGE;
      break;
    case FIGHTER_RETREAT:
      if ((DWORD)g_pcRandom->RandRange(0, FULL_PERCENT) > m_dwStayRetreating)
        m_cMode = FIGHTER_DODGE;
      break;
    case FIGHTER_DODGE:
      break;
    default:
      g_cLog.Printf("Unhandled case in OnObjDamaged");
  }
}

#endif

// only in 2.9.2 at a place of their own
// FUNCTION: AOA_2_9_2 0x4E2AE0
// ??1CGfxLinePath@@UAE@XZ
// SYNTHETIC: AOA_2_9_2 0x4E2B10
// ??_GCGfxLinePath@@UAEPAXI@Z
