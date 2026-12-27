// Push button window (original: D:\dv\aoa\src\GfxCode\GfxWinBtn.cpp,
// 0x4F0970-0x4F1600, vtable 0x59EB28, 42 slots, 0x180 bytes). It draws one of
// four images for its state and tells its listeners about presses and hovers.
#ifndef GFXWINBTN_HPP
#define GFXWINBTN_HPP

#include "GfxWinBase.hpp"
#include "Rect.hpp"
#include "VarArray.hpp"

class CGameWndMgr;

// Told about button events with the button's tag (slots in event order).
// VTABLE: AOA_2_8_0 0x593D04
class IGfxBtnListener {
 public:
  virtual void OnPress(unsigned long dwTag) {}
  virtual void OnRelease(unsigned long dwTag) {}
  virtual void OnEnter(unsigned long dwTag) {}
  virtual void OnLeave(unsigned long dwTag) {}
};

// Draws over the button after its image (at most one per button).
// VTABLE: AOA_2_8_0 0x593CF4
class IGfxBtnDrawNotify {
 public:
  virtual void OnDrawBtnDown(unsigned long dwTag, CGfxWinSurface* pcSurface,
                             SRect* prcClient) {}
  virtual void OnDrawBtnHover(unsigned long dwTag, CGfxWinSurface* pcSurface,
                              SRect* prcClient) {}
  virtual void OnDrawBtnUp(unsigned long dwTag, CGfxWinSurface* pcSurface,
                           SRect* prcClient) {}
  virtual void OnDrawBtnOff(unsigned long dwTag, CGfxWinSurface* pcSurface,
                            SRect* prcClient) {}
};

enum {
  BTN_STATE_DOWN = 0,
  BTN_STATE_UP = 1,
  BTN_STATE_HOVER = 2,
  BTN_STATE_OFF = 3,
  BTN_STATE_NONE = 4
};

// VTABLE: AOA_2_8_0 0x59EB28
class CGfxWinBtn : public CGfxWinBase {
 public:
  CGfxWinBtn();                    // 0x4F0970
  CGfxWinBtn(const CStr& rcText);  // 0x4F0A20

  virtual void Init();                                  // slot 1 0x4F0AF0
  virtual bool DrawBackground();                        // slot 4 0x4F0BC0
  virtual bool DrawContent();                           // slot 5 0x4F0BD0
  virtual CGfxWinBase* MouseHit(CGameWndMgr* pcMouse);  // slot 6 0x4F1040
  virtual void DrawDown();                              // slot 34 0x4F0D20
  virtual void DrawUp();                                // slot 35 0x4F0DA0
  virtual void DrawOff();                               // slot 36 0x4F0EA0
  virtual void DrawHover();                             // slot 37 0x4F0E20
  virtual void OnPress();                               // slot 38 0x4F0F20
  virtual void OnRelease();                             // slot 39 0x4F0F70
  virtual void OnEnter();                               // slot 40 0x4F0FC0
  virtual void OnLeave();                               // slot 41 0x4F1000

  void DrawImage(CGfxWinSurface* pcImage, SRect rcSrc);  // 0x4F0C70
  void Press();                                          // 0x4F1200
  void SetMode(bool bRepeat, bool bToggle) {
    m_bRepeat = bRepeat;
    m_bToggle = bToggle;
  }
  void Release();  // 0x4F1220
  void Toggle() {
    if (m_bDown)
      Release();
    else
      Press();
  }
  void AddListener(IGfxBtnListener* pcListener,
                   IGfxBtnDrawNotify* pcDrawNotify);  // 0x4F1240
  void RemoveListener(IGfxBtnListener* pcListener,
                      IGfxBtnDrawNotify* pcDrawNotify);              // 0x4F13C0
  void SetDownImage(CGfxWinSurface* pcImage, const SRect* prcSrc);   // 0x4F1530
  void SetUpImage(CGfxWinSurface* pcImage, const SRect* prcSrc);     // 0x4F1570
  void SetHoverImage(CGfxWinSurface* pcImage, const SRect* prcSrc);  // 0x4F15B0

  void SetHasHover(bool b) {
    if (m_bHasHover != b) {
      m_bHasHover = b;
      m_bDirty = true;
    }
  }

  void SetAutoRelease(bool b) { m_bAutoRelease = b; }

  unsigned char m_bDown : 1;    // +0x12C bit 0
  unsigned char m_bHover : 1;   //        bit 1
  unsigned char m_bRepeat : 1;  //        bit 2 presses again while held
  // bit 3 goes up by itself after each press, also while the mouse is held
  unsigned char m_bAutoRelease : 1;
  unsigned char m_bToggle : 1;    //        bit 4
  unsigned char m_bHasHover : 1;  //        bit 5 a hover image is set
  unsigned char m_bOff : 1;       //        bit 6 drawn with the "off" image
  unsigned long m_uUnusedB : 25;  // +0x130
  int m_iState;                   // +0x134 BTN_STATE_*
  CVarArray<CGfxWinSurface*> m_cImages;      // +0x138 one per state
  CVarArray<SRect> m_cSrcRects;              // +0x14C
  unsigned long m_dwRepeatAt;                // +0x160
  unsigned long m_dwRepeatDelay;             // +0x164 120 ms by default
  CVarArray<IGfxBtnListener*> m_cListeners;  // +0x168
  IGfxBtnDrawNotify* m_pcDrawNotify;         // +0x17C
};

#endif
