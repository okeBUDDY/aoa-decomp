// GfxCode 2D window base (original: D:\dv\aoa\src\GfxCode\WinBase.cpp, 0x510da0-
// 0x512ba0, vtable 0x59ee50) and the button derived from it (0x512bc0-0x5131c0,
// vtable 0x59ee78). AoASceneParts.h still has an older, member-less view that
// the scene's allocation sizes depend on. Placeholder names except where log or
// assert text names them.
#ifndef GFXWIN_HPP
#define GFXWIN_HPP

#include "Str.hpp"
#include "Rect.hpp"
#include "VarArray.hpp"

class CDataStream;
class CKeyMgr;
class CGameWndMgr;
class CWinMgr;
class CGfxWin;
class CWinBtn;

struct SGfxColor;                    // AoA_Gfx.hpp

// The part of a window that identifies it to its listeners (&CGfxWin::m_iId).
struct SWinRef
{
    int           m_iId;
    unsigned long m_dwTag;
    CStr          m_cName;
};

// The place and visibility a window is given back later (CGfxWin::SaveState).
struct SWinSaved
{
    SRect         m_sWindow;         // +0x00
    bool          m_bVisible;        // +0x10
    bool          m_bSet;            // +0x11
};

// Window listener: told about every change of the windows it is attached to.
// The window manager is one, and so are the 3D windows that own 2D parts.
// VTABLE: AOA_2_8_0 0x59571c
class IWinNotify
{
public:
    virtual void OnWinName(SWinRef* pcRef, CStr* pcName) {}                          // slot 0
    virtual void Unknown1(int, int, int) {}
    virtual void Unknown2(int, int) {}
    virtual void OnWinMoved(SWinRef* pcRef, SRect* psWindow) {}                      // slot 3
    virtual void OnWinSized(SWinRef* pcRef, SRect* psWindow, SRect* psScreen) {}     // slot 4
    virtual void OnWinScreenMoved(SWinRef* pcRef, SRect* psScreen) {}                // slot 5
    virtual void OnWinMargins(SWinRef* pcRef, SRect* psMargins) {}                   // slot 6
    virtual void Unknown7(int, int) {}
    virtual void Unknown8(int, int) {}
    virtual void WinChangedVisibile(SWinRef* pcRef, bool bOn) {}                             // slot 9
    virtual void OnWinFocus(SWinRef* pcRef, bool bOn) {}                             // slot 10
    virtual void OnWinActivate(SWinRef* pcRef, bool bOn) {}                          // slot 11
    virtual void Unknown12(int) {}
    virtual void Unknown13(int) {}
    virtual void Unknown14(int) {}
    virtual void Unknown15(int) {}
    virtual void OnWinHover(SWinRef* pcRef, bool bOn) {}                             // slot 16
};

// 4-byte colour with an opaque default (AoA_Gfx.hpp's SGfxColor has the same
// layout; this header stays free of the scene headers).
struct SWinColor
{
    SWinColor() { m_ucAlpha = 0xff; }
    SWinColor(unsigned char ucRed, unsigned char ucGreen, unsigned char ucBlue)
    {
        m_ucRed = ucRed;
        m_ucGreen = ucGreen;
        m_ucBlue = ucBlue;
        m_ucAlpha = 0xff;
    }
    SWinColor(unsigned char ucRed, unsigned char ucGreen, unsigned char ucBlue, unsigned char ucAlpha)
    {
        Set(ucRed, ucGreen, ucBlue, ucAlpha);
    }
    void Set(unsigned char ucRed, unsigned char ucGreen, unsigned char ucBlue, unsigned char ucAlpha)
    {
        m_ucRed = ucRed;
        m_ucGreen = ucGreen;
        m_ucBlue = ucBlue;
        m_ucAlpha = ucAlpha;
    }
    void Set(unsigned char ucRed, unsigned char ucGreen, unsigned char ucBlue)
    {
        m_ucRed = ucRed;
        m_ucGreen = ucGreen;
        m_ucBlue = ucBlue;
        m_ucAlpha = 0xff;
    }
    void Scale(float f)
    {
        m_ucRed = (unsigned char)(m_ucRed * f + 0.5f);
        m_ucGreen = (unsigned char)(m_ucGreen * f + 0.5f);
        m_ucBlue = (unsigned char)(m_ucBlue * f + 0.5f);
        m_ucAlpha = (unsigned char)(m_ucAlpha * f + 0.5f);
    }
    // the alpha is not compared
    bool operator!=(const SWinColor& rs) const
    {
        return m_ucRed != rs.m_ucRed || m_ucGreen != rs.m_ucGreen || m_ucBlue != rs.m_ucBlue;
    }
    unsigned char m_ucRed, m_ucGreen, m_ucBlue, m_ucAlpha;
};

// VTABLE: AOA_2_8_0 0x59ee50
class CGfxWin
{
public:
    CGfxWin(const char* pcName = NULL);                     // 0x510da0
    virtual ~CGfxWin();                              // 0x511020
    virtual void Write(CDataStream* pcStream);       // slot 1 0x5126f0
    virtual bool Read(CDataStream* pcStream, bool bSize);   // slot 2 0x5128f0
    virtual void OnRestore();                        // slot 3 0x511410 the graphics were set up again; one name with CDxTexView's
    virtual void Update();                           // slot 4 0x511420
    virtual void Draw();                             // slot 5 0x511430 (visible windows only)
    virtual bool OnKey(CKeyMgr* pcKeyMgr);           // slot 6 0x5123d0
    virtual CGfxWin* OnMouse(CGameWndMgr* pcMouse);  // slot 7 0x5124a0
    virtual void OnTopShown(bool bOn);            // slot 8 0x511e00
    virtual void OnChanged(bool bMoved, bool bSized) {}     // slot 9 0x44e7e0

    void Attach(IWinNotify* pcNotify);               // 0x511100
    void Detach(IWinNotify* pcNotify);               // 0x511240
    void SetParent(CGfxWin* pcParent);               // 0x511330
    void AddChild(CGfxWin* pcWin, bool bOwnsWin);    // 0x511350
    void SetName(const char* pcName);                // 0x511370
    void SetMgr(CWinMgr* pcMgr);                     // 0x511400
    void SetGrab(int iX, int iY) { m_sGrab.x = iX; m_sGrab.y = iY; }
    bool IsVisible() const { return m_bVisible; }
    int GetWidth() const { return m_sWindow.GetWidth(); }
    int GetHeight() const { return m_sWindow.GetHeight(); }
    bool MoveTo(const SRect& rsRect) { return MoveTo(rsRect.left, rsRect.top); }
    bool MoveTo(int iX, int iY);                     // 0x511440 true if the window moved
    void SetPosSize(int iX, int iY, int iWidth, int iHeight);   // 0x511620
    bool Drag(int iX, int iY);                       // 0x511650 true if the window moved
    bool SetSize(int iWidth, int iHeight);           // 0x5116b0 true if the size changed
    void SetRect(const SRect* psRect);               // 0x511860
    void SetLimits(bool bX, bool bY, const SRect* psLimits);    // 0x5118a0
    void SetMargins(int iLeft, int iTop, int iRight, int iBottom);   // 0x511900
    void SetMinSize(int iWidth, int iHeight);        // 0x5119e0
    void SetMaxSize(int iWidth, int iHeight);        // 0x511a30
    void SetCanFocus(bool bOn);                      // 0x511a80
    void SetCanActivate(bool bOn);                   // 0x511ba0
    void SetCanHover(bool bOn);                      // 0x511c10
    void SetAutoHide(bool bOn, int iShowFor);        // 0x511c40
    void Tick(unsigned long dwNow);                  // 0x511c70
    void ToggleShow();                               // 0x511cb0
    void Show(bool bShow);                           // 0x511cc0
    void Focus(bool bOn);                            // 0x511e20
    void Activate(bool bOn);                         // 0x511f30
    void SetHover(bool bOn);                         // 0x511fa0
    void SaveState();                                // 0x512000
    void RestoreState(bool bShowOnly);               // 0x512050
    bool UpdateScreenRect();                         // 0x5120c0 true if the window moved on screen
    bool HitTest(int iX, int iY);                    // 0x512390
    void BringToTop();                               // 0x512ba0

    void GetScreenRect(SRect* psRect)
    {
        if (psRect)
        {
            if (m_pcParent)
            {
                m_pcParent->GetInnerScreenRect(psRect);
                psRect->Offset(m_sWindow.left, m_sWindow.top);
                psRect->SetSize(m_sWindow.GetWidth(), m_sWindow.GetHeight());
            }
            else
                *psRect = m_sWindow;
        }
    }
    void GetInnerScreenRect(SRect* psRect);          // 0x512290 inside the margins, on screen
    void CalcInner()
    {
        m_sInner = m_sClient;
        m_sInner.left += m_sMargins.left;
        m_sInner.top += m_sMargins.top;
        m_sInner.right -= m_sMargins.right;
        m_sInner.bottom -= m_sMargins.bottom;
    }
    void CalcClient()
    {
        m_sClient.SetPosSize(0, 0, m_sWindow.GetWidth(), m_sWindow.GetHeight());
        m_sClient.left += m_sBorder.left;
        m_sClient.top += m_sBorder.top;
        m_sClient.right -= m_sBorder.right;
        m_sClient.bottom -= m_sBorder.bottom;
        CalcInner();
    }
    void SetDrag(bool bX, bool bY) { m_bDragX = bX; m_bDragY = bY; }
    void SetUnk5b(bool b2, bool b3) { m_bUnk5b2 = b2; m_bUnk5b3 = b3; }
    void SetGrabCursor(bool bOn) { m_bGrabCursor = bOn; }
    void SetTag(unsigned long dw) { m_sRef.m_dwTag = dw; }
    unsigned long GetTag() const { return m_sRef.m_dwTag; }
    void SetId(int iId) { m_sRef.m_iId = iId; }
    int  GetId() const { return m_sRef.m_iId; }
    const CStr& GetName() const { return m_sRef.m_cName; }

    unsigned char m_bVisible : 1;    // +0x04 bit 0
    unsigned char m_bCanFocus : 1;   //       bit 1
    unsigned char m_bCanActivate : 1; //      bit 2 also: takes keys while inactive
    unsigned char m_bUnk4b3 : 1;     //       bit 3
    unsigned char m_bCanHover : 1;   //       bit 4
    unsigned char m_bFocused : 1;    //       bit 5
    unsigned char m_bActive : 1;     //       bit 6
    unsigned char m_bUnk4b7 : 1;     //       bit 7
    unsigned char m_bDragX : 1;      // +0x05 bit 0 the mouse can drag it horizontally
    unsigned char m_bDragY : 1;      //       bit 1
    unsigned char m_bUnk5b2 : 1;     //       bit 2
    unsigned char m_bUnk5b3 : 1;     //       bit 3
    unsigned char m_bUnk5b4 : 1;     //       bit 4
    unsigned char m_bRedrawOnActivate : 1; // bit 5
    unsigned char m_bAutoHide : 1;   //       bit 6 hide after m_dwShowFor ms
    unsigned char m_bLimitX : 1;     //       bit 7 keep inside m_sLimits
    unsigned char m_bLimitY : 1;     // +0x06 bit 0
    unsigned char m_bResized : 1;    //       bit 1
    unsigned char m_bUnk6b2 : 1;     //       bit 2
    unsigned char m_bDirty : 1;      //       bit 3
    unsigned char m_bHover : 1;      //       bit 4 the mouse is over it
    unsigned char m_bGrabCursor : 1; //       bit 5 the cursor moves along when dragged
    unsigned char m_bHoverAlone : 1; //       bit 6 takes the hover from its siblings
    unsigned char m_bUnk6b7 : 1;     //       bit 7
    unsigned char m_bLoadSize : 1;   // +0x07 bit 0 Read restores the size too
    unsigned long m_uUnk08 : 7;      // +0x08
    SWinRef       m_sRef;            // +0x0c id, tag and name (+0x14)
    unsigned long m_dwShownAt;       // +0x20 when it was shown (0 = hidden)
    unsigned long m_dwShowFor;       // +0x24 auto-hide delay
    unsigned long m_dwUnk28;         // +0x28
    unsigned long m_dwUnk2c;         // +0x2c
    SRect         m_sLimits;         // +0x30
    POINT         m_sGrab;           // +0x40 cursor offset in the window while dragged
    SIZE          m_sMinSize;        // +0x48
    SIZE          m_sMaxSize;        // +0x50
    SRect         m_sBorder;         // +0x58
    SWinColor     m_sColor;          // +0x68
    SWinColor     m_sBackColor;      // +0x6c
    SRect         m_sMargins;        // +0x70
    SRect         m_sWindow;         // +0x80 in the parent's inner area
    SRect         m_sClient;         // +0x90 inside the border, from the window's origin
    SRect         m_sInner;          // +0xa0 inside the margins
    SRect         m_sScreen;         // +0xb0
    SWinSaved     m_sSaved;          // +0xc0
    unsigned long m_dwUnkD4;         // +0xd4
    CWinMgr*      m_pcChildMgr;      // +0xd8 child windows, owned
    CWinMgr*      m_pcMgr;           // +0xdc the manager this window is in
    CGfxWin*      m_pcParent;        // +0xe0
    CVarArray<IWinNotify*> m_cNotify;     // +0xe4
    CVarArray<void*>       m_cUnkF8;      // +0xf8
};

// Button listener.
// VTABLE: AOA_2_8_0 0x595760
class IWinBtnNotify
{
public:
    virtual void OnPress(CWinBtn* pcBtn, bool bDown, bool bInside) {}
};

// Two values of a button that nothing in the exe reads (roles unknown).
struct SWinBtnTimes
{
    unsigned long m_dwUnk0;
    unsigned long m_dwUnk4;          // 120 at first
};

// VTABLE: AOA_2_8_0 0x59ee78
class CWinBtn : public CGfxWin
{
public:
    CWinBtn(const char* pcName);                     // 0x512bc0
    virtual CGfxWin* OnMouse(CGameWndMgr* pcMouse);  // slot 7 0x512d50
    virtual void OnPress(bool bDown, bool bInside) {}       // slot 10 0x44e7e0

    void SetMode(int iMode);                         // 0x512d30
    void Press(bool bDown, bool bInside, bool bNotify);     // 0x512e10
    void AddListener(IWinBtnNotify* pcBtnNotify, IWinNotify* pcNotify);   // 0x512ed0

    unsigned char m_bPressed : 1;    // +0x10c
    unsigned char m_bUnk10c1 : 1;
    unsigned long m_uUnk110 : 30;    // +0x110
    int           m_iMode;           // +0x114 0 = push button, 1 = toggle
    SWinBtnTimes  m_sTimes;          // +0x118
    CVarArray<IWinBtnNotify*> m_cBtnNotify;   // +0x120
};

#endif
