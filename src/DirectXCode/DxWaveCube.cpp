// The cube around a part of space, plain or with waves on its sides.

// the headers below need these first
#include <d3d.h>
#include <math.h>
#include "LogFile.hpp"
#include "Str.hpp"
#include "WinTypes.hpp"

#include "DxWaveCube.hpp"

#define PI 3.14159265f
#define START_CUBE_SIZE 1000.0f
#define SIDE_SEGMENTS 23  // along each edge of a wavy side
#define WAVE_HEIGHT 80.0f
#define PICTURE_TURNS 3.0f   // how often the picture stands on a side
#define FADE_MARGIN 100u     // the cube fades out from 4 sizes and that on
#define REACH_PART 0.8f      // how far a corner's waves go, against a side
#define WAVES_IN_REACH 4.0f  // half waves
#define SHADE_BASE 90        // the blue of a point at rest
#define SHADE_PER_UNIT -1.7187499f  // it is brighter the farther it is out
#define FADE_WIDTHS 4u  // so many widths of the cube away it has faded out

// where the camera is, for the distances of the sides: 2.9.2 copies it first
#if AOA_VERSION >= AOA_2_9_2
#define CAMERA_POS vEye
#else
#define CAMERA_POS psView->GetPos()
#endif

// the distance of two points, the second by its parts
inline float GetPointDistance(const CVector& rvPos, float fX, float fY,
                              float fZ) {
  float fDX = rvPos.x - fX;
  float fDY = rvPos.y - fY;
  float fDZ = rvPos.z - fZ;
  float fXX = fDX * fDX;
  float fYY = fDY * fDY;
  float fZZ = fDZ * fDZ;
  return (float)sqrt(fXX + fYY + fZZ);
}

// sets a place in a texture
inline void SetPair(SFVFUV& r, float u, float v) {
  r.u = u;
  r.v = v;
}
// sets a size in pixels
inline void SetPair(SDxTexSize& r, long u, long v) {
  r.lx = u;
  r.ly = v;
}

// FUNCTION: AOA_2_8_0 0x55FF40
// ??0CDxWaveCube@@QAE@XZ
CDxWaveCube::CDxWaveCube() {
  m_sSize.u = START_CUBE_SIZE;
  m_sSize.v = START_CUBE_SIZE;
  m_sSegments.lx = SIDE_SEGMENTS;
  m_sSegments.ly = SIDE_SEGMENTS;
  m_cOrder.SetSimpleCopy(true);
  m_cOrder.SetGrowBy(ceFaceCount);
  m_uAlpha = 0u;
  m_dwTexture = 0u;
  for (int i = 0; i < ceFaceCount; i++)
    m_acFaces[i].Setup(VERTEX_WORLD_COLOR_PICTURE);
  m_vCenter.x = 0.0f;
  m_vCenter.y = 0.0f;
  m_vCenter.z = 0.0f;
  m_cBox.Reset();
  m_dwTime = 0u;
  m_eType = ceTypeSimple;
}

// FUNCTION: AOA_2_8_0 0x560050
// ?LoadTexture@CDxWaveCube@@QAEXXZ
void CDxWaveCube::LoadTexture() {
  if (m_eType == ceTypeWavy)
    m_dwTexture =
        g_pcGfx->m_pcImageMgr->Load("technotexture.tga", false, false, false);
}

// FUNCTION: AOA_2_8_0 0x560080
// ?Update@CDxWaveCube@@QAEXPAUSView@CDx7Api@@@Z
void CDxWaveCube::Update(CDx7Api::SView* psView) {
  switch (m_eType) {
    case ceTypeSimple:
      UpdateSimple(psView);
      break;
    case ceTypeWavy:
      UpdateWavy(psView);
      break;
  }
}

// A cube with six flat sides.
// FUNCTION: AOA_2_8_0 0x5600B0
// ?InitSimple@CDxWaveCube@@QAEXPBVCGfxBox@@@Z
void CDxWaveCube::InitSimple(const CGfxBox* pcBox) {
  m_eType = ceTypeSimple;
  SetPair(m_sSize, pcBox->m_vMax.x - pcBox->m_vMin.x + 1.0f,
          pcBox->m_vMax.x - pcBox->m_vMin.x + 1.0f);
  g_cLog.Printf("(CDxWaveCube:InitSimple) Size (%.2f)", m_sSize.u);
  SetPair(m_sSegments, 1, 1);
  m_cOrder.Empty();
  int i;
  for (i = 0; i < ceFaceCount; i++) {
    m_acFaces[i].Setup(VERTEX_WORLD_COLOR);
    m_acFaces[i].Clear(true);
  }
  // the six sides, each a bit smaller than the cube
  float fEdge = m_sSize.u * (2.0f / SIDE_SEGMENTS);
  m_vCenter = (pcBox->m_vMax - pcBox->m_vMin) * 0.5f + pcBox->m_vMin;
  m_sSize.u -= fEdge;
  m_sSize.v -= fEdge;
  m_acFaces[SIDE_X_LOW].AddGrid(
      CVector(pcBox->GetMin().x, m_vCenter.y, m_vCenter.z),
      CVector(0.0f, 0.0f, -1.0f), CVector(0.0f, 1.0f, 0.0f), m_sSize,
      m_sSegments);
  m_acFaces[SIDE_X_HIGH].AddGrid(
      CVector(pcBox->m_vMax.x, m_vCenter.y, m_vCenter.z),
      CVector(0.0f, 0.0f, 1.0f), CVector(0.0f, 1.0f, 0.0f), m_sSize,
      m_sSegments);
  m_acFaces[SIDE_Z_HIGH].AddGrid(
      CVector(m_vCenter.x, m_vCenter.y, pcBox->m_vMax.z),
      CVector(-1.0f, 0.0f, 0.0f), CVector(0.0f, 1.0f, 0.0f), m_sSize,
      m_sSegments);
  m_acFaces[SIDE_Z_LOW].AddGrid(
      CVector(m_vCenter.x, m_vCenter.y, pcBox->GetMin().z),
      CVector(1.0f, 0.0f, 0.0f), CVector(0.0f, 1.0f, 0.0f), m_sSize,
      m_sSegments);
  m_acFaces[SIDE_Y_HIGH].AddGrid(
      CVector(m_vCenter.x, pcBox->m_vMax.y, m_vCenter.z),
      CVector(1.0f, 0.0f, 0.0f), CVector(0.0f, 0.0f, 1.0f), m_sSize,
      m_sSegments);
  m_acFaces[SIDE_Y_LOW].AddGrid(
      CVector(m_vCenter.x, pcBox->GetMin().y, m_vCenter.z),
      CVector(1.0f, 0.0f, 0.0f), CVector(0.0f, 0.0f, -1.0f), m_sSize,
      m_sSegments);
  // back to the full size
  m_sSize.u += fEdge;
  m_sSize.v += fEdge;
  m_cBox = *pcBox;
  for (i = 0; i < ceFaceCount; i++) {
    SGfxColor sColor;
    sColor.Set(BOX_COLOR, 0u);
    GetFace(i).SetAllColors(sColor);
  }
  if (GetFace(0).HasTex()) {
    float fSegments = m_sSegments.lx + 1.0f;
    for (i = 0; i < ceFaceCount; i++) {
      CGfxList& rcFace = GetFace(i);
      float* pfUV = rcFace.GetUV(0u);
      unsigned int uStride = rcFace.GetStride();
      // the picture, repeated over the side
      for (int iY = 0; iY <= m_sSegments.ly; iY++) {
        float fV = iY * PICTURE_TURNS / fSegments;
        for (int iX = 0; iX <= m_sSegments.lx; iX++) {
          pfUV[1] = fV;
          pfUV[0] = iX * PICTURE_TURNS / fSegments;
          pfUV += uStride;
        }
      }
    }
  }
  m_dwTime = 0u;
}

// Colors the sides by the distance of the camera and sorts them.
// FUNCTION: AOA_2_8_0 0x560600
// ?UpdateSimple@CDxWaveCube@@QAEXPAUSView@CDx7Api@@@Z
void CDxWaveCube::UpdateSimple(CDx7Api::SView* psView) {
  if (m_dwTime && psView->m_dwTime - m_dwTime < ceUpdateTime) return;
  m_cOrder.Empty();
  // the nearer, the less can be seen through it
  unsigned int uDist = (unsigned int)psView->GetPos().GetDistance(m_vCenter);
  if (uDist > ceMaxDist) return;
  unsigned int uRange = (unsigned int)m_sSize.u * FADE_WIDTHS + FADE_MARGIN;
  unsigned int uAlpha;
  if (uDist > uRange)
    uAlpha = 0u;
  else
    uAlpha = ceMaxAlpha - uDist * ceMaxAlpha / uRange;
  // the order in which the sides are drawn: the farthest first
  float fHalf = m_sSize.u * 0.5f;
  CVector vEye = psView->GetPos();
  float afDist[ceFaceCount];
  afDist[SIDE_Z_HIGH] = GetPointDistance(CAMERA_POS, m_vCenter.x, m_vCenter.y,
                                         m_vCenter.z + fHalf);
  afDist[SIDE_Z_LOW] = GetPointDistance(CAMERA_POS, m_vCenter.x, m_vCenter.y,
                                        m_vCenter.z - fHalf);
  afDist[SIDE_X_LOW] = GetPointDistance(CAMERA_POS, m_vCenter.x - fHalf,
                                        m_vCenter.y, m_vCenter.z);
  afDist[SIDE_X_HIGH] = GetPointDistance(CAMERA_POS, m_vCenter.x + fHalf,
                                         m_vCenter.y, m_vCenter.z);
  afDist[SIDE_Y_HIGH] = GetPointDistance(CAMERA_POS, m_vCenter.x,
                                         m_vCenter.y + fHalf, m_vCenter.z);
  afDist[SIDE_Y_LOW] = GetPointDistance(CAMERA_POS, m_vCenter.x,
                                        m_vCenter.y - fHalf, m_vCenter.z);
  m_cOrder.SetSize(ceFaceCount);
  int i;
  for (i = 0; i < ceFaceCount; i++) m_cOrder[i] = i;
  for (i = 0; i < ceFaceCount; i++) {
    for (unsigned int j = i + 1; j < ceFaceCount; j++) {
      int* psOrder = m_cOrder.GetList();
      DWORD dwFace = psOrder[j];
      if (afDist[dwFace] > afDist[psOrder[i]]) {
        DWORD dwOther = psOrder[i];
        psOrder[i] = dwFace;
        m_cOrder[j] = dwOther;
      }
    }
  }
  // the color only when it has changed
  if (uAlpha == m_uAlpha) return;
  m_uAlpha = uAlpha;
  m_dwTime = psView->m_dwTime;
  for (i = 0; i < ceFaceCount; i++) {
    SGfxColor sColor;
    sColor.Set(BOX_COLOR, (BYTE)uAlpha);
    GetFace(i).SetAllColors(sColor);
  }
}

// A cube whose sides are grids, so that waves can run over them.
// FUNCTION: AOA_2_8_0 0x5608F0
// ?InitWavy@CDxWaveCube@@QAEXPBVCGfxBox@@@Z
void CDxWaveCube::InitWavy(const CGfxBox* pcBox) {
  m_eType = ceTypeWavy;
  SetPair(m_sSize, pcBox->m_vMax.x - pcBox->m_vMin.x + 1.0f,
          pcBox->m_vMax.x - pcBox->m_vMin.x + 1.0f);
  g_cLog.Printf("(CDxWaveCube:InitWavy) Size (%.2f)", m_sSize.u);
  SetPair(m_sSegments, SIDE_SEGMENTS, SIDE_SEGMENTS);
  m_cOrder.SetSimpleCopy(true);
  m_cOrder.SetGrowBy(ceFaceCount);
  int i;
  for (i = 0; i < ceFaceCount; i++) {
    m_acFaces[i].Setup(VERTEX_WORLD_COLOR_PICTURE);
    m_acFaces[i].Clear(true);
  }
  // the six sides, each a bit smaller than the cube
  float fEdge = m_sSize.u * 2.0f / m_sSegments.lx;
  m_vCenter = (pcBox->m_vMax - pcBox->m_vMin) * 0.5f + pcBox->m_vMin;
  m_sSize.u -= fEdge;
  m_sSize.v -= fEdge;
  m_acFaces[SIDE_X_LOW].AddGrid(
      CVector(pcBox->m_vMin.x, m_vCenter.y, m_vCenter.z),
      CVector(0.0f, 0.0f, -1.0f), CVector(0.0f, 1.0f, 0.0f), m_sSize,
      m_sSegments);
  m_acFaces[SIDE_X_HIGH].AddGrid(
      CVector(pcBox->m_vMax.x, m_vCenter.y, m_vCenter.z),
      CVector(0.0f, 0.0f, 1.0f), CVector(0.0f, 1.0f, 0.0f), m_sSize,
      m_sSegments);
  m_acFaces[SIDE_Z_HIGH].AddGrid(
      CVector(m_vCenter.x, m_vCenter.y, pcBox->m_vMax.z),
      CVector(-1.0f, 0.0f, 0.0f), CVector(0.0f, 1.0f, 0.0f), m_sSize,
      m_sSegments);
  m_acFaces[SIDE_Z_LOW].AddGrid(
      CVector(m_vCenter.x, m_vCenter.y, pcBox->GetMin().z),
      CVector(1.0f, 0.0f, 0.0f), CVector(0.0f, 1.0f, 0.0f), m_sSize,
      m_sSegments);
  m_acFaces[SIDE_Y_HIGH].AddGrid(
      CVector(m_vCenter.x, pcBox->GetMax().y, m_vCenter.z),
      CVector(1.0f, 0.0f, 0.0f), CVector(0.0f, 0.0f, 1.0f), m_sSize,
      m_sSegments);
  m_acFaces[SIDE_Y_LOW].AddGrid(
      CVector(m_vCenter.x, pcBox->m_vMin.y, m_vCenter.z),
      CVector(1.0f, 0.0f, 0.0f), CVector(0.0f, 0.0f, -1.0f), m_sSize,
      m_sSegments);
  // back to the full size
  m_sSize.u += fEdge;
  m_sSize.v += fEdge;
  float fSegments = m_sSegments.lx + 1.0f;
  for (i = 0; i < ceFaceCount; i++) {
    float* pfUV = GetFace(i).GetUV(0u);
    unsigned int uStride = GetFace(i).GetStride();
    // the picture, repeated over the side
    for (int iY = 0; iY <= m_sSegments.ly; iY++) {
      float fV = iY * PICTURE_TURNS / fSegments;
      for (int iX = 0; iX <= m_sSegments.lx; iX++) {
        SetPair(*(SFVFUV*)pfUV, iX * PICTURE_TURNS / fSegments, fV);
        pfUV += uStride;
      }
    }
  }
  m_cBox = *pcBox;
  m_cEdges.Build(m_vCenter, m_sSize.u, m_sSegments.lx + 2);
  m_dwTime = 0u;
}

// Moves the waves on; besides the same as UpdateSimple.
// FUNCTION: AOA_2_8_0 0x560E10
// ?UpdateWavy@CDxWaveCube@@QAEXPAUSView@CDx7Api@@@Z
void CDxWaveCube::UpdateWavy(CDx7Api::SView* psView) {
  int iColumns = m_sSegments.lx + 1;
  int iRows = m_sSegments.ly + 1;
  float fStep = m_sSize.u / m_sSegments.lx;
  float fPhase = (psView->m_dwTime % ceWaveTime) / (float)ceWaveTime;
  fPhase *= 2.0f * PI;
  if (m_dwTime && psView->m_dwTime - m_dwTime < ceUpdateTime) return;
  int iStride = m_acFaces[SIDE_Z_HIGH].GetStride();
  m_cOrder.Empty();
  // first the distance, then what can be seen: the nearer, the less
  DWORD dwAlpha = (DWORD)psView->GetPos().GetDistance(m_vCenter);
  if (dwAlpha > ceMaxDist) return;
  unsigned int uRange = (unsigned int)m_sSize.u * FADE_WIDTHS + FADE_MARGIN;
  if (dwAlpha > uRange)
    dwAlpha = 0u;
  else
    dwAlpha = ceMaxAlpha - dwAlpha * ceMaxAlpha / uRange;
  dwAlpha <<= ALPHA_SHIFT;
  m_dwTime = psView->m_dwTime;
  CVector vEye = psView->GetPos();
  {
    SGfxColor sColor;
    sColor.Set(BOX_COLOR, (BYTE)(dwAlpha >> ALPHA_SHIFT));
    m_cEdges.SetFaceColor(sColor);
  }

  // the order in which the sides are drawn: the farthest first
  float fHalf = m_sSize.u * 0.5f;
  float afDist[ceFaceCount];
  afDist[SIDE_Z_HIGH] = GetPointDistance(CAMERA_POS, m_vCenter.x, m_vCenter.y,
                                         m_vCenter.z + fHalf);
  afDist[SIDE_Z_LOW] = GetPointDistance(CAMERA_POS, m_vCenter.x, m_vCenter.y,
                                        m_vCenter.z - fHalf);
  afDist[SIDE_X_LOW] = GetPointDistance(CAMERA_POS, m_vCenter.x - fHalf,
                                        m_vCenter.y, m_vCenter.z);
  afDist[SIDE_X_HIGH] = GetPointDistance(CAMERA_POS, m_vCenter.x + fHalf,
                                         m_vCenter.y, m_vCenter.z);
  afDist[SIDE_Y_HIGH] = GetPointDistance(CAMERA_POS, m_vCenter.x,
                                         m_vCenter.y + fHalf, m_vCenter.z);
  afDist[SIDE_Y_LOW] = GetPointDistance(CAMERA_POS, m_vCenter.x,
                                        m_vCenter.y - fHalf, m_vCenter.z);
#if AOA_VERSION >= AOA_2_9_2
  // Switched off. It leaves no code, but the order of the operands further down
  // shows that text of about this size stood here or above; its words can't be
  // known, so this only repeats the distances.
  bool bMeasureAgain = false;
  if (bMeasureAgain) {
    afDist[SIDE_Z_HIGH] = GetPointDistance(CAMERA_POS, m_vCenter.x, m_vCenter.y,
                                           m_vCenter.z + fHalf);
    afDist[SIDE_Z_LOW] = GetPointDistance(CAMERA_POS, m_vCenter.x, m_vCenter.y,
                                          m_vCenter.z - fHalf);
    afDist[SIDE_X_LOW] = GetPointDistance(CAMERA_POS, m_vCenter.x - fHalf,
                                          m_vCenter.y, m_vCenter.z);
    afDist[SIDE_X_HIGH] = GetPointDistance(CAMERA_POS, m_vCenter.x + fHalf,
                                           m_vCenter.y, m_vCenter.z);
    afDist[SIDE_Y_HIGH] = GetPointDistance(CAMERA_POS, m_vCenter.x,
                                           m_vCenter.y + fHalf, m_vCenter.z);
    afDist[SIDE_Y_LOW] = GetPointDistance(CAMERA_POS, m_vCenter.x,
                                          m_vCenter.y - fHalf, m_vCenter.z);
    afDist[SIDE_Z_HIGH] = GetPointDistance(CAMERA_POS, m_vCenter.x, m_vCenter.y,
                                           m_vCenter.z + fHalf);
    afDist[SIDE_Z_LOW] = GetPointDistance(CAMERA_POS, m_vCenter.x, m_vCenter.y,
                                          m_vCenter.z - fHalf);
    afDist[SIDE_X_LOW] = GetPointDistance(CAMERA_POS, m_vCenter.x - fHalf,
                                          m_vCenter.y, m_vCenter.z);
    for (unsigned int uSide = 0u; uSide < ceFaceCount; uSide++)
      afDist[uSide] -= fHalf;
  }
#endif
  m_cOrder.SetSize(ceFaceCount);
  unsigned int i;
  for (i = 0u; i < ceFaceCount; i++) m_cOrder[i] = i;
  for (i = 0u; i < ceFaceCount; i++) {
    for (unsigned int j = i + 1u; j < ceFaceCount; j++) {
      // both versions do the same, worded differently
#if AOA_VERSION >= AOA_2_9_2
      DWORD dwFace = m_cOrder[j];
      if (afDist[dwFace] > afDist[m_cOrder[i]]) {
        DWORD dwOther = m_cOrder[i];
        m_cOrder[i] = dwFace;
#else
      int* psOrder = m_cOrder.GetList();
      DWORD dwFace = psOrder[j];
      if (afDist[dwFace] > afDist[psOrder[i]]) {
        DWORD dwOther = psOrder[i];
        psOrder[i] = dwFace;
#endif
        m_cOrder[j] = dwOther;
      }
    }
  }

  // the waves run from the corners; a side looks the same from all eight
  // halves of its quarters
  float fReach = m_sSize.u * REACH_PART;
  int iHalfColumns = (m_sSegments.lx + 2) / 2;
  int iHalfRows = (m_sSegments.ly + 2) / 2;
  int iX, iY, iFace;
  float fMiddle;
  int iAxis = 0;
  for (iY = 0; iY < iHalfRows; iY++) {
    int iBottom = m_sSegments.ly - iY;
    for (iX = iY; iX < iHalfColumns; iX++) {
      int iRight = m_sSegments.lx - iX;
      float afWave[RECT_CORNERS];
      float fX = iX * fStep;
      float fY = iY * fStep;
      float fYY = fY * fY;
      afWave[0] = (float)sqrt(fX * fX + fYY);
      fX = iRight * fStep;
      afWave[1] = (float)sqrt(fX * fX + fYY);
      fY = iBottom * fStep;
      fYY = fY * fY;
      afWave[2] = (float)sqrt(fX * fX + fYY);
      fX = iX * fStep;
      afWave[3] = (float)sqrt(fX * fX + fYY);
      float fWave = 0.0f;
      for (int iCorner = 0; iCorner < RECT_CORNERS; iCorner++) {
        if (afWave[iCorner] <= fReach) {
          float fHeight =
              (1.0f - afWave[iCorner] / fReach) *
              sinf(afWave[iCorner] * (WAVES_IN_REACH * PI) / fReach - fPhase) *
              WAVE_HEIGHT;
          afWave[iCorner] = fHeight;
          fWave += fHeight;
        }
      }
      for (iFace = 0; iFace < ceFaceCount; iFace++) {
        float fSide = m_sSize.u * 0.5f;
        float fMove = fWave;
        switch (iFace) {
          case SIDE_X_LOW:
            fSide = -fSide;
            fMove = -fWave;
          case SIDE_X_HIGH:
            iAxis = AXIS_X;
            fMiddle = m_vCenter.x;
            break;
          case SIDE_Z_LOW:
            fSide = -fSide;
            fMove = -fWave;
          case SIDE_Z_HIGH:
            iAxis = AXIS_Z;
            fMiddle = m_vCenter.z;
            break;
          case SIDE_Y_LOW:
            fMove = -fWave;
            fSide = m_sSize.v * -0.5f;
          case SIDE_Y_HIGH:
            iAxis = AXIS_Y;
            fMiddle = m_vCenter.y;
            break;
        }
        float* pfPoints = (float*)m_acFaces[iFace].m_cDataArray.m_pacList;
        float fAt = fMiddle + fMove + fSide;
        pfPoints[(iY * iColumns + iX) * iStride + iAxis] = fAt;
        pfPoints[(iY * iColumns + iRight) * iStride + iAxis] = fAt;
        pfPoints[(iBottom * iColumns + iRight) * iStride + iAxis] = fAt;
        pfPoints[(iBottom * iColumns + iX) * iStride + iAxis] = fAt;
        if (iX != iY) {
          pfPoints[(iX * iColumns + iY) * iStride + iAxis] = fAt;
          pfPoints[(iX * iColumns + iBottom) * iStride + iAxis] = fAt;
          pfPoints[(iRight * iColumns + iBottom) * iStride + iAxis] = fAt;
          pfPoints[(iRight * iColumns + iY) * iStride + iAxis] = fAt;
        }
      }
    }
  }

  // the rounded edges follow the borders of the sides
  int iRow = iColumns * iStride;
  enum {
    TOP_RIGHT = 1,
    BOTTOM_LEFT = 2,
    BOTTOM_RIGHT = 3
  };  // TOP_LEFT, 0, is the first point itself
  int aiCorner[RECT_CORNERS];
  aiCorner[TOP_RIGHT] = (iColumns - 1) * iStride;
  aiCorner[BOTTOM_LEFT] = (iRows - 1) * iStride * iColumns;
  aiCorner[BOTTOM_RIGHT] = (iRows * iColumns - 1) * iStride;
  const float* pfFace = m_acFaces[SIDE_Z_LOW].GetVertex(0u);
  m_cEdges.SetFace(BORDER_ZL_YL, pfFace + aiCorner[BOTTOM_LEFT] + iStride,
                   iStride);
  m_cEdges.SetFace(BORDER_ZL_YH, pfFace + iStride, iStride);
  m_cEdges.SetFace(BORDER_ZL_XL, pfFace + aiCorner[BOTTOM_LEFT] - iRow, -iRow);
  m_cEdges.SetFace(BORDER_ZL_XH, pfFace + aiCorner[BOTTOM_RIGHT] - iRow, -iRow);
  m_cEdges.SetFaceVertex(FACE_POINT_ZL_LHL, pfFace);
  m_cEdges.SetFaceVertex(FACE_POINT_ZL_HHL, pfFace + aiCorner[TOP_RIGHT]);
  m_cEdges.SetFaceVertex(FACE_POINT_ZL_LLL, pfFace + aiCorner[BOTTOM_LEFT]);
  m_cEdges.SetFaceVertex(FACE_POINT_ZL_HLL, pfFace + aiCorner[BOTTOM_RIGHT]);
  pfFace = m_acFaces[SIDE_Z_HIGH].GetVertex(0u);
  m_cEdges.SetFace(BORDER_ZH_YL, pfFace + aiCorner[BOTTOM_RIGHT] - iStride,
                   -iStride);
  m_cEdges.SetFace(BORDER_ZH_YH, pfFace + aiCorner[TOP_RIGHT] - iStride,
                   -iStride);
  m_cEdges.SetFace(BORDER_ZH_XH, pfFace + aiCorner[BOTTOM_LEFT] - iRow, -iRow);
  m_cEdges.SetFace(BORDER_ZH_XL, pfFace + aiCorner[BOTTOM_RIGHT] - iRow, -iRow);
  m_cEdges.SetFaceVertex(FACE_POINT_ZH_HHH, pfFace);
  m_cEdges.SetFaceVertex(FACE_POINT_ZH_LHH, pfFace + aiCorner[TOP_RIGHT]);
  m_cEdges.SetFaceVertex(FACE_POINT_ZH_HLH, pfFace + aiCorner[BOTTOM_LEFT]);
  m_cEdges.SetFaceVertex(FACE_POINT_ZH_LLH, pfFace + aiCorner[BOTTOM_RIGHT]);
  pfFace = m_acFaces[SIDE_X_LOW].GetVertex(0u);
  m_cEdges.SetFace(BORDER_XL_YL, pfFace + aiCorner[BOTTOM_RIGHT] - iStride,
                   -iStride);
  m_cEdges.SetFace(BORDER_XL_YH, pfFace + aiCorner[TOP_RIGHT] - iStride,
                   -iStride);
  m_cEdges.SetFace(BORDER_XL_ZH, pfFace + aiCorner[BOTTOM_LEFT] - iRow, -iRow);
  m_cEdges.SetFace(BORDER_XL_ZL, pfFace + aiCorner[BOTTOM_RIGHT] - iRow, -iRow);
  m_cEdges.SetFaceVertex(FACE_POINT_XL_LHH, pfFace);
  m_cEdges.SetFaceVertex(FACE_POINT_XL_LHL, pfFace + aiCorner[TOP_RIGHT]);
  m_cEdges.SetFaceVertex(FACE_POINT_XL_LLH, pfFace + aiCorner[BOTTOM_LEFT]);
  m_cEdges.SetFaceVertex(FACE_POINT_XL_LLL, pfFace + aiCorner[BOTTOM_RIGHT]);
  pfFace = m_acFaces[SIDE_X_HIGH].GetVertex(0u);
  m_cEdges.SetFace(BORDER_XH_YL, pfFace + aiCorner[BOTTOM_LEFT] + iStride,
                   iStride);
  m_cEdges.SetFace(BORDER_XH_YH, pfFace + iStride, iStride);
  m_cEdges.SetFace(BORDER_XH_ZL, pfFace + aiCorner[BOTTOM_LEFT] - iRow, -iRow);
  m_cEdges.SetFace(BORDER_XH_ZH, pfFace + aiCorner[BOTTOM_RIGHT] - iRow, -iRow);
  m_cEdges.SetFaceVertex(FACE_POINT_XH_HHL, pfFace);
  m_cEdges.SetFaceVertex(FACE_POINT_XH_HHH, pfFace + aiCorner[TOP_RIGHT]);
  m_cEdges.SetFaceVertex(FACE_POINT_XH_HLL, pfFace + aiCorner[BOTTOM_LEFT]);
  m_cEdges.SetFaceVertex(FACE_POINT_XH_HLH, pfFace + aiCorner[BOTTOM_RIGHT]);
  pfFace = m_acFaces[SIDE_Y_HIGH].GetVertex(0u);
  m_cEdges.SetFace(BORDER_YH_ZL, pfFace + aiCorner[BOTTOM_LEFT] + iStride,
                   iStride);
  m_cEdges.SetFace(BORDER_YH_ZH, pfFace + iStride, iStride);
  m_cEdges.SetFace(BORDER_YH_XL, pfFace + aiCorner[BOTTOM_LEFT] - iRow, -iRow);
  m_cEdges.SetFace(BORDER_YH_XH, pfFace + aiCorner[BOTTOM_RIGHT] - iRow, -iRow);
  m_cEdges.SetFaceVertex(FACE_POINT_YH_LHH, pfFace);
  m_cEdges.SetFaceVertex(FACE_POINT_YH_HHH, pfFace + aiCorner[TOP_RIGHT]);
  m_cEdges.SetFaceVertex(FACE_POINT_YH_LHL, pfFace + aiCorner[BOTTOM_LEFT]);
  m_cEdges.SetFaceVertex(FACE_POINT_YH_HHL, pfFace + aiCorner[BOTTOM_RIGHT]);
  pfFace = m_acFaces[SIDE_Y_LOW].GetVertex(0u);
  m_cEdges.SetFace(BORDER_YL_ZH, pfFace + aiCorner[BOTTOM_LEFT], iStride);
  m_cEdges.SetFace(BORDER_YL_ZL, pfFace, iStride);
  m_cEdges.SetFace(BORDER_YL_XL, pfFace + iRow, iRow);
  m_cEdges.SetFace(BORDER_YL_XH, pfFace + aiCorner[TOP_RIGHT] + iRow, iRow);
  m_cEdges.SetFaceVertex(FACE_POINT_YL_LLL, pfFace);
  m_cEdges.SetFaceVertex(FACE_POINT_YL_HLL, pfFace + aiCorner[TOP_RIGHT]);
  m_cEdges.SetFaceVertex(FACE_POINT_YL_LLH, pfFace + aiCorner[BOTTOM_LEFT]);
  m_cEdges.SetFaceVertex(FACE_POINT_YL_HLH, pfFace + aiCorner[BOTTOM_RIGHT]);

  // a wave is easier to see the farther it stands out
  fHalf = m_sSize.u * 0.5f;
  for (unsigned int uFace = 0u; uFace < ceFaceCount; uFace++) {
    float fSide = fHalf;
    float fMiddle;
    switch (uFace) {
      case SIDE_X_LOW:
        fSide = -fHalf;
      case SIDE_X_HIGH:
        iAxis = AXIS_X;
        fMiddle = m_vCenter.x;
        break;
      case SIDE_Z_LOW:
        fSide = -fHalf;
      case SIDE_Z_HIGH:
        iAxis = AXIS_Z;
        fMiddle = m_vCenter.z;
        break;
      case SIDE_Y_LOW:
        fSide = -fHalf;
      case SIDE_Y_HIGH:
        iAxis = AXIS_Y;
        fMiddle = m_vCenter.y;
        break;
    }
    DWORD* pdwColor = m_acFaces[uFace].GetDiffuse(0u);
    float* pfPoint = m_acFaces[uFace].GetVertex(0u) + iAxis;
    for (iY = 0; iY <= m_sSegments.ly; iY++) {
      for (iX = 0; iX <= m_sSegments.lx; iX++) {
        float fOut = *pfPoint - fMiddle - fSide;
        if (fOut <= 0.0f) fOut = -fOut;
        *pdwColor = dwAlpha | ((SHADE_BASE - (int)(fOut * SHADE_PER_UNIT)) &
                               COLOR_BYTE_MASK);
        pdwColor += iStride;
        pfPoint += iStride;
      }
    }
  }
}

// FUNCTION: AOA_2_8_0 0x561A30
// ?Draw@CDxWaveCube@@QAEXPAUIDirect3DDevice7@@@Z
void CDxWaveCube::Draw(IDirect3DDevice7* piDevice) {
  CDxStageStates& rcStageStates = g_pcGfx->m_c3DSurface.m_cStageStates;
  CDxRenderStates& rcRenderStates = g_pcGfx->m_c3DSurface.m_cRenderStates;
  unsigned int i;
  if (m_eType == ceTypeSimple) {
    rcStageStates.Set(0u, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
    rcStageStates.Set(0u, D3DTSS_COLOROP, D3DTOP_SELECTARG2);
    rcRenderStates.Set(D3DRENDERSTATE_CULLMODE, D3DCULL_NONE);
    rcRenderStates.Set(D3DRENDERSTATE_ALPHABLENDENABLE, TRUE);
    rcRenderStates.Set(D3DRENDERSTATE_SRCBLEND, D3DBLEND_SRCALPHA);
    rcRenderStates.Set(D3DRENDERSTATE_DESTBLEND, D3DBLEND_INVDESTCOLOR);
    for (i = 0u; i < m_cOrder.GetCount(); i++)
      m_acFaces[m_cOrder[i]].Draw(piDevice, 0u);
    rcRenderStates.Set(D3DRENDERSTATE_ALPHABLENDENABLE, FALSE);
  } else if (m_eType == ceTypeWavy) {
    rcStageStates.Set(0u, D3DTSS_COLORARG1, D3DTA_TEXTURE);
    rcStageStates.Set(0u, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
    rcRenderStates.Set(D3DRENDERSTATE_CULLMODE, D3DCULL_NONE);
    rcStageStates.Set(0u, D3DTSS_COLOROP, D3DTOP_SELECTARG2);
    m_cEdges.Draw(piDevice, 0u);
    rcStageStates.Set(0u, D3DTSS_COLOROP, D3DTOP_MODULATE);
    rcRenderStates.Set(D3DRENDERSTATE_ALPHABLENDENABLE, TRUE);
    rcRenderStates.Set(D3DRENDERSTATE_SRCBLEND, D3DBLEND_SRCALPHA);
    rcRenderStates.Set(D3DRENDERSTATE_DESTBLEND, D3DBLEND_INVDESTCOLOR);
    g_pcGfx->m_pcImageMgr->SetCurrentTexture(m_dwTexture, 0, 0);
    for (i = 0u; i < m_cOrder.GetCount(); i++)
      m_acFaces[m_cOrder[i]].Draw(piDevice, 0u);
    rcRenderStates.Set(D3DRENDERSTATE_ALPHABLENDENABLE, FALSE);
  }
}
