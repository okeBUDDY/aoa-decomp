// The 3D scene (AoA_Scene.cpp, ctor 0x44a730, sizeof 0x1c0). Class and base
// names are placeholders. Only what callers outside AoA_Scene.cpp need is here.
#ifndef AOASCENE_H
#define AOASCENE_H

#include "../UtilCode/VarArray.hpp"
#include "../UtilCode/PtrDList.hpp"
#include "../DirectXCode/Dx7Api.hpp"

class CPlayerLoginInfo;
class CSceneRefresh;
struct SShipState;

// Scene +0x14c: the arena size in map units. Placeholder.
class CSceneMap
{
public:
    BYTE m_abUnrecovered[0x194];
    int  m_iSizeX;                   // +0x194
    int  m_iSizeY;                   // +0x198
};

// The object the game unregisters as its warning-indicator listener
// (CAoAGame::m_pcWarningIndicatorNotify). It is the second base of CWarningIndicator,
// 0x58 bytes in. Placeholders.
class CWarningIndicatorBase
{
public:
    virtual ~CWarningIndicatorBase();
    BYTE m_abUnrecovered[0x54];
};
class CWarningNotify
{
public:
    virtual void OnMissile(class CGameShip* pcMissile, DWORD dwNow);    // slot 0 one was fired at the own ship (placeholder name)
    virtual void OnShipGone(class CGameShip* pcShip);      // slot 1 (placeholder name)
    // A ship came within warning range of the own ship (CAoAGame::Update4a7b40).
    virtual void OnShipInRange(class CGameShip* pcShip);   // slot 2
};
class CWarningIndicator : public CWarningIndicatorBase, public CWarningNotify
{
public:
    CWarningIndicator();             // 0x522b70 (0x2fc bytes)
    class CGameSelf* m_pcSelf;       // +0x5c
    BYTE m_abUnrecovered[0x29c];
};

class CAoAGfx;                       // AoA_Gfx.hpp (included at the end)
class CDx7Api;

// Scene +0x160: takes the login info's float at +0x28. Placeholder.
class CSceneScale
{
public:
    void Set(float fValue);          // 0x4ea220
};

#include "../GfxCode/GameWndMgr.hpp"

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
        : m_iUnk04(0), m_pSelf(this),
          m_dwId(((DWORD)this & 0xffffff) | 0x14000000)
    {
    }
    virtual ~CSceneObject();
    virtual void Unknown1();
    virtual void Unknown2(class CAoAGame* pcGame, DWORD dwArg);     // 0x455d10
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
    void Fn455230(const char* pcA, const char* pcB, const char* pcC);   // 0x455230 (a client comm message)
    void Fn450db0();                                                    // 0x450db0

    bool Frame();                    // 0x44d410: one frame tick, false = rebuild
    void DrawFlight();               // 0x44d690 m_pfnDraw while flying (placeholder name)
    void UpdateTime();               // 0x44bfc0
    bool UpdateActiveEntityList();   // 0x44c090 (name from its log text)
    void ShowMessage(const char* pcText);    // 0x44eb70
    void ShowChat(int iFrom, class CTargetFilter* pcTarget, const char* pcText);    // 0x44ecc0 (placeholder name)
    void AddEntity(SShipState* psState);     // 0x44ef80
    bool ClearMissileLock(int iArg);         // 0x4553b0
    void Update44f560();             // 0x44f560
    void Unknown454d20();            // 0x454d20 "Server Not Responding"
    void Unknown454d50();            // 0x454d50 (after the server came back)
    void Update44be00();             // 0x44be00
    CDx7Api::SView* GetViewTarget(); // 0x44aeb0
    void Release();                  // 0x44aed0 (also the windowed-mode switch)
    void PrepareArena();             // 0x44e040
    void StartOffline();             // 0x44de30
    void OnConnected();              // 0x455950
    bool CheckLoginName(CStr* pcName, int iWhich);  // 0x455500
    CAoAGfx* ActivateGfxEngine(int iDevice, int iMode, bool bExclusive);  // 0x44b350
    void InitWindows();              // 0x44fdb0
    void Unknown454d70();            // 0x454d70
    void Fn4554d0(float fArg);       // 0x4554d0 (10 while the missile target is a dock)
    void Set44f140(bool bArg);       // 0x44f140
    void Fn44f5e0();                 // 0x44f5e0
    void Fn455320(int iArg);         // 0x455320 (6 while in a safe zone)
    void SetupDamageWindow(CGameShip* pcShip);   // 0x44f600 only for the own ship
    // hands the controls to pcShip (log "CAOAScene::InitPlayerShipControl")
    void InitPlayerShipControl(CGameShip* pcShip);   // 0x44ee80
    void SetUnk455370(bool bArg);    // 0x455370
    void Fn453580(int iArg);         // 0x453580 (0 when the control settings close)
    // Turning m_bUnk1b6 on stops the turn and resets the guns; off recentres the cursor.
    void SetUnk1b6(bool bOn);        // 0x44f230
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
    void (CAoAScene::*m_pfnUnk18)();      // +0x018 (pointer to member, like m_pfnDraw)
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
    CSceneWinMgr*       m_pcGfxWinMgr;      // +0x12c
    CTgtWinMgr*       m_pcTgtWinMgr;      // +0x130
    CWinMgr*          m_pcWinMgr;         // +0x134
    CDxTgtWinSet*     m_pcTgtWins;        // +0x138
    DWORD             m_dwUnk13c;         // +0x13c
    CGfxChatWin* GetChatWin() { return m_pcChatWin; }
    CGfxChatWin*      m_pcChatWin;        // +0x140
    DWORD             m_adwUnk144[2];     // +0x144
    CSceneMap*        m_pcMap;            // +0x14c
    DWORD             m_adwUnk150[2];     // +0x150
    CSceneRefresh*    m_pcRefresh;        // +0x158 polled every 1.5 s while shown
    DWORD             m_dwUnk15c;         // +0x15c
    CSceneScale*      m_pcScale;          // +0x160
    CExplosionHdlr*   m_pcExplosions;     // +0x164
    DWORD             m_dwUnk168;         // +0x168
    CTimeWinDx*       m_pcTimeWin;        // +0x16c
    CPointProjWin*    m_pcPointProjWin;   // +0x170
    class CAutoPilot* m_pcPilot;          // +0x174
    CMentorDisplay*   m_pcMentor;         // +0x178
    CKeyMgr*          m_pcKeyMgr;         // +0x17c
    CGameWndMgr*      m_pWndMgr;          // +0x180
    bool              m_bUnk184;          // +0x184
    CMusicEngine* m_pcMusic;              // +0x188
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
// Shows pcText on the scene's message line if there is a scene (0x449cd0).
void ShowSceneMessage(const char* pcText);

#include "AoA_Gfx.hpp"

#endif
