#line 2 "D:\\dv\\aoa\\Src\\DirectXCode\\DxFVF.cpp"
#include "Str.hpp"
#include "WinTypes.hpp"
#include "Dx7Api.hpp"
#include "DxFVF.hpp"
#include "GfxBox.hpp"

// GLOBAL: AOA_2_8_0 0x60781c
DWORD g_dwFrameStatA = 0;           // triangles drawn this frame
// GLOBAL: AOA_2_8_0 0x607820
DWORD g_dwFrameStatB = 0;           // vertices

// FUNCTION: AOA_2_8_0 0x52a5f0
// ??0CGfxList@@QAE@XZ
CGfxList::CGfxList() : m_cDataArray(true), m_cIndices(true), m_cCenters(true)
{
    m_cDataArray.SetGrowBy(128);
    m_cIndices.SetGrowBy(128);
    m_uFlags = 0;
    m_uStride = 0;
    m_uNormalIndex = 0;
    m_uDiffuseIndex = 0;
    m_uSpecularIndex = 0;
    m_uTex1Index = 0;
    m_uTexSize = 0;
    m_bShown = true;
    m_ePrimType = D3DPT_TRIANGLELIST;
    m_dwBuiltFVF = 0;
    m_uVertexUVCount = 0;
    m_bUnk61 = true;
}

// FUNCTION: AOA_2_8_0 0x52a660
// ??4CGfxList@@QAEXABV0@@Z
void CGfxList::operator=(const CGfxList& rcOther)
{
    m_ePrimType = rcOther.m_ePrimType;
    m_dwBuiltFVF = rcOther.m_dwBuiltFVF;
    m_cDataArray = rcOther.m_cDataArray;
    m_cIndices = rcOther.m_cIndices;
    m_uFlags = rcOther.m_uFlags;
    m_uStride = rcOther.m_uStride;
    m_uNormalIndex = rcOther.m_uNormalIndex;
    m_uDiffuseIndex = rcOther.m_uDiffuseIndex;
    m_uSpecularIndex = rcOther.m_uSpecularIndex;
    m_uTex1Index = rcOther.m_uTex1Index;
    m_uTexSize = rcOther.m_uTexSize;
    m_bShown = rcOther.m_bShown;
    m_uVertexUVCount = rcOther.m_uVertexUVCount;
    m_bUnk61 = rcOther.m_bUnk61;
    m_cCenters = rcOther.m_cCenters;
}

// FUNCTION: AOA_2_8_0 0x52a760
// ?MakeFVF@CGfxList@@SAK_N000H@Z
DWORD CGfxList::MakeFVF(bool bRHW, bool bDiffuse, bool bNormal, bool bSpecular, int iTexCount)
{
    DWORD dwFVF = bRHW ? D3DFVF_XYZRHW : D3DFVF_XYZ;
    if (bNormal)
    {
#line 144
        AOA_ASSERT(bRHW == false);
        dwFVF |= D3DFVF_NORMAL;
    }
    if (bDiffuse)
        dwFVF |= D3DFVF_DIFFUSE;
    if (bSpecular)
        dwFVF |= D3DFVF_SPECULAR;
    if (iTexCount)
        dwFVF |= iTexCount << D3DFVF_TEXCOUNT_SHIFT;
    return dwFVF;
}

// FUNCTION: AOA_2_8_0 0x52a7d0
// ?SetFVF@CGfxList@@QAEXK@Z
void CGfxList::SetFVF(DWORD dwFVF)
{
    m_uFlags = dwFVF;
    Rebuild();
}

// FUNCTION: AOA_2_8_0 0x52a7e0
// ?Setup@CGfxList@@QAEX_N00I@Z
void CGfxList::Setup(bool bRHW, bool bDiffuse, bool bNormal, unsigned int uTexCount)
{
    m_ePrimType = D3DPT_TRIANGLELIST;
    m_uFlags = bRHW ? D3DFVF_XYZRHW : D3DFVF_XYZ;
    SetDiffuse(bDiffuse);
    SetNormal(bNormal);
    SetTexCount(uTexCount);
    Rebuild();
}

// FUNCTION: AOA_2_8_0 0x52a880
// ?SetupStrip@CGfxList@@QAEX_N00I@Z
void CGfxList::SetupStrip(bool bRHW, bool bDiffuse, bool bNormal, unsigned int uTexCount)
{
    m_ePrimType = D3DPT_TRIANGLESTRIP;
    m_uFlags = bRHW ? D3DFVF_XYZRHW : D3DFVF_XYZ;
    SetDiffuse(bDiffuse);
    SetNormal(bNormal);
    SetTexCount(uTexCount);
    Rebuild();
}

// FUNCTION: AOA_2_8_0 0x52a920
// ?SetupLines@CGfxList@@QAEX_N0@Z
void CGfxList::SetupLines(bool bStrip, bool bRHW)
{
    m_ePrimType = bStrip ? D3DPT_LINESTRIP : D3DPT_LINELIST;
    m_uFlags = (bRHW ? D3DFVF_XYZRHW : D3DFVF_XYZ) | D3DFVF_DIFFUSE;
    Rebuild();
}

// FUNCTION: AOA_2_8_0 0x52a950
// ?HasDiffuse@CGfxList@@QAE_NXZ
bool CGfxList::HasDiffuse()
{
    return m_uFlags & D3DFVF_DIFFUSE ? true : false;
}

// FUNCTION: AOA_2_8_0 0x52a960
// ?HasTex@CGfxList@@QAE_NXZ
bool CGfxList::HasTex()
{
    return m_uFlags & D3DFVF_TEXCOUNT_MASK ? true : false;
}

// FUNCTION: AOA_2_8_0 0x52a970
// ?SetPos@CGfxList@@QAEX_N0@Z
void CGfxList::SetPos(bool bPos, bool bRHW)
{
    if (!bRHW)
    {
        m_uFlags &= ~D3DFVF_XYZRHW;
        if (bPos)
            m_uFlags |= D3DFVF_XYZ;
        else
            m_uFlags &= ~D3DFVF_XYZ;
    }
    else
    {
        m_uFlags &= ~(D3DFVF_XYZ | D3DFVF_NORMAL);
        if (bPos)
            m_uFlags |= D3DFVF_XYZRHW;
        else
            m_uFlags &= ~D3DFVF_XYZRHW;
    }
}

// FUNCTION: AOA_2_8_0 0x52a9c0
// ?SetNormal@CGfxList@@QAEX_N@Z
void CGfxList::SetNormal(bool bNormal)
{
    if (!(m_uFlags & D3DFVF_XYZRHW) && bNormal)
        m_uFlags |= D3DFVF_NORMAL;
    else
        m_uFlags &= ~D3DFVF_NORMAL;
}

// FUNCTION: AOA_2_8_0 0x52a9e0
// ?SetDiffuse@CGfxList@@QAEX_N@Z
void CGfxList::SetDiffuse(bool bDiffuse)
{
    if (bDiffuse)
        m_uFlags |= D3DFVF_DIFFUSE;
    else
        m_uFlags &= ~D3DFVF_DIFFUSE;
}

// FUNCTION: AOA_2_8_0 0x52aa00
// ?SetTexCount@CGfxList@@QAEXI@Z
void CGfxList::SetTexCount(unsigned int uCount)
{
    ClearTex();
#line 270
    AOA_ASSERT(uCount <= 3);
    m_uVertexUVCount = uCount;
    m_uFlags |= uCount << D3DFVF_TEXCOUNT_SHIFT;
}

// FUNCTION: AOA_2_8_0 0x52aa60
// ?ClearTex@CGfxList@@QAEXXZ
void CGfxList::ClearTex()
{
    m_uFlags &= ~D3DFVF_TEXCOUNT_MASK;
    m_uVertexUVCount = 0;
}

// FUNCTION: AOA_2_8_0 0x52aa80
// ?Rebuild@CGfxList@@QAEXXZ
void CGfxList::Rebuild()
{
    if (m_uFlags == m_dwBuiltFVF)
        return;
    m_cDataArray.RemoveAll();
    m_uStride = 0;
    m_uNormalIndex = 0;
    m_uDiffuseIndex = 0;
    m_uSpecularIndex = 0;
    m_uTex1Index = 0;
    if (m_uFlags & D3DFVF_XYZ)
    {
        m_uStride = 3 * sizeof(float);
        m_uNormalIndex = 3 * sizeof(float);
        m_uDiffuseIndex = 3 * sizeof(float);
        m_uSpecularIndex = 3 * sizeof(float);
        m_uTex1Index = 3 * sizeof(float);
    }
    else if (m_uFlags & D3DFVF_XYZRHW)
    {
        m_uStride = 4 * sizeof(float);
        m_uNormalIndex = 4 * sizeof(float);
        m_uDiffuseIndex = 4 * sizeof(float);
        m_uSpecularIndex = 4 * sizeof(float);
        m_uTex1Index = 4 * sizeof(float);
    }
    if (m_uFlags & D3DFVF_NORMAL)
    {
        m_uStride += 3 * sizeof(float);
        m_uDiffuseIndex += 3 * sizeof(float);
        m_uSpecularIndex += 3 * sizeof(float);
        m_uTex1Index += 3 * sizeof(float);
    }
    if (m_uFlags & D3DFVF_DIFFUSE)
    {
        m_uStride += sizeof(DWORD);
        m_uSpecularIndex += sizeof(DWORD);
        m_uTex1Index += sizeof(DWORD);
    }
    if (m_uFlags & D3DFVF_SPECULAR)
    {
        m_uStride += sizeof(DWORD);
        m_uTex1Index += sizeof(DWORD);
    }
    m_uVertexUVCount = (m_uFlags & D3DFVF_TEXCOUNT_MASK) >> D3DFVF_TEXCOUNT_SHIFT;
    m_uTexSize = m_uVertexUVCount * 2 * sizeof(float);
    m_uStride += m_uTexSize;
#line 341
    AOA_ASSERT(m_uStride % sizeof( float ) == 0);
    m_uStride /= sizeof(float);
    m_uNormalIndex /= sizeof(float);
    m_uDiffuseIndex /= sizeof(float);
    m_uSpecularIndex /= sizeof(float);
    m_uTex1Index /= sizeof(float);
    m_uTexSize /= sizeof(float);
    m_dwBuiltFVF = m_uFlags;
}

// FUNCTION: AOA_2_8_0 0x52abd0
// ?AddVertices@CGfxList@@QAEGI_N@Z
WORD CGfxList::AddVertices(unsigned int uCount, bool bKeep)
{
    if (!bKeep)
        m_cDataArray.Remove(-1, -1);
#line 361
    AOA_ASSERT(m_uStride);
    return m_cDataArray.Add(m_uStride * uCount, NULL) / m_uStride;
}

// FUNCTION: AOA_2_8_0 0x52ad00
// ?AddIndices@CGfxList@@QAEPAGI_N@Z
WORD* CGfxList::AddIndices(unsigned int uCount, bool bKeep)
{
    // the number of constants decides the order of two loads
    const long FROM_START = -1;
    const long TO_END = -1;
    const unsigned int NO_INDICES = 0;
    const int FIRST_INDEX = 0;
    if (!bKeep)
        m_cIndices.Remove(FROM_START, TO_END);
    if (uCount == NO_INDICES)
        return NULL;
    int iFirst = m_cIndices.Add(uCount, NULL);
    if (iFirst < FIRST_INDEX)
        return NULL;
    return &m_cIndices[iFirst];
}

// FUNCTION: AOA_2_8_0 0x52ae20
// ?RemoveVertices@CGfxList@@QAEXHH@Z
void CGfxList::RemoveVertices(int iFirst, int iCount)
{
    iFirst *= m_uStride;
    iCount *= m_uStride;
    if (iCount == 0)
        return;
    if (iFirst < 0)
        iFirst = m_cDataArray.GetCount() - iCount;
    if (iFirst < 0 || iCount < 0)
        m_cDataArray.Remove(-1, -1);
    else
        m_cDataArray.Remove(iFirst, iFirst + iCount - 1);
}

// FUNCTION: AOA_2_8_0 0x52af20
// ?RemoveIndices@CGfxList@@QAEXHH@Z
void CGfxList::RemoveIndices(int iFirst, int iCount)
{
    if (iCount == 0)
        return;
    if (iFirst < 0)
        iFirst = m_cIndices.GetCount() - iCount;
    if (iFirst < 0 || iCount < 0)
        m_cIndices.Remove(-1, -1);
    else
        m_cIndices.Remove(iFirst, iFirst + iCount - 1);
}

// moves iCount vertices from iFrom to before iTo; returns where they went
// FUNCTION: AOA_2_8_0 0x52b020
// ?MoveVertices@CGfxList@@QAEGHHH_N@Z
WORD CGfxList::MoveVertices(int iFrom, int iTo, int iCount, bool bFixIndices)
{
    int iVertices = GetVertexCount();
    if (iFrom < 0 || iFrom + iCount > iVertices)
        return 0xffff;
    if (iTo < 0)
        iTo = 0;
    if (iTo > iVertices)
        iTo = iVertices;
    if (iTo == iFrom)
        return iTo;
    unsigned int uSize = m_uStride * iCount * sizeof(DWORD);
    DWORD* pdwSaved = (DWORD*)new BYTE[uSize];
    DWORD* pdwFrom = &m_cDataArray[iFrom * m_uStride];
    memcpy(pdwSaved, pdwFrom, uSize);
    // the vertices that make room, and how far they go
    unsigned int uFirst;
    unsigned int uLast;
    int iShift;
    if (iFrom < iTo)
    {
        uFirst = iFrom + iCount;
        uLast = iTo - 1;
        iShift = -iCount;
        iTo -= iCount;
        unsigned int uMove = (iTo - iFrom) * m_uStride * sizeof(DWORD);
        memcpy(pdwFrom, (BYTE*)pdwFrom + uSize, uMove);
        memcpy((BYTE*)pdwFrom + uMove, pdwSaved, uSize);
    }
    else
    {
        uFirst = iTo;
        uLast = iFrom - 1;
        iShift = iCount;
        DWORD* pdwTo = &m_cDataArray[iTo * m_uStride];
        memmove((BYTE*)pdwTo + uSize, pdwTo, (iFrom - iTo) * m_uStride * sizeof(DWORD));
        memcpy(pdwTo, pdwSaved, uSize);
    }
    if (bFixIndices)
    {
        int iMoved = iTo - iFrom;
        unsigned int uFromLast = iFrom + iCount - 1;
        for (unsigned int i = 0; i < m_cIndices.GetCount(); i++)
        {
            WORD& rwIndex = m_cIndices[i];
            if (rwIndex >= uFirst && rwIndex <= uLast)
                rwIndex += iShift;
            else if (rwIndex >= (unsigned int)iFrom && rwIndex <= uFromLast)
                rwIndex += iMoved;
        }
    }
    if (pdwSaved)
        delete [] (BYTE*)pdwSaved;
    return iTo;
}

// FUNCTION: AOA_2_8_0 0x52b200
// ?MoveIndices@CGfxList@@QAEGHHH@Z
WORD CGfxList::MoveIndices(int iFrom, int iTo, int iCount)
{
    int iIndices = m_cIndices.GetCount();
    if (iFrom < 0 || iFrom + iCount > iIndices)
        return 0xffff;
    if (iTo < 0)
        iTo = 0;
    if (iTo > iIndices)
        iTo = iIndices;
    if (iTo == iFrom)
        return iTo;
    unsigned int uSize = iCount * sizeof(WORD);
    WORD* pwSaved = (WORD*)new BYTE[uSize];
    WORD* pwFrom = &m_cIndices[iFrom];
    memcpy(pwSaved, pwFrom, uSize);
    if (iFrom < iTo)
    {
        iTo -= iCount;
        unsigned int uMove = (iTo - iFrom) * sizeof(WORD);
        memcpy(pwFrom, (BYTE*)pwFrom + uSize, uMove);
        memcpy((BYTE*)pwFrom + uMove, pwSaved, uSize);
    }
    else
    {
        WORD* pwTo = &m_cIndices[iTo];
        memmove((BYTE*)pwTo + uSize, pwTo, (iFrom - iTo) * sizeof(WORD));
        memcpy(pwTo, pwSaved, uSize);
    }
    if (pwSaved)
        delete [] (BYTE*)pwSaved;
    return iTo;
}

// FUNCTION: AOA_2_8_0 0x52b330
// ?AddLine@CGfxList@@QAEGPBU_D3DVECTOR@@K0K@Z
WORD CGfxList::AddLine(const D3DVECTOR* pvEnd, DWORD dwEndColor, const D3DVECTOR* pvStart, DWORD dwStartColor)
{
    WORD wFirst = AddVertices(2, true);
    WORD* pwIndex = AddIndices(2, true);
    pwIndex[0] = wFirst;
    pwIndex[1] = wFirst + 1;
    float* pfPos = (float*)&m_cDataArray[wFirst * m_uStride];
    DWORD* pdwColor = &m_cDataArray[wFirst * m_uStride + m_uDiffuseIndex];
    *pfPos++ = pvStart->x;
    *pfPos++ = pvStart->y;
    *pfPos = pvStart->z;
    *pdwColor = dwStartColor;
    pfPos += m_uStride - 2;
    pdwColor += m_uStride;
    *pfPos++ = pvEnd->x;
    *pfPos++ = pvEnd->y;
    *pfPos = pvEnd->z;
    *pdwColor = dwEndColor;
    return wFirst;
}

// FUNCTION: AOA_2_8_0 0x52b410
// ?Enable@CGfxList@@QAEG_N@Z
WORD CGfxList::Enable(bool bKeep)
{
#line 649
    AOA_ASSERT(m_uStride);
    if (!bKeep)
    {
        m_cDataArray.Remove(-1, -1);
        m_cIndices.Remove(-1, -1);
    }
    WORD wFirst = m_cDataArray.AddNew(m_uStride * 4);
    wFirst = wFirst / (WORD)m_uStride;
    int iIndex = m_cIndices.AddNew(6);
    m_cIndices[iIndex] = wFirst;
    m_cIndices[iIndex + 1] = wFirst + 1;
    m_cIndices[iIndex + 2] = wFirst + 2;
    m_cIndices[iIndex + 3] = wFirst;
    m_cIndices[iIndex + 4] = wFirst + 2;
    m_cIndices[iIndex + 5] = wFirst + 3;
    return wFirst;
}

// FUNCTION: AOA_2_8_0 0x52b4f0
// ?AddFrame@CGfxList@@QAEG_N@Z
WORD CGfxList::AddFrame(bool bKeep)
{
    WORD wFirst = AddVertices(8, bKeep);
    WORD* pwIndex = AddIndices(18, bKeep);
    *pwIndex++ = wFirst;
    *pwIndex++ = wFirst + 1;
    *pwIndex++ = wFirst + 2;
    *pwIndex++ = wFirst;
    *pwIndex++ = wFirst + 2;
    *pwIndex++ = wFirst + 3;
    *pwIndex++ = wFirst + 3;
    *pwIndex++ = wFirst + 2;
    *pwIndex++ = wFirst + 4;
    *pwIndex++ = wFirst + 3;
    *pwIndex++ = wFirst + 4;
    *pwIndex++ = wFirst + 5;
    *pwIndex++ = wFirst + 5;
    *pwIndex++ = wFirst + 4;
    *pwIndex++ = wFirst + 6;
    *pwIndex++ = wFirst + 5;
    *pwIndex++ = wFirst + 6;
    *pwIndex++ = wFirst + 7;
    return wFirst;
}

// FUNCTION: AOA_2_8_0 0x52b620
// ?SetFramePosition@CGfxList@@QAEXHPBUSRect@@MMM@Z
void CGfxList::SetFramePosition(int iVertex, const SRect* prc, float fBevel, float fZ, float fRhw)
{
#line 695
    AOA_ASSERT(m_uFlags & D3DFVF_XYZRHW);
    unsigned int uSkip = m_uStride - 1;
    float* pfPos = (float*)&m_cDataArray[m_uStride * iVertex];
    float* pfZ = pfPos + 2;
    for (int i = 0; i < 18; i++)
    {
        *pfZ++ = fZ;
        *pfZ = fRhw;
        pfZ += uSkip;
    }
    float fLeft = prc->left - 0.5f;
    float fTop = prc->top - 0.5f;
    float fRight = prc->right + 0.5f;
    float fBottom = prc->bottom + 0.5f;
    *pfPos++ = fLeft + fBevel;
    *pfPos = fTop;
    pfPos += uSkip;
    *pfPos++ = fRight - fBevel;
    *pfPos = fTop;
    pfPos += uSkip;
    *pfPos++ = fRight;
    *pfPos = fTop + fBevel;
    pfPos += uSkip;
    *pfPos++ = fLeft;
    *pfPos = fTop + fBevel;
    pfPos += uSkip;
    *pfPos++ = fRight;
    *pfPos = fBottom - fBevel;
    pfPos += uSkip;
    *pfPos++ = fLeft;
    *pfPos = fBottom - fBevel;
    pfPos += uSkip;
    *pfPos++ = fRight - fBevel;
    *pfPos = fBottom;
    pfPos += uSkip;
    *pfPos++ = fLeft + fBevel;
    *pfPos = fBottom;
}

// a rectangle of rcSegments quads around rvCenter, wound so that the
// diagonals make a star
// FUNCTION: AOA_2_8_0 0x52b740
// ?AddGrid@CGfxList@@QAEGABVCVector@@00ABUSFVFUV@@ABUSDxTexSize@@@Z
WORD CGfxList::AddGrid(const CVector& rvCenter, const CVector& rvRight, const CVector& rvUp, const SFVFUV& rsSize, const SDxTexSize& cSegments)
{
#line 891
    AOA_ASSERT(cSegments.lx >= 1 && cSegments.ly >= 1);
    int iVertices = (cSegments.ly + 1) * (cSegments.lx + 1);
#line 896
    AOA_ASSERT(m_uStride);
    CVarArray<DWORD>& rcData = m_cDataArray;
    WORD wFirst = rcData.Add(m_uStride * iVertices, NULL);
    int iFirst = wFirst / (int)m_uStride;
    DWORD dwColor = 0xb42d4d81;
    SetColor(iFirst, iVertices, dwColor);

    SFVFUV sPart = rsSize;
    sPart.u = (sPart.u * 0.5f);
    sPart.v = sPart.v * 0.5f;
    CVector vRow = -rvRight * sPart.u + rvUp * sPart.v + rvCenter;
    sPart.u = (rsSize.u / cSegments.lx);
    sPart.v = rsSize.v / cSegments.ly;
    CVector vStepX = rvRight * sPart.u;
    CVector vStepY = -rvUp * sPart.v;

    unsigned int uColumns = cSegments.lx + 1;
    int uStride = m_uStride;
    DWORD* pdwRow = &rcData[iFirst * uStride];
    float* pfRow = (float*)pdwRow;
    int uRow = m_uStride * uColumns;
    int iRow;
    for (iRow = 0; iRow <= cSegments.ly; iRow++)
    {
        float* pfPos = &pfRow[iRow * uRow];
        float fRow = (float)iRow;
        CVector vPos = vRow + vStepY * fRow;
        for (unsigned int i = 0; i < uColumns; i++)
        {
            CVector* pvPos = (CVector*)pfPos;
            *pvPos = vPos;
            pfPos += uStride;
            vPos.x = vPos.x + vStepX.x;
            vPos.y = vStepX.y + vPos.y;
            vPos.z = vStepX.z + vPos.z;
        }
    }

    int iColumns = cSegments.lx + 1;
    const int& riRows = cSegments.ly + 1;
    int iBands = riRows - 1;
    int iIndices = (iColumns * 6 - 6) * iBands;
    int iIndex = m_cIndices.Add(iIndices, NULL);
    for (iRow = 0; iRow < iBands; iRow++)
    {
        int iMiddle = cSegments.ly >> 1;
        bool bFlip = iRow > iMiddle;
        WORD wRow = iColumns * iRow;
        for (short sVertex = wRow; sVertex < wRow - 1 + iColumns; sVertex++)
        {
            m_cIndices[iIndex++] = sVertex;
            m_cIndices[iIndex++] = sVertex + 1;
            int iColumn = sVertex - wRow;
            if (iColumn == cSegments.lx >> 1)
                bFlip = bFlip == false;
            if (bFlip)
            {
                m_cIndices[iIndex++] = sVertex + iColumns + 1;
                m_cIndices[iIndex++] = sVertex;
                m_cIndices[iIndex++] = sVertex + iColumns + 1;
            }
            else
            {
                m_cIndices[iIndex++] = sVertex + iColumns;
                m_cIndices[iIndex++] = sVertex + 1;
                m_cIndices[iIndex++] = sVertex + iColumns + 1;
            }
            m_cIndices[iIndex++] = sVertex + iColumns;
        }
    }
    return iFirst;
}

// FUNCTION: AOA_2_8_0 0x52bdf0
// ?SetVertex@CGfxList@@QAEXHMMM@Z
void CGfxList::SetVertex(int iVertex, float fX, float fY, float fZ)
{
#line 990
    AOA_ASSERT(m_cDataArray.GetCount() > 0);
    float* pfPos = (float*)&m_cDataArray[m_uStride * iVertex];
    pfPos[0] = fX;
    pfPos[1] = fY;
    pfPos[2] = fZ;
}

// FUNCTION: AOA_2_8_0 0x52be50
// ?SetVertices@CGfxList@@QAEXHIPBVCVector@@@Z
void CGfxList::SetVertices(int iVertex, unsigned int uCount, const CVector* pvPos)
{
#line 1002
    AOA_ASSERT(m_cDataArray.GetCount() > 0);
    AOA_ASSERT(uCount <= GetVertexCount());
    DWORD* pdwPos = &m_cDataArray[m_uStride * iVertex];
    for (unsigned int i = 0; i < uCount; i++)
    {
        *(CVector*)pdwPos = *pvPos++;
        pdwPos += m_uStride;
    }
}

// FUNCTION: AOA_2_8_0 0x52bf00
// ?SetVertexRHW@CGfxList@@QAEXHMMMM@Z
void CGfxList::SetVertexRHW(int iVertex, float fX, float fY, float fZ, float fRhw)
{
#line 1016
    AOA_ASSERT(m_cDataArray.GetCount() > 0);
    float* pfPos = (float*)&m_cDataArray[m_uStride * iVertex];
    pfPos[0] = fX;
    pfPos[1] = fY;
    pfPos[2] = fZ;
    pfPos[3] = fRhw;
}

// FUNCTION: AOA_2_8_0 0x52bf60
// ?SetPosition@CGfxList@@QAEXHPBUSRect@@MM@Z
void CGfxList::SetPosition(int iVertex, const SRect* prc, float fZ, float fRhw)
{
#line 1029
    AOA_ASSERT(m_cDataArray.GetCount() > 0);
    float* pfPos = (float*)&m_cDataArray[m_uStride * iVertex];
    unsigned int uSkip = m_uStride - 3;
    float fLeft = prc->left - 0.5f;
    float fRight = prc->right + 0.5f;
    float fTop = prc->top - 0.5f;
    float fBottom = prc->bottom + 0.5f;
    *pfPos++ = fLeft;
    *pfPos++ = fTop;
    *pfPos++ = fZ;
    *pfPos = fRhw;
    pfPos += uSkip;
    *pfPos++ = fRight;
    *pfPos++ = fTop;
    *pfPos++ = fZ;
    *pfPos = fRhw;
    pfPos += uSkip;
    *pfPos++ = fRight;
    *pfPos++ = fBottom;
    *pfPos++ = fZ;
    *pfPos = fRhw;
    pfPos += uSkip;
    *pfPos++ = fLeft;
    *pfPos++ = fBottom;
    *pfPos++ = fZ;
    *pfPos = fRhw;
}

// FUNCTION: AOA_2_8_0 0x52c050
// ?SetTexRect@CGfxList@@QAEXHHPBUSRect@@MM@Z
void CGfxList::SetTexRect(int iVertex, int iStage, const SRect* prc, float fWidth, float fHeight)
{
#line 1064
    AOA_ASSERT(m_cDataArray.GetCount() > 0);
    AOA_ASSERT(m_uVertexUVCount > 0);
    float fLeft = prc->left / fWidth;
    float fRight = (prc->right + 1.0f) / fWidth;
    float fTop = prc->top / fHeight;
    float fBottom = (prc->bottom + 1.0f) / fHeight;
    float* pfUV = (float*)&m_cDataArray[m_uStride * iVertex + m_uTex1Index + iStage * 8];
    unsigned int uSkip = m_uStride - 1;
    *pfUV++ = fLeft;
    *pfUV = fTop;
    pfUV += uSkip;
    *pfUV++ = fRight;
    *pfUV = fTop;
    pfUV += uSkip;
    *pfUV++ = fRight;
    *pfUV = fBottom;
    pfUV += uSkip;
    *pfUV++ = fLeft;
    *pfUV = fBottom;
}

// FUNCTION: AOA_2_8_0 0x52c140
// ?SetTexCoords@CGfxList@@QAEXHHPBM0@Z
void CGfxList::SetTexCoords(int iVertex, int iStage, const float* pfMin, const float* pfMax)
{
#line 1092
    AOA_ASSERT(m_cDataArray.GetCount() > 0);
    AOA_ASSERT(m_uVertexUVCount > 0);
    float fLeft = pfMin[0];
    float fTop = pfMin[1];
    float fRight = pfMax[0];
    float fBottom = pfMax[1];
    float* pfUV = (float*)&m_cDataArray[m_uStride * iVertex + m_uTex1Index + iStage * 8];
    unsigned int uSkip = m_uStride - 1;
    *pfUV++ = fLeft;
    *pfUV = fTop;
    pfUV += uSkip;
    *pfUV++ = fRight;
    *pfUV = fTop;
    pfUV += uSkip;
    *pfUV++ = fRight;
    *pfUV = fBottom;
    pfUV += uSkip;
    *pfUV++ = fLeft;
    *pfUV = fBottom;
}

// FUNCTION: AOA_2_8_0 0x52c220
// ?SetVertexColor@CGfxList@@QAEXHK@Z
void CGfxList::SetVertexColor(int iVertex, DWORD dwColor)
{
#line 1152
    AOA_ASSERT(m_uFlags & D3DFVF_DIFFUSE);
#line 1155
    AOA_ASSERT(m_cDataArray.GetCount() > 0);
    m_cDataArray[m_uStride * iVertex + m_uDiffuseIndex] = dwColor;
}

// FUNCTION: AOA_2_8_0 0x52c2a0
// ?SetColor@CGfxList@@QAEXHHK@Z
void CGfxList::SetColor(int iVertex, int iCount, DWORD dwColor)
{
#line 1167
    AOA_ASSERT(m_uFlags & D3DFVF_DIFFUSE);
#line 1170
    AOA_ASSERT(m_cDataArray.GetCount() > 0);
    DWORD* pdwColor = &m_cDataArray[m_uStride * iVertex + m_uDiffuseIndex];
    for (int i = 0; i < iCount; i++)
    {
        *pdwColor = dwColor;
        pdwColor += m_uStride;
    }
}

// FUNCTION: AOA_2_8_0 0x52c340
// ?SetAllColors@CGfxList@@QAEXABUSGfxColor@@@Z
void CGfxList::SetAllColors(const SGfxColor& rsColor)
{
#line 1186
    AOA_ASSERT(m_uFlags & D3DFVF_DIFFUSE);
    int iCount = GetVertexCount();
    SetColor(0, iCount, rsColor.GetARGB());
}

// FUNCTION: AOA_2_8_0 0x52c3c0
// ?SetVertexUV@CGfxList@@QAEXHIMM@Z
void CGfxList::SetVertexUV(int iVertex, unsigned int uIndex, float fU, float fV)
{
#line 1220
    AOA_ASSERT(uIndex < m_uVertexUVCount);
    AOA_ASSERT(m_cDataArray.GetCount() > 0);
#line 1223
    AOA_ASSERT(m_uTex1Index);
    float* pfUV = (float*)&m_cDataArray[m_uTex1Index + m_uStride * iVertex + uIndex * 2];
    *pfUV++ = fU;
    *pfUV = fV;
}

// FUNCTION: AOA_2_8_0 0x52c480
// ?AddToBox@CGfxList@@QAEXPAVCGfxBox@@@Z
void CGfxList::AddToBox(CGfxBox* pcBox)
{
#line 1235
    AOA_ASSERT(pcBox);
    DWORD* pdwPos = m_cDataArray.GetList();
    for (unsigned int i = 0; i < GetVertexCount(); i++)
    {
        pcBox->AddPoint((D3DVECTOR*)pdwPos);
        pdwPos += m_uStride;
    }
}

// FUNCTION: AOA_2_8_0 0x52c4f0
// ?MakeCenters@CGfxList@@QAEXXZ
void CGfxList::MakeCenters()
{
    unsigned int uIndices = m_cIndices.GetCount();
    if (uIndices == 0)
        return;
    m_cCenters.SetSize(uIndices / 3);
    WORD* pwIndex = m_cIndices.GetList();
    WORD* pwLast = pwIndex + m_cIndices.GetCount() - 1;
    DWORD* pdwData = m_cDataArray.GetList();
    unsigned int uStride = m_uStride;
    CVector* pvCenter = m_cCenters.GetList();
    while (pwIndex <= pwLast)
    {
        *pvCenter = *(CVector*)(pdwData + *pwIndex++ * uStride);
        *pvCenter += *(CVector*)(pdwData + *pwIndex++ * uStride);
        *pvCenter += *(CVector*)(pdwData + *pwIndex++ * uStride);
        *pvCenter *= 1.0f / 3.0f;
        pvCenter++;
    }
}

// FUNCTION: AOA_2_8_0 0x52c5f0
// ?Draw@CGfxList@@QAEXPAUIDirect3DDevice7@@K@Z
void CGfxList::Draw(IDirect3DDevice7* piDevice, DWORD dwFlags)
{
    int iVertices = GetVertexCount();
    if (iVertices == 0)
        return;
    if (dwFlags == -1)
        dwFlags = 0;
    HRESULT hr;
    if (m_cIndices.GetCount() != 0)
    {
        hr = piDevice->DrawIndexedPrimitive(m_ePrimType, m_uFlags, m_cDataArray.m_pacList, iVertices,
            m_cIndices.m_pacList, m_cIndices.m_uCount, dwFlags);
        g_dwFrameStatA += m_cIndices.GetCount() / 3;
    }
    else
    {
        hr = piDevice->DrawPrimitive(m_ePrimType, m_uFlags, m_cDataArray.m_pacList, iVertices, dwFlags);
        g_dwFrameStatA += iVertices / 3;
    }
    g_dwFrameStatB += iVertices;
    if (hr != D3D_OK)
#line 1304
        DxReportError(hr, "(Error) FVF DrawPrimitive failed.", __FILE__, __LINE__);
}

// FUNCTION: AOA_2_8_0 0x52c6c0
// ?DrawCount@CGfxList@@QAEXPAUIDirect3DDevice7@@HHK@Z
void CGfxList::DrawCount(IDirect3DDevice7* piDevice, int iVertices, int iIndices, DWORD dwFlags)
{
    if (iVertices < 0 || iVertices > (int)GetVertexCount())
        iVertices = GetVertexCount();
    if (iVertices == 0)
        return;
    if (iIndices < 0 || iIndices > (int)m_cIndices.GetCount())
        iIndices = m_cIndices.GetCount();
    if (dwFlags == -1)
        dwFlags = 0;
    HRESULT hr;
    if (iIndices != 0)
    {
        hr = piDevice->DrawIndexedPrimitive(m_ePrimType, m_uFlags, m_cDataArray.m_pacList, iVertices,
            m_cIndices.m_pacList, iIndices, dwFlags);
        g_dwFrameStatA += iIndices / 3;
    }
    else
    {
        hr = piDevice->DrawPrimitive(m_ePrimType, m_uFlags, m_cDataArray.m_pacList, iVertices, dwFlags);
        g_dwFrameStatA += iVertices / 3;
    }
    g_dwFrameStatB += iVertices;
    if (hr != D3D_OK)
#line 1345
        DxReportError(hr, "(Error) FVF DrawPrimitive failed.", __FILE__, __LINE__);
}
// TEMPLATE: AOA_2_8_0 0x502c70
// ?Add@?$CVarArray@G@@QAEIIPBG@Z
