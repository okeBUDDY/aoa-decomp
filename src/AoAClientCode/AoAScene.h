// The 3D scene (AoA_Scene.cpp, ctor 0x44a730, sizeof 0x1c0). Class and base
// names are placeholders. Only what callers outside AoA_Scene.cpp need is here.
#ifndef AOASCENE_H
#define AOASCENE_H

#include "../UtilCode/VarArray.hpp"
#include "../UtilCode/PtrDList.hpp"

class CPlayerLoginInfo;
class CSceneRefresh;

// The object the game unregisters as its warning-indicator listener
// (CAoAGame::m_pWarningNotify). It is the second base of CWarningIndicator,
// 0x58 bytes in. Placeholders.
class CWarningIndicatorBase
{
public:
    BYTE m_abUnrecovered[0x58];
};
class CWarningNotify
{
public:
    DWORD m_dwUnrecovered;
};
class CWarningIndicator : public CWarningIndicatorBase, public CWarningNotify
{
};

// The game's Direct3D layer (AoA_Gfx.cpp, ctor 0x43a2a0, 0x4694 bytes; the
// scene owns it as m_pcGfx and publishes it as g_pDx7Api). Its first base is
// really CDx7Api (m_bCaptureMouse is CDx7Api::m_bActive, Unknown1 is
// Shutdown), but CDx7Api's own layout still runs past +0x24e8, where this class
// has a second base, so the two are kept apart until that is reconciled.
class CSceneViewBase
{
public:
    virtual void Unknown0();
    virtual void Unknown1();         // called by CAoAScene::Release

    void DrawCursor(int x, int y, int iArg);   // 0x440d90 (AoA_Gfx.cpp)

    BYTE m_abUnrecovered0[0x24c1];   // +0x0004
    bool m_bCaptureMouse;            // +0x24c5 confine the mouse to the window while active
    BYTE m_abUnrecovered1[0x22];     // +0x24c6
};

// Second base of the Direct3D layer, at +0x24e8. Placeholder.
class CViewTarget
{
public:
    BYTE  m_abUnrecovered0[0x170];
    DWORD m_dwExplosionArg;          // +0x2658 handed to the explosion handler
    BYTE  m_abUnrecovered1[0x644];
};

class CDx7Api;

class CAoAGfx : public CSceneViewBase, public CViewTarget
{
public:
    CAoAGfx();                       // 0x43a2a0

    // The same object seen as the generic Direct3D layer (see above).
    CDx7Api* AsDx7Api() { return reinterpret_cast<CDx7Api*>(this); }

    CWarningIndicator* m_pWarning;   // +0x2ca0
    BYTE m_abUnrecovered[0x19f0];    // +0x2ca4
};

// Window manager for the in-game windows (scene +0x180). Placeholder.
class CGameWndMgr
{
public:
    CGameWndMgr();                   // 0x50e4c0
    void OnMove(int x, int y);       // 0x50e7c0

    void Tick();                     // 0x50e870

    BYTE m_abUnrecovered0[0x10];
    int  m_iCursorX;                 // +0x10
    int  m_iCursorY;                 // +0x14
    BYTE m_abUnrecovered1[0x64];
    bool m_bShowCursor;              // +0x7c draw the cursor over the 3D view
    int  m_iUnk80;                   // +0x80 (the scene sets 1000)
    BYTE m_abUnrecovered2[0x10];
};

// First base: vtable only (0x5954cc, 2 slots).
class CSceneIface
{
public:
    virtual void Unknown0();
    virtual void Unknown1();
};

// Second base at +4 (vtable 0x59547c, 22 slots). Owns the virtual destructor,
// so deleting a scene goes through this subobject.
class CSceneObject
{
public:
    CSceneObject()
    {
        m_pSelf = this;
        m_iUnk04 = 0;
        m_dwId = ((DWORD)this & 0xffffff) | 0x14000000;
    }
    virtual ~CSceneObject();
    virtual void Unknown1();
    virtual void Unknown2();
    virtual void Unknown3();
    virtual void Unknown4(int iArg);

    int           m_iUnk04;          // +0x04 (from the subobject)
    CSceneObject* m_pSelf;           // +0x08
    DWORD         m_dwId;            // +0x0c (address bits | 0x14000000)
};

#include "AoASceneParts.h"

class CAoAScene : public CSceneIface, public CSceneObject
{
public:
    CAoAScene();
    virtual ~CAoAScene();

    bool Frame();                    // 0x44d410: one frame tick, false = rebuild
    void UpdateTime();               // 0x44bfc0
    bool ProcessInput();             // 0x44c090
    CViewTarget* GetViewTarget();    // 0x44aeb0
    void Release();                  // 0x44aed0 (also the windowed-mode switch)
    void PrepareArena();             // 0x44e040
    void StartOffline();             // 0x44de30
    void OnConnected();              // 0x455950
    void EnterGraphicsMode(int iDevice, int iMode, bool bFullScreen);   // 0x44b350
    void SetUnk455370(bool bArg);    // 0x455370
    // Loads the saved account details for pcLogin into pcInfo.
    bool LoadLoginInfo(CPlayerLoginInfo* pcInfo, const char* pcLogin);   // 0x455c10

    // Input and activation, called from the game window procedure.
    void Restore();                  // 0x44bca0 restore surfaces and keys after reactivation
    void OnMouseButton(UINT uMsg);   // 0x44f2c0
    void OnMouseWheel(unsigned int uDelta);  // 0x44f390
    void OnMouseMove(int x, int y);  // 0x44f410
    void OnKey(UINT uMsg, WPARAM wParam, LPARAM lParam);   // 0x44f430
    void Deactivate();               // 0x454c30
    void Activate();                 // 0x454cc0

    // Scene members start at +0x14 (scene offsets).
    DWORD        m_dwUnk14;               // +0x014
    DWORD        m_adwUnk18[2];           // +0x018
    void (CAoAScene::*m_pfnDraw)();       // +0x020 draws the 3D view each frame
    DWORD        m_dwUnk28;               // +0x028
    DWORD        m_dwLastTick;            // +0x02c g_pTimer time of the last frame
    DWORD        m_dwFrameTime;           // +0x030 ms since the last frame
    DWORD        m_dwFrameCount;          // +0x034 frames drawn
    DWORD        m_dwFps;                 // +0x038 frames per second
    DWORD        m_dwFpsTime;             // +0x03c when m_dwFps was last worked out
    DWORD        m_dwFpsFrames;           // +0x040 m_dwFrameCount at that time
    DWORD        m_dwRefreshTime;         // +0x044 last m_pcRefresh poll
    CSceneList   m_cList48;               // +0x048
    DWORD        m_adwUnk54[4];           // +0x054
    char         m_szUpdateExe[32];       // +0x064 program to run on exit (updater)
    char         m_szUpdateArg1[32];      // +0x084
    char         m_szUpdateArg2[32];      // +0x0a4
    int          m_iUnkC4;                // +0x0c4
    CSceneTimer  m_cTimerC8;              // +0x0c8
    SSceneSlot*  m_pacSlots;              // +0x0e4 100 slots
    DWORD        m_dwUnkE8;               // +0x0e8
    CChaseView*  m_pcChaseView;           // +0x0ec
    int          m_iUnkF0;                // +0x0f0
    DWORD        m_dwUnkF4;               // +0x0f4
    DWORD        m_dwUnkF8;               // +0x0f8
    int          m_iUnkFC;                // +0x0fc
    CVarArray<CSceneEntry> m_cEntries;    // +0x100
    CVarArray<DWORD>       m_cDwords;     // +0x114
    CAoAGfx*          m_pcGfx;            // +0x128
    CGfxWinMgr*       m_pcGfxWinMgr;      // +0x12c
    CTgtWinMgr*       m_pcTgtWinMgr;      // +0x130
    CWinMgr*          m_pcWinMgr;         // +0x134
    CDxTgtWinSet*     m_pcTgtWins;        // +0x138
    DWORD             m_dwUnk13c;         // +0x13c
    CGfxChatWin*      m_pcChatWin;        // +0x140
    DWORD             m_adwUnk144[5];     // +0x144
    CSceneRefresh*    m_pcRefresh;        // +0x158 polled every 1.5 s while shown
    DWORD             m_adwUnk15c[2];     // +0x15c
    CExplosionHdlr*   m_pcExplosions;     // +0x164
    DWORD             m_dwUnk168;         // +0x168
    CTimeWinDx*       m_pcTimeWin;        // +0x16c
    CPointProjWin*    m_pcPointProjWin;   // +0x170
    CMissileAI*       m_pcMissileAI;      // +0x174
    CMentorDisplay*   m_pcMentor;         // +0x178
    CKeyMgr*          m_pcKeyMgr;         // +0x17c
    CGameWndMgr*      m_pWndMgr;          // +0x180
    bool              m_bUnk184;          // +0x184
    CSceneEntityList* m_pcEntities;       // +0x188
    DWORD             m_dwUnk18c;         // +0x18c
    COptionsDisplay*  m_pcOptions;        // +0x190
    CFighterSelectWin* m_pcFighterSelect; // +0x194
    CPointProjection* m_pcPointProj;      // +0x198
    DWORD             m_dwUnk19c;         // +0x19c
    CDxMslDisplay*    m_pcMslDisplay;     // +0x1a0
    CSceneNodeList    m_cNodes;           // +0x1a4
    bool              m_bUnk1b4;          // +0x1b4
    bool              m_bUnk1b5;          // +0x1b5
    bool              m_bUnk1b6;          // +0x1b6
    bool              m_bUnk1b7;          // +0x1b7
    bool              m_bUnk1b8;          // +0x1b8
    bool              m_bUnk1b9;          // +0x1b9
    bool              m_bUnk1ba;          // +0x1ba
    DWORD             m_dwUnk1bc;         // +0x1bc

    void CreateViews();              // 0x452380
    void CreateHud();                // 0x44f950
};

extern CAoAScene* g_pScene;          // 0x5e3524

#endif
