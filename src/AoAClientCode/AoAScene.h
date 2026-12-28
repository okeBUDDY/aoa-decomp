// The 3D scene (AoA_Scene.cpp, ctor 0x44A730, sizeof 0x1C0).
#ifndef AOASCENE_H
#define AOASCENE_H

#include "DxCenterAim.hpp"
#include "PtrDList.hpp"
#include "VarArray.hpp"

class CPlayerLoginInfo;
struct SShipState;

class CAOAGfx;  // AoA_Gfx.hpp (included at the end)
class CDx7Api;

#include "GameWndMgr.hpp"

class CGfxChatWin;  // AoAGfxChatWin.hpp

#include "AoA_Input_Proc.hpp"

class CGameShip;
class CChaseView;       // ChaseView.hpp
class CDamageDisp;      // AoA_DamageDisp.hpp
class CDxMslDisplay;    // DxMslDisplay.hpp
class CDxTexShow;       // DxTexShow.hpp
class CDxTgtShipWin;    // DxTgtShipWin.hpp
class CDxTgtWinSet;     // DxTgtWin.hpp
class CExplosionHdlr;   // ExplosionHdlr.hpp
class CGameInfoDisp;    // AoA_GameInfoDisp.hpp
class CGfxWinMgr;       // GfxWinBase.hpp
class CJoyCfgWin;       // JoyCfgWinDx.hpp
class CMentorDisplay;   // MentorDisplay.hpp
class COptionsDisplay;  // OptionsDisplay.hpp
class CSpeedDisplay;    // SpeedDisplay.hpp
class CTimeWin;         // TimeWinDx.hpp
class CRadarDisplay;    // AoA_RadarDisp.hpp
class CRangeDisplay;    // AoA_RadarDisp.hpp
class CAoATgtWinMgr;    // AoA_TgtWinMgr.hpp
class CUserListDx;      // UserListDx.hpp
class CWinMgr;          // WinMgr.hpp
class CKeyMgr;          // KeyMgr.hpp
#include "AoA_PrefChange.hpp"
#include "GameView.hpp"
#include "MusicEngine.hpp"

class CGammaWin;         // GammaWin.hpp
class CGfxTxtWin;        // GfxTxtWin.hpp
class CGfxWinBase;       // GfxWinBase.hpp
class CUserListWin;      // AoA_UsrLstWin.hpp
class CSquadListWin;     // AoA_SquadListWin.hpp
class CShipSysMgrWin;    // ShipSysMgrWin.hpp
class CWeaponGroupDisp;  // AoA_WeaponGroup.hpp

// The text windows of the scene (CAOAScene::GetEntry), named after the titles
// they get
#define TEXTWIN_PLAYER_INFO 0u
#define TEXTWIN_DEBUG 1u
#define TEXTWIN_MESSAGES 2u  // "Arena Info Win", the messages in the middle
#define TEXTWIN_AHMED 3u     // "Ahmed's Debug:"

// The texts over the flight scene (CAOAScene::m_cSceneTexts)
#define SCENETEXT_BOUNTY 0u
#define SCENETEXT_FLAG 1u
#define SCENETEXT_INTERCEPT 2u
#define SCENETEXT_NO_DAMAGE 3u
#define SCENETEXT_VECTOR_LOCK 4u
#define SCENETEXT_COUNT 5u
#define SCENECOLOR_BOUNTY 0xFF00FF00u
#define SCENECOLOR_WARNING 0xFFFF0000u  // flag, intercept, no damage
#define SCENECOLOR_VECTOR_LOCK 0xFF637DE7u

// 8-byte slot, 400 of them at scene +0xE4 (only the first 100 words are
// cleared each frame). UpdateActiveEntityList fills one per visible ship.
struct SSceneSlot {
  WORD m_wX;            // +0x00 its place in the radar window
  WORD m_wY;            // +0x02
  CGameShip* m_pcShip;  // +0x04
};

// It acts on the keys and is told about the game's ships.
// VTABLE: AOA_2_8_0 0x59547C CGameView
// VTABLE: AOA_2_8_0 0x5954CC IKeyNotify
class CAOAScene : public IKeyNotify, public CGameView {
 public:
  CAOAScene();
  virtual ~CAOAScene();
  void RunUpdate(const char* pcExe, const char* pcPackedExe,
                 const char* pcTarget);  // 0x455230 (a client comm message)
  void Quit();          // 0x450DB0 starts the updater if there is an update
  void EndGame();       // inline in AoA_Scene.cpp
  void SaveSettings();  // 0x450F00 where the windows are
  bool RecallShipSettings(int iConfig);  // 0x452D50 (name from its log text)
  bool SaveShipSettings();               // 0x452E80
  CKeyMgr* GetKeyMgr() { return m_pcKeyMgr; }
  bool SaveKeymaps();  // 0x453680
  bool LoadKeymaps();  // 0x4539D0
  // the name of the settings of a set of windows, for the size of the display
  void GetConfigName(CStr& rcName,
                     const char* pcWindows);  // inline in AoA_Scene.cpp

  bool Frame();       // 0x44D410: one frame tick, false = rebuild
  void DrawFlight();  // 0x44D690 m_pfnDraw while flying
  void UpdateTime();  // 0x44BFC0
  // 0x44C090: the mouse, the network and the joystick, with the list of ships
  // between them
  // (its name and protected are ours: they give its static variables the place
  // in .bss that they have in all three builds)
 protected:
  bool TickScene();

 public:
  // inline in AoA_Scene.cpp: moves the view and the ships (name from its log
  // text)
  void UpdateActiveEntityList(class CPlayer* pcSelf, class CGfxObj* pcGfxObj);
  void AddMessageText(const char* pcText);  // 0x44EB70
  void MessageFrom(int iFrom, class CTargetFilter* pcTarget,
                   const char* pcText);      // 0x44ECC0
  void AddEntity(SShipState* psState);       // 0x44EF80
  bool SetPilotTarget(CGameShip* pcTarget);  // 0x4553B0
  void RefreshUserList();                    // 0x44F560
  void ShowServerLost();                     // 0x454D20 "Server Not Responding"
  void HideServerLost();            // 0x454D50 (after the server came back)
  void UpdateMusicEngine();         // 0x44BE00
  CDx7Api::SView* GetViewTarget();  // 0x44AEB0
  void Release();                   // 0x44AED0 (also the windowed-mode switch)
  bool SetupWorldMode();            // 0x44E040
  bool SetupFlightMode();           // 0x44DE30
  void SaveLoginInfo();             // 0x455950
  // whether rcName has no login file, or with bVersion one that an older
  // version wrote
  bool CheckLoginName(const CStr& rcName,
                      bool bVersion);  // 0x455500
  CAOAGfx* ActivateGfxEngine(int iDevice, int iMode,
                             bool bExclusive);  // 0x44B350
  bool Initialize();    // 0x44FDB0 (name from its log text)
  void LoadSettings();  // 0x454D70
  bool IsPilotOn();     // 0x4554F0 the autopilot flies
  void SetPilotRange(
      float fRange);  // 0x4554D0 (10 while the missile target is a dock)
  void SetMouseFlight(bool bOn);  // 0x44F140
  void UpdateDamageDisp();        // 0x44F5E0
  void SetMusicMood(int iMood);   // 0x455320 (name from its log text;
                                  // MUSICMOOD_*, or another mood)
  void SetupDamageWindow(
      CGameShip* pcObject);  // 0x44F600 only for the own ship
  // hands the controls to pcShip
  void InitPlayerShipControls(CGameShip* pcObject);  // 0x44EE80
  void StartMusic(bool bEnabled);                    // 0x455370
  void SaveKeymap(int iConfig);  // 0x453580 (name from its message; 0 when the
                                 // control settings close)
  // Turning m_bCursorMode on stops the turn and resets the guns; off recentres
  // the cursor.
  void SetCursorMode(bool bOn);  // 0x44F230
  void StoreShipSettings(
      int iConfig);  // expanded in AoA_Scene.cpp (name from its message)
  void RecallKeymap(
      int iConfig);         // inline in AoA_Scene.cpp (name from its log text)
  bool LoadShipSettings();  // 0x4532F0 (name from its log text)
#if AOA_VERSION >= AOA_2_9_2
  void UpdatePlayerInfo();  // 0x44CFA0
#endif
  void HandleMouse();      // 0x44F730 m_pfnMouse while flying
  void StationGameLoop();  // 0x44DDE0 (name from its log text)

  virtual void OnKeyDown(CKeyInfo* pcKey);  // 0x453BE0
  virtual void OnKeyUp(CKeyInfo* pcKey);    // 0x452B00
#if AOA_VERSION >= AOA_2_9_2
  virtual void OnAnyKeyDown(int iKey);  // picks from the warp menu
#endif
  // the game's ships; "leaving scene", "initializing player vessel" and so on
  // in the log
  virtual void OnObjectAllocated(CGameShip* pcShip);                // 0x44E370
  virtual void OnSelfAdded(CGameShip* pcShip, bool bSelf);          // 0x44E390
  virtual void OnObjectNameChanged(CGameShip* pcShip, bool bSelf);  // 0x44E3D0
  virtual void OnPlayerLoaded(CGameShip* pcShip, bool bSelf);       // 0x44E400
  virtual void OnObjectRemoved(CGameShip* pcShip);                  // 0x44E4B0
  virtual void OnSelfRemoved(CGameShip* pcShip, bool bSelf);        // 0x44E550
  virtual void OnVesselChanged(CGameShip* pcObject,
                               bool bSelf);                        // 0x44E640
  virtual void OnObjectGfxChanged(CGameShip* pcShip, bool bSelf);  // 0x44E800
  virtual void OnKtxParamChange(CGameShip* pcShip, bool bSelf);    // 0x44E990
#if AOA_VERSION >= AOA_2_9_2
  // told by CAOAWorld::RemoveObject itself (the name is from its log text)
  virtual void OnObjectDestroyed(CGameShip* pcShip, bool bSelf, bool bExplode);
#else
  virtual void OnObjectDied(CGameShip* pcShip, bool bSelf);  // 0x44E840
#endif
  virtual void OnSelfSpectates(CGameShip* pcShip, bool bSelf);  // 0x44E9D0

  // Loads the saved account details for pcLogin into pcInfo.
  bool LoadLoginInfo(CPlayerLoginInfo* pcInfo,
                     const char* pcLogin);  // 0x455C10

  // Input and activation, called from the game window procedure.
  void Restore();  // 0x44BCA0 restore surfaces and keys after reactivation
  void OnMouseButton(UINT uMsg);                        // 0x44F2C0
  void OnMouseWheel(unsigned int uDelta);               // 0x44F390
  void OnMouseMove(int x, int y);                       // 0x44F410
  void OnKey(UINT uMsg, WPARAM wParam, LPARAM lParam);  // 0x44F430
  // the timer that keeps the scene going while the window is not active
  void StartWakeupTimer();  // 0x454C30
  void EndWakeupTimer();    // 0x454CC0 (name from its log text)

  // the windows and displays that the scene owns
  CGfxTxtWin& GetEntry(int iEntry);  // inline in AoA_Scene.cpp
#if AOA_VERSION < AOA_2_9_2
  CAoATgtWinMgr* GetTgtWinMgr() { return m_pcTgtWinMgr; }
#endif
  CShipSysMgrWin* GetShipSysWin() { return m_pcShipSysWin; }
  CUserListDx* GetUserListDx() { return m_pcUserListDx; }
#if AOA_VERSION < AOA_2_9_2
  CTimeWin* GetTimeWin() { return m_pcTimeWin; }
#endif
  CGameWndMgr* GetWndMgr() { return m_pcWndMgr; }
  CSpeedDisplay* GetSpeedDisplay() { return m_pcSpeedDisplay; }
  CDxMslDisplay* GetMslDisplay() { return m_pcMslDisplay; }
  bool UsesTgtWinMgr() const { return m_bUseTgtWinMgr; }

  // Scene members start at +0x14 (scene offsets).
  DWORD m_dwUnusedA;  // +0x014
  void (
      CAOAScene::*m_pfnMouse)();   // +0x018 (pointer to member, like m_pfnDraw)
  void (CAOAScene::*m_pfnDraw)();  // +0x020 draws the 3D view each frame
#if AOA_VERSION >= AOA_2_9_2
  int m_iWarpMenu;    // +0x028 1 while the menu of a warp gate is open
  DWORD m_dwUnusedB;  // +0x02C
#else
  DWORD m_dwUnusedB;  // +0x028
#endif
  DWORD m_dwLastTick;     // +0x02C g_pcTime time of the last frame
  DWORD m_dwFrameTime;    // +0x030 ms since the last frame
  DWORD m_dwFrameCount;   // +0x034 frames drawn
  DWORD m_dwFps;          // +0x038 frames per second
  DWORD m_dwFpsTime;      // +0x03C when m_dwFps was last worked out
  DWORD m_dwFpsFrames;    // +0x040 m_dwFrameCount at that time
  DWORD m_dwRefreshTime;  // +0x044 last m_pcDamageDisp poll
  CStr m_cVersion;        // +0x048 "Ace of Angels v2.8.0"
  SRect m_rcVersion;      // +0x054 its place at the bottom right
#if AOA_VERSION >= AOA_2_9_2
  struct SWarpTarget* m_psWarpTargets;  // +0x068 of the menu
  int m_iWarpTargetCount;               // +0x06C
#endif
#define UPDATE_FILE_LEN 32
  char m_szUpdateExe[UPDATE_FILE_LEN];        // +0x064 program to run on exit
                                              // (updater)
  char m_szUpdatePackedExe[UPDATE_FILE_LEN];  // +0x084
  char m_szUpdateTarget[UPDATE_FILE_LEN];     // +0x0A4
  int m_iChaseFixed;    // +0x0C4 1: the spectator's view does not turn with the
                        // ship
  CInputProc m_cInput;  // +0x0C8
  SSceneSlot* m_pacSlots;            // +0x0E4 400 slots
  DWORD m_dwSlotCount;               // +0x0E8
  CChaseView* m_pcChaseView;         // +0x0EC
  int m_iWakeupTime;                 // +0x0F0 milliseconds
  UINT m_uWakeupTimer;               // +0x0F4 the main window's timer
  int m_iWakeups;                    // +0x0F8 how many want it
  int m_iLastThrottle;               // +0x0FC
  CVarArray<CGfxTxtWin> m_cEntries;  // +0x100
#if AOA_VERSION >= AOA_2_9_2
  CGfxTxtWin* m_pcWarpWin;  // +0x120
#endif
  CVarArray<unsigned int> m_cSceneTexts;  // +0x114 SCENETEXT_..
  CAOAGfx* m_pcGfx;                       // +0x128
  CGfxWinMgr* m_pcGfxWinMgr;              // +0x12C
#if AOA_VERSION < AOA_2_9_2
  CAoATgtWinMgr* m_pcTgtWinMgr;  // +0x130
#endif
  CWinMgr* m_pcWinMgr;        // +0x134
  CDxTgtWinSet* m_pcTgtWins;  // +0x138
#if AOA_VERSION < AOA_2_9_2
  CUserListWin* m_pcUserList;  // +0x13C
#endif
  CGfxChatWin* GetChatWin() { return m_pcChatWin; }
  CGfxChatWin* m_pcChatWin;            // +0x140
  CShipSysMgrWin* m_pcShipSysWin;      // +0x144
  CRadarDisplay* m_pcRadar;            // +0x148
  CRangeDisplay* m_pcMap;              // +0x14C
  CWeaponGroupDisp* m_pcWeaponGroups;  // +0x150
  CGameInfoDisp* m_pcTextPages;        // +0x154
  CDamageDisp* m_pcDamageDisp;         // +0x158 polled every 1.5 s while shown
  CSquadListWin* m_pcSquadList;        // +0x15C
  CGammaWin* m_pcScale;                // +0x160
  CExplosionHdlr* m_pcExplosions;      // +0x164
  CGfxWinBase* m_pcPlayerShipWin;      // +0x168
  CUserListDx* m_pcUserListDx;         // +0x16C
#if AOA_VERSION < AOA_2_9_2
  CTimeWin* m_pcTimeWin;  // +0x170
#endif
#if AOA_VERSION < AOA_2_8_2
  class CAutoPilot* m_pcPilot;  // +0x174
#endif
  CMentorDisplay* m_pcMentor;       // +0x178
  CKeyMgr* m_pcKeyMgr;              // +0x17C
  CGameWndMgr* m_pcWndMgr;          // +0x180
  bool m_bQuitting;                 // +0x184
  CMusicEngine* m_pcMusic;          // +0x188
  DWORD m_dwNextMood;               // +0x18C
  COptionsDisplay* m_pcOptions;     // +0x190
  CJoyCfgWin* m_pcJoyWin;           // +0x194
  CSpeedDisplay* m_pcSpeedDisplay;  // +0x198
#if AOA_VERSION >= AOA_2_9_2
  class CHealthDisplay* m_pcHealthDisplay;  // +0x19C
  class CHudDropList* m_pcHudList;          // +0x1A0
  CDxMslDisplay* m_pcMslDisplay;            // +0x1A4
  class CNavDisplay* m_pcNavDisplay;        // +0x1A8
  DWORD m_dwUnusedC;                        // +0x1AC
#else
  DWORD m_dwUnusedC;              // +0x19C
  CDxMslDisplay* m_pcMslDisplay;  // +0x1A0
#endif
  CPrefChange m_cPrefs;        // +0x1A4 the display settings
  bool m_bFlightModeActive;    // +0x1B4
  bool m_bMouseFlight;         // +0x1B5
  bool m_bCursorMode;          // +0x1B6
  bool m_bWasInSafeZone;       // +0x1B7
  bool m_bWasInHeatZone;       // +0x1B8
  bool m_bWasInRadiationZone;  // +0x1B9
  bool m_bUseTgtWinMgr;        // +0x1BA
#if AOA_VERSION < AOA_2_8_2
  DWORD m_dwUnusedD;  // +0x1BC
#endif

#if AOA_VERSION >= AOA_2_9_2
  void PresentWarpMenu(struct SWarpTarget* psTargets, int iCount);
  void SwitchToNewNebulae(const char* pcName);  // 2.9.2: 0x44F380
  void StopForWarp();
#endif
  void SetDefaultKeys();    // 0x451910
  void CreateViews();       // 0x452380 asks for the keys
  void CreateHud();         // 0x44F950
  void ResetHudDisplays();  // 0x450410 (name from its log text)
};

extern CAOAScene* g_pcScene;          // 0x5E3524
extern CDxTexShow* g_pcDxTexShow;     // 0x5E352C
extern CDxTgtShipWin* g_pcDxTgtShip;  // 0x5E3530
extern CGameWndMgr* g_pcGameWndMgr;   // 0x6077A8
// Shows pcText on the scene's message line if there is a scene (0x449CD0).
void ShowSceneMessage(const char* pcText);
// 0x449CF0 the timer of CAOAScene::StartWakeupTimer
VOID CALLBACK WakeupTimerProc(HWND hWnd, UINT uMsg, UINT uTimer, DWORD dwTime);

#include "AoA_Gfx.hpp"

#endif
