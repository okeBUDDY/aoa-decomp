// 3D objects (original: D:\dv\aoa\Src\GfxCode\GfxObj.cpp).
#include "GfxObj.hpp"
#include <math.h>
#include "AoAAssert.hpp"
#include "DataStream.hpp"
#include "Str.hpp"
#include "WinTypes.hpp"
#line 12 "D:\\dv\\aoa\\Src\\GfxCode\\GfxObj.cpp"

// Mark and version of the stored form.
#define GFXOBJ_DATAID 0x500010Du
#define GFXOBJ_VERSION 0x10001u

// An object with a larger box is hit where its triangles are.
#define MESH_TEST_SIZE 500.0f
#define DEFAULT_MARGIN 35.0f
#define NO_MIN_SIZE 10000.0f   // larger than any mesh's
#define DEFAULT_MIN_SIZE 5.0f  // pixels
#define DEFAULT_MAX_SIZE 4096.0f
#define NEVER_MEET 1e9f  // seconds
#define MIN_HIT_DIST 0.001f
#define NO_ID 0xFFFFu

// GLOBAL: AOA_2_8_0 0x5E451C
DWORD g_dwFps = 0u;

// FUNCTION: AOA_2_8_0 0x503B00
// ??0CGfxObj@@QAE@XZ
CGfxObj::CGfxObj() : m_cCorners(true) {
  SetType(ceTypeObj);
  m_bCorners = false;
  m_fTimeToMeet = 0;
  m_fSpeed = 0;
  m_fClosing = 0;
  m_cCorners.SetSimpleCopy(true);
  m_cCorners.SetSize(ceCorners);
  m_sScreen.Set(0, 0, 0, 0);
  m_bMeshLimits = true;
}

// SYNTHETIC: AOA_2_8_0 0x503C50
// ??_GCGfxObj@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x503C70
// ??1CGfxObj@@UAE@XZ
CGfxObj::~CGfxObj() { Clear(); }

// FUNCTION: AOA_2_8_0 0x504090
// ?UnlinkAll@CLifeLinker@@QAEXXZ

// FUNCTION: AOA_2_8_0 0x5041F0
// ?SetTime@CGfxObj@@UAE_NK@Z
bool CGfxObj::SetTime(DWORD dwTime) {
  m_bCorners = false;
  m_bProjected = false;
  bool bMoved = CGfxItemBase::SetTime(dwTime);
  if (bMoved) {
    for (CGfxMeshNode* pcMesh = m_cMeshes.m_pcFirstNode; pcMesh;
         pcMesh = pcMesh->m_pcNext)
      pcMesh->m_pcItem->SetTime(dwTime);
    for (CGfxDummyNode* pcDummy = m_cDummies.m_pcFirstNode; pcDummy;
         pcDummy = pcDummy->m_pcNext)
      pcDummy->m_pcItem->SetTime(dwTime);
  }
  return bMoved;
}

// no name
static inline void ClearName(CStr& rcName) { rcName.Set(NULL); }

#if AOA_VERSION < AOA_2_9_2
// empties the lists of parts
static inline void ClearLists(CGfxObj* pcObj) {
  pcObj->m_cMeshes.RemoveAll();
  pcObj->m_cDummies.RemoveAll();
  pcObj->m_cCams.RemoveAll();
  pcObj->m_cLights.RemoveAll();
  pcObj->m_cMats.RemoveAll();
}
#endif

// FUNCTION: AOA_2_8_0 0x504260
// ?Clear@CGfxObj@@QAEXXZ
void CGfxObj::Clear() {
  UnlinkAll();
#if AOA_VERSION >= AOA_2_9_2
  ClearLists();
#else
  ClearLists(this);
#endif
  ClearName(m_cName);
}

#if AOA_VERSION >= AOA_2_9_2
// FUNCTION: AOA_2_9_2 0x5467E0
// ?ClearLists@CGfxObj@@QAEXXZ
void CGfxObj::ClearLists() {
  m_cMeshes.RemoveAll();
  m_cDummies.RemoveAll();
  m_cCams.RemoveAll();
  m_cLights.RemoveAll();
  m_cMats.RemoveAll();
}
#endif

#if AOA_VERSION >= AOA_2_8_2
// The Add functions of 2.8.2 give the new item the parent that its node names.
// 2.8.x has no copy of AddMat, AddLight and AddBox: Copy, their only caller,
// expands them.
// FUNCTION: AOA_2_9_2 0x546870
// ?AddMat@CGfxObj@@QAEPAVCGfxMat@@ABV2@@Z
CGfxMat* CGfxObj::AddMat(const CGfxMat& rcMat) {
#if AOA_VERSION >= AOA_2_9_2
  CGfxMat* pcMat = m_cMats.AddNode()->GetItem();
  pcMat->Copy(rcMat);
  return pcMat;
#else
  CGfxMatNode* pcNode = m_cMats.AddNode();
  pcNode->GetItem()->Copy(rcMat);
  return pcNode->GetItem();
#endif
}

#endif

#if AOA_VERSION < AOA_2_9_2
// Adds a mesh with that name to an object. Not in the exe, the linker dropped
// it with BreakIntoSegments (GfxMeshMdlr.cpp), which calls it; written after
// build 2.7.1, where it is a member of CGfxObj (0x57F650).
CGfxMesh* AddNamedMesh(CGfxObj* pcObj, const char* szName) {
  CGfxMesh* pcMesh = pcObj->m_cMeshes.AddNode()->m_pcItem;
  pcMesh->m_cName.Set(szName);
  pcMesh->SetParent(pcObj);
  return pcMesh;
}
#endif

// FUNCTION: AOA_2_8_0 0x504410
// ?AddMesh@CGfxObj@@QAEPAVCGfxMesh@@ABV2@@Z
#if AOA_VERSION >= AOA_2_8_2
CGfxMesh* CGfxObj::AddMesh(const CGfxMesh& cMesh) {
  CGfxMesh* pcMesh = m_cMeshes.AddNode()->GetItem();
  pcMesh->CopyMesh(cMesh);
  uint32 uId = pcMesh->m_cNode.m_uParentId;
  CGfxKtx::EType eType = pcMesh->m_cNode.m_eParentType;
  CGfxItemBase* pcParent = FindNode(eType, uId);
  if (pcParent)
    pcMesh->SetParent(pcParent);
  else
    pcMesh->SetParent(this);
  return pcMesh;
}

// FUNCTION: AOA_2_9_2 0x5468F0
// ?AddLight@CGfxObj@@QAEPAVCGfxLight@@ABV2@@Z
CGfxLight* CGfxObj::AddLight(const CGfxLight& rcLight) {
  CGfxLight* pcLight = m_cLights.AddNode()->GetItem();
  *pcLight = rcLight;
  uint32 uId = pcLight->m_cNode.m_uParentId;
  CGfxKtx::EType eType = pcLight->m_cNode.m_eParentType;
  CGfxItemBase* pcParent = FindNode(eType, uId);
  if (pcParent)
    pcLight->SetParent(pcParent);
  else
    pcLight->SetParent(this);
  return pcLight;
}
// FUNCTION: AOA_2_9_2 0x546940
// ?AddCam@CGfxObj@@QAEPAVCGfxCam@@ABV2@@Z
CGfxCam* CGfxObj::AddCam(const CGfxCam& rcCam) {
  CGfxCam* pcCam = m_cCams.AddNode()->GetItem();
  *pcCam = rcCam;
  uint32 uId = pcCam->m_cNode.m_uParentId;
  CGfxKtx::EType eType = pcCam->m_cNode.m_eParentType;
  CGfxItemBase* pcParent = FindNode(eType, uId);
  if (pcParent)
    pcCam->SetParent(pcParent);
  else
    pcCam->SetParent(this);
  return pcCam;
}

// FUNCTION: AOA_2_9_2 0x546990
// ?AddDummy@CGfxObj@@QAEPAVCGfxDummy@@ABV2@@Z
// FUNCTION: AOA_2_8_2 0x505220
// ?AddDummy@CGfxObj@@QAEPAVCGfxDummy@@ABV2@@Z
CGfxDummy* CGfxObj::AddDummy(const CGfxDummy& rcDummy) {
  CGfxDummy* pcDummy = m_cDummies.AddNode()->GetItem();
  pcDummy->Copy(rcDummy);
  uint32 uId = pcDummy->m_cNode.m_uParentId;
  CGfxKtx::EType eType = pcDummy->m_cNode.m_eParentType;
  CGfxItemBase* pcParent = FindNode(eType, uId);
  if (pcParent)
    pcDummy->SetParent(pcParent);
  else
    pcDummy->SetParent(this);
  return pcDummy;
}
#else
CGfxMesh* CGfxObj::AddMesh(const CGfxMesh& cMesh) {
  CGfxMesh* pcMesh = m_cMeshes.AddNode()->m_pcItem;
  pcMesh->CopyMesh(cMesh);
  pcMesh->SetParent(this);
  return pcMesh;
}
#endif

// the sum of two vectors
static inline void Sum(CVector& rvSum, const CVector& rvA, const CVector& rvB) {
  rvSum.x = rvA.x + rvB.x;
  rvSum.y = rvA.y + rvB.y;
  rvSum.z = rvA.z + rvB.z;
}

// FUNCTION: AOA_2_8_0 0x504440
// ?UpdateBox@CGfxObj@@QAEXXZ
void CGfxObj::UpdateBox() {
  CGfxBox cBox;
  for (CGfxMeshNode* pcNode = m_cMeshes.m_pcFirstNode; pcNode;
       pcNode = pcNode->m_pcNext) {
    CGfxMesh* pcMesh = pcNode->m_pcItem;
    const CGfxBox& rcBox = pcMesh->m_cBox;
    CVector vMin;
    Sum(vMin, pcMesh->m_cNode.GetPos(), rcBox.m_vMin);
    cBox.AddPoint(&vMin);
    CVector vMax;
    Sum(vMax, pcMesh->m_cNode.GetPos(), rcBox.m_vMax);
    cBox.AddPoint(&vMax);
  }
  SetBox(cBox);
  cBox.GetCorners(m_cCorners);
  SetMargin(DEFAULT_MARGIN);
}

// FUNCTION: AOA_2_8_0 0x504570
// ?SetMargin@CGfxObj@@QAEXM@Z
void CGfxObj::SetMargin(float fMargin) {
  m_fMargin = fMargin;
  m_cOuterBox = m_cBox;
  m_cOuterBox.Inflate(fMargin, fMargin, fMargin);
}

// As for any item; besides which of its meshes fit its size, how fast it comes
// nearer and when it would meet the viewer.
// FUNCTION: AOA_2_8_0 0x5045D0
// ?UpdateView@CGfxObj@@QAEXPAVCGfxKtx@@PAUSView@CDx7Api@@_N@Z
void CGfxObj::UpdateView(CGfxKtx* pcViewer, CDx7Api::SView* pView,
                         bool bCorners) {
  CGfxMeshNode* pcNode = m_cMeshes.m_pcFirstNode;
  float fMin = NO_MIN_SIZE;
  float fMax = 0;
  if (m_bMeshLimits) {
    for (; pcNode; pcNode = pcNode->m_pcNext) {
      float fMeshMin = pcNode->m_pcItem->m_fMinSize;
      float fMeshMax = pcNode->m_pcItem->m_fMaxSize;
      if (fMeshMin < fMin) fMin = fMeshMin;
      if (fMeshMax > fMax) fMax = fMeshMax;
    }
  }
  if (fMax < fMin) {
    fMin = DEFAULT_MIN_SIZE;
    fMax = DEFAULT_MAX_SIZE;
  }
  SetSizeLimits(fMin, fMax);
  CGfxItemBase::UpdateView(pcViewer, pView);
  if (IsDrawn()) {
    float fSize = m_fSize;
    for (pcNode = m_cMeshes.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext) {
      CGfxMesh* pcMesh = pcNode->m_pcItem;
      if (HasMeshLimits()) pcMesh->CheckSize(fSize);
    }
  }
  CVector vVelocity = m_cNode.m_vVelocity;
  m_fSpeed = vVelocity.GetLength();
  CVector vViewer = pcViewer->m_vVelocity;
  m_fClosing = vViewer.Dot(m_vToItem) - vVelocity.Dot(m_vToItem);
  if (m_fClosing != 0.0f) {
    if ((double)m_fDist > m_fRadius)
      m_fTimeToMeet = m_fEdgeDist / m_fClosing;
    else
      m_fTimeToMeet = m_fDist / m_fClosing;
  } else
    m_fTimeToMeet = NEVER_MEET;
  if (bCorners) UpdateCorners();
}

// turns a vector into the world, without the position
static inline void TurnVector(CMatrix* pcMatrix, CVector& rvVec) {
  float fZ = (pcMatrix->m_vRight.z * rvVec.x + (pcMatrix->m_vDir.z * rvVec.z)) +
             (pcMatrix->m_vUp.z * rvVec.y);
  float fY = (pcMatrix->m_vRight.y * rvVec.x + pcMatrix->m_vDir.y * rvVec.z) +
             pcMatrix->m_vUp.y * rvVec.y;
  float fX = (pcMatrix->m_vDir.x * rvVec.z + pcMatrix->m_vUp.x * rvVec.y) +
             (pcMatrix->m_vRight.x * rvVec.x);
  rvVec.x = fX;
  rvVec.y = fY;
  rvVec.z = fZ;
}

// goes on by a way
static inline void MoveVector(CVector* pvVec, const CVector& rvWay) {
  *pvVec += rvWay;
}

// FUNCTION: AOA_2_8_0 0x5047E0
// ?UpdateCorners@CGfxObj@@QAEXXZ
void CGfxObj::UpdateCorners() {
  if (m_bCorners) return;
  CMatrix& rcMatrix = *m_cNode.GetMatrix();
  CMatrix* pcMatrix = &rcMatrix;
  CVector vLowest(0, 0, 0);
  for (int i = 0; i < ceCorners; i++) {
    m_avCorners[i] = m_cCorners[i];
    TurnVector(pcMatrix, m_avCorners[i]);
    if (vLowest.x >= m_avCorners[i].x) {
      vLowest.x = m_avCorners[i].x;
      m_aiLowest[0] = i;
    }
    if (vLowest.y >= m_avCorners[i].y) {
      vLowest.y = m_avCorners[i].y;
      m_aiLowest[1] = i;
    }
    if (vLowest.z >= m_avCorners[i].z) {
      vLowest.z = m_avCorners[i].z;
      m_aiLowest[2] = i;
    }
    MoveVector(&m_avCorners[i], (CVector&)pcMatrix->m_vPos);
  }
  m_bCorners = true;
}

// FUNCTION: AOA_2_8_0 0x504920
// ?Project@CGfxObj@@QAEXPAVCGfxKtx@@HPBUtagPOINT@@@Z
void CGfxObj::Project(CGfxKtx* pcViewer, int iScale, const POINT* psMiddle) {
  if (!m_bProjected && iScale >= 1 && pcViewer) {
    if (!m_bCorners) UpdateCorners();
    // its place as the camera sees it
    CMatrix* pcView = pcViewer->GetMatrix();
    CVector vPos = m_cNode.GetPos() - pcViewer->GetPos();
    CVector vView = vPos;
    pcView->TransformBack(&vView, false);
    m_fViewX = vView.x;
    float fPosY = vView.y;
    float fPosZ = vView.z;
    m_fViewY = -fPosY;
    // behind the camera it has no place on the screen
    if (fPosZ <= 0.0f) {
      m_sScreen.Set(0, 0, 0, 0);
      m_sScreenPos.x = -1;
      m_sScreenPos.y = -1;
    } else {
      // the corners of its box on the screen
      CSimpleVarArray<CVector> cPoints;
      m_cBox.GetCrossCorners(cPoints);
      m_cNode.GetMatrix()->TransformAll(&cPoints[0u], ceCorners);
      pcView->TransformBackAll(cPoints.m_pacList, ceCorners);
      for (unsigned int i = 0u; i < ceCorners; i++) {
        CVector& rvPoint = cPoints.m_pacList[i];
        rvPoint.z += fPosZ;
        float fScale = iScale / rvPoint.z;
        rvPoint.x = (rvPoint.x + vView.x) * fScale;
        rvPoint.y = -((rvPoint.y + fPosY) * fScale);
      }
      // its middle on the screen
      float fScale = iScale / fPosZ;
      m_sScreenPos.x = (int)((m_fViewX * fScale) + 0.5f) + psMiddle->x;
      m_sScreenPos.y = (int)((m_fViewY * fScale) + 0.5f) + psMiddle->y;
      // the rectangle around the corners
      float fMinX, fMaxX, fMinY, fMaxY;
      fMinX = fMaxX = cPoints[0u].x;
      fMinY = fMaxY = cPoints[0u].y;
      for (i = 0u; i < ceCorners; i++) {
        if (fMinX > cPoints[i].x) fMinX = cPoints[i].x;
        if (fMaxX < cPoints[i].x) fMaxX = cPoints[i].x;
        if (fMinY > cPoints[i].y) fMinY = cPoints[i].y;
        if (fMaxY < cPoints[i].y) fMaxY = cPoints[i].y;
      }
      m_sScreen.left = (int)(fMinX - 0.5f) + psMiddle->x;
      m_sScreen.right = (int)(fMaxX + 0.5f) + psMiddle->x;
      m_sScreen.top = (int)(fMinY - 0.5f) + psMiddle->y;
      m_sScreen.bottom = (int)(fMaxY + 0.5f) + psMiddle->y;
      m_iOffsetX =
          (m_sScreen.GetWidth() >> 1) - m_sScreenPos.x + m_sScreen.left;
      m_iOffsetY =
          (m_sScreen.GetHeight() >> 1) - m_sScreenPos.y + m_sScreen.top;
      m_bProjected = true;
    }
  }
}

// Whether a ray hits one of the meshes or dummies, as pcTest wants it. The hits
// stand in its list, the nearest first.
// FUNCTION: AOA_2_8_0 0x504D30
// ?HitTest@CGfxObj@@UAE_NABVCVector@@0MPAVCGfxHitTest@@@Z
bool CGfxObj::HitTest(const CVector& rvStart, const CVector& rvDir,
                      float fMaxDist, CGfxHitTest* psSel) {
#line LINE_IN(565, 589, 589)
  AOA_ASSERT(psSel);
  psSel->m_cHitItemList.RemoveAll();
  if (fMaxDist < MIN_HIT_DIST) return false;
  if (psSel->m_bSpheresOnly) {
    CVector vStart = rvStart;
    CVector vDir = rvDir;
    ToLocalPos(&vStart.x, &vStart.y, &vStart.z);
    CMatrix* pcMatrix = GetWorldMatrix();
    pcMatrix->TransformBack(&vDir, false);
    return CGfxItemBase::HitTest(vStart, vDir, fMaxDist, psSel);
  }

  bool bHit = false;
  SGfxHit sHit;
  if (psSel->IsMeshes()) {
    for (CGfxMeshNode* pcNode = m_cMeshes.m_pcFirstNode; pcNode;
         pcNode = pcNode->m_pcNext) {
      CGfxMesh* pcMesh = pcNode->m_pcItem;
      if (!psSel->IsSkipped((DWORD)pcMesh) && pcMesh->m_bSizeOk &&
          pcMesh->m_bEnabled &&
          pcMesh->HitTest(rvStart, rvDir, fMaxDist, psSel)) {
        bHit = true;
        if (psSel->m_bFirstOnly) break;
      }
    }
  }
  if (psSel->IsDummies() && !(bHit & psSel->m_bFirstOnly)) {
    for (CGfxDummyNode* pcNode = m_cDummies.m_pcFirstNode; pcNode;
         pcNode = pcNode->m_pcNext) {
      CGfxDummy* pcDummy = pcNode->m_pcItem;
      if (!psSel->IsSkipped((DWORD)pcDummy) &&
          pcDummy->HitTest(rvStart, rvDir, fMaxDist, psSel)) {
        bHit = true;
        if (psSel->m_bFirstOnly) break;
      }
    }
  }
  if (bHit) {
    CFrame* pcFrame = m_cNode.GetMatrix();
    CVarArray<SGfxHit>& rcHits = psSel->m_cHitItemList;
    // the nearest first
    int i = 0;
    int iHits = psSel->m_cHitItemList.m_uCount;
    for (; i < iHits;) {
      int iTo = i;
      for (int j = i + 1; j < iHits; j++) {
        if (rcHits[iTo].m_fDist > rcHits[iTo + 1].m_fDist)
          iTo++;
        else
          break;
      }
      if (iTo != i) {
        sHit = rcHits[iTo];
        rcHits[iTo] = rcHits[i];
        rcHits[i] = sHit;
        continue;
      }
      for (j = 0; j < iHits; j++) {
        if (rcHits[j].m_fDist > rcHits[i].m_fDist) {
          sHit = rcHits[j];
          rcHits[j] = rcHits[i];
          rcHits[i] = sHit;
          break;
        }
      }
      i++;
    }
    for (i = 0; i < iHits; i++) {
      SGfxHit& rsHit = psSel->m_cHitItemList[i];
      if (rsHit.m_bHasPoint) {
        rsHit.m_vNormal = rsHit.m_vLocalNormal;
        pcFrame->Rotate(&rsHit.m_vNormal);
        rsHit.m_vPos += rsHit.pcGfxItem->GetPos();
      }
    }
  }
  return bHit;
}

// FUNCTION: AOA_2_8_0 0x505130
// ?Touches@CGfxObj@@QAE_NPAV1@PAUSGfxTouch@@@Z
bool CGfxObj::Touches(CGfxObj* pcOther, SGfxTouch* psTouch) {
  psTouch->m_bHasNormal = false;
  if (pcOther->GetPos().GetDistance(GetPos()) -
          (pcOther->m_fRadius + m_fRadius) >
      0.0f)
    return false;
  UpdateCorners();
  pcOther->UpdateCorners();
  if (pcOther->m_cBox.m_fRadius <= MESH_TEST_SIZE &&
      m_cBox.m_fRadius <= MESH_TEST_SIZE) {
    // whether the ranges overlap on each axis
    bool abHit[AXES] = {false, false, false};
    CVector* apvLow[AXES];
    CVector* apvHigh[AXES];
    for (int i = 0; i < AXES; i++) {
      // the corners stand in pairs of opposite ones: 0 and 1, 2 and 3, ...
      int iLow = m_aiLowest[i];
      int iHigh = iLow & 1 ? iLow - 1 : iLow + 1;
      int iOtherLow = pcOther->m_aiLowest[i];
      int iOtherHigh = iOtherLow & 1 ? iOtherLow - 1 : iOtherLow + 1;
      apvLow[i] = &m_avCorners[iLow];
      apvHigh[i] = &m_avCorners[iHigh];
      CVector* pvLow = &pcOther->m_avCorners[iOtherLow];
      CVector* pvHigh = &pcOther->m_avCorners[iOtherHigh];
      if (i == 0) {
        if (pvHigh->x > apvLow[i]->x && pvHigh->x < apvHigh[i]->x)
          abHit[0] = true;
        else if (apvHigh[i]->x > pvLow->x && apvHigh[i]->x < pvHigh->x)
          abHit[0] = true;
      } else if (i == 1) {
        if (pvHigh->y > apvLow[i]->y && pvHigh->y < apvHigh[i]->y)
          abHit[1] = true;
        else if (apvHigh[i]->y > pvLow->y && apvHigh[i]->y < pvHigh->y)
          abHit[1] = true;
      } else if (i == 2) {
        if (pvHigh->z > apvLow[i]->z && pvHigh->z < apvHigh[i]->z ||
            apvHigh[i]->z > pvLow->z && apvHigh[i]->z < pvHigh->z)
          abHit[2] = true;
      }
      if (abHit[i] != true) return false;
    }
    return true;
  }
  if (pcOther->m_cBox.m_fRadius > MESH_TEST_SIZE)
    return TouchesMeshes(pcOther, psTouch);
  if (m_cBox.m_fRadius > MESH_TEST_SIZE)
    return pcOther->TouchesMeshes(this, psTouch);
  return true;
}

static inline CLinkIDList<CGfxMesh, unsigned int>* GetMeshes(CGfxObj* pcObj) {
  return &pcObj->m_cMeshes;
}

// turns a face's normal with a matrix
static inline void TurnNormal(const CMatrix* pcMatrix, CVector* pvVec) {
  float fZ =
      ((pcMatrix->m_vDir.z * pvVec->z) + pcMatrix->m_vRight.z * pvVec->x) +
      pcMatrix->m_vUp.z * pvVec->y;
  float fY = (pcMatrix->m_vDir.y * pvVec->z + pcMatrix->m_vUp.y * pvVec->y) +
             pcMatrix->m_vRight.y * pvVec->x;
  float fX = (pcMatrix->m_vDir.x * pvVec->z + pcMatrix->m_vUp.x * pvVec->y) +
             pcMatrix->m_vRight.x * pvVec->x;
  pvVec->x = fX;
  pvVec->y = fY;
  pvVec->z = fZ;
}

// the way of one frame at that speed
static inline float GetFrameWay(float fSpeed) {
  return fSpeed / (g_dwFps + 1u);
}

// FUNCTION: AOA_2_8_0 0x505390
// ?TouchesMeshes@CGfxObj@@QAE_NPAV1@PAUSGfxTouch@@@Z
bool CGfxObj::TouchesMeshes(CGfxObj* pcOther, SGfxTouch* psTouch) {
  CFrame* pcFrame = pcOther->m_cNode.GetMatrix();
  CVector vRel = GetPos() - pcOther->GetPos();
  pcFrame->TransformBack(&vRel, false);
  vRel.x = -vRel.x;
  vRel.y = -vRel.y;

  // the box in the other object's axes, two of them turned round
  int aiLowest[AXES];
  CVector avCorners[ceCorners];
  CVector vWay;
  CVector vLow(0, 0, 0);
  for (int i = 0; i < ceCorners; i++) {
    CVector& rvCorner = avCorners[i];
    rvCorner = m_avCorners[i];
    rvCorner.SetDiff(rvCorner, GetPos());
    pcFrame->TransformBack(&rvCorner, false);
    if (vLow.x > rvCorner.x) {
      aiLowest[0] = i;
      vLow.x = rvCorner.x;
    }
    if (vLow.y > rvCorner.y) {
      aiLowest[1] = i;
      vLow.y = rvCorner.y;
    }
    if (vLow.z > rvCorner.z) {
      vLow.z = rvCorner.z;
      aiLowest[2] = i;
    }
    rvCorner += vRel;
    rvCorner.x = -rvCorner.x;
    rvCorner.y = -rvCorner.y;
  }

  // three edges, and the way of the middle until the next frame
  CVector* apvTo[TOUCH_LINES];
  CVector* apvFrom[TOUCH_LINES];
  for (i = 0; i < AXES; i++) {
    int iHigh = aiLowest[i] & 1 ? aiLowest[i] - 1 : aiLowest[i] + 1;
    apvFrom[i] = &avCorners[aiLowest[i]];
    apvTo[i] = &avCorners[iHigh];
  }
  CVector avMiddle[2];
  int iLines = AXES;
  avMiddle[0] = *apvTo[0] - *apvFrom[0];
  avMiddle[0] *= 0.5f;
  avMiddle[0] += *apvFrom[0];
  apvFrom[TOUCH_MIDDLE_LINE] = avMiddle;
  vWay = GetVelocity();
  float fWay = vWay.GetLen();
  float fSpeed = fWay;
  if (fWay == 0.0f) fSpeed = 1.0f;
  fWay = GetFrameWay(fWay);
  avMiddle[1] = avMiddle[0];
  apvTo[TOUCH_MIDDLE_LINE] = &avMiddle[1];
  pcFrame->TransformBack(&vWay, false);
  vWay /= fSpeed;
  vWay *= fWay;
  apvTo[TOUCH_MIDDLE_LINE]->x += vWay.x;
  apvTo[TOUCH_MIDDLE_LINE]->y += vWay.y;
  apvTo[TOUCH_MIDDLE_LINE]->z += vWay.z;
  if (fWay > GetRadius()) iLines = AXES + 1;

  bool bRet = false;
  for (CGfxMeshNode* pcNode = GetMeshes(pcOther)->GetFirstNode(); pcNode;
       pcNode = pcNode->GetNext()) {
    CGfxMesh* pcMesh = pcNode->GetItem();
    if (pcMesh->m_bSizeOk && pcMesh->m_bEnabled &&
        pcMesh->Touches(apvFrom, apvTo, iLines, psTouch) == true) {
      bRet = true;
      if (psTouch->m_bNormal) {
        CVector& rvNormal = psTouch->m_vNormal;
        rvNormal = psTouch->m_vLocalNormal;
        TurnNormal((CMatrix*)pcFrame, &rvNormal);
      }
      break;
    }
  }
  return bRet;
}

// the direction a matrix looks in
static inline CVector GetDirection(CMatrix* pcMatrix) {
  return CVector(pcMatrix->m_vDir.x, pcMatrix->m_vDir.y, pcMatrix->m_vDir.z);
}
#if AOA_VERSION >= AOA_2_9_2
// dValue * dValue; IsAhead squares two of the three parts this way
static inline double Square(double dValue) {
  dValue *= dValue;
  return dValue;
}
#endif

// the dot product, z first
static inline float DotFromZ(const CVector& rvA, const CVector& rvB) {
  float fY = rvB.y;
  float fZ = rvB.z;
  float fDot = rvA.z * fZ;
  fDot += rvA.y * fY;
  fDot += rvA.x * rvB.x;
  return fDot;
}

// FUNCTION: AOA_2_8_0 0x505850
// ?IsAhead@CGfxObj@@QAE_NPAVCGfxItemBase@@MM@Z
bool CGfxObj::IsAhead(CGfxItemBase* pcItem, float fRange, float fRadius) {
  CVector vTo;
  vTo = pcItem->m_cNode.GetOffset(&m_cNode);
  double dLength = sqrt(vTo.GetLengthSq());
  float fLen = (float)dLength;
  float fDist = (float)dLength;
  if (pcItem->m_fRadius < fRadius) {
    float fItemRadius = pcItem->m_fRadius;
    fDist -= fItemRadius;
  }
  if (fDist <= fRange) {
    if (fDist < fRadius) return true;
    // both versions do the same, worded differently
#if AOA_VERSION >= AOA_2_9_2
    CVector vDir = (const CVector&)m_cNode.GetMatrix()->m_vDir;
    vDir.DivideBy(
        (float)sqrt((Square(vDir.y) + vDir.x * vDir.x) + Square(vDir.z)));
#else
    CVector vDir = GetDirection(m_cNode.GetMatrix());
    vDir.Normalize();
#endif
    double dLen = fLen;
    vTo.x = (float)(vTo.x / dLen);
    vTo.y = (float)(vTo.y / dLen);
    vTo.z = (float)(vTo.z / dLen);
    // both versions do the same, worded differently
#if AOA_VERSION >= AOA_2_9_2
    float fDirX = vDir.x;
    float fDirY = vDir.y;
    float fDirZ = vDir.z;
    float fAlong = fDirZ * vTo.z + fDirY * vTo.y + fDirX * vTo.x;
#else
    float fAlong = DotFromZ(vDir, vTo);
#endif
    if (fAlong >= 0.0f) {
      fAlong *= fDist;
      if (fAlong <= fRange &&
          fDist * fDist - fAlong * fAlong < fRadius * fRadius)
        return true;
    }
  }
  return false;
}

// FUNCTION: AOA_2_8_0 0x505A00
// ?FindItem@CGfxObj@@QAEPAVCGfxItemBase@@W4EType@2@PBD@Z
CGfxItemBase* CGfxObj::FindItem(EType eType, const char* szName) {
  switch (eType) {
    case ceTypeMesh:
      return FindMesh(szName);
    case ceTypeDummy:
      return FindDummy(szName);
    case ceTypeLight:
      return FindLight(szName);
    case ceTypeCam:
      return FindCam(szName);
  }
  return NULL;
}

// FUNCTION: AOA_2_8_0 0x505B00
// ?FindItem@CGfxObj@@QAEPAVCGfxItemBase@@H@Z
CGfxItemBase* CGfxObj::FindItem(int iItemId) {
  for (CGfxMeshNode* pcMesh = m_cMeshes.m_pcFirstNode; pcMesh;
       pcMesh = pcMesh->m_pcNext)
    if (pcMesh->m_pcItem->m_iItemId == iItemId) return pcMesh->m_pcItem;
  for (CGfxDummyNode* pcDummy = m_cDummies.m_pcFirstNode; pcDummy;
       pcDummy = pcDummy->m_pcNext)
    if (pcDummy->m_pcItem->m_iItemId == iItemId) return pcDummy->m_pcItem;
  return NULL;
}

// Helpers of CGfxObj::Copy.
// a copy of an item by its Copy
template <class N, class T>
static inline void CopyItem(N* pcNode, const T& rcFrom) {
  pcNode->m_pcItem->Copy(rcFrom);
}

// the same for items that have none
template <class N, class T>
static inline void AssignItem(N* pcNode, const T& rcFrom) {
  *pcNode->m_pcItem = rcFrom;
}

// tells an item whose it is
template <class T>
static inline void SetOwner(T* pcItem, CGfxObj* pcObj) {
  pcItem->SetParent(pcObj);
}

// empties a list
template <class L>
static inline void ClearList(L& rcList) {
  rcList.RemoveAll();
}

#if AOA_VERSION >= AOA_2_8_2 && AOA_VERSION < AOA_2_9_2
// the mesh of a node, NULL without a node
static inline const CGfxMesh* GetNodeMesh(const CGfxMeshNode* pcNode) {
  if (pcNode) return pcNode->m_pcItem;
  return NULL;
}
#endif

// Copies everything that belongs to the other object, its meshes too.
// FUNCTION: AOA_2_8_0 0x505B50
// ?Copy@CGfxObj@@QAEXABV1@@Z
void CGfxObj::Copy(const CGfxObj& rcOther) {
  CGfxItemBase::Copy(rcOther);
  m_bMeshLimits = rcOther.m_bMeshLimits;
  m_cMats.RemoveAll();
  for (CGfxMatNode* pcMat = rcOther.m_cMats.m_pcFirstNode; pcMat;
       pcMat = pcMat->GetNext())
#if AOA_VERSION >= AOA_2_8_2
    AddMat(*pcMat->GetItem());
#else
    CopyItem(m_cMats.AddNode(), *pcMat->GetItem());
#endif
  m_cCams.RemoveAll();
  for (CGfxCamNode* pcCam = rcOther.m_cCams.m_pcFirstNode; pcCam;
       pcCam = pcCam->GetNext())
#if AOA_VERSION >= AOA_2_8_2
    AddCam(*pcCam->GetItem());
#else
    AssignItem(m_cCams.AddNode(), *pcCam->GetItem());
#endif
  m_cLights.RemoveAll();
  for (CGfxLightNode* pcLight = rcOther.m_cLights.m_pcFirstNode; pcLight;
       pcLight = pcLight->GetNext())
#if AOA_VERSION >= AOA_2_8_2
    AddLight(*pcLight->GetItem());
#else
    AssignItem(m_cLights.AddNode(), *pcLight->GetItem());
#endif
  m_cMeshes.RemoveAll();
  for (CGfxMeshNode* pcMesh = rcOther.m_cMeshes.m_pcFirstNode; pcMesh;
       pcMesh = pcMesh->GetNext()) {
#if AOA_VERSION >= AOA_2_9_2
    AddMesh(*pcMesh->GetItem());
#elif AOA_VERSION >= AOA_2_8_2
    AddMesh(*GetNodeMesh(pcMesh));
#else
    const CGfxMesh* pcOld = pcMesh->GetItem();
    CGfxMesh* pcNew = m_cMeshes.AddNode()->GetItem();
    pcNew->CopyMesh(*pcOld);
    SetOwner(pcNew, this);
#endif
  }
  ClearList(m_cDummies);
  for (CGfxDummyNode* pcDummy = rcOther.m_cDummies.m_pcFirstNode; pcDummy;
       pcDummy = pcDummy->GetNext()) {
#if AOA_VERSION >= AOA_2_8_2
    AddDummy(*pcDummy->GetItem());
#else
    const CGfxDummy* pcOld = pcDummy->GetItem();
    CGfxDummy* pcNew = m_cDummies.AddNode()->GetItem();
    pcNew->Copy(*pcOld);
    SetOwner(pcNew, this);
#endif
  }
  UpdateParents();
  UpdateBox();
}

// FUNCTION: AOA_2_8_0 0x505F30
// ?Write@CGfxObj@@UAEXAAVCDataStream@@@Z
void CGfxObj::Write(CDataStream& rcStream) {
  CGfxItemBase::Write(rcStream);
  rcStream.Write((uint32)GFXOBJ_DATAID);
  rcStream.Write((uint32)GFXOBJ_VERSION);
  rcStream.Write(m_cMats.GetCount());
  for (CGfxMatNode* pcMat = m_cMats.m_pcFirstNode; pcMat;
       pcMat = pcMat->m_pcNext)
    if (pcMat->m_pcItem) pcMat->m_pcItem->Write(rcStream);
  rcStream.Write(m_cMeshes.GetCount());
  for (CGfxMeshNode* pcMesh = m_cMeshes.m_pcFirstNode; pcMesh;
       pcMesh = pcMesh->m_pcNext)
    if (pcMesh->m_pcItem) pcMesh->m_pcItem->Write(rcStream);
  rcStream.Write(m_cLights.GetCount());
  for (CGfxLightNode* pcLight = m_cLights.m_pcFirstNode; pcLight;
       pcLight = pcLight->m_pcNext)
    if (pcLight->m_pcItem) pcLight->m_pcItem->Write(rcStream);
  rcStream.Write(m_cCams.GetCount());
  for (CGfxCamNode* pcCam = m_cCams.m_pcFirstNode; pcCam;
       pcCam = pcCam->m_pcNext)
    if (pcCam->m_pcItem) pcCam->m_pcItem->Write(rcStream);
  rcStream.Write(m_cDummies.GetCount());
  for (CGfxDummyNode* pcDummy = m_cDummies.m_pcFirstNode; pcDummy;
       pcDummy = pcDummy->m_pcNext)
    if (pcDummy->m_pcItem) pcDummy->m_pcItem->Write(rcStream);
}

// FUNCTION: AOA_2_8_0 0x506320
// ?Read@CGfxObj@@UAEXAAVCDataStream@@@Z
void CGfxObj::Read(CDataStream& rcStream) {
  CGfxItemBase::Read(rcStream);
  uint32 uID;
  rcStream.Read(uID);
  if (uID != GFXOBJ_DATAID) {
    rcStream.Rewind(sizeof(uID));
    ReadVersion(rcStream, 0u);
    return;
  }
  uint32 uVersion;
  rcStream.Read(uVersion);
  if (uVersion != GFXOBJ_VERSION)
    ReadVersion(rcStream, uVersion);
  else
    ReadVersion(rcStream, 0u);
}

// reads an item from a file
template <class T>
static inline void ReadItem(T* pcItem, CDataStream& rcStream) {
  pcItem->Read(rcStream);
}

// The contents in the form of a version. Files without a version and those of
// the newest one have the same form (0); no other is known here.
// FUNCTION: AOA_2_8_0 0x506470
// ?ReadVersion@CGfxObj@@QAE_NAAVCDataStream@@I@Z
bool CGfxObj::ReadVersion(CDataStream& rcStream, uint32 uVersion) {
  if (uVersion == 0u) {
    uint32 uCount;
    uint32 i;
    // materials
    m_cMats.RemoveAll();
    rcStream.Read(uCount);
    for (i = 0u; i < uCount; i++) {
      CGfxMatNode* pcNode = m_cMats.AddNode();
      ReadItem(pcNode->GetItem(), rcStream);
    }
    // meshes; each takes over its material if that has more stages than its own
    m_cMeshes.RemoveAll();
    rcStream.Read(uCount);
    for (i = 0u; i < uCount; i++) {
      CGfxMeshNode* pcNode = m_cMeshes.AddNode();
      pcNode->GetItem()->Read(rcStream);
      CGfxMesh* pcMesh = pcNode->GetItem();
      CGfxMat* pcMat = FindMat(pcMesh->m_cMatName.Str());
      if (pcMat &&
          pcMat->m_cStages.GetCount() >
              pcMesh->m_pcActiveRenderConfig->m_cMat.m_cStages.GetCount()) {
        CGfxMat& rcMat = pcMesh->m_pcActiveRenderConfig->m_cMat;
        rcMat.Copy(*pcMat);
      }
    }
    UpdateBox();
    // lights
    m_cLights.RemoveAll();
    rcStream.Read(uCount);
    for (i = 0u; i < uCount; i++) {
      CGfxLightNode* pcNode = m_cLights.AddNode();
      ReadItem(pcNode->GetItem(), rcStream);
    }
    // cameras
    m_cCams.RemoveAll();
    rcStream.Read(uCount);
    for (i = 0u; i < uCount; i++) {
      CGfxCamNode* pcNode = m_cCams.AddNode();
      ReadItem(pcNode->GetItem(), rcStream);
    }
    // dummies
    m_cDummies.RemoveAll();
    rcStream.Read(uCount);
    for (i = 0u; i < uCount; i++) {
      CGfxDummyNode* pcNode = m_cDummies.AddNode();
      ReadItem(pcNode->GetItem(), rcStream);
    }
    // it stands in the middle and is not turned
    CMatrix cIdentity(true);
    cIdentity.SetIdentity();
    m_cNode.SetMatrix(&cIdentity, true);
    UpdateParents();
  }
  return true;
}

// FUNCTION: AOA_2_8_0 0x506980
// ?FindNode@CGfxObj@@QAEPAVCGfxItemBase@@W4EType@CGfxKtx@@I@Z
CGfxItemBase* CGfxObj::FindNode(CGfxKtx::EType eType, uint32 uId) {
  if (uId == NO_ID) return NULL;
  if (eType == CGfxKtx::ceNodeDummy) {
    for (CGfxDummyNode* pcNode = m_cDummies.m_pcFirstNode; pcNode;
         pcNode = pcNode->m_pcNext) {
      CGfxDummy* pcItem = pcNode->m_pcItem;
      if (pcItem->m_cNode.m_uId == uId) return pcItem;
    }
  } else if (eType == CGfxKtx::ceNodeMesh) {
    for (CGfxMeshNode* pcNode = m_cMeshes.m_pcFirstNode; pcNode;
         pcNode = pcNode->m_pcNext) {
      CGfxMesh* pcItem = pcNode->m_pcItem;
      if (pcItem->m_cNode.m_uId == uId) return pcItem;
    }
  } else if (eType == CGfxKtx::ceNodeLight) {
    for (CGfxLightNode* pcNode = m_cLights.m_pcFirstNode; pcNode;
         pcNode = pcNode->m_pcNext) {
      CGfxLight* pcItem = pcNode->m_pcItem;
      if (pcItem->m_cNode.m_uId == uId) return pcItem;
    }
  } else if (eType == CGfxKtx::ceNodeCam) {
    for (CGfxCamNode* pcNode = m_cCams.m_pcFirstNode; pcNode;
         pcNode = pcNode->m_pcNext) {
      CGfxCam* pcItem = pcNode->m_pcItem;
      if (pcItem->m_cNode.m_uId == uId) return pcItem;
    }
  }
  return NULL;
}

// FUNCTION: AOA_2_8_0 0x506A20
// ?UpdateParents@CGfxObj@@QAEXXZ
void CGfxObj::UpdateParents() {
  for (CGfxDummyNode* pcDummy = m_cDummies.m_pcFirstNode; pcDummy;
       pcDummy = pcDummy->m_pcNext)
    SetParentOf(pcDummy->m_pcItem);
  for (CGfxMeshNode* pcMesh = m_cMeshes.m_pcFirstNode; pcMesh;
       pcMesh = pcMesh->m_pcNext)
    SetParentOf(pcMesh->m_pcItem);
  for (CGfxLightNode* pcLight = m_cLights.m_pcFirstNode; pcLight;
       pcLight = pcLight->m_pcNext)
    SetParentOf(pcLight->m_pcItem);
  for (CGfxCamNode* pcCam = m_cCams.m_pcFirstNode; pcCam;
       pcCam = pcCam->m_pcNext)
    SetParentOf(pcCam->m_pcItem);
}

// Compiled from the headers (template members):
// TEMPLATE: AOA_2_8_0 0x506B00
// ?AddNode@?$CLinkIDList@VCGfxMat@@I@@QAEPAV?$CLinkIDNode@VCGfxMat@@I@@XZ
// TEMPLATE: AOA_2_8_0 0x506C60
// ?AddNode@?$CLinkIDList@VCGfxCam@@I@@QAEPAV?$CLinkIDNode@VCGfxCam@@I@@XZ
// TEMPLATE: AOA_2_8_0 0x506E10
// ?AddNode@?$CLinkIDList@VCGfxLight@@I@@QAEPAV?$CLinkIDNode@VCGfxLight@@I@@XZ
// TEMPLATE: AOA_2_8_0 0x506FC0
// ?AddNode@?$CLinkIDList@VCGfxMesh@@I@@QAEPAV?$CLinkIDNode@VCGfxMesh@@I@@XZ
// TEMPLATE: AOA_2_8_0 0x507120
// ?AddNode@?$CLinkIDList@VCGfxDummy@@I@@QAEPAV?$CLinkIDNode@VCGfxDummy@@I@@XZ
// SYNTHETIC: AOA_2_8_0 0x5072D0
// ??_G?$CLinkIDNode@VCGfxMat@@I@@UAEPAXI@Z
// VTABLE: AOA_2_8_0 0x59ED70
// class CLinkIDNode<CGfxMat, unsigned int>
// SYNTHETIC: AOA_2_8_0 0x507400
// ??_G?$CLinkIDNode@VCGfxMesh@@I@@UAEPAXI@Z
// VTABLE: AOA_2_8_0 0x59ED88
// class CLinkIDNode<CGfxMesh, unsigned int>
// SYNTHETIC: AOA_2_8_0 0x507530
// ??_G?$CLinkIDNode@VCGfxLight@@I@@UAEPAXI@Z
// VTABLE: AOA_2_8_0 0x59ED80
// class CLinkIDNode<CGfxLight, unsigned int>
// SYNTHETIC: AOA_2_8_0 0x507660
// ??_G?$CLinkIDNode@VCGfxCam@@I@@UAEPAXI@Z
// VTABLE: AOA_2_8_0 0x59ED78
// class CLinkIDNode<CGfxCam, unsigned int>
// SYNTHETIC: AOA_2_8_0 0x507790
// ??_G?$CLinkIDNode@VCGfxDummy@@I@@UAEPAXI@Z
// VTABLE: AOA_2_8_0 0x59ED90
// class CLinkIDNode<CGfxDummy, unsigned int>

// only in 2.9.2 at a place of its own
// TEMPLATE: AOA_2_9_2 0x548700
// ??1?$CLinkIDList@VCGfxCam@@I@@QAE@XZ
