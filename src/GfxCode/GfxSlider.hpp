// Scroll bar / slider window (original: D:\dv\aoa\src\GfxCode\GfxSlider.cpp,
// 0x4EAE60-0x4EC5C0, vtable 0x59E970, 34 slots, 0x61C bytes). Two arrow
// buttons and a thumb button sit on a track; the value runs from m_iMin to
// m_iMax and the owner hears about changes through IGfxSliderNotify.
#ifndef GFXSLIDER_HPP
#define GFXSLIDER_HPP

#include "DxSurface.hpp"
#include "GfxWinBtn.hpp"

// Told when the slider value changes (with the thumb's tag).
// VTABLE: AOA_2_8_0 0x593CD4
class IGfxSliderNotify {
 public:
  virtual void OnChange(unsigned long dwTag, int iPos) {}
};

// VTABLE: AOA_2_8_0 0x59E950 IGfxBtnDrawNotify
// VTABLE: AOA_2_8_0 0x59E960 IGfxBtnListener
// VTABLE: AOA_2_8_0 0x59E970 CGfxWinBase
class CGfxSlider : public CGfxWinBase,
                   public IGfxBtnListener,
                   public IGfxBtnDrawNotify {
 public:
  CGfxSlider();           // 0x4EAE60
  virtual ~CGfxSlider();  // 0x4EB0D0

  virtual bool DrawBackground();  // slot 4 0x4F0BC0 (folded)
  virtual bool ClearDirty();      // slot 5 0x4EBC00
  virtual bool SetSize(int iWidth, int iHeight,
                       bool bRedraw);  // slot 15 0x4EB330
  virtual void OnChildMoved(CGfxWinBase* pcChild, int,
                            int);  // slot 17 0x4EB940
  virtual void SetSurface(
      unsigned long dwSurface);  // slot 33 0x4EB960 repacks the colours

  // IGfxBtnListener
  virtual void OnPress(unsigned long dwTag);  // 0x4EBFE0 arrows step the value
  virtual void OnRelease(unsigned long dwTag) {}
  virtual void OnEnter(unsigned long dwTag) {}
  virtual void OnLeave(unsigned long dwTag) {}
  // IGfxBtnDrawNotify
  virtual void OnDrawBtnDown(unsigned long dwTag, CGfxWinSurface* pcSurface,
                             SRect* prcClient);  // 0x4EC030
  virtual void OnDrawBtnHover(unsigned long dwTag, CGfxWinSurface* pcSurface,
                              SRect* prcClient);  // 0x4EC1E0
  virtual void OnDrawBtnUp(unsigned long dwTag, CGfxWinSurface* pcSurface,
                           SRect* prcClient);  // 0x4EC390
  virtual void OnDrawBtnOff(unsigned long dwTag, CGfxWinSurface* pcSurface,
                            SRect* prcClient) {}

  void SetVertical(bool bVertical);  // 0x4EB260
  void SetUpSize(int iSize);         // 0x4EB3E0
  void SetDownSize(int iSize);       // 0x4EB450
  void LayoutTrack();                // 0x4EB520
  void SizeThumb();                  // 0x4EB6D0
  void SetMinThumb(int iSize) {
    m_iMinThumb = iSize;
    SizeThumb();
  }
  int ThumbToPos();  // 0x4EB820
  void SetNotify(
      IGfxSliderNotify* pcNotify,
      IGfxBtnDrawNotify* pcDrawNotify);  // 0x4EBC70 the owner draws the parts
  void SetVisibleParts(bool bSelf, bool bThumb, bool bDown);  // 0x4EBD40
  void SetHasHover(bool bUp, bool bThumb, bool bDown);        // 0x4EBDA0
  void SetHasHover(bool b) { SetHasHover(b, b, b); }
  void SetPos(int iPos, bool bNotify);  // 0x4EBE30
  void SetRange(int iMin, int iMax);    // 0x4EBF80
  void SetMax(int iMax);                // 0x4EBFA0
  void SetStep(int iStep) { m_iStep = iStep; }
  void SetPage(int iPage);  // 0x4EBFC0
  bool ThumbAtTop();        // 0x4EC580
  bool ThumbAtBottom();     // 0x4EC5A0
  int GetThumbPos();        // 0x4EC5C0

  int m_iMin;                    // +0x134
  int m_iMax;                    // +0x138
  int m_iPos;                    // +0x13C
  int m_iUpSize;                 // +0x140 up/left arrow length
  int m_iDownSize;               // +0x144 down/right arrow length
  int m_iPage;                   // +0x148 values in view (thumb length)
  int m_iStep;                   // +0x14C arrow step
  int m_iMinThumb;               // +0x150 17 by default
  bool m_bVertical;              // +0x154
  IGfxSliderNotify* m_pcNotify;  // +0x158
  SRect m_rcTrack;               // +0x15C between the arrows, window relative
  SRect m_rcTrackAbs;            // +0x16C the same on the surface
  CGfxWinBtn m_cUp;              // +0x17C
  CGfxWinBtn m_cDown;            // +0x2FC
  CGfxWinBtn m_cThumb;           // +0x47C
  SGfxPackedColor m_sLight;      // +0x5FC (placeholder names)
  SGfxPackedColor m_sDark;       // +0x604
  SGfxPackedColor m_sFill;       // +0x60C
  SGfxPackedColor m_sEdge;       // +0x614
};

#endif
