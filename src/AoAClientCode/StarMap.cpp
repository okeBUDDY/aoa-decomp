// See StarMap.hpp.
#include "StarMap.hpp"
#include <math.h>
#include "Random.hpp"
#include "Str.hpp"
#include "WinTypes.hpp"

extern CRandom* g_pcRandom;  // 0x5E34EC

#define STAR_COUNT 3000
#define STAR_DIST 10000
#define BRIGHT_STAR_SCALE 1.52
#define BRIGHTER_STAR_SCALE 2.32

// FUNCTION: AOA_2_8_0 0x47CBE0
// ?SetSize@CStarMap@@QAEXHH@Z
void CStarMap::SetSize(int iWidth, int iHeight) {
  m_iWidth = iWidth;
  m_iCenterX = iWidth / 2;
  m_iHeight = iHeight;
  m_iCenterY = iHeight / 2;
}

// FUNCTION: AOA_2_8_0 0x47CC10
// ?MakeStars@CStarMap@@QAEXXZ
void CStarMap::MakeStars() {
  float fX, fY, fZ, fLeft;
  int iFlip;
  m_cStars.SetSize(STAR_COUNT);
  m_cPoints.SetSize(STAR_COUNT);
  int iAxis = 0;
  for (int i = 0; i < STAR_COUNT; i++) {
    switch (iAxis++) {
      case 0:
        do {
          fX = g_pcRandom->RandInt(-STAR_DIST, STAR_DIST);
          fY = g_pcRandom->RandInt(-STAR_DIST, STAR_DIST);
          fLeft = (float)STAR_DIST * STAR_DIST - SQ(fX) - SQ(fY);
        } while (fLeft < 0);
        fZ = sqrt(fLeft);
        iFlip = g_pcRandom->RandUpTo(1);
        if (iFlip == 1) fZ = -fZ;
        break;
      case 1:
        do {
          fX = g_pcRandom->RandInt(-STAR_DIST, STAR_DIST);
          fZ = g_pcRandom->RandInt(-STAR_DIST, STAR_DIST);
          fLeft = (float)STAR_DIST * STAR_DIST - SQ(fX) - SQ(fZ);
        } while (fLeft < 0);
        fY = sqrt(fLeft);
        iFlip = g_pcRandom->RandUpTo(1);
        if (iFlip == 1) fY = -fY;
        break;
      case 2:
        do {
          fZ = g_pcRandom->RandInt(-STAR_DIST, STAR_DIST);
          fY = g_pcRandom->RandInt(-STAR_DIST, STAR_DIST);
          fLeft = (float)STAR_DIST * STAR_DIST - SQ(fZ) - SQ(fY);
        } while (fLeft < 0);
        fX = sqrt(fLeft);
        iFlip = g_pcRandom->RandUpTo(1);
        if (iFlip == 1) fX = -fX;
        iAxis = 0;
        break;
    }
    m_cStars[i].m_vPos.x = fX;
    m_cStars[i].m_vPos.y = fY;
    m_cStars[i].m_vPos.z = fZ;
    m_cPoints.m_pacList[i].m_iX = (int)(fX + 0.5f);
    m_cPoints.m_pacList[i].m_iY = (int)(fY + 0.5f);
    m_cPoints.m_pacList[i].m_iZ = (int)(fZ + 0.5f);

    // nearly gray, and now and then a bright one
    int iRed = g_pcRandom->RandInt(25, 85);
    int iGreen = g_pcRandom->RandInt(iRed - 9, iRed + 7);
    int iBlue = g_pcRandom->RandInt(iRed - 4, iRed + 20);
    if (iGreen < 0) iGreen = 0;
    if (iBlue < 0) iBlue = 0;
    if (g_pcRandom->RandUpTo(50) == 50) {
      iRed = (int)(iRed * BRIGHT_STAR_SCALE);
      iGreen = (int)(iGreen * BRIGHT_STAR_SCALE);
      iBlue = (int)(iBlue * BRIGHT_STAR_SCALE);
    }
    if (g_pcRandom->RandUpTo(100) == 100) {
      iRed = (int)(iRed * BRIGHTER_STAR_SCALE);
      iGreen = (int)(iGreen * BRIGHTER_STAR_SCALE);
      iBlue = (int)(iBlue * BRIGHTER_STAR_SCALE);
    }
    if (g_pcRandom->RandUpTo(500) == 500) {
      iRed *= 4;
      iGreen *= 4;
      iBlue *= 4;
    }
    m_cStars[i].m_dwColor =
        ((((BYTE)iRed << 8) | (BYTE)iGreen) << 8) | (BYTE)iBlue;
    m_cPoints.m_pacList[i].m_dwColor = m_cStars[i].m_dwColor;
  }
}

// TEMPLATE: AOA_2_8_0 0x47D0D0
// ?Add@?$CVarArray@USStar@@@@QAEIIPBUSStar@@@Z
