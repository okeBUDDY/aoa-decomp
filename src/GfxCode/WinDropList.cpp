// 2D drop-down list and edit box (original: D:\dv\aoa\src\GfxCode\WinDropList.cpp).
#define LINKLIST_DEFINE_FIND
#define LINKLIST_DEFINE_ADDID
#include "../AoAClientCode/StdAfx.h"
#include "WinDropList.hpp"
#include "GameWndMgr.hpp"
#include "../AoAIncludeCode/KeyMgr.hpp"
#include "../UtilCode/AoAAssert.hpp"

#define KEY_ESCAPE_SHIFTED  0x91     // what KeyMgr reports for the second cancel key

// Near miss: ours computes the listener pointer for Attach earlier.
// FUNCTION: 0x513010 ??0CWinDropList@@QAE@XZ
// FUNCTION: 0x513150 ??_GCWinDropList@@UAEPAXI@Z
CWinDropList::CWinDropList() : CGfxWin(NULL), m_cDropNotify(true)
{
    m_bUnk118 = true;
    m_bDragX = 0;
    m_bDragY = 0;
    m_bUnk5b2 = 0;
    m_bUnk5b3 = 0;
    m_sUnk11c.left = 0;
    m_sUnk11c.top = 0;
    m_sUnk11c.right = 0;
    m_sUnk11c.bottom = 0;
    m_iDropHeight = 10;
    m_sTextMargins.left = 0;
    m_sTextMargins.top = 0;
    m_sTextMargins.right = 0;
    m_sTextMargins.bottom = 0;
    m_bUnk11a = true;
    m_bUnk11b = false;
    m_bUnk119 = false;
    m_pcDropTable = NULL;
    m_pcEditBox = NULL;
    Attach(this);
}

// FUNCTION: 0x513170 ?OnMouse@CWinDropList@@UAEPAVCGfxWin@@PAVCGameWndMgr@@@Z
CGfxWin* CWinDropList::OnMouse(CGameWndMgr* pcMouse)
{
    CGfxWin* pcHit = CGfxWin::OnMouse(pcMouse);
    if (!pcHit && (pcMouse->m_sLeft.m_bPressed || pcMouse->m_sRight.m_bPressed))
    {
        if (m_pcDropTable && m_pcDropTable->m_bVisible)
            m_pcDropTable->Show(false);
    }
    return pcHit;
}

// FUNCTION: 0x5131c0 ?SetParts@CWinDropList@@QAEXPAVCWinTable@@PAVCWinTextBox@@@Z
void CWinDropList::SetParts(CWinTable* pcDropTable, CWinTextBox* pcEditBox)
{
#line 39 "D:\\dv\\aoa\\src\\GfxCode\\WinDropList.cpp"
    AOA_ASSERT(pcDropTable);
    AOA_ASSERT(pcEditBox);
    m_pcDropTable = pcDropTable;
    m_pcEditBox = pcEditBox;
    m_pcEditBox->SetMargins(m_sTextMargins.left, m_sTextMargins.top, m_sTextMargins.right,
        m_sTextMargins.bottom);
    if (!m_pcDropTable->m_cCols.m_uNodeCount)
        m_pcDropTable->AddColumn("Drop Item", m_sInner.GetWidth(), 0);
    m_pcDropTable->SetCanFocus(true);
    m_pcDropTable->AddListener(this, this);
    m_pcEditBox->AddListener(this, NULL);
}

// FUNCTION: 0x5132e0 ?SetUnk119@CWinDropList@@QAEX_N@Z
void CWinDropList::SetUnk119(bool bOn)
{
    m_bUnk119 = bOn;
    Layout();
}

// FUNCTION: 0x513300 ?SetTextMargins@CWinDropList@@QAEXHHHH@Z
void CWinDropList::SetTextMargins(int iLeft, int iTop, int iRight, int iBottom)
{
    m_sTextMargins.Set(iLeft, iTop, iRight, iBottom);
    if (m_pcEditBox)
        m_pcEditBox->SetMargins(iLeft, iTop, iRight, iBottom);
}

// FUNCTION: 0x513350 ?Select@CWinDropList@@QAEXHPAUSWinTableCell@@@Z
void CWinDropList::Select(int iRow, SWinTableCell* pcCell)
{
    if (!pcCell)
    {
        pcCell = m_pcDropTable->GetCell(iRow, 0, false);
        if (!pcCell)
            return;
    }
    if (m_pcDropTable)
        m_pcDropTable->Show(false);
    if (m_pcEditBox)
    {
        m_pcEditBox->m_sRef.m_dwTag = pcCell->m_dwData;
        m_pcEditBox->SetText(pcCell->m_cText.Str());
    }
    SWinDropItem* pcItem = m_cItems.GetItem(pcCell->m_pcRow->m_iIndex);
    if (pcItem)
    {
        for (unsigned int i = 0; i < m_cDropNotify.GetCount(); i++)
            m_cDropNotify[i]->OnSelect(m_sRef.m_iId, pcItem);
    }
}

// FUNCTION: 0x513410 ?SetColor@CWinDropList@@UAEXPAUSWinColor@@@Z
void CWinDropList::SetColor(SWinColor* psColor)
{
    m_pcDropTable->SetColumnColor(0, psColor);
}

// FUNCTION: 0x513430 ?Update@CWinDropList@@UAEXXZ
void CWinDropList::Update()
{
    if (m_pcDropTable)
        m_pcDropTable->Update();
}

// FUNCTION: 0x513440 ?SetRowHeight@CWinDropList@@QAEXH@Z
void CWinDropList::SetRowHeight(int iHeight)
{
#line 123
    AOA_ASSERT(m_pcDropTable);
    m_pcDropTable->SetRowHeight(iHeight);
}

// FUNCTION: 0x513480 ?AddItem@CWinDropList@@QAEPAUSWinDropItem@@KHPBD@Z
SWinDropItem* CWinDropList::AddItem(unsigned long dwData, int iHeight, const char* pcText)
{
#line 130
    AOA_ASSERT(m_pcDropTable);
    int iRow = m_pcDropTable->AddRow(pcText, dwData, NULL);
    if (iHeight)
        m_pcDropTable->SetRowHeight(iRow, iHeight);
    CLinkIDNode<SWinDropItem, unsigned int>* pcNode = m_cItems.AddNode(iRow);
    SWinDropItem* pcItem = pcNode->m_pcItem;
    pcItem->Init(dwData);
    return pcItem;
}

// FUNCTION: 0x513520 ?SetItem@CWinDropList@@QAEXIKPBDPAUSWinColor@@@Z
void CWinDropList::SetItem(unsigned int uRow, unsigned long dwData, const char* pcText, SWinColor* psColor)
{
#line 149
    AOA_ASSERT(m_pcDropTable);
    if (m_pcDropTable->GetCellData(uRow, 0))
        m_pcDropTable->SetCell(uRow, 0, pcText, dwData, psColor);
    else
        m_pcDropTable->AddRow(pcText, dwData, NULL);
    m_cItems.AddNode(uRow)->m_pcItem->Init(dwData);
}

// FUNCTION: 0x5135e0 ?SetText@CWinDropList@@QAEXPBD@Z
void CWinDropList::SetText(const char* pcText)
{
#line 168
    AOA_ASSERT(m_pcEditBox);
    m_pcEditBox->SetText(pcText);
}

// FUNCTION: 0x513620 ?ShowDrop@CWinDropList@@QAEX_N@Z
void CWinDropList::ShowDrop(bool bShow)
{
    if (m_pcDropTable)
    {
        m_pcDropTable->Show(bShow);
        if (bShow)
        {
            m_pcDropTable->BringToTop();
            if (m_pcDropTable->m_pcParent)
                m_pcDropTable->m_pcParent->BringToTop();
        }
    }
}

// FUNCTION: 0x513670 ?SetDropHeight@CWinDropList@@QAEXH@Z
void CWinDropList::SetDropHeight(int iHeight)
{
    m_iDropHeight = iHeight;
    Layout();
}

// FUNCTION: 0x513690 ?AddListener@CWinDropList@@QAEXPAVIWinDropNotify@@@Z
void CWinDropList::AddListener(IWinDropNotify* pcDropNotify)
{
    for (unsigned int i = 0; i < m_cDropNotify.GetCount(); i++)
        if (m_cDropNotify[i] == pcDropNotify)
            return;
    m_cDropNotify.Add(1, &pcDropNotify);
}

// FUNCTION: 0x5137c0 ?OnWinSized@CWinDropList@@UAEXPAUSWinRef@@PAUSRect@@1@Z
void CWinDropList::OnWinSized(SWinRef* pcRef, SRect* psWindow, SRect* psScreen)
{
    if (pcRef->m_iId == m_sRef.m_iId)
        Layout();
}

// FUNCTION: 0x5137e0 ?OnWinScreenMoved@CWinDropList@@UAEXPAUSWinRef@@PAUSRect@@@Z
void CWinDropList::OnWinScreenMoved(SWinRef* pcRef, SRect* psScreen)
{
    if (pcRef->m_iId == m_sRef.m_iId)
        Layout();
}

// FUNCTION: 0x513800 ?OnClick@CWinDropList@@UAEXHHPAUSWinTableCell@@PAVCGameWndMgr@@@Z
void CWinDropList::OnClick(int iId, int iRow, SWinTableCell* pcCell, CGameWndMgr* pcMouse)
{
    if (m_pcDropTable && iId == m_pcDropTable->m_sRef.m_iId && pcMouse->m_sLeft.m_bPressed)
        Select(pcCell->m_pcRow->m_iIndex, pcCell);
}

// FUNCTION: 0x513840 ?OnMouse@CWinDropList@@UAEXPAUSWinRef@@PAVCGameWndMgr@@@Z
void CWinDropList::OnMouse(SWinRef* pcRef, CGameWndMgr* pcMouse)
{
    if (pcMouse->m_sRight.m_bPressed)
        ShowDrop(false);
    else if (pcMouse->m_sLeft.m_bPressed)
        ShowDrop(true);
}

#pragma auto_inline(off)
// FUNCTION: 0x5138a0 ?Layout@CWinDropList@@QAEXXZ
void CWinDropList::Layout()
{
    if (m_pcDropTable && m_pcEditBox)
    {
        SRect sRect;
        sRect.SetPosSize(0, 0, m_sWindow.GetWidth(), m_sWindow.GetHeight());
        m_pcEditBox->SetRect(&sRect);
        if (m_bUnk11a || m_bUnk119)
            sRect.top = sRect.bottom + 1;
        sRect.bottom = sRect.top + m_iDropHeight - 1;
        m_pcDropTable->SetRect(&sRect);
        m_pcDropTable->SetColumnWidth(0, sRect.GetWidth());
    }
}
#pragma auto_inline(on)

// FUNCTION: 0x513960 ?AddNode@?$CLinkIDList@USWinDropItem@@I@@QAEPAV?$CLinkIDNode@USWinDropItem@@I@@ABI@Z
// FUNCTION: 0x513af0 ??_G?$CLinkIDNode@USWinDropItem@@I@@UAEPAXI@Z

// FUNCTION: 0x513c20 ??0CWinTextBox@@QAE@XZ
// FUNCTION: 0x513cc0 ??_GCWinTextBox@@UAEPAXI@Z
CWinTextBox::CWinTextBox() : CGfxWin(NULL), m_cTextNotify(true)
{
    m_bReadOnly = false;
    m_uCursor = 0;
    SetCanActivate(true);
    m_bDragX = 0;
    m_bDragY = 0;
    m_bUnk5b2 = 0;
    m_bUnk5b3 = 0;
}

#pragma auto_inline(off)
// FUNCTION: 0x513ce0 ?AddListener@CWinTextBox@@QAEXPAVIWinTextNotify@@PAVIWinNotify@@@Z
void CWinTextBox::AddListener(IWinTextNotify* pcTextNotify, IWinNotify* pcNotify)
{
    if (pcNotify)
        Attach(pcNotify);
    if (pcTextNotify)
    {
        for (unsigned int i = 0; i < m_cTextNotify.GetCount(); i++)
            if (m_cTextNotify[i] == pcTextNotify)
                return;
        m_cTextNotify.Add(1, &pcTextNotify);
    }
}
#pragma auto_inline(on)

// Near miss: the original tests the modifiers through a copy in bl.
// FUNCTION: 0x513e30 ?OnKey@CWinTextBox@@UAE_NPAVCKeyMgr@@@Z
bool CWinTextBox::OnKey(CKeyMgr* pcKeyMgr)
{
    if (!m_bVisible)
        return false;
    if (CGfxWin::OnKey(pcKeyMgr))
        return true;
    if (m_bReadOnly || !m_bActive)
        return false;
    bool bUsed = false;
    if (pcKeyMgr->m_cTypedChar)
    {
        OnChar(pcKeyMgr->m_cTypedChar);
        bUsed = true;
    }
    else
    {
        unsigned char ucMods = pcKeyMgr->m_byModifiers;
        if (ucMods == 0 || (ucMods & ~0x40) == 0x10)
        switch (pcKeyMgr->m_byLastChar)
        {
        case VK_ESCAPE:
        case KEY_ESCAPE_SHIFTED:
            Activate(false);
            bUsed = true;
            break;
        default:
            bUsed = m_bActive;
            break;
        }
    }
    return bUsed;
}

#pragma auto_inline(off)
// Near miss (3 bytes): operand order of the string pointer and length in Append(char).
// FUNCTION: 0x513ed0 ?OnChar@CWinTextBox@@QAE_NE@Z
bool CWinTextBox::OnChar(unsigned char ucChar)
{
    const int CHAR_BACKSPACE = '\b';
    const int CHAR_LINE_FEED = '\n';
    const int CHAR_RETURN = '\r';
    const int FIRST_PRINTABLE = 0x21;
    const int LAST_PRINTABLE = 0x7e;
    bool bUsed = true;
    bool bAtEnd = m_uCursor == m_cText.m_uLength;
    char* pcText = m_cText.m_pcStr;
    switch (ucChar)
    {
    case VK_ESCAPE:
        Activate(false);
        bUsed = true;
        break;
    case CHAR_BACKSPACE:
        if (!m_bReadOnly && m_uCursor)
        {
            m_uCursor--;
            pcText[m_uCursor] = '\0';
        }
        break;
    case CHAR_LINE_FEED:
    case CHAR_RETURN:
        {
            OnEnter();
            for (unsigned int i = 0; i < m_cTextNotify.GetCount(); i++)
                m_cTextNotify[i]->OnEnter(m_sRef.m_iId, &m_cText);
        }
        break;
    default:
        if (m_bReadOnly || ((ucChar < FIRST_PRINTABLE || ucChar > LAST_PRINTABLE) && ucChar != ' '))
            bUsed = false;
        else if (bAtEnd)
        {
            m_cText.Append((char)ucChar);
            m_uCursor++;
        }
        else
            pcText[m_uCursor] = ucChar;
        break;
    }
    if (bUsed)
        OnText(&m_cText);
    return bUsed;
}
#pragma auto_inline(on)

// Near miss (4 bytes): eax and edx swapped in the listener loop.
// FUNCTION: 0x5140e0 ?OnMouse@CWinTextBox@@UAEPAVCGfxWin@@PAVCGameWndMgr@@@Z
CGfxWin* CWinTextBox::OnMouse(CGameWndMgr* pcMouse)
{
    CGfxWin* pcHit = CGfxWin::OnMouse(pcMouse);
    if (!m_bVisible)
        return pcHit;
    if (HitTest(pcMouse->m_iCursorX, pcMouse->m_iCursorY) && pcMouse->m_bChanged)
    {
        for (unsigned int i = 0; i < m_cTextNotify.GetCount(); i++)
            m_cTextNotify[i]->OnMouse(&m_sRef, pcMouse);
    }
    return pcHit;
}

#pragma auto_inline(off)
// FUNCTION: 0x514160 ?SetText@CWinTextBox@@QAEXPBD@Z
void CWinTextBox::SetText(const char* pcText)
{
    m_cText.Set(pcText);
    OnText(&m_cText);
    m_uCursor = m_cText.m_uLength;
    OnCursor(m_cText.m_uLength);
}
#pragma auto_inline(on)

// FUNCTION: 0x5141a0 ?Clear@CWinTextBox@@QAEXXZ
void CWinTextBox::Clear()
{
    m_cText.Empty();
    OnText(&m_cText);
    m_uCursor = 0;
    OnCursor(0);
}

// Compiled from headers in this file:
// FUNCTION: 0x44e7e0 ?OnWinHover@IWinNotify@@UAEXPAUSWinRef@@_N@Z
