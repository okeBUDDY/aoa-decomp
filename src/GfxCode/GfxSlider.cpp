// FLAGS: /MD /W3 /GX /O2 /Ob2 /DWIN32 /DNDEBUG /D_WINDOWS /D_AFXDLL /D_MBCS
// Scroll bar / slider window (original: D:\dv\aoa\src\GfxCode\GfxSlider.cpp).
#include "../AoAClientCode/StdAfx.h"
#include "../UtilCode/LogFile.hpp"
#include "../UtilCode/AoAAssert.hpp"
#include "WinMgr.hpp"
#include "GfxSlider.hpp"

// FUNCTION: 0x4eb260
void CGfxSlider::SetVertical(bool bVertical)
{
    m_bVertical = bVertical;
    m_cThumb.SetDrag(!bVertical, bVertical);
    m_cThumb.SetLimited(!m_bVertical, m_bVertical);
    SetUpSize(m_iUpSize);
    SetDownSize(m_iDownSize);
    LayoutTrack();
}

// FUNCTION: 0x4eb330
bool CGfxSlider::SetSize(int iWidth, int iHeight, bool bRedraw)
{
    if (CGfxWinBase::SetSize(iWidth, iHeight, bRedraw))
    {
        SetUpSize(m_iUpSize);
        SetDownSize(m_iDownSize);
        LayoutTrack();
        SetPos(m_iPos + 1, false);
        return true;
    }
    return false;
}

// FUNCTION: 0x4eb3e0
void CGfxSlider::SetUpSize(int iSize)
{
    m_iUpSize = iSize;
    if (m_bVertical)
        m_cUp.SetSize(m_rcWin.right - m_rcWin.left + 1, iSize, true);
    else
        m_cUp.SetSize(iSize, m_rcWin.bottom - m_rcWin.top + 1, true);
}

// FUNCTION: 0x4eb450
void CGfxSlider::SetDownSize(int iSize)
{
    m_iDownSize = iSize;
    if (m_bVertical)
    {
        m_cDown.SetSize(m_rcWin.right - m_rcWin.left + 1, iSize, true);
        m_cDown.SetScreenPos(0, m_rcWin.bottom - m_rcWin.top - (m_cDown.m_rcWin.bottom - m_cDown.m_rcWin.top) - 1, true);
    }
    else
    {
        m_cDown.SetSize(iSize, m_rcWin.bottom - m_rcWin.top + 1, true);
        m_cDown.SetScreenPos(m_rcWin.right - m_cDown.m_rcWin.right - m_rcWin.left - 1 + m_cDown.m_rcWin.left, 0, true);
    }
}

static inline int RectWidth(const RECT* prc) { return prc->right - prc->left + 1; }
static inline int RectHeight(const RECT* prc) { return prc->bottom - prc->top + 1; }

static inline void OffsetRectFields(RECT* prc, int iX, int iY)
{
    prc->left += iX;
    prc->right += iX;
    prc->top += iY;
    prc->bottom += iY;
}

static inline void SetRectPos(RECT* prc, int iX, int iY)
{
    int iDX = iX - prc->left;
    int iDY = iY - prc->top;
    OffsetRectFields(prc, iDX, iDY);
}

static inline void SetRectSize(RECT* prc, int iWidth, int iHeight)
{
    prc->right = prc->left + iWidth - 1;
    prc->bottom = prc->top + iHeight - 1;
}

static inline void CopyRectFields(RECT* prcDst, const RECT* prcSrc)
{
    prcDst->left = prcSrc->left;
    prcDst->top = prcSrc->top;
    prcDst->right = prcSrc->right;
    prcDst->bottom = prcSrc->bottom;
}

// FUNCTION: 0x4eb520
void CGfxSlider::LayoutTrack()
{
    SetRectPos(&m_rcTrack, 0, 0);
    SetRectSize(&m_rcTrack, RectWidth(&m_rcWin), RectHeight(&m_rcWin));
    CopyRectFields(&m_rcTrackAbs, &m_rcFrame);
    if (m_bVertical)
    {
        m_rcTrack.top += RectHeight(&m_cUp.m_rcWin);
        m_rcTrack.bottom -= RectHeight(&m_cDown.m_rcWin);
    }
    else
    {
        m_rcTrack.left += RectWidth(&m_cUp.m_rcWin);
        m_rcTrack.right -= RectWidth(&m_cDown.m_rcWin);
    }
    CopyRectFields(&m_rcTrackAbs, &m_rcTrack);
    OffsetRectFields(&m_rcTrackAbs, m_rcWin.left, m_rcWin.top);
    m_rcTrackAbs.bottom--;
    SizeThumb();
}

// FUNCTION: 0x4eb6d0
void CGfxSlider::SizeThumb()
{
    long lRange = m_iMax - m_iMin;
    if (lRange < m_iPage)
        lRange = m_iPage;
#line 143
    AOA_ASSERT(lRange);
    if (m_bVertical)
    {
        int iLen = (m_rcTrack.bottom - m_rcTrack.top + 1) * m_iPage / lRange;
        if (iLen < m_iMinThumb)
            iLen = m_iMinThumb;
        m_cThumb.SetSize(m_rcWin.right - m_rcWin.left + 1, iLen, true);
        iLen >>= 1;
        m_cThumb.SetOffset(0, iLen);
        m_cThumb.SetLimitsY(m_rcTrack.top + iLen, m_rcTrack.bottom - (iLen & 0xfffe));
    }
    else
    {
        int iLen = (m_rcTrack.right - m_rcTrack.left + 1) * m_iPage / lRange;
        if (iLen < m_iMinThumb)
            iLen = m_iMinThumb;
        m_cThumb.SetSize(iLen, m_rcWin.bottom - m_rcWin.top + 1, true);
        iLen >>= 1;
        m_cThumb.SetOffset(iLen, 0);
        m_cThumb.SetLimitsX(iLen + m_rcTrack.left, m_rcTrack.right - (iLen & 0xfffe));
    }
}

// FUNCTION: 0x4eb820
int CGfxSlider::ThumbToPos()
{
    if (m_bVertical)
    {
        int iLen = m_cThumb.m_iMaxY - m_cThumb.m_iMinY + 1;
        if (iLen == 0)
            return m_iMin;
        int iRange = m_iMax - m_iPage - m_iMin;
        if (iRange <= 0)
            iRange = 1;
        if (m_pcNotify)
            m_pcNotify->OnChange(m_cThumb.m_dwTag,
                ((m_cThumb.m_rcWin.top - m_cThumb.m_iMinY + m_cThumb.m_iOffY) * iRange + (iLen >> 1)) / iLen + m_iMin);
    }
    else
    {
        int iLen = m_cThumb.m_iMaxX - m_cThumb.m_iMinX;
        if (!iLen)
            return m_iMin;
        int iRange = m_iMax - m_iPage - m_iMin + 1;
        if (iRange <= 0)
            iRange = 1;
        m_iPos = ((m_cThumb.m_rcWin.left + m_cThumb.m_iOffX - m_cThumb.m_iMinX) * iRange + (iLen >> 1)) / iLen + m_iMin;
        if (m_pcNotify)
            m_pcNotify->OnChange(m_cThumb.m_dwTag, m_iPos);
    }
    return m_iPos;
}

// FUNCTION: 0x4ebe30
void CGfxSlider::SetPos(int iPos, bool bNotify)
{
    if (iPos == m_iPos)
        return;
    if (iPos > m_iMax)
        iPos = m_iMax;
    else if (iPos < m_iMin)
        iPos = m_iMin;
    m_iPos = iPos;
    int iRange;
    if (m_bVertical)
    {
        iRange = m_iMax - m_iPage - m_iMin;
        if (iRange <= 0)
        {
            iPos = m_iMin;
            iRange = 1;
        }
        m_cThumb.SetScreenPos(m_cThumb.m_rcWin.left,
            ((m_cThumb.m_iMaxY - m_cThumb.m_iMinY + 1) * (iPos - m_iMin) + (iRange >> 1)) / iRange + m_cThumb.m_iMinY, true);
        if (bNotify && m_pcNotify)
            m_pcNotify->OnChange(m_cThumb.m_dwTag, m_iPos);
    }
    else
    {
        iRange = m_iMax - m_iPage - m_iMin;
        if (iRange <= 0)
        {
            iPos = m_iMin;
            iRange = 1;
        }
        m_cThumb.SetScreenPos(((m_cThumb.m_iMaxX - m_cThumb.m_iMinX + 1) * (iPos - m_iMin) + (iRange >> 1)) / iRange + m_cThumb.m_iMinX,
            m_cThumb.m_rcWin.top, true);
        if (bNotify && m_pcNotify)
            m_pcNotify->OnChange(m_cThumb.m_dwTag, m_iPos);
    }
}

// FUNCTION: 0x4eb940
void CGfxSlider::Unknown17(CGfxWinBase* pcChild, int, int)
{
    if (pcChild->m_dwTag == m_cThumb.m_dwTag)
        ThumbToPos();
}

// FUNCTION: 0x4eb960
void CGfxSlider::Unknown33(unsigned long dwArg)
{
    CGfxWinBase::Unknown33(dwArg);
    CDxSurface* pcSurface = (CDxSurface*)dwArg;
    pcSurface->PackColor(&m_asColor[0]);
    pcSurface->PackColor(&m_asColor[1]);
    pcSurface->PackColor(&m_asColor[2]);
    pcSurface->PackColor(&m_asColor[3]);
}

// FUNCTION: 0x4ebc00
bool CGfxSlider::ClearDirty()
{
    if (m_bDirty)
    {
        if (!m_byBackAlpha)
        {
            if (!m_pcParent)
                m_pcSurface->Fill(&m_rcTrackAbs, 0);
        }
        else
            m_pcSurface->BlendRect(&m_rcTrackAbs, m_dwBackColor);
        m_bDirty = false;
        m_bChildDirty = 1;
    }
    return true;
}

// FUNCTION: 0x4ebc70
void CGfxSlider::SetNotify(ISliderNotify* pcNotify, IGfxBtnDrawNotify* pcDrawNotify)
{
    if (pcNotify)
    {
#line 268
        AOA_ASSERT(m_pcNotify == NULL);
        m_pcNotify = pcNotify;
    }
    if (pcDrawNotify)
    {
        m_cUp.RemoveListener(NULL, this);
        m_cDown.RemoveListener(NULL, this);
        m_cThumb.RemoveListener(NULL, this);
        m_cUp.AddListener(NULL, pcDrawNotify);
        m_cDown.AddListener(NULL, pcDrawNotify);
        m_cThumb.AddListener(NULL, pcDrawNotify);
    }
}

// FUNCTION: 0x4ebd40
void CGfxSlider::SetVisibleParts(bool bUp, bool bThumb, bool bDown)
{
    SetVisible(bUp | bThumb | bDown);
    m_cUp.SetVisible(bUp);
    m_cDown.SetVisible(bDown);
    m_cThumb.SetVisible(bThumb);
}

// FUNCTION: 0x4ebda0
void CGfxSlider::SetHasHover(bool bUp, bool bThumb, bool bDown)
{
    if (m_cUp.m_bHasHover != bUp)
    {
        m_cUp.m_bDirty = true;
        m_cUp.m_bHasHover = bUp;
    }
    if (m_cDown.m_bHasHover != bDown)
    {
        m_cDown.m_bDirty = true;
        m_cDown.m_bHasHover = bDown;
    }
    if (m_cThumb.m_bHasHover != bThumb)
    {
        m_cThumb.m_bDirty = true;
        m_cThumb.m_bHasHover = bThumb;
    }
}

// FUNCTION: 0x4ebf80
void CGfxSlider::SetRange(int iMin, int iMax)
{
    m_iMin = iMin;
    m_iMax = iMax;
    SizeThumb();
}

// FUNCTION: 0x4ebfa0
void CGfxSlider::SetMax(int iMax)
{
    if (m_iMax != iMax)
    {
        m_iMax = iMax;
        SizeThumb();
    }
}

// FUNCTION: 0x4ebfc0
void CGfxSlider::SetPage(int iPage)
{
    if (m_iPage != iPage)
    {
        m_iPage = iPage;
        SizeThumb();
    }
}

// FUNCTION: 0x4ebfe0
void CGfxSlider::OnPress(unsigned long dwTag)
{
    if (dwTag == m_cUp.m_dwTag)
        SetPos(m_iPos - m_iStep, true);
    else if (dwTag == m_cDown.m_dwTag)
        SetPos(m_iStep + m_iPos, true);
}

// FUNCTION: 0x4ec030
void CGfxSlider::OnDrawState0(unsigned long dwTag, CGfxWinPart* pcSurface, RECT* prcClient)
{
    int iX = prcClient->left + 2;
    if (dwTag == m_cThumb.m_dwTag)
    {
        int iLen = RectHeight(prcClient);
        pcSurface->DrawHLine(iX - 1, prcClient->top, 3, m_asColor[3].m_dwPacked);
        pcSurface->DrawHLine(iX - 1, prcClient->bottom, 3, m_asColor[3].m_dwPacked);
        pcSurface->DrawVLine(iX - 1, prcClient->top + 1, iLen - 2, m_asColor[2].m_dwPacked);
        pcSurface->DrawVLine(iX + 1, prcClient->top + 1, iLen - 2, m_asColor[2].m_dwPacked);
        pcSurface->DrawVLine(iX, prcClient->top + 1, iLen - 2, m_asColor[2].m_dwPacked);
    }
    else if (dwTag == m_cUp.m_dwTag)
    {
        pcSurface->DrawPixel(iX - 1, prcClient->top + 1, m_asColor[1].m_dwPacked);
        pcSurface->DrawPixel(iX + 1, prcClient->top + 1, m_asColor[1].m_dwPacked);
        pcSurface->DrawPixel(iX, prcClient->top + 1, m_asColor[1].m_dwPacked);
        pcSurface->DrawHLine(iX - 1, prcClient->top + 2, 3, m_asColor[1].m_dwPacked);
    }
    else if (dwTag == m_cDown.m_dwTag)
    {
        pcSurface->DrawPixel(iX - 1, prcClient->bottom - 1, m_asColor[1].m_dwPacked);
        pcSurface->DrawPixel(iX + 1, prcClient->bottom - 1, m_asColor[1].m_dwPacked);
        pcSurface->DrawPixel(iX, prcClient->bottom - 1, m_asColor[1].m_dwPacked);
        pcSurface->DrawHLine(iX - 1, prcClient->bottom - 2, 3, m_asColor[1].m_dwPacked);
    }
}

// FUNCTION: 0x4ec1e0
void CGfxSlider::OnDrawState2(unsigned long dwTag, CGfxWinPart* pcSurface, RECT* prcClient)
{
    int iX = prcClient->left + 2;
    if (dwTag == m_cThumb.m_dwTag)
    {
        int iLen = RectHeight(prcClient);
        pcSurface->DrawHLine(iX - 1, prcClient->top, 3, m_asColor[3].m_dwPacked);
        pcSurface->DrawHLine(iX - 1, prcClient->bottom, 3, m_asColor[3].m_dwPacked);
        pcSurface->DrawVLine(iX - 1, prcClient->top + 1, iLen - 2, m_asColor[2].m_dwPacked);
        pcSurface->DrawVLine(iX + 1, prcClient->top + 1, iLen - 2, m_asColor[2].m_dwPacked);
        pcSurface->DrawVLine(iX, prcClient->top + 1, iLen - 2, m_asColor[2].m_dwPacked);
    }
    else if (dwTag == m_cUp.m_dwTag)
    {
        pcSurface->DrawPixel(iX - 1, prcClient->top + 1, m_asColor[0].m_dwPacked);
        pcSurface->DrawPixel(iX + 1, prcClient->top + 1, m_asColor[0].m_dwPacked);
        pcSurface->DrawPixel(iX, prcClient->top + 1, m_asColor[2].m_dwPacked);
        pcSurface->DrawHLine(iX - 1, prcClient->top + 2, 3, m_asColor[2].m_dwPacked);
    }
    else if (dwTag == m_cDown.m_dwTag)
    {
        pcSurface->DrawPixel(iX - 1, prcClient->bottom - 1, m_asColor[0].m_dwPacked);
        pcSurface->DrawPixel(iX + 1, prcClient->bottom - 1, m_asColor[0].m_dwPacked);
        pcSurface->DrawPixel(iX, prcClient->bottom - 1, m_asColor[2].m_dwPacked);
        pcSurface->DrawHLine(iX - 1, prcClient->bottom - 2, 3, m_asColor[2].m_dwPacked);
    }
}

// FUNCTION: 0x4ec390
void CGfxSlider::OnDrawState1(unsigned long dwTag, CGfxWinPart* pcSurface, RECT* prcClient)
{
    int iX = prcClient->left + 2;
    if (dwTag == m_cThumb.m_dwTag)
    {
        int iLen = RectHeight(prcClient);
        pcSurface->DrawHLine(iX - 1, prcClient->top, 3, m_asColor[3].m_dwPacked);
        pcSurface->DrawHLine(iX - 1, prcClient->bottom, 3, m_asColor[3].m_dwPacked);
        iLen -= 2;
        pcSurface->DrawVLine(iX - 1, prcClient->top + 1, iLen, m_asColor[0].m_dwPacked);
        pcSurface->DrawVLine(iX + 1, prcClient->top + 1, iLen, m_asColor[0].m_dwPacked);
        pcSurface->DrawVLine(iX, prcClient->top + 1, iLen, m_asColor[0].m_dwPacked);
    }
    else if (dwTag == m_cUp.m_dwTag)
    {
        pcSurface->DrawPixel(iX - 1, prcClient->top + 1, m_asColor[1].m_dwPacked);
        pcSurface->DrawPixel(iX + 1, prcClient->top + 1, m_asColor[1].m_dwPacked);
        pcSurface->DrawPixel(iX, prcClient->top + 1, m_asColor[0].m_dwPacked);
        pcSurface->DrawHLine(iX - 1, prcClient->top + 2, 3, m_asColor[0].m_dwPacked);
        pcSurface->DrawHLine(iX - 2, prcClient->bottom, 5, m_asColor[0].m_dwPacked);
    }
    else if (dwTag == m_cDown.m_dwTag)
    {
        pcSurface->DrawPixel(iX - 1, prcClient->bottom - 1, m_asColor[1].m_dwPacked);
        pcSurface->DrawPixel(iX + 1, prcClient->bottom - 1, m_asColor[1].m_dwPacked);
        pcSurface->DrawPixel(iX, prcClient->bottom - 1, m_asColor[0].m_dwPacked);
        pcSurface->DrawHLine(iX - 1, prcClient->bottom - 2, 3, m_asColor[0].m_dwPacked);
        pcSurface->DrawHLine(iX - 2, prcClient->top, 5, m_asColor[0].m_dwPacked);
    }
}

// FUNCTION: 0x4ec580
bool CGfxSlider::ThumbAtTop()
{
    bool b = m_cThumb.m_rcWin.top + m_cThumb.m_iOffY <= m_cThumb.m_iMinY;
    return b;
}

// FUNCTION: 0x4ec5a0
bool CGfxSlider::ThumbAtBottom()
{
    bool b = m_cThumb.m_rcWin.top + m_cThumb.m_iOffY >= m_cThumb.m_iMaxY;
    return b;
}

// FUNCTION: 0x4ec5c0
int CGfxSlider::GetThumbPos()
{
    if (m_bVertical)
        return m_cThumb.m_rcClient.top + m_cThumb.m_iOffY;
    return m_cThumb.m_rcClient.left + m_cThumb.m_iOffX;
}
