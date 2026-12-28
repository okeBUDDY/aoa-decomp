// D:\dv\aoa\src\AoAClientCode\AoA_Scene.cpp (ctor 0x44A730 onward).
// The include order follows from the places of its inline functions
// (docs/pch.md).
// clang-format off: the headers need each other in this order
#include "Str.hpp"
#include "WinTypes.hpp"
#include "LogFile.hpp"
#include "Timer.hpp"
#include <math.h>
#include "Dx3DSurface.hpp"
#include "GfxWinBase.hpp"
#include "DxFVF.hpp"
#include "GfxTxtWin.hpp"
#include "GdiFont.hpp"
#include "GfxWin.hpp"
#include "DataStream.hpp"
#include "Dx7Api.hpp"
#include "AoAScene.h"
// clang-format on
#include <fstream.h>
#include "AOAStationDlg.h"
#include "AoAAssert.hpp"
#include "AoAClient.h"
#include "AoAGame.h"
#include "AoAGfxChatWin.hpp"
#include "AoA_DamageDisp.hpp"
#include "AoA_DispMgr.hpp"
#include "AoA_GameInfoDisp.hpp"
#include "AoA_Gunshot.hpp"
#include "AoA_InfoWin.hpp"
#include "AoA_RadarDisp.hpp"
#include "AoA_SquadListWin.hpp"
#include "AoA_TgtWinMgr.hpp"
#include "AoA_UsrLstWin.hpp"
#include "AoA_WeaponGroup.hpp"
#include "AutoPilot.hpp"
#include "ChatMsg.h"
#include "ClientComm.h"
#include "DataFile.hpp"
#include "DxGunHeatDisplay.hpp"
#include "DxMslDisplay.hpp"
#include "DxShotHit.hpp"
#include "DxTexShow.hpp"
#include "DxTgtShipWin.hpp"
#include "DxTgtWin.hpp"
#include "DxTrails.hpp"
#include "ExplosionHdlr.hpp"
#include "GammaWin.hpp"
#include "GfxSlider.hpp"
#include "TerrainNames.hpp"
#if AOA_VERSION >= AOA_2_8_2
#include "HyBattle.hpp"
#endif
#include "JoyCfgWinDx.hpp"
#include "Joystick.hpp"
#include "KeyActions.hpp"
#include "KeyInfo.hpp"
#if AOA_VERSION >= AOA_2_9_2
#include "Collisions.hpp"
#include "Localization.hpp"
#include "MissionProcessHdlr.hpp"
#include "WingmanHdlr.hpp"
// not used here; the place of three hidden flags in .bss shows that it or a
// header that needs it was here
#include <string>
#endif
#include "MentorDisplay.hpp"
#include "MusicEngine.hpp"
#include "OptionsDisplay.hpp"
#include "PlayerLoginInfo.hpp"
#include "PracticeDrones.hpp"
#include "ResMgr.hpp"
#include "ShipSysMgrWin.hpp"
#if AOA_VERSION >= AOA_2_9_2
#include "HealthDisplay.hpp"
#include "NavDisplay.hpp"
#endif
#include "SpeedDisplay.hpp"
#include "TargetBase.hpp"
#include "TimeWinDx.hpp"
#include "UserListDx.hpp"
#include "WinMgr.hpp"
#include "ZoneHandler.hpp"
#include "aoa_sound.hpp"

#define WAKEUP_PERIOD 66       // ms between two wake-ups in the background
#define HULL_LOST_LEVEL 0.5f   // inner hull left when the own ship is dead
#define MOOD_CHECK_TIME 1000u  // ms between two choices of the music's mood
// Bytes of the background music
#define MUSIC_CHUNK_SIZE 100000  // read at once
#define MUSIC_BUFFER_SIZE 250000
#define MUSIC_MARGIN 60000    // kept free in front of the place being played
#define MOOD_KEEP_TIME 4000u  // ms that a mood set by hand stays
#define FPS_TIME 2000u        // ms over which the frame rate is measured
#define WINDOWS_REFRESH_TIME 1500u   // ms
#define USERLIST_REFRESH_TIME 2500u  // ms
// ms after which the station's loop gives way to flight
#define FORCE_FLIGHT_TIME 30000u
#define WINDOW_HIDE_DELAY 1000   // ms
#define TICK_AHEAD_TIME 21u      // ms from now to when the frame is seen
#define MESSAGES_KEEP_TIME 4000  // ms a line stays in the message window

#define RADARMARK_COUNT 400
#define RADARMARKS_CLEARED (100u * sizeof(DWORD))  // only the first ones
#define TEXTWIN_COUNT 4u                           // TEXTWIN_*
#define GFX_REPORT_LEN 490       // longest report on the graphics card
#define SCREEN_MESSAGE_LEN 128u  // room for a message on the screen

// Steering with the mouse: the cursor steers up to this many pixels from the
// middle of the screen, where the ship turns with its full rate.
#define MOUSE_STEER_REACH 250.0f
#define MOUSE_TURN_PER_PIXEL 0.004f  // 1 / MOUSE_STEER_REACH
// how far in front of the ship the plane lies on which the cursor moves
#define MOUSE_PLANE_DIST 512.0f
// pixels of mouse movement that end the autopilot
#define PILOT_RELEASE_MOVE 50

// Steering with the joystick: 1/4 of the range ends the autopilot, 1/10 of it
// does nothing, and the throttle moves in steps of 10.
#define JOY_PILOT_RELEASE_PART 4
#define JOY_DEAD_PART 10
#define JOY_THROTTLE_STEP 10
#define JOY_THROTTLE_STEP_F 10.0f
#define JOY_VIEW_ANGLE 1.57f    // the view's turn at full deflection
#define JOY_TOP_SPEED 30000.0f  // with the throttle all the way forward
#define JOY_THROTTLE_RANGE 0xF0
#define JOY_DEAD_ZONE 8  // percent

#define DEFAULT_REPAIR_RATE 0.1f
#define DEFAULT_REPAIR_POINTS 50.0f
#define BIG_SHIP_RADIUS 1500.0f  // the death of such a ship isn't reported
// the chase view's distances, from the target's radius
#define CHASE_START_RADII 3.0f
#define CHASE_NEAREST_GAP 10.0f
#define CHASE_FARTHEST_RADII 20.0f
#define DOCK_APPROACH_RANGE 100.0f
#define INTERCEPT_RANGE 5000.0f

#define COPYRIGHT_SIGN 0xA9  // in Latin-1

// heights of the texts over the flight view, from the top or upwards from the
// middle
#define BOUNTY_TEXT_Y 17
#define FLAG_TEXT_Y 30
#define VECTOR_LOCK_TEXT_Y 35
#define INTERCEPT_TEXT_RISE 85u
#define NO_DAMAGE_TEXT_RISE 100u

// Places and sizes of the windows when the player has not moved them. MARGIN,
// RIGHT and BOTTOM count from the right and lower edge of the screen, GAP
// from the middle of it.
#define USERLIST_DX_START_POS 100, 100
#define TIMEWIN_START_POS 100, 100
#define MENTOR_POS 100, 100
#define MENTOR_SIZE 300, 200
#define MISSILES_LEFT 1
#define MISSILES_BOTTOM 200u
#define GUN_HEAT_POS 30, 380
#define GAMMA_POS 400, 100
#define GAMMA_SIZE 200, 50
#define VERSION_RIGHT 201u
#define VERSION_WIDTH 200
#define AHMED_POS 300, 200
#define AHMED_SIZE 200, 80
#define JOYCURVE_RIGHT 150u
#define JOYCURVE_TOP 200
#define DAMAGE_POS 10, 170
#define SHIPSYS_WIDTH 250
#define SHIPSYS_RIGHT 260u
#define CHAT_SIZE 300, 150
#define CHAT_POS 10, 20
#define USERLIST_MARGIN_X 10u
#define USERLIST_MARGIN_Y 130u
#define TIMEWIN_RIGHT 120u
#define TIMEWIN_BOTTOM 50u
#if AOA_VERSION >= AOA_2_8_2
#define RADAR_SHIFT_X 13u
#define RADAR_MARGIN_Y 18u
#define RANGE_RADAR_GAP 0
#else
#define RADAR_SHIFT_X 5u
#define RADAR_MARGIN_Y 17u
#define RANGE_RADAR_GAP 5
#endif
#define WEAPONS_DAMAGE_GAP 10
#define DEBUG_HEIGHT 100
#define DEBUG_BOTTOM 100u
#define MESSAGES_HALF_WIDTH 200u
#define MESSAGES_TOP 100
#define MESSAGES_SIZE 400, 60
#if AOA_VERSION >= AOA_2_8_2
#define TARGETWIN_LEFT_GAP 98
#define TARGETWIN_SIDE_BOTTOM 101u
#define TARGETWIN_MIDDLE_BOTTOM 210u
#define TARGETWIN_RIGHT_GAP 98
#define TARGETVIEW_SIDE_GAP 98u
#define TARGETVIEW_SIDE_MARGIN_Y 1u
#define TARGETVIEW_MIDDLE_MARGIN_Y 110u
#else
#define TARGETWIN_LEFT_GAP 110
#define TARGETWIN_SIDE_BOTTOM 100u
#define TARGETWIN_MIDDLE_BOTTOM 200u
#define TARGETWIN_RIGHT_GAP 85
#define TARGETVIEW_SIDE_GAP 85u
#define TARGETVIEW_SIDE_MARGIN_Y 10u
#define TARGETVIEW_MIDDLE_MARGIN_Y 115u
#endif
#define PLAYER_INFO_RIGHT 260u
#define PLAYER_INFO_SIZE 260, 80
#define PLAYER_SHIP_SIZE 100, 100
#define PLAYER_SHIP_MARGIN_Y 40u
#define PLAYER_SHIP_POS 110, 220
#define WINDOW_KEY_STEP 10  // pixels a key moves or stretches a window by

#define PLAYER_SHIP_BORDER_COLOR 40u, 40u, 55u, 255u
#define DEBUG_TEXT_COLOR 0x40u, 0x7Fu, 0xAFu, 0xFFu
#define AHMED_BORDER_COLOR 0xFFu, 0u, 0u, 0xFFu
#define AHMED_TITLE_COLOR 0xFFu
#define DEBUG_BORDER 2, 2
#define DEBUG_PADDING 2, 2
// index of the rack of the key 9; 0 is for the tenth
#define LAST_DIGIT_RACK 8u
#define LAST_RACK 9u
#define MESSAGES_ROW_GAP 3
#define PLAYER_INFO_ROW_GAP 2
#define OLD_KEYMAP_FILES 4  // of the time before the one key map
#define CHAR_BITS_MASK 0xFF
#define DEBUG_BORDER_COLOR 0x9Fu, 0x7Fu, 0u, 0xFFu
#define DEBUG_BACK_COLOR 0u, 0u, 0u, 0xFFu
#define MESSAGES_COLOR 0xBBu, 0xBBu, 0u
#define AHMED_FONT "Verdana", 8, 5
// bytes for what the client saves
#define WINDOW_SETTINGS_ROOM 0x10000u
#define RANGE_SETTINGS_ROOM 0x400u
#define PREFS_FILE_ROOM 0x100000u
#define SHIP_CONFIG_ROOM 0x4000u
#define KEYMAP_ROOM 0x20000u
#define LOGIN_INFO_ROOM 0x20000u
#pragma hdrstop
#line 345 "D:\\dv\\aoa\\src\\AoAClientCode\\AoA_Scene.cpp"
#if AOA_VERSION >= AOA_2_9_2
#line 345 "C:\\dv\\aoa\\src\\AoAClientCode\\AoA_Scene.cpp"
#endif

extern HWND g_hResDlg;  // 0x5E3504

// GLOBAL: AOA_2_8_0 0x5E3524
CAOAScene* g_pcScene;
// GLOBAL: AOA_2_8_0 0x5E352C
CDxTexShow* g_pcDxTexShow;
// GLOBAL: AOA_2_8_0 0x5E3530
CDxTgtShipWin* g_pcDxTgtShip;

// CMatrix::SetAxes, expanded inline
#if AOA_VERSION >= AOA_2_9_2  // the same, worded otherwise
static inline void SetAxes(CMatrix& rcMatrix, const D3DVECTOR& rvRight,
                           const D3DVECTOR& rvDir, const D3DVECTOR& rvUp,
                           const D3DVECTOR* pvPos) {
#else
static inline void SetAxes(CMatrix& rcMatrix, const D3DVECTOR& rvDir,
                           const D3DVECTOR& rvRight, const D3DVECTOR& rvUp,
                           const D3DVECTOR* pvPos) {
#endif
  rcMatrix.m_vRight.x = rvRight.x;
  rcMatrix.m_vRight.y = rvRight.y;
  rcMatrix.m_vRight.z = rvRight.z;
  rcMatrix.m_vUp.x = rvUp.x;
  rcMatrix.m_vUp.y = rvUp.y;
  rcMatrix.m_vUp.z = rvUp.z;
  rcMatrix.m_vDir.x = rvDir.x;
  rcMatrix.m_vDir.y = rvDir.y;
  rcMatrix.m_vDir.z = rvDir.z;
  if (pvPos) {
    rcMatrix.m_vPos.x = pvPos->x;
    rcMatrix.m_vPos.y = pvPos->y;
    rcMatrix.m_vPos.z = pvPos->z;
  }
}

extern int g_iSceneExit;  // 0x5E35BC nonzero ends the frame loop

extern bool g_bDrawGfxWins;  // 0x5C6D8C

extern bool g_bNewVersion;  // 0x5E34D1

inline CGfxTxtWin& CAOAScene::GetTextWin(int iWin) { return m_cTextWins[iWin]; }

// Switches to a stored key map and tells the player.
inline void CAOAScene::RecallKeymap(int iConfig) {
  CStr cText(SCREEN_MESSAGE_LEN);
  if (m_pcKeyMgr->RecallConfig(iConfig))
#if AOA_VERSION >= AOA_2_9_2
    cText.Format("%s [%d]", g_pcLocale->GetText(LTEXT_KEYMAP_RECALLED),
                 iConfig);
  else
    cText.Format("%s [%d]", g_pcLocale->GetText(LTEXT_KEYMAP_NOT_FOUND),
                 iConfig);
#else
    cText.Format("Keymap[%d] Recalled.", iConfig);
  else
    cText.Format("Status (RecallKeymap) keymap[%d] not available.", iConfig);
#endif
  AddMessageText(cText);
}

#if AOA_VERSION >= AOA_2_9_2
#define SYSTEM_WINDOWS_ON true  // damage and ship systems, at the start
#define TARGET_WINDOW(uIndex) GetIndexedWin(uIndex)
#define TARGET_VIEW_HEIGHT GetHeight()
#else
#define SYSTEM_WINDOWS_ON false  // damage and ship systems, at the start
#define TARGET_WINDOW(uIndex) GetWin(uIndex)
#define TARGET_VIEW_HEIGHT m_uHeight
#endif

// The autopilot of the player: the scene's own in 2.8.0, the ship's in 2.8.2.
#if AOA_VERSION >= AOA_2_8_2
#define SELF_PILOT g_pcWorld->GetSelf()->GetAutoPilot()
#define IS_SELF_PILOT_ON SELF_PILOT->IsActive()
#else
#define SELF_PILOT m_pcPilot
#define IS_SELF_PILOT_ON SELF_PILOT->m_bOn
#endif

// Frame statistics kept by the main window's obj (0x40B150).

extern DWORD g_dwFps;  // 0x5E451C
// GLOBAL: AOA_2_8_0 0x5C6D8C
bool g_bDrawGfxWins = true;
// GLOBAL: AOA_2_8_0 0x5C6D8D
#if AOA_VERSION < AOA_2_9_2
bool g_bUnusedTrue = true;  // nothing uses it
#endif
DWORD g_dwUnused12 = 0u;  // 0x5E35B4 nothing in the exe refers to it
// GLOBAL: AOA_2_8_0 0x5E35B8
DWORD g_dwPlayTime = 0u;  // ms summed over frames
// GLOBAL: AOA_2_8_0 0x5E35BC
int g_iSceneExit = 0;             // nonzero ends the frame loop
extern DWORD g_dwFrameTriangles;  // 0x60781C cleared each frame
extern DWORD g_dwFrameVertices;   // 0x607820
// GLOBAL: AOA_2_8_0 0x5E35C0
bool g_bTerrainLoaded = false;
// GLOBAL: AOA_2_8_0 0x5E35C4
DWORD g_dwTickAhead = 0u;  // now + 21 ms

#if AOA_VERSION >= AOA_2_9_2
// GLOBAL: AOA_2_9_2 0x5E6F18
static CVarArray<DWORD>
    s_cRecentFrameDeltas;  // ms each of the last frames took
// GLOBAL: AOA_2_9_2 0x5E6F30
DWORD g_dwMeanFrameTime;
#endif

#if AOA_VERSION >= AOA_2_8_2
// SYNTHETIC: AOA_2_8_2 0x448A10
// $E
// SYNTHETIC: AOA_2_8_2 0x448A30
// $E
// SYNTHETIC: AOA_2_9_2 0x446DD0
// $E
// SYNTHETIC: AOA_2_9_2 0x446DF0
// $E
// (VC6 sorts it by a hash of its name; this name of ours gives the exe's place)
// GLOBAL: AOA_2_9_2 0x5E6E60
CHyBattle g_cPracticeCombat;
#endif
#if AOA_VERSION >= AOA_2_9_2
// GLOBAL: AOA_2_9_2 0x5E6E5C
static unsigned int s_uLastTimePos;  // counts the entries of the frame times
#endif
// SYNTHETIC: AOA_2_8_0 0x449C80
// $E
// SYNTHETIC: AOA_2_8_0 0x449CA0
// $E
// GLOBAL: AOA_2_8_0 0x5E3538
CWingman g_cPracticeShips;  // from 2.8.2 on nothing uses them
// 0x5E3534 nothing in the exe refers to these
DWORD g_dwUnread10;
DWORD g_adwUnread10[12];  // 0x5E357C

// GLOBAL: AOA_2_8_0 0x595424
static const float s_fMaxRange = 150000.0f;
// SYNTHETIC: AOA_2_8_0 0x449CB0
// $E
// GLOBAL: AOA_2_8_0 0x5E35B0
static float s_fSeeRangeSq = s_fMaxRange * s_fMaxRange;  // not read anywhere

// FUNCTION: AOA_2_8_0 0x449CD0
// ?ShowSceneMessage@@YAXPBD@Z
void ShowSceneMessage(const char* pcText) {
  if (g_pcScene) g_pcScene->AddMessageText(pcText);
}

#define WAKEUP_TIMER 0x23434u  // number of the timer that keeps the scene going

// FUNCTION: AOA_2_8_0 0x449CF0
// ?WakeupTimerProc@@YGXPAUHWND__@@IIK@Z
VOID CALLBACK WakeupTimerProc(HWND hWnd, UINT uMsg, UINT uTimer, DWORD dwTime) {
  if (uTimer != WAKEUP_TIMER || !g_pcScene) return;
  int eAlive = !g_pcScene->m_bFlightModeActive;
  if (g_bQuit) return;
  if (eAlive == ALIVE_FLYING && !g_pcScene->m_pcGfx->IsActive()) {
    g_pcScene->Frame();
    return;
  }
  if (eAlive == ALIVE_NOT_FLYING) {
    g_pcComm->CheckEvents();
    if (g_hResDlg) SendMessage(g_hResDlg, WM_UPDATE, 1u, 0);
    return;
  }
  g_pcComm->SendKeepAlive(0u, eAlive);
}

#if AOA_VERSION >= AOA_2_9_2
#define FRAME_TIMES 5u  // frames that the mean frame time is taken from

#define HUDLIST_SIZE 110, 16
#define HUDLIST_DROP_HEIGHT 72
#else
#define HUDLIST_SIZE 80, 16
#endif
#define HUDLIST_START_SIZE 50, 12
#define HUDLIST_ROW_HEIGHT 10
#define HUDLIST_ITEM_HEIGHT 12
#define HUDLIST_START_DROP_HEIGHT 100
#define HUDLIST_TEX_SIZE 16, 16
#define HUDLIST_TEX_BITS 32
#define HUDLIST_TEX_ALPHA_BITS 8

// The list in the HUD from which the player orders its wingmen. Up to 2.7.1 it
// was a list of tests. 2.8.x still has the class, but nothing makes one, so of
// it the exe holds only the copies of ~CDxDropList and of the destructors under
// it. What stands here for 2.8.x is the text of 2.7.1 (docs/guesses.md); its
// OnSelect (0x47AF70 there) is left out, as it calls functions that are gone.
class CHudDropList : public CDxDropList {
 public:
  CHudDropList();
  virtual ~CHudDropList();
#if AOA_VERSION >= AOA_2_9_2
  virtual void OnSelect(int iId, SWinDropItem* pcItem);
#endif
  void Setup();

  CDxTex* m_pcTexture;
};

// FUNCTION: AOA_2_9_2 0x446F00
// ??0CHudDropList@@QAE@XZ
CHudDropList::CHudDropList() {
  m_pcTexture = NULL;
  SetSize(HUDLIST_START_SIZE);
  SetRowHeight(HUDLIST_ROW_HEIGHT);
  SetDropHeight(HUDLIST_START_DROP_HEIGHT);
  m_bShowBack = true;
#if AOA_VERSION >= AOA_2_9_2
  SetShowEdit(false);
#else
  m_bShowEdit = false;
  Layout();
#endif
  m_bLoadSize = false;
  SetFont(DXFONT_SMALL);
}

// SYNTHETIC: AOA_2_9_2 0x446FC0
// ??_GCHudDropList@@UAEPAXI@Z

// FUNCTION: AOA_2_9_2 0x447990
// ??1CHudDropList@@UAE@XZ
CHudDropList::~CHudDropList() {}

#if AOA_VERSION >= AOA_2_9_2
// FUNCTION: AOA_2_9_2 0x447C60
// ?Setup@CHudDropList@@QAEXXZ
void CHudDropList::Setup() {
  m_pcTexture =
      g_pcGfx->GetImageMgr()->LoadTexture("Hud Droplist", NULL, false, 0);
#line 324
  AOA_ASSERT(m_pcTexture);
  m_pcTexture->AllocTexture(HUDLIST_TEX_SIZE, HUDLIST_TEX_BITS,
                            HUDLIST_TEX_ALPHA_BITS, false, false, false);
  CDxSurface* pcSurface = m_pcTexture->m_pcSurface;
  pcSurface->Fill(&pcSurface->m_rcArea, -1);
  SWinPoint sTexSize(pcSurface->m_dwSurfWidth, pcSurface->m_dwSurfHeight);
  unsigned long dwTexture = m_pcTexture->m_dwHandle;
  CDxDropList::Setup(dwTexture, &pcSurface->m_rcArea, &sTexSize);
  SetSize(HUDLIST_SIZE);
  AddItem(WINGCMD_FORM_UP, HUDLIST_ITEM_HEIGHT,
          CStr(g_pcLocale->GetText(LTEXT_FORM_UP)));
  AddItem(WINGCMD_ATTACK_TARGET, HUDLIST_ITEM_HEIGHT,
          CStr(g_pcLocale->GetText(LTEXT_ATTACK_MY_TARGET)));
  AddItem(WINGCMD_ESCORT_TARGET, HUDLIST_ITEM_HEIGHT,
          CStr(g_pcLocale->GetText(LTEXT_ESCORT_MY_TARGET)));
  AddItem(WINGCMD_PATROL, HUDLIST_ITEM_HEIGHT,
          CStr(g_pcLocale->GetText(LTEXT_PATROL)));
  AddItem(WINGCMD_FIRE_MISSILES, HUDLIST_ITEM_HEIGHT,
          CStr(g_pcLocale->GetText(LTEXT_FIRE_MISSILES)));
  SetDropHeight(HUDLIST_DROP_HEIGHT);
  Show(false);
}

// SYNTHETIC: AOA_2_9_2 0x448030
// $E
// (that of s_cTypeNames)
// FUNCTION: AOA_2_9_2 0x447EC0
// ?OnSelect@CHudDropList@@UAEXHPAUSWinDropItem@@@Z
void CHudDropList::OnSelect(int iId, SWinDropItem* pcItem) {
  CDxDropList::OnSelect(iId, pcItem);
  g_pcWorld->m_pcTargets->GetFocusShip();
  // the names of all capital ships, not read anywhere
  static CVarArray<CStr> s_cTypeNames;
  if (!s_cTypeNames.GetCount()) {
    for (CSceneObj* pcType = g_cResMgr.GetFirstObjType(); pcType;
         pcType = g_cResMgr.GetNextObjType()) {
      if (pcType->m_iObjClass == OBJCLASS_CAPSHIP)
        s_cTypeNames.Add(1, &pcType->m_cTypeName);
    }
  }
  switch (pcItem->m_dwData) {
    case WINGCMD_FORM_UP:
      g_pcWorld->m_pcWingmen->ProcessWingCommand(
          g_pcWorld->GetSelf(), WINGCMD_FORM_UP,
          g_pcWorld->GetSelf()->m_pcTargetShip->m_dwNetId);
      break;
    case WINGCMD_ATTACK_TARGET:
      g_pcWorld->m_pcWingmen->ProcessWingCommand(
          g_pcWorld->GetSelf(), WINGCMD_ATTACK_TARGET,
          g_pcWorld->GetSelf()->m_pcTargetShip->m_dwNetId);
      break;
    case WINGCMD_ESCORT_TARGET:
      g_pcWorld->m_pcWingmen->ProcessWingCommand(
          g_pcWorld->GetSelf(), WINGCMD_ESCORT_TARGET,
          g_pcWorld->GetSelf()->m_pcTargetShip->m_dwNetId);
      break;
    case WINGCMD_PATROL:
      g_pcWorld->m_pcWingmen->ProcessWingCommand(
          g_pcWorld->GetSelf(), WINGCMD_PATROL,
          g_pcWorld->GetSelf()->m_pcTargetShip->m_dwNetId);
      break;
    case WINGCMD_FIRE_MISSILES:
      g_pcWorld->m_pcWingmen->ProcessWingCommand(
          g_pcWorld->GetSelf(), WINGCMD_FIRE_MISSILES,
          g_pcWorld->GetSelf()->m_pcTargetShip->m_dwNetId);
      break;
  }
  Show(false);
}
#else
// what the entries do; the ones between have no text yet
enum {
  ceTestCreateWingman,
  ceTestFormation,
  ceTestScramble,
  ceTestFirstEmpty,
  ceTestLastEmpty = 5,
  ceTestSpawnWave,
  ceTestHiddenSurface,
  ceTestRestore,
  ceNumTests = 10
};

void CHudDropList::Setup() {
  m_pcTexture =
      g_pcGfx->GetImageMgr()->LoadTexture("Hud Droplist", NULL, false, 0);
#line 268
  AOA_ASSERT(m_pcTexture);
  m_pcTexture->AllocTexture(HUDLIST_TEX_SIZE, HUDLIST_TEX_BITS,
                            HUDLIST_TEX_ALPHA_BITS, false, false, false);
  CDxSurface* pcSurface = m_pcTexture->m_pcSurface;
  pcSurface->Fill(&pcSurface->m_rcArea, -1);
  SWinPoint sTexSize(pcSurface->m_dwSurfWidth, pcSurface->m_dwSurfHeight);
  CDxDropList::Setup(g_pcGfx, m_pcTexture->m_dwHandle, &pcSurface->m_rcArea,
                     &sTexSize);
  SetSize(HUDLIST_SIZE);
  int iHeight = 0;
  CStr cText;
  for (unsigned int i = 0u; i < ceNumTests; i++) {
    switch (i) {
      case ceTestCreateWingman:
        cText = "Create Wingman";
        break;
      case ceTestFormation:
        cText = "Formation";
        break;
      case ceTestScramble:
        cText = "Scramble";
        break;
      case ceTestFirstEmpty:
      case ceTestFirstEmpty + 1:
      case ceTestLastEmpty:
        cText = "?";
        break;
      case ceTestSpawnWave:
        cText = "Spawn Wave";
        break;
      case ceTestHiddenSurface:
        cText = "HiddenSurface";
        break;
      case ceTestRestore:
        cText = "Restore";
        break;
      default:
        cText.Format("Test %d", i + 1);
    }
    AddItem(i, HUDLIST_ITEM_HEIGHT, cText);
    iHeight += HUDLIST_ITEM_HEIGHT;
  }
  SetDropHeight(iHeight);
  Show(false);
}
#endif

// FUNCTION: AOA_2_8_0 0x44A730
// ??0CAOAScene@@QAE@XZ
#if AOA_VERSION >= AOA_2_9_2
CAOAScene::CAOAScene() {
  m_psWarpTargets = NULL;
  m_iWarpTargetCount = 0;
  m_iWarpMenu = 0;
#else
CAOAScene::CAOAScene() {
#endif
  memset(m_szUpdateExe, 0, sizeof(m_szUpdateExe));
  memset(m_szUpdatePackedExe, 0, sizeof(m_szUpdatePackedExe));
  memset(m_szUpdateTarget, 0, sizeof(m_szUpdateTarget));
  m_pfnMouse = NULL;
  m_pfnDraw = NULL;
  m_bQuitting = false;
  m_cSceneTexts.SetSimpleCopy(true);
  m_cSceneTexts.SetSize(SCENETEXT_COUNT);
  m_bFlightModeActive = false;
  m_iWakeupTime = WAKEUP_PERIOD;
  m_uWakeupTimer = 0u;
  m_iWakeups = 0;
  m_bMouseFlight = false;
  m_bCursorMode = true;
  m_dwFpsTime = 0u;
  m_dwRefreshTime = 0u;
  m_dwFpsFrames = 0u;
  m_dwRadarMarks = 0u;
  m_iLastThrottle = -1;
  m_iChaseFixed = 1;
  m_dwLastTick = 0u;
  m_dwFrameTime = 0u;
  m_dwFrameCount = 0u;
  m_dwFps = 0u;
#if AOA_VERSION >= AOA_2_9_2
  s_cRecentFrameDeltas.Assign(FRAME_TIMES, NULL);
  s_cRecentFrameDeltas.SetBytes();
#endif
#if AOA_VERSION >= AOA_2_8_2
  m_bUseTgtWinMgr = false;
#else
  m_bUseTgtWinMgr = true;
#endif

  m_pasRadarMarks = new SRadarMark[RADARMARK_COUNT];
  memset(m_pasRadarMarks, 0, RADARMARKS_CLEARED);

  m_pcGfx = new CAOAGfx;
#line LINE_IN(510, 512, 592)
  AOA_ASSERT(m_pcGfx);
#if AOA_VERSION < AOA_2_9_2
  g_pcGfx = m_pcGfx;
#endif

  m_pcWinMgr = new CWinMgr;
  m_pcChaseView = new CChaseView;
#line LINE_IN(516, 518, 597)
  AOA_ASSERT(m_pcChaseView);

  m_cTextWins.SetSize(TEXTWIN_COUNT);
  m_pcGfxWinMgr = new CGfxWinMgr;
#if AOA_VERSION < AOA_2_9_2
  m_pcTgtWinMgr = new CAoATgtWinMgr;
#endif
  m_pcTgtWins = new CDxTgtWinSet;
  m_pcKeyMgr = new CKeyMgr;
  CreateViews();

  m_pcWndMgr = new CGameWndMgr;
  g_pcGameWndMgr = m_pcWndMgr;
  m_pcWndMgr->SetHideDelay(WINDOW_HIDE_DELAY);

  m_pcExplosions = new CExplosionHdlr;
#if AOA_VERSION >= AOA_2_9_2  // the same, worded otherwise
  m_pcExplosions->SetSfxMgr(m_pcGfx->GetSfxMgr());
#else
  m_pcExplosions->SetSfxMgr(m_pcGfx->m_pcSfxMgr);
#endif

  m_pcUserListDx = new CUserListDx;
  m_pcWinMgr->Add(m_pcUserListDx, true);
#if AOA_VERSION < AOA_2_9_2
  m_pcTimeWin = new CTimeWin;
  m_pcWinMgr->Add(m_pcTimeWin, true);
#endif
  m_pcOptions = new COptionsDisplay;
  m_pcJoyWin = new CJoyCfgWin;
  m_pcWinMgr->Add(m_pcJoyWin, true);
  m_pcSpeedDisplay = new CSpeedDisplay;
  m_pcWinMgr->Add(m_pcSpeedDisplay, true);
#if AOA_VERSION >= AOA_2_9_2
  m_pcHealthDisplay = new CHealthDisplay;
  m_pcWinMgr->Add(m_pcHealthDisplay, true);
  m_pcHudList = new CHudDropList;
  m_pcWinMgr->Add(m_pcHudList, true);
#else
  m_dwUnusedC = 0u;
#endif
  m_pcMslDisplay = new CDxMslDisplay;
  m_pcWinMgr->Add(m_pcMslDisplay, true);
  g_pcDxTexShow = new CDxTexShow;
  m_pcWinMgr->Add(g_pcDxTexShow, true);
  g_pcDxTgtShip = new CDxTgtShipWin;
  m_pcWinMgr->Add(g_pcDxTgtShip, true);

  CreateHud();
  m_pcUserListDx->Setup();
  m_pcUserListDx->SetChatWin(m_pcChatWin);
  m_bFlightModeActive = false;
  m_dwNextMood = 0u;
  m_pcMusic = new CMusicEngine;
  m_bWasInSafeZone = false;
  m_bWasInHeatZone = false;
  m_bWasInRadiationZone = false;
#if AOA_VERSION < AOA_2_8_2
  m_pcPilot = new CAutoPilot;
#endif
  m_pcMentor = new CMentorDisplay;
}

// FUNCTION: AOA_2_8_0 0x44AEB0
// ?GetViewTarget@CAOAScene@@QAEPAUSView@CDx7Api@@XZ
CDx7Api::SView* CAOAScene::GetViewTarget() {
  return m_pcGfx != NULL ? &m_pcGfx->m_cView : NULL;
}

// FUNCTION: AOA_2_8_0 0x44AED0
// ?Release@CAOAScene@@QAEXXZ
void CAOAScene::Release() {
  if (g_pcWorld != NULL)
    g_pcWorld->UnregisterWarningNotify(m_pcGfx->m_pcWarning);
  if (m_pcGfx != NULL) m_pcGfx->Shutdown();
  SetCursor(LoadCursor(NULL, IDC_ARROW));
}

// FUNCTION: AOA_2_8_0 0x44AF20
// ??1CAOAScene@@UAE@XZ
CAOAScene::~CAOAScene() {
#if AOA_VERSION >= AOA_2_9_2
  SAFE_DELETE_ARRAY(m_psWarpTargets);
#endif
  SAFE_DELETE(m_pcMentor);
  if (m_pcSquadList && g_pcWorld && g_pcWorld->GetSquadMgr()) {
    g_pcWorld->GetSquadMgr()->RemoveListener(m_pcSquadList);
    delete m_pcSquadList;
  }
  SAFE_DELETE(m_pcJoyWin);
  SAFE_DELETE(m_pcOptions);
#if AOA_VERSION < AOA_2_8_2
  SAFE_DELETE(m_pcPilot);
#endif
  SAFE_DELETE(m_pcExplosions);
  SAFE_DELETE(m_pcKeyMgr);
  SAFE_DELETE(m_pcTgtWins);
#if AOA_VERSION < AOA_2_9_2
  SAFE_DELETE(m_pcTgtWinMgr);
#endif
  g_pcGameWndMgr = NULL;
  SAFE_DELETE(m_pcWndMgr);
  SAFE_DELETE(m_pcGfxWinMgr);
  SAFE_DELETE(m_pasRadarMarks);
  SAFE_DELETE(m_pcMusic);
  SAFE_DELETE(m_pcChaseView);
  m_cTextWins.Remove(-1, -1);
  SAFE_DELETE(m_pcWinMgr);
  g_pcGfx = NULL;
  SAFE_DELETE(m_pcGfx);
}

// Sets up the graphics device and the display mode and hands both to everything
// that draws.
// FUNCTION: AOA_2_8_0 0x44B350
// ?ActivateGfxEngine@CAOAScene@@QAEPAVCAOAGfx@@HH_N@Z
CAOAGfx* CAOAScene::ActivateGfxEngine(int iDevice, int iMode, bool bExclusive) {
  SetCursor(NULL);
  g_cLog.Printf("Activating Gfx Engine");
  g_cLog.Printf("(LoginTrace) ActivateGfxEngine()..Begin");
  g_pcGfx = m_pcGfx;
  m_pcGfx->SetBillboarding(g_cLoginInfo.IsBillboarding());
#if AOA_VERSION < AOA_2_9_2
  // the terrain, on the first call only
  if (!g_bTerrainLoaded) {
    const char* pcTerrain = g_pcWorld->m_cTerrain.Str();
    CTerrainObjectHandler* pcTerrainObjects = g_pcWorld->m_pcTerrainObjects;
    pcTerrainObjects->CreateTerrainFromGfxInfo(
        (CGfxItemBase*)g_cResMgr.FindGfxObj(pcTerrain), NULL);
    g_cLog.Printf("CAOAScene::ActivateGfxEngine Loading [%s]",
                  g_pcWorld->m_cTerrain.Str());
#if AOA_VERSION >= AOA_2_8_2
    if (g_cLoginInfo.IsOffline()) g_cPracticeCombat.Load("arena1a");
#endif
    g_bTerrainLoaded = true;
  }
#endif
  m_pcGfx->SetNebulae(g_cLoginInfo.IsNebulae());
  if (bExclusive) {
    g_cLog.Printf("(LoginTrace) initializing device in EXCLUSIVE mode");
    CAOAGfx* pcGfx = m_pcGfx;
    pcGfx->InitDevice(g_hMain, iDevice, GFXMODE_EXCLUSIVE);
  } else {
    g_cLog.Printf("(LoginTrace) initializing device in NORMAL mode");
    CAOAGfx* pcGfx = m_pcGfx;
    pcGfx->InitDevice(g_hMain, iDevice, GFXMODE_NORMAL);
  }
  g_cLog.Printf("(LoginTrace) setting display mode (%d)", iMode);
  g_pcComm->CheckEvents();
  m_pcGfx->SetMode(iMode);
  g_cLog.Printf("Gfx Mode Set.");

  // hand the new device to everything that draws
  m_pcUserListDx->SetSurface(&m_pcGfx->m_c3DSurface);
  m_pcExplosions->SetObjMgr(m_pcGfx->GetObjMgr());
  m_pcGfxWinMgr->SetGfxEngine(m_pcGfx);
#if AOA_VERSION < AOA_2_9_2
  m_pcTgtWinMgr->SetGfxEngine(m_pcGfx);
  m_pcTgtWinMgr->Init(TARGETWIN_COUNT, g_pcWorld, g_pcWorld->GetTargets());
#endif
  m_pcTgtWins->Setup();
  m_pcSpeedDisplay->Setup(m_pcGfx->GetTextMgr(), m_pcGfx->GetImageMgr(),
                          &m_pcGfx->m_c3DSurface);
#if AOA_VERSION >= AOA_2_9_2
  m_pcHealthDisplay->Setup(m_pcGfx->GetTextMgr(), m_pcGfx->GetImageMgr(),
                           &m_pcGfx->m_c3DSurface);
  m_pcHudList->Setup();
#endif
  m_pcMslDisplay->Setup();
  m_pcMslDisplay->MoveTo(MISSILES_LEFT, m_pcGfx->GetHeight() - MISSILES_BOTTOM);
  if (g_pcWorld->m_acSelf[0].m_pcSceneObj != 0)
    m_pcMslDisplay->SetSystems(g_pcWorld->m_acSelf[0].m_pcSceneObj);
  m_pcWinMgr->Restore();
  g_pcDxTexShow->Show(false);
  g_cDispMgr.PackColors(&m_pcGfx->m_cPrimary);
  g_cLog.Printf("Gfx mode Activated");

  // full screen: keep the mouse inside the picture
  if (bExclusive) {
    SRect& rcClip = m_pcGfx->m_rcClip;
    int iLeft = rcClip.left, iTop = rcClip.top, iRight = rcClip.right,
        iBottom = rcClip.bottom;
    RECT rc;
    rc.left = iLeft;
    rc.top = iTop;
    rc.right = iRight;
    rc.bottom = iBottom;
    ClipCursor(&rc);
  }
  m_pcWndMgr->SetCenter(m_pcGfx->m_uWidth / 2u, m_pcGfx->m_uHeight / 2u);
  m_pcUserListDx->MoveTo(USERLIST_DX_START_POS);
#if AOA_VERSION < AOA_2_9_2
  m_pcTimeWin->MoveTo(TIMEWIN_START_POS);
  m_pcTimeWin->Show(true);
#endif

  COptionsDisplay* pcOptions = m_pcOptions;
  m_pcWinMgr->Add(pcOptions, false);
  pcOptions->MoveTo(0, 0);
  pcOptions->SetSize(m_pcGfx->GetWidth(), m_pcGfx->GetHeight());
  m_pcOptions->Setup(&m_pcGfx->m_c3DSurface);
  m_pcWinMgr->Add(m_pcMentor, false);
  m_pcMentor->Setup(&m_pcGfx->m_c3DSurface);
  m_pcMentor->MoveTo(MENTOR_POS);
  m_pcMentor->SetSize(MENTOR_SIZE);
  m_pcSpeedDisplay->Show(true);
#if AOA_VERSION >= AOA_2_9_2
  m_pcHealthDisplay->Show(true);
#endif

  g_cLog.Printf("(LoginTrace) initializing windows");
  Initialize();
  m_pcGfxWinMgr->Add(m_pcGfx->GetGunHeatDisplay(), false);
  m_pcGfx->GetGunHeatDisplay()->SetWinPos(GUN_HEAT_POS, true);
  // a first picture with only the logo
  m_pcGfxWinMgr->SaveState();
  m_pcGfxWinMgr->HideAll();
  m_pcGfxWinMgr->Find("AoA Info Win")->Show();
  m_pcGfxWinMgr->Draw((unsigned long)m_pcGfx->GetTarget());
  m_pcGfxWinMgr->RestoreState();
  m_pcOptions->Show(false);

  m_pcGammaWin->Set(g_cLoginInfo.GetGamma());
  g_pcGunShotsMgr->SetProjPlane(g_pcGfx->GetViewDist());
  // windows stay hidden until the player flies
  LoadSettings();
  m_pcWinMgr->SaveState();
  if (!m_bFlightModeActive) m_pcWinMgr->HideAll();
  m_pcGfxWinMgr->SaveState();
  if (!m_bFlightModeActive) m_pcGfxWinMgr->HideAll();
  m_pcGfx->ClearPicture(false);
  m_pcGfx->PageFlip(true);
  g_cLog.Printf("Gfx Initialization completed.");
  g_cLog.Printf("(LoginTrace) ActivateGfxEngine()..End");

  // the texts that are drawn right into the scene, with the widest content
#if AOA_VERSION < AOA_2_9_2
  m_cSceneTexts[SCENETEXT_BOUNTY] = m_pcGfx->GetTextMgr()->CreateText(
      "Bounty: 999999", DXFONT_BANK_GOTHIC, false, 0);
#endif
  m_cSceneTexts[SCENETEXT_FLAG] = m_pcGfx->GetTextMgr()->CreateText(
      "Flag: 999.99", DXFONT_BANK_GOTHIC, false, 0);
  m_cSceneTexts[SCENETEXT_INTERCEPT] = m_pcGfx->GetTextMgr()->CreateText(
      "Intercept Mode", DXFONT_SMALLEST, false, 0);
  m_cSceneTexts[SCENETEXT_NO_DAMAGE] = m_pcGfx->GetTextMgr()->CreateText(
      "<NO DAM>", DXFONT_BANK_GOTHIC, false, 0);
  m_cSceneTexts[SCENETEXT_VECTOR_LOCK] = m_pcGfx->GetTextMgr()->CreateText(
      "Vector Lock Engaged", DXFONT_SMALL, false, 0);
#if AOA_VERSION < AOA_2_9_2
  m_pcTimeWin->SetTextMgr(m_pcGfx->GetTextMgr());
#endif

  unsigned int i;
#if AOA_VERSION < AOA_2_9_2
  for (i = 0u; i < TARGETWIN_COUNT; i++) {
    CAoATgtWin* pcWin = m_pcTgtWinMgr->GetIndexedWin(i);
    SRect rc = pcWin->GetViewRect();
    if (!m_pcGfx->AddPreRenderItem(rc.GetWidth(), rc.GetHeight()))
      pcWin->ShowView(false);
  }
#else
  for (i = 0u; i < CDxTgtWinSet::WIN_COUNT; i++) {
    CDxTgtWin* pcWin = m_pcTgtWins->GetIndexedWin(i);
    SRect* prcView = pcWin->GetViewRect();
    if (!m_pcGfx->AddPreRenderItem(prcView->GetWidth(), prcView->GetHeight()))
      pcWin->SetView(false);
  }
#endif

  g_cLog.Printf("(LoginTrace) creating view objects");
  // tell the server which display this is
  CStr cInfo;
  cInfo.Format("(Gfx Info) Display(%s) Desc(%s) Count(%d)",
               m_pcGfx->GetDriverName(), m_pcGfx->GetDriverDesc(),
               m_pcGfx->GetDriverCount());
  int iLen = cInfo.m_uLength + 1u;
  g_pcComm->SendReportLogData(cInfo.m_pcStr, min(iLen, GFX_REPORT_LEN),
                              REPORT_GFX_INFO);

  CDxCenterAim* pcWarning = m_pcGfx->m_pcWarning;
  pcWarning->m_pcSelf = g_pcWorld->GetSelf();
  g_pcWorld->RegisterWarningNotify(pcWarning);

  // Models that were loaded before the device was ready: objects, players and
  // terrain. CheckEvents() keeps the connection alive meanwhile
  for (i = 0u; i < g_pcWorld->m_usMaxObjects; i++) {
    CGameShip* pcShip = g_pcWorld->GetShip(i);
    if (pcShip->m_bActive && pcShip->m_pcGfxObj != NULL &&
        !pcShip->m_pcGfxObj->m_cName.IsEmpty())
      m_pcGfx->AddShipGfxObj(pcShip->m_pcSceneObj, pcShip->m_pcGfxObj);
    g_pcComm->CheckEvents();
  }
  for (i = 0u; i < g_pcWorld->m_ucMaxPlayers; i++) {
    CGameShip* pcShip = &g_pcWorld->m_acSelf[i];
    if (pcShip->m_bActive && pcShip->m_pcGfxObj != NULL &&
        !pcShip->m_pcGfxObj->m_cName.IsEmpty())
      m_pcGfx->AddShipGfxObj(pcShip->m_pcSceneObj, pcShip->m_pcGfxObj);
    g_pcComm->CheckEvents();
  }
  for (CGameShip* pcShip = g_pcWorld->m_pcTerrainObjects->m_pcFirst;
       pcShip != NULL; pcShip = pcShip->m_pcNext) {
    if (pcShip->m_bActive && pcShip->m_pcGfxObj != NULL &&
        !pcShip->m_pcGfxObj->m_cName.IsEmpty())
      m_pcGfx->AddShipGfxObj(pcShip->m_pcSceneObj, pcShip->m_pcGfxObj);
    if (pcShip == g_pcWorld->m_pcTerrainObjects->GetLast()) break;
    g_pcComm->CheckEvents();
  }

  g_cLog.Printf("(LoginTrace) initializing interfaces");
  for (SZone* psZone = g_pcWorld->m_pcZones->m_psSafe; psZone != NULL;
       psZone = psZone->m_psNext)
    m_pcGfx->AddZone(psZone->m_pcBox);
  SetMouseFlight(g_cLoginInfo.IsMouseFlight());
  if (g_cLoginInfo.IsNewAccount())
    m_pcMentor->Show(true);
  else
    m_pcMentor->Show(false);
  return m_pcGfx;
}

// The window is back: loads the pictures again and reads the lock keys.
// FUNCTION: AOA_2_8_0 0x44BCA0
// ?Restore@CAOAScene@@QAEXXZ
void CAOAScene::Restore() {
  g_cLog.Printf("(LoginTrace) Restore()..Begin");
  if (m_pcGfx != NULL && m_pcGfx->m_bActive) {
    m_pcGfx->ResetSurfaces();
    m_pcUserListDx->Restore();
  }
  m_pcKeyMgr->ReadLockKeys();
  if (m_pcChatWin != NULL) {
    // sync the chat window with the Scroll Lock light
    CKeyInfo cKey(0);
    cKey.m_sData.sAction = ACTION_COMM_FOCUS_LOCK;
    CKeyInfo* pcFound = m_pcKeyMgr->Find(cKey, KEYCMP_ACTION);
    if (pcFound != NULL) {
      // the key code goes through a char/int union (the original reads
      // it back as a whole int and masks it)
      union {
        char c;
        int i;
      } uKey;
      uKey.c = pcFound->m_sData.cKey;
      g_cLog.Printf("Match Key VK_SCROLL(%d) key(%d) desc(%s)", VK_SCROLL,
                    uKey.i & CHAR_BITS_MASK, pcFound);
      uKey.c = pcFound->m_sData.cKey;
      m_pcChatWin->SetScrollLock(GetKeyState(uKey.i & CHAR_BITS_MASK) & 1);
    }
  }
  SetCursor(NULL);
  g_cLog.Printf("[CAOAScene::Restore] completed...");
  g_cLog.Printf("(LoginTrace) Restore()..End");
}

// Keeps the music going and chooses its mood every MOOD_CHECK_TIME.
// FUNCTION: AOA_2_8_0 0x44BE00
// ?UpdateMusicEngine@CAOAScene@@QAEXXZ
void CAOAScene::UpdateMusicEngine() {
  if (!m_pcMusic->m_bReady) return;
  m_pcMusic->Update();
  m_pcMusic->Play();
  if (g_pcTime->m_dwNow <= m_dwNextMood) return;
  m_dwNextMood = g_pcTime->m_dwNow + MOOD_CHECK_TIME;

  // the mood goes with the shields and down with the ships that are after the
  // own one
  unsigned int uMood;
  CShipSystem* pcShields =
      g_pcWorld->GetSelf()->m_pcSceneObj->Get(ceSystemShield);
  if (pcShields) {
    float fShields = pcShields->m_fLevel / pcShields->m_fMax;
    if (fShields < 0.1f)
      uMood = MUSICMOOD_SHIELDS_UNDER_10;
    else if (fShields < 0.2f)
      uMood = MUSICMOOD_SHIELDS_UNDER_20;
    else if (fShields < 0.3f)
      uMood = MUSICMOOD_SHIELDS_UNDER_30;
    else if (fShields < 0.4f)
      uMood = MUSICMOOD_SHIELDS_UNDER_40;
    else if (fShields < 0.6f)
      uMood = MUSICMOOD_SHIELDS_UNDER_60;
    else if (fShields < 0.8f)
      uMood = MUSICMOOD_SHIELDS_UNDER_80;
    else
      uMood = MUSICMOOD_SHIELDS_FULL;
    for (unsigned int i = 0u; i < g_pcWorld->m_usMaxObjects; i++) {
      CGameShip* pcShip = g_pcWorld->GetShip(i);
      if (!pcShip) {
        g_cLog.Printf(
            "WARNING CAOAScene::UpdateMusicEngine obj %d did not index", i);
        continue;
      }
      if (pcShip->m_bActive && pcShip->m_bMissile &&
          pcShip->m_pcTargetShip == g_pcWorld->m_acSelf && uMood > 0u)
        uMood--;
    }
  } else
    uMood = MUSICMOOD_SHIELDS_UNDER_40;
  m_pcMusic->SetMood(uMood);
}

// Measures the time since the last frame and, over a longer stretch, the frames
// per second.
// FUNCTION: AOA_2_8_0 0x44BFC0
// ?UpdateTime@CAOAScene@@QAEXXZ
void CAOAScene::UpdateTime() {
  DWORD dwNow = g_pcTime->Now();
  if (m_dwLastTick == 0u) {
    m_dwLastTick = dwNow;
    return;
  }
  g_dwTickAhead = dwNow + TICK_AHEAD_TIME;
  m_dwFrameTime = m_dwLastTick ? dwNow - m_dwLastTick : 0u;
#if AOA_VERSION >= AOA_2_9_2
  s_cRecentFrameDeltas[s_uLastTimePos++ % s_cRecentFrameDeltas.GetCount()] =
      m_dwFrameTime;
  g_dwMeanFrameTime = 0u;
  for (unsigned int i = 0u; i < s_cRecentFrameDeltas.GetCount(); i++)
    g_dwMeanFrameTime += s_cRecentFrameDeltas[i];
  g_dwMeanFrameTime /= s_cRecentFrameDeltas.GetCount();
#endif
  g_dwPlayTime += m_dwFrameTime;
  g_cFrameStats.Tick(dwNow);
  m_dwLastTick = dwNow;
  if (dwNow >= m_dwFpsTime + FPS_TIME) {
    g_dwFps = m_dwFps =
        (m_dwFrameCount * MS_PER_SECOND - m_dwFpsFrames * MS_PER_SECOND) /
        (dwNow - m_dwFpsTime);
    m_dwFpsTime = dwNow;
    m_dwFpsFrames = m_dwFrameCount;
  }
  if (dwNow >= m_dwRefreshTime + WINDOWS_REFRESH_TIME) {
    m_dwRefreshTime = dwNow;
    if (m_pcDamageDisp != NULL && m_pcDamageDisp->IsVisible())
      m_pcDamageDisp->UpdateSystems();
  }
}

extern bool g_bAppActive;    // 0x5E3514
extern int g_iJoyMode;       // 0x5E2F78 JOYMODE_..
extern float g_fLookX;       // 0x5E35D4 mouse-look offset still to apply
extern float g_fLookY;       // 0x5E35D8
extern float g_fFrameYaw;    // 0x5E3934 of the ship in this frame, radians
extern float g_fFramePitch;  // 0x5E3938
// GLOBAL: AOA_2_8_0 0x5E35C8
static float s_fChaseDist = 0.0f;

// Moves the view and the ships, and lists the ships in sight.
inline void CAOAScene::UpdateActiveEntityList(CPlayer* pcSelf,
                                              CGfxObj* pcGfxObj) {
  // stop watching a ship that is gone
  CGameShip* pcTarget = pcSelf->m_pcTarget;
  if (pcTarget != NULL && (!pcTarget->m_bActive || pcTarget->m_bDead)) {
    g_pcWorld->SetupSpecMode(pcSelf, NULL, false);
    pcTarget = NULL;
  }
  CRangeDisplay* pcRange = m_pcRangeDisp;
  CAOATarget* pcTargets = g_pcWorld->GetTargets();
  pcTargets->SetRange(pcRange->m_iNear * UNITS_PER_METER,
                      pcRange->m_iFar * UNITS_PER_METER);

  // watching another ship: the camera goes with it
  if (pcSelf->m_bChaseTarget && pcTarget != NULL) {
    pcTarget->Update(m_dwFrameTime);
    m_pcChaseView->m_vTarget = pcTarget->m_pcGfxObj->m_cNode.m_cFrame.m_vPos;
    m_pcChaseView->Update(g_pcTime->m_dwNow);
    CMatrix cMatrix(true);
    cMatrix.SetAxes(*m_pcChaseView->m_pvDir, *m_pcChaseView->m_pvRight,
                    *m_pcChaseView->m_pvUp, NULL);
    // the eye stays where it is, or turns with the ship
    D3DVECTOR vEye;
    if (m_iChaseFixed == 1)
      vEye = *m_pcChaseView->m_pvPos;
    else {
      const D3DVECTOR& rvPos = *m_pcChaseView->m_pvPos;
      vEye = rvPos - m_pcChaseView->m_vTarget;
      pcTarget->m_pcGfxObj->m_cNode.GetMatrix()->Transform(&vEye);
      vEye += m_pcChaseView->m_vTarget;
      cMatrix.SetFrame(pcTarget->m_pcGfxObj->m_cNode.GetMatrix());
    }
    cMatrix.SetPos(&vEye);
    pcGfxObj->m_cNode.SetMatrix(&cMatrix, true);
    pcSelf->SyncModel(g_pcTime->m_dwNow);
    m_pcGfx->SetCamera(pcGfxObj->GetWorldMatrix(), g_cFrameStats.m_dwTime);
    pcTarget->Project(pcSelf, &m_pcGfx->m_cView, false);
    // where the ship is on the screen
#if AOA_VERSION >= AOA_2_9_2  // the same, worded otherwise
    if (g_pcWorld->m_pcTargets->HasShip(pcTarget->GetNetId()))
#else
    if (g_pcWorld->m_pcTargets->HasShip(pcTarget->m_dwNetId))
#endif
      pcTarget->m_pcGfxObj->Project(
          &pcGfxObj->m_cNode, (int)(m_pcGfx->m_c3DSurface.m_fViewDist + 0.5f),
          &m_pcGfx->m_ptCenter);
#if AOA_VERSION >= AOA_2_9_2
    if (pcTargets->IsVisible(pcTarget) ||
        (pcTarget->m_bPassable && pcTarget->m_bEnabled &&
         pcTarget->m_bActive)) {
#else
    if (pcTargets->IsVisible(pcTarget)) {
#endif
      m_pasRadarMarks[m_dwRadarMarks].m_pcShip = pcTarget;
      AddEntity(&pcTarget->m_sState);
      m_dwRadarMarks++;
    }
    // flying: how far the mouse is from the middle
  } else {
    int iDx = m_pcWndMgr->m_iCursorX - (m_pcGfx->m_uWidth >> 1);
    int iDy = (m_pcGfx->m_uHeight >> 1) - m_pcWndMgr->m_iCursorY;
    if (g_cLoginInfo.IsInvertY()) iDy = -iDy;
    float fDx = (float)iDx;
    float fDy = (float)iDy;
    if (fDx > MOUSE_STEER_REACH)
      fDx = MOUSE_STEER_REACH;
    else if (fDx < -MOUSE_STEER_REACH)
      fDx = -MOUSE_STEER_REACH;
    if (fDy > MOUSE_STEER_REACH)
      fDy = MOUSE_STEER_REACH;
    else if (fDy < -MOUSE_STEER_REACH)
      fDy = -MOUSE_STEER_REACH;

    // (the direction itself is not used)
    CVector vLook(pcGfxObj->m_cNode.m_cFrame.m_vRight * fDx +
                  pcGfxObj->m_cNode.m_cFrame.m_vUp * fDy +
                  pcGfxObj->m_cNode.m_cFrame.m_vDir * MOUSE_PLANE_DIST);
    vLook.Normalize();

    // the mouse steers unless a key does
    bool bKeys = false;
    float fTurnX = (pcSelf->m_sState.m_sLimits.m_usMaxYawRate * fDx) *
                   MOUSE_TURN_PER_PIXEL;
    float fTurnY = (pcSelf->m_sState.m_sLimits.m_usMaxPitchRate * fDy) *
                   MOUSE_TURN_PER_PIXEL;
    if (m_bMouseFlight && !m_bCursorMode) {
      bKeys = m_pcKeyMgr->IsDown(ACTION_YAW_LEFT);
      bKeys |= m_pcKeyMgr->IsDown(ACTION_YAW_RIGHT);
      bKeys |= m_pcKeyMgr->IsDown(ACTION_PITCH_UP);
      bKeys |= m_pcKeyMgr->IsDown(ACTION_PITCH_DOWN);
      if (!bKeys) {
        if (!(pcSelf->m_sState.m_dwControls & CONTROL_PITCH)) {
          g_fLookY = ABS(fDy);
          pcSelf->m_sState.m_fTargetPitch = fTurnY;
        }
        if (!(pcSelf->m_sState.m_dwControls & CONTROL_YAW)) {
          g_fLookX = ABS(fDx);
          pcSelf->m_sState.m_fTargetYaw = fTurnX;
        }
      } else {
        g_fLookX = 0.0f;
        g_fLookY = 0.0f;
        m_pcWndMgr->SetCenter(m_pcGfx->m_uWidth >> 1, m_pcGfx->m_uHeight >> 1);
      }
      // a quick move of the mouse ends the autopilot
      if (IsPilotOn()) {
        if (ABS(m_pcWndMgr->GetMoveX()) > PILOT_RELEASE_MOVE ||
            ABS(m_pcWndMgr->GetMoveY()) > PILOT_RELEASE_MOVE)
          SetPilotTarget(0);
      }
    }
    pcSelf->Update(m_dwFrameTime);
    // the cursor goes back to the middle by as much as the ship has turned
    if (m_bMouseFlight && !m_bCursorMode && !bKeys &&
        (g_fLookY > 0.0f || g_fLookX > 0.0f)) {
      int iDriftX = ROUND(tanf(g_fFrameYaw) * MOUSE_PLANE_DIST);
      int iDriftY = ROUND(tanf(g_fFramePitch) * MOUSE_PLANE_DIST);
      if (g_cLoginInfo.IsInvertY()) iDriftY = -iDriftY;
      g_fLookX -= iDriftX;
      g_fLookY -= iDriftY;
      int x, y;
      if (ABS(iDriftX) < 1)
        x = m_pcGfx->m_uWidth >> 1;
      else
        x = m_pcWndMgr->m_iCursorX - ROUND(iDriftX);
      if (ABS(iDriftY) < 1)
        y = m_pcGfx->m_uHeight >> 1;
      else
        y = m_pcWndMgr->m_iCursorY + ROUND(iDriftY);
      m_pcWndMgr->SetCenter(x, y);
    }
    // look out of the own ship, which is not drawn
    m_pcGfx->SetCamera(pcGfxObj->m_cNode.GetMatrix(), g_cFrameStats.m_dwTime);
    pcGfxObj->SetEnabled(false);
  }

  // what the displays show of the own ship
  CGfxKtx* pcModel = &pcGfxObj->m_cNode;
  pcSelf->m_dwFps = m_dwFps;
  CGameNet* pcNet = pcSelf->m_pcNet;
  pcSelf->m_dwPing = pcNet->GetPing();
  CDx7Api::SView* pView = &m_pcGfx->m_cView;
  pcSelf->Project(pcSelf, pView, true);
  CShipSystem* pcShields = pcSelf->GetSceneObj()->Get(ceSystemShield);
  if (pcShields != NULL) pcSelf->m_iShields = (int)pcShields->m_fLevel;

  // say when it enters or leaves a zone
  if (pcSelf->m_bInSafeZone) {
    if (!m_bWasInSafeZone) {
#if AOA_VERSION >= AOA_2_9_2
      AddMessageText(g_pcLocale->GetText(LTEXT_ENTERING_SAFE_ZONE));
#else
      AddMessageText("Entering Safe Zone");
#endif
      pcSelf->m_sState.m_dwControls &= ~CONTROL_FIRE;
      g_pcWorld->OnEnterSafeZone(pcSelf);
    }
    m_bWasInSafeZone = true;
  } else {
#if AOA_VERSION >= AOA_2_9_2
    if (m_bWasInSafeZone)
      AddMessageText(g_pcLocale->GetText(LTEXT_LEAVING_SAFE_ZONE));
#else
    if (m_bWasInSafeZone) AddMessageText("Leaving Safe Zone");
#endif
    m_bWasInSafeZone = false;
  }
  if (pcSelf->m_bInHeatZone) {
#if AOA_VERSION >= AOA_2_9_2
    if (!m_bWasInHeatZone)
      AddMessageText(g_pcLocale->GetText(LTEXT_ENTERING_HEAT_ZONE));
#else
    if (!m_bWasInHeatZone) AddMessageText("Entering Heat Zone!");
#endif
    m_bWasInHeatZone = true;
  } else {
#if AOA_VERSION >= AOA_2_9_2
    if (m_bWasInHeatZone)
      AddMessageText(g_pcLocale->GetText(LTEXT_LEAVING_HEAT_ZONE));
#else
    if (m_bWasInHeatZone) AddMessageText("Leaving Heat Zone!");
#endif
    m_bWasInHeatZone = false;
  }
  if (pcSelf->m_bInRadiationZone) {
#if AOA_VERSION >= AOA_2_9_2
    if (!m_bWasInRadiationZone)
      AddMessageText(g_pcLocale->GetText(LTEXT_ENTERING_RADIATION_ZONE));
#else
    if (!m_bWasInRadiationZone) AddMessageText("Entering Radiation Zone!");
#endif
    m_bWasInRadiationZone = true;
  } else {
#if AOA_VERSION >= AOA_2_9_2
    if (m_bWasInRadiationZone)
      AddMessageText(g_pcLocale->GetText(LTEXT_LEAVING_RADIATION_ZONE));
#else
    if (m_bWasInRadiationZone) AddMessageText("Leaving Radiation Zone!");
#endif
    m_bWasInRadiationZone = false;
  }

  // windows whose target is no longer one go on to the next
  int i;
  if (g_pcWorld->m_pcTargets != NULL) {
    for (i = 0; i < g_pcWorld->m_pcTargets->m_ucEntries; i++) {
      CAOATarget* pcInfo = g_pcWorld->m_pcTargets;
      if (!pcInfo->IsTargetable(pcInfo->GetEntry(i), 0))
        g_pcWorld->m_pcTargets->StepTarget(true, DISP_NONE, i);
    }
  }

  // is the own ship lost?
  if (pcSelf->m_pcSceneObj != NULL && m_bFlightModeActive) {
    CShipSystem* pcShields2 = pcSelf->m_pcSceneObj->Get(ceSystemShield);
    CShipSystem* pcHull = pcSelf->m_pcSceneObj->Get(ceSystemInternalHull);
    if (pcHull == NULL)
      g_cLog.Printf(
          "WARNING -- CAOAScene::UpdateActiveEntityList No internal hull");
    else if (pcShields2 == NULL)
      g_cLog.Printf(
          "WARNING -- CAOAScene::UpdateActiveEntityList No shields 2");
    else if (pcHull->m_fLevel <= HULL_LOST_LEVEL)
      g_pcWorld->DoHaveDiedTrivia(
          pcSelf, g_pcWorld->FindSelfByNetId(pcSelf->GetKiller()));
  }
  pcSelf->m_pcSceneObj->UpdateMuzzleSpeed();

  // move the players' ships and list the ones in sight
  int iCount = g_pcWorld->m_ucMaxPlayers;
  for (i = 1; i <= iCount; i++) {
    CPlayer* pcShip = &g_pcWorld->m_acSelf[i];
    if (pcShip->m_bActive && pcShip != pcTarget) {
      DWORD dwId = pcShip->m_dwNetId;
      pcShip->Update(m_dwFrameTime);
      if (pcShip->m_bDead)
        g_pcWorld->RemovePlayer((BYTE)pcShip->m_dwNetId);
      else if (pcShip->m_bActive) {
        pcShip->Project(pcSelf, pView, false);
        if (g_pcWorld->m_pcTargets->HasShip(dwId))
          pcShip->m_pcGfxObj->Project(
              pcModel, (int)(m_pcGfx->m_c3DSurface.m_fViewDist + 0.5f),
              &m_pcGfx->m_ptCenter);
#if AOA_VERSION >= AOA_2_9_2
        if (pcTargets->IsVisible(pcShip) ||
            (pcShip->m_bPassable && pcShip->m_bEnabled && pcShip->m_bActive)) {
#else
        if (pcTargets->IsVisible(pcShip)) {
#endif
          m_pasRadarMarks[m_dwRadarMarks].m_pcShip = pcShip;
          AddEntity(&pcShip->m_sState);
          m_dwRadarMarks++;
        }
      }
    }
  }

  // the same for all other ships and the missiles
  int iLimit = g_pcWorld->m_usMaxObjects;
  for (i = 0; i <= iLimit; i++) {
    CGameShip* pcShip = g_pcWorld->GetShip(i);
    if (!pcShip->m_bActive || pcShip == pcTarget) continue;
    if (pcShip->m_bDead)
      g_pcWorld->RemoveShip((unsigned short)pcShip->m_dwNetId);
    else {
      DWORD dwId = pcShip->m_dwNetId;
      pcShip->Update(m_dwFrameTime);
      if (pcShip->m_bActive) {
        pcShip->Project(pcSelf, pView, false);
        if (g_pcWorld->m_pcTargets->HasShip(dwId) || pcShip->m_bMissile)
          pcShip->m_pcGfxObj->Project(
              pcModel, (int)(m_pcGfx->m_c3DSurface.m_fViewDist + 0.5f),
              &m_pcGfx->m_ptCenter);
#if AOA_VERSION >= AOA_2_9_2
        if (pcShip->m_pcGfxObj != NULL &&
            (pcTargets->IsVisible(pcShip) ||
             (pcShip->m_bPassable && pcShip->m_bEnabled &&
              pcShip->m_bActive))) {
#else
        if (pcShip->m_pcGfxObj != NULL && pcTargets->IsVisible(pcShip)) {
#endif
          m_pasRadarMarks[m_dwRadarMarks].m_pcShip = pcShip;
          AddEntity(&pcShip->m_sState);
          m_dwRadarMarks++;
        }
      }
    }
  }

  // the autopilot
#if AOA_VERSION >= AOA_2_8_2
  CGameShip* pcLock = pcSelf->GetAutoPilot()->m_pcTarget;
#else
  CGameShip* pcLock = m_pcPilot->m_pcTarget;
#endif
  if (pcLock != NULL) {
#if AOA_VERSION >= AOA_2_8_2
    if (!pcLock->m_bActive || !pcLock->m_bEnabled) SetPilotTarget(0);
#else
    if (pcLock->m_bActive && pcLock->m_bEnabled)
      m_pcPilot->Update(g_pcWorld->GetSelf());
    else
      SetPilotTarget(0);
#endif
  }
#if AOA_VERSION >= AOA_2_8_2
  g_cPracticeCombat.Update(pView->m_dwTime);
#endif

  // everything else in the world
  g_pcWorld->UpdateTimers();
  g_pcWorld->UpdateActiveTerrain(m_dwFrameTime, pView);
  g_pcWorld->UpdateWarnings(0);
  g_pcWorld->ProcessZones(g_pcWorld->GetSelf());
  g_pcGunShotsMgr->Advance(g_cFrameStats.m_dwTime);
  // and what the displays show of it
  if (!m_pcOptions->m_bVisible && m_pcGfx->m_bActive) {
    m_pcGfx->UpdateView(pView);
    m_pcGfx->DrawArena(g_pcWorld->m_pcTargets, pView);
    CGameShip* pcFocus = g_pcWorld->m_pcTargets->GetFocusShip();
    if (g_pcDxTgtShip != NULL && pcFocus != NULL &&
        pcFocus->m_pcSceneObj != NULL)
      g_pcDxTgtShip->SetShip(pcFocus->m_pcSceneObj, pcFocus->m_pcGfxObj, false);
  }
  RefreshUserList();
  m_pcMentor->m_pcText->Update();
}

// The part of a frame before drawing: mouse, messages, ships, music, and the
// joystick, which steers the own ship or the camera.
// FUNCTION: AOA_2_8_0 0x44C090
// ?TickScene@CAOAScene@@IAE_NXZ
bool CAOAScene::TickScene() {
  (this->*m_pfnMouse)();
  g_pcComm->CheckEvents();
  m_dwRadarMarks = 0u;
  memset(m_pasRadarMarks, 0, RADARMARKS_CLEARED);

  CPlayer* pcSelf = g_pcWorld->GetSelf();
  CGfxObj* pcGfxObj = pcSelf->m_pcGfxObj;
  if (pcGfxObj != NULL) UpdateActiveEntityList(pcSelf, pcGfxObj);
  UpdateMusicEngine();
  if (g_pcWorld->m_bTrackTerrain) g_pcWorld->UpdateTerrain();

  // Joystick.
  if (!(g_cJoystick.m_dwOptions & JOY_READY)) return true;
  if (!g_bAppActive) return true;
  g_cJoystick.Poll();
  if (m_pcKeyMgr != NULL) m_pcKeyMgr->SetJoyState(&g_cJoystick.m_sState);
  if (m_bMouseFlight) return true;
  if (g_pcWorld->m_bSelfOnAI) return true;
  if (!g_cLoginInfo.IsJoystick()) return true;

  CPlayer* pcPlayer = g_pcWorld->GetSelf();
  // the stick turns the ship
  if (g_iJoyMode == JOYMODE_TURN) {
    float fSens =
        m_pcJoyWin != NULL ? m_pcJoyWin->GetCurve() : JOY_CURVE_DEFAULT;
    DWORD dwControls = pcPlayer->m_sState.m_dwControls;
    // the curve a * x + (1 - a) * x * x that gives fSens at x = 0.5
    float fLin = (0.25f - fSens) * -4.0f;
    float fSq = 1.0f - fLin;
    if (!(dwControls & CONTROL_PITCH)) {
      long lPos = g_cJoystick.m_lY;
      float fTilt = (float)lPos / (float)g_cJoystick.m_iRangeY;
      float fAbs = ABS(fTilt);
      float fOut = fAbs * fLin + fTilt * fTilt * fSq;
      if (lPos < 0) {
        fOut = -fOut;
      }
      fOut = g_cJoystick.m_iRangeY * fOut;
      if (g_cLoginInfo.IsInvertY())
        pcPlayer->m_sState.m_fTargetPitch = -fOut;
      else
        pcPlayer->m_sState.m_fTargetPitch = fOut;
    }
    if (!(dwControls & CONTROL_YAW)) {
      long lPos = g_cJoystick.m_lX;
      float fTilt = (float)lPos / (float)g_cJoystick.m_iRangeX;
      float fAbs = ABS(fTilt);
      float fOut = fAbs * fLin + fTilt * fTilt * fSq;
      if (lPos < 0) {
        fOut = -fOut;
      }
      pcPlayer->m_sState.m_fTargetYaw = g_cJoystick.m_iRangeX * fOut;
    }
    if (!(dwControls & CONTROL_ROLL)) {
      long lPos = g_cJoystick.m_lZ;
      float fTilt = (float)lPos / (float)g_cJoystick.m_iRangeZ;
      float fAbs = ABS(fTilt);
      float fOut = fAbs * fLin + fTilt * fTilt * fSq;
      if (lPos < 0) {
        fOut = -fOut;
      }
      pcPlayer->m_sState.m_fTargetRoll = g_cJoystick.m_iRangeZ * fOut;
    }
    // a clear move of the stick ends the autopilot
    if (SELF_PILOT->m_pcTarget != NULL) {
      int iDead = g_cJoystick.m_iRangeX / JOY_PILOT_RELEASE_PART;
      if (ABS(g_cJoystick.m_lX) > iDead || ABS(g_cJoystick.m_lY) > iDead)
        SetPilotTarget(0);
    }
    // the stick moves the ship sideways, up and down
  } else if (g_iJoyMode == JOYMODE_SKEW) {
    SShipState* psState = &g_pcWorld->GetSelf()->m_sState;
    psState->m_fTargetPitch = 0.0f;
    psState->m_fTargetYaw = 0.0f;
    psState->m_fTargetRoll = 0.0f;
    int iDead = g_cJoystick.m_iRangeX / JOY_DEAD_PART;
    if (g_cJoystick.m_lX > iDead)
      psState->m_dwControls =
          (psState->m_dwControls & ~CONTROL_LEFT) | CONTROL_RIGHT;
    else if (g_cJoystick.m_lX < -iDead)
      psState->m_dwControls =
          (psState->m_dwControls & ~CONTROL_RIGHT) | CONTROL_LEFT;
    else
      psState->m_dwControls &= ~(CONTROL_LEFT | CONTROL_RIGHT);
    if (g_cJoystick.m_lY > iDead)
      psState->m_dwControls =
          (psState->m_dwControls & ~CONTROL_UP) | CONTROL_DOWN;
    else if (g_cJoystick.m_lY < -iDead)
      psState->m_dwControls =
          (psState->m_dwControls & ~CONTROL_DOWN) | CONTROL_UP;
    else
      psState->m_dwControls &= ~(CONTROL_UP | CONTROL_DOWN);
  }

  // watching another ship: the stick turns the camera, the throttle moves it
  // away
  if (g_pcWorld->GetSelf()->m_bChaseTarget) {
    if (!m_pcKeyMgr->m_bKeyDown) {
      m_pcChaseView->TurnPitch(
          -(g_cJoystick.m_lY * JOY_VIEW_ANGLE / g_cJoystick.m_iRangeY), 0);
      m_pcChaseView->TurnYaw(
          -(g_cJoystick.m_lX * JOY_VIEW_ANGLE / g_cJoystick.m_iRangeX), 0);
      m_pcChaseView->TurnRoll(
          g_cJoystick.m_lZ * JOY_VIEW_ANGLE / g_cJoystick.m_iRangeZ, 0);
      CChaseView* pcView = m_pcChaseView;
      float fDist = (pcView->m_sRange.m_fMax - pcView->m_sRange.m_fMin) *
                        (g_cJoystick.m_lThrottle / JOY_THROTTLE_STEP *
                         JOY_THROTTLE_STEP) /
                        g_cJoystick.m_iRangeThrottle +
                    pcView->m_sRange.m_fMin;
#if AOA_VERSION >= AOA_2_9_2
      if (s_fChaseDist != fDist) m_pcChaseView->SetDistInRange(fDist);
#else
      if (s_fChaseDist != fDist) pcView->m_fDist = fDist;
#endif
      s_fChaseDist = fDist;
      m_iLastThrottle = -1;
    }
    if (g_pcWorld->GetSelf()->m_bChaseTarget) return true;
  }

  // the throttle: forward and back from its middle, or the speed, finer at the
  // lower end
  CPlayer* pcMe = g_pcWorld->GetSelf();
  SFlightLimits* psLimits = pcMe->m_pcSceneObj->GetLimits();
  if (g_cLoginInfo.IsJoyThrottleTrim()) {
    int iRange = g_cJoystick.m_iRangeThrottle;
    int iDead = iRange / JOY_DEAD_PART;
    int iPos = g_cJoystick.m_lThrottle - (iRange >> 1);
    // (the place of its flag in .bss counts the blocks in front, so the braces
    // around single statements above stay)
    static int s_iPreviousJoyThrottle = iPos;  // 0x5E3578
    if (iPos != s_iPreviousJoyThrottle) {
      s_iPreviousJoyThrottle = iPos;
      if (ABS(iPos) > iDead) {
        if (iPos < 0)
          pcMe->m_sState.m_dwControls =
              (pcMe->m_sState.m_dwControls & ~CONTROL_BACK) | CONTROL_FORWARD;
        else
          pcMe->m_sState.m_dwControls =
              (pcMe->m_sState.m_dwControls & ~CONTROL_FORWARD) | CONTROL_BACK;
      } else
        pcMe->m_sState.m_dwControls &= ~(CONTROL_FORWARD | CONTROL_BACK);
    }
  } else if (!g_pcWorld->m_bThrottleLocked) {
    float fMax = (float)psLimits->m_usMaxSpeed;
    float fRange = (float)g_cJoystick.m_iRangeThrottle;
    float fCubic = (JOY_TOP_SPEED - fMax) / (fRange * fRange * fRange);
    fRange = (int)((fRange - g_cJoystick.GetThrottle()) / JOY_THROTTLE_STEP_F) *
             JOY_THROTTLE_STEP_F;
    float fThrottle = fMax + (fRange * fRange * fRange) * fCubic;
    double dThrottle = fThrottle >= 0.0f ? fThrottle + 0.5 : fThrottle - 0.5;
    if (m_iLastThrottle >= 0 && m_iLastThrottle != g_cJoystick.GetThrottle())
      pcMe->m_sState.m_sLimits.m_usMaxSpeed = (unsigned short)dThrottle;
    if (m_iLastThrottle >= 0 || g_cJoystick.GetThrottle() != 0)
      m_iLastThrottle = g_cJoystick.GetThrottle();
  }
  return true;
}

// One frame: the time, the world, then either the options screen or the picture
// with its windows. Returns false when the scene is over.
// FUNCTION: AOA_2_8_0 0x44D410
// ?Frame@CAOAScene@@QAE_NXZ
bool CAOAScene::Frame() {
  if (g_bQuit || m_bQuitting) return false;

  UpdateTime();
  m_cInput.SetMenuShown(m_pcOptions->m_bVisible);
  if (!m_pcOptions->m_bVisible) m_pcGfx->m_pcTextMgr->SetLayer(0);
  if (!TickScene()) return false;

  if (m_dwFrameTime > 0u) {
    g_dwFrameTriangles = 0u;
    g_dwFrameVertices = 0u;
    g_pcGunShotsMgr->Update();
    g_pcWorld->Update();
    m_pcWinMgr->Tick(g_pcTime->m_dwNow);
    m_pcOptions->Tick(g_pcTime->m_dwNow);
    if (m_pcOptions->m_bVisible) {
      m_pcOptions->Update(&g_pcGfx->m_cView);
      if (g_bQuit) return true;
      IDirect3DDevice7* piDevice = m_pcGfx->m_c3DSurface.m_piDevice;
      m_pcOptions->Render(piDevice, true);
      piDevice->BeginScene();
      m_pcGfx->m_pcTextMgr->Draw(piDevice);
      if (m_pcWndMgr->m_bShowCursor && m_bCursorMode)
        m_pcGfx->DrawCursor(m_pcWndMgr->GetX(), m_pcWndMgr->GetY(), false);
      piDevice->EndScene();
    } else {
      m_pcWinMgr->Update();
      (this->*m_pfnDraw)();
      if (m_pcGfx->m_bActive) {
        m_pcMentor->Update();
#if AOA_VERSION >= AOA_2_9_2
        UpdatePlayerInfo();
#endif
        if (g_bDrawGfxWins)
          m_pcGfxWinMgr->Draw((unsigned long)m_pcGfx->m_c3DSurface.m_pcTarget);
        IDirect3DDevice7* piDevice = m_pcGfx->m_c3DSurface.m_piDevice;
        piDevice->BeginScene();
        m_pcUserListDx->Update(g_pcTime->m_dwNow);
        m_pcUserListDx->Draw(piDevice);
        m_pcJoyWin->Draw();
        m_pcWinMgr->Draw();
        m_pcMentor->Draw(piDevice, 0);
        if (m_pcWndMgr->m_bShowCursor && m_bCursorMode)
          m_pcGfx->DrawCursor(m_pcWndMgr->GetX(), m_pcWndMgr->GetY(), false);
        piDevice->EndScene();
      }
      m_dwFrameCount++;
    }
    if (m_pcGfx->m_bActive) m_pcGfx->PageFlip(true);
  }
  m_pcWndMgr->Tick();
  return g_iSceneExit == 0;
}

struct SScreenPoint : public POINT {
  SScreenPoint(int iX, int iY) {
    x = iX;
    y = iY;
  }
};

// The length with y and z squared and added first
struct CShipVector : public CVector {
  CShipVector(float fX, float fY, float fZ) : CVector(fX, fY, fZ) {}
#if AOA_VERSION >= AOA_2_9_2
  CShipVector(const D3DVECTOR& rvVec) {
    x = rvVec.x;
    y = rvVec.y;
    z = rvVec.z;
  }
#endif
  float GetSquare() const {
    return (x * x) + ((float)(y * y) + (float)(z * z));
  }
  float GetLen() const { return sqrtf(GetSquare()); }
};

// Draws a frame of the flight: the target windows, the arena, the explosions
// and the texts over them.
// FUNCTION: AOA_2_8_0 0x44D690
// ?DrawFlight@CAOAScene@@QAEXXZ
void CAOAScene::DrawFlight() {
  // no missile can lock on from inside a safe zone
  if (g_pcWorld->GetSelf()->m_bInSafeZone) {
    for (int i = 0; i < g_pcWorld->GetTargets()->GetEntryCount(); i++)
      g_pcWorld->GetTargets()->SetPercentLock(0.0f, i);
  } else
    g_pcWorld->GetTargets()->UpdateLocks();

  // the windows of the targets, of the kind in use
#if AOA_VERSION >= AOA_2_9_2
  m_pcTgtWins->Update();
#else
  if (UsesTgtWinMgr())
    GetTgtWinMgr()->Update();
  else
    m_pcTgtWins->Update();
#endif

  if (!m_pcGfx->IsActive()) m_pcGfx->GetTrails()->Update(g_pcGfx->GetView());

  if (m_pcGfx->IsActive() && !m_pcOptions->IsVisible()) {
    IDirect3DDevice7* piDevice = m_pcGfx->GetDev();
    // the pictures of the target windows
    unsigned int i;
#if AOA_VERSION < AOA_2_9_2
    if (UsesTgtWinMgr()) {
      for (i = 0u; i < TARGETWIN_COUNT; i++) {
        CAoATgtWin* pcWin = GetTgtWinMgr()->GetIndexedWin(i);
        SPlacedImage* psView = m_pcGfx->GetPreRenderItem(i);
        if (!psView)
          pcWin->ShowView(false);
        else if (pcWin && pcWin->m_bView && pcWin->m_bViewDirty &&
                 pcWin->m_pcTarget && pcWin->IsVisible()) {
          SRect rcView = pcWin->GetViewRect();
          CGameShip* pcTarget = pcWin->m_pcTarget;
          psView->m_pcItem = pcTarget->GetGfxObj();
          CDxMesh::ToD3DInverse(&psView->m_sMatrix, pcWin->GetView());
          psView->MoveTo(pcWin->m_rcHit.left + rcView.left,
                         pcWin->m_rcHit.top + rcView.top);
        } else
          psView->m_pcItem = NULL;
      }
    } else
#endif
    {
      for (i = 0u; i < CDxTgtWinSet::WIN_COUNT; i++) {
        CDxTgtWin* pcWin = m_pcTgtWins->TARGET_WINDOW(i);
        SPlacedImage* psView = m_pcGfx->GetPreRenderItem(i);
        if (!psView)
          pcWin->SetView(false);
        else if (pcWin && pcWin->m_bView && pcWin->m_bViewDirty &&
                 pcWin->m_pcTarget && pcWin->IsVisible()) {
          SRect* prcView = pcWin->GetViewRect();
          CGameShip* pcTarget = pcWin->m_pcTarget;
          psView->m_pcItem = pcTarget->GetGfxObj();
          CDxMesh::ToD3DInverse(&psView->m_sMatrix, pcWin->GetView());
          psView->MoveTo(pcWin->m_sScreen.left + prcView->left,
                         pcWin->m_sScreen.top + prcView->top);
        } else
          psView->m_pcItem = NULL;
      }
    }
    m_pcGfx->UpdateRenderElements(true);
    m_pcExplosions->Update(g_pcGfx->GetView());
    m_pcGfx->ExtendRange(m_pcExplosions->GetNearest(),
                         m_pcExplosions->GetFarthest());
    m_pcGfx->ShowFps(g_dwPlayTime, m_dwFrameCount, m_dwFps);

    // the texts
    CStr cText;
#if AOA_VERSION < AOA_2_9_2
    cText.Format("Bounty: %.1f", g_pcWorld->GetSelf()->m_fBounty);
    {
      g_pcGfx->GetTextMgr()->PlaceText(
          0, m_cSceneTexts[SCENETEXT_BOUNTY], cText, SCENECOLOR_BOUNTY,
          TEXT_SIZE_UNUSED,
          &SScreenPoint(m_pcGfx->m_uWidth >> 1, BOUNTY_TEXT_Y), false,
          DXTEXT_CENTER);
    }
#endif
    if (g_pcWorld->GetSelf()->GetFlag()) {
      cText.Format("Flag: %.1f",
                   g_pcWorld->GetSelf()->GetCarryTime() / MS_PER_SECOND_F);
      g_pcGfx->GetTextMgr()->PlaceText(
          0, m_cSceneTexts[SCENETEXT_FLAG], cText, SCENECOLOR_WARNING,
          TEXT_SIZE_UNUSED, &SScreenPoint(m_pcGfx->m_uWidth >> 1, FLAG_TEXT_Y),
          false, DXTEXT_CENTER);
    }
    if (IS_SELF_PILOT_ON) {
      g_pcGfx->GetTextMgr()->PlaceText(
          0, m_cSceneTexts[SCENETEXT_INTERCEPT], NULL, SCENECOLOR_WARNING,
          TEXT_SIZE_UNUSED,
          &SScreenPoint(m_pcGfx->m_uWidth >> 1,
                        (m_pcGfx->m_uHeight >> 1) - INTERCEPT_TEXT_RISE),
          false, DXTEXT_CENTER);
    } else if ((g_pcWorld->GetSelf()->m_sState.m_dwControls & CONTROL_HOLD) ==
               CONTROL_HOLD) {
      g_pcGfx->GetTextMgr()->PlaceText(
          0, m_cSceneTexts[SCENETEXT_VECTOR_LOCK], NULL, SCENECOLOR_VECTOR_LOCK,
          TEXT_SIZE_UNUSED,
          &SScreenPoint(m_pcGfx->m_uWidth >> 1, VECTOR_LOCK_TEXT_Y), false,
          DXTEXT_CENTER);
    }
    if (g_pcWorld->GetSelf()->m_bInvulnerable) {
      g_pcGfx->GetTextMgr()->PlaceText(
          0, m_cSceneTexts[SCENETEXT_NO_DAMAGE], NULL, SCENECOLOR_WARNING,
          TEXT_SIZE_UNUSED,
          &SScreenPoint(m_pcGfx->m_uWidth >> 1,
                        (m_pcGfx->m_uHeight >> 1) - NO_DAMAGE_TEXT_RISE),
          false, DXTEXT_CENTER);
    }

#if AOA_VERSION < AOA_2_9_2
    GetTimeWin()->Update(g_pcTime->GetNow());
#endif
    // the picture, from the back to the front
    m_pcGfx->ClearPicture(m_pcGfx->IsNebulae());
    piDevice->BeginScene();
    if (m_pcGfx->IsNebulae()) m_pcGfx->DrawBackground(false);
    m_pcGfx->DrawStars(false);
    m_pcGfx->DrawSceneObjects(false);
    GetSpeedDisplay()->Draw(piDevice, 0);
#if AOA_VERSION >= AOA_2_9_2
    m_pcHealthDisplay->Draw(piDevice, false);
    m_pcHudList->Update();
    m_pcHudList->Draw(piDevice);
#endif
    GetMslDisplay()->Update();
    GetMslDisplay()->Draw();
    m_pcGfx->DrawHud(false);
    m_pcUserListDx->Update(g_pcTime->GetNow());
    m_pcUserListDx->Draw(piDevice);
    m_pcOptions->Render(piDevice, false);
#if AOA_VERSION >= AOA_2_9_2
    m_pcTgtWins->Draw();
#else
    if (!UsesTgtWinMgr()) m_pcTgtWins->Draw();
#endif
    m_pcGfx->DrawPreRendered(false);
    if (!g_bDrawGfxWins && GetWndMgr()->m_bShowCursor && m_bCursorMode)
      m_pcGfx->DrawCursor(GetWndMgr()->GetX(), GetWndMgr()->GetY(), false);
    piDevice->EndScene();
    GetShipSysWin()->CheckBar(NULL);
#if AOA_VERSION < AOA_2_9_2
    if (g_bDrawGfxWins && UsesTgtWinMgr())
      GetTgtWinMgr()->Draw((unsigned long)m_pcGfx->GetTarget());
#endif
  }

  // the speed shown with the next picture
  CGameShip* pcSelf = g_pcWorld->GetSelf();
#if AOA_VERSION >= AOA_2_9_2
  CVector vVel(pcSelf->m_sState.GetVelocity().x,
               pcSelf->m_sState.GetVelocity().y,
               pcSelf->m_sState.GetVelocity().z);
  float fSpeed = vVel.GetLenRoot();
#else
  CShipVector vVel(pcSelf->m_sState.GetVelocity().x,
                   pcSelf->m_sState.GetVelocity().y,
                   pcSelf->m_sState.GetVelocity().z);
  float fSpeed = vVel.GetLen();
#endif
  GetSpeedDisplay()->SetSpeed(
      (int)(fSpeed / UNITS_PER_METER_F),
      pcSelf->m_sState.m_sLimits.m_usMaxSpeed / UNITS_PER_METER);
#if AOA_VERSION >= AOA_2_9_2
  float fLevel;
  float fMax;
  pcSelf->m_pcSceneObj->GetLevelPercent(&fLevel, &fMax);
  m_pcHealthDisplay->SetLevel(fLevel, fMax);
#endif
}

// FUNCTION: AOA_2_8_0 0x44DDE0
// ?StationGameLoop@CAOAScene@@QAEXXZ
void CAOAScene::StationGameLoop() {
  if (m_pcGfx->m_bActive) m_pcGfx->Clear();
  if (!g_pcWorld->m_bOffline && g_dwPlayTime > FORCE_FLIGHT_TIME) {
    g_cLog.Printf("Status (StationGameLoop) forcing game into flight loop.");
    SetupFlightMode();
  }
}

// Called when the player enters an arena: puts the ship in its place, shows the
// windows again and lets DrawFlight draw from now on.
// FUNCTION: AOA_2_8_0 0x44DE30
// ?SetupFlightMode@CAOAScene@@QAE_NXZ
bool CAOAScene::SetupFlightMode() {
  g_cLog.Printf("(LoginTrace) SetupFlightMode()..Begin");
  g_cLog.Printf("ENTER [CAOAScene::SetupFlightMode]");
  m_bFlightModeActive = true;
  g_pcComm->SetNextEvent(EVENT_REFRESH_WORLD_INTERNALS);
  m_pfnMouse = &CAOAScene::HandleMouse;
  CGamePlayer* pcPlayer = g_pcWorld->GetSelf()->m_pcPlayer;
#if AOA_VERSION >= AOA_2_9_2
  if (pcPlayer) {
    g_cLog.Printf("Setting player to [%.0f] [%.0f] [%.0f]", pcPlayer->m_fX,
                  pcPlayer->m_fY, pcPlayer->m_fZ);
    pcPlayer = g_pcWorld->GetSelf()->m_pcPlayer;
#else
  if (pcPlayer)
#endif
    g_pcWorld->GetSelf()->m_sState.SetPos(pcPlayer->m_fX, pcPlayer->m_fY,
                                          pcPlayer->m_fZ);
#if AOA_VERSION >= AOA_2_9_2
  }
#endif
  else {
    g_cLog.Printf("PANIC CAOAScene::SetupFlightMode playerinfo NULL");
    g_pcWorld->GetSelf()->m_sState.SetPos(0.0f, 0.0f, 0.0f);
  }
  if (m_pcGfx->m_bActive) m_pcGfx->ResetProjection();
  g_pcWorld->m_pcTargets->ResetWindows();
#if AOA_VERSION >= AOA_2_9_2
  if (g_pcWorld->m_bOffline) {
    // the training ships, all of them allied and in windows of their own
    SetTargetDisposition(DISP_ALLIED);
    g_pcWorld->m_pcTargets->StepTarget(true, DISPSLOT_ALLIED,
                                       TARGETWINDOW_CURRENT);
    g_pcWorld->m_pcTargets->StepWindow(true);
    SetTargetDisposition(DISP_ALLIED);
    g_pcWorld->m_pcTargets->StepTarget(true, DISPSLOT_ALLIED,
                                       TARGETWINDOW_CURRENT);
    g_pcWorld->m_pcTargets->StepWindow(true);
    SetTargetDisposition(DISP_ALLIED);
    g_pcWorld->m_pcTargets->StepTarget(true, DISPSLOT_ALLIED,
                                       TARGETWINDOW_CURRENT);
    g_pcWorld->m_pcTargets->StepWindow(true);
    m_pcShipSysWin->SetVisible(true);
    m_pcDamageDisp->SetVisible(true);
  } else {
    g_bPilotAllowed = true;
    g_pcWorld->m_bUnusedHelpAllowed = true;
  }
#endif
  g_pcSound->StartStreams();
  for (SZone* psZone = g_pcWorld->m_pcZones->m_psSafe; psZone;
       psZone = psZone->m_psNext)
    m_pcGfx->AddZone(psZone->m_pcBox);
  m_pcGfxWinMgr->RestoreState();
  m_cTextWins[TEXTWIN_DEBUG].Hide();
  m_pcRadar->Show();
  m_pcRangeDisp->Show();
  m_pcGammaWin->SetVisible(false);
  m_pcGfx->m_pcGunHeatDisplay->SetVisible(true);
  m_pcWinMgr->RestoreState();
  m_pcOptions->Show(false);
  m_pfnDraw = &CAOAScene::DrawFlight;
  EndWakeupTimer();
  m_cTextWins[TEXTWIN_AHMED].Hide();
#if AOA_VERSION >= AOA_2_9_2
  m_pcWarpWin->Hide();
#endif
  if (!g_pcGfx->m_bActive)
    m_pcChatWin->AddListener((IChatLineNotify*)&g_cAOAChatDlg);
  g_cLog.Printf("(LoginTrace) SetupFlightMode()..End");
  return true;
}
// Called before the player enters an arena: loads the player's settings and
// keys, unless they are in use already, and hides the windows of the flight.
// FUNCTION: AOA_2_8_0 0x44E040
// ?SetupWorldMode@CAOAScene@@QAE_NXZ
bool CAOAScene::SetupWorldMode() {
  g_cLog.Printf("[CAOAScene::SetupWorldMode]");
  g_iSceneExit = 0;
  g_cLog.Printf("(LoginTrace) SetupWorldMode().. Begin");
  m_pfnDraw = &CAOAScene::StationGameLoop;
  if (m_bFlightModeActive)
    g_cLog.Printf("CAOAScene::SetupWorldMode m_bFlightModeActive <TRUE>");
  else {
    g_cLog.Printf("CAOAScene::SetupWorldMode m_bFlightModeActive <FALSE>");
    if (!g_cLoginInfo.GetNameStr().IsEmpty())
      CreateDirectory(g_cLoginInfo.GetName(), NULL);
    CDataFile cFile;
    CStr cPath;
    if (!g_cLoginInfo.GetNameStr().IsEmpty()) {
      cPath.Format("%s\\%s.prf", g_cLoginInfo.GetName(),
                   g_cLoginInfo.GetName());
      cFile.Load(cPath, FILE_READ | FILE_BINARY);
      g_cLog.Printf("CAOAScene::SetupWorldMode [%s]", cPath);
    }
    if (!cFile.IsLoaded() || !cFile.GetSize()) {
      cFile.Load("aoadefaults.prf", FILE_READ | FILE_BINARY);
      g_cLog.Printf(
          "CAOAScene::SetupWorldMode not valid..using aoadefaults.prf");
    }
    if (cFile.IsLoaded() && cFile.GetSize()) {
      g_cLog.Printf("CAOAScene::SetupWorldMode initting");
      m_cPrefs.Read(cFile.m_cData);
      LoadSettings();
    } else {
      g_cLog.Printf("CAOAScene::SetupWorldMode STILL not valid");
      ResetHudDisplays();
    }
    m_pcKeyMgr->RestoreDefaults();
    SetDefaultKeys();
    LoadKeymaps();
    RecallKeymap(0);
    if (m_pcGfx->IsActive()) {
      m_pcGfxWinMgr->SaveState();
      m_pcGfxWinMgr->HideAll();
      m_pcGfxWinMgr->Find("AoA Info Win")->Show();
      m_pcWinMgr->SaveState();
      m_pcWinMgr->HideAll();
      m_pcGfx->ClearPicture(false);
    }
  }
  m_bFlightModeActive = false;
  m_pfnMouse = &CAOAScene::HandleMouse;
  g_cLog.Printf("(LoginTrace) SetupWorldMode().. End");
  return true;
}

// FUNCTION: AOA_2_8_0 0x44E370
// ?OnObjectAllocated@CAOAScene@@UAEXPAVCGameShip@@@Z
void CAOAScene::OnObjectAllocated(CGameShip* pcShip) {
  m_pcGfx->AddShip(pcShip);
}

// FUNCTION: AOA_2_8_0 0x44E390
// ?OnSelfAdded@CAOAScene@@UAEXPAVCGameShip@@_N@Z
void CAOAScene::OnSelfAdded(CGameShip* pcShip, bool bSelf) {
  if (!bSelf) m_pcGfx->AddShip(pcShip);
  if (pcShip->m_dwNetId & NETID_PLAYER_MASK)
    m_pcUserListDx->AddPlayer(pcShip, bSelf);
}

// FUNCTION: AOA_2_8_0 0x44E3D0
// ?OnObjectNameChanged@CAOAScene@@UAEXPAVCGameShip@@_N@Z
void CAOAScene::OnObjectNameChanged(CGameShip* pcShip, bool bSelf) {
  m_pcGfx->UpdateShipName(pcShip);
  if (pcShip->IsPlayer()) m_pcUserListDx->Refresh(pcShip);
}

// FUNCTION: AOA_2_8_0 0x44E400
// ?OnPlayerLoaded@CAOAScene@@UAEXPAVCGameShip@@_N@Z
void CAOAScene::OnPlayerLoaded(CGameShip* pcShip, bool bSelf) {
  CStr cText;
  cText.Format("%s entering scene", pcShip->m_szName);
  MessageFrom(0, NULL, cText.m_pcStr);
  if (bSelf)
    m_pcUserListDx->ShowDetails(((CPlayer*)pcShip)->m_pcPlayer->m_dwAccess >=
                                ACCESS_REF);
  m_pcUserListDx->Refresh(pcShip);
}

// FUNCTION: AOA_2_8_0 0x44E4B0
// ?OnObjectRemoved@CAOAScene@@UAEXPAVCGameShip@@@Z
void CAOAScene::OnObjectRemoved(CGameShip* pcShip) {
  m_pcGfx->RemoveShip(pcShip);
  if (g_pcWorld->GetTargets()->HasShip(pcShip->GetNetId())) {
    CAOATarget* pcTargets = g_pcWorld->m_pcTargets;
    pcTargets->SetWindowTarget(pcTargets->FindWindow(pcShip->GetNetId()), 0u);
  }
#if AOA_VERSION < AOA_2_9_2
  m_pcTgtWinMgr->Drop(pcShip);
#endif
  m_pcTgtWins->RemoveShip(pcShip);
  if (pcShip->IsPlayer() || pcShip->m_bPlayer)
    m_pcUserListDx->RemovePlayer(pcShip);
}

// FUNCTION: AOA_2_8_0 0x44E550
// ?OnSelfRemoved@CAOAScene@@UAEXPAVCGameShip@@_N@Z
void CAOAScene::OnSelfRemoved(CGameShip* pcShip, bool bSelf) {
  m_pcGfx->RemoveShip(pcShip);
#if AOA_VERSION < AOA_2_9_2
  m_pcTgtWinMgr->Drop(pcShip);
#endif
  m_pcTgtWins->RemoveShip(pcShip);
  m_pcUserListDx->RemovePlayer(pcShip);
  for (BYTE i = 0u; i < TARGETWIN_COUNT; i++)
    if (g_pcWorld->m_pcTargets->GetWindowTarget(i) == pcShip->m_dwNetId)
      g_pcWorld->m_pcTargets->SetWindowTarget(i, 0u);
  CStr cText;
  cText.Format("%s leaving scene", pcShip->m_szName);
  MessageFrom(0, NULL, cText.m_pcStr);
}

// A ship has got another model. For the own ship its settings are loaded, and
// the windows show its systems.
// FUNCTION: AOA_2_8_0 0x44E640
// ?OnVesselChanged@CAOAScene@@UAEXPAVCGameShip@@_N@Z
void CAOAScene::OnVesselChanged(CGameShip* pcObject, bool bSelf) {
#line LINE_IN(2497, 2505, 2674)
  AOA_ASSERT(pcObject);
  if (bSelf) {
    g_cLog.Printf("(LoginTrace) initializing player vessel(%s)..Begin",
                  pcObject->m_pcSceneObj->GetTypeNamePtr()->Str());
    LoadShipSettings();
    InitPlayerShipControls(pcObject);
    if (m_pcShipSysWin) m_pcShipSysWin->LinkToObject(pcObject);
    if (m_pcWeaponGroups) m_pcWeaponGroups->LinkToObject(pcObject);
    if (m_pcDamageDisp) m_pcDamageDisp->SetObject(pcObject->m_pcSceneObj);
    CSceneObj* pcSystems = pcObject->m_pcSceneObj;
    if (pcSystems->m_uRole == SCENEROLE_FIGHTER)
      g_cLoginInfo.m_cVessel = pcSystems->m_cTypeName.m_pcStr;
    m_pcOptions->SelectFighter(pcSystems->m_cTypeName.m_pcStr, 1);
    if (m_pcGfx->m_bActive) m_pcMslDisplay->SetSystems(pcSystems);
    g_cLog.Printf("(LoginTrace) initializing player vessel..End");
  } else {
    if (!pcObject->m_bTerrain) {
#if AOA_VERSION < AOA_2_9_2
      m_pcTgtWinMgr->Refresh(pcObject);
#endif
      m_pcTgtWins->UpdateShip(pcObject);
    }
    if (pcObject->m_bPlayer) m_pcUserListDx->AddPlayer(pcObject, false);
  }
  if (m_pcGfx) m_pcGfx->SetupShip(pcObject, bSelf);
  if (pcObject->IsPlayer() && (WORD)pcObject->m_dwNetId)
    m_pcUserListDx->Refresh(pcObject);
  m_iLastThrottle = -1;
}

// FUNCTION: AOA_2_8_0 0x44E800
// ?OnObjectGfxChanged@CAOAScene@@UAEXPAVCGameShip@@_N@Z
void CAOAScene::OnObjectGfxChanged(CGameShip* pcShip, bool bSelf) {
  CGfxObj* pcGfxObj = pcShip->m_pcGfxObj;
  if (m_pcGfx && m_pcGfx->m_bActive && !bSelf && pcGfxObj)
    m_pcGfx->AddShipGfxObj(pcShip->m_pcSceneObj, pcGfxObj);
}

// Shows the explosion of a ship, missile or turret, each in its own way.
#if AOA_VERSION >= AOA_2_9_2
// FUNCTION: AOA_2_9_2 0x44C0E0
// ?OnObjectDestroyed@CAOAScene@@UAEXPAVCGameShip@@_N1@Z
void CAOAScene::OnObjectDestroyed(CGameShip* pcShip, bool bSelf,
                                  bool bExplode) {
#else
// FUNCTION: AOA_2_8_0 0x44E840
// ?OnObjectDied@CAOAScene@@UAEXPAVCGameShip@@_N@Z
void CAOAScene::OnObjectDied(CGameShip* pcShip, bool bSelf) {
#endif
  if (g_iSceneExit || g_bQuit) return;
#if AOA_VERSION >= AOA_2_9_2
  g_cLog.Printf("::OnObjectDestroyed Enter o[%s] self[%s] explode[%s]",
                pcShip->m_szName, bSelf ? "true" : "false",
                bExplode ? "true" : "false");
#endif
  CGfxObj* pcGfxObj = pcShip->m_pcGfxObj;
#if AOA_VERSION >= AOA_2_9_2
  if (!pcGfxObj || !bExplode) return;
#else
  if (!pcGfxObj || pcGfxObj->m_fRadius >= BIG_SHIP_RADIUS) return;
#endif
#if AOA_VERSION < AOA_2_8_2
  CStr cText;
  cText.Format("Exploding (%s)", pcGfxObj->m_cName.Str());
  AddMessageText(cText.m_pcStr);
#endif
  g_cLog.Printf("Exploding (%s)", pcGfxObj->m_cName.Str());
  if (pcShip->m_bMissile) {
    if (!pcShip->m_bHidden)
      m_pcExplosions->ExplodeMissile(pcGfxObj, g_pcTime->m_dwNow);
#if AOA_VERSION >= AOA_2_9_2
  } else if (pcGfxObj->m_fRadius < BIG_SHIP_RADIUS) {
#else
  } else {
#endif
    switch (pcShip->m_iTerrainType) {
      case TERRAIN_TURRET:
        m_pcExplosions->ExplodeMine(pcGfxObj, g_pcTime->m_dwNow);
        break;
      default:
        m_pcExplosions->ExplodeFighter(pcGfxObj, g_pcTime->m_dwNow);
        break;
    }
  }
#if AOA_VERSION >= AOA_2_9_2
  else
    m_pcExplosions->ExplodeCapShip(pcGfxObj, g_pcTime->m_dwNow);
#endif
}

// FUNCTION: AOA_2_8_0 0x44E990
// ?OnKtxParamChange@CAOAScene@@UAEXPAVCGameShip@@_N@Z
void CAOAScene::OnKtxParamChange(CGameShip* pcShip, bool bSelf) {
  if (bSelf) {
    g_cLog.Printf("CAOAScene::OnKtxParamChange initting controls for[%s]",
                  pcShip->m_szName);
    InitPlayerShipControls(pcShip);
  }
}

// Puts the own ship behind the one that it watches.
// FUNCTION: AOA_2_8_0 0x44E9D0
// ?OnSelfSpectates@CAOAScene@@UAEXPAVCGameShip@@_N@Z
void CAOAScene::OnSelfSpectates(CGameShip* pcShip, bool bSelf) {
  CGameShip* pcTarget = ((CPlayer*)pcShip)->m_pcTarget;
  if (!pcTarget) return;
  CVector vRight(1.0f, 0.0f, 0.0f);
  CVector vUp(0.0f, 1.0f, 0.0f);
  CVector vDir(0.0f, 0.0f, 1.0f);
  m_pcChaseView->SetView(&vDir, &vUp, &vRight);
  float fRadius = pcTarget->m_pcGfxObj->m_fRadius;
  m_pcChaseView->SetDist(fRadius * CHASE_START_RADII, true);
  m_pcChaseView->m_vTarget = pcTarget->m_pcGfxObj->m_cNode.m_cFrame.m_vPos;
  m_pcChaseView->m_sRange.Set(fRadius + CHASE_NEAREST_GAP,
                              fRadius * CHASE_FARTHEST_RADII);
  CMatrix cMatrix;
  m_pcChaseView->Update(g_pcTime->m_dwNow);
#if AOA_VERSION >= AOA_2_9_2  // the same, worded otherwise
  SetAxes(cMatrix, *m_pcChaseView->m_pvRight, *m_pcChaseView->m_pvDir,
          *m_pcChaseView->m_pvUp, m_pcChaseView->m_pvPos);
#else
  SetAxes(cMatrix, *m_pcChaseView->m_pvDir, *m_pcChaseView->m_pvRight,
          *m_pcChaseView->m_pvUp, m_pcChaseView->m_pvPos);
#endif
  pcShip->m_pcGfxObj->m_cNode.SetMatrix(&cMatrix, true);
}

// the exit code of the last message
// SYNTHETIC: AOA_2_8_0 0x44ECA0
// $E
// VC6 sorts s_cLastMessage and its flag by a hash of this function's name, and
// the exe's order rules out most names, but doesn't prove this one.
// FUNCTION: AOA_2_8_0 0x44EB70
// ?AddMessageText@CAOAScene@@QAEXPBD@Z
void CAOAScene::AddMessageText(const char* pcText) {
  static CStr s_cLastMessage((unsigned int)LINE_LEN);  // 0x5E3518
  if (!m_cTextWins[TEXTWIN_MESSAGES].IsVisible()) {
    m_cTextWins[TEXTWIN_MESSAGES].Clear();
    s_cLastMessage.Empty();
  }
  if (strcmp(s_cLastMessage.Str(), pcText ? pcText : "") != 0) {
    m_cTextWins[TEXTWIN_MESSAGES].Printf(pcText);
    m_cTextWins[TEXTWIN_MESSAGES].NewLine();
    m_cTextWins[TEXTWIN_MESSAGES].Unfocus(true);
    s_cLastMessage.Set(pcText);
  }
  m_cTextWins[TEXTWIN_MESSAGES].Show();
}

// FUNCTION: AOA_2_8_0 0x44ECC0
// ?MessageFrom@CAOAScene@@QAEXHPAVCTargetFilter@@PBD@Z
void CAOAScene::MessageFrom(int iFrom, CTargetFilter* pcTarget,
                            const char* pcText) {
  SChatMsg sMsg;
  if (pcTarget)
    sMsg.m_cTarget = *pcTarget;
  else
    sMsg.m_cTarget.SetSystem(true);
  unsigned int uLength = strlen(pcText);
  char* pcLine = new char[uLength + 1u];
  pcLine[uLength] = '\0';
  for (unsigned int i = 0u; i < uLength; i++) {
    // never true: a char is signed
    if (pcText[i] == COPYRIGHT_SIGN)
      pcLine[i] = '%';
    else
      pcLine[i] = pcText[i];
  }
  g_cLog.Printf("CAOAScene::MessageFrom [%s]", pcLine);
  m_pcChatWin->Receive(iFrom, &sMsg, pcLine);
  if (pcLine) delete[] pcLine;
}

// FUNCTION: AOA_2_8_0 0x44EE80
// ?InitPlayerShipControls@CAOAScene@@QAEXPAVCGameShip@@@Z
void CAOAScene::InitPlayerShipControls(CGameShip* pcObject) {
#line LINE_IN(2715, 2723, 2898)
  AOA_ASSERT(pcObject);
  SetupDamageWindow(pcObject);
  g_cLog.Printf("CAOAScene::InitPlayerShipControls [%s][0x%08X]",
                pcObject->m_szName, pcObject->m_dwNetId);
  if (g_cJoystick.m_dwOptions & JOY_READY) {
    g_cJoystick.SetRange(pcObject->m_sState.m_sLimits.m_usMaxYawRate,
                         pcObject->m_sState.m_sLimits.m_usMaxPitchRate,
                         pcObject->m_sState.m_sLimits.m_usMaxRollRate,
                         JOY_THROTTLE_RANGE);
    g_cJoystick.SetDeadZone(JOY_DEAD_ZONE);
  }
  g_pcWorld->m_dwSavedThrottle = pcObject->m_sState.m_sLimits.m_usMaxSpeed;
  if (!(pcObject->m_sState.m_dwControls & CONTROL_LOCK_THROTTLE)) {
    DWORD dwThrottle = g_pcWorld->m_dwSavedThrottle;
    g_pcWorld->m_bThrottleLocked = false;
    pcObject->m_sState.m_sLimits.m_usMaxSpeed = (unsigned short)dwThrottle;
  } else
    pcObject->m_sState.m_sLimits.m_usMaxSpeed = MAX_THROTTLE;
  m_iLastThrottle = -1;
}

#if AOA_VERSION >= AOA_2_9_2
// Variables, not the macros of AoAAssert.hpp: the code divides by them. They
// stand behind the numbers of this file's functions in .rdata, so they belonged
// to inline functions.
inline float GetQuarterPi() {
  static const float s_fQuarterPi = QUARTER_PI;
  return s_fQuarterPi;
}
inline float GetHalfPi() {
  static const float s_fHalfPi = HALF_PI;
  return s_fHalfPi;
}
#define SCAN_QUARTER GetQuarterPi()
#define SCAN_HALF GetHalfPi()
#else
#define SCAN_QUARTER QUARTER_PI
#define SCAN_HALF HALF_PI
#endif

#define SCAN_ABS(val) ((val) > 0.0f ? (val) : -(val))

// Works out where the radar shows a ship: in its large round part by the angle
// to the nose, with what is beside and behind the ship in the ring around it,
// and in the small round part what is nearly straight behind.
// FUNCTION: AOA_2_8_0 0x44EF80
// ?AddEntity@CAOAScene@@QAEXPAUSShipState@@@Z
void CAOAScene::AddEntity(SShipState* psState) {
  bool bFront = true;
  SShipState& rsSelf = g_pcWorld->GetSelf()->m_sState;
  float fDz = psState->m_vPos.z - rsSelf.m_vPos.z;
  float fDy = psState->m_vPos.y - rsSelf.m_vPos.y;
  float fDx = psState->m_vPos.x - rsSelf.m_vPos.x;
  float fZ = fDx * rsSelf.m_aafAxis[0][2] + fDy * rsSelf.m_aafAxis[1][2] +
             fDz * rsSelf.m_aafAxis[2][2];
  float fX = fDx * rsSelf.m_aafAxis[0][0] + fDy * rsSelf.m_aafAxis[1][0] +
             fDz * rsSelf.m_aafAxis[2][0];
  float fY = -(fDx * rsSelf.m_aafAxis[0][1] + fDy * rsSelf.m_aafAxis[1][1] +
               fDz * rsSelf.m_aafAxis[2][1]);
  float fSq = fX * fX;
  fSq += fY * fY;
  float fLen = (float)sqrt(fSq);
  float fAngle = (float)atan(fLen / fZ);
  fAngle = SCAN_ABS(fAngle);
  float fRadius;
  if (fZ >= 0.0f)
    fRadius = (fAngle / SCAN_HALF) * m_cInput.m_sFrontRadius;
  else if (fAngle < SCAN_QUARTER) {
    fRadius = (fAngle / SCAN_QUARTER) * m_cInput.m_sSideRadius;
    bFront = false;
  } else
    fRadius = ((SCAN_QUARTER - (fAngle - SCAN_QUARTER)) / SCAN_QUARTER) *
                  m_cInput.m_sRingWidth +
              m_cInput.m_sFrontRadius;
  float fScale = fRadius / fLen;
  fScale = SCAN_ABS(fScale);
  if (bFront) {
    m_pasRadarMarks[m_dwRadarMarks].m_wX =
        (short)(fX * fScale) + m_cInput.m_sFrontX;
    m_pasRadarMarks[m_dwRadarMarks].m_wY =
        (short)(fY * fScale) + m_cInput.m_sFrontY;
  } else {
    m_pasRadarMarks[m_dwRadarMarks].m_wX =
        (short)(fX * fScale) + m_cInput.m_sSideX;
    m_pasRadarMarks[m_dwRadarMarks].m_wY =
        (short)(fY * fScale) + m_cInput.m_sSideY;
  }
}

// FUNCTION: AOA_2_8_0 0x44F140
// ?SetMouseFlight@CAOAScene@@QAEX_N@Z
void CAOAScene::SetMouseFlight(bool bOn) {
  m_bMouseFlight = bOn;
  g_cLoginInfo.m_sFlags.m_bMouseFlight = bOn;
  g_cLoginInfo.m_sFlags.m_bJoystick =
      (BYTE)!bOn & (BYTE)g_cJoystick.m_dwOptions;
  if (bOn) {
    m_bCursorMode =
        (m_pcKeyMgr->m_byModifiers & ~KEYMOD_EXTENDED) == KEYMOD_SHIFT;
    m_pcWndMgr->SetCenter(m_pcGfx->m_uWidth >> 1, m_pcGfx->m_uHeight >> 1);
#if AOA_VERSION >= AOA_2_9_2
    AddMessageText(g_pcLocale->GetText(LTEXT_FLIGHT_BY_MOUSE));
#else
    AddMessageText("Switching to flight using mouse.");
#endif
  } else {
    m_bCursorMode = true;
    g_pcWorld->GetSelf()->m_sState.m_fTargetYaw = 0;
    g_pcWorld->GetSelf()->m_sState.m_fTargetPitch = 0;
    g_pcWorld->SetSelfGunState(CURRENT_GUN_GROUP, false);
#if AOA_VERSION >= AOA_2_9_2
    AddMessageText(g_pcLocale->GetText(LTEXT_FLIGHT_BY_JOYSTICK));
#else
    AddMessageText("Switching to flight using joystick.");
#endif
  }
}

// Template instantiations emitted in this obj. The linker folds identical
// instances, so these addresses serve every CVarArray of a 4-byte POD type.
// TEMPLATE: AOA_2_8_0 0x4837B0
// ??1?$CVarArray@K@@QAE@XZ
// TEMPLATE: AOA_2_8_0 0x42B590
// ?Add@?$CVarArray@I@@QAEIIPBI@Z

// FUNCTION: AOA_2_8_0 0x44F230
// ?SetCursorMode@CAOAScene@@QAEX_N@Z
void CAOAScene::SetCursorMode(bool bOn) {
  bool bWas = m_bCursorMode;
  if (bWas == bOn) return;
  if (bOn) {
    if (!bWas) {
      g_pcWorld->GetSelf()->m_sState.m_fTargetYaw = 0;
      g_pcWorld->GetSelf()->m_sState.m_fTargetPitch = 0;
      g_pcWorld->SetSelfGunState(CURRENT_GUN_GROUP, false);
    }
    m_bCursorMode = true;
    return;
  }
  if (bWas)
    m_pcWndMgr->SetCenter(m_pcGfx->m_uWidth >> 1, m_pcGfx->m_uHeight >> 1);
  m_bCursorMode = false;
}

// FUNCTION: AOA_2_8_0 0x44F2C0
// ?OnMouseButton@CAOAScene@@QAEXI@Z
void CAOAScene::OnMouseButton(UINT uMsg) {
  m_pcWndMgr->OnButton(uMsg);
  if (m_bMouseFlight && !m_bCursorMode) {
    if (m_pcWndMgr->m_sLeft.m_bPressed) {
      if (!SetPilotTarget(0))
        g_pcWorld->SetSelfGunState(CURRENT_GUN_GROUP, true);
    } else
      g_pcWorld->SetSelfGunState(CURRENT_GUN_GROUP, false);
    if (m_pcWndMgr->m_sRight.m_bPressed)
      g_pcWorld->LaunchActiveMissiles(g_pcWorld->GetSelf());
    if (m_pcWndMgr->m_sMiddle.m_bPressed) {
      CGameShip* pcShip = m_pcGfx->GetPickedShip();
      if (pcShip) {
        g_pcWorld->m_pcTargets->FindWindow(pcShip->m_dwNetId);
        g_pcWorld->m_pcTargets->SetWindowTarget(
            g_pcWorld->m_pcTargets->m_cWindow, pcShip->m_dwNetId);
      }
    }
  }
}

// FUNCTION: AOA_2_8_0 0x44F390
// ?OnMouseWheel@CAOAScene@@QAEXI@Z
void CAOAScene::OnMouseWheel(unsigned int uDelta) {
  m_pcWndMgr->OnWheel((short)uDelta);
  if (m_bMouseFlight && !m_bCursorMode) {
    int iWheel = m_pcWndMgr->m_iWheel;
    if (iWheel > 0)
      g_pcWorld->m_pcTargets->StepTarget(true, DISP_HOSTILE,
                                         TARGETWINDOW_CURRENT);
    else if (iWheel < 0)
      g_pcWorld->m_pcTargets->StepTarget(false, DISP_HOSTILE,
                                         TARGETWINDOW_CURRENT);
  }
}

// FUNCTION: AOA_2_8_0 0x44F410
// ?OnMouseMove@CAOAScene@@QAEXHH@Z
void CAOAScene::OnMouseMove(int x, int y) { m_pcWndMgr->SetCursor(x, y); }

// FUNCTION: AOA_2_8_0 0x44F430
// ?OnKey@CAOAScene@@QAEXIIJ@Z
void CAOAScene::OnKey(UINT uMsg, WPARAM wParam, LPARAM lParam) {
  if (m_pfnDraw != &CAOAScene::DrawFlight) return;
  m_pcKeyMgr->OnMessage(uMsg, wParam, lParam);
  if (m_bMouseFlight && !m_pcOptions->m_bVisible)
    SetCursorMode((m_pcKeyMgr->m_byModifiers & ~KEYMOD_EXTENDED) ==
                  KEYMOD_SHIFT);
  if (!m_pcWinMgr->OnKey(m_pcKeyMgr) && !m_pcGfxWinMgr->SetKeyMgr(m_pcKeyMgr))
    m_pcKeyMgr->PressCharKeys();
  m_pcKeyMgr->SendKeys();
}

// GLOBAL: AOA_2_8_0 0x5E35CC
static DWORD s_dwNextRosterRefresh = 0u;

// FUNCTION: AOA_2_8_0 0x44F560
// ?RefreshUserList@CAOAScene@@QAEXXZ
void CAOAScene::RefreshUserList() {
  if (g_pcTime->m_dwNow >= s_dwNextRosterRefresh) {
    s_dwNextRosterRefresh = g_pcTime->m_dwNow + USERLIST_REFRESH_TIME;
    if (m_pcUserListDx->m_bVisible) {
      for (unsigned int i = 0u; i < g_pcWorld->m_ucMaxPlayers; i++) {
        CPlayer* pcSelf = &g_pcWorld->m_acSelf[i];
        if (pcSelf->m_bActive) m_pcUserListDx->Refresh(pcSelf);
      }
    }
  }
}

// FUNCTION: AOA_2_8_0 0x44F5E0
// ?UpdateDamageDisp@CAOAScene@@QAEXXZ
void CAOAScene::UpdateDamageDisp() {
  if (m_pcDamageDisp && m_pcDamageDisp->IsVisible())
    m_pcDamageDisp->UpdateSystems();
}

// Repairs all systems of the own ship, sets its repair points to the standard
// ones and shows it in the damage window.
// FUNCTION: AOA_2_8_0 0x44F600
// ?SetupDamageWindow@CAOAScene@@QAEXPAVCGameShip@@@Z
void CAOAScene::SetupDamageWindow(CGameShip* pcObject) {
  if (!pcObject) {
    g_cLog.Printf("WARNING: CAOAScene:: NULL passed for pcObject");
    return;
  }
  if (pcObject != g_pcWorld->GetSelf()) {
    g_cLog.Printf(
        "CAOAScene::SetupDamageWindow   PANIC ----- !!!!!!!!! ------- told to "
        "set up for [%s]",
        pcObject->m_szName);
    return;
  }
  CSceneObj* pcSystems = pcObject->m_pcSceneObj;
  if (!pcSystems) {
    g_cLog.Printf("WARNING: CAOAScene:: No System Manager found");
    return;
  }
  g_cLog.Printf("CAOAScene::SetupDamageWindow Setting it up for [%s]",
                pcObject->m_szName);
  CPtrDNode<CShipSystem>* pcNode = pcSystems->m_cSystems.m_pcFirstNode;
  pcSystems->m_fRepairRate = DEFAULT_REPAIR_RATE;
  pcSystems->m_fRepairPoints = pcSystems->m_fMaxRepair = DEFAULT_REPAIR_POINTS;
  pcSystems->m_fAutoRepairPoint = 0;
  pcSystems->FindByName("Hull");
  for (; pcNode; pcNode = pcNode->m_pcNext) {
    CShipSystem* pcSystem = pcNode->m_pcItem;
    pcSystem->m_fLevel = pcSystem->GetMax();
    if (pcSystem->m_fMaxCharge != 0.0f) pcSystem->m_bAutoRepair = true;
  }
  m_pcDamageDisp->SetObject(pcObject->m_pcSceneObj);
  if (m_pcDamageDisp && m_pcDamageDisp->IsVisible())
    m_pcDamageDisp->UpdateSystems();
}

// A double click on a ship shows it always, or no longer with the right button.
// GLOBAL: AOA_2_8_0 0x5C6D8E
static bool s_bShowAlways = true;
// GLOBAL: AOA_2_8_0 0x5E35D0
static bool s_bPicked = false;  // a click has chosen a ship, until the mouse
                                // changes

#if AOA_VERSION >= AOA_2_9_2
#define PLAYER_INFO_CHARS 100

// Fills the player info window: directions, speed, place, and online the
// traffic with the server.
// FUNCTION: AOA_2_9_2 0x44CFA0
// ?UpdatePlayerInfo@CAOAScene@@QAEXXZ
void CAOAScene::UpdatePlayerInfo() {
  char szText[PLAYER_INFO_CHARS];
  SShipState* psState = &g_pcWorld->GetSelf()->m_sState;
  sprintf(szText, "VV:%4.2fx %4.2fy %4.2fz   RV:%4.2fx %4.2fy %4.2fz",
          psState->m_vDir.x, psState->m_vDir.y, psState->m_vDir.z,
          psState->m_vRight.x, psState->m_vRight.y, psState->m_vRight.z);
  m_cTextWins[TEXTWIN_PLAYER_INFO].SetRow(0u, szText);
  psState = &g_pcWorld->GetSelf()->m_sState;
  sprintf(szText, " Velocity:%4.0fx %4.0fy %4.0fz     Speed:%4.0f",
          psState->m_vVelocity.x, psState->m_vVelocity.y,
          psState->m_vVelocity.z,
          CShipVector(psState->m_vVelocity).GetLength());
  m_cTextWins[TEXTWIN_PLAYER_INFO].SetRow(1u, szText);
  // (never shown: the next text takes its place)
  sprintf(szText, "Joy:%3dx %3dy %3dr   Throt:%3d   B:%08X", g_cJoystick.m_lX,
          g_cJoystick.m_lY, g_cJoystick.m_lZ, g_cJoystick.m_lThrottle,
          g_cJoystick.m_dwButtons);
  psState = &g_pcWorld->GetSelf()->m_sState;
  sprintf(szText, "   Pos:  %08.0fx  %08.0fy  %08.0fz", psState->m_vPos.x,
          psState->m_vPos.y, psState->m_vPos.z);
  m_cTextWins[TEXTWIN_PLAYER_INFO].SetRow(2u, szText);
  if (g_pcWorld->GetSelf()->IsOnline()) {
    sprintf(
        szText, "Tx %.2fp:%.2fB Rx %.2fp:%.2fB",
        g_pcWorld->GetSelf()->GetPeer()->m_cServer.GetRate(
            TRAFFIC_SENT_PACKETS),
        g_pcWorld->GetSelf()->GetPeer()->m_cServer.GetRate(TRAFFIC_SENT_BYTES),
        g_pcWorld->GetSelf()->GetPeer()->m_cServer.GetRate(
            TRAFFIC_RECV_PACKETS),
        g_pcWorld->GetSelf()->GetPeer()->m_cServer.GetRate(TRAFFIC_RECV_BYTES));
    m_cTextWins[TEXTWIN_PLAYER_INFO].SetRow(3u, szText);
  }
}
#endif

// Offers the mouse to the windows, from the top one down. A click beside all of
// them picks the ship there: once as the target, twice to have it always
// marked.
// FUNCTION: AOA_2_8_0 0x44F730
// ?HandleMouse@CAOAScene@@QAEXXZ
void CAOAScene::HandleMouse() {
  if (!m_pcGfx->m_bActive || !m_bCursorMode) return;
  if (m_pcWndMgr->m_sLeft.m_bPressed) s_bShowAlways = true;
  if (m_pcWndMgr->m_sRight.m_bPressed) s_bShowAlways = !s_bShowAlways;
  if (s_bPicked == true && m_pcWndMgr->m_bChanged) s_bPicked = false;

  if (m_pcOptions->m_bVisible) {
    m_pcOptions->OnMouse(m_pcWndMgr);
    return;
  }
  if (m_pcWinMgr->OnMouse(m_pcWndMgr)) return;
#if AOA_VERSION >= AOA_2_9_2
  if (m_pcTgtWins->OnMouse(m_pcWndMgr)) return;
#else
  if (!m_bUseTgtWinMgr && m_pcTgtWins->OnMouse(m_pcWndMgr)) return;
#endif
  if (!s_bPicked && m_pcWndMgr->m_pcGrabWin) {
    m_pcWndMgr->m_pcGrabWin->MouseHit(m_pcWndMgr);
    return;
  }
  CGfxWinBase* pcWin = NULL;
  if (!s_bPicked) {
    pcWin = m_pcGfxWinMgr->MouseHit(m_pcWndMgr);
    if (!pcWin) {
      if ((m_pcWndMgr->m_sLeft.m_bPressed || m_pcWndMgr->m_sRight.m_bPressed) &&
          m_pcGfxWinMgr->m_pcFocus)
        m_pcGfxWinMgr->m_pcFocus->Unfocus(false);
#if AOA_VERSION < AOA_2_9_2
      pcWin = m_pcTgtWinMgr->MouseHit(m_pcWndMgr);
#endif
    }
#if AOA_VERSION < AOA_2_9_2
    if (pcWin && m_pcWndMgr->IsHeld(MOUSE_HELD_LEFT)) {
      CAOATarget* pcTargets = g_pcWorld->m_pcTargets;
      pcTargets->m_cWindow = (char)m_pcTgtWinMgr->GetFocusedWin();
    }
#endif
  }
  if (!pcWin) {
    CGameShip* pcShip =
        m_pcGfx->FindShipAt(m_pcWndMgr->GetX(), m_pcWndMgr->GetY());
    if (pcShip) {
      if (m_pcWndMgr->IsHeld(MOUSE_HELD_DOUBLE)) {
        m_pcGfx->SetAlwaysShown(pcShip, s_bShowAlways);
        s_bPicked = true;
      }
      if (m_pcWndMgr->IsHeld(MOUSE_HELD_LEFT)) {
        g_pcWorld->m_pcTargets->SetWindowTarget(
            g_pcWorld->m_pcTargets->m_cWindow, pcShip->m_dwNetId);
        s_bPicked = true;
      }
    }
#if AOA_VERSION >= AOA_2_9_2
    // the orders for the wingmen
    if (m_pcWndMgr->m_sRight.m_bPressed) {
      CHudDropList* pcHudList = m_pcHudList;
      pcHudList->MoveTo(m_pcWndMgr->GetX(), m_pcWndMgr->GetY());
      pcHudList->Show(true);
      pcHudList->ShowDrop(true);
    }
#endif
  }
  if (m_pcWndMgr->IsHeld(MOUSE_HELD_RIGHT) && pcWin) pcWin->SendToBack();
}

// Makes the windows of the flight and gives them their names; ResetHudDisplays
// puts them in their places.
// FUNCTION: AOA_2_8_0 0x44F950
// ?CreateHud@CAOAScene@@QAEXXZ
void CAOAScene::CreateHud() {
#if AOA_VERSION >= AOA_2_9_2
  m_pcWarpWin = new CGfxTxtWin;
  m_pcWarpWin->SetText("Warp Window");
  m_pcGfxWinMgr->Add(m_pcWarpWin, true);

#endif
  m_pcChatWin = new CGfxChatWin;
  m_pcChatWin->SetText("Chat Window");
  m_pcGfxWinMgr->Add(m_pcChatWin, true);

#if AOA_VERSION < AOA_2_9_2
  m_pcUserList = new CUserListWin;
  m_pcUserList->SetText("User List");
  m_pcGfxWinMgr->Add(m_pcUserList, true);
  m_pcUserList->Hide();

#endif
  m_pcShipSysWin = new CShipSysMgrWin;
  m_pcGfxWinMgr->Add(m_pcShipSysWin, true);
  m_pcShipSysWin->SetText("Ship Systems");

  m_pcRadar = new CRadarDisplay;
  m_pcRadar->SetText("Radar Display");
  m_pcGfxWinMgr->Add(m_pcRadar, true);

  m_pcRangeDisp = new CRangeDisplay;
  m_pcRangeDisp->SetText("Range Display");
  m_pcGfxWinMgr->Add(m_pcRangeDisp, true);

  m_pcWeaponGroups = new CWeaponGroupDisp;
  m_pcWeaponGroups->SetText("Weapons Group Display");
  m_pcGfxWinMgr->Add(m_pcWeaponGroups, true);

  m_pcGameInfo = new CGameInfoDisp;
  m_pcGameInfo->SetText("Game Info Display");
  m_pcGfxWinMgr->Add(m_pcGameInfo, true);
  m_pcGameInfo->LoadNotes("AoANotes.txt");
  m_pcGameInfo->LoadContact("AoAContact.txt");
  m_pcGameInfo->LoadTutorial("AoATutorial.txt");
  m_pcGameInfo->ShowTutorial();

  m_pcDamageDisp = new CDamageDisp;
  m_pcDamageDisp->SetText("Damage Display");
  m_pcGfxWinMgr->Add(m_pcDamageDisp, true);

  m_pcPlayerShipWin = new CGfxWinBase;
  m_pcPlayerShipWin->SetText("Player Ship Display");
  m_pcGfxWinMgr->Add(m_pcPlayerShipWin, true);
  m_pcPlayerShipWin->SetBorder(1, 1, &SGfxColor(PLAYER_SHIP_BORDER_COLOR));
  m_pcPlayerShipWin->Hide();

  m_pcSquadList = new CSquadListWin;
  m_pcSquadList->SetText("Squad List");
  m_pcGfxWinMgr->Add(m_pcSquadList, true);
  m_pcSquadList->Hide();

  m_pcGammaWin = new CGammaWin;
  m_pcGammaWin->SetText("Gamma Control");
  m_pcGfxWinMgr->Add(m_pcGammaWin, true);
  m_pcGammaWin->SetWinPos(GAMMA_POS, true);
  m_pcGammaWin->SetSize(GAMMA_SIZE, true);
#if AOA_VERSION >= AOA_2_9_2

  m_pcNavDisplay = new CNavDisplay;
  m_pcWinMgr->Add(m_pcNavDisplay, true);
  m_pcNavDisplay->Show(false);
#endif
}

// the menu of a warp gate, a little above the middle of the screen
#define WARPMENU_ROW_GAP 2
#define WARPMENU_BACK_COLOR 0u, 0u, 0u, 0u
#define WARPMENU_BORDER_COLOR 0xFFu, 0u, 0u, 0xFFu
#define WARPMENU_WIDTH 300u
#define WARPMENU_HEIGHT 140u
#define WARPMENU_RAISED 100u  // its top is so far above the middle

#if AOA_VERSION >= AOA_2_9_2
// The help pages stand open from the start in the training.
inline void CGameInfoDisp::ShowIfOffline() {
  if (g_pcWorld->m_bOffline) Show();
}
#endif

// Sets up the looks and places of the windows that CreateHud made.
// FUNCTION: AOA_2_8_0 0x44FDB0
// ?Initialize@CAOAScene@@QAE_NXZ
bool CAOAScene::Initialize() {
  g_cLog.Printf("ENTER [CAOAScene::Initialize]");
  m_cVersion.Format("Ace of Angels v%d.%d.%d\n", g_iVersionMajor,
                    g_iVersionMinor, g_iVersionBuild);
  m_rcVersion.SetPos(m_pcGfx->m_uWidth - VERSION_RIGHT,
                     m_pcGfx->GetHeight() - m_pcGfx->GetAppFont()->GetSize());
  m_rcVersion.SetSize(VERSION_WIDTH, m_pcGfx->GetAppFont()->GetSize());
  if (m_pcSquadList) g_pcWorld->GetSquadMgr()->AddListener(m_pcSquadList);
  for (unsigned int i = 0u; i < m_cTextWins.GetCount(); i++)
    m_pcGfxWinMgr->Add(&m_cTextWins[i], false);
#if AOA_VERSION >= AOA_2_9_2
  MessageFrom(0, NULL, "Welcome to Ace of Angels.");
#else
  MessageFrom(0, NULL, "Welcome to the Ace of Angels Beta Test.");
#endif
#if AOA_VERSION < AOA_2_9_2
  m_pcUserList->AddPlayer(g_pcWorld->GetSelf());
#endif
  m_pcShipSysWin->SetMouseHdlr(m_pcWndMgr);
  m_pcRadar->SetTargets(g_pcWorld->m_pcTargets);
  CRadarDisplay* pcRadar = m_pcRadar;
  m_cInput.m_sFrontRadius = pcRadar->GetFrontRadius();
  m_cInput.m_sRingWidth = pcRadar->GetRingWidth();
  m_cInput.m_sSideRadius = pcRadar->GetSideRadius();
  m_cInput.m_sFrontX = pcRadar->m_ptFront.x;
  m_cInput.m_sFrontY = pcRadar->m_ptFront.y;
  m_cInput.m_sSideX = pcRadar->m_ptSide.x;
  m_cInput.m_sSideY = pcRadar->m_ptSide.y;
#if AOA_VERSION >= AOA_2_9_2
  m_pcGameInfo->ShowIfOffline();
#endif
  m_pcDamageDisp->Show();

  GetTextWin(TEXTWIN_AHMED).SetText("Ahmed Info Win");
  GetTextWin(TEXTWIN_AHMED).SetRowGap(1);
  GetTextWin(TEXTWIN_AHMED).SetTextColor(SGfxColor(DEBUG_TEXT_COLOR));
  GetTextWin(TEXTWIN_AHMED).ClearBackColor();
  GetTextWin(TEXTWIN_AHMED).SetFont(AHMED_FONT);
  GetTextWin(TEXTWIN_AHMED).SetAutoScroll(false);
  GetTextWin(TEXTWIN_AHMED).SetBorder(1, 1, &SGfxColor(AHMED_BORDER_COLOR));
  GetTextWin(TEXTWIN_AHMED).Hide();
  GetTextWin(TEXTWIN_AHMED).SetWinPos(AHMED_POS, true);
  GetTextWin(TEXTWIN_AHMED).SetSize(AHMED_SIZE, true);
  GetTextWin(TEXTWIN_AHMED)
      .SetRow(0u, "Ahmed's Debug:")
      ->SetColor(AHMED_TITLE_COLOR);

  GetTextWin(TEXTWIN_DEBUG).SetText("AoA Debug");
  GetTextWin(TEXTWIN_DEBUG)
      .SetBorder(DEBUG_BORDER, &SGfxColor(DEBUG_BORDER_COLOR));
  GetTextWin(TEXTWIN_DEBUG).SetPadding(DEBUG_PADDING);
  GetTextWin(TEXTWIN_DEBUG).SetTextColor(SGfxColor(DEBUG_TEXT_COLOR));
  GetTextWin(TEXTWIN_DEBUG).SetBackColor(SGfxColor(DEBUG_BACK_COLOR));

  GetTextWin(TEXTWIN_MESSAGES).SetText("Arena Info Win");
  GetTextWin(TEXTWIN_MESSAGES).SetRowGap(MESSAGES_ROW_GAP);
  GetTextWin(TEXTWIN_MESSAGES).SetTextColor(SGfxColor(MESSAGES_COLOR));
  GetTextWin(TEXTWIN_MESSAGES).SetAlign(WINALIGN_CENTER, 0);
  GetTextWin(TEXTWIN_MESSAGES).ClearBackColor();
  GetTextWin(TEXTWIN_MESSAGES).SetCanFocus(false);
  GetTextWin(TEXTWIN_MESSAGES).SetAutoScroll(true);
  GetTextWin(TEXTWIN_MESSAGES).SetTimed(true, MESSAGES_KEEP_TIME);
  GetTextWin(TEXTWIN_MESSAGES).SetShowTail(false);

  GetTextWin(TEXTWIN_PLAYER_INFO).SetText("Player Info");
  GetTextWin(TEXTWIN_PLAYER_INFO).SetRowGap(PLAYER_INFO_ROW_GAP);
  GetTextWin(TEXTWIN_PLAYER_INFO).ClearBackColor();
#if AOA_VERSION >= AOA_2_9_2

  m_pcWarpWin->SetRowGap(WARPMENU_ROW_GAP);
  m_pcWarpWin->SetBackColor(SGfxColor(WARPMENU_BACK_COLOR));
  m_pcWarpWin->SetBorder(1, 1, &SGfxColor(WARPMENU_BORDER_COLOR));
  m_pcWarpWin->SetWinPos(g_pcGfx->GetWidth() / 2u - WARPMENU_WIDTH / 2,
                         g_pcGfx->GetHeight() / 2u - WARPMENU_RAISED, true);
  m_pcWarpWin->SetSize(WARPMENU_WIDTH, WARPMENU_HEIGHT, true);
  m_pcWarpWin->SetVisible(false);
#endif

  InitPlayerShipControls(g_pcWorld->GetSelf());

  CInfoWin* pcInfo = new CInfoWin;
  pcInfo->SetText("AoA Info Win");
  m_pcGfxWinMgr->Add(pcInfo, true);
  pcInfo->SetWinPos((m_pcGfx->m_uWidth - pcInfo->GetWidth()) / 2u,
                    (m_pcGfx->m_uHeight - pcInfo->GetHeight()) / 2u, true);
  m_pcJoyWin->Setup();
  m_pcJoyWin->MoveTo(m_pcGfx->m_uWidth - JOYCURVE_RIGHT, JOYCURVE_TOP);
  ResetHudDisplays();
  GetTextWin(TEXTWIN_MESSAGES).BringToFront();
  m_pcGameInfo->BringToFront();
  g_cLog.Printf("EXIT [CAOAScene::Initialize]");
  return true;
}

#if AOA_VERSION >= AOA_2_9_2
// FUNCTION: AOA_2_9_2 0x44DF60
// ?StopForWarp@CAOAScene@@QAEXXZ
void CAOAScene::StopForWarp() {
  g_pcComm->SendChangeMyArena(0u);
  g_pcWorld->ClearArenaObjects(0u);
  g_pcWorld->GetSelf()->m_dwArena = 0u;
  g_pcWorld->GetSelf()->m_sState.SetVelocity(0.0f, 0.0f, 0.0f);
  m_pcGfx->m_bShowStars = false;
  m_pcGfx->m_bNebulae = false;
  m_pcGfx->m_bShowGrid = false;
}

#define WARPMENU_ROWS 10  // targets that the window has room for
#define WARPMENU_TEXT_LEN 100

// FUNCTION: AOA_2_9_2 0x44DFF0
// ?PresentWarpMenu@CAOAScene@@QAEXPAUSWarpTarget@@H@Z
void CAOAScene::PresentWarpMenu(SWarpTarget* psTargets, int iCount) {
  char szText[WARPMENU_TEXT_LEN];
  if (!iCount) {
    g_cLog.Printf("ERROR: CAOAScene::PresentWarpMenu called with null num");
    return;
  }
  SAFE_DELETE_ARRAY(m_psWarpTargets);
  m_psWarpTargets = new SWarpTarget[iCount];
  m_iWarpTargetCount = iCount;
  memcpy(m_psWarpTargets, psTargets, iCount * sizeof(SWarpTarget));
  m_pcWarpWin->SetVisible(true);
  sprintf(szText, "Select Warp Target");
  m_pcWarpWin->SetRow(0u, szText);
  int i;
  for (i = 0; i < iCount; i++) {
    sprintf(szText, "%d: %s %s:%s", i + 1, m_psWarpTargets[i].m_acName,
            m_psWarpTargets[i].m_acArena, m_psWarpTargets[i].m_acPlace);
    m_pcWarpWin->SetRow(i + 1, szText);
  }
  strcpy(szText, "");
  for (; i < WARPMENU_ROWS; i++) m_pcWarpWin->SetRow(i + 1, szText);
  m_iWarpMenu = 1;
}
#endif

// Puts the windows of the flight in their places, those from the player's
// settings or else the usual ones.
// FUNCTION: AOA_2_8_0 0x450410
// ?ResetHudDisplays@CAOAScene@@QAEXXZ
void CAOAScene::ResetHudDisplays() {
  if (!m_pcGfx || !m_pcGfx->m_bActive) return;
  g_cLog.Printf("[CAOAScene::ResetHudDisplays]");
  CPrefs* pcPrefs = g_pcWorld->m_pcPrefs;

  // Each window goes where the settings say, or to its standard place when they
  // say nothing (an empty rectangle)
  m_pcDamageDisp->SetVisible(SYSTEM_WINDOWS_ON);
  if (pcPrefs->m_asOptions[HUD_DAMAGE].m_rcWin.IsNull())
    m_pcDamageDisp->SetWinPos(DAMAGE_POS, true);
  else
    m_pcDamageDisp->SetRect(&pcPrefs->m_asOptions[HUD_DAMAGE].m_rcWin);

  m_pcShipSysWin->SetVisible(SYSTEM_WINDOWS_ON);
  if (pcPrefs->m_asOptions[HUD_SYSTEMS].m_rcWin.IsNull()) {
    m_pcShipSysWin->SetSize(SHIPSYS_WIDTH, m_pcShipSysWin->GetNeededHeight(),
                            true);
    m_pcShipSysWin->SetWinPos(m_pcGfx->m_uWidth - SHIPSYS_RIGHT, 0, true);
  } else
    m_pcShipSysWin->SetRect(&pcPrefs->m_asOptions[HUD_SYSTEMS].m_rcWin);

  m_pcChatWin->SetVisible(pcPrefs->m_asOptions[HUD_CHAT].m_bOn);
  if (pcPrefs->m_asOptions[HUD_CHAT].m_rcWin.IsNull()) {
    m_pcChatWin->SetSize(CHAT_SIZE, true);
    m_pcChatWin->SetWinPos(CHAT_POS, true);
  } else
    m_pcChatWin->SetRect(&pcPrefs->m_asOptions[HUD_CHAT].m_rcWin);

#if AOA_VERSION < AOA_2_9_2
  m_pcUserList->SetVisible(false);
#endif
#if AOA_VERSION >= AOA_2_9_2
  if ((pcPrefs->m_asOptions[HUD_USERS].m_rcWin.left |
       pcPrefs->m_asOptions[HUD_USERS].m_rcWin.top |
       pcPrefs->m_asOptions[HUD_USERS].m_rcWin.right |
       pcPrefs->m_asOptions[HUD_USERS].m_rcWin.bottom) == 0) {
#else
  if (pcPrefs->m_asOptions[HUD_USERS].m_rcWin.IsNull()) {
    m_pcUserList->SetWinPos(
        m_pcGfx->m_uWidth - m_pcUserList->GetWidth() - USERLIST_MARGIN_X,
        m_pcGfx->GetHeight() - m_pcUserList->GetHeight() - USERLIST_MARGIN_Y,
        true);
#endif
    CGfxWin* pcUserList = m_pcUserListDx;
    int iTop = m_pcGfx->m_uHeight - pcUserList->GetHeight() - USERLIST_MARGIN_Y;
    int iLeft = m_pcGfx->m_uWidth - pcUserList->GetWidth() - USERLIST_MARGIN_X;
    pcUserList->MoveTo(iLeft, iTop);
  } else {
#if AOA_VERSION >= AOA_2_9_2
    m_pcUserListDx->MoveTo(pcPrefs->m_asOptions[HUD_USERS].m_rcWin.left,
                           pcPrefs->m_asOptions[HUD_USERS].m_rcWin.top);
#else
    m_pcUserList->SetRect(&pcPrefs->m_asOptions[HUD_USERS].m_rcWin);
    m_pcUserListDx->MoveTo(pcPrefs->m_asOptions[HUD_USERS].m_rcWin);
#endif
  }
#if AOA_VERSION < AOA_2_9_2
  m_pcTimeWin->MoveTo(m_pcGfx->m_uWidth - TIMEWIN_RIGHT,
                      m_pcGfx->m_uHeight - TIMEWIN_BOTTOM);
#endif

  CRadarDisplay* pcRadar = m_pcRadar;
  pcRadar->SetVisible(pcPrefs->m_asOptions[HUD_RADAR].m_bOn);
  if ((pcPrefs->m_asOptions[HUD_RADAR].m_rcWin.left |
       pcPrefs->m_asOptions[HUD_RADAR].m_rcWin.top |
       pcPrefs->m_asOptions[HUD_RADAR].m_rcWin.right |
       pcPrefs->m_asOptions[HUD_RADAR].m_rcWin.bottom) == 0) {
    int iTop = m_pcGfx->m_uHeight - pcRadar->GetHeight() - RADAR_MARGIN_Y;
    int iLeft = (m_pcGfx->m_uWidth - pcRadar->GetWidth()) / 2u + RADAR_SHIFT_X;
    pcRadar->SetWinPos(iLeft, iTop, true);
  } else
    pcRadar->SetWinPos(pcPrefs->m_asOptions[HUD_RADAR].m_rcWin.left,
                       pcPrefs->m_asOptions[HUD_RADAR].m_rcWin.top, true);

  CRangeDisplay* pcRange = m_pcRangeDisp;
  pcRange->SetVisible(pcPrefs->m_asOptions[HUD_RANGE].m_bOn);
  if ((pcPrefs->m_asOptions[HUD_RANGE].m_rcWin.left |
       pcPrefs->m_asOptions[HUD_RANGE].m_rcWin.top |
       pcPrefs->m_asOptions[HUD_RANGE].m_rcWin.right |
       pcPrefs->m_asOptions[HUD_RANGE].m_rcWin.bottom) == 0) {
    int iTop = ((m_pcRadar->GetHeight() - m_pcRangeDisp->GetHeight()) >> 1) +
               m_pcRadar->m_rcHit.top;
    int iLeft = m_pcRadar->m_rcHit.left + m_pcRangeDisp->m_iOverlap -
                pcRange->GetWidth() - RANGE_RADAR_GAP;
    pcRange->SetWinPos(iLeft, iTop, true);
  } else
    pcRange->SetWinPos(pcPrefs->m_asOptions[HUD_RANGE].m_rcWin.left,
                       pcPrefs->m_asOptions[HUD_RANGE].m_rcWin.top, true);

  CGfxWinBase* pcWeapons = m_pcWeaponGroups;
  pcWeapons->SetVisible(pcPrefs->m_asOptions[HUD_WEAPONS].m_bOn);
  if (pcPrefs->m_asOptions[HUD_WEAPONS].m_rcWin.IsNull())
    pcWeapons->SetWinPos(m_pcDamageDisp->m_rcWin.left,
                         m_pcDamageDisp->m_rcWin.bottom + WEAPONS_DAMAGE_GAP,
                         true);
  else
    pcWeapons->SetRect(&pcPrefs->m_asOptions[HUD_WEAPONS].m_rcWin);

  CGfxWinBase* pcPages = m_pcGameInfo;
  if (pcPrefs->m_asOptions[HUD_GAME_INFO].m_rcWin.IsNull())
    pcPages->SetWinPos((m_pcGfx->m_uWidth - pcPages->GetWidth()) / 2u,
                       (m_pcGfx->m_uHeight - pcPages->GetHeight()) / 2u, true);
  else
    pcPages->SetRect(&pcPrefs->m_asOptions[HUD_GAME_INFO].m_rcWin);

  m_cTextWins[TEXTWIN_DEBUG].SetVisible(pcPrefs->m_asOptions[HUD_DEBUG].m_bOn);
  if (pcPrefs->m_asOptions[HUD_DEBUG].m_rcWin.IsNull()) {
    m_cTextWins[TEXTWIN_DEBUG].SetWinPos(0, g_pcGfx->m_uHeight - DEBUG_BOTTOM,
                                         true);
    m_cTextWins[TEXTWIN_DEBUG].SetSize(g_pcGfx->m_uWidth / 2u, DEBUG_HEIGHT,
                                       true);
  } else
    m_cTextWins[TEXTWIN_DEBUG].SetRect(
        &pcPrefs->m_asOptions[HUD_DEBUG].m_rcWin);

  m_cTextWins[TEXTWIN_MESSAGES].SetWinPos(
      m_pcGfx->m_uWidth / 2u - MESSAGES_HALF_WIDTH, MESSAGES_TOP, true);
  m_cTextWins[TEXTWIN_MESSAGES].SetSize(MESSAGES_SIZE, true);

  // the windows of the three targets, in both kinds
  POINT* pptCenter = &m_pcGfx->m_ptCenter;
#if AOA_VERSION < AOA_2_9_2
  CGfxWinBase* pcTgt0 = m_pcTgtWinMgr->GetIndexedWin(0);
  pcTgt0->SetVisible(pcPrefs->m_asOptions[HUD_TARGET_1].m_bOn);
  if ((pcPrefs->m_asOptions[HUD_TARGET_1].m_rcWin.left |
       pcPrefs->m_asOptions[HUD_TARGET_1].m_rcWin.top |
       pcPrefs->m_asOptions[HUD_TARGET_1].m_rcWin.right |
       pcPrefs->m_asOptions[HUD_TARGET_1].m_rcWin.bottom) == 0)
    pcTgt0->SetWinPos(pptCenter->x - pcTgt0->GetWidth() - TARGETWIN_LEFT_GAP,
                      m_pcGfx->m_uHeight - TARGETWIN_SIDE_BOTTOM, true);
  else
    pcTgt0->SetWinPos(pcPrefs->m_asOptions[HUD_TARGET_1].m_rcWin.left,
                      pcPrefs->m_asOptions[HUD_TARGET_1].m_rcWin.top, true);
#endif
  CGfxWin* pcTgtWin = m_pcTgtWins->TARGET_WINDOW(0);
  pcTgtWin->MoveTo(pptCenter->x - pcTgtWin->GetWidth() - TARGETVIEW_SIDE_GAP,
                   m_pcGfx->TARGET_VIEW_HEIGHT - pcTgtWin->GetHeight() -
                       TARGETVIEW_SIDE_MARGIN_Y);

#if AOA_VERSION < AOA_2_9_2
  CGfxWinBase* pcTgt1 = m_pcTgtWinMgr->GetIndexedWin(1);
  pcTgt1->SetVisible(pcPrefs->m_asOptions[HUD_TARGET_2].m_bOn);
  if ((pcPrefs->m_asOptions[HUD_TARGET_2].m_rcWin.left |
       pcPrefs->m_asOptions[HUD_TARGET_2].m_rcWin.top |
       pcPrefs->m_asOptions[HUD_TARGET_2].m_rcWin.right |
       pcPrefs->m_asOptions[HUD_TARGET_2].m_rcWin.bottom) == 0)
    pcTgt1->SetWinPos(pptCenter->x - (pcTgt1->GetWidth() >> 1),
                      m_pcGfx->m_uHeight - TARGETWIN_MIDDLE_BOTTOM, true);
  else
    pcTgt1->SetWinPos(pcPrefs->m_asOptions[HUD_TARGET_2].m_rcWin.left,
                      pcPrefs->m_asOptions[HUD_TARGET_2].m_rcWin.top, true);
#endif
  CGfxWin* pcTgtWin1 = m_pcTgtWins->TARGET_WINDOW(1);
  pcTgtWin1->MoveTo(pptCenter->x - (pcTgtWin1->GetWidth() >> 1),
                    m_pcGfx->TARGET_VIEW_HEIGHT - pcTgtWin1->GetHeight() -
                        TARGETVIEW_MIDDLE_MARGIN_Y);

#if AOA_VERSION < AOA_2_9_2
  CGfxWinBase* pcTgt2 = m_pcTgtWinMgr->GetIndexedWin(2);
  pcTgt2->SetVisible(pcPrefs->m_asOptions[HUD_TARGET_3].m_bOn);
  if ((pcPrefs->m_asOptions[HUD_TARGET_3].m_rcWin.left |
       pcPrefs->m_asOptions[HUD_TARGET_3].m_rcWin.top |
       pcPrefs->m_asOptions[HUD_TARGET_3].m_rcWin.right |
       pcPrefs->m_asOptions[HUD_TARGET_3].m_rcWin.bottom) == 0)
    pcTgt2->SetWinPos(pptCenter->x + TARGETWIN_RIGHT_GAP,
                      m_pcGfx->m_uHeight - TARGETWIN_SIDE_BOTTOM, true);
  else
    pcTgt2->SetWinPos(pcPrefs->m_asOptions[HUD_TARGET_3].m_rcWin.left,
                      pcPrefs->m_asOptions[HUD_TARGET_3].m_rcWin.top, true);
#endif
  CGfxWin* pcTgtWin2 = m_pcTgtWins->TARGET_WINDOW(2);
  pcTgtWin2->MoveTo(pptCenter->x + TARGETVIEW_SIDE_GAP,
                    m_pcGfx->TARGET_VIEW_HEIGHT - pcTgtWin2->GetHeight() -
                        TARGETVIEW_SIDE_MARGIN_Y);

#if AOA_VERSION >= AOA_2_9_2
  m_cTextWins[TEXTWIN_PLAYER_INFO].SetVisible(
      pcPrefs->m_asOptions[HUD_PLAYER_INFO].m_bOn);
#else
  m_cTextWins[TEXTWIN_PLAYER_INFO].SetVisible(false);
#endif
  if (pcPrefs->m_asOptions[HUD_PLAYER_INFO].m_rcWin.IsNull()) {
    m_cTextWins[TEXTWIN_PLAYER_INFO].SetWinPos(
        m_pcGfx->m_uWidth - PLAYER_INFO_RIGHT, 0, true);
    m_cTextWins[TEXTWIN_PLAYER_INFO].SetSize(PLAYER_INFO_SIZE, true);
  } else
    m_cTextWins[TEXTWIN_PLAYER_INFO].SetRect(
        &pcPrefs->m_asOptions[HUD_PLAYER_INFO].m_rcWin);

  // these are always at the same place
  m_pcPlayerShipWin->SetSize(PLAYER_SHIP_SIZE, true);
  m_pcPlayerShipWin->SetWinPos(
      m_pcGfx->m_uWidth - m_pcPlayerShipWin->GetWidth(),
      m_pcGfx->m_uHeight - m_pcPlayerShipWin->GetHeight() -
          PLAYER_SHIP_MARGIN_Y,
      true);
  m_pcPlayerShipWin->SetWinPos(PLAYER_SHIP_POS, true);
  m_pcGfx->m_pcGunHeatDisplay->SetWinPos(GUN_HEAT_POS, true);
  if (g_bNewVersion)
    m_pcGameInfo->Show();
  else
    m_pcGameInfo->Hide();
  m_pcPlayerShipWin->Hide();
  m_pcSquadList->Hide();
}

// Tells the server and ends the frame loop.
inline void CAOAScene::EndGame() {
  g_pcComm->SendImQuitting(0u, QUIT_LEFT);
  if (g_pcWorld) g_pcWorld->UnregisterWarningNotify(m_pcGfx->m_pcWarning);
  if (m_pcGfx) m_pcGfx->Shutdown();
  SetCursor(LoadCursor(NULL, IDC_ARROW));
  g_bQuit = true;
  g_iSceneExit = 1;
}

// FUNCTION: AOA_2_8_0 0x450DB0
// ?Quit@CAOAScene@@QAEXXZ
void CAOAScene::Quit() {
  m_bQuitting = true;
  SaveSettings();
  if (g_pcComm->m_bResumeFlight) {
    strcpy(m_szUpdateExe, UPDATER_FILE);
    strcpy(m_szUpdatePackedExe, PACKED_CLIENT_FILE);
    strcpy(m_szUpdateTarget, CLIENT_FILE);
    EndGame();
  } else
    EndGame();
}

// The name that the windows' places are stored under: one for each screen size.
inline void CAOAScene::GetConfigName(CStr& rcName, const char* pcWindows) {
  rcName.Empty();
  if (m_pcGfx && m_pcGfx->m_bActive && pcWindows) {
    rcName.Format("Hud%s_%dx%d", pcWindows, m_pcGfx->GetWidth(),
                  m_pcGfx->GetHeight());
    g_cLog.Printf("ConfigName (%s)", rcName.Str());
  }
}

// Writes the places of the windows, the colors of the dispositions and the
// range of the targets to the player's .prf file. Outside of a flight the ones
// read before are written back.
// FUNCTION: AOA_2_8_0 0x450F00
// ?SaveSettings@CAOAScene@@QAEXXZ
void CAOAScene::SaveSettings() {
  if (m_pcGfx->IsActive() && m_bFlightModeActive) {
    CStr cName;
    CDataStream* pcStream;
    GetConfigName(cName, "Win");
    pcStream = m_cPrefs.GetStream(cName, true);
#line LINE_IN(3843, 3851, 4049)
    AOA_ASSERT(pcStream);
    pcStream->Alloc(WINDOW_SETTINGS_ROOM);
    m_pcGfxWinMgr->Write(*pcStream);
#if AOA_VERSION < AOA_2_9_2
    GetConfigName(cName, "TgtWin");
    pcStream = m_cPrefs.GetStream(cName, true);
#line LINE_IN(3849, 3857, 4055)
    AOA_ASSERT(pcStream);
    pcStream->Alloc(WINDOW_SETTINGS_ROOM);
    m_pcTgtWinMgr->Write(*pcStream);
#endif
    GetConfigName(cName, "DxTgtWin");
    pcStream = m_cPrefs.GetStream(cName, true);
#line LINE_IN(3855, 3863, 4055)
    AOA_ASSERT(pcStream);
    pcStream->Alloc(WINDOW_SETTINGS_ROOM);
    m_pcTgtWins->Write(pcStream);
    GetConfigName(cName, "NewWin");
    pcStream = m_cPrefs.GetStream(cName, true);
    pcStream->Alloc(WINDOW_SETTINGS_ROOM);
    m_pcWinMgr->Remove(m_pcOptions);
    m_pcWinMgr->Write(pcStream);
    m_pcWinMgr->Add(m_pcOptions, false);
    pcStream = m_cPrefs.GetStream("DispConfig", true);
    pcStream->Alloc(WINDOW_SETTINGS_ROOM);
    g_cDispMgr.Write(*pcStream);
    pcStream = m_cPrefs.GetStream("TgtVisRange", true);
    pcStream->Alloc(RANGE_SETTINGS_ROOM);
    pcStream->Write((uint32)g_pcWorld->GetTargets()->GetNear());
    pcStream->Write((uint32)g_pcWorld->GetTargets()->GetFar());
  }
  CDataFile cFile;
  CStr cPath;
  cPath.Format("%s\\%s.prf", g_cLoginInfo.GetName(), g_cLoginInfo.GetName());
  cFile.Open(cPath.m_pcStr, FILE_WRITE | FILE_BINARY);
  if (cFile.IsLoaded()) {
    CDataStream cStream(PREFS_FILE_ROOM);
    m_cPrefs.Write(cStream);
    cFile.Write(cStream.GetBuffer(0), cStream.GetWritten());
  }
  SaveLoginInfo();
}

// Compiled from the headers.
// FUNCTION: AOA_2_8_0 0x451600
// ?Empty@CStr@@QAEXXZ
// FUNCTION: AOA_2_8_0 0x451620
// ?GetBuffer@CDataStream@@QAEPADJ@Z
// FUNCTION: AOA_2_8_0 0x4516E0
// ??0CDataStream@@QAE@I@Z
// FUNCTION: AOA_2_8_0 0x451800
// ??1CDataStream@@QAE@XZ
// FUNCTION: AOA_2_8_0 0x4518B0
// ?Free@CDataStream@@QAEXXZ

#if AOA_VERSION >= AOA_2_9_2
// other nebulae in the background (the name that CAOAGfx has for it)
// FUNCTION: AOA_2_9_2 0x44F380
// ?SwitchToNewNebulae@CAOAScene@@QAEXPBD@Z
void CAOAScene::SwitchToNewNebulae(const char* pcName) {
  m_pcGfx->SwitchToNewNebulae(pcName);
}
#endif

// The keys a new player starts with.
// FUNCTION: AOA_2_8_0 0x451910
// ?SetDefaultKeys@CAOAScene@@QAEXXZ
void CAOAScene::SetDefaultKeys() {
  g_cLog.Printf("Loading default keymap");
  m_pcKeyMgr->UseDefaults(true);
  m_cInput.AddKeys(m_pcKeyMgr);
  m_pcKeyMgr->AddCharKey(ACTION_COMM_MODE, "Comm mode toggle", VK_INSERT,
                         KEYMOD_EXTENDED);
  m_pcKeyMgr->AddCharKey(ACTION_COMM_LAST_GROUP, "Focus last group comm window",
                         VK_DELETE, KEYMOD_EXTENDED);
  m_pcKeyMgr->AddCharKey(ACTION_OPTIONS, "Toggle options display", VK_ESCAPE,
                         0u);
  m_pcKeyMgr->AddCharKey(ACTION_MOUSE_FLIGHT, "Toggle flight using mouse", 'M',
                         KEYMOD_CTRL);
  m_pcKeyMgr->AddCharKey(ACTION_MENTOR, "Toggle Mentor", VK_F2, 0u);
  m_pcKeyMgr->AddCharKey(ACTION_JOYSTICK_CURVE, "Toggle Joystick Curve window",
                         VK_F3, 0u);
  m_pcKeyMgr->AddCharKey(ACTION_ENTER, "Enter Key", VK_RETURN, 0u);
  m_pcKeyMgr->AddCharKey(ACTION_SHIP_SYSTEM_TARGETING,
                         "Toggle ship system targetting win", VK_OEM_3, 0u);
  m_pcKeyMgr->AddCharKey(ACTION_COMM_FOCUS_LOCK, "Comm focus lock mode toggle",
                         VK_SCROLL, 0u);
#if AOA_VERSION < AOA_2_9_2
  m_pcKeyMgr->AddCharKey(ACTION_GFX_TEST_1, "ceKeyGfxTest1", 'B', 0u);
#endif
  m_pcKeyMgr->AddCharKey(ACTION_TEST_1, "TestKey 1", '1', KEYMOD_SHIFT);
  m_pcKeyMgr->AddCharKey(ACTION_TEST_2, "TestKey 2", '2', KEYMOD_SHIFT);
  m_pcKeyMgr->AddCharKey(ACTION_TEST_3, "TestKey 3", '3', KEYMOD_SHIFT);
  m_pcKeyMgr->AddCharKey(ACTION_TEST_4, "TestKey 4", '4', KEYMOD_SHIFT);
  m_pcKeyMgr->AddCharKey(ACTION_TEST_5, "TestKey 5", '5', KEYMOD_SHIFT);
  m_pcKeyMgr->AddCharKey(ACTION_SCREEN_CAPTURE, "Screen capture to file", VK_F5,
                         0u);
  m_pcKeyMgr->AddCharKey(ACTION_INTERCEPT_TARGET, "Intercept Target", 'I', 0u);
  m_pcKeyMgr->AddCharKey(ACTION_COMM_LAST_PRIVATE,
                         "Open chat window to last incoming private", VK_DELETE,
                         KEYMOD_CTRL | KEYMOD_EXTENDED);
  m_pcKeyMgr->AddCharKey(ACTION_SPECTATE, "Spectate primary target (toggle)",
                         VK_F7, 0u);
  m_pcKeyMgr->AddCharKey(ACTION_SPECTATE_FIXED,
                         "Spectate mode chase view fixed/relative toggle",
                         VK_F8, 0u);
  m_pcKeyMgr->AddCharKey(ACTION_RELEASE_FOCUS, "Release selection focus",
                         VK_ESCAPE, 0u);
  m_pcKeyMgr->AddCharKey(ACTION_MOVE_UP, "Move display Up", VK_UP,
                         KEYMOD_ALT | KEYMOD_EXTENDED);
  m_pcKeyMgr->AddCharKey(ACTION_MOVE_DOWN, "Move display Down", VK_DOWN,
                         KEYMOD_ALT | KEYMOD_EXTENDED);
  m_pcKeyMgr->AddCharKey(ACTION_MOVE_LEFT, "Move display Left", VK_LEFT,
                         KEYMOD_ALT | KEYMOD_EXTENDED);
  m_pcKeyMgr->AddCharKey(ACTION_MOVE_RIGHT, "Move display Right", VK_RIGHT,
                         KEYMOD_ALT | KEYMOD_EXTENDED);
  m_pcKeyMgr->AddCharKey(ACTION_GROW_VERTICAL,
                         "Increase vertical size of window", VK_UP,
                         KEYMOD_CTRL | KEYMOD_EXTENDED);
  m_pcKeyMgr->AddCharKey(ACTION_SHRINK_VERTICAL,
                         "Decrease vertical size of window", VK_DOWN,
                         KEYMOD_CTRL | KEYMOD_EXTENDED);
  m_pcKeyMgr->AddCharKey(ACTION_GROW_HORIZONTAL,
                         "Increase horizontal size of window", VK_RIGHT,
                         KEYMOD_CTRL | KEYMOD_EXTENDED);
  m_pcKeyMgr->AddCharKey(ACTION_SHRINK_HORIZONTAL,
                         "Decrease horizontal size of window", VK_LEFT,
                         KEYMOD_CTRL | KEYMOD_EXTENDED);
  m_pcKeyMgr->AddCharKey(ACTION_HIDE_DISPLAY, "Hide selected display", 'X',
                         KEYMOD_ALT);
  m_pcKeyMgr->AddCharKey(ACTION_SCROLL_UP, "Scroll display Up", VK_UP,
                         KEYMOD_SHIFT | KEYMOD_EXTENDED);
  m_pcKeyMgr->AddCharKey(ACTION_SCROLL_DOWN, "Scroll display Down", VK_DOWN,
                         KEYMOD_SHIFT | KEYMOD_EXTENDED);
  m_pcKeyMgr->AddCharKey(ACTION_SCROLL_PAGE_UP, "Scroll display PageUp",
                         VK_PRIOR, KEYMOD_EXTENDED);
  m_pcKeyMgr->AddCharKey(ACTION_SCROLL_PAGE_DOWN, "Scroll display PageDown",
                         VK_NEXT, KEYMOD_EXTENDED);
  m_pcKeyMgr->AddCharKey(ACTION_SCROLL_TOP, "Scroll display to top", VK_HOME,
                         KEYMOD_EXTENDED);
  m_pcKeyMgr->AddCharKey(ACTION_SCROLL_BOTTOM, "Scroll display to bottom",
                         VK_END, KEYMOD_EXTENDED);
  m_pcKeyMgr->AddCharKey(ACTION_HELP, "Help display visible toggle", VK_F1, 0u);
  m_pcKeyMgr->AddCharKey(ACTION_LOGO, "Show AoA Logo", VK_F1,
                         KEYMOD_CTRL | KEYMOD_ALT);
  m_pcKeyMgr->AddCharKey(ACTION_ARENA_MESSAGES, "Arena messages visible toggle",
                         'A', KEYMOD_ALT);
  m_pcKeyMgr->AddCharKey(ACTION_COMM_DISPLAY, "Comm display visible toggle",
                         'C', KEYMOD_ALT);
  m_pcKeyMgr->AddCharKey(ACTION_DAMAGE_DISPLAY, "Damage display visible toggle",
                         'D', KEYMOD_ALT);
  m_pcKeyMgr->AddCharKey(ACTION_DEBUG_DISPLAY, "Debug display visible toggle",
                         'D', KEYMOD_LCTRL | KEYMOD_ALT);
  m_pcKeyMgr->AddCharKey(ACTION_CONNECTION_INFO,
                         "Connection information visible toggle", 'I',
                         KEYMOD_ALT);
  m_pcKeyMgr->AddCharKey(ACTION_KEYBOARD_CONFIG,
                         "Keyboard configuration visible toggle", 'K',
                         KEYMOD_ALT);
  m_pcKeyMgr->AddCharKey(ACTION_RANGE_DISPLAY, "Range display visible toggle",
                         'G', KEYMOD_ALT);
  m_pcKeyMgr->AddCharKey(ACTION_RADAR, "Radar display visible toggle", 'R',
                         KEYMOD_ALT);
  m_pcKeyMgr->AddCharKey(ACTION_SYSTEM_MANAGER, "System manager visible toggle",
                         'S', KEYMOD_ALT);
  m_pcKeyMgr->AddCharKey(ACTION_USER_LIST, "User list visible toggle", 'U',
                         KEYMOD_ALT);
  m_pcKeyMgr->AddCharKey(ACTION_TIME_DISPLAY, "Time display visible toggle",
                         'T', KEYMOD_CTRL | KEYMOD_ALT);
  m_pcKeyMgr->AddCharKey(ACTION_TARGET_DISPLAYS, "Target visible toggle (all)",
                         'T', KEYMOD_ALT);
  m_pcKeyMgr->AddCharKey(ACTION_TARGET_DISPLAY_1,
                         "Target display 1 visible toggle", '1', KEYMOD_ALT);
  m_pcKeyMgr->AddCharKey(ACTION_TARGET_DISPLAY_2,
                         "Target display 2 visible toggle", '2', KEYMOD_ALT);
  m_pcKeyMgr->AddCharKey(ACTION_TARGET_DISPLAY_3,
                         "Target display 3 visible toggle", '3', KEYMOD_ALT);
  m_pcKeyMgr->AddCharKey(ACTION_TARGET_UNDER_RETICLE, "Target Under Reticle",
                         'Y', 0u);
  m_pcKeyMgr->AddButtonKey(ACTION_TARGET_UNDER_RETICLE,
                           "JBtn-Target Under Reticle", JOYBTN(3), 0u,
                           KEYFLAG_REPEATS);
  m_pcKeyMgr->AddButtonKey(ACTION_INTERCEPT_TARGET, "JBtn-Intercept Target",
                           JOYBTN(3), KEYMOD_CTRL, 0u);
  m_pcKeyMgr->AddCharKey(ACTION_CYCLE_RETICLE, "Cycle center reticule shapes",
                         'Y', KEYMOD_ALT);
  m_pcKeyMgr->AddCharKey(ACTION_CYCLE_SUBTARGETS, "Cycle capship sub-targets",
                         VK_OEM_6, 0u);
  m_pcKeyMgr->AddHatKey(ACTION_CYCLE_FOCUS_FORWARD, "Focus Forward", 0, HAT_UP,
                        0u, 0u);
  m_pcKeyMgr->AddHatKey(ACTION_CYCLE_FOCUS_REVERSE, "Focus Backwards", 0,
                        HAT_DOWN, 0u, 0u);
  m_pcKeyMgr->AddHatKey(ACTION_CYCLE_HOSTILE_FORWARD,
                        "Hat-Cycle Hostile Forward", 0, HAT_RIGHT, 0u, 0u);
  m_pcKeyMgr->AddHatKey(ACTION_CYCLE_HOSTILE_REVERSE,
                        "Hat-Cycle Hostile Reverse", 0, HAT_LEFT, 0u, 0u);
  m_pcKeyMgr->AddHatKey(ACTION_CYCLE_ALLIED_FORWARD, "Hat-Cycle Allied Forward",
                        0, HAT_RIGHT, KEYMOD_CTRL, 0u);
  m_pcKeyMgr->AddHatKey(ACTION_CYCLE_ALLIED_REVERSE, "Hat-Cycle Allied Reverse",
                        0, HAT_LEFT, KEYMOD_CTRL, 0u);
  m_pcKeyMgr->AddCharKey(ACTION_BACKGROUND, "Space background visible toggle",
                         VK_F2, KEYMOD_ALT);
  m_pcKeyMgr->AddCharKey(ACTION_STARS, "Stars visible toggle", VK_F3,
                         KEYMOD_ALT);
  m_pcKeyMgr->AddCharKey(ACTION_GRID, "Movement cue grid visible toggle", VK_F4,
                         KEYMOD_ALT);
  m_pcKeyMgr->AddCharKey(ACTION_CENTER_SIGHT,
                         "Center target sight visible toggle", 'L', KEYMOD_ALT);
  m_pcKeyMgr->AddCharKey(ACTION_SAVE_SETTINGS_1,
                         "Save fighter system settings (1)", VK_F9,
                         KEYMOD_CTRL);
  m_pcKeyMgr->AddCharKey(ACTION_SAVE_SETTINGS_2,
                         "Save fighter system settings (2)", VK_F10,
                         KEYMOD_CTRL);
  m_pcKeyMgr->AddCharKey(ACTION_SAVE_SETTINGS_3,
                         "Save fighter system settings (3)", VK_F11,
                         KEYMOD_CTRL);
  m_pcKeyMgr->AddCharKey(ACTION_SAVE_SETTINGS_4,
                         "Save fighter system settings (4)", VK_F12,
                         KEYMOD_CTRL);
  m_pcKeyMgr->AddCharKey(ACTION_RECALL_SETTINGS_1,
                         "Recall fighter system settings (1)", VK_F9, 0u);
  m_pcKeyMgr->AddCharKey(ACTION_RECALL_SETTINGS_2,
                         "Recall fighter system settings (2)", VK_F10, 0u);
  m_pcKeyMgr->AddCharKey(ACTION_RECALL_SETTINGS_3,
                         "Recall fighter system settings (3)", VK_F11, 0u);
  m_pcKeyMgr->AddCharKey(ACTION_RECALL_SETTINGS_4,
                         "Recall fighter system settings (4)", VK_F12, 0u);
  m_pcKeyMgr->AddCharKey(ACTION_DEFAULT_KEYMAP, "Reset to default keymap", 'K',
                         KEYMOD_CTRL | KEYMOD_SHIFT);
  m_pcKeyMgr->AddCharKey(ACTION_SAVE_KEYMAP_1, "Save keymap (1)", VK_F1,
                         KEYMOD_CTRL | KEYMOD_SHIFT);
  m_pcKeyMgr->AddCharKey(ACTION_SAVE_KEYMAP_2, "Save keymap (2)", VK_F2,
                         KEYMOD_CTRL | KEYMOD_SHIFT);
  m_pcKeyMgr->AddCharKey(ACTION_SAVE_KEYMAP_3, "Save keymap (3)", VK_F3,
                         KEYMOD_CTRL | KEYMOD_SHIFT);
  m_pcKeyMgr->AddCharKey(ACTION_SAVE_KEYMAP_4, "Save keymap (4)", VK_F4,
                         KEYMOD_CTRL | KEYMOD_SHIFT);
  m_pcKeyMgr->AddCharKey(ACTION_RECALL_KEYMAP_1, "Recall keymap (1)", VK_F1,
                         KEYMOD_SHIFT);
  m_pcKeyMgr->AddCharKey(ACTION_RECALL_KEYMAP_2, "Recall keymap (2)", VK_F2,
                         KEYMOD_SHIFT);
  m_pcKeyMgr->AddCharKey(ACTION_RECALL_KEYMAP_3, "Recall keymap (3)", VK_F3,
                         KEYMOD_SHIFT);
  m_pcKeyMgr->AddCharKey(ACTION_RECALL_KEYMAP_4, "Recall keymap (4)", VK_F4,
                         KEYMOD_SHIFT);
  m_pcKeyMgr->AddCharKey(ACTION_RESET_HUD, "Reset Hud displays", 'H',
                         KEYMOD_CTRL | KEYMOD_SHIFT);
  m_pcKeyMgr->AddCharKey(ACTION_RESET_SYSTEMS, "Reset fighter systems", 'S',
                         KEYMOD_CTRL | KEYMOD_SHIFT);
  m_pcKeyMgr->AddCharKey(ACTION_NEXT_MISSILE, "Cycle next available missile",
                         VK_OEM_PERIOD, 0u);
  m_pcKeyMgr->AddCharKey(ACTION_PREV_MISSILE, "Cycle prev available missile",
                         VK_OEM_COMMA, 0u);
  CStr cText;
  for (unsigned int i = 0u; i <= LAST_DIGIT_RACK; i++) {
    cText.Format("Activate rack (%d)", i + 1u);
    m_pcKeyMgr->AddCharKey(ACTION_RACK_1 + i, cText.m_pcStr, VK_NUMPAD1 + i,
                           0u);
  }
  m_pcKeyMgr->AddCharKey(ACTION_RACK_10, "Activate rack (10)", VK_NUMPAD0, 0u);
  m_pcKeyMgr->AddCharKey(ACTION_WEAPON_CONFIG, "Weapon Config visible toggle",
                         'W', KEYMOD_ALT);
  m_pcKeyMgr->AddCharKey(ACTION_PLAYER_SHIP, "Player Ship visible toggle", 'H',
                         KEYMOD_ALT);
  m_pcKeyMgr->AddCharKey(ACTION_TARGET_SHIP_VIEW,
                         "Target display ship visible toggle", 'J', KEYMOD_ALT);
  m_pcKeyMgr->AddCharKey(ACTION_EJECT, "Eject (n/a)", 'E', KEYMOD_ALT);
  m_pcKeyMgr->AddCharKey(ACTION_QUIT, "Quit Game (no prompt)", 'Q', KEYMOD_ALT);
  if (m_pcWeaponGroups) m_pcWeaponGroups->SetKeys(m_pcKeyMgr);
  m_pcKeyMgr->ReadLockKeys();
  if (m_pcChatWin) {
    // follow the state of the key that locks the chat
    CKeyInfo cKey;
    cKey.m_sData.sAction = ACTION_COMM_FOCUS_LOCK;
    CKeyInfo* pcKey = m_pcKeyMgr->Find(cKey, KEYCMP_ACTION);
    if (pcKey) {
      g_cLog.Printf("Match Key VK_SCROLL(%d) key(%d) desc(%s)", VK_SCROLL,
                    pcKey->GetChar(), pcKey);
      m_pcChatWin->SetScrollLock(GetKeyState(pcKey->GetChar()) & 1);
    }
  }
  m_pcKeyMgr->UseDefaults(false);
  m_pcKeyMgr->RestoreDefaults();
  g_cLog.Printf("Default keymap loaded successfully");
#if AOA_VERSION >= AOA_2_9_2
  AddMessageText(g_pcLocale->GetText(LTEXT_DEFAULT_KEYMAP));
#else
  AddMessageText("Default keymap loaded.");
#endif
}

#if AOA_VERSION >= AOA_2_9_2
// a number key while the menu of a warp gate is open: go there
// FUNCTION: AOA_2_9_2 0x44FE00
// ?OnAnyKeyDown@CAOAScene@@UAEXH@Z
void CAOAScene::OnAnyKeyDown(int iKey) {
  switch (m_iWarpMenu) {
    case 1: {
      if (iKey < '1' || iKey > '9') return;
      int iTarget = iKey - '1';
      g_cLog.Printf("Key [%d] real['%c']", iTarget + 1, (char)iKey);
      if (iTarget >= m_iWarpTargetCount) return;
      g_pcWorld->GetSelf()->m_sState.SetPos(m_psWarpTargets[iTarget].m_fX,
                                            m_psWarpTargets[iTarget].m_fY,
                                            m_psWarpTargets[iTarget].m_fZ);
      m_iWarpMenu = 0;
      m_pcWarpWin->SetVisible(false);
      g_pcWorld->GetSelf()->m_dwArena = m_psWarpTargets[iTarget].m_dwArena;
      if (strlen(m_psWarpTargets[iTarget].m_acNebulae))
        m_pcGfx->SwitchToNewNebulae(m_psWarpTargets[iTarget].m_acNebulae);
      g_pcComm->SendChangeMyArena(m_psWarpTargets[iTarget].m_dwArena);
      g_pcWorld->m_pcCollisions->m_bWarpMenu = false;
      // what StopForWarp has switched off
      m_pcGfx->m_bShowStars = !m_pcGfx->m_bShowStars;
      m_pcGfx->m_bNebulae = !m_pcGfx->m_bNebulae;
      m_pcGfx->m_bShowGrid = !m_pcGfx->m_bShowGrid;
    }
  }
}
#endif

// Names the groups of actions and asks for the keys the scene acts on.
// FUNCTION: AOA_2_8_0 0x452380
// ?CreateViews@CAOAScene@@QAEXXZ
void CAOAScene::CreateViews() {
#if AOA_VERSION >= AOA_2_9_2
  m_pcKeyMgr->AddListener(this);
#endif
  // the names of the groups in the list of keys
  m_pcKeyMgr->SetActionName(KEYGROUP_GENERAL, "General");
  m_pcKeyMgr->SetActionName(KEYGROUP_MOVEMENT, "Movement");
  m_pcKeyMgr->SetActionName(KEYGROUP_DISPLAY, "Hud");
  m_pcKeyMgr->SetActionName(KEYGROUP_TARGETING, "Targetting");
  m_pcKeyMgr->SetActionName(KEYGROUP_COMM, "Comm");
  m_pcKeyMgr->SetActionName(KEYGROUP_WEAPONS, "Weapons");
  m_pcKeyMgr->SetActionName(KEYGROUP_OTHER, "Configurations");
  // the actions that OnKeyDown and OnKeyUp get, and the groups they are listed
  // in
  m_cInput.SetNotifies(m_pcKeyMgr);
  m_pcKeyMgr->SetNotify(KEYGROUP_COMM, ACTION_COMM_MODE, this);
  m_pcKeyMgr->SetNotify(KEYGROUP_COMM, ACTION_COMM_LAST_GROUP, this);
  m_pcKeyMgr->SetNotify(KEYGROUP_COMM, ACTION_COMM_FOCUS_LOCK, this);
  m_pcKeyMgr->SetNotify(KEYGROUP_COMM, ACTION_COMM_LAST_PRIVATE, this);
  m_pcKeyMgr->SetNotify(KEYGROUP_DISPLAY | KEYGROUP_OTHER, ACTION_OPTIONS,
                        this);
  m_pcKeyMgr->SetNotify(KEYGROUP_OTHER, ACTION_MOUSE_FLIGHT, this);
  m_pcKeyMgr->SetNotify(KEYGROUP_DISPLAY, ACTION_MENTOR, this);
  m_pcKeyMgr->SetNotify(KEYGROUP_DISPLAY, ACTION_JOYSTICK_CURVE, this);
  m_pcKeyMgr->SetNotify(0u, ACTION_ENTER, this);
  m_pcKeyMgr->SetNotify(KEYGROUP_DISPLAY | KEYGROUP_TARGETING,
                        ACTION_SHIP_SYSTEM_TARGETING, this);
  m_pcKeyMgr->SetNotify(0u, ACTION_GFX_TEST_1, this);
  m_pcKeyMgr->SetNotify(0u, ACTION_TEST_1, this);
  m_pcKeyMgr->SetNotify(0u, ACTION_TEST_2, this);
  m_pcKeyMgr->SetNotify(0u, ACTION_TEST_3, this);
  m_pcKeyMgr->SetNotify(0u, ACTION_TEST_4, this);
  m_pcKeyMgr->SetNotify(0u, ACTION_TEST_5, this);
  m_pcKeyMgr->SetNotify(KEYGROUP_OTHER, ACTION_SCREEN_CAPTURE, this);
  m_pcKeyMgr->SetNotify(KEYGROUP_MOVEMENT | KEYGROUP_TARGETING,
                        ACTION_INTERCEPT_TARGET, this);
  m_pcKeyMgr->SetNotify(KEYGROUP_DISPLAY, ACTION_RELEASE_FOCUS, this);
  m_pcKeyMgr->SetNotify(KEYGROUP_DISPLAY, ACTION_MOVE_UP, this);
  m_pcKeyMgr->SetNotify(KEYGROUP_DISPLAY, ACTION_MOVE_DOWN, this);
  m_pcKeyMgr->SetNotify(KEYGROUP_DISPLAY, ACTION_MOVE_LEFT, this);
  m_pcKeyMgr->SetNotify(KEYGROUP_DISPLAY, ACTION_MOVE_RIGHT, this);
  m_pcKeyMgr->SetNotify(KEYGROUP_DISPLAY, ACTION_GROW_VERTICAL, this);
  m_pcKeyMgr->SetNotify(KEYGROUP_DISPLAY, ACTION_SHRINK_VERTICAL, this);
  m_pcKeyMgr->SetNotify(KEYGROUP_DISPLAY, ACTION_GROW_HORIZONTAL, this);
  m_pcKeyMgr->SetNotify(KEYGROUP_DISPLAY, ACTION_SHRINK_HORIZONTAL, this);
  m_pcKeyMgr->SetNotify(KEYGROUP_DISPLAY, ACTION_HIDE_DISPLAY, this);
  m_pcKeyMgr->SetNotify(KEYGROUP_DISPLAY, ACTION_SCROLL_UP, this);
  m_pcKeyMgr->SetNotify(KEYGROUP_DISPLAY, ACTION_SCROLL_DOWN, this);
  m_pcKeyMgr->SetNotify(KEYGROUP_DISPLAY, ACTION_SCROLL_PAGE_UP, this);
  m_pcKeyMgr->SetNotify(KEYGROUP_DISPLAY, ACTION_SCROLL_PAGE_DOWN, this);
  m_pcKeyMgr->SetNotify(KEYGROUP_DISPLAY, ACTION_SCROLL_TOP, this);
  m_pcKeyMgr->SetNotify(KEYGROUP_DISPLAY, ACTION_SCROLL_BOTTOM, this);
  m_pcKeyMgr->SetNotify(KEYGROUP_DISPLAY, ACTION_LOGO, this);
  m_pcKeyMgr->SetNotify(KEYGROUP_DISPLAY, ACTION_ARENA_MESSAGES, this);
  m_pcKeyMgr->SetNotify(KEYGROUP_DISPLAY | KEYGROUP_COMM, ACTION_COMM_DISPLAY,
                        this);
  m_pcKeyMgr->SetNotify(KEYGROUP_DISPLAY, ACTION_DAMAGE_DISPLAY, this);
  m_pcKeyMgr->SetNotify(KEYGROUP_DISPLAY, ACTION_DEBUG_DISPLAY, this);
  m_pcKeyMgr->SetNotify(KEYGROUP_DISPLAY, ACTION_CONNECTION_INFO, this);
  m_pcKeyMgr->SetNotify(KEYGROUP_DISPLAY, ACTION_KEYBOARD_CONFIG, this);
  m_pcKeyMgr->SetNotify(KEYGROUP_DISPLAY, ACTION_SYSTEM_MANAGER, this);
  m_pcKeyMgr->SetNotify(KEYGROUP_DISPLAY, ACTION_USER_LIST, this);
  m_pcKeyMgr->SetNotify(KEYGROUP_DISPLAY, ACTION_UNUSED_DISPLAY, this);
  m_pcKeyMgr->SetNotify(KEYGROUP_DISPLAY, ACTION_TIME_DISPLAY, this);
  m_pcKeyMgr->SetNotify(KEYGROUP_DISPLAY | KEYGROUP_TARGETING,
                        ACTION_TARGET_DISPLAYS, this);
  m_pcKeyMgr->SetNotify(KEYGROUP_DISPLAY | KEYGROUP_TARGETING,
                        ACTION_TARGET_DISPLAY_1, this);
  m_pcKeyMgr->SetNotify(KEYGROUP_DISPLAY | KEYGROUP_TARGETING,
                        ACTION_TARGET_DISPLAY_2, this);
  m_pcKeyMgr->SetNotify(KEYGROUP_DISPLAY | KEYGROUP_TARGETING,
                        ACTION_TARGET_DISPLAY_3, this);
  m_pcKeyMgr->SetNotify(KEYGROUP_TARGETING, ACTION_TARGET_UNDER_RETICLE, this);
  m_pcKeyMgr->SetNotify(KEYGROUP_DISPLAY, ACTION_CYCLE_RETICLE, this);
  m_pcKeyMgr->SetNotify(KEYGROUP_TARGETING, ACTION_CYCLE_SUBTARGETS, this);
  m_pcKeyMgr->SetNotify(KEYGROUP_TARGETING, ACTION_SPECTATE, this);
  m_pcKeyMgr->SetNotify(KEYGROUP_TARGETING, ACTION_SPECTATE_FIXED, this);
  m_pcKeyMgr->SetNotify(KEYGROUP_DISPLAY, ACTION_BACKGROUND, this);
  m_pcKeyMgr->SetNotify(KEYGROUP_DISPLAY, ACTION_STARS, this);
  m_pcKeyMgr->SetNotify(KEYGROUP_DISPLAY, ACTION_GRID, this);
  m_pcKeyMgr->SetNotify(KEYGROUP_DISPLAY, ACTION_CENTER_SIGHT, this);
  m_pcKeyMgr->SetNotify(KEYGROUP_OTHER, ACTION_RECALL_SETTINGS_1, this);
  m_pcKeyMgr->SetNotify(KEYGROUP_OTHER, ACTION_SAVE_SETTINGS_1, this);
  m_pcKeyMgr->SetNotify(KEYGROUP_OTHER, ACTION_RECALL_SETTINGS_2, this);
  m_pcKeyMgr->SetNotify(KEYGROUP_OTHER, ACTION_SAVE_SETTINGS_2, this);
  m_pcKeyMgr->SetNotify(KEYGROUP_OTHER, ACTION_RECALL_SETTINGS_3, this);
  m_pcKeyMgr->SetNotify(KEYGROUP_OTHER, ACTION_SAVE_SETTINGS_3, this);
  m_pcKeyMgr->SetNotify(KEYGROUP_OTHER, ACTION_RECALL_SETTINGS_4, this);
  m_pcKeyMgr->SetNotify(KEYGROUP_OTHER, ACTION_SAVE_SETTINGS_4, this);
  m_pcKeyMgr->SetNotify(KEYGROUP_OTHER, ACTION_DEFAULT_KEYMAP, this);
  m_pcKeyMgr->SetNotify(KEYGROUP_OTHER, ACTION_SAVE_KEYMAP_1, this);
  m_pcKeyMgr->SetNotify(KEYGROUP_OTHER, ACTION_SAVE_KEYMAP_2, this);
  m_pcKeyMgr->SetNotify(KEYGROUP_OTHER, ACTION_SAVE_KEYMAP_3, this);
  m_pcKeyMgr->SetNotify(KEYGROUP_OTHER, ACTION_SAVE_KEYMAP_4, this);
  m_pcKeyMgr->SetNotify(KEYGROUP_OTHER, ACTION_RECALL_KEYMAP_1, this);
  m_pcKeyMgr->SetNotify(KEYGROUP_OTHER, ACTION_RECALL_KEYMAP_2, this);
  m_pcKeyMgr->SetNotify(KEYGROUP_OTHER, ACTION_RECALL_KEYMAP_3, this);
  m_pcKeyMgr->SetNotify(KEYGROUP_OTHER, ACTION_RECALL_KEYMAP_4, this);
  m_pcKeyMgr->SetNotify(KEYGROUP_DISPLAY | KEYGROUP_TARGETING, ACTION_RADAR,
                        this);
  m_pcKeyMgr->SetNotify(KEYGROUP_DISPLAY | KEYGROUP_TARGETING,
                        ACTION_RANGE_DISPLAY, this);
  m_pcKeyMgr->SetNotify(KEYGROUP_OTHER, ACTION_RESET_HUD, this);
  m_pcKeyMgr->SetNotify(KEYGROUP_OTHER, ACTION_RESET_SYSTEMS, this);
  m_pcKeyMgr->SetNotify(KEYGROUP_WEAPONS, ACTION_NEXT_MISSILE, this);
  m_pcKeyMgr->SetNotify(KEYGROUP_WEAPONS, ACTION_PREV_MISSILE, this);
  m_pcKeyMgr->SetNotify(KEYGROUP_WEAPONS, ACTION_FIRE_GROUP_1, this);
  m_pcKeyMgr->SetNotify(KEYGROUP_WEAPONS, ACTION_FIRE_GROUP_2, this);
  m_pcKeyMgr->SetNotify(KEYGROUP_WEAPONS, ACTION_FIRE_GROUP_3, this);
  m_pcKeyMgr->SetNotify(KEYGROUP_WEAPONS, ACTION_FIRE_GROUP_4, this);
  m_pcKeyMgr->SetNotify(KEYGROUP_WEAPONS, ACTION_FIRE_GROUP_5, this);
  m_pcKeyMgr->SetNotify(KEYGROUP_WEAPONS, ACTION_FIRE_GROUP_6, this);
  m_pcKeyMgr->SetNotify(KEYGROUP_DISPLAY | KEYGROUP_WEAPONS,
                        ACTION_WEAPON_CONFIG, this);
  m_pcKeyMgr->SetNotify(KEYGROUP_DISPLAY, ACTION_HELP, this);
  m_pcKeyMgr->SetNotify(KEYGROUP_WEAPONS, ACTION_SELECT_GROUP_1, this);
  m_pcKeyMgr->SetNotify(KEYGROUP_WEAPONS, ACTION_SELECT_GROUP_2, this);
  m_pcKeyMgr->SetNotify(KEYGROUP_WEAPONS, ACTION_SELECT_GROUP_3, this);
  m_pcKeyMgr->SetNotify(KEYGROUP_WEAPONS, ACTION_SELECT_GROUP_4, this);
  m_pcKeyMgr->SetNotify(KEYGROUP_WEAPONS, ACTION_SELECT_GROUP_5, this);
  m_pcKeyMgr->SetNotify(KEYGROUP_WEAPONS, ACTION_SELECT_GROUP_6, this);
  for (unsigned int i = 0u; i <= LAST_RACK; i++)
    m_pcKeyMgr->SetNotify(KEYGROUP_WEAPONS, ACTION_RACK_1 + i, this);
  m_pcKeyMgr->SetNotify(KEYGROUP_DISPLAY, ACTION_PLAYER_SHIP, this);
  m_pcKeyMgr->SetNotify(KEYGROUP_DISPLAY | KEYGROUP_TARGETING,
                        ACTION_TARGET_SHIP_VIEW, this);
  m_pcKeyMgr->SetNotify(0u, ACTION_EJECT, this);
  m_pcKeyMgr->SetNotify(KEYGROUP_OTHER, ACTION_QUIT, this);
}

// FUNCTION: AOA_2_8_0 0x452B00
// ?OnKeyUp@CAOAScene@@UAEXPAVCKeyInfo@@@Z
void CAOAScene::OnKeyUp(CKeyInfo* pcKey) {
  if (m_pcOptions->m_bVisible) return;
  switch (pcKey->GetAction()) {
    case ACTION_QUIT:
      Quit();
      break;
    case ACTION_FIRE_GROUP_1:
    case ACTION_FIRE_GROUP_2:
    case ACTION_FIRE_GROUP_3:
    case ACTION_FIRE_GROUP_4:
    case ACTION_FIRE_GROUP_5:
    case ACTION_FIRE_GROUP_6: {
      int iGroup = pcKey->GetAction() - ACTION_FIRE_GROUP_1;
      m_pcWeaponGroups->SelectGroup(iGroup);
      g_pcWorld->SetSelfGunState(iGroup, false);
    } break;
    case ACTION_SHIP_SYSTEM_TARGETING:
      if (g_pcDxTgtShip) {
        g_cLog.Printf("HUD Toggle Ship system targeting display (off).");
        g_pcDxTgtShip->Show(false);
      }
      break;
  }
}

// Saves the ship's settings as configuration iConfig.
void CAOAScene::StoreShipSettings(int iConfig) {
  CPlayer* pcSelf = g_pcWorld->GetSelf();
  CSceneObj* pcSystems = pcSelf->GetSceneObj();
  if (pcSystems) {
    CStr cText(SCREEN_MESSAGE_LEN);
    pcSystems->StoreConfig(iConfig);
#if AOA_VERSION >= AOA_2_9_2
    cText.Format("%s [%d: %s]", g_pcLocale->GetText(LTEXT_STORE_SHIP_SETTINGS),
                 iConfig + 1,
                 pcSystems->GetNamedConfig(iConfig)->GetName().Str());
#else
    cText.Format("Store Ship Settings [%d: %s]", iConfig + 1,
                 pcSystems->GetNamedConfig(iConfig)->GetName().Str());
#endif
    AddMessageText(cText.m_pcStr);
  }
  SaveShipSettings();
}

// FUNCTION: AOA_2_8_0 0x452D50
// ?RecallShipSettings@CAOAScene@@QAE_NH@Z
bool CAOAScene::RecallShipSettings(int iConfig) {
  CSceneObj* pcSystems = g_pcWorld->GetSelf()->GetSceneObj();
  if (pcSystems != NULL) {
    CStr cText(SCREEN_MESSAGE_LEN);
    if (pcSystems->RecallConfig(iConfig)) {
#if AOA_VERSION >= AOA_2_9_2
      cText.Format("%s [%d]", g_pcLocale->GetText(LTEXT_RECALL_SHIP_SETTINGS),
                   iConfig + 1);
#else
      cText.Format("Recall Ship Settings [%d]", iConfig + 1);
#endif
      AddMessageText(cText.m_pcStr);
      if (m_pcShipSysWin != NULL) {
        m_pcShipSysWin->LinkToObject(g_pcWorld->GetSelf());
      }
      return true;
    }
  }
  return false;
}

// Saves the setup of the systems and weapons of the own type of ship to the
// file NAME\TYPE.shs.
// FUNCTION: AOA_2_8_0 0x452E80
// ?SaveShipSettings@CAOAScene@@QAE_NXZ
bool CAOAScene::SaveShipSettings() {
  CSceneObj* pcSystems = g_pcWorld->GetSelf()->GetSceneObj();
  if (!pcSystems) return false;
  if (pcSystems->GetTypeNamePtr()->IsEmpty()) {
    g_cLog.Printf("ERROR: Invalid empty ship name.");
    return false;
  }
  if (IsStrEmpty(g_cLoginInfo.m_cName)) {
    g_cLog.Printf("ERROR: Invalid empty player name.");
    return false;
  }
  CStr cPath;
  cPath.Format("%s\\%s.shs", g_cLoginInfo.GetName(),
               pcSystems->GetTypeNamePtr()->Str());
  CDataStream cStream;
  cStream.Alloc(SHIP_CONFIG_ROOM);
  if (pcSystems->WriteConfig(cStream)) {
    CreateDirectory(g_cLoginInfo.GetName(), NULL);
    fstream cFile(cPath.Str(), ios::out | ios::binary);
    if (((filebuf*)cFile.ios::rdbuf())->fd() == -1) {
      g_cLog.Printf("ERROR unable to create output file");
      cPath += (" - ERROR creating file!");
      AddMessageText(cPath);
      return false;
    }
    cFile.clear();
    cFile.write(cStream.GetBuffer(0), cStream.GetWritten());
    cFile.flush();
    cFile.close();
    cPath += (" - saved.");
    return true;
  }
  return false;
}

// Reads the setup of the own type of ship that SaveShipSettings has written.
// FUNCTION: AOA_2_8_0 0x4532F0
// ?LoadShipSettings@CAOAScene@@QAE_NXZ
bool CAOAScene::LoadShipSettings() {
  CSceneObj* pcSystems = g_pcWorld->GetSelf()->GetSceneObj();
  if (!pcSystems) return false;
  if (pcSystems->GetTypeNamePtr()->IsEmpty()) {
    g_cLog.Printf("ERROR: Invalid empty ship name.");
    return false;
  }
  if (g_cLoginInfo.m_cName.IsEmpty()) {
    g_cLog.Printf("ERROR: Invalid empty player name.");
    return false;
  }
  CStr cPath;
#line LINE_IN(4416, 4424, 4668)
  AOA_ASSERT(g_pcWorld);
  cPath.Format("%s\\%s.shs", g_cLoginInfo.GetName(),
               pcSystems->GetTypeNamePtr()->Str());
  CDataFile cFile(cPath.m_pcStr, FILE_READ | FILE_BINARY | FILE_LOAD);
  if (cFile.IsLoaded() && cFile.GetSize()) {
    pcSystems->ReadConfig(cFile.m_cData);
    RecallShipSettings(0);
    if (m_pcWeaponGroups) m_pcWeaponGroups->LinkToObject(g_pcWorld->GetSelf());
    cPath += (" - loaded.");
    AddMessageText(cPath);
    return true;
  }
  g_cLog.Printf("Status (LoadShipSettings) Ship settings not available.");
  return false;
}

// FUNCTION: AOA_2_8_0 0x453580
// ?SaveKeymap@CAOAScene@@QAEXH@Z
void CAOAScene::SaveKeymap(int iConfig) {
  m_pcKeyMgr->StoreConfig(iConfig);
  SaveKeymaps();
  CStr cText(SCREEN_MESSAGE_LEN);
#if AOA_VERSION >= AOA_2_9_2
  cText.Format("%s [%d]", g_pcLocale->GetText(LTEXT_KEYMAP_SAVED), iConfig);
#else
  cText.Format("Keymap[%d] Saved.", iConfig);
#endif
  AddMessageText(cText);
}

// FUNCTION: AOA_2_8_0 0x453680
// ?SaveKeymaps@CAOAScene@@QAE_NXZ
bool CAOAScene::SaveKeymaps() {
  if (g_cLoginInfo.m_cName.IsEmpty()) {
    g_cLog.Printf("ERROR: Invalid empty player name.");
    return false;
  }
  CDataStream cStream;
  cStream.Alloc(KEYMAP_ROOM);
  GetKeyMgr()->Write(cStream);
  CStr cPath;
  cPath.Format("%s\\%s.kmp", g_cLoginInfo.GetName(), g_cLoginInfo.GetName());
  CreateDirectory(g_cLoginInfo.GetNameStr().Str(), NULL);
  CDataFile cFile;
  if (cFile.Open(cPath, FILE_WRITE | FILE_BINARY) != DATAFILE_OK) {
    g_cLog.Printf("ERROR unable to create output file");
    return false;
  }
  cFile.Write(cStream.GetBuffer(0), cStream.GetWritten());
  return true;
}

// Reads the player's keys from the file NAME\NAME.kmp, or from the files of
// older versions.
// FUNCTION: AOA_2_8_0 0x4539D0
// ?LoadKeymaps@CAOAScene@@QAE_NXZ
bool CAOAScene::LoadKeymaps() {
  if (g_cLoginInfo.m_cName.IsEmpty()) {
    g_cLog.Printf("ERROR: Invalid empty player name.");
    return false;
  }
  CStr cPath;
#line LINE_IN(4513, 4521, 4765)
  AOA_ASSERT(g_pcWorld);
  cPath.Format("%s\\%s.kmp", g_cLoginInfo.GetName(), g_cLoginInfo.GetName());
  CDataFile cFile;
  cFile.Load(cPath.Str(), FILE_READ | FILE_BINARY);
  if (!cFile.IsLoaded() || !cFile.GetSize()) {
    bool bLoaded = false;
    for (int i = 0; i < OLD_KEYMAP_FILES; i++) {
      cPath.Format("%s\\%s%d.kmp", g_cLoginInfo.m_cName.Str(),
                   g_cLoginInfo.m_cName.Str(), i);
      if (cFile.Load(cPath.Str(), FILE_READ | FILE_BINARY) == DATAFILE_OK)
        bLoaded |= m_pcKeyMgr->ReadOld(cFile.m_cData, i);
    }
    if (!bLoaded) {
      g_cLog.Printf("Custom keymap configuration is not saved.");
      return false;
    }
  } else if (!m_pcKeyMgr->Read(cFile.m_cData)) {
    g_cLog.Printf("ERROR: Unable to load keymap");
    return false;
  }
  g_cLog.Printf("Custom keymaps loaded.");
  return true;
}

// Does what the key's action says, for all that is not flying itself (see
// CInputProc): windows, views, the mentor, chat, the autopilot.
// FUNCTION: AOA_2_8_0 0x453BE0
// ?OnKeyDown@CAOAScene@@UAEXPAVCKeyInfo@@@Z
void CAOAScene::OnKeyDown(CKeyInfo* pcKey) {
  int iHeld = pcKey->m_sData.iHeldTime;
  bool bFirst = iHeld == 0;
  if (m_pcOptions->IsVisible()) return;
  if (!bFirst) goto Held;
  // actions that a key held down does not repeat
  switch (pcKey->GetAction()) {
#if AOA_VERSION == AOA_2_8_2
    case ACTION_GFX_TEST_1:
      m_bUseTgtWinMgr = !m_bUseTgtWinMgr;
      break;
#endif
    case ACTION_TEST_1:
    case ACTION_TEST_2:
    case ACTION_TEST_3:
    case ACTION_TEST_4:
    case ACTION_TEST_5:
      g_bDrawGfxWins = !g_bDrawGfxWins;
      break;
    case ACTION_SHIP_SYSTEM_TARGETING:
      if (g_pcDxTgtShip) {
        g_cLog.Printf("HUD Toggle Ship system targeting display (on).");
        g_pcDxTgtShip->Show(true);
      }
      break;
    case ACTION_MOUSE_FLIGHT:
      SetMouseFlight(!m_bMouseFlight);
      break;
    case ACTION_SCREEN_CAPTURE: {
      CStr cName;
      GetNextLogName(cName, "AoAImg.tga", "Capture Images");
      m_pcGfx->CaptureScreenImage(cName.m_pcStr);
    } break;
    case ACTION_MENTOR:
      if (g_cLoginInfo.IsNewAccount() && g_cLoginInfo.IsOffline()) {
        if (!g_pcWorld->GetSelf()->m_bInSafeZone && !m_pcMentor->IsVisible())
#if AOA_VERSION >= AOA_2_9_2
          AddMessageText(g_pcLocale->GetText(LTEXT_MENTOR_NEEDS_SAFE_ZONE));
#else
          AddMessageText("You must be in a Safe Zone to enter Mentor Mode");
#endif
        else {
          m_pcMentor->Show(!m_pcMentor->IsVisible());
          g_pcWorld->SetMentorMode(!m_pcMentor->IsVisible());
        }
      }
      break;
    case ACTION_CYCLE_RETICLE:
      m_pcGfx->m_dwReticle = (m_pcGfx->m_dwReticle - 1u) & (RETICLE_KINDS - 1u);
      g_cLoginInfo.m_uReticle = m_pcGfx->m_dwReticle;
      break;
    case ACTION_CYCLE_SUBTARGETS:
      g_pcWorld->m_pcTargets->GetWindow(g_pcWorld->m_pcTargets->GetCurWindow())
          ->SelectNext(true);
      break;
    case ACTION_JOYSTICK_CURVE:
      m_pcJoyWin->Show(!m_pcJoyWin->IsVisible());
      break;
    case ACTION_ENTER:
      m_pcMentor->OnKey(m_pcKeyMgr);
      break;
    case ACTION_INTERCEPT_TARGET:
      g_pcWorld->UnDockObject(g_pcWorld->GetSelf());
      SetPilotTarget(g_pcWorld->m_pcTargets->GetFocusShip());
      if (g_pcWorld->m_pcTargets->GetFocusShip() &&
          g_pcWorld->GetTargets()->GetFocusShip()->m_iTerrainType ==
              TERRAIN_DOCK) {
#if AOA_VERSION >= AOA_2_8_2
        CPlayer* pcSelf = g_pcWorld->GetSelf();
        pcSelf->GetAutoPilot()->SetRange(DOCK_APPROACH_RANGE);
#else
        m_pcPilot->SetRange(DOCK_APPROACH_RANGE);
#endif
      } else {
#if AOA_VERSION >= AOA_2_8_2
        CPlayer* pcSelf = g_pcWorld->GetSelf();
        pcSelf->GetAutoPilot()->SetRange(INTERCEPT_RANGE);
#else
        m_pcPilot->SetRange(INTERCEPT_RANGE);
#endif
      }
      break;
    case ACTION_COMM_LAST_PRIVATE:
      m_pcChatWin->ReplyToLast();
      break;
    case ACTION_OPTIONS:
      if (!m_pcGfxWinMgr->m_pcFocus && !m_pcWinMgr->GetActiveWin()) {
        m_pcOptions->Show(true);
        m_pcOptions->SelectFighter(
            g_pcWorld->GetSelf()->m_pcSceneObj->m_cTypeName.m_pcStr, 0);
      }
      break;
    case ACTION_SPECTATE:
      g_pcWorld->SetupSpecMode(g_pcWorld->GetSelf(),
                               g_pcWorld->GetTargets()->GetFocusShip(),
                               !g_pcWorld->GetSelf()->m_bChaseTarget);
      break;
    case ACTION_SPECTATE_FIXED:
      m_iChaseFixed = !m_iChaseFixed;
      break;
    case ACTION_NEXT_MISSILE:
      g_pcWorld->GetSelf()->m_pcSceneObj->CycleMissiles(true);
      break;
    case ACTION_PREV_MISSILE:
      g_pcWorld->GetSelf()->m_pcSceneObj->CycleMissiles(false);
      break;
    case ACTION_COMM_FOCUS_LOCK:
      m_pcChatWin->ToggleScrollLock();
      break;
#if AOA_VERSION < AOA_2_9_2
    case ACTION_TARGET_DISPLAYS:
      m_pcTgtWinMgr->ToggleWindows();
      break;
#endif
    case ACTION_BACKGROUND:
      m_pcGfx->m_bNebulae = !m_pcGfx->m_bNebulae;
      break;
    case ACTION_STARS:
      m_pcGfx->m_bShowStars = !m_pcGfx->m_bShowStars;
      break;
    case ACTION_GRID:
      m_pcGfx->m_bShowGrid = !m_pcGfx->m_bShowGrid;
      break;
    case ACTION_CENTER_SIGHT:
      m_pcGfx->ShowCenterSight(!m_pcGfx->m_bShowCenterSight);
      break;
    case ACTION_DEFAULT_KEYMAP:
      m_pcKeyMgr->RestoreDefaults();
      break;
    case ACTION_SAVE_SETTINGS_1:
      StoreShipSettings(0);
      break;
    case ACTION_SAVE_SETTINGS_2:
      StoreShipSettings(1);
      break;
    case ACTION_SAVE_SETTINGS_3:
      StoreShipSettings(2);
      break;
    case ACTION_SAVE_SETTINGS_4:
      StoreShipSettings(3);
      break;
    case ACTION_RECALL_SETTINGS_1:
      RecallShipSettings(0);
      break;
    case ACTION_RECALL_SETTINGS_2:
      RecallShipSettings(1);
      break;
    case ACTION_RECALL_SETTINGS_3:
      RecallShipSettings(2);
      break;
    case ACTION_RECALL_SETTINGS_4:
      RecallShipSettings(3);
      break;
    case ACTION_SAVE_KEYMAP_1:
      SaveKeymap(0);
      break;
    case ACTION_SAVE_KEYMAP_2:
      SaveKeymap(1);
      break;
    case ACTION_SAVE_KEYMAP_3:
      SaveKeymap(2);
      break;
    case ACTION_SAVE_KEYMAP_4:
      SaveKeymap(3);
      break;
    case ACTION_RECALL_KEYMAP_1:
      RecallKeymap(0);
      break;
    case ACTION_RECALL_KEYMAP_2:
      RecallKeymap(1);
      break;
    case ACTION_RECALL_KEYMAP_3:
      RecallKeymap(2);
      break;
    case ACTION_RECALL_KEYMAP_4:
      RecallKeymap(3);
      break;
    case ACTION_LOGO:
      m_pcGfxWinMgr->Find("AoA Info Win")->Show();
      break;
    case ACTION_KEYBOARD_CONFIG:
      m_pcOptions->ShowControls();
      break;
#if AOA_VERSION >= AOA_2_9_2
    case ACTION_TARGET_DISPLAY_1:
      m_pcTgtWins->GetIndexedWin(0)->ToggleShow();
      break;
    case ACTION_TARGET_DISPLAY_2:
      m_pcTgtWins->GetIndexedWin(1)->ToggleShow();
      break;
    case ACTION_TARGET_DISPLAY_3:
      m_pcTgtWins->GetIndexedWin(2)->ToggleShow();
      break;
#else
    case ACTION_TARGET_DISPLAY_1:
      m_pcTgtWinMgr->GetIndexedWin(0)->ToggleVisible();
      break;
    case ACTION_TARGET_DISPLAY_2:
      m_pcTgtWinMgr->GetIndexedWin(1)->ToggleVisible();
      break;
    case ACTION_TARGET_DISPLAY_3:
      m_pcTgtWinMgr->GetIndexedWin(2)->ToggleVisible();
      break;
#endif
    case ACTION_SYSTEM_MANAGER:
      m_pcShipSysWin->ToggleVisible();
      break;
    case ACTION_USER_LIST:
      m_pcUserListDx->ToggleShow();
      break;
#if AOA_VERSION < AOA_2_9_2
    case ACTION_TIME_DISPLAY:
      m_pcTimeWin->ToggleShow();
      break;
#endif
    case ACTION_DAMAGE_DISPLAY:
      m_pcDamageDisp->ToggleVisible();
      break;
    case ACTION_COMM_DISPLAY:
      m_pcChatWin->ToggleVisible();
      break;
#if AOA_VERSION >= AOA_2_9_2
    case ACTION_DEBUG_DISPLAY:
      m_cTextWins[TEXTWIN_DEBUG].ToggleVisible();
      break;
    case ACTION_CONNECTION_INFO:
      m_cTextWins[TEXTWIN_PLAYER_INFO].ToggleVisible();
      break;
#endif
    case ACTION_ARENA_MESSAGES:
      m_cTextWins[TEXTWIN_MESSAGES].ToggleVisible();
      break;
    case ACTION_RADAR:
      m_pcRadar->ToggleVisible();
      break;
    case ACTION_RANGE_DISPLAY:
      m_pcRangeDisp->ToggleVisible();
      break;
    case ACTION_COMM_MODE:
      m_pcChatWin->ToggleFocus();
      break;
    case ACTION_COMM_LAST_GROUP:
      m_pcChatWin->ToggleLast();
      break;
    case ACTION_RESET_HUD:
      g_pcWorld->ResetHud();
      ResetHudDisplays();
      break;
    case ACTION_WEAPON_CONFIG:
      m_pcWeaponGroups->ToggleVisible();
      break;
    case ACTION_FIRE_GROUP_1:
    case ACTION_FIRE_GROUP_2:
    case ACTION_FIRE_GROUP_3:
    case ACTION_FIRE_GROUP_4:
    case ACTION_FIRE_GROUP_5:
    case ACTION_FIRE_GROUP_6:
      if (!SetPilotTarget(NULL)) {
        int iGroup = pcKey->GetAction() - ACTION_FIRE_GROUP_1;
        m_pcWeaponGroups->SelectGroup(iGroup);
        g_pcWorld->SetSelfGunState(iGroup, true);
      }
      break;
    case ACTION_SELECT_GROUP_1:
    case ACTION_SELECT_GROUP_2:
    case ACTION_SELECT_GROUP_3:
    case ACTION_SELECT_GROUP_4:
    case ACTION_SELECT_GROUP_5:
    case ACTION_SELECT_GROUP_6:
      m_pcWeaponGroups->SetGroup(pcKey->GetAction() - ACTION_SELECT_GROUP_1);
      break;
    case ACTION_RACK_1:
    case ACTION_RACK_2:
    case ACTION_RACK_3:
    case ACTION_RACK_4:
    case ACTION_RACK_5:
    case ACTION_RACK_6:
    case ACTION_RACK_7:
    case ACTION_RACK_8:
    case ACTION_RACK_9:
    case ACTION_RACK_10:
      if (m_pcMslDisplay)
        m_pcMslDisplay->ToggleMount(pcKey->GetAction() - ACTION_RACK_1);
      break;
    case ACTION_HELP:
#if AOA_VERSION >= AOA_2_9_2
      m_pcGameInfo->ToggleVisible();
      if (g_pcWorld->m_bOffline) {
        // the first mission begins
        g_bPilotAllowed = true;
        g_pcWorld->m_bUnusedHelpAllowed = true;
        g_pcMissionHdlr->m_iBriefingTime = g_pcTime->Now();
        m_pcTgtWins->GetIndexedWin(1)->Show(false);
        m_pcTgtWins->GetIndexedWin(2)->Show(false);
        m_pcUserListDx->Show(false);
        g_pcWorld->GetTargets()->StepWindow(true);
        g_pcWorld->GetTargets()->StepWindow(true);
        m_pcShipSysWin->SetVisible(true);
        m_pcDamageDisp->SetVisible(true);
      }
#else
      g_pcWorld->m_bUnusedHelpAllowed = true;
      m_pcGameInfo->ToggleVisible();
#endif
      break;
#if AOA_VERSION < AOA_2_9_2
    case ACTION_TARGET_SHIP_VIEW: {
      CAoATgtWin* pcWin = m_pcTgtWinMgr->GetCurWin();
      if (pcWin) pcWin->ShowView(!pcWin->m_bView);
    } break;
#endif
  }
Held:
  // actions that it repeats
  if (pcKey->GetAction() == ACTION_TARGET_UNDER_RETICLE) {
    CGameShip* pcShip = m_pcGfx->GetPickedShip();
    if (pcShip) {
      g_pcWorld->m_pcTargets->FindWindow(pcShip->m_dwNetId);
      g_pcWorld->m_pcTargets->SetWindowTarget(
          g_pcWorld->m_pcTargets->GetCurWindow(), pcShip->m_dwNetId);
    }
  }
  // move, resize or scroll the window that has the focus
  CGfxWinBase* pcActive = m_pcGfxWinMgr->m_pcFocus;
  if (pcActive && !m_pcOptions->IsVisible()) {
    switch (pcKey->GetAction()) {
      case ACTION_RELEASE_FOCUS:
        g_cLog.Printf("ActiveWin(%s)", pcActive->m_cText.Str());
        pcActive->Unfocus(true);
        break;
      case ACTION_MOVE_UP:
        pcActive->MoveBy(0, -WINDOW_KEY_STEP, true);
        break;
      case ACTION_MOVE_DOWN:
        pcActive->MoveBy(0, WINDOW_KEY_STEP, true);
        break;
      case ACTION_MOVE_LEFT:
        pcActive->MoveBy(-WINDOW_KEY_STEP, 0, true);
        break;
      case ACTION_MOVE_RIGHT:
        pcActive->MoveBy(WINDOW_KEY_STEP, 0, true);
        break;
      case ACTION_GROW_VERTICAL:
        pcActive->MoveBy(0, -WINDOW_KEY_STEP, true);
        pcActive->SetSize(pcActive->GetWidth(),
                          pcActive->GetHeight() + WINDOW_KEY_STEP, true);
        break;
      case ACTION_SHRINK_VERTICAL:
        pcActive->MoveBy(0, WINDOW_KEY_STEP, true);
        pcActive->SetSize(pcActive->GetWidth(),
                          pcActive->GetHeight() - WINDOW_KEY_STEP, true);
        break;
      case ACTION_GROW_HORIZONTAL:
        pcActive->SetSize(pcActive->GetWidth() + WINDOW_KEY_STEP,
                          pcActive->GetHeight(), true);
        break;
      case ACTION_SHRINK_HORIZONTAL:
        pcActive->SetSize(pcActive->GetWidth() - WINDOW_KEY_STEP,
                          pcActive->GetHeight(), true);
        break;
      case ACTION_HIDE_DISPLAY:
        pcActive->Hide();
        break;
      case ACTION_SCROLL_UP:
      case ACTION_SCROLL_PAGE_UP:
        pcActive->ScrollUp();
        break;
      case ACTION_SCROLL_DOWN:
      case ACTION_SCROLL_PAGE_DOWN:
        pcActive->ScrollDown();
        break;
      case ACTION_SCROLL_TOP:
        pcActive->ScrollToTop();
        break;
      case ACTION_SCROLL_BOTTOM:
        pcActive->ScrollToEnd();
        break;
    }
  }
}

// Asks for the timer that keeps the scene going while the window is not active.
// FUNCTION: AOA_2_8_0 0x454C30
// ?StartWakeupTimer@CAOAScene@@QAEXXZ
void CAOAScene::StartWakeupTimer() {
  if (m_uWakeupTimer == 0u && m_iWakeups <= 0) {
    m_iWakeups = 0;
    m_uWakeupTimer =
        SetTimer(g_hMain, WAKEUP_TIMER, m_iWakeupTime, WakeupTimerProc);
    if (m_uWakeupTimer == 0u)
      g_cLog.Printf("System Error: Unable to activate wakeup timer!");
  }
  if (m_uWakeupTimer != 0u) {
    m_iWakeups++;
    g_cLog.Printf("System: wakeup timer [%d] ref count [%d]", m_uWakeupTimer,
                  m_iWakeups);
  }
}

// FUNCTION: AOA_2_8_0 0x454CC0
// ?EndWakeupTimer@CAOAScene@@QAEXXZ
void CAOAScene::EndWakeupTimer() {
  m_iWakeups--;
  if (m_uWakeupTimer && m_iWakeups <= 0) {
    g_cLog.Printf("System: EndWakeupTimer [%d]", m_uWakeupTimer);
    KillTimer(g_hMain, m_uWakeupTimer);
    m_uWakeupTimer = 0u;
    m_iWakeups = 0;
  }
}

// FUNCTION: AOA_2_8_0 0x454D20
// ?ShowServerLost@CAOAScene@@QAEXXZ
void CAOAScene::ShowServerLost() {
  m_cTextWins[TEXTWIN_MESSAGES].SetTimed(false, -1);
#if AOA_VERSION >= AOA_2_9_2
  AddMessageText(g_pcLocale->GetText(LTEXT_SERVER_NOT_RESPONDING));
#else
  AddMessageText("Server Not Responding");
#endif
}

// FUNCTION: AOA_2_8_0 0x454D50
// ?HideServerLost@CAOAScene@@QAEXXZ
void CAOAScene::HideServerLost() {
  m_cTextWins[TEXTWIN_MESSAGES].SetTimed(true, -1);
}

// Puts the windows and displays back as SaveSettings left them.
// FUNCTION: AOA_2_8_0 0x454D70
// ?LoadSettings@CAOAScene@@QAEXXZ
void CAOAScene::LoadSettings() {
  if (!m_pcGfx || !m_pcGfx->m_bActive) return;
  CStr cName;
  CDataStream* pcStream;
  GetConfigName(cName, "Win");
  pcStream = m_cPrefs.GetStream(cName, false);
  bool bReset = false;
  if (pcStream && pcStream->m_uBufSize) {
    m_pcGfxWinMgr->Read(*pcStream);
#if AOA_VERSION < AOA_2_9_2
    if (m_pcUserList) m_pcUserList->SetVisible(false);
#endif
  } else
    bReset = true;
#if AOA_VERSION < AOA_2_9_2
  GetConfigName(cName, "TgtWin");
  pcStream = m_cPrefs.GetStream(cName, false);
  if (pcStream && pcStream->m_uBufSize)
    m_pcTgtWinMgr->Read(*pcStream);
  else
    bReset = true;
#endif
  GetConfigName(cName, "DxTgtWin");
  pcStream = m_cPrefs.GetStream(cName, false);
  if (pcStream && pcStream->m_uBufSize)
    m_pcTgtWins->Read(pcStream);
  else
    bReset = true;
  GetConfigName(cName, "NewWin");
  pcStream = m_cPrefs.GetStream(cName, false);
  if (pcStream && pcStream->m_uBufSize) m_pcWinMgr->Read(pcStream);
  if (bReset) ResetHudDisplays();
  pcStream = m_cPrefs.GetStream("DispConfig", false);
  if (pcStream && pcStream->m_uBufSize) {
    g_cDispMgr.Read(*pcStream);
    if (m_pcRadar) m_pcRadar->UpdateBtns();
  }
  pcStream = m_cPrefs.GetStream("TgtVisRange", false);
  if (pcStream && pcStream->m_uBufSize) {
    uint32 uSizeX;
    uint32 uSizeY;
    pcStream->Read(uSizeX);
    pcStream->Read(uSizeY);
    if (m_pcRangeDisp)
      m_pcRangeDisp->SetRange(uSizeX / UNITS_PER_METER,
                              uSizeY / UNITS_PER_METER);
  }
  if (g_bNewVersion)
    m_pcGameInfo->Show();
  else
    m_pcGameInfo->Hide();
  m_cTextWins[TEXTWIN_AHMED].Hide();
}

// FUNCTION: AOA_2_8_0 0x455230
// ?RunUpdate@CAOAScene@@QAEXPBD00@Z
void CAOAScene::RunUpdate(const char* pcExe, const char* pcPackedExe,
                          const char* pcTarget) {
  strcpy(m_szUpdateExe, pcExe);
  strcpy(m_szUpdatePackedExe, pcPackedExe);
  strcpy(m_szUpdateTarget, pcTarget);
  EndGame();
}

// FUNCTION: AOA_2_8_0 0x455320
// ?SetMusicMood@CAOAScene@@QAEXH@Z
void CAOAScene::SetMusicMood(int iMood) {
  if (iMood < 0 || iMood >= MUSICMOOD_COUNT) {
    g_cLog.Printf("WARNING CAOAScene::SetMusicMood [%d] is out of range",
                  iMood);
    return;
  }
  m_pcMusic->SetMood(iMood);
  m_dwNextMood = g_pcTime->m_dwNow + MOOD_KEEP_TIME;
}

// FUNCTION: AOA_2_8_0 0x455370
// ?StartMusic@CAOAScene@@QAEX_N@Z
void CAOAScene::StartMusic(bool bEnabled) {
  if (bEnabled && !m_pcMusic->m_bReady) {
    m_pcMusic->Init(MUSIC_CHUNK_SIZE, MUSIC_BUFFER_SIZE, MUSIC_MARGIN);
    m_pcMusic->SetMood(MUSICMOOD_START);
  }
}

// GLOBAL: AOA_2_8_0 0x5E35D1
static bool s_bHadHold =
    false;  // bit 1 of the own ship's controls before the pilot flew
// GLOBAL: AOA_2_8_0 0x5E35D4
float g_fLookX = 0.0f;  // mouse-look offset still to apply
// GLOBAL: AOA_2_8_0 0x5E35D8
float g_fLookY = 0.0f;

// Makes the pilot fly to pcTarget, or gives the controls back; returns whether
// it flew.
// FUNCTION: AOA_2_8_0 0x4553B0
// ?SetPilotTarget@CAOAScene@@QAE_NPAVCGameShip@@@Z
bool CAOAScene::SetPilotTarget(CGameShip* pcTarget) {
#if AOA_VERSION >= AOA_2_8_2
  CAutoPilot* pcPilot = g_pcWorld->GetSelf()->GetAutoPilot();
#else
  CAutoPilot*& pcPilot = m_pcPilot;
#endif
  bool bWasOn = pcPilot->m_pcTarget != NULL;
  if (!pcTarget && !bWasOn) return false;
  if (pcTarget && pcPilot->m_pcTarget != pcTarget && !pcPilot->m_bOn) {
    SShipState* psState = g_pcWorld->GetSelf()->GetState();
    if (!g_pcWorld->m_bThrottleLocked && !pcPilot->m_pcTarget)
      g_pcWorld->m_dwSavedThrottle = psState->m_sLimits.m_usMaxSpeed;
    s_bHadHold = (psState->m_dwControls >> 1) & 1u;
    pcPilot->SetTarget(pcTarget);
  } else {
    SShipState* psState = g_pcWorld->GetSelf()->GetState();
    if (s_bHadHold)
      psState->m_dwControls |= CONTROL_HOLD;
    else
      psState->m_dwControls &= ~CONTROL_HOLD;
    psState->m_dwControls &=
        ~(CONTROL_FORWARD | CONTROL_YAW | CONTROL_PITCH | CONTROL_BRAKE);
    pcPilot->SetTarget(NULL);
    psState->m_vTargetVelocity.x = psState->m_vVelocity.x;
    psState->m_vTargetVelocity.y = psState->m_vVelocity.y;
    psState->m_vTargetVelocity.z = psState->m_vVelocity.z;
    if (!(psState->m_dwControls & CONTROL_LOCK_THROTTLE)) {
      g_pcWorld->m_dwLockedThrottle = MAX_THROTTLE;
      psState->m_sLimits.m_usMaxSpeed =
          (unsigned short)g_pcWorld->UnlockThrottle();
    }
  }
  return bWasOn;
}

// FUNCTION: AOA_2_8_0 0x4554D0
// ?SetPilotRange@CAOAScene@@QAEXM@Z
void CAOAScene::SetPilotRange(float fRange) { SELF_PILOT->SetRange(fRange); }

// FUNCTION: AOA_2_8_0 0x4554F0
// ?IsPilotOn@CAOAScene@@QAE_NXZ
bool CAOAScene::IsPilotOn() {
  return SELF_PILOT->m_pcTarget != NULL ? true : false;
}

// FUNCTION: AOA_2_8_0 0x455500
// ?CheckLoginName@CAOAScene@@QAE_NABVCStr@@_N@Z
bool CAOAScene::CheckLoginName(const CStr& rcName, bool bVersion) {
  if (IsStrEmpty(rcName) || rcName == "---") return false;
  CDataFile cFile;
  CStr cPath;
  if (!IsStrEmpty(rcName)) {
    cPath.Format("%s\\%s_.lgn", rcName.Str(), rcName.Str());
    cFile.Load(cPath.m_pcStr, FILE_READ | FILE_BINARY);
  }
  if (cFile.IsLoaded() && cFile.m_uSize) {
    if (bVersion) {
      CPlayerLoginInfo cInfo;
      if (cInfo.Read(cFile.m_cData) &&
          (cInfo.m_uVersionMajor < (unsigned int)g_iVersionMajor ||
           cInfo.m_uVersionMinor < (unsigned int)g_iVersionMinor ||
           cInfo.m_uVersionBuild < (unsigned int)g_iVersionBuild))
        return true;
    }
  } else
    return true;
  return false;
}

// Compiled from the headers.
// FUNCTION: AOA_2_8_0 0x455840
// ??1CPlayerLoginInfo@@QAE@XZ

// FUNCTION: AOA_2_8_0 0x455950
// ?SaveLoginInfo@CAOAScene@@QAEXXZ
void CAOAScene::SaveLoginInfo() {
  if (IsStrEmpty(g_cLoginInfo.GetLoginStr()) ||
      g_cLoginInfo.GetLoginStr() == "---")
    return;
  CreateDirectory(g_cLoginInfo.GetLogin(), NULL);
  CDataFile cFile;
  CStr cPath;
  cPath.Format("%s\\%s_.lgn", g_cLoginInfo.GetLogin(), g_cLoginInfo.GetLogin());
  cFile.Open(cPath.m_pcStr, FILE_WRITE | FILE_BINARY);
  if (!cFile.IsLoaded()) {
    g_cLog.Printf("WARNING: Unable to create player login info file.");
    return;
  }
  CDataStream cStream;
  cStream.Alloc(LOGIN_INFO_ROOM);
  g_cLoginInfo.Write(cStream);
  cFile.Write(cStream.GetBuffer(0), cStream.GetWritten());
}

// FUNCTION: AOA_2_8_0 0x455C10
// ?LoadLoginInfo@CAOAScene@@QAE_NPAVCPlayerLoginInfo@@PBD@Z
bool CAOAScene::LoadLoginInfo(CPlayerLoginInfo* pcInfo, const char* pcLogin) {
  CDataFile cFile;
  CStr cPath;
  cPath.Format("%s\\%s_.lgn", pcLogin, pcLogin);
  cFile.Load(cPath.m_pcStr, FILE_READ | FILE_BINARY);
  if (cFile.m_bLoaded && cFile.m_uSize) {
    bool bResult = pcInfo->Read(cFile.m_cData);
    return bResult;
  }
  return false;
}

// Compiled from the headers.
// TEMPLATE: AOA_2_8_0 0x456550
// ?GetNamedConfig@?$CMultiConfig@VCSystemConfig@@I@@QAEPAU?$SMultiConfig@VCSystemConfig@@I@@H@Z
// TEMPLATE: AOA_2_8_0 0x456590
// ?StoreConfig@?$CMultiConfig@VCSystemConfig@@I@@QAEXH@Z
// TEMPLATE: AOA_2_8_0 0x456600
// ?RecallConfig@?$CMultiConfig@VCKeyList@@I@@QAE_NH@Z
// FUNCTION: AOA_2_8_0 0x454C00
// ??0CStr@@QAE@I@Z
// TEMPLATE: AOA_2_8_0 0x456B00
// ?AddNode@?$CLinkIDList@U?$SMultiConfig@VCSystemConfig@@I@@I@@QAEPAV?$CLinkIDNode@U?$SMultiConfig@VCSystemConfig@@I@@I@@ABI@Z
// SYNTHETIC: AOA_2_8_0 0x456CB0
// ??_G?$CLinkIDNode@U?$SMultiConfig@VCSystemConfig@@I@@I@@UAEPAXI@Z
// VTABLE: AOA_2_8_0 0x595590
// class CLinkIDNode<SMultiConfig<CSystemConfig, unsigned int>, unsigned int>
// TEMPLATE: AOA_2_8_0 0x456DE0
// ??1?$SMultiConfig@VCSystemConfig@@I@@QAE@XZ
// TEMPLATE: AOA_2_8_0 0x456E60
// ?AddNode@?$CLinkIDList@U?$SMultiConfig@VCKeyList@@I@@I@@QAEPAV?$CLinkIDNode@U?$SMultiConfig@VCKeyList@@I@@I@@ABI@Z
// SYNTHETIC: AOA_2_8_0 0x457010
// ??_G?$CLinkIDNode@U?$SMultiConfig@VCKeyList@@I@@I@@UAEPAXI@Z
// VTABLE: AOA_2_8_0 0x595598
// class CLinkIDNode<SMultiConfig<CKeyList, unsigned int>, unsigned int>
// TEMPLATE: AOA_2_8_0 0x457140
// ??1?$SMultiConfig@VCKeyList@@I@@QAE@XZ
// TEMPLATE: AOA_2_8_0 0x456AA0
// ?GetOrMakeConfig@?$CMultiConfig@VCKeyList@@I@@QAEPAVCKeyList@@I@Z

// Out-of-line copies of inline and template code that the linker kept
// from this obj (or from an earlier obj with the same code):
// FUNCTION: AOA_2_8_0 0x403880
// ??_H@YGXPAXIHP6EX0@Z@Z
// FUNCTION: AOA_2_8_0 0x414150
// ??1CKeyInfo@@QAE@XZ
// SYNTHETIC: AOA_2_8_0 0x44AE10
// ??_GCAOAScene@@UAEPAXI@Z
// SYNTHETIC: AOA_2_8_0 0x456030
// ??_G?$CPtrDNode@V?$CLinkedView@VCAOAWorld@@@@@@UAEPAXI@Z
// VTABLE: AOA_2_8_0 0x595588
// class CPtrDNode<CLinkedView<CAOAWorld>>
// TEMPLATE: AOA_2_8_2 0x454EB0
// ?Remove@?$CVarArray@VCGfxTxtWin@@@@QAEXJJ@Z
// TEMPLATE: AOA_2_9_2 0x453FA0
// ?Remove@?$CVarArray@VCGfxTxtWin@@@@QAEXJJ@Z
// TEMPLATE: AOA_2_8_0 0x456160
// ?Add@?$CVarArray@VCGfxTxtWin@@@@QAEIIPBVCGfxTxtWin@@@Z
// SYNTHETIC: AOA_2_8_0 0x4568D0
// ??_ECGfxTxtWin@@UAEPAXI@Z
// SYNTHETIC: AOA_2_8_0 0x44AE70
// ??_GCGameView@@UAEPAXI@Z
// SYNTHETIC: AOA_2_8_0 0x44AE90
// ??_GCDxTgtWinSet@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x44D350
// ??H@YA?AU_D3DVECTOR@@ABU0@0@Z
// FUNCTION: AOA_2_8_0 0x44D3B0
// ??D@YA?AU_D3DVECTOR@@ABU0@M@Z
// FUNCTION: AOA_2_8_0 0x44DDA0
// ?Normalize@CVector@@QAEMXZ
// FUNCTION: AOA_2_8_0 0x450CA0
// ?SetPos@CMatrix@@QAEXPBU_D3DVECTOR@@@Z
// FUNCTION: AOA_2_8_0 0x450CC0
// ?SetFrame@CMatrix@@QAEAAV1@PAVCFrame@@@Z

// only in 2.9.2 at a place of their own
// FUNCTION: AOA_2_9_2 0x44E890
// ?SetAxes@CMatrix@@QAEXABU_D3DVECTOR@@00PBU2@@Z
// SYNTHETIC: AOA_2_9_2 0x446D70
// $E
// SYNTHETIC: AOA_2_9_2 0x446DA0
// $E
// SYNTHETIC: AOA_2_9_2 0x446E00
// $E
// SYNTHETIC: AOA_2_9_2 0x446E20
// $E
// FUNCTION: AOA_2_9_2 0x44AC90
// ??G@YA?AU_D3DVECTOR@@ABU0@0@Z
// FUNCTION: AOA_2_9_2 0x44ACF0
// ??Y_D3DVECTOR@@QAEAAU0@ABU0@@Z
