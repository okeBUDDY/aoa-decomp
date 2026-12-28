// 2D drop-down list and edit box (original:
// D:\dv\aoa\src\GfxCode\WinDropList.cpp, 0x513010-0x5141E0; vtables 0x59EF04
// and 0x59EF38).
#ifndef WINDROPLIST_HPP
#define WINDROPLIST_HPP

#include "WinTable.hpp"

class CKeyMgr;

// Edit box listener.
// VTABLE: AOA_2_8_0 0x595784
class IWinTextNotify {
 public:
  virtual void OnEnter(int iId, CStr* pcText) {}
  virtual void OnMouse(SWinRef* pcRef, CGameWndMgr* pcMouse) {}
};

// One-line edit box.
// VTABLE: AOA_2_8_0 0x59EF38
class CWinTextBox : public CGfxWin {
 public:
  CWinTextBox();  // 0x513C20
  // implicit dtor (0x44A6E0)
  virtual bool OnKey(CKeyMgr* pcKeyMgr);           // slot 6 0x513E30
  virtual CGfxWin* OnMouse(CGameWndMgr* pcMouse);  // slot 7 0x5140E0
  virtual void OnCursor(int iPos) {}               // slot 10
  virtual void OnText(CStr* pcText) {}             // slot 11
  virtual void OnEnter() {}                        // slot 12

  void AddListener(IWinTextNotify* pcTextNotify,
                   IWinNotify* pcNotify);  // 0x513CE0
  bool OnChar(unsigned char ucChar);       // 0x513ED0 false if it was not used
  void SetText(const char* pcText);        // 0x514160
  void Clear();                            // 0x5141A0
  void SetReadOnly(bool bOn) { m_bReadOnly = bOn; }

  CStr m_cText;                              // +0x10C
  unsigned int m_uCursor;                    // +0x118
  bool m_bReadOnly;                          // +0x11C
  CVarArray<IWinTextNotify*> m_cTextNotify;  // +0x120
};

// One entry of the drop-down list (0x24 bytes).
struct SWinDropItem {
  SWinDropItem(unsigned int uRow) { m_uRow = uRow; }

  void Init(unsigned long dwData) {
    m_dwData = dwData;
    m_sUnused.left = 0;
    m_sUnused.top = 0;
    m_sUnused.right = 0;
    m_sUnused.bottom = 0;
    m_iUnusedBorder = 4;
    m_iUnusedOne = 1;
  }

  unsigned long m_dwData;    // +0x00 owner's value
  SRect m_sUnused;           // +0x04
  unsigned long m_dwUnused;  // +0x14
  unsigned int m_uRow;       // +0x18 in the table (also the node ID)
  int m_iUnusedBorder;       // +0x1C
  int m_iUnusedOne;          // +0x20
};

// Drop-down list listener.
// VTABLE: AOA_2_8_0 0x59F200
class IWinDropNotify {
 public:
  virtual void OnSelect(int iId, SWinDropItem* pcItem) {}
};

// An edit box with a table below it that opens on a click.
// VTABLE: AOA_2_8_0 0x59EEA4 IWinTextNotify
// VTABLE: AOA_2_8_0 0x59EEAC IWinNotify
// VTABLE: AOA_2_8_0 0x59EEF0 ITableNotify
// VTABLE: AOA_2_8_0 0x59EF04 CGfxWin
class CWinDropList : public CGfxWin,
                     public ITableNotify,
                     public IWinNotify,
                     public IWinTextNotify {
 public:
  CWinDropList();  // 0x513010
  // implicit dtor (0x449FB0)
  virtual void Update();                           // slot 4 0x513430
  virtual CGfxWin* OnMouse(CGameWndMgr* pcMouse);  // slot 7 0x513170
  virtual void SetColor(SWinColor* psColor);       // slot 10 0x513410

  // ITableNotify
  virtual void OnClick(int iId, int iRow, SWinTableCell* pcCell,
                       CGameWndMgr* pcMouse);  // 0x513800
  // IWinNotify
  virtual void OnWinSized(SWinRef* pcRef, SRect* psWindow,
                          SRect* psScreen);                        // 0x5137C0
  virtual void OnWinScreenMoved(SWinRef* pcRef, SRect* psScreen);  // 0x5137E0
  // IWinTextNotify
  virtual void OnMouse(SWinRef* pcRef, CGameWndMgr* pcMouse);  // 0x513840

  void SetParts(CWinTable* pcDropTable, CWinTextBox* pcEditBox);  // 0x5131C0
  void SetShowPicture(bool bOn);                                  // 0x5132E0
#if AOA_VERSION >= AOA_2_9_2
  void SetShowEdit(bool bOn);
#endif
  void SetTextMargins(int iLeft, int iTop, int iRight,
                      int iBottom);              // 0x513300
  void Select(int iRow, SWinTableCell* pcCell);  // 0x513350
  void SetRowHeight(int iHeight);                // 0x513440
  SWinDropItem* AddItem(unsigned long dwData, int iHeight,
                        const char* pcText);  // 0x513480
  void SetItem(unsigned int uRow, unsigned long dwData, const char* pcText,
               SWinColor* psColor);                // 0x513520
  void SetText(const char* pcText);                // 0x5135E0
  void ShowDrop(bool bShow);                       // 0x513620
  void SetDropHeight(int iHeight);                 // 0x513670
  void AddListener(IWinDropNotify* pcDropNotify);  // 0x513690
  void Layout();                                   // 0x5138A0

  bool IsOpen() const {
    return m_pcDropTable ? m_pcDropTable->m_bVisible : false;
  }

  bool m_bUnusedF;      // +0x118
  bool m_bShowPicture;  // +0x119 open below the edit box
  bool m_bShowEdit;     // +0x11A
  bool m_bShowBack;     // +0x11B
  SRect m_sUnused;      // +0x11C
  int m_iDropHeight;    // +0x12C
  CLinkIDList<SWinDropItem, unsigned int> m_cItems;  // +0x130
  CVarArray<IWinDropNotify*> m_cDropNotify;          // +0x140
  CWinTable* m_pcDropTable;  // +0x154 (name from the assert)
  CWinTextBox* m_pcEditBox;  // +0x158 (name from the assert)
  SRect m_sTextMargins;      // +0x15C
};

#endif
