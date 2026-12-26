// Curves (0x50e130-0x50e4bb; the original's file name is unknown).
#include "../AoAClientCode/StdAfx.h"
#include <math.h>
#include "../UtilCode/AoAAssert.hpp"
#include "../DirectXCode/Dx7Api.hpp"
#include "GfxSpline.hpp"

// FUNCTION: 0x50e130 ??0CGfxSpline@@QAE@XZ
CGfxSpline::CGfxSpline()
    : m_cPoints(true)
{
    m_iSteps = 0;
}

// FUNCTION: 0x4e9c90 ??0CVector@@QAE@MMM@Z

// In GfxMatrix.cpp. The sums in the loop are calls that VC6 could not expand, so they are not operator+, although the
// linker folded the two into one (0x44d350). The name is a guess.
CVector AddVectors(const CVector& rvA, const CVector& rvB);

// FUNCTION: 0x50e150 ?Build@CGfxSpline@@QAEPAV?$CVarArray@VCVector@@@@XZ
CVarArray<CVector>* CGfxSpline::Build()
{
    int iPoints = m_iSteps + 2;
    m_cPoints.SetSize(iPoints);
    m_cPoints[0] = m_vStart;
    m_cPoints[iPoints - 1] = m_vEnd;

    CVector vCubic = m_vStart * 2.0f - m_vEnd * 2.0f + m_vStartDir + m_vEndDir;
    CVector vSquare = m_vStart * -3.0f + m_vEnd * 3.0f - m_vStartDir * 2.0f - m_vEndDir;
    if (m_iSteps != 0)
    {
        float fStep = 1.0f / (m_iSteps + 1);
        for (int i = 1; i <= m_iSteps; i++)
        {
            float f = i * fStep;
            float f2 = f * f;
            float f3 = f2 * f;
            m_cPoints[i] = AddVectors(AddVectors(AddVectors(vCubic * f3, vSquare * f2), m_vStartDir * f), m_vStart);
        }
    }
    return &m_cPoints;
}
