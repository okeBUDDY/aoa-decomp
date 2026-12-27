// Scrolling text window (original: D:\dv\aoa\src\GfxCode\GfxTxtWin.cpp,
// 0x4EC5F0-0x4EE1C0, vtable 0x59EA04, 37 slots, 0x174 bytes). It keeps a list
// of text rows ("m_cTextRowLL"), each keyed by a running row number, and can
// take typed text when editable.
#ifndef GFXTXTWIN_HPP
#define GFXTXTWIN_HPP

#include "GfxWinBase.hpp"

#define ROW_TEXT_LEN 0x400u
#define TEXTROW_HAS_COLOR 1u  // in m_dwFlags of a row: m_dwColor is set

// One line of text (0x24 bytes).
// VTABLE: AOA_2_8_0 0x59E9F8
class CGfxTextRow {
 public:
  CGfxTextRow();
  virtual ~CGfxTextRow();  // slot 0 0x4EC5F0 deleting, 0x4EC610
  virtual void Free();     // slot 1 0x4EC690
  virtual void Clear();    // slot 2 0x4EC6C0

  CStr& GetText() { return m_cText; }
  void SetWidth(int iWidth) { m_iWidth = iWidth; }
  void AddWidth(int iWidth) { m_iWidth += iWidth; }
  void SetColor(unsigned long dwColor) {
    m_dwColor = dwColor;
    SetBit(m_dwFlags, TEXTROW_HAS_COLOR);
  }
  static void SetBit(unsigned long& rdwFlags, unsigned long dwBit) {
    rdwFlags |= dwBit;
  }

  unsigned long m_dwFlags;       // +0x04 TEXTROW_HAS_COLOR
  int m_iWidth;                  // +0x08 in pixels
  CStr m_cText;                  // +0x0C
  unsigned long m_dwColor;       // +0x18 RGB from a "[clr r g b]" tag
  unsigned long m_adwUnused[2];  // +0x1C
};

// Told when a row is finished (Return in an editable window).
// VTABLE: AOA_2_8_0 0x594714
class IGfxTxtNotify {
 public:
  virtual void OnLine(unsigned long dwTag, CStr* pcText) {}
};

// SetCursorStyle
#define TXTCURSOR_LINE 0u   // a white line
#define TXTCURSOR_ARROW 1u  // a small red arrow under the text

// VTABLE: AOA_2_8_0 0x59EA04
class CGfxTxtWin : public CGfxWinBase {
 public:
  typedef CPtrDNode<CGfxTextRow> CRowNode;

  CGfxTxtWin();                    // 0x4EC6E0
  CGfxTxtWin(const CStr& rcText);  // 0x4EC860
  virtual ~CGfxTxtWin();           // 0x4EC9E0

  virtual void Init();                        // slot 1 0x4ECB40
  virtual bool SetKeyMgr(CKeyMgr* pcKeyMgr);  // slot 3 0x4ECD80
  virtual bool DrawBackground();              // slot 4 0x4ED540
  virtual bool DrawContent();                 // slot 5 0x4ED550
  virtual void ScrollUp();     // slot 28 0x4EDCD0 scroll up a row
  virtual void ScrollDown();   // slot 29 0x4EDD10 scroll down a row
  virtual void ScrollToTop();  // slot 30 0x4EDD50 scroll to the top
  virtual void ScrollToEnd();  // slot 31 0x4EDD90 back to the saved row
  virtual void SetSurface(
      unsigned long dwSurface);  // slot 33 0x4ECAE0 remeasures every row
  virtual void Printf(const char* pcFormat, ...);  // slot 34 0x4ED2B0
  virtual bool AddChar(char c);                    // slot 35 0x4ECE90
  virtual void NewLine();                          // slot 36 0x4ECFE0

  void Clear();            // 0x4ECBD0
  CStr* GetLastRowText();  // 0x4EDAA0
  CRowNode* AddRow(const unsigned long& dwID, CGfxTextRow* p) {
    return m_cTextRowLL.Add(p, dwID, true);
  }
  void ClearLastRow();                                         // 0x4EDAE0
  CGfxTextRow* SetRow(unsigned int uRow, const char* pcText);  // 0x4EDB30
  void SetTextColor(const SGfxColor& rsColor);                 // 0x4EDDB0
  void SetTopRow(CRowNode* pcNode) { m_pcTopRow = pcNode; }
  void SetCursor(unsigned int uCursor) { m_uCursor = uCursor; }
  void SetDirty() { m_bDirty = true; }
  static void ReserveRow(CRowNode* pcNode) {
    pcNode->m_pcItem->GetText().Reserve(ROW_TEXT_LEN);
  }
  void SetSavedTop(CRowNode* pcNode) { m_pcSavedTop = pcNode; }
  void SetEditable(bool b) { m_bEditable = b; }
  void SetFollowLast(bool b) { m_bFollowLast = b; }
  void SetRowGap(int iValue) { m_iRowGap = iValue; }
  void SetAutoScroll(bool b) { m_bAutoScroll = b; }
  void SetShowCursor(bool b) { m_bShowCursor = b; }
  void SetShowTail(bool b) { m_bShowTail = b; }
  void SetCursorStyle(unsigned long dwValue) {
    m_dwCursorStyle = dwValue;
    m_bDirty = true;
  }
  void SetNotify(IGfxTxtNotify* pcNotify);  // 0x4EDE40

  unsigned char m_bShowCursor : 1;  // +0x12C bit 0
  unsigned char m_bAutoScroll : 1;  //        bit 1 rows move up when full
  unsigned char m_bShowTail : 1;    //        bit 2 the end of long rows
  unsigned long m_uUnusedB : 29;    // +0x130 only ever copied
  bool m_bFollowLast;               // +0x134 keep the last row in view
  unsigned long m_dwCursorStyle;    // +0x138 TXTCURSOR_..
  unsigned long m_dwUnused;         // +0x13C
  unsigned int m_uMaxRows;          // +0x140 100 by default
  int m_iCharExtra;                 // +0x144 SetTextCharacterExtra
  unsigned long m_dwTextColor;      // +0x148
  int m_iRowGap;                    // +0x14C
  unsigned int m_uCursor;           // +0x150 column in the last row
  unsigned long m_dwRowCount;       // +0x154 ID of the last row
  CPtrDataList<CGfxTextRow> m_cTextRowLL;  // +0x158
  CRowNode* m_pcTopRow;                    // +0x168 first row drawn
  CRowNode* m_pcSavedTop;                  // +0x16C
  IGfxTxtNotify* m_pcNotify;               // +0x170
};

#endif
