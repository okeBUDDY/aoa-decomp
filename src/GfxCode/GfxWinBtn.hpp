// Push button window (original: D:\dv\aoa\src\GfxCode\GfxWinBtn.cpp,
// 0x4f0970-0x4f1600, vtable 0x59eb28, 42 slots, 0x180 bytes). It draws one of
// four images for its state and tells its listeners about presses and hovers.
#ifndef GFXWINBTN_HPP
#define GFXWINBTN_HPP

#include "GfxWinBase.hpp"
#include "../UtilCode/VarArray.hpp"
#include "../UtilCode/Rect.hpp"

class CGameWndMgr;

// Told about button events with the button's tag (slots in event order).
class IGfxBtnListener
{
public:
    virtual void OnPress(unsigned long dwTag) {}
    virtual void OnRelease(unsigned long dwTag) {}
    virtual void OnEnter(unsigned long dwTag) {}
    virtual void OnLeave(unsigned long dwTag) {}
};

// Draws over the button after its image (at most one per button).
class IGfxBtnDrawNotify
{
public:
    virtual void OnDrawState0(unsigned long dwTag, CGfxWinPart* pcSurface, RECT* prcClient) {}
    virtual void OnDrawState2(unsigned long dwTag, CGfxWinPart* pcSurface, RECT* prcClient) {}
    virtual void OnDrawState1(unsigned long dwTag, CGfxWinPart* pcSurface, RECT* prcClient) {}
    virtual void OnDrawState3(unsigned long dwTag, CGfxWinPart* pcSurface, RECT* prcClient) {}
};

enum
{
    BTN_STATE_DOWN   = 0,
    BTN_STATE_UP     = 1,
    BTN_STATE_HOVER  = 2,
    BTN_STATE_OFF    = 3,
    BTN_STATE_NONE   = 4
};

class CGfxWinBtn : public CGfxWinBase
{
public:
    CGfxWinBtn();                                    // 0x4f0970
    CGfxWinBtn(const CStr& rcText);                  // 0x4f0a20

    virtual void Init();                             // slot 1 0x4f0af0
    virtual bool Unknown4();                         // slot 4 0x4f0bc0
    virtual bool ClearDirty();                       // slot 5 0x4f0bd0
    virtual CGfxWinBase* Unknown6(CGameWndMgr* pcMouse);   // slot 6 0x4f1040
    virtual void DrawDown();                         // slot 34 0x4f0d20
    virtual void DrawUp();                           // slot 35 0x4f0da0
    virtual void DrawOff();                          // slot 36 0x4f0ea0
    virtual void DrawHover();                        // slot 37 0x4f0e20
    virtual void OnPress();                          // slot 38 0x4f0f20
    virtual void OnRelease();                        // slot 39 0x4f0f70
    virtual void OnEnter();                          // slot 40 0x4f0fc0
    virtual void OnLeave();                          // slot 41 0x4f1000

    void DrawImage(CGfxWinPart* pcImage, SRect rcSrc);   // 0x4f0c70
    void Press();                                    // 0x4f1200
    void SetMode(bool bRepeat, bool bToggle) { m_bRepeat = bRepeat; m_bToggle = bToggle; }
    void Release();                                  // 0x4f1220
    void Toggle()
    {
        if (m_bDown)
            Release();
        else
            Press();
    }
    void AddListener(IGfxBtnListener* pcListener, IGfxBtnDrawNotify* pcDrawNotify);    // 0x4f1240
    void RemoveListener(IGfxBtnListener* pcListener, IGfxBtnDrawNotify* pcDrawNotify); // 0x4f13c0
    void SetDownImage(CGfxWinPart* pcImage, const SRect* prcSrc);    // 0x4f1530
    void SetUpImage(CGfxWinPart* pcImage, const SRect* prcSrc);      // 0x4f1570
    void SetHoverImage(CGfxWinPart* pcImage, const SRect* prcSrc);   // 0x4f15b0

    void SetHasHover(bool b)
    {
        if (m_bHasHover != b)
        {
            m_bHasHover = b;
            m_bDirty = true;
        }
    }

    void SetReleaseOff(bool b) { m_bReleaseOff = b; }

    // written out in the original: the list 0x40f060 needs the base copied this way
    CGfxWinBtn& operator=(const CGfxWinBtn& rcOther)
    {
        *(CGfxWinBase*)this = rcOther;
        m_bDown = rcOther.m_bDown;
        m_bHover = rcOther.m_bHover;
        m_bRepeat = rcOther.m_bRepeat;
        m_bReleaseOff = rcOther.m_bReleaseOff;
        m_bToggle = rcOther.m_bToggle;
        m_bHasHover = rcOther.m_bHasHover;
        m_bOff = rcOther.m_bOff;
        m_uUnk130 = rcOther.m_uUnk130;
        m_iState = rcOther.m_iState;
        m_cImages = rcOther.m_cImages;
        m_cSrcRects = rcOther.m_cSrcRects;
        m_dwRepeatAt = rcOther.m_dwRepeatAt;
        m_dwRepeatDelay = rcOther.m_dwRepeatDelay;
        m_cListeners = rcOther.m_cListeners;
        m_pcDrawNotify = rcOther.m_pcDrawNotify;
        return *this;
    }

    unsigned char m_bDown : 1;       // +0x12c bit 0
    unsigned char m_bHover : 1;      //        bit 1
    unsigned char m_bRepeat : 1;     //        bit 2 presses again while held
    unsigned char m_bReleaseOff : 1; //        bit 3 released when the button is let go
    unsigned char m_bToggle : 1;     //        bit 4
    unsigned char m_bHasHover : 1;   //        bit 5 a hover image is set
    unsigned char m_bOff : 1;        //        bit 6 drawn with the "off" image
    unsigned long m_uUnk130 : 25;    // +0x130
    int           m_iState;          // +0x134 BTN_STATE_*
    CVarArray<CGfxWinPart*> m_cImages;   // +0x138 one per state
    CVarArray<SRect> m_cSrcRects;    // +0x14c
    unsigned long m_dwRepeatAt;      // +0x160
    unsigned long m_dwRepeatDelay;   // +0x164 120 ms by default
    CVarArray<IGfxBtnListener*> m_cListeners;   // +0x168
    IGfxBtnDrawNotify* m_pcDrawNotify;           // +0x17c
};

#endif
