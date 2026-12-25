// The in-game mouse state (scene +0x180): cursor position, buttons, wheel and
// when the cursor last changed. GfxCode obj between GfxTgtBracket.cpp and
// TgaReader.cpp (0x50e4c0-0x50e8c0); the file name is a placeholder.
#ifndef GAMEWNDMGR_HPP
#define GAMEWNDMGR_HPP

#include "../UtilCode/PtrDList.hpp"
#include "../UtilCode/Rect.hpp"

// What changed last (m_iLastEvent).
enum
{
    MOUSE_EVENT_MOVE   = 0,
    MOUSE_EVENT_LEFT   = 1,
    MOUSE_EVENT_RIGHT  = 2,
    MOUSE_EVENT_MIDDLE = 3
};

// The bits of m_dwButtons.
enum
{
    MOUSE_HELD_LEFT   = 1,
    MOUSE_HELD_MIDDLE = 2,
    MOUSE_HELD_RIGHT  = 4,
    MOUSE_HELD_DOUBLE = 8            // left button double-clicked
};

// One mouse button's state.
struct SMouseButton
{
    void Clear() { memset(this, 0, sizeof(*this)); }

    int   m_iX;                      // +0x00 cursor at the press
    int   m_iY;                      // +0x04
    DWORD m_dwDownTime;              // +0x08
    DWORD m_dwUpTime;                // +0x0c
    bool  m_bDown;                   // +0x10
    bool  m_bPressed;                // +0x11 went down this frame
};

class CGameWndListener;
class CGfxWin;
class CGfxWinBase;

class CGameWndMgr
{
public:
    CGameWndMgr();                   // 0x50e4c0
    ~CGameWndMgr();                  // 0x50e550
    void OnWheel(int iDelta);        // 0x50e610
    void OnButton(UINT uMsg);        // 0x50e640
    void OnMove(int x, int y);       // 0x50e7c0 screen origin of the client area
    void SetCursor(int x, int y);    // 0x50e7e0
    int GetX() { return m_iCursorX; }
    int GetY() { return m_iCursorY; }
    int GetMoveX() { return m_iCursorX - m_iLastX; }
    int GetMoveY() { return m_iCursorY - m_iLastY; }
    void SetCenter(int x, int y);    // 0x50e820 also moves the system cursor
    void Tick();                     // 0x50e870

    bool IsOver(const SRect* psRect) { return psRect->Contains(GetX(), GetY()); }
    bool IsHeld(DWORD dwButtons) const { return (m_dwButtons & dwButtons) == dwButtons; }
    void SetGrabWin(CGfxWinBase* pcWin) { m_pcGrabWin = pcWin; }
    void SetUnk80(int i) { m_uHideDelay = i; }

    class CGfxWinBase* m_pcGrabWin;  // +0x00 the 3D scene window that gets the mouse first (placeholder name)
    CGfxWin*     m_pcDragWin;        // +0x04 the 2D window being dragged
    int          m_iWheel;           // +0x08 notches this frame
    bool         m_bWheelMoved;      // +0x0c
    int          m_iCursorX;         // +0x10
    int          m_iCursorY;         // +0x14
    int          m_iLastX;           // +0x18 cursor at the last Tick
    int          m_iLastY;           // +0x1c
    DWORD        m_dwMoveTime;       // +0x20
    bool         m_bMoved;           // +0x24 moved this frame
    int          m_iOriginX;         // +0x28
    int          m_iOriginY;         // +0x2c
    union
    {
        DWORD    m_dwButtons;        // +0x30 buttons held
        struct SButtons
        {
            unsigned m_bLeft   : 1;
            unsigned m_bMiddle : 1;
            unsigned m_bRight  : 1;
            unsigned m_bDouble : 1;  // left button double-clicked

            void SetLeft(unsigned b) { m_bLeft = b; }
            void SetMiddle(unsigned b) { m_bMiddle = b; }
            void SetRight(unsigned b) { m_bRight = b; }
            void SetDouble(unsigned b) { m_bDouble = b; }
        } m_sButtons;
    };
    SMouseButton m_sLeft;            // +0x34
    SMouseButton m_sRight;           // +0x48
    SMouseButton m_sMiddle;          // +0x5c
    bool         m_bChanged;         // +0x70 something changed this frame
    DWORD        m_dwEventTime;      // +0x74
    int          m_iLastEvent;       // +0x78
    bool         m_bShowCursor;      // +0x7c draw the cursor over the 3D view
    unsigned int m_uHideDelay;       // +0x80 hide the cursor after this many idle ms (the scene sets 1000)
    CPtrDataList<CGameWndListener> m_cListeners;  // +0x84
};

#endif
