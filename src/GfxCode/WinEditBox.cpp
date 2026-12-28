// 2D edit box, 0x513C20 to 0x5141D0. The list functions of WinDropList.cpp end
// at 0x513C1F in the exe, so this is a file of its own; its name is ours.

// the headers below need these first
#include "StdAfx.h"

#include "AoAAssert.hpp"
#include "GameWndMgr.hpp"
#include "KeyMgr.hpp"
#include "WinDropList.hpp"

// FUNCTION: AOA_2_8_0 0x513C20
// ??0CWinTextBox@@QAE@XZ
// SYNTHETIC: AOA_2_8_0 0x513CC0
// ??_GCWinTextBox@@UAEPAXI@Z
CWinTextBox::CWinTextBox() : CGfxWin(NULL), m_cTextNotify(true) {
  m_bReadOnly = false;
  m_uCursor = 0u;
  SetCanActivate(true);
  m_bDragX = false;
  m_bDragY = false;
  m_bSizeX = false;
  m_bSizeY = false;
}

// FUNCTION: AOA_2_8_0 0x513CE0
// ?AddListener@CWinTextBox@@QAEXPAVIWinTextNotify@@PAVIWinNotify@@@Z
void CWinTextBox::AddListener(IWinTextNotify* pcTextNotify,
                              IWinNotify* pcNotify) {
  if (pcNotify) Attach(pcNotify);
  if (pcTextNotify) {
    for (unsigned int i = 0u; i < m_cTextNotify.GetCount(); i++)
      if (m_cTextNotify[i] == pcTextNotify) return;
    m_cTextNotify.Add(1u, &pcTextNotify);
  }
}

// FUNCTION: AOA_2_8_0 0x513E30
// ?OnKey@CWinTextBox@@UAE_NPAVCKeyMgr@@@Z
bool CWinTextBox::OnKey(CKeyMgr* pcKeyMgr) {
  if (!m_bVisible) return false;
  if (CGfxWin::OnKey(pcKeyMgr)) return true;
  if (m_bReadOnly || !m_bActive) return false;
  bool bUsed = false;
  if (pcKeyMgr->m_cTypedChar) {
    OnChar(pcKeyMgr->m_cTypedChar);
    bUsed = true;
  } else {
    unsigned char ucMods = pcKeyMgr->m_byModifiers;
    if (ucMods == 0u || (ucMods & ~KEYMOD_EXTENDED) == KEYMOD_SHIFT) {
      switch (pcKeyMgr->m_byLastChar) {
        case VK_ESCAPE:
        case VK_SCROLL:
          Activate(false);
          bUsed = true;
          break;
        default:
          bUsed = m_bActive;
          break;
      }
    } else if (ucMods & KEYMOD_CTRL)
      TRACE("Ctrl key %d\n",
            pcKeyMgr->m_byLastChar);  // the exe shows the test, not the text of
                                      // the line
  }
  return bUsed;
}

// Takes a typed letter. False if the window has no use for it.
// FUNCTION: AOA_2_8_0 0x513ED0
// ?OnChar@CWinTextBox@@QAE_NE@Z
bool CWinTextBox::OnChar(unsigned char ucChar) {
  const int CHAR_BACKSPACE = '\b';
  const int CHAR_LINE_FEED = '\n';
  const int CHAR_RETURN = '\r';
  const int FIRST_PRINTABLE = 0x21;
  const int LAST_PRINTABLE = 0x7E;
  bool bUsed = true;
  bool bAtEnd = m_uCursor == m_cText.m_uLength;
  char* pcText = m_cText.m_pcStr;
  switch (ucChar) {
    case VK_ESCAPE:
      Activate(false);
      bUsed = true;
      break;
    case CHAR_BACKSPACE:
      if (!m_bReadOnly && m_uCursor) {
        m_uCursor--;
        pcText[m_uCursor] = '\0';
      }
      break;
    case CHAR_LINE_FEED:
    case CHAR_RETURN: {
      OnEnter();
      for (unsigned int i = 0u; i < m_cTextNotify.GetCount(); i++)
        m_cTextNotify[i]->OnEnter(m_sRef.m_iId, &m_cText);
    } break;
    default:
      if (m_bReadOnly ||
          ((ucChar < FIRST_PRINTABLE || ucChar > LAST_PRINTABLE) &&
           ucChar != ' '))
        bUsed = false;
      else if (bAtEnd) {
        m_cText.Append((char)ucChar);
        m_uCursor++;
      } else
        pcText[m_uCursor] = ucChar;
      break;
  }
  if (bUsed) OnText(&m_cText);
  return bUsed;
}

// FUNCTION: AOA_2_8_0 0x5140E0
// ?OnMouse@CWinTextBox@@UAEPAVCGfxWin@@PAVCGameWndMgr@@@Z
CGfxWin* CWinTextBox::OnMouse(CGameWndMgr* pcMouse) {
  CGfxWin* pcHit = CGfxWin::OnMouse(pcMouse);
  if (!m_bVisible) return pcHit;
  if (HitTest(pcMouse->GetX(), pcMouse->GetY()) && pcMouse->m_bChanged) {
    for (unsigned int i = 0u; i < m_cTextNotify.GetCount(); i++)
      m_cTextNotify[i]->OnMouse(&m_sRef, pcMouse);
  }
  return pcHit;
}

// FUNCTION: AOA_2_8_0 0x514160
// ?SetText@CWinTextBox@@QAEXPBD@Z
void CWinTextBox::SetText(const char* pcText) {
  m_cText.Set(pcText);
  OnText(&m_cText);
  m_uCursor = m_cText.m_uLength;
  OnCursor(m_cText.m_uLength);
}

// FUNCTION: AOA_2_8_0 0x5141A0
// ?Clear@CWinTextBox@@QAEXXZ
void CWinTextBox::Clear() {
  m_cText.Empty();
  OnText(&m_cText);
  m_uCursor = 0u;
  OnCursor(0);
}
