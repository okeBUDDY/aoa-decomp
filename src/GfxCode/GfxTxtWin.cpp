#line 2 "D:\\dv\\aoa\\src\\GfxCode\\GfxTxtWin.cpp"
#if AOA_VERSION >= AOA_2_9_2
#line 2 "C:\\dv\\aoa\\src\\GfxCode\\GfxTxtWin.cpp"
#endif
// Scrolling text window (original: D:\dv\aoa\src\GfxCode\GfxTxtWin.cpp).
// clang-format off: the headers need each other in this order
#if AOA_VERSION < AOA_2_9_2
#include <dinput.h>  // not used here, it only sets the number of declarations (docs/pch.md)
#endif
#include "Str.hpp"
#include "WinTypes.hpp"
#include "LogFile.hpp"
#include "AoAAssert.hpp"
#include "WinMgr.hpp"
#include "KeyMgr.hpp"
// clang-format on
#include "GfxTxtWin.hpp"
#include <stdarg.h>
#include "AoA_Gfx.hpp"

#define TEXT_BUFFER_LEN 0x400u
#define DEFAULT_MAX_ROWS 100u
#define DEFAULT_CHAT_TEXT_COLOR 0xFFF0A0A0u
#define ROW_TEXT_MARGIN 10u
#define CURSOR_LINE_COLOR 0xFFFFFFu
#define CURSOR_ARROW_COLOR 0xFF0000u

enum { ceMaxChangeRowDiff = 5 };

// SYNTHETIC: AOA_2_8_0 0x4EC5F0
// ??_GCGfxTextRow@@UAEPAXI@Z
// TEMPLATE: AOA_2_8_0 0x4EDEC0
// ?Add@?$CPtrDataList@VCGfxTextRow@@@@QAEPAV?$CPtrDNode@VCGfxTextRow@@@@PAVCGfxTextRow@@ABK_N@Z
// SYNTHETIC: AOA_2_8_0 0x4EE0A0
// ??_G?$CPtrDNode@VCGfxTextRow@@@@UAEPAXI@Z
// VTABLE: AOA_2_8_0 0x59EA98
// class CPtrDNode<CGfxTextRow>

CGfxTextRow::CGfxTextRow() {
  m_cText.Reserve(TEXT_BUFFER_LEN);
  m_dwFlags = 0u;
  m_iWidth = 0;
}

// FUNCTION: AOA_2_8_0 0x4EC610
// ??1CGfxTextRow@@UAE@XZ
CGfxTextRow::~CGfxTextRow() { Free(); }

// FUNCTION: AOA_2_8_0 0x4EC690
// ?Free@CGfxTextRow@@UAEXXZ
void CGfxTextRow::Free() {
  m_cText.Free();
  m_dwFlags = 0u;
  m_iWidth = 0;
}

// FUNCTION: AOA_2_8_0 0x4EC6C0
// ?Clear@CGfxTextRow@@UAEXXZ
void CGfxTextRow::Clear() {
  m_cText.Empty();
  m_iWidth = 0;
}

// FUNCTION: AOA_2_8_0 0x4EC6E0
// ??0CGfxTxtWin@@QAE@XZ
CGfxTxtWin::CGfxTxtWin() {
  m_pcTopRow = 0;
  m_pcNotify = 0;
  SetSavedTop(0);
  m_iCharExtra = 0;
  m_bFollowLast = false;
  Init();
}

// FUNCTION: AOA_2_8_0 0x4EC860
// ??0CGfxTxtWin@@QAE@ABVCStr@@@Z
CGfxTxtWin::CGfxTxtWin(const CStr& rcText) : CGfxWinBase(rcText) {
  m_pcTopRow = 0;
  m_pcNotify = 0;
  SetSavedTop(0);
  m_iCharExtra = 0;
  m_bFollowLast = false;
  Init();
}

// FUNCTION: AOA_2_8_0 0x4EC9E0
// ??1CGfxTxtWin@@UAE@XZ
CGfxTxtWin::~CGfxTxtWin() {}

// FUNCTION: AOA_2_8_0 0x4ECAE0
// ?SetSurface@CGfxTxtWin@@UAEXK@Z
void CGfxTxtWin::SetSurface(unsigned long dwSurface) {
  CRowNode* pcNode = m_cTextRowLL.m_pcFirstNode;
  const int* piCharWidth = GetFont()->m_aiCharWidth;
  for (; pcNode; pcNode = pcNode->m_pcNext) {
    CGfxTextRow* pcRow = pcNode->m_pcItem;
    const char* pc = pcRow->m_cText.Str();
    if (pc) {
      pcRow->m_iWidth = 0;
      while (*pc) pcRow->m_iWidth += piCharWidth[*pc++];
    }
  }
}

// FUNCTION: AOA_2_8_0 0x4ECB40
// ?Init@CGfxTxtWin@@UAEXXZ
inline void CGfxTxtWin::Init() {
  CGfxWinBase::Init();
  Clear();
  m_uMaxRows = DEFAULT_MAX_ROWS;
  SetShowCursor(false);
  m_dwTextColor = DEFAULT_CHAT_TEXT_COLOR;
  m_dwCursorStyle = TXTCURSOR_LINE;
  SetRowGap(0);
  if (m_pcFont) {
    delete m_pcFont;
    m_pcFont = 0;
  }
  SetEditable(false);
  SetAutoScroll(true);
}

// FUNCTION: AOA_2_8_0 0x4ECBD0
// ?Clear@CGfxTxtWin@@QAEXXZ
inline void CGfxTxtWin::Clear() {
  m_dwUnused = 0u;
  m_uCursor = 0u;
  m_dwRowCount = 0u;
  m_cTextRowLL.RemoveAll();
  CRowNode* pcNode = AddRow(0u, new CGfxTextRow);
  pcNode->m_pcItem->GetText().Reserve(TEXT_BUFFER_LEN);
  SetSavedTop(m_pcTopRow = m_cTextRowLL.m_pcFirstNode);
}

// Takes the letter that was typed. True if no one else is to get the key.
// FUNCTION: AOA_2_8_0 0x4ECD80
// ?SetKeyMgr@CGfxTxtWin@@UAE_NPAVCKeyMgr@@@Z
bool CGfxTxtWin::SetKeyMgr(CKeyMgr* pcKeyMgr) {
#line 167
  AOA_ASSERT(pcKeyMgr);
  if (CGfxWinBase::SetKeyMgr(pcKeyMgr)) return true;
  if (!m_bEditable) return false;
  bool bHandled = false;
  if (pcKeyMgr->m_cTypedChar) {
    AddChar(pcKeyMgr->m_cTypedChar);
    bHandled = true;
  } else {
    unsigned char byModifiers = pcKeyMgr->m_byModifiers;
    if (byModifiers && (byModifiers & ~KEYMOD_EXTENDED) != KEYMOD_SHIFT) {
      // Ctrl with Backspace takes the row before again
      if ((byModifiers & KEYMOD_CTRL) && pcKeyMgr->m_byLastChar == VK_BACK) {
        CRowNode* pcLast = m_cTextRowLL.GetLastNode();
        if (pcLast && pcLast->m_pcPrev) {
          CGfxTextRow* pcRow = pcLast->m_pcItem;
          CGfxTextRow* pcPrev = pcLast->m_pcPrev->m_pcItem;
          pcRow->m_cText.Format("%s", pcPrev->m_cText.m_pcStr);
          pcRow->m_iWidth = pcPrev->m_iWidth;
          m_uCursor = pcRow->GetText().GetLength() - 1u;
          m_bDirty = true;
        }
      }
    } else {
      switch (pcKeyMgr->m_byLastChar) {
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

// Adds a letter to the last row, or takes one away for a backspace. False if it
// isn't for this window.
// FUNCTION: AOA_2_8_0 0x4ECE90
// ?AddChar@CGfxTxtWin@@UAE_ND@Z
bool CGfxTxtWin::AddChar(char c) {
  // always at the end of the last line
  CGfxTextRow* pcRow = m_cTextRowLL.GetLastNode()->m_pcItem;
  char* pcText = pcRow->GetText().GetBuffer();
  bool bHandled = true;
  const int* piCharWidth = GetFont()->m_aiCharWidth;
  m_uCursor = strlen(pcText);
  switch (c) {
    case '\b':
      if (m_uCursor) {
        m_uCursor--;
        pcRow->m_iWidth -= piCharWidth[pcText[m_uCursor]];
        pcText[m_uCursor] = 0;
      }
      break;
    case ' ':
      if (m_bEditable) {
        pcText[m_uCursor] = c;
        m_uCursor++;
        pcRow->m_iWidth += piCharWidth[' '];
        pcText[m_uCursor] = 0;
      } else
        bHandled = false;
      break;
    case '\n':
    case '\r':
      if (m_bEditable)
        NewLine();
      else
        bHandled = false;
      break;
    default:
      if (c >= '!' && c <= '~' && m_bEditable) {
        pcText[m_uCursor] = c;
        m_uCursor++;
        pcText[m_uCursor] = 0;
        pcRow->m_iWidth += piCharWidth[c];
      } else
        bHandled = false;
      break;
  }
  if (bHandled) m_bDirty = true;
  return bHandled;
}

// FUNCTION: AOA_2_8_0 0x4ECFE0
// ?NewLine@CGfxTxtWin@@UAEXXZ
void CGfxTxtWin::NewLine() {
  CGfxTextRow* pcRow = m_cTextRowLL.GetLastNode()->m_pcItem;
  if (!pcRow) return;
  pcRow->GetText().GetBuffer()[m_uCursor] = 0;
  pcRow->GetText().UpdateLength();
  if (m_pcNotify) m_pcNotify->OnLine(GetTag(), &pcRow->GetText());
  if (m_dwRowCount + 1u < m_uMaxRows) {
    m_dwRowCount++;
    ReserveRow(AddRow(m_dwRowCount, new CGfxTextRow));
  } else {
    CRowNode* pcNewRow = m_cTextRowLL.GetFirstNode();
#line 314
    AOA_ASSERT(pcNewRow);
    if (m_pcTopRow == pcNewRow && pcNewRow->m_pcNext)
      SetTopRow(pcNewRow->m_pcNext);
    pcNewRow->MoveAfter(m_cTextRowLL.GetLastNode());
    pcNewRow->SetNodeID(m_dwRowCount);
    pcNewRow->m_pcItem->Clear();
  }
  if (!m_bScrolled && m_bFollowLast) SetTopRow(m_cTextRowLL.GetLastNode());
  SetCursor(0u);
  SetDirty();
}

// whether a character ends a line
static inline bool IsLineEnd(char c) { return c == '\n' || c == '\r'; }

// Adds text at the end. A line end begins a new row, "[clr r g b]" sets the
// color of a row.
// FUNCTION: AOA_2_8_0 0x4ED2B0
// ?Printf@CGfxTxtWin@@UAAXPBDZZ
void CGfxTxtWin::Printf(const char* pcFormat, ...) {
  if (strlen(pcFormat) == 1u && m_bEditable) {
    AddChar(*pcFormat);
    return;
  }
  CStr cText(TEXT_BUFFER_LEN, CStr::RAW_BUFFER);
  va_list pArgs;
  va_start(pArgs, pcFormat);
  vsprintf(cText.GetBuffer(), pcFormat, pArgs);
  va_end(pArgs);
  cText.UpdateLength();

  const char* pc = cText.GetBuffer();
  CGfxTextRow* pcRow = m_cTextRowLL.GetLastNode()->m_pcItem;
  char* pcRowText = pcRow->GetText().GetBuffer();
  const int* piCharWidth = GetFont()->m_aiCharWidth;
  for (; *pc; pc++) {
    if (!IsLineEnd(*pc)) {
      if (*pc != '[') {
        pcRowText[m_uCursor] = *pc;
        m_uCursor++;
        pcRowText[m_uCursor] = 0;
        pcRow->m_iWidth += piCharWidth[*pc];
      } else if (memcmp(pc + 1, "clr", sizeof("clr") - 1u) == 0) {
        // "[clr r g b]" sets the color of the row
        const char* pcTag = pc + sizeof("[clr") - 1u;
        while (*pcTag < '0' || *pcTag > '9') pcTag++;
        int iRed = atoi(pcTag);
        while (*pcTag >= '0' && *pcTag <= '9') pcTag++;
        while (*pcTag < '0' || *pcTag > '9') pcTag++;
        int iGreen = atoi(pcTag);
        while (*pcTag >= '0' && *pcTag <= '9') pcTag++;
        while (*pcTag < '0' || *pcTag > '9') pcTag++;
        int iBlue = atoi(pcTag);
        while (*pcTag >= '0' && *pcTag <= '9') pcTag++;
        while (*pcTag < ' ') pcTag++;
        if (*pcTag == ']') pcRow->SetColor(RGB(iRed, iGreen, iBlue));
        pc = pcTag;
      } else {
        pcRowText[m_uCursor] = '[';
        m_uCursor++;
        pcRowText[m_uCursor] = 0;
        pcRow->m_iWidth += piCharWidth[*pc];
      }
    } else
      NewLine();
  }
  m_bDirty = true;
}

// FUNCTION: AOA_2_8_0 0x4ED540
// ?DrawBackground@CGfxTxtWin@@UAE_NXZ
bool CGfxTxtWin::DrawBackground() { return CGfxWinBase::DrawBackground(); }

// FUNCTION: AOA_2_8_0 0x4ED550
// ?DrawContent@CGfxTxtWin@@UAE_NXZ
bool CGfxTxtWin::DrawContent() {
  if (m_bDirty) {
    bool bDone = true;
    SRect rc = m_rcClient;
    if (m_byBackAlpha)
      m_pcSurface->FillRGBA(&rc, m_dwBackColor);
    else if (!m_pcParent)
      m_pcSurface->FillRGBA(&rc, 0u);
    HFONT hFont = GetFont()->GetHandle();
    int iLineHeight = GetFont()->m_iHeight;
    int iX = rc.left + 1;
    int iY = rc.top - 1;
    int iBottom = rc.bottom - iLineHeight + 1;
    unsigned int uWidth = rc.GetWidth() - 1;
    if (iBottom < iY) iBottom = iY;
    const int* piCharWidth = GetFont()->m_aiCharWidth;
    int iRowWidth = 0;
    CRowNode* pcNode = m_pcTopRow ? m_pcTopRow : m_cTextRowLL.GetFirstNode();
    if (m_pcTopRow->m_pcItem->m_cText.IsEmpty() && !m_pcTopRow->m_pcNext)
      iY += m_iRowGap + iLineHeight;
    else {
      HDC hDC = m_pcSurface->GetDC();
#line 513
      AOA_ASSERT(hDC);
      SetBkMode(hDC, TRANSPARENT);
      SelectObject(hDC, hFont);
      if (m_iCharExtra) SetTextCharacterExtra(hDC, m_iCharExtra);
      // the rows from the top one down to the lower edge
      for (; pcNode; pcNode = pcNode->m_pcNext) {
        CGfxTextRow* pcRow = pcNode->m_pcItem;
        const char* pcText = pcRow->m_cText.m_pcStr;
        unsigned long dwColor = (pcRow->m_dwFlags & TEXTROW_HAS_COLOR)
                                    ? pcRow->m_dwColor
                                    : m_dwTextColor;
        if (iY > iBottom) {
          // full: next time one row further down, until the last one is in view
          if (!m_bScrolled && m_bAutoScroll) m_pcTopRow = m_pcTopRow->m_pcNext;
          if (!m_bScrolled && pcNode->m_pcNext) bDone = false;
          break;
        }
        ::SetTextColor(hDC, dwColor & COLOR_RGB_MASK);
        iRowWidth = pcRow->m_iWidth;
        if ((unsigned int)iRowWidth < uWidth) {
          int iIndent;
          if (m_sAlign.cx == WINALIGN_RIGHT)
            iIndent = uWidth - iRowWidth;
          else if (m_sAlign.cx == WINALIGN_CENTER)
            iIndent = (int)(uWidth - iRowWidth) >> 1;
          else
            iIndent = 0;
          TextOut(hDC, iIndent + iX, iY, pcText, strlen(pcText));
        } else {
          const char* pc = pcRow->m_cText.m_pcStr;
          if (m_bShowTail) {
            // as much of the end as fits
            pc += strlen(pcText) - 1u;
            iRowWidth = piCharWidth[*pc];
            unsigned int uMax = uWidth - ROW_TEXT_MARGIN;
            while (pc > pcText && (unsigned int)iRowWidth < uMax)
              iRowWidth += piCharWidth[*--pc];
          }
          TextOut(hDC, iX, iY, pc, strlen(pc));
        }
        iY += m_iRowGap + iLineHeight;
      }
      m_pcSurface->ReleaseDC(hDC);
    }
    if (m_bShowCursor && m_bFocused) {
      // the cursor
      iRowWidth += m_rcClient.left;
      int iCurY = GetFont()->GetSize() - m_iRowGap - iLineHeight + iY;
      if (iRowWidth + 2 <= m_rcClient.right) {
        switch (m_dwCursorStyle) {
          case TXTCURSOR_LINE:
            m_pcSurface->DrawVLineRGBA(iRowWidth + 1, iCurY,
                                       -GetFont()->m_iSize, CURSOR_LINE_COLOR);
            break;
          case TXTCURSOR_ARROW:
            m_pcSurface->DrawPixelRGBA(iRowWidth + 1, iCurY,
                                       CURSOR_ARROW_COLOR);
            iCurY++;
            m_pcSurface->DrawPixelRGBA(iRowWidth + 1, iCurY,
                                       CURSOR_ARROW_COLOR);
            m_pcSurface->DrawPixelRGBA(iRowWidth + 2, iCurY,
                                       CURSOR_ARROW_COLOR);
            m_pcSurface->DrawPixelRGBA(iRowWidth, iCurY, CURSOR_ARROW_COLOR);
            break;
        }
      }
    }
    if (bDone) m_bDirty = false;
  }
  return true;
}

// FUNCTION: AOA_2_8_0 0x4EDAA0
// ?GetLastRowText@CGfxTxtWin@@QAEPAVCStr@@XZ
CStr* CGfxTxtWin::GetLastRowText() {
#line 636
  AOA_ASSERT(m_cTextRowLL.GetLastNode());
  return &m_cTextRowLL.m_pcLastNode->m_pcItem->m_cText;
}

// FUNCTION: AOA_2_8_0 0x4EDAE0
// ?ClearLastRow@CGfxTxtWin@@QAEXXZ
void CGfxTxtWin::ClearLastRow() {
  AOA_ASSERT(m_cTextRowLL.GetLastNode());
  m_cTextRowLL.GetLastNode()->m_pcItem->Clear();
  m_uCursor = 0u;
}

// FUNCTION: AOA_2_8_0 0x4EDB30
// ?SetRow@CGfxTxtWin@@QAEPAVCGfxTextRow@@IPBD@Z
CGfxTextRow* CGfxTxtWin::SetRow(unsigned int uRow, const char* pcText) {
  CGfxTextRow* pcRow;
  if (m_cTextRowLL.GetCount() > uRow) {
    CRowNode* pcNode = m_cTextRowLL.FindNodeByID(uRow);
    pcRow = pcNode ? pcNode->m_pcItem : NULL;
  } else {
    unsigned int uEmptyRowCount = uRow - m_cTextRowLL.GetCount() + 1u;
#line 661
    AOA_ASSERT(uEmptyRowCount < ceMaxChangeRowDiff);
    for (unsigned int i = 0u; i < uEmptyRowCount; i++) {
      ReserveRow(AddRow(++m_dwRowCount, new CGfxTextRow));
    }
    pcRow = m_cTextRowLL.GetLastNode()->m_pcItem;
  }
  if (pcText) {
    pcRow->GetText().Set(pcText);
    pcRow->SetWidth(0);
    const int* piCharWidth = GetFont()->m_aiCharWidth;
    for (const char* pc = pcText; *pc; pc++) pcRow->AddWidth(piCharWidth[*pc]);
    SetCursor(pcRow->GetText().GetLength());
  }
  if (uRow >= m_pcTopRow->GetNodeID()) SetDirty();
  return pcRow;
}

// FUNCTION: AOA_2_8_0 0x4EDCD0
// ?ScrollUp@CGfxTxtWin@@UAEXXZ
void CGfxTxtWin::ScrollUp() {
  if (!m_bScrolled) SetSavedTop(m_pcTopRow);
  CRowNode* pcTop = m_pcTopRow;
  if (pcTop && pcTop->m_pcPrev) {
    m_bScrolled = true;
    m_pcTopRow = pcTop->m_pcPrev;
    m_bDirty = true;
  }
  CGfxWinBase::ScrollUp();
}

// FUNCTION: AOA_2_8_0 0x4EDD10
// ?ScrollDown@CGfxTxtWin@@UAEXXZ
void CGfxTxtWin::ScrollDown() {
  CRowNode* pcTop = m_pcTopRow;
  if (pcTop && pcTop->m_pcNext) {
    if (pcTop->m_pcNext->m_pcNext) {
      m_bScrolled = true;
      m_pcTopRow = pcTop->m_pcNext;
      m_bDirty = true;
    } else
      m_bScrolled = false;
  }
}

// FUNCTION: AOA_2_8_0 0x4EDD50
// ?ScrollToTop@CGfxTxtWin@@UAEXXZ
void CGfxTxtWin::ScrollToTop() {
  if (!m_bScrolled) SetSavedTop(m_pcTopRow);
  if (m_pcTopRow && m_pcTopRow->m_pcPrev) {
    m_bDirty = true;
    m_bScrolled = true;
    m_pcTopRow = m_cTextRowLL.m_pcFirstNode;
  }
}

// FUNCTION: AOA_2_8_0 0x4EDD90
// ?ScrollToEnd@CGfxTxtWin@@UAEXXZ
void CGfxTxtWin::ScrollToEnd() {
  if (m_bScrolled) {
    m_pcTopRow = m_pcSavedTop;
    m_bScrolled = false;
    m_bDirty = true;
  }
}

// FUNCTION: AOA_2_8_0 0x4EDDB0
// ?SetTextColor@CGfxTxtWin@@QAEXABUSGfxColor@@@Z
void CGfxTxtWin::SetTextColor(const SGfxColor& rsColor) {
  m_dwTextColor = (rsColor.m_ucAlpha << ALPHA_SHIFT) |
                  (rsColor.m_ucBlue << RED_SHIFT) |
                  (rsColor.m_ucGreen << GREEN_SHIFT) | rsColor.m_ucRed;
  CGdiFont* pcFont = m_pcFont;
  if (pcFont)
    pcFont->SetColor(rsColor.m_ucRed, rsColor.m_ucGreen, rsColor.m_ucBlue);
}

// FUNCTION: AOA_2_8_0 0x4EDE40
// ?SetNotify@CGfxTxtWin@@QAEXPAVIGfxTxtNotify@@@Z
void CGfxTxtWin::SetNotify(IGfxTxtNotify* pcNotify) {
  if (m_pcNotify != pcNotify) {
#line 768
    AOA_ASSERT(pcNotify);
    AOA_ASSERT(m_pcNotify == NULL);
    m_pcNotify = pcNotify;
  }
}
