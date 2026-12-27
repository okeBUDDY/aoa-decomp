// A window that shows the textures one at a time ("TextureShow", 0x562b20-
// 0x563523; no assert names the file).
#ifndef DXTEXSHOW_HPP
#define DXTEXSHOW_HPP

#include "DxWin.hpp"

// VTABLE: AOA_2_8_0 0x59f858 IWinBtnNotify
// VTABLE: AOA_2_8_0 0x59f85c IWinNotify
// VTABLE: AOA_2_8_0 0x59f8a0 CGfxWin
class CDxTexShow : public CGfxWin, public IWinNotify, public IWinBtnNotify      // 0x94c bytes
{
public:
    CDxTexShow();                                   // 0x562b20
    // implicit dtor (0x562df0)
    virtual void Unknown3();                        // slot 3 0x563240 makes what the device lost
    virtual void Draw();                            // slot 5 0x563450

    // IWinNotify, for the window itself
    virtual void OnWinSized(SWinRef* pcRef, SRect* psWindow, SRect* psScreen);   // 0x562f60
    virtual void OnWinScreenMoved(SWinRef* pcRef, SRect* psScreen);              // 0x563010
    // IWinBtnNotify
    virtual void OnPress(CWinBtn* pcBtn, bool bDown, bool bInside);              // 0x5630c0

    unsigned int  m_uTexture;           // +0x114 the handle of the one that is shown
    SDxTexFrame*  m_pcFrame;            // +0x118 the pictures of the window itself
    CGfxList      m_cPicture;           // +0x11c
    CDxFVFBlock   m_cBlock;             // +0x184
    int           m_iBorder;            // +0x22c
    CDxWinText    m_cInfo;              // +0x230
    CDxWinBtn     m_cNext;              // +0x374
    CDxWinBtn     m_cPrev;              // +0x660
};

#endif
