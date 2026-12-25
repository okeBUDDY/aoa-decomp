// Scrolling text window (original: D:\dv\aoa\src\GfxCode\GfxTxtWin.cpp).
#include "../AoAClientCode/StdAfx.h"
// Not used here: the number of declarations decides the order of reloads in 0x4ed550.
#include "../UtilCode/Random.hpp"      // unused
#include "../UtilCode/XYZ.hpp"      // unused
#include "../UtilCode/LogFile.hpp"
#include "../UtilCode/AoAAssert.hpp"
#include "WinMgr.hpp"
#include "../AoAClientCode/AoA_Gfx.hpp"
#include "GfxTxtWin.hpp"
#include "../AoAIncludeCode/KeyMgr.hpp"
#include <stdarg.h>

enum { ceMaxChangeRowDiff = 5 };

// FUNCTION: 0x4ec5f0 ??_GCGfxTextRow@@UAEPAXI@Z
// FUNCTION: 0x4ec610 ??1CGfxTextRow@@UAE@XZ
// FUNCTION: 0x4ec690 ?Free@CGfxTextRow@@UAEXXZ
// FUNCTION: 0x4ec6c0 ?Clear@CGfxTextRow@@UAEXXZ
// FUNCTION: 0x4edec0 ?Add@?$CPtrDataList@VCGfxTextRow@@@@QAEPAV?$CPtrDNode@VCGfxTextRow@@@@PAVCGfxTextRow@@ABK_N@Z
// FUNCTION: 0x4ee0a0 ??_G?$CPtrDNode@VCGfxTextRow@@@@UAEPAXI@Z

// FUNCTION: 0x4ec6e0 ??0CGfxTxtWin@@QAE@XZ
CGfxTxtWin::CGfxTxtWin()
{
    m_pcTopRow = 0;
    m_pcNotify = 0;
    m_pcSavedTop = 0;
    m_iCharExtra = 0;
    m_bFollowLast = false;
    Init();
}

// FUNCTION: 0x4ec860 ??0CGfxTxtWin@@QAE@ABVCStr@@@Z
CGfxTxtWin::CGfxTxtWin(const CStr& rcText) : CGfxWinBase(rcText)
{
    m_pcTopRow = 0;
    m_pcNotify = 0;
    m_pcSavedTop = 0;
    m_iCharExtra = 0;
    m_bFollowLast = false;
    Init();
}

// FUNCTION: 0x4ec9e0 ??1CGfxTxtWin@@UAE@XZ
CGfxTxtWin::~CGfxTxtWin()
{
}

// FUNCTION: 0x4ecb40 ?Init@CGfxTxtWin@@UAEXXZ
inline void CGfxTxtWin::Init()
{
    CGfxWinBase::Init();
    Clear();
    m_uMaxRows = 100;
    SetUnk12c0(false);
    m_dwTextColor = 0xfff0a0a0;
    m_dwUnk138 = 0;
    SetUnk14c(0);
    if (m_pcGfx)
    {
        delete m_pcGfx;
        m_pcGfx = 0;
    }
    SetEditable(false);
    SetUnk12c1(true);
}

// FUNCTION: 0x4ecbd0 ?Clear@CGfxTxtWin@@QAEXXZ
inline void CGfxTxtWin::Clear()
{
    m_dwUnk13c = 0;
    m_uCursor = 0;
    m_dwRowCount = 0;
    m_cTextRowLL.RemoveAll();
    CRowNode* pcNode = AddRow(0, new CGfxTextRow);
    pcNode->m_pcItem->GetText().Reserve(0x400);
    m_pcSavedTop = m_pcTopRow = m_cTextRowLL.m_pcFirstNode;
}

// FUNCTION: 0x4ecae0 ?Unknown33@CGfxTxtWin@@UAEXK@Z
void CGfxTxtWin::Unknown33(unsigned long dwArg)
{
    CRowNode* pcNode = m_cTextRowLL.m_pcFirstNode;
    const int* piCharWidth = GetFont()->m_aiCharWidth;
    for (; pcNode; pcNode = pcNode->m_pcNext)
    {
        CGfxTextRow* pcRow = pcNode->m_pcItem;
        const char* pc = pcRow->m_cText.Str();
        if (pc)
        {
            pcRow->m_iWidth = 0;
            while (*pc)
                pcRow->m_iWidth += piCharWidth[*pc++];
        }
    }
}

// FUNCTION: 0x4ecd80 ?SetKeyMgr@CGfxTxtWin@@UAE_NPAVCKeyMgr@@@Z
bool CGfxTxtWin::SetKeyMgr(CKeyMgr* pcKeyMgr)
{
#line 167
    AOA_ASSERT(pcKeyMgr);
    if (CGfxWinBase::SetKeyMgr(pcKeyMgr))
        return true;
    if (!m_bEditable)
        return false;
    bool bHandled = false;
    if (pcKeyMgr->m_cTypedChar)
    {
        AddChar(pcKeyMgr->m_cTypedChar);
        bHandled = true;
    }
    else
    {
        unsigned char byModifiers = pcKeyMgr->m_byModifiers;
        if (byModifiers && (byModifiers & ~0x40) != 0x10)
        {
            // Ctrl or so with Backspace takes the row before again
            if ((byModifiers & 6) && pcKeyMgr->m_byLastChar == VK_BACK)
            {
                CRowNode* pcLast = m_cTextRowLL.GetLastNode();
                if (pcLast && pcLast->m_pcPrev)
                {
                    CGfxTextRow* pcRow = pcLast->m_pcItem;
                    CGfxTextRow* pcPrev = pcLast->m_pcPrev->m_pcItem;
                    pcRow->m_cText.Format("%s", pcPrev->m_cText.m_pcStr);
                    pcRow->m_iWidth = pcPrev->m_iWidth;
                    m_uCursor = pcRow->GetText().GetLength() - 1;
                    m_bDirty = true;
                }
            }
        }
        else
        {
            switch (pcKeyMgr->m_byLastChar)
            {
            case VK_ESCAPE:
            case VK_SCROLL:
                bHandled = false;
                break;
            default:
                bHandled = m_bFocused;
                break;
            }
        }
    }
    return bHandled;
}

// Near miss: pcRow and its text swap ebx and ebp.
// FUNCTION: 0x4ece90 ?AddChar@CGfxTxtWin@@UAE_ND@Z
bool CGfxTxtWin::AddChar(char c)
{
    CGfxTextRow* pcRow = m_cTextRowLL.GetLastNode()->m_pcItem;
    char* pcText = pcRow->GetText().GetBuffer();
    const int* piCharWidth = GetFont()->m_aiCharWidth;
    m_uCursor = strlen(pcText);
    switch (c)
    {
    case '\b':
        if (m_uCursor)
        {
            m_uCursor--;
            pcRow->m_iWidth -= piCharWidth[pcText[m_uCursor]];
            pcText[m_uCursor] = 0;
        }
        m_bDirty = true;
        return true;
    case ' ':
        if (m_bEditable)
        {
            pcText[m_uCursor] = c;
            m_uCursor++;
            pcRow->m_iWidth += piCharWidth[' '];
            pcText[m_uCursor] = 0;
            m_bDirty = true;
            return true;
        }
        break;
    case '\n':
    case '\r':
        if (m_bEditable)
        {
            NewLine();
            m_bDirty = true;
            return true;
        }
        break;
    default:
        if (c >= '!' && c <= '~' && m_bEditable)
        {
            pcText[m_uCursor] = c;
            m_uCursor++;
            pcText[m_uCursor] = 0;
            pcRow->m_iWidth += piCharWidth[c];
            m_bDirty = true;
            return true;
        }
        break;
    }
    return false;
}

// Near miss: the exe calls the last Reserve, ours is expanded.
// FUNCTION: 0x4ecfe0 ?NewLine@CGfxTxtWin@@UAEXXZ
void CGfxTxtWin::NewLine()
{
    CGfxTextRow* pcRow = m_cTextRowLL.GetLastNode()->m_pcItem;
    if (!pcRow)
        return;
    pcRow->GetText().GetBuffer()[m_uCursor] = 0;
    pcRow->GetText().UpdateLength();
    if (m_pcNotify)
        m_pcNotify->OnLine(GetTag(), &pcRow->GetText());
    if (m_dwRowCount + 1 < m_uMaxRows)
    {
        m_dwRowCount++;
        AddRow(m_dwRowCount, new CGfxTextRow)->m_pcItem->GetText().Reserve(0x400);
    }
    else
    {
        CRowNode* pcNewRow = m_cTextRowLL.GetFirstNode();
#line 314
        AOA_ASSERT(pcNewRow);
        if (m_pcTopRow == pcNewRow && pcNewRow->m_pcNext)
            m_pcTopRow = pcNewRow->m_pcNext;
        pcNewRow->MoveAfter(m_cTextRowLL.GetLastNode());
        pcNewRow->SetNodeID(m_dwRowCount);
        pcNewRow->m_pcItem->Clear();
    }
    if (!m_bScrolled && m_bFollowLast)
        m_pcTopRow = m_cTextRowLL.GetLastNode();
    m_uCursor = 0;
    m_bDirty = true;
}

static inline bool IsLineEnd(char c) { return c == '\n' || c == '\r'; }

// FUNCTION: 0x4ed2b0 ?Printf@CGfxTxtWin@@UAAXPBDZZ
void CGfxTxtWin::Printf(const char* pcFormat, ...)
{
    if (strlen(pcFormat) == 1 && m_bEditable)
    {
        AddChar(*pcFormat);
        return;
    }
    CStr cText(0x400, CStr::RAW_BUFFER);
    va_list pArgs;
    va_start(pArgs, pcFormat);
    vsprintf(cText.GetBuffer(), pcFormat, pArgs);
    va_end(pArgs);
    cText.UpdateLength();

    const char* pc = cText.GetBuffer();
    CGfxTextRow* pcRow = m_cTextRowLL.GetLastNode()->m_pcItem;
    char* pcRowText = pcRow->GetText().GetBuffer();
    const int* piCharWidth = GetFont()->m_aiCharWidth;
    for (; *pc; pc++)
    {
        if (!IsLineEnd(*pc))
        {
            if (*pc != '[')
            {
                pcRowText[m_uCursor] = *pc;
                m_uCursor++;
                pcRowText[m_uCursor] = 0;
                pcRow->m_iWidth += piCharWidth[*pc];
            }
            else if (memcmp(pc + 1, "clr", 3) == 0)
            {
                // "[clr r g b]" sets the colour of the row
                const char* pcTag = pc + 4;
                while (*pcTag < '0' || *pcTag > '9')
                    pcTag++;
                int iRed = atoi(pcTag);
                while (*pcTag >= '0' && *pcTag <= '9')
                    pcTag++;
                while (*pcTag < '0' || *pcTag > '9')
                    pcTag++;
                int iGreen = atoi(pcTag);
                while (*pcTag >= '0' && *pcTag <= '9')
                    pcTag++;
                while (*pcTag < '0' || *pcTag > '9')
                    pcTag++;
                int iBlue = atoi(pcTag);
                while (*pcTag >= '0' && *pcTag <= '9')
                    pcTag++;
                while (*pcTag < ' ')
                    pcTag++;
                if (*pcTag == ']')
                    pcRow->SetColor(RGB(iRed, iGreen, iBlue));
                pc = pcTag;
            }
            else
            {
                pcRowText[m_uCursor] = '[';
                m_uCursor++;
                pcRowText[m_uCursor] = 0;
                pcRow->m_iWidth += piCharWidth[*pc];
            }
        }
        else
            NewLine();
    }
    m_bDirty = true;
}

// FUNCTION: 0x4ed540
bool CGfxTxtWin::Unknown4()
{
    return CGfxWinBase::Unknown4();
}

// FUNCTION: 0x4ed550 ?ClearDirty@CGfxTxtWin@@UAE_NXZ
bool CGfxTxtWin::ClearDirty()
{
    if (m_bDirty)
    {
        bool bDone = true;
        SRect rc = m_rcClient;
        if (m_byBackAlpha)
            m_pcSurface->BlendRect((RECT*)&rc, m_dwBackColor);
        else if (!m_pcParent)
            m_pcSurface->BlendRect((RECT*)&rc, 0);
        HFONT hFont = GetFont()->GetHandle();
        int iLineHeight = GetFont()->m_iHeight;
        int iX = rc.left + 1;
        int iY = rc.top - 1;
        int iBottom = rc.bottom - iLineHeight + 1;
        unsigned int uWidth = rc.GetWidth() - 1;
        if (iBottom < iY)
            iBottom = iY;
        const int* piCharWidth = GetFont()->m_aiCharWidth;
        int uRowWidth = 0;
        CRowNode* pcNode = m_pcTopRow ? m_pcTopRow : m_cTextRowLL.GetFirstNode();
        if (m_pcTopRow->m_pcItem->m_cText.IsEmpty() && !m_pcTopRow->m_pcNext)
            iY += m_iUnk14c + iLineHeight;
        else
        {
            HDC hDC = m_pcSurface->GetDC();
#line 513
            AOA_ASSERT(hDC);
            SetBkMode(hDC, TRANSPARENT);
            SelectObject(hDC, hFont);
            if (m_iCharExtra)
                SetTextCharacterExtra(hDC, m_iCharExtra);
            for (; pcNode; pcNode = pcNode->m_pcNext)
            {
                CGfxTextRow* pcRow = pcNode->m_pcItem;
                const char* pcText = pcRow->m_cText.m_pcStr;
                unsigned long dwColor = (pcRow->m_dwFlags & 1) ? pcRow->m_dwColor : m_dwTextColor;
                if (iY > iBottom)
                {
                    if (!m_bScrolled && m_bUnk12c1)
                        m_pcTopRow = m_pcTopRow->m_pcNext;
                    if (!m_bScrolled && pcNode->m_pcNext)
                        bDone = false;
                    break;
                }
                ::SetTextColor(hDC, dwColor & 0xffffff);
                uRowWidth = pcRow->m_iWidth;
                if ((unsigned int)uRowWidth < uWidth)
                {
                    int iOff;
                    if (m_sUnk7c.cx == 1)
                        iOff = uWidth - uRowWidth;
                    else if (m_sUnk7c.cx == 2)
                        iOff = (int)(uWidth - uRowWidth) >> 1;
                    else
                        iOff = 0;
                    TextOut(hDC, iOff + iX, iY, pcText, strlen(pcText));
                }
                else
                {
                    const char* pc = pcRow->m_cText.m_pcStr;
                    if (m_bUnk12c2)
                    {
                        // as much of the end as fits
                        pc += strlen(pcText) - 1;
                        uRowWidth = piCharWidth[*pc];
                        unsigned int uMax = uWidth - 10;
                        while (pc > pcText && (unsigned int)uRowWidth < uMax)
                            uRowWidth += piCharWidth[*--pc];
                    }
                    TextOut(hDC, iX, iY, pc, strlen(pc));
                }
                iY += m_iUnk14c + iLineHeight;
            }
            m_pcSurface->ReleaseDC(hDC);
        }
        if (m_bUnk12c0 && m_bFocused)
        {
            // the cursor
            uRowWidth += m_rcClient.left;
            int iCurY = GetFont()->GetSize() - m_iUnk14c - iLineHeight + iY;
            if ((int)uRowWidth + 2 <= m_rcClient.right)
            {
                switch (m_dwUnk138)
                {
                case 0:
                    m_pcSurface->DrawVLineRGBA(uRowWidth + 1, iCurY, -GetFont()->m_iSize, 0xffffff);
                    break;
                case 1:
                    m_pcSurface->DrawPixelRGBA(uRowWidth + 1, iCurY, 0xff0000);
                    iCurY++;
                    m_pcSurface->DrawPixelRGBA(uRowWidth + 1, iCurY, 0xff0000);
                    m_pcSurface->DrawPixelRGBA(uRowWidth + 2, iCurY, 0xff0000);
                    m_pcSurface->DrawPixelRGBA(uRowWidth, iCurY, 0xff0000);
                    break;
                }
            }
        }
        if (bDone)
            m_bDirty = false;
    }
    return true;
}

// FUNCTION: 0x4edaa0
CStr* CGfxTxtWin::GetLastRowText()
{
#line 636
    AOA_ASSERT(m_cTextRowLL.GetLastNode());
    return &m_cTextRowLL.m_pcLastNode->m_pcItem->m_cText;
}

// FUNCTION: 0x4edae0 ?ClearLastRow@CGfxTxtWin@@QAEXXZ
void CGfxTxtWin::ClearLastRow()
{
#line 643
    AOA_ASSERT(m_cTextRowLL.GetLastNode());
    m_cTextRowLL.GetLastNode()->m_pcItem->Clear();
    m_uCursor = 0;
}

// Near miss: the exe calls the last Reserve and keeps this on the stack.
// FUNCTION: 0x4edb30 ?SetRow@CGfxTxtWin@@QAEPAVCGfxTextRow@@IPBD@Z
CGfxTextRow* CGfxTxtWin::SetRow(unsigned int uRow, const char* pcText)
{
    CGfxTextRow* pcRow;
    if (uRow < m_cTextRowLL.GetCount())
    {
        CRowNode* pcNode = m_cTextRowLL.FindNodeByID(uRow);
        pcRow = pcNode ? pcNode->m_pcItem : NULL;
    }
    else
    {
        unsigned int uEmptyRowCount = uRow - m_cTextRowLL.GetCount() + 1;
#line 661
        AOA_ASSERT(uEmptyRowCount < ceMaxChangeRowDiff);
        for (unsigned int i = 0; i < uEmptyRowCount; i++)
        {
            AddRow(++m_dwRowCount, new CGfxTextRow)->m_pcItem->GetText().Reserve(0x400);
        }
        pcRow = m_cTextRowLL.GetLastNode()->m_pcItem;
    }
    if (pcText)
    {
        pcRow->GetText().Set(pcText);
        pcRow->m_iWidth = 0;
        const int* piCharWidth = GetFont()->m_aiCharWidth;
        for (const char* pc = pcText; *pc; pc++)
            pcRow->m_iWidth += piCharWidth[*pc];
        m_uCursor = pcRow->GetText().GetLength();
    }
    if (uRow >= m_pcTopRow->GetNodeID())
        m_bDirty = true;
    return pcRow;
}

// FUNCTION: 0x4edcd0
void CGfxTxtWin::Unknown28()
{
    if (!m_bScrolled)
        m_pcSavedTop = m_pcTopRow;
    CRowNode* pcTop = m_pcTopRow;
    if (pcTop && pcTop->m_pcPrev)
    {
        m_bScrolled = 1;
        m_pcTopRow = pcTop->m_pcPrev;
        m_bDirty = true;
    }
    CGfxWinBase::Unknown28();
}

// FUNCTION: 0x4edd10
void CGfxTxtWin::Unknown29()
{
    CRowNode* pcTop = m_pcTopRow;
    if (pcTop && pcTop->m_pcNext)
    {
        if (pcTop->m_pcNext->m_pcNext)
        {
            m_bScrolled = 1;
            m_pcTopRow = pcTop->m_pcNext;
            m_bDirty = true;
        }
        else
            m_bScrolled = 0;
    }
}

// FUNCTION: 0x4edd50
void CGfxTxtWin::Unknown30()
{
    if (!m_bScrolled)
        m_pcSavedTop = m_pcTopRow;
    if (m_pcTopRow && m_pcTopRow->m_pcPrev)
    {
        m_bDirty = true;
        m_bScrolled = 1;
        m_pcTopRow = m_cTextRowLL.m_pcFirstNode;
    }
}

// FUNCTION: 0x4edd90
void CGfxTxtWin::Unknown31()
{
    if (m_bScrolled)
    {
        m_pcTopRow = m_pcSavedTop;
        m_bScrolled = 0;
        m_bDirty = true;
    }
}

// FUNCTION: 0x4eddb0 ?SetTextColor@CGfxTxtWin@@QAEXABUSGfxColor@@@Z
void CGfxTxtWin::SetTextColor(const SGfxColor& rsColor)
{
    m_dwTextColor = (rsColor.m_ucAlpha << 24) | (rsColor.m_ucBlue << 16) |
                    (rsColor.m_ucGreen << 8) | rsColor.m_ucRed;
    CGfx50a250* pcFont = m_pcGfx;
    if (pcFont)
        pcFont->SetColor(rsColor.m_ucRed, rsColor.m_ucGreen, rsColor.m_ucBlue);
}

// FUNCTION: 0x4ede40
void CGfxTxtWin::SetNotify(IGfxTxtNotify* pcNotify)
{
    if (m_pcNotify != pcNotify)
    {
#line 768
        AOA_ASSERT(pcNotify);
        AOA_ASSERT(m_pcNotify == NULL);
        m_pcNotify = pcNotify;
    }
}
