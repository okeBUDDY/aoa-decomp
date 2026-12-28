// Pictures that turn towards the camera, and all of them that belong to one
// object (original: D:\dv\aoa\src\DirectXCode\DxPoster.cpp; its first assert
// stands in line 382, so CDxQuad's 350 lines are from this file too).
#include "DxPoster.hpp"
#if AOA_VERSION >= AOA_2_9_2
#include <new>  // its operator delete can't throw
#endif
#include <d3d.h>
#include <math.h>
#include "AoAAssert.hpp"
#include "GfxDummy.hpp"
#include "Str.hpp"
#include "WinTypes.hpp"

// a pyramid: four corners and a tip
#define PYRAMID_VERTICES 5u
#define PYRAMID_INDICES 12u
#define PYRAMID_HEIGHT 25.0f
#define NO_MAX_SIZE 9999999.0f
#define DEFAULT_QUAD_SIZE 10.0f
#define MIN_VIEW_DIST 0.001f
#define MAX_POINT_SIZE 10.0f  // pixels; up to this it counts as a point
#define PYRAMID_TOP 4u        // the last of them
// more than 60 degrees beside the view is not drawn
#define LEAST_VIEW_COS 0.5f

// FUNCTION: AOA_2_8_0 0x53CE70
// ??0CDxQuad@@QAE@XZ
CDxQuad::CDxQuad() : m_cPlace(true) {
  m_uId = 0u;
  m_dwUnused = 0u;
  m_bShown = true;
#if AOA_VERSION < AOA_2_9_2
  m_uBlock = 0u;
#endif
  SetSpin(0.0f);
  m_fAngle = 0.0f;
  SetSizeRange(-1.0f, NO_MAX_SIZE);
  m_eShape = ceRectangle;
  m_bStands = false;
  m_bTurns = true;
  m_bUpright = false;
  m_bVisible = false;
  SetSize(DEFAULT_QUAD_SIZE, DEFAULT_QUAD_SIZE);
  SetPos(0.0f, 0.0f, 0.0f);
  m_vRight.Set(-1.0f, 0.0f, 0.0f);
  m_vUp.Set(0.0f, 0.0f, 1.0f);
  m_sMinUV.u = 0.0f;
  m_sMinUV.v = 0.0f;
  m_sMaxUV.u = 1.0f;
  m_sMaxUV.v = 1.0f;
  m_fDist = -1.0f;
  m_bPart = false;
  m_sColor.Set(COLOR_MAX, COLOR_MAX, COLOR_MAX, COLOR_MAX);
}

// SYNTHETIC: AOA_2_8_0 0x53CF70
// ??_GCDxQuad@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x53CF90
// ??1CDxQuad@@UAE@XZ
CDxQuad::~CDxQuad() {
#if AOA_VERSION < AOA_2_9_2
#if AOA_VERSION >= AOA_2_8_2
  if (g_pcGfx)
#else
  if (m_uBlock && g_pcGfx)
#endif
    g_pcGfx->m_cQuadBlocks.Remove(m_uBlock, this);
#endif
}

// FUNCTION: AOA_2_8_0 0x53D010
// ?SetAxes@CDxQuad@@QAEXABVCVector@@0@Z
void CDxQuad::SetAxes(const CVector& rvRight, const CVector& rvUp) {
  m_vRight = rvRight;
  m_vUp = rvUp;
}

// FUNCTION: AOA_2_8_0 0x53D050
// ?SetUV@CDxQuad@@QAEXABUSFVFUV@@0@Z
void CDxQuad::SetUV(const SFVFUV& rsMin, const SFVFUV& rsMax) {
  SetPart(rsMin, rsMax);
}

// sets the axis that points up
static inline void SetUp(CMatrix& rcMatrix, const D3DVECTOR& rvUp) {
  rcMatrix.m_vUp = rvUp;
}
// sets the axis that points ahead
static inline void SetDir(CMatrix& rcMatrix, const D3DVECTOR& rvDir) {
  rcMatrix.m_vDir = rvDir;
}
// the cross product: a vector at right angles to both
static inline void SetCross(CVector& rvOut, const D3DVECTOR& rvA,
                            const D3DVECTOR& rvB) {
  rvOut.x = rvA.y * rvB.z - rvA.z * rvB.y;
  rvOut.y = rvA.z * rvB.x - rvA.x * rvB.z;
  rvOut.z = rvA.x * rvB.y - rvA.y * rvB.x;
}
// the same as CFrame::TransformPos, with the sums worked out first
static inline void PlacePoint(CFrame* pcFrame, CVector* pvVec) {
  float fZ = (pcFrame->m_vRight.z * pvVec->x) + (pcFrame->m_vUp.z * pvVec->y) +
             (pcFrame->m_vDir.z * pvVec->z);
  float fY = (pcFrame->m_vRight.y * pvVec->x) + (pcFrame->m_vUp.y * pvVec->y) +
             (pcFrame->m_vDir.y * pvVec->z);
  float fX = (pcFrame->m_vRight.x * pvVec->x) + (pcFrame->m_vUp.x * pvVec->y) +
             (pcFrame->m_vDir.x * pvVec->z);
  pvVec->x = fX;
  pvVec->y = fY;
  pvVec->z = fZ;
  pvVec->x += pcFrame->m_vPos.x;
  pvVec->y += pcFrame->m_vPos.y;
  pvVec->z += pcFrame->m_vPos.z;
}

// make an axis one long, like CVector::NormalizeLen
static inline void NormalizeRight(CVector& rvAxis) {
  float fLen = (float)(sqrt((rvAxis.GetLengthSq())));
  rvAxis.DivideBy(fLen);
}
// makes a vector one long
static inline void NormalizeDir(CVector& rvAxis) {
  float fLen = rvAxis.GetLenRoot();
  rvAxis.x /= fLen;
  rvAxis.y /= fLen;
  rvAxis.z /= fLen;
}

// FUNCTION: AOA_2_8_0 0x53D0C0
// ?Update@CDxQuad@@QAE_NPAUSView@CDx7Api@@PAVCFrame@@@Z
bool CDxQuad::Update(CDx7Api::SView* psView, CFrame* pcFrame) {
  CVector vPos = m_vPos;
  if (pcFrame) PlacePoint(pcFrame, &vPos);
  m_cPlace.PutPos(vPos);

  // not when it is right at the camera
  m_vToQuad.SetDiff(vPos, psView->GetPos());
  m_fDist = m_vToQuad.GetLenRoot();
#if AOA_VERSION >= AOA_2_9_2
  if (m_fDist < MIN_VIEW_DIST) {
#else
  float fDist = m_fDist;
  if (fDist < MIN_VIEW_DIST) {
#endif
    m_bVisible = false;
    return false;
  }
  m_vToQuad.DivideBy(m_fDist);
#if AOA_VERSION >= AOA_2_9_2
  const CVector& rvDir = psView->GetDirAxis();
  const CVector& rvRight = psView->GetRightAxis();
#else
  const D3DVECTOR& rvRight = psView->m_cFrame.m_vRight;
#endif

  // it stays within its smallest and largest size on the screen
  m_fDrawnWidth = m_sSize.m_fWidth;
  m_fDrawnHeight = m_sSize.m_fHeight;
  float fSize = m_sSize.m_fWidth > m_sSize.m_fHeight ? m_sSize.m_fWidth
                                                     : m_sSize.m_fHeight;
  float fScreenSize = fSize * psView->m_fViewDist / m_fDist;
  if (fScreenSize < m_fMinSize) {
    m_fDrawnWidth =
        m_sSize.m_fWidth * m_fMinSize / fSize * m_fDist / psView->m_fViewDist;
    m_fDrawnHeight =
        m_sSize.m_fHeight * m_fMinSize / fSize * m_fDist / psView->m_fViewDist;
    fSize = m_fMinSize;
  } else if (fScreenSize > m_fMaxSize) {
    m_fDrawnWidth =
        m_sSize.m_fWidth * m_fMaxSize / fSize * m_fDist / psView->m_fViewDist;
    m_fDrawnHeight =
        m_sSize.m_fHeight * m_fMaxSize / fSize * m_fDist / psView->m_fViewDist;
    fSize = m_fMaxSize;
  }

  // is it in sight?
  if (!(fSize > MAX_POINT_SIZE && m_bPart)) {
#if AOA_VERSION >= AOA_2_9_2
    float fCos = rvDir.Dot(m_vToQuad);
#else
    float fCos =
        m_vToQuad.Dot(psView->m_cFrame.m_vDir.x, psView->m_cFrame.m_vDir.y,
                      psView->m_cFrame.m_vDir.z);
#endif
    if (fCos <= LEAST_VIEW_COS) {
      m_bVisible = false;
      return false;
    }
    if (fScreenSize > MAX_POINT_SIZE) {
      float fHalfAngle = asinf(fSize * 0.5f / m_fDist);
      fCos = cosf((float)acos(fCos) - fHalfAngle);
    }
    if (fCos != 0.0f && fCos < psView->m_fMinCos) {
      m_bVisible = false;
      return false;
    }
  }

  // which way it faces: upright on the screen, turned to the camera, or fixed
  if (m_bUpright) {
    m_vUp.Cross(m_vToQuad, rvRight);
    m_vUp.NormalizeLen();
  }
  if (m_bTurns) {
    SetCross(m_vRight, m_vUp, m_vToQuad);
    NormalizeRight(m_vRight);
  }
  m_vDir.Cross(m_vRight, m_vUp);
  NormalizeDir(m_vDir);
  m_cPlace.m_vRight = m_vRight;
  SetUp(m_cPlace, m_vUp);
  SetDir(m_cPlace, m_vDir);
#if AOA_VERSION >= AOA_2_9_2
  if (!m_bTurns && pcFrame) {
#else
  if (!m_bTurns) {
#endif
    m_cPlace.SetFrame(pcFrame);
  }
  // it turns around its middle
  if (m_fSpin != 0.0f) {
    m_cPlace.RotateDir(m_fAngle);
    m_fAngle += m_fSpin * (psView->m_dwElapsed / MS_PER_SECOND_F);
    if (m_fAngle >= MATRIX_PI * 2) m_fAngle -= MATRIX_PI * 2;
  }
  m_bVisible = true;
  return true;
}

// FUNCTION: AOA_2_8_0 0x53D690
// ?TurnAxis@CFrame@@QAEXAAU_D3DVECTOR@@@Z
// FUNCTION: AOA_2_8_0 0x53D6E0
// ?Fill@CDxQuad@@UAE_NPAVCGfxList@@GGGPAG1@Z
bool CDxQuad::Fill(CGfxList* pcList, WORD wFirstVertex, WORD wFirstIndex,
                   WORD wBase, WORD* pwVertices, WORD* pwIndices) {
  if (!IsDrawn()) {
    *pwVertices = 0u;
    *pwIndices = 0u;
    return true;
  }

  // from its middle, or from the middle of its lower edge
  float fHalfWidth = m_fDrawnWidth * 0.5f;
  float fHalfHeight = m_fDrawnHeight * 0.5f;
  CVector vRight;
  CVector vUp;
  CVector vPos = (const CVector&)m_cPlace.m_vPos;
  if (m_bStands) vPos += (const CVector&)m_cPlace.m_vUp * fHalfHeight;
  WORD* pwIndex = &pcList->m_cIndices[wFirstIndex];
  float* pfVertex = pcList->GetVertex(wFirstVertex);
  unsigned int uStride = pcList->GetStride();
  vRight = (const CVector&)m_cPlace.m_vRight * fHalfWidth;
  vUp = (const CVector&)m_cPlace.m_vUp * fHalfHeight;

  // two triangles
  if (m_eShape == ceRectangle) {
    *pwVertices = RECT_CORNERS;
    *pwIndices = INDICES_PER_RECT;
    if (pcList->GetVertexCount() - wFirstVertex < *pwVertices) return false;
    if (pcList->m_cIndices.GetCount() - wFirstIndex < INDICES_PER_RECT)
      return false;

    *pfVertex++ = vPos.x - vRight.x + vUp.x;
    *pfVertex++ = vPos.y - vRight.y + vUp.y;
    *pfVertex = vPos.z - vRight.z + vUp.z;
    pfVertex += uStride - 2u;
    *pfVertex++ = vPos.x + vRight.x + vUp.x;
    *pfVertex++ = vPos.y + vRight.y + vUp.y;
    *pfVertex = vPos.z + vRight.z + vUp.z;
    pfVertex += uStride - 2u;
    *pfVertex++ = vPos.x + vRight.x - vUp.x;
    *pfVertex++ = vPos.y + vRight.y - vUp.y;
    *pfVertex = vPos.z + vRight.z - vUp.z;
    pfVertex += uStride - 2u;
    *pfVertex++ = vPos.x - vRight.x - vUp.x;
    *pfVertex++ = vPos.y - vRight.y - vUp.y;
    *pfVertex = vPos.z - vRight.z - vUp.z;
    pcList->SetTexCoords(wFirstVertex, 0, &m_sMinUV.u, &m_sMaxUV.u);
    if (pcList->HasDiffuse())
      pcList->SetColor(wFirstVertex, RECT_CORNERS, m_sColor.GetARGB());
    for (WORD i = 0u; i < INDICES_PER_RECT; i++) {
      WORD wCorner = i % INDICES_PER_RECT;
      *pwIndex++ = (wCorner >> 2) + wCorner % TRIANGLE_CORNERS + wBase +
                   i / INDICES_PER_RECT * RECT_CORNERS;
    }
    // four triangles that meet in a point in front of the middle
  } else if (m_eShape == cePyramid) {
    *pwVertices = PYRAMID_VERTICES;
    *pwIndices = PYRAMID_INDICES;
    if (pcList->GetVertexCount() - wFirstVertex < *pwVertices) return false;
    if (pcList->m_cIndices.GetCount() - wFirstIndex < PYRAMID_INDICES)
      return false;

    *pfVertex++ = vPos.x + vUp.x - vRight.x;
    *pfVertex++ = vPos.y + vUp.y - vRight.y;
    *pfVertex = vPos.z + vUp.z - vRight.z;
    pfVertex += uStride - 2u;
    *pfVertex++ = vPos.x + vUp.x + vRight.x;
    *pfVertex++ = vPos.y + vUp.y + vRight.y;
    *pfVertex = vPos.z + vUp.z + vRight.z;
    pfVertex += uStride - 2u;
    *pfVertex++ = vPos.x - vUp.x + vRight.x;
    *pfVertex++ = vPos.y - vUp.y + vRight.y;
    *pfVertex = vPos.z - vUp.z + vRight.z;
    pfVertex += uStride - 2u;
    *pfVertex++ = vPos.x - vUp.x - vRight.x;
    *pfVertex++ = vPos.y - vUp.y - vRight.y;
    *pfVertex = vPos.z - vUp.z - vRight.z;
    pfVertex += uStride - 2u;
    *pfVertex++ = vPos.x + m_cPlace.m_vDir.x * PYRAMID_HEIGHT;
    *pfVertex++ = vPos.y + m_cPlace.m_vDir.y * PYRAMID_HEIGHT;
    *pfVertex = vPos.z + m_cPlace.m_vDir.z * PYRAMID_HEIGHT;

    const SFVFUV& rsMin = m_sMinUV;
    float fMinU = rsMin.u;
    float fMinV = rsMin.v;
    float fMaxU = m_sMaxUV.u;
    float fMaxV = m_sMaxUV.v;
    SFVFUV sMiddle((m_sMinUV.u + m_sMaxUV.u) * 0.5f,
                   (m_sMinUV.v + m_sMaxUV.v) * 0.5f);
    float* pfUV = pcList->GetUV(wFirstVertex);
    unsigned int uSkip = uStride - 1u;
    *pfUV++ = fMinU;
    *pfUV = fMinV;
    pfUV += uSkip;
    *pfUV++ = fMaxU;
    *pfUV = fMinV;
    pfUV += uSkip;
    *pfUV++ = fMaxU;
    *pfUV = fMaxV;
    pfUV += uSkip;
    *pfUV++ = fMinU;
    *pfUV = fMaxV;
    pfUV += uSkip;
    *pfUV++ = sMiddle.u;
    *pfUV = sMiddle.v;
    if (pcList->HasDiffuse())
      pcList->SetColor(wFirstVertex, PYRAMID_VERTICES, m_sColor.GetARGB());
    for (WORD w = 0u; w < RECT_CORNERS; w++) {
      *pwIndex++ = wBase + PYRAMID_TOP;
      *pwIndex++ = wBase + w;
      *pwIndex++ = wBase + (w + 1) % RECT_CORNERS;
    }
  }
  return true;
}

// only in 2.9.2 at a place of their own
// TEMPLATE: AOA_2_9_2 0x57A8E0
// ??0?$CRefPtr@VCDxFVFGroupMgr@@@@QAE@PAVCDxFVFGroupMgr@@@Z

#line 369 "D:\\dv\\aoa\\src\\DirectXCode\\DxPoster.cpp"

// GLOBAL: AOA_2_8_0 0x5DE354
unsigned int CDxPoster::s_uNextGroup = 1u;
// GLOBAL: AOA_2_8_0 0x607850
bool CDxPoster::s_bFrozen = false;

// FUNCTION: AOA_2_8_0 0x53DCC0
// ??0CDxPoster@@QAE@XZ
// FUNCTION: AOA_2_9_2 0x579E40
// ??0CDxPoster@@QAE@ABV?$CRefPtr@VCDxFVFGroupMgr@@@@@Z
#if AOA_VERSION >= AOA_2_9_2
CDxPoster::CDxPoster(const CDxFVFGroupMgrPtr& rcBlocks) {
  m_cBlocks = rcBlocks;
#else
CDxPoster::CDxPoster() {
#endif
  m_dwFrame = 0u;
  m_bChanged = false;
  m_dwUnused = 0u;
}

// FUNCTION: AOA_2_8_0 0x53DD50
// ??1CDxPoster@@QAE@XZ
CDxPoster::~CDxPoster() {}

// FUNCTION: AOA_2_8_0 0x53DE30
// ?FindGroup@CDxPoster@@QAEPAUSDxPosterGroup@@IPBD_N@Z
SDxPosterGroup* CDxPoster::FindGroup(unsigned int uId, const char* pcName,
                                     bool bAdd) {
  if (uId != 0u) {
    for (unsigned int i = 0u; i < m_cGroups.m_uCount; i++)
      if (m_cGroups[i].m_uId == uId) return &m_cGroups[i];
  }
  if (pcName != NULL) {
    for (unsigned int i = 0u; i < m_cGroups.m_uCount; i++)
      if (m_cGroups[i].m_cName.Compare(pcName, false)) return &m_cGroups[i];
  }
  if (bAdd) {
    SDxPosterGroup* psGroup = &m_cGroups[m_cGroups.Add(1u, NULL)];
    psGroup->m_uId = s_uNextGroup++;
    psGroup->m_cName.Set(pcName);
    if (g_pcGfx->m_bActive)
      psGroup->m_dwTexture =
          g_pcGfx->m_pcImageMgr->Load(pcName, false, false, false);
    return psGroup;
  }
  return NULL;
}

// FUNCTION: AOA_2_8_0 0x53DF20
// ?Add@CDxPoster@@QAEPAVCDxQuad@@PBD0K@Z
CDxQuad* CDxPoster::Add(const char* pcName, const char* pcTexture,
                        DWORD dwUnused) {
  unsigned int uSlot;
  CDxQuad* pcQuad = m_cQuads.AddNew(&uSlot);
  uSlot++;
  pcQuad->m_uId = uSlot;
  pcQuad->m_cName = pcName;
  m_cOrder.Add(SSortItem(0u, uSlot));
  SDxPosterGroup* psGroup = FindGroup(0u, pcTexture, true);
  AOA_ASSERT(psGroup);
  DWORD dwTexture = psGroup->m_dwTexture;
  pcQuad->m_dwTexture = dwTexture;

  SDxFVFLook sLook;
  sLook.m_bUnusedSwitch = true;
  sLook.m_dwFVF = CGfxList::MakeFVF(false, true, false, false, 1);
  sLook.m_dwTexture = psGroup->m_dwTexture;
  CDxStageStates::MakeList(&sLook.m_acStageStates[0], true, true, false, true);
  CDxRenderStates::MakeList(&sLook.m_cStates, true, false, NO_ALPHA_TEST);
  sLook.m_cStates.Add(SMeshState(D3DRENDERSTATE_LIGHTING, FALSE));
  sLook.m_cStates.Add(SMeshState(D3DRENDERSTATE_ZENABLE, FALSE));
#if AOA_VERSION >= AOA_2_9_2
  pcQuad->m_uBlock = m_cBlocks->Add(sLook, 0, pcQuad);
#else
  pcQuad->m_uBlock = g_pcGfx->m_cQuadBlocks.Add(sLook, 0, pcQuad);
#endif
  return pcQuad;
}

// FUNCTION: AOA_2_8_0 0x53E190
// ?AddDummy@CDxPoster@@QAEPAVCDxQuad@@PAVCGfxDummy@@@Z
// The named locals count: they give the room to expand the last destructor.
CDxQuad* CDxPoster::AddDummy(CGfxDummy* pcDummy) {
  unsigned int uSlot;
  CDxQuad* pcQuad = m_cQuads.AddNew(&uSlot);
  uSlot++;
  pcQuad->m_uId = uSlot;
  const char* pcName = pcDummy->m_cName.Str();
  pcQuad->m_cName = pcName;
  m_cOrder.Add(SSortItem(0u, uSlot));
  // the ones with the same texture are drawn together
  const char* pcTexture = pcDummy->m_cImage.Str();
  SDxPosterGroup* psGroup = FindGroup(0u, pcTexture, true);
#line 457
  AOA_ASSERT(psGroup);
  DWORD dwTexture = psGroup->m_dwTexture;
  pcQuad->m_dwTexture = dwTexture;
  CDxTex* pcFrame = g_pcGfx->GetImageMgr()->GetTexture(psGroup->m_dwTexture, 0);
  // the part of the texture that it shows
  if (pcFrame != NULL) {
    SIZE sSize = pcFrame->GetSize();
    const SRect& rcSrc = pcDummy->m_sSrc;
#if AOA_VERSION >= AOA_2_9_2
    pcQuad->SetUV(SFVFUV(rcSrc.left / (float)(int)sSize.cx,
                         rcSrc.top / (float)(int)sSize.cy),
                  SFVFUV((rcSrc.right + 1) / (float)(int)sSize.cx,
                         (rcSrc.bottom + 1) / (float)(int)sSize.cy));
#else
    pcQuad->SetPart(SFVFUV(rcSrc.left / (float)(int)sSize.cx,
                           rcSrc.top / (float)(int)sSize.cy),
                    SFVFUV((rcSrc.right + 1) / (float)(int)sSize.cx,
                           (rcSrc.bottom + 1) / (float)(int)sSize.cy));
#endif
  }
  bool bTurns = pcDummy->m_sFlags.m_bTurns;
  pcQuad->m_bTurns = bTurns;
  bool bUpright = pcDummy->m_sFlags.m_bUpright;
  pcQuad->m_bUpright = bUpright;
  pcQuad->m_sColor = pcDummy->m_sColor;

  // a place among the squares that are drawn with the same states
  SDxFVFLook sLook;
  sLook.m_bUnusedSwitch = true;
  DWORD dwFVF = CGfxList::MakeFVF(false, true, false, false, 1);
  sLook.m_dwFVF = dwFVF;
  sLook.m_dwTexture = psGroup->m_dwTexture;
  for (unsigned int i = 0u; i < SDxFVFLook::ceTSSCount; i++) {
    const CSimpleVarArray<SMeshState>& rcStates =
        (CSimpleVarArray<SMeshState>&)pcDummy->m_cStageStates[i];
    sLook.m_acStageStates[i] = rcStates;
  }
  const CSimpleVarArray<SMeshState>& rcMore =
      (CSimpleVarArray<SMeshState>&)pcDummy->m_cStates;
  sLook.m_cStates = rcMore;
#if AOA_VERSION >= AOA_2_9_2
  unsigned int uBlock = m_cBlocks->Add(sLook, 0, pcQuad);
#else
  unsigned int uBlock = g_pcGfx->m_cQuadBlocks.Add(sLook, 0, pcQuad);
#endif
  pcQuad->m_uBlock = uBlock;
  return pcQuad;
}

// FUNCTION: AOA_2_8_0 0x53E580
// ?GetSize@CDxSurface@@QAE?AVCSize@@XZ

// FUNCTION: AOA_2_8_0 0x53E5A0
// ?Clear@CDxPoster@@QAEXXZ
void CDxPoster::Clear() {
  m_cOrder.RemoveAll();
  m_cQuads.DeleteAll();
}

// FUNCTION: AOA_2_8_0 0x53E630
// ?Show@CDxPoster@@QAEXI_N@Z
void CDxPoster::Show(unsigned int uQuad, bool bShown) {
  if (uQuad == 0u) return;
  CDxQuad* pcQuad = GetQuad(uQuad);
  if (pcQuad != NULL) {
    pcQuad->m_bShown = bShown;
    m_bChanged = true;
  }
}

// FUNCTION: AOA_2_8_0 0x53E670
// ?Update@CDxPoster@@QAEXPAUSView@CDx7Api@@PAVCFrame@@@Z
void CDxPoster::Update(CDx7Api::SView* psView, CFrame* pcFrame) {
  if (s_bFrozen) return;
  m_dwFrame = psView->m_dwTime;
  for (CDxQuad* pcQuad = m_cQuads.GetFirst(); pcQuad != NULL;
       pcQuad = m_cQuads.GetNext())
    pcQuad->Update(psView, pcFrame);
  m_bChanged = false;
}

// TEMPLATE: AOA_2_8_0 0x53E700
// ??1?$CVarArray@USDxPosterGroup@@@@QAE@XZ
// TEMPLATE: AOA_2_8_0 0x53E740
// ?Add@?$CVarArray@USDxPosterGroup@@@@QAEIIPBUSDxPosterGroup@@@Z
// TEMPLATE: AOA_2_8_0 0x53E950
// ??1?$CIndexList@VCDxQuad@@@@QAE@XZ

// Empty: the shared lists draw them. Folded with 0x565840 in the exe.
void CDxPoster::Draw(IDirect3DDevice7* piDevice, DWORD dwFlags) {}

// only in 2.9.2 at a place of their own
// SYNTHETIC: AOA_2_9_2 0x57ABB0
// ??_ESDxPosterGroup@@QAEPAXI@Z

#if AOA_VERSION >= AOA_2_9_2
// here and not in the header, where one more name turns functions of other
// files
typedef char CDxQuadSizeCheck[sizeof(CDxQuad) == 0xE8u ? 1 : -1];
#endif
