// The in-game chat windows with one player or a group (original:
// D:\dv\aoa\src\AoAClientCode\GroupCommWin.cpp, 0x426430-0x4284D0, vtable
// 0x594748). m_pcImgFrame, "Squad Table" and "GroupCommEditWin" are the
// original's names, the others are placeholders.
#ifndef GROUPCOMMWIN_HPP
#define GROUPCOMMWIN_HPP

#include "DxSurface.hpp"
#include "GdiFont.hpp"
#include "GfxColor.hpp"
#include "GfxTxtWin.hpp"
#include "GfxWinBtn.hpp"
#include "GfxWinTable.hpp"
#include "TargetFilter.hpp"
#include "VarArray.hpp"

class CPrivateChatWin;

// Told what a chat window's user does.
// VTABLE: AOA_2_8_0 0x59470C
class IGroupCommNotify {
 public:
  virtual void OnSend(CTargetFilter* pcTarget, CStr* pcText) {}
  virtual void OnFocus(CPrivateChatWin* pcWin, bool bFocused) {}
};

// One line of chat with its sender (0x24 bytes).
struct SChatLine {
  SChatLine() {
    m_dwDisp = 0;
    m_dwFrom = 0;
  }

  CStr m_cName;        // +0x00
  CStr m_cDisp;        // +0x0C the letter of a disposition, or a team
  SGfxColor m_sColor;  // +0x18
  DWORD m_dwDisp;      // +0x1C its disposition, 0 without one
  DWORD m_dwFrom;      // +0x20 the sender's net ID, 0 for the game's own lines
};

// What opened a private window (CPrivateChatWin::m_iOpenedBy)
#define CHATOPEN_OTHER 0
#define CHATOPEN_CLICK 1  // a click on a name or disposition in the chat
#define CHATOPEN_REPLY 2  // CGfxChatWin::ReplyToLast

// VTABLE: AOA_2_8_0 0x594718 IGfxTxtNotify
// VTABLE: AOA_2_8_0 0x59471C IGfxTableNotify
// VTABLE: AOA_2_8_0 0x594738 IGfxBtnListener
// VTABLE: AOA_2_8_0 0x594748 CGfxWinBase
class CPrivateChatWin : public CGfxWinBase,
                        public IGfxBtnListener,
                        public IGfxTableNotify,
                        public IGfxTxtNotify  // 0x1034 bytes
{
 public:
  // the table's columns
  enum { ceName, ceDisposition, ceType, ceMessage };
  enum { ceBtnSend, ceBtnList, ceBtnClose, ceNumBtns };
  // which cells of a row open a window of their own when double-clicked
  enum { ceRowType = 4, ceRowName = 8 };

  SGfxTableCol* AddCol(const CStr& rcName, int iChars) {
    int iWidth = GetFont()->m_iWidth;
    return m_cTable.AddColumn(rcName, iWidth * iChars);
  }
  CPrivateChatWin();                          // 0x426430
  virtual ~CPrivateChatWin();                 // 0x426A10
  virtual void SetText(const char* pcText);   // slot 2 0x426B40
  virtual bool SetKeyMgr(CKeyMgr* pcKeyMgr);  // slot 3 0x426EB0
  virtual bool DrawBackground();              // slot 4 0x427A60 draws the frame
  virtual bool SetSize(int iWidth, int iHeight,
                       bool bRedraw);                // slot 15 0x427780
  virtual void Focus();                              // slot 24 0x427A30
  virtual void Unfocus(bool bChildOnly);             // slot 25 0x427090
  virtual void ScrollUp();                           // slot 28 0x427970
  virtual void ScrollDown();                         // slot 29 0x4279A0
  virtual void ScrollToTop();                        // slot 30 0x4279D0
  virtual void ScrollToEnd();                        // slot 31 0x427A00
  virtual void SetGfxEngine(void* pcGfxEngine);      // slot 32 0x4271B0
  virtual void SetSurface(unsigned long dwSurface);  // slot 33 0x4270D0

  // IGfxBtnListener
  virtual void OnPress(unsigned long dwTag);    // 0x428120
  virtual void OnRelease(unsigned long dwTag);  // 0x428190
  // IGfxTableNotify
  virtual void OnClick(unsigned long dwTag, int iColumn, int iRow,
                       CGameWndMgr* pcMouse);  // 0x4281F0
  // IGfxTxtNotify
  virtual void OnLine(unsigned long dwTag, CStr* pcText);  // 0x426FE0

  bool IsListShown();                                   // 0x426DD0
  void ShowList(bool bShow);                            // 0x426DE0
  void SetSending(bool bSend);                          // 0x426E20
  void SetNotify(IGroupCommNotify* pcNotify);           // 0x426E50
  void Clear();                                         // 0x426E60
  void AddLine(SChatLine* psLine, const char* pcText);  // 0x426F10
  void SetKeepFocus(bool bKeep);                        // 0x427070
  void UpdateMinSize();                                 // 0x4276A0

  // how much longer the title is than the room the picture has for it
  int GetTitleExtra() {
    int iExtra = m_rcTitle.right - m_iTitleWidth - m_rcTitle.left + 1;
    return iExtra;
  }

  CGfxWinTable m_cTable;  // +0x138 "Squad Table"
  CGfxTxtWin m_cEdit;     // +0x950 "GroupCommEditWin"
  void Place(class CGameWndMgr* pcMouse);
  int m_iOpenedBy;                // +0xAC4 CHATOPEN_..
  CVarArray<CGfxWinBtn> m_cBtns;  // +0xAC8
  CTargetFilter m_cTarget;        // +0xADC whom the lines go to
  IGroupCommNotify* m_pcNotify;   // +0xB3C
  int m_iColsWidth;  // +0xB40 width of the columns before the message
  // parts of the picture
  SRect m_rcTopLeft;      // +0xB44
  SRect m_rcTopRight;     // +0xB54
  SRect m_rcBottomLeft;   // +0xB64
  SRect m_rcBottomRight;  // +0xB74
  SRect m_rcGround;       // +0xB84
  SRect m_rcTable;        // +0xB94
  SRect m_rcTitle;        // +0xBA4
  SRect m_rcBar;          // +0xBB4 the scroll bar's frame in the picture
  SRect m_rcBarPlace;     // +0xBC4 and in the window
  SRect m_rcSlider;       // +0xBD4
  int m_iTitleWidth;      // +0xBE4 width of the title in the picture
  CGdiFont m_cTitleFont;  // +0xBE8
  SGfxPackedColor m_sGroundColor;  // +0x1024
  bool m_bReady;                   // +0x102C SetGfxEngine is done
  bool m_bKeepFocus;  // +0x102D a typed line leaves the focus where it is
  CDxSurface* m_pcImgFrame;  // +0x1030
};

#endif
