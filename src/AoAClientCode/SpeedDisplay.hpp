// The speed display at the top of the screen (0x47c5f0-0x47cbd8; the file's name
// is a guess). AoASceneParts.h has an older view of the window for the files that
// only see the scene. Placeholder names.
#ifndef SPEEDDISPLAY_HPP
#define SPEEDDISPLAY_HPP

#ifndef D3D_OVERLOADS
#define D3D_OVERLOADS
#endif
#include <d3d.h>
#include "VarArray.hpp"
#include "GfxWin.hpp"
#include "DxFVF.hpp"

class CDxTextMgr;
class CDxImageMgr;
class CDx3DSurface;

// The bar with the ship's speed at the top of the screen.
// VTABLE: AOA_2_8_0 0x595d00 IWinNotify
// VTABLE: AOA_2_8_0 0x595d44 CGfxWin
class CSpeedDisplay : public CGfxWin, public IWinNotify  // 0x1ac bytes
{
public:
    CSpeedDisplay();                             // 0x47c5f0
    virtual bool Read(CDataStream* pcStream, bool bSize);   // 0x47c840

    // IWinNotify
    virtual void OnWinMoved(SWinRef* pcRef, SRect* psWindow);                   // 0x47ca90
    virtual void OnWinSized(SWinRef* pcRef, SRect* psWindow, SRect* psScreen);  // 0x47cac0

    void Setup(CDxTextMgr* pcText, CDxImageMgr* pcImages, CDx3DSurface* pc3D);  // 0x47c870
    void SetSpeed(unsigned int uSpeed, unsigned int uMax);      // 0x47c8f0
    void Layout();                                  // 0x47c910
    void Draw(IDirect3DDevice7* piDevice, bool bScene);         // 0x47caf0

    CDxTextMgr*   m_pcTextMgr;                      // +0x110
    CDx3DSurface* m_pc3D;                           // +0x114
    CDxImageMgr*  m_pcImages;                       // +0x118
    CGfxList      m_cList;                          // +0x11c
    int           m_iFrame;                         // +0x184 first vertices in m_cList
    int           m_iBack;                          // +0x188
    int           m_iBar;                           // +0x18c
    unsigned int  m_uMax;                           // +0x190
    unsigned int  m_uSpeed;                         // +0x194
    DWORD         m_dwFrameColor;                   // +0x198
    DWORD         m_dwBarColor;                     // +0x19c
    DWORD         m_dwBackColor;                    // +0x1a0
    DWORD         m_dwMaxText;                      // +0x1a4 items of the text manager
    DWORD         m_dwSpeedText;                    // +0x1a8
};
typedef char CheckPointProjection[sizeof(CSpeedDisplay) == 0x1ac ? 1 : -1];

#endif
