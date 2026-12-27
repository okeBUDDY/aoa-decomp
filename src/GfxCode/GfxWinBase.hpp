// GfxCode window base class (original: D:\dv\aoa\src\GfxCode\GfxWinBase.cpp,
// functions around 0x4EE1D0-0x4EFB00, vtable 0x59EAA0, 34 slots). Every derived
// window's destructor calls ~CGfxWinBase (96 call sites). Its manager lives in
// GfxWinMgr.cpp. This is a different class from GfxWin.hpp's CGfxWin
// (WinBase.cpp, around 0x511100).
#ifndef GFXWINBASE_HPP
#define GFXWINBASE_HPP

// The rows and columns of pixels in the picture of a game window's frame that
// are drawn on between its corners. The rest of the picture is empty.
#define FRAME_TOP_FIRST 2
#define FRAME_TOP_END 7
#define FRAME_LEFT_FIRST 11
#define FRAME_LEFT_END 16
#define FRAME_RIGHT_WIDTH 9
// The dark blue behind the lists of players and squads
#define GROUND_RED 0x18u
#define GROUND_GREEN 0x1Bu
#define GROUND_BLUE 0x26u

#include <string.h>
#include "DxSurface.hpp"
#include "PtrDList.hpp"
#include "Rect.hpp"
#include "Str.hpp"

// iHorz of CGfxWinBase::SetAlign
#define WINALIGN_LEFT 0
#define WINALIGN_RIGHT 1
#define WINALIGN_CENTER 2

class CGdiFont;
class CGfxWinBase;
class CKeyMgr;
class CGameWndMgr;

// A window's drawing surface. The object itself is a plain CDxSurface, but nine
// functions (DrawImage 0x4F0C70's callers, 0x42B9C0, 0x42DBE0, 0x42FA60 ...)
// only match when the member's pointer is converted at each use.
class CGfxWinSurface : public CDxSurface {};

struct SGfxColor;  // AoA_Gfx.hpp

// Window list in GfxWinMgr.cpp (ctor 0x4F1610, 0x24 bytes).
// Each window is in at most one list (CGfxWinBase::m_pcWinMgr).
// VTABLE: AOA_2_8_0 0x59EBD0
class CGfxWinMgr {
 public:
  CGfxWinMgr();                                    // 0x4F1610
  void Add(CGfxWinBase* pcGfxWin, bool bOwnsWin);  // 0x4F18C0
  void Update(bool bChildDirty);                   // 0x4F1B20
  virtual ~CGfxWinMgr();                    // 0x4F1660 (0x4F1640 deleting)
  virtual void Draw(unsigned long dwDest);  // slot 1 0x4F1AA0
  virtual bool SetKeyMgr(
      CKeyMgr* pcKeyMgr);  // slot 2 0x4F1810 (to the focused window)
  virtual void SetGfxEngine(void* pcGfxEngine);  // slot 3 0x4F1860

  void Remove(CGfxWinBase* pcGfxWin);               // 0x4F19A0
  void SetSurface(unsigned long pcSurface);         // 0x4F1A50
  CGfxWinBase* Find(const char* pcText);            // 0x4F1B60
  CGfxWinBase* Find(const CStr& rcName);            // inline in GfxWinMgr.cpp
  CGfxWinBase* MouseHit(CGameWndMgr* pcMouseHdlr);  // 0x4F1BE0
  void BringToFront(CGfxWinBase* pcWin);            // 0x4F1C40
  void SendToBack(CGfxWinBase* pcWin);              // 0x4F1DC0
  void SaveState();                                 // 0x4F1F40
  void HideAll();                                   // 0x4F1F60
  void RestoreState();                              // 0x4F1F80
  void RemoveAll();                                 // 0x4F1FB0
  void Write(CDataStream& rcStream);                // 0x4F2060
  bool Read(CDataStream& rcStream);                 // 0x4F2320

  CPtrDataList<CGfxWinBase> m_cWins;  // +0x04
  void* m_pcGfxEngine;                // +0x14
  unsigned long m_dwUnusedA;          // +0x18
  unsigned long m_dwUnusedB;          // +0x1C
  CGfxWinBase* m_pcFocus;             // +0x20 focused window
};

// The border: its four insets, then how it is drawn (0x1C bytes). Zeroed, then
// enabled by the window constructor.
struct SGfxWinBorder : public RECT {
  SGfxWinBorder() {
    memset(this, 0, sizeof(*this));
    m_bOn = true;
  }
  unsigned long m_dwColor;  // ARGB
  unsigned long m_dwStyle;  // drawn when 0
  bool m_bOn;
};

// Where a window was and whether it showed (SaveState).
struct SGfxWinState {
  SRect m_rcWin;    // +0x00
  SRect m_rcHit;    // +0x10
  bool m_bVisible;  // +0x20
};

// VTABLE: AOA_2_8_0 0x59EAA0
class CGfxWinBase {
 public:
  CGfxWinBase();                    // 0x4EE1D0
  CGfxWinBase(const CStr& rcText);  // 0x4EE300
  virtual ~CGfxWinBase();           // slot 0 (0x4EE2E0 deleting)
  virtual void Init();              // slot 1 0x4EE530
  virtual void SetText(const char* pcText) {
    m_cText.Set(pcText);
  }  // slot 2 0x40E560
  virtual bool SetKeyMgr(CKeyMgr* pcKeyMgr);  // slot 3 0x4EE790
  virtual bool DrawBackground();              // slot 4 0x4EE870
  // draws what the window shows when m_bDirty; Update draws the children then
  virtual bool DrawContent();  // slot 5 0x432230 (folded)
  virtual CGfxWinBase* MouseHit(CGameWndMgr* pcMouse);        // slot 6 0x4EEA40
  virtual void Invalidate() { m_bDirty = m_bRedraw = true; }  // slot 7 0x40E570
  // the window's place and settings for the layout file
  virtual void Write(class CDataStream& rcStream);  // slot 8 0x4F0400
  virtual bool Read(class CDataStream& rcStream);   // slot 9 0x4F06D0
  virtual void SetUnusedState(bool b) {
    m_bUnusedState = b;
  }  // slot 10 0x40E580
  virtual void SetUnusedState2(bool b) {
    m_bUnusedState2 = b;
  }  // slot 11 0x40E590
  virtual void SetCapsLock(bool b) { m_bCapsLock = b; }  // slot 12 0x40E5A0
  // SetWinPos takes a place in the parent (on the screen without one), MoveBy
  // a distance. bForce: also a window that can't be dragged or resized, and
  // the listener isn't told
  virtual void SetWinPos(int iX, int iY, bool bForce);  // slot 13 0x4EF1E0
  virtual bool MoveBy(int iX, int iY, bool bForce);     // slot 14 0x4EF220
  virtual bool SetSize(
      int iWidth, int iHeight,
      bool bForce);  // slot 15 0x4EF400 false if the window can't be resized
  virtual void SetRect(const SRect* prc);  // slot 16 0x4EF1A0
  virtual void OnChildMoved(CGfxWinBase* pcChild, int,
                            int);  // slot 17 0x53B940 (folded)
  virtual void OnChildFocus(CGfxWinBase* pcChild, bool bFocused) {
  }  // slot 18 0x44E7E0
  virtual void OnChildPressed(CGfxWinBase* pcChild) {}  // slot 19 0x44E7F0
  virtual void OnChildHidden(CGfxWinBase* pcChild) {
    m_bDirty = true;
  }  // slot 20 0x40E5B0
  virtual void Hide();  // slot 21 0x4EF810
  virtual void SetVisible(bool bShow) {
    if (bShow)
      Show();
    else
      Hide();
  }  // slot 22 0x40E5C0
  virtual void Show();                    // slot 23 0x4EF860
  virtual void Focus();                   // slot 24 0x4EF880
  virtual void Unfocus(bool bChildOnly);  // slot 25 0x4EF910
  virtual void ToggleVisible();           // slot 26 0x4EF9A0
  virtual void ToggleFocus();             // slot 27 0x4EF9B0
  virtual void ScrollUp();  // slot 28 0x4EF9D0 (forwarded to the focused child)
  virtual void ScrollDown();                         // slot 29 0x4EF9F0
  virtual void ScrollToTop();                        // slot 30 0x4EFA10
  virtual void ScrollToEnd();                        // slot 31 0x4EFA30
  virtual void SetGfxEngine(void* pcGfxEngine);      // slot 32 0x4EFA90
  virtual void SetSurface(unsigned long dwSurface);  // slot 33 0x4EE500

  void AddChild(CGfxWinBase* pcGfxWin, bool bOwnsWin);      // 0x4EE6A0
  void Draw(unsigned long dwDest);                          // 0x4EE730
  void Update(bool bUnused);                                // 0x4EE7D0
  void CreateSurface();                                     // 0x4EFB50
  void UpdatePos();                                         // 0x4EFD90
  void SetFont(const CStr& rcName, int iSize, int iWidth);  // 0x4EEC10
  CGdiFont* GetFont();    // 0x4EECE0 (from the parent if unset)
  void ClearBackColor();  // 0x4EF0B0
  void SetBackColor(const SGfxColor& rsColor);  // 0x4EF0E0
  void SetBorder(int iX, int iY,
                 const SGfxColor* psColor);  // 0x4EEE20 NULL keeps the color
  void SetBorder(int iLeft, int iTop, int iRight, int iBottom,
                 const SGfxColor* psColor);  // 0x4EEF60
  void SetMinSize(int iWidth, int iHeight);  // 0x4EF130
  void SetPadding(int iX, int iY);           // 0x4EF610
  void SetAlign(int iHorz, int iVert);       // 0x4EF720
  bool HitTest(int iX, int iY);              // 0x4EF740
  void SetTimed(bool bTimed, int iTimeout);  // 0x4EF790
  void SaveState();                          // 0x4EF7B0
  void BringToFront();                       // 0x4EFA50
  void SendToBack();                         // 0x4EFA70
  // the drawing area: the frame minus the border and the padding
  void CalcClientRect();                // 0x4F02B0
  void ClearChildren();                 // 0x4F0390
  void SetLimitsX(int iMin, int iMax);  // 0x4F03A0
  void SetLimitsY(int iMin, int iMax);  // 0x4F03C0
  void SetOffset(int iX, int iY);       // 0x4F03E0
  unsigned long GetTag() const { return m_dwTag; }
  const CStr& GetText() const { return m_cText; }
  CStr& GetName() {
    return m_cText;
  }  // (original name) the text names the window in the layout file
  int GetWidth() const { return m_rcWin.GetWidth(); }
  int GetHeight() const { return m_rcWin.GetHeight(); }
  // whether a point is in the window while it shows
  bool IsHit(int iX, int iY) const {
    return m_bVisible && m_rcHit.Contains(iX, iY);
  }
  bool IsVisible() const { return m_bVisible; }
  void SetTag(unsigned long dwTag) { m_dwTag = dwTag; }
  void SetSizable(bool bX, bool bY) {
    m_bSizeX = bX;
    m_bSizeY = bY;
  }
  void SetKeepIn(bool bX, bool bY) {
    m_bKeepInX = bX;
    m_bKeepInY = bY;
  }
  void SetCanFocus(bool b) { m_bCanFocus = b; }
  void SetRedrawOnFocus(bool b) { m_bRedrawOnFocus = b; }
  void SetDrag(bool bX, bool bY) {
    m_bDragX = bX;
    m_bDragY = bY;
  }
  void SetTakesMouse(bool b) { m_bTakesMouse = b; }
  void SetUnusedFlag(bool b) { m_bUnusedFlag = b; }
  void SetListener(CGfxWinBase* pcListener) { m_pcListener = pcListener; }
  void SetLimited(bool bX, bool bY) {
    m_bLimitX = bX;
    m_bLimitY = bY;
  }

  unsigned char m_bVisible : 1;  // +0x04 bit 0
  unsigned char m_bFocused : 1;  //       bit 1
  unsigned char m_bScrolled
      : 1;  //       bit 2 text window scrolled back (GfxTxtWin)
  unsigned char m_bKeepInX : 1;     //       bit 3
  unsigned char m_bKeepInY : 1;     //       bit 4
  unsigned char m_bUnused : 1;      //       bit 5
  unsigned char m_bUnusedFlag : 1;  //       bit 6
  unsigned char m_bCanFocus : 1;    //       bit 7
  unsigned char m_bDragX : 1;  // +0x05 bit 0 drags horizontally (slider thumb)
  unsigned char m_bDragY : 1;  //       bit 1 drags vertically
  unsigned char m_bSizeX : 1;  //       bit 2
  unsigned char m_bSizeY : 1;  //       bit 3
  unsigned char m_bRedrawOnFocus : 1;  //    bit 4
  unsigned char m_bEditable : 1;    //       bit 5 takes typed text (GfxTxtWin)
  unsigned char m_bFitting : 1;     //       bit 6
  unsigned char m_bTimed : 1;       //       bit 7
  unsigned char m_bLimitX : 1;      // +0x06 bit 0 X limits set (SetLimitsX)
  unsigned char m_bLimitY : 1;      //       bit 1 Y limits set
  unsigned char m_bChildDirty : 1;  //       bit 2 children need redrawing
  unsigned char m_bTakesMouse : 1;  //       bit 3
  unsigned long m_uUnused : 12;     // +0x08
  SGfxWinState m_sSaved;            // +0x0C (SaveState)
  bool m_bUnusedState;  // +0x30 this and the next go off when the window hides;
                        // never read
  bool m_bUnusedState2;         // +0x31
  bool m_bCapsLock;             // +0x32
  bool m_bPosDirty;             // +0x33
  bool m_bDirty;                // +0x34
  bool m_bRedraw;               // +0x35
  CStr m_cText;                 // +0x38
  unsigned long m_dwShownAt;    // +0x44
  unsigned long m_dwTimeout;    // +0x48 2000 ms by default
  unsigned long m_dwFocusAt;    // +0x4C
  unsigned long m_dwBlurAt;     // +0x50
  SRect m_rcLimits;             // +0x54 (SetLimitsX, SetLimitsY)
  int m_iOffX;                  // +0x64 (SetOffset)
  int m_iOffY;                  // +0x68
  SIZE m_sMinSize;              // +0x6C
  SIZE m_sScreen;               // +0x74 display size (SetGfxEngine)
  SIZE m_sAlign;                // +0x7C cx: WINALIGN_.. (GfxTxtWin)
  SGfxWinBorder m_sBorder;      // +0x84
  unsigned long m_dwBackColor;  // +0xA0 ARGB
  unsigned char m_byBackAlpha;  // +0xA4 0 = no back color
  CGdiFont* m_pcFont;           // +0xA8
  SRect m_rcPad;                // +0xAC inner padding
  SRect m_rcWin;                // +0xBC
  SRect& GetClientRect() { return m_rcClient; }
  SRect m_rcClient;             // +0xCC frame minus border and padding
  void* m_pcGfxEngine;          // +0xDC the CDx7Api (SetGfxEngine)
  CGfxWinSurface* m_pcSurface;  // +0xE0 owned unless the window has a parent
  unsigned long m_dwUnusedInherited;  // +0xE4
  SRect m_rcFrame;                    // +0xE8
  SRect m_rcHit;                      // +0xF8
  SRect m_rcSrc;                      // +0x108 source rect on the surface
  CGfxWinMgr* m_pcChildMgr;           // +0x118 owned
  CGfxWinMgr* m_pcWinMgr;             // +0x11C the list this window is in
  CGfxWinBase* m_pcParent;            // +0x120
  CGfxWinBase* m_pcListener;          // +0x124
  unsigned long m_dwTag;              // +0x128 ('S' << 24) | low bits of this
};

#endif
