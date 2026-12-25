// The mesh of a box with rounded edges. The original file is not known.
#include "../AoAClientCode/StdAfx.h"
#include <d3d.h>
#include "DxRoundBox.hpp"

// FUNCTION: 0x51e230 ??0CDxRoundBox@@QAE@XZ
CDxRoundBox::CDxRoundBox()
{
    Setup(false, true, false, 0);
}

// FUNCTION: 0x520ea0 ?GetEdgeEnd@CDxRoundBox@@QAEGG@Z
WORD CDxRoundBox::GetEdgeEnd(WORD wEdge)
{
    return (WORD)((m_wPoints - 1) * wEdge + m_wEdgePoints + 7);
}

// FUNCTION: 0x520ec0 ?GetFaceStart@CDxRoundBox@@QAEGG@Z
WORD CDxRoundBox::GetFaceStart(WORD wFace)
{
    return (WORD)((m_wPoints - 3) * wFace + m_wFirstFace + 24);
}

// FUNCTION: 0x520ee0 ?GetFaceEnd@CDxRoundBox@@QAEGG@Z
WORD CDxRoundBox::GetFaceEnd(WORD wFace)
{
    return (WORD)((m_wPoints - 3) * wFace + m_wFirstFace + m_wFacePoints + 23);
}

// FUNCTION: 0x520f00 ?AddStrip@CDxRoundBox@@QAEXAAPAGGGGGGGGG@Z
void CDxRoundBox::AddStrip(WORD*& rpwIndex, WORD w1, WORD w2, WORD w3, WORD w4, WORD w5, WORD w6, WORD w7, WORD w8)
{
    *rpwIndex++ = w5;
    *rpwIndex++ = w3;
    *rpwIndex++ = w6;
    *rpwIndex++ = w3;
    *rpwIndex++ = w2;
    *rpwIndex++ = w6;
    *rpwIndex++ = w6;
    *rpwIndex++ = w2;
    *rpwIndex++ = w1;
    *rpwIndex++ = w2;
    *rpwIndex++ = w7;
    *rpwIndex++ = w1;
    *rpwIndex++ = w2;
    *rpwIndex++ = w4;
    *rpwIndex++ = w7;
    *rpwIndex++ = w4;
    *rpwIndex++ = w8;
    *rpwIndex++ = w7;
}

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
