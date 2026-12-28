// Curves (0x50E130-0x50E4BB; the original's file name is unknown).

// the headers below need these first
#include <d3d.h>
#include <math.h>
#include "AoAAssert.hpp"
#include "Str.hpp"
#include "WinTypes.hpp"

#include "GfxSpline.hpp"

// FUNCTION: AOA_2_8_0 0x50E130
// ??0CGfxSpline@@QAE@XZ
CGfxSpline::CGfxSpline() : m_cPoints(true) { m_iSteps = 0; }

// FUNCTION: AOA_2_8_0 0x4E9C90
// ??0CVector@@QAE@MMM@Z

// FUNCTION: AOA_2_8_0 0x50E150
// ?Build@CGfxSpline@@QAEPAV?$CVarArray@VCVector@@@@XZ
CVarArray<CVector>* CGfxSpline::Build() {
  int iPoints = m_iSteps + 2;
  m_cPoints.Assign(iPoints, NULL);
  m_cPoints[0u] = m_vStart;
  m_cPoints[iPoints - 1] = m_vEnd;

  CVector vCubic = m_vStart * 2.0f - m_vEnd * 2.0f + m_vStartDir + m_vEndDir;
  CVector vSquare =
      m_vStart * -3.0f + m_vEnd * 3.0f - m_vStartDir * 2.0f - m_vEndDir;
  if (m_iSteps != 0) {
    float fStep = 1.0f / (m_iSteps + 1);
    for (int i = 1; i <= m_iSteps; i++) {
      float fAt = i * fStep;
      float fAtSq = fAt * fAt;
      float fAtCube = fAtSq * fAt;
      m_cPoints[i] =
          vCubic * fAtCube + vSquare * fAtSq + m_vStartDir * fAt + m_vStart;
    }
  }
  return &m_cPoints;
}
