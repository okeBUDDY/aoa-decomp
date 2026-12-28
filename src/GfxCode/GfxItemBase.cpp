// Items of the 3D scene (original: D:\dv\aoa\Src\GfxCode\GfxItemBase.cpp).
#include "GfxItemBase.hpp"
#include <math.h>
#include "AoAAssert.hpp"
#include "DataStream.hpp"
#include "Str.hpp"
#include "WinTypes.hpp"
#line 63 "D:\\dv\\aoa\\Src\\GfxCode\\GfxItemBase.cpp"

#define MAX_ITEM_SIZE 4000.0f   // on the screen, in pixels
#define MIN_EDGE_SIZE 10.0f     // a smaller one is seen as a point
#define MAX_ITEM_DIST 61000.0f  // nothing farther away is drawn
#define DEFAULT_BOX_RADIUS 500.0f
#define HITS_STEP 5u           // how the list grows
#define DEFAULT_MIN_SIZE 5.0f  // pixels
#define DEFAULT_MAX_SIZE 4096.0f
#define MIN_SHOWN_SIZE 5.0f  // pixels
#define MIN_ITEM_DIST 1e-5f
// what each version added to the file
#define ITEM_VER_BOX 1u
#define ITEM_VER_SIZES 2u  // the sizes between which it is shown
#define ITEM_VER_TEXT 3u

// the cosine of the widest angle from the view's axis at which a small item
// shows
// GLOBAL: AOA_2_8_0 0x59ECB8
const float MIN_VIEW_COS = 0.62469506f;

// FUNCTION: AOA_2_8_0 0x4F8C90
// ??0CGfxHitTest@@QAE@XZ
CGfxHitTest::CGfxHitTest()
    : m_bEllipsoid(false), m_cHitItemList(true), m_cSkipIds(true) {
  m_dwKinds = 0u;
  m_bFirstOnly = true;
  m_bDetails = false;
  m_bSpheresOnly = false;
  m_fBoxRadius = DEFAULT_BOX_RADIUS;
  m_fRadius = 0;
  m_cHitItemList.SetGrowBy(HITS_STEP);
}

// FUNCTION: AOA_2_8_0 0x4F8CE0
// ?IsSkipped@CGfxHitTest@@QAE_NK@Z
bool CGfxHitTest::IsSkipped(DWORD dwId) {
  for (unsigned int i = 0u; i < m_cSkipIds.m_uCount; i++)
    if (m_cSkipIds.m_pacList[i] == dwId) return true;
  return false;
}

// GLOBAL: AOA_2_8_0 0x5DBE2C
int CGfxItemBase::s_iNextId = 1;

// FUNCTION: AOA_2_8_0 0x4F8D10
// ??0CGfxItemBase@@QAE@XZ
CGfxItemBase::CGfxItemBase()
    : m_cNode(CGfxKtx::ceNodeNone), m_iItemId(s_iNextId++), m_cWorld(true) {
  m_eType = ceTypeNone;
  m_bEnabled = true;
  m_bVisible = true;
  m_bSizeOk = true;
  m_bWorldPos = false;
  m_bWorldDir = false;
  m_bInView = false;
  m_bInRange = false;
  m_bViewed = false;
  m_bScreen = false;
  m_vToItem.Clear();
  m_fRadius = 0;
  m_fDist = 0;
  m_fEdgeDist = 0;
  m_fEdgeCos = 0;
  m_fDepth = 0;
  m_fCos = 0;
  m_cWorld.SetIdentity();
  m_bWorld = false;
  m_fSize = 0;
  m_fMinSize = DEFAULT_MIN_SIZE;
  m_fMaxSize = DEFAULT_MAX_SIZE;
  m_pcParent = NULL;
  m_dwShield = 0u;
}

// SYNTHETIC: AOA_2_8_0 0x4F8EA0
// ??_GCGfxItemBase@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x4F8EC0
// ??1CGfxItemBase@@UAE@XZ
CGfxItemBase::~CGfxItemBase() {}

// FUNCTION: AOA_2_8_0 0x4F9030
// ?Copy@CGfxItemBase@@QAEXABV1@@Z
void CGfxItemBase::Copy(const CGfxItemBase& rcOther) {
  if (m_cName.IsEmpty()) m_cName = rcOther.m_cName;
  m_cNode.Copy(rcOther.m_cNode);
  m_cBox = rcOther.m_cBox;
  m_eType = rcOther.m_eType;
  m_fRadius = rcOther.m_fRadius;
  m_bEnabled = rcOther.m_bEnabled;
  m_fMinSize = rcOther.m_fMinSize;
  m_fMaxSize = rcOther.m_fMaxSize;
  m_bScreen = rcOther.m_bScreen;
  m_vScreen = rcOther.m_vScreen;
  m_sScreen = rcOther.m_sScreen;
  m_cText = rcOther.m_cText;
  m_bSizeOk = rcOther.m_bSizeOk;
}

// FUNCTION: AOA_2_8_0 0x4F9180
// ?SetType@CGfxItemBase@@QAEXW4EType@1@@Z
void CGfxItemBase::SetType(EType eType) {
  m_eType = eType;
  switch (eType) {
    case ceTypeMesh:
      m_cNode.m_eNodeType = CGfxKtx::ceNodeMesh;
      m_bEnabled = true;
      break;
    case ceTypeDummy:
      m_cNode.m_eNodeType = CGfxKtx::ceNodeDummy;
      m_bEnabled = true;
      break;
    case ceTypeBox:
      m_cNode.m_eNodeType = CGfxKtx::ceNodeBox;
      m_bEnabled = false;
      break;
    case ceTypeLight:
      m_cNode.m_eNodeType = CGfxKtx::ceNodeLight;
      m_bEnabled = false;
      break;
    case ceTypeObj:
      m_cNode.m_eNodeType = CGfxKtx::ceNodeObj;
      m_bEnabled = true;
      break;
  }
}

#if AOA_VERSION >= AOA_2_9_2
// FUNCTION: AOA_2_9_2 0x542920
// ?IsSizeInLimits@CGfxItemBase@@QAE_NM@Z
bool CGfxItemBase::IsSizeInLimits(float fSize) {
  if (fSize < 0.0f) return m_fSize >= m_fMinSize && m_fSize < m_fMaxSize;
  return fSize >= m_fMinSize && fSize < m_fMaxSize;
}
#endif

// FUNCTION: AOA_2_8_0 0x4F9220
// ?IsDrawn@CGfxItemBase@@QAE_NXZ
bool CGfxItemBase::IsDrawn() { return m_bVisible && m_bEnabled && m_bSizeOk; }

// FUNCTION: AOA_2_8_0 0x4F9250
// ?SetSizeLimits@CGfxItemBase@@QAEXMM@Z
void CGfxItemBase::SetSizeLimits(float fMin, float fMax) {
  m_fMinSize = fMin;
  m_fMaxSize = fMax;
}

// FUNCTION: AOA_2_8_0 0x4F9270
// ?SetBox@CGfxItemBase@@QAEXABVCGfxBox@@@Z
void CGfxItemBase::SetBox(const CGfxBox& rcBox) {
  m_cBox = rcBox;
  if (m_eType == ceTypeObj)
    m_fRadius = m_cBox.GetRadius() + m_cBox.GetCenter().GetLength();
  else
    m_fRadius = m_cBox.GetRadius();
  OnBoxChanged(m_cBox);
}

// FUNCTION: AOA_2_8_0 0x4F9320
// ?SetEnabled@CGfxItemBase@@QAEX_N@Z
void CGfxItemBase::SetEnabled(bool bEnabled) { m_bEnabled = bEnabled; }

// FUNCTION: AOA_2_8_0 0x4F9330
// ?SetTime@CGfxItemBase@@UAE_NK@Z
bool CGfxItemBase::SetTime(DWORD dwTime) {
  m_bWorldPos = false;
  m_bWorldDir = false;
  m_bWorld = false;
  m_bViewed = false;
  m_bScreen = false;
  return m_cNode.SetTime(dwTime);
}

// FUNCTION: AOA_2_8_0 0x4F9370
// ?OnUnlink@CGfxItemBase@@UAEXKK_N@Z
void CGfxItemBase::OnUnlink(unsigned long dwOwnerId, unsigned long dwData,
                            bool bByPartner) {
  if (dwData == ceLinkItemParent) m_pcParent = NULL;
}

// FUNCTION: AOA_2_8_0 0x4F9390
// ?SetParent@CGfxItemBase@@QAEXPAV1@@Z
void CGfxItemBase::SetParent(CGfxItemBase* pcParent) {
  CLifeLinker* pcOld = GetLinkByData(ceLinkItemParent);
  if (pcOld) {
    if (pcOld->m_dwOwnerId == pcParent->m_dwOwnerId) return;
    Unlink(pcOld, true);
  }
  // clang-format off: the text is compiled
  AOA_ASSERT(GetLinkByData( ceLinkItemParent ) == NULL);
  // clang-format on
  Link(pcParent, ceLinkItemParent, true);
#line 253
  AOA_ASSERT(m_pcParent == NULL);
  m_pcParent = pcParent;
  pcParent->SetLinkData(this, ceLinkItemChild);
  m_cNode.SetParent(&pcParent->m_cNode);
}

// FUNCTION: AOA_2_8_0 0x4F95D0
// ?GetWorldPos@CGfxItemBase@@QAEPAU_D3DVECTOR@@XZ
D3DVECTOR* CGfxItemBase::GetWorldPos() {
  if (!m_bWorldPos) {
    GetWorldMatrix()->GetPos(&m_vWorldPos);
    m_bWorldPos = true;
  }
  return &m_vWorldPos;
}

// FUNCTION: AOA_2_8_0 0x4F9660
// ?GetWorldMatrix@CGfxItemBase@@QAEPAVCMatrix@@XZ
CMatrix* CGfxItemBase::GetWorldMatrix() {
  if (!m_bWorld) {
    m_cWorld = m_cNode.m_cFrame;
    if (m_pcParent) m_pcParent->GetWorldMatrix()->Apply(&m_cWorld);
    m_bWorld = true;
  }
  return &m_cWorld;
}

// FUNCTION: AOA_2_8_0 0x4F96C0
// ?GetWorldDir@CGfxItemBase@@QAEPAU_D3DVECTOR@@XZ
D3DVECTOR* CGfxItemBase::GetWorldDir() {
  if (!m_bWorldDir) {
    CMatrix* pcFrame = m_cNode.GetMatrix();
#if AOA_VERSION >= AOA_2_9_2
    (D3DVECTOR&)m_vWorldDir = pcFrame->m_vDir;
    if (m_pcParent) m_pcParent->m_cNode.GetMatrix()->Rotate(&m_vWorldDir);
#else
    m_vWorldDir.Set(pcFrame->m_vDir.x, pcFrame->m_vDir.y, pcFrame->m_vDir.z);
    if (m_pcParent) m_pcParent->m_cNode.GetMatrix()->Transform(&m_vWorldDir);
#endif
    m_bWorldDir = true;
  }
  return &m_vWorldDir;
}

// FUNCTION: AOA_2_8_0 0x4F9790
// ?ToLocalDir@CGfxItemBase@@QAEXPAM00@Z
void CGfxItemBase::ToLocalDir(float* pfX, float* pfY, float* pfZ) {
  if (m_pcParent) m_pcParent->ToLocalDir(pfX, pfY, pfZ);
  CVector vDir(*pfX, *pfY, *pfZ);
  m_cNode.GetMatrix()->TransformBack(&vDir, false);
  *pfX = vDir.x;
  *pfY = vDir.y;
  *pfZ = vDir.z;
}

// FUNCTION: AOA_2_8_0 0x4F9840
// ?ToLocalPos@CGfxItemBase@@QAEXPAM00@Z
void CGfxItemBase::ToLocalPos(float* pfX, float* pfY, float* pfZ) {
  D3DVECTOR* pvPos = GetWorldPos();
  *pfX -= pvPos->x;
  *pfY -= pvPos->y;
  *pfZ -= pvPos->z;
  if (m_pcParent) m_pcParent->ToLocalDir(pfX, pfY, pfZ);
  CVector vDir(*pfX, *pfY, *pfZ);
  m_cNode.GetMatrix()->TransformBack(&vDir, false);
  *pfX = vDir.x;
  *pfY = vDir.y;
  *pfZ = vDir.z;
}

// FUNCTION: AOA_2_8_0 0x4F99E0
// ?TransformBack@CFrame@@QAEXPAU_D3DVECTOR@@_N@Z

// FUNCTION: AOA_2_8_0 0x4F9A60
// ?SetPos@CGfxItemBase@@QAEXMMM@Z
void CGfxItemBase::SetPos(float fX, float fY, float fZ) {
  m_bWorld = false;
  m_cNode.SetPos(fX, fY, fZ);
}

// FUNCTION: AOA_2_8_0 0x4F9A90
// ?SetPos@CGfxItemBase@@QAEXPBU_D3DVECTOR@@@Z
void CGfxItemBase::SetPos(const D3DVECTOR* pvPos) {
  m_bWorld = false;
  m_cNode.SetPos(pvPos->x, pvPos->y, pvPos->z);
}

// FUNCTION: AOA_2_8_0 0x4F9AC0
// ?SetVisible@CGfxItemBase@@QAEX_N@Z
void CGfxItemBase::SetVisible(bool bVisible) {
  if (m_bVisible == bVisible) return;
  int iLinks = m_cLinks.m_uCount;
  for (int i = 0; i < iLinks; i++) {
    CGfxItemBase* pcItem = (CGfxItemBase*)m_cLinks.m_pacList[i].m_pcLink;
    if (pcItem && GetLinkData(pcItem) == ceLinkItemChild &&
        pcItem->m_eType == ceTypeMesh)
      pcItem->SetVisible(bVisible);
  }
  m_bVisible = bVisible;
}

// FUNCTION: AOA_2_8_0 0x4F9B40
// ?CheckSize@CGfxItemBase@@QAEXM@Z
void CGfxItemBase::CheckSize(float fSize) { m_bSizeOk = IsSizeInLimits(fSize); }

// FUNCTION: AOA_2_8_0 0x4F9BB0
// ?UpdateView@CGfxItemBase@@QAEXPAVCGfxKtx@@PAUSView@CDx7Api@@@Z
void CGfxItemBase::UpdateView(CGfxKtx* pcViewer, CDx7Api::SView* pView) {
#if AOA_VERSION >= AOA_2_9_2
  (D3DVECTOR&)m_vToItem =
      (const D3DVECTOR&)m_cNode.GetPos() - (const D3DVECTOR&)pcViewer->GetPos();
#else
  m_vToItem = m_cNode.GetPos() - pcViewer->GetPos();
#endif
  m_fDist = m_vToItem.GetLength();
  m_vToItem /= m_fDist;
  float fEdge = Abs(m_fDist - m_fRadius);
  m_fEdgeDist = fEdge;
  CMatrix* pcFrame = pcViewer->GetMatrix();
#if AOA_VERSION >= AOA_2_9_2
  CVector vDir;
  (D3DVECTOR&)vDir = pcFrame->m_vDir;
#else
  CVector vDir;
  vDir.Set(pcFrame->m_vDir.x, pcFrame->m_vDir.y, pcFrame->m_vDir.z);
#endif
#if AOA_VERSION >= AOA_2_9_2
  m_fCos = vDir.Dot(m_vToItem);
#else
  m_fCos = m_vToItem.Dot(vDir);
#endif
  m_fDepth = m_fCos * m_fDist;
  if (m_fDist != 0.0f) {
    m_fSize = m_fRadius + m_fRadius;
    m_fSize = pView->m_fViewDist / m_fDist * m_fSize;
    if (m_fSize > MAX_ITEM_SIZE) m_fSize = MAX_ITEM_SIZE;
    if (m_fSize < MIN_EDGE_SIZE) {
      m_fEdgeCos = m_fCos;
      m_bInView = m_fEdgeCos >= MIN_VIEW_COS;
    } else {
      float fAngle = (float)acos(m_fCos);
      fAngle -= (float)asin(m_fRadius / m_fDist);
      m_fEdgeCos = (float)cos(fAngle);
      m_bInView = IsAngleInView(fAngle);
    }
  } else {
    m_fSize = m_fRadius + m_fRadius;
    m_bInView = false;
    m_fEdgeCos = m_fCos;
  }
  m_bInRange = m_fDist > 0.0f && fEdge < MAX_ITEM_DIST;
  bool bSizeOk = IsSizeInLimits(m_fSize);
  SetVisible(m_bInView && bSizeOk && m_bEnabled && m_fSize > MIN_SHOWN_SIZE &&
             m_bInRange);
  m_bViewed = true;
}

// FUNCTION: AOA_2_8_0 0x4F9F20
// ?GetScreenRect@CGfxItemBase@@QAE_NPAUSRect@@PAUSGfxPoint@@PAUSView@CDx7Api@@@Z
bool CGfxItemBase::GetScreenRect(SRect* psRect, SGfxPoint* pvCenter,
                                 CDx7Api::SView* pView) {
#line 460
  AOA_ASSERT(psRect);
  if (!m_bScreen) {
#if AOA_VERSION >= AOA_2_9_2
    m_bScreen = true;
#else
    bool& rbScreen = m_bScreen;  // stored through a reference: that decides the
                                 // order of factors below
    rbScreen = true;
#endif
    CVarArray<CVector> cPoints(true);
    m_cBox.GetCorners(cPoints);
    OnBoxChanged(m_cBox);
    GetWorldMatrix()->TransformAll(&cPoints[0u], cPoints.GetCount());
    ((CMatrix*)&pView->m_cFrame.m_vRight)
        ->TransformBackAll(cPoints.m_pacList, cPoints.GetCount());
    float fCenterX = (float)pView->m_iCenterX;
    float fCenterY = (float)pView->m_iCenterY;
    float fScale = pView->m_fViewDist;
    CVector vPos = GetWorldPosRef() - pView->GetPos();
    ((CFrame*)&pView->m_cFrame.m_vRight)->TransformBack(&vPos, false);
    if (vPos.z < pView->m_fNearZ) {
      m_vScreen.x = -1.0f;
      return false;
    }
    float fZoom = fScale / vPos.z;
    m_vScreen.Set(vPos.x * fZoom + fCenterX, fCenterY - vPos.y * fZoom);
    unsigned int i;
    for (i = 0u; i < BOX_CORNERS; i++) {
      CVector* pvPoint = &cPoints.m_pacList[i];
      *pvPoint += vPos;
      fZoom = fScale / pvPoint->z;
      pvPoint->x = pvPoint->x * fZoom + fCenterX;
      pvPoint->y = fCenterY - pvPoint->y * fZoom;
    }
    float fMinX, fMaxX, fMinY, fMaxY;
    fMinX = fMaxX = cPoints.m_pacList[0].x;
    fMinY = fMaxY = cPoints.m_pacList[0].y;
    for (i = 1u; i < cPoints.GetCount(); i++) {
      float fX = cPoints.m_pacList[i].x;
      if (fMinX > fX) fMinX = fX;
      if (fMaxX < fX) fMaxX = fX;
      float fY = cPoints.m_pacList[i].y;
      if (fMinY > fY) fMinY = fY;
      if (fMaxY < fY) fMaxY = fY;
    }
    m_sScreen.left = (int)fMinX;
    m_sScreen.top = (int)fMinY;
    m_sScreen.bottom = (int)(fMaxY + 0.5f);
    m_sScreen.right = (int)(fMaxX + 0.5f);
  } else if (m_vScreen.x < 0.0f)
    return false;
  *psRect = m_sScreen;
  if (pvCenter) *pvCenter = m_vScreen;
  return true;
}

// FUNCTION: AOA_2_8_0 0x4FA3D0
// ?GetPos@CFrame@@QBEXPAU_D3DVECTOR@@@Z

// FUNCTION: AOA_2_8_0 0x4FA3F0
// ?HitTest@CGfxItemBase@@UAE_NABVCVector@@0MPAVCGfxHitTest@@@Z
bool CGfxItemBase::HitTest(const CVector& rvStart, const CVector& rvDir,
                           float fMaxDist, CGfxHitTest* pcTest) {
  CVector vRel(-rvStart.x, -rvStart.y, -rvStart.z);
  float fDist =
      (float)sqrt(vRel.y * vRel.y + vRel.z * vRel.z + vRel.x * vRel.x);
  if (fDist < MIN_ITEM_DIST) return false;
  float fReach = pcTest->m_fRadius + m_fRadius;
  fReach *= fReach;
  if (fDist < m_fRadius) {
    if (pcTest->m_bSpheresOnly && pcTest->m_bDetails) {
      SGfxHit* psHit = &pcTest->m_cHitItemList
                            .m_pacList[pcTest->m_cHitItemList.Add(1u, NULL)];
      psHit->pcGfxItem = this;
      psHit->m_fDist = fReach;
    }
    return true;
  }
  if (fDist - m_fRadius > fMaxDist) return false;
  float fAlong = vRel.x * rvDir.x + vRel.y * rvDir.y + vRel.z * rvDir.z;
  if (-m_fRadius > fAlong) return false;
  if (fDist * fDist - fAlong * fAlong >= fReach && fAlong >= 0.0f) return false;
  if (pcTest->m_bSpheresOnly && pcTest->m_bDetails) {
    SGfxHit* psHit =
        &pcTest->m_cHitItemList.m_pacList[pcTest->m_cHitItemList.Add(1u, NULL)];
    psHit->pcGfxItem = this;
    psHit->m_fDist = max(fAlong, 0.0f);
  }
  return true;
}

// The first long of an item in a file; the low word of the second is the
// version.
#define ITEM_DATAID 0x5F3BA5E0
#define ITEM_VERSION 0x10003u

// FUNCTION: AOA_2_8_0 0x4FA5B0
// ?Write@CGfxItemBase@@UAEXAAVCDataStream@@@Z
void CGfxItemBase::Write(CDataStream& rcStream) {
  rcStream.Write((uint32)ITEM_DATAID);
  rcStream.Write((uint32)ITEM_VERSION);
  uint32 uMark = rcStream.BeginBlock();
  rcStream.Write((uint32)m_eType);
  m_cName.Write(rcStream);
  m_cBox.Write(rcStream);
  m_cNode.Write(rcStream);
  rcStream.Write(m_fMinSize);
  rcStream.Write(m_fMaxSize);
  rcStream.Write(m_cText);
#if AOA_VERSION >= AOA_2_9_2
  // The code shows one variable more than before; what used the size has left
  // nothing.
  uint32 uSize = rcStream.EndBlock(uMark);
#else
  rcStream.EndBlock(uMark);
#endif
}

// FUNCTION: AOA_2_8_0 0x4FA900
// ?Read@CGfxItemBase@@UAEXAAVCDataStream@@@Z
void CGfxItemBase::Read(CDataStream& rcStream) {
  uint32 uID;
  rcStream.Read(uID);
#line 660
  AOA_ASSERT(uID == 0x5F3BA5E0);
  uint32 uVersion;
  rcStream.Read(uVersion);
  if ((uVersion & 1u) && VERSION_MAJOR(uVersion) != VERSION_MAJOR(ITEM_VERSION))
#line 670
    AOA_ASSERT(false);
  uint32 uMinor = VERSION_MINOR(uVersion);
  if (uMinor >= ITEM_VER_BOX) {
    uint32 uTemp;
    rcStream.Read(uTemp);
    rcStream.Read(uTemp);
    m_eType = (EType)uTemp;
    m_cName.Read(rcStream);
    m_cBox.Read(rcStream);
    m_cNode.Read(rcStream);
    SetBox(m_cBox);
  }
  if (uMinor >= ITEM_VER_SIZES) {
    rcStream.Read(m_fMinSize);
    rcStream.Read(m_fMaxSize);
  }
  if (uMinor >= ITEM_VER_TEXT) rcStream.Read(m_cText);
}

// FUNCTION: AOA_2_8_0 0x4FACA0
// ?GetLength@CVector@@QBEMXZ
// TEMPLATE: AOA_2_8_0 0x4FACD0
// ?Add@?$CVarArray@USGfxHit@@@@QAEIIPBUSGfxHit@@@Z

#if AOA_VERSION >= AOA_2_9_2
// here and not in the header, where one more name turns functions of other
// files
typedef char CGfxItemBaseSizeCheck[sizeof(CGfxItemBase) == 0x204u ? 1 : -1];
#endif
