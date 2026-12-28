// The in-game chat window (original:
// D:\dv\aoa\src\AoAClientCode\AoAGfxChatWin.cpp, 0x422490-0x42641F, vtable
// 0x594678). The table's and the edit window's names and psRet, pcWin and
// psItem are the original's.
#ifndef AOAGFXCHATWIN_HPP
#define AOAGFXCHATWIN_HPP

#include "GfxWinBase.hpp"
#include "GroupCommWin.hpp"
#include "LogFile.hpp"
#include "TargetFilter.hpp"

struct SChatMsg;

// Told about every line of chat, sent or received.
class IChatLineNotify {
 public:
  virtual void OnChatLine(SChatLine* psLine, const char* pcText) = 0;
};

// VTABLE: AOA_2_8_0 0x594640 IGfxTableNotify
// VTABLE: AOA_2_8_0 0x59465C IGroupCommNotify
// VTABLE: AOA_2_8_0 0x594664 IGfxTxtNotify
// VTABLE: AOA_2_8_0 0x594668 IGfxBtnDrawNotify
// VTABLE: AOA_2_8_0 0x594678 CGfxWinBase
class CGfxChatWin : public CGfxWinBase,
                    public IGfxBtnDrawNotify,
                    public IGfxTxtNotify,
                    public IGroupCommNotify,
                    public IGfxTableNotify  // 0xB08 bytes
{
 public:
  CGfxChatWin();                              // 0x422570
  virtual ~CGfxChatWin();                     // 0x422C20
  virtual bool SetKeyMgr(CKeyMgr* pcKeyMgr);  // slot 3 0x425540
  virtual bool DrawBackground();              // slot 4 0x4244E0 draws the frame
  virtual bool DrawContent();                 // slot 5 0x4221A0 (folded)
  virtual bool SetSize(int iWidth, int iHeight,
                       bool bForce);                 // slot 15 0x425260
  virtual void Focus();                              // slot 24 0x425910
  virtual void Unfocus(bool bChildOnly);             // slot 25 0x425930
  virtual void ToggleFocus();                        // slot 27 0x422ED0
  virtual void ScrollUp();                           // slot 28 0x425BD0
  virtual void ScrollDown();                         // slot 29 0x425C00
  virtual void ScrollToTop();                        // slot 30 0x425C30
  virtual void ScrollToEnd();                        // slot 31 0x425C60
  virtual void SetGfxEngine(void* pcGfxEngine);      // slot 32 0x424890
  virtual void SetSurface(unsigned long dwSurface);  // slot 33 0x424F20
  virtual void AddChar(char c);  // slot 34 0x425520 types into the edit window
  virtual void Printf(const char* pcFormat, ...);  // slot 35 0x425830
  virtual void SetUnusedOption(bool b);  // slot 36 0x426420 nothing calls it

  // IGfxBtnDrawNotify: the parts of the scroll bar
  virtual void OnDrawBtnDown(unsigned long dwTag, CGfxWinSurface* pcSurface,
                             SRect* prcClient);  // 0x425DC0
  virtual void OnDrawBtnHover(unsigned long dwTag, CGfxWinSurface* pcSurface,
                              SRect* prcClient);  // 0x425ED0
  virtual void OnDrawBtnUp(unsigned long dwTag, CGfxWinSurface* pcSurface,
                           SRect* prcClient);  // 0x426080
  // IGfxTxtNotify
  virtual void OnLine(unsigned long dwTag, CStr* pcText);  // 0x424040
  // IGroupCommNotify
  virtual void OnSend(CTargetFilter* pcTarget, CStr* pcText);   // 0x423CC0
  virtual void OnFocus(CPrivateChatWin* pcWin, bool bFocused);  // 0x423EF0
  // IGfxTableNotify
  virtual void OnClick(unsigned long dwTag, int iColumn, int iRow,
                       CGameWndMgr* pcMouse);  // 0x424220

  void AddListener(IChatLineNotify* pcListener);  // 0x422DA0
  // the private chat window for pcTarget or called pcName, or a new one
  CPrivateChatWin* OpenPrivate(const char* pcName, bool bShowList,
                               CTargetFilter* pcTarget);  // 0x422F10
  // the shown (or hidden) chat window that fits pcTarget best
  CPrivateChatWin* FindBest(CTargetFilter* pcTarget,
                            bool bVisible);                         // 0x423240
  void SendText(SChatMsg* psMsg, const char* pcText);               // 0x423390
  void Receive(DWORD dwFrom, SChatMsg* psMsg, const char* pcText);  // 0x423620
  // fills in the names and the color of a line
  void FillLine(SChatLine* psRet, SChatMsg* psMsg, const char* pcText,
                bool bSent);                            // 0x423820
  void AddLine(SChatLine* psLine, const char* pcText);  // 0x423F30
  void ToggleLast();                                    // 0x425950
  void ReplyToLast();                                   // 0x4259D0
  void SetScrollLock(
      bool bOn);            // 0x425C90 keeps the window focused after a line
  void ToggleScrollLock();  // 0x425D20

  void KeepFocus(bool bKeep) {
    m_bKeepFocus = bKeep;
    if (m_bFocused && !bKeep) Unfocus(true);
    if (!m_bFocused && bKeep) Focus();
  }

  CVarArray<CGfxTxtWin*> m_cEdits;          // +0x13C one, "Commands"
  CVarArray<CDxSurface*> m_cImages;         // +0x150 the two pictures
  CGfxWinTable m_cTable;                    // +0x164 "Incoming Message Table"
  CVarArray<CPrivateChatWin*> m_cPrivates;  // +0x97C
  CStr m_cLastWin;     // +0x990 the private window that had the focus last
  CStr m_cLastSender;  // +0x99C who wrote last
  CVarArray<IChatLineNotify*> m_cListeners;  // +0x9A8
  CLogFile m_cLog;                           // +0x9BC
  int m_iLines;                              // +0x9E0
  // Nothing reads the ones called Unused; most are just set when it is made.
  DWORD m_dwUnused;    // +0x9E4
  int m_iUnused;       // +0x9E8
  int m_iFixedWidth;   // +0x9EC of the columns before the message
  bool m_bUnusedA;     // +0x9F0
  bool m_bUnusedB;     // +0x9F1
  bool m_bUnusedC;     // +0x9F2
  bool m_bScrollLock;  // +0x9F3 the key is on: a typed line keeps the focus
  // parts of the picture
  SRect m_rcTopLeft;               // +0x9F4
  SRect m_rcTopRight;              // +0xA04
  SRect m_rcBottomLeft;            // +0xA14
  SRect m_rcBottomRight;           // +0xA24
  SGfxPackedColor m_sGroundColor;  // +0xA34
  // and of the window
  SRect m_rcGround;  // +0xA3C
  SRect m_rcTop;     // +0xA4C
  SRect m_rcBottom;  // +0xA5C
  SRect m_rcRight;   // +0xA6C
  SRect m_rcSlider;  // +0xA7C
  SRect m_rcTable;   // +0xA8C
  SRect m_rcEdit;    // +0xA9C
  BYTE m_abPadding[0x2C];
  bool m_bUnusedOption;  // +0xAD8
  bool m_bKeepFocus;     // +0xAD9 only set
  // the window opens and closes in steps
  int m_iFirstStep;    // +0xADC
  int m_iLastStep;     // +0xAE0
  DWORD m_dwStepTime;  // +0xAE4 ms
  // the scroll bar's colors
  SGfxPackedColor m_sBarColor;  // +0xAE8
  SGfxPackedColor m_sBarDark;   // +0xAF0
  SGfxPackedColor m_sBarLight;  // +0xAF8
  SGfxPackedColor m_sBarEdge;   // +0xB00
};

#endif
