// 2D edit box, 0x513c20 to 0x5141d0. The list functions of WinDropList.cpp end at 0x513c1f in the exe,
// so this is a file of its own; its name is a placeholder.
#include "../AoAClientCode/StdAfx.h"
#include "WinDropList.hpp"
#include "GameWndMgr.hpp"
#include "../AoAIncludeCode/KeyMgr.hpp"
#include "../UtilCode/AoAAssert.hpp"

#define KEY_ESCAPE_SHIFTED  0x91     // what KeyMgr reports for the second cancel key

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
        {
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
        else if (ucMods & 6)
        {
            // The exe shows a last look at the modifiers, but not what for. CGfxTxtWin::OnKey
            // takes the row before again here; this window has nothing to do.
            switch (pcKeyMgr->m_byLastChar)
            {
            case VK_BACK:
                break;
            }
        }
    }
    return bUsed;
}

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

// FUNCTION: 0x5140e0 ?OnMouse@CWinTextBox@@UAEPAVCGfxWin@@PAVCGameWndMgr@@@Z
CGfxWin* CWinTextBox::OnMouse(CGameWndMgr* pcMouse)
{
    CGfxWin* pcHit = CGfxWin::OnMouse(pcMouse);
    if (!m_bVisible)
        return pcHit;
    if (HitTest(pcMouse->GetX(), pcMouse->GetY()) && pcMouse->m_bChanged)
    {
        for (unsigned int i = 0; i < m_cTextNotify.GetCount(); i++)
            m_cTextNotify[i]->OnMouse(&m_sRef, pcMouse);
    }
    return pcHit;
}

// FUNCTION: 0x514160 ?SetText@CWinTextBox@@QAEXPBD@Z
void CWinTextBox::SetText(const char* pcText)
{
    m_cText.Set(pcText);
    OnText(&m_cText);
    m_uCursor = m_cText.m_uLength;
    OnCursor(m_cText.m_uLength);
}

// FUNCTION: 0x5141a0 ?Clear@CWinTextBox@@QAEXXZ
void CWinTextBox::Clear()
{
    m_cText.Empty();
    OnText(&m_cText);
    m_uCursor = 0;
    OnCursor(0);
}
