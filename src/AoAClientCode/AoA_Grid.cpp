#line 2 "D:\\dv\\aoa\\src\\AoAClientCode\\AoA_Grid.cpp"
#if AOA_VERSION >= AOA_2_9_2
#line 2 "C:\\dv\\aoa\\src\\AoAClientCode\\AoA_Grid.cpp"
#endif
// D:\dv\aoa\src\AoAClientCode\AoA_Grid.cpp: the points of space around the own
// ship that are in view.

// the headers below need these first
#include "AoAGame.h"
#include "Str.hpp"
#include "TerrainNames.hpp"
#include "WinTypes.hpp"

#include "AoAAssert.hpp"
#include "AoA_Grid.hpp"

// FUNCTION: AOA_2_8_0 0x443B20
// ??0CGridView@@QAE@XZ
CGridView::CGridView() {
  m_psView = NULL;
  m_bChanged = true;
  m_uPoints = 0u;
  m_lSize = 0;
  m_uGranularity = 0u;
}

// FUNCTION: AOA_2_8_0 0x443B60
// ??1CGridView@@QAE@XZ
CGridView::~CGridView() {}

// FUNCTION: AOA_2_8_0 0x443BD0
// ?SetGranularity@CGridView@@QAEXI@Z
void CGridView::SetGranularity(unsigned int uGranularity) {
  if (m_uGranularity != uGranularity) {
    m_uGranularity = uGranularity;
    m_bChanged = true;
    m_uMaxPoints = uGranularity * uGranularity * uGranularity;
    m_cUnusedPoints.Remove(-1, -1);
    m_cPoints.Remove(-1, -1);
    AllocPoints();
  }
}

// FUNCTION: AOA_2_8_0 0x443C70
// ?SetInterval@CGridView@@QAEXJ@Z
void CGridView::SetInterval(long lInterval) {
  m_lInterval = lInterval;
  m_bChanged = true;
}

// FUNCTION: AOA_2_8_0 0x443C80
// ?SetWidth@CGridView@@QAEXH@Z
void CGridView::SetWidth(int iWidth) {
  m_iWidth = iWidth;
  m_iHalfWidth = iWidth / 2;
  m_bChanged = true;
}

// FUNCTION: AOA_2_8_0 0x443CA0
// ?SetHeight@CGridView@@QAEXH@Z
void CGridView::SetHeight(int iHeight) {
  m_iHeight = iHeight;
  m_iHalfHeight = iHeight / 2;
  m_bChanged = true;
}

struct SGridPos {
  long x, y, z;
};

// The points of a grid around the camera that are on the screen, as screen
// positions with their depth. The grid stays where it is in space when the
// camera moves.
// FUNCTION: AOA_2_8_0 0x443CC0
// ?FindPoints@CGridView@@QAEPAVCVector@@XZ
CVector* CGridView::FindPoints() {
#line 192
  AOA_ASSERT(m_lInterval && m_uGranularity);
  m_lSize = m_uGranularity * m_lInterval;
  m_lHalfSize = m_lSize >> 1;

  float f11 = m_psView->m_aafAxis[0][0];
  float f12 = m_psView->m_aafAxis[0][1];
  float f13 = m_psView->m_aafAxis[0][2];
  float f21 = m_psView->m_aafAxis[1][0];
  float f22 = m_psView->m_aafAxis[1][1];
  float f23 = m_psView->m_aafAxis[1][2];
  float f31 = m_psView->m_aafAxis[2][0];
  float f32 = m_psView->m_aafAxis[2][1];
  float f33 = m_psView->m_aafAxis[2][2];
  float fPosX = m_psView->GetPos().x;
  float fPosY = m_psView->GetPos().y;
  float fPosZ = m_psView->GetPos().z;

  SGridPos sMid;
  sMid.x = (long)fPosX / m_lInterval * m_lInterval + (m_lInterval >> 1);
  sMid.y = (long)fPosY / m_lInterval * m_lInterval + (m_lInterval >> 1);
  sMid.z = (long)fPosZ / m_lInterval * m_lInterval + (m_lInterval >> 1);
  long lX = sMid.x - m_lHalfSize;
  long lY = sMid.y - m_lHalfSize;
  long lZ = sMid.z - m_lHalfSize;
  long lEndX = lX + m_lSize;
  long lEndY = lY + m_lSize;
  long lEndZ = lZ + m_lSize;
  m_uPoints = 0u;
  for (long x = lX; x < lEndX; x += m_lInterval) {
    for (long y = lY; y < lEndY; y += m_lInterval) {
      for (long z = lZ; z < lEndZ; z += m_lInterval) {
        float fX = x - fPosX;
        float fY = y - fPosY;
        float fZ = z - fPosZ;
        float fDepth = fX * f13 + fY * f23 + fZ * f33;
        if (fDepth > 0.0f) {
          float fScreenY =
              ((fZ * f32) + (fY * f22) + (fX * f12)) * m_fViewDist / fDepth;
          if (fScreenY > -m_iHalfHeight && fScreenY < m_iHalfHeight) {
            float fScreenX =
                ((fZ * f31) + (fY * f21) + (fX * f11)) * m_fViewDist / fDepth;
            if (fScreenX > -m_iHalfWidth && fScreenX < m_iHalfWidth)
              m_cPoints[m_uPoints++].Set(fScreenX, fScreenY, fDepth);
          }
        }
      }
    }
  }
  return m_cPoints.m_pacList;
}
