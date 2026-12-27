// The 3D scene (AoA_Scene.cpp, ctor 0x44a730, sizeof 0x1c0). Class and base
// names are placeholders. Only what callers outside AoA_Scene.cpp need is here.
#ifndef AOASCENE_H
#define AOASCENE_H

#include "../UtilCode/VarArray.hpp"
#include "../UtilCode/PtrDList.hpp"
#include "../DirectXCode/DxCenterAim.hpp"

class CPlayerLoginInfo;
struct SShipState;

class CAoAGfx;                       // AoA_Gfx.hpp (included at the end)
class CDx7Api;

#include "../GfxCode/GameWndMgr.hpp"

#include "AoASceneParts.h"
#include "AoA_PrefChange.hpp"
#include "../AoAIncludeCode/GameView.hpp"

class CGammaWin;                     // GammaWin.hpp
class CGfxTxtWin;                    // GfxTxtWin.hpp
class CGfxWinBase;                   // GfxWinBase.hpp
class CUserListWin;                  // AoA_UsrLstWin.hpp
class CSquadListWin;                 // AoA_SquadListWin.hpp
class CShipSysMgrWin;                // ShipSysMgrWin.hpp
class CWeaponGroupDisp;              // AoA_WeaponGroup.hpp

// It acts on the keys and is told about the game's ships.
class CAoAScene : public IKeyNotify, public CGameView
{
public:
    CAoAScene();
    virtual ~CAoAScene();
    void Fn455230(const char* pcA, const char* pcB, const char* pcC);   // 0x455230 (a client comm message)
    void Quit();                     // 0x450db0 starts the updater if there is an update (placeholder name)
    void EndGame();                  // inline in AoA_SceneSetup.cpp (placeholder name)
    void SaveSettings();             // 0x450f00 where the windows are (placeholder name)
    bool RecallShipSettings(int iConfig);   // 0x452d50 (name from its log text)
    bool SaveShipSettings();         // 0x452e80 (placeholder name)
    CKeyMgr* GetKeyMgr() { return m_pcKeyMgr; }
    bool SaveKeymaps();              // 0x453680 (placeholder name)
    bool LoadKeymaps();              // 0x4539d0 (placeholder name)
    // the name of the settings of a set of windows, for the size of the display
    void GetConfigName(CStr& rcName, const char* pcWindows);    // inline in AoA_SceneSetup.cpp

    bool Frame();                    // 0x44d410: one frame tick, false = rebuild
    void DrawFlight();               // 0x44d690 m_pfnDraw while flying (placeholder name)
    void UpdateTime();               // 0x44bfc0
    bool UpdateActiveEntityList();   // 0x44c090 (name from its log text)
    // inline in AoA_Scene.cpp: moves the view and the ships (placeholder name)
    void UpdateShips(class CGameSelf* pcSelf, class CGameShipLabel* pcLabel);
    void ShowMessage(const char* pcText);    // 0x44eb70
    void ShowChat(int iFrom, class CTargetFilter* pcTarget, const char* pcText);    // 0x44ecc0 (placeholder name)
    void AddEntity(SShipState* psState);     // 0x44ef80
    bool SetPilotTarget(CGameShip* pcTarget);    // 0x4553b0 (placeholder name)
    void Update44f560();             // 0x44f560
    void Unknown454d20();            // 0x454d20 "Server Not Responding"
    void Unknown454d50();            // 0x454d50 (after the server came back)
    void Update44be00();             // 0x44be00
    CDx7Api::SView* GetViewTarget(); // 0x44aeb0
    void Release();                  // 0x44aed0 (also the windowed-mode switch)
    bool PrepareArena();             // 0x44e040 (log text: "SetupWorldMode")
    // log text: "SetupFlightMode"
    bool StartOffline();             // 0x44de30
    void SaveLoginInfo();            // 0x455950 (placeholder name)
    // whether rcName has no login file, or with bVersion one that an older version wrote
    bool CheckLoginName(const CStr& rcName, bool bVersion);  // 0x455500 (placeholder name)
    CAoAGfx* ActivateGfxEngine(int iDevice, int iMode, bool bExclusive);  // 0x44b350
    bool Initialize();               // 0x44fdb0 (name from its log text)
    void LoadSettings();            // 0x454d70
    bool IsPilotOn();                // 0x4554f0 the autopilot flies (placeholder name)
    void Fn4554d0(float fArg);       // 0x4554d0 (10 while the missile target is a dock)
    void Set44f140(bool bArg);       // 0x44f140
    void Fn44f5e0();                 // 0x44f5e0
    void SetMusicMood(int iMood);    // 0x455320 (name from its log text; 6 while in a safe zone)
    void SetupDamageWindow(CGameShip* pcShip);   // 0x44f600 only for the own ship
    // hands the controls to pcShip (log "CAOAScene::InitPlayerShipControl")
    void InitPlayerShipControl(CGameShip* pcShip);   // 0x44ee80
    void SetUnk455370(bool bArg);    // 0x455370
    void SaveKeymap(int iConfig);   // 0x453580 (name from its message; 0 when the control settings close)
    // Turning m_bUnk1b6 on stops the turn and resets the guns; off recentres the cursor.
    void SetUnk1b6(bool bOn);        // 0x44f230
    void StoreShipSettings(int iConfig);     // inline in AoA_SceneSetup.cpp (name from its message)
    void RecallKeymap(int iConfig);  // inline in AoA_SceneSetup.cpp (name from its log text)
    bool LoadShipSettings();         // 0x4532f0 (name from its log text)
    void Fn44f730();                 // 0x44f730 m_pfnUnk18 while flying
    void StationGameLoop();          // 0x44dde0 (name from its log text)

    virtual void OnKeyDown(CKeyInfo* pcKey);                    // 0x453be0
    virtual void OnKeyUp(CKeyInfo* pcKey);                      // 0x452b00
    // the game's ships; "leaving scene", "initializing player vessel" and so on in the log
    virtual void OnEvent1(CGameShip* pcShip);                   // 0x44e370
    virtual void OnEvent2(CGameShip* pcShip, bool bSelf);       // 0x44e390
    virtual void OnEvent6(CGameShip* pcShip, bool bSelf);       // 0x44e3d0
    virtual void OnEvent4(CGameShip* pcShip, bool bSelf);       // 0x44e400
    virtual void OnEvent7(CGameShip* pcShip);                   // 0x44e4b0
    virtual void OnEvent8(CGameShip* pcShip, bool bSelf);       // 0x44e550
    virtual void OnEvent9(CGameShip* pcShip, bool bSelf);       // 0x44e640
    virtual void OnEvent10(CGameShip* pcShip, bool bSelf);      // 0x44e800
    virtual void OnEvent12(CGameShip* pcShip, bool bSelf);      // 0x44e990 "OnKtxParamChange"
    virtual void OnEvent11(CGameShip* pcShip, bool bSelf);      // 0x44e840
    virtual void OnEvent13(CGameShip* pcShip, bool bSelf);      // 0x44e9d0

    // Loads the saved account details for pcLogin into pcInfo.
    bool LoadLoginInfo(CPlayerLoginInfo* pcInfo, const char* pcLogin);   // 0x455c10

    // Input and activation, called from the game window procedure.
    void Restore();                  // 0x44bca0 restore surfaces and keys after reactivation
    void OnMouseButton(UINT uMsg);   // 0x44f2c0
    void OnMouseWheel(unsigned int uDelta);  // 0x44f390
    void OnMouseMove(int x, int y);  // 0x44f410
    void OnKey(UINT uMsg, WPARAM wParam, LPARAM lParam);   // 0x44f430
    // the timer that keeps the scene going while the window is not active
    void StartWakeupTimer();         // 0x454c30 (placeholder name)
    void EndWakeupTimer();           // 0x454cc0 (name from its log text)

    // the windows and displays that the scene owns (placeholder names)
    CGfxTxtWin& GetEntry(int iEntry);         // inline in AoA_SceneSetup.cpp
    CTgtWinMgr* GetTgtWinMgr() { return m_pcTgtWinMgr; }
    CShipSysMgrWin* GetShipSysWin() { return m_pcShipSysWin; }
    CUserListDx* GetUserListDx() { return m_pcUserListDx; }
    CPointProjWin* GetPointProjWin() { return m_pcPointProjWin; }
    CGameWndMgr* GetWndMgr() { return m_pWndMgr; }
    CPointProjection* GetPointProj() { return m_pcPointProj; }
    CDxMslDisplay* GetMslDisplay() { return m_pcMslDisplay; }
    bool IsUnk1ba() const { return m_bUnk1ba; }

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
    CStr         m_cVersion;              // +0x048 "Ace of Angels v2.8.0"
    SRect        m_rcVersion;             // +0x054 its place at the bottom right
    char         m_szUpdateExe[32];       // +0x064 program to run on exit (updater)
    char         m_szUpdateArg1[32];      // +0x084
    char         m_szUpdateArg2[32];      // +0x0a4
    int          m_iUnkC4;                // +0x0c4
    CInputProc   m_cInput;                // +0x0c8
    SSceneSlot*  m_pacSlots;              // +0x0e4 100 slots
    DWORD        m_dwUnkE8;               // +0x0e8
    CChaseView*  m_pcChaseView;           // +0x0ec
    int          m_iUnkF0;                // +0x0f0
    UINT         m_uWakeupTimer;          // +0x0f4 the main window's timer
    int          m_iWakeups;              // +0x0f8 how many want it
    int          m_iUnkFC;                // +0x0fc
    CVarArray<CGfxTxtWin>  m_cEntries;    // +0x100
    CVarArray<unsigned int> m_cDwords;    // +0x114 text ids
    CAoAGfx*          m_pcGfx;            // +0x128
    CGfxWinMgr*       m_pcGfxWinMgr;      // +0x12c
    CTgtWinMgr*       m_pcTgtWinMgr;      // +0x130
    CWinMgr*          m_pcWinMgr;         // +0x134
    CDxTgtWinSet*     m_pcTgtWins;        // +0x138
    CUserListWin*     m_pcUserList;       // +0x13c
    CGfxChatWin* GetChatWin() { return m_pcChatWin; }
    CGfxChatWin*      m_pcChatWin;        // +0x140
    CShipSysMgrWin*   m_pcShipSysWin;     // +0x144
    CRadarDisplay*    m_pcRadar;          // +0x148
    CRangeDisplay*    m_pcMap;            // +0x14c
    CWeaponGroupDisp* m_pcWeaponGroups;   // +0x150
    CGameInfoDisp*    m_pcTextPages;      // +0x154
    CDamageDisp*      m_pcRefresh;        // +0x158 polled every 1.5 s while shown
    CSquadListWin*    m_pcSquadList;      // +0x15c
    CGammaWin*      m_pcScale;          // +0x160
    CExplosionHdlr*   m_pcExplosions;     // +0x164
    CGfxWinBase*      m_pcUnk168;         // +0x168
    CUserListDx*      m_pcUserListDx;      // +0x16c
    CPointProjWin*    m_pcPointProjWin;   // +0x170
    class CAutoPilot* m_pcPilot;          // +0x174
    CMentorDisplay*   m_pcMentor;         // +0x178
    CKeyMgr*          m_pcKeyMgr;         // +0x17c
    CGameWndMgr*      m_pWndMgr;          // +0x180
    bool              m_bUnk184;          // +0x184
    CMusicEngine* m_pcMusic;              // +0x188
    DWORD             m_dwUnk18c;         // +0x18c
    COptionsDisplay*  m_pcOptions;        // +0x190
    CJoyCfgWin*       m_pcJoyWin;         // +0x194
    CPointProjection* m_pcPointProj;      // +0x198
    DWORD             m_dwUnk19c;         // +0x19c
    CDxMslDisplay*    m_pcMslDisplay;     // +0x1a0
    CPrefChange       m_cPrefs;           // +0x1a4 the display settings
    bool              m_bUnk1b4;          // +0x1b4
    bool              m_bUnk1b5;          // +0x1b5
    bool              m_bUnk1b6;          // +0x1b6
    bool              m_bUnk1b7;          // +0x1b7
    bool              m_bUnk1b8;          // +0x1b8
    bool              m_bUnk1b9;          // +0x1b9
    bool              m_bUnk1ba;          // +0x1ba
    DWORD             m_dwUnk1bc;         // +0x1bc

    void SetDefaultKeys();           // 0x451910 (placeholder name)
    void CreateViews();              // 0x452380 asks for the keys
    void CreateHud();                // 0x44f950
    void ResetHudDisplays();         // 0x450410 (name from its log text)
};

extern CAoAScene* g_pScene;          // 0x5e3524
// Shows pcText on the scene's message line if there is a scene (0x449cd0).
void ShowSceneMessage(const char* pcText);
// 0x449cf0 the timer of CAoAScene::StartWakeupTimer
VOID CALLBACK WakeupTimerProc(HWND hWnd, UINT uMsg, UINT uTimer, DWORD dwTime);

#include "AoA_Gfx.hpp"

#endif
