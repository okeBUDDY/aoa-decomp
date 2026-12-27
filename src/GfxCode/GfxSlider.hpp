// Scroll bar / slider window (original: D:\dv\aoa\src\GfxCode\GfxSlider.cpp,
// 0x4eae60-0x4ec5c0, vtable 0x59e970, 34 slots, 0x61c bytes). Two arrow
// buttons and a thumb button sit on a track; the value runs from m_iMin to
// m_iMax and the owner hears about changes through IGfxSliderNotify.
#ifndef GFXSLIDER_HPP
#define GFXSLIDER_HPP

#include "GfxWinBtn.hpp"
#include "AoA_Gfx.hpp"
#include "DxSurface.hpp"

// Told when the slider value changes (with the thumb's tag).
// VTABLE: AOA_2_8_0 0x593cd4
class IGfxSliderNotify
{
public:
    virtual void OnChange(unsigned long dwTag, int iPos) {}
};

// VTABLE: AOA_2_8_0 0x59e950 IGfxBtnDrawNotify
// VTABLE: AOA_2_8_0 0x59e960 IGfxBtnListener
// VTABLE: AOA_2_8_0 0x59e970 CGfxWinBase
class CGfxSlider : public CGfxWinBase, public IGfxBtnListener, public IGfxBtnDrawNotify
{
public:
    CGfxSlider();                                    // 0x4eae60
    virtual ~CGfxSlider();                           // 0x4eb0d0

    virtual bool Unknown4() { return true; }                 // slot 4 0x4f0bc0 (folded)
    virtual bool ClearDirty();                       // slot 5 0x4ebc00
    virtual bool SetSize(int iWidth, int iHeight, bool bRedraw);   // slot 15 0x4eb330
    virtual void Unknown17(CGfxWinBase* pcChild, int, int);        // slot 17 0x4eb940
    virtual void Unknown33(unsigned long dwArg);     // slot 33 0x4eb960 repacks the colours

    // IGfxBtnListener
    virtual void OnPress(unsigned long dwTag);       // 0x4ebfe0 arrows step the value
    virtual void OnRelease(unsigned long dwTag) {}
    virtual void OnEnter(unsigned long dwTag) {}
    virtual void OnLeave(unsigned long dwTag) {}
    // IGfxBtnDrawNotify
    virtual void OnDrawState0(unsigned long dwTag, CGfxWinPart* pcSurface, RECT* prcClient);   // 0x4ec030
    virtual void OnDrawState2(unsigned long dwTag, CGfxWinPart* pcSurface, RECT* prcClient);   // 0x4ec1e0
    virtual void OnDrawState1(unsigned long dwTag, CGfxWinPart* pcSurface, RECT* prcClient);   // 0x4ec390
    virtual void OnDrawState3(unsigned long dwTag, CGfxWinPart* pcSurface, RECT* prcClient) {}

    void SetVertical(bool bVertical);                // 0x4eb260
    void SetUpSize(int iSize);                       // 0x4eb3e0
    void SetDownSize(int iSize);                     // 0x4eb450
    void LayoutTrack();                              // 0x4eb520
    void SizeThumb();                                // 0x4eb6d0
    void SetMinThumb(int iSize)
    {
        m_iMinThumb = iSize;
        SizeThumb();
    }
    int  ThumbToPos();                               // 0x4eb820
    void SetNotify(IGfxSliderNotify* pcNotify, IGfxBtnDrawNotify* pcDrawNotify);   // 0x4ebc70 the owner draws the parts
    void SetVisibleParts(bool bSelf, bool bThumb, bool bDown);              // 0x4ebd40
    void SetHasHover(bool bUp, bool bThumb, bool bDown);                    // 0x4ebda0
    void SetHasHover(bool b) { SetHasHover(b, b, b); }
    void SetPos(int iPos, bool bNotify);             // 0x4ebe30
    void SetRange(int iMin, int iMax);               // 0x4ebf80
    void SetMax(int iMax);                           // 0x4ebfa0
    void SetStep(int iStep) { m_iStep = iStep; }
    void SetPage(int iPage);                         // 0x4ebfc0
    bool ThumbAtTop();                               // 0x4ec580
    bool ThumbAtBottom();                            // 0x4ec5a0
    int  GetThumbPos();                              // 0x4ec5c0

    int           m_iMin;            // +0x134
    int           m_iMax;            // +0x138
    int           m_iPos;            // +0x13c
    int           m_iUpSize;         // +0x140 up/left arrow length
    int           m_iDownSize;       // +0x144 down/right arrow length
    int           m_iPage;           // +0x148 values in view (thumb length)
    int           m_iStep;           // +0x14c arrow step
    int           m_iMinThumb;       // +0x150 17 by default
    bool          m_bVertical;       // +0x154
    IGfxSliderNotify* m_pcNotify;       // +0x158
    SRect         m_rcTrack;         // +0x15c between the arrows, window relative
    SRect         m_rcTrackAbs;      // +0x16c the same on the surface
    CGfxWinBtn    m_cUp;             // +0x17c
    CGfxWinBtn    m_cDown;           // +0x2fc
    CGfxWinBtn    m_cThumb;          // +0x47c
    SGfxPackedColor m_sLight;        // +0x5fc (placeholder names)
    SGfxPackedColor m_sDark;         // +0x604
    SGfxPackedColor m_sFill;         // +0x60c
    SGfxPackedColor m_sEdge;         // +0x614
};

#endif
