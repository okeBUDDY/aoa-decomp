// See StarMap.hpp.
#include "StarMap.hpp"
#include <math.h>
#include "Random.hpp"
#include "Str.hpp"
#include "WinTypes.hpp"

#define STAR_COUNT 3000
#define STAR_DIST 10000
// the coordinate that follows from the two random ones, in turn
#define STARAXIS_Z 0
#define STARAXIS_Y 1
#define STARAXIS_X 2
#define STAR_GRAY_MIN 25  // the red of a common star; green and blue go with it
#define STAR_GRAY_MAX 85
#define STAR_LESS_GREEN 9
#define STAR_MORE_GREEN 7
#define STAR_LESS_BLUE 4
#define STAR_MORE_BLUE 20
#define BRIGHT_STAR_IN 50  // one in so many
#define BRIGHTER_STAR_IN 100
#define BRIGHTEST_STAR_IN 500
#define BRIGHTEST_STAR_SCALE 4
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

// Spreads the stars over a sphere around the player. Two coordinates are random
// and the third follows from the distance; this one is z, y and x in turn.
// FUNCTION: AOA_2_8_0 0x47CC10
// ?MakeStars@CStarMap@@QAEXXZ
void CStarMap::MakeStars() {
  float fX, fY, fZ, fLeft;
  int iFlip;
  m_cStars.SetSize(STAR_COUNT);
  m_cPoints.SetSize(STAR_COUNT);
  int iAxis = STARAXIS_Z;
  for (int i = 0; i < STAR_COUNT; i++) {
    switch (iAxis++) {
      case STARAXIS_Z:
        do {
          fX = g_pcRandom->RandInt(-STAR_DIST, STAR_DIST);
          fY = g_pcRandom->RandInt(-STAR_DIST, STAR_DIST);
          fLeft = (float)STAR_DIST * STAR_DIST - SQ(fX) - SQ(fY);
        } while (fLeft < 0);
        fZ = sqrt(fLeft);
        iFlip = g_pcRandom->RandUpTo(1);
        if (iFlip == 1) fZ = -fZ;
        break;
      case STARAXIS_Y:
        do {
          fX = g_pcRandom->RandInt(-STAR_DIST, STAR_DIST);
          fZ = g_pcRandom->RandInt(-STAR_DIST, STAR_DIST);
          fLeft = (float)STAR_DIST * STAR_DIST - SQ(fX) - SQ(fZ);
        } while (fLeft < 0);
        fY = sqrt(fLeft);
        iFlip = g_pcRandom->RandUpTo(1);
        if (iFlip == 1) fY = -fY;
        break;
      case STARAXIS_X:
        do {
          fZ = g_pcRandom->RandInt(-STAR_DIST, STAR_DIST);
          fY = g_pcRandom->RandInt(-STAR_DIST, STAR_DIST);
          fLeft = (float)STAR_DIST * STAR_DIST - SQ(fZ) - SQ(fY);
        } while (fLeft < 0);
        fX = sqrt(fLeft);
        iFlip = g_pcRandom->RandUpTo(1);
        if (iFlip == 1) fX = -fX;
        iAxis = STARAXIS_Z;
        break;
    }
    m_cStars[i].m_vPos.x = fX;
    m_cStars[i].m_vPos.y = fY;
    m_cStars[i].m_vPos.z = fZ;
    m_cPoints.m_pacList[i].m_iX = (int)(fX + 0.5f);
    m_cPoints.m_pacList[i].m_iY = (int)(fY + 0.5f);
    m_cPoints.m_pacList[i].m_iZ = (int)(fZ + 0.5f);

    // Nearly gray, and now and then a bright one. The largest factor can go
    // past 255, and then only the low byte is left (the original's slip).
    int iRed = g_pcRandom->RandInt(STAR_GRAY_MIN, STAR_GRAY_MAX);
    int iGreen =
        g_pcRandom->RandInt(iRed - STAR_LESS_GREEN, iRed + STAR_MORE_GREEN);
    int iBlue =
        g_pcRandom->RandInt(iRed - STAR_LESS_BLUE, iRed + STAR_MORE_BLUE);
    if (iGreen < 0) iGreen = 0;
    if (iBlue < 0) iBlue = 0;
    if (g_pcRandom->RandUpTo(BRIGHT_STAR_IN) == BRIGHT_STAR_IN) {
      iRed = (int)(iRed * BRIGHT_STAR_SCALE);
      iGreen = (int)(iGreen * BRIGHT_STAR_SCALE);
      iBlue = (int)(iBlue * BRIGHT_STAR_SCALE);
    }
    if (g_pcRandom->RandUpTo(BRIGHTER_STAR_IN) == BRIGHTER_STAR_IN) {
      iRed = (int)(iRed * BRIGHTER_STAR_SCALE);
      iGreen = (int)(iGreen * BRIGHTER_STAR_SCALE);
      iBlue = (int)(iBlue * BRIGHTER_STAR_SCALE);
    }
    if (g_pcRandom->RandUpTo(BRIGHTEST_STAR_IN) == BRIGHTEST_STAR_IN) {
      iRed *= BRIGHTEST_STAR_SCALE;
      iGreen *= BRIGHTEST_STAR_SCALE;
      iBlue *= BRIGHTEST_STAR_SCALE;
    }
    m_cStars[i].m_dwColor =
        ((((BYTE)iRed << BITS_PER_BYTE) | (BYTE)iGreen) << BITS_PER_BYTE) |
        (BYTE)iBlue;
    m_cPoints.m_pacList[i].m_dwColor = m_cStars[i].m_dwColor;
  }
}

// TEMPLATE: AOA_2_8_0 0x47D0D0
// ?Add@?$CVarArray@USStar@@@@QAEIIPBUSStar@@@Z
