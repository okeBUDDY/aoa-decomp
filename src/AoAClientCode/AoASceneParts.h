// The objects CAoAScene's constructor (0x44a730) creates. Names are
// placeholders taken from the source file each constructor sits in; only the
// sizes, constructors and the few members the scene touches are recovered.
#ifndef AOASCENEPARTS_H
#define AOASCENEPARTS_H

struct IDirect3DDevice7;

// The in-game chat window (between AoAGfxChatWin.cpp and GroupCommWin.cpp).
class CGfxChatWin
{
public:
    void SetScrollLock(bool bOn);    // 0x425c90
};

// Member at scene +0x48: three cleared words and a destructor.
class CSceneList
{
public:
    CSceneList()
    {
        m_pcFirst = NULL;
        m_pcLast = NULL;
        m_uCount = 0;
    }
    ~CSceneList();

    void*        m_pcFirst;
    void*        m_pcLast;
    unsigned int m_uCount;
};

// Member at scene +0xc8 (ctor 0x444080, no destructor).
class CSceneTimer
{
public:
    CSceneTimer();
    virtual void Unknown0();
    void SetMenuShown(bool bShown) { m_bMenuShown = bShown; }

    int  m_iUnk04;                   // -1
    bool m_bMenuShown;               // +0x08 the options menu covers the view (set each frame)
    BYTE m_abUnrecovered[0x13];
};

// A registration with an owner (vtable 0x59552c, dtor 0x44ae40); it detaches
// itself from the owner when destroyed. Placeholder names.
class CSceneLink;
class CSceneLinkOwner
{
public:
    virtual void Unknown0();
    virtual void Unknown1();
    virtual void Unknown2();
    virtual void Remove(CSceneLink* pcLink);    // slot 3

    BYTE  m_abUnrecovered[0x34];
    DWORD m_dwUnk38;                 // +0x38
};
class CSceneLink
{
public:
    virtual ~CSceneLink();
    virtual void Unknown1();
    virtual void Unknown2();
    virtual void OnDetach(DWORD dwArg);         // slot 3

    CSceneLinkOwner* m_pcOwner;      // +0x04
};

// Member at scene +0x1a4 (ctor 0x448b90).
class CSceneNode;
class CSceneNodeList : public CPtrDList<CSceneNode>
{
public:
    CSceneNodeList();
    ~CSceneNodeList();
};

// 0x20-byte slot, 100 of them at scene +0xe4.
struct SSceneSlot
{
    DWORD m_adw[8];
};

// 0x60-byte element of the scene's entry array (ctor 0x4ec6e0, dtor 0x4ec9e0).
class CSceneEntry
{
public:
    CSceneEntry();
    virtual ~CSceneEntry();
    CSceneEntry& operator=(const CSceneEntry& rcOther);

    BYTE m_abUnrecovered[0x5c];
};

// Base of the in-game window classes the window manager holds.
class CGfxWin
{
public:
    virtual ~CGfxWin();
    virtual void Unknown1();
    virtual void Unknown2();
    virtual void Unknown3();
    virtual void Unknown4();
    virtual void Draw();             // slot 5
};

// AoAClientCode\OptionsDisplay.cpp (ctor 0x478240): the in-game options menu.
class CViewTarget;
class COptionsDisplay : public CGfxWin
{
public:
    COptionsDisplay();
    void Update(DWORD dwNow);                               // 0x511c70 (window base)
    void Prepare(void* pView);                              // 0x4795d0 (CDx7Api::m_cView)
    void Render(IDirect3DDevice7* piDevice, int iArg);      // 0x479c10

    DWORD m_bShown : 1;              // +0x04
    BYTE  m_ab[0x3ef8];
};

// Polled by the scene every 1.5 s (0x40c480 walks a list at +0x9a0).
class CSceneRefresh
{
public:
    void Refresh();                  // 0x40c480

    DWORD m_dwUnk00;
    DWORD m_bShown : 1;              // +0x04
};

// GfxCode\WinMgr.cpp (ctor 0x5141e0).
class CWinMgr
{
public:
    CWinMgr();
    virtual ~CWinMgr();
    void Add(CGfxWin* pcWin, int iFlags);   // 0x514400
    void Update(DWORD dwNow);        // 0x514650
    void Draw();                     // 0x5149a0
    void DrawOverlays();             // 0x5149c0

    BYTE m_abUnrecovered[0x1c];
};

// DirectXCode\DxTgtWin.cpp (ctor 0x559570, dtor 0x559890).
class CDxTgtWin
{
public:
    CDxTgtWin();
    ~CDxTgtWin();

    BYTE m_abUnrecovered[0xb98];
};

// A window manager holding the three target windows (inline ctor).
class CDxTgtWinSet : public CWinMgr
{
public:
    CDxTgtWinSet() {}
    virtual void Unknown1();

    CDxTgtWin m_acWins[3];           // +0x20
};

class CChaseView        { public: CChaseView();        BYTE m_ab[0xb8]; };    // 0x50d830

class CDxSurface;

// GfxCode window manager for the 2D overlays (ctor 0x4f1610).
class CGfxWinMgr
{
public:
    CGfxWinMgr();
    virtual void Unknown0();
    virtual void SetTarget(CDxSurface* pcTarget);   // slot 1

    BYTE m_ab[0x20];
};
class CTgtWinMgr        { public: CTgtWinMgr();        BYTE m_ab[0x5c]; };    // 0x41dff0
// AoAIncludeCode\KeyMgr.cpp (ctor 0x4b9d30).
class CKeyInfo;
class CKeyMgr
{
public:
    CKeyMgr();
    void Restore();                                  // 0x4ba240
    CKeyInfo* Find(CKeyInfo* pcKey, int iFlags);     // 0x4bde30

    BYTE m_ab[0x1178];
};
class CSceneEntityList  { public: CSceneEntityList();  BYTE m_ab[0x4c]; };    // 0x4c1200
class CMissileAI        { public: CMissileAI();        BYTE m_ab[0xb0]; };    // 0x4e3e90

// AoAClientCode\MentorDisplay.cpp (ctor 0x46eb00).
class CMentorDisplay
{
public:
    CMentorDisplay();
    virtual void Unknown0();
    virtual void Unknown1();
    virtual void Unknown2();
    virtual void Unknown3();
    virtual void Update();                                  // slot 4
    void Draw(IDirect3DDevice7* piDevice, int iArg);        // 0x470000

    BYTE m_ab[0xdb0];
};

// GfxCode\ExplosionHdlr.cpp (ctor 0x507920).
class CExplosionHdlr
{
public:
    CExplosionHdlr();
    void SetArg(DWORD dw) { m_dwArg = dw; }

    BYTE  m_abUnrecovered[0x24];
    DWORD m_dwArg;                   // +0x24
};

// Windows registered with the scene's window manager.
class CTimeWinDx : public CGfxWin
{
public:
    CTimeWinDx();                    // 0x47dad0
    void Setup();                    // 0x47e040
    void Update(DWORD dwNow);        // 0x47f750
    void Draw(IDirect3DDevice7* piDevice);   // 0x483280
    void Restore();                  // 0x480eb0
    void SetChatWin(CGfxChatWin* p) { m_pcChatWin = p; }

    BYTE  m_abUnrecovered0[0x114];
    CGfxChatWin* m_pcChatWin;        // +0x118
    BYTE  m_abUnrecovered1[0x3d8];
};
class CPointProjWin     : public CGfxWin { public: CPointProjWin();     BYTE m_ab[0x184]; };  // 0x47d2e0
class CFighterSelectWin : public CGfxWin { public: CFighterSelectWin(); BYTE m_ab[0x9f8]; };  // 0x46a340
class CPointProjection  : public CGfxWin { public: CPointProjection();  BYTE m_ab[0x1a8]; };  // 0x47c5f0
class CDxMslDisplay     : public CGfxWin { public: CDxMslDisplay();     BYTE m_ab[0x214]; };  // 0x539460
class CDxTrails         : public CGfxWin { public: CDxTrails();         BYTE m_ab[0x948]; };  // 0x562b20
class CDxTgtShipWin     : public CGfxWin { public: CDxTgtShipWin();     BYTE m_ab[0x2b0]; };  // 0x557db0

extern CDxTrails*     g_pcTrails;        // 0x5e352c
extern CDxTgtShipWin* g_pcTgtShipWin;    // 0x5e3530
extern CGameWndMgr*   g_pcGameWndMgr;    // 0x6077a8

#endif
