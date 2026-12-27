#line 2 "D:\\dv\\aoa\\src\\GfxCode\\GfxTgtBracket.cpp"
// The bracket drawn around a target ship (original:
// D:\dv\aoa\src\GfxCode\GfxTgtBracket.cpp).
#include "Str.hpp"
#include "WinTypes.hpp"
#include "AoAAssert.hpp"
#include "AoAGame.h"
#include "GfxObj.hpp"
#include "AoAScene.h"
#include "GfxTgtBracket.hpp"

// FUNCTION: AOA_2_8_0 0x50b7b0
// ??0CGfxTgtBracket@@QAE@XZ
CGfxTgtBracket::CGfxTgtBracket()
{
    m_pcGfx = NULL;
    m_pcTarget = NULL;
    m_pcSelf = NULL;
    m_cName = "---";
    SetMainColor(SGfxColor(200, 200, 140));
    SetTeamColor(&m_sMain.m_sColor);
    m_fRange = 4800.0f;
    m_bUnk48 = true;
    m_bUnk49 = false;
    m_iUnk50 = 200000;
    m_iFarDist = 30000;
    m_fUnkc4 = 2.5f;
    m_iUnkc8 = 0;
    m_iMaxSize = 0;
    m_bSelected = false;
    m_bAttacker = false;
    m_bAttackerSelf = false;
    m_bUnk4a = true;
    m_bUnk4b = false;
    m_bUnk4c = true;
    m_sAttackSelf.m_sColor.SetRGB(255, 0, 0);
    m_sAttackOther.m_sColor.SetRGB(200, 7, 200);
}

// FUNCTION: AOA_2_8_0 0x50b980
// ??1CGfxTgtBracket@@UAE@XZ
// SYNTHETIC: AOA_2_8_0 0x50b960
// ??_GCGfxTgtBracket@@UAEPAXI@Z
CGfxTgtBracket::~CGfxTgtBracket()
{
}

// FUNCTION: AOA_2_8_0 0x50b9f0
// ?Update@CGfxTgtBracket@@UAEXXZ
void CGfxTgtBracket::Update()
{
    if (m_bUnk48)
#line 185
        AOA_ASSERT(false);
    m_ptCenter = m_pcTarget->m_sScreenPos;
    float fSize = m_pcTarget->m_fRadius;
    fSize += fSize;
    int iNear = (int)(fSize * (m_pcGfx->m_uWidth / 2) / (int)m_pcTarget->m_fDist) + 10;
    int iFar = GetMinSize() + 5;
    int iDist = (int)m_pcTarget->m_fEdgeDist;
    if (iDist > m_iFarDist)
        m_bNear = false;
    if (iDist > 8000)
        iDist = 8000;
    int iSize = (iFar - iNear) * (iDist - 500) / 7500 + iNear;
    if (iSize > m_iMaxSize)
        iSize = m_iMaxSize;
    if (iSize < GetMinSize())
        iSize = GetMinSize();
    iSize |= 1;
    m_rcBox.SetSize(iSize, iSize);
    m_rcBox.SetPos(m_ptCenter.x - (iSize >> 1), m_ptCenter.y - (iSize >> 1));

    SRect& rcText = m_pcTarget->m_sScreen;
    m_iSideGap = rcText.GetWidth() - iSize - 30;
    if (m_iSideGap < 0)
        m_iSideGap = 0;
    else if (m_iSideGap > iSize)
        m_iSideGap = iSize;
    m_iSideGap >>= 1;
    int iHigh = m_iMaxSize - GetMinSize() - 15;
    int iLow = GetMinSize() - 7;
    m_iSideHeight = (iSize - 2) >> 1;
    if (m_iSideHeight > iHigh)
        m_iSideHeight = iHigh;
    if (m_iSideHeight < iLow)
        m_iSideHeight = iLow;
    m_iStep = iSize / (GetMinSize() >> 1);
    m_iTopWidth = (m_iSideHeight + 4) | 1;

    int iWidth = m_rcBox.GetWidth() + m_iSideGap * 2 + 2;
    m_rcSides.SetWidth(iWidth);
    m_rcSides.SetHeight(m_iSideHeight);
    m_rcSides.SetPos(m_ptCenter.x - (iWidth >> 1), m_ptCenter.y - (m_iSideHeight >> 1));

    int iHalf = m_iTopWidth >> 1;
    m_rcTop.Set(m_ptCenter.x - iHalf, (m_rcBox.top + m_iStep), m_ptCenter.x + iHalf, (m_rcBox.top + m_iStep) + 2);

    int iUp = m_iStep - 2;
    int iMore = 1;
    if (m_iTopWidth > GetMinSize())
        iMore = 2;
    m_rcBottom.left = m_rcTop.left - iMore - 1;
    m_rcBottom.right = m_rcTop.right + iMore + 1;
    m_rcBottom.SetHeight((m_iStep >> 1) + 1);
    m_rcBottom.SetPos(m_rcBottom.left, m_rcBox.bottom - m_rcBottom.GetHeight() - iUp);
}

// whether a rectangle lies in the clip rectangle
#define IS_INSIDE(rcClip, iLeft, iTop, iRight, iBottom) \
    ((iLeft) >= 0 && (iRight) <= (rcClip).right && (iTop) >= 0 && (iBottom) <= (rcClip).bottom)

// FUNCTION: AOA_2_8_0 0x50bd10
// ?DrawSides@CGfxTgtBracket@@UAEXPAVCDxSurface@@@Z
void CGfxTgtBracket::DrawSides(CDxSurface* pcSurface)
{
    const SRect& rcClip = m_pcGfx->m_rcClip;
    SRect rc = m_rcSides;
    int i = rc.GetHeight() / 2 - 7; // what is cut off, later the line of a bracket
    rc.top += i;
    rc.bottom -= i;
    rc.left -= 3;
    rc.right += 3;
    if (IS_INSIDE(rcClip, rc.left, rc.top, rc.right, rc.bottom))
    {
        DWORD dwColor = m_sTeam.m_dwPacked;

        // a "(" with its middle at pt
        POINT pt;
        pt.x = rc.left;
        pt.y = m_ptCenter.y;
        for (i = 5; i < 8; i++)
            pcSurface->DrawHLine(pt.x + i, pt.y - i, 2, dwColor);
        int x2 = pt.x + 5;
        pcSurface->DrawPixel(x2 - 1, pt.y - 4, dwColor);
        for (i = 0; i < 4; i++)
            pcSurface->DrawHLine(pt.x + i, pt.y - i, 5 - i, dwColor);
        for (i = 1; i < 4; i++)
            pcSurface->DrawHLine(pt.x + i, pt.y + i, 5 - i, dwColor);
        pcSurface->DrawPixel(x2 - 1, pt.y + 4, dwColor);
        for (i = 5; i < 8; i++)
            pcSurface->DrawHLine(pt.x + i, pt.y + i, 2, dwColor);

        // a ")" with its inner column at pt.x
        pt.x = rc.right - 4;
        pt.y = m_ptCenter.y;
        for (i = 0; i < 3; i++)
            pcSurface->DrawHLine(pt.x - 1 - i, pt.y - 5 - i, -2, dwColor);
        pcSurface->DrawPixel(pt.x, pt.y - 4, dwColor);
        for (i = 0; i < 4; i++)
            pcSurface->DrawHLine(pt.x, pt.y - i, 5 - i, dwColor);
        for (i = 1; i < 4; i++)
            pcSurface->DrawHLine(pt.x, pt.y + i, 5 - i, dwColor);
        int y2 = pt.y + 5;
        pcSurface->DrawPixel(pt.x, y2 - 1, dwColor);
        int y3 = y2;
        int x3 = pt.x - 1;
        for (int j = 0; j < 3; j++)
        {
            pcSurface->DrawHLine(x3, y3, -2, dwColor);
            y3++;
            x3--;
        }
    }
}

// FUNCTION: AOA_2_8_0 0x50bfc0
// ?DrawTopMark@CGfxTgtBracket@@UAEXPAVCDxSurface@@@Z
void CGfxTgtBracket::DrawTopMark(CDxSurface* pcSurface)
{
    SRect rc;
    rc.Set(m_rcBottom.left, m_rcTop.top, m_rcBottom.right, m_rcTop.top + 5);
    const SRect& rcClip = m_pcGfx->m_rcClip;
    if (IS_INSIDE(rcClip, rc.left, rc.top, rc.right, rc.bottom))
    {
        pcSurface->DrawVLine(m_ptCenter.x, rc.top + 1, 3, m_sDark.m_dwPacked);
        DWORD dwColor = m_sTeam.m_dwPacked;
        pcSurface->DrawPixel(m_ptCenter.x, rc.top + 1, dwColor);
        pcSurface->DrawHLine(m_ptCenter.x - 1, rc.top + 2, 3, dwColor);
    }
}

// FUNCTION: AOA_2_8_0 0x50c050
// ?DrawTop@CGfxTgtBracket@@UAEXPAVCDxSurface@@@Z
void CGfxTgtBracket::DrawTop(CDxSurface* pcSurface)
{
    SRect rcAll;
    rcAll.Set(m_rcBottom.left, m_rcTop.top, m_rcBottom.right, m_rcBottom.bottom);
    const SRect& rcClip = m_pcGfx->m_rcClip;
    if (IS_INSIDE(rcClip, rcAll.left, rcAll.top, rcAll.right, rcAll.bottom))
    {
        DWORD dwColor = m_sDark.m_dwPacked;
        SRect rc;
        rc = m_rcTop;
        pcSurface->DrawHLine(rc.left, rc.top, m_iTopWidth, dwColor);
        pcSurface->DrawPixel(rc.left - 1, rc.top + 1, dwColor);
        pcSurface->DrawPixel(rc.right + 1, rc.top + 1, dwColor);
        if (m_iTopWidth > m_iMinSize)
        {
            pcSurface->DrawPixel(rc.left - 2, rc.top + 2, dwColor);
            pcSurface->DrawPixel(rc.right + 2, rc.top + 2, dwColor);
        }
        dwColor = m_sMain.m_dwPacked;
        pcSurface->DrawPixel(m_ptCenter.x, rc.top + 1, dwColor);
        pcSurface->DrawHLine(m_ptCenter.x - 1, rc.top + 2, 3, dwColor);
    }
}

// FUNCTION: AOA_2_8_0 0x50c160
// ?DrawTexts@CGfxTgtBracket@@UAEXPAVCDxSurface@@@Z
void CGfxTgtBracket::DrawTexts(CDxSurface* pcSurface)
{
    HDC hDC = pcSurface->GetDC();
    SetBkColor(hDC, 0);
    CGdiText cText;
    cText.m_hDC = hDC;
    cText.SetFont(&m_acFont[0]);
    cText.SetColor(m_sTeam.m_sColor.GetRef());
    RECT rc;
    rc.left = m_rcBox.left - 30;
    rc.right = m_rcBox.right + 31;
    rc.top = m_rcBox.bottom;
    rc.bottom = m_rcBox.bottom + 20;
    DrawText(hDC, m_cName.Str(), m_cName.GetLength(), &rc, DT_NOCLIP | DT_SINGLELINE | DT_CENTER);

    cText.SetFont(&m_acFont[1]);
    rc.bottom = m_rcBox.top;
    rc.top = m_rcBox.top - 20;
    CStr cValue(32);
    int iDist = (int)(m_pcTarget->m_fEdgeDist / 10.0f);
    if (iDist > 500)
    {
        if (iDist < 1200)
            cValue.Format("%d", iDist);
        else
            cValue.Format("%.1fk", m_pcTarget->m_fEdgeDist * 0.0001f);
        DrawText(hDC, cValue, cValue.GetLength(), &rc, DT_NOCLIP | DT_SINGLELINE | DT_BOTTOM | DT_CENTER);
    }

    rc.top = m_rcSides.top;
    rc.bottom = m_rcSides.bottom + 1;
    rc.left = m_rcSides.right + 8;
    rc.right = m_rcSides.right + 31;
    float fTime = m_pcTarget->m_fTimeToMeet;
    if (fTime < 9999.0f && fTime >= 0.0f)
    {
        if (m_pcTarget->m_fRadius > m_pcTarget->m_fDist)
            cValue = "ins";
        else if (fTime <= 9.0f)
            cValue.Format("%.1f", fTime);
        else
            cValue.Format("%d", (int)fTime);
    }
    else
        cValue = ">";
    DrawText(hDC, cValue, cValue.GetLength(), &rc, DT_NOCLIP | DT_SINGLELINE | DT_VCENTER);
    pcSurface->ReleaseDC(hDC);
}

// FUNCTION: AOA_2_8_0 0x50c570
// ?DrawLead@CGfxTgtBracket@@UAEXPAVCDxSurface@@@Z
void CGfxTgtBracket::DrawLead(CDxSurface* pcSurface)
{
    int iSize = 15;
    if (m_pcGfx->m_uWidth > 800)
        iSize = 17;
    SRect rc(0, 0, iSize - 1, iSize - 1);
    rc.SetPos(m_ptLead.x, m_ptLead.y);
    iSize >>= 1;
    rc.Offset(-iSize, -iSize);
    DWORD dwDark = m_sDark.m_dwPacked;
    DWORD dwColor = m_sMain.m_dwPacked;
    if (m_iUnkc8 >= 0)
        dwColor = dwDark;
    if (rc.left >= 3 && rc.right <= m_pcGfx->m_rcClip.right - 3 && rc.top >= 3 && rc.bottom <= m_pcGfx->m_rcClip.bottom - 3)
    {
        if (m_ptCenter.x >= m_pcGfx->m_rcClip.left && m_ptCenter.x <= m_pcGfx->m_rcClip.right &&
            m_ptCenter.y >= m_pcGfx->m_rcClip.top && m_ptCenter.y <= m_pcGfx->m_rcClip.bottom)
            pcSurface->DrawLine(m_ptLead.x, m_ptLead.y, m_ptCenter.x, m_ptCenter.y, dwDark);
        pcSurface->DrawLine(rc.left, m_ptLead.y - 1, m_ptLead.x - 1, rc.top, dwColor);
        pcSurface->DrawLine(rc.left, m_ptLead.y + 1, m_ptLead.x - 1, rc.bottom, dwColor);
        pcSurface->DrawLine(rc.right, m_ptLead.y - 1, m_ptLead.x + 1, rc.top, dwColor);
        pcSurface->DrawLine(rc.right, m_ptLead.y + 1, m_ptLead.x + 1, rc.bottom, dwColor);
        pcSurface->DrawPixel(m_ptLead.x, m_ptLead.y, dwColor);

        pcSurface->DrawHLine(m_ptLead.x + 4, m_ptLead.y, 2, dwColor);
        pcSurface->DrawPixel(m_ptLead.x + 3, m_ptLead.y - 1, dwColor);
        pcSurface->DrawPixel(m_ptLead.x + 2, m_ptLead.y - 2, dwColor);
        pcSurface->DrawPixel(m_ptLead.x + 3, m_ptLead.y + 1, dwColor);
        pcSurface->DrawPixel(m_ptLead.x + 2, m_ptLead.y + 2, dwColor);
        pcSurface->DrawHLine(m_ptLead.x - 4, m_ptLead.y, -2, dwColor);
        pcSurface->DrawPixel(m_ptLead.x - 3, m_ptLead.y - 1, dwColor);
        pcSurface->DrawPixel(m_ptLead.x - 2, m_ptLead.y - 2, dwColor);
        pcSurface->DrawPixel(m_ptLead.x - 3, m_ptLead.y + 1, dwColor);
        pcSurface->DrawPixel(m_ptLead.x - 2, m_ptLead.y + 2, dwColor);

        iSize >>= 1;
        int x = rc.left + iSize;
        pcSurface->DrawPixel(x, m_ptLead.y - iSize, dwColor);
        pcSurface->DrawPixel(x, m_ptLead.y + iSize, dwColor);
        int x2 = rc.right - iSize;
        pcSurface->DrawPixel(x2, m_ptLead.y - iSize, dwColor);
        pcSurface->DrawPixel(x2, m_ptLead.y + iSize, dwColor);

        dwColor = m_sTeam.m_dwPacked;
        pcSurface->DrawHLine(x - 1, m_ptLead.y - iSize + 1, 2, dwColor);
        pcSurface->DrawVLine(x + 1, m_ptLead.y - iSize - 1, 2, dwColor);
        pcSurface->DrawHLine(x - 1, m_ptLead.y + iSize - 1, 2, dwColor);
        pcSurface->DrawVLine(x + 1, m_ptLead.y + iSize, 2, dwColor);
        pcSurface->DrawHLine(x2, m_ptLead.y - iSize + 1, 2, dwColor);
        pcSurface->DrawVLine(x2 - 1, m_ptLead.y - iSize - 1, 2, dwColor);
        pcSurface->DrawHLine(x2, m_ptLead.y + iSize - 1, 2, dwColor);
        pcSurface->DrawVLine(x2 - 1, m_ptLead.y + iSize, 2, dwColor);

        if (m_bAttacker && m_bAttackerSelf)
        {
            dwColor = m_sAttackSelf.m_dwPacked;
            pcSurface->DrawHLine(m_ptLead.x - 1, m_ptLead.y, 3, dwColor);
            pcSurface->DrawHLine(m_ptLead.x - 1, m_ptLead.y - 1, 3, dwColor);
            pcSurface->DrawHLine(m_ptLead.x - 1, m_ptLead.y + 1, 3, dwColor);
        }
    }
}

// FUNCTION: AOA_2_8_0 0x50c9f0
// ?DrawArrows@CGfxTgtBracket@@UAEXPAVCDxSurface@@@Z
void CGfxTgtBracket::DrawArrows(CDxSurface* pcSurface)
{
    const SRect& rcClip = m_pcGfx->m_rcClip;
    const SRect& rcBox = m_rcBox;
    if (IS_INSIDE(rcClip, rcBox.left, rcBox.top, rcBox.right, rcBox.bottom))
    {
        DWORD dwDark = m_sDark.m_dwPacked;
        DWORD dwColor = m_sTeam.m_dwPacked;
        pcSurface->DrawHLine(rcBox.left, m_ptCenter.y, m_iStep + 1, dwDark);
        int x = rcBox.left + m_iStep + 1;
        pcSurface->DrawPixel(x++, m_ptCenter.y, dwColor);
        pcSurface->DrawPixel(x, m_ptCenter.y - 1, dwColor);
        pcSurface->DrawPixel(x, m_ptCenter.y + 1, dwColor);
        pcSurface->DrawPixel(x, m_ptCenter.y, dwColor);
        int iEnd = (m_iStep >> 2) + 4;
        int i;
        for (i = 1; i < iEnd; i++)
        {
            int iX = x + i;
            pcSurface->DrawVLine(iX, m_ptCenter.y - i, i * 2 + 1, dwColor);
            pcSurface->DrawPixel(iX, m_ptCenter.y - i - 1, dwDark);
            pcSurface->DrawPixel(iX, m_ptCenter.y + i + 1, dwDark);
        }
        int x2 = x + iEnd;
        pcSurface->DrawVLine(x2, m_ptCenter.y - iEnd + 2, iEnd * 2 - 3, dwColor);
        for (i = iEnd; i < ((m_iStep + 2) >> 2) + iEnd; i++)
        {
            pcSurface->DrawVLine(x + i, m_ptCenter.y - i, 2, dwColor);
            pcSurface->DrawVLine(x + i, m_ptCenter.y + i, -2, dwColor);
            pcSurface->DrawVLine(x + i + 1, m_ptCenter.y - i, 2, dwColor);
            pcSurface->DrawVLine(x + i + 1, m_ptCenter.y + i, -2, dwColor);
        }
    }
}

static inline void DiagA(CDxSurface* s, int x, int y, int n, DWORD c) { (s->*s->m_pfnLine)(x, y, x + n, y + n, c); }
static inline void DiagB(CDxSurface* s, int x, int y, int n, DWORD c) { (s->*s->m_pfnLine)(x, y, x + n, y - n, c); }
static inline void DiagC(CDxSurface* s, int x, int y, int n, DWORD c) { (s->*s->m_pfnLine)(x, y, x - n, y + n, c); }
static inline void DiagD(CDxSurface* s, int x, int y, int n, DWORD c) { (s->*s->m_pfnLine)(x, y, x - n, y - n, c); }
// FUNCTION: AOA_2_8_0 0x50cc50
// ?DrawLock@CGfxTgtBracket@@UAEXPAVCDxSurface@@@Z
void CGfxTgtBracket::DrawLock(CDxSurface* pcSurface)
{
    CAoAGfx* pcGfx = m_pcGfx;
    SRect rc = m_rcBox;
    int iCut = (m_rcBox.GetHeight() - m_iSideHeight) >> 1;
    rc.left += iCut;
    rc.right -= iCut;
    rc.top += iCut;
    rc.bottom -= iCut;
    if (rc.left >= 0 && rc.right <= pcGfx->m_rcClip.right && rc.top >= 0 && rc.bottom <= pcGfx->m_rcClip.bottom)
    {
        WORD dwColor = pcSurface->PackColor(0x00a2fabb);
        int iLen = 2;
        if (pcGfx->m_uWidth <= 800)
            iLen = 1;
        int iLeft = rc.left + 1;
        DiagA(pcSurface, iLeft, rc.top + 1, iLen, dwColor);
        DiagA(pcSurface, rc.left + 1, rc.top, iLen, dwColor);
        DiagA(pcSurface, rc.left, rc.top + 1, iLen, dwColor);
        DiagB(pcSurface, rc.left + 1, rc.bottom - 1, iLen, dwColor);
        DiagB(pcSurface, rc.left + 1, rc.bottom, iLen, dwColor);
        DiagB(pcSurface, rc.left, rc.bottom - 1, iLen, dwColor);
        DiagC(pcSurface, rc.right - 1, rc.top + 1, iLen, dwColor);
        DiagC(pcSurface, rc.right - 1, rc.top, iLen, dwColor);
        DiagC(pcSurface, rc.right, rc.top + 1, iLen, dwColor);
        DiagD(pcSurface, rc.right - 1, rc.bottom - 1, iLen, dwColor);
        DiagD(pcSurface, rc.right - 1, rc.bottom, iLen, dwColor);
        DiagD(pcSurface, rc.right, rc.bottom - 1, iLen, dwColor);
    }
}

// FUNCTION: AOA_2_8_0 0x50cee0
// ?DrawCorners@CGfxTgtBracket@@UAEXPAVCDxSurface@@@Z
void CGfxTgtBracket::DrawCorners(CDxSurface* pcSurface)
{
    const SRect& rcClip = m_pcGfx->m_rcClip;
    const SRect& rcBox = m_rcBox;
    if (IS_INSIDE(rcClip, rcBox.left, rcBox.top, rcBox.right, rcBox.bottom))
    {
        DWORD dwColor = m_sMain.m_dwPacked;
        int iLen = m_iStep + 1;
        int iHalf = rcBox.GetWidth() >> 1;
        pcSurface->DrawLine(rcBox.left, rcBox.top + iHalf, rcBox.left - iLen + iHalf, rcBox.top + iLen, dwColor);
        pcSurface->DrawLine(rcBox.right, rcBox.top + iHalf, rcBox.right - iHalf + iLen, rcBox.top + iLen, dwColor);
        iLen--;
        pcSurface->DrawLine(rcBox.right, rcBox.bottom - iHalf, rcBox.right - iHalf + iLen, rcBox.bottom - iLen, dwColor);
        pcSurface->DrawLine(rcBox.left, rcBox.bottom - iHalf, rcBox.left - iLen + iHalf, rcBox.bottom - iLen, dwColor);
    }
}

// FUNCTION: AOA_2_8_0 0x50cfd0
// ?DrawBottom@CGfxTgtBracket@@UAEXPAVCDxSurface@@@Z
void CGfxTgtBracket::DrawBottom(CDxSurface* pcSurface)
{
    SRect rc;
    rc.Set(m_rcBottom.left, m_rcTop.top, m_rcBottom.right, m_rcBottom.bottom);
    const SRect& rcClip = m_pcGfx->m_rcClip;
    if (IS_INSIDE(rcClip, rc.left, rc.top, rc.right, rc.bottom))
    {
        DWORD dwColor = m_sTeam.m_dwPacked;
        int y = rc.bottom - 3;
        pcSurface->DrawPixel(m_ptCenter.x, y, dwColor);
        int i;
        for (i = 1; i < 3; i++)
            pcSurface->DrawHLine(m_ptCenter.x - i, y - i, i * 2 + 1, dwColor);
        for (i = 3; i < m_iStep + 3; i++)
        {
            pcSurface->DrawPixel(m_ptCenter.x - i, y - i, dwColor);
            pcSurface->DrawPixel(m_ptCenter.x + i, y - i, dwColor);
        }
    }
}

// FUNCTION: AOA_2_8_0 0x50d0e0
// ?DrawAttacker@CGfxTgtBracket@@UAEXPAVCDxSurface@@@Z
void CGfxTgtBracket::DrawAttacker(CDxSurface* pcSurface)
{
    const SRect& rcClip = m_pcGfx->m_rcClip;
    SRect rc;
    rc.Set(m_rcTop.left, m_rcTop.top - 4, m_rcTop.right, m_rcTop.top - 2);
    if (IS_INSIDE(rcClip, rc.left, rc.top, rc.right, rc.bottom))
    {
        DWORD dwColor;
        if (m_bAttackerSelf == true)
            dwColor = m_sAttackSelf.m_dwPacked;
        else
            dwColor = m_sAttackOther.m_dwPacked;
        int iWidth = ((rc.GetWidth() | 2) >> 1) + 4;
        int iHalf = iWidth >> 1;
        int x = m_ptCenter.x;
        for (int i = 0; i < 3; i++)
            pcSurface->DrawHLine(i - iHalf + x, rc.bottom - i, iWidth - (i << 1) - 1, dwColor);
    }
}

// FUNCTION: AOA_2_8_0 0x50d180
// ?SetGfx@CGfxTgtBracket@@QAEXPAVCAoAGfx@@@Z
void CGfxTgtBracket::SetGfx(CAoAGfx* pcGfx)
{
#line 682
    AOA_ASSERT(pcGfx);
    m_pcGfx = pcGfx;
    AOA_ASSERT(pcGfx->IsActive());
    m_iMaxSize = pcGfx->GetHeight() / 8;
    m_iMinSize = pcGfx->GetHeight() / 32;
    m_acFont[0].Create("Tahoma", 8, 0);
    m_acFont[0].m_iSpacing = 1;
    m_acFont[1].Create("Small Fonts", 7, 0);
    m_acFont[1].m_iSpacing = 1;
    m_acFont[1].ClearColor();
    for (int i = 0; i < 2; i++)
        m_acFont[i].SetSurface(&m_pcGfx->m_cPrimary);
    CDxSurface* pcSurface = &m_pcGfx->m_cPrimary;
    pcSurface->PackColor(&m_sAttackSelf);
    pcSurface->PackColor(&m_sAttackOther);
    pcSurface->PackColor(&m_sTeam);
    pcSurface->PackColor(&m_sMain);
    pcSurface->PackColor(&m_sDark);
}

// FUNCTION: AOA_2_8_0 0x50d540
// ?SetSelf@CGfxTgtBracket@@QAEXPAVCGfxObj@@@Z
void CGfxTgtBracket::SetSelf(CGfxObj* pcSelf)
{
    if (m_pcSelf != pcSelf)
        m_pcSelf = pcSelf;
}

// FUNCTION: AOA_2_8_0 0x50d560
// ?SetTarget@CGfxTgtBracket@@QAEXPAVCGfxObj@@@Z
void CGfxTgtBracket::SetTarget(CGfxObj* pcTarget)
{
    if (pcTarget != m_pcTarget)
        m_pcTarget = pcTarget;
}

// FUNCTION: AOA_2_8_0 0x50d580
// ?SetName@CGfxTgtBracket@@QAEXPBD@Z
void CGfxTgtBracket::SetName(const char* pcName)
{
    if (!(m_cName == pcName) && pcName)
        m_cName = pcName;
}

// FUNCTION: AOA_2_8_0 0x50d5f0
// ?SetTeamColor@CGfxTgtBracket@@QAEXPBUSGfxColor@@@Z
void CGfxTgtBracket::SetTeamColor(const SGfxColor* psColor)
{
    m_sTeam = SGfxPackedColor(*psColor);
    if (m_pcGfx && m_pcGfx->IsActive())
        m_pcGfx->m_cPrimary.PackColor(&m_sTeam);
}

// FUNCTION: AOA_2_8_0 0x50d6c0
// ?DrawSample@CGfxTgtBracket@@UAEXPAVCDxSurface@@PAUSRect@@@Z
void CGfxTgtBracket::DrawSample(CDxSurface* pcSurface, SRect* prcArea)
{
    SRect rc = *prcArea;
    DWORD dwColor = m_sTeam.m_dwPacked;
    POINT pt;
    pt.x = rc.left + ((prcArea->right - prcArea->left - 8) >> 1);
    pt.y = prcArea->top + (prcArea->GetHeight() >> 1);
    int i;
    for (i = 5; i < 8; i++)
        pcSurface->DrawHLine(pt.x + i, pt.y - i, 2, dwColor);
    int x2 = pt.x + 5;
    pcSurface->DrawPixel(x2 - 1, pt.y - 4, dwColor);
    for (i = 0; i < 4; i++)
        pcSurface->DrawHLine(pt.x + i, pt.y - i, 5 - i, dwColor);
    for (i = 1; i < 4; i++)
        pcSurface->DrawHLine(pt.x + i, pt.y + i, 5 - i, dwColor);
    pcSurface->DrawPixel(x2 - 1, pt.y + 4, dwColor);
    for (i = 5; i < 8; i++)
        pcSurface->DrawHLine(pt.x + i, pt.y + i, 2, dwColor);
}

void CGfxTgtBracket::DrawUnk5(CDxSurface* pcSurface)
{
}
