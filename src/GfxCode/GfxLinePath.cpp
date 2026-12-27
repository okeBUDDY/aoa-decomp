#line 2 "D:\\dv\\aoa\\src\\GfxCode\\GfxLinePath.cpp"
// Flown paths (original: D:\dv\aoa\src\GfxCode\GfxLinePath.cpp).
#include "Str.hpp"
#include "WinTypes.hpp"
#include <math.h>
#include <d3d.h>
#include "AoAAssert.hpp"
#include "DataStream.hpp"
#include "GfxLinePath.hpp"

#define GFXLINEPATH_VERSION 0x10001     // placeholder name

// FUNCTION: AOA_2_8_0 0x510230
// ??0CGfxLinePath@@QAE@XZ
CGfxLinePath::CGfxLinePath()
{
    m_cPoints.SetSimpleCopy(true);
    m_cPoints.SetGrowBy(100);
    m_iLast = 0;
    m_fMinCos = (float)cos(5.0f * 0.0174532925f);
    m_fUnk20 = 1.0f;
    m_fUnk24 = 10.0f;
    m_dwMaxSpan = 500;
    m_dwMaxAge = 8000;
    m_dwLastTrim = 0;
}

// FUNCTION: AOA_2_8_0 0x510290
// ?SetLimits@CGfxLinePath@@QAEXMK@Z
void CGfxLinePath::SetLimits(float fBend, DWORD dwMaxSpan)
{
    m_fMinCos = (float)cos(fBend);
    m_dwMaxSpan = dwMaxSpan;
}

// FUNCTION: AOA_2_8_0 0x5102b0
// ?Clear@CGfxLinePath@@QAEXXZ
void CGfxLinePath::Clear()
{
    m_iCur = 0;
    m_iLast = 0;
    m_cPoints.Empty();
}

// FUNCTION: AOA_2_8_0 0x5102d0
// ?Write@CGfxLinePath@@UAEXAAVCDataStream@@@Z
void CGfxLinePath::Write(CDataStream& rcStream)
{
    rcStream.Write((uint32)GFXLINEPATH_VERSION);
    uint32 uCount = m_cPoints.GetCount();
    rcStream.Write(uCount);
    if (uCount != 0)
    {
        for (uint32 i = 0; i < uCount; i++)
        {
            SLinePathPoint& rsPoint = m_cPoints[i];
            rcStream.Write((uint32)rsPoint.m_dwTime);
            rcStream.Write((const CXYZ_f&)rsPoint.m_vPos);
        }
    }
}

// FUNCTION: AOA_2_8_0 0x5104f0
// ?Read@CGfxLinePath@@UAEXAAVCDataStream@@@Z
void CGfxLinePath::Read(CDataStream& rcStream)
{
    uint32 uVersion;
    rcStream.Read(uVersion);
    if ((uVersion & 0xffff0000) == (GFXLINEPATH_VERSION & 0xffff0000))
    {
        Clear();
        if ((uVersion & 0xffff) >= 1)
        {
            uint32 uCount;
            rcStream.Read(uCount);
            if (uCount != 0)
            {
                for (uint32 i = 0; i < uCount; i++)
                {
                    uint32 uTime;
                    CVector vPos;
                    rcStream.Read(uTime);
                    rcStream.Read((CXYZ_f&)vPos);
                    AddPoint(vPos, uTime);
                }
            }
        }
    }
}

// FUNCTION: AOA_2_8_0 0x510740
// ?GetCountSince@CGfxLinePath@@QAEHKPAH@Z
int CGfxLinePath::GetCountSince(DWORD dwTime, int* piFirst)
{
    int iCount = m_cPoints.GetCount();
    if (iCount == 0)
        return iCount;
    if (dwTime == 0)
    {
        if (piFirst != NULL)
            *piFirst = 0;
        return iCount;
    }
    int iFound = 0;
    for (int i = iCount - 1; i >= 0; i--, iFound++)
    {
        if (m_cPoints[i].m_dwTime < dwTime)
        {
            if (piFirst != NULL && iFound != 0)
                *piFirst = i;
            return iFound + 1;
        }
    }
    if (piFirst != NULL)
        *piFirst = 0;
    return iCount;
}

// FUNCTION: AOA_2_8_0 0x5107c0
// ?AddPoint@CGfxLinePath@@QAEPAUSLinePathPoint@@ABVCVector@@K@Z
// vDir.y is written through a reference in the last two places; the exe reads it back from memory there.
SLinePathPoint* CGfxLinePath::AddPoint(const CVector& rvPos, DWORD dwTime)
{
    if (dwTime - m_dwLastTrim > m_dwMaxAge / 2)
    {
        int iOld = 0;
        for (uint32 i = 0; i < m_cPoints.GetCount(); i++)
        {
            if (dwTime - m_cPoints[i].m_dwTime <= m_dwMaxAge)
                break;
            iOld++;
        }
        if (iOld > 0)
            m_cPoints.Remove(0, iOld - 1);
        int iCount = m_cPoints.GetCount();
        if (m_iLast >= iCount)
            m_iLast = iCount > 0 ? iCount - 1 : 0;
        m_dwLastTrim = dwTime;
    }

    uint32 uCount = m_cPoints.GetCount();
    if (uCount == 0)
    {
        SLinePathPoint* psFirst = &m_cPoints[m_cPoints.Add(1, NULL)];
        psFirst->m_vPos = rvPos;
        psFirst->m_vDir.Clear();
        psFirst->m_fLength = 0.0f;
        psFirst->m_dwSpan = 0;
        psFirst->m_dwTime = dwTime;
        psFirst->m_fCos = 1.0f;
        return psFirst;
    }

    SLinePathPoint* psLast = &m_cPoints[uCount - 1];
    CVector vDir(rvPos.x - psLast->m_vPos.x, rvPos.y - psLast->m_vPos.y,
        rvPos.z - psLast->m_vPos.z);
    float fMagnitude = vDir.GetLenDot();
    if (fMagnitude < 0.01f)
    {
        psLast->m_dwSpan += dwTime - psLast->m_dwTime;
        psLast->m_dwTime = dwTime;
        return psLast;
    }

    SLinePathPoint* psNew;
    DWORD dwBefore;
    float fCos;
    float& rfY = vDir.y;
    if (m_iLast != 0)
    {
#line 300
        AOA_ASSERT(fMagnitude);
        vDir /= fMagnitude;
        fCos = vDir.Dot(psLast->m_vDir);
        bool bNew = fCos < m_fMinCos || dwTime - psLast->m_dwTime > m_dwMaxSpan;
        if (bNew)
        {
            dwBefore = psLast->m_dwTime;
            m_iLast = m_cPoints.Add(1, NULL);
            psNew = &m_cPoints[m_iLast];
            psNew->m_dwTime = dwTime;
        }
        else
        {
            // still the same line: move its end
            SLinePathPoint* psStart = &m_cPoints[m_iLast - 1];
            psNew = psLast;
            dwBefore = psStart->m_dwTime;
            float fX = rvPos.x - psStart->m_vPos.x;
            vDir.x = fX;
            rfY = rvPos.y - psStart->m_vPos.y;
            vDir.z = rvPos.z - psStart->m_vPos.z;
            fMagnitude = vDir.GetLenDot();
#line 339
            AOA_ASSERT(fMagnitude);
            vDir /= fMagnitude;
            fCos = vDir.Dot(psStart->m_vDir);
        }
    }
    else
    {
        dwBefore = psLast->m_dwTime;
        m_iLast = m_cPoints.Add(1, NULL);
        psNew = &m_cPoints[m_iLast];
        psNew->m_dwTime = dwTime;
        float fX = rvPos.x - psLast->m_vPos.x;
        vDir.x = fX;
        rfY = rvPos.y - psLast->m_vPos.y;
        vDir.z = rvPos.z - psLast->m_vPos.z;
        fMagnitude = vDir.GetLenDot();
#line 356
        AOA_ASSERT(fMagnitude);
        vDir /= fMagnitude;
        fCos = 1.0f;
    }
    psNew->m_vPos = rvPos;
    psNew->m_fCos = fCos;
    psNew->m_vDir = vDir;
    psNew->m_dwSpan = dwTime - dwBefore;
    psNew->m_fLength = fMagnitude;
    return psNew;
}

// TEMPLATE: AOA_2_8_0 0x510c20
// ?Add@?$CVarArray@USLinePathPoint@@@@QAEIIPBUSLinePathPoint@@@Z
