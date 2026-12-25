// GfxCode window base class (original: D:\dv\aoa\src\GfxCode\GfxWinBase.cpp,
// functions around 0x4ee1d0-0x4efb00, vtable 0x59eaa0, 34 slots). Every derived
// window's destructor calls ~CGfxWinBase (96 call sites). Its manager lives in
// GfxWinMgr.cpp. Placeholder names except where noted; this is a different
// class from GfxWin.hpp's CGfxWin (WinBase.cpp, around 0x511100).
#ifndef GFXWINBASE_HPP
#define GFXWINBASE_HPP

#include <string.h>
#include "../UtilCode/Str.hpp"
#include "../UtilCode/PtrDList.hpp"
#include "../UtilCode/Rect.hpp"
#include "../DirectXCode/DxSurface.hpp"

class CGfx50a250;
class CGfxWinBase;
class CKeyMgr;
class CGameWndMgr;

// A window's drawing surface (the DxSurface.cpp class; the name is a
// placeholder kept for the existing symbols).
class CGfxWinPart : public CDxSurface
{
};

struct SGfxColor;                    // AoA_Gfx.hpp

// Window list in GfxWinMgr.cpp (ctor 0x4f1610, 0x24 bytes, vtable 0x59ebd0).
// Each window is in at most one list (CGfxWinBase::m_pcWinMgr).
class CGfxWinMgr
{
public:
    CGfxWinMgr();                                    // 0x4f1610
    void Add(CGfxWinBase* pcGfxWin, bool bOwnsWin);  // 0x4f18c0
    void Update(bool bChildDirty);                   // 0x4f1b20
    virtual ~CGfxWinMgr();                           // 0x4f1660 (0x4f1640 deleting)
    virtual void Draw(unsigned long dwDest);         // slot 1 0x4f1aa0
    virtual bool SetKeyMgr(CKeyMgr* pcKeyMgr);       // slot 2 0x4f1810 (to the focused window)
    virtual void SetGfxEngine(void* pcGfxEngine);    // slot 3 0x4f1860

    void Remove(CGfxWinBase* pcGfxWin);              // 0x4f19a0
    void Unknown4f1a50(unsigned long dwSurface);     // 0x4f1a50
    CGfxWinBase* Find(const char* pcText);           // 0x4f1b60
    CGfxWinBase* Find(const CStr& rcName);           // inline in GfxWinMgr.cpp
    CGfxWinBase* MouseHit(CGameWndMgr* pcMouseHdlr); // 0x4f1be0
    void BringToFront(CGfxWinBase* pcWin);           // 0x4f1c40
    void SendToBack(CGfxWinBase* pcWin);             // 0x4f1dc0
    void SaveState();                                // 0x4f1f40
    void HideAll();                                  // 0x4f1f60
    void RestoreState();                             // 0x4f1f80
    void RemoveAll();                                // 0x4f1fb0
    void Write(CDataStream& rcStream);               // 0x4f2060
    bool Read(CDataStream& rcStream);                // 0x4f2320

    CPtrDataList<CGfxWinBase> m_cWins;   // +0x04
    void*         m_pcGfxEngine;     // +0x14
    unsigned long m_dwUnk18;         // +0x18
    unsigned long m_dwUnk1c;         // +0x1c
    CGfxWinBase*  m_pcFocus;         // +0x20 focused window
};

// 0x1c bytes, zeroed then enabled by the window constructor.
struct SGfxWinUnk84
{
    SGfxWinUnk84() { memset(this, 0, sizeof(*this)); m_bOn = true; }
    RECT          m_rc;              // border insets
    unsigned long m_dwColor;         // ARGB
    unsigned long m_dwStyle;         // drawn when 0
    bool          m_bOn;
};

// Where a window was and whether it showed (SaveState). Placeholder name.
struct SGfxWinState
{
    SRect m_rcWin;                   // +0x00
    SRect m_rcHit;                   // +0x10
    bool  m_bVisible;                // +0x20
};

class CGfxWinBase
{
public:
    CGfxWinBase();                                   // 0x4ee1d0
    CGfxWinBase(const CStr& rcText);                 // 0x4ee300
    virtual ~CGfxWinBase();                          // slot 0 (0x4ee2e0 deleting)
    virtual void Init();                             // slot 1 0x4ee530
    virtual void SetText(const char* pcText) { m_cText.Set(pcText); }   // slot 2 0x40e560
    virtual bool SetKeyMgr(CKeyMgr* pcKeyMgr);       // slot 3 0x4ee790
    virtual bool Unknown4();                         // slot 4 0x4ee870
    virtual bool ClearDirty()                        // slot 5 0x432230
    {
        if (m_bDirty) m_bDirty = false;
        return true;
    }
    virtual CGfxWinBase* Unknown6(CGameWndMgr* pcMouse);   // slot 6 0x4eea40
    virtual void Invalidate() { m_bDirty = m_bRedraw = true; }          // slot 7 0x40e570
    // the window's place and settings for the layout file
    virtual void Write(class CDataStream& rcStream);        // slot 8 0x4f0400
    virtual bool Read(class CDataStream& rcStream);         // slot 9 0x4f06d0
    virtual void SetFlag30(bool b) { m_bFlag30 = b; }                   // slot 10 0x40e580
    virtual void SetFlag31(bool b) { m_bFlag31 = b; }                   // slot 11 0x40e590
    virtual void SetCapsLock(bool b) { m_bCapsLock = b; }               // slot 12 0x40e5a0
    virtual void SetScreenPos(int iX, int iY, bool bRedraw);            // slot 13 0x4ef1e0
    virtual bool MoveTo(int iX, int iY, bool bRedraw);                  // slot 14 0x4ef220
    virtual bool SetSize(int iWidth, int iHeight, bool bRedraw);        // slot 15 0x4ef400 true if the size changed
    virtual void SetRect(const RECT* prc);                              // slot 16 0x4ef1a0
    virtual void Unknown17(CGfxWinBase* pcChild, int, int) {}           // slot 17 0x53b940
    virtual void OnChildFocus(CGfxWinBase* pcChild, bool bFocused) {}  // slot 18 0x44e7e0
    virtual void Unknown19(CGfxWinBase* pcChild) {}                   // slot 19 0x44e7f0
    virtual void OnChildHidden(CGfxWinBase* pcChild) { m_bDirty = true; } // slot 20 0x40e5b0
    virtual void Hide();                             // slot 21 0x4ef810
    virtual void SetVisible(bool bShow) { if (bShow) Show(); else Hide(); } // slot 22 0x40e5c0
    virtual void Show();                             // slot 23 0x4ef860
    virtual void Focus();                            // slot 24 0x4ef880
    virtual void Unfocus(bool bChildOnly);           // slot 25 0x4ef910
    virtual void ToggleVisible();                    // slot 26 0x4ef9a0
    virtual void ToggleFocus();                      // slot 27 0x4ef9b0
    virtual void Unknown28();                        // slot 28 0x4ef9d0 (forwarded to the focused child)
    virtual void Unknown29();                        // slot 29 0x4ef9f0
    virtual void Unknown30();                        // slot 30 0x4efa10
    virtual void Unknown31();                        // slot 31 0x4efa30
    virtual void SetGfxEngine(void* pcGfxEngine);    // slot 32 0x4efa90
    virtual void Unknown33(unsigned long dwArg);     // slot 33 0x4ee500

    void AddChild(CGfxWinBase* pcWin, bool bOwnsWin);   // 0x4ee6a0
    void Draw(unsigned long dwDest);                 // 0x4ee730
    void Update(bool bArg);                          // 0x4ee7d0
    void Unknown4efb50();                            // 0x4efb50
    void Unknown4efd90();                            // 0x4efd90
    void SetFont(const CStr& rcName, int iSize, int iWeight);   // 0x4eec10
    CGfx50a250* GetFont();                           // 0x4eece0 (from the parent if unset)
    void ClearBackColor();                           // 0x4ef0b0
    void SetBackColor(const SGfxColor& rsColor);     // 0x4ef0e0
    void SetBorder(int iX, int iY, const SGfxColor* psColor);        // 0x4eee20 NULL keeps the colour
    void SetBorder(int iLeft, int iTop, int iRight, int iBottom, const SGfxColor* psColor);   // 0x4eef60
    void SetMinSize(int iWidth, int iHeight);        // 0x4ef130
    void SetPadding(int iX, int iY);                 // 0x4ef610
    void SetUnk7c(int iA, int iB);                   // 0x4ef720
    bool HitTest(int iX, int iY);                    // 0x4ef740
    void SetTimed(bool bTimed, int iTimeout);        // 0x4ef790
    void SaveState();                                // 0x4ef7b0
    void BringToFront();                             // 0x4efa50
    void SendToBack();                               // 0x4efa70
    // the drawing area: the frame minus the border and the padding
    void CalcClientRect()                            // 0x4f02b0
    {
        m_rcClient = m_rcFrame;
        if (m_sUnk84.m_bOn)
        {
            m_rcClient.left += m_sUnk84.m_rc.left;
            m_rcClient.top += m_sUnk84.m_rc.top;
            m_rcClient.right -= m_sUnk84.m_rc.right;
            m_rcClient.bottom -= m_sUnk84.m_rc.bottom;
        }
        m_rcClient.left += m_rcPad.left;
        m_rcClient.top += m_rcPad.top;
        m_rcClient.right -= m_rcPad.right;
        m_rcClient.bottom -= m_rcPad.bottom;
    }
    void ClearChildren();                            // 0x4f0390
    void SetLimitsX(int iMin, int iMax);             // 0x4f03a0
    void SetLimitsY(int iMin, int iMax);             // 0x4f03c0
    void SetOffset(int iX, int iY);                  // 0x4f03e0
    unsigned long GetTag() const { return m_dwTag; }
    const CStr& GetText() const { return m_cText; }
    CStr& GetName() { return m_cText; }              // (original name) the text names the window in the layout file
    int GetWidth() const { return m_rcWin.GetWidth(); }
    int GetHeight() const { return m_rcWin.GetHeight(); }
    // whether a point is in the window while it shows (placeholder name)
    bool IsHit(int iX, int iY) const { return m_bVisible && m_rcHit.Contains(iX, iY); }
    bool IsVisible() const { return m_bVisible; }
    void SetTag(unsigned long dwTag) { m_dwTag = dwTag; }
    void SetUnk5(bool b2, bool b3) { m_bUnk5b2 = b2; m_bUnk5b3 = b3; }
    void SetUnk4(bool b3, bool b4) { m_bUnk4b3 = b3; m_bUnk4b4 = b4; }
    void SetCanFocus(bool b) { m_bCanFocus = b; }
    void SetRedrawOnFocus(bool b) { m_bRedrawOnFocus = b; }
    void SetDrag(bool bX, bool bY) { m_bDragX = bX; m_bDragY = bY; }
    void SetUnk6b3(bool b) { m_bUnk6b3 = b; }
    void SetUnk4b6(bool b) { m_bUnk4b6 = b; }
    void SetListener(CGfxWinBase* pcListener) { m_pcListener = pcListener; }
    void SetLimited(bool bX, bool bY) { m_bLimitX = bX; m_bLimitY = bY; }

    unsigned char m_bVisible : 1;    // +0x04 bit 0
    unsigned char m_bFocused : 1;    //       bit 1
    unsigned char m_bScrolled : 1;   //       bit 2 text window scrolled back (GfxTxtWin)
    unsigned char m_bUnk4b3 : 1;     //       bit 3
    unsigned char m_bUnk4b4 : 1;     //       bit 4
    unsigned char m_bUnk4b5 : 1;     //       bit 5
    unsigned char m_bUnk4b6 : 1;     //       bit 6
    unsigned char m_bCanFocus : 1;   //       bit 7
    unsigned char m_bDragX : 1;      // +0x05 bit 0 drags horizontally (slider thumb)
    unsigned char m_bDragY : 1;      //       bit 1 drags vertically
    unsigned char m_bUnk5b2 : 1;     //       bit 2
    unsigned char m_bUnk5b3 : 1;     //       bit 3
    unsigned char m_bRedrawOnFocus : 1; //    bit 4
    unsigned char m_bEditable : 1;   //       bit 5 takes typed text (GfxTxtWin)
    unsigned char m_bUnk5b6 : 1;     //       bit 6
    unsigned char m_bTimed : 1;      //       bit 7
    unsigned char m_bLimitX : 1;     // +0x06 bit 0 X limits set (SetLimitsX)
    unsigned char m_bLimitY : 1;     //       bit 1 Y limits set
    unsigned char m_bChildDirty : 1; //       bit 2 children need redrawing
    unsigned char m_bUnk6b3 : 1;     //       bit 3
    unsigned long m_uUnk08 : 12;     // +0x08
    SGfxWinState  m_sSaved;          // +0x0c (SaveState)
    bool          m_bFlag30;         // +0x30
    bool          m_bFlag31;         // +0x31
    bool          m_bCapsLock;       // +0x32
    bool          m_bUnk33;          // +0x33
    bool          m_bDirty;          // +0x34
    bool          m_bRedraw;         // +0x35
    CStr          m_cText;           // +0x38
    unsigned long m_dwShownAt;       // +0x44
    unsigned long m_dwTimeout;       // +0x48 2000 ms by default
    unsigned long m_dwFocusAt;       // +0x4c
    unsigned long m_dwBlurAt;        // +0x50
    SRect         m_rcLimits;        // +0x54 (SetLimitsX, SetLimitsY)
    int           m_iOffX;           // +0x64 (SetOffset)
    int           m_iOffY;           // +0x68
    SIZE          m_sMinSize;        // +0x6c
    SIZE          m_sScreen;         // +0x74 display size (SetGfxEngine)
    SIZE          m_sUnk7c;          // +0x7c
    SGfxWinUnk84  m_sUnk84;          // +0x84
    unsigned long m_dwBackColor;     // +0xa0 ARGB
    unsigned char m_byBackAlpha;     // +0xa4 0 = no back colour
    CGfx50a250*   m_pcGfx;           // +0xa8
    SRect         m_rcPad;           // +0xac inner padding
    SRect         m_rcWin;           // +0xbc
    SRect         m_rcClient;        // +0xcc frame minus border and padding
    void*         m_pcGfxEngine;     // +0xdc the CDx7Api (SetGfxEngine)
    CGfxWinPart*  m_pcSurface;       // +0xe0 owned unless the window has a parent
    unsigned long m_dwUnke4;         // +0xe4
    SRect         m_rcFrame;         // +0xe8
    SRect         m_rcHit;           // +0xf8
    SRect         m_rcSrc;           // +0x108 source rect on the surface
    CGfxWinMgr*   m_pcChildMgr;      // +0x118 owned
    CGfxWinMgr*   m_pcWinMgr;           // +0x11c the list this window is in
    CGfxWinBase*  m_pcParent;        // +0x120
    CGfxWinBase*  m_pcListener;      // +0x124
    unsigned long m_dwTag;           // +0x128 ('S' << 24) | low bits of this
};

#endif
