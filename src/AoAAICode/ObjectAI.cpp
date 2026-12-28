// What flies a ship by a script (0x4E5260-0x4E6413, original directory
// D:\dv\aoa\src\AoAAICode).

// the headers below need these first
#if AOA_VERSION >= AOA_2_8_2
#include <new>  // its operator delete throws nothing
#endif
#include <math.h>
#include "LogFile.hpp"
#include "Str.hpp"
#include "WinTypes.hpp"

#include "AIScript.hpp"
#include "GfxObj.hpp"
#include "Params.hpp"
#include "ShotPredictor.hpp"
#include "TerrainNames.hpp"
#include "Timer.hpp"

extern CTimer* g_pcTime;      // 0x5E350C
extern CAOAWorld* g_pcWorld;  // 0x5E34F4

// Where the target will be is worked out as on a screen this far ahead
#define AIM_SCALE 500.0f
#define AIM_UNIT 0.002f
// how hard to turn for the sine of the angle that is left
#define AIM_TURN_GAIN 6.0f

#define THREAT_ENEMY 50  // what a ship counts at first, friends as much below 0
#define MAX_THREAT 100
// more for a ship that points at this one, twice that while it fires
#define THREAT_FACING 15.0f
#define INTERCEPT_DIST 100.0f
#if AOA_VERSION >= AOA_2_9_2
#define MAX_HOSTILE_RANGE 100000.0f  // a target may be this far away
#endif
#define PREDICT_SHOT_SPEED 4600.0f

// how much a ship that faces this one counts, when it fires or not
#define FIRING_WEIGHT 2.0f
#define NOT_FIRING_WEIGHT 1.0f

// FUNCTION: AOA_2_8_0 0x4E5260
// ?Reset@SAIParams@@QAEXXZ
void SAIParams::Reset() { Clear(); }

// FUNCTION: AOA_2_8_0 0x4E52C0
// ??0CObjectAI@@QAE@XZ
CObjectAI::CObjectAI() {
  m_bUnusedB = false;
  m_pcNext = NULL;
  m_pcScript = NULL;
  m_pcObjControlling = NULL;
  m_bRemove = false;
  m_bUnusedA = false;
  m_dwScanTime = 0u;
  m_dwUnusedA = 0u;
  m_dwUnusedB = 0u;
  m_dwUnusedC = 0u;
  m_pcTarget = NULL;
  m_fECMRatio = 0;
  m_fAccuracy = 0;
  m_dwUnusedE = 0u;
  m_dwUnusedF = 0u;
  m_iTargetDist = 0;
  m_fECMEffect = g_pcWorld->m_fECMEffectiveness / PERCENT_PER_WHOLE;
  m_fBreakEvenDist = g_pcWorld->m_fAIBreakEvenDist;
  m_fFastSpeed = g_pcWorld->m_fAIFastSpeed;
  m_fFastFactor = g_pcWorld->m_fAIFastFactor;
  m_fMaxAccuracy = 1.0f;
  strcpy(m_szName, "---");
  m_iUnused = 0;
  g_pcWorld->GetParams()->GetValue("DISTANCETOWAYPOINTENGINEHAPPY",
                                   &m_fWaypointRange);
  m_pcPredictor = new CShotPredictor;
  m_bUnusedB = false;
  m_bUnusedC = true;
  m_bOnTarget = false;
  m_pcSystem = NULL;
  m_vHome.x = 0;
  m_vHome.y = 0;
  m_vHome.z = 0;
  m_fHomeDist = 0;
  m_vWaypoint.x = 0;
  m_vWaypoint.y = 0;
  m_vWaypoint.z = 0;
  m_fCruiseSpeed = 0;
  m_vGuess.x = 0;
  m_vGuess.y = 0;
  m_vGuess.z = 0;
#if AOA_VERSION < AOA_2_9_2
  m_pcPilot = NULL;
#endif
  m_dwWait = 0u;
  m_fInterceptUnused = 0;
  m_pcTargeting = NULL;
  m_dwTeam = 0u;
}

// SYNTHETIC: AOA_2_8_0 0x4E5500
// ??_GCObjectAI@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x4E5520
// ??1CObjectAI@@UAE@XZ
CObjectAI::~CObjectAI() {
  SAFE_DELETE(m_pcScript);
  SAFE_DELETE(m_pcPredictor);
#if AOA_VERSION < AOA_2_9_2
  DeletePilot();
#endif
  SAFE_DELETE(m_pcTargeting);
}

// FUNCTION: AOA_2_8_0 0x4E5600
// ?DoTick@CObjectAI@@UAEXXZ
void CObjectAI::DoTick() {
#if AOA_VERSION >= AOA_2_9_2
  if (!m_pcObjControlling || !m_pcObjControlling->m_bEnabled) return;
#else
  if (!m_pcObjControlling) return;
#endif
  UpdateTeam();
  if (m_pcTargeting) m_pcTargeting->Update(g_pcTime->m_dwNow);
  if (m_pcTarget) {
    // how well the target shows on the scanner
    float fRatio = g_pcWorld->GetECMShift(
        m_pcObjControlling->m_sState.DistanceTo(&m_pcTarget->m_sState),
        m_pcObjControlling->GetECCM(), m_pcTarget->GetECM(), m_fBreakEvenDist,
        -1.0f);
    m_fECMRatio = fRatio;
    float fMax = m_fMaxAccuracy;
    m_fAccuracy = fMax;
    if (fRatio < 0) m_fAccuracy = fRatio * m_fECMEffect + fMax;
    if (m_pcTarget->m_sState.m_fSpeed > m_fFastSpeed)
      m_fAccuracy *= m_fFastFactor * m_pcTarget->m_sState.m_fSpeed;
    if (m_fAccuracy < 0) m_fAccuracy = 0;
    if (m_fAccuracy > m_fMaxAccuracy) m_fAccuracy = m_fMaxAccuracy;
  }
  switch (m_sParams.m_cInitialMode) {
    case MODE_JINK:
      TickJink();
      break;
    case MODE_RETURN_FIRE:
      TickReturnFire();
      break;
    case MODE_ATTACK:
      TickAttack();
      break;
    case MODE_WAYPOINT:
      TickWaypoint();
      break;
    case MODE_GO_HOME:
      TickGoHome();
      break;
    case MODE_IDLE:
      TickIdle();
      break;
    case MODE_INTERCEPT:
      TickIntercept();
      break;
    case MODE_WAIT:
      TickWait();
      break;
    default:
      g_cLog.Printf("WARNING CPlayerAI::DoTick() bad AI mode[%d]",
                    m_sParams.m_cInitialMode);
  }
}

// FUNCTION: AOA_2_8_0 0x4E57B0
// ?InitInterceptAI@CObjectAI@@QAEXPAVCGameShip@@@Z
#if AOA_VERSION >= AOA_2_9_2
// FUNCTION: AOA_2_9_2 0x4E4E80
// ?InitInterceptAI@CObjectAI@@QAEXPAVCGameShip@@M@Z
void CObjectAI::InitInterceptAI(CGameShip* pcTarget, float fRange) {
  if (!m_pcObjControlling) return;
  CAutoPilot* pcPilot = m_pcObjControlling->GetAutoPilot();
  pcPilot->SetTarget(pcTarget);
  pcPilot->SetRange(fRange);
  m_sParams.m_cInitialMode = MODE_INTERCEPT;
}
#else
void CObjectAI::InitInterceptAI(CGameShip* pcTarget) {
  if (!m_pcPilot) m_pcPilot = new CAutoPilot;
  m_pcPilot->SetTarget(pcTarget);
}
#endif

// FUNCTION: AOA_2_8_0 0x4E5830
// ?InitInterceptAI@CObjectAI@@QAEXMKMPBUSAIWaypoint@@@Z
void CObjectAI::InitInterceptAI(float fSpeed, DWORD dwDelay,
                                float fInterceptUnused,
                                const SAIWaypoint* psWaypoint) {
#if AOA_VERSION >= AOA_2_9_2
  if (!m_pcObjControlling) return;
  CAutoPilot* pcPilot = m_pcObjControlling->GetAutoPilot();
  pcPilot->SetSpeed(fSpeed);
  pcPilot->SetPos(m_sIntercept.m_fX, m_sIntercept.m_fY, m_sIntercept.m_fZ);
#else
  if (!m_pcPilot) m_pcPilot = new CAutoPilot;
  m_pcPilot->SetSpeed(fSpeed);
  m_pcPilot->SetPos(m_sIntercept.m_fX, m_sIntercept.m_fY, m_sIntercept.m_fZ);
#endif
  m_dwWait = dwDelay;
  m_fInterceptUnused = fInterceptUnused;
  m_sParams.m_cInitialMode = MODE_INTERCEPT;
  m_sIntercept = *psWaypoint;
  g_cLog.Printf("CObjectAI::InitInterceptAI %f %f %f [%s]", m_sIntercept.m_fX,
                m_sIntercept.m_fY, m_sIntercept.m_fZ,
                m_sIntercept.m_cName.Str());
}

// FUNCTION: AOA_2_8_0 0x4E5950
// ?Start@CObjectAI@@QAEPAVCTargetingAI@@XZ
CTargetingAI* CObjectAI::Start() {
  if (m_pcTargeting) return m_pcTargeting;
  m_pcTargeting = new CTargetingAI;
  UpdateTeam();
  if (m_pcObjControlling)
    m_pcTargeting->SetGfxObj(m_pcObjControlling->m_pcGfxObj);
  return m_pcTargeting;
}

// FUNCTION: AOA_2_8_0 0x4E59E0
// ?SetObjectControlling@CObjectAI@@UAEXPAVCGameShip@@@Z
void CObjectAI::SetObjectControlling(CGameShip* pcShip) {
#if AOA_VERSION >= AOA_2_9_2
  // the old ship is left without a pilot
  if (m_pcObjControlling && m_pcObjControlling->m_pcAI == this)
    m_pcObjControlling->m_pcAI = NULL;
#endif
  m_pcObjControlling = pcShip;
  UpdateTeam();
}

// FUNCTION: AOA_2_8_0 0x4E59F0
// ?UpdateTeam@CObjectAI@@UAE_NXZ
bool CObjectAI::UpdateTeam() {
  if (!m_pcObjControlling || !m_pcObjControlling->m_pcTeam) return false;
  DWORD dwTeam = m_pcObjControlling->m_pcTeam->m_dwTag;
  if (dwTeam == m_dwTeam) return false;
  if (m_pcTargeting) {
    m_pcTargeting->RemoveTeam(m_dwTeam);
    m_pcTargeting->AddTeam(dwTeam);
  }
  m_dwTeam = dwTeam;
  return true;
}

// FUNCTION: AOA_2_8_0 0x4E5A40
// ?SetGuess@CObjectAI@@QAEXMMM@Z
void CObjectAI::SetGuess(float fX, float fY, float fZ) {
  m_vGuess.x = fX;
  m_vGuess.y = fY;
  m_vGuess.z = fZ;
}

// FUNCTION: AOA_2_8_0 0x4E5A70
// ?SetName@CObjectAI@@QAEXPBD@Z
void CObjectAI::SetName(const char* pcName) { strcpy(m_szName, pcName); }

// FUNCTION: AOA_2_8_0 0x4E5AA0
// ?GetThreat@CObjectAI@@QAEHPAVCGameShip@@@Z
int CObjectAI::GetThreat(CGameShip* pcShip) {
  if (!pcShip) return 0;
  if (!m_pcObjControlling) return 0;
  int iThreat = pcShip->m_pcTeam != m_pcObjControlling->m_pcTeam
                    ? THREAT_ENEMY
                    : -THREAT_ENEMY;
  float fWeight = FIRING_WEIGHT;
  if (!(pcShip->m_sState.m_dwControls & CONTROL_FIRE))
    fWeight = NOT_FIRING_WEIGHT;
  if (GetAimAtMeCos(pcShip) + AI_FACING_SLACK > 1.0)
    iThreat += (int)(fWeight * THREAT_FACING);
  if (iThreat > MAX_THREAT)
    iThreat = MAX_THREAT;
  else if (iThreat < -MAX_THREAT)
    iThreat = -MAX_THREAT;
  return iThreat;
}

// FUNCTION: AOA_2_8_0 0x4E5B60
// ?TurnTo@CObjectAI@@QAEXPBUSAimPoint@@MM@Z
void CObjectAI::TurnTo(const SAimPoint* psPoint, float fRate, float fSpeed) {
  if (!psPoint) return;
  if (!m_pcObjControlling) return;
  SShipState& rsState = m_pcObjControlling->m_sState;
  float fDZ = psPoint->GetPosZ() - rsState.m_vPos.z;
  float fDY = psPoint->m_vPos.y - rsState.m_vPos.y;
  float fDX = psPoint->m_vPos.x - rsState.m_vPos.x;
  float fAhead = fDX * rsState.m_aafAxis[0][2] + fDY * rsState.m_aafAxis[1][2] +
                 fDZ * rsState.m_aafAxis[2][2];
  float fVZ = psPoint->m_vVelocity.z - rsState.m_vVelocity.z;
  float fVY = psPoint->m_vVelocity.y - rsState.m_vVelocity.y;
  float fVX = psPoint->m_vVelocity.x - rsState.m_vVelocity.x;
  float fTime = fAhead / (fSpeed - ((fVX * rsState.m_aafAxis[0][2] +
                                     fVY * rsState.m_aafAxis[1][2]) +
                                    fVZ * rsState.m_aafAxis[2][2]));
  float fX = (((fVY * rsState.m_aafAxis[1][0] + fVZ * rsState.m_aafAxis[2][0]) +
               fVX * rsState.m_aafAxis[0][0]) *
                  fTime +
              ((fDX * rsState.m_aafAxis[0][0] + fDY * rsState.m_aafAxis[1][0]) +
               fDZ * rsState.m_aafAxis[2][0])) *
             AIM_SCALE / fAhead;
  float fY =
      ((-((fVY * rsState.m_aafAxis[1][1] + fVZ * rsState.m_aafAxis[2][1]) +
          fVX * rsState.m_aafAxis[0][1])) *
           fTime +
       (-((fDY * rsState.m_aafAxis[1][1] + fDZ * rsState.m_aafAxis[2][1]) +
          fDX * rsState.m_aafAxis[0][1]))) *
      AIM_SCALE / fAhead;
  float fTurnX = (float)fabs(sin(atan2(fX, fAhead))) * AIM_TURN_GAIN;
  float fTurnY = (float)fabs(sin(atan2(fY, fAhead))) * AIM_TURN_GAIN;
  float fAim = m_sParams.m_fPredictorOpenFire * AIM_SCALE;
  if (fAhead < 0) {
    // behind the ship: turn round as fast as possible (a ship has no powerup
    // type of its own, here it says that it is turning round)
    if (rsState.m_dwTurretStatus == 0u) {
      rsState.m_dwTurretStatus = 1u;
      rsState.StopTurning();
    }
    fX = -fX;
    fY = -fY;
    fTurnX = 1.0f;
    fTurnY = 1.0f;
  } else {
    rsState.m_dwTurretStatus = 0u;
    if (fabs(fX * AIM_UNIT) < fAim && fabs(fY * AIM_UNIT) < fAim)
      m_bOnTarget = true;
    else
      m_bOnTarget = false;
  }
  rsState.m_dwControlsDisabledUntil = 0u;
  fTurnX *= fRate;
  fTurnY *= fRate;
  if (fX < 0)
    rsState.m_fTargetYaw = -(rsState.m_sLimits.m_usMaxYawRate * fTurnX);
  else
    rsState.m_fTargetYaw = rsState.m_sLimits.m_usMaxYawRate * fTurnX;
  if (fY < 0)
    rsState.m_fTargetPitch = rsState.m_sLimits.m_usMaxPitchRate * fTurnY;
  else
    rsState.m_fTargetPitch = -(rsState.m_sLimits.m_usMaxPitchRate * fTurnY);
}

// FUNCTION: AOA_2_8_0 0x4E5E40
// ?AquireHostileTarget@CObjectAI@@QAEPAVCGameShip@@XZ
CGameShip* CObjectAI::AquireHostileTarget() {
#if AOA_VERSION >= AOA_2_8_2
  if (!m_pcObjControlling) return NULL;
#endif
  float fDist;
  // where it looks from: the turret or the ship
  float fX, fY, fZ;
  if (m_pcSystem) {
    CGfxObj* pcGfx = GetGfxLink(m_pcSystem);
    if (!pcGfx) {
      g_cLog.Printf("WARNING ::AquireHostileTarget GetGfxLink returned NULL");
      m_pcTarget = NULL;
      return NULL;
    }
    fX = pcGfx->GetWorldPos()->x;
    fY = pcGfx->GetWorldPos()->y;
    fZ = pcGfx->GetWorldPos()->z;
  } else {
    fX = m_pcObjControlling->GetState()->m_vPos.x;
    fY = m_pcObjControlling->GetState()->m_vPos.y;
    fZ = m_pcObjControlling->GetState()->m_vPos.z;
  }
  // the nearest player of another team in range
#if AOA_VERSION >= AOA_2_9_2
  float fBest = MAX_HOSTILE_RANGE * MAX_HOSTILE_RANGE;
#else
  float fBest = m_sParams.m_fMaxAcquireRangeSq;
#endif
  m_pcTarget = NULL;
  m_iTargetDist = 0;
  int i;
  for (i = 0; i < g_pcWorld->GetSelfCount(); i++) {
    CGameShip* pcShip = &g_pcWorld->m_acSelf[i];
    if (pcShip->m_bActive &&
        pcShip->GetTeam() != m_pcObjControlling->GetTeam() &&
        !pcShip->IsChaseTarget()) {
      float fDZ = pcShip->GetState()->m_vPos.z - fZ;
      float fDY = pcShip->GetState()->m_vPos.y - fY;
      float fDX = pcShip->GetState()->m_vPos.x - fX;
      fDist = fDX * fDX + fDY * fDY + fDZ * fDZ;
      if (fDist < fBest) {
        fBest = fDist;
        m_iTargetDist = (int)sqrt(fDist);
        m_pcTarget = pcShip;
      }
    }
  }
  // or a nearer ship that the computer may attack
  for (i = 0; i < g_pcWorld->GetShipCount(); i++) {
    CGameShip* pcShip = g_pcWorld->GetShip(i);
    if (pcShip->m_bActive &&
        pcShip->GetTeam() != m_pcObjControlling->GetTeam() &&
        !pcShip->IsChaseTarget() && pcShip->m_bAITarget) {
      float fDZ = pcShip->GetState()->m_vPos.z - fZ;
      float fDY = pcShip->GetState()->m_vPos.y - fY;
      float fDX = pcShip->GetState()->m_vPos.x - fX;
      fDist = fDX * fDX + fDY * fDY + fDZ * fDZ;
      if (fDist < fBest) {
        fBest = fDist;
        m_iTargetDist = (int)sqrt(fDist);
        m_pcTarget = pcShip;
      }
    }
  }
  return m_pcTarget;
}

// FUNCTION: AOA_2_8_0 0x4E6060
// ?ProcessEvent@CObjectAI@@UAE_NPAUSAIEvent@@@Z
bool CObjectAI::ProcessEvent(SAIEvent* psEvent) {
  if (m_pcScript) return m_pcScript->ProcessEvent(psEvent);
  return true;
}

// FUNCTION: AOA_2_8_0 0x4E6080
// ?TickWaypoint@CObjectAI@@UAEXXZ
void CObjectAI::TickWaypoint() {
  float fX = m_pcObjControlling->m_sState.m_vPos.x;
  float fY = m_pcObjControlling->m_sState.m_vPos.y;
  float fZ = m_pcObjControlling->m_sState.m_vPos.z;
  if ((float)sqrt((fX - m_vWaypoint.x) * (fX - m_vWaypoint.x) +
                  (fY - m_vWaypoint.y) * (fY - m_vWaypoint.y) +
                  (fZ - m_vWaypoint.z) * (fZ - m_vWaypoint.z)) <
      m_fWaypointRange) {
    m_sParams.m_cInitialMode = MODE_IDLE;
    m_pcObjControlling->m_sState.m_dwControls &= ~CONTROL_FORWARD;
    m_pcObjControlling->m_sState.m_dwControls |= CONTROL_BRAKE;
  }
  SAimPoint sPoint;
  sPoint.m_vPos = m_vWaypoint;
  sPoint.m_vVelocity.x = 0;
  sPoint.m_vVelocity.y = 0;
  sPoint.m_vVelocity.z = 0;
  TurnTo(&sPoint, 1.0f, m_fCruiseSpeed * AI_SPEED_PART);
  m_pcObjControlling->m_sState.m_dwControls |= CONTROL_HOLD;
  m_pcObjControlling->m_sState.m_dwControls &= ~CONTROL_FIRE;
  m_pcObjControlling->m_sState.m_sLimits.m_usMaxSpeed =
      (unsigned short)m_sParams.m_fWaypointSpeed;
  m_pcObjControlling->m_sState.m_dwControls |= CONTROL_FORWARD;
}

// Deletes the autopilot, which ends the flight on it.
inline void CObjectAI::DeletePilot() { SAFE_DELETE(m_pcPilot); }

// FUNCTION: AOA_2_8_0 0x4E61A0
// ?TickIntercept@CObjectAI@@UAEXXZ
void CObjectAI::TickIntercept() {
#if AOA_VERSION >= AOA_2_9_2
  if (!m_pcObjControlling) {
    m_sParams.m_cInitialMode = MODE_IDLE;
    return;
  }
  m_pcObjControlling->GetAutoPilot()->SetActive(true, NULL);
  if (m_pcObjControlling->GetAutoPilot()->HasArrived(INTERCEPT_DIST)) {
    m_dwWaitTime = g_pcTime->m_dwNow;
    m_sParams.m_cInitialMode = MODE_WAIT;
  }
#else
  if (m_pcPilot && m_pcObjControlling) {
    m_pcPilot->Update(m_pcObjControlling);
    if (m_pcPilot->HasArrived(INTERCEPT_DIST)) {
      g_cLog.Printf("Intercept Achieved");
      m_dwWaitTime = g_pcTime->m_dwNow;
      m_sParams.m_cInitialMode = MODE_WAIT;
    }
    return;
  }
  DeletePilot();
  m_sParams.m_cInitialMode = MODE_IDLE;
#endif
}

// FUNCTION: AOA_2_8_0 0x4E6220
// ?TickWait@CObjectAI@@UAEXXZ
void CObjectAI::TickWait() {
  DWORD dwNow = g_pcTime->m_dwNow;
  DWORD dwGone = dwNow - m_dwWaitTime;
  m_dwWaitTime = dwNow;
  if (dwGone < m_dwWait) {
    m_dwWait -= dwGone;
    return;
  }
  m_sParams.m_cInitialMode = MODE_IDLE;
  DeletePilot();
}

// FUNCTION: AOA_2_8_0 0x4E6280
// ?GetPredictorAngleCos@CObjectAI@@QAEMPAVCGameShip@@@Z
float CObjectAI::GetPredictorAngleCos(CGameShip* pcShip) {
  if (!m_pcObjControlling) return 0.0f;
  if (!m_pcObjControlling->m_pcGfxObj) return 0.0f;
  if (!pcShip) return 0.0f;
  return GetPredictorAngleCos(m_pcObjControlling->m_pcGfxObj,
                              pcShip->m_pcGfxObj);
}

// The dot product with the first vector passed by value
static inline float DotByValue(D3DVECTOR vA, const D3DVECTOR& rvB) {
  return (float)(vA.y * rvB.y) + vA.x * rvB.x + vA.z * rvB.z;
}

// FUNCTION: AOA_2_8_0 0x4E62D0
// ?GetPredictorAngleCos@CObjectAI@@QAEMPAVCGfxItemBase@@0@Z
float CObjectAI::GetPredictorAngleCos(CGfxItemBase* pcSelf,
                                      CGfxItemBase* pcTgt) {
  if (!m_pcPredictor) {
    g_cLog.Printf("WARNING CObjectAI::GetPredictorAngleCos m_pcPredictor null");
    return 0.0f;
  }
  SShotPrediction sShot;
  m_pcPredictor->Predict(&sShot, pcSelf, pcTgt, PREDICT_SHOT_SPEED);
  if (sShot.GetResult() != SShotPrediction::SHOT_NEAR &&
      sShot.GetResult() != SShotPrediction::SHOT_INRANGE)
    return 0.0f;
  CVector vTo;
  vTo.SetDiff(sShot.GetPos(), pcSelf->GetPos());
  CVector vDir((CVector&)pcSelf->m_cNode.m_cFrame.m_vDir);
  return DotByValue(vTo, vDir) / (vDir.GetLength() * vTo.GetLength());
}
