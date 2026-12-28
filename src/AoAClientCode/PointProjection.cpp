#line 2 "D:\\dv\\aoa\\src\\AoAClientCode\\PointProjection.cpp"
#if AOA_VERSION >= AOA_2_9_2
#line 2 "C:\\dv\\aoa\\src\\AoAClientCode\\PointProjection.cpp"
#endif
// Turns points in the world into points on the screen
// (original: D:\dv\aoa\src\AoAClientCode\PointProjection.cpp,
// 0x47C2F0-0x47C4D0).
#include "PointProjection.hpp"
#include "AoAAssert.hpp"
#include "AoAGame.h"
#include "Dx7Api.hpp"
#include "GfxMatrix.hpp"
#include "Str.hpp"
#include "WinTypes.hpp"

// FUNCTION: AOA_2_8_0 0x47C2F0
// ??0CPointProjection@@QAE@XZ
CPointProjection::CPointProjection() {
  m_psK = NULL;
  m_uWidth = 0u;
  m_uHeight = 0u;
  m_iCenterX = 0;
  m_iCenterY = 0;
  m_fViewDist = 0;
}

// FUNCTION: AOA_2_8_0 0x47C310
// ?SetSize@CPointProjection@@QAEXII@Z
void CPointProjection::SetSize(unsigned int uWidth, unsigned int uHeight) {
  m_uWidth = uWidth;
  m_iCenterX = uWidth / 2u;
  m_uHeight = uHeight;
  m_iCenterY = uHeight / 2u;
}

// FUNCTION: AOA_2_8_0 0x47C330
// ?Project@CPointProjection@@QAEXPAVCVector@@I_N@Z
void CPointProjection::Project(CVector* pvPoints, unsigned int uCount,
                               bool bPerspective) {
#line 33
  AOA_ASSERT(m_psK);
  CVector vRight, vUp, vDir;
  vRight.x = m_psK->m_aafAxis[0][0];
  vUp.x = m_psK->m_aafAxis[0][1];
  vDir.x = m_psK->m_aafAxis[0][2];
  vRight.y = m_psK->m_aafAxis[1][0];
  vUp.y = m_psK->m_aafAxis[1][1];
  vDir.y = m_psK->m_aafAxis[1][2];
  vRight.z = m_psK->m_aafAxis[2][0];
  vUp.z = m_psK->m_aafAxis[2][1];
  vDir.z = m_psK->m_aafAxis[2][2];
  float fPosX = m_psK->m_vPos.x;
  float fPosY = m_psK->m_vPos.y;
  float fPosZ = m_psK->m_vPos.z;
  for (unsigned int i = 0u; i < uCount; i++) {
    float fX = 0;
    float fY = 0;
    float fDz = pvPoints[i].z - fPosZ;
    float fDy = pvPoints[i].y - fPosY;
    float fDx = pvPoints[i].x - fPosX;
    float fZ = fDx * vDir.x;
    fZ += fDy * vDir.y;
    fZ += fDz * vDir.z;
    if (fZ > 0) {
      fY = fDx * vUp.x;
      fY += fDy * vUp.y;
      fY += fDz * vUp.z;
      fY = -fY;
      fX = fDx * vRight.x;
      fX += fDy * vRight.y;
      fX += fDz * vRight.z;
      if (bPerspective) {
        fX = fX * m_fViewDist / fZ + m_iCenterX;
        fY = fY * m_fViewDist / fZ + m_iCenterY;
      }
    }
    pvPoints[i].x = fX;
    pvPoints[i].y = fY;
    pvPoints[i].z = fZ;
  }
}
