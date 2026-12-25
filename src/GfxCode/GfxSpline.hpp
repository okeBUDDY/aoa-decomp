// A curve between two points (0x48 bytes, 0x50e130-0x50e4bb). Placeholder
// names; the original's file name is unknown.
#ifndef GFXSPLINE_HPP
#define GFXSPLINE_HPP

#include "../UtilCode/VarArray.hpp"
#include "GfxMatrix.hpp"

class CGfxSpline
{
public:
    CGfxSpline();                                        // 0x50e130
    // fills m_cPoints with the ends and m_iSteps points between them
    void SetSteps(int iSteps) { m_iSteps = iSteps; }
    void SetArc(float fX, float fY, float fWidth, float fBend, int iSteps)
    {
        m_vStart.Set(fX - fWidth, fY, 0.0f);
        SetEnd(fX + fWidth, fY, 0.0f);
        m_vStartDir.Set(0.0f, -fBend, 0.0f);
        SetEndDir(0.0f, fBend, 0.0f);
        SetSteps(iSteps);
    }
    void SetEnd(float fX, float fY, float fZ) { m_vEnd.Set(fX, fY, fZ); }
    void SetEndDir(float fX, float fY, float fZ) { m_vEndDir.Set(fX, fY, fZ); }
    CVarArray<CVector>* Build();                         // 0x50e150

    CVector m_vStart;                   // +0x00
    CVector m_vEnd;                     // +0x0c
    CVector m_vStartDir;                // +0x18 how the curve leaves m_vStart
    CVector m_vEndDir;                  // +0x24 and how it reaches m_vEnd
    int     m_iSteps;                   // +0x30
    CVarArray<CVector> m_cPoints;       // +0x34
};

#endif
