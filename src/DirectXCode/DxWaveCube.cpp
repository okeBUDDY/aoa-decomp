// The cube around a part of space, plain or with waves on its sides.
#include "../AoAClientCode/StdAfx.h"
#include "../UtilCode/LogFile.hpp"
#include <math.h>
#include <d3d.h>
#include "DxWaveCube.hpp"

#define PI 3.1415926f

inline float GetPointDistance(const CVector& rvPos, float fX, float fY, float fZ)
{
    float fDX = rvPos.x - fX;
    float fDY = rvPos.y - fY;
    float fDZ = rvPos.z - fZ;
    float fXX = fDX * fDX;
    float fYY = fDY * fDY;
    float fZZ = fDZ * fDZ;
    return (float)sqrt(fXX + fYY + fZZ);
}

// the length of a line on a side
inline float GetSideLength(float fX, float fY)
{
    float fXX = fX * fX;
    float fYY = fY * fY;
    return (float)sqrt(fXX + fYY);
}

inline void SetUV(SFVFUV& r, float f) { r.u = f; r.v = f; }
inline void SetPair(SFVFUV& r, float u, float v) { r.u = u; r.v = v; }
inline void SetPair(SIZE& r, long u, long v) { r.cx = u; r.cy = v; }
inline SGfxColor MakeCubeColor(BYTE ucAlpha)
{
    SGfxColor sColor;
    sColor.m_ucRed = 0x0a;
    sColor.m_ucGreen = 0x23;
    sColor.m_ucBlue = 0x5d;
    sColor.m_ucAlpha = ucAlpha;
    return sColor;
}

// FUNCTION: 0x55ff40 ??0CDxWaveCube@@QAE@XZ
CDxWaveCube::CDxWaveCube()
{
    m_sSize.u = 1000.0f;
    m_sSize.v = 1000.0f;
    m_sSegments.cx = 23;
    m_sSegments.cy = 23;
    m_cOrder.SetSimpleCopy(true);
    m_cOrder.SetGrowBy(ceFaceCount);
    m_uAlpha = 0;
    m_dwTexture = 0;
    for (int i = 0; i < ceFaceCount; i++)
        m_acFaces[i].Setup(false, true, false, 1);
    m_vCenter.x = 0.0f;
    m_vCenter.y = 0.0f;
    m_vCenter.z = 0.0f;
    m_cBox.Reset();
    m_dwTime = 0;
    m_eType = ceTypeSimple;
}

// FUNCTION: 0x560050 ?LoadTexture@CDxWaveCube@@QAEXXZ
void CDxWaveCube::LoadTexture()
{
    if (m_eType == ceTypeWavy)
        m_dwTexture = g_pDx7Api->m_pImageMgr->Load("technotexture.tga", 0, 0, 0);
}

// FUNCTION: 0x560080 ?Update@CDxWaveCube@@QAEXPAUSView@CDx7Api@@@Z
void CDxWaveCube::Update(CDx7Api::SView* psView)
{
    switch (m_eType)
    {
    case ceTypeSimple:
        UpdateSimple(psView);
        break;
    case ceTypeWavy:
        UpdateWavy(psView);
        break;
    }
}

// FUNCTION: 0x5600b0 ?InitSimple@CDxWaveCube@@QAEXPBVCGfxBox@@@Z
void CDxWaveCube::InitSimple(const CGfxBox* pcBox)
{
    m_eType = ceTypeSimple;
    SetPair(m_sSize, pcBox->m_vMax.x - pcBox->m_vMin.x + 1.0f, pcBox->m_vMax.x - pcBox->m_vMin.x + 1.0f);
    g_cLog.Printf("(CDxWaveCube:InitSimple) Size (%.2f)", m_sSize.u);
    SetPair(m_sSegments, 1, 1);
    m_cOrder.Empty();
    int i;
    for (i = 0; i < ceFaceCount; i++)
    {
        m_acFaces[i].Setup(false, true, false, 0);
        m_acFaces[i].Clear(true);
    }
    float fEdge = m_sSize.u * (2.0f / 23.0f);
    m_vCenter = (pcBox->m_vMax - pcBox->m_vMin) * 0.5f + pcBox->m_vMin;
    m_sSize.u -= fEdge;
    m_sSize.v -= fEdge;
    m_acFaces[0].AddGrid(CVector(pcBox->GetMin().x, m_vCenter.y, m_vCenter.z), CVector(0.0f, 0.0f, -1.0f), CVector(0.0f, 1.0f, 0.0f), m_sSize, m_sSegments);
    m_acFaces[1].AddGrid(CVector(pcBox->m_vMax.x, m_vCenter.y, m_vCenter.z), CVector(0.0f, 0.0f, 1.0f), CVector(0.0f, 1.0f, 0.0f), m_sSize, m_sSegments);
    m_acFaces[2].AddGrid(CVector(m_vCenter.x, m_vCenter.y, pcBox->m_vMax.z), CVector(-1.0f, 0.0f, 0.0f), CVector(0.0f, 1.0f, 0.0f), m_sSize, m_sSegments);
    m_acFaces[3].AddGrid(CVector(m_vCenter.x, m_vCenter.y, pcBox->GetMin().z), CVector(1.0f, 0.0f, 0.0f), CVector(0.0f, 1.0f, 0.0f), m_sSize, m_sSegments);
    m_acFaces[4].AddGrid(CVector(m_vCenter.x, pcBox->m_vMax.y, m_vCenter.z), CVector(1.0f, 0.0f, 0.0f), CVector(0.0f, 0.0f, 1.0f), m_sSize, m_sSegments);
    m_acFaces[5].AddGrid(CVector(m_vCenter.x, pcBox->GetMin().y, m_vCenter.z), CVector(1.0f, 0.0f, 0.0f), CVector(0.0f, 0.0f, -1.0f), m_sSize, m_sSegments);
    m_sSize.u += fEdge;
    m_sSize.v += fEdge;
    m_cBox = *pcBox;
    for (i = 0; i < ceFaceCount; i++)
    {
        SGfxColor sColor;
        sColor.Set(0x0a, 0x23, 0x5d, 0);
        GetFace(i).SetAllColors(sColor);
    }
    if (GetFace(0).HasTex())
    {
        float fSegments = m_sSegments.cx + 1.0f;
        for (i = 0; i < ceFaceCount; i++)
        {
            CGfxList& rcFace = GetFace(i);
            float* pfUV = rcFace.GetUV(0);
            unsigned int uStride = rcFace.GetStride();
            for (int iY = 0; iY <= m_sSegments.cy; iY++)
            {
                float fV = iY * 3.0f / fSegments;
                for (int iX = 0; iX <= m_sSegments.cx; iX++)
                {
                    pfUV[1] = fV;
                    pfUV[0] = iX * 3.0f / fSegments;
                    pfUV += uStride;
                }
            }
        }
    }
    m_dwTime = 0;
}

// FUNCTION: 0x560600 ?UpdateSimple@CDxWaveCube@@QAEXPAUSView@CDx7Api@@@Z
void CDxWaveCube::UpdateSimple(CDx7Api::SView* psView)
{
    if (m_dwTime && psView->m_dwTime - m_dwTime < ceUpdateTime)
        return;
    m_cOrder.Empty();
    unsigned int uDist = (unsigned int)((const CVector&)psView->m_vPos).GetDistance(m_vCenter);
    if (uDist > ceMaxDist)
        return;
    unsigned int uRange = (unsigned int)m_sSize.u * 4 + 100;
    unsigned int uAlpha;
    if (uDist > uRange)
        uAlpha = 0;
    else
        uAlpha = ceMaxAlpha - uDist * ceMaxAlpha / uRange;
    float fHalf = m_sSize.u * 0.5f;
    float afDist[ceFaceCount];
    afDist[2] = GetPointDistance((const CVector&)psView->m_vPos, m_vCenter.x, m_vCenter.y, m_vCenter.z + fHalf);
    afDist[3] = GetPointDistance((const CVector&)psView->m_vPos, m_vCenter.x, m_vCenter.y, m_vCenter.z - fHalf);
    afDist[0] = GetPointDistance((const CVector&)psView->m_vPos, m_vCenter.x - fHalf, m_vCenter.y, m_vCenter.z);
    afDist[1] = GetPointDistance((const CVector&)psView->m_vPos, m_vCenter.x + fHalf, m_vCenter.y, m_vCenter.z);
    afDist[4] = GetPointDistance((const CVector&)psView->m_vPos, m_vCenter.x, m_vCenter.y + fHalf, m_vCenter.z);
    afDist[5] = GetPointDistance((const CVector&)psView->m_vPos, m_vCenter.x, m_vCenter.y - fHalf, m_vCenter.z);
    m_cOrder.SetSize(ceFaceCount);
    int i;
    for (i = 0; i < ceFaceCount; i++)
        m_cOrder[i] = i;
    for (i = 0; i < ceFaceCount; i++)
    {
        for (unsigned int j = i + 1; j < ceFaceCount; j++)
        {
            DWORD dwFace = m_cOrder[j];
            if (afDist[dwFace] > afDist[m_cOrder[i]])
            {
                DWORD dwOther = m_cOrder[i];
                m_cOrder[i] = dwFace;
                m_cOrder[j] = dwOther;
            }
        }
    }
    if (uAlpha == m_uAlpha)
        return;
    m_uAlpha = uAlpha;
    m_dwTime = psView->m_dwTime;
    for (i = 0; i < ceFaceCount; i++)
    {
        SGfxColor sColor;
        sColor.Set(0x0a, 0x23, 0x5d, (BYTE)uAlpha);
        GetFace(i).SetAllColors(sColor);
    }
}

// FUNCTION: 0x5608f0 ?InitWavy@CDxWaveCube@@QAEXPBVCGfxBox@@@Z
void CDxWaveCube::InitWavy(const CGfxBox* pcBox)
{
    m_eType = ceTypeWavy;
    SetPair(m_sSize, pcBox->m_vMax.x - pcBox->m_vMin.x + 1.0f, pcBox->m_vMax.x - pcBox->m_vMin.x + 1.0f);
    g_cLog.Printf("(CDxWaveCube:InitWavy) Size (%.2f)", m_sSize.u);
    SetPair(m_sSegments, 23, 23);
    m_cOrder.SetSimpleCopy(true);
    m_cOrder.SetGrowBy(ceFaceCount);
    int i;
    for (i = 0; i < ceFaceCount; i++)
    {
        m_acFaces[i].Setup(false, true, false, 1);
        m_acFaces[i].Clear(true);
    }
    float fEdge = m_sSize.u * 2.0f / m_sSegments.cx;
    m_vCenter = (pcBox->m_vMax - pcBox->m_vMin) * 0.5f + pcBox->m_vMin;
    m_sSize.u -= fEdge;
    m_sSize.v -= fEdge;
    m_acFaces[0].AddGrid(CVector(pcBox->m_vMin.x, m_vCenter.y, m_vCenter.z), CVector(0.0f, 0.0f, -1.0f), CVector(0.0f, 1.0f, 0.0f), m_sSize, m_sSegments);
    m_acFaces[1].AddGrid(CVector(pcBox->m_vMax.x, m_vCenter.y, m_vCenter.z), CVector(0.0f, 0.0f, 1.0f), CVector(0.0f, 1.0f, 0.0f), m_sSize, m_sSegments);
    m_acFaces[2].AddGrid(CVector(m_vCenter.x, m_vCenter.y, pcBox->m_vMax.z), CVector(-1.0f, 0.0f, 0.0f), CVector(0.0f, 1.0f, 0.0f), m_sSize, m_sSegments);
    m_acFaces[3].AddGrid(CVector(m_vCenter.x, m_vCenter.y, pcBox->GetMin().z), CVector(1.0f, 0.0f, 0.0f), CVector(0.0f, 1.0f, 0.0f), m_sSize, m_sSegments);
    m_acFaces[4].AddGrid(CVector(m_vCenter.x, pcBox->GetMax().y, m_vCenter.z), CVector(1.0f, 0.0f, 0.0f), CVector(0.0f, 0.0f, 1.0f), m_sSize, m_sSegments);
    m_acFaces[5].AddGrid(CVector(m_vCenter.x, pcBox->m_vMin.y, m_vCenter.z), CVector(1.0f, 0.0f, 0.0f), CVector(0.0f, 0.0f, -1.0f), m_sSize, m_sSegments);
    m_sSize.u += fEdge;
    m_sSize.v += fEdge;
    float fSegments = m_sSegments.cx + 1.0f;
    for (i = 0; i < ceFaceCount; i++)
    {
        float* pfUV = GetFace(i).GetUV(0);
        unsigned int uStride = GetFace(i).GetStride();
        for (int iY = 0; iY <= m_sSegments.cy; iY++)
        {
            float fV = iY * 3.0f / fSegments;
            for (int iX = 0; iX <= m_sSegments.cx; iX++)
            {
                SetPair(*(SFVFUV*)pfUV, iX * 3.0f / fSegments, fV);
                pfUV += uStride;
            }
        }
    }
    m_cBox = *pcBox;
    m_cEdges.Build(m_vCenter, m_sSize.u, m_sSegments.cx + 2);
    m_dwTime = 0;
}

// FUNCTION: 0x560e10 ?UpdateWavy@CDxWaveCube@@QAEXPAUSView@CDx7Api@@@Z
// Near miss: the exe squares the distances fTop and fBottom inside the inner loop (0x78 bytes of locals), VC6 moves them out here.
void CDxWaveCube::UpdateWavy(CDx7Api::SView* psView)
{
    int iColumns = m_sSegments.cx + 1;
    int iRows = m_sSegments.cy + 1;
    float fStep = m_sSize.u / m_sSegments.cx;
    float fPhase = (psView->m_dwTime % ceWaveTime) * (1.0f / ceWaveTime);
    fPhase *= 2.0f * PI;
    if (m_dwTime && psView->m_dwTime - m_dwTime < ceUpdateTime)
        return;
    int iStride = m_acFaces[2].GetStride();
    m_cOrder.Empty();
    unsigned int uDist = (unsigned int)((const CVector&)psView->m_vPos).GetDistance(m_vCenter);
    if (uDist > ceMaxDist)
        return;
    unsigned int uRange = (unsigned int)m_sSize.u * 4 + 100;
    DWORD dwAlpha;
    if (uDist > uRange)
        dwAlpha = 0;
    else
        dwAlpha = ceMaxAlpha - uDist * ceMaxAlpha / uRange;
    dwAlpha <<= 24;
    m_dwTime = psView->m_dwTime;
    SGfxColor sColor;
    sColor.Set(0x0a, 0x23, 0x5d, (BYTE)(dwAlpha >> 24));
    m_cEdges.SetFaceColor(sColor);

    float fHalf = m_sSize.u * 0.5f;
    float afDist[ceFaceCount];
    afDist[2] = GetPointDistance((const CVector&)psView->m_vPos, m_vCenter.x, m_vCenter.y, m_vCenter.z + fHalf);
    afDist[3] = GetPointDistance((const CVector&)psView->m_vPos, m_vCenter.x, m_vCenter.y, m_vCenter.z - fHalf);
    afDist[0] = GetPointDistance((const CVector&)psView->m_vPos, m_vCenter.x - fHalf, m_vCenter.y, m_vCenter.z);
    afDist[1] = GetPointDistance((const CVector&)psView->m_vPos, m_vCenter.x + fHalf, m_vCenter.y, m_vCenter.z);
    afDist[4] = GetPointDistance((const CVector&)psView->m_vPos, m_vCenter.x, m_vCenter.y + fHalf, m_vCenter.z);
    afDist[5] = GetPointDistance((const CVector&)psView->m_vPos, m_vCenter.x, m_vCenter.y - fHalf, m_vCenter.z);
    m_cOrder.Remove(-1, -1);
    m_cOrder.Add(ceFaceCount, NULL);
    unsigned int i;
    for (i = 0; i < ceFaceCount; i++)
        m_cOrder[i] = i;
    for (i = 0; i < ceFaceCount; i++)
    {
        for (unsigned int j = i + 1; j < ceFaceCount; j++)
        {
            DWORD dwFace = m_cOrder[j];
            if (afDist[dwFace] > afDist[m_cOrder[i]])
            {
                DWORD dwOther = m_cOrder[i];
                m_cOrder[i] = dwFace;
                m_cOrder[j] = dwOther;
            }
        }
    }

    // the waves run from the corners; a side looks the same from all eight
    // halves of its quarters
    float fReach = m_sSize.u * 0.8f;
    int iHalfColumns = (m_sSegments.cx + 2) / 2;
    int iHalfRows = (m_sSegments.cy + 2) / 2;
    int iX, iY, iFace;
    float fMiddle;
    int iAxis = 0;
    for (iY = 0; iY < iHalfRows; iY++)
    {
        int iBottom = m_sSegments.cy - iY;
        for (iX = iY; iX < iHalfColumns; iX++)
        {
            int iRight = m_sSegments.cx - iX;
            float afWave[4];
            float fLeft = iX * fStep;
            float fRight = iRight * fStep;
            float fTop = iY * fStep;
            float fBottom = iBottom * fStep;
            afWave[0] = GetSideLength(fLeft, fTop);
            afWave[1] = GetSideLength(fRight, fTop);
            afWave[2] = GetSideLength(fRight, fBottom);
            afWave[3] = GetSideLength(fLeft, fBottom);
            float fWave = 0.0f;
            for (int iCorner = 0; iCorner < 4; iCorner++)
            {
                if (afWave[iCorner] <= fReach)
                {
                    afWave[iCorner] = (1.0f - afWave[iCorner] / fReach) * sinf(afWave[iCorner] * (4.0f * PI) / fReach - fPhase) * 80.0f;
                    fWave += afWave[iCorner];
                }
            }
            for (iFace = 0; iFace < ceFaceCount; iFace++)
            {
                float fSide = m_sSize.u * 0.5f;
                float fMove = fWave;
                switch (iFace)
                {
                case 0:
                    fSide = -fSide;
                    fMove = -fWave;
                case 1:
                    fMiddle = m_vCenter.x;
                    iAxis = 0;
                    break;
                case 3:
                    fSide = -fSide;
                    fMove = -fWave;
                case 2:
                    fMiddle = m_vCenter.z;
                    iAxis = 2;
                    break;
                case 5:
                    fMove = -fWave;
                    fSide = m_sSize.v * -0.5f;
                case 4:
                    fMiddle = m_vCenter.y;
                    iAxis = 1;
                    break;
                }
                float fAt = fMiddle + fMove;
                fAt += fSide;
                float* pfPoints = (float*)m_acFaces[iFace].m_cDataArray.m_pacList;
                pfPoints[(iY * iColumns + iX) * iStride + iAxis] = fAt;
                pfPoints[(iY * iColumns + iRight) * iStride + iAxis] = fAt;
                pfPoints[(iBottom * iColumns + iRight) * iStride + iAxis] = fAt;
                pfPoints[(iBottom * iColumns + iX) * iStride + iAxis] = fAt;
                if (iX != iY)
                {
                    pfPoints[(iX * iColumns + iY) * iStride + iAxis] = fAt;
                    pfPoints[(iX * iColumns + iBottom) * iStride + iAxis] = fAt;
                    pfPoints[(iRight * iColumns + iBottom) * iStride + iAxis] = fAt;
                    pfPoints[(iRight * iColumns + iY) * iStride + iAxis] = fAt;
                }
            }
        }
    }

    // the rounded edges follow the borders of the sides
    int iRow = iColumns * iStride;
    int iTopRight = (iColumns - 1) * iStride;
    int iBottomLeft = (iRows - 1) * iStride * iColumns;
    int iBottomRight = (iRows * iColumns - 1) * iStride;
    const float* pfFace = m_acFaces[3].GetVertex(0);
    m_cEdges.SetFace(0, pfFace + iBottomLeft + iStride, iStride);
    m_cEdges.SetFace(4, pfFace + iStride, iStride);
    m_cEdges.SetFace(8, pfFace + iBottomLeft - iRow, -iRow);
    m_cEdges.SetFace(12, pfFace + iBottomRight - iRow, -iRow);
    m_cEdges.SetFaceVertex(8, pfFace);
    m_cEdges.SetFaceVertex(12, pfFace + iTopRight);
    m_cEdges.SetFaceVertex(0, pfFace + iBottomLeft);
    m_cEdges.SetFaceVertex(4, pfFace + iBottomRight);
    pfFace = m_acFaces[2].GetVertex(0);
    m_cEdges.SetFace(3, pfFace + iBottomRight - iStride, -iStride);
    m_cEdges.SetFace(7, pfFace + iTopRight - iStride, -iStride);
    m_cEdges.SetFace(15, pfFace + iBottomLeft - iRow, -iRow);
    m_cEdges.SetFace(11, pfFace + iBottomRight - iRow, -iRow);
    m_cEdges.SetFaceVertex(15, pfFace);
    m_cEdges.SetFaceVertex(11, pfFace + iTopRight);
    m_cEdges.SetFaceVertex(7, pfFace + iBottomLeft);
    m_cEdges.SetFaceVertex(3, pfFace + iBottomRight);
    pfFace = m_acFaces[0].GetVertex(0);
    m_cEdges.SetFace(17, pfFace + iBottomRight - iStride, -iStride);
    m_cEdges.SetFace(18, pfFace + iTopRight - iStride, -iStride);
    m_cEdges.SetFace(10, pfFace + iBottomLeft - iRow, -iRow);
    m_cEdges.SetFace(9, pfFace + iBottomRight - iRow, -iRow);
    m_cEdges.SetFaceVertex(21, pfFace);
    m_cEdges.SetFaceVertex(20, pfFace + iTopRight);
    m_cEdges.SetFaceVertex(17, pfFace + iBottomLeft);
    m_cEdges.SetFaceVertex(16, pfFace + iBottomRight);
    pfFace = m_acFaces[1].GetVertex(0);
    m_cEdges.SetFace(21, pfFace + iBottomLeft + iStride, iStride);
    m_cEdges.SetFace(22, pfFace + iStride, iStride);
    m_cEdges.SetFace(13, pfFace + iBottomLeft - iRow, -iRow);
    m_cEdges.SetFace(14, pfFace + iBottomRight - iRow, -iRow);
    m_cEdges.SetFaceVertex(22, pfFace);
    m_cEdges.SetFaceVertex(23, pfFace + iTopRight);
    m_cEdges.SetFaceVertex(18, pfFace + iBottomLeft);
    m_cEdges.SetFaceVertex(19, pfFace + iBottomRight);
    pfFace = m_acFaces[4].GetVertex(0);
    m_cEdges.SetFace(5, pfFace + iBottomLeft + iStride, iStride);
    m_cEdges.SetFace(6, pfFace + iStride, iStride);
    m_cEdges.SetFace(19, pfFace + iBottomLeft - iRow, -iRow);
    m_cEdges.SetFace(23, pfFace + iBottomRight - iRow, -iRow);
    m_cEdges.SetFaceVertex(10, pfFace);
    m_cEdges.SetFaceVertex(14, pfFace + iTopRight);
    m_cEdges.SetFaceVertex(9, pfFace + iBottomLeft);
    m_cEdges.SetFaceVertex(13, pfFace + iBottomRight);
    pfFace = m_acFaces[5].GetVertex(0);
    m_cEdges.SetFace(2, pfFace + iBottomLeft, iStride);
    m_cEdges.SetFace(1, pfFace, iStride);
    m_cEdges.SetFace(16, pfFace + iRow, iRow);
    m_cEdges.SetFace(20, pfFace + iTopRight + iRow, iRow);
    m_cEdges.SetFaceVertex(1, pfFace);
    m_cEdges.SetFaceVertex(5, pfFace + iTopRight);
    m_cEdges.SetFaceVertex(2, pfFace + iBottomLeft);
    m_cEdges.SetFaceVertex(6, pfFace + iBottomRight);

    // a wave is easier to see the farther it stands out
    fHalf = m_sSize.u * 0.5f;
    for (unsigned int uFace = 0; uFace < ceFaceCount; uFace++)
    {
        float fSide = fHalf;
        float fMiddle;
        switch (uFace)
        {
        case 0:
            fSide = -fHalf;
        case 1:
            fMiddle = m_vCenter.x;
            iAxis = 0;
            break;
        case 3:
            fSide = -fHalf;
        case 2:
            fMiddle = m_vCenter.z;
            iAxis = 2;
            break;
        case 5:
            fSide = -fHalf;
        case 4:
            fMiddle = m_vCenter.y;
            iAxis = 1;
            break;
        }
        DWORD* pdwColor = m_acFaces[uFace].GetDiffuse(0);
        float* pfPoint = m_acFaces[uFace].GetVertex(0) + iAxis;
        for (iY = 0; iY <= m_sSegments.cy; iY++)
        {
            for (iX = 0; iX <= m_sSegments.cx; iX++)
            {
                float fOut = *pfPoint - fMiddle - fSide;
                if (fOut <= 0.0f)
                    fOut = -fOut;
                *pdwColor = dwAlpha | ((90 - (int)(fOut * -1.7187499f)) & 0xff);
                pdwColor += iStride;
                pfPoint += iStride;
            }
        }
    }
}

// FUNCTION: 0x561a30 ?Draw@CDxWaveCube@@QAEXPAUIDirect3DDevice7@@@Z
void CDxWaveCube::Draw(IDirect3DDevice7* piDevice)
{
    CDxStageStates& rcStageStates = g_pDx7Api->m_c3DSurface.m_cStageStates;
    CDxRenderStates& rcRenderStates = g_pDx7Api->m_c3DSurface.m_cRenderStates;
    unsigned int i;
    if (m_eType == ceTypeSimple)
    {
        rcStageStates.Set(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
        rcStageStates.Set(0, D3DTSS_COLOROP, D3DTOP_SELECTARG2);
        rcRenderStates.Set(D3DRENDERSTATE_CULLMODE, D3DCULL_NONE);
        rcRenderStates.Set(D3DRENDERSTATE_ALPHABLENDENABLE, TRUE);
        rcRenderStates.Set(D3DRENDERSTATE_SRCBLEND, D3DBLEND_SRCALPHA);
        rcRenderStates.Set(D3DRENDERSTATE_DESTBLEND, D3DBLEND_INVDESTCOLOR);
        for (i = 0; i < m_cOrder.GetCount(); i++)
            m_acFaces[m_cOrder[i]].Draw(piDevice, 0);
        rcRenderStates.Set(D3DRENDERSTATE_ALPHABLENDENABLE, FALSE);
    }
    else if (m_eType == ceTypeWavy)
    {
        rcStageStates.Set(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
        rcStageStates.Set(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
        rcRenderStates.Set(D3DRENDERSTATE_CULLMODE, D3DCULL_NONE);
        rcStageStates.Set(0, D3DTSS_COLOROP, D3DTOP_SELECTARG2);
        m_cEdges.Draw(piDevice, 0);
        rcStageStates.Set(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
        rcRenderStates.Set(D3DRENDERSTATE_ALPHABLENDENABLE, TRUE);
        rcRenderStates.Set(D3DRENDERSTATE_SRCBLEND, D3DBLEND_SRCALPHA);
        rcRenderStates.Set(D3DRENDERSTATE_DESTBLEND, D3DBLEND_INVDESTCOLOR);
        g_pDx7Api->m_pImageMgr->SetTexture(m_dwTexture, 0, 0);
        for (i = 0; i < m_cOrder.GetCount(); i++)
            m_acFaces[m_cOrder[i]].Draw(piDevice, 0);
        rcRenderStates.Set(D3DRENDERSTATE_ALPHABLENDENABLE, FALSE);
    }
}
