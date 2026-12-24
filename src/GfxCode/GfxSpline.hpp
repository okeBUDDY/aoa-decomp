// A curve between two points (0x48 bytes, 0x50e130-0x50e4bb). Placeholder
// names; the original's file name is unknown.
#ifndef GFXSPLINE_HPP
#define GFXSPLINE_HPP

#include "../UtilCode/VarArray.hpp"
#include "GfxMatrix.hpp"

// Outside CVector on purpose: one more member in GfxMatrix.hpp, which AoAGame.h
// includes, swaps two loads in OCStoreDlg.cpp's functions.
inline CVector operator-(const CVector& rvA, const CVector& rvB)
{
    return CVector(rvA.x - rvB.x, rvA.y - rvB.y, rvA.z - rvB.z);
}

class CGfxSpline
{
public:
    CGfxSpline();                                        // 0x50e130
    // fills m_cPoints with the ends and m_iSteps points between them
    CVarArray<CVector>* Build();                         // 0x50e150

    CVector m_vStart;                   // +0x00
    CVector m_vEnd;                     // +0x0c
    CVector m_vStartDir;                // +0x18 how the curve leaves m_vStart
    CVector m_vEndDir;                  // +0x24 and how it reaches m_vEnd
    int     m_iSteps;                   // +0x30
    CVarArray<CVector> m_cPoints;       // +0x34
};

#endif
