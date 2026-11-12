// Scrolling text window (original: D:\dv\aoa\src\GfxCode\GfxTxtWin.cpp).
#include "../AoAClientCode/StdAfx.h"
#include "../UtilCode/LogFile.hpp"
#include "../UtilCode/AoAAssert.hpp"
#include "WinMgr.hpp"
#include "../AoAClientCode/AoA_Gfx.hpp"
#include "GfxTxtWin.hpp"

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
    m_bUnk12c0 = 0;
    m_dwTextColor = 0xfff0a0a0;
    m_dwUnk138 = 0;
    m_iUnk14c = 0;
    if (m_pcGfx)
    {
        delete m_pcGfx;
        m_pcGfx = 0;
    }
    m_bEditable = 0;
    m_bUnk12c1 = 1;
}

// FUNCTION: 0x4ecbd0 ?Clear@CGfxTxtWin@@QAEXXZ
inline void CGfxTxtWin::Clear()
{
    m_dwUnk13c = 0;
    m_uCursor = 0;
    m_dwRowCount = 0;
    m_cTextRowLL.RemoveAll();
    m_cTextRowLL.Add(new CGfxTextRow, 0, true)->m_pcItem->m_cText.Reserve(0x400);
    m_pcTopRow = m_pcSavedTop = m_cTextRowLL.m_pcFirstNode;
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
