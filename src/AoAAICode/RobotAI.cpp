// What flies a computer player's ship (0x4E6420-0x4E6DA0; the original file
// name is unknown, directory D:\dv\aoa\src\AoAAICode).

// the headers below need these first
#include "Str.hpp"
#include "WinTypes.hpp"

#include <math.h>
#include "GunSystemData.hpp"
#include "ObjectAI.hpp"
#include "Random.hpp"
#include "TerrainNames.hpp"
#include "Timer.hpp"

extern CTimer* g_pcTime;     // 0x5E350C
extern CRandom* g_pcRandom;  // 0x5E34EC

#define MAX_HOME_DIST 40000.0f  // farther away than that a robot turns back
#define ROBOT_FIRE_DIST 10000u
// from GetThreat, a greater one makes the robot dodge
#define ROBOT_DODGE_THREAT 65
#define ROBOT_RATE_PART 0.5f  // of the fastest rate that its guns can keep up
#define JINK_TURN_PART 0.33333334f  // of the ship's turn rates
#define JINK_ROLL_PART 0.25f

// FUNCTION: AOA_2_8_0 0x4E6420
// ??0CRobotAI@@QAE@XZ
// FUNCTION: AOA_2_8_0 0x4E6480
// ??1CRobotAI@@UAE@XZ
// SYNTHETIC: AOA_2_8_0 0x4E6460
// ??_GCRobotAI@@UAEPAXI@Z
CRobotAI::CRobotAI() {
  m_iThreat = 0;
  m_dwModeTime = 0u;
  m_dwDodgeTime = 0u;
  m_fHomeDist = 0;
  m_pcAssigned = NULL;
  m_bNew = true;
}

// FUNCTION: AOA_2_8_0 0x4E6490
// ?DoTick@CRobotAI@@UAEXXZ
void CRobotAI::DoTick() {
  if (m_bNew && m_pcObjControlling) {
    m_bNew = false;
    m_fMaxSpeed = m_pcObjControlling->m_sState.m_sLimits.m_usMaxSpeed;
    m_pcObjControlling->m_bSequentialFire = true;
  }
  if (!m_pcObjControlling) return;
  CObjectAI::DoTick();
  if (m_bRemove) return;
  float fX = m_pcObjControlling->m_sState.m_vPos.x;
  float fY = m_pcObjControlling->m_sState.m_vPos.y;
  float fZ = m_pcObjControlling->m_sState.m_vPos.z;
  m_fHomeDist = (float)sqrt((fX - m_vHome.x) * (fX - m_vHome.x) +
                            (fY - m_vHome.y) * (fY - m_vHome.y) +
                            (fZ - m_vHome.z) * (fZ - m_vHome.z));
  if (m_pcObjControlling->m_iDormant != SHIP_AWAKE) {
    m_pcObjControlling->m_sState.m_dwControls &= ~CONTROL_FORWARD;
    m_pcObjControlling->m_sState.m_dwControls &= ~CONTROL_BACK;
    m_pcObjControlling->m_sState.m_dwControls |= CONTROL_BRAKE;
    return;
  }
  if (!m_pcAssigned) {
    if (m_dwScanTime < g_pcTime->GetNow()) {
      m_dwScanTime = m_sParams.m_iMsToReacquire + g_pcTime->GetNow();
      AquireHostileTarget();
      m_pcObjControlling->m_pcTargetShip = (CPlayer*)m_pcTarget;
    }
  } else {
    m_pcObjControlling->m_pcTargetShip = m_pcAssigned;
    SetTarget(m_pcAssigned);
    m_iTargetDist =
        (int)m_pcAssigned->m_sState.DistanceTo(&m_pcObjControlling->m_sState);
  }
  if (!m_pcAssigned &&
      (!m_pcObjControlling->m_pcTargetShip || m_fHomeDist > MAX_HOME_DIST) &&
      m_sParams.m_cInitialMode != MODE_IDLE) {
    m_sParams.m_cInitialMode = MODE_GO_HOME;
    return;
  }
  if (m_sParams.m_cInitialMode == MODE_GO_HOME) {
    Jink();
    m_sParams.m_cInitialMode = MODE_JINK;
  }
  m_iThreat = GetThreat(GetPrey());
  if (GetPredictorAngleCos(GetPrey()) + AI_FACING_SLACK > 1.0 &&
      (DWORD)m_iTargetDist < ROBOT_FIRE_DIST)
    m_pcObjControlling->m_sState.m_dwControls |= CONTROL_FIRE;
  else
    m_pcObjControlling->m_sState.m_dwControls &= ~CONTROL_FIRE;
}

// FUNCTION: AOA_2_8_0 0x4E66A0
// ?TickJink@CRobotAI@@UAEXXZ
void CRobotAI::TickJink() {
  if (!m_pcObjControlling) return;
  m_pcObjControlling->m_sState.m_dwControls &= ~CONTROL_HOLD;
  DWORD dwNow = g_pcTime->GetNow();
  if (m_dwModeTime < dwNow) {
    m_sParams.m_cInitialMode = MODE_RETURN_FIRE;
    m_dwModeTime = m_sParams.m_iMsToNextJink + dwNow;
  }
}

// FUNCTION: AOA_2_8_0 0x4E66E0
// ?TickAttack@CRobotAI@@UAEXXZ
void CRobotAI::TickAttack() {
  if (!m_pcObjControlling->m_pcTargetShip) return;
  m_pcObjControlling->m_sState.m_sLimits.m_usMaxSpeed =
      (unsigned short)m_sParams.m_fTargetSpeed;
  m_pcObjControlling->m_sState.m_dwControls &= ~CONTROL_HOLD;
  if (m_dwModeTime < g_pcTime->GetNow()) {
    m_dwModeTime = m_sParams.m_iMsToReturnFire + g_pcTime->GetNow();
    if (m_iThreat > ROBOT_DODGE_THREAT) {
      m_dwDodgeTime = g_pcTime->GetNow() + m_sParams.m_iMsToDodge;
      Jink();
      m_sParams.m_cInitialMode = MODE_JINK;
      return;
    }
  }
  float fRange = 0.0f;
  CSceneObj* pcSystems = m_pcObjControlling->m_pcSceneObj;
  m_pcObjControlling->m_bSequentialFire = true;
  CGunSystemData* pcGun = (CGunSystemData*)pcSystems->Get(ceSystemGun);
  while (pcGun) {
    fRange += pcGun->m_usMuzzleSpeed;
    pcGun->SetRate(pcGun->m_fMaxChargePerSec / pcGun->m_fMaxCharge *
                   ROBOT_RATE_PART);
    pcGun = (CGunSystemData*)pcSystems->GetNext();
  }
  SAimPoint sPoint;
  sPoint.m_vPos.x = m_pcObjControlling->m_pcTargetShip->m_sState.m_vPos.x;
  sPoint.m_vPos.y = m_pcObjControlling->m_pcTargetShip->m_sState.m_vPos.y;
  sPoint.m_vPos.z = m_pcObjControlling->m_pcTargetShip->m_sState.m_vPos.z;
  sPoint.m_vVelocity.x =
      m_pcObjControlling->m_pcTargetShip->m_sState.m_vTargetVelocity.x;
  sPoint.m_vVelocity.y =
      m_pcObjControlling->m_pcTargetShip->m_sState.m_vTargetVelocity.y;
  sPoint.m_vVelocity.z =
      m_pcObjControlling->m_pcTargetShip->m_sState.m_vTargetVelocity.z;
  TurnTo(&sPoint, 1.0f, fRange * AI_SPEED_PART);
  SetEngine();
}

// FUNCTION: AOA_2_8_0 0x4E68B0
// ?TickIdle@CRobotAI@@UAEXXZ
void CRobotAI::TickIdle() {
  m_pcObjControlling->m_sState.m_dwControls |= CONTROL_BRAKE;
  m_pcObjControlling->m_sState.SetTargetVelocity(0, 0, 0);
  m_pcObjControlling->m_sState.StopTurn();
  m_pcObjControlling->m_sState.m_dwControls = 0u;
  m_dwModeTime = 0u;
  m_dwDodgeTime = 0u;
  m_dwScanTime = 0u;
  m_pcObjControlling->m_sState.m_sLimits.m_usMaxSpeed =
      (unsigned short)m_fMaxSpeed;
  if (m_pcObjControlling->m_pcTargetShip)
    m_sParams.m_cInitialMode = MODE_ATTACK;
}

// FUNCTION: AOA_2_8_0 0x4E6940
// ?TickReturnFire@CRobotAI@@UAEXXZ
void CRobotAI::TickReturnFire() {
  if (m_dwModeTime < g_pcTime->GetNow()) {
    Jink();
    m_dwModeTime = g_pcTime->GetNow() + m_sParams.m_iMsToNextJink;
    m_sParams.m_cInitialMode = MODE_JINK;
    return;
  }
  m_pcObjControlling->m_sState.StopTurn();
  m_pcObjControlling->m_sState.m_dwControls = 0u;
  DWORD dwNow = g_pcTime->GetNow();
  if (m_dwDodgeTime < dwNow) {
    m_sParams.m_cInitialMode = MODE_ATTACK;
    m_dwModeTime = m_sParams.m_iMsToReturnFire + dwNow;
    SetEngine();
  }
}

// FUNCTION: AOA_2_8_0 0x4E6A20
// ?TickGoHome@CRobotAI@@UAEXXZ
void CRobotAI::TickGoHome() {
  SAimPoint sPoint;
  sPoint.m_vPos.x = m_vHome.x;
  sPoint.m_vPos.y = m_vHome.y;
  sPoint.m_vPos.z = m_vHome.z;
  sPoint.m_vVelocity.x = 0;
  sPoint.m_vVelocity.y = 0;
  sPoint.m_vVelocity.z = 0;
  TurnTo(&sPoint, 1.0f, m_fCruiseSpeed * AI_SPEED_PART);
  m_pcObjControlling->m_sState.m_dwControls |= CONTROL_HOLD;
  m_pcObjControlling->m_sState.m_dwControls &= ~CONTROL_FIRE;
  m_pcObjControlling->m_sState.m_dwControls |= CONTROL_FORWARD;
  m_pcObjControlling->m_sState.m_dwControls &= ~CONTROL_BACK;
  m_pcObjControlling->m_sState.m_sLimits.m_usMaxSpeed =
      (unsigned short)m_sParams.m_fWaypointSpeed;
  if (m_fHomeDist < m_fWaypointRange) {
    m_pcObjControlling->m_sState.m_dwControls &= ~CONTROL_FORWARD;
    m_pcObjControlling->m_sState.m_dwControls |= CONTROL_BRAKE;
    m_sParams.m_cInitialMode = MODE_IDLE;
  }
}

// A random roll rate.
static inline int RandRoll(CRandom* pcRandom, CGameShip* pcShip) {
  int iMin = -pcShip->m_sState.m_sLimits.m_usMaxRollRate;
  return pcRandom->RandRange(iMin, pcShip->m_sState.m_sLimits.m_usMaxRollRate);
}

// FUNCTION: AOA_2_8_0 0x4E6B10
// ?Jink@CRobotAI@@QAEXXZ
void CRobotAI::Jink() {
  m_dwModeTime = g_pcTime->GetNow() + m_sParams.m_iMsToNextJink;
  int iX = g_pcRandom->RandRange(
      -m_pcObjControlling->m_sState.m_sLimits.m_usMaxYawRate,
      m_pcObjControlling->m_sState.m_sLimits.m_usMaxYawRate);
  int iMinY = -m_pcObjControlling->m_sState.m_sLimits.m_usMaxPitchRate;
  int iY = g_pcRandom->RandRange(
      iMinY, m_pcObjControlling->m_sState.m_sLimits.m_usMaxPitchRate);
  int iZ = RandRoll(g_pcRandom, m_pcObjControlling);
  m_pcObjControlling->m_sState.SetTargetTurn(
      iX * JINK_TURN_PART, iY * JINK_TURN_PART, iZ * JINK_ROLL_PART);
  m_pcObjControlling->m_sState.m_dwControls |=
      g_pcRandom->RandBit() ? CONTROL_FORWARD : CONTROL_BACK;
}
