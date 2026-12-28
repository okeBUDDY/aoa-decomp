// The arena's target windows (CAOATarget). The obj sits between AoA_Notify.cpp
// and AoA_World.cpp; no __FILE__ survives.
#include "AoAGame.h"
#include "AoAScene.h"
#include "AoA_DispMgr.hpp"
#include "GfxObj.hpp"
#include "PlayerLoginInfo.hpp"
#include "Str.hpp"
#include "TargetBase.hpp"
#include "TerrainNames.hpp"
#include "Timer.hpp"
#include "WinTypes.hpp"

// how far away something can be targeted
#define TARGET_PLAYER_RANGE 5000000.0f
#define TARGET_OBJECT_RANGE 2000000.0f
// of a ship's ECM shift, how much slower a lock grows
#define ECM_DRAG_PART 0.25f

#define FARTHEST_SHOWN 2000000
#define NEAREST_START 2.25e12f  // squared, no ship is farther away than this
#define ANY_SYSTEM_NUMBER 0xFFFFu
#define LOCK_SCALE 100.0f
#define LOCK_PER_SECOND 4.0f
#define MISSILE_LOCK_SCALE 4.0f
#define ECM_LOCK_DEGRADE 3.0f

// FUNCTION: AOA_2_8_0 0x4A1FC0
CAOATarget::CAOATarget(BYTE ucWindows) : m_cWindows(true) {
  int i;
  m_ucEntries = ucWindows;
  m_dwTableShip = 0u;
  m_iNear = 0;
  m_iFar = FARTHEST_SHOWN;
  m_pdwWindowTarget = new DWORD[m_ucEntries];
  m_pfWindowLock = new float[m_ucEntries];
  m_pbWindowLocked = new BYTE[m_ucEntries];
  m_cWindows.SetSize(m_ucEntries);
  for (i = 0; i < m_ucEntries; i++) {
    m_pdwWindowTarget[i] = 0u;
    m_pfWindowLock[i] = 0;
    m_pbWindowLocked[i] = 0u;
    CTargetWindow* pcWindow = new CTargetWindow;
    m_cWindows[i] = pcWindow;
    pcWindow->m_iChannel = i;
    pcWindow->m_cFilters.AddNode()->m_pcItem->AddType(ceSystemGun,
                                                      ANY_SYSTEM_NUMBER);
  }
  m_pdwDispTarget = new DWORD[DISP_COUNT];
  for (i = 0; i < DISP_COUNT; i++) m_pdwDispTarget[i] = 0u;
  m_cWindow = 1;
  m_ucContext = 0u;
  for (i = 0; i < sizeof(m_adwSlotTarget) / sizeof(m_adwSlotTarget[0]); i++)
    m_adwSlotTarget[i] = 0u;
  m_fLockScale = LOCK_SCALE;
  m_fEcmShiftLockDegrade = ECM_LOCK_DEGRADE;
  m_fMissileLockAccel = MISSILE_LOCK_SCALE;
  m_fLockAccumPerSecond = LOCK_PER_SECOND;
}

// FUNCTION: AOA_2_8_0 0x4A2290
CAOATarget::~CAOATarget() {
  for (unsigned int i = 0u; i < m_cWindows.GetCount(); i++)
    delete m_cWindows[i];
  delete m_pdwWindowTarget;
  delete m_pfWindowLock;
  delete m_pdwDispTarget;
  delete m_pbWindowLocked;
}

// FUNCTION: AOA_2_8_0 0x4A2350
// ?FindWindowA@CAOATarget@@QAEEK@Z
BYTE CAOATarget::FindWindow(DWORD dwNetId) {
  for (BYTE i = 0u; i < m_ucEntries; i++)
    if (m_pdwWindowTarget[i] == dwNetId) return i;
  return TARGETWINDOW_NONE;
}

// FUNCTION: AOA_2_8_0 0x4A2390
// ?GetEntry@CAOATarget@@QAEPAVCGameShip@@E@Z
CGameShip* CAOATarget::GetEntry(BYTE ucWindow) {
  BYTE ucIndex = ucWindow;
  if ((BYTE)m_cWindow >= m_ucEntries) m_cWindow = m_ucEntries - 1u;
  if (ucWindow == TARGETWINDOW_CURRENT) ucIndex = m_cWindow;
  if (ucIndex >= m_ucEntries) ucIndex = m_ucEntries - 1u;
  return g_pcWorld->FindShipByNetId(m_pdwWindowTarget[ucIndex]);
}

// FUNCTION: AOA_2_8_0 0x4A2510
// ?GetFocusShip@CAOATarget@@QAEPAVCGameShip@@XZ
CGameShip* CAOATarget::GetFocusShip() {
  if ((BYTE)m_cWindow <= m_ucEntries &&
      m_pdwWindowTarget[(BYTE)m_cWindow] != 0u) {
    CGameShip* pcShip =
        g_pcWorld->FindShipByNetId(m_pdwWindowTarget[(BYTE)m_cWindow]);
    return IsTargetable(pcShip, 0) ? pcShip : NULL;
  }
  return NULL;
}

// FUNCTION: AOA_2_8_0 0x4A2670
float CAOATarget::GetPercentLock(BYTE ucWindow) {
  BYTE ucIndex = ucWindow;
  if ((BYTE)m_cWindow >= m_ucEntries) m_cWindow = m_ucEntries - 1u;
  if (ucWindow == TARGETWINDOW_CURRENT) ucIndex = m_cWindow;
  if (ucIndex >= m_ucEntries) ucIndex = m_ucEntries - 1u;
  return m_pfWindowLock[ucIndex] * PERCENT_PER_WHOLE / m_fLockScale;
}

// Gives the ship of a window another disposition and makes it the last target
// with that one.
// FUNCTION: AOA_2_8_0 0x4A26D0
void CAOATarget::MakeTarget(int iDisposition, BYTE ucWindow) {
  BYTE ucIndex = ucWindow;
  if ((BYTE)m_cWindow >= m_ucEntries) m_cWindow = m_ucEntries - 1u;
  if (ucWindow == TARGETWINDOW_CURRENT) ucIndex = m_cWindow;
  if (ucIndex >= m_ucEntries) ucIndex = m_ucEntries - 1u;
  DWORD dwNetId = m_pdwWindowTarget[ucIndex];
  CGameShip* pcShip = g_pcWorld->FindShipByNetId(dwNetId);
  if (!pcShip) {
    g_cLog.Printf("WARNING ::MakeTarget Could not find [0x%08X]", dwNetId);
    return;
  }
  m_pdwDispTarget[iDisposition] = dwNetId;
  CGameNet* pNet = g_pcWorld->GetSelf()->m_pcNet;
  if (pNet && pNet->m_psSent) pNet->m_psSent->m_adwNext[UPDATE_TARGETS] = 0u;
  pcShip->SetDisposition(iDisposition);
  pcShip->m_bFollowsTeam = false;
}

// Takes the nearest ship of a disposition as the target of the current window.
// With DISP_NONE it is the disposition of the target that is there now.
// FUNCTION: AOA_2_8_0 0x4A2890
// ?TargetNearest@CAOATarget@@QAEXH@Z
void CAOATarget::TargetNearest(int iDisposition) {
  CGameShip* pcCurrent =
      g_pcWorld->FindShipByNetId(m_pdwWindowTarget[(BYTE)m_cWindow]);
  if (!pcCurrent && !iDisposition) return;
  int iFind = !iDisposition ? pcCurrent->m_iDisposition : iDisposition;

  float fBest = NEAREST_START;
  CGameShip* pcBest = NULL;
  float fX = g_pcWorld->GetSelf()->m_sState.m_vPos.x;
  float fY = g_pcWorld->GetSelf()->m_sState.m_vPos.y;
  float fZ = g_pcWorld->GetSelf()->m_sState.m_vPos.z;
  unsigned int i;
  for (i = 1u; i < g_pcWorld->m_ucMaxPlayers; i++) {
    CGameShip* pcShip = &g_pcWorld->m_acSelf[i];
    if (IsTargetable(pcShip, iFind)) {
      float fDist =
          (pcShip->m_sState.m_vPos.x - fX) * (pcShip->m_sState.m_vPos.x - fX) +
          (pcShip->m_sState.m_vPos.y - fY) * (pcShip->m_sState.m_vPos.y - fY) +
          (pcShip->m_sState.m_vPos.z - fZ) * (pcShip->m_sState.m_vPos.z - fZ);
      if (fDist < fBest) {
        fBest = fDist;
        pcBest = pcShip;
      }
    }
  }
  for (i = 0u; i < g_pcWorld->m_usMaxObjects; i++) {
    CGameShip* pcShip = g_pcWorld->GetShip(i);
    if (IsTargetable(pcShip, iFind)) {
      float fDist =
          (pcShip->m_sState.m_vPos.x - fX) * (pcShip->m_sState.m_vPos.x - fX) +
          (pcShip->m_sState.m_vPos.y - fY) * (pcShip->m_sState.m_vPos.y - fY) +
          (pcShip->m_sState.m_vPos.z - fZ) * (pcShip->m_sState.m_vPos.z - fZ);
      if (fDist < fBest) {
        fBest = fDist;
        pcBest = pcShip;
      }
    }
  }
  if (pcBest) SetWindowShip(m_cWindow, iFind, pcBest->m_dwNetId);
}

// Lets the lock on the target of each window grow; ECM of the target slows it
// down. A lock that is complete stays, but gets weaker or stronger with the
// ECM.
// FUNCTION: AOA_2_8_0 0x4A2B50
void CAOATarget::UpdateLocks() {
  float fNow = (float)g_pcTime->m_dwNow;
  float fTime = (fNow - m_fLastUpdate) / MS_PER_SECOND_F;
  m_fLastUpdate = fNow;
  if (!g_pcWorld->GetSelf()->m_pcSceneObj) return;
  for (int i = 0; i < m_ucEntries; i++) {
    CGameShip* pcShip = g_pcWorld->FindShipByNetId(m_pdwWindowTarget[i]);
    if (pcShip) {
      if (!m_pbWindowLocked[i]) {
        signed char cShift = (signed char)pcShip->m_fECMShift;
        float fDrag = cShift < 0 ? (float)-cShift : 0.0f;
        fDrag *= ECM_DRAG_PART;
        if (pcShip->m_bMissile)
          m_pfWindowLock[i] += m_fMissileLockAccel *
                               (m_fLockAccumPerSecond / (fDrag + 1.0f) * fTime);
        else
          m_pfWindowLock[i] += m_fLockAccumPerSecond / (fDrag + 1.0f) * fTime;
        if (m_pfWindowLock[i] > m_fEWBaseLockOnLevel ||
            (signed char)pcShip->m_fECMShift * m_fEcmShiftLockDegrade +
                    m_fLockScale ==
                m_pfWindowLock[i])
          m_pbWindowLocked[i] = 1u;
      } else
        m_pfWindowLock[i] =
            (signed char)pcShip->m_fECMShift * m_fEcmShiftLockDegrade +
            m_fLockScale;
      if (m_pfWindowLock[i] > m_fLockScale) m_pfWindowLock[i] = m_fLockScale;
    } else
      m_pfWindowLock[i] = 0;
  }
}

// FUNCTION: AOA_2_8_0 0x4A2DE0
CGameShip* CAOATarget::TargetNextTableShip() {
  if (g_pcWorld->m_cTableShips.m_uCount == 0u) return NULL;
  if (++m_dwTableShip >= g_pcWorld->m_cTableShips.m_uCount) m_dwTableShip = 0u;
  CGameShip* pcShip = g_pcWorld->GetTableShip(m_dwTableShip);
  m_pdwWindowTarget[(BYTE)m_cWindow] = pcShip->m_dwNetId;
  m_cWindows[(BYTE)m_cWindow]->SetSystems(pcShip->m_pcSceneObj);
  return pcShip;
}

// FUNCTION: AOA_2_8_0 0x4A2E70
void CAOATarget::StepTarget(bool bNext, int iDisposition, BYTE ucWindow) {
  BYTE ucIndex = ucWindow;
  if ((BYTE)m_cWindow >= m_ucEntries) m_cWindow = m_ucEntries - 1u;
  if (ucWindow == TARGETWINDOW_CURRENT) ucIndex = m_cWindow;
  if (ucIndex >= m_ucEntries) ucIndex = m_ucEntries - 1u;
  SetWindowShip(
      ucIndex, iDisposition,
      bNext ? FindTarget(iDisposition) : FindPrevTarget(iDisposition));
}

// FUNCTION: AOA_2_8_0 0x4A2EF0
void CAOATarget::StepWindow(bool bForward) {
  if (bForward) {
    if ((BYTE)++m_cWindow >= m_ucEntries) m_cWindow = 0;
  } else {
    if (m_cWindow-- == 0) m_cWindow = m_ucEntries - 1u;
  }
}

// limits a slot or group number
static inline void ClampByte(BYTE& rucValue, int iMax) {
  if (rucValue >= iMax) rucValue = iMax;
}

// The original's slip: the places are multiplied instead of put one behind the
// other, so the sets share some of them (the 2nd of set 1 is the 1st of set 2).
// FUNCTION: AOA_2_8_0 0x4A2F30
void CAOATarget::SetSlotTarget(BYTE ucSlot, BYTE ucWindow) {
  BYTE ucIndex = ucWindow;
  if ((BYTE)m_cWindow >= m_ucEntries) m_cWindow = m_ucEntries - 1u;
  if (ucWindow == TARGETWINDOW_CURRENT) ucIndex = m_cWindow;
  if (ucIndex >= m_ucEntries) ucIndex = m_ucEntries - 1u;
  ClampByte(ucSlot, TARGETSLOT_COUNT);
  ClampByte(m_ucContext, TARGETSLOT_CONTEXTS);
  m_adwSlotTarget[(m_ucContext + 1u) * (ucSlot + 1u)] =
      m_pdwWindowTarget[ucIndex];
}

// FUNCTION: AOA_2_8_0 0x4A2FB0
void CAOATarget::RecallSlotTarget(BYTE ucSlot, BYTE ucWindow) {
  BYTE ucIndex = ucWindow;
  if ((BYTE)m_cWindow >= m_ucEntries) m_cWindow = m_ucEntries - 1u;
  if (ucWindow == TARGETWINDOW_CURRENT) ucIndex = m_cWindow;
  if (ucIndex >= m_ucEntries) ucIndex = m_ucEntries - 1u;
  ClampByte(ucSlot, TARGETSLOT_COUNT);
  ClampByte(m_ucContext, TARGETSLOT_CONTEXTS);
  DWORD* pdwTarget = &m_adwSlotTarget[(m_ucContext + 1u) * (ucSlot + 1u)];
  if (g_pcWorld->FindShipByNetId(*pdwTarget))
    SetWindowShip(ucIndex, DISP_NONE, *pdwTarget);
  else
    *pdwTarget = 0u;
}

// FUNCTION: AOA_2_8_0 0x4A3190
bool CAOATarget::HasShip(DWORD dwNetId) {
  for (int i = 0; i < m_ucEntries; i++)
    if (m_pdwWindowTarget[i] == dwNetId) return true;
  return false;
}

// FUNCTION: AOA_2_8_0 0x4A31C0
void CAOATarget::SetPercentLock(float fPercent, BYTE ucWindow) {
  BYTE ucIndex = ucWindow;
  if ((BYTE)m_cWindow >= m_ucEntries) m_cWindow = m_ucEntries - 1u;
  if (ucWindow == TARGETWINDOW_CURRENT) ucIndex = m_cWindow;
  if (ucIndex >= m_ucEntries) ucIndex = m_ucEntries - 1u;
  if (fPercent <= PERCENT_PER_WHOLE && fPercent >= 0.0f)
    m_pfWindowLock[ucIndex] = m_fLockScale * (fPercent / PERCENT_PER_WHOLE);
  else
    g_cLog.Printf(
        "WARNING: CAOATarget::SetPercentLock improper LockPercent [%f]",
        fPercent);
}

// FUNCTION: AOA_2_8_0 0x4A3260
void CAOATarget::SetWindowLocked(char cLocked, BYTE ucWindow) {
  BYTE ucIndex = ucWindow;
  if ((BYTE)m_cWindow >= m_ucEntries) m_cWindow = m_ucEntries - 1u;
  if (ucWindow == TARGETWINDOW_CURRENT) ucIndex = m_cWindow;
  if (ucIndex >= m_ucEntries) ucIndex = m_ucEntries - 1u;
  if (!cLocked) m_pfWindowLock[ucIndex] = 0;
  m_pbWindowLocked[ucIndex] = cLocked;
}

// FUNCTION: AOA_2_8_0 0x4A32D0
void CAOATarget::SetTarget(CGameShip* pcObj, BYTE ucWindow) {
  BYTE ucIndex = ucWindow;
  if ((BYTE)m_cWindow >= m_ucEntries) m_cWindow = m_ucEntries - 1u;
  if (ucWindow == TARGETWINDOW_CURRENT) ucIndex = m_cWindow;
  if (ucIndex >= m_ucEntries) ucIndex = m_ucEntries - 1u;
  if (!pcObj) {
    g_cLog.Printf("CAOATarget::SetTarget pcObj null");
    return;
  }
  SetWindowShip(ucIndex, pcObj->m_iDisposition, pcObj->m_dwNetId);
}

// Finds a target for each window, a hostile one if there is any, then a neutral
// one, and reads the parameters of the locks.
// FUNCTION: AOA_2_8_0 0x4A3340
void CAOATarget::ResetWindows() {
  for (int i = 0; i < m_ucEntries; i++) {
    DWORD dwNetId = FindTarget(DISP_HOSTILE);
    if (dwNetId)
      SetWindowShip(i, DISP_HOSTILE, dwNetId);
    else if ((dwNetId = FindTarget(DISP_NEUTRAL)) != 0u)
      SetWindowShip(i, DISP_NEUTRAL, dwNetId);
    else
      SetWindowShip(i, DISP_NONE, FindTarget(DISP_NONE));
  }
  g_pcWorld->m_pcParams->GetValue("FULLLOCKONLEVEL", &m_fLockScale);
  g_pcWorld->m_pcParams->GetValue("ECMSHIFTLOCKDEGRADEFACTOR",
                                  &m_fEcmShiftLockDegrade);
  g_pcWorld->m_pcParams->GetValue("MISSILELOCKACCELFACTOR",
                                  &m_fMissileLockAccel);
  g_pcWorld->m_pcParams->GetValue("LOCKACCUMPERSECOND", &m_fLockAccumPerSecond);
  g_pcWorld->m_pcParams->GetValue("EWBaseLockOnLevel", &m_fEWBaseLockOnLevel);
}

// May this ship be a target? iDisposition 0 stands for any disposition;
// missiles are only found that way.
// FUNCTION: AOA_2_8_0 0x4A3430
// ?IsTargetable@CAOATarget@@QAE_NPAVCGameShip@@H@Z
bool CAOATarget::IsTargetable(CGameShip* pcShip, int iDisposition) {
#if AOA_VERSION >= AOA_2_9_2
  if (pcShip && g_pcWorld->IsTarget(pcShip) && pcShip->m_bActive &&
      pcShip->m_bEnabled) {
    switch (pcShip->m_iTerrainType) {
      case TERRAIN_FLY_THROUGH:
      case TERRAIN_SHOWN:
        if (iDisposition != pcShip->m_iDisposition && iDisposition)
          return false;
        return true;
    }
#else
  if (pcShip) {
#endif
    if (pcShip->IsPlayer()) {
      if (pcShip->m_pcGfxObj &&
          pcShip->m_pcGfxObj->m_fDist > TARGET_PLAYER_RANGE)
        return false;
    } else if (pcShip->m_pcGfxObj &&
               pcShip->m_pcGfxObj->m_fDist > TARGET_OBJECT_RANGE)
      return false;
#if AOA_VERSION >= AOA_2_9_2
    if (pcShip != g_pcWorld->GetSelf() && !pcShip->m_bChaseTarget &&
        !pcShip->m_bHeldInZone) {
#else
    if (pcShip != g_pcWorld->GetSelf() && pcShip->m_bActive &&
        pcShip->m_bEnabled && !pcShip->m_bChaseTarget &&
        !pcShip->m_bHeldInZone) {
#endif
      if (iDisposition != pcShip->m_iDisposition) {
        if (iDisposition) return false;
      } else if (iDisposition && pcShip->m_iTerrainType == TERRAIN_TURRET)
        return false;
      if (!pcShip->m_bMissile || !iDisposition) return true;
    }
  }
  return false;
}

// FUNCTION: AOA_2_8_0 0x4A3500
void CAOATarget::SetContext(BYTE ucContext) {
  if (ucContext > TARGETSLOT_CONTEXTS - 1u)
    g_cLog.Printf("WARNING CAOATarget::SetContext tried to set context[%s]",
                  ucContext);
  else
    m_ucContext = ucContext;
}

// FUNCTION: AOA_2_8_0 0x4A3530
void CAOATarget::SetWindowTarget(BYTE ucWindow, DWORD dwNetId) {
  if (m_pdwWindowTarget[ucWindow] != dwNetId) {
    m_pdwWindowTarget[ucWindow] = dwNetId;
    CGameShip* pcShip = g_pcWorld->FindShipByNetId(dwNetId);
    m_cWindows[ucWindow]->SetSystems(pcShip ? pcShip->m_pcSceneObj : NULL);
  }
}

// Puts a ship into a window; the lock on it starts from zero.
// FUNCTION: AOA_2_8_0 0x4A36A0
void CAOATarget::SetWindowShip(BYTE ucWindow, int iDisposition, DWORD dwNetId) {
  DWORD dwOld = m_pdwWindowTarget[ucWindow];
  if (dwOld != dwNetId) {
    m_pdwWindowTarget[ucWindow] = dwNetId;
    CGameShip* pcShip = g_pcWorld->FindShipByNetId(dwNetId);
    if (pcShip) {
      m_pdwDispTarget[pcShip->m_iDisposition] = dwNetId;
      m_cWindows[ucWindow]->SetSystems(pcShip->m_pcSceneObj);
    } else
      m_cWindows[ucWindow]->SetSystems(NULL);
    if (dwOld != m_pdwWindowTarget[ucWindow]) {
      m_pfWindowLock[ucWindow] = 0;
      m_pbWindowLocked[ucWindow] = 0u;
    }
  }
}

// The players and objects that the two searches below look at. From 2.9.2 on
// one more of each.
#if AOA_VERSION >= AOA_2_9_2
#define IS_PLAYER_INDEX(i) ((i) <= g_pcWorld->m_ucMaxPlayers)
#define IS_OBJECT_INDEX(i) ((i) <= g_pcWorld->m_usMaxObjects)
#define LAST_PLAYER g_pcWorld->m_ucMaxPlayers
#define LAST_OBJECT g_pcWorld->m_usMaxObjects
#else
#define IS_PLAYER_INDEX(i) ((i) < g_pcWorld->m_ucMaxPlayers)
#define IS_OBJECT_INDEX(i) ((i) < g_pcWorld->m_usMaxObjects)
#define LAST_PLAYER (g_pcWorld->m_ucMaxPlayers - 1u)
#define LAST_OBJECT (g_pcWorld->m_usMaxObjects - 1u)
#endif

// The next target of a disposition behind the last one, first through the
// players, then the other ships (or the other way round if the last one was a
// ship), and at last from the start. Returns its network id, 0 for none.
// FUNCTION: AOA_2_8_0 0x4A3850
// ?FindTarget@CAOATarget@@QAEKH@Z
DWORD CAOATarget::FindTarget(int iDisposition) {
  unsigned int i;
  if (!m_pdwDispTarget[iDisposition]) {
    for (i = 1u; IS_PLAYER_INDEX(i); i++)
      if (IsTargetable(&g_pcWorld->m_acSelf[i], iDisposition)) {
        m_pdwDispTarget[iDisposition] = g_pcWorld->m_acSelf[i].m_dwNetId;
        return g_pcWorld->m_acSelf[i].m_dwNetId;
      }
    for (i = 0u; IS_OBJECT_INDEX(i); i++)
      if (IsTargetable(g_pcWorld->GetShip(i), iDisposition)) {
        m_pdwDispTarget[iDisposition] = g_pcWorld->GetShip(i)->m_dwNetId;
        return g_pcWorld->GetShip(i)->m_dwNetId;
      }
  } else if (m_pdwDispTarget[iDisposition] & NETID_SELF) {
    for (i = (m_pdwDispTarget[iDisposition] & NETID_PLAYER_MASK) + 1u;
         IS_PLAYER_INDEX(i); i++)
      if (IsTargetable(&g_pcWorld->m_acSelf[i], iDisposition)) {
        m_pdwDispTarget[iDisposition] = g_pcWorld->m_acSelf[i].m_dwNetId;
        return g_pcWorld->m_acSelf[i].m_dwNetId;
      }
    for (i = 0u; IS_OBJECT_INDEX(i); i++)
      if (IsTargetable(g_pcWorld->GetShip(i), iDisposition)) {
        m_pdwDispTarget[iDisposition] = g_pcWorld->GetShip(i)->m_dwNetId;
        return g_pcWorld->GetShip(i)->m_dwNetId;
      }
    for (i = 1u; i <= (m_pdwDispTarget[iDisposition] & NETID_PLAYER_MASK); i++)
      if (IsTargetable(&g_pcWorld->m_acSelf[i], iDisposition)) {
        m_pdwDispTarget[iDisposition] = g_pcWorld->m_acSelf[i].m_dwNetId;
        return g_pcWorld->m_acSelf[i].m_dwNetId;
      }
    g_cLog.Printf("None found, returning 0 <1>");
    return 0u;
  } else {
    for (i = (m_pdwDispTarget[iDisposition] & NETID_INDEX_MASK) + 1u;
         IS_OBJECT_INDEX(i); i++)
      if (IsTargetable(g_pcWorld->GetShip(i), iDisposition)) {
        m_pdwDispTarget[iDisposition] = g_pcWorld->GetShip(i)->m_dwNetId;
        return g_pcWorld->GetShip(i)->m_dwNetId;
      }
    for (i = 1u; IS_PLAYER_INDEX(i); i++)
      if (IsTargetable(&g_pcWorld->m_acSelf[i], iDisposition)) {
        m_pdwDispTarget[iDisposition] = g_pcWorld->m_acSelf[i].m_dwNetId;
        return g_pcWorld->m_acSelf[i].m_dwNetId;
      }
    for (i = 0u; i <= (m_pdwDispTarget[iDisposition] & NETID_INDEX_MASK); i++)
      if (IsTargetable(g_pcWorld->GetShip(i), iDisposition)) {
        m_pdwDispTarget[iDisposition] = g_pcWorld->GetShip(i)->m_dwNetId;
        return g_pcWorld->GetShip(i)->m_dwNetId;
      }
#if AOA_VERSION >= AOA_2_9_2
    return 0u;
#else
    g_cLog.Printf("None found, returning 0 <2>");
#endif
  }
  return 0u;
}

// As FindTarget, but backwards.
// FUNCTION: AOA_2_8_0 0x4A3C40
// ?FindPrevTarget@CAOATarget@@QAEKH@Z
DWORD CAOATarget::FindPrevTarget(int iDisposition) {
  unsigned int i;
  if (!m_pdwDispTarget[iDisposition]) {
    // no target yet: the last player, else the last ship
    for (i = LAST_PLAYER; i > 0u; i--)
      if (IsTargetable(&g_pcWorld->m_acSelf[i], iDisposition)) {
        m_pdwDispTarget[iDisposition] = g_pcWorld->m_acSelf[i].m_dwNetId;
        return g_pcWorld->m_acSelf[i].m_dwNetId;
      }
    for (i = LAST_OBJECT; i < g_pcWorld->m_usMaxObjects; i--)
      if (IsTargetable(g_pcWorld->GetShip(i), iDisposition)) {
        m_pdwDispTarget[iDisposition] = g_pcWorld->GetShip(i)->m_dwNetId;
        return g_pcWorld->GetShip(i)->m_dwNetId;
      }
  } else if (m_pdwDispTarget[iDisposition] & NETID_SELF) {
    // from a player: the players before, all ships, then the rest of the
    // players
    for (i = (m_pdwDispTarget[iDisposition] & NETID_PLAYER_MASK) - 1u; i > 0u;
         i--)
      if (IsTargetable(&g_pcWorld->m_acSelf[i], iDisposition)) {
        m_pdwDispTarget[iDisposition] = g_pcWorld->m_acSelf[i].m_dwNetId;
        return g_pcWorld->m_acSelf[i].m_dwNetId;
      }
    for (i = LAST_OBJECT; i < g_pcWorld->m_usMaxObjects; i--)
      if (IsTargetable(g_pcWorld->GetShip(i), iDisposition)) {
        m_pdwDispTarget[iDisposition] = g_pcWorld->GetShip(i)->m_dwNetId;
        return g_pcWorld->GetShip(i)->m_dwNetId;
      }
    for (i = LAST_PLAYER;
         i >= (m_pdwDispTarget[iDisposition] & NETID_PLAYER_MASK); i--)
      if (IsTargetable(&g_pcWorld->m_acSelf[i], iDisposition)) {
        m_pdwDispTarget[iDisposition] = g_pcWorld->m_acSelf[i].m_dwNetId;
        return g_pcWorld->m_acSelf[i].m_dwNetId;
      }
    return 0u;
  } else {
    // from a ship: the ships before, all players, then the rest of the ships
    i = m_pdwDispTarget[iDisposition] & NETID_INDEX_MASK;
    if (i) {
      for (i--; i < g_pcWorld->m_usMaxObjects; i--)
        if (IsTargetable(g_pcWorld->GetShip(i), iDisposition)) {
          m_pdwDispTarget[iDisposition] = g_pcWorld->GetShip(i)->m_dwNetId;
          return g_pcWorld->GetShip(i)->m_dwNetId;
        }
    }
    for (i = LAST_PLAYER; i > 0u; i--)
      if (IsTargetable(&g_pcWorld->m_acSelf[i], iDisposition)) {
        m_pdwDispTarget[iDisposition] = g_pcWorld->m_acSelf[i].m_dwNetId;
        return g_pcWorld->m_acSelf[i].m_dwNetId;
      }
    for (i = LAST_OBJECT;
         i >= (m_pdwDispTarget[iDisposition] & NETID_INDEX_MASK); i--)
      if (IsTargetable(g_pcWorld->GetShip(i), iDisposition)) {
        m_pdwDispTarget[iDisposition] = g_pcWorld->GetShip(i)->m_dwNetId;
        return g_pcWorld->GetShip(i)->m_dwNetId;
      }
  }
  return 0u;
}

// Is this ship to be shown on the radar and among the marks? It has to be
// within the range that the player has set and of a disposition that is shown;
// turrets, powerups and flags also have to be near.
// FUNCTION: AOA_2_8_0 0x4A40C0
bool CAOATarget::IsVisible(CGameShip* pcShip) {
  if (pcShip && pcShip->m_bActive && pcShip->m_bEnabled &&
      pcShip->m_iDormant == SHIP_AWAKE && !pcShip->m_bChaseTarget &&
#if AOA_VERSION >= AOA_2_9_2
      !pcShip->m_bHidden && pcShip != g_pcViewShip) {
    if (pcShip->m_bTerrain) {
      switch (pcShip->m_iSentTerrainType) {
        case TERRAIN_SOLID:
          return false;
        case TERRAIN_FLY_THROUGH:
        case TERRAIN_SHOWN:
          return true;
      }
    }
    if (!pcShip->m_pcGfxObj) return false;
#else
      !pcShip->m_bHidden && pcShip->m_pcGfxObj) {
#endif
    CGfxObj* pcGfxObj = pcShip->m_pcGfxObj;
    DWORD dwDistance = (DWORD)pcGfxObj->m_fDist;
    bool bMarked =
        pcShip->m_iDisposition &&
        g_cDispMgr.m_cInfos.m_pacList[pcShip->m_iDisposition].m_bShown;
    bool bNear = dwDistance >= (DWORD)m_iNear && dwDistance <= (DWORD)m_iFar;
    if (bNear) {
      if (pcShip->m_iTerrainType == TERRAIN_TURRET || pcShip->m_bPowerup) {
        bNear = pcGfxObj->m_fEdgeDist < SHOW_TURRET_RANGE;
        bNear |= pcGfxObj->m_fTimeToMeet >= 0.0f &&
                 pcGfxObj->m_fTimeToMeet < SHOW_MEET_TIME;
      }
      if (!bMarked && pcShip->m_iTerrainType == TERRAIN_FLAG) {
        bNear = pcGfxObj->m_fEdgeDist < SHOW_FLAG_RANGE;
        bNear |= pcGfxObj->m_fTimeToMeet >= 0.0f &&
                 pcGfxObj->m_fTimeToMeet < SHOW_MEET_TIME;
        bMarked = bNear;
      }
    }
    return bMarked && bNear;
  }
  return false;
}

// Compiled from the headers.
// SYNTHETIC: AOA_2_8_0 0x4A4240
// ??_G?$CLinkIDNode@VCSystemFilter@@I@@UAEPAXI@Z
// VTABLE: AOA_2_8_0 0x59D3E4
// class CLinkIDNode<CSystemFilter, unsigned int>
// FUNCTION: AOA_2_8_0 0x4A4370
// ??1CSystemFilter@@QAE@XZ
