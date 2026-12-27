// The mesh of a box with rounded edges. The original file is not known.
#include "Str.hpp"
#include "WinTypes.hpp"
#include <d3d.h>
#include "DxRoundBox.hpp"

// FUNCTION: AOA_2_8_0 0x51e230
// ??0CDxRoundBox@@QAE@XZ
CDxRoundBox::CDxRoundBox()
{
    Setup(false, true, false, 0);
}

// FUNCTION: AOA_2_8_0 0x51e280
// ?Build@CDxRoundBox@@QAEXABVCVector@@MH@Z
void CDxRoundBox::Build(const CVector& rvCenter, float fSize, int iPoints)
{
    Clear(true);
    m_wPoints = (WORD)iPoints;
    WORD wRow = m_wPoints + 1;
    m_wEdgePoints = wRow - 2;
    m_wFacePoints = wRow - 4;
    m_wFirstFace = m_wEdgePoints * 12 + 8;
    m_wFaceVertices = (m_wFacePoints * 3 + 3) * 8;
    AddVertices(m_wFirstFace + m_wFaceVertices, false);
    m_cIndices.Fill(0);
    SetEdgeColor(SGfxColor(10, 35, 93));
    float fMax = fSize * 0.5f;
    m_vCenter = rvCenter;

    float fStep = fSize / m_wPoints;
    CVector vStepX(fStep, 0.0f, 0.0f);
    CVector vStepY(0.0f, fStep, 0.0f);
    CVector vStepZ(0.0f, 0.0f, fStep);
    CVector* pvStep = NULL;
    CVector vPos;
    unsigned int i;

    float fMin = -fMax;
    // the corners
    SetVertex(0, fMin, fMin, fMin);
    SetVertex(1, fMin, fMin, fMax);
    SetVertex(2, fMin, fMax, fMin);
    SetVertex(3, fMin, fMax, fMax);
    SetVertex(4, fMax, fMin, fMin);
    SetVertex(5, fMax, fMin, fMax);
    SetVertex(6, fMax, fMax, fMin);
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
                vPos.Set(fMin, fMin, fMin);
                break;
            case 4:
                vPos.Set(fMin, fMin, fMin);
                break;
            case 8:
                vPos.Set(fMin, fMin, fMin);
                break;
            case 1:
                vPos.Set(fMin, fMin, fMax);
                break;
            case 5:
                vPos.Set(fMin, fMin, fMax);
                break;
            case 2:
                vPos.Set(fMin, fMax, fMin);
                break;
            case 10:
                vPos.Set(fMin, fMax, fMin);
                break;
            case 3:
                vPos.Set(fMin, fMax, fMax);
                break;
            case 6:
                vPos.Set(fMax, fMin, fMin);
                break;
            case 9:
                vPos.Set(fMax, fMin, fMin);
                break;
            case 7:
                vPos.Set(fMax, fMin, fMax);
                break;
            case 11:
                vPos.Set(fMax, fMax, fMin);
                break;
            }
            vPos.x = vPos.x + pvStep->x;
            vPos.y = vPos.y + pvStep->y;
            vPos.z = vPos.z + pvStep->z;
        }
        *(CVector*)pdwVertex = vPos;
        pdwVertex += uStride;
        vPos.x = vPos.x + pvStep->x;
        vPos.y = vPos.y + pvStep->y;
        vPos.z = vPos.z + pvStep->z;
    }

    // the corners of the faces, one step in from the edges
    int iVertex = m_wFirstFace;
    pdwVertex = &m_cDataArray.m_pacList[(m_wFirstFace + 24) * m_uStride];
    fSize = fStep - fMax;       // from here on the lower corner of a face
    SetVertex(iVertex++, fSize, fSize, fMin);
    SetVertex(iVertex++, fSize, fMin, fSize);
    SetVertex(iVertex++, fSize, fMin, fMax - fStep);
    SetVertex(iVertex++, fSize, fSize, fMax);
    SetVertex(iVertex++, fMax - fStep, fSize, fMin);
    SetVertex(iVertex++, fMax - fStep, fMin, fSize);
    SetVertex(iVertex++, fMax - fStep, fMin, fMax - fStep);
    SetVertex(iVertex++, fMax - fStep, fSize, fMax);
    SetVertex(iVertex++, fSize, fMax - fStep, fMin);
    SetVertex(iVertex++, fSize, fMax, fSize);
    SetVertex(iVertex++, fSize, fMax, fMax - fStep);
    SetVertex(iVertex++, fSize, fMax - fStep, fMax);
    SetVertex(iVertex++, fMax - fStep, fMax - fStep, fMin);
    SetVertex(iVertex++, fMax - fStep, fMax, fSize);
    SetVertex(iVertex++, fMax - fStep, fMax, fMax - fStep);
    SetVertex(iVertex++, fMax - fStep, fMax - fStep, fMax);
    SetVertex(iVertex++, fMin, fSize, fSize);
    SetVertex(iVertex++, fMin, fSize, fMax - fStep);
    SetVertex(iVertex++, fMax, fSize, fSize);
    SetVertex(iVertex++, fMax, fSize, fMax - fStep);
    SetVertex(iVertex++, fMin, fMax - fStep, fSize);
    SetVertex(iVertex++, fMin, fMax - fStep, fMax - fStep);
    SetVertex(iVertex++, fMax, fMax - fStep, fSize);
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
                vPos.Set(fSize, fSize, fMin);
                break;
            case 1:
                vPos.Set(fSize, fMin, fSize);
                break;
            case 2:
                vPos.Set(fSize, fMin, fMax - fStep);
                break;
            case 3:
                vPos.Set(fSize, fSize, fMax);
                break;
            case 4:
                vPos.Set(fSize, fMax - fStep, fMin);
                break;
            case 5:
                vPos.Set(fSize, fMax, fSize);
                break;
            case 6:
                vPos.Set(fSize, fMax, fMax - fStep);
                break;
            case 7:
                vPos.Set(fSize, fMax - fStep, fMax);
                break;
            case 8:
                vPos.Set(fSize, fSize, fMin);
                break;
            case 9:
                vPos.Set(fMin, fSize, fSize);
                break;
            case 10:
                vPos.Set(fMin, fSize, fMax - fStep);
                break;
            case 11:
                vPos.Set(fSize, fSize, fMax);
                break;
            case 12:
                vPos.Set(fMax - fStep, fSize, fMin);
                break;
            case 13:
                vPos.Set(fMax, fSize, fSize);
                break;
            case 14:
                vPos.Set(fMax, fSize, fMax - fStep);
                break;
            case 15:
                vPos.Set(fMax - fStep, fSize, fMax);
                break;
            case 16:
                vPos.Set(fSize, fMin, fSize);
                break;
            case 17:
                vPos.Set(fMin, fSize, fSize);
                break;
            case 18:
                vPos.Set(fMin, fMax - fStep, fSize);
                break;
            case 19:
                vPos.Set(fSize, fMax, fSize);
                break;
            case 20:
                vPos.Set(fMax - fStep, fMin, fSize);
                break;
            case 21:
                vPos.Set(fMax, fSize, fSize);
                break;
            case 22:
                vPos.Set(fMax, fMax - fStep, fSize);
                break;
            case 23:
                vPos.Set(fMax - fStep, fMax, fSize);
                break;
            }
            vPos.x = vPos.x + pvStep->x;
            vPos.y = vPos.y + pvStep->y;
            vPos.z = vPos.z + pvStep->z;
        }
        *(CVector*)pdwVertex = vPos;
        pdwVertex += uStride;
        vPos.x = vPos.x + pvStep->x;
        vPos.y = vPos.y + pvStep->y;
        vPos.z = vPos.z + pvStep->z;
    }

    pdwVertex = m_cDataArray.m_pacList;
    for (i = 0; i < GetVertexCount(); i++)
    {
        CVector* pvPos = (CVector*)pdwVertex;
        float fX = pvPos->x;
        pvPos->x = fX + m_vCenter.x;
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
// FUNCTION: AOA_2_8_0 0x520ea0
// ?GetEdgeEnd@CDxRoundBox@@QAEGG@Z
// FUNCTION: AOA_2_8_0 0x520ec0
// ?GetFaceStart@CDxRoundBox@@QAEGG@Z
// FUNCTION: AOA_2_8_0 0x520ee0
// ?GetFaceEnd@CDxRoundBox@@QAEGG@Z
// FUNCTION: AOA_2_8_0 0x520f00
// ?AddStrip@CDxRoundBox@@QAEXAAPAGGGGGGGGG@Z

// FUNCTION: AOA_2_8_0 0x521000
// ?SetFaceColor@CDxRoundBox@@QAEXABUSGfxColor@@@Z
void CDxRoundBox::SetFaceColor(const SGfxColor& rsColor)
{
    SetColor(m_wFirstFace, m_wFaceVertices, rsColor.GetARGB());
}

// FUNCTION: AOA_2_8_0 0x521040
// ?SetFace@CDxRoundBox@@QAEXGPBMI@Z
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

// FUNCTION: AOA_2_8_0 0x5210c0
// ?SetFaceVertex@CDxRoundBox@@QAEXGPBM@Z
void CDxRoundBox::SetFaceVertex(WORD wIndex, const float* pfFrom)
{
    memcpy(&m_cDataArray.m_pacList[(m_wFirstFace + wIndex) * m_uStride], pfFrom, m_uStride * 4);
}
