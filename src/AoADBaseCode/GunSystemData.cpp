#line 2 "D:\\dv\\aoa\\Src\\AoADBaseCode\\GunSystemData.cpp"
#if AOA_VERSION >= AOA_2_9_2
#line 2 "C:\\dv\\aoa\\Src\\AoADBaseCode\\GunSystemData.cpp"
#endif
// The gun system (original Z:\Src\AoADBaseCode\GunSystemData.cpp, linked
// right after AoA_ShipSystem.cpp).

// the headers below need these first
#include "LogFile.hpp"
#include "Str.hpp"
#include "WinTypes.hpp"

#include "GunSystemData.hpp"
#include "Random.hpp"
#include "Timer.hpp"

#define NO_REFIRE_TIME 999999u  // until the gun was charged twice
#define UNUSED_NEAR_BOX 600.0f, 600.0f, 600.0f
#define UNUSED_FAR_BOX 1800.0f, 1800.0f, 1800.0f
#define LAST_GUN_GRADE GUNGRADE_G460
#define LAST_CANNON_GRADE GUNGRADE_C850
#define GUN_POWER 2.0f
#define GUN_LEVELS 2u  // hits until the gun is destroyed
#define CALIBER_PER_CANNON_LEVEL 150u
#define CALIBER_PER_TURRET_LEVEL 80u
// Cannons and turrets don't take these from the table of grades.
#define HEAVY_MUZZLE_SPEED 3800u
#define HEAVY_HEAT_PER_SHOT 175
#define HEAVY_COOLING 130
#define HEAVY_HEAT_WARM 800
#define HEAVY_HEAT_HIGH 1000
#define HEAVY_SHOT_LIFE 6700u
#define MAX_COOLING_STEP 1000.0f          // ms, a longer pause doesn't cool
#define OVERHEATED_COOLING (1.0f / 3.0f)  // a gun over its limit cools slower
#define HEAT_ZONE_COOLING 0.5f            // and one in a heat zone
// ms before the end of its reload a gun counts as ready
#define READY_MARGIN 500
#define GUNDATA_VER_SOUNDS 2u
#define GUNDATA_VER_GUN_TYPE 3u
#define MAX_RELOADS_AHEAD 10.0f
#define RELOAD_SPREAD 201.0f  // ms, 0 to 200 at random
#define CHARGE_SLACK 0.8f     // energy that may be missing for a shot

extern CTimer* g_pcTime;  // 0x5E350C
// GLOBAL: AOA_2_8_0 0x5E4284
DWORD g_dwGunsFiring;  // the own ship's gun groups that fire, a bit each
#if AOA_VERSION >= AOA_2_9_2
DWORD g_dwUnread13;  // nothing in the exe refers to it
#else
DWORD g_adwUnused5[2];  // 0x5E4288 nothing in the exe refers to it
#endif

// Compiled from headers in this file:
#if AOA_VERSION >= AOA_2_9_2
// GUESS: not in the exe, the linker dropped it. Known from: "ECM" stands here
// in .data, between the texts of AoA_ShipSystem.cpp and this file's. Made up:
// the rest.
void SetECMName(CStr& rcName) { rcName = "ECM"; }
#endif

// FUNCTION: AOA_2_8_0 0x4DBBC0
// ?IsGunSystem@CGunSystemData@@UAE_NXZ
// FUNCTION: AOA_2_8_0 0x4DBBD0
// ?SetEnabled@CGunSystemData@@UAEX_N@Z
// SYNTHETIC: AOA_2_8_0 0x4DBBF0
// ??_GCGunSystemData@@UAEPAXI@Z
// SYNTHETIC: AOA_2_8_0 0x4DD710
// ??_ECGunSystemData@@WEA@AEPAXI@Z

// FUNCTION: AOA_2_8_0 0x4DBA30
// ??0CGunSystemData@@QAE@XZ
CGunSystemData::CGunSystemData() {
  Reset();
  SetGrade(GUNGRADE_NONE);
  m_dwRefireTime = NO_REFIRE_TIME;
  m_fMissing = 0;
  m_dwChargedAt = 0u;
  m_dwReadyAt = 0u;
  m_bTriggered = false;
  m_bTriggerToSend = false;
#if AOA_VERSION >= AOA_2_9_2
  m_bSlow = false;
#endif
  m_uGroups = (uint32)-1;
  m_dwOnGroups = 0u;
  m_iGrade = GUNGRADE_NONE;
  m_vUnusedNear.Set(UNUSED_NEAR_BOX);
  m_vUnusedFar.Set(UNUSED_FAR_BOX);
}

// FUNCTION: AOA_2_8_0 0x4DBC10
// ?GetCaliber@CGunSystemData@@QAEHXZ
// The number in the name of the gun's grade.
int CGunSystemData::GetCaliber() {
  switch (m_iGrade) {
    case GUNGRADE_G250:
      return 250;
    case GUNGRADE_G280:
      return 280;
    case GUNGRADE_G310:
      return 310;
    case GUNGRADE_G360:
      return 360;
    case GUNGRADE_G410:
      return 410;
    case GUNGRADE_G460:
      return 460;
    case GUNGRADE_C550:
      return 550;
    case GUNGRADE_C650:
      return 650;
    case GUNGRADE_C750:
      return 750;
    case GUNGRADE_C850:
      return 850;
  }
  return 1;
}

// FUNCTION: AOA_2_8_0 0x4DBC90
// ?Reset@CGunSystemData@@UAEXXZ
void CGunSystemData::Reset() {
  CShipSystem::Reset();
  m_dwGunType = ceSystemGun;
  m_dwNextShot = (DWORD)-1;
  m_sHeat = 0;
  m_fSentRate = 0;
  m_dwResetAt = g_pcTime->m_dwNow;
  m_cFireSound.Free();
  m_cUnusedSound.Free();
  m_bTurretFire = false;
  m_dwChargedAt = g_pcTime->m_dwNow;
  m_dwReadyAt = g_pcTime->m_dwNow;
  m_fRate = 0;
}

#include "SoundNames.hpp"

// FUNCTION: AOA_2_8_0 0x4DBD50
// ?SetGrade@CGunSystemData@@QAEXD@Z
void CGunSystemData::SetGrade(char cGrade) {
  int iGrade = cGrade;
  m_iGrade = iGrade;
  if (iGrade == GUNGRADE_NONE) SetEnabled(false);
  if (m_dwGunType != ceSystemTurret) {
    if (cGrade <= LAST_GUN_GRADE)
      m_dwGunType = ceSystemGun;
    else if (cGrade <= LAST_CANNON_GRADE)
      m_dwGunType = ceSystemCannon;
  }
  // the values of the grade
  m_fMaxCharge = g_asGunGrades[iGrade].fMaxCharge;
  m_fDesiredCharge = g_asGunGrades[iGrade].fMaxCharge;
  m_fBaseCharge = GUN_POWER;
  m_fMaxChargePerSec = g_asGunGrades[iGrade].fMaxChargePerSec;
  m_sHeatPerShot = g_asGunGrades[iGrade].sHeatPerShot;
  m_sCooling = g_asGunGrades[iGrade].sCooling;
  m_sHeatWarm = g_asGunGrades[iGrade].sHeatWarm;
  m_sHeatHigh = g_asGunGrades[iGrade].sHeatHigh;
  m_usUnused = g_asGunGrades[iGrade].usUnused;
  m_usCracking = g_asGunGrades[iGrade].usCracking;
  m_fDeharm = g_asGunGrades[iGrade].fDeharm;
  m_usMuzzleSpeed = g_asGunGrades[iGrade].usMuzzleSpeed;
  m_usShotLife = g_asGunGrades[iGrade].usShotLife;
  CSoundNames cNames;
  cNames.GetNameByIndex(g_asGunGrades[iGrade].cSound, &m_cFireSound);

  // cannons and turrets have other ones, and levels that depend on the caliber
  unsigned int uMax;
  switch (m_dwGunType) {
    case ceSystemCannon:
      uMax = (unsigned int)GetCaliber() / CALIBER_PER_CANNON_LEVEL;
      m_usMuzzleSpeed = HEAVY_MUZZLE_SPEED;
      m_sHeatPerShot = HEAVY_HEAT_PER_SHOT;
      m_sCooling = HEAVY_COOLING;
      m_sHeatWarm = HEAVY_HEAT_WARM;
      m_sHeatHigh = HEAVY_HEAT_HIGH;
      m_usShotLife = HEAVY_SHOT_LIFE;
      break;
    case ceSystemTurret:
      uMax = (unsigned int)GetCaliber() / CALIBER_PER_TURRET_LEVEL;
      m_usMuzzleSpeed = HEAVY_MUZZLE_SPEED;
      m_sHeatPerShot = HEAVY_HEAT_PER_SHOT;
      m_sCooling = HEAVY_COOLING;
      m_sHeatWarm = HEAVY_HEAT_WARM;
      m_sHeatHigh = HEAVY_HEAT_HIGH;
      m_usShotLife = HEAVY_SHOT_LIFE;
      break;
    case ceSystemGun:
      uMax = GUN_LEVELS;
      break;
    default:
      uMax = GUN_LEVELS;
      break;
  }
  m_fLevel = m_fMax = (float)uMax;
  m_vUnusedNear.Set(UNUSED_NEAR_BOX);
  m_vUnusedFar.Set(UNUSED_FAR_BOX);
}

// FUNCTION: AOA_2_8_0 0x4DC0B0
// ?SetRate@CGunSystemData@@QAEXM@Z
void CGunSystemData::SetRate(float fRate) { m_fRate = fRate; }

// FUNCTION: AOA_2_8_0 0x4DC0C0
// ?Drain@CGunSystemData@@UAEXMPAM0@Z
void CGunSystemData::Drain(float fTime, float* pfUsed, float* pfWanted) {
  float fCool = fTime * MS_PER_SECOND_F;
  if (fCool <= MAX_COOLING_STEP) {
    if (m_dwGunType == ceSystemTurret)
      m_sHeat = 0;
    else {
      if (m_sHeat > m_sHeatHigh) fCool *= OVERHEATED_COOLING;
      if (m_bInHeatZone) fCool *= HEAT_ZONE_COOLING;
      float fSeconds = m_fLevel / m_fMax * fCool / MS_PER_SECOND_F;
      m_sHeat -= (short)(fSeconds * m_sCooling);
      if (m_sHeat < 0) m_sHeat = 0;
    }
  }
  *pfWanted = m_fDesiredCharge / m_fMaxCharge * m_fMaxChargePerSec * fTime;
  fTime *= m_fBaseCharge;
  *pfUsed = fTime;
  m_fMaxThisTick = *pfWanted - fTime;
  if (m_fMaxThisTick + m_fCurrentCharge > m_fMaxCharge)
    m_fMaxThisTick = m_fMaxCharge - m_fCurrentCharge;
  if (*pfUsed > m_fMaxThisTick)
    m_fPowerAppliedThisTick = m_fMaxThisTick;
  else
    m_fPowerAppliedThisTick = *pfUsed;
}

// FUNCTION: AOA_2_8_0 0x4DC1E0
// ?Tick@CGunSystemData@@UAEXM@Z
void CGunSystemData::Tick(float fTime) {
  if (m_iShotsLeft != 0) {
    if (m_bEnabled) {
      if (fTime > 0.0f &&
          m_fCurrentCharge + m_fPowerAppliedThisTick < m_fMaxCharge) {
        float fRate = (m_fMaxChargePerSec / m_fMaxCharge) *
                      (m_fPowerAppliedThisTick / (fTime * m_fMaxChargePerSec));
        if (fRate != 0.0f) m_fRate = fRate;
      }
      if (CheckCharged()) {
        DWORD dwNow = g_pcTime->m_dwNow;
        if (m_fMissing > 0.0f) {
          m_dwRefireTime = dwNow - m_dwChargedAt;
          m_dwReadyAt = m_dwRefireTime + dwNow;
        }
        m_dwChargedAt = dwNow;
      }
      m_fMissing = m_fMaxCharge - m_fCurrentCharge;
    }
    CShipSystem::Tick(fTime);
  }
}

// FUNCTION: AOA_2_8_0 0x4DC2C0
// ?OnShot@CGunSystemData@@QAEXXZ
void CGunSystemData::OnShot() {
  if (m_fRate == 0.0f) m_fRate = m_fMaxChargePerSec / m_fMaxCharge;
  if (m_iShotsLeft > 0) m_iShotsLeft--;
  m_dwNextShot = g_pcTime->m_dwNow - (int)(-MS_PER_SECOND_F / m_fRate);
  m_fCurrentCharge = 0.0f;
  m_sHeat += m_sHeatPerShot;
}

// FUNCTION: AOA_2_8_0 0x4DC330
// ?IsReady@CGunSystemData@@QAE_NXZ
// Enabled, and either charged or past its reload (within 500 ticks).
bool CGunSystemData::IsReady() {
  if (!m_bEnabled) return false;
  if (GetCurrentCharge() < GetMaxCharge()) {
    int iLeft = m_dwReadyAt - g_pcTime->m_dwNow;
    if (iLeft > READY_MARGIN || iLeft < 0) return false;
  }
  return true;
}

// FUNCTION: AOA_2_8_0 0x4DC370
// ?IsTriggered@CGunSystemData@@QAE_NXZ
bool CGunSystemData::IsTriggered() { return m_bTriggered; }

// FUNCTION: AOA_2_8_0 0x4DC380
// ?SetTriggered@CGunSystemData@@QAEX_N@Z
void CGunSystemData::SetTriggered(bool b) {
  if (b) m_bTriggerToSend = b;
  m_bTriggered = b;
}

// FUNCTION: AOA_2_8_0 0x4DC3A0
// ?SetGunState@CGunSystemData@@QAEXH_N@Z
void CGunSystemData::SetGunState(int iGroup, bool bOn) {
  if (iGroup >= 0) {
    SetBit(m_dwOnGroups, iGroup, bOn);
    SetTriggered(m_dwOnGroups != 0u);
  } else {
    SetTriggered(bOn);
  }
}

// FUNCTION: AOA_2_8_0 0x4DC410
// ?AddToGroup@CGunSystemData@@QAEXH@Z
void CGunSystemData::AddToGroup(int lGroup) {
#line LINE_IN(328, 328, 329)
  AOA_ASSERT(lGroup < 32);
  m_uGroups |= 1u << lGroup;
  if (g_dwGunsFiring & (1u << lGroup)) SetGunState(lGroup, true);
}

// FUNCTION: AOA_2_8_0 0x4DC4B0
// ?RemoveFromGroup@CGunSystemData@@QAEXH@Z
void CGunSystemData::RemoveFromGroup(int lGroup) {
#line LINE_IN(338, 338, 339)
  AOA_ASSERT(lGroup < 32);
  m_uGroups &= ~(1u << lGroup);
  if (g_dwGunsFiring & (1u << lGroup)) SetGunState(lGroup, false);
}

// FUNCTION: AOA_2_8_0 0x4DC550
// ?SaveConfig@CGunSystemData@@QAEXPAVCDataStream@@@Z
void CGunSystemData::SaveConfig(CDataStream* pcStream) {
  pcStream->Write((uint32)GUNCONFIGID);
  pcStream->Write((uint32)GUNCONFIGVER);
  pcStream->Write(m_uGroups);
}

// FUNCTION: AOA_2_8_0 0x4DC6C0
// ?LoadConfig@CGunSystemData@@QAE_NPAVCDataStream@@@Z
bool CGunSystemData::LoadConfig(CDataStream* pcStream) {
  uint32 uId;
  pcStream->Read(uId);
  if (uId != GUNCONFIGID) {
    pcStream->RewindWrite(sizeof(uId));
    return false;
  }
  uint32 uVer;
  pcStream->Read(uVer);
#line LINE_IN(365, 365, 366)
  AOA_ASSERT(uVer == GUNCONFIGVER);
  pcStream->Read(m_uGroups);
  return true;
}

// FUNCTION: AOA_2_8_0 0x4DC890
// ?Write@CGunSystemData@@UAEXPAVCDataStream@@@Z
void CGunSystemData::Write(CDataStream* pcStream) {
  CShipSystem::Write(pcStream);
  pcStream->Write((uint32)GUNDATAID);
  pcStream->Write((uint32)GUNDATAVER);
  uint32 uMark = pcStream->BeginBlock(sizeof(uint32));
  pcStream->Write(m_vUnusedNear);
  pcStream->Write(m_vUnusedFar);
  pcStream->Write(m_cFireSound);
  pcStream->Write(m_cUnusedSound);
  pcStream->Write((uint32)m_dwGunType);
  pcStream->EndBlock(uMark);
}

// FUNCTION: AOA_2_8_0 0x4DCBD0
// ?Read@CGunSystemData@@UAEXPAVCDataStream@@@Z
void CGunSystemData::Read(CDataStream* pcStream) {
  CShipSystem::Read(pcStream);
  if (pcStream->GetReadLeft() < sizeof(uint32)) return;
  uint32 uId;
  pcStream->Read(uId);
  if (uId != GUNDATAID) {
    pcStream->Rewind(sizeof(uId));
    return;
  }
  uint32 uVer;
  pcStream->Read(uVer);
  uint32 uSize;
  pcStream->Read(uSize);
  if (!VERSION_MAJOR(uVer)) {
    pcStream->Skip(uSize);
    return;
  }
  pcStream->Read(m_vUnusedNear);
  pcStream->Read(m_vUnusedFar);
  if (VERSION_MINOR(uVer) >= GUNDATA_VER_SOUNDS) {
    pcStream->Read(m_cFireSound);
    pcStream->Read(m_cUnusedSound);
  } else {
    m_cFireSound.Free();
    m_cUnusedSound.Free();
  }
  if (VERSION_MINOR(uVer) >= GUNDATA_VER_GUN_TYPE) {
    uint32 uKind;
    pcStream->Read(uKind);
    m_dwGunType = uKind;
  } else if (m_iGrade <= LAST_GUN_GRADE)
    m_dwGunType = ceSystemGun;
  else if (m_iGrade <= LAST_CANNON_GRADE)
    m_dwGunType = ceSystemCannon;
  else
    m_dwGunType = ceSystemTurret;
}

// FUNCTION: AOA_2_8_0 0x4DCF80
// ?CopyFrom@CGunSystemData@@UAEXPAVCShipSystem@@_N@Z
void CGunSystemData::CopyFrom(CShipSystem* pcSrc, bool bAll) {
  CShipSystem::CopyFrom(pcSrc, bAll);
  CShipSystem& cSys = *pcSrc;
#line LINE_IN(464, 464, 465)
  AOA_ASSERT(cSys.IsGunSystem());
  CGunSystemData& cGuns = (CGunSystemData&)cSys;
  m_dwOnGroups = cGuns.m_dwOnGroups;
  m_uGroups = cGuns.m_uGroups;
  m_vUnusedNear = cGuns.m_vUnusedNear;
  m_vUnusedFar = cGuns.m_vUnusedFar;
  m_iGrade = cGuns.m_iGrade;
  m_dwGunType = cGuns.m_dwGunType;
  m_cFireSound = cGuns.m_cFireSound;
  m_cUnusedSound = cGuns.m_cUnusedSound;
}

// Out-of-line copies of inline code that the linker kept from this obj:
// FUNCTION: AOA_2_8_0 0x4DCF50
// ?Free@CStr@@QAEXXZ

// FUNCTION: AOA_2_8_0 0x4DD070
// ?LoadGuns@CGunSystemData@@QAEXPBUSGunSystemRec@@@Z
void CGunSystemData::LoadGuns(const SGunSystemRec* pcRec) {
  m_iShotsLeft = -1;
  int iGrade = pcRec->cGrade;
  m_iGrade = iGrade;
  if (iGrade == GUNGRADE_NONE) SetEnabled(false);
  m_sHeatPerShot = pcRec->sHeatPerShot;
  m_sCooling = pcRec->sCooling;
  m_sHeatWarm = pcRec->sHeatWarm;
  m_sHeatHigh = pcRec->sHeatHigh;
  m_usUnused = pcRec->usUnused;
  m_usCracking = pcRec->usCracking;
  m_fDeharm = pcRec->fDeharm;
  m_usMuzzleSpeed = pcRec->usMuzzleSpeed;
  m_usShotLife = pcRec->usShotLife;
}

extern CRandom* g_pcRandom;  // 0x5E34EC

// FUNCTION: AOA_2_8_0 0x4DD100
// ?RandomizeReload@CGunSystemData@@QAEXXZ
// Ready again after ten reloads and up to 200 ms more at random.
void CGunSystemData::RandomizeReload() {
#if AOA_VERSION < AOA_2_9_2
  DWORD dwNow = g_pcTime->m_dwNow;
#endif
  float fRan = g_pcRandom->Ran1();
#if AOA_VERSION >= AOA_2_9_2
  DWORD dwNow = g_pcTime->m_dwNow;
#endif
  m_dwNextShot = dwNow - (int)(-MS_PER_SECOND_F / m_fRate * MAX_RELOADS_AHEAD) +
                 (int)(fRan * RELOAD_SPREAD);
}

// FUNCTION: AOA_2_8_0 0x4DD1B0
// ?SetDefinition@CGunSystemData@@UAEXPBUSShipSystemDef@@@Z
void CGunSystemData::SetDefinition(const SShipSystemDef* pcDef) {
  CShipSystem::SetDefinition(pcDef);
  LoadGuns(&pcDef->m_sGuns);
}

// FUNCTION: AOA_2_8_0 0x4DD250
// ?GetDefinition@CGunSystemData@@UAEXPAUSShipSystemDef@@@Z
void CGunSystemData::GetDefinition(SShipSystemDef* pcDef) {
  CShipSystem::GetDefinition(pcDef);
  memset(&pcDef->m_sGuns, 0, sizeof(pcDef->m_sGuns));
  SGunSystemRec& sGuns = pcDef->m_sGuns;
  sGuns.cGrade = (char)m_iGrade;
  sGuns.sHeatPerShot = m_sHeatPerShot;
  sGuns.sCooling = m_sCooling;
  sGuns.sHeatWarm = m_sHeatWarm;
  sGuns.sHeatHigh = m_sHeatHigh;
  sGuns.usUnused = m_usUnused;
  sGuns.usCracking = m_usCracking;
  sGuns.fDeharm = m_fDeharm;
  sGuns.usMuzzleSpeed = m_usMuzzleSpeed;
  sGuns.usShotLife = m_usShotLife;
}

// FUNCTION: AOA_2_8_0 0x4DD2F0
// ?IsReloaded@CGunSystemData@@QAE_NXZ
// Enabled and past its reload; a next shot more than ten reloads ahead (a
// clock change) is pulled back to one reload from now.
bool CGunSystemData::IsReloaded() {
#if AOA_VERSION >= AOA_2_9_2
  if (m_fRate == 0.0f) return false;
  float fReload = -MS_PER_SECOND_F / m_fRate;
  if (m_dwNextShot > g_pcTime->m_dwNow - (int)(fReload * MAX_RELOADS_AHEAD))
    m_dwNextShot = g_pcTime->m_dwNow - (int)fReload + 1u;
  return (m_bEnabled && m_dwNextShot < g_pcTime->m_dwNow) ? true : false;
#else
  if (m_fRate != 0.0f) {
    float fReload = -MS_PER_SECOND_F / m_fRate;
    DWORD dwNow = g_pcTime->m_dwNow;
    if (m_dwNextShot > dwNow - (int)(fReload * MAX_RELOADS_AHEAD))
      m_dwNextShot = dwNow - (int)fReload + 1u;
    if (m_bEnabled && m_dwNextShot < g_pcTime->m_dwNow) return true;
  }
  return false;
#endif
}

// FUNCTION: AOA_2_8_0 0x4DD370
// ?CheckCharged@CGunSystemData@@QAE_NXZ
bool CGunSystemData::CheckCharged() {
  if (m_dwNextShot == (DWORD)-1) m_dwNextShot = 0u;
  if (!(m_fCurrentCharge < m_fMaxCharge)) {
    DWORD dwLimit = g_pcTime->m_dwNow + MS_PER_SECOND;
    if (m_dwNextShot > dwLimit) {
      m_dwNextShot = dwLimit;
      return false;
    }
  }
  if (m_iShotsLeft == 0) return false;
  if (m_dwNextShot > g_pcTime->m_dwNow) return false;
  if (!m_bEnabled) return false;
  if (m_sHeat >= m_sHeatHigh) return false;
  if (m_fCurrentCharge + CHARGE_SLACK < m_fMaxCharge) return false;
  if (m_iGrade == GUNGRADE_NONE) return false;
  if (m_fLevel <= 0.0f) return false;
  return true;
}

#if AOA_VERSION >= AOA_2_9_2
#define RELOAD_LARGE_SHIP_F 600.0f  // ms instead of 1000
#define RELOAD_STATION_F 3000.0f
#define SLOW_RELOAD 3.0f
#endif

// FUNCTION: AOA_2_8_0 0x4DD440
// ?ResetReload@CGunSystemData@@QAEXXZ
#if AOA_VERSION >= AOA_2_9_2
// FUNCTION: AOA_2_9_2 0x4DC070
// ?ResetReload@CGunSystemData@@QAEXH@Z
void CGunSystemData::ResetReload(int iReload) {
  if (m_fRate == 0.0f) m_fRate = m_fMaxChargePerSec / m_fMaxCharge;
  float fTime;
  switch (iReload) {
    case ceReloadLargeShip:
      fTime = RELOAD_LARGE_SHIP_F;
      break;
    case ceReloadStation:
      fTime = RELOAD_STATION_F;
      break;
    default:
      fTime = MS_PER_SECOND_F;
      break;
  }
  if (m_bSlow) fTime *= SLOW_RELOAD;
  m_dwNextShot = g_pcTime->m_dwNow + (int)(fTime / m_fRate);
}
#else
void CGunSystemData::ResetReload() {
  if (m_fRate == 0.0f) m_fRate = m_fMaxChargePerSec / m_fMaxCharge;
  m_dwNextShot = g_pcTime->m_dwNow - (int)(-MS_PER_SECOND_F / m_fRate);
}
#endif

// FUNCTION: AOA_2_8_0 0x4DD490
// ?Cool@CGunSystemData@@QAEXM@Z
// The cooling half of Drain on its own (fCool in ms).
void CGunSystemData::Cool(float fCool) {
  if (fCool <= MAX_COOLING_STEP) {
    if (m_dwGunType == ceSystemTurret) {
      m_sHeat = 0;
      return;
    }
    if (m_sHeat > m_sHeatHigh) fCool *= OVERHEATED_COOLING;
    if (m_bInHeatZone) fCool *= HEAT_ZONE_COOLING;
    float fSeconds = m_fLevel / m_fMax * fCool / MS_PER_SECOND_F;
    m_sHeat -= (short)(fSeconds * m_sCooling);
    if (m_sHeat < 0) m_sHeat = 0;
  }
}

// FUNCTION: AOA_2_8_0 0x4DD540
// ?AddGradeName@CGunSystemData@@QAEXAAVCStr@@@Z
void CGunSystemData::AddGradeName(CStr& rcName) {
  switch (m_iGrade) {
    case GUNGRADE_NONE:
      rcName.Format("%s.none.", rcName.Str());
      break;
    case GUNGRADE_G250:
      rcName.Format("%sG250", rcName.Str());
      break;
    case GUNGRADE_G280:
      rcName.Format("%sG280", rcName.Str());
      break;
    case GUNGRADE_G310:
      rcName.Format("%sG310", rcName.Str());
      break;
    case GUNGRADE_G360:
      rcName.Format("%sG360", rcName.Str());
      break;
    case GUNGRADE_G410:
      rcName.Format("%sG410", rcName.Str());
      break;
    case GUNGRADE_G460:
      rcName.Format("%sG460", rcName.Str());
      break;
    case GUNGRADE_C550:
      rcName.Format("%sC550", rcName.Str());
      break;
    case GUNGRADE_C650:
      rcName.Format("%sC650", rcName.Str());
      break;
    case GUNGRADE_C750:
      rcName.Format("%sC750", rcName.Str());
      break;
    case GUNGRADE_C850:
      rcName.Format("%sC850", rcName.Str());
      break;
    default:
      rcName.Format("%s.Gun.", rcName.Str());
      break;
  }
}
// FUNCTION: AOA_2_9_2 0x479D80
// ?Read@CDataStream@@QAEXAAVCStr@@@Z
