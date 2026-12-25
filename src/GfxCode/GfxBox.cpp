// A bounding box with its sphere (original:
// D:\dv\aoa\Src\GfxCode\GfxBox.cpp).
#include "../AoAClientCode/StdAfx.h"
#include "../UtilCode/AoAAssert.hpp"
#include "../UtilCode/DataStream.hpp"
#include "../DirectXCode/Dx7Api.hpp"
#include "GfxBox.hpp"

// FUNCTION: 0x4f7350 ?Reset@CGfxBox@@QAEXXZ
void CGfxBox::Reset()
{
    m_vMin.x = 0;
    m_vMin.y = 0;
    m_vMin.z = 0;
    m_vMax.x = 0;
    m_vMax.y = 0;
    m_vMax.z = 0;
    m_dwSet = 0;
    m_fRadius = 0;
    m_vCenter.x = 0;
    m_vCenter.y = 0;
    m_vCenter.z = 0;
}

// FUNCTION: 0x4f7380 ?Set@CGfxBox@@QAEXPBU_D3DVECTOR@@0@Z
void CGfxBox::Set(const D3DVECTOR* pvMin, const D3DVECTOR* pvMax)
{
    *(D3DVECTOR*)&m_vMin = *pvMin;
    *(D3DVECTOR*)&m_vMax = *pvMax;
    Normalize();
}

// FUNCTION: 0x4f73c0 ?Normalize@CGfxBox@@QAEXXZ
// Near miss: the exe sets the four flags before it makes room on the stack.
void CGfxBox::Normalize()
{
    m_dwSet = 0x01010101;
    if (m_vMax.x < m_vMin.x)
    {
        float fTemp = m_vMin.x;
        m_vMin.x = m_vMax.x;
        m_vMax.x = fTemp;
    }
    if (m_vMax.y < m_vMin.y)
    {
        float fTemp = m_vMin.y;
        m_vMin.y = m_vMax.y;
        m_vMax.y = fTemp;
    }
    if (m_vMax.z < m_vMin.z)
    {
        float fTemp = m_vMin.z;
        m_vMin.z = m_vMax.z;
        m_vMax.z = fTemp;
    }
    UpdateCenter();
}

// FUNCTION: 0x4f74c0 ?GetCorners@CGfxBox@@QAEXAAV?$CVarArray@VCVector@@@@@Z
void CGfxBox::GetCorners(CVarArray<CVector>& rcPoints)
{
    if (rcPoints.m_uCount < 8)
        rcPoints.Add(8 - rcPoints.m_uCount, NULL);
    rcPoints[0] = m_vMax;
    rcPoints[1] = m_vMin;
    rcPoints[2].Set(m_vMin.x, m_vMax.y, m_vMax.z);
    rcPoints[5].Set(m_vMax.x, m_vMin.y, m_vMax.z);
    rcPoints[6].Set(m_vMax.x, m_vMax.y, m_vMin.z);
    rcPoints[3].Set(m_vMax.x, m_vMin.y, m_vMin.z);
    rcPoints[4].Set(m_vMin.x, m_vMax.y, m_vMin.z);
    rcPoints[7].Set(m_vMin.x, m_vMin.y, m_vMax.z);
}

// FUNCTION: 0x4f75a0 ?GetCrossCorners@CGfxBox@@QAEXAAV?$CVarArray@VCVector@@@@@Z
void CGfxBox::GetCrossCorners(CVarArray<CVector>& rcPoints)
{
    if (rcPoints.m_uCount < 8)
        rcPoints.Add(8 - rcPoints.m_uCount, NULL);
    rcPoints[0].Set(m_vCenter.x, m_vMax.y, m_vMin.z);
    rcPoints[1].Set(m_vCenter.x, m_vMax.y, m_vMax.z);
    rcPoints[2].Set(m_vCenter.x, m_vMin.y, m_vMax.z);
    rcPoints[3].Set(m_vCenter.x, m_vMin.y, m_vMin.z);
    rcPoints[4].Set(m_vMin.x, m_vMax.y, m_vCenter.z);
    rcPoints[5].Set(m_vMax.x, m_vMax.y, m_vCenter.z);
    rcPoints[6].Set(m_vMax.x, m_vMin.y, m_vCenter.z);
    rcPoints[7].Set(m_vMin.x, m_vMin.y, m_vCenter.z);
}

// FUNCTION: 0x4f7680 ?AddX@CGfxBox@@QAEXM@Z
void CGfxBox::AddX(float fX)
{
    bool bChanged = false;
    if (!m_abSet[0] || m_vMax.x < fX)
    {
        m_vMax.x = fX;
        bChanged = true;
    }
    if (!m_abSet[0] || m_vMin.x > fX)
    {
        m_vMin.x = fX;
        bChanged = true;
    }
    m_abSet[0] = true;
    if (bChanged)
        UpdateCenter();
}

// FUNCTION: 0x4f7770 ?AddY@CGfxBox@@QAEXM@Z
void CGfxBox::AddY(float fY)
{
    bool bChanged = false;
    if (!m_abSet[1] || m_vMax.y < fY)
    {
        m_vMax.y = fY;
        bChanged = true;
    }
    if (!m_abSet[1] || m_vMin.y > fY)
    {
        m_vMin.y = fY;
        bChanged = true;
    }
    m_abSet[1] = true;
    if (bChanged)
        UpdateCenter();
}

// FUNCTION: 0x4f7860 ?AddZ@CGfxBox@@QAEXM@Z
void CGfxBox::AddZ(float fZ)
{
    bool bChanged = false;
    if (!m_abSet[2] || m_vMax.z < fZ)
    {
        m_vMax.z = fZ;
        bChanged = true;
    }
    if (!m_abSet[2] || m_vMin.z > fZ)
    {
        m_vMin.z = fZ;
        bChanged = true;
    }
    m_abSet[2] = true;
    if (bChanged)
        UpdateCenter();
}

// FUNCTION: 0x4f7950 ?AddPoint@CGfxBox@@QAEXPBU_D3DVECTOR@@@Z
void CGfxBox::AddPoint(const D3DVECTOR* pvPoint)
{
    AddX(pvPoint->x);
    AddY(pvPoint->y);
    AddZ(pvPoint->z);
}

// FUNCTION: 0x4f7b70 ?Inflate@CGfxBox@@QAEXMMM@Z
void CGfxBox::Inflate(float fX, float fY, float fZ)
{
    m_vMin.x -= fX;
    m_vMin.y -= fY;
    m_vMin.z -= fZ;
    float fNewX = m_vMax.x + fX;
    m_vMax.x = fNewX;
    float fNewY = m_vMax.y + fY;
    m_vMax.y = fNewY;
    float fNewZ = m_vMax.z + fZ;
    m_vMax.z = fNewZ;
    UpdateCenter();
}

// FUNCTION: 0x4f7c60 ?Scale@CGfxBox@@QAEXMMM@Z
void CGfxBox::Scale(float fX, float fY, float fZ)
{
    m_vMin.x *= fX;
    m_vMin.y *= fY;
    m_vMin.z *= fZ;
    float fNewX = m_vMax.x * fX;
    m_vMax.x = fNewX;
    float fNewY = m_vMax.y * fY;
    m_vMax.y = fNewY;
    float fNewZ = m_vMax.z * fZ;
    m_vMax.z = fNewZ;
    UpdateCenter();
}

// FUNCTION: 0x4f7d50 ?Contains@CGfxBox@@QAE_NMMM@Z
bool CGfxBox::Contains(float fX, float fY, float fZ)
{
    if (fX >= m_vMin.x && fX <= m_vMax.x && fY >= m_vMin.y && fY <= m_vMax.y && fZ >= m_vMin.z && fZ <= m_vMax.z)
        return true;
    return false;
}

// FUNCTION: 0x4f7db0 ?CrossesLine@CGfxBox@@QAE_NABVCVector@@0@Z
bool CGfxBox::CrossesLine(const CVector& rvStart, const CVector& rvEnd)
{
    float fDirX = rvEnd.x - rvStart.x;
    float fDirY = rvEnd.y - rvStart.y;
    float fDirZ = rvEnd.z - rvStart.z;
    float fLen = (float)sqrt(fDirX * fDirX + fDirY * fDirY + fDirZ * fDirZ);
    if (fLen == 0.0f)
        return false;
    fDirX /= fLen;
    fDirY /= fLen;
    fDirZ /= fLen;
    const CVector* pvLow;
    const CVector* pvHigh;
    if (rvStart.x < rvEnd.x)
    {
        pvLow = &rvStart;
        pvHigh = &rvEnd;
    }
    else
    {
        pvHigh = &rvStart;
        pvLow = &rvEnd;
    }
    if (fDirX != 0.0f)
    {
        bool bCrossed = false;
        if (m_vMax.x > pvLow->x && m_vMax.x < pvHigh->x)
        {
            bCrossed = true;
            float fDist = (m_vMax.x - pvLow->x) / fDirX;
            float fY = fDist * fDirY + pvLow->y;
            float fZ = fDist * fDirZ + pvLow->z;
            if (fY >= m_vMin.y && fY <= m_vMax.y && fZ >= m_vMin.z && fZ <= m_vMax.z)
                return true;
        }
        if (m_vMin.x > pvLow->x && m_vMin.x < pvHigh->x)
        {
            float fDist = (m_vMin.x - pvLow->x) / fDirX;
            float fY = fDist * fDirY + pvLow->y;
            float fZ = fDist * fDirZ + pvLow->z;
            if (fY >= m_vMin.y && fY <= m_vMax.y && fZ >= m_vMin.z && fZ <= m_vMax.z)
                return true;
        }
        else if (!bCrossed && (pvLow->x < m_vMin.x || pvHigh->x > m_vMax.x))
            return false;
    }
    if (rvStart.y < rvEnd.y)
    {
        pvLow = &rvStart;
        pvHigh = &rvEnd;
    }
    else
    {
        pvHigh = &rvStart;
        pvLow = &rvEnd;
    }
    if (fDirY != 0.0f)
    {
        bool bCrossed = false;
        if (m_vMax.y > pvLow->y && m_vMax.y < pvHigh->y)
        {
            bCrossed = true;
            float fDist = (m_vMax.y - pvLow->y) / fDirY;
            float fX = fDist * fDirX + pvLow->x;
            float fZ = fDist * fDirZ + pvLow->z;
            if (fX >= m_vMin.x && fX <= m_vMax.x && fZ >= m_vMin.z && fZ <= m_vMax.z)
                return true;
        }
        if (m_vMin.y > pvLow->y && m_vMin.y < pvHigh->y)
        {
            float fDist = (m_vMin.y - pvLow->y) / fDirY;
            float fX = fDist * fDirX + pvLow->x;
            float fZ = fDist * fDirZ + pvLow->z;
            if (fX >= m_vMin.x && fX <= m_vMax.x && fZ >= m_vMin.z && fZ <= m_vMax.z)
                return true;
        }
        else if (!bCrossed && (pvLow->y < m_vMin.y || pvHigh->y > m_vMax.y))
            return false;
    }
    if (rvStart.z < rvEnd.z)
    {
        pvLow = &rvStart;
        pvHigh = &rvEnd;
    }
    else
    {
        pvHigh = &rvStart;
        pvLow = &rvEnd;
    }
    if (fDirZ != 0.0f)
    {
        bool bCrossed = false;
        if (m_vMax.z > pvLow->z && m_vMax.z < pvHigh->z)
        {
            bCrossed = true;
            float fDist = (m_vMax.z - pvLow->z) / fDirZ;
            float fX = fDist * fDirX + pvLow->x;
            float fY = fDist * fDirY + pvLow->y;
            if (fY >= m_vMin.y && fY <= m_vMax.y && fX >= m_vMin.x && fX <= m_vMax.x)
                return true;
        }
        if (m_vMin.z > pvLow->z && m_vMin.z < pvHigh->z)
        {
            float fDist = (m_vMin.z - pvLow->z) / fDirZ;
            float fX = fDist * fDirX + pvLow->x;
            float fY = fDist * fDirY + pvLow->y;
            if (fY >= m_vMin.y && fY <= m_vMax.y && fX >= m_vMin.x && fX <= m_vMax.x)
                return true;
        }
        else if (!bCrossed && (pvLow->z < m_vMin.z || pvHigh->z > m_vMax.z))
            return false;
    }
    return IsInside(rvStart) || IsInside(rvEnd);
}

// FUNCTION: 0x4f82c0 ?HitEllipsoid@CGfxBox@@QAEMPAVCVector@@ABV2@1M_N@Z
// Near miss: the exe keeps more of the sums in memory and calls CVector::Set
// for the vector from the centre.
float CGfxBox::HitEllipsoid(CVector* pcHitPos, const CVector& rvStart, const CVector& rvDir, float fMax, bool bSphere)
{
#line 397 "D:\\dv\\aoa\\Src\\GfxCode\\GfxBox.cpp"
    AOA_ASSERT(pcHitPos);
    float fSizeX = (m_vMax.x - m_vMin.x + 1.0f) * 0.5f;
    float fSizeY = (m_vMax.y - m_vMin.y + 1.0f) * 0.5f;
    float fSizeZ = (m_vMax.z - m_vMin.z + 1.0f) * 0.5f;
    float fRatio = m_fRadius / fSizeZ;
    float fX = 1.0f / (fSizeX * fSizeX);
    float fY = 1.0f / (fSizeY * fSizeY);
    float fZ = 1.0f / (fSizeZ * fSizeZ);
    if (bSphere)
    {
        fRatio *= fRatio;
        fX /= fRatio;
        fY /= fRatio;
        fZ /= fRatio;
    }
    // a quadratic equation for the distance: fA * t * t + 2 * fB * t + fC = 0
    CVector vRel;
    vRel = rvStart - m_vCenter;
    float fDirX = fX * rvDir.x;
    float fDirY = fY * rvDir.y;
    float fDirZ = fZ * rvDir.z;
    float fRelX = vRel.x * fX;
    float fRelY = vRel.y * fY;
    float fRelZ = vRel.z * fZ;
    float fA = fDirX * rvDir.x + fDirY * rvDir.y + fDirZ * rvDir.z;
    float fB = fRelX * rvDir.x + fRelY * rvDir.y + fRelZ * rvDir.z;
    float fDist = -1.0f;
    float fC = vRel.x * fRelX + vRel.y * fRelY + vRel.z * fRelZ - 1.0f;
    float fRoot = fB * fB - fC * fA;
    if (fRoot < 0.0f)
        return -1.0f;
    if (fRoot > 0.0f)
    {
        fRoot = (float)sqrt(fRoot);
        float fScale = 1.0f / fA;
        float fNear = (-fB - fRoot) * fScale;
        float fFar = (fRoot - fB) * fScale;
        if (fNear >= 0.0f)
        {
            if (fNear < fFar)
            {
                if (fNear > fMax)
                    return -1.0f;
                *pcHitPos = rvStart + rvDir * fNear;
                return fNear;
            }
            if (fFar > fMax)
                return -1.0f;
            *pcHitPos = rvStart + rvDir * fFar;
            return fFar;
        }
        if (fFar >= 0.0f)
        {
            if (fFar > fMax)
                return -1.0f;
            *pcHitPos = rvStart + rvDir * fFar;
            return fFar;
        }
    }
    else
    {
        float fHit = -(fB / fA);
        if (fHit >= 0.0f)
        {
            if (fHit > fMax)
                return -1.0f;
            *pcHitPos = rvStart + rvDir * fHit;
            fDist = fHit;
        }
    }
    return fDist;
}

// FUNCTION: 0x4f8730 ?HitSphere@CGfxBox@@QAEMPAVCVector@@ABV2@1M@Z
float CGfxBox::HitSphere(CVector* pcHitPos, const CVector& rvStart, const CVector& rvDir, float fMax)
{
    float fSize = m_vMax.x > m_vMax.y ? m_vMax.x : m_vMax.y;
    if (fSize < m_vMax.z)
        fSize = m_vMax.z;
    CVector vRel = m_vCenter - rvStart;
    float fLen = vRel.GetLength();
    float fAlong = vRel.Dot(rvDir);
    float fRoot = fSize * fSize - (fLen * fLen - fAlong * fAlong);
    if (fRoot < 0.0f)
        return -1.0f;
    float fDist = fAlong - (float)sqrt(fRoot);
    if (fDist > fMax)
        return -1.0f;
    if (pcHitPos)
        *pcHitPos = rvStart + rvDir * fDist;
    return fDist;
}

// CVector::GetDistance, out of line in AddPoint
// FUNCTION: 0x4e9f70 ?GetDistance@CVector@@QBEMABV1@@Z
// FUNCTION: 0x44d380 ??G@YA?AVCVector@@ABV0@0@Z
// FUNCTION: 0x44d3e0 ??YCVector@@QAEAAV0@ABV0@@Z

// FUNCTION: 0x4f8840 ?Write@CGfxBox@@QAEXAAVCDataStream@@@Z
void CGfxBox::Write(CDataStream& rcStream)
{
    rcStream.Write((const CXYZ_f&)m_vMin);
    rcStream.Write((const CXYZ_f&)m_vMax);
}

// FUNCTION: 0x4f8950 ?Read@CGfxBox@@QAEXAAVCDataStream@@@Z
void CGfxBox::Read(CDataStream& rcStream)
{
    rcStream.Read((CXYZ_f&)m_vMin);
    rcStream.Read((CXYZ_f&)m_vMax);
    Normalize();
}
// FUNCTION: 0x441de0 ?Add@?$CVarArray@VCVector@@@@QAEIIPBVCVector@@@Z
