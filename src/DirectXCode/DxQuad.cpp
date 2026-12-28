// Pictures that turn towards the camera (0x53CE70-0x53DCB1; the original's
// file name is unknown).
#include "DxQuad.hpp"
#if AOA_VERSION >= AOA_2_9_2
#include <new>  // its operator delete can't throw
#endif
#include <d3d.h>
#include <math.h>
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

#if AOA_VERSION >= AOA_2_9_2
// here and not in the header, where one more name turns functions of other
// files
typedef char CDxQuadSizeCheck[sizeof(CDxQuad) == 0xE8u ? 1 : -1];
#endif
