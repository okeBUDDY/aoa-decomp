// The other shapes a target bracket can have. The original file isn't known.
#include "StdAfx.h"
#include "../UtilCode/AoAAssert.hpp"
#include "AoAGame.h"
#include "AoAScene.h"
#include "TgtBracketKinds.hpp"

// whether a rectangle lies in the clip rectangle
#define IS_INSIDE(rcClip, iLeft, iTop, iRight, iBottom) \
    ((iLeft) >= 0 && (iRight) <= (rcClip).right && (iTop) >= 0 && (iBottom) <= (rcClip).bottom)

// FUNCTION: 0x45ff60 ?DrawSides@CTgtBracketSquare@@UAEXPAVCDxSurface@@@Z
void CTgtBracketSquare::DrawSides(CDxSurface* pcSurface)
{
    const RECT& rcClip = m_pcGfx->m_rcClip;
    const SRect& rcSides = m_rcSides;
    DWORD dwColor = m_sTeam.m_dwPacked;
    if (IS_INSIDE(rcClip, rcSides.left, rcSides.top, rcSides.right, rcSides.bottom))
    {
        SRect rc = rcSides;
        rc.top += 2;
        rc.bottom -= 2;
        pcSurface->DrawVLine(rc.left, rc.top, rc.GetHeight(), dwColor);
        int yT = rc.top - 4;
        pcSurface->DrawVLine(rc.left + 1, yT, 5, dwColor);
        pcSurface->DrawVLine(rc.left + 1, rc.bottom, 5, dwColor);
        pcSurface->DrawHLine(rc.left + 2, yT, 3, dwColor);
        pcSurface->DrawHLine(rc.left + 2, yT + 2, 3, dwColor);
        pcSurface->DrawHLine(rc.left + 3, yT + 1, 2, dwColor);
        int yB = rc.bottom + 4;
        pcSurface->DrawHLine(rc.left + 2, yB, 3, dwColor);
        pcSurface->DrawHLine(rc.left + 2, yB - 2, 3, dwColor);
        pcSurface->DrawHLine(rc.left + 3, yB - 1, 2, dwColor);
        pcSurface->DrawVLine(rc.right, rc.top, rc.GetHeight(), dwColor);
        pcSurface->DrawVLine(rc.right - 1, yT, 5, dwColor);
        pcSurface->DrawVLine(rc.right - 1, rc.bottom, 5, dwColor);
        pcSurface->DrawHLine(rc.right - 2, yT, -3, dwColor);
        pcSurface->DrawHLine(rc.right - 2, yT + 2, -3, dwColor);
        pcSurface->DrawHLine(rc.right - 3, yT + 1, -2, dwColor);
        pcSurface->DrawHLine(rc.right - 2, yB, -3, dwColor);
        pcSurface->DrawHLine(rc.right - 2, yB - 2, -3, dwColor);
        pcSurface->DrawHLine(rc.right - 3, yB - 1, -2, dwColor);
    }
}

// FUNCTION: 0x460160 ?DrawLead@CTgtBracketSquare@@UAEXPAVCDxSurface@@@Z
// Near miss: the exe has a smaller frame and works out rc.left + i in each round; the drawing calls are the same.
void CTgtBracketSquare::DrawLead(CDxSurface* pcSurface)
{
    int iSize = 15;
    if (m_pcGfx->m_uWidth > 800)
        iSize = 17;
    SRect rc;
    rc.SetArea(m_ptLead.x, m_ptLead.y, iSize, iSize + 2);
    iSize >>= 1;
    rc.Offset(-iSize, -1 - iSize);
    if (rc.left >= 3 && rc.right <= m_pcGfx->m_rcClip.right - 3 && rc.top >= 3 && rc.bottom <= m_pcGfx->m_rcClip.bottom - 3)
    {
        const POINT& ptLead = m_ptLead;
        DWORD dwTeam = m_sTeam.m_dwPacked;
        DWORD dwColor = m_sMain.m_dwPacked;
        if (m_iUnkc8 >= 0)
            dwColor = m_sDark.m_dwPacked;
        POINT ptCenter = m_ptCenter;
        if (ptCenter.x >= m_pcGfx->m_rcClip.left && ptCenter.x <= m_pcGfx->m_rcClip.right &&
            ptCenter.y >= m_pcGfx->m_rcClip.top && ptCenter.y <= m_pcGfx->m_rcClip.bottom)
            pcSurface->DrawLine(ptLead.x, ptLead.y, ptCenter.x, ptCenter.y, m_sDark.m_dwPacked);
        pcSurface->DrawPixel(ptLead.x, ptLead.y, dwColor);
        pcSurface->DrawPixel(rc.left + 2, ptLead.y, dwTeam);
        pcSurface->DrawPixel(rc.right - 2, ptLead.y, dwTeam);
        int i;
        for (i = 0; i < 2; i++)
        {
            pcSurface->DrawPixel(rc.left + i, ptLead.y + i - 2, dwTeam);
            pcSurface->DrawPixel(rc.left + i, ptLead.y - i + 2, dwTeam);
            pcSurface->DrawPixel(rc.right - i, ptLead.y + i - 2, dwTeam);
            pcSurface->DrawPixel(rc.right - i, ptLead.y - i + 2, dwTeam);
        }
        pcSurface->DrawHLine(rc.left + 3, rc.top + 2, 4, dwColor);
        pcSurface->DrawHLine(rc.right - 3, rc.top + 2, -4, dwColor);
        pcSurface->DrawHLine(rc.left + 3, rc.bottom - 2, 4, dwColor);
        pcSurface->DrawHLine(rc.right - 3, rc.bottom - 2, -4, dwColor);
        pcSurface->DrawVLine(ptLead.x, rc.top, 2, dwTeam);
        pcSurface->DrawPixel(ptLead.x - 1, rc.top + 3, dwColor);
        pcSurface->DrawPixel(ptLead.x + 1, rc.top + 3, dwColor);
        pcSurface->DrawHLine(ptLead.x - 1, rc.top + 4, 3, dwColor);
        pcSurface->DrawVLine(ptLead.x, rc.bottom, -2, dwTeam);
        pcSurface->DrawPixel(ptLead.x - 1, rc.bottom - 3, dwColor);
        pcSurface->DrawPixel(ptLead.x + 1, rc.bottom - 3, dwColor);
        pcSurface->DrawHLine(ptLead.x - 1, rc.bottom - 4, 3, dwColor);
        for (i = 1; i < 3; i++)
        {
            pcSurface->DrawPixel(rc.left - i + 3, rc.top + i + 2, dwColor);
            pcSurface->DrawPixel(rc.right + i - 3, rc.top + i + 2, dwColor);
            pcSurface->DrawPixel(rc.left - i + 3, rc.bottom - i - 2, dwColor);
            pcSurface->DrawPixel(rc.right + i - 3, rc.bottom - i - 2, dwColor);
        }
        if (m_bAttacker && m_bAttackerSelf)
        {
            DWORD dwAttack = m_sAttackSelf.m_dwPacked;
            pcSurface->DrawHLine(ptLead.x - 1, ptLead.y, 3, dwAttack);
            pcSurface->DrawHLine(ptLead.x - 1, ptLead.y - 1, 3, dwAttack);
            pcSurface->DrawHLine(ptLead.x - 1, ptLead.y + 1, 3, dwAttack);
        }
    }
}

// FUNCTION: 0x460550 ?DrawBottom@CTgtBracketSquare@@UAEXPAVCDxSurface@@@Z
// Near miss: 7 instructions near the first DrawVLine: edx and ecx swapped, two stores earlier or later.
void CTgtBracketSquare::DrawBottom(CDxSurface* pcSurface)
{
    const POINT& ptCenter = m_ptCenter;
    SRect rc;
    rc.Set(m_rcBottom.left, m_rcTop.top, m_rcBottom.right, m_rcBottom.bottom);
    const RECT& rcClip = m_pcGfx->m_rcClip;
    if (IS_INSIDE(rcClip, rc.left, rc.top, rc.right, rc.bottom))
    {
        int y = rc.bottom - 3;
        DWORD dwColor = m_sTeam.m_dwPacked;
        int iWidth = m_rcBox.bottom - rc.bottom;
        iWidth += (m_iStep >> 1) - (iWidth >> 1) + 3;
        int iLen = (iWidth >> 1) + 1;
        pcSurface->DrawVLine(ptCenter.x - iWidth, y, -iLen, dwColor);
        pcSurface->DrawHLine(ptCenter.x - iWidth + 1, y, iLen - 2, dwColor);
        pcSurface->DrawHLine(ptCenter.x - iWidth + iLen - 1, y + 1, iLen - 2, dwColor);
        pcSurface->DrawVLine(ptCenter.x + iWidth, y, -iLen, dwColor);
        pcSurface->DrawHLine(ptCenter.x + iWidth - 1, y, 2 - iLen, dwColor);
        pcSurface->DrawHLine(ptCenter.x - iLen + iWidth + 1, y + 1, 2 - iLen, dwColor);
    }
}

// FUNCTION: 0x4606b0 ?DrawSample@CTgtBracketSquare@@UAEXPAVCDxSurface@@PAUSRect@@@Z
void CTgtBracketSquare::DrawSample(CDxSurface* pcSurface, SRect* prcArea)
{
    DWORD dwColor = m_sTeam.m_dwPacked;
    int x = prcArea->left + ((prcArea->right - prcArea->left - 4) >> 1);
    SRect rc = *prcArea;
    rc.top += 6;
    rc.bottom -= 6;
    pcSurface->DrawVLine(x, rc.top, rc.GetHeight(), dwColor);
    int yT = rc.top - 4;
    pcSurface->DrawVLine(x + 1, yT, 5, dwColor);
    pcSurface->DrawVLine(x + 1, rc.bottom, 5, dwColor);
    pcSurface->DrawHLine(x + 2, yT, 3, dwColor);
    pcSurface->DrawHLine(x + 2, yT + 2, 3, dwColor);
    pcSurface->DrawHLine(x + 3, yT + 1, 2, dwColor);
    int yB = rc.bottom + 4;
    pcSurface->DrawHLine(x + 2, yB, 3, dwColor);
    pcSurface->DrawHLine(x + 2, yB - 2, 3, dwColor);
    pcSurface->DrawHLine(x + 3, yB - 1, 2, dwColor);
}

// FUNCTION: 0x4607b0 ?DrawSides@CTgtBracketArrow@@UAEXPAVCDxSurface@@@Z
// Near miss: iBase and iTip have each other's stack slot, and the right half's loop works out rc.right - i in each round.
void CTgtBracketArrow::DrawSides(CDxSurface* pcSurface)
{
    const RECT& rcClip = m_pcGfx->m_rcClip;
    SRect rc = m_rcSides;
    DWORD dwColor = m_sTeam.m_dwPacked;
    const POINT& ptCenter = m_ptCenter;
    rc.left -= 3;
    rc.right += 3;
    if (IS_INSIDE(rcClip, rc.left, rc.top, rc.right, rc.bottom))
    {
        rc.top += 3;
        rc.bottom -= 3;
        int iBase = ((rc.GetHeight() >> 3) + 5) | 1;
        int iHalf = iBase >> 1;
        int iLen = (rc.GetHeight() - iBase) >> 2;
        if (iLen < 4)
            iLen = 4;
        int iTip = ptCenter.y - iLen - iHalf - rc.top;
        if (iTip < 1)
            iTip = 1;
        int i;
        pcSurface->DrawVLine(rc.left, ptCenter.y - iHalf + 1, iBase - 2, dwColor);
        pcSurface->DrawVLine(rc.left + 1, ptCenter.y - iHalf, iBase, dwColor);
        for (i = 0; i < iLen; i++)
        {
            pcSurface->DrawPixel(rc.left + i + 2, ptCenter.y - i - iHalf - 1, dwColor);
            pcSurface->DrawPixel(rc.left + i + 2, ptCenter.y + i + iHalf + 1, dwColor);
        }
        pcSurface->DrawHLine(rc.left + 2, ptCenter.y, iLen >> 1, dwColor);
        int iUp = iLen + iHalf + 1;
        int iEnd = iUp + iTip - 1;
        pcSurface->DrawVLine(rc.left + iLen + 2, ptCenter.y - iUp, -iTip, dwColor);
        pcSurface->DrawPixel(rc.left + iLen + 3, ptCenter.y - iEnd, dwColor);
        pcSurface->DrawPixel(rc.left + iLen + 4, ptCenter.y - iEnd + 1, dwColor);
        pcSurface->DrawVLine(rc.left + iLen + 2, ptCenter.y + iUp, iTip, dwColor);
        pcSurface->DrawPixel(rc.left + iLen + 3, ptCenter.y + iEnd, dwColor);
        pcSurface->DrawPixel(rc.left + iLen + 4, ptCenter.y + iEnd - 1, dwColor);
        pcSurface->DrawVLine(rc.left + 4, ptCenter.y - iHalf - 2, 3, dwColor);
        pcSurface->DrawVLine(rc.left + 5, ptCenter.y - iHalf - 3, 4, dwColor);
        pcSurface->DrawVLine(rc.left + 4, ptCenter.y + iHalf + 2, -3, dwColor);
        pcSurface->DrawVLine(rc.left + 5, ptCenter.y + iHalf + 3, -4, dwColor);
        pcSurface->DrawVLine(rc.right, ptCenter.y - iHalf + 1, iBase - 2, dwColor);
        pcSurface->DrawVLine(rc.right - 1, ptCenter.y - iHalf, iBase, dwColor);
        for (i = 0; i < iLen; i++)
        {
            pcSurface->DrawPixel(rc.right - i - 2, ptCenter.y - i - iHalf - 1, dwColor);
            pcSurface->DrawPixel(rc.right - i - 2, ptCenter.y + i + iHalf + 1, dwColor);
        }
        pcSurface->DrawHLine(rc.right - 2, ptCenter.y, -(iLen >> 1), dwColor);
        pcSurface->DrawVLine(rc.right - iLen - 2, ptCenter.y - iUp, -iTip, dwColor);
        pcSurface->DrawPixel(rc.right - iLen - 3, ptCenter.y - iEnd, dwColor);
        pcSurface->DrawPixel(rc.right - iLen - 4, ptCenter.y - iEnd + 1, dwColor);
        pcSurface->DrawVLine(rc.right - iLen - 2, ptCenter.y + iUp, iTip, dwColor);
        pcSurface->DrawPixel(rc.right - iLen - 3, ptCenter.y + iEnd, dwColor);
        pcSurface->DrawPixel(rc.right - iLen - 4, ptCenter.y + iEnd - 1, dwColor);
        pcSurface->DrawVLine(rc.right - 4, ptCenter.y - iHalf - 2, 3, dwColor);
        pcSurface->DrawVLine(rc.right - 5, ptCenter.y - iHalf - 3, 4, dwColor);
        pcSurface->DrawVLine(rc.right - 4, ptCenter.y + iHalf + 2, -3, dwColor);
        pcSurface->DrawVLine(rc.right - 5, ptCenter.y + iHalf + 3, -4, dwColor);
    }
}

// FUNCTION: 0x460cb0 ?DrawLead@CTgtBracketArrow@@UAEXPAVCDxSurface@@@Z
void CTgtBracketArrow::DrawLead(CDxSurface* pcSurface)
{
    int iSize = 15;
    if (m_pcGfx->m_uWidth > 800)
        iSize = 17;
    SRect rc;
    rc.SetArea(0, 0, iSize, iSize + 2);
    rc.SetPos(m_ptLead.x, m_ptLead.y);
    int iHalf = iSize >> 1;
    rc.Offset(-iHalf, -1 - iHalf);
    if (rc.left >= 3 && rc.right <= m_pcGfx->m_rcClip.right - 3 && rc.top >= 3 && rc.bottom <= m_pcGfx->m_rcClip.bottom - 3)
    {
        DWORD dwTeam = m_sTeam.m_dwPacked;
        DWORD dwDark = m_sDark.m_dwPacked;
        DWORD dwColor = m_sMain.m_dwPacked;
        if (m_iUnkc8 >= 0)
            dwColor = dwDark;
        if (m_ptCenter.x >= m_pcGfx->m_rcClip.left && m_ptCenter.x <= m_pcGfx->m_rcClip.right &&
            m_ptCenter.y >= m_pcGfx->m_rcClip.top && m_ptCenter.y <= m_pcGfx->m_rcClip.bottom)
            pcSurface->DrawLine(m_ptLead.x, m_ptLead.y, m_ptCenter.x, m_ptCenter.y, dwDark);
        pcSurface->DrawPixel(m_ptLead.x, m_ptLead.y, dwColor);
        pcSurface->DrawPixel(m_ptLead.x - 1, m_ptLead.y, dwDark);
        pcSurface->DrawPixel(m_ptLead.x + 1, m_ptLead.y, dwDark);
        const POINT& ptLead = m_ptLead;
        int iBase = ((iSize - 5) | 2) >> 1;
        iHalf = iBase >> 1;
        pcSurface->DrawVLine(rc.left, ptLead.y - iHalf + 1, iBase - 2, dwTeam);
        pcSurface->DrawVLine(rc.left + 1, ptLead.y - iHalf + 1, iBase - 2, dwColor);
        pcSurface->DrawVLine(rc.left + 2, ptLead.y - iHalf - 1, iHalf + 1, dwColor);
        pcSurface->DrawVLine(rc.left + 2, ptLead.y + iHalf + 1, -1 - iHalf, dwColor);
        pcSurface->DrawPixel(rc.left + 3, ptLead.y - iHalf - 1, dwColor);
        pcSurface->DrawPixel(rc.left + 3, ptLead.y + iHalf + 1, dwColor);
        pcSurface->DrawHLine(rc.left + 2, ptLead.y - iHalf - 2, 2, dwDark);
        pcSurface->DrawHLine(rc.left + 2, ptLead.y - iHalf - 3, 2, dwDark);
        pcSurface->DrawHLine(rc.left + 2, ptLead.y + iHalf + 2, 2, dwDark);
        pcSurface->DrawHLine(rc.left + 2, ptLead.y + iHalf + 3, 2, dwDark);
        pcSurface->DrawHLine(ptLead.x - iHalf + 1, rc.top + 1, iBase - 2, dwTeam);
        pcSurface->DrawHLine(ptLead.x - iHalf + 1, rc.bottom - 1, iBase - 2, dwTeam);
        pcSurface->DrawHLine(ptLead.x - iHalf, rc.bottom - 2, iBase, dwColor);
        pcSurface->DrawHLine(ptLead.x - iHalf, rc.top + 2, iBase, dwColor);
        pcSurface->DrawPixel(rc.left + 5, rc.top + 3, dwColor);
        pcSurface->DrawPixel(rc.right - 5, rc.top + 3, dwColor);
        pcSurface->DrawHLine(rc.left + 5, rc.bottom - 2, iHalf + 3, dwColor);
        pcSurface->DrawPixel(rc.left + 5, rc.bottom - 3, dwColor);
        pcSurface->DrawPixel(rc.right - 5, rc.bottom - 3, dwColor);
        pcSurface->DrawVLine(rc.right, ptLead.y - iHalf + 1, iBase - 2, dwTeam);
        pcSurface->DrawVLine(rc.right - 1, ptLead.y - iHalf + 1, iBase - 2, dwColor);
        pcSurface->DrawVLine(rc.right - 2, ptLead.y - iHalf - 1, iHalf + 1, dwColor);
        pcSurface->DrawHLine(rc.right - 2, ptLead.y - iHalf - 2, -2, dwDark);
        pcSurface->DrawHLine(rc.right - 2, ptLead.y - iHalf - 3, -2, dwDark);
        pcSurface->DrawVLine(rc.right - 2, ptLead.y + iHalf + 1, -1 - iHalf, dwColor);
        pcSurface->DrawHLine(rc.right - 2, ptLead.y + iHalf + 2, -2, dwDark);
        pcSurface->DrawHLine(rc.right - 2, ptLead.y + iHalf + 3, -2, dwDark);
        pcSurface->DrawPixel(rc.right - 3, ptLead.y - iHalf - 1, dwColor);
        pcSurface->DrawPixel(rc.right - 3, ptLead.y + iHalf + 1, dwColor);
        if (m_bAttacker && m_bAttackerSelf)
        {
            DWORD dwAttack = m_sAttackSelf.m_dwPacked;
            pcSurface->DrawHLine(ptLead.x - 1, ptLead.y, 3, dwAttack);
            pcSurface->DrawHLine(ptLead.x - 1, ptLead.y - 1, 3, dwAttack);
            pcSurface->DrawHLine(ptLead.x - 1, ptLead.y + 1, 3, dwAttack);
        }
    }
}

// FUNCTION: 0x461220 ?DrawBottom@CTgtBracketArrow@@UAEXPAVCDxSurface@@@Z
// Near miss: 1 byte, the operand order of one lea (iHeight first in the exe).
void CTgtBracketArrow::DrawBottom(CDxSurface* pcSurface)
{
    SRect rc;
    rc.Set(m_rcBottom.left, m_rcTop.top, m_rcBottom.right, m_rcBottom.bottom);
    const RECT& rcClip = m_pcGfx->m_rcClip;
    if (IS_INSIDE(rcClip, rc.left, rc.top, rc.right, rc.bottom))
    {
        int y = rc.bottom - 3;
        DWORD dwColor = m_sTeam.m_dwPacked;
        int iHeight = m_rcBox.bottom - rc.bottom;
        int iWidth = (m_iStep >> 1) - (iHeight >> 1) + iHeight + 3;
        int iLen = (iWidth >> 1) + 1;
        pcSurface->DrawVLine(m_ptCenter.x - iWidth, y, -iLen, dwColor);
        pcSurface->DrawHLine(m_ptCenter.x - iWidth + 1, y, iLen - 2, dwColor);
        pcSurface->DrawHLine(m_ptCenter.x - iWidth + iLen - 1, y + 1, iLen - 2, dwColor);
        pcSurface->DrawVLine(m_ptCenter.x + iWidth, y, -iLen, dwColor);
        pcSurface->DrawHLine(m_ptCenter.x + iWidth - 1, y, 2 - iLen, dwColor);
        pcSurface->DrawHLine(m_ptCenter.x - iLen + iWidth + 1, y + 1, 2 - iLen, dwColor);
        pcSurface->DrawPixel(m_ptCenter.x, y, dwColor);
        pcSurface->DrawHLine(m_ptCenter.x - 1, y - 1, 3, dwColor);
        pcSurface->DrawHLine(m_ptCenter.x - 3, y - 2, 7, dwColor);
    }
}

// FUNCTION: 0x4613c0 ?DrawSample@CTgtBracketArrow@@UAEXPAVCDxSurface@@PAUSRect@@@Z
// Near miss: the exe counts i upwards in the loop; here it is replaced by the x and y counters.
void CTgtBracketArrow::DrawSample(CDxSurface* pcSurface, SRect* prcArea)
{
    DWORD dwColor = m_sTeam.m_dwPacked;
    int x = prcArea->left + ((prcArea->right - prcArea->left - 7) >> 1);
    int iBase = (prcArea->bottom - prcArea->top - 3) >> 1;
    int iHalf = iBase >> 1;
    int y = prcArea->top + (prcArea->GetHeight() >> 1);
    pcSurface->DrawVLine(x, y - iHalf + 1, iBase - 2, dwColor);
    pcSurface->DrawVLine(x + 1, y - iHalf, iBase, dwColor);
    for (int i = 0; i < 4; i++)
    {
        pcSurface->DrawPixel(x + i + 2, y - i - iHalf - 1, dwColor);
        pcSurface->DrawPixel(x + i + 2, y + i + iHalf + 1, dwColor);
    }
    pcSurface->DrawHLine(x + 2, y, 4, dwColor);
    int iTip = y - prcArea->top - iHalf - 6;
    int iUp = iHalf + 5;
    int iEnd = iTip + iUp - 1;
    pcSurface->DrawVLine(x + 4 + 2, y - iUp, -iTip, dwColor);
    pcSurface->DrawPixel(x + 4 + 3, y - iEnd, dwColor);
    pcSurface->DrawPixel(x + 4 + 4, y - iEnd + 1, dwColor);
    pcSurface->DrawVLine(x + 4 + 2, y + iUp, iTip, dwColor);
    pcSurface->DrawPixel(x + 4 + 3, y + iEnd, dwColor);
    pcSurface->DrawPixel(x + 4 + 4, y + iEnd - 1, dwColor);
    pcSurface->DrawVLine(x + 4, y - iHalf - 2, 3, dwColor);
    pcSurface->DrawVLine(x + 5, y - iHalf - 3, 4, dwColor);
    pcSurface->DrawVLine(x + 4, y + iHalf + 2, -3, dwColor);
    pcSurface->DrawVLine(x + 5, y + iHalf + 3, -4, dwColor);
}
