// Pictures that turn towards the camera (0x53CE70-0x53DCB1; the original's
// file name is unknown).
#include "DxQuad.hpp"
#include <d3d.h>
#include <math.h>
#include "Str.hpp"
#include "WinTypes.hpp"

// a pyramid: four corners and a tip
#define PYRAMID_VERTICES 5
#define PYRAMID_INDICES 12
#define PYRAMID_HEIGHT 25.0f

// FUNCTION: AOA_2_8_0 0x53CE70
// ??0CDxQuad@@QAE@XZ
CDxQuad::CDxQuad() : m_cPlace(true) {
  m_uId = 0;
  m_dwUnk08 = 0;
  m_bShown = true;
  m_uBlock = 0;
  m_fSpin = 0.0f;
  m_fAngle = 0.0f;
  m_fMinSize = -1.0f;
  m_fMaxSize = 9999999.0f;
  m_eShape = ceRectangle;
  m_bStands = false;
  m_bTurns = true;
  m_bUpright = false;
  m_bVisible = false;
  m_sSize.m_fWidth = 10.0f;
  m_sSize.m_fHeight = 10.0f;
  m_vPos.Set(0.0f, 0.0f, 0.0f);
  m_vRight.Set(-1.0f, 0.0f, 0.0f);
  m_vUp.Set(0.0f, 0.0f, 1.0f);
  m_sMinUV.u = 0.0f;
  m_sMinUV.v = 0.0f;
  m_sMaxUV.u = 1.0f;
  m_sMaxUV.v = 1.0f;
  m_fDist = -1.0f;
  m_bPart = false;
  m_sColor.Set(0xFF, 0xFF, 0xFF, 0xFF);
}

// SYNTHETIC: AOA_2_8_0 0x53CF70
// ??_GCDxQuad@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x53CF90
// ??1CDxQuad@@UAE@XZ
CDxQuad::~CDxQuad() {
  if (m_uBlock && g_pcGfx) g_pcGfx->m_cQuadBlocks.Remove(m_uBlock, this);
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

static inline void SetUp(CMatrix& rcMatrix, const D3DVECTOR& rvUp) {
  rcMatrix.m_vUp = rvUp;
}
static inline void SetDir(CMatrix& rcMatrix, const D3DVECTOR& rvDir) {
  rcMatrix.m_vDir = rvDir;
}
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

  m_vToQuad.SetDiff(vPos, (const CVector&)psView->m_vPos);
  m_fDist = m_vToQuad.GetLenRoot();
  float fDist = m_fDist;
  if (fDist < 0.001f) {
    m_bVisible = false;
    return false;
  }
  m_vToQuad.DivideBy(m_fDist);
  const D3DVECTOR& rvRight = psView->m_cFrame.m_vRight;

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

  if (!(fSize > 10.0f && m_bPart)) {
    float fCos =
        m_vToQuad.Dot(psView->m_cFrame.m_vDir.x, psView->m_cFrame.m_vDir.y,
                      psView->m_cFrame.m_vDir.z);
    if (fCos <= 0.5f) {
      m_bVisible = false;
      return false;
    }
    if (fScreenSize > 10.0f)
      fCos = cosf((float)acos(fCos) - asinf(fSize * 0.5f / m_fDist));
    if (fCos != 0.0f && fCos < psView->m_fMinCos) {
      m_bVisible = false;
      return false;
    }
  }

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
  if (!m_bTurns) {
    m_cPlace.SetFrame(pcFrame);
  }
  if (m_fSpin != 0.0f) {
    m_cPlace.RotateDir(m_fAngle);
    m_fAngle += m_fSpin * (psView->m_dwElapsed / 1000.0f);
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
    *pwVertices = 0;
    *pwIndices = 0;
    return true;
  }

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

  if (m_eShape == ceRectangle) {
    *pwVertices = 4;
    *pwIndices = 6;
    if (pcList->GetVertexCount() - wFirstVertex < *pwVertices) return false;
    if (pcList->m_cIndices.GetCount() - wFirstIndex < 6) return false;

    *pfVertex++ = vPos.x - vRight.x + vUp.x;
    *pfVertex++ = vPos.y - vRight.y + vUp.y;
    *pfVertex = vPos.z - vRight.z + vUp.z;
    pfVertex += uStride - 2;
    *pfVertex++ = vPos.x + vRight.x + vUp.x;
    *pfVertex++ = vPos.y + vRight.y + vUp.y;
    *pfVertex = vPos.z + vRight.z + vUp.z;
    pfVertex += uStride - 2;
    *pfVertex++ = vPos.x + vRight.x - vUp.x;
    *pfVertex++ = vPos.y + vRight.y - vUp.y;
    *pfVertex = vPos.z + vRight.z - vUp.z;
    pfVertex += uStride - 2;
    *pfVertex++ = vPos.x - vRight.x - vUp.x;
    *pfVertex++ = vPos.y - vRight.y - vUp.y;
    *pfVertex = vPos.z - vRight.z - vUp.z;
    pcList->SetTexCoords(wFirstVertex, 0, &m_sMinUV.u, &m_sMaxUV.u);
    if (pcList->HasDiffuse())
      pcList->SetColor(wFirstVertex, 4, m_sColor.GetARGB());
    for (WORD i = 0; i < 6; i++) {
      WORD wCorner = i % 6;
      *pwIndex++ = (wCorner >> 2) + wCorner % 3 + wBase + i / 6 * 4;
    }
  } else if (m_eShape == cePyramid) {
    *pwVertices = PYRAMID_VERTICES;
    *pwIndices = PYRAMID_INDICES;
    if (pcList->GetVertexCount() - wFirstVertex < *pwVertices) return false;
    if (pcList->m_cIndices.GetCount() - wFirstIndex < PYRAMID_INDICES)
      return false;

    *pfVertex++ = vPos.x + vUp.x - vRight.x;
    *pfVertex++ = vPos.y + vUp.y - vRight.y;
    *pfVertex = vPos.z + vUp.z - vRight.z;
    pfVertex += uStride - 2;
    *pfVertex++ = vPos.x + vUp.x + vRight.x;
    *pfVertex++ = vPos.y + vUp.y + vRight.y;
    *pfVertex = vPos.z + vUp.z + vRight.z;
    pfVertex += uStride - 2;
    *pfVertex++ = vPos.x - vUp.x + vRight.x;
    *pfVertex++ = vPos.y - vUp.y + vRight.y;
    *pfVertex = vPos.z - vUp.z + vRight.z;
    pfVertex += uStride - 2;
    *pfVertex++ = vPos.x - vUp.x - vRight.x;
    *pfVertex++ = vPos.y - vUp.y - vRight.y;
    *pfVertex = vPos.z - vUp.z - vRight.z;
    pfVertex += uStride - 2;
    *pfVertex++ = vPos.x + m_cPlace.m_vDir.x * PYRAMID_HEIGHT;
    *pfVertex++ = vPos.y + m_cPlace.m_vDir.y * PYRAMID_HEIGHT;
    *pfVertex = vPos.z + m_cPlace.m_vDir.z * PYRAMID_HEIGHT;

    const SFVFUV& rsMin = m_sMinUV;
    float fMinU = rsMin.u;
    float fMinV = rsMin.v;
    float fMaxU = m_sMaxUV.u;
    float fMaxV = m_sMaxUV.v;
    SFVFUV sMiddle;
    sMiddle.u = (m_sMinUV.u + m_sMaxUV.u) * 0.5f;
    sMiddle.v = (m_sMinUV.v + m_sMaxUV.v) * 0.5f;
    float* pfUV = pcList->GetUV(wFirstVertex);
    unsigned int uSkip = uStride - 1;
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
      pcList->SetColor(wFirstVertex, 5, m_sColor.GetARGB());
    for (WORD w = 0; w < 4; w++) {
      *pwIndex++ = wBase + 4;
      *pwIndex++ = wBase + w;
      *pwIndex++ = wBase + (w + 1) % 4;
    }
  }
  return true;
}
