#line 2 "D:\\dv\\aoa\\src\\DirectXCode\\DxBillboard.cpp"
#if AOA_VERSION >= AOA_2_9_2
#line 2 "C:\\dv\\aoa\\src\\DirectXCode\\DxBillboard.cpp"
#endif
// Pictures of far-away items (original:
// D:\dv\aoa\src\DirectXCode\DxBillboard.cpp).
#include "DxBillboard.hpp"
#if AOA_VERSION >= AOA_2_9_2
#include <new>  // its operator delete can't throw
#endif
#include <d3d.h>
#include <math.h>
#include "Str.hpp"
#include "WinTypes.hpp"

// a picture gets darker between these two distances
#define BILLBOARD_LIGHT_DIST 62000u
#define DARK_DIST 100000u
#define LIGHT_SHADE 255u
#define DARK_SHADE 150u
// how far an item may turn before its picture is drawn again
#define MAX_TURN 29.0f
#define START_HALF_SIZE 4000.0f  // until the object's picture is made
#define START_PLACE 0, 0, -2000000.0f
// differs from every size, so that it is drawn
#define NEVER_DRAWN_SIZE -100.0f
#define MIN_BILLBOARD_DIST 100.0f  // nearer and farther ones are not shown
#define MAX_BILLBOARD_DIST 900000.0f
#define MIN_BILLBOARD_SIZE 2.0f  // pixels
#define MAX_SIZE_CHANGE 4.0f     // pixels, then the picture is made again
// while the billboards are drawn
#define BILLBOARD_CLIP_RANGE 10.0f, 2000000.0f
#define UNUSED_POINTS 8u
#define BILLBOARD_UNUSED_WAIT 10.0f

// GLOBAL: AOA_2_8_0 0x5DD488
unsigned int CDxBillboardMgr::s_uNextId = 1u;

// FUNCTION: AOA_2_8_0 0x51C2A0
// ??0CDxBillboard@@QAE@I@Z
// SYNTHETIC: AOA_2_8_0 0x51C450
// ??_GCDxBillboard@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x51C470
// ??1CDxBillboard@@UAE@XZ
CDxBillboard::CDxBillboard(unsigned int uId)
    : m_uId(uId), m_cUnusedPointsB(true) {
  m_pcMgr = NULL;
  SetDist(0);
  SetEdgeDist(0);
  m_fLeft = -START_HALF_SIZE;
  m_fTop = START_HALF_SIZE;
  m_fRight = START_HALF_SIZE;
  m_fBottom = -START_HALF_SIZE;
  m_vPos.Set(START_PLACE);
  m_fUnusedWait = BILLBOARD_UNUSED_WAIT;
  m_bRedraw = false;
  m_fSize = NEVER_DRAWN_SIZE;
  SetVisible(false);
  m_bRemove = false;
  m_cMatrix.SetIdentity();
  m_cUnusedPointsA.SetSimpleCopy(true);
  m_cUnusedPointsA.SetSize(UNUSED_POINTS);
  m_cUnusedPointsB.SetSimpleCopy(true);
  m_cUnusedPointsB.SetSize(UNUSED_POINTS);
  DWORD& rdwUnused = m_dwUnusedState;
  rdwUnused = 0u;
  Set3DDevice(true);
  m_cList.Setup(VERTEX_WORLD_COLOR_PICTURE);
  m_cList.AddRect(true);
}

// FUNCTION: AOA_2_8_0 0x51C5B0
// ?OnUnlink@CDxBillboard@@UAEXKK_N@Z
void CDxBillboard::OnUnlink(unsigned long dwOwnerId, unsigned long dwData,
                            bool bByPartner) {
  if (dwData == ceLinkItem && m_pcMgr) m_bRemove = true;
}

// FUNCTION: AOA_2_8_0 0x51C5D0
// ?SetArea@CDxBillboard@@QAEXPBUSRect@@M0@Z
void CDxBillboard::SetArea(const SRect* prcItem, float fViewDist,
                           const SRect* prcTex) {
  m_rcItem = *prcItem;
  m_rcItem.Offset(-m_rcItem.left, -m_rcItem.top);
  m_rcTex = *prcTex;
  float fScale = m_fDist / fViewDist;
  m_fLeft = prcItem->left * fScale;
  m_fTop = -prcItem->top * fScale;
  m_fRight = prcItem->right * fScale;
  m_fBottom = -prcItem->bottom * fScale;
  PlaceCorners();
  PlaceTexture();
}

// FUNCTION: AOA_2_8_0 0x51C6D0
// ?OnFrameAlloc@CDxBillboard@@UAEXPAUCDxTex@@PAUSDxFrameUse@@@Z
void CDxBillboard::OnFrameAlloc(CDxTex* pcFrame, SDxFrameUse* psUse) {
  DWORD dwColor = g_pcGfx->m_cPrimary.PackColor((DWORD)0);
  pcFrame->m_pcSurface->SetTransparencyColor(dwColor, dwColor, -1);
}

// Puts the corners of the square around its middle, in the plane of its two
// axes.
// FUNCTION: AOA_2_8_0 0x51C770
// ?PlaceCorners@CDxBillboard@@QAEXXZ
void CDxBillboard::PlaceCorners() {
  const CVector& rvRight = m_vRight;
  const CVector& rvUp = m_vUp;
  CVector& rvCorner0 = m_avCorners[0];
  rvCorner0.x = m_fTop * rvUp.x + m_fLeft * rvRight.x;
  rvCorner0.y = m_fTop * rvUp.y + m_fLeft * rvRight.y;
  rvCorner0.z = m_fTop * rvUp.z + m_fLeft * rvRight.z;
  CVector& rvCorner1 = m_avCorners[1];
  rvCorner1.x = m_fTop * rvUp.x + m_fRight * rvRight.x;
  rvCorner1.y = m_fTop * rvUp.y + m_fRight * rvRight.y;
  rvCorner1.z = m_fTop * rvUp.z + m_fRight * rvRight.z;
  unsigned int i = 2u;
  CVector& rvCorner2 = m_avCorners[i];
  rvCorner2.x = m_fBottom * rvUp.x + m_fRight * rvRight.x;
  rvCorner2.y = m_fBottom * rvUp.y + m_fRight * rvRight.y;
  rvCorner2.z = m_fBottom * rvUp.z + m_fRight * rvRight.z;
  i++;
  m_avCorners[i].x = m_fBottom * rvUp.x + m_fLeft * rvRight.x;
  m_avCorners[i].y = m_fBottom * rvUp.y + m_fLeft * rvRight.y;
  m_avCorners[i].z = m_fBottom * rvUp.z + m_fLeft * rvRight.z;
  for (i = 0u; i < RECT_CORNERS; i++) {
    m_cList.SetVertex(i, m_avCorners[i] + m_vPos);
  }
}

// FUNCTION: AOA_2_8_0 0x51C960
// ?PlaceTexture@CDxBillboard@@QAEXXZ
void CDxBillboard::PlaceTexture() {
  if (m_cFrames.GetCount() == 0u) return;
  SRect* prcAll = GetTextureRect(0u);
  SRect rcTex(m_rcTex);
  float fWidth = (float)(prcAll->right - prcAll->left + 1);
  float fHeight = (float)(prcAll->bottom - prcAll->top + 1);
  SFVFUV sMax;
  float fLeft = rcTex.left / fWidth;
  float fTop = rcTex.top / fHeight;
  sMax.u = (rcTex.right + 1.0f) / fWidth;
  sMax.v = (rcTex.bottom + 1.0f) / fHeight;
  m_cList.SetVertexUV(0, 0u, fLeft, fTop);
  m_cList.SetVertexUV(1, 0u, sMax.u, fTop);
  m_cList.SetVertexUV(2, 0u, sMax.u, sMax.v);
  m_cList.SetVertexUV(3, 0u, fLeft, sMax.v);
}

// FUNCTION: AOA_2_8_0 0x51CA50
// ??0CDxBillboardMgr@@QAE@XZ
CDxBillboardMgr::CDxBillboardMgr() {
  m_pcGfxRef = NULL;
  m_fUnusedMax = 0;
  m_fUnusedMin = 0;
  m_dwFindFlags = 0u;
  m_dwFindUnused = 0u;
  m_pcFindNode = NULL;
  m_iVisible = 0;
}

// FUNCTION: AOA_2_8_0 0x51CA80
// ??1CDxBillboardMgr@@QAE@XZ
CDxBillboardMgr::~CDxBillboardMgr() {}

// FUNCTION: AOA_2_8_0 0x51CB30
// ?Restore@CDxBillboardMgr@@QAEXXZ
void CDxBillboardMgr::Restore() {
  for (CDxBillboardNode* pcNode = m_cList.m_pcFirstNode; pcNode;
       pcNode = pcNode->m_pcNext) {
    CDxBillboard* pcBillboard = pcNode->m_pcItem;
    CGfxItemBase* pcItem = pcBillboard->GetGfxItem();
    if (pcItem && pcItem->m_bInView && !pcItem->IsDrawn() &&
        pcBillboard->m_bVisible) {
      pcBillboard->m_fUnusedWait = BILLBOARD_UNUSED_WAIT;
      pcBillboard->m_bRedraw = true;
    }
  }
}

// FUNCTION: AOA_2_8_0 0x51CBA0
// ?GetFirst@CDxBillboardMgr@@QAEPAVCDxBillboard@@KK@Z
CDxBillboard* CDxBillboardMgr::GetFirst(DWORD dwFlags, DWORD dwUnused) {
  m_dwFindFlags = dwFlags;
  m_dwFindUnused = dwUnused;
  m_pcFindNode = m_cList.m_pcFirstNode;
  return FindNext();
}

// FUNCTION: AOA_2_8_0 0x51CC10
// ?GetNext@CDxBillboardMgr@@QAEPAVCDxBillboard@@XZ
CDxBillboard* CDxBillboardMgr::GetNext() { return FindNext(); }

// FUNCTION: AOA_2_8_0 0x51CC70
// ?Add@CDxBillboardMgr@@QAEPAVCDxBillboard@@PAVCGfxItemBase@@@Z
CDxBillboard* CDxBillboardMgr::Add(CGfxItemBase* pcItem) {
  CDxBillboard* pcBillboard = m_cList.AddNode(s_uNextId++)->m_pcItem;
  pcBillboard->m_pcMgr = this;
  if (pcItem) {
    pcBillboard->Link(pcItem, CDxBillboard::ceLinkItem, true);
    pcItem->SetLinkData(pcBillboard, CDxBillboard::ceLinkBillboard);
  }
  pcBillboard->m_bRedraw = true;
  return pcBillboard;
}

// Not in the exe, as nothing calls it. Written after the build of September
// 2001 (2.7.1), which still has it (docs/guesses.md); the name is ours. Here it
// shows by this file's name, which stands in front of the texts of Update.
void CDxBillboardMgr::Remove(unsigned int uId) {
  CDxBillboardNode* pcNode = m_cList.Find(uId);
#line 330
  AOA_ASSERT(pcNode);
  pcNode->DeleteNode();
}

// TEMPLATE: AOA_2_8_0 0x51D820
// ?AddNode@?$CLinkIDList@VCDxBillboard@@I@@QAEPAV?$CLinkIDNode@VCDxBillboard@@I@@ABI@Z
// SYNTHETIC: AOA_2_8_0 0x51D9C0
// ??_G?$CLinkIDNode@VCDxBillboard@@I@@UAEPAXI@Z
// VTABLE: AOA_2_8_0 0x59F0FC
// class CLinkIDNode<CDxBillboard, unsigned int>

// Sorts the visible billboards by distance, the nearest first.
// FUNCTION: AOA_2_8_0 0x51CDB0
// ?Sort@CDxBillboardMgr@@QAEXXZ
void CDxBillboardMgr::Sort() {
  for (CDxBillboardNode* pcNode = m_cList.m_pcFirstNode; pcNode;
       pcNode = pcNode->m_pcNext) {
    CDxBillboard* pcBillboard = pcNode->m_pcItem;
    if (!pcBillboard->m_bVisible) continue;
    bool bMove = false;
    CDxBillboardNode* pcRefNode = pcNode->m_pcPrev;
    while (pcRefNode) {
      CDxBillboard* pcOther = pcRefNode->m_pcItem;
      if (pcOther->m_fDist <= pcBillboard->m_fDist && pcOther->m_bVisible)
        break;
      pcRefNode = pcRefNode->m_pcPrev;
      bMove = true;
    }
    if (bMove) {
      if (pcRefNode)
        pcNode->MoveAfter(pcRefNode);
      else
        pcNode->MoveBefore(m_cList.m_pcFirstNode);
    }
  }
}

// the item's up axis
static inline CVector GetUp(CGfxItemBase* pcItem) {
  const D3DVECTOR& rvUp = pcItem->m_cNode.GetMatrix()->m_vUp;
  return CVector(rvUp.x, rvUp.y, rvUp.z);
}

// Decides for each far item whether its billboard stands in for it, and has the
// picture drawn again when the item is seen from another side or in another
// size.
// FUNCTION: AOA_2_8_0 0x51D0C0
// ?Update@CDxBillboardMgr@@QAEXPAVCGfxItemBase@@@Z
void CDxBillboardMgr::Update(CGfxItemBase* pcCamera) {
#line 381
  AOA_ASSERT(m_pcGfxRef);
  // drop the ones that are no longer wanted
  CDxBillboardNode* pcNode = m_cList.m_pcFirstNode;
  while (pcNode) {
    CDxBillboardNode* pcOld = NULL;
    if (pcNode->m_pcItem->m_bRemove) pcOld = pcNode;
    pcNode = pcNode->m_pcNext;
    pcOld->DeleteNode();
  }
  m_iVisible = 0;
  m_fUnusedMax = 10.0f;
  m_fUnusedMin = 9.0f;
  for (pcNode = m_cList.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext) {
    CDxBillboard* pcBillboard = pcNode->m_pcItem;
    CGfxItemBase* pcItem =
        (CGfxItemBase*)pcBillboard->GetLinkByData(CDxBillboard::ceLinkItem);
    // not needed while the item is out of sight or drawn itself
    if (!pcItem || !pcItem->m_bInView || pcItem->IsDrawn()) {
      pcBillboard->m_bRedraw = false;
      pcBillboard->m_bVisible = false;
      continue;
    }
    {
      float fRadius = pcItem->m_fRadius;
      pcBillboard->m_vDir = -pcItem->m_vToItem;
      CVector& rvToViewer = pcBillboard->m_vDir;
      pcBillboard->SetDist(pcItem->m_fDist);
      pcBillboard->SetEdgeDist(pcItem->m_fEdgeDist);
      pcBillboard->m_vPos = pcItem->GetPos();
      float fSize;
      // too near, too far or too small
      if (pcBillboard->m_fDist < MIN_BILLBOARD_DIST ||
          pcBillboard->m_fEdgeDist > MAX_BILLBOARD_DIST) {
        pcBillboard->m_bVisible = false;
        continue;
      }
      if ((fSize = m_pcGfxRef->m_c3DSurface.GetViewDist() * fRadius /
                   pcBillboard->m_fDist) < MIN_BILLBOARD_SIZE) {
        pcBillboard->m_bVisible = false;
        continue;
      }
      // a new picture once the item is seen from another side or in another
      // size
      const D3DVECTOR& rvDir = pcItem->m_cNode.GetMatrix()->m_vDir;
      CVector vItemDir(rvDir.x, rvDir.y, rvDir.z);
      const D3DVECTOR& rvRight = pcItem->m_cNode.GetMatrix()->m_vRight;
      CVector vItemRight(rvRight.x, rvRight.y, rvRight.z);
      float fTurnDir =
          (float)acos(vItemDir.Dot(rvToViewer.x, rvToViewer.y, rvToViewer.z)) *
          fRadius;
      float fTurnRight = (float)(acos(vItemRight.Dot(rvToViewer.x, rvToViewer.y,
                                                     rvToViewer.z)) *
                                 fRadius);
      if (CGfxItemBase::Abs(pcBillboard->m_fTurnRight - fTurnRight) >
              MAX_TURN ||
          CGfxItemBase::Abs(pcBillboard->m_fTurnDir - fTurnDir) > MAX_TURN ||
          CGfxItemBase::Abs(pcBillboard->m_fSize - fSize) > MAX_SIZE_CHANGE) {
        CVector vCameraUp = GetUp(pcCamera);
        CVector vDir = pcItem->m_vToItem;
        CVector vRight = vCameraUp;
        vRight.CrossWith(vDir);
        vRight.NormalizeLen();
        CVector vUp = pcItem->m_vToItem;
        vUp.CrossWith(vRight);
        vUp.NormalizeLen();
        pcBillboard->m_vRight = vRight;
        pcBillboard->m_vUp = vUp;
        pcBillboard->m_bRedraw = true;
        pcBillboard->m_fTurnRight = fTurnRight;
        pcBillboard->m_fTurnDir = fTurnDir;
        pcBillboard->m_fSize = fSize;
        pcBillboard->m_cMatrix.SetRightUpDir(vRight, vUp, pcItem->m_vToItem);
      }
      // the farther, the darker
      pcBillboard->m_bVisible = true;
      DWORD dwDist = (DWORD)pcBillboard->m_fEdgeDist;
      DWORD dwShade;
      if (dwDist <= BILLBOARD_LIGHT_DIST)
        dwShade = LIGHT_SHADE;
      else if (dwDist >= DARK_DIST)
        dwShade = DARK_SHADE;
      else
        dwShade = (DARK_DIST - dwDist) * (LIGHT_SHADE - DARK_SHADE) /
                      (DARK_DIST - BILLBOARD_LIGHT_DIST) +
                  DARK_SHADE;
      dwShade &= COLOR_BYTE_MASK;
      pcBillboard->m_cList.SetColor(
          0, RECT_CORNERS, RGBA_MAKE(dwShade, dwShade, dwShade, COLOR_MAX));
      m_iVisible++;
    }
  }
  Sort();
}

// FUNCTION: AOA_2_8_0 0x51D630
// ?Init@CDxBillboardMgr@@QAEXPAVCDx7Api@@@Z
void CDxBillboardMgr::Init(CDx7Api* pcGfx) {
  m_pcGfxRef = pcGfx;
#line 504
  AOA_ASSERT(m_pcGfxRef);
}

// Draws the visible billboards, the farthest first.
// FUNCTION: AOA_2_8_0 0x51D670
// ?Draw@CDxBillboardMgr@@QAEXPAUIDirect3DDevice7@@@Z
void CDxBillboardMgr::Draw(IDirect3DDevice7* piDevice) {
#line 510
  AOA_ASSERT(m_pcGfxRef);
  CDxStageStates* pcStages = &m_pcGfxRef->m_c3DSurface.m_cStageStates;
  CDxRenderStates* pcStates = &g_pcGfx->m_c3DSurface.m_cRenderStates;
  pcStates->Set(D3DRENDERSTATE_ALPHABLENDENABLE, FALSE);
  pcStates->Set(D3DRENDERSTATE_COLORKEYENABLE, TRUE);
  pcStages->Set(1u, D3DTSS_COLOROP, D3DTOP_DISABLE);
  pcStages->Set(0u, D3DTSS_COLOROP, D3DTOP_MODULATE);
  pcStages->Set(0u, D3DTSS_COLORARG1, D3DTA_TEXTURE);
  pcStages->Set(0u, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
  pcStages->Set(0u, D3DTSS_ALPHAOP, D3DTOP_DISABLE);
  pcStages->Set(0u, D3DTSS_MINFILTER, D3DTFN_LINEAR);
  pcStages->Set(0u, D3DTSS_MAGFILTER, D3DTFG_LINEAR);
  pcStates->Set(D3DRENDERSTATE_LIGHTING, FALSE);
  pcStages->Set(0u, D3DTSS_ADDRESS, D3DTADDRESS_CLAMP);
  float fNear = m_pcGfxRef->m_c3DSurface.m_fNear;
  float fFar = m_pcGfxRef->m_c3DSurface.m_fFar;
  m_pcGfxRef->m_c3DSurface.SetClip(BILLBOARD_CLIP_RANGE);
  for (CDxBillboardNode* pcNode = m_cList.m_pcLastNode; pcNode;
       pcNode = pcNode->m_pcPrev) {
    CDxBillboard* pcBillboard = pcNode->m_pcItem;
    if (pcBillboard->GetGfxItem() && pcBillboard->m_bVisible) {
      pcBillboard->Select(0u);
      pcBillboard->m_cList.Draw(piDevice, 0u);
    }
  }
  m_pcGfxRef->m_c3DSurface.SetClip(fNear, fFar);
  pcStages->Set(0u, D3DTSS_ADDRESS, D3DTADDRESS_WRAP);
  pcStates->Set(D3DRENDERSTATE_COLORKEYENABLE, FALSE);
  pcStates->Set(D3DRENDERSTATE_LIGHTING, TRUE);
}

// emitted here from headers
// SYNTHETIC: AOA_2_8_0 0x51DAF0
// ??_ECDxBillboard@@WCA@AEPAXI@Z

// here and not in the header, where one more name turns functions of other
// files
#if AOA_VERSION >= AOA_2_9_2
typedef char CDxBillboardSizeCheck[sizeof(CDxBillboard) == 0x21Cu ? 1 : -1];
#else
typedef char CDxBillboardSizeCheck[sizeof(CDxBillboard) == 0x208u ? 1 : -1];
#endif
