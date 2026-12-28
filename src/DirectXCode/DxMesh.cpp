#include "DxMesh.hpp"
#if AOA_VERSION >= AOA_2_9_2
#include <new>  // its operator delete can't throw
#endif
#include "Str.hpp"
#include "WinTypes.hpp"
#line 11 "D:\\dv\\aoa\\Src\\DirectXCode\\DxMesh.cpp"

#define DEFAULT_RHW 0.01f
// the lines of the normals: one 10th of the radius
#define NORMAL_LINE_PART 10.0f
#define MIN_NORMAL_LINE 10.0f  // and that much more
#define FACE_LINE_COLOR 0x11FFu
#define FACE_LINE_END_COLOR 0xFFFFFFu
#define VERTEX_LINE_COLOR 0xFF1100u
#define VERTEX_LINE_END_COLOR 0x303030u
#define TEXTURE_STAGES 3u
#define NAME_TEXT_LEN 128u
#define MESH_LIGHT_DIST 512.0f

// GLOBAL: AOA_2_8_0 0x5DE0C0
int CDxMeshMgr::s_iNextName = 1;

// FUNCTION: AOA_2_8_0 0x536450
// ??0CDxMesh@@QAE@XZ
CDxMesh::CDxMesh() : m_cFaceCenters(true) {
  m_pcMgr = NULL;
  m_pcMat = NULL;
  m_bGrown = false;
#if AOA_VERSION >= AOA_2_9_2
  ShowFaceLines(false);
  ShowVertexLines(false);
#else
  m_cFaceLines.Show(false);
  m_cVertexLines.Show(false);
#endif
  SetPos(true, false);
  m_bObjShown = true;
  m_bUseMatrix = true;
  m_bUseTextures = true;
  m_cBox.Reset();
}

// FUNCTION: AOA_2_8_0 0x5365A0
// ??1CDxMesh@@UAE@XZ
CDxMesh::~CDxMesh() {
#if AOA_VERSION >= AOA_2_9_2
  RemoveMaterial();
#else
  ReleaseMaterial();
  m_pcMat = NULL;
#endif
}

// FUNCTION: AOA_2_8_0 0x536790
// ?Clear@CDxMesh@@QAEXXZ
void CDxMesh::Clear() {
  m_cFaceLines.Clear(true);
  m_cVertexLines.Clear(true);
  CGfxList::Clear(true);
  m_cBox.Reset();
  UnlinkAll();
  ReleaseMaterial();
  m_pcMat = NULL;
}

#if AOA_VERSION >= AOA_2_9_2
// FUNCTION: AOA_2_9_2 0x56CB00
// ?RemoveMaterial@CDxMesh@@QAEXXZ
void CDxMesh::RemoveMaterial() {
  ReleaseMaterial();
  m_pcMat = NULL;
}
#endif

// FUNCTION: AOA_2_8_0 0x5368F0
// ?OnUnlink@CDxMesh@@UAEXKK_N@Z
void CDxMesh::OnUnlink(unsigned long dwOwnerId, unsigned long dwData,
                       bool bByPartner) {
  m_sUses.Release();
}

// FUNCTION: AOA_2_8_0 0x536910
// ?OnLink@CDxMesh@@UAEXKK_N@Z
void CDxMesh::OnLink(unsigned long dwOwnerId, unsigned long dwData,
                     bool bByPartner) {
  m_sUses.Add();
}

// FUNCTION: AOA_2_8_0 0x536920
// ?OnFrameAlloc@CDxMesh@@UAEXPAUCDxTex@@PAUSDxFrameUse@@@Z
void CDxMesh::OnFrameAlloc(CDxTex* pcFrame, SDxFrameUse* psUse) {
  float fWidth = (float)(int)pcFrame->m_pcSurface->m_dwSurfWidth;
  int iWidth = psUse->rcArea.GetWidth();
  float fHeight = (float)(int)pcFrame->m_pcSurface->m_dwSurfHeight;
  float fScaleU = iWidth / fWidth;
  int iHeight = psUse->rcArea.GetHeight();
  float fScaleV = iHeight / fHeight;
  float fU = psUse->rcArea.left;
  fU /= fWidth;
  float fV = psUse->rcArea.top;
  fV /= fHeight;
  CGfxMesh* pcBase = (CGfxMesh*)GetLinkByData(CGfxItemBase::ceLinkGfxItemBase);
  if (pcBase && !pcBase->m_bTiled) {
#if AOA_VERSION >= AOA_2_9_2
    float* pfUV =
        (float*)(m_cDataArray.GetList() + m_cTexCoordSets[0].m_uIndex);
#else
    float* pfUV = (float*)(m_cDataArray.GetList() + m_uTex1Index);
#endif
    unsigned int uStep = m_uStride - 2u;
    unsigned int i = 0u;
    while (i < pcBase->m_cVertices.GetCount()) {
      const SMeshUV& rsUV = pcBase->m_cVertices[i].m_asUV[0];
      i++;
      *pfUV++ = fScaleU * rsUV.u + fU;
      *pfUV++ = (1.0f - rsUV.v) * fScaleV + fV;
      pfUV += uStep;
    }
  }
}

// FUNCTION: AOA_2_8_0 0x536A30
// ??4CDxMesh@@QAEAAV0@ABV0@@Z
CDxMesh& CDxMesh::operator=(const CDxMesh& rcOther) {
  m_pcMgr = NULL;
  m_pcMat = NULL;
  m_cFaceLines = rcOther.m_cFaceLines;
  m_cVertexLines = rcOther.m_cVertexLines;
  m_bObjShown = rcOther.m_bObjShown;
  m_bUseMatrix = rcOther.m_bUseMatrix;
  m_bGrown = rcOther.m_bGrown;
  m_bUseTextures = rcOther.m_bUseTextures;
  m_cBox = rcOther.m_cBox;
  return *this;
}

// FUNCTION: AOA_2_8_0 0x536AE0
// ?SetMgr@CDxMesh@@QAEXPAVCDxMeshMgr@@@Z
void CDxMesh::SetMgr(CDxMeshMgr* pcMgr) {
  AOA_ASSERT(pcMgr);
  AOA_ASSERT(m_pcMgr == NULL);
  m_pcMgr = pcMgr;
}

// FUNCTION: AOA_2_8_0 0x536B50
// ?SetPlaceItem@CDxMesh@@QAEXPAVCGfxItemBase@@@Z
void CDxMesh::SetPlaceItem(CGfxItemBase* pcItem) {
  if (pcItem) {
    CLifeLinker* pcOld = GetLinkByData(CGfxItemBase::ceLinkPlaceItem);
    if (pcOld) Unlink(pcOld, true);
    Link(pcItem, CGfxItemBase::ceLinkPlaceItem, true);
  }
}

// FUNCTION: AOA_2_8_0 0x536D20
// ?ToD3DMatrix@CDxMesh@@SAXPAU_D3DMATRIX@@PBVCMatrix@@@Z
void CDxMesh::ToD3DMatrix(D3DMATRIX* psOut, const CMatrix* pcMatrix) {
  psOut->_11 = pcMatrix->m_vRight.x;
  psOut->_12 = pcMatrix->m_vRight.y;
  psOut->_13 = pcMatrix->m_vRight.z;
  psOut->_14 = pcMatrix->m_fUnusedRightW;
  psOut->_21 = pcMatrix->m_vUp.x;
  psOut->_22 = pcMatrix->m_vUp.y;
  psOut->_23 = pcMatrix->m_vUp.z;
  psOut->_24 = pcMatrix->m_fUnusedUpW;
  psOut->_31 = pcMatrix->m_vDir.x;
  psOut->_32 = pcMatrix->m_vDir.y;
  psOut->_33 = pcMatrix->m_vDir.z;
  psOut->_34 = pcMatrix->m_fUnusedDirW;
  psOut->_41 = pcMatrix->m_vPos.x;
  psOut->_42 = pcMatrix->m_vPos.y;
  psOut->_43 = pcMatrix->m_vPos.z;
  psOut->_44 = pcMatrix->m_fUnusedPosW;
}

// the three axes of a matrix (these four are expanded)
static inline void GetAxes(const CMatrix* pcMatrix, CVector& rvRight,
                           CVector& rvUp, CVector& rvDir) {
  rvRight.Set(pcMatrix->m_vRight.x, pcMatrix->m_vRight.y, pcMatrix->m_vRight.z);
  rvUp.Set(pcMatrix->m_vUp.x, pcMatrix->m_vUp.y, pcMatrix->m_vUp.z);
  rvDir.Set(pcMatrix->m_vDir.x, pcMatrix->m_vDir.y, pcMatrix->m_vDir.z);
}
// the place that a matrix holds
static inline void GetPosition(const CMatrix* pcMatrix, CVector& rvPos) {
  rvPos.x = pcMatrix->m_vPos.x;
  rvPos.y = pcMatrix->m_vPos.y;
  rvPos.z = pcMatrix->m_vPos.z;
}
// one axis by its parts, last part first
static inline float DotProduct(float fZ, float fY, float fX,
                               const CVector& rvB) {
  return fX * rvB.x + fY * rvB.y + fZ * rvB.z;
}
// puts a vector into a column of a matrix
static inline void SetColumn(D3DMATRIX* psOut, int iColumn,
                             const CVector& rvVec) {
  psOut->m[0][iColumn] = rvVec.x;
  psOut->m[1][iColumn] = rvVec.y;
  psOut->m[2][iColumn] = rvVec.z;
}

// FUNCTION: AOA_2_8_0 0x536D90
// ?ToD3DInverse@CDxMesh@@SAXPAU_D3DMATRIX@@PBVCMatrix@@@Z
void CDxMesh::ToD3DInverse(D3DMATRIX* psOut, const CMatrix* pcMatrix) {
#if AOA_VERSION >= AOA_2_9_2
  CVector vRight = (const CVector&)pcMatrix->m_vRight;
  CVector vUp = (const CVector&)pcMatrix->m_vUp;
  CVector vDir = (const CVector&)pcMatrix->m_vDir;
#else
  CVector vRight;
  CVector vUp;
  CVector vDir;
  GetAxes(pcMatrix, vRight, vUp, vDir);
#endif
  SetColumn(psOut, 0, vRight);
  psOut->_12 = vUp.x;
  psOut->_22 = vUp.y;
  psOut->_32 = vUp.z;
  psOut->_13 = vDir.x;
  psOut->_23 = vDir.y;
  psOut->_33 = vDir.z;
  CVector vPos;
  GetPosition(pcMatrix, vPos);
  psOut->_41 = -DotProduct(vRight.z, vRight.y, vRight.x, vPos);
  psOut->_42 = -DotProduct(vUp.z, vUp.y, vUp.x, vPos);
  psOut->_43 = -DotProduct(vDir.z, vDir.y, vDir.x, vPos);
}

// Copies vertices in the format of this mesh, behind the ones that are there or
// in place of them.
// FUNCTION: AOA_2_8_0 0x536E80
// ?AddVertices@CDxMesh@@QAEIAAV?$CVarArray@USMeshVertex@@@@_N1@Z
unsigned int CDxMesh::AddVertices(CVarArray<SMeshVertex>& rcVertexList,
                                  bool bFlipV, bool bReplace) {
#line 250
  AOA_ASSERT(rcVertexList.GetCount() > 0);
#line 252
  AOA_ASSERT(GetFlags());
  if (GetStride() == 0u) Rebuild();
  if (bReplace) m_cBox.Reset();
#line 262
  AOA_ASSERT(GetStride() > 0);
  int iFirst = (WORD)CGfxList::AddVertices(rcVertexList.GetCount(), !bReplace);
  // where each part of a vertex stands, if it has it
  float* pfPos = GetVertex(iFirst);
  float* pfNormal = GetNormal(iFirst);
  DWORD* pdwDiffuse = GetDiffuse(iFirst);
  DWORD* pdwSpecular = GetSpecular(iFirst);
  float* pfUV = GetUV(iFirst);
  unsigned int uStride = m_uStride;
  unsigned int uUVCount = m_uVertexUVCount;
  int iCount = rcVertexList.GetCount();
  DWORD dwFlags = m_uFlags;
  // copy them, and let the box around the mesh grow
  for (int i = 0; i < iCount; i++) {
    pfPos[0] = D3DVAL(rcVertexList[i].m_vPos.x);
    pfPos[1] = D3DVAL(rcVertexList[i].m_vPos.y);
    pfPos[2] = D3DVAL(rcVertexList[i].m_vPos.z);
    m_cBox.AddPoint(pfPos[0], pfPos[1], pfPos[2]);
    if (dwFlags & D3DFVF_XYZRHW) pfPos[POSITION_FLOATS] = DEFAULT_RHW;
    if (dwFlags & D3DFVF_NORMAL) {
      pfNormal[0] = D3DVAL(rcVertexList[i].m_vNormal.x);
      pfNormal[1] = D3DVAL(rcVertexList[i].m_vNormal.y);
      pfNormal[2] = D3DVAL(rcVertexList[i].m_vNormal.z);
    }
    if (dwFlags & D3DFVF_DIFFUSE)
      *pdwDiffuse = rcVertexList[i].m_sColor.GetARGB();
    if (dwFlags & D3DFVF_SPECULAR) *pdwSpecular = 0u;
    if (dwFlags & D3DFVF_TEXCOUNT_MASK) {
      for (unsigned int uTex = 0u; uTex < uUVCount; uTex++) {
        pfUV[uTex * 2u] = rcVertexList[i].m_asUV[uTex].u;
        if (bFlipV)
          pfUV[uTex * 2u + 1u] = 1.0f - rcVertexList[i].m_asUV[uTex].v;
        else
          pfUV[uTex * 2u + 1u] = rcVertexList[i].m_asUV[uTex].v;
      }
    }
    pfPos += uStride;
    pfNormal += uStride;
    pdwDiffuse += uStride;
    pdwSpecular += uStride;
    pfUV += uStride;
  }
  m_bGrown = true;
  return iFirst;
}

// FUNCTION: AOA_2_8_0 0x5371E0
// ?AddFaces@CDxMesh@@QAEIAAV?$CVarArray@USMeshFace@@@@G_N@Z
unsigned int CDxMesh::AddFaces(CVarArray<SMeshFace>& rcFaceList,
                               WORD wFirstVertex, bool bReplace) {
  unsigned int uFaces = rcFaceList.GetCount();
#line 361
  AOA_ASSERT(rcFaceList.GetCount() > 0);
  unsigned int uFirst = m_cIndices.GetCount();
  WORD* puiIndexData = AddIndices(uFaces * TRIANGLE_CORNERS, !bReplace);
#line 366
  AOA_ASSERT(puiIndexData);
  for (unsigned int i = 0u; i < uFaces; i++) {
    WORD* puiDest = &puiIndexData[i * TRIANGLE_CORNERS];
    puiDest[0] = rcFaceList[i].m_awVertex[0] + wFirstVertex;
    puiDest[1] = rcFaceList[i].m_awVertex[1] + wFirstVertex;
    puiDest[2] = rcFaceList[i].m_awVertex[2] + wFirstVertex;
  }
  return uFirst;
}

#if AOA_VERSION >= AOA_2_9_2
// FUNCTION: AOA_2_9_2 0x56D3B0
// ?ShowFaceLines@CDxMesh@@QAEX_N@Z
void CDxMesh::ShowFaceLines(bool bShow) {
  if (m_cFaceLines.GetVertexCount() == 0u && bShow) MakeFaceLines();
  m_cFaceLines.Show(bShow);
}

// FUNCTION: AOA_2_9_2 0x56D400
// ?ShowVertexLines@CDxMesh@@QAEX_N@Z
void CDxMesh::ShowVertexLines(bool bShow) {
  if (m_cVertexLines.GetVertexCount() == 0u && bShow) MakeVertexLines();
  m_cVertexLines.Show(bShow);
}
#endif

// Makes a line for the normal of each face, to look at a model.
// FUNCTION: AOA_2_8_0 0x5372B0
// ?MakeFaceLines@CDxMesh@@QAEXXZ
void CDxMesh::MakeFaceLines() {
  CGfxMesh* pcBase = (CGfxMesh*)GetLinkByData(CGfxItemBase::ceLinkGfxItemBase);
  if (pcBase) {
#line 410
    AOA_ASSERT(pcBase->IsMesh());
    m_cFaceLines.Empty();
    m_cFaceLines.m_ePrimType = D3DPT_LINELIST;
    m_cFaceLines.SetFVF(D3DFVF_XYZ | D3DFVF_DIFFUSE);
    m_cFaceLines.Rebuild();
    unsigned int uStride = m_cFaceLines.m_uStride;
    m_cFaceLines.AddVertices(pcBase->m_cPlanes.GetCount() * 2u, false);
    unsigned int uIndices = pcBase->m_cPlanes.GetCount() * 2u;
    WORD* puiIndexData = m_cFaceLines.AddIndices(uIndices, false);
#line 426
    AOA_ASSERT(puiIndexData);
    MakeFaceCenters();
    for (unsigned int i = 0u; i < uIndices; i++) puiIndexData[i] = (WORD)i;
    float fRadius = pcBase->m_cBox.m_fRadius;
    float fLength = (fRadius / NORMAL_LINE_PART);
    fLength += MIN_NORMAL_LINE;
    for (unsigned int uFace = 0u; uFace < pcBase->m_cPlanes.GetCount();
         uFace++) {
      CVector* pvCenter = &m_cFaceCenters[uFace];
      unsigned int uFirst = uFace << 1;
      float* pfPos = m_cFaceLines.GetVertex(uFirst);
      DWORD* pdwColor = m_cFaceLines.GetDiffuse(uFirst);
      *(CVector*)pfPos = *pvCenter;
      *pdwColor = FACE_LINE_COLOR;
      pfPos += uStride;
      pdwColor += uStride;
      *(CVector*)pfPos =
          pcBase->m_cPlanes[uFace].m_vNormal * fLength + *pvCenter;
      *pdwColor = FACE_LINE_END_COLOR;
    }
  }
}

// FUNCTION: AOA_2_8_0 0x537510
// ?MakeFaceCenters@CDxMesh@@QAEXXZ
void CDxMesh::MakeFaceCenters() {
  unsigned int uIndices = m_cIndices.GetCount();
  if (uIndices == 0u) return;
  m_cFaceCenters.SetSize(uIndices / TRIANGLE_CORNERS);
  WORD* pwIndex = m_cIndices.GetList();
  WORD* pwLast = pwIndex + m_cIndices.GetCount() - 1u;
  DWORD* pdwData = (DWORD*)m_cDataArray.GetList();
  unsigned int uStride = m_uStride;
  CVector* pvCenter = m_cFaceCenters.GetList();
  while (pwIndex <= pwLast) {
    *pvCenter = *(CVector*)(pdwData + *pwIndex++ * uStride);
    *pvCenter += *(CVector*)(pdwData + *pwIndex++ * uStride);
    *pvCenter += *(CVector*)(pdwData + *pwIndex++ * uStride);
    *pvCenter *= CENTER_PART;
    pvCenter++;
  }
}

// The same for the normal of each vertex.
// FUNCTION: AOA_2_8_0 0x537630
// ?MakeVertexLines@CDxMesh@@QAEXXZ
void CDxMesh::MakeVertexLines() {
  CGfxMesh* pcBase = (CGfxMesh*)GetLinkByData(CGfxItemBase::ceLinkGfxItemBase);
  if (pcBase) {
#line 526
    AOA_ASSERT(pcBase->IsMesh());
    m_cVertexLines.Empty();
    m_cVertexLines.m_ePrimType = D3DPT_LINELIST;
    m_cVertexLines.SetFVF(D3DFVF_XYZ | D3DFVF_DIFFUSE);
    m_cVertexLines.Rebuild();
    unsigned int uStride = m_cVertexLines.m_uStride;
    m_cVertexLines.AddVertices(pcBase->m_cVertices.GetCount() * 2u, false);
    unsigned int uIndices = pcBase->m_cVertices.GetCount() * 2u;
    WORD* puiIndexData = m_cVertexLines.AddIndices(uIndices, false);
#line 545
    AOA_ASSERT(puiIndexData);
    for (unsigned int i = 0u; i < uIndices; i++, puiIndexData++)
      *puiIndexData = (WORD)i;
    float fLength =
        pcBase->m_cBox.m_fRadius / NORMAL_LINE_PART + MIN_NORMAL_LINE;
    for (unsigned int uVertex = 0u; uVertex < pcBase->m_cVertices.GetCount();
         uVertex++) {
      unsigned int uFirst = uVertex << 1;
      float* pfPos = m_cVertexLines.GetVertex(uFirst);
      DWORD* pdwColor = m_cVertexLines.GetDiffuse(uFirst);
      CVector vPos = pcBase->m_cVertices[uVertex].m_vPos;
      *(CVector*)pfPos = vPos;
      *pdwColor = VERTEX_LINE_COLOR;
      pfPos += uStride;
      pdwColor += uStride;
      *(CVector*)pfPos =
          pcBase->m_cVertices[uVertex].m_vNormal * fLength + vPos;
      *pdwColor = VERTEX_LINE_END_COLOR;
    }
  }
}

// FUNCTION: AOA_2_8_0 0x537870
// ?SetMaterial@CDxMesh@@QAEXPAVCGfxMat@@@Z
void CDxMesh::SetMaterial(CGfxMat* pcMat) {
  ReleaseMaterial();
  m_pcMat = g_pcGfx->m_pcMatMgr->Add(pcMat->m_cName);
  m_pcMat->SetDiffuse(pcMat->m_sData.m_sDiffuse);
  m_pcMat->SetAmbient(pcMat->m_sData.m_sAmbient);
  m_pcMat->SetGlow(pcMat->m_sData.m_wGlow);
  pcMat->m_pcTarget = m_pcMat;
}

// FUNCTION: AOA_2_8_0 0x537920
// ?DrawPrimitive@CDxMesh@@QAEXPAVCGfxItemBase@@PAUIDirect3DDevice7@@K@Z
void CDxMesh::DrawPrimitive(CGfxItemBase* pcItem, IDirect3DDevice7* piDevice,
                            DWORD dwFlags) {
  D3DMATRIX sMatrix;
  CGfxItemBase* pcPlace =
      (CGfxItemBase*)GetLinkByData(CGfxItemBase::ceLinkPlaceItem);
  CGfxMesh* pcMesh;
  if (pcItem && pcItem->IsMesh())
    pcMesh = (CGfxMesh*)pcItem;
  else
    pcMesh = (CGfxMesh*)GetLinkByData(CGfxItemBase::ceLinkGfxItemBase);
  // the material, the textures and how they are combined
  if (m_pcMat) m_pcMat->Use(false);
  CDxStageStates* pcStates = &g_pcGfx->m_c3DSurface.m_cStageStates;
#if AOA_VERSION >= AOA_2_9_2
  if (pcMesh) {
    if (m_bUseTextures) {
#else
  if (pcMesh && m_bUseTextures) {
#endif
      Select(0u);
      for (unsigned int i = 0u; i < TEXTURE_STAGES; i++) {
        if (pcMesh->m_pcActiveRenderConfig->m_cStageStates[i].GetCount() ==
                0u &&
            !pcMesh->m_pcActiveRenderConfig->m_cMat.GetStage(i))
          pcStates->Set(i, D3DTSS_COLOROP, D3DTOP_DISABLE);
        else
          pcStates->SetAll(
              i, &pcMesh->m_pcActiveRenderConfig->m_cStageStates[i], true);
      }
      CGfxMatStage* pcStage =
          pcMesh->m_pcActiveRenderConfig->m_cMat.FindStage(MATSTAGE_BUMP);
      // the bumps are weaker on a small object
      if (pcStage && pcStage->m_sBump.m_bBySize) {
        CGfxItemBase* pcParent =
            (CGfxItemBase*)pcMesh->GetLinkByData(ceLinkItemParent);
        if (pcParent) {
          float fSize = pcParent->m_fSize;
          if (fSize < pcStage->m_sBump.m_fMinSize)
            fSize = pcStage->m_sBump.m_fMinSize;
          float fScale = 1.0f - pcStage->m_sBump.m_fMinSize / fSize;
          int iStage = pcStage->m_uIndex;
          float f00 = fScale * pcStage->m_sBump.m_f00;
          float f01 = fScale * pcStage->m_sBump.m_f01;
          float f10 = fScale * pcStage->m_sBump.m_f10;
          float f11 = fScale * pcStage->m_sBump.m_f11;
          pcStates->Set(iStage, D3DTSS_BUMPENVMAT00, *(DWORD*)&f00);
          pcStates->Set(iStage, D3DTSS_BUMPENVMAT01, *(DWORD*)&f01);
          pcStates->Set(iStage, D3DTSS_BUMPENVMAT10, *(DWORD*)&f10);
          pcStates->Set(iStage, D3DTSS_BUMPENVMAT11, *(DWORD*)&f11);
        }
      }
#if AOA_VERSION >= AOA_2_9_2
    }
    if (pcMesh->GetStates()->GetCount() != 0u) {
      CDxRenderStates* pcRender = &g_pcGfx->m_c3DSurface.m_cRenderStates;
      pcRender->SetAll(pcMesh->GetStates(), true);
    }
#endif
  }
  // without an item: at each place where the mesh is used
  if (pcItem == NULL && pcMesh) {
    int iLinks = m_cLinks.GetCount();
    for (int i = 0; i < iLinks; i++) {
      CGfxItemBase* pcLink = (CGfxItemBase*)m_cLinks[i].m_pcLink;
      unsigned long dwData = pcLink->GetLinkData(this);
      if (pcLink && dwData == CGfxItemBase::ceLinkDxMesh) {
        ToD3DMatrix(&sMatrix, pcLink->GetWorldMatrix());
        piDevice->SetTransform(D3DTRANSFORMSTATE_WORLD, &sMatrix);
        if (m_bShown && GetVertexCount() != 0u) Draw(piDevice, dwFlags);
        if (m_cFaceLines.m_bShown && m_cFaceLines.GetVertexCount() != 0u)
          m_cFaceLines.Draw(piDevice, 0u);
        if (m_cVertexLines.m_bShown && m_cVertexLines.GetVertexCount() != 0u)
          m_cVertexLines.Draw(piDevice, 0u);
      } else
        g_cLog.Printf(
            "WARNING (CDxMesh::DrawPrimitive) Mesh(%s) LinkType is not valid "
            "(%d)",
            CGfxNamed::m_cName.Str(), dwData);
    }
  } else {
    // at the place of the item
    if (pcPlace == NULL) pcPlace = pcMesh;
    if (m_bUseMatrix && pcPlace) {
      ToD3DMatrix(&sMatrix, pcPlace->GetWorldMatrix());
      piDevice->SetTransform(D3DTRANSFORMSTATE_WORLD, &sMatrix);
    }
    if (m_bShown && GetVertexCount() != 0u) Draw(piDevice, dwFlags);
    if (m_cFaceLines.m_bShown || m_cVertexLines.m_bShown)
      g_pcGfx->m_c3DSurface.m_cRenderStates.Set(D3DRENDERSTATE_LIGHTING, FALSE);
    if (m_cFaceLines.m_bShown && m_cFaceLines.GetVertexCount() != 0u)
      m_cFaceLines.Draw(piDevice, 0u);
    if (m_cVertexLines.m_bShown && m_cVertexLines.GetVertexCount() != 0u)
      m_cVertexLines.Draw(piDevice, 0u);
  }
}

// FUNCTION: AOA_2_8_0 0x537D50
// ?SetGfxItem@CDxMesh@@QAEXPAVCGfxItemBase@@@Z
void CDxMesh::SetGfxItem(CGfxItemBase* pcItem) {
  Link(pcItem, CGfxItemBase::ceLinkGfxItemBase, true);
  pcItem->SetLinkData(this, CGfxItemBase::ceLinkDxMesh);
}

// FUNCTION: AOA_2_8_0 0x537E50
// ?Build@CDxMesh@@QAEXPAVCGfxMesh@@_N@Z
void CDxMesh::Build(CGfxMesh* pcMesh, bool bSetFormat) {
  // clang-format off: the text is compiled
#line 760
  AOA_ASSERT(GetLinkByData( CGfxItemBase::ceLinkGfxItemBase ) == NULL);
  // clang-format on
  m_ePrimType = D3DPT_TRIANGLELIST;
  if (bSetFormat) {
    SetPos(true, false);
    SetNormal(true);
    if (pcMesh->m_bDiffuse) SetDiffuse(true);
    unsigned int uTexCount = pcMesh->m_uTexCount;
    if (uTexCount > 0u) {
      if (pcMesh->HasConfig(CGfxMesh::ceBumpMapped)) {
        if (g_cDxSettings.m_bBumpMapping) {
          uTexCount = 2u;
          pcMesh->SetConfig("BumpMapped", false);
        } else
          pcMesh->SetConfig("SimpleTextured", false);
      }
      SetTexCount(uTexCount);
    }
  }
  AddVertices(pcMesh->m_cVertices, true, true);
  AddFaces(pcMesh->m_cFaces, 0u, true);
  if (m_cFaceLines.m_bShown) MakeFaceLines();
  if (m_cVertexLines.m_bShown) MakeVertexLines();
  D3DDEVICEDESC7* psDevice = g_pcGfx->m_sDeviceEnum.GetCurrent();
  for (unsigned int uStage = 0u; uStage < TEXTURE_STAGES; uStage++) {
    CMeshStates& rcStates =
        pcMesh->m_pcActiveRenderConfig->m_cStageStates[uStage];
    int iState = FindMeshState(rcStates, D3DTSS_COLOROP);
    if (iState >= 0) {
      if (rcStates[iState].m_dwValue == D3DTOP_ADDSIGNED &&
          0u == (psDevice->dwTextureOpCaps & D3DTEXOPCAPS_ADDSIGNED)) {
        g_cLog.Printf(
            "Status: Replacing unsupported texture state with safe value.");
        SetMeshState(rcStates, rcStates[iState].m_dwType, D3DTOP_MODULATE);
      }
      if (rcStates[iState].m_dwValue == D3DTOP_ADD &&
          0u == (psDevice->dwTextureOpCaps & D3DTEXOPCAPS_ADD)) {
        g_cLog.Printf(
            "Status: Replacing unsupported texture state with safe value.");
        SetMeshState(rcStates, rcStates[iState].m_dwType, D3DTOP_MODULATE);
      }
    }
  }
}

// FUNCTION: AOA_2_8_0 0x5380E0
// ?BuildEdges@CDxMesh@@QAEXPAVCGfxMesh@@_N@Z
void CDxMesh::BuildEdges(CGfxMesh* pcMesh, bool bSetFormat) {
  // clang-format off: the text is compiled
#line 840
  AOA_ASSERT(GetLinkByData( CGfxItemBase::ceLinkGfxItemBase ) == NULL);
  // clang-format on
  m_ePrimType = D3DPT_LINELIST;
  if (bSetFormat) {
    SetFVF(0u);
    SetPos(true, false);
    SetNormal(true);
    if (pcMesh->m_bDiffuse) SetDiffuse(true);
    if (pcMesh->m_uTexCount > 0u)
      SetTexCount(pcMesh->m_uTexCount);
    else
      ClearTex();
  }
  AddVertices(pcMesh->m_cVertices, true, true);
  CVarArray<SMeshFace>& rcFaces = pcMesh->m_cFaces;
  for (unsigned int i = 0u; i < rcFaces.GetCount(); i++) {
    AddFaceEdges(rcFaces[i]);
  }
}

// a dot product, y first
static inline float DotFromY(const CVector* pvA, const CVector& rvB) {
  float fDot = pvA->y * rvB.y;
  fDot = fDot + pvA->z * rvB.z;
  fDot = fDot + pvA->x * rvB.x;
  return fDot;
}

// FUNCTION: AOA_2_8_0 0x538230
// ?SetFacingEdges@CDxMesh@@QAEXABVCVector@@@Z
void CDxMesh::SetFacingEdges(const CVector& rvDir) {
  CGfxMesh* pcBase = (CGfxMesh*)GetLinkByData(CGfxItemBase::ceLinkGfxItemBase);
  if (pcBase) {
    CVarArray<SMeshPlane>& rcPlanes = pcBase->m_cPlanes;
    m_cIndices.Empty();
    m_ePrimType = D3DPT_LINELIST;
    for (unsigned int i = 0u; i < pcBase->m_cFaces.GetCount(); i++) {
      SMeshFace& rsFace = pcBase->m_cFaces[i];
      if (DotFromY(&rvDir, rcPlanes[i].m_vNormal) < 0.0f) AddFaceEdges(rsFace);
    }
  }
}

// FUNCTION: AOA_2_8_0 0x538380
// ?ProjectTexture@CDxMesh@@QAEXIABVCVector@@0PBV2@@Z
void CDxMesh::ProjectTexture(unsigned int uStage, const CVector& rvCenter,
                             const CVector& rvDir, const CVector* pvUp) {
  if (uStage < m_uVertexUVCount) {
#if AOA_VERSION >= AOA_2_9_2
    CVarArray<float>& rcData = m_cDataArray;
#else
    CVarArray<DWORD>& rcData = m_cDataArray;
#endif
    CVector vRight;
    CVector vUp;
    if (pvUp == NULL) {
      vRight = CVector(0.0f, 1.0f, 0.0f);
      vRight.CrossWith(rvDir);
      vRight.NormalizeLen();
      vUp = rvDir;
      vUp.CrossWith(vRight);
      vUp.NormalizeLen();
    } else {
      vUp = rvDir;
      vUp.CrossWith(*pvUp);
      vUp.NormalizeLen();
      vRight = vUp;
      vRight.CrossWith(rvDir);
      vRight.NormalizeLen();
    }
    CGfxMesh* pcBase =
        (CGfxMesh*)GetLinkByData(CGfxItemBase::ceLinkGfxItemBase);
    float fSize = pcBase->GetRadius() * 2;
#if AOA_VERSION >= AOA_2_9_2
    float* pfUV = (float*)&m_cDataArray[m_cTexCoordSets[uStage].m_uIndex];
#else
    float* pfUV = (float*)&m_cDataArray[m_uTex1Index + uStage * 2u];
#endif
    DWORD* pdwPos = (DWORD*)&rcData[0u];
    unsigned int uStride = m_uStride;
    for (unsigned int i = 0u; i < GetVertexCount(); i++) {
      CVector* pvPos = (CVector*)pdwPos;
      CVector vPos;
      vPos.SetDiff(*pvPos, rvCenter);
      float fU = vPos.Dot(vRight);
      float fV = vPos.Dot(vUp) / fSize + 0.5f;
      pfUV[0] = fU / fSize + 0.5f;
      pfUV[1] = fV;
      pdwPos += uStride;
      pfUV += uStride;
    }
  }
}

// FUNCTION: AOA_2_8_0 0x5386A0
// ?Dot@CVector@@QBEMABV1@@Z

// FUNCTION: AOA_2_8_0 0x5386C0
// ??0CDxMeshMgr@@QAE@XZ
CDxMeshMgr::CDxMeshMgr() { m_pcCurrent = NULL; }

CDxMeshMgr::~CDxMeshMgr() {}

// FUNCTION: AOA_2_8_0 0x5386E0
// ?Add@CDxMeshMgr@@QAEPAVCDxMesh@@XZ
CDxMesh* CDxMeshMgr::Add() {
  CStr cName(NAME_TEXT_LEN);
  cName.Format("Mesh%d", s_iNextName);
  return Add(cName, false);
}

// FUNCTION: AOA_2_8_0 0x5387F0
// FUNCTION: AOA_2_9_2 0x56E760
// ?Add@CDxMeshMgr@@QAEPAVCDxMesh@@ABVCStr@@_N@Z
CDxMesh* CDxMeshMgr::Add(const CStr& rcName, bool bShare) {
#if AOA_VERSION >= AOA_2_9_2
  if (bShare) {
    CDxMeshNode* pcNode = FindName(rcName);
    if (pcNode) {
      CDxMesh* pcMesh = pcNode->m_pcItem;
      pcMesh->m_sUses.Add();
      return pcMesh;
    }
  }
  CDxMeshNode* pcNode = AddNode();
  CDxMesh* pcMesh = pcNode->m_pcItem;
  pcMesh->SetName(rcName);
  pcMesh->SetMgr(this);
  return pcMesh;
#else
  CDxMeshNode* pcNode = bShare ? FindName(rcName) : NULL;
  CDxMesh* pcMesh;
  if (pcNode) {
    pcMesh = pcNode->m_pcItem;
    pcMesh->m_sUses.Add();
  } else {
    pcMesh = AddNode()->m_pcItem;
    pcMesh->SetName(rcName);
    pcMesh->SetMgr(this);
  }
  return pcMesh;
#endif
}

#if AOA_VERSION >= AOA_2_9_2
// FUNCTION: AOA_2_9_2 0x56E7C0
// ?FindName@CDxMeshMgr@@QAEPAV?$CLinkIDNode@VCDxMesh@@I@@ABVCStr@@@Z
CDxMeshNode* CDxMeshMgr::FindName(const CStr& rcName) {
  if (m_pcCurrent && m_pcCurrent->m_pcItem->GetName() == rcName)
    return m_pcCurrent;
  for (CDxMeshNode* pcNode = m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext) {
    if (pcNode->m_pcItem->GetName() == rcName) {
      m_pcCurrent = pcNode;
      break;
    }
  }
  return pcNode;
}
#endif

// FUNCTION: AOA_2_8_0 0x538980
// ?Remove@CDxMeshMgr@@QAEXPAVCDxMesh@@PAVCLifeLinker@@@Z
void CDxMeshMgr::Remove(CDxMesh* pcDxMesh, CLifeLinker* pcUser) {
#line 1137
  AOA_ASSERT(pcDxMesh->m_pcMgr == this);
  for (CDxMeshNode* pcNode = m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext) {
    if (pcNode->m_pcItem == pcDxMesh) break;
  }
  if (pcNode) {
    if (pcNode == m_pcCurrent) m_pcCurrent = NULL;
    if (pcUser && pcDxMesh->m_cLinks.m_uCount) pcUser->Unlink(pcDxMesh, true);
    pcDxMesh->m_sUses.Release();
    if (pcDxMesh->m_sUses.m_iCount <= 0) pcNode->DeleteNode();
  }
}

// FUNCTION: AOA_2_8_0 0x538AB0
// ?ProjectBumpTextures@CDxMeshMgr@@QAEXPBVCVector@@V2@0@Z
void CDxMeshMgr::ProjectBumpTextures(const CVector* pvEye, CVector vLight,
                                     const CVector* pvUp) {
  for (CDxMeshNode* pcNode = m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext) {
    CDxMesh* pcMesh = pcNode->m_pcItem;
    CGfxList* pcList = pcMesh;
    if (pcList->m_uVertexUVCount > 1u) {
      CGfxMesh* pcGfx =
          (CGfxMesh*)pcMesh->GetLinkByData(CGfxItemBase::ceLinkGfxItemBase);
      if (pcGfx && stricmp(pcGfx->GetActiveConfigName(), "BumpMapped") == 0) {
        CGfxItemBase* pcParent =
            (CGfxItemBase*)pcGfx->GetLinkByData(ceLinkItemParent);
        if (pcGfx->IsDrawn() && (!pcParent || pcParent->m_bInView)) {
          CVector vEye;
          vEye = *pvEye - *(CVector*)pcGfx->GetWorldPos();
          pcGfx->ToLocalDir(&vEye.x, &vEye.y, &vEye.z);
          pcGfx->ToLocalDir(&vLight.x, &vLight.y, &vLight.z);
          float fLen = vEye.GetLen();
          vLight *= MESH_LIGHT_DIST;
          vLight -= vEye;
          vLight.NormalizeLen();
          vEye = -vLight * fLen;
          pcMesh->ProjectTexture(1u, vEye, vLight, pvUp);
        }
      }
    }
  }
}

// the node before pcNode
static inline CDxMeshNode* GetPrev(CDxMeshNode* pcNode) {
  return pcNode->m_pcPrev;
}

// FUNCTION: AOA_2_8_0 0x538D20
// ?SortByTexture@CDxMeshMgr@@QAEXXZ
void CDxMeshMgr::SortByTexture() {
  CDxMeshNode* pcNode = m_pcFirstNode;
  while (pcNode) {
    CDxMesh* pcMesh = pcNode->m_pcItem;
    CDxTex* psFrame = pcMesh->GetFrame(0u);
    CDxMeshNode* pcBefore = pcNode->m_pcPrev;
    CDxMeshNode* pcThis = pcNode;
    pcNode = pcNode->m_pcNext;
    if (psFrame) {
      // the one just before already stands right
      CDxMeshNode* pcStart = pcBefore ? GetPrev(pcBefore) : NULL;
      for (CDxMeshNode* pcPrev = pcStart; pcPrev; pcPrev = pcPrev->m_pcPrev) {
        CDxMesh* pcOther = pcPrev->m_pcItem;
        if (pcOther->GetFrame(0u) == psFrame) {
          pcThis->MoveAfter(pcPrev);
          break;
        }
      }
    }
  }
}

// FUNCTION: AOA_2_8_0 0x538EF0
// ?Draw@CDxMeshMgr@@QAEXPAUIDirect3DDevice7@@@Z
void CDxMeshMgr::Draw(IDirect3DDevice7* piDevice) {
  CDxRenderStates* pcStates = &g_pcGfx->m_c3DSurface.m_cRenderStates;
  for (CDxMeshNode* pcNode = m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext) {
    CDxMesh* pcMesh = pcNode->m_pcItem;
    if (pcMesh->m_bObjShown && pcMesh->m_bShown) {
      for (unsigned int i = 0u; i < pcMesh->m_cLinks.m_uCount; i++) {
        CGfxMesh* pcGfx = (CGfxMesh*)pcMesh->m_cLinks[i].m_pcLink;
        if (pcGfx->IsDrawn()) {
          if (pcGfx->m_eType == CGfxItemBase::ceTypeMesh)
            pcStates->SetAll(pcGfx->GetStates(), true);
          pcMesh->DrawPrimitive(pcGfx, piDevice, 0u);
        }
      }
    }
  }
}

// TEMPLATE: AOA_2_8_0 0x538F80
// ?AddNode@?$CLinkIDList@VCDxMesh@@I@@QAEPAV?$CLinkIDNode@VCDxMesh@@I@@XZ
// SYNTHETIC: AOA_2_8_0 0x5390E0
// ??_G?$CLinkIDNode@VCDxMesh@@I@@UAEPAXI@Z
// VTABLE: AOA_2_8_0 0x59F44C
// class CLinkIDNode<CDxMesh, unsigned int>
// TEMPLATE: AOA_2_8_0 0x539210
// ??0?$CLinkIDNode@VCDxMesh@@I@@QAE@PAV?$CLinkIDList@VCDxMesh@@I@@@Z

// emitted here from headers
// SYNTHETIC: AOA_2_8_0 0x539330
// SYNTHETIC: AOA_2_9_2 0x56EEA0
// ??_ECDxMesh@@WCA@AEPAXI@Z

#if AOA_VERSION >= AOA_2_9_2
// here and not in the header, where one more name turns functions of other
// files
typedef char CDxMeshSizeCheck
    [sizeof(CDxMesh) == 0x248u && sizeof(CDxMeshMgr) == 0x14u ? 1 : -1];
#endif
