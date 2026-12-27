// Boxes drawn as lines (0x51db00-0x51e224; the original's file name is unknown).
#include "Str.hpp"
#include "WinTypes.hpp"
#include "DxBox.hpp"
#include "DxMesh.hpp"

// FUNCTION: AOA_2_8_0 0x51db00
// ??0CDxBox@@QAE@PBVCGfxBox@@@Z
CDxBox::CDxBox(const CGfxBox* pcBox) : m_cPlace(true)
{
    m_cVertices.SetSimpleCopy(true);
    m_cLines.SetSimpleCopy(true);
    m_cPairs.SetSimpleCopy(true);
    m_iType = 0;
    m_bShowAxes = false;
    m_cAxes.SetupLines(false, false);
    m_cPlace.SetIdentity();
    if (pcBox)
        SetBox(pcBox, 0xffffff);
}

// SYNTHETIC: AOA_2_8_0 0x51dc10
// ??_GCDxBox@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x51dc30
// ??1CDxBox@@UAE@XZ
// (written by the compiler)

// Copies a list by way of Assign (placeholder name).
static inline void CopyList(CVarArray<short>& rcTo, const CVarArray<short>& rcFrom)
{
    rcTo.m_bSimpleCopy = rcFrom.m_bSimpleCopy;
    rcTo.Assign(rcFrom.m_uCount, rcFrom.m_pacList);
}

// FUNCTION: AOA_2_8_0 0x51dd60
// ??4CDxBox@@QAEAAV0@ABV0@@Z
CDxBox& CDxBox::operator=(const CDxBox& rcOther)
{
    m_cName = rcOther.m_cName;
    m_cVertices = rcOther.m_cVertices;
    m_cLines = rcOther.m_cLines;
    CopyList(m_cPairs, rcOther.m_cPairs);
    m_bShowAxes = rcOther.m_bShowAxes;
    m_cAxes = rcOther.m_cAxes;
    m_iType = rcOther.m_iType;
    return *this;
}

// FUNCTION: AOA_2_8_0 0x51de40
// ?SetAxes@CDxBox@@QAEXPBVCGfxBox@@@Z
void CDxBox::SetAxes(const CGfxBox* pcBox)
{
    WORD wFirst = m_cAxes.AddVertices(6, false);
    WORD* pwIndex = m_cAxes.AddIndices(6, false);
    float* pfVertex = m_cAxes.GetVertex(wFirst);
    unsigned int uStride = m_cAxes.GetStride();
    for (int i = 0; i < 3; i++)
    {
        float* pfStart = pfVertex + i * uStride * 2;
        pfStart[0] = 0.0f;
        pfStart[1] = 0.0f;
        pfStart[2] = 0.0f;
    }
    for (WORD w = 0; w < 6; w++)
        *pwIndex++ = w;

    float fLength = pcBox->m_fRadius * 0.5f;
    if (fLength > 30.0f)
        fLength = 30.0f;
    fLength *= 10.0f;

    pfVertex += uStride;
    ((CVector*)pfVertex)->Set(fLength, 0.0f, 0.0f);
    pfVertex += 3;
    *(DWORD*)(pfVertex - uStride) = 0xffff0000;
    *(DWORD*)pfVertex = 0xffff0000;
    pfVertex += uStride + 1;
    pfVertex[0] = 0.0f;
    pfVertex[1] = fLength;
    pfVertex[2] = 0.0f;
    pfVertex += 3;
    *(DWORD*)(pfVertex - uStride) = 0xff0000ff;
    *(DWORD*)pfVertex = 0xff0000ff;
    pfVertex += uStride + 1;
    float fTop = pcBox->m_vMax.z;
    ((CVector*)pfVertex)->Set(0.0f, 0.0f, fTop + fLength);
    pfVertex += 3;
    *(DWORD*)(pfVertex - uStride) = 0xff00ff00;
    *(DWORD*)pfVertex = 0xff00ff00;
}

// FUNCTION: AOA_2_8_0 0x51df40
// ?SetBox@CDxBox@@QAEXPBVCGfxBox@@K@Z
void CDxBox::SetBox(const CGfxBox* pcBox, DWORD dwColor)
{
    m_iType = 1;
    m_cLines.SetSize(10);
    m_cLines[0] = 5;
    m_cLines[1] = 0;
    m_cLines[2] = 6;
    m_cLines[3] = 3;
    m_cLines[4] = 5;
    m_cLines[5] = 7;
    m_cLines[6] = 1;
    m_cLines[7] = 4;
    m_cLines[8] = 2;
    m_cLines[9] = 7;
    m_cPairs.SetSize(6);
    m_cPairs[0] = 0;
    m_cPairs[1] = 2;
    m_cPairs[2] = 6;
    m_cPairs[3] = 4;
    m_cPairs[4] = 3;
    m_cPairs[5] = 1;

    D3DVECTOR avCorners[8];
    avCorners[0] = pcBox->m_vMax;
    avCorners[1] = pcBox->m_vMin;
    avCorners[2] = pcBox->m_vMax;
    avCorners[2].x = pcBox->m_vMin.x;
    avCorners[5] = pcBox->m_vMax;
    avCorners[5].y = pcBox->m_vMin.y;
    avCorners[6] = pcBox->m_vMax;
    avCorners[6].z = pcBox->m_vMin.z;
    avCorners[3] = pcBox->m_vMin;
    avCorners[3].x = pcBox->m_vMax.x;
    avCorners[4] = pcBox->m_vMin;
    avCorners[4].y = pcBox->m_vMax.y;
    avCorners[7] = pcBox->m_vMin;
    avCorners[7].z = pcBox->m_vMax.z;

    m_cVertices.SetSize(8);
    for (unsigned int i = 0; i < 8; i++)
    {
        const D3DVECTOR& rvCorner = avCorners[i];
        m_cVertices[i].m_vPos.x = rvCorner.x;
        m_cVertices[i].m_vPos.y = rvCorner.y;
        m_cVertices[i].m_vPos.z = rvCorner.z;
        m_cVertices[i].m_dwDiffuse = dwColor;
    }
    SetAxes(pcBox);
}

// FUNCTION: AOA_2_8_0 0x51e160
// ?SetColor@CDxBox@@QAEXK@Z
void CDxBox::SetColor(DWORD dwColor)
{
    for (unsigned int i = 0; i < m_cVertices.GetCount(); i++)
        m_cVertices[i].m_dwDiffuse = dwColor;
}

// FUNCTION: AOA_2_8_0 0x51e190
// ?Draw@CDxBox@@QAEXPAUIDirect3DDevice7@@_N@Z
void CDxBox::Draw(IDirect3DDevice7* piDevice, bool bPlace)
{
    if (bPlace)
    {
        D3DMATRIX sMatrix;
        CDxMesh::ToD3DMatrix(&sMatrix, &m_cPlace);
        piDevice->SetTransform(D3DTRANSFORMSTATE_WORLD, &sMatrix);
    }
    if (m_bShowAxes)
        m_cAxes.Draw(piDevice, 0);
    if (m_cLines.GetCount())
        piDevice->DrawIndexedPrimitive(D3DPT_LINESTRIP, D3DFVF_LVERTEX, m_cVertices.GetList(), m_cVertices.GetCount(),
                                       (LPWORD)m_cLines.GetList(), m_cLines.GetCount(), 0);
    if (m_cPairs.GetCount())
        piDevice->DrawIndexedPrimitive(D3DPT_LINELIST, D3DFVF_LVERTEX, m_cVertices.GetList(), m_cVertices.GetCount(),
                                       (LPWORD)m_cPairs.GetList(), m_cPairs.GetCount(), 0);
}
