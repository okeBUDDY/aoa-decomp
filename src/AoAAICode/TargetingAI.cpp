#line 2 "D:\\dv\\aoa\\src\\AoAAICode\\TargetingAI.cpp"
#if AOA_VERSION >= AOA_2_9_2
#line 2 "C:\\dv\\aoa\\src\\AoAAICode\\TargetingAI.cpp"
#endif
// Picks targets for a ship's turrets (0x4E6DB0-0x4E9410, original file
// D:\dv\aoa\src\AoAAICode\TargetingAI.cpp).
// clang-format off: a function flips otherwise (docs/pch.md)
#if AOA_VERSION >= AOA_2_9_2
#include <errno.h>  // not used here, it only sets the number of declarations (docs/pch.md)
#endif
#if AOA_VERSION >= AOA_2_8_2
// clang-format off: the order decides how VC6 compiles the file (docs/pch.md)
#include <new>  // its operator delete throws nothing
#endif
#include "Str.hpp"
#include "WinTypes.hpp"
#include "GfxItemBase.hpp"
#include <math.h>
#include "AoAGame.h"
#include "TerrainNames.hpp"
#include "AIScript.hpp"
#include "ObjectAI.hpp"
// clang-format on

#define UPDATE_SPREAD 10u  // only one in so many updates its lists at a time
#define TARGETING_DEFAULT_RANGE 15000u
#define DEFAULT_LEAST_RADIUS 100u
#define LIST_GROW_BY 100u
#if AOA_VERSION >= AOA_2_9_2
#define DEFAULT_MAX_SEEKERS 4
#else
#define DEFAULT_MAX_SEEKERS 6u
#endif
#define MOST_TARGETS 4u
#define MOST_OBSTACLES 2u
#define NEVER_HERE 9999999.0f  // s, of a ship that does not come nearer

extern CAOAWorld* g_pcWorld;  // 0x5E34F4

// m_cRules' values
enum { RULE_FRIENDS = 3, RULE_UNUSED = 4 };

// SYNTHETIC: AOA_2_8_0 0x4E6DB0
// $E
// FUNCTION: AOA_2_8_0 0x4E6DD0
// ??0CUpdateCounter@@QAE@I@Z
// SYNTHETIC: AOA_2_8_0 0x4E6E20
// $E
// FUNCTION: AOA_2_8_0 0x4E6E40
// ??1CUpdateCounter@@QAE@XZ
// GLOBAL: AOA_2_8_0 0x5E42A0
CUpdateCounter CTargetingAI::s_cCounter(UPDATE_SPREAD);

// s, a ship that is here by then counts as in range
#define TARGET_SOON_TIME 3.0f
#define OBSTACLE_RADIUS 3000.0f  // larger things can hide a target
// a ship smaller than this does not hide its own targets
#define SELF_BLOCK_RADIUS 200.0f
// the line of sight begins this much behind the seeker
#define SIGHT_START_BACK 10.0f
#define SIGHT_BOX_RADIUS 500.0f

// FUNCTION: AOA_2_8_0 0x4E6EE0
// ?OnObstacleRemoved@@YAXPAVCGameShip@@PAX@Z
void OnObstacleRemoved(CGameShip* pcShip, void* uData) {
#line 21
  AOA_ASSERT(uData);
  CTargetingAI* pcAI = (CTargetingAI*)uData;
  for (unsigned int i = 0u; i < pcAI->m_cObstacles.GetCount(); i++) {
    if (pcAI->m_cObstacles[i].m_pcShip == pcShip) {
      pcAI->m_cObstacles.Remove(i, i);
      return;
    }
  }
}

// FUNCTION: AOA_2_8_0 0x4E7020
// ?OnTargetRemoved@@YAXPAVCGameShip@@PAX@Z
void OnTargetRemoved(CGameShip* pcShip, void* uData) {
#line 37
  AOA_ASSERT(uData);
  CTargetingAI* pcAI = (CTargetingAI*)uData;
  pcAI->RemoveTarget(pcShip);
}

// FUNCTION: AOA_2_8_0 0x4E7210
// ??0CTargetingAI@@QAE@XZ
// FUNCTION: AOA_2_8_0 0x4E7450
// ??1CUpdateUser@@QAE@XZ
// FUNCTION: AOA_2_8_0 0x4E7580
// ?Add@CUpdateCounter@@QAEIPAVCUpdateUser@@@Z
// SYNTHETIC: AOA_2_8_0 0x4E7680
// ??_GCTargetingAI@@UAEPAXI@Z
CTargetingAI::CTargetingAI()
#if AOA_VERSION >= AOA_2_9_2
    : m_cObstacles(true),
      m_cTargets(true),
      m_cSeekers(true),
      m_cRules(true),
      m_cTeams(true),
      m_cUpdate(&s_cCounter),
      m_cTargetList(false),
      m_cObstacleList(false) {
#else
    : m_cObstacleList(false),
      m_cTargetList(false),
      m_cObstacles(true),
      m_cTargets(true),
      m_cSeekers(true),
      m_cRules(true),
      m_cTeams(true),
      m_cUpdate(&s_cCounter) {
#endif
  m_dwNow = 0u;
  m_dwUnusedB = 0u;
  m_bUnused = true;
  m_bTurrets = false;
  m_bMissiles = true;
  m_bScripted = false;
  m_dwRange = TARGETING_DEFAULT_RANGE;
  m_dwMinRadius = DEFAULT_LEAST_RADIUS;
  m_dwUnusedA = 0u;
  m_cObstacles.SetGrowBy(LIST_GROW_BY);
  m_cTargets.SetGrowBy(LIST_GROW_BY);
  AddRule(RULE_UNUSED);
  m_uMaxSeekers = DEFAULT_MAX_SEEKERS;
  m_cTargetList.SetMostPerFrame(MOST_TARGETS);
  m_cTargetList.SetShips(true);
  m_cTargetList.SetRemovalCallback(OnTargetRemoved, this);
  m_cObstacleList.SetMostPerFrame(MOST_OBSTACLES);
  m_cObstacleList.SetShips(true);
  m_cObstacleList.SetSolids(true);
  m_cObstacleList.SetTurrets(true);
  m_cObstacleList.SetRemovalCallback(OnObstacleRemoved, this);
  m_cTargetList.Fill();
  m_cObstacleList.Fill();
}

// FUNCTION: AOA_2_8_0 0x4E76A0
// ??1CTargetingAI@@UAE@XZ
CTargetingAI::~CTargetingAI() { DropSeekers(); }

// FUNCTION: AOA_2_8_0 0x4E7860
// ?SetGfxObj@CTargetingAI@@QAEXPAVCGfxObj@@@Z
void CTargetingAI::SetGfxObj(CGfxObj* pcGfx) {
  if (GetLinkByData(ceLinkSystemItem) != (CLifeLinker*)pcGfx) {
    UnlinkAll();
    if (pcGfx) Link((CLifeLinker*)pcGfx, ceLinkSystemItem, true);
  }
}

// FUNCTION: AOA_2_8_0 0x4E7A00
// ?SetOffset@CTargetingAI@@QAEXPBVCVector@@@Z
void CTargetingAI::SetOffset(const CVector* pvOffset) {
  DWORD dwDist = ROUND(pvOffset->GetLength());
  if (m_dwMinRadius < dwDist) m_dwMinRadius = dwDist;
}

// FUNCTION: AOA_2_8_0 0x4E7A60
// ?SetRange@CTargetingAI@@QAEXK@Z
void CTargetingAI::SetRange(DWORD dwRange) { m_dwRange = dwRange; }

// FUNCTION: AOA_2_8_0 0x4E7A70
// ?AddTeam@CTargetingAI@@QAEXK@Z
void CTargetingAI::AddTeam(DWORD dwTeam) {
  for (unsigned int i = 0u; i < m_cTeams.GetCount(); i++)
    if (m_cTeams[i] == dwTeam) return;
  m_cTeams.Add(dwTeam);
}

// FUNCTION: AOA_2_8_0 0x4E7BA0
// ?RemoveTeam@CTargetingAI@@QAEXK@Z
void CTargetingAI::RemoveTeam(DWORD dwTeam) {
  for (unsigned int i = 0u; i < m_cTeams.GetCount(); i++) {
    if (m_cTeams[i] == dwTeam) {
      m_cTeams.Remove(i, i);
      return;
    }
  }
}

// FUNCTION: AOA_2_8_0 0x4E7C90
// ?AddSeeker@CTargetingAI@@QAEXPAVCTargetSeeker@@@Z
void CTargetingAI::AddSeeker(CTargetSeeker* pcSeeker) {
  for (unsigned int i = 0u; i < m_cSeekers.GetCount(); i++)
    if (m_cSeekers[i] == pcSeeker) return;
  AddItem(m_cSeekers, NULL) = pcSeeker;
}

// FUNCTION: AOA_2_8_0 0x4E7DB0
// ?RemoveSeeker@CTargetingAI@@QAEXPAVCTargetSeeker@@@Z
void CTargetingAI::RemoveSeeker(CTargetSeeker* pcSeeker) {
  for (unsigned int i = 0u; i < m_cSeekers.GetCount(); i++) {
    if (m_cSeekers[i] == pcSeeker) {
      m_cSeekers[i]->m_pcTargeting = NULL;
      m_cSeekers.Remove(i, i);
    }
  }
}

// FUNCTION: AOA_2_8_0 0x4E7EA0
// ?Update@CTargetingAI@@QAEXK@Z
// FUNCTION: AOA_2_8_0 0x4E8120
// ?Remove@CUpdateCounter@@QAEXPAVCUpdateUser@@@Z
// FUNCTION: AOA_2_8_0 0x4E8240
// ?IsTurn@CUpdateCounter@@QAE_NPAVCUpdateUser@@K@Z
void CTargetingAI::Update(DWORD dwNow) {
  if (m_dwNow == dwNow) return;
  CGfxItemBase* pcGfx = GetGfx();
  if (!pcGfx) return;
  if (g_pcWorld) m_cUpdate.SetOn(g_pcWorld->IsNearSelf(pcGfx->GetWorldPos()));
  if (!m_cUpdate.IsTurn(dwNow)) return;
  m_iRadius = (int)pcGfx->GetRadius();
  if ((DWORD)m_iRadius < m_dwMinRadius) m_iRadius = m_dwMinRadius;
  m_dwMaxGap = m_dwRange -
               (int)(pcGfx->GetVelocity().GetLen() * -TARGET_SOON_TIME) +
               m_iRadius;
  SetPos(*(CVector*)pcGfx->GetWorldPos());
  CGameShip* pcShip;
  while ((pcShip = m_cTargetList.GetNext(dwNow)) != NULL) UpdateTarget(pcShip);
  while ((pcShip = m_cObstacleList.GetNext(dwNow)) != NULL)
    UpdateObstacle(pcShip);
  m_cByDist.Sort();
  AssignTargets();
  SetNow(dwNow);
}

// FUNCTION: AOA_2_8_0 0x4E82F0
// ?UpdateTarget@CTargetingAI@@QAEXPAVCGameShip@@@Z
// TEMPLATE: AOA_2_8_0 0x4E9280
// ?Add@?$CVarArray@USTargetShip@@@@QAEIIPBUSTargetShip@@@Z
void CTargetingAI::UpdateTarget(CGameShip* pcShip) {
  CTeam* pcTeam = pcShip->m_pcTeam;
  CGfxItemBase* pcGfx = (CGfxItemBase*)pcShip->m_pcGfxObj;
  if (pcShip->m_bEnabled && pcShip->m_bActive && pcGfx) {
    DWORD dwTeam = pcTeam ? pcTeam->m_dwTag : 0u;
    bool bFriend = false;
    unsigned int i;
    for (i = 0u; i < m_cTeams.GetCount(); i++) {
      if (m_cTeams[i] == dwTeam) {
        bFriend = true;
        break;
      }
    }
    bool bFriendsToo = false;
    for (i = 0u; i < m_cRules.GetCount(); i++) {
      if (m_cRules[i] == RULE_FRIENDS) {
        bFriendsToo = true;
        break;
      }
    }
    bool bWanted = !bFriend || bFriendsToo;
    if (bWanted &&
        (pcShip->IsPlayer() || (m_bMissiles && pcShip->m_bMissile) ||
         (m_bScripted && g_pcWorld->m_pcScripts->FindParams(pcShip)) ||
         (m_bTurrets && pcShip->m_iTerrainType == TERRAIN_TURRET))) {
      int iRadius = (int)pcGfx->m_fRadius;
      CVector vDiff;
      vDiff.SetDiff(pcGfx->m_cNode.GetPos(), m_vPos);
      int iDist = (int)vDiff.GetLenDot();
      int iGap = ABS(iDist - m_iRadius - iRadius);
      float fSpeed = pcGfx->m_cNode.m_vVelocity.Dot(vDiff);
      float fTime = fSpeed != 0.0f ? -(iDist / fSpeed) : NEVER_HERE;
      if ((DWORD)iGap < m_dwMaxGap || fTime < TARGET_SOON_TIME) {
        for (i = 0u; i < m_cTargets.GetCount(); i++) {
          if (m_cTargets[i].m_pcShip == pcShip) {
            CVector vToShip;
            vToShip.SetDiff(m_vPos, pcGfx->GetWorldPosRef());
            m_cByDist[i].m_dwKey = m_cTargets[i].m_iDistSq =
                (int)vToShip.GetLengthSq();
            return;
          }
        }
        STargetShip& rsTarget = AddItem(m_cTargets, NULL);
        rsTarget.m_pcShip = pcShip;
        rsTarget.m_uSeekers = 0u;
        rsTarget.m_bHidden = false;
        rsTarget.m_dwTime = 0u;
        SSortItem& rsItem = AddItem(m_cByDist, NULL);
        CVector vToShip;
        vToShip.SetDiff(m_vPos, pcGfx->GetWorldPosRef());
        rsItem.m_dwKey = m_cTargets[i].m_iDistSq = (int)vToShip.GetLengthSq();
        return;
      }
    }
  }
  RemoveTarget(pcShip);
}

// FUNCTION: AOA_2_8_0 0x4E8790
// ?UpdateObstacle@CTargetingAI@@QAEXPAVCGameShip@@@Z
void CTargetingAI::UpdateObstacle(CGameShip* pcShip) {
  CGfxItemBase* pcGfx = (CGfxItemBase*)pcShip->m_pcGfxObj;
  CGfxItemBase* pcSelf = GetGfx();
  if (pcShip->m_bEnabled && pcShip->m_bActive && pcGfx && pcSelf != pcGfx &&
      pcGfx->m_fRadius > OBSTACLE_RADIUS) {
    CVector vDiff;
    vDiff.SetDiff(pcGfx->m_cNode.GetPos(), m_vPos);
    int iDist = (int)vDiff.GetLenDot() - m_iRadius;
    if (iDist - (int)pcGfx->m_fRadius < (int)m_dwMaxGap) {
      for (unsigned int i = 0u; i < m_cObstacles.GetCount(); i++)
        if (m_cObstacles[i].m_pcShip == pcShip) return;
      AddItem(m_cObstacles, NULL).m_pcShip = pcShip;
      return;
    }
  }
  for (unsigned int i = 0u; i < m_cObstacles.GetCount(); i++) {
    if (m_cObstacles[i].m_pcShip == pcShip) {
      m_cObstacles.Remove(i, i);
      return;
    }
  }
}

// FUNCTION: AOA_2_8_0 0x4E89E0
// ?AssignTargets@CTargetingAI@@QAEXXZ
void CTargetingAI::AssignTargets() {
  DWORD* pdwOrder = m_cByDist.m_pdwOrder;
  DWORD* pdwEnd = &pdwOrder[m_cByDist.GetCount()];
  for (; pdwOrder < pdwEnd; pdwOrder++) {
    STargetShip& rsTarget = m_cTargets[*pdwOrder];
    CGameShip* pcShip = rsTarget.m_pcShip;
    CGfxItemBase* pcGfx = (CGfxItemBase*)pcShip->m_pcGfxObj;
#if AOA_VERSION >= AOA_2_9_2
    unsigned int uMaxSeekers = m_uMaxSeekers;
    if (pcShip->m_bMissile) uMaxSeekers /= 2u;
#endif
    if (pcGfx && (!rsTarget.m_bHidden || rsTarget.m_dwTime <= m_dwNow) &&
#if AOA_VERSION >= AOA_2_9_2
        rsTarget.m_uSeekers < uMaxSeekers) {
#else
        rsTarget.m_uSeekers < m_uMaxSeekers) {
#endif
      CTargetSeeker* pcSeeker = FindSeeker(pcGfx);
      if (pcSeeker) {
        rsTarget.m_bHidden = false;
        pcSeeker->ChangeTarget(pcShip);
      }
    }
  }
}

// makes a vector one long and returns its old length
inline float Normalize(CVector& rvVec) {
  float fLen = sqrtf(rvVec.x * rvVec.x + rvVec.y * rvVec.y + rvVec.z * rvVec.z);
  if (fLen > 0.0f) {
    rvVec.x /= fLen;
    rvVec.y /= fLen;
    rvVec.z /= fLen;
  }
  return fLen;
}

// FUNCTION: AOA_2_8_0 0x4E8A70
// ?FindSeeker@CTargetingAI@@QAEPAVCTargetSeeker@@PAVCGfxItemBase@@@Z
CTargetSeeker* CTargetingAI::FindSeeker(CGfxItemBase* pcTarget) {
  CGfxItemBase* pcSelf = (CGfxItemBase*)GetLinkByData(ceLinkSystemItem);
  if (pcSelf && pcSelf->m_fRadius < SELF_BLOCK_RADIUS) pcSelf = NULL;
  const CVector& rvTarget = pcTarget->GetWorldPosRef();
  CRadixSort cByDist;
  CVarArray<CVector> cDirs(true);
  cDirs.SetSize(m_cSeekers.GetCount());
  cByDist.SetGrowBy(m_cSeekers.GetCount());
  for (unsigned int i = 0u; i < m_cSeekers.GetCount(); i++) {
    CTargetSeeker* pcSeeker = m_cSeekers[i];
    if (pcSeeker->m_bFree) {
      CVector& rvDir = cDirs[i];
      rvDir.SetDiff(rvTarget, pcSeeker->GetGfx()->GetWorldPosRef());
      SSortItem& rsItem = cByDist[cByDist.AddNew(1u)];
      rsItem.m_dwData = i;
      rsItem.m_dwKey = (int)Normalize(cDirs[i]);
    }
  }
  cByDist.Sort();
  const DWORD* pdwOrder = cByDist.m_pdwOrder;
  for (i = 0u; i < cByDist.GetCount(); i++) {
    SSortItem& rsItem = cByDist[pdwOrder[i]];
    unsigned int uSeeker = rsItem.m_dwData;
    CTargetSeeker* pcSeeker = m_cSeekers[uSeeker];
    CVector vStart;
    vStart = pcSeeker->GetGfx()->GetWorldPosRef();
    vStart -= cDirs[uSeeker] * SIGHT_START_BACK;
    if (!IsBlocked(pcTarget, vStart, cDirs[uSeeker], (float)rsItem.m_dwKey,
                   pcSelf))
      return pcSeeker;
  }
  return NULL;
}

// FUNCTION: AOA_2_8_0 0x4E8D90
// ?CanHit@CTargetingAI@@QAE_NPAVCGfxItemBase@@PAVCGameShip@@_N@Z
bool CTargetingAI::CanHit(CGfxItemBase* pcFrom, CGameShip* pcShip,
                          bool bLeave) {
  CVector vStart;
  CGfxItemBase* pcSelf = (CGfxItemBase*)GetLinkByData(ceLinkSystemItem);
  bool bOther = pcFrom != pcSelf;
  STargetShip* psTarget = NULL;
  bool bResult = false;
  for (unsigned int i = 0u; i < m_cTargets.GetCount(); i++) {
    if (m_cTargets[i].m_pcShip == pcShip) {
      psTarget = &m_cTargets[i];
      CGfxItemBase* pcGfx = (CGfxItemBase*)psTarget->m_pcShip->m_pcGfxObj;
      if (pcGfx) {
        if (psTarget->m_bHidden && psTarget->m_dwTime > m_dwNow)
          bResult = false;
        else {
          int iRadius = (int)pcGfx->m_fRadius;
          vStart = pcFrom->GetWorldPosRef();
          CVector vDir;
          vDir.SetDiff(pcGfx->m_cNode.GetPos(), vStart);
          float fDist = vDir.NormalizeNonZero();
          vStart -= vDir * SIGHT_START_BACK;
          psTarget->m_bHidden = IsBlocked(pcGfx, vStart, vDir, fDist + iRadius,
                                          bOther ? pcSelf : NULL);
          psTarget->m_dwTime = 0u;
          if (!psTarget->m_bHidden) bResult = true;
        }
      }
      break;
    }
  }
  if (bLeave && !bResult && psTarget && psTarget->m_uSeekers > 0u)
    psTarget->m_uSeekers--;
  return bResult;
}

// FUNCTION: AOA_2_8_0 0x4E8F90
// ?ChangeTarget@CTargetingAI@@QAEXPAVCGameShip@@0@Z
void CTargetingAI::ChangeTarget(CGameShip* pcNew, CGameShip* pcOld) {
  if (pcOld && pcOld != pcNew) {
    for (unsigned int i = 0u; i < m_cTargets.GetCount(); i++) {
      if (m_cTargets[i].m_pcShip == pcOld) {
        STargetShip& rsTarget = m_cTargets[i];
        if (rsTarget.m_uSeekers > 0u) rsTarget.m_uSeekers--;
        break;
      }
    }
  }
  for (unsigned int i = 0u; i < m_cTargets.GetCount(); i++) {
    if (m_cTargets[i].m_pcShip == pcNew) {
      STargetShip& rsTarget = m_cTargets[i];
      rsTarget.m_uSeekers++;
      break;
    }
  }
}

// FUNCTION: AOA_2_8_0 0x4E9020
// ?IsBlocked@CTargetingAI@@QAE_NPAVCGfxItemBase@@ABVCVector@@1M0@Z
// TEMPLATE: AOA_2_8_0 0x4E9180
// ?Delete@?$CIndexList@USToken@CUpdateCounter@@@@QAEXK@Z
bool CTargetingAI::IsBlocked(CGfxItemBase* pcTarget, const CVector& rvStart,
                             const CVector& rvDir, float fDist,
                             CGfxItemBase* pcSelf) {
  CGfxHitTest cTest;
  cTest.m_fBoxRadius = SIGHT_BOX_RADIUS;
  cTest.SetMeshes(true);
  cTest.m_bDetails = false;
  if (pcSelf && pcSelf->HitTest(rvStart, rvDir, fDist, &cTest)) return true;
  for (unsigned int i = 0u; i < m_cObstacles.GetCount(); i++) {
    CGfxItemBase* pcGfx =
        (CGfxItemBase*)m_cObstacles.GetList()[i].m_pcShip->m_pcGfxObj;
    if (pcGfx && pcGfx != pcTarget &&
        pcGfx->HitTest(rvStart, rvDir, fDist, &cTest))
      return true;
  }
  return false;
}

// In 2.9.2 the exe has the copy of this file:
// TEMPLATE: AOA_2_9_2 0x4E8910
// ?Add@?$CVarArray@VCVector@@@@QAEIIPBVCVector@@@Z
// only in 2.9.2 at a place of their own
// TEMPLATE: AOA_2_9_2 0x4E84B0
// ?Delete@?$CIndexList@USToken@CUpdateCounter@@@@QAEXK_N@Z
