// Original: Z:\Src\AoAIncludeCode\AoA_Gunshot.cpp
// CGunshot (g_pcGunShotsMgr): shots in flight and the shot tunables.
// clang-format off: functions change places otherwise (docs/pch.md)
#if AOA_VERSION >= AOA_2_8_2
#include <new>  // its operator delete throws nothing
#endif
#include "Str.hpp"
#include "WinTypes.hpp"
// clang-format on
#include "AoA_Gunshot.hpp"
#include "AOAStationDlg.h"
#include "AoAGame.h"
#include "ClientComm.h"
#include "GfxObj.hpp"
#include "GunSystemData.hpp"
#include "Params.hpp"
#include "Random.hpp"
#include "TerrainNames.hpp"
#line 41 "Z:\\Src\\AoAIncludeCode\\AoA_Gunshot.cpp"
#if AOA_VERSION >= AOA_2_8_2
#line 44 "D:\\dv\\aoa\\Src\\AoAIncludeCode\\AoA_Gunshot.cpp"
#endif
#if AOA_VERSION >= AOA_2_9_2
#line 40 "C:\\dv\\aoa\\Src\\AoAIncludeCode\\AoA_Gunshot.cpp"
#endif

// Nothing in the exe reads these.
static char* s_apcShotNames[] =  // 0x5CEC40
    {"Shot 250", "Shot 280", "Shot 310", "Shot 360", "Shot 410",
     "Shot 460", "Shot 550", "Shot 650", "Shot 750", "Shot 850"};

// Shots hit small and far targets more easily: what is added to a target's
// radius
#define HIT_BASE_RADIUS 25.0f
// a missile smaller than this gets the difference
#define HIT_SMALL_RADIUS 45.0f
#define HIT_EXTRA_RADIUS 35.0f  // so does a ship smaller than this
#define HIT_FAR_SCALE 0.45f
#define HIT_SMALL_SCALE 2.5f
#define HIT_FAR_RANGE 3500.0f    // from here on it grows with the distance
#define HIT_LARGE_RADIUS 500.0f  // from here on nothing is added
// strength, rate and limit of a hit ship's shake
#define SHOT_SHAKE 0.025f, 1.0f, 0.8f
#define HIT_BOX_RADIUS 500.0f
#define GUN_AIM_DIST 5000.0f  // ahead of the ship, where its fixed guns meet

// the server's parameters without a world to ask
#define DEFAULT_PROJ_PLANE 512.0f
#define DEFAULT_MIN_TARGET_BOUNTY 2.0f
#define DEFAULT_SCORE_ACCUM_FACTOR 0.05f
#define DEFAULT_MIN_DELTA_TIME 125  // ms
#define DEFAULT_MIN_SCORE_RADIUS 1500.0f
#define LEAST_HIT_TRAVEL 0.01f  // a shot that moved less hits nothing
#define SHARE_PER_PERCENT 0.01f

// FUNCTION: AOA_2_8_0 0x490A40
// ??0CGunshot@@QAE@XZ
CGunshot::CGunshot() { m_pcNotify = NULL; }

// SYNTHETIC: AOA_2_8_0 0x490A80
// ??_GCGunshot@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x490AA0
// ??1CGunshot@@UAE@XZ
// FUNCTION: AOA_2_8_0 0x44AE40
// ??1CGameView@@UAE@XZ
CGunshot::~CGunshot() {}

// FUNCTION: AOA_2_8_0 0x490BB0
// ?LoadParams@CGunshot@@QAEXXZ
void CGunshot::LoadParams() {
  if (g_pcWorld) {
    g_pcWorld->m_pcParams->GetValue("DEFAULTGUNSHOTPROJPLANE", &m_fProjPlane);
    g_pcWorld->m_pcParams->GetValue("MINTARGETBOUNTYBEFORESCOREACCUM",
                                    &m_fMinTargetBounty);
    g_pcWorld->m_pcParams->GetValue("SCOREACCUMFACTOR", &m_fScoreAccumFactor);
    g_pcWorld->m_pcParams->GetValue("SHOTPROCESSMINDELTATIME",
                                    &m_lMinDeltaTime);
    g_pcWorld->m_pcParams->GetValue("MINRADIUSBEFORESCOREACCUM", &m_fMinRadius);
  } else {
    m_fProjPlane = DEFAULT_PROJ_PLANE;
    m_fMinTargetBounty = DEFAULT_MIN_TARGET_BOUNTY;
    m_fScoreAccumFactor = DEFAULT_SCORE_ACCUM_FACTOR;
    m_lMinDeltaTime = DEFAULT_MIN_DELTA_TIME;
    m_fMinRadius = DEFAULT_MIN_SCORE_RADIUS;
  }
  ApplyProjPlane(m_fProjPlane);
}

// FUNCTION: AOA_2_8_0 0x490C90
// ?SetNotify@CGunshot@@QAEXPAVCGunshotNotify@@@Z
void CGunshot::SetNotify(CGunshotNotify* pcNotify) {
  if (m_pcNotify == pcNotify) return;
#line LINE_IN(108, 111, 112)
  AOA_ASSERT(pcNotify);
  AOA_ASSERT(m_pcNotify == NULL);
  m_pcNotify = pcNotify;
}

// FUNCTION: AOA_2_8_0 0x490D00
// ?ClearNotify@CGunshot@@QAEXPAVCGunshotNotify@@@Z
void CGunshot::ClearNotify(CGunshotNotify* pcNotify) {
  if (pcNotify && m_pcNotify) {
#line LINE_IN(119, 122, 123)
    AOA_ASSERT(m_pcNotify == pcNotify);
    m_pcNotify = NULL;
  }
}

// FUNCTION: AOA_2_8_0 0x490D50
// ?OnObjectGfxChanged@CGunshot@@UAEXPAVCGameShip@@_N@Z
void CGunshot::OnObjectGfxChanged(CGameShip* pcShip, bool bSelf) {
  AddTarget(pcShip);
}

// FUNCTION: AOA_2_8_0 0x490D60
// ?OnObjectRemoved@CGunshot@@UAEXPAVCGameShip@@@Z
void CGunshot::OnObjectRemoved(CGameShip* pcShip) {
  for (CLinkIDNode<CGunshotItem, unsigned int>* pcNode = m_cShots.m_pcFirstNode;
       pcNode != NULL; pcNode = pcNode->m_pcNext) {
    CGunshotItem* pcShot = pcNode->m_pcItem;
    int i = 0;
    for (unsigned int n = pcShot->m_cTargets.m_uCount; n > 0u; n--) {
      if (pcShot->m_cTargets[i].m_pcShip == pcShip)
        pcShot->m_cTargets.Remove(i, i);
      else
        i++;
    }
  }
}

// FUNCTION: AOA_2_8_0 0x490EA0
// ?OnSelfRemoved@CGunshot@@UAEXPAVCGameShip@@_N@Z
void CGunshot::OnSelfRemoved(CGameShip* pcShip, bool bSelf) {
  for (CLinkIDNode<CGunshotItem, unsigned int>* pcNode = m_cShots.m_pcFirstNode;
       pcNode != NULL; pcNode = pcNode->m_pcNext) {
    CGunshotItem* pcShot = pcNode->m_pcItem;
    int i = 0;
    for (unsigned int n = pcShot->m_cTargets.m_uCount; n > 0u; n--) {
      if (pcShot->m_cTargets[i].m_pcShip == pcShip)
        pcShot->m_cTargets.Remove(i, i);
      else
        i++;
    }
  }
}

// FUNCTION: AOA_2_8_0 0x490FE0
// ?SetProjPlane@CGunshot@@QAEXM@Z
void CGunshot::SetProjPlane(float fProjPlane) { ApplyProjPlane(fProjPlane); }

// How near a shot has to pass the target: the radius of the ray that tests it.
// FUNCTION: AOA_2_8_0 0x491000
// ?GetHitRadius@CGunshot@@QAEMPAVCGunshotItem@@PAVCGameShip@@@Z
float CGunshot::GetHitRadius(CGunshotItem* pcShot, CGameShip* pcShip) {
  float fRadius = HIT_BASE_RADIUS;
  CGfxObj* pcGfxObj = pcShip->m_pcGfxObj;
  float fDist;
  if (pcShot->m_bOwnShot)
    fDist = pcGfxObj->m_fDist;
  else {
    float fX = pcGfxObj->m_cNode.m_cFrame.m_vPos.x - pcShot->m_vOrigin.x;
    float fY = pcGfxObj->m_cNode.m_cFrame.m_vPos.y - pcShot->m_vOrigin.y;
    float fZ = pcGfxObj->m_cNode.m_cFrame.m_vPos.z - pcShot->m_vOrigin.z;
    fDist = (float)sqrt(fX * fX + fY * fY + fZ * fZ);
  }
  float fSize = pcGfxObj->m_fRadius;
  if (pcShip->m_bMissile) {
    fRadius = HIT_SMALL_RADIUS - fSize;
    if (fRadius < 0.0f) fRadius = 0.0f;
    float fTwiceDist = fDist + fDist;
    if (fTwiceDist > HIT_FAR_RANGE)
      fRadius +=
          (1.0f - HIT_FAR_RANGE / fTwiceDist) * (fSize * HIT_SMALL_SCALE);
  } else if (fDist > HIT_FAR_RANGE && fSize < HIT_LARGE_RADIUS)
    return (1.0f - HIT_FAR_RANGE / fDist) * (fSize * HIT_FAR_SCALE);
  return fRadius;
}

// FUNCTION: AOA_2_8_0 0x491110
// ?InReach@CGunshot@@QAE_NPAVCGunshotItem@@PAVCGameShip@@@Z
// Whether the ship can come into the shot's way before the shot expires.
// CVector::Set stays a call here because six or more inline calls follow the
// subtraction.
bool CGunshot::InReach(CGunshotItem* pcShot, CGameShip* pcShip) {
  CGfxObj* pcGfxObj = pcShip->m_pcGfxObj;
  if (pcGfxObj != NULL && pcShip->m_bActive && !pcShip->m_bChaseTarget &&
      pcShip->m_bEnabled && pcShip->m_dwNetId != pcShot->m_dwOwner) {
    float fLeft = (pcShot->m_dwLifetime - pcShot->m_dwAge) / MS_PER_SECOND_F;
    float fRange = fLeft * pcShot->m_fSpeed;
    CVector vDir;
    vDir = (const CVector&)pcGfxObj->m_cNode.m_cFrame.m_vPos -
           (const CVector&)pcShot->m_vPos;
    float fDist = vDir.Normalize();
    float fAlong = vDir.Dot((const CVector&)pcShot->m_vDir) * fDist;
    pcGfxObj = pcShip->GetGfxObj();
    if (pcGfxObj != NULL) {
      float fSize = pcGfxObj->GetRadius();
      float fExtra;
      if (pcShip->m_bMissile || fSize < HIT_EXTRA_RADIUS)
        fExtra = (HIT_SMALL_RADIUS - fSize) * HIT_SMALL_SCALE;
      else
        fExtra = fSize;
      if (fExtra > HIT_LARGE_RADIUS) fExtra = 0.0f;
      float fRadius =
          pcGfxObj->GetVelocity().GetLength() * fLeft + (fSize + fExtra);
      if ((fAlong > 0.0f || -fAlong <= fRadius) &&
          (fRange >= fAlong || fAlong - fRadius <= fRange) &&
          Sqr(fDist) - Sqr(fAlong) <= Sqr(fRadius))
        return true;
    }
  }
  return false;
}

// FUNCTION: AOA_2_8_0 0x491340
// ?AddTarget@CGunshot@@QAEXPAVCGameShip@@@Z
void CGunshot::AddTarget(CGameShip* pcShip) {
  if (pcShip->m_pcGfxObj == NULL) return;
  for (CLinkIDNode<CGunshotItem, unsigned int>* pcNode = m_cShots.m_pcFirstNode;
       pcNode != NULL; pcNode = pcNode->m_pcNext) {
    CGunshotItem* pcShot = pcNode->m_pcItem;
    // the original tests entry uFound (always 0 here), not entry i
    unsigned int uFound = 0u;
    for (unsigned int i = 0u; i < pcShot->m_cTargets.m_uCount && !uFound; i++) {
      if (pcShot->m_cTargets[uFound].m_pcShip == pcShip) uFound = i;
    }
    if (!uFound && InReach(pcShot, pcShip)) {
      SGunshotTarget* pcTarget =
          &pcShot->m_cTargets[pcShot->m_cTargets.Add(1u, NULL)];
      pcTarget->m_pcShip = pcShip;
      pcTarget->m_fHitRadius = GetHitRadius(pcShot, pcShip);
    }
  }
}

// Every ship in reach of a new shot becomes one of its targets.
inline void CGunshot::AddTarget(CGunshotItem*& pcShot, CGameShip* pcShip) {
  if (pcShip->m_pcGfxObj != NULL && InReach(pcShot, pcShip)) {
    SGunshotTarget& rsTarget =
        pcShot->m_cTargets[pcShot->m_cTargets.Add(1u, NULL)];
    rsTarget.m_pcShip = pcShip;
    rsTarget.m_fHitRadius = GetHitRadius(pcShot, pcShip);
  }
}

// GLOBAL: AOA_2_8_0 0x5E393C
static DWORD s_dwLastAdvance;
DWORD g_adwUnused3[3];  // 0x5E3940 nothing in the exe refers to it

// FUNCTION: AOA_2_8_0 0x4913F0
// ?Advance@CGunshot@@QAEXK@Z
void CGunshot::Advance(DWORD dwTime) {
  DWORD dwDelta = dwTime - s_dwLastAdvance;
  float fSecs = dwDelta / MS_PER_SECOND_F;
  s_dwLastAdvance = dwTime;
  CLinkIDNode<CGunshotItem, unsigned int>* pcNode = m_cShots.m_pcFirstNode;
  while (pcNode != NULL) {
    CGunshotItem* pcShot = pcNode->m_pcItem;
    pcShot->m_dwAge += dwDelta;
    if (pcShot->m_dwAge > pcShot->m_dwLifetime) {
      CLinkIDNode<CGunshotItem, unsigned int>* pcExpired = pcNode;
      pcNode = pcNode->m_pcNext;
      if (pcExpired) delete pcExpired;
      continue;
    }
    if (pcShot->m_bProcess) pcShot->m_vLastPos = pcShot->m_vPos;
    pcShot->m_vPos += pcShot->m_vDir * (fSecs * pcShot->m_fSpeed);
#if AOA_VERSION >= AOA_2_8_2
    {
#else
    if (pcShot->m_dwLastProcess + m_lMinDeltaTime < dwTime) {
#endif
      float fX = pcShot->m_vPos.x - pcShot->m_vLastPos.x;
      float fY = pcShot->m_vPos.y - pcShot->m_vLastPos.y;
      float fZ = pcShot->m_vPos.z - pcShot->m_vLastPos.z;
      pcShot->m_dwLastProcess = dwTime;
      pcShot->m_bProcess = true;
      // this grouping is what reproduces the original's FPU order
      pcShot->m_fTravel = (float)sqrt(fY * fY + (fZ * fZ + fX * fX));
    }
#if AOA_VERSION < AOA_2_8_2
    else pcShot->m_bProcess = false;
#endif
    pcNode = pcNode->m_pcNext;
  }
}

// FUNCTION: AOA_2_8_0 0x491520
// ?Add@CGunshot@@QAEXPAVCGameShip@@PAVCGunSystemData@@@Z
void CGunshot::Add(CGameShip* pcShooter, CGunSystemData* pcGun) {
  if (pcShooter == NULL || pcGun == NULL) {
    g_cLog.Printf(
        "PANIC[CGunshot::Add]:: NULL argument(s) owner(0x%x) Sys(0x%x)",
        pcShooter, pcGun);
    return;
  }
  CGfxItemBase* pcItem = (CGfxItemBase*)GetGfxLink(pcGun);
  if (pcItem == NULL) {
    g_cLog.Printf(
        "PANIC[CGunshot::Add]:: Gun system is NOT linked to any gfx item. "
        "Owner(%s) Gun(%s)",
        pcShooter->m_szName, pcGun->m_cName.Str());
    return;
  }
  // the shot takes its values from the gun
  CGunshotItem* pcShot = m_cShots.AddNode()->m_pcItem;
  pcShot->m_pcShooter = pcShooter;
  pcShot->m_dwOwner = pcShooter->m_dwNetId;
  pcShot->m_bOwnShot = pcShot->m_dwOwner == g_pcWorld->GetSelf()->m_dwNetId;
  pcShot->m_dwCaliber = pcGun->GetCaliber();
  pcShot->m_dwMuzzleSpeed = pcGun->m_usMuzzleSpeed;
  pcShot->m_dwSystemId = pcGun->m_dwId;
  pcShot->m_usCracking = pcGun->m_usCracking;
  pcShot->m_fDeharm = pcGun->GetDeharm();
  pcShot->m_dwLifetime = pcGun->m_usShotLife;
  pcShot->m_iGrade = (char)pcGun->m_iGrade;
  pcShot->m_dwAge = 0u;
  pcShot->m_dwLastProcess = g_cFrameStats.m_dwTime;
  pcShot->m_bProcess = true;
  // Where it flies. Guns that are fixed to the ship aim at a point straight
  // ahead of the ship, so that their shots meet there.
  CVector vAim;
  vAim = pcItem->GetWorldDirRef();
  if (pcGun->m_dwGunType != ceSystemTurret) {
    CVector vOff;
    vOff.x = -pcItem->m_cNode.m_cFrame.m_vPos.x;
    vOff.y = -(float)(pcItem->m_cNode.m_cFrame.m_vPos.y);
    vOff.z = GUN_AIM_DIST - pcItem->m_cNode.m_cFrame.m_vPos.z;
    pcItem->GetWorldMatrix()->Transform(&vOff);
    vAim += vOff;
  } else
    g_cBeams.Fire(pcGun, pcItem);
  // the axes of the shot, with the aim as the third
  ((CVector&)pcShot->m_vRight).Set(0.0f, 1.0f, 0.0f);
  vAim.Normalize();
  ((CVector&)pcShot->m_vRight).CrossWith(vAim);
  ((CVector&)pcShot->m_vRight).Normalize();
  pcShot->m_vUp = vAim;
  ((CVector&)pcShot->m_vUp).CrossWith((CVector&)pcShot->m_vRight);
  ((CVector&)pcShot->m_vUp).Normalize();
  pcShot->m_vAim = vAim;
  // its velocity: the muzzle speed and the ship's own
  pcShot->m_vDir = vAim * (float)pcGun->m_usMuzzleSpeed;
  CVector vShip(pcShooter->m_sState.m_vVelocity.x,
                pcShooter->m_sState.m_vVelocity.y,
                pcShooter->m_sState.m_vVelocity.z);
  ((CVector&)pcShot->m_vDir) += vShip;
  pcShot->m_fSpeed = ((CVector&)pcShot->m_vDir).GetLenRoot();
  ((CVector&)pcShot->m_vDir).Normalize();
  const D3DVECTOR& rvPos = *pcItem->GetWorldPos();
  pcShot->SetPos(rvPos);
  pcShot->SetTravel(0.0f);
  pcShot->m_vOrigin = pcShot->m_vPos;

  // everything that it could hit
  unsigned int i;
  for (i = 0u; i < g_pcWorld->m_usMaxObjects; i++)
    AddTarget(pcShot, g_pcWorld->GetShip(i));
  for (CGameShip* pcShip = g_pcWorld->m_pcTerrainObjects->m_pcFirst;
       pcShip != NULL; pcShip = pcShip->m_pcNext)
    AddTarget(pcShot, pcShip);
  for (i = 0u; i < g_pcWorld->m_ucMaxPlayers; i++) {
    CPlayer* pcSelf = &g_pcWorld->m_acSelf[i];
    AddTarget(pcShot, pcSelf);
  }
  // count the shots when a ship is watched
  if (g_pcWorld->m_pcWatchShip == NULL) return;
  if (pcShot->m_bOwnShot) g_pcWorld->m_lSelfShots++;
  if (pcShooter == g_pcWorld->m_pcWatchShip) g_pcWorld->m_lWatchShots++;
  g_cLog.Printf("Me[%ld] %s[%ld]", g_pcWorld->m_lSelfShots,
                g_pcWorld->m_pcWatchShip->m_szName, g_pcWorld->m_lWatchShots);
}

// Template instantiations emitted in this obj (code in UtilCode\LinkList.hpp):
// TEMPLATE: AOA_2_8_0 0x492650
// ?AddNode@?$CLinkIDList@VCGunshotItem@@I@@QAEPAV?$CLinkIDNode@VCGunshotItem@@I@@XZ
// SYNTHETIC: AOA_2_8_0 0x492800
// ??_G?$CLinkIDNode@VCGunshotItem@@I@@UAEPAXI@Z
// VTABLE: AOA_2_8_0 0x59D268
// class CLinkIDNode<CGunshotItem, unsigned int>
// FUNCTION: AOA_2_8_0 0x492930
// ??1CGunshotItem@@QAE@XZ

// FUNCTION: AOA_2_8_0 0x491B70
// ?Update@CGunshot@@QAEXXZ
void CGunshot::Update() {
  CGfxHitTest sHit;
  sHit.m_bMeshes = true;
  sHit.m_fRadius = 0.0f;
  sHit.m_fBoxRadius = HIT_BOX_RADIUS;
  sHit.m_bDetails = true;
  sHit.m_bFirstOnly = true;
  // The own ship's meshes, which are not drawn, count as visible during the
  // tests, though these only ask for m_bEnabled and m_bSizeOk.
  CPlayer* pcSelf = g_pcWorld->GetSelf();
  if (pcSelf != NULL && pcSelf->GetGfxObj() != NULL) {
    for (CLinkIDNode<CGfxMesh, unsigned int>* pcLink =
             pcSelf->GetGfxObj()->m_cMeshes.GetFirstNode();
         pcLink != NULL; pcLink = pcLink->GetNext())
      pcLink->GetItem()->SetItemVisible(true);
  }
  CLinkIDNode<CGunshotItem, unsigned int>* pcNode = m_cShots.GetFirstNode();
  while (pcNode != NULL) {
    CGunshotItem* pcShot = pcNode->GetItem();
    if (!pcShot->m_bProcess) {
      pcNode = pcNode->GetNext();
      continue;
    }
    CLinkIDNode<CGunshotItem, unsigned int>* pcSpent = NULL;
    for (unsigned int i = 0u; i < pcShot->m_cTargets.m_uCount; i++) {
      SGunshotTarget& rsTarget = pcShot->m_cTargets[i];
      CGameShip* pcObj = rsTarget.m_pcShip;
#line LINE_IN(602, 609, 610)
      AOA_ASSERT(pcObj);
      CGfxObj* pcGfxObj = pcObj->GetGfxObj();
      if (pcGfxObj == NULL) continue;
      if (pcObj->GetNetId() == pcShot->m_dwOwner && !pcObj->m_bHitBySelf)
        continue;
      if (pcObj != pcSelf && !pcGfxObj->m_bEnabled) continue;
      if (pcObj->m_bMissile) {
        sHit.m_bSpheresOnly = true;
        sHit.m_fRadius = GetHitRadius(pcShot, rsTarget.m_pcShip);
      } else {
        sHit.m_bSpheresOnly = false;
        sHit.m_fRadius = rsTarget.m_fHitRadius;
      }
#if AOA_VERSION >= AOA_2_9_2
      if (!pcObj->m_bSolid) continue;
#endif
      if (pcObj->m_iTerrainType >= TERRAIN_FLAG &&
          pcObj->m_iTerrainType <= TERRAIN_TEAM_FLAG)
        continue;
      if (!HitTest(pcShot, pcObj, pcGfxObj, &sHit)) continue;
      pcObj->m_dwLastHitTime = g_cFrameStats.m_dwTime;
      if (g_pcSound->SetSoundByKinetics(ceSoundIMPACT1,
                                        &g_pcWorld->GetSelf()->m_sState,
                                        &pcObj->m_sState))
        g_pcSound->Play(ceSoundIMPACT1, false, true);
      pcObj->SetAttacker(pcShot->m_dwOwner);
      pcObj->m_dwLastAttacker = pcShot->m_dwOwner;
      ShakeShip(pcObj);
      DoHit(pcShot->m_pcShooter, pcObj, pcShot->m_usCracking,
            pcShot->m_fDeharm);
      if (pcObj == g_pcWorld->GetSelf())
        g_pcWorld->m_pcHitTakenLog->AddEntry(pcShot->m_dwOwner,
                                             (char)pcShot->m_dwSystemId);
      else if (pcShot->m_bOwnShot) {
        g_pcWorld->IncShotsHit();
        if (pcObj->m_bLogHits)
          g_pcWorld->GetHitLog()->AddEntry(pcObj->GetNetId(),
                                           (char)pcShot->m_dwSystemId);
      }
      g_pcComm->SetNextEvent(EVENT_CLEAR_INCOMING_DAMAGE);
      if (pcGfxObj->GetRadius() < sHit.m_fBoxRadius) {
        pcShot->m_usCracking = 0u;
        pcShot->m_fDeharm = 0;
      }
      if (pcShot->m_usCracking == 0u) {
        pcSpent = pcNode;
        break;
      }
    }
    pcNode = pcNode->GetNext();
    if (pcSpent != NULL) delete pcSpent;
  }
  if (pcSelf != NULL && pcSelf->GetGfxObj() != NULL) {
    for (CLinkIDNode<CGfxMesh, unsigned int>* pcLink =
             pcSelf->GetGfxObj()->m_cMeshes.GetFirstNode();
         pcLink != NULL; pcLink = pcLink->GetNext())
      pcLink->GetItem()->SetItemVisible(false);
  }
}

// Reports a hit to whoever waits for it.
inline void CGunshot::Notify(CGfxItemBase* pcItem, CGunshotItem* pcShot,
                             SGfxHit* psHit) {
  if (m_pcNotify)
    m_pcNotify->OnHit(g_cFrameStats.m_dwTime, pcItem, pcShot, psHit);
}

// Whether a shot hits the ship on its way since the last test. Far off the
// ship's sphere is enough; near by the shot goes through the systems it meets,
// losing some of its strength to each, until one stops it or it meets the hull.
// The test goes along the gun's aim, although the shot flies along m_vDir,
// which has the shooter's own speed in it.
// FUNCTION: AOA_2_8_0 0x491FB0
// ?HitTest@CGunshot@@QAE_NPAVCGunshotItem@@PAVCGameShip@@PAVCGfxItemBase@@PAVCGfxHitTest@@@Z
bool CGunshot::HitTest(CGunshotItem* pcShot, CGameShip* pcShip,
                       CGfxItemBase* pcItem, CGfxHitTest* pcHit) {
  if (pcItem->m_fRadius < pcHit->m_fBoxRadius) {
    bool bHit =
        pcItem->HitTest((CVector&)pcShot->m_vLastPos, (CVector&)pcShot->m_vAim,
                        pcShot->m_fTravel, pcHit);
    if (bHit) {
      Notify(pcItem, pcShot, pcHit->m_cHitItemList.GetList());
    }
    return bHit;
  }
  if (pcShot->m_fTravel >= LEAST_HIT_TRAVEL) {
    CGfxHitTest cHit;
    cHit.SetDummies(true);
    cHit.SetMeshes(true);
    cHit.m_fBoxRadius = HIT_BOX_RADIUS;
    cHit.m_bDetails = true;
    cHit.m_bFirstOnly = false;
    cHit.m_cSkipIds = pcShot->m_cSkipIds;
    bool bTouch = false;
    {
      const CVector& rvPos = (const CVector&)pcShot->m_vLastPos;
      const CVector& rvAim = (const CVector&)pcShot->m_vAim;
      float fTravel = pcShot->m_fTravel;
      CVector vAim;
      vAim = rvAim;
      if (pcItem->HitTest(rvPos, vAim, fTravel, &cHit)) bTouch = true;
    }
    if (bTouch == false) {
      return false;
    }
    float fPercent = 0;
    float fCracking = pcShot->m_usCracking;
    float fDeharm = pcShot->m_fDeharm;
    if (fCracking != 0.0f) {
      SGfxHit* psHull = NULL;
      for (unsigned int i = 0u; i < cHit.m_cHitItemList.GetCount(); i++) {
        SGfxHit* psHit = &cHit.m_cHitItemList[i];
        CGfxItemBase* pcGfxItem = cHit.m_cHitItemList[i].pcGfxItem;
#line LINE_IN(865, 871, 879)
        AOA_ASSERT(pcGfxItem);
        pcShot->m_cSkipIds.Add((DWORD&)pcGfxItem);
        CShipSystem* pcSystem = NULL;
        bool bStopped = false;
        if (pcGfxItem->m_eType == CGfxItemBase::ceTypeMesh) {
          psHull = psHit;
        } else {
          pcSystem = (CShipSystem*)(CLifeLinkItem*)pcGfxItem->GetLinkByData(
              ceLinkItemSystem);
        }
        if (pcSystem != NULL && pcSystem->m_fLevel > 0.0f) {
          if (pcSystem->m_iType == ceSystemShield && psHull != NULL) break;
#if AOA_VERSION >= AOA_2_9_2
          g_cLog.Printf(
              "Shot(%d) passing through system(%s:%.2f) before(C:%.2f D:%.2f)",
              pcShot->m_dwSystemId, pcSystem->GetName().Str(),
              pcSystem->GetLevel(), fCracking, fDeharm);
#endif
          bStopped = pcSystem->TakeDamage(&fPercent, &fCracking, &fDeharm);
        }
        if (bStopped) {
          if (fCracking < 0.0f) {
            fCracking = 0;
          }
          if (fDeharm < 0.0f) {
            fDeharm = 0;
          }
#if AOA_VERSION >= AOA_2_9_2
          g_cLog.Printf("Shot(%d) hit system(%s:%.2f) after(C:%.2f D:%.2f)",
                        pcShot->m_dwSystemId, pcSystem->GetName().Str(),
                        pcSystem->GetLevel(), fCracking, fDeharm);
#endif
          pcShot->m_usCracking = (unsigned short)fCracking;
          pcShot->m_fDeharm = fDeharm;
          Notify(pcItem, pcShot, psHit);
          SSystemDamage sEntry;
          sEntry.m_usSystemId = (unsigned short)pcSystem->GetId();
          sEntry.m_fCracking = fCracking;
          sEntry.m_fDeharm = fDeharm;
          sEntry.m_pcObj = pcShip;
          g_pcWorld->AddSystemDamage(sEntry);
          if (fPercent >= PERCENT_PER_WHOLE) {
            g_cBeams.OnSystemDestroyed(pcSystem, pcGfxItem);
          }
          return true;
        }
      }
      if (psHull != NULL) {
        Notify(pcItem, pcShot, psHull);
        pcShot->m_usCracking = 0u;
        pcShot->m_fDeharm = 0;
        return true;
      }
      return false;
    }
  }
  return false;
}

// FUNCTION: AOA_2_8_0 0x492470
// ?ShakeShip@CGunshot@@QAEXPAVCGameShip@@@Z
void CGunshot::ShakeShip(CGameShip* pcShip) {
  if (!pcShip->m_bTerrain && pcShip->m_pcGfxObj != NULL &&
      pcShip->m_pcGfxObj->m_fRadius < SHAKE_MAX_RADIUS)
    g_pcFlightEngine->StartShake(&pcShip->m_sState.m_sShake, SHOT_SHAKE);
}

// FUNCTION: AOA_2_8_0 0x4924C0
// ?DoHit@CGunshot@@QAEXPAVCGameShip@@0MM@Z
void CGunshot::DoHit(CGameShip* pcShooter, CGameShip* pcTarget, float fCracking,
                     float fDeharm) {
  if (pcShooter == g_pcWorld->GetSelf())
    DoFromSelfTrivia((CPlayer*)pcShooter, pcTarget, fCracking, fDeharm);
  float fMul = 1.0f;
  if (pcTarget == g_pcWorld->GetSelf() && !pcShooter->m_bTerrain) {
    char cMod = (char)pcShooter->m_fDamageMod;
    if (cMod < 0) fMul = 1.0f - cMod * -SHARE_PER_PERCENT;
  }
  fDeharm = fMul * fDeharm;
  pcTarget->DoDamage(fCracking, fDeharm);
  pcTarget->SetAttacker(pcShooter->GetNetId());
}

// FUNCTION: AOA_2_8_0 0x4925C0
// ?DoFromSelfTrivia@CGunshot@@QAEXPAVCPlayer@@PAVCGameShip@@MM@Z
void CGunshot::DoFromSelfTrivia(CPlayer* pcSelf, CGameShip* pcTarget,
                                float fCracking, float fDeharm) {
  CGamePlayer* pPlayer = pcSelf->m_pcPlayer;
  if (pPlayer == NULL) {
    g_cLog.Printf("WARNING CGunshot::DoFromSelfTrivia null player info");
    return;
  }
  if (pcTarget->m_fBounty > m_fMinTargetBounty && !pcTarget->m_bInSafeZone &&
      pcTarget->m_pcGfxObj != NULL &&
      pcTarget->m_pcGfxObj->m_fRadius < m_fMinRadius &&
      !pcTarget->m_bPrivMode) {
    float fScore = pcSelf->m_fBounty;
    fScore += fCracking;
    pPlayer->m_lScore += (long)(fScore * m_fScoreAccumFactor);
  }
}

// Out-of-line copies of inline and template code that the linker kept
// from this obj (or from an earlier obj with the same code):
// FUNCTION: AOA_2_8_0 0x466590
// ??1CGfxHitTest@@QAE@XZ
