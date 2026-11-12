// GfxCode window base (functions around 0x511100-0x512100), as seen from the
// window manager. AoASceneParts.h still has an older, member-less view that the
// scene's allocation sizes depend on; the two get reconciled when the window
// base itself is decompiled. Placeholder names except where log text names them.
#ifndef GFXWIN_HPP
#define GFXWIN_HPP

#include "../UtilCode/Str.hpp"

class CDataStream;
class CKeyMgr;
class CMouseHdlr;
class CWinMgr;
class CDxSurface;

class CGfxWin
{
public:
    virtual ~CGfxWin();
    virtual void Write(CDataStream* pcStream);       // slot 1
    virtual void Unknown2();
    virtual void Unknown3();                         // slot 3
    virtual void Update();                           // slot 4
    virtual void Draw();                             // slot 5 (visible windows only)
    virtual bool OnKey(CKeyMgr* pcKeyMgr);           // slot 6
    virtual int  OnMouse(CMouseHdlr* pcMouseHdlr);   // slot 7
    virtual void Unknown8(unsigned long dwArg);      // slot 8

    void Attach(CWinMgr* pcMgr);                     // 0x511100
    void Detach(CWinMgr* pcMgr);                     // 0x511240
    void SetTarget(CDxSurface* pcTarget);            // 0x511330
    void SetMgr(CWinMgr* pcMgr);                     // 0x511400
    void Tick(unsigned long dwNow);                  // 0x511c70
    void Show(bool bShow);                           // 0x511cc0
    void Focus(bool bOn);                            // 0x511e20
    void Activate(bool bOn);                         // 0x511f30
    void Unknown512000();                            // 0x512000
    void Unknown512050(bool bOn);                    // 0x512050
    void Unknown5120c0();                            // 0x5120c0

    void SetId(int iId) { m_iId = iId; }
    const CStr& GetName() const { return m_cName; }

    unsigned long m_bVisible : 1;    // +0x04
    unsigned long m_bUnk1 : 1;
    unsigned long m_bWantsKeys : 1;
    unsigned long m_dwUnk08;         // +0x08
    int           m_iId;             // +0x0c
    unsigned long m_dwUnk10;         // +0x10
    CStr          m_cName;           // +0x14
};

// Mouse input state passed to the windows (only +0x70 is known).
class CMouseHdlr
{
public:
    unsigned char m_ab[0x70];
    bool          m_bClicked;        // +0x70
};

#endif
