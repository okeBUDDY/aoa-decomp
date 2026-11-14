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

#include "SceneLink.h"

// Member at scene +0x1a4 (ctor 0x448b90).
class CSceneNode;
class CSceneNodeList : public CPtrDList<CSceneNode>
{
public:
    CSceneNodeList();
    ~CSceneNodeList();
};

// 8-byte slot, 400 of them at scene +0xe4 (only the first 100 words are
// cleared each frame). UpdateActiveEntityList fills one per visible ship.
class CGameShip;
struct SSceneSlot
{
    DWORD      m_dwUnk00;
    CGameShip* m_pShip;              // +0x04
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

// Base of the in-game window classes the window manager holds
// (GfxCode window base, 0x511xxx).
class CGfxWin
{
public:
    virtual ~CGfxWin();
    virtual void Unknown1();
    virtual void Unknown2();
    virtual void Unknown3();
    virtual void Update();           // slot 4
    virtual void Draw();             // slot 5
    virtual void Unknown6();  virtual void Unknown7();  virtual void Unknown8();
    virtual void Unknown9();  virtual void Unknown10(); virtual void Unknown11();
    virtual void Unknown12(); virtual void Unknown13(); virtual void Unknown14();
    virtual void Unknown15(); virtual void Unknown16(); virtual void Unknown17();
    virtual void Unknown18(); virtual void Unknown19(); virtual void Unknown20();
    virtual void Unknown21(); virtual void Unknown22();
    virtual void Activate();         // slot 23

    void SetPos(int x, int y);       // 0x511440
    void SetSize(int iWidth, int iHeight);  // 0x5116b0
    void SetMinSize(int iWidth, int iHeight);   // 0x511a30 (+0x50/+0x54, then resizes)
    void Show(bool bShow);           // 0x511cc0
};

// AoAClientCode\OptionsDisplay.cpp (ctor 0x478240): the in-game options menu.
class CViewTarget;
class COptionsDisplay : public CGfxWin
{
public:
    COptionsDisplay();
    void Setup(CDx3DSurface* pc3D);                         // 0x478ad0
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
    void SetSystems(class CShipSystems* pcSystems);   // 0x40be90 (placeholder name)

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
    bool OnKeys(class CKeyMgr* pcKeys);      // 0x514680 true when a window took the keys
    void Unknown514940();            // 0x514940
    void Unknown514960();            // 0x514960
    void Unknown514980();            // 0x514980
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
    virtual void Unknown2();  virtual void Unknown3();  virtual void Unknown4();
    virtual void Unknown5();  virtual void Unknown6();  virtual void Unknown7();
    virtual void Unknown8();  virtual void Unknown9();  virtual void Unknown10();
    virtual void Unknown11(); virtual void Unknown12(); virtual void Unknown13();
    virtual void Unknown14(); virtual void Unknown15(); virtual void Unknown16();
    virtual void Unknown17();
    virtual void Setup();            // slot 18

    CDxTgtWin m_acWins[3];           // +0x20
};

// The chase camera (ctor 0x50d830). Placeholder layout.
class CChaseView
{
public:
    CChaseView();
    virtual void Update(DWORD dwNow);   // slot 0
    void TurnYaw(float fAngle, int iArg);     // 0x50d940
    void TurnPitch(float fAngle, int iArg);   // 0x50d9a0
    void TurnRoll(float fAngle, int iArg);    // 0x50da00

    BYTE       m_abUnk04[0x40];
    float      m_fPitch;             // +0x44
    float      m_fYaw;               // +0x48
    float      m_fRoll;              // +0x4c
    D3DVECTOR* m_pvEye;              // +0x50
    D3DVECTOR  m_vTarget;            // +0x54
    BYTE       m_abUnk60[0x28];
    float      m_fMinDist;           // +0x88
    float      m_fMaxDist;           // +0x8c
    BYTE       m_abUnk90[0x24];
    float      m_fDist;              // +0xb4
};

class CDxSurface;

// GfxCode window manager for the 2D overlays (ctor 0x4f1610).
class CGfx52fd60;
class CGfxWinMgr
{
public:
    CGfxWinMgr();
    virtual void Unknown0();
    virtual void SetTarget(CDxSurface* pcTarget);   // slot 1
    virtual bool OnKeys(class CKeyMgr* pcKeys);     // slot 2 true when a window took the keys
    virtual void SetGfx(CDx7Api* pcGfx);            // slot 3
    CGfxWin* Find(const char* pcName);              // 0x4f1b60
    void Add4f18c0(CGfx52fd60* pcWin, int iArg);    // 0x4f18c0
    void Unknown4f1f40();                           // 0x4f1f40
    void Unknown4f1f60();                           // 0x4f1f60
    void Unknown4f1f80();                           // 0x4f1f80

    BYTE m_ab[0x20];
};

// A target window (0x41xxxx; placeholder).
class CAoATgtWin
{
public:
    void Enable(bool bOn);           // 0x41ab20
    void GetRect(RECT* pRect);       // 0x41de20
};

// The target-window manager (ctor 0x41dff0, "CAoATgtWinMgr" in its log text).
class CAoAGame;
class CTgtWinMgr
{
public:
    CTgtWinMgr();
    virtual void Unknown0();
    virtual void Unknown1();
    virtual void Unknown2();
    virtual void SetGfx(CDx7Api* pcGfx);            // slot 3
    void Init(int iCount, CAoAGame* pcGame, class CArenaInfo* pcArena);   // 0x41e260

    CAoATgtWin* GetIndexedWin(long lIndex)
    {
        if (lIndex >= (long)m_cWins.GetCount())
        {
            g_cLog.Printf("(Error Check) CAoATgtWinMgr::GetIndexedWin: lIndex(%d) is out of range", lIndex);
            return NULL;
        }
        return m_cWins[lIndex];
    }

    BYTE                    m_abUnrecovered[0x30];  // +0x04
    CVarArray<CAoATgtWin*>  m_cWins;                // +0x34
    BYTE                    m_abUnrecovered1[0x14]; // +0x48
};
#include "../AoAIncludeCode/KeyMgr.hpp"
class CSceneEntityList  { public: CSceneEntityList();  BYTE m_ab[0x4c]; };    // 0x4c1200
class CGameShip;
class CGameSelf;
class CMissileAI                     // 0x4e3e90
{
public:
    CMissileAI();
    void Track(CGameSelf* pcSelf);   // 0x4e4bb0
    CGameShip* m_pTarget;            // +0x00 ship the missile is locked on
    BYTE m_ab[0xac];
};

// AoAClientCode\MentorDisplay.cpp (ctor 0x46eb00).
class CMentorDisplay : public CGfxWin
{
public:
    CMentorDisplay();
    void Setup(CDx3DSurface* pc3D);                         // 0x46f050
    void Draw(IDirect3DDevice7* piDevice, bool bScene);     // 0x470000

    // The display's drawable parts (placeholder names; each class sits in the
    // DirectXCode file named in its comment, going by nearby __FILE__ strings).
    class CPartA { public: void Draw(IDirect3DDevice7* piDevice); BYTE m_ab[0xa8]; };   // 0x52e0f0 (DxFVFBlock?)
    class CPartB { public: void Draw(IDirect3DDevice7* piDevice); BYTE m_ab[0x240]; };  // 0x5272f0 (DxDynamicMeshMgr?)
    class CPartC { public: void Draw(IDirect3DDevice7* piDevice); BYTE m_ab[0x290]; };  // 0x5627c0 (DxTrails?)
    class CPartD { public: void Draw(IDirect3DDevice7* piDevice); BYTE m_ab[0x6ec]; };  // 0x524440 (DxCenterAim?)

    DWORD m_bShown : 1;              // +0x004
    BYTE  m_abUnk008[0x10c];
    CDx3DSurface* m_pc3D;            // +0x114
    CPartA m_cPartA;                 // +0x118
    DWORD  m_dwTexture;              // +0x1c0 image handle for the image manager
    BYTE   m_abUnk1c4[0x30];
    CPartB m_cPartB;                 // +0x1f4
    CPartC m_cPartC;                 // +0x434
    CPartD m_cPartD;                 // +0x6c4
    class CMentorText* m_pcText;     // +0xdb0 (sizeof 0xdb4)
};
class CMentorText
{
public:
    void Update();                   // 0x46e850
};

// GfxCode\ExplosionHdlr.cpp (ctor 0x507920).
class CExplosionHdlr
{
public:
    CExplosionHdlr();
    void SetArg(DWORD dw) { m_dwArg = dw; }

    BYTE  m_abUnrecovered[0x20];
    DWORD m_dwUnk20;                 // +0x20 (from CDx7Api +0x25a4)
    DWORD m_dwArg;                   // +0x24
};

// The CGfxWin data in front of CTimeWinDx's secondary bases (0x10c bytes); the
// member-less CGfxWin above is an older view (see GfxCode\GfxWin.hpp).
class CGfxWinBody : public CGfxWin
{
public:
    DWORD m_bShown : 1;              // +0x004
    BYTE  m_abUnrecovered0[0x48];
    int   m_iMinWidth;               // +0x050 (SetMinSize)
    int   m_iMinHeight;              // +0x054
    BYTE  m_abUnrecovered0b[0x28];
    RECT  m_rcWindow;                // +0x080
    BYTE  m_abUnrecovered1[0x7c];
};

// What a window passes to IGfxNotify::OnNotify (placeholder layouts).
struct SGfxNotifySender
{
    DWORD m_dwUnk00;
    DWORD m_dwTag;                   // +0x04 low byte masked off when matched
};
struct SGfxScrollPos
{
    DWORD m_dwUnk00;
    int   m_iPos;                    // +0x04 thumb position
    DWORD m_dwUnk08;
    int   m_iThumb;                  // +0x0c thumb length
};
#define TIMEWIN_SCROLL_TAG 0x67890f00

// Generic notification interface (base vtable 0x59571c; slots 0 and 2-3 are
// empty two-argument stubs, slot 1 a three-argument stub). Placeholder names.
class IGfxNotify
{
public:
    virtual void Unknown0(DWORD dwA, DWORD dwB);
    virtual void Unknown1(DWORD dwA, DWORD dwB, DWORD dwC);
    virtual void Unknown2(DWORD dwA, DWORD dwB);
    // CTimeWinDx: scrolls when the sender's tag is the scroll bar's (0x482760)
    virtual void OnNotify(SGfxNotifySender* psSender, SGfxScrollPos* psPos);
};

// One-slot interface (CTimeWinDx vtable 0x595e34, slot 0x482f20). Placeholder.
class IGfxNotify2
{
public:
    virtual void Unknown0(DWORD dwA, DWORD dwB, DWORD dwC);
};

// A child panel of the roster window (ctor 0x512bc0, vtable 0x595e08, 0x164 bytes):
// CTimeWinDx keeps one as its scroll bar and 20 more as the roster's sections.
// Panels fade in or out over 200 ms (0x482300).
class CGfxPanel : public CGfxWin
{
public:
    BYTE  m_bShown : 1;              // +0x004 bit 0
    BYTE  m_byUnkBits4 : 7;
    BYTE  m_byUnk005;
    BYTE  m_byUnkBits6 : 4;
    BYTE  m_bHighlight : 1;          // +0x006 bit 4: drawn in the highlight colour
    BYTE  m_byUnkBits6b : 3;
    BYTE  m_byUnk007;
    BYTE  m_abUnrecovered0[0x78];
    RECT  m_rcWindow;                // +0x080
    BYTE  m_abUnrecovered1[0xc4];
    int   m_iFirstVertex;            // +0x154 the panel's vertices in CTimeWinDx::m_cRows
    DWORD m_dwFadeStart;             // +0x158 time the fade began, 0 = not started
    bool  m_bDirty;                  // +0x15c set while a fade or rebuild is pending
    DWORD m_bFadeOut;                // +0x160 1 after construction
};

// A text line of the roster window's lists (placeholder layout).
struct STimeWinLine
{
    DWORD m_adwUnk00[2];
    int   m_iText;                   // +0x08 -1 when scrolled out of view
    bool Unknown47d820(DWORD dwId);  // 0x47d820
};
// An entry of CTimeWinDx's second ID list (placeholder layout).
struct STimeWinGroup
{
    BYTE  m_abUnrecovered[0x30];
    BYTE  m_byKind;                  // +0x30
};
// The object CTimeWinDx::Refresh is told about (placeholder layout).
struct STimeWinSource
{
    BYTE  m_abUnrecovered[0x174];
    DWORD m_dwId;                    // +0x174 the key into CTimeWinDx::m_cLines
};

// Windows registered with the scene's window manager.
// The roster window: vtables 0x595e7c (primary), 0x595e38 (+0x10c), 0x595e34 (+0x110).
class CTimeWinDx : public CGfxWinBody, public IGfxNotify, public IGfxNotify2
{
public:
    CTimeWinDx();                    // 0x47dad0
    void Setup();                    // 0x47e040
    void Update(DWORD dwNow);        // 0x47f750
    void Draw(IDirect3DDevice7* piDevice);   // 0x483280
    void Restore();                  // 0x480eb0
    void SetSurface(CDx3DSurface* pc3D);   // 0x480b50
    void SetChatWin(CGfxChatWin* p) { m_pcChatWin = p; }

    void ScrollTo(SGfxScrollPos* psPos);     // 0x4824e0
    void Refresh(STimeWinSource* psSource);  // 0x47fbe0
    void UpdateThumb();              // 0x4823f0 sizes and places the scroll thumb
    void LayoutButtons(RECT* prc);   // 0x4819f0 places m_cButtons inside prc
    void Unknown47fc70(DWORD dwGroup, BYTE byKind);  // 0x47fc70
    void Unknown4813d0();            // 0x4813d0
    void Unknown481550();            // 0x481550
    void Unknown481ee0(DWORD dwNow); // 0x481ee0 rebuilds from the list's second section
    void Unknown482300(DWORD dwNow); // 0x482300 fades the TIMEWIN_PANEL_FADING panel in or out
    void Unknown480630(int iPanel, bool bOn);   // 0x480630
    // Turns m_bUnk434 on or off; on widens the window and shows panels 15 and 16 (placeholder name).
    void SetUnk434(bool bOn);        // 0x47f6a0

    // One textured quad batch (0x74 bytes).
    struct SItem
    {
        DWORD    m_dwTexture;        // +0x00 image handle
        CGfxList m_cList;            // +0x04
        int      m_iVertices;        // +0x6c
        bool     m_bShown;           // +0x70
    };

    CDx3DSurface* m_pc3D;            // +0x114
    CGfxChatWin* m_pcChatWin;        // +0x118
    CVarArray<SItem> m_cItems;       // +0x11c
    CGfxList m_cBackground;          // +0x130
    CGfxList m_cRows;                // +0x198
    DWORD m_dwGroup;                 // +0x200 key into m_cGroups (3 after construction)
    CGfxPanel m_cScrollBar;          // +0x204 (its m_bShown enables the highlight)
    unsigned int m_uHighlight;       // +0x368 item drawn 4 vertices longer
    CGfxList m_cFrame;               // +0x36c
    int   m_iUnk3d4;                 // +0x3d4 -1 after construction
    CDxTex m_cTexture;               // +0x3d8
    DWORD m_dwUnk430;                // +0x430
    bool  m_bUnk434;                 // +0x434
    int   m_iUnk438;                 // +0x438 0x10
    int   m_iUnk43c;                 // +0x43c 0x10
    int   m_iUnk440;                 // +0x440 4
    int   m_iUnk444;                 // +0x444
    int   m_iUnk448;                 // +0x448
    int   m_iLineHeight;             // +0x44c 10
    int   m_iUnk450;                 // +0x450 6
    int   m_iUnk454;                 // +0x454 8
    int   m_iUnk458;                 // +0x458
    int   m_iViewHeight;             // +0x45c
    int   m_iTrackTop;               // +0x460 0x11
    int   m_iUnk464;                 // +0x464 5
    int   m_iTrackLength;            // +0x468
    int   m_iThumbLength;            // +0x46c at least 20
    int   m_iTopLine;                // +0x470 first line in view
    int   m_iUnk474;                 // +0x474 0x80
    int   m_iUnk478;                 // +0x478 0x10
    int   m_iUnk47c;                 // +0x47c copied from m_iUnk440
    bool  m_bUnk480;                 // +0x480
    bool  m_bUnk481;                 // +0x481
    CVarArray<CGfxPanel> m_cPanels;  // +0x484 the roster's 20 sections (dtor 0x484e80 or 0x485120)
    CVarArray<CGfxWinBody> m_cButtons;       // +0x498 the scroll bar's three parts
    CVarArray<DWORD> m_cUnk4ac;      // +0x4ac simple copy
    CLinkIDList<STimeWinLine> m_cLines;      // +0x4c0 (dtor 0x5293c0)
    CVarArray<DWORD> m_cUnk4d0;      // +0x4d0
    CLinkIDList<STimeWinGroup> m_cGroups;    // +0x4e4 (dtor 0x5293c0)

    virtual void OnNotify(SGfxNotifySender* psSender, SGfxScrollPos* psPos);   // 0x482760
};
typedef char CGfxPanelSizeCheck[sizeof(CGfxPanel) == 0x164 ? 1 : -1];
typedef char CTimeWinDxSizeCheck[sizeof(CTimeWinDx) == 0x4f4 ? 1 : -1];
typedef char CDxTexSizeCheck[sizeof(CDxTex) == 0x58 ? 1 : -1];

// Sections of CTimeWinDx::m_cPanels with a role of their own.
enum
{
    TIMEWIN_PANEL_FADING   = 9,      // faded by Unknown482300 while dirty
    TIMEWIN_PANEL_THUMB    = 10,     // the scroll thumb (0x4823f0)
    TIMEWIN_PANEL_LIST     = 11,     // rebuilt by Unknown481ee0 while dirty
    TIMEWIN_PANEL_COUNT    = 20
};
class CPointProjWin     : public CGfxWin { public: CPointProjWin();     void SetTextMgr(CDxTextMgr* p);  /* 0x47d4b0 */  BYTE m_ab[0x184]; };  // 0x47d2e0
class CFighterSelectWin : public CGfxWin
{
public:
    CFighterSelectWin();
    BYTE  m_ab[0x254];
    float m_fJoySensitivity;         // +0x258 stick response curve (0.5 default)
    BYTE  m_ab25c[0x7a0];
};  // 0x46a340
class CPointProjection  : public CGfxWin
{
public:
    CPointProjection();              // 0x47c5f0
    void Setup(CDxTextMgr* pcText, CDxImageMgr* pcImages, CDx3DSurface* pc3D);   // 0x47c870
    BYTE m_ab[0x1a8];
};
class CDxMslDisplay     : public CGfxWin
{
public:
    CDxMslDisplay();                 // 0x539460
    void Setup();                    // 0x539a00
    void Set539c20(class CShipSystems* p);   // 0x539c20
    BYTE m_ab[0x214];
};
class CDxTrails         : public CGfxWin { public: CDxTrails();         BYTE m_ab[0x948]; };  // 0x562b20
class CDxTgtShipWin     : public CGfxWin
{
public:
    CDxTgtShipWin();
    void SetShip(class CShipSystems* pcSystems, class CGameShipLabel* pcLabel, int iArg);  // 0x558480
    BYTE m_ab[0x2b0];
};  // 0x557db0

extern CDxTrails*     g_pcTrails;        // 0x5e352c
extern CDxTgtShipWin* g_pcTgtShipWin;    // 0x5e3530
extern CGameWndMgr*   g_pcGameWndMgr;    // 0x6077a8

#endif
