// The mesh of a box with rounded edges. The original file is not known.
#include "../AoAClientCode/StdAfx.h"
#include <d3d.h>
#include "DxRoundBox.hpp"

// FUNCTION: 0x51e230 ??0CDxRoundBox@@QAE@XZ
CDxRoundBox::CDxRoundBox()
{
    Setup(false, true, false, 0);
}

// FUNCTION: 0x51e280 ?Build@CDxRoundBox@@QAEXABVCVector@@MG@Z
// Near miss: 349 bytes; the stack slots of fMax, fStep and their differences are swapped, and we call GetEdgeEnd and GetFaceEnd three times more than the exe.
void CDxRoundBox::Build(const CVector& rvCenter, float fSize, WORD wPoints)
{
    Clear(true);
    WORD wRow = wPoints;
    m_wPoints = wRow;
    wRow++;
    m_wEdgePoints = wRow - 2;
    m_wFacePoints = wRow - 4;
    m_wFirstFace = m_wEdgePoints * 12 + 8;
    m_wFaceVertices = (m_wFacePoints * 3 + 3) * 8;
    AddVertices(m_wFirstFace + m_wFaceVertices, false);
    m_cIndices.Fill(0);
    SetEdgeColor(SGfxColor(10, 35, 93));
    m_vCenter = rvCenter;

    float fMax = fSize * 0.5f;
    float fStep = fSize / m_wPoints;
    CVector vStepX(fStep, 0.0f, 0.0f);
    CVector vStepY(0.0f, fStep, 0.0f);
    CVector vStepZ(0.0f, 0.0f, fStep);
    CVector* pvStep = NULL;
    CVector vPos;
    unsigned int i;

    // the corners
    SetVertex(0, -fMax, -fMax, -fMax);
    SetVertex(1, -fMax, -fMax, fMax);
    SetVertex(2, -fMax, fMax, -fMax);
    SetVertex(3, -fMax, fMax, fMax);
    SetVertex(4, fMax, -fMax, -fMax);
    SetVertex(5, fMax, -fMax, fMax);
    SetVertex(6, fMax, fMax, -fMax);
    DWORD* pdwVertex = &m_cDataArray.m_pacList[m_uStride * 8];
    unsigned int uStride = m_uStride;
    SetVertex(7, fMax, fMax, fMax);

    // the edges
    for (i = 8; i < m_wFirstFace; i++)
    {
        if ((i - 8) % (wRow - 2) == 0)
        {
            unsigned int uLine = (i - 8) / (wRow - 2);
            if (uLine % 4 == 0)
            {
                switch (uLine / 4)
                {
                case 0:
                    pvStep = &vStepX;
                    break;
                case 1:
                    pvStep = &vStepY;
                    break;
                case 2:
                    pvStep = &vStepZ;
                    break;
                }
            }
            switch (uLine)
            {
            case 0:
                vPos.Set(-fMax, -fMax, -fMax);
                break;
            case 1:
                vPos.Set(-fMax, -fMax, fMax);
                break;
            case 2:
                vPos.Set(-fMax, fMax, -fMax);
                break;
            case 3:
                vPos.Set(-fMax, fMax, fMax);
                break;
            case 4:
                vPos.Set(-fMax, -fMax, -fMax);
                break;
            case 5:
                vPos.Set(-fMax, -fMax, fMax);
                break;
            case 6:
                vPos.Set(fMax, -fMax, -fMax);
                break;
            case 7:
                vPos.Set(fMax, -fMax, fMax);
                break;
            case 8:
                vPos.Set(-fMax, -fMax, -fMax);
                break;
            case 9:
                vPos.Set(fMax, -fMax, -fMax);
                break;
            case 10:
                vPos.Set(-fMax, fMax, -fMax);
                break;
            case 11:
                vPos.Set(fMax, fMax, -fMax);
                break;
            }
            vPos.x += pvStep->x;
 vPos.y += pvStep->y;
 vPos.z += pvStep->z;
        }
        *(CVector*)pdwVertex = vPos;
        pdwVertex += uStride;
        vPos += *pvStep;
    }

    // the corners of the faces, one step in from the edges
    int iVertex = m_wFirstFace;
    pdwVertex = &m_cDataArray.m_pacList[(m_wFirstFace + 24) * m_uStride];
    SetVertex(iVertex++, fStep - fMax, fStep - fMax, -fMax);
    SetVertex(iVertex++, fStep - fMax, -fMax, fStep - fMax);
    SetVertex(iVertex++, fStep - fMax, -fMax, fMax - fStep);
    SetVertex(iVertex++, fStep - fMax, fStep - fMax, fMax);
    SetVertex(iVertex++, fMax - fStep, fStep - fMax, -fMax);
    SetVertex(iVertex++, fMax - fStep, -fMax, fStep - fMax);
    SetVertex(iVertex++, fMax - fStep, -fMax, fMax - fStep);
    SetVertex(iVertex++, fMax - fStep, fStep - fMax, fMax);
    SetVertex(iVertex++, fStep - fMax, fMax - fStep, -fMax);
    SetVertex(iVertex++, fStep - fMax, fMax, fStep - fMax);
    SetVertex(iVertex++, fStep - fMax, fMax, fMax - fStep);
    SetVertex(iVertex++, fStep - fMax, fMax - fStep, fMax);
    SetVertex(iVertex++, fMax - fStep, fMax - fStep, -fMax);
    SetVertex(iVertex++, fMax - fStep, fMax, fStep - fMax);
    SetVertex(iVertex++, fMax - fStep, fMax, fMax - fStep);
    SetVertex(iVertex++, fMax - fStep, fMax - fStep, fMax);
    SetVertex(iVertex++, -fMax, fStep - fMax, fStep - fMax);
    SetVertex(iVertex++, -fMax, fStep - fMax, fMax - fStep);
    SetVertex(iVertex++, fMax, fStep - fMax, fStep - fMax);
    SetVertex(iVertex++, fMax, fStep - fMax, fMax - fStep);
    SetVertex(iVertex++, -fMax, fMax - fStep, fStep - fMax);
    SetVertex(iVertex++, -fMax, fMax - fStep, fMax - fStep);
    SetVertex(iVertex++, fMax, fMax - fStep, fStep - fMax);
    SetVertex(iVertex++, fMax, fMax - fStep, fMax - fStep);

    // and their borders
    for (i = 24; i < m_wFaceVertices; i++)
    {
        if ((i - 24) % (wRow - 4) == 0)
        {
            unsigned int uLine = (i - 24) / (wRow - 4);
            if (uLine % 8 == 0)
            {
                switch (uLine / 8)
                {
                case 0:
                    pvStep = &vStepX;
                    break;
                case 1:
                    pvStep = &vStepY;
                    break;
                case 2:
                    pvStep = &vStepZ;
                    break;
                }
            }
            switch (uLine)
            {
            case 0:
                vPos.Set(fStep - fMax, fStep - fMax, -fMax);
                break;
            case 1:
                vPos.Set(fStep - fMax, -fMax, fStep - fMax);
                break;
            case 2:
                vPos.Set(fStep - fMax, -fMax, fMax - fStep);
                break;
            case 3:
                vPos.Set(fStep - fMax, fStep - fMax, fMax);
                break;
            case 4:
                vPos.Set(fStep - fMax, fMax - fStep, -fMax);
                break;
            case 5:
                vPos.Set(fStep - fMax, fMax, fStep - fMax);
                break;
            case 6:
                vPos.Set(fStep - fMax, fMax, fMax - fStep);
                break;
            case 7:
                vPos.Set(fStep - fMax, fMax - fStep, fMax);
                break;
            case 8:
                vPos.Set(fStep - fMax, fStep - fMax, -fMax);
                break;
            case 9:
                vPos.Set(-fMax, fStep - fMax, fStep - fMax);
                break;
            case 10:
                vPos.Set(-fMax, fStep - fMax, fMax - fStep);
                break;
            case 11:
                vPos.Set(fStep - fMax, fStep - fMax, fMax);
                break;
            case 12:
                vPos.Set(fMax - fStep, fStep - fMax, -fMax);
                break;
            case 13:
                vPos.Set(fMax, fStep - fMax, fStep - fMax);
                break;
            case 14:
                vPos.Set(fMax, fStep - fMax, fMax - fStep);
                break;
            case 15:
                vPos.Set(fMax - fStep, fStep - fMax, fMax);
                break;
            case 16:
                vPos.Set(fStep - fMax, -fMax, fStep - fMax);
                break;
            case 17:
                vPos.Set(-fMax, fStep - fMax, fStep - fMax);
                break;
            case 18:
                vPos.Set(-fMax, fMax - fStep, fStep - fMax);
                break;
            case 19:
                vPos.Set(fStep - fMax, fMax, fStep - fMax);
                break;
            case 20:
                vPos.Set(fMax - fStep, -fMax, fStep - fMax);
                break;
            case 21:
                vPos.Set(fMax, fStep - fMax, fStep - fMax);
                break;
            case 22:
                vPos.Set(fMax, fMax - fStep, fStep - fMax);
                break;
            case 23:
                vPos.Set(fMax - fStep, fMax, fStep - fMax);
                break;
            }
            vPos += *pvStep;
        }
        *(CVector*)pdwVertex = vPos;
        pdwVertex += uStride;
        vPos += *pvStep;
    }

    pdwVertex = m_cDataArray.m_pacList;
    for (i = 0; i < GetVertexCount(); i++)
    {
        CVector* pvPos = (CVector*)pdwVertex;
        pvPos->x += m_vCenter.x;
        pvPos->y += m_vCenter.y;
        pvPos->z += m_vCenter.z;
        pdwVertex += uStride;
    }

    WORD wCount = m_wPoints - 4;
    WORD* pwIndex = AddIndices((wCount * 9 + 27) * 16, false);
    AddEdge(pwIndex, GetFaceStart(0), GetEdgeStart(0) + 1, wCount);
    AddEdge(pwIndex, GetEdgeStart(2) + 1, GetFaceStart(4), wCount);
    AddEdge(pwIndex, GetEdgeStart(4) + 1, GetFaceStart(8), wCount);
    AddEdge(pwIndex, GetFaceStart(12), GetEdgeStart(6) + 1, wCount);
    AddEdge(pwIndex, GetEdgeStart(1) + 1, GetFaceStart(3), wCount);
    AddEdge(pwIndex, GetFaceStart(7), GetEdgeStart(3) + 1, wCount);
    AddEdge(pwIndex, GetEdgeStart(7) + 1, GetFaceStart(15), wCount);
    AddEdge(pwIndex, GetFaceStart(11), GetEdgeStart(5) + 1, wCount);
    AddEdge(pwIndex, GetFaceStart(21), GetEdgeStart(9) + 1, wCount);
    AddEdge(pwIndex, GetEdgeStart(11) + 1, GetFaceStart(22), wCount);
    AddEdge(pwIndex, GetEdgeStart(6) + 1, GetFaceStart(13), wCount);
    AddEdge(pwIndex, GetFaceStart(14), GetEdgeStart(7) + 1, wCount);
    AddEdge(pwIndex, GetEdgeStart(8) + 1, GetFaceStart(17), wCount);
    AddEdge(pwIndex, GetFaceStart(18), GetEdgeStart(10) + 1, wCount);
    AddEdge(pwIndex, GetFaceStart(9), GetEdgeStart(4) + 1, wCount);
    AddEdge(pwIndex, GetEdgeStart(5) + 1, GetFaceStart(10), wCount);
    AddEdge(pwIndex, GetFaceStart(5), GetEdgeStart(2) + 1, wCount);
    AddEdge(pwIndex, GetEdgeStart(3) + 1, GetFaceStart(6), wCount);
    AddEdge(pwIndex, GetEdgeStart(10) + 1, GetFaceStart(19), wCount);
    AddEdge(pwIndex, GetFaceStart(23), GetEdgeStart(11) + 1, wCount);
    AddEdge(pwIndex, GetEdgeStart(0) + 1, GetFaceStart(1), wCount);
    AddEdge(pwIndex, GetFaceStart(2), GetEdgeStart(1) + 1, wCount);
    AddEdge(pwIndex, GetFaceStart(16), GetEdgeStart(8) + 1, wCount);
    AddEdge(pwIndex, GetEdgeStart(9) + 1, GetFaceStart(20), wCount);
    AddStrip(pwIndex, 0, m_wFirstFace, GetFaceStart(8), GetFaceStart(0), GetEdgeStart(4) + 1, GetEdgeStart(4), GetEdgeStart(0), GetEdgeStart(0) + 1);
    AddStrip(pwIndex, 0, m_wFirstFace + 1, GetFaceStart(1), GetFaceStart(16), GetEdgeStart(0) + 1, GetEdgeStart(0), GetEdgeStart(8), GetEdgeStart(8) + 1);
    AddStrip(pwIndex, 0, m_wFirstFace + 16, GetFaceStart(17), GetFaceStart(9), GetEdgeStart(8) + 1, GetEdgeStart(8), GetEdgeStart(4), GetEdgeStart(4) + 1);
    AddStrip(pwIndex, 1, m_wFirstFace + 17, GetFaceStart(10), GetFaceEnd(17), GetEdgeStart(5) + 1, GetEdgeStart(5), GetEdgeEnd(8), GetEdgeEnd(8) - 1);
    AddStrip(pwIndex, 1, m_wFirstFace + 2, GetFaceEnd(16), GetFaceStart(2), GetEdgeEnd(8) - 1, GetEdgeEnd(8), GetEdgeStart(1), GetEdgeStart(1) + 1);
    AddStrip(pwIndex, 1, m_wFirstFace + 3, GetFaceStart(3), GetFaceStart(11), GetEdgeStart(1) + 1, GetEdgeStart(1), GetEdgeStart(5), GetEdgeStart(5) + 1);
    AddStrip(pwIndex, 2, m_wFirstFace + 9, GetFaceStart(19), GetFaceStart(5), GetEdgeStart(10) + 1, GetEdgeStart(10), GetEdgeStart(2), GetEdgeStart(2) + 1);
    AddStrip(pwIndex, 2, m_wFirstFace + 8, GetFaceStart(4), GetFaceEnd(8), GetEdgeStart(2) + 1, GetEdgeStart(2), GetEdgeEnd(4), GetEdgeEnd(4) - 1);
    AddStrip(pwIndex, 2, m_wFirstFace + 20, GetFaceEnd(9), GetFaceStart(18), GetEdgeEnd(4) - 1, GetEdgeEnd(4), GetEdgeStart(10), GetEdgeStart(10) + 1);
    AddStrip(pwIndex, 3, m_wFirstFace + 10, GetFaceStart(6), GetFaceEnd(19), GetEdgeStart(3) + 1, GetEdgeStart(3), GetEdgeEnd(10), GetEdgeEnd(10) - 1);
    AddStrip(pwIndex, 3, m_wFirstFace + 21, GetFaceEnd(18), GetFaceEnd(10), GetEdgeEnd(10) - 1, GetEdgeEnd(10), GetEdgeEnd(5), GetEdgeEnd(5) - 1);
    AddStrip(pwIndex, 3, m_wFirstFace + 11, GetFaceEnd(11), GetFaceStart(7), GetEdgeEnd(5) - 1, GetEdgeEnd(5), GetEdgeStart(3), GetEdgeStart(3) + 1);
    AddStrip(pwIndex, 4, m_wFirstFace + 18, GetFaceStart(13), GetFaceStart(21), GetEdgeStart(6) + 1, GetEdgeStart(6), GetEdgeStart(9), GetEdgeStart(9) + 1);
    AddStrip(pwIndex, 4, m_wFirstFace + 5, GetFaceStart(20), GetFaceEnd(1), GetEdgeStart(9) + 1, GetEdgeStart(9), GetEdgeEnd(0), GetEdgeEnd(0) - 1);
    AddStrip(pwIndex, 4, m_wFirstFace + 4, GetFaceEnd(0), GetFaceStart(12), GetEdgeEnd(0) - 1, GetEdgeEnd(0), GetEdgeStart(6), GetEdgeStart(6) + 1);
    AddStrip(pwIndex, 5, m_wFirstFace + 7, GetFaceStart(15), GetFaceEnd(3), GetEdgeStart(7) + 1, GetEdgeStart(7), GetEdgeEnd(1), GetEdgeEnd(1) - 1);
    AddStrip(pwIndex, 5, m_wFirstFace + 6, GetFaceEnd(2), GetFaceEnd(20), GetEdgeEnd(1) - 1, GetEdgeEnd(1), GetEdgeEnd(9), GetEdgeEnd(9) - 1);
    AddStrip(pwIndex, 5, m_wFirstFace + 19, GetFaceEnd(21), GetFaceStart(14), GetEdgeEnd(9) - 1, GetEdgeEnd(9), GetEdgeStart(7), GetEdgeStart(7) + 1);
    AddStrip(pwIndex, 6, m_wFirstFace + 13, GetFaceEnd(5), GetFaceStart(23), GetEdgeEnd(2) - 1, GetEdgeEnd(2), GetEdgeStart(11), GetEdgeStart(11) + 1);
    AddStrip(pwIndex, 6, m_wFirstFace + 22, GetFaceStart(22), GetFaceEnd(13), GetEdgeStart(11) + 1, GetEdgeStart(11), GetEdgeEnd(6), GetEdgeEnd(6) - 1);
    AddStrip(pwIndex, 6, m_wFirstFace + 12, GetFaceEnd(12), GetFaceEnd(4), GetEdgeEnd(6) - 1, GetEdgeEnd(6), GetEdgeEnd(2), GetEdgeEnd(2) - 1);
    AddStrip(pwIndex, 7, m_wFirstFace + 14, GetFaceEnd(23), GetFaceEnd(6), GetEdgeEnd(11) - 1, GetEdgeEnd(11), GetEdgeEnd(3), GetEdgeEnd(3) - 1);
    AddStrip(pwIndex, 7, m_wFirstFace + 15, GetFaceEnd(7), GetFaceEnd(15), GetEdgeEnd(3) - 1, GetEdgeEnd(3), GetEdgeEnd(7), GetEdgeEnd(7) - 1);
    AddStrip(pwIndex, 7, m_wFirstFace + 23, GetFaceEnd(14), GetFaceEnd(22), GetEdgeEnd(7) - 1, GetEdgeEnd(7), GetEdgeEnd(11), GetEdgeEnd(11) - 1);
}

// inline functions of the class
// FUNCTION: 0x520ea0 ?GetEdgeEnd@CDxRoundBox@@QAEGG@Z
// FUNCTION: 0x520ec0 ?GetFaceStart@CDxRoundBox@@QAEGG@Z
// FUNCTION: 0x520ee0 ?GetFaceEnd@CDxRoundBox@@QAEGG@Z
// FUNCTION: 0x520f00 ?AddStrip@CDxRoundBox@@QAEXAAPAGGGGGGGGG@Z

// FUNCTION: 0x521000 ?SetFaceColor@CDxRoundBox@@QAEXABUSGfxColor@@@Z
void CDxRoundBox::SetFaceColor(const SGfxColor& rsColor)
{
    SetColor(m_wFirstFace, m_wFaceVertices, rsColor.GetARGB());
}

// FUNCTION: 0x521040 ?SetFace@CDxRoundBox@@QAEXGPBMI@Z
void CDxRoundBox::SetFace(WORD wFace, const float* pfFrom, unsigned int uPitch)
{
    WORD wVertex = GetFaceStart(wFace);
    DWORD* pdwTo = &m_cDataArray.m_pacList[wVertex * m_uStride];
    unsigned int uBytes = m_uStride * 4;
    for (unsigned int i = 0; i < m_wFacePoints; i++)
    {
        memcpy(pdwTo, pfFrom, uBytes);
        pdwTo = (DWORD*)((BYTE*)pdwTo + uBytes);
        pfFrom += uPitch;
    }
}

// FUNCTION: 0x5210c0 ?SetFaceVertex@CDxRoundBox@@QAEXGPBM@Z
void CDxRoundBox::SetFaceVertex(WORD wIndex, const float* pfFrom)
{
    memcpy(&m_cDataArray.m_pacList[(m_wFirstFace + wIndex) * m_uStride], pfFrom, m_uStride * 4);
}
