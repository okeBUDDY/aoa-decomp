// The path that something has flown, as points joined by lines
// (original: D:\dv\aoa\src\GfxCode\GfxLinePath.cpp, 0x510230-0x510c20).
// Placeholder names.
#ifndef GFXLINEPATH_HPP
#define GFXLINEPATH_HPP

#include "VarArray.hpp"
#include "GfxVector.hpp"

class CDataStream;

struct SLinePathPoint
{
    CVector m_vPos;                 // +0x00
    DWORD   m_dwTime;               // +0x0c
    DWORD   m_dwSpan;               // +0x10 time since the point before
    CVector m_vDir;                 // +0x14 direction from the point before
    float   m_fLength;              // +0x20 distance from the point before
    float   m_fCos;                 // +0x24 of the bend at the point before
};

// VTABLE: AOA_2_8_0 0x59ee40
class CGfxLinePath
{
public:
    CGfxLinePath();
    virtual void Write(CDataStream& rcStream);
    virtual void Read(CDataStream& rcStream);

    void SetLimits(float fBend, DWORD dwMaxSpan);
    void Clear();
    // the number of points up to and with the last one before dwTime
    int GetCountSince(DWORD dwTime, int* piFirst);
    SLinePathPoint* AddPoint(const CVector& rvPos, DWORD dwTime);

    // walking the points; NULL past either end
    SLinePathPoint* GetCur() { return m_iCur < (int)m_cPoints.GetCount() ? &m_cPoints[m_iCur] : NULL; }
    SLinePathPoint* GetAt(int iIndex)
    {
        if (iIndex >= (int)m_cPoints.GetCount())
            return NULL;
        m_iCur = iIndex;
        return &m_cPoints[iIndex];
    }
    SLinePathPoint* GetLast()
    {
        if (m_cPoints.GetCount() == 0)
            return NULL;
        m_iCur = m_cPoints.GetCount() - 1;
        return &m_cPoints[m_iCur];
    }
    SLinePathPoint* GetNext()
    {
        m_iCur++;
        return GetCur();
    }
    SLinePathPoint* GetPrev()
    {
        if (m_iCur <= 0 || m_iCur >= (int)m_cPoints.GetCount())
            return NULL;
        m_iCur--;
        return &m_cPoints[m_iCur];
    }

    CVarArray<SLinePathPoint> m_cPoints;  // +0x04
    int   m_iLast;                  // +0x18
    float m_fMinCos;                // +0x1c a sharper bend starts a new line
    float m_fUnk20;
    float m_fUnk24;
    int   m_iCur;                   // +0x28 the point that GetNext and GetPrev go on from
    DWORD m_dwMaxSpan;              // +0x2c a longer line is ended
    DWORD m_dwMaxAge;               // +0x30 older points are removed
    DWORD m_dwLastTrim;             // +0x34 when they last were
};

#endif
