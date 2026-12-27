// The window with the gamma slider (0x4e9fa0-0x4ea269, vtables 0x59e818 and
// 0x59e814, 0x750 bytes; the original file name is unknown). Placeholder names.
#ifndef GAMMAWIN_HPP
#define GAMMAWIN_HPP

#include "GfxWinBase.hpp"
#include "GfxSlider.hpp"

class CDxGamma;

// VTABLE: AOA_2_8_0 0x59e814 IGfxSliderNotify
// VTABLE: AOA_2_8_0 0x59e818 CGfxWinBase
class CGammaWin : public CGfxWinBase, public IGfxSliderNotify
{
public:
    CGammaWin();                                     // 0x4e9fa0
    virtual ~CGammaWin();                            // 0x4ea0b0

    virtual bool ClearDirty();                       // slot 5 0x4ea110
    virtual bool SetSize(int iWidth, int iHeight, bool bRedraw);   // slot 15 0x4ea140
    virtual void SetGfxEngine(void* pcGfxEngine);    // slot 32 0x4ea120
    virtual void OnChange(unsigned long dwTag, int iPos);          // 0x4ea1f0

    // 0 to 1; 0.5 is the normal brightness
    void Set(float fValue);                          // 0x4ea220

    CGfxSlider m_cSlider;            // +0x130
    CDxGamma*  m_pcGamma;            // +0x74c
};

#endif
