#line 2 "D:\\dv\\aoa\\src\\DirectXCode\\DxShotHit.cpp"
#if AOA_VERSION >= AOA_2_9_2
#line 2 "C:\\dv\\aoa\\src\\DirectXCode\\DxShotHit.cpp"
#endif
// The flashes where shots hit ships (original: D:\dv\aoa\src\DirectXCode\
// DxShotHit.cpp, 0x53F210-0x540CD9).
#define VARARRAY_DEFINE_COPY_AS
// the headers below need these first
#include "Str.hpp"
#include "WinTypes.hpp"

#include <math.h>
#include "AoAAssert.hpp"
#include "AoAGame.h"
#include "DxCapShipMesh.hpp"
#include "DxShotHit.hpp"
#include "DxSmokeEmitter.hpp"
#include "GfxObj.hpp"
#include "LinkList.hpp"
#include "TerrainNames.hpp"

#define HIT_VERTEX (D3DFVF_XYZ | D3DFVF_DIFFUSE)
#define HIT_TEXTURE "HitFx2.tga"
#define MAX_HIT_DIST 30000.0f
#define LARGE_ASTEROID_RADIUS 3000.0f
#define ASTEROID_NAME "Astr"
#define ASTEROID_HIT_EFFECT "asteroid-hit.sfx"
#define HIT_LIFETIME 600u    // ms
#define HIT_FRAMES 25u       // pictures in the texture, 5 by 5
#define HIT_FRAME_TIME 630u  // ms for all of them
#define FRAME_COLUMNS 5
#define FRAME_SIZE 0.19921875f  // in the texture
#define HIT_HEIGHT 10.0f        // above the hull at first
#define HIT_SINK 5.0f           // and how much it comes down in a frame
#define MIN_HIT_SIZE 15.0f
#define GROWTH 120.0f
#define MAX_DRAW_DIST 12000.0f
#define MIN_HIT_COS 0.6246950626373291f
#define HITS_STEP 5u                // how the lists grow
#define SPLINTER_COLOR COLOR_WHITE  // the line that flies off
#define SPLINTER_END_COLOR 0x88C1AEE1u

// one axis of a frame
inline void GetAxis(CVector* pvAxis, const D3DVECTOR& rvVec) {
  pvAxis->Set(rvVec.x, rvVec.y, rvVec.z);
}

// the way a frame looks
inline CVector GetViewDir(const CFrame* pcFrame) {
  CVector vDir;
  GetAxis(&vDir, pcFrame->m_vDir);
  return vDir;
}

// moves a point
inline void MoveBy(CVector& rvPos, const CVector& rvWay) {
  rvPos.x = rvWay.x + rvPos.x;
  rvPos.y = rvWay.y + rvPos.y;
  rvPos.z = rvWay.z + rvPos.z;
}

// goes back by a way
inline void MoveBack(CVector& rvPos, const CVector& rvWay) {
  rvPos.x = rvPos.x - rvWay.x;
  rvPos.y = rvPos.y - rvWay.y;
  rvPos.z = rvPos.z - rvWay.z;
}

// turns a vector into a frame's own axes
inline void TurnBack(const CFrame& rcFrame, CVector* pvVec) {
  float fZ = (rcFrame.m_vDir.y * pvVec->y + rcFrame.m_vDir.z * pvVec->z) +
             rcFrame.m_vDir.x * pvVec->x;
  float fY = (rcFrame.m_vUp.y * pvVec->y + rcFrame.m_vUp.z * pvVec->z) +
             rcFrame.m_vUp.x * pvVec->x;
  pvVec->x = (rcFrame.m_vRight.y * pvVec->y + rcFrame.m_vRight.z * pvVec->z) +
             rcFrame.m_vRight.x * pvVec->x;
  pvVec->y = fY;
  pvVec->z = fZ;
}

// the cross product, kept in the first vector
inline CVector& CrossWith(CVector& rvA, const CVector& rvVec) {
  float fX = rvA.x;
  float fY = rvA.y;
  rvA.x = fY * rvVec.z - rvA.z * rvVec.y;
  rvA.y = (rvVec.x * rvA.z) - rvVec.z * fX;
  rvA.z = (fX * rvVec.y) - (fY * rvVec.x);
  return rvA;
}

#if AOA_VERSION >= AOA_2_8_2
// how long a vector with these parts is
inline float GetLengthOf(float fX, float fY, float fZ) {
  return sqrtf(fX * fX + (fY * fY) + fZ * fZ);
}
#endif

// makes a vector one long
inline void Unit(CVector& rvVec) { rvVec.Normalize(); }

// FUNCTION: AOA_2_8_0 0x53F210
// ??0CItemHits@@QAE@PAVCGfxItemBase@@@Z
CItemHits::CItemHits(CGfxItemBase* pcItem)
    : m_cPos(true), m_dwItemType(pcItem->m_eType) {
  Link(pcItem, m_dwItemType, true);
  m_cPos.SetSimpleCopy(true);
  m_cPos.SetGrowBy(HITS_STEP);
  m_cNormals.SetSimpleCopy(true);
  m_cNormals.SetGrowBy(HITS_STEP);
  m_cRights.SetSimpleCopy(true);
  m_cRights.SetGrowBy(HITS_STEP);
  m_cUps.SetSimpleCopy(true);
  m_cUps.SetGrowBy(HITS_STEP);
  m_cStarts.SetSimpleCopy(true);
  m_cStarts.SetGrowBy(HITS_STEP);
  m_cEnds.SetSimpleCopy(true);
  m_cEnds.SetGrowBy(HITS_STEP);
}

// SYNTHETIC: AOA_2_8_0 0x53F3E0
// ??_GCItemHits@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x53F400
// ??1CItemHits@@UAE@XZ

// FUNCTION: AOA_2_8_0 0x53F520
// ?OnUnlink@CItemHits@@UAEXKK_N@Z
void CItemHits::OnUnlink(unsigned long dwOwnerId, unsigned long dwData,
                         bool bByPartner) {
  m_cEnds.Fill(0u);
}

// FUNCTION: AOA_2_8_0 0x53F550
// ?Add@CItemHits@@QAEIXZ
unsigned int CItemHits::Add() {
  unsigned int uIndex = m_cPos.AddNew(1u);
  unsigned int uTest = m_cNormals.AddNew(1u);
#line LINE_IN(109, 110, 110)
  AOA_ASSERT(uTest == uIndex);
  uTest = m_cRights.AddNew(1u);
#line LINE_IN(112, 113, 113)
  AOA_ASSERT(uTest == uIndex);
  uTest = m_cUps.AddNew(1u);
#line LINE_IN(115, 116, 116)
  AOA_ASSERT(uTest == uIndex);
  uTest = m_cStarts.AddNew(1u);
#line LINE_IN(118, 119, 119)
  AOA_ASSERT(uTest == uIndex);
  uTest = m_cEnds.AddNew(1u);
#line LINE_IN(121, 122, 122)
  AOA_ASSERT(uTest == uIndex);
  return uIndex;
}

// FUNCTION: AOA_2_8_0 0x53F800
// ??0CDxShotHitMgr@@QAE@XZ
CDxShotHitMgr::CDxShotHitMgr() {
  m_pcTarget = NULL;
  m_uActiveHitCount = 0u;
  m_cLists.SetSize(ceListCount);
  for (unsigned int i = 0u; i < m_cLists.GetCount(); i++) {
    DWORD dwFVF = HIT_VERTEX;
    D3DPRIMITIVETYPE eType = D3DPT_TRIANGLELIST;
    switch (i) {
      case ceListLines:
        eType = D3DPT_LINELIST;
        break;
      case ceListQuads:
        dwFVF = HIT_VERTEX | D3DFVF_TEX1;
        break;
    }
    m_cLists[i].m_ePrimType = eType;
    m_cLists[i].SetFVF(dwFVF);
    m_cLists[i].Rebuild();
  }
}

// SYNTHETIC: AOA_2_8_0 0x53F900
// ??_GCDxShotHitMgr@@UAEPAXI@Z

// FUNCTION: AOA_2_8_0 0x53F920
// ??1CDxShotHitMgr@@UAE@XZ
CDxShotHitMgr::~CDxShotHitMgr() {}

// FUNCTION: AOA_2_8_0 0x53FA50
// ?SetTarget@CDxShotHitMgr@@QAEXPAVCDx3DSurface@@@Z
void CDxShotHitMgr::SetTarget(CDx3DSurface* pcTarget) {
#line LINE_IN(177, 178, 178)
  AOA_ASSERT(pcTarget);
  m_pcTarget = pcTarget;
  SetTexture(HIT_TEXTURE, true);
}

// Shows a hit on pcItem: on a large ship at its shield, on a large asteroid as
// an effect, on any other as a flash and a splinter.
// FUNCTION: AOA_2_8_0 0x53FAA0
// ?OnHit@CDxShotHitMgr@@UAEXKPAVCGfxItemBase@@PAVCGunshotItem@@PAUSGfxHit@@@Z
void CDxShotHitMgr::OnHit(DWORD dwTime, CGfxItemBase* pcItem,
                          CGunshotItem* pcShot, SGfxHit* psHit) {
  float fEdgeDist = pcItem->m_fEdgeDist;
  if (fEdgeDist > MAX_HIT_DIST) return;
  // a large ship shows a hit on its shield
  if (psHit->pcGfxItem) {
    CDxCapShipMesh* pcMesh =
        (CDxCapShipMesh*)pcItem->GetLinkByData(CGfxItemBase::ceLinkDxMesh);
    if (pcMesh && pcMesh->GetKind() == DXOBJ_CAP_SHIP) {
      pcMesh->OnHit(dwTime, (DWORD)pcShot, psHit);
      return;
    }
#if AOA_VERSION >= AOA_2_8_2
    // a large asteroid has an effect of its own
    float fRadius = pcItem->GetRadius();
    if (fRadius > LARGE_ASTEROID_RADIUS &&
        pcItem->m_cName.CompareWild(ASTEROID_NAME, false)) {
      CGfxSfxMgr* pcSfxMgr = g_pcGfx->m_pcSfxMgr;
      const CVector& rvLocalNormal = psHit->m_vLocalNormal;
      CVector vNormal = rvLocalNormal;
      CVector vDir(vNormal.x, -vNormal.z, vNormal.y);
      int iItemId = pcItem->m_iItemId;
      CGfxSfx* pcSfx = pcSfxMgr->Add(ASTEROID_HIT_EFFECT, &psHit->m_vPos,
                                     iItemId, &vDir, &vNormal);
      if (pcSfx) pcSfx->Attach(pcItem);
      return;
    }
#endif
  }
  pcItem->GetWorldMatrix();
  pcItem->GetWorldPos();
  CItemHits* pcHits = FindHits(pcItem);
  if (!pcHits) pcHits = AddHits(pcItem);
  unsigned int uIndex = pcHits->Add();
  pcHits->SetTimes(uIndex, dwTime, dwTime + HIT_LIFETIME);
  // where it was hit, or on a ball around it where the shot came from
  if (psHit && psHit->m_bHasPoint) {
    const CVector& rvNormal = psHit->m_vLocalNormal;
    CVector vPos = psHit->m_vPos + rvNormal * HIT_HEIGHT;
    pcHits->m_cPos[uIndex] = vPos;
    pcHits->m_cNormals[uIndex] = rvNormal;
  } else {
    CVector vPos;
    vPos.SetDiff((const CVector&)pcShot->m_vLastPos, pcItem->GetPos());
    TurnBack(pcItem->m_cNode.m_cFrame, &vPos);
    vPos.NormalizeLen();
    pcHits->m_cNormals[uIndex] = vPos;
    vPos *= pcItem->GetRadius();
    pcHits->m_cPos[uIndex] = vPos;
  }
  // the flash lies flat on the ship
  CVector& rvRight = pcHits->m_cRights[uIndex];
  CFrame* pcFrame = pcShot->m_pcShooter->m_pcGfxObj->m_cNode.GetMatrix();
  GetAxis(&rvRight, pcFrame->m_vRight);
  CrossWith(rvRight, pcHits->m_cNormals[uIndex]);
  // both versions do the same, worded differently
#if AOA_VERSION >= AOA_2_8_2
  rvRight.DivideBy(GetLengthOf(rvRight.x, rvRight.y, rvRight.z));
#else
  rvRight.NormalizeLen();
#endif
  CVector& rvUp = pcHits->m_cUps[uIndex];
  rvUp = pcHits->m_cNormals[uIndex];
  CrossWith(rvUp, rvRight);
  // both versions do the same, worded differently
#if AOA_VERSION >= AOA_2_8_2
  rvUp.DivideBy(GetLengthOf(rvUp.x, rvUp.y, rvUp.z));
#else
  Unit(rvUp);
#endif
  AddHit();
}

// the picture of the flash at a time
inline int GetHitFrame(DWORD dwTime, DWORD dwStart) {
  return (dwTime * HIT_FRAMES - dwStart * HIT_FRAMES) / HIT_FRAME_TIME;
}

// where a ship is
inline const CVector& GetShipPos(const CGfxObj* pcGfxObj) {
  return (const CVector&)pcGfxObj->m_cNode.m_cFrame.m_vPos;
}

// FUNCTION: AOA_2_8_0 0x53FE50
// ?UpdateHitEffects@CDxShotHitMgr@@QAEXKPAX@Z
void CDxShotHitMgr::UpdateHitEffects(DWORD dwTime, void* pvUnused) {
  RemoveOld(dwTime);
  CVarArray<CGfxList>& rcLists = m_cLists;
  for (unsigned int i = 0u; i < rcLists.GetCount(); i++)
    rcLists.m_pacList[i].Empty();
  CGfxObj* pcSelf = g_pcWorld->GetSelf()->m_pcGfxObj;
  if (!pcSelf) return;
  CFrame* pcView = pcSelf->m_cNode.GetMatrix();
  CVector vAhead = GetViewDir(pcView);
  for (CLinkIDNode<CItemHits, CGfxItemBase*>* pcNode = m_cItems.m_pcLastNode;
       pcNode; pcNode = pcNode->m_pcPrev) {
    CItemHits* pcFound = pcNode->GetItem();
    CGfxItemBase* pcItem = pcFound->GetItem();
    CItemHits* pcHits = FindHits(pcItem);
    if (!pcHits || !pcItem->m_bInView) continue;
    CGfxList* pcLines = &m_cLists[ceListLines];
    CGfxList* pcQuads = &m_cLists[ceListQuads];
    // the hits are kept as places on the ship; turn them with it
    CVarArray<CVector> cPos(pcHits->m_cPos, true);
    pcItem->m_cNode.GetMatrix()->TransformAll(&cPos[0u], cPos.GetCount());
    CVarArray<CVector> cRights(pcHits->m_cRights, false);
    CVarArray<CVector> cUps(pcHits->m_cUps, false);
    CVarArray<CVector> cNormals(pcHits->m_cNormals, false);
    pcItem->m_cNode.GetMatrix()->TransformAll(cRights.GetList(),
                                              cRights.GetCount());
    pcItem->m_cNode.GetMatrix()->TransformAll(&cUps[0u], cUps.m_uCount);
    pcItem->m_cNode.GetMatrix()->TransformAll(cNormals.GetList(),
                                              cNormals.GetCount());
    for (unsigned int j = 0u; j < cPos.GetCount(); j++) {
      MoveBy(cPos.GetList()[j], pcItem->GetPos());
      CVector& rvPos = cPos.GetList()[j];
      const CGfxObj* pcGfxObj = g_pcWorld->GetSelf()->m_pcGfxObj;
      const CVector& rvSelf = GetShipPos(pcGfxObj);
      CVector vTo = cPos.m_pacList[j] - rvSelf;
      CVector vDir;
      vDir = vTo;
      // too far away or not in front
      float fDist = vDir.GetLen();
      if (fDist > MAX_DRAW_DIST) continue;
      vDir /= fDist;
      float fCos = vAhead.Dot(vDir);
      if (fCos < MIN_HIT_COS) continue;
      // a flash that grows
      unsigned int uFirst = pcQuads->AddRect(true);
      DWORD dwColor = COLOR_WHITE;
      pcQuads->SetColor(uFirst, RECT_CORNERS, dwColor);
      const CVector& rvRight = cRights[j];
      const CVector& rvUp = cUps[j];
      int iFrame = GetHitFrame(dwTime, pcHits->m_cStarts[j]);
      float fSize = (iFrame * (1.0f / HIT_FRAMES)) * GROWTH + MIN_HIT_SIZE;
      pcQuads->SetVertex(uFirst, (rvRight.x - rvUp.x) * fSize + rvPos.x,
                         (rvRight.y - rvUp.y) * fSize + rvPos.y,
                         (rvRight.z - rvUp.z) * fSize + rvPos.z);
      int iNext = uFirst + 1u;
      pcQuads->SetVertex(iNext, (rvUp.x + rvRight.x) * fSize + rvPos.x,
                         (rvUp.y + rvRight.y) * fSize + rvPos.y,
                         (rvUp.z + rvRight.z) * fSize + rvPos.z);
      pcQuads->SetVertex(uFirst + 2u, (rvUp.x - rvRight.x) * fSize + rvPos.x,
                         (rvUp.y - rvRight.y) * fSize + rvPos.y,
                         (rvUp.z - rvRight.z) * fSize + rvPos.z);
      pcQuads->SetVertex(uFirst + 3u, rvPos.x - (rvUp.x + rvRight.x) * fSize,
                         rvPos.y - (rvUp.y + rvRight.y) * fSize,
                         rvPos.z - (rvUp.z + rvRight.z) * fSize);
      // which of its pictures
      int iColumn = iFrame % FRAME_COLUMNS;
      int iRow = iFrame / FRAME_COLUMNS;
      float fU = iColumn * FRAME_SIZE;
      float fV = iRow * FRAME_SIZE;
      SFVFUV sEnd(fU + FRAME_SIZE, fV + FRAME_SIZE);
      pcQuads->SetVertexUV(uFirst, 0u, fU, fV);
      pcQuads->SetVertexUV(iNext, 0u, sEnd.u, fV);
      pcQuads->SetVertexUV(uFirst + 2u, 0u, sEnd.u, sEnd.v);
      pcQuads->SetVertexUV(uFirst + 3u, 0u, fU, sEnd.v);
      MoveBack(pcHits->m_cPos[j], pcHits->m_cNormals[j] * HIT_SINK);
      // and a splinter that flies off
      unsigned int uLine = pcLines->AddVertices(2u, true);
      pcLines->SetVertexColor(uLine, SPLINTER_COLOR);
      iNext = uLine + 1u;
      pcLines->SetVertexColor(iNext, SPLINTER_END_COLOR);
      pcLines->SetVertex(uLine, rvPos);
      const CVector& rvNormal = cNormals[j];
      pcLines->SetVertex(iNext, rvNormal * (float)iFrame + rvPos);
    }
  }
}

// An inline function of LifeLinker.hpp, whose copy the exe has here:
// FUNCTION: AOA_2_8_0 0x540770
// ?GetLinkByData@CLifeLinker@@QAEPAV1@K@Z

// FUNCTION: AOA_2_8_0 0x5407A0
// ?RemoveOld@CDxShotHitMgr@@QAEXK@Z
void CDxShotHitMgr::RemoveOld(DWORD dwTime) {
  CLinkIDNode<CItemHits, CGfxItemBase*>* pcNode = m_cItems.m_pcFirstNode;
  while (pcNode) {
    CItemHits* pcHits = pcNode->m_pcItem;
    unsigned int uCount = pcHits->m_cEnds.m_uCount;
    unsigned int uAt = 0u;
    for (unsigned int i = 0u; i < uCount; i++) {
      if (pcHits->m_cEnds[uAt] < dwTime) {
        pcHits->Remove(uAt);
#line LINE_IN(398, 409, 409)
        AOA_ASSERT(m_uActiveHitCount > 0);
        m_uActiveHitCount--;
      } else
        uAt++;
    }
    CLinkIDNode<CItemHits, CGfxItemBase*>* pcDone = NULL;
    if (pcHits->IsEmpty()) pcDone = pcNode;
    pcNode = pcNode->m_pcNext;
    pcDone->DeleteNode();
  }
}

// FUNCTION: AOA_2_8_0 0x5408A0
// ?Draw@CDxShotHitMgr@@QAEXPAUIDirect3DDevice7@@@Z
void CDxShotHitMgr::Draw(IDirect3DDevice7* piDevice) {
  if (!m_uActiveHitCount) return;
  CDxRenderStates* pcStates = &g_pcGfx->m_c3DSurface.m_cRenderStates;
  pcStates->Set(D3DRENDERSTATE_SRCBLEND, D3DBLEND_SRCALPHA);
  pcStates->Set(D3DRENDERSTATE_DESTBLEND, D3DBLEND_INVSRCALPHA);
  CDxStageStates* pcStages = &m_pcTarget->m_cStageStates;
  pcStages->Set(0u, D3DTSS_MINFILTER, D3DTFN_LINEAR);
  pcStages->Set(0u, D3DTSS_MAGFILTER, D3DTFG_LINEAR);
  pcStages->Set(0u, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
  pcStages->Set(0u, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
  pcStages->Set(0u, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
  for (unsigned int i = 0u; i < m_cLists.GetCount(); i++) {
    CGfxList* pcList = &m_cLists[i];
    if (pcList->GetVertexCount()) {
      if (i == ceListQuads) {
        pcStages->Set(0u, D3DTSS_COLOROP, D3DTOP_MODULATE);
        pcStages->Set(0u, D3DTSS_COLORARG1, D3DTA_TEXTURE);
        pcStages->Set(0u, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
        Select(0u);
      } else {
        pcStages->Set(0u, D3DTSS_COLOROP, D3DTOP_SELECTARG1);
        pcStages->Set(0u, D3DTSS_COLORARG1, D3DTA_DIFFUSE);
      }
      pcList->Draw(piDevice, 0u);
    }
  }
}

// template instances with a copy in this file
// TEMPLATE: AOA_2_8_0 0x5409C0
// ?AddNode@?$CLinkIDList@VCItemHits@@PAVCGfxItemBase@@@@QAEPAV?$CLinkIDNode@VCItemHits@@PAVCGfxItemBase@@@@ABQAVCGfxItemBase@@@Z
// SYNTHETIC: AOA_2_8_0 0x540B60
// ??_G?$CLinkIDNode@VCItemHits@@PAVCGfxItemBase@@@@UAEPAXI@Z
// VTABLE: AOA_2_8_0 0x59F554
// class CLinkIDNode<CItemHits, class CGfxItemBase *>
// TEMPLATE: AOA_2_8_0 0x540C90
// ??4?$CVarArray@VCVector@@@@QAEAAV0@ABV0@@Z

#if AOA_VERSION >= AOA_2_9_2
// here and not in the header, where one more name turns functions of other
// files
typedef char CDxShotHitMgrSizeCheck
    [sizeof(CDxShotHitMgr) == 0x88u && sizeof(CItemHits) == 0x9Cu ? 1 : -1];
#endif
