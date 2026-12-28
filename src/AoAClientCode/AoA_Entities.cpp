// CGameShip, a ship in the game's tables, and CPlayer, a ship of the local
// player. The obj sits between AoA_DispMgr.cpp and AoA_Notify.cpp; no __FILE__
// survives. The log strings call the classes CObject and CPlayer.

// the headers below need these first
#if AOA_VERSION >= AOA_2_8_2
#include <new>  // its operator delete throws nothing
#endif
#include "Str.hpp"
#include "Timer.hpp"
#include "WinTypes.hpp"

#include <math.h>
#include "AoAGame.h"
#include "TerrainNames.hpp"

#include "AOAStationDlg.h"
#include "GfxObj.hpp"
#include "ResMgr.hpp"
#include "ZoneHandler.hpp"
#pragma hdrstop
#include "AoAScene.h"
#include "AoA_DispMgr.hpp"
#include "AoA_Gunshot.hpp"
#include "AutoPilot.hpp"
#include "ClientComm.h"
#include "GfxItemBase.hpp"
#include "GunSystemData.hpp"
#include "MissileSystemData.hpp"
#include "Random.hpp"
#if AOA_VERSION >= AOA_2_9_2
#include "PlayerCharacter.hpp"
#endif

#if AOA_VERSION >= AOA_2_9_2
#define AUTOPILOT_IS_ON m_pcAutoPilot
#else
#define AUTOPILOT_IS_ON m_pcAutoPilot && m_pcAutoPilot->m_bOn
#endif
#define SAFE_ZONE_SHIELD_SCALE_I 6
#if AOA_VERSION >= AOA_2_9_2
#define LEVEL_OF_ALL NULL, NULL
#else
#define LEVEL_OF_ALL
#endif
#define SAFE_ZONE_SHIELD_SCALE 6.0f  // shields recharge so much faster there
// loaded torpedoes cost the ship acceleration: each a tenth, but
// the first three 0.3, 0.2 and 0.1
#define HEAVY_TORPEDOES 3
#define TORPEDO_ACCEL_PART 0.1f
#define MISSILE_SHAKE_STRENGTH 0.3f
#define MISSILE_SHAKE_RATE 1.0f
#define MISSILE_SHAKE_DECAY 0.5f
// ECM is the root of the system's energy by this; a range costs the square
#define ECM_ROOT_DIVISOR 5.0f
#define ECCM_ENERGY_PER_RANGE_SQ 25.0f
#define RETRY_IDS_KEPT 30u

extern CTimer* g_pcTime;     // 0x5E350C
extern CResMgr g_cResMgr;    // 0x5E4200
extern CRandom* g_pcRandom;  // 0x5E34EC
extern int g_iVersionMajor;  // 0x5D16DC
extern int g_iVersionMinor;  // 0x5D16E0
extern int g_iVersionBuild;  // 0x5E3B40

#if AOA_VERSION >= AOA_2_9_2
#define ARM_TEXT_LEN 256
#define LARGE_SHIP_RADIUS 1000.0f
#define LARGE_SHIP_HIT_SYSTEMS 5
#define LARGE_SHIP_HIT_LEFT 100.0f
#define VIEW_SHIP_PING 50.0f  // ms

// where the ship is drawn in the view from behind, seen from the camera, and
// how far it swings when it turns
static const float c_fViewShipX = 0.0f;
static const float c_fViewShipY = 100.0f;
static const float c_fViewShipZ = 450.0f;
static const float c_fViewShipMaxX = 100.0f;
static const float c_fViewShipMinX = -100.0f;
static const float c_fViewShipMaxY = 150.0f;
static const float c_fViewShipMinY = 50.0f;
// SYNTHETIC: AOA_2_9_2 0x499F50
// $E
// GLOBAL: AOA_2_9_2 0x5E7528
static float s_fViewShipSide = c_fViewShipX;
// SYNTHETIC: AOA_2_9_2 0x499F60
// $E
// GLOBAL: AOA_2_9_2 0x5E752C
static float s_fViewShipUp = c_fViewShipY;
// SYNTHETIC: AOA_2_9_2 0x499F70
// $E
// GLOBAL: AOA_2_9_2 0x5E7524
static float s_fViewShipBack = c_fViewShipZ;
#endif

#define ATTACKER_KEEP_TIME 100u  // ms after the last hit

// FUNCTION: AOA_2_8_0 0x49C920
// ??0CGameShip@@QAE@XZ
CGameShip::CGameShip() {
  m_bPrivMode = false;
  m_bKeepInSafeZone = false;
  m_bSelfNear = false;
  m_bReportKill = false;
  m_fBounty = 0.0f;
  m_bFollowsTeam = true;
  m_iUnusedCountdown = -1;
  m_iCarryTime = -1;
  m_pcNext = NULL;
  m_pcUnused = NULL;
  m_pcAI = 0;
  m_pcOwner = NULL;
  m_bInWarningRange = false;
  m_dwNetId = 0u;
  m_psTerrainExtra = NULL;
  m_pcTeam = NULL;
  m_pcParent = NULL;
  m_bChaseTarget = false;
  m_bHeldInZone = false;
  m_bUnusedB = true;
  m_bEnabled = false;
  m_bInSafeZone = false;
  m_bInRadiationZone = false;
  m_bInHeatZone = false;
  m_bSolid = true;
  m_bTerrain = false;
  m_bZone = false;
  m_bMissile = false;
  m_bHidden = false;
  m_bHitBySelf = false;
  m_bPowerup = false;
  m_cDamageLevel = FULL_PERCENT;
  m_iBlipType = BLIP_SHIP;
  m_dwFps = 0u;
  m_dwPing = 0u;
  m_iShields = 0;
  m_pcLastFlag = 0;
  m_dwFlagTime = 0u;
  m_dwLastAttacker = 0u;
  m_dwLastHitTime = 0u;
  m_pcTargetShip = NULL;
  m_bDead = false;
  m_fDamageMod = 0.0f;
  m_fECMShift = 0.0f;
  m_fECM = 0.0f;
  m_fECCM = 0.0f;
  m_bHasECCM = false;
  m_bHasECM = false;
#if AOA_VERSION >= AOA_2_9_2
  m_pcPlayerCharacter = NULL;
  m_psCharacter = NULL;
#endif
  m_dwLifeEnd = 0u;
  m_iDisposition = DISP_NEUTRAL;
  m_iDispSlot = DISPSLOT_NEUTRAL;
  m_pcSceneObj = new CSceneObj(0);
  m_pcGfxObj = new CGfxObj;
  m_psUnusedTable = NULL;
  m_bActive = false;
  m_bInvulnerable = false;
  m_bImmobile = false;
  m_bClipping = false;
  SetName("---", SETNAME_TELL_VIEWS);
  m_sState.m_fEngineOutput = 1.0f;
  m_iTerrainType = TERRAIN_NONE;
#if AOA_VERSION >= AOA_2_9_2
  m_iSentTerrainType = 0;
#endif
  m_bSequentialFire = true;
  m_pdwLoadTimes = NULL;
  m_bSimpleDamage = true;
  m_bSnapToServer = false;
  m_pcFlag = NULL;
  m_iReturnTime = 0;
  m_pcAutoPilot = NULL;
  m_psMissionGroup = NULL;
#if AOA_VERSION >= AOA_2_9_2
  m_bPlayer = false;
  m_psMission = NULL;
#else
  m_dwMissionId = 0u;
  m_psMission = NULL;
  m_bPlayer = false;
#endif
  m_bUnusedC = false;
  m_dwNextRepair = 0u;
  m_bNearNotified = false;
  m_bUnusedD = false;
#if AOA_VERSION >= AOA_2_8_2
  m_dwGunStep = 0u;
#endif
}

// SYNTHETIC: AOA_2_8_0 0x49CC80
// ??_GCGameShip@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x49CCA0
// ??1CGameShip@@UAE@XZ
CGameShip::~CGameShip() {
  SAFE_DELETE(m_pcSceneObj);
  SAFE_DELETE(m_pcGfxObj);
  SAFE_DELETE(m_psUnusedTable);
  SAFE_DELETE(m_psTerrainExtra);
  SAFE_DELETE_ARRAY(m_pdwLoadTimes);
  SAFE_DELETE(m_pcAutoPilot);
#if AOA_VERSION >= AOA_2_9_2
  FreeCharacter();
  SAFE_DELETE(m_pcPlayerCharacter);
#endif
  SAFE_DELETE(m_psMission);
}

// FUNCTION: AOA_2_8_0 0x49CE10
// ?SetChaseTarget@CGameShip@@QAEX_N@Z
void CGameShip::SetChaseTarget(bool bOn) {
  m_bChaseTarget = bOn;
#if AOA_VERSION < AOA_2_9_2
  m_bSolid = !bOn;
#endif
}

// FUNCTION: AOA_2_8_0 0x49CE30
// ?SetTerrainType@CGameShip@@QAEXH@Z
#if AOA_VERSION >= AOA_2_9_2
void CGameShip::SetTerrainType(int iType) {
  m_iSentTerrainType = iType;
  m_iTerrainType = iType;
  switch (iType) {
    case TERRAIN_TURRET:
    case TERRAIN_SAFE_ZONE:
    case TERRAIN_HEAT_ZONE:
    case TERRAIN_RADIATION_ZONE:
    case TERRAIN_POWERUP_ZONE:
      m_bSolid = false;
      m_bTerrain = true;
      break;
    case TERRAIN_SOLID:
    case TERRAIN_WARPGATE:
    case TERRAIN_FLAG:
    case TERRAIN_CAPTURE_FLAG:
    case TERRAIN_TEAM_FLAG:
    case TERRAIN_DOCK:
    case TERRAIN_CUBE:
    case TERRAIN_TARGET:
    case TERRAIN_STOP_WARP:
      m_bSolid = true;
      m_bTerrain = true;
      break;
    case TERRAIN_PASSABLE:
      m_bSolid = true;
    case TERRAIN_NONE:
      m_bTerrain = false;
      break;
    case TERRAIN_FLY_THROUGH:
      m_bSolid = false;
      m_bTerrain = true;
      m_bPassable = true;
      break;
    default:
      g_cLog.Printf("CObject::SetTerrainType Unhandeled type[%d]", iType);
      m_bSolid = false;
      break;
  }
}
#else
void CGameShip::SetTerrainType(int iType) {
  m_iTerrainType = iType;
  switch (iType) {
    case TERRAIN_SOLID:
    case TERRAIN_TURRET:
    case TERRAIN_PASSABLE:
    case TERRAIN_POWERUP_ZONE:
    case TERRAIN_WARPGATE:
    case TERRAIN_FLAG:
    case TERRAIN_CAPTURE_FLAG:
    case TERRAIN_TEAM_FLAG:
    case TERRAIN_NONE:
      m_bSolid = true;
      break;
    case TERRAIN_SAFE_ZONE:
    case TERRAIN_HEAT_ZONE:
    case TERRAIN_RADIATION_ZONE:
    case TERRAIN_DOCK:
    case TERRAIN_CUBE:
      m_bSolid = false;
      break;
    default:
      g_cLog.Printf("CObject::SetTerrainType Unhandeled type[%d]", iType);
      m_bSolid = false;
      break;
  }
}
#endif

#if AOA_VERSION >= AOA_2_9_2
#define VIEW_SHIP_STEP_TIME 20.0f  // ms per unit
#define RUN_SPEED_MARGIN 1.01f
#endif

// One frame of the ship. The own ship flies by its controls, all others are
// predicted.
// FUNCTION: AOA_2_8_0 0x49CEA0
// ?Update@CGameShip@@QAEXK@Z
void CGameShip::Update(DWORD dwFrameTime) {
  if (m_bInSafeZone) g_pcScene->SetMusicMood(MUSICMOOD_SAFE_ZONE);
  m_dwFrameTime = dwFrameTime;
#if AOA_VERSION >= AOA_2_9_2
  // a flag flies with the ship that carries it
  if (m_iTerrainType == TERRAIN_FLAG && m_pcOwner)
    m_sState.SetPos(m_pcOwner->m_sState.m_vPos.x, m_pcOwner->m_sState.m_vPos.y,
                    m_pcOwner->m_sState.m_vPos.z);
#endif
  if (m_dwLifeEnd && m_dwLifeEnd < g_pcTime->m_dwNow) {
#if AOA_VERSION >= AOA_2_9_2
    g_cLog.Printf("CObject::Update Time to die! [%d] current [%d]", m_dwLifeEnd,
                  g_pcTime->m_dwNow);
#endif
    m_bDead = true;
    m_dwLifeEnd = 0u;
    return;
  }
  if (m_dwLastAttacker &&
      g_pcTime->m_dwNow - m_dwLastHitTime > ATTACKER_KEEP_TIME) {
    m_dwLastHitTime = 0u;
    m_dwLastAttacker = 0u;
  }
  if (AUTOPILOT_IS_ON && m_bActive && m_bEnabled) m_pcAutoPilot->Update(this);
#if AOA_VERSION >= AOA_2_9_2
  g_fShieldScale = (float)(m_bInSafeZone ? SAFE_ZONE_SHIELD_SCALE_I : 1);
#else
  if (m_bInSafeZone)
    g_fShieldScale = SAFE_ZONE_SHIELD_SCALE;
  else
    g_fShieldScale = 1.0f;
#endif

  int iCount = 0;
  for (CMountSystemData* pcMount =
           (CMountSystemData*)m_pcSceneObj->GetFirstMount(OBJCLASS_MISSILE);
       pcMount; pcMount = (CMountSystemData*)m_pcSceneObj->GetNextMount()) {
    for (CMountSlot* pcSlot = pcMount->FindSlot(OBJCLASS_MISSILE); pcSlot;
         pcSlot = pcMount->GetNextSlot()) {
      if (pcSlot->m_iLoaded > 0) {
        CSceneObj* pcType = g_cResMgr.FindObjType(pcSlot->m_cName.Str());
        if (pcType) {
          CMissileSystemData* pcWarhead =
              (CMissileSystemData*)pcType->Get(ceSystemMissile);
          if (pcWarhead && pcWarhead->m_iKind == MISSILEKIND_TORPEDO)
            iCount += pcSlot->m_iLoaded;
        }
      }
    }
  }
  SFlightScale* psScale = &m_sState.m_sFlightScale;
  psScale->CalcAccel(iCount, HEAVY_TORPEDOES, TORPEDO_ACCEL_PART);
  psScale->SetTurn(psScale->GetAccel());

#if AOA_VERSION >= AOA_2_9_2
  // a torpedo is only armed on a slow, straight run
  if (m_pcSceneObj && m_pcSceneObj->m_bArming &&
      m_pcSceneObj->m_iArmTime >= 0 &&
      (g_pcWorld->m_fTorpedoRunSpeed * RUN_SPEED_MARGIN) >= m_sState.m_fSpeed)
    m_pcSceneObj->TickArmTime(dwFrameTime);
#endif

  if (this != g_pcWorld->GetSelf()) {
    PredictState();
    TriggerNonPCGunshots();
  } else if (!m_bChaseTarget) {
    UpdateSelf();
#if AOA_VERSION >= AOA_2_9_2
    CGameShip* pcView = g_pcViewShip;
    if (pcView) {
      pcView->m_bEnabled = true;
      pcView->m_pcGfxObj->SetEnabled(true);
      g_pcFlightEngine->UpdateUp(&m_sState);
      // it swings to the side that the ship turns to, and back
      float fStep = (int)m_dwFrameTime / VIEW_SHIP_STEP_TIME;
      if (m_sState.m_vTurnRate.x > 0.0f) {
        if (s_fViewShipSide > c_fViewShipX) fStep *= 2.0f;
        s_fViewShipSide -= fStep;
        if (s_fViewShipSide < c_fViewShipMinX)
          s_fViewShipSide = c_fViewShipMinX;
      } else if (m_sState.m_vTurnRate.x < 0.0f) {
        if (s_fViewShipSide < c_fViewShipX) fStep *= 2.0f;
        s_fViewShipSide += fStep;
        if (s_fViewShipSide > c_fViewShipMaxX)
          s_fViewShipSide = c_fViewShipMaxX;
      } else if (s_fViewShipSide > c_fViewShipX) {
        s_fViewShipSide -= (fStep * 2.0f);
        if (s_fViewShipSide < c_fViewShipX) s_fViewShipSide = c_fViewShipX;
      } else if (s_fViewShipSide < c_fViewShipX) {
        s_fViewShipSide += (fStep * 2.0f);
        if (s_fViewShipSide > c_fViewShipX) s_fViewShipSide = c_fViewShipX;
      }
      if (m_sState.m_vTurnRate.y > 0.0f) {
        if (s_fViewShipUp < c_fViewShipY) fStep *= 2.0f;
        s_fViewShipUp += fStep;
        if (s_fViewShipUp > c_fViewShipMaxY) s_fViewShipUp = c_fViewShipMaxY;
      } else if (m_sState.m_vTurnRate.y < 0.0f) {
        if (s_fViewShipUp > c_fViewShipY) fStep *= 2.0f;
        s_fViewShipUp -= fStep;
        if (s_fViewShipUp < c_fViewShipMinY) s_fViewShipUp = c_fViewShipMinY;
      } else if (s_fViewShipUp > c_fViewShipY) {
        s_fViewShipUp -= (fStep * 2.0f);
        if (s_fViewShipUp < c_fViewShipY) s_fViewShipUp = c_fViewShipY;
      } else if (s_fViewShipUp < c_fViewShipY) {
        s_fViewShipUp += (fStep * 2.0f);
        if (s_fViewShipUp > c_fViewShipY) s_fViewShipUp = c_fViewShipY;
      }
      float fX = m_sState.m_vPos.x + ((m_sState.m_vDir.x * s_fViewShipBack) +
                                      (m_sState.m_vRight.x * s_fViewShipSide) +
                                      (m_sState.m_vUp.x * s_fViewShipUp));
      float fY = m_sState.m_vPos.y + ((m_sState.m_vDir.y * s_fViewShipBack) +
                                      (m_sState.m_vRight.y * s_fViewShipSide) +
                                      (m_sState.m_vUp.y * s_fViewShipUp));
      float fZ = m_sState.m_vPos.z + ((m_sState.m_vDir.z * s_fViewShipBack) +
                                      (m_sState.m_vRight.z * s_fViewShipSide) +
                                      (m_sState.m_vUp.z * s_fViewShipUp));
      g_pcViewShip->m_sState.SetPos(fX, fY, fZ);
      g_pcViewShip->m_sState.SetDirRight(
          m_sState.m_vDir.x, m_sState.m_vDir.y, m_sState.m_vDir.z,
          m_sState.m_vRight.x, m_sState.m_vRight.y, m_sState.m_vRight.z);
    }
#endif
    TriggerPCGunshots();
  } else {
#if AOA_VERSION >= AOA_2_9_2
    CGameShip* pcView = g_pcViewShip;
    if (pcView) {
      pcView->m_bEnabled = false;
      pcView->m_pcGfxObj->SetEnabled(false);
    }
#endif
    UpdateWatching();
  }
  SyncModel(g_pcTime->m_dwNow);
}

// FUNCTION: AOA_2_8_0 0x49D070
// ?UpdateTimers@CGameShip@@QAEXK@Z
void CGameShip::UpdateTimers(DWORD dwTime) {
  m_dwFrameTime = dwTime;
  if (m_dwUnusedCountdown) {
    m_dwUnusedCountdown -= dwTime;
    if ((int)m_dwUnusedCountdown < 0) m_dwUnusedCountdown = 0u;
  }
  if (m_iDormant > 0) {
    m_iDormant -= dwTime;
    if (m_iDormant <= 0) {
      g_cLog.Printf("TRACE: ReActivate Dormant object (%s) (%.1f %.1f %.1f)",
                    m_szName, m_sState.m_vPos.x, m_sState.m_vPos.y,
                    m_sState.m_vPos.z);
      if (m_pcGfxObj) m_pcGfxObj->SetEnabled(true);
      m_iDormant = SHIP_AWAKE;
    }
  }
  if (m_iUnusedCountdown > 0) {
    m_iUnusedCountdown -= m_dwFrameTime;
    if (m_iUnusedCountdown <= 0) m_iUnusedCountdown = -1;
  }
  if (m_iCarryTime > 0) {
    m_iCarryTime -= m_dwFrameTime;
    if (m_iCarryTime <= 0) m_iCarryTime = -1;
  }
  if (m_iReturnTime) {
    m_iReturnTime -= m_dwFrameTime;
    if (m_iReturnTime <= 0) {
      m_bEnabled = true;
      m_iReturnTime = 0;
    }
  }
}

#define GUN_DEFAULT_STEP 200  // ms from gun to gun, where the rate of fire is 0
#define GUN_VOLUME 0xE7u      // of the own guns, 0xFF is full
#define LARGE_SHIP_GUN_TIME 500.0f  // ms, at one shot per second
#define GUN_COOL_ALL 1000.0f        // cools a gun down at once
#define DAMAGE_PART 0.8f            // of a hit's damage that counts
#define SIMPLE_DAMAGE_PART 0.5f     // of that, for objects without ship systems
#define TURRET_DAMAGE_SCALE 10.0f
#define LEAST_ENGINE_POWER 0.1f  // left when the engine is broken
#define DOCK_SHIELD 5.0f         // refilled each time while docked
#define DOCK_REPAIR_TIME 1000u   // ms
#define DOCK_REPAIR_RATE 0.1f
#define DOCK_REPAIR_POINTS 50.0f
#define CARE_DISTANCE 10000.0f

#if AOA_VERSION >= AOA_2_8_2
// Whether the guns fire one after the other.
static inline bool FiresInTurn(const CGameShip* pcShip) {
  return pcShip->m_bSequentialFire || pcShip->m_bSimpleDamage;
}
#endif

// Fires the guns of the own ship that are ready: turrets by themselves, the
// rest while the trigger is held.
// FUNCTION: AOA_2_8_0 0x49D180
// ?TriggerPCGunshots@CGameShip@@QAEXXZ
void CGameShip::TriggerPCGunshots() {
  CGunSystemData* pcBest = NULL;
  CGunSystemData* pcGun;
  // the turrets fire on their own
  if (g_pcWorld->DoesObjectHaveTurrets(this) && !m_bInSafeZone) {
    for (pcGun = (CGunSystemData*)m_pcSceneObj->Get(ceSystemGun); pcGun;
         pcGun = (CGunSystemData*)m_pcSceneObj->GetNext()) {
      if (pcGun->m_dwGunType == ceSystemTurret && pcGun->m_bTurretFire &&
          pcGun->CheckCharged()) {
#if AOA_VERSION >= AOA_2_9_2
        FireOwnGun(pcGun);
#else
        pcGun->OnShot();
        g_pcWorld->IncShotsFired();
        g_pcGunShotsMgr->Add(this, pcGun);
        if (pcGun->m_cFireSound.GetLength() == 0u)
          pcGun->SetGrade((char)pcGun->m_iGrade);
        int iSound = g_pcSound->GetNames()->Find(&pcGun->m_cFireSound);
        g_pcSound->SetVolume(iSound, GUN_VOLUME);
        g_pcSound->SetPan(iSound, 0);
        g_pcSound->Play(iSound, false, true);
        if (m_bInvulnerable) pcGun->Cool(GUN_COOL_ALL);
#endif
      }
    }
  }
  // the guns fire while the pilot holds the trigger
  if (!(m_sState.m_dwControls & CONTROL_FIRE) &&
      !(m_sState.m_dwControls & CONTROL_FIRE_BLANK)) {
    m_bFiring = false;
    return;
  }
  // one gun after the other: the coolest one next
#if AOA_VERSION >= AOA_2_8_2
  if (FiresInTurn(this)) {
#else
  if (m_bSequentialFire) {
#endif
    // one after the other: the coolest gun that is ready
    int iHeat = -1;
    for (pcGun = (CGunSystemData*)m_pcSceneObj->Get(ceSystemGun); pcGun;
         pcGun = (CGunSystemData*)m_pcSceneObj->GetNext()) {
      if (pcGun->CheckCharged() && pcGun->IsTriggered() &&
          (char)pcGun->m_iGrade && pcGun->m_dwGunType != ceSystemTurret) {
        if (pcGun->m_sHeat < iHeat || iHeat == -1) {
          pcBest = pcGun;
          iHeat = pcGun->m_sHeat;
        }
      }
    }
    if (!pcBest) return;
    // at the first shot spread the guns evenly over the time between two shots
    if (!m_bFiring) {
      m_bFiring = true;
      // at the first shot, spread the guns over the time of one
      unsigned int uGuns = m_pcSceneObj->GetGroupSize(ceSystemGun);
      int iStep;
      if (uGuns && pcBest->GetRate() != 0.0f)
        iStep = (int)(MS_PER_SECOND_F / pcBest->GetRate() / uGuns);
      else
        iStep = GUN_DEFAULT_STEP;
      int iGun = 1;
      for (pcGun = (CGunSystemData*)m_pcSceneObj->Get(ceSystemGun); pcGun;
           pcGun = (CGunSystemData*)m_pcSceneObj->GetNext()) {
        if ((char)pcGun->m_iGrade && pcGun->CheckCharged() &&
            pcGun->m_dwGunType != ceSystemTurret) {
          pcGun->SetNextShot(g_pcTime->m_dwNow + iStep * iGun++);
        }
      }
    }
    if (pcBest->IsTriggered()) {
#if AOA_VERSION >= AOA_2_9_2
      FireOwnGun(pcBest);
#else
      pcBest->OnShot();
      g_pcWorld->IncShotsFired();
      g_pcGunShotsMgr->Add(this, pcBest);
      if (pcBest->m_cFireSound.GetLength() == 0u)
        pcBest->SetGrade((char)pcBest->m_iGrade);
      int iSound = g_pcSound->GetNames()->Find(&pcBest->m_cFireSound);
      g_pcSound->SetVolume(iSound, GUN_VOLUME);
      g_pcSound->SetPan(iSound, 0);
      g_pcSound->Play(iSound, false, true);
      if (m_bInvulnerable) pcBest->Cool(GUN_COOL_ALL);
#endif
    } else
      g_cLog.Printf(
          "WARNING ::TriggerPCGunshots Bit set but gun not active (1)");
  } else {
    // all guns that are ready at once
    for (pcGun = (CGunSystemData*)m_pcSceneObj->Get(ceSystemGun); pcGun;
         pcGun = (CGunSystemData*)m_pcSceneObj->GetNext()) {
      if (pcGun->CheckCharged() && pcGun->IsTriggered() &&
          (char)pcGun->m_iGrade && pcGun->m_dwGunType != ceSystemTurret) {
#if AOA_VERSION >= AOA_2_9_2
        FireOwnGun(pcGun);
#else
        pcGun->OnShot();
        g_pcWorld->IncShotsFired();
        g_pcGunShotsMgr->Add(this, pcGun);
        if (pcGun->m_cFireSound.GetLength() == 0u)
          pcGun->SetGrade((char)pcGun->m_iGrade);
        int iSound = g_pcSound->GetNames()->Find(&pcGun->m_cFireSound);
        g_pcSound->SetVolume(iSound, GUN_VOLUME);
        g_pcSound->SetPan(iSound, 0);
        g_pcSound->Play(iSound, false, true);
        if (m_bInvulnerable) pcGun->Cool(GUN_COOL_ALL);
#endif
      }
    }
  }
}

// The same for the other ships, which have no heat: only what is seen and
// heard.
// FUNCTION: AOA_2_8_0 0x49D5E0
// ?TriggerNonPCGunshots@CGameShip@@QAEXXZ
void CGameShip::TriggerNonPCGunshots() {
  CGunSystemData* pcGun;
  if (m_bInSafeZone) return;
  // the turrets fire on their own
  if (g_pcWorld->DoesObjectHaveTurrets(this)) {
    for (pcGun = (CGunSystemData*)m_pcSceneObj->Get(ceSystemGun); pcGun;
         pcGun = (CGunSystemData*)m_pcSceneObj->GetNext()) {
      if (pcGun->m_dwGunType == ceSystemTurret && pcGun->m_bTurretFire &&
          pcGun->IsReloaded()) {
#if AOA_VERSION >= AOA_2_9_2
        FireGun(pcGun);
#else
        pcGun->ResetReload();
        int iGrade = (signed char)pcGun->m_iGrade;
        g_pcGunShotsMgr->Add(this, pcGun);
        if (g_pcSound->SetSoundByKinetics(g_asGunGrades[iGrade].cSound,
                                          &g_pcWorld->GetSelf()->m_sState,
                                          &m_sState))
          g_pcSound->Play(g_asGunGrades[iGrade].cSound, false, true);
#endif
      }
    }
  }
  // the guns fire while the pilot holds the trigger
  if (!(m_sState.m_dwControls & CONTROL_FIRE)) {
    m_bFiring = false;
    return;
  }
#if AOA_VERSION >= AOA_2_8_2
  // one gun after the other, or all that are ready
  bool bInTurn = m_bSequentialFire || m_bSimpleDamage;
  if (bInTurn) {
    DWORD dwNow = g_pcTime->m_dwNow;
    if (!m_bFiring) {
      // spread the shots evenly over the slowest gun's time between two
      m_bFiring = true;
      DWORD dwLongest = 0u;
      unsigned int uWorking = 0u;
      unsigned int uGuns = m_pcSceneObj->GetGroupSize(ceSystemGun);
      pcGun = (CGunSystemData*)m_pcSceneObj->Get(ceSystemGun);
      CGunSystemData* pcLast = NULL;
      for (; pcGun; pcGun = (CGunSystemData*)m_pcSceneObj->GetNext()) {
        if (pcGun->m_bEnabled && pcGun->m_fLevel > 0.0f) {
#if AOA_VERSION >= AOA_2_9_2
          DWORD dwTime;
          if (m_pcGfxObj && m_pcGfxObj->m_fRadius > LARGE_SHIP_RADIUS)
            dwTime = (int)(LARGE_SHIP_GUN_TIME / pcGun->GetRate());
          else
            dwTime = (int)(MS_PER_SECOND_F / pcGun->GetRate());
#else
          DWORD dwTime = (int)(MS_PER_SECOND_F / pcGun->GetRate());
#endif
          if (dwTime > dwLongest) dwLongest = dwTime;
          if (pcLast) {
            DWORD dwNext = pcLast->m_dwNextShot + dwTime / uGuns;
            pcGun->SetNextShot(max(dwNext, pcGun->m_dwNextShot));
          } else if (pcGun->m_dwNextShot < dwNow)
            pcGun->SetNextShot(dwNow);
          pcLast = pcGun;
          uWorking++;
        }
      }
      m_dwGunStep = dwLongest / uWorking;
    }
    DWORD dwStep = m_dwGunStep;
    if (!dwStep) return;
    pcGun = (CGunSystemData*)m_pcSceneObj->Get(ceSystemGun);
    CGunSystemData* pcLast = NULL;
    for (; pcGun; pcGun = (CGunSystemData*)m_pcSceneObj->GetNext()) {
      if (pcGun->IsReloaded() && pcGun->m_fLevel > 0.0f) {
#if AOA_VERSION >= AOA_2_9_2
        FireGun(pcGun);
#else
        pcGun->ResetReload();
        int iGrade = (signed char)pcGun->m_iGrade;
        g_pcGunShotsMgr->Add(this, pcGun);
        if (g_pcSound->SetSoundByKinetics(g_asGunGrades[iGrade].cSound,
                                          &g_pcWorld->GetSelf()->m_sState,
                                          &m_sState))
          g_pcSound->Play(g_asGunGrades[iGrade].cSound, false, true);
#endif
        if (pcLast) {
          DWORD dwNext = pcLast->m_dwNextShot + dwStep;
          pcGun->SetNextShot(max(dwNext, pcGun->m_dwNextShot));
        }
        pcLast = pcGun;
      }
    }
#else
  // one gun after the other, or all that are ready
  if (m_bSequentialFire) {
    for (pcGun = (CGunSystemData*)m_pcSceneObj->Get(ceSystemGun); pcGun;
         pcGun = (CGunSystemData*)m_pcSceneObj->GetNext()) {
      if (pcGun->IsReloaded() && (char)pcGun->m_iGrade) break;
    }
    if (pcGun && !m_bFiring) {
      // one after the other, spread evenly over the time between two shots
      m_bFiring = true;
      unsigned int uGuns = m_pcSceneObj->GetGroupSize(ceSystemGun);
      int iStep;
      if (uGuns && pcGun->GetRate() != 0.0f)
        iStep = (int)(MS_PER_SECOND_F / pcGun->GetRate() / uGuns);
      else
        iStep = GUN_DEFAULT_STEP;
      int iGun = 1;
      for (pcGun = (CGunSystemData*)m_pcSceneObj->Get(ceSystemGun); pcGun;
           pcGun = (CGunSystemData*)m_pcSceneObj->GetNext()) {
        if ((char)pcGun->m_iGrade && pcGun->IsReloaded()) {
          pcGun->ResetReload();
          int iGrade = (signed char)pcGun->m_iGrade;
          g_pcGunShotsMgr->Add(this, pcGun);
          if (g_pcSound->SetSoundByKinetics(g_asGunGrades[iGrade].cSound,
                                            &g_pcWorld->GetSelf()->m_sState,
                                            &m_sState))
            g_pcSound->Play(g_asGunGrades[iGrade].cSound, false, true);
          pcGun->SetNextShot(g_pcTime->m_dwNow + iStep * iGun++);
        }
      }
    }
#endif
  } else {
    // all guns that are ready at once
    for (pcGun = (CGunSystemData*)m_pcSceneObj->Get(ceSystemGun); pcGun;
         pcGun = (CGunSystemData*)m_pcSceneObj->GetNext()) {
      if (pcGun->IsReloaded()) {
#if AOA_VERSION >= AOA_2_9_2
        FireGun(pcGun);
#else
        pcGun->ResetReload();
        int iGrade = (signed char)pcGun->m_iGrade;
        g_pcGunShotsMgr->Add(this, pcGun);
        if (g_pcSound->SetSoundByKinetics(g_asGunGrades[iGrade].cSound,
                                          &g_pcWorld->GetSelf()->m_sState,
                                          &m_sState))
          g_pcSound->Play(g_asGunGrades[iGrade].cSound, false, true);
#endif
      }
    }
  }
}

#if AOA_VERSION >= AOA_2_9_2
// Fires a gun of the own ship. In the view from behind the shot leaves the
// same gun of the ship that is drawn there.
// FUNCTION: AOA_2_9_2 0x49B210
// ?FireOwnGun@CGameShip@@QAEXPAVCGunSystemData@@@Z
void CGameShip::FireOwnGun(CGunSystemData* pcGun) {
  pcGun->OnShot();
  g_pcWorld->IncShotsFired();
  if (g_pcViewShip) {
    for (CGunSystemData* pcSame =
             (CGunSystemData*)g_pcViewShip->m_pcSceneObj->Get(ceSystemGun);
         pcSame;
         pcSame = (CGunSystemData*)g_pcViewShip->m_pcSceneObj->GetNext()) {
      if (pcSame->m_dwId == pcGun->m_dwId) {
        g_pcGunShotsMgr->Add(this, pcSame);
        break;
      }
    }
  } else
    g_pcGunShotsMgr->Add(this, pcGun);
  if (pcGun->m_cFireSound.GetLength() == 0u)
    pcGun->SetGrade((char)pcGun->m_iGrade);
  int iSound = g_pcSound->GetNames()->Find(&pcGun->m_cFireSound);
  g_pcSound->SetVolume(iSound, GUN_VOLUME);
  g_pcSound->SetPan(iSound, 0);
  g_pcSound->Play(iSound, false, true);
  if (m_bInvulnerable) pcGun->Cool(GUN_COOL_ALL);
}

// The same for another ship.
// FUNCTION: AOA_2_9_2 0x49B300
// ?FireGun@CGameShip@@QAEXPAVCGunSystemData@@@Z
void CGameShip::FireGun(CGunSystemData* pcGun) {
  CGfxObj* pcGfx = m_pcGfxObj;
  int iReload = CGunSystemData::ceReloadNormal;
  if (pcGfx && pcGfx->m_fRadius > LARGE_SHIP_RADIUS) {
    if (m_iTerrainType == TERRAIN_SOLID)
      iReload = CGunSystemData::ceReloadStation;
    else
      iReload = CGunSystemData::ceReloadLargeShip;
  }
  pcGun->ResetReload(iReload);
  int iGrade = (signed char)pcGun->m_iGrade;
  g_pcGunShotsMgr->Add(this, pcGun);
  SShipState* psSelf = &g_pcWorld->GetSelf()->m_sState;
  if (g_pcSound->SetSoundByKinetics(g_asGunGrades[iGrade].cSound, psSelf,
                                    &m_sState))
    g_pcSound->Play(g_asGunGrades[iGrade].cSound, false, true);
}
#endif

// Takes the ship's place from its graphics when the camera follows its target,
// else hands it over, and moves the graphics on to dwTime.
// FUNCTION: AOA_2_8_0 0x49D910
// ?SyncModel@CGameShip@@QAEXK@Z
void CGameShip::SyncModel(DWORD dwTime) {
  if (m_bChaseTarget) {
    CFrame* pcFrame = m_pcGfxObj->m_cNode.GetMatrix();
    m_sState.m_aafAxis[0][0] = pcFrame->m_vRight.x;
    m_sState.m_aafAxis[1][0] = pcFrame->m_vRight.y;
    m_sState.m_aafAxis[2][0] = pcFrame->m_vRight.z;
    m_sState.m_vRight.x = m_sState.m_aafAxis[0][0];
    m_sState.m_vRight.y = m_sState.m_aafAxis[1][0];
    m_sState.m_vRight.z = m_sState.m_aafAxis[2][0];
    m_sState.m_aafAxis[0][1] = pcFrame->m_vUp.x;
    m_sState.m_aafAxis[1][1] = pcFrame->m_vUp.y;
    m_sState.m_aafAxis[2][1] = pcFrame->m_vUp.z;
    m_sState.m_vUp.x = m_sState.m_aafAxis[0][1];
    m_sState.m_vUp.y = m_sState.m_aafAxis[1][1];
    m_sState.m_vUp.z = m_sState.m_aafAxis[2][1];
    m_sState.m_aafAxis[0][2] = pcFrame->m_vDir.x;
    m_sState.m_aafAxis[1][2] = pcFrame->m_vDir.y;
    m_sState.m_aafAxis[2][2] = pcFrame->m_vDir.z;
    m_sState.m_vDir.x = m_sState.m_aafAxis[0][2];
    m_sState.m_vDir.y = m_sState.m_aafAxis[1][2];
    m_sState.m_vDir.z = m_sState.m_aafAxis[2][2];
    D3DVECTOR vPos;
    pcFrame->GetPos(&vPos);
    m_sState.m_vPos.x = vPos.x;
    m_sState.m_vPos.y = vPos.y;
    m_sState.m_vPos.z = vPos.z;
  } else {
    CMatrix cMatrix;
    cMatrix.m_vRight.x = m_sState.m_aafAxis[0][0];
    cMatrix.m_vRight.y = m_sState.m_aafAxis[1][0];
    cMatrix.m_vRight.z = m_sState.m_aafAxis[2][0];
    cMatrix.m_fUnusedRightW = 0.0f;
    cMatrix.m_vUp.x = m_sState.m_aafAxis[0][1];
    cMatrix.m_vUp.y = m_sState.m_aafAxis[1][1];
    cMatrix.m_vUp.z = m_sState.m_aafAxis[2][1];
    cMatrix.m_fUnusedUpW = 0.0f;
    cMatrix.m_vDir.x = m_sState.m_aafAxis[0][2];
    cMatrix.m_vDir.y = m_sState.m_aafAxis[1][2];
    cMatrix.m_vDir.z = m_sState.m_aafAxis[2][2];
    cMatrix.m_fUnusedDirW = 0.0f;
    ((CVector&)cMatrix.m_vPos)
        .Set(m_sState.m_vPos.x, m_sState.m_vPos.y, m_sState.m_vPos.z);
    cMatrix.m_fUnusedPosW = 1.0f;
    m_pcGfxObj->m_cNode.SetMatrix(&cMatrix, true);
    m_pcGfxObj->m_cNode.m_vVelocity.Set(
        m_sState.m_vVelocity.x, m_sState.m_vVelocity.y, m_sState.m_vVelocity.z);
  }
  m_pcGfxObj->SetTime(dwTime);
}

// FUNCTION: AOA_2_8_0 0x49DAF0
// ?Reset@CGameShip@@UAEXXZ
void CGameShip::Reset() {
#if AOA_VERSION >= AOA_2_9_2
  m_bOtherArena = false;
  m_iTerrainType = TERRAIN_NONE;
  m_iSentTerrainType = 0;
  m_bShowDeath = false;
  m_bPassable = false;
  m_dwArena = 0u;
#endif
  m_sState.Reset();
  m_bPrivMode = false;
  m_bKeepInSafeZone = false;
  m_bSelfNear = false;
  m_bReportKill = false;
  m_dwLifeEnd = 0u;
  m_fBounty = 0.0f;
  m_bFollowsTeam = true;
  m_pcLastFlag = 0;
  m_dwFlagTime = 0u;
  m_iCarryTime = -1;
  m_iUnusedCountdown = -1;
  SAFE_DELETE(m_psTerrainExtra);
  m_dwNetId = 0u;
  m_pcParent = NULL;
  m_pcTeam = NULL;
  m_bChaseTarget = false;
  m_bHeldInZone = false;
  m_bInSafeZone = false;
  m_bInRadiationZone = false;
  m_bInHeatZone = false;
  m_bSolid = true;
  m_bLogHits = true;
  m_bEnabled = false;
  m_bTerrain = false;
  m_bMissile = false;
  m_bHidden = false;
  m_pcTargetShip = NULL;
  m_pcOwner = NULL;
  m_bUnusedD = false;
  m_bHitBySelf = false;
  m_bPowerup = false;
  m_dwDeathType = DEATH_DESTROYED;
  m_cDamageLevel = FULL_PERCENT;
  m_dwFps = 0u;
  m_dwPing = 0u;
  m_iShields = 0;
  m_bHasECM = false;
  m_bHasECCM = false;
  m_bDead = false;
  m_sState.Reset();
  m_pcGfxObj->Clear();
  m_bActive = false;
  m_bInvulnerable = false;
  m_bClipping = false;
  m_iDisposition = DISP_NEUTRAL;
  m_iDispSlot = DISPSLOT_NEUTRAL;
  m_iBlipType = BLIP_SHIP;
  m_pcSceneObj->Reset();
  m_fDamageMod = 0.0f;
  m_fECMShift = 0.0f;
  m_fECM = 0.0f;
  m_fECCM = 0.0f;
  m_bSequentialFire = true;
  m_bFiring = false;
  m_pcAI = 0;
  m_dwUnusedCountdown = 0u;
  m_bAITarget = false;
  m_fMaxShield = 1.0f;
  m_fShield = 1.0f;
  m_iDormant = SHIP_AWAKE;
  m_iOwnTeamSlot = DISPSLOT_FRIENDLY;
  m_iOtherTeamSlot = DISPSLOT_UNFRIENDLY;
  m_bSnapToServer = false;
  m_pcFlag = NULL;
  m_iReturnTime = 0;
  m_cSquadName.Empty();
  m_bUnusedC = false;
  m_bDocked = false;
  m_dwNextRepair = 0u;
  m_bNearNotified = false;
#if AOA_VERSION < AOA_2_9_2
  m_fSpacing = 0.0f;
  m_iFormation = FORMATION_NONE;
#endif
  m_iFormationSlot = 0;
  if (m_pcAutoPilot) m_pcAutoPilot->SetActive(false, NULL);
#if AOA_VERSION >= AOA_2_8_2
  m_dwGunStep = 0u;
#endif
#if AOA_VERSION >= AOA_2_9_2
  m_iArmText = 0;
  m_dwNextRangeText = 0u;
  m_dwUnusedD = 0u;
  m_bUnusedE = false;
  m_bUnusedA = false;
  FreeCharacter();
  SAFE_DELETE(m_pcPlayerCharacter);
#endif
}

// FUNCTION: AOA_2_8_0 0x49DD20
// ?Activate@CGameShip@@UAEXXZ
void CGameShip::Activate() {
  if (!m_bActive) {
    m_bEnabled = true;
    m_sState.m_bUnusedC = false;
    m_bActive = true;
    g_pcWorld->UpdateWarnings(1);
    g_pcWorld->m_pcParams->GetValue("DAMAGEALARMPERCENTLEVEL", &m_fDamageAlarm);
    m_fDamageAlarm /= PERCENT_PER_WHOLE;
  }
}

// Gives the ship another model. False if there is none of that name or the ship
// has it already.
// FUNCTION: AOA_2_8_0 0x49DD80
// ?ChangeGfxObj@CGameShip@@QAE_NPBD@Z
bool CGameShip::ChangeGfxObj(const char* pcName) {
  if (!m_pcSceneObj) {
    g_cLog.Printf("WARNING CObject::ChangeGfxObj SceneObj null for [%s]",
                  pcName);
    return false;
  }
  if (!pcName) pcName = m_pcSceneObj->m_cGfxName.Str();
  void* pvGfx = g_cResMgr.FindGfxObj(pcName);
  if (!pvGfx) {
    g_cLog.Printf("WARNING: ChangeGfxObj: [%s] not found in database", pcName);
    return false;
  }
  CGfxObj* pcGfx = m_pcGfxObj;
  if (pcGfx->m_cName == pcName) return false;
  pcGfx->Clear();
  m_pcGfxObj->Copy(*(CGfxObj*)pvGfx);
  m_pcSceneObj->m_cGfxName = m_pcGfxObj->m_cName;
  for (CLinkIDNode<CGfxDummy, unsigned int>* pcNode =
           m_pcGfxObj->m_cDummies.m_pcFirstNode;
       pcNode; pcNode = pcNode->m_pcNext) {
    CGfxDummy* pcItem = pcNode->m_pcItem;
    if (m_pcSceneObj->m_iObjClass == OBJCLASS_CAPSHIP) {
      switch (pcItem->m_uPart) {
        case ceSystemTurret:
          pcItem->SetShape(CGfxDummy::ceShapeMaxSphere);
          break;
        case ceSystemShield:
          pcItem->SetShape(CGfxDummy::ceShapeEllipsoid);
          break;
      }
    }
    pcNode->m_pcItem->SetEnabled(false);
  }
  return true;
}

// This missile hits pcObj. Only the own ship takes damage here.
// FUNCTION: AOA_2_8_0 0x49DEE0
// ?DoMissileImpact@CGameShip@@QAEXPAV1@@Z
void CGameShip::DoMissileImpact(CGameShip* pcObj) {
  if (!pcObj) {
    g_cLog.Printf("WARNING ::DoMissileImpact NULL pcObj");
    return;
  }
  if (!m_bMissile) {
    g_cLog.Printf(
        "WARNING: CObject::DoMissileImpact was told to destroy a "
        "non-missile[%s]",
        pcObj->m_szName);
    return;
  }
  m_bDead = true;
  if (!pcObj->m_bActive) return;
  if (pcObj->m_pcGfxObj->m_fRadius < SHAKE_MAX_RADIUS)
    g_pcFlightEngine->StartShake(&pcObj->m_sState.m_sShake,
                                 MISSILE_SHAKE_STRENGTH, MISSILE_SHAKE_RATE,
                                 MISSILE_SHAKE_DECAY);
  if (m_pcOwner)
    pcObj->SetAttacker(m_pcOwner->m_dwNetId);
  else
    pcObj->SetAttacker(0u);
  if (g_pcWorld->m_bServer) return;
  if (pcObj == g_pcWorld->GetSelf()) {
    CMissileSystemData* pcWarhead =
        (CMissileSystemData*)m_pcSceneObj->Get(ceSystemMissile);
    pcObj->DoDamage(pcWarhead->GetCracking(), pcWarhead->GetDeharm());
    g_pcSound->SetVolume(ceSoundGUN2, SOUND_VOLUME_FULL);
    g_pcSound->SetPan(ceSoundGUN2, 0);
    g_pcSound->Play(ceSoundGUN2, false, true);
  } else if (g_pcSound->SetSoundByKinetics(
                 ceSoundGUN2, &g_pcWorld->GetSelf()->m_sState, &m_sState))
    g_pcSound->Play(ceSoundGUN2, false, true);
}

// All systems whole, shields full and every rack loaded.
// FUNCTION: AOA_2_8_0 0x49E060
// ?Refill@CGameShip@@QAEXXZ
void CGameShip::Refill() {
  if (this == g_pcWorld->GetSelf()) g_pcScene->SetupDamageWindow(this);
  CShipSystem* pcShield = m_pcSceneObj->FindByName("Shield");
  if (pcShield) pcShield->m_fLevel = pcShield->GetMax();
  CSceneObj* pcType = g_cResMgr.FindObjType(m_pcSceneObj->GetTypeName());
  if (pcType) {
    for (CShipSystem* pcMount = pcType->GetFirstMount(OBJCLASS_MISSILE);
         pcMount; pcMount = pcType->GetNextMount()) {
      CMountSystemData* pcOurs =
          (CMountSystemData*)m_pcSceneObj->FindByName(pcMount->m_cName.Str());
      if (pcOurs) {
        for (CMountSlot* pcSlot = pcOurs->FindSlot(OBJCLASS_MISSILE); pcSlot;
             pcSlot = pcOurs->GetNextSlot()) {
          pcSlot->SetLoadedCount(pcSlot->m_iCapacity);
          pcSlot->m_iSelected = 0;
          pcSlot->m_bChanged = true;
        }
      }
    }
#if AOA_VERSION >= AOA_2_8_2
    m_pcSceneObj->SelectFirstMissile();
#endif
  }
  m_pcSceneObj->m_fRepairPoints = m_pcSceneObj->GetMaxRepair();
  for (CPtrDNode<CShipSystem>* pcNode = m_pcSceneObj->m_cSystems.m_pcFirstNode;
       pcNode; pcNode = pcNode->m_pcNext) {
    CShipSystem* pcSystem = pcNode->m_pcItem;
    pcSystem->m_fLevel = pcSystem->GetMax();
    if (pcSystem->IsGunSystem()) ((CGunSystemData*)pcSystem)->m_sHeat = 0;
  }
}

// FUNCTION: AOA_2_8_0 0x49E180
// ?Project@CGameShip@@QAEXPAVCPlayer@@PAUSView@CDx7Api@@_N@Z
void CGameShip::Project(CPlayer* pcViewer, CDx7Api::SView* pView, bool bSelf) {
  if (m_bActive && m_bEnabled)
    m_pcGfxObj->UpdateView(&pcViewer->m_pcGfxObj->m_cNode, pView, bSelf);
  else
    m_pcGfxObj->SetVisible(false);
}

// Only the own ship and objects with simple damage are worked out here.
// FUNCTION: AOA_2_8_0 0x49E1D0
// ?DoDamage@CGameShip@@QAEXMM@Z
void CGameShip::DoDamage(float fCracking, float fDetune) {
  fCracking *= DAMAGE_PART;
  fDetune *= DAMAGE_PART;
  if (m_bSimpleDamage && IsPlayer() && g_pcWorld->GetSelf()->IsOnline()) {
    g_cLog.Printf("WARNING -- CObject::DoDamage simple damage enabled on %s",
                  m_szName);
    m_bSimpleDamage = false;
  }
  if (m_bInvulnerable || m_bInSafeZone) return;
  if (m_bSimpleDamage) {
    if (DoSimpleDamage(fCracking))
      g_pcWorld->DoHaveDiedTrivia(this, g_pcWorld->FindShipByNetId(m_dwKiller));
  } else if (m_pcSceneObj && this == g_pcWorld->GetSelf()) {
    m_pcSceneObj->DoDamage(fCracking, fDetune);
    CShipSystem* pcShield = m_pcSceneObj->FindByName("Shield");
    if (pcShield && pcShield->m_fLevel / pcShield->m_fMax < m_fDamageAlarm) {
      if (!m_bDamageAlarm) g_pcSound->Play(ceSoundALARM1, false, true);
      m_bDamageAlarm = true;
    } else
      m_bDamageAlarm = false;
    g_pcScene->UpdateDamageDisp();
  }
}

// how far from its place a destroyed object comes back, on each axis
#define RESPAWN_RANGE 2000
#define DISABLED_TIME 60000  // ms, DEATH_DISABLED_TIMED

// Damage of an object that has just one number for its shield. True if that is
// used up.
// FUNCTION: AOA_2_8_0 0x49E490
// ?DoSimpleDamage@CGameShip@@QAE_NM@Z
bool CGameShip::DoSimpleDamage(float fDamage) {
#if AOA_VERSION >= AOA_2_9_2
  fDamage *= SIMPLE_DAMAGE_PART;
  if (GetTerrainType() == TERRAIN_TURRET) fDamage *= TURRET_DAMAGE_SCALE;
  if (m_pcGfxObj) {
    if (m_pcGfxObj->m_fRadius > LARGE_SHIP_RADIUS) {
      m_pcSceneObj->DamageSystems(fDamage, LARGE_SHIP_HIT_SYSTEMS,
                                  LARGE_SHIP_HIT_LEFT);
      return false;
    }
  } else
    g_cLog.Printf("CObject::DoSimpleDamage no gfx obj [%s]", m_szName);
  m_fShield -= fDamage;
#else
  float fLoss = fDamage * SIMPLE_DAMAGE_PART;
  if (GetTerrainType() == TERRAIN_TURRET) fLoss *= TURRET_DAMAGE_SCALE;
  m_fShield -= fLoss;
#endif
  if (m_bReportKill && !g_pcWorld->IsServer() && m_iDormant == SHIP_AWAKE)
    g_pcComm->SendShipKilled(0u, this);
  // no shield left: what happens depends on the kind of object
  if (m_fShield <= 0.0f) {
    m_fShield = m_fMaxShield;
    CStr cText;
    int i;
    switch (m_dwDeathType) {
      case DEATH_DESTROYED:
        cText.Format("%s destroyed", GetName());
        m_bDead = true;
        if (g_pcWorld->IsServer()) {
          for (i = 1; i < CAOAWorld::MAX_PLAYERS; i++)
            if (g_pcWorld->m_acSelf[i].m_bActive)
#if AOA_VERSION >= AOA_2_9_2
              g_pcComm->SendRemoveObject(i, (unsigned short)m_dwNetId, 1u);
#else
              g_pcComm->SendRemoveObject(i, (unsigned short)m_dwNetId);
#endif
        }
        break;
      case DEATH_RESPAWN: {
        cText.Format("%s respawned", GetName());
        GetState()->SetPos((float)g_pcRandom->RandRange(
                               (int)m_sState.m_vPos.x - RESPAWN_RANGE,
                               (int)m_sState.m_vPos.x + RESPAWN_RANGE),
                           (float)g_pcRandom->RandRange(
                               (int)m_sState.m_vPos.y - RESPAWN_RANGE,
                               (int)m_sState.m_vPos.y + RESPAWN_RANGE),
                           (float)g_pcRandom->RandRange(
                               (int)m_sState.m_vPos.z - RESPAWN_RANGE,
                               (int)m_sState.m_vPos.z + RESPAWN_RANGE));
        break;
      }
      case DEATH_DISABLED:
        cText.Format("%s disabled", GetName());
        g_pcWorld->SetObjectDormant(this, SHIP_ASLEEP);
        break;
      case DEATH_DISABLED_TIMED:
        cText.Format("%s disabled timed", GetName());
        if (g_pcWorld->IsServer() || !g_pcWorld->GetSelf()->IsOnline()) {
          m_iDormant = DISABLED_TIME;
          for (i = 1; i < CAOAWorld::MAX_PLAYERS; i++)
            if (g_pcWorld->m_acSelf[i].m_bActive)
              g_pcComm->SendDisableObject(i, (unsigned short)m_dwNetId,
                                          DISABLED_TIME);
        }
        break;
      case DEATH_NEVER:
        return false;
      default:
        g_cLog.Printf(
            "WARNING: CObject::DoSimpleDamage default case reached [%d]",
            m_dwDeathType);
        break;
    }
    g_cLog.Printf((const char*)cText);
    return true;
  }
  return false;
}

// FUNCTION: AOA_2_8_0 0x49E850
// ?ToggleSequentialFire@CGameShip@@QAEXXZ
void CGameShip::ToggleSequentialFire() {
  m_bSequentialFire = !m_bSequentialFire;
}

#if AOA_VERSION >= AOA_2_9_2
// FUNCTION: AOA_2_9_2 0x49C3D0
// ?GetPlayerCharacter@CGameShip@@QAEPAVCPlayerCharacter@@_N@Z
CPlayerCharacter* CGameShip::GetPlayerCharacter(bool bMake) {
  if (!m_pcPlayerCharacter && bMake) m_pcPlayerCharacter = new CPlayerCharacter;
  return m_pcPlayerCharacter;
}

// FUNCTION: AOA_2_9_2 0x49C450
// ?GetCharacter@CGameShip@@QAEPAUSCharacter@@_N@Z
SCharacter* CGameShip::GetCharacter(bool bMake) {
  if (!m_psCharacter && bMake) m_psCharacter = new SCharacter;
  return m_psCharacter;
}

// FUNCTION: AOA_2_9_2 0x49C490
// ?FreeCharacter@CGameShip@@QAEXXZ
void CGameShip::FreeCharacter() { SAFE_DELETE(m_psCharacter); }
#endif

// FUNCTION: AOA_2_8_0 0x49E870
// ?FreeMission@CGameShip@@QAEXXZ
void CGameShip::FreeMission() { SAFE_DELETE(m_psMission); }

// FUNCTION: AOA_2_8_0 0x49E8D0
// ?GetAutoPilot@CGameShip@@QAEPAVCAutoPilot@@XZ
CAutoPilot* CGameShip::GetAutoPilot() {
  if (!m_pcAutoPilot) m_pcAutoPilot = new CAutoPilot;
  return m_pcAutoPilot;
}

// FUNCTION: AOA_2_8_0 0x49E940
// ?GetLifeLeft@CGameShip@@QAEKXZ
DWORD CGameShip::GetLifeLeft() {
  if (m_dwLifeEnd == 0u) return 0u;
  return m_dwLifeEnd - g_pcTime->m_dwNow;
}

// FUNCTION: AOA_2_8_0 0x49E960
// ?GetShields@CGameShip@@QAEHXZ
int CGameShip::GetShields() {
#if AOA_VERSION >= AOA_2_8_2
  if (m_bSimpleDamage) return (int)m_fShield;
#endif
  return m_iShields;
}

// FUNCTION: AOA_2_8_0 0x49E970
// ?GetDamageLevel@CGameShip@@QAECXZ
signed char CGameShip::GetDamageLevel() {
  if (this == g_pcWorld->GetSelf()) {
    if (g_pcWorld->m_bServer) {
      g_cLog.Printf("WARNING: CObject::GetDamageLevel() thinks its a PC!");
      return m_cDamageLevel;
    }
    return m_pcSceneObj->GetLevelPercent(LEVEL_OF_ALL);
  }
  if (g_pcWorld->m_bOffline && m_pcSceneObj)
    return m_pcSceneObj->GetLevelPercent(LEVEL_OF_ALL);
  if (m_pcSceneObj && m_pcSceneObj->m_iObjClass == OBJCLASS_CAPSHIP)
    return m_pcSceneObj->GetLevelPercent(LEVEL_OF_ALL);
  if (m_bSimpleDamage)
    return (signed char)(m_fShield / m_fMaxShield * PERCENT_PER_WHOLE);
  return m_cDamageLevel;
}

// FUNCTION: AOA_2_8_0 0x49EA10
// ?GetECM@CGameShip@@QAEMXZ
float CGameShip::GetECM() {
  if (m_bHasECM) return m_fECM;
  CShipSystem* pcSystem = m_pcSceneObj->Get(ceSystemECM);
  if (pcSystem)
    return (float)sqrt(pcSystem->m_fCurrentCharge) / ECM_ROOT_DIVISOR;
  return 0.0f;
}

// FUNCTION: AOA_2_8_0 0x49EA50
// ?GetECCM@CGameShip@@QAEMXZ
float CGameShip::GetECCM() {
  if (m_bHasECCM) return m_fECCM;
  CShipSystem* pcSystem = m_pcSceneObj->Get(ceSystemScanner);
  if (pcSystem)
    return (float)sqrt(pcSystem->m_fCurrentCharge) / ECM_ROOT_DIVISOR;
  return 0.0f;
}

// FUNCTION: AOA_2_8_0 0x49EA90
// ?SetAttacker@CGameShip@@QAEXK@Z
void CGameShip::SetAttacker(DWORD dwNetId) {
  m_dwKiller = dwNetId;
  m_dwKillerTime = g_pcTime->m_dwNow;
}

// FUNCTION: AOA_2_8_0 0x49EAB0
// ?SetLifeTime@CGameShip@@QAEXK@Z
void CGameShip::SetLifeTime(DWORD dwTime) {
  if (dwTime == 0u)
    m_dwLifeEnd = 0u;
  else
    m_dwLifeEnd = g_pcTime->m_dwNow + dwTime;
}

// FUNCTION: AOA_2_8_0 0x49EAE0
// ?SetVesselNames@CGameShip@@QAEXPBD0@Z
void CGameShip::SetVesselNames(const char* pcVessel, const char* pcDatabase) {
  m_cDatabaseName = pcDatabase;
  m_cVesselName = pcVessel;
}

// FUNCTION: AOA_2_8_0 0x49EB10
// ?SetName@CGameShip@@QAEXPBDH@Z
void CGameShip::SetName(const char* pcName, int iNotify) {
  if (g_pcWorld && iNotify == SETNAME_TELL_VIEWS) {
    g_pcWorld->SetObjectName(this, pcName);
    return;
  }
  memset(m_szName, 0, sizeof(m_szName));
  memset(m_szUpperName, 0, sizeof(m_szUpperName));
  int iLen = strlen(pcName);
  for (int i = 0; i < iLen; i++) {
    m_szName[i] = pcName[i];
    m_szUpperName[i] = toupper(pcName[i]);
  }
}

// How far two points are apart.
inline double Distance(const D3DVECTOR& vA, const D3DVECTOR& vB) {
  return sqrt((float)((vA.x - vB.x) * (vA.x - vB.x)) +
              (float)((vA.y - vB.y) * (vA.y - vB.y)) +
              (float)((vA.z - vB.z) * (vA.z - vB.z)));
}

// FUNCTION: AOA_2_8_0 0x49EBA0
// ?ComputeEW@CGameShip@@QAEXXZ
void CGameShip::ComputeEW() {
  if (g_pcWorld->m_bServer || !m_pcSceneObj) return;
  CScannerSystemData* pcSystem =
      (CScannerSystemData*)m_pcSceneObj->Get(ceSystemScanner);
  if (!pcSystem) return;
  CGameShip* pcShip = g_pcWorld->m_pcTargets->GetFocusShip();
  if (!pcShip) {
    pcSystem->m_fCap = 0;
    return;
  }
  float fECM = pcShip->GetECM();
  float fRange = g_pcWorld->GetECCMRange(
      Distance(g_pcWorld->GetSelf()->m_sState.m_vPos, pcShip->m_sState.m_vPos),
      fECM, pcShip->m_sState.m_fSpeed, -1.0f);
  pcSystem->m_fCap = fRange * fRange * ECCM_ENERGY_PER_RANGE_SQ;
}

#if AOA_VERSION < AOA_2_9_2
// FUNCTION: AOA_2_8_0 0x49ECA0
// ?SetGroup@CGameShip@@QAEXPAUSMissionGroup@@K@Z
void CGameShip::SetGroup(SMissionGroup* psGroup, DWORD dwMissionId) {
  m_psMissionGroup = psGroup;
  m_dwMissionId = dwMissionId;
}
#endif

// FUNCTION: AOA_2_8_0 0x49ECC0
// ?SetMission@CGameShip@@QAEXPBUSShipMission@@@Z
void CGameShip::SetMission(const SShipMission* psData) {
  FreeMission();
  m_psMission = new SShipMission;
  *m_psMission = *psData;
}

// FUNCTION: AOA_2_8_0 0x49EDA0
// ?SetDisposition@CGameShip@@QAEXH@Z
void CGameShip::SetDisposition(int iDisposition) {
  m_iDisposition = iDisposition;
  int iSlot;
  switch (iDisposition) {
    case DISP_FRIENDLY:
      iSlot = DISPSLOT_FRIENDLY;
      break;
    case DISP_UNFRIENDLY:
      iSlot = DISPSLOT_UNFRIENDLY;
      break;
    case DISP_NEUTRAL:
      iSlot = DISPSLOT_NEUTRAL;
      break;
    case DISP_HOSTILE:
      iSlot = DISPSLOT_HOSTILE;
      break;
    case DISP_ALLIED:
      iSlot = DISPSLOT_ALLIED;
      break;
    default:
      iSlot = DISPSLOT_NONE;
      break;
  }
  m_iDispSlot = iSlot;
}

// FUNCTION: AOA_2_8_0 0x49EE20
// ?SetDispSlot@CGameShip@@QAEXH@Z
void CGameShip::SetDispSlot(int iSlot) {
  m_iDispSlot = iSlot;
  int iDisposition;
  switch (iSlot) {
    case DISPSLOT_FRIENDLY:
      iDisposition = DISP_FRIENDLY;
      break;
    case DISPSLOT_UNFRIENDLY:
      iDisposition = DISP_UNFRIENDLY;
      break;
    case DISPSLOT_NEUTRAL:
      iDisposition = DISP_NEUTRAL;
      break;
    case DISPSLOT_HOSTILE:
      iDisposition = DISP_HOSTILE;
      break;
    case DISPSLOT_ALLIED:
      iDisposition = DISP_ALLIED;
      break;
    default:
      iDisposition = DISP_NONE;
      break;
  }
  m_iDisposition = iDisposition;
}

// FUNCTION: AOA_2_8_0 0x49EEA0
// ?SetAttitudeByTeam@CGameShip@@QAEXPAVCTeam@@@Z
void CGameShip::SetAttitudeByTeam(CTeam* pcSelfTeam) {
  if (pcSelfTeam == m_pcTeam)
    SetDispSlot(m_iOwnTeamSlot);
  else
    SetDispSlot(m_iOtherTeamSlot);
}

// FUNCTION: AOA_2_8_0 0x49EF60
// ?AllocLoadTimes@CGameShip@@QAEXI@Z
void CGameShip::AllocLoadTimes(unsigned int uCount) {
  SAFE_DELETE_ARRAY(m_pdwLoadTimes);
  m_pdwLoadTimes = new DWORD[uCount];
  for (unsigned int i = 0u; i < uCount; i++) m_pdwLoadTimes[i] = 0u;
}

// FUNCTION: AOA_2_8_0 0x49EFC0
// ?SetTerrainExtraInfo@CGameShip@@QAEXPBUSTerrainExtraInfo@@@Z
void CGameShip::SetTerrainExtraInfo(const STerrainExtraInfo* psT) {
  if (!psT) {
    g_cLog.Printf("WARNING ::SetTerrainExtraInfo psT NULL");
    return;
  }
  SAFE_DELETE(m_psTerrainExtra);
  m_psTerrainExtra = new STerrainExtraInfo;
  *m_psTerrainExtra = *psT;
}

// what ProcessKinetics gets
#if AOA_VERSION >= AOA_2_8_2
#define KINETICS_OF_THIS this
#else
#define KINETICS_OF_THIS &m_sState
#endif

// Moves any ship but the own one between two messages, with the ping of its
// player.
// FUNCTION: AOA_2_8_0 0x49F030
// ?PredictState@CGameShip@@UAEXXZ
void CGameShip::PredictState() {
  if (m_pcSceneObj && m_pcSceneObj->m_iObjClass == OBJCLASS_CAPSHIP)
    m_pcSceneObj->TickSystems();
  UpdateTimers(m_dwFrameTime);
  if (m_bChaseTarget) return;
  m_sState.m_fEngineOutput = 1.0f;
  if (m_bTerrain) {
    switch (m_iTerrainType) {
      case TERRAIN_SOLID:
      case TERRAIN_TURRET:
      case TERRAIN_PASSABLE:
      case TERRAIN_FLAG: {
        DWORD dwPing = m_dwPing;
        if (!dwPing) dwPing = g_pcWorld->GetSelf()->m_dwPing;
        g_pcFlightEngine->ProcessKinetics(KINETICS_OF_THIS, (float)dwPing,
                                          false, -1.0f);
        break;
      }
      case TERRAIN_SAFE_ZONE:
      case TERRAIN_HEAT_ZONE:
      case TERRAIN_RADIATION_ZONE:
      case TERRAIN_POWERUP_ZONE:
      case TERRAIN_WARPGATE:
        break;
      default:
        return;
    }
  } else if (m_bMissile) {
    if (g_pcWorld->m_bServer)
      g_pcFlightEngine->ProcessKinetics(KINETICS_OF_THIS,
                                        (float)g_pcWorld->GetSelf()->m_dwPing,
                                        false, -1.0f);
    else
      g_pcFlightEngine->ProcessKinetics(
          KINETICS_OF_THIS, (float)g_pcWorld->GetSelf()->m_dwPing, true, -1.0f);
  } else if (m_pcGfxObj) {
#if AOA_VERSION >= AOA_2_9_2
    if (this == g_pcViewShip) {
      g_pcFlightEngine->ProcessKinetics(this, VIEW_SHIP_PING, true, -1.0f);
      return;
    }
#endif
    DWORD dwPing = m_dwPing;
    if (!dwPing) dwPing = g_pcWorld->GetSelf()->m_dwPing;
    g_pcFlightEngine->ProcessKinetics(KINETICS_OF_THIS, (float)dwPing, false,
                                      m_pcGfxObj->GetDist());
  } else {
    DWORD dwPing = m_dwPing;
    if (!dwPing) dwPing = g_pcWorld->GetSelf()->m_dwPing;
    g_pcFlightEngine->ProcessKinetics(KINETICS_OF_THIS, (float)dwPing, false,
                                      -1.0f);
  }
}

// FUNCTION: AOA_2_8_0 0x49F1A0
// ?SetEnabled@CGameShip@@QAEX_N@Z
void CGameShip::SetEnabled(bool bOn) {
  m_bEnabled = bOn;
  m_pcGfxObj->SetEnabled(bOn);
}

// FUNCTION: AOA_2_8_0 0x49F1C0
// ?SetShieldPercent@CGameShip@@QAEXM@Z
void CGameShip::SetShieldPercent(float fPercent) {
  m_fShield = fPercent;
  if (fPercent > m_fMaxShield) m_fMaxShield = fPercent;
}

// FUNCTION: AOA_2_8_0 0x49F1F0
// ?UpdateSelf@CGameShip@@QAEXXZ
void CGameShip::UpdateSelf() {
  int iTime = m_dwFrameTime;
  UpdateTimers(iTime);
  // the bounty grows only near other players and shrinks in a safe zone
  if (m_bSelfNear) {
    if (m_bInSafeZone) {
      m_fBounty -= g_pcWorld->m_fBountyPerSecond * (iTime / MS_PER_SECOND_F);
      if (m_fBounty < 0.0f) m_fBounty = 0.0f;
    } else if (m_bPrivMode)
      m_fBounty = 0.0f;
    else
      m_fBounty += g_pcWorld->m_fBountyPerSecond * (iTime / MS_PER_SECOND_F);
  }
  if (m_bChaseTarget) return;
  // a ship that has to stay in a safe zone goes back to the nearest one
  if (m_bHeldInZone && !m_bInSafeZone) {
    float fX, fY, fZ;
    g_pcWorld->m_pcZones->GetNearestSafeZone(&m_sState, &fX, &fY, &fZ);
    m_sState.SetPos(fX, fY, fZ);
    m_sState.SetVelocity(0, 0, 0);
  }
#if AOA_VERSION >= AOA_2_9_2
  if (m_bImmobile) {
    m_sState.SetVelocity(0, 0, 0);
    m_sState.m_vAccel.x = 0.0f;
    m_sState.m_vAccel.y = 0.0f;
    m_sState.m_vAccel.z = 0.0f;
  } else
#else
  if (m_bImmobile) m_sState.SetVelocity(0, 0, 0);
#endif
    g_pcFlightEngine->ProcessKinetics(KINETICS_OF_THIS, (float)m_dwPing, false,
                                      -1.0f);
#if AOA_VERSION >= AOA_2_9_2
  // tells the pilot how far the torpedo is
  if (m_pcSceneObj && m_pcSceneObj->m_bArming &&
      m_pcSceneObj->m_iArmTime >= 0) {
    char acText[ARM_TEXT_LEN];
    if (m_pcSceneObj->GetArmTime() / MS_PER_SECOND < m_iArmText) {
      m_iArmText = m_pcSceneObj->GetArmTime() / MS_PER_SECOND;
      if (m_iArmText > 0)
        sprintf(acText, "%d seconds until torpedo armed", m_iArmText);
      else
        sprintf(acText, "Torpedo fully armed", m_iArmText);
      ShowSceneMessage(acText);
    }
    CGameShip* pcTarget = g_pcWorld->m_pcTargets->GetFocusShip();
    if (m_iArmText == 0 && pcTarget && pcTarget->m_pcGfxObj) {
      float fRange = g_pcWorld->m_fTorpedoRangeTime;
      if (g_pcTime->m_dwNow > m_dwNextRangeText) {
        if (pcTarget->m_pcGfxObj->m_fTimeToMeet > fRange) {
          m_dwNextRangeText = g_pcTime->m_dwNow + MS_PER_SECOND;
          sprintf(acText, "Torpedo range in %.0f seconds",
                  pcTarget->m_pcGfxObj->m_fTimeToMeet - fRange);
          ShowSceneMessage(acText);
        } else
          ShowSceneMessage("Target in range");
      }
    }
  }
#endif
  // a damaged engine gives less thrust
  CShipSystem* pcEngine = m_pcSceneObj->Get(ceSystemEngine);
  if (pcEngine) {
    m_sState.m_fEngineOutput = pcEngine->m_fLevel / pcEngine->m_fMax;
    if (m_sState.m_fEngineOutput < LEAST_ENGINE_POWER)
      m_sState.m_fEngineOutput = LEAST_ENGINE_POWER;
  }
  if (this == g_pcWorld->GetSelf())
    m_pcTargetShip =
        (CPlayer*)g_pcWorld->m_pcTargets->GetEntry(TARGETWINDOW_CURRENT);
  // what the ECM of the ships in the target windows takes off our lock
  for (int i = 0; i < g_pcWorld->m_pcTargets->m_ucEntries; i++) {
    CGameShip* pcShip = g_pcWorld->FindShipByNetId(
        g_pcWorld->m_pcTargets->m_pdwWindowTarget[(BYTE)i]);
    if (pcShip) {
      float fECM = pcShip->GetECM();
      float fECCM = g_pcWorld->GetSelf()->GetECCM();
      pcShip->m_fECMShift =
          g_pcWorld->GetECMShift(Distance(g_pcWorld->GetSelf()->m_sState.m_vPos,
                                          pcShip->m_sState.m_vPos),
                                 fECCM, fECM, pcShip->m_sState.m_fSpeed, -1.0f);
    }
  }
  // fly with the target ship's velocity
  if ((m_sState.m_dwControls & CONTROL_MATCH_SPEED) &&
      g_pcWorld->m_pcTargets->GetFocusShip()) {
    g_pcFlightEngine->GetNoseCosine(&m_sState, &m_sState);
    CAOATarget* pcTargets = g_pcWorld->m_pcTargets;
    g_pcFlightEngine->GetNoseCosine(&pcTargets->GetFocusShip()->m_sState,
                                    &pcTargets->GetFocusShip()->m_sState);
    g_pcFlightEngine->GetNoseCosine(
        &m_sState, &g_pcWorld->m_pcTargets->GetFocusShip()->m_sState);
    m_sState.m_vTargetVelocity.x =
        g_pcWorld->m_pcTargets->GetFocusShip()->m_sState.m_vTargetVelocity.x;
    m_sState.m_vTargetVelocity.y =
        g_pcWorld->m_pcTargets->GetFocusShip()->m_sState.m_vTargetVelocity.y;
    m_sState.m_vTargetVelocity.z =
        g_pcWorld->m_pcTargets->GetFocusShip()->m_sState.m_vTargetVelocity.z;
  }
  if (m_pcSceneObj) m_pcSceneObj->ProcessTick(m_bInSafeZone);
  // Docked: every now and then some shield and one repaired system. A custom
  // vessel is put on once per dock; any other ship gets missiles.
  if (m_bDocked && g_pcTime->m_dwNow > m_dwNextRepair) {
    bool bRepaired = false;
    m_dwNextRepair = g_pcTime->m_dwNow + DOCK_REPAIR_TIME;
    SSelfShipData* psData =
        (SSelfShipData*)g_pcWorld->GetSelf()->m_pvCustomVessel;
    if (psData) {
      if (!g_pcWorld->GetSelf()->m_bRefitted) {
        g_pcWorld->GetSelf()->m_bRefitted = true;
        g_pcWorld->ChangeObjectVesselCustom(g_pcWorld->GetSelf(), psData);
      }
    } else {
      CSceneObj* pcSystems = m_pcSceneObj;
      CMountSystemData* pcMount =
          (CMountSystemData*)pcSystems->GetFirstMount(OBJCLASS_MISSILE);
      bool bLoaded = false;
      for (; pcMount; pcMount = (CMountSystemData*)pcSystems->GetNextMount()) {
        for (CMountSlot* pcSlot = pcMount->FindSlot(OBJCLASS_MISSILE); pcSlot;
             pcSlot = pcMount->GetNextSlot()) {
          if (pcSlot->m_iLoaded < pcSlot->m_iCapacity) {
            pcSlot->AddLoaded(pcSlot->m_iLoaded + 1);
            bLoaded = true;
            bRepaired = true;
          }
        }
        if (bLoaded) break;
      }
    }
    CShipSystem* pcShield = m_pcSceneObj->FindByName("Shield");
    if (pcShield && pcShield->GetLevel() < pcShield->GetMax()) {
      pcShield->m_fLevel += DOCK_SHIELD;
      if (pcShield->m_fLevel > pcShield->GetMax())
        pcShield->m_fLevel = pcShield->GetMax();
      bRepaired = true;
    }
    CSceneObj* pcSystems = m_pcSceneObj;
    if (pcSystems) {
      pcSystems->m_fRepairRate = DOCK_REPAIR_RATE;
      pcSystems->m_fMaxRepair = DOCK_REPAIR_POINTS;
      pcSystems->m_fRepairPoints = DOCK_REPAIR_POINTS;
      pcSystems->m_fAutoRepairPoint = 0.0f;
      int iLeft = 1;
      for (CPtrDNode<CShipSystem>* pcNode = pcSystems->m_cSystems.m_pcFirstNode;
           pcNode; pcNode = pcNode->m_pcNext) {
        CShipSystem* pcSystem = pcNode->m_pcItem;
        if (pcSystem->GetLevel() < pcSystem->GetMax() &&
            pcSystem->m_iType != ceSystemShield) {
          pcSystem->m_fLevel = pcSystem->GetMax();
          ShowSceneMessage("Systems Repaired");
          bRepaired = true;
          if (--iLeft == 0) break;
        }
      }
    }
    if (bRepaired) g_pcSound->Play(ceSoundGASUP, false, true);
  }
}

// FUNCTION: AOA_2_8_0 0x49F8B0
// ??0CPlayer@@QAE@XZ
CPlayer::CPlayer() {
  m_pvUnusedBuffer = NULL;
  m_ucLastSender = 0u;
  m_pcPlayer = NULL;
  m_pcNet = NULL;
  m_fCareDistance = CARE_DISTANCE;
  m_pcTarget = NULL;
  m_bPlayerInfoSet = false;
  m_bUnusedB = false;
  m_bOnline = false;
  m_bUnusedC = false;
  m_iDisposition = DISP_HOSTILE;
  m_iDispSlot = DISPSLOT_HOSTILE;
  m_iOwnTeamSlot = DISPSLOT_ALLIED;
  m_iOtherTeamSlot = DISPSLOT_HOSTILE;
  m_pcRetryIds = new CRecentIds(RETRY_IDS_KEPT);
  m_cVersion.Format("%03d%03d%03d", g_iVersionMajor, g_iVersionMinor,
                    g_iVersionBuild);
  m_dwActiveSquad = 0u;
  m_pdwSquads = NULL;
  m_uSquads = 0u;
  m_dwUnusedB = 0u;
  m_bPlayer = true;
  m_bSimpleDamage = false;
  m_bRetries = true;
  m_pvCustomVessel = NULL;
  m_bRefitted = false;
}

// SYNTHETIC: AOA_2_8_0 0x49FA00
// ??_GCPlayer@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x49FA20
// ??1CPlayer@@UAE@XZ
CPlayer::~CPlayer() {
  SAFE_DELETE(m_pcNet);
  SAFE_DELETE(m_pcPlayer);
  SAFE_DELETE(m_pvUnusedBuffer);
  SAFE_DELETE(m_pcRetryIds);
  SAFE_DELETE_ARRAY(m_pdwSquads);
  SAFE_DELETE(m_pvCustomVessel);
}

// FUNCTION: AOA_2_8_0 0x49FB30
// ?Activate@CPlayer@@UAEXXZ
void CPlayer::Activate() {
  CGameShip::Activate();
  if (g_pcWorld->m_bServer && !m_pcNet) m_pcNet = new CGameNet;
  m_pcRetryIds->Reset();
}

// Four small setters. That Reset calls them shows only in 2.8.2, where the call
// of SetName in SetPlayerInfo gets too small a share to be expanded.
static inline void SetTeamSlots(CPlayer* pcPlayer, int iOwn, int iOther) {
  pcPlayer->m_iOwnTeamSlot = iOwn;
  pcPlayer->m_iOtherTeamSlot = iOther;
}
static inline void ClearSquads(CPlayer* pcPlayer) {
  pcPlayer->m_dwActiveSquad = 0u;
  SAFE_DELETE_ARRAY(pcPlayer->m_pdwSquads);
  pcPlayer->m_uSquads = 0u;
}
static inline void SetRetries(CPlayer* pcPlayer, bool bOn) {
  pcPlayer->m_bRetries = bOn;
}
static inline void SetRefitted(CPlayer* pcPlayer, bool bOn) {
  pcPlayer->m_bRefitted = bOn;
}

// FUNCTION: AOA_2_8_0 0x49FC10
// ?Reset@CPlayer@@UAEXXZ
void CPlayer::Reset() {
  CGameShip::Reset();
  m_bPlayerInfoSet = false;
  m_pcTarget = NULL;
  m_fCareDistance = CARE_DISTANCE;
  m_iDisposition = DISP_HOSTILE;
  m_iDispSlot = DISPSLOT_HOSTILE;
  m_bUnusedB = false;
  m_bUnusedC = false;
  m_bOnline = false;
  SAFE_DELETE(m_pvUnusedBuffer);
  CGamePlayer cPlayer;
  memset(&cPlayer, 0, sizeof(cPlayer));
  sprintf(cPlayer.m_szName, "!cleared!");
  SetPlayerInfo(&cPlayer);
  if (m_pcNet) m_pcNet->Reset();
  if (m_psUnusedTable) m_psUnusedTable->Reset();
  SetTeamSlots(this, DISPSLOT_ALLIED, DISPSLOT_HOSTILE);
  m_pcRetryIds->Reset();
  ClearSquads(this);
  m_dwNextRepair = 0u;
  m_dwUnusedB = 0u;
  SetRetries(this, true);
  SetRefitted(this, false);
}

#if AOA_VERSION < AOA_2_9_2
// FUNCTION: AOA_2_8_0 0x49FD40
// ?SetSquadList@CPlayer@@QAEXPAKH@Z
void CPlayer::SetSquadList(DWORD* padwSquads, int iCount) {
  SAFE_DELETE_ARRAY(m_pdwSquads);
  g_cLog.Printf("CPlayer::SetSquadList [%ld] entries", iCount);
  SAFE_DELETE_ARRAY(m_pdwSquads);
  m_uSquads = 0u;
  m_dwActiveSquad = 0u;
  if (iCount) {
    m_pdwSquads = new DWORD[iCount];
    m_uSquads = iCount;
    for (unsigned int i = 0u; i < m_uSquads; i++) {
      g_cLog.Printf("[%ud]", padwSquads[i]);
      if (padwSquads[i] & SQUAD_ACTIVE)
        m_dwActiveSquad = padwSquads[i] & ~SQUAD_ACTIVE;
      m_pdwSquads[i] = padwSquads[i] & ~SQUAD_ACTIVE;
    }
  } else if (m_pcPlayer) {
    m_pcPlayer->m_dwSquad = 0u;
    m_pcPlayer->m_dwFlags &= ~PLAYER_SQUAD_LEADER;
  }
}
#endif

// FUNCTION: AOA_2_8_0 0x49FE40
// ?IsPlayer@CGameShip@@UAE_NXZ
INLINE_FROM_2_9_2 bool CGameShip::IsPlayer() { return false; }

INLINE_FROM_2_9_2 bool CGameShip::IsOnline()  // folded into 0x49FE40
{
  return false;
}

// FUNCTION: AOA_2_8_0 0x49FE50
// ?GetEligibleSquadList@CPlayer@@QAEPAKPAI@Z
DWORD* CPlayer::GetEligibleSquadList(unsigned int* puEntries) {
  if (!puEntries) {
    g_cLog.Printf("PANIC CPlayer::GetEligibleSquadList puEntries NULL");
    return NULL;
  }
  *puEntries = m_uSquads;
  return m_pdwSquads;
}

// FUNCTION: AOA_2_8_0 0x49FE80
// ?SetPlayerInfo@CPlayer@@QAEXPAVCGamePlayer@@@Z
void CPlayer::SetPlayerInfo(CGamePlayer* pPlayer) {
  if (m_bPlayerInfoSet) return;
#if AOA_VERSION < AOA_2_8_2
  g_cLog.Printf("CPlayer::SetPlayerInfo squad[%ld]", pPlayer->m_dwSquad);
#endif
  SAFE_DELETE(m_pcPlayer);
  m_pcPlayer = new CGamePlayer;
  *m_pcPlayer = *pPlayer;
  SetName(m_pcPlayer->m_szName, SETNAME_TELL_VIEWS);
#if AOA_VERSION < AOA_2_8_2
  if (pPlayer->m_dwSquad) {
    CSquadInfo* psSquad =
        g_pcWorld->GetSquadMgr()->FindSquadById(pPlayer->m_dwSquad);
    if (psSquad) m_cSquadName = psSquad->m_cName;
  }
#endif
}

// FUNCTION: AOA_2_8_0 0x49FFB0
// ?IsOnline@CPlayer@@UAE_NXZ
INLINE_FROM_2_9_2 bool CPlayer::IsOnline() { return m_bOnline; }

// Compiled from the headers (inlines, template members and deleting
// destructors).
// FUNCTION: AOA_2_8_0 0x49E8A0
// ??1SShipMission@@QAE@XZ
// FUNCTION: AOA_2_8_0 0x49FFA0
// ??1SSystemDamageList@@QAE@XZ

void CPlayer::UpdateWatching()  // folded into 0x448020
{}
