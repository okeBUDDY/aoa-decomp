// Meshes that are put into the shared vertex lists (original:
// D:\dv\aoa\src\DirectXCode\DxDynamicMeshMgr.cpp).
#include "DxDynamicMeshMgr.hpp"
#include <d3d.h>
#include <math.h>
#if AOA_VERSION >= AOA_2_8_2
#include <new>  // its operator delete can't throw
#endif
#include "AoAAssert.hpp"
#include "DxObj.hpp"
#if AOA_VERSION >= AOA_2_9_2
#include "GfxObj.hpp"
#endif
#include "Str.hpp"
#include "WinTypes.hpp"
#line 17 "D:\\dv\\aoa\\src\\DirectXCode\\DxDynamicMeshMgr.cpp"

#define MESHES_PER_FRAME 10u   // the others wait for their turn
#define DEFAULT_MIN_SIZE 5.0f  // pixels
#define DEFAULT_MAX_SIZE 4096.0f
#define FULL_RANGE_SIZE 4000.0f  // a mesh for all sizes is shown at once
#define MIN_VIEW_DIST 0.001f
#define MAX_POINT_SIZE 10.0f      // pixels; up to this it counts as a point
#define ALWAYS_SHOWN_DIST 250.0f  // from the mesh's edge
#define LEAST_VIEW_COS 0.5f       // 60 degrees
#define SORT_AGAIN_COS 0.7071f    // 45 degrees

// the shared vertex lists that the meshes are drawn from; 2.9.2 keeps a pointer
#if AOA_VERSION >= AOA_2_9_2
#define VERTEX_LISTS m_cBlocks
#else
#define VERTEX_LISTS (&g_pcGfx->m_cQuadBlocks)
#endif

// SYNTHETIC: AOA_2_8_0 0x524630
// $E
// SYNTHETIC: AOA_2_8_0 0x524650
// $E
// SYNTHETIC: AOA_2_9_2 0x576740
// $E
// SYNTHETIC: AOA_2_9_2 0x576760
// $E
// GLOBAL: AOA_2_8_0 0x6077D0
CUpdateCounter CDxDynamicMesh::s_cCounter(MESHES_PER_FRAME);

// FUNCTION: AOA_2_8_0 0x524670
// ??0CDxDynamicMesh@@QAE@XZ
CDxDynamicMesh::CDxDynamicMesh()
    : m_cUser(new CUpdateUser(&s_cCounter)), m_cMatrix(true) {
  m_uId = 0u;
#if AOA_VERSION < AOA_2_9_2
  m_uBlock = 0u;
#endif
  m_dwTexture = 0u;
  m_bVisible = false;
  m_bOn = true;
  m_fDist = -1.0f;
  m_vDir.Clear();
  m_vScale.Set(1.0f, 1.0f, 1.0f);
  m_iScale = ceScaleNone;
  m_bMoved = false;
  m_bRebuild = false;
  m_bSorted = false;
  m_bNearFirst = false;
  m_vSortDir.Clear();
  m_uStride = 0u;
  m_cMatrix.SetIdentity();
  m_cFrame.SetIdentity();
  m_cBox.Reset();
  m_fRadius = 0;
}

// SYNTHETIC: AOA_2_8_0 0x524870
// ??_GCDxDynamicMesh@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x524890
// ??1CDxDynamicMesh@@UAE@XZ
CDxDynamicMesh::~CDxDynamicMesh() {
#if AOA_VERSION < AOA_2_9_2
#if AOA_VERSION >= AOA_2_8_2
  if (g_pcGfx)
#else
  if (g_pcGfx != NULL && m_uBlock != 0u)
#endif
    g_pcGfx->m_cQuadBlocks.Remove(m_uBlock, this);
#endif
}

// FUNCTION: AOA_2_8_0 0x5249F0
// ?AddLOD@CDxDynamicMesh@@QAEIPAVCGfxList@@PAVCMatrix@@_N@Z
unsigned int CDxDynamicMesh::AddLOD(CGfxList* pcMesh, CMatrix* pcMatrix,
                                    bool bShown) {
  WORD wVertices = (WORD)pcMesh->GetVertexCount();
  unsigned int uLOD = m_cLODList.AddNew(1u);
  SLOD* psLOD = &m_cLODList[uLOD];
  psLOD->m_fMinSize = DEFAULT_MIN_SIZE;
  psLOD->m_fMaxSize = DEFAULT_MAX_SIZE;
  psLOD->m_bShown = bShown;
  psLOD->cMesh.Setup(VERTEX_WORLD_NORMAL_COLOR_PICTURE);
  psLOD->cMesh = *pcMesh;
  psLOD->m_bInList = false;
  unsigned int uStride = psLOD->cMesh.GetStride();
  if (m_uStride == 0u) m_uStride = uStride;
#line LINE_IN(69, 68, 68)
  AOA_ASSERT(uStride == m_uStride);

  float* pfVertex = psLOD->cMesh.GetVertex(0u);
  float* pfEnd = pfVertex + wVertices * uStride;
  while (pfVertex < pfEnd) {
    pcMatrix->Rotate((CVector*)pfVertex);
    pfVertex[0] += pcMatrix->m_vPos.x;
    pfVertex[1] += pcMatrix->m_vPos.y;
    pfVertex[2] += pcMatrix->m_vPos.z;
    pfVertex += uStride;
  }
  psLOD->cMesh.AddToBox(&m_cBox);
  m_fRadius = m_cBox.GetRadius();
  psLOD->cMesh.MakeCenters();
  if (bShown) {
    m_bRebuild = true;
    m_cCenters.Append(psLOD->cMesh.m_cCenters);
  }
  m_cUnsorted = m_cIndices;
  m_bMoved = true;
  return uLOD;
}

#if AOA_VERSION >= AOA_2_9_2
// FUNCTION: AOA_2_9_2 0x576DD0
// ?ShowLOD@CDxDynamicMesh@@QAEXI_N@Z
void CDxDynamicMesh::ShowLOD(unsigned int uLOD, bool bShown) {
  SLOD* psLOD = &m_cLODList[uLOD];
  if (psLOD->m_bShown != bShown) {
    psLOD->m_bShown = bShown;
    m_bRebuild = true;
    m_bMoved = true;
  }
}

// FUNCTION: AOA_2_9_2 0x576E10
// ?SetLODSizes@CDxDynamicMesh@@QAEXIMM@Z
void CDxDynamicMesh::SetLODSizes(unsigned int uLOD, float fMinSize,
                                 float fMaxSize) {
  m_cLODList[uLOD].m_fMinSize = fMinSize;
  m_cLODList[uLOD].m_fMaxSize = fMaxSize;
}
#endif

// FUNCTION: AOA_2_8_0 0x524BC0
// ?SetScale@CDxDynamicMesh@@QAEXMMM@Z
void CDxDynamicMesh::SetScale(float fX, float fY, float fZ) {
  m_vScale.Set(fX, fY, fZ);
  m_bMoved = true;
}

// FUNCTION: AOA_2_8_0 0x524BF0
// ?SetSize@CDxDynamicMesh@@QAEXPBVCGfxBox@@_N@Z
void CDxDynamicMesh::SetSize(const CGfxBox* pcBox, bool bHalfDepth) {
  float fZ = (pcBox->m_vMax.z - pcBox->m_vMin.z + 1.0f) /
             (m_cBox.m_vMax.z - m_cBox.m_vMin.z + 1.0f);
  SetScale((pcBox->m_vMax.x - pcBox->m_vMin.x + 1.0f) /
               (m_cBox.m_vMax.x - m_cBox.m_vMin.x + 1.0f),
           (pcBox->m_vMax.y - pcBox->m_vMin.y + 1.0f) /
               (m_cBox.m_vMax.y - m_cBox.m_vMin.y + 1.0f),
           bHalfDepth ? fZ * 0.5f : fZ);
}

// FUNCTION: AOA_2_8_0 0x524C70
// ?SetColor@CDxDynamicMesh@@QAEXK@Z
void CDxDynamicMesh::SetColor(DWORD dwColor) {
  if (m_cLODList.GetCount() == 0u) return;
  for (unsigned int i = 0u; i < m_cLODList.GetCount(); i++)
    m_cLODList[i].cMesh.SetColor(0, m_cLODList[i].cMesh.GetVertexCount(),
                                 dwColor);
  if (m_cLODList.GetCount() == 0u || m_cVertices.GetCount() == 0u) return;
  DWORD* pdwColor = (DWORD*)&m_cVertices[m_cLODList[0u].cMesh.m_uDiffuseIndex];
  DWORD* pdwEnd = pdwColor + m_cVertices.GetCount();
  while (pdwColor < pdwEnd) {
    *pdwColor = dwColor;
    pdwColor += m_uStride;
  }
}

// FUNCTION: AOA_2_8_0 0x524D00
// ?SetFading@CDxDynamicMesh@@QAEXKPBVCVector@@M@Z
void CDxDynamicMesh::SetFading(DWORD dwColor, const CVector* pvPos,
                               float fRange) {
  if (m_cLODList.GetCount() == 0u || m_cVertices.GetCount() == 0u) return;
  float* pfPos = (float*)m_cVertices.GetList();
  DWORD dwAlpha = dwColor >> ALPHA_SHIFT;
  float fRangeSq = fRange * fRange;
  DWORD* pdwColor = (DWORD*)&m_cVertices[m_cLODList[0u].cMesh.m_uDiffuseIndex];
  for (unsigned int i = 0u; i < m_cLODList.GetCount(); i++) {
    SLOD* psLOD = &m_cLODList[i];
    if (!psLOD->m_bShown) continue;
    DWORD* pdwMeshColor = psLOD->cMesh.GetDiffuse(0u);
    DWORD* pdwEnd = pdwMeshColor + psLOD->cMesh.GetVertexCount() * m_uStride;
    dwColor &= COLOR_RGB_MASK;
    while (pdwMeshColor < pdwEnd) {
      DWORD dwLess = (DWORD)(((CVector*)pfPos)->GetDistanceSq(*pvPos) *
                             dwAlpha / fRangeSq);
      DWORD dwNew = dwLess > dwAlpha ? 0u : dwAlpha - dwLess;
      *pdwMeshColor = *pdwColor = (dwNew << ALPHA_SHIFT) | dwColor;
      pdwMeshColor += m_uStride;
      pdwColor += m_uStride;
      pfPos += m_uStride;
    }
  }
}

// FUNCTION: AOA_2_8_0 0x524E60
// ?SetFrame@CDxDynamicMesh@@QAEXPAVCMatrix@@_N@Z
void CDxDynamicMesh::SetFrame(CMatrix* pcMatrix, bool bNow) {
  if (memcmp(&m_cMatrix, pcMatrix, sizeof(CMatrix)) != 0) {
    m_cMatrix = *pcMatrix;
    *m_cFrame.GetMatrix() = *pcMatrix;
    if (bNow) {
      if (m_bRebuild) Rebuild();
      UpdateVertices();
    } else
      m_bMoved = true;
  }
}

// the length of the line through a box of this size
static inline float GetSpaceDiagonal(float fX, float fY, float fZ) {
  float fSq = fX * fX + fY * fY + fZ * fZ;
  return (float)sqrt(fSq);
}

// moves all points of a list the same way
static inline void MovePoints(CVector* pvPoints, unsigned int uCount,
                              const D3DVECTOR& rvMove) {
  for (unsigned int i = 0u; i < uCount; i++) {
    pvPoints[i].x += rvMove.x;
    pvPoints[i].y += rvMove.y;
    pvPoints[i].z += rvMove.z;
  }
}

// Works out the vertices and the centers of the triangles after the mesh was
// moved, turned or given another size.
// FUNCTION: AOA_2_8_0 0x524EE0
// ?UpdateVertices@CDxDynamicMesh@@AAEXXZ
void CDxDynamicMesh::UpdateVertices() {
  if (m_cLODList.GetCount() == 0u || m_cVertices.GetCount() == 0u || !m_bOn)
    return;

  CVector vScale;
  switch (m_iScale) {
#if AOA_VERSION < AOA_2_9_2
    case ceScaleFull:
      vScale = m_vScale;
      break;
#endif
    case ceScaleUniform: {
      float fScale = m_vScale.x < m_vScale.y ? m_vScale.x : m_vScale.y;
      vScale.x = fScale;
      vScale.y = fScale;
      vScale.z = fScale;
      break;
    }
#if AOA_VERSION >= AOA_2_9_2
    case ceScaleFull:
      vScale = m_vScale;
      break;
    case ceScaleByDepth:
      vScale.Set(m_vScale.z, m_vScale.z, m_vScale.z);
      break;
#endif
    case ceScaleNone:
      vScale.Set(1.0f, 1.0f, 1.0f);
      break;
  }
  // its radius in that size
  float fX = (m_cBox.m_vMax.x - m_cBox.m_vMin.x + 1.0f) * vScale.x;
  float fY = (m_cBox.m_vMax.y - m_cBox.m_vMin.y + 1.0f) * vScale.y;
  float fZ = (m_cBox.m_vMax.z - m_cBox.m_vMin.z + 1.0f) * vScale.z;
  // both versions do the same, worded differently
#if AOA_VERSION >= AOA_2_9_2
  m_fRadius = (float)sqrt(fX * fX + fY * fY + fZ * fZ);
#else
  m_fRadius = GetSpaceDiagonal(fX, fY, fZ);
#endif

  // scale each vertex, turn it and move it to its place
  float* pfTo = (float*)m_cVertices.GetList();
  for (unsigned int i = 0u; i < m_cLODList.GetCount(); i++) {
    SLOD* psLOD = &m_cLODList[i];
    if (!psLOD->m_bShown) continue;
    float* pfEnd = pfTo + psLOD->cMesh.m_cDataArray.GetCount();
    float* pfFrom = (float*)psLOD->cMesh.m_cDataArray.GetList();
    while (pfTo < pfEnd) {
      pfTo[0] = vScale.x * pfFrom[0];
      pfTo[1] = (vScale.y * pfFrom[1]);
      float fSZ = vScale.z * pfFrom[2];
      pfTo[2] = fSZ;
      float fZ = (m_cFrame.m_vUp.z * pfTo[1]);
      fZ += (m_cFrame.m_vRight.z * pfTo[0]);
      fZ += (m_cFrame.m_vDir.z * fSZ);
      float fY = (m_cFrame.m_vUp.y * pfTo[1]);
      fY += (m_cFrame.m_vRight.y * pfTo[0]);
      fY += m_cFrame.m_vDir.y * fSZ;
      // both versions do the same, worded differently
#if AOA_VERSION >= AOA_2_9_2
      pfTo[0] = m_cFrame.m_vUp.x * pfTo[1] + m_cFrame.m_vRight.x * pfTo[0] +
                m_cFrame.m_vDir.x * fSZ;
#else
      pfTo[0] =
          (float)((float)(m_cFrame.m_vUp.x * pfTo[1]) +
                  m_cFrame.m_vRight.x * pfTo[0] + (m_cFrame.m_vDir.x * fSZ));
#endif
      pfTo[1] = fY;
      pfTo[2] = fZ;
      pfTo[0] += m_cFrame.m_vPos.x;
      pfTo[1] += m_cFrame.m_vPos.y;
      pfTo[2] += m_cFrame.m_vPos.z;
      pfTo += m_uStride;
      pfFrom += m_uStride;
    }
  }

  // the same for the centers of the triangles
  if (m_bSorted) {
    unsigned int uCount = m_cCenters.GetCount();
    // both versions do the same, worded differently
#if AOA_VERSION >= AOA_2_9_2
    m_cFrame.RotateAll(m_cCenters.GetList(), uCount);
    CVector* pvCenters = m_cCenters.GetList();
    for (unsigned int j = 0u; j < uCount; j++) {
      pvCenters[j].x += (m_cFrame.m_vPos.x);
      pvCenters[j].y += m_cFrame.m_vPos.y;
      pvCenters[j].z += m_cFrame.m_vPos.z;
    }
#else
    m_cFrame.RotateAll(m_cCenters.GetList(), uCount);
    MovePoints(m_cCenters.GetList(), uCount, m_cFrame.m_vPos);
#endif
    m_cSort.SetSize(uCount);
  }
  m_bMoved = false;
}

// FUNCTION: AOA_2_8_0 0x5251F0
// ?Rebuild@CDxDynamicMesh@@AAEXXZ
void CDxDynamicMesh::Rebuild() {
#if AOA_VERSION >= AOA_2_9_2
  EmptyLists();
#else
  m_cVertices.Empty();
  m_cIndices.Empty();
  m_cCenters.Empty();
#endif
  WORD wFirst = 0u;
  for (unsigned int i = 0u; i < m_cLODList.GetCount(); i++) {
    SLOD* psLOD = &m_cLODList[i];
    if (psLOD->m_bShown) {
      m_cVertices.Append(psLOD->cMesh.m_cDataArray);
      WORD wIndices = (WORD)psLOD->cMesh.m_cIndices.GetCount();
      unsigned int uTo = m_cIndices.Add(wIndices, NULL);
      WORD* pwTo = &m_cIndices[uTo];
      WORD* pwFrom = psLOD->cMesh.m_cIndices.GetList();
      WORD* pwEnd = pwTo + wIndices;
      while (pwTo < pwEnd) *pwTo++ = *pwFrom++ + wFirst;
      m_cCenters.Append(psLOD->cMesh.m_cCenters);
      wFirst += (WORD)psLOD->cMesh.GetVertexCount();
    }
    psLOD->m_bInList = psLOD->m_bShown;
  }
  m_cUnsorted = m_cIndices;
  m_bRebuild = false;
}

// Chooses the versions of the mesh that fit its size on the screen and sorts
// its triangles by distance.
// FUNCTION: AOA_2_8_0 0x525470
// ?Update@CDxDynamicMesh@@QAEXPAUSView@CDx7Api@@PAVCFrame@@@Z
void CDxDynamicMesh::Update(CDx7Api::SView* psView, CFrame* pcFrame) {
  if (!s_cCounter.IsTurn(m_cUser.get(), psView->m_dwTime)) return;

  // how far away it is and in which direction
  CVector vPos = (const CVector&)m_cFrame.m_vPos;
  if (pcFrame != NULL) pcFrame->TransformPos(&vPos);
  const CVector& rvEye = psView->GetPos();
  m_vDir.SetDiff(vPos, rvEye);
  float fDist = m_vDir.GetLen();
  m_fDist = fDist;
  if (m_fDist < MIN_VIEW_DIST) {
    m_bVisible = false;
    return;
  }
  m_vDir /= m_fDist;

#if AOA_VERSION >= AOA_2_9_2
  const CVector& rvViewDir = (psView->*psView->m_pfnGetDir)();
  (psView->*psView->m_pfnGetRight)();
#endif
  m_bVisible = false;
  // of its forms, the one for its size on the screen, if it is in sight
  unsigned int uCount = m_cLODList.GetCount();
  for (unsigned int i = 0u; i < uCount; i++) {
    // both versions do the same, worded differently
#if AOA_VERSION >= AOA_2_9_2
    SLOD* psLOD = &m_cLODList.GetList()[i];
#else
    SLOD* psLOD = &m_cLODList[i];
#endif
    bool bShown = false;
#if AOA_VERSION >= AOA_2_9_2
    const float& rfDist = m_fDist;
    float fSize =
        (float)((m_fRadius + m_fRadius)) * psView->m_fViewDist / rfDist;
    float fCos = m_vDir.Dot(rvViewDir.x, rvViewDir.y, rvViewDir.z);
#else
    float fSize =
        ((float)((m_fRadius + m_fRadius)) * psView->m_fViewDist / m_fDist);
    float fCos = ((float)(psView->m_cFrame.m_vDir.z * m_vDir.z) +
                  m_vDir.x * psView->m_cFrame.m_vDir.x) +
                 psView->m_cFrame.m_vDir.y * m_vDir.y;
#endif
    bool bInRange = fSize >= psLOD->m_fMinSize && fSize < psLOD->m_fMaxSize;
    if (fCos > LEAST_VIEW_COS) {
      if (fSize > MAX_POINT_SIZE)
        fCos =
            ((float)cos((float)acos(fCos) - (float)asin(m_fRadius / m_fDist)));
      if (fCos >= 0.0f && fCos >= psView->m_fMinCos &&
          (uCount <= 1u || bInRange))
        bShown = true;
    }
    if (!bShown && uCount == 1u)
      bShown = m_fRadius + ALWAYS_SHOWN_DIST >= m_fDist ? true : false;
    m_bVisible |= bShown;
    if (psLOD->m_bShown != bShown) {
      if (bShown)
#if AOA_VERSION >= AOA_2_9_2
        ShowLOD(i, true);
      else
        ShowLOD(i, false);
#else
        ShowLOD(i);
      else
        HideLOD(i);
#endif
    }
    if (psLOD->m_bInList != bShown) m_bRebuild = true;
  }
  if (!m_bVisible) return;

  // bring the vertices up to date
  if (m_bRebuild) Rebuild();
  if (m_bMoved) UpdateVertices();
  if (!m_bSorted) return;

  // the order of the triangles, once the camera has moved around it far enough
  CVector vToCamera = psView->GetPos();
  if (pcFrame != NULL) {
    vToCamera -= (const CVector&)pcFrame->m_vPos;
    pcFrame->TransformBack(&vToCamera, false);
  } else
    vToCamera -= (const CVector&)m_cFrame.m_vPos;
  CVector vDir = vToCamera;
  float fLen =
      (float)sqrt(vDir.z * vDir.z + (vDir.x * vDir.x) + vDir.y * vDir.y);
  if (fLen != 0.0f) vDir /= fLen;
  if (vDir.Dot(m_vSortDir) < SORT_AGAIN_COS) {
    for (unsigned int i = 0u; i < m_cCenters.GetCount(); i++)
      m_cSort[i].m_dwKey = (DWORD)vToCamera.GetDistanceSq(m_cCenters[i]);
    m_cSort.Sort();
    DWORD* pdwOrder = m_cSort.m_pdwOrder;
    unsigned int uFaces = m_cUnsorted.GetCount() / TRIANGLE_CORNERS;
    if (!m_bNearFirst) pdwOrder += uFaces - 1u;
    WORD* pwFrom = m_cUnsorted.GetList();
    WORD* pwTo = m_cIndices.GetList();
    if (m_bNearFirst) {
      for (unsigned int i = 0u; i < uFaces; i++) {
        unsigned int uIndex = *pdwOrder++ * TRIANGLE_CORNERS;
        *pwTo++ = pwFrom[uIndex++];
        *pwTo++ = pwFrom[uIndex++];
        *pwTo++ = pwFrom[uIndex];
      }
    } else {
      for (unsigned int i = 0u; i < uFaces; i++) {
        unsigned int uIndex = *pdwOrder-- * TRIANGLE_CORNERS;
        *pwTo++ = pwFrom[uIndex++];
        *pwTo++ = pwFrom[uIndex++];
        *pwTo++ = pwFrom[uIndex];
      }
    }
    m_vSortDir = vDir;
  }
}

// FUNCTION: AOA_2_8_0 0x525A90
// ?Fill@CDxDynamicMesh@@UAE_NPAVCGfxList@@GGGPAG1@Z
bool CDxDynamicMesh::Fill(CGfxList* pcFVF, WORD wFirstVertex, WORD wFirstIndex,
                          WORD wBase, WORD* pwVertices, WORD* pwIndices) {
  if (!IsDrawn()) {
    *pwVertices = 0u;
    *pwIndices = 0u;
    return true;
  }
  *pwVertices =
      m_uStride != 0u ? (WORD)(m_cVertices.GetCount() / m_uStride) : 0u;
  *pwIndices = (WORD)m_cIndices.GetCount();
#line LINE_IN(588, 587, 587)
  AOA_ASSERT(pcFVF->GetContentFlags() == m_cLODList[0].cMesh.GetContentFlags());
  if (wFirstVertex + *pwVertices < (WORD)pcFVF->GetVertexCount() &&
      wFirstIndex + *pwIndices < (WORD)pcFVF->m_cIndices.GetCount()) {
    memcpy(pcFVF->GetVertex(wFirstVertex), m_cVertices.GetList(),
           m_cVertices.GetCount() * sizeof(DWORD));
    WORD* pwFrom = m_cIndices.GetList();
    WORD* pwTo = &pcFVF->m_cIndices[wFirstIndex];
    for (WORD i = 0u; i < *pwIndices; i++) *pwTo++ = *pwFrom++ + wBase;
    return true;
  }
  return false;
}

// FUNCTION: AOA_2_8_0 0x525BF0
// ??0CDxDynamicMeshMgr@@QAE@XZ
// FUNCTION: AOA_2_9_2 0x577E40
// ??0CDxDynamicMeshMgr@@QAE@ABV?$CRefPtr@VCDxFVFGroupMgr@@@@@Z
#if AOA_VERSION >= AOA_2_9_2
CDxDynamicMeshMgr::CDxDynamicMeshMgr(const CDxFVFGroupMgrPtr& rcBlocks) {
  m_cBlocks = rcBlocks;
#else
CDxDynamicMeshMgr::CDxDynamicMeshMgr() {
#endif
  m_cMeshes.SkipFirst();
  m_dwTime = 0u;
  m_bChanged = false;
#if AOA_VERSION >= AOA_2_8_2
  m_uGroup = 0u;
#else
  SetGroup(0u);
#endif
}

// FUNCTION: AOA_2_8_0 0x525CB0
// ??1CDxDynamicMeshMgr@@QAE@XZ
CDxDynamicMeshMgr::~CDxDynamicMeshMgr() {
#if AOA_VERSION >= AOA_2_9_2
  if (m_uGroup != 0u && m_cBlocks.Get()) m_cBlocks->RemoveGroup(m_uGroup);
#else
  if (m_uGroup != 0u && g_pcGfx != NULL)
    g_pcGfx->m_cQuadBlocks.RemoveGroup(m_uGroup);
#endif
}

// the picture of the dummy, or else of the mesh
static inline DWORD LoadTexture(const char* pcName) {
  return g_pcGfx->m_pcImageMgr->Load(pcName, false, false, false);
}
// the picture of a dummy or, if it has none, of a material
static inline DWORD LoadTexture(CGfxMat* pcMat, CGfxDummy* pcDummy) {
  DWORD dwTexture = 0u;
  if (pcDummy != NULL && !pcDummy->m_cImage.IsEmpty())
    dwTexture = LoadTexture(pcDummy->m_cImage.Str());
  else if (pcMat != NULL) {
    CGfxMatStage* pcStage = pcMat->FindStage(MATSTAGE_PICTURE);
    if (pcStage != NULL) dwTexture = LoadTexture(pcStage->m_cName.m_pcStr);
  }
  return dwTexture;
}

// the states of the dummy if there is one, else those of the mesh
static inline void FindStates(CGfxDummy* pcDummy, CGfxMesh* pcMesh,
                              const CMeshStates*& pcStageStates,
                              const CMeshStates*& pcStates) {
  if (pcDummy != NULL)
    pcStageStates = (const CMeshStates*)pcDummy->m_cStageStates.GetList();
  else
    pcStageStates = pcMesh->m_pcActiveRenderConfig->m_cStageStates.GetList();
  if (pcDummy != NULL)
    pcStates = (const CMeshStates*)&pcDummy->m_cStates;
  else
    pcStates = pcMesh->GetStates();
}

// FUNCTION: AOA_2_8_0 0x525D70
// ?Add@CDxDynamicMeshMgr@@QAEPAVCDxDynamicMesh@@PAVCGfxMesh@@PAVCGfxDummy@@@Z
CDxDynamicMesh* CDxDynamicMeshMgr::Add(CGfxMesh* pcGfxMesh,
                                       CGfxDummy* pcDummy) {
#line LINE_IN(633, 632, 632)
  AOA_ASSERT(pcGfxMesh);
  DWORD dwTexture =
      LoadTexture(&pcGfxMesh->m_pcActiveRenderConfig->m_cMat, pcDummy);
  CStr cName;
  cName.Format("ResDyn_%s", pcGfxMesh->m_cName.Str());
  CDxMesh* pcDxMesh = g_pcGfx->GetMeshMgr()->Add(cName, true);
  if (pcDxMesh->m_sUses.m_iCount == 1) {
    pcDxMesh->m_ePrimType = D3DPT_TRIANGLELIST;
    pcDxMesh->SetFVF(CGfxList::MakeFVF(false, true, true, false, 1));
    pcDxMesh->Build(pcGfxMesh, false);
    pcDxMesh->Show(false);
    if (pcDummy != NULL && pcDxMesh->HasDiffuse())
      pcDxMesh->SetAllColors(pcDummy->m_sColor);
  }
  const CMeshStates* pcStageStates;
  const CMeshStates* pcStates;
  FindStates(pcDummy, pcGfxMesh, pcStageStates, pcStates);
  CGfxList* pcList = pcDxMesh;
  const char* pcName = pcGfxMesh->m_cName.m_pcStr;
  CDxDynamicMesh* pcMesh =
      AddMesh(pcList, pcGfxMesh->m_cNode.GetMatrix(), pcName, dwTexture,
              pcStageStates, SDxFVFLook::ceTSSCount, pcStates);
  if (pcDummy != NULL) {
    pcMesh->m_iScale = pcDummy->m_dwScale;
    pcMesh->m_bMoved = true;
  }
  float fMinSize = pcGfxMesh->m_fMinSize;
  float fMaxSize = pcGfxMesh->m_fMaxSize;
  pcMesh->SetLODSizes(0u, fMinSize, fMaxSize);
  return pcMesh;
}

// FUNCTION: AOA_2_8_0 0x525F80
// ?Add@CDxDynamicMeshMgr@@QAEPAVCDxDynamicMesh@@PAVCGfxObj@@PAVCGfxDummy@@@Z
CDxDynamicMesh* CDxDynamicMeshMgr::Add(CGfxObj* pcGfxObj, CGfxDummy* pcDummy) {
#line LINE_IN(688, 687, 687)
  AOA_ASSERT(pcGfxObj);
  // the vertices to copy from, made only once for each object
  CStr cName;
  cName.Format("Dy%s", pcGfxObj->m_cName.Str());
  CDxObj* pcDxObj = g_pcGfx->GetObjMgr()->Find(cName);
  if (pcDxObj == NULL) {
    pcDxObj = g_pcGfx->GetObjMgr()->Add(cName);
    pcDxObj->Build(pcGfxObj, false,
                   CGfxList::MakeFVF(false, true, true, false, 1));
    pcGfxObj->Link(pcDxObj, CGfxItemBase::ceLinkDxMesh, true);
    pcDxObj->Link(pcGfxObj, CDxObj::ceLinkGfxObj, true);
    pcDxObj->Show(false);
  }
#line LINE_IN(709, 708, 708)
  AOA_ASSERT(pcDxObj->GetMeshCount());
  // its first mesh, with the texture and states of the dummy if there is one
  CDxMesh* pcDxMesh = pcDxObj->GetMesh(0);
  CGfxMesh* pcMesh =
      (CGfxMesh*)pcDxMesh->GetLinkByData(CGfxItemBase::ceLinkGfxItemBase);
#line LINE_IN(712, 711, 711)
  AOA_ASSERT(pcMesh);
  DWORD dwTexture =
      LoadTexture(&pcMesh->m_pcActiveRenderConfig->m_cMat, pcDummy);
  const CMeshStates* pcStageStates;
  const CMeshStates* pcStates;
  FindStates(pcDummy, pcMesh, pcStageStates, pcStates);
  CGfxList* pcList = pcDxMesh;
  const char* pcName = pcMesh->m_cName.m_pcStr;
  CDxDynamicMesh* pcNew =
      AddMesh(pcList, pcMesh->m_cNode.GetMatrix(), pcName, dwTexture,
              pcStageStates, SDxFVFLook::ceTSSCount, pcStates);
  float fMinSize = pcMesh->m_fMinSize;
  float fMaxSize = pcMesh->m_fMaxSize;
  pcNew->SetLODSizes(0u, fMinSize, fMaxSize);

  // the other meshes are the same object in other sizes
  for (int i = 1; i < pcDxObj->GetMeshCount(); i++) {
    pcDxMesh = pcDxObj->GetMesh(i);
    pcMesh =
        (CGfxMesh*)pcDxMesh->GetLinkByData(CGfxItemBase::ceLinkGfxItemBase);
#line LINE_IN(746, 745, 745)
    AOA_ASSERT(pcMesh);
    bool bShown = pcMesh->m_fMinSize <= DEFAULT_MIN_SIZE &&
                  pcMesh->m_fMaxSize >= FULL_RANGE_SIZE;
    unsigned int uLOD =
        pcNew->AddLOD(pcDxMesh, pcMesh->m_cNode.GetMatrix(), bShown);
    float fMinSize = pcMesh->m_fMinSize;
    float fMaxSize = pcMesh->m_fMaxSize;
    pcNew->SetLODSizes(uLOD, fMinSize, fMaxSize);
  }
  if (pcDummy != NULL) pcNew->SetColor(pcDummy->m_sColor.GetARGB());
  return pcNew;
}

// Makes a dynamic mesh from pcMesh and gives it a place among the meshes that
// are drawn with the same texture and states.
// FUNCTION: AOA_2_8_0 0x526410
// ?AddMesh@CDxDynamicMeshMgr@@QAEPAVCDxDynamicMesh@@PAVCGfxList@@PAVCMatrix@@PBDKPBV?$CVarArray@USMeshState@@@@I3@Z
CDxDynamicMesh* CDxDynamicMeshMgr::AddMesh(CGfxList* pcMesh, CMatrix* pcMatrix,
                                           const char* pcName, DWORD dwTexture,
                                           const CMeshStates* pcStageStates,
                                           unsigned int uStages,
                                           const CMeshStates* pcStates) {
  unsigned int uId;
  CDxDynamicMesh* pcNew = m_cMeshes.AddNew(&uId);
  pcNew->m_uId = uId;
  pcNew->m_dwTexture = dwTexture;
  CStr cName;
  if (pcName != NULL)
    cName.Format("ResDyn_%s", pcName);
  else
    cName.Format("ResDyn_%d", uId);
  pcNew->m_cName.Set(cName.m_pcStr);
  pcNew->AddLOD(pcMesh, pcMatrix, true);
#if AOA_VERSION >= AOA_2_9_2
  if (GetGroup() == 0u) m_uGroup = g_pcGfx->m_cQuadBlocks->AddGroup();
#else
  if (GetGroup() == 0u) m_uGroup = g_pcGfx->m_cQuadBlocks.AddGroup();
#endif

  SDxFVFLook sLook;
  sLook.m_bUnusedSwitch = true;
  sLook.m_dwFVF = pcMesh->GetContentFlags();
#if AOA_VERSION >= AOA_2_9_2
  sLook.m_dwTexture = pcNew->GetTexture();
#else
  sLook.m_dwTexture = pcNew->m_dwTexture;
#endif
  sLook.m_iGroup = GetGroup();
  for (unsigned int i = 0u; i < uStages; i++)
    (CMeshStates&)sLook.m_acStageStates[i] = pcStageStates[i];
  sLook.m_cStates = *pcStates;
  int iPlace = FindMeshState(sLook.m_cStates, D3DRENDERSTATE_ALPHABLENDENABLE);
  if (iPlace >= 0 && sLook.m_cStates[iPlace].m_dwValue == TRUE)
#if AOA_VERSION >= AOA_2_9_2
    pcNew->SetSorted(true);
#else
    pcNew->m_bSorted = true;
#endif
  pcNew->m_uBlock = VERTEX_LISTS->Add(sLook, 0, pcNew);
  return pcNew;
}

// FUNCTION: AOA_2_8_0 0x5266F0
// ??1SDxFVFLook@@QAE@XZ

// FUNCTION: AOA_2_8_0 0x526730
// ?Get@CDxDynamicMeshMgr@@QAEPAVCDxDynamicMesh@@I@Z
CDxDynamicMesh* CDxDynamicMeshMgr::Get(unsigned int uId) {
  return m_cMeshes.IsUsed(uId) ? m_cMeshes.m_cPtrList[uId] : NULL;
}

// Deletes the item of a slot and frees the slot: CIndexList::Delete with the
// place by reference. As a member of the list it would change four functions of
// other files, which depend on the number of declarations.
template <class T>
static inline void DeleteAt(CIndexList<T>& rcList, const unsigned int& uSlot) {
  if (rcList.IsUsed(uSlot)) {
    delete rcList.m_cPtrList[uSlot];
    rcList.m_cPtrList[uSlot] = NULL;
    rcList.PutFree(uSlot);
  }
}

// FUNCTION: AOA_2_8_0 0x526760
// ?Remove@CDxDynamicMeshMgr@@QAEXI@Z
void CDxDynamicMeshMgr::Remove(unsigned int uId) {
  if (m_cMeshes.IsUsed(uId)) {
#if AOA_VERSION < AOA_2_9_2
    CDxDynamicMesh* pcMesh = m_cMeshes.m_cPtrList[uId];
    if (pcMesh != NULL) g_pcGfx->m_cQuadBlocks.Remove(pcMesh->m_uBlock, pcMesh);
#endif
    DeleteAt(m_cMeshes, uId);
    m_bChanged = true;
  }
}

// FUNCTION: AOA_2_8_0 0x5268A0
// ?Update@CDxDynamicMeshMgr@@QAEXPAUSView@CDx7Api@@PAVCMatrix@@@Z
void CDxDynamicMeshMgr::Update(CDx7Api::SView* psView, CMatrix* pcMatrix) {
  m_dwTime = psView->m_dwTime;
  if (m_uGroup != 0u && pcMatrix != NULL)
    VERTEX_LISTS->SetGroupFrame(m_uGroup, pcMatrix);
  for (CDxDynamicMesh* pcMesh = m_cMeshes.GetFirst(); pcMesh != NULL;
       pcMesh = m_cMeshes.GetNext())
    pcMesh->Update(psView, pcMatrix);
  m_bChanged = false;
}

// TEMPLATE: AOA_2_8_0 0x526940
// ??1?$auto_ptr@VCUpdateUser@@@std@@QAE@XZ
// TEMPLATE: AOA_2_8_0 0x526A90
// ??1?$CVarArray@USLOD@CDxDynamicMesh@@@@QAE@XZ
// TEMPLATE: AOA_2_8_0 0x526AD0
// ?Remove@?$CVarArray@USLOD@CDxDynamicMesh@@@@QAEXJJ@Z
// TEMPLATE: AOA_2_8_0 0x526C40
// ?Add@?$CVarArray@USLOD@CDxDynamicMesh@@@@QAEIIPBUSLOD@CDxDynamicMesh@@@Z
// TEMPLATE: AOA_2_8_0 0x526E90
// ??1?$CIndexList@VCDxDynamicMesh@@@@QAE@XZ
// FUNCTION: AOA_2_8_0 0x526F20
// ??0SLOD@CDxDynamicMesh@@QAE@XZ
// FUNCTION: AOA_2_8_0 0x526F30
// ??1SLOD@CDxDynamicMesh@@QAE@XZ

// only in 2.9.2 at a place of their own
// TEMPLATE: AOA_2_9_2 0x578F40
// ?SkipFirst@?$CIndexList@VCDxDynamicMesh@@@@QAEX_N@Z

#if AOA_VERSION >= AOA_2_9_2
// here and not in the header, where one more name turns functions of other
// files
typedef char
    CDxDynamicMeshSizeCheck[sizeof(CDxDynamicMesh) == 0x1F4u &&
                                    sizeof(CDxDynamicMesh::SLOD) == 0x88u
                                ? 1
                                : -1];
#endif
