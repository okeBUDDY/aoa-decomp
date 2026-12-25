// FLAGS: /MD /W3 /GX /O2 /Ob2 /DWIN32 /DNDEBUG /D_WINDOWS /D_AFXDLL /D_MBCS
// Rectangles and frames drawn from one vertex list (original:
// D:\dv\aoa\src\DirectXCode\DxFVFBlock.cpp, 0x52c7c0-0x52e10f).
#include "../AoAClientCode/StdAfx.h"
#include "../UtilCode/AoAAssert.hpp"
#include "DxWin.hpp"

#define VERTICES_PER_RECT 4
#define INDICES_PER_RECT  6

// The vertex of index iIndex in a list of rectangles: 0 1 2, 1 2 3 of each
static inline WORD GetRectIndex(WORD wFirst, int iIndex)
{
    WORD wCorner = iIndex % INDICES_PER_RECT;
    return wFirst + wCorner % 3 + iIndex / INDICES_PER_RECT * VERTICES_PER_RECT + (wCorner >> 2);
}

// FUNCTION: 0x52c7c0 ??0CDxFVFBlock@@QAE@H@Z
CDxFVFBlock::CDxFVFBlock(int iArg)
{
    m_cBlocks.SkipFirst();
    m_cVertices.Setup(true, true, false, 0);
    ResetCounts();
    m_dwUnk08 = 0;
    m_iUnk0c = iArg;
    m_bUnk00 = true;
}

// FUNCTION: 0x52c8b0 ?Setup@CDxFVFBlock@@QAEX_N00I@Z
void CDxFVFBlock::Setup(bool bRHW, bool bDiffuse, bool bNormal, unsigned int uTexCount)
{
    m_cBlocks.DeleteAll();
    m_cVertices.Clear(true);
    m_uIndices = 0;
    m_uVertices = 0;
    m_cVertices.Setup(bRHW, bDiffuse, bNormal, uTexCount);
}

// FUNCTION: 0x52c980 ?AddRects@CDxFVFBlock@@QAEHHH@Z
int CDxFVFBlock::AddRects(int iRects, int iId)
{
    WORD wVertices = iRects * VERTICES_PER_RECT;
    WORD wFirst = m_cVertices.AddVertices(wVertices, true);
    WORD wFirstIndex = m_cVertices.m_cIndices.GetCount();
    WORD wIndices = iRects * INDICES_PER_RECT;
    WORD* pwIndex = m_cVertices.AddIndices(wIndices, true);
    for (WORD i = 0; i < wIndices; i++)
    {
        WORD wCorner = i % INDICES_PER_RECT;
        *pwIndex++ = wFirst + wCorner % 3 + i / INDICES_PER_RECT * VERTICES_PER_RECT + (wCorner >> 2);
    }

    unsigned int uSlot = 0;
    bool bSeveral = iRects > 1;
    for (int j = 0; j < iRects; j++)
    {
        SBlock* psNew = m_cBlocks.AddNew(&uSlot, bSeveral);
        psNew->m_uNumber = uSlot;
    }
    SBlock* psFirst = m_cBlocks.m_cPtrList[uSlot - iRects + 1];
    for (WORD w = 0; w < iRects; w++)
    {
        SBlock* psBlock = m_cBlocks.m_cPtrList[psFirst->m_uNumber + w];
        psBlock->eType = ceRHWRectangle;
        psBlock->m_uFirstVertex = wFirst + w * VERTICES_PER_RECT;
        psBlock->m_uFirstIndex = wFirstIndex + w * INDICES_PER_RECT;
        psBlock->m_uVertices = VERTICES_PER_RECT;
        psBlock->m_uIndices = INDICES_PER_RECT;
        psBlock->m_iId = iId;
        psBlock->m_bShown = true;
        m_cVertices.SetColor(psBlock->m_uFirstVertex, VERTICES_PER_RECT, 0xffffffff);
    }
    m_uVertices += wVertices;
    m_uIndices += wIndices;
    return psFirst->m_uNumber;
}

// FUNCTION: 0x52cb20 ?AddFrame@CDxFVFBlock@@QAEHHH@Z
int CDxFVFBlock::AddFrame(int iRects, int iId)
{
    WORD wVertices = iRects * VERTICES_PER_RECT;
    WORD wFirst = m_cVertices.AddVertices(wVertices, true);
    WORD wFirstIndex = m_cVertices.m_cIndices.GetCount();
    WORD wIndices = iRects * INDICES_PER_RECT;
    WORD* pwIndex = m_cVertices.AddIndices(wIndices, true);
    for (WORD i = 0; i < wIndices; i++)
    {
        WORD wCorner = i % INDICES_PER_RECT;
        *pwIndex++ = wFirst + wCorner % 3 + i / INDICES_PER_RECT * VERTICES_PER_RECT + (wCorner >> 2);
    }

    unsigned int uSlot = 0;
    bool bSeveral = iRects > 1;
    m_cBlocks.AddNew(&uSlot)->m_uNumber = uSlot;
    SBlock* psBlock = m_cBlocks.m_cPtrList[uSlot];
    psBlock->eType = ceRHWFrame;
    psBlock->m_uFirstVertex = wFirst;
    psBlock->m_uFirstIndex = wFirstIndex;
    psBlock->m_uVertices = iRects * VERTICES_PER_RECT;
    psBlock->m_uIndices = wIndices;
    psBlock->uRectCount = iRects;
    psBlock->m_iId = iId;
    psBlock->m_bShown = true;
    m_cVertices.SetColor(wFirst, wVertices, 0xffffffff);
    m_uVertices += wVertices;
    m_uIndices += wIndices;
    return psBlock->m_uNumber;
}

// FUNCTION: 0x52cc70 ?Add3DRects@CDxFVFBlock@@QAEHH@Z
int CDxFVFBlock::Add3DRects(int iRects)
{
    WORD wVertices = iRects * VERTICES_PER_RECT;
    WORD wFirst = m_cVertices.AddVertices(wVertices, true);
    WORD wFirstIndex = m_cVertices.m_cIndices.GetCount();
    WORD wIndices = iRects * INDICES_PER_RECT;
    WORD* pwIndex = m_cVertices.AddIndices(wIndices, true);
    for (WORD i = 0; i < wIndices; i++)
    {
        WORD wCorner = i % INDICES_PER_RECT;
        *pwIndex++ = wFirst + wCorner % 3 + i / INDICES_PER_RECT * VERTICES_PER_RECT + (wCorner >> 2);
    }

    unsigned int uSlot = 0;
    bool bSeveral = iRects > 1;
    for (int j = 0; j < iRects; j++)
    {
        SBlock* psNew = m_cBlocks.AddNew(&uSlot, bSeveral);
        psNew->m_uNumber = uSlot;
    }
    SBlock* psFirst = m_cBlocks.m_cPtrList[uSlot - iRects + 1];
    for (WORD w = 0; w < iRects; w++)
    {
        SBlock* psBlock = m_cBlocks.m_cPtrList[psFirst->m_uNumber + w];
        psBlock->eType = ce3DRectangle;
        psBlock->m_uFirstVertex = wFirst + w * VERTICES_PER_RECT;
        psBlock->m_uFirstIndex = wFirstIndex + w * INDICES_PER_RECT;
        psBlock->m_uVertices = VERTICES_PER_RECT;
        psBlock->m_uIndices = INDICES_PER_RECT;
        psBlock->m_bShown = true;
        m_cVertices.SetColor(psBlock->m_uFirstVertex, VERTICES_PER_RECT, 0xffffffff);
    }
    m_uVertices += wVertices;
    m_uIndices += wIndices;
    return psFirst->m_uNumber;
}

// FUNCTION: 0x52ce10 ?Remove@CDxFVFBlock@@QAEXH@Z
void CDxFVFBlock::Remove(int iBlock)
{
    SBlock* psBlock = m_cBlocks.GetAt(iBlock);
    if (psBlock != NULL)
    {
        WORD wVertices = psBlock->m_uVertices;
        for (SBlock* psOther = m_cBlocks.GetFirst(); psOther; psOther = m_cBlocks.GetNext())
        {
            if (psOther == psBlock)
                continue;
            if (psOther->m_uFirstVertex > psBlock->m_uFirstVertex)
            {
                psOther->m_uFirstVertex -= wVertices;
                WORD* pwIndex = &m_cVertices.m_cIndices[psOther->m_uFirstIndex];
                for (unsigned int i = 0; i < psOther->m_uIndices; i++)
                    *pwIndex++ -= wVertices;
            }
            if (psOther->m_uFirstIndex > psBlock->m_uFirstIndex)
                psOther->m_uFirstIndex -= psBlock->m_uIndices;
        }
        m_uVertices -= psBlock->m_uVertices;
        m_uIndices -= psBlock->m_uIndices;
        m_cVertices.RemoveVertices(psBlock->m_uFirstVertex, psBlock->m_uVertices);
        m_cVertices.RemoveIndices(psBlock->m_uFirstIndex, psBlock->m_uIndices);
        m_cBlocks.Delete(iBlock);
    }
}

// FUNCTION: 0x52d010 ?GetVertices@CDxFVFBlock@@QAEPAMHPAH@Z
float* CDxFVFBlock::GetVertices(int iBlock, int* piStride)
{
    SBlock* psBlock = m_cBlocks.GetAt(iBlock);
    if (psBlock == NULL)
        return NULL;
    if (piStride != NULL)
        *piStride = m_cVertices.GetStride();
    return m_cVertices.GetVertex(psBlock->m_uFirstVertex);
}

// FUNCTION: 0x52d060 ?FindId@CDxFVFBlock@@QAEHH@Z
int CDxFVFBlock::FindId(int iId)
{
    for (SBlock* psBlock = m_cBlocks.GetFirst(); psBlock; psBlock = m_cBlocks.GetNext())
        if (psBlock->m_iId == iId)
            return psBlock->m_uNumber;
    return 0;
}

// FUNCTION: 0x52d0e0 ?Set3DRect@CDxFVFBlock@@QAEXHPBVCVector@@00@Z
void CDxFVFBlock::Set3DRect(int iBlock, const CVector* pvCenter, const CVector* pvRight, const CVector* pvUp)
{
    SBlock* psBlock = m_cBlocks.GetAt(iBlock);
    if (psBlock != NULL)
    {
#line 426 "D:\\dv\\aoa\\src\\DirectXCode\\DxFVFBlock.cpp"
        AOA_ASSERT(psBlock->eType == ce3DRectangle);
        float* pfPos = m_cVertices.GetVertex(psBlock->m_uFirstVertex);
        unsigned int uSkip = m_cVertices.GetStride() - 3;
        *pfPos++ = pvCenter->x - pvRight->x + pvUp->x;
        *pfPos++ = pvCenter->y - pvRight->y + pvUp->y;
        *pfPos++ = pvCenter->z - pvRight->z + pvUp->z;
        pfPos += uSkip;
        *pfPos++ = pvCenter->x + pvRight->x + pvUp->x;
        *pfPos++ = pvCenter->y + pvRight->y + pvUp->y;
        *pfPos++ = pvCenter->z + pvRight->z + pvUp->z;
        pfPos += uSkip;
        *pfPos++ = pvCenter->x + pvRight->x - pvUp->x;
        *pfPos++ = pvCenter->y + pvRight->y - pvUp->y;
        *pfPos++ = pvCenter->z + pvRight->z - pvUp->z;
        pfPos += uSkip;
        *pfPos++ = pvCenter->x - pvRight->x - pvUp->x;
        *pfPos++ = pvCenter->y - pvRight->y - pvUp->y;
        *pfPos++ = pvCenter->z - pvRight->z - pvUp->z;
    }
}

// FUNCTION: 0x52d200 ?SetRect@CDxFVFBlock@@QAEXHPBUSRect@@@Z
void CDxFVFBlock::SetRect(int iBlock, const SRect* psRect)
{
    SBlock* psBlock = m_cBlocks.GetAt(iBlock);
    if (psBlock != NULL)
    {
#line 466 "D:\\dv\\aoa\\src\\DirectXCode\\DxFVFBlock.cpp"
        AOA_ASSERT(psBlock->eType == ceRHWRectangle);
        psBlock->m_sRect = *psRect;
        m_cVertices.SetPosition(psBlock->m_uFirstVertex, psRect, 0.0f, 1.0f);
    }
}

// FUNCTION: 0x52d280 ?SetFrame@CDxFVFBlock@@QAEXHPBUSRect@@PBUSWinPoint@@@Z
void CDxFVFBlock::SetFrame(int iBlock, const SRect* psRect, const SWinPoint* psWidth)
{
    SBlock* psBlock = m_cBlocks.GetAt(iBlock);
    if (psBlock != NULL)
    {
#line 484 "D:\\dv\\aoa\\src\\DirectXCode\\DxFVFBlock.cpp"
        AOA_ASSERT(psBlock->eType == ceRHWFrame);
        psBlock->m_sRect = *psRect;
        if (psBlock->uRectCount == 8)
        {
            SRect sRect;
            WORD wVertex = psBlock->m_uFirstVertex;
            int iWidth = psRect->right - 2 * psWidth->x - psRect->left + 1;
            int iHeight = psRect->bottom - 2 * psWidth->y - psRect->top + 1;
            // the corners
            sRect.SetArea(psRect->left, psRect->top, psWidth->x, psWidth->y);
            m_cVertices.SetPosition(wVertex, &sRect, 0.0f, 1.0f);
            wVertex += VERTICES_PER_RECT;
            sRect.SetArea(psRect->left, psRect->top + psWidth->y + iHeight, psWidth->x, psWidth->y);
            m_cVertices.SetPosition(wVertex, &sRect, 0.0f, 1.0f);
            wVertex += VERTICES_PER_RECT;
            sRect.SetArea(psRect->left + psWidth->x + iWidth, psRect->top, psWidth->x, psWidth->y);
            m_cVertices.SetPosition(wVertex, &sRect, 0.0f, 1.0f);
            wVertex += VERTICES_PER_RECT;
            sRect.SetArea(psRect->left + psWidth->x + iWidth, psRect->top + psWidth->y + iHeight, psWidth->x, psWidth->y);
            m_cVertices.SetPosition(wVertex, &sRect, 0.0f, 1.0f);
            wVertex += VERTICES_PER_RECT;
            // the sides
            sRect.SetArea(psRect->left + psWidth->x, psRect->top, iWidth, psWidth->y);
            m_cVertices.SetPosition(wVertex, &sRect, 0.0f, 1.0f);
            wVertex += VERTICES_PER_RECT;
            sRect.SetArea(psRect->left + psWidth->x, psRect->top + psWidth->y + iHeight, iWidth, psWidth->y);
            m_cVertices.SetPosition(wVertex, &sRect, 0.0f, 1.0f);
            wVertex += VERTICES_PER_RECT;
            sRect.SetArea(psRect->left, psRect->top + psWidth->y, psWidth->x, iHeight);
            m_cVertices.SetPosition(wVertex, &sRect, 0.0f, 1.0f);
            wVertex += VERTICES_PER_RECT;
            sRect.SetArea(psRect->left + psWidth->x + iWidth, psRect->top + psWidth->y, psWidth->x, iHeight);
            m_cVertices.SetPosition(wVertex, &sRect, 0.0f, 1.0f);
        }
        else if (psBlock->uRectCount == 4)
        {
            SRect sRect;
            WORD wVertex = psBlock->m_uFirstVertex;
            int iWidth = psRect->right - 2 * psWidth->x - psRect->left + 1;
            int iHeight = psRect->bottom - psRect->top + 1;
            sRect.SetArea(psRect->left + psWidth->x, psRect->top, iWidth, psWidth->y);
            m_cVertices.SetPosition(wVertex, &sRect, 0.0f, 1.0f);
            wVertex += VERTICES_PER_RECT;
            sRect.SetArea(psRect->left + psWidth->x, psRect->top - psWidth->y + iHeight, iWidth, psWidth->y);
            m_cVertices.SetPosition(wVertex, &sRect, 0.0f, 1.0f);
            wVertex += VERTICES_PER_RECT;
            sRect.SetArea(psRect->left, psRect->top, psWidth->x, iHeight);
            m_cVertices.SetPosition(wVertex, &sRect, 0.0f, 1.0f);
            wVertex += VERTICES_PER_RECT;
            sRect.SetArea(psRect->left + psWidth->x + iWidth, psRect->top, psWidth->x, iHeight);
            m_cVertices.SetPosition(wVertex, &sRect, 0.0f, 1.0f);
        }
        else if (psBlock->uRectCount == 3)
        {
            SRect sRect;
            WORD wVertex = psBlock->m_uFirstVertex;
            int iWidth = psRect->right - 2 * psWidth->x - psRect->left + 1;
            int iHeight = psRect->bottom - psRect->top + 1;
            sRect.SetArea(psRect->left + psWidth->x, psRect->top, iWidth, iHeight);
            m_cVertices.SetPosition(wVertex, &sRect, 0.0f, 1.0f);
            wVertex += VERTICES_PER_RECT;
            sRect.SetArea(psRect->left, psRect->top, psWidth->x, iHeight);
            m_cVertices.SetPosition(wVertex, &sRect, 0.0f, 1.0f);
            wVertex += VERTICES_PER_RECT;
            sRect.SetArea(psRect->left + psWidth->x + iWidth, psRect->top, psWidth->x, iHeight);
            m_cVertices.SetPosition(wVertex, &sRect, 0.0f, 1.0f);
        }
    }
}

// FUNCTION: 0x52d7c0 ?SetFrameTex@CDxFVFBlock@@QAEXHPBUSRect@@0000000HH@Z
void CDxFVFBlock::SetFrameTex(int iBlock, const SRect* psTopLeft, const SRect* psBottomLeft,
    const SRect* psTopRight, const SRect* psBottomRight, const SRect* psTop,
    const SRect* psBottom, const SRect* psLeft, const SRect* psRight, int iTexWidth, int iTexHeight)
{
    SBlock* psBlock = m_cBlocks.GetAt(iBlock);
    if (psBlock != NULL)
    {
#line 609 "D:\\dv\\aoa\\src\\DirectXCode\\DxFVFBlock.cpp"
        AOA_ASSERT(psBlock->eType == ceRHWFrame);
        AOA_ASSERT(psBlock->uRectCount == 8);
        float fWidth = iTexWidth;
        float fHeight = iTexHeight;
        WORD wVertex = psBlock->m_uFirstVertex;
        m_cVertices.SetTexRect(wVertex, 0, psTopLeft, fWidth, fHeight);
        wVertex += VERTICES_PER_RECT;
        m_cVertices.SetTexRect(wVertex, 0, psBottomLeft, fWidth, fHeight);
        wVertex += VERTICES_PER_RECT;
        m_cVertices.SetTexRect(wVertex, 0, psTopRight, fWidth, fHeight);
        wVertex += VERTICES_PER_RECT;
        m_cVertices.SetTexRect(wVertex, 0, psBottomRight, fWidth, fHeight);
        wVertex += VERTICES_PER_RECT;
        m_cVertices.SetTexRect(wVertex, 0, psTop, fWidth, fHeight);
        wVertex += VERTICES_PER_RECT;
        m_cVertices.SetTexRect(wVertex, 0, psBottom, fWidth, fHeight);
        wVertex += VERTICES_PER_RECT;
        m_cVertices.SetTexRect(wVertex, 0, psLeft, fWidth, fHeight);
        wVertex += VERTICES_PER_RECT;
        m_cVertices.SetTexRect(wVertex, 0, psRight, fWidth, fHeight);
    }
}

// FUNCTION: 0x52d940 ?SetFrameTex@CDxFVFBlock@@QAEXHPBUSRect@@000HH@Z
void CDxFVFBlock::SetFrameTex(int iBlock, const SRect* psLeft, const SRect* psTop, const SRect* psRight,
    const SRect* psBottom, int iTexWidth, int iTexHeight)
{
    SBlock* psBlock = m_cBlocks.GetAt(iBlock);
    if (psBlock != NULL)
    {
#line 650 "D:\\dv\\aoa\\src\\DirectXCode\\DxFVFBlock.cpp"
        AOA_ASSERT(psBlock->eType == ceRHWFrame);
        AOA_ASSERT(psBlock->uRectCount == 4);
        float fWidth = iTexWidth;
        float fHeight = iTexHeight;
        WORD wVertex = psBlock->m_uFirstVertex;
        m_cVertices.SetTexRect(wVertex, 0, psLeft, fWidth, fHeight);
        wVertex += VERTICES_PER_RECT;
        m_cVertices.SetTexRect(wVertex, 0, psTop, fWidth, fHeight);
        wVertex += VERTICES_PER_RECT;
        m_cVertices.SetTexRect(wVertex, 0, psRight, fWidth, fHeight);
        wVertex += VERTICES_PER_RECT;
        m_cVertices.SetTexRect(wVertex, 0, psBottom, fWidth, fHeight);
    }
}

// FUNCTION: 0x52da50 ?SetFrameTex@CDxFVFBlock@@QAEXHPBUSRect@@00HH@Z
void CDxFVFBlock::SetFrameTex(int iBlock, const SRect* psMiddle, const SRect* psLeft, const SRect* psRight,
    int iTexWidth, int iTexHeight)
{
    SBlock* psBlock = m_cBlocks.GetAt(iBlock);
    if (psBlock != NULL)
    {
#line 679 "D:\\dv\\aoa\\src\\DirectXCode\\DxFVFBlock.cpp"
        AOA_ASSERT(psBlock->eType == ceRHWFrame);
        AOA_ASSERT(psBlock->uRectCount == 3);
        float fWidth = iTexWidth;
        float fHeight = iTexHeight;
        WORD wVertex = psBlock->m_uFirstVertex;
        m_cVertices.SetTexRect(wVertex, 0, psMiddle, fWidth, fHeight);
        wVertex += VERTICES_PER_RECT;
        m_cVertices.SetTexRect(wVertex, 0, psLeft, fWidth, fHeight);
        wVertex += VERTICES_PER_RECT;
        m_cVertices.SetTexRect(wVertex, 0, psRight, fWidth, fHeight);
    }
}

// FUNCTION: 0x52db50 ?SetColor@CDxFVFBlock@@QAEXHPBUSWinColor@@@Z
void CDxFVFBlock::SetColor(int iBlock, const SWinColor* psColor)
{
    SBlock* psBlock = m_cBlocks.GetAt(iBlock);
    if (psBlock != NULL)
    {
        m_cVertices.SetColor(psBlock->m_uFirstVertex, psBlock->m_uVertices,
            ((((psColor->m_ucAlpha << 8) | psColor->m_ucRed) << 8 | psColor->m_ucGreen) << 8) | psColor->m_ucBlue);
    }
}

// FUNCTION: 0x52dbb0 ?SetColor@CDxFVFBlock@@QAEXHK@Z
void CDxFVFBlock::SetColor(int iBlock, unsigned long dwColor)
{
    SBlock* psBlock = m_cBlocks.GetAt(iBlock);
    if (psBlock != NULL)
    {
        m_cVertices.SetColor(psBlock->m_uFirstVertex, psBlock->m_uVertices, dwColor);
    }
}

// FUNCTION: 0x52dbf0 ?SetTex@CDxFVFBlock@@QAEXHPBUSRect@@HH@Z
void CDxFVFBlock::SetTex(int iBlock, const SRect* psPart, int iTexWidth, int iTexHeight)
{
    SBlock* psBlock = m_cBlocks.GetAt(iBlock);
    if (psBlock != NULL)
    {
        m_cVertices.SetTexRect(psBlock->m_uFirstVertex, 0, psPart, iTexWidth, iTexHeight);
    }
}

// FUNCTION: 0x52dc40 ?SetTex@CDxFVFBlock@@QAEXHPBM0@Z
void CDxFVFBlock::SetTex(int iBlock, const float* pfMin, const float* pfMax)
{
    SBlock* psBlock = m_cBlocks.GetAt(iBlock);
    if (psBlock != NULL)
    {
        m_cVertices.SetTexCoords(psBlock->m_uFirstVertex, 0, pfMin, pfMax);
    }
}

// Moves the block behind the ones that are shown.
// FUNCTION: 0x52dc80 ?Hide@CDxFVFBlock@@QAE_NH@Z
bool CDxFVFBlock::Hide(int iBlock)
{
    SBlock* psBlock = m_cBlocks.GetAt(iBlock);
    if (psBlock == NULL || !psBlock->m_bShown)
        return false;
    WORD wVertices = psBlock->m_uVertices;
    for (SBlock* psOther = m_cBlocks.GetFirst(); psOther; psOther = m_cBlocks.GetNext())
    {
        if (psOther == psBlock || !psOther->m_bShown)
            continue;
        if (m_bUnk00 && psOther->m_uFirstVertex > psBlock->m_uFirstVertex)
            psOther->m_uFirstVertex -= wVertices;
        if (psOther->m_uFirstIndex > psBlock->m_uFirstIndex)
            psOther->m_uFirstIndex -= psBlock->m_uIndices;
    }
    if (m_bUnk00)
    {
        psBlock->m_uFirstVertex = m_cVertices.MoveVertices(psBlock->m_uFirstVertex, m_uVertices, psBlock->m_uVertices, true);
        m_uVertices -= psBlock->m_uVertices;
    }
    psBlock->m_uFirstIndex = m_cVertices.MoveIndices(psBlock->m_uFirstIndex, m_uIndices, psBlock->m_uIndices);
    m_uIndices -= psBlock->m_uIndices;
    psBlock->m_bShown = false;
    return true;
}

// FUNCTION: 0x52ddb0 ?Show@CDxFVFBlock@@QAE_NH@Z
bool CDxFVFBlock::Show(int iBlock)
{
    SBlock* psBlock = m_cBlocks.GetAt(iBlock);
    if (psBlock == NULL || psBlock->m_bShown)
        return false;
    psBlock->m_bShown = true;
    if (psBlock->m_uFirstVertex != m_uVertices)
    {
        for (SBlock* psOther = m_cBlocks.GetFirst(); psOther; psOther = m_cBlocks.GetNext())
        {
            if (psOther == psBlock || psOther->m_bShown)
                continue;
            if (m_bUnk00 && psOther->m_uFirstVertex < psBlock->m_uFirstVertex)
                psOther->m_uFirstVertex += psBlock->m_uVertices;
            if (psOther->m_uFirstIndex < psBlock->m_uFirstIndex)
                psOther->m_uFirstIndex += psBlock->m_uIndices;
        }
        if (m_bUnk00)
            psBlock->m_uFirstVertex = m_cVertices.MoveVertices(psBlock->m_uFirstVertex, m_uVertices, psBlock->m_uVertices, true);
        psBlock->m_uFirstIndex = m_cVertices.MoveIndices(psBlock->m_uFirstIndex, m_uIndices, psBlock->m_uIndices);
    }
    if (m_bUnk00)
        m_uVertices += psBlock->m_uVertices;
    m_uIndices += psBlock->m_uIndices;
    return true;
}

// FUNCTION: 0x52def0 ?HideAll@CDxFVFBlock@@QAEXXZ
void CDxFVFBlock::HideAll()
{
    m_uIndices = 0;
    m_uVertices = 0;
    for (SBlock* psBlock = m_cBlocks.GetFirst(); psBlock; psBlock = m_cBlocks.GetNext())
        psBlock->m_bShown = false;
}

// Moves the block's indices behind the others, so that it is drawn last.
// FUNCTION: 0x52df60 ?BringToFront@CDxFVFBlock@@QAEXH@Z
void CDxFVFBlock::BringToFront(int iBlock)
{
    SBlock* psBlock = m_cBlocks.GetAt(iBlock);
    if (psBlock == NULL || psBlock->m_uFirstIndex >= m_uIndices)
        return;
    for (SBlock* psOther = m_cBlocks.GetFirst(); psOther; psOther = m_cBlocks.GetNext())
    {
        if (psOther == psBlock || !psOther->m_bShown)
            continue;
        if (psOther->m_uFirstIndex > psBlock->m_uFirstIndex)
            psOther->m_uFirstIndex -= psBlock->m_uIndices;
    }
    for (unsigned int i = 0; i < psBlock->m_uIndices; i++)
        m_cVertices.m_cIndices.MoveItem(psBlock->m_uFirstIndex, m_uIndices - 1);
    psBlock->m_uFirstIndex = m_uIndices - psBlock->m_uIndices;
}

// FUNCTION: 0x52e0f0 ?Draw@CDxFVFBlock@@QAEXPAUIDirect3DDevice7@@@Z
void CDxFVFBlock::Draw(IDirect3DDevice7* piDevice)
{
    if (m_uIndices != 0)
        m_cVertices.DrawCount(piDevice, m_uVertices, m_uIndices, 0);
}

// FUNCTION: 0x52e120 ?AddNew@?$CIndexList@USBlock@CDxFVFBlock@@@@QAEPAUSBlock@CDxFVFBlock@@PAI_N@Z
