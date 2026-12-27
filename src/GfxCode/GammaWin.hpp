// The window with the gamma slider (0x4E9FA0-0x4EA269, vtables 0x59E818 and
// 0x59E814, 0x750 bytes; the original file name is unknown). Placeholder names.
#ifndef GAMMAWIN_HPP
#define GAMMAWIN_HPP

#include "GfxSlider.hpp"
#include "GfxWinBase.hpp"

class CDxGamma;

// VTABLE: AOA_2_8_0 0x59E814 IGfxSliderNotify
// VTABLE: AOA_2_8_0 0x59E818 CGfxWinBase
class CGammaWin : public CGfxWinBase, public IGfxSliderNotify {
 public:
  CGammaWin();           // 0x4E9FA0
  virtual ~CGammaWin();  // 0x4EA0B0

  virtual bool ClearDirty();  // slot 5 0x4EA110
  virtual bool SetSize(int iWidth, int iHeight,
                       bool bRedraw);                    // slot 15 0x4EA140
  virtual void SetGfxEngine(void* pcGfxEngine);          // slot 32 0x4EA120
  virtual void OnChange(unsigned long dwTag, int iPos);  // 0x4EA1F0

  // 0 to 1; 0.5 is the normal brightness
  void Set(float fValue);  // 0x4EA220

  CGfxSlider m_cSlider;  // +0x130
  CDxGamma* m_pcGamma;   // +0x74C
};

#endif
