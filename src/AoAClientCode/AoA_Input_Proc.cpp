#line 2 "D:\\dv\\aoa\\src\\AoAClientCode\\AoA_Input_Proc.cpp"
#if AOA_VERSION >= AOA_2_9_2
#line 2 "C:\\dv\\aoa\\src\\AoAClientCode\\AoA_Input_Proc.cpp"
#endif
// D:\dv\aoa\src\AoAClientCode\AoA_Input_Proc.cpp: the flight controls.

// the headers below need these first
#include "Str.hpp"
#include "WinTypes.hpp"

#include "AoAAssert.hpp"
#include "AoAGame.h"
#include "AoAScene.h"
#include "AoA_DispMgr.hpp"
#include "AoA_Input_Proc.hpp"
#include "ChaseView.hpp"
#include "ClientComm.h"
#include "KeyActions.hpp"
#include "KeyMgr.hpp"
#include "Localization.hpp"
#include "PlayerLoginInfo.hpp"
#include "TerrainNames.hpp"
#if AOA_VERSION >= AOA_2_9_2
#include "AoA_SceneObj.hpp"
#include "GfxObj.hpp"
#include "aoa_sound.hpp"
#endif

// GLOBAL: AOA_2_8_0 0x5E2F78
int g_iJoyMode;  // JOYMODE_..

#define SPEED_STEP 10u  // of the throttle, for one press of the key
// up to this speed a ship in a safe zone stops at once ("too fast to brake
// instantly (>500)")
#define INSTANT_BRAKE_SPEED 5000.0f

// How the flight keys move the camera behind the ship, per second
#define CHASE_TURN_SPEED 0.8f  // radians
#define CHASE_DIST_SPEED 720.0f

// A torpedo is armed while the fire key is held, and leaves when it is let go
#define TORPEDO_ARM_TIME 10000  // ms
#define TORPEDO_ARMED_TIME 999  // it is ready when no more than this is left
#define TORPEDO_ARM_SECONDS 10  // for the countdown in CGameShip

// Remembers the disposition just given to the focus ship, if a player flies it.
static inline void StoreFocusDisp(int iDisposition) {
  CGameShip* pcShip = g_pcWorld->m_pcTargets->GetFocusShip();
  if (pcShip && pcShip->IsPlayer() && !g_pcWorld->m_bServer) {
    CGamePlayer* pcPlayer = ((CPlayer*)pcShip)->GetPlayer();
    if (pcPlayer) g_cLoginInfo.StorePlayerDisp(pcPlayer->m_dwId, iDisposition);
  }
}

#if AOA_VERSION >= AOA_2_9_2
// Gives the ship in the current target window the disposition iDisposition.
// FUNCTION: AOA_2_9_2 0x4411C0
// ?SetTargetDisposition@@YAXH@Z
void SetTargetDisposition(int iDisposition) {
  g_pcWorld->m_pcTargets->MakeTarget(iDisposition, TARGETWINDOW_CURRENT);
  StoreFocusDisp(iDisposition);
}
#endif

// Gives the ships the dispositions and icons stored for their players.
// FUNCTION: AOA_2_8_0 0x443F90
// ?RecallDispositions@@YAXXZ
void RecallDispositions() {
  if (g_pcWorld->m_bServer) return;
  for (unsigned int i = 0u; i < g_pcWorld->m_ucMaxPlayers; i++) {
    CPlayer* pcSelf = &g_pcWorld->m_acSelf[i];
    if (pcSelf->GetPlayer()) {
      int iBlipType =
          g_cLoginInfo.GetPlayerBlipType(pcSelf->GetPlayer()->m_dwId);
      int iState =
          g_cLoginInfo.GetPlayerDisposition(pcSelf->GetPlayer()->m_dwId);
      if (iBlipType) pcSelf->m_iBlipType = iBlipType;
      if (iState) {
        int iSlot;
        switch (iState) {
          case DISP_FRIENDLY:
            iSlot = DISPSLOT_FRIENDLY;
            break;
          case DISP_UNFRIENDLY:
            iSlot = DISPSLOT_UNFRIENDLY;
            break;
          case DISP_NEUTRAL:
            iSlot = DISPSLOT_NEUTRAL;
            break;
          case DISP_HOSTILE:
            iSlot = DISPSLOT_HOSTILE;
            break;
          case DISP_ALLIED:
            iSlot = DISPSLOT_ALLIED;
            break;
          default:
            iSlot = DISPSLOT_NONE;
            break;
        }
        pcSelf->SetDispSlot(iSlot);
      }
    }
  }
}

// FUNCTION: AOA_2_8_0 0x444080
// ??0CInputProc@@QAE@XZ
CInputProc::CInputProc() {
  m_iUnused = -1;
  m_bMenuShown = false;
}

// Gives the actions of the flight their names and first keys and joystick
// buttons.
// FUNCTION: AOA_2_8_0 0x4440A0
// ?AddKeys@CInputProc@@QAEXPAVCKeyMgr@@@Z
void CInputProc::AddKeys(CKeyMgr* pcKeyMgr) {
#line LINE_IN(83, 83, 87)
  AOA_ASSERT(pcKeyMgr);
  pcKeyMgr->AddCharKey(ACTION_FIRE, "Fire primary weapons", VK_SPACE, 0u);
  pcKeyMgr->AddButtonKey(ACTION_FIRE, "Fire primary weapons", JOYBTN(1), 0u,
                         0u);
  pcKeyMgr->AddCharKey(ACTION_FIRE_MISSILE, "Fire Missle", 'M', 0u);
  pcKeyMgr->AddButtonKey(ACTION_FIRE_MISSILE, "Fire Missle", JOYBTN(2), 0u, 0u);
  pcKeyMgr->AddCharKey(ACTION_SEQUENTIAL_FIRE_TOGGLE, "Sequential fire toggle",
                       'Z', 0u);
  pcKeyMgr->AddButtonKey(ACTION_SEQUENTIAL_FIRE_TOGGLE,
                         "Sequential fire toggle", JOYBTN(4), 0u, 0u);
  pcKeyMgr->AddCharKey(ACTION_RECALL_DISPOSITIONS,
                       "Recall stored disposition and player icon assignments",
                       'P', KEYMOD_CTRL);
  pcKeyMgr->AddCharKey(ACTION_PITCH_UP, "Pitch Up", VK_UP, KEYMOD_EXTENDED);
  pcKeyMgr->AddCharKey(ACTION_PITCH_DOWN, "Pitch Down", VK_DOWN,
                       KEYMOD_EXTENDED);
  pcKeyMgr->AddCharKey(ACTION_YAW_LEFT, "Yaw Left", VK_LEFT, KEYMOD_EXTENDED);
  pcKeyMgr->AddCharKey(ACTION_YAW_RIGHT, "Yaw Right", VK_RIGHT,
                       KEYMOD_EXTENDED);
  pcKeyMgr->AddCharKey(ACTION_ROLL_LEFT, "Roll Left", 'Q', 0u);
  pcKeyMgr->AddCharKey(ACTION_ROLL_RIGHT, "Roll Right", 'E', 0u);
  pcKeyMgr->AddCharKey(ACTION_VECTOR_LOCK_TOGGLE, "Vector lock toggle", 'W',
                       KEYMOD_LCTRL);
  pcKeyMgr->AddCharKey(ACTION_THRUST_FORWARD, "Thrust forward", 'W', 0u);
  pcKeyMgr->AddButtonKey(ACTION_THRUST_FORWARD, "Thrust forward", JOYBTN(6), 0u,
                         0u);
  pcKeyMgr->AddCharKey(ACTION_THRUST_REVERSE, "Thrust reverse", 'S', 0u);
  pcKeyMgr->AddButtonKey(ACTION_THRUST_REVERSE, "Thrust reverse", JOYBTN(5), 0u,
                         0u);
  pcKeyMgr->AddCharKey(ACTION_IMMEDIATE_VECTOR_STOP, "Immediate vector stop",
                       'X', KEYMOD_SHIFT);
  pcKeyMgr->AddCharKey(ACTION_VECTOR_BRAKE, "Vector brake", 'X', 0u);
  pcKeyMgr->AddButtonKey(ACTION_VECTOR_BRAKE, "Vector brake", JOYBTN(8), 0u,
                         0u);
  pcKeyMgr->AddCharKey(ACTION_MATCH_TARGET_SPEED, "Match target speed",
                       VK_NUMPAD0, 0u);
  pcKeyMgr->AddCharKey(ACTION_SKEW_UP, "Skew Up", 'R', 0u);
  pcKeyMgr->AddCharKey(ACTION_SKEW_DOWN, "Skew Down", 'V', 0u);
  pcKeyMgr->AddCharKey(ACTION_SKEW_LEFT, "Skew Left", 'A', 0u);
  pcKeyMgr->AddCharKey(ACTION_SKEW_RIGHT, "Skew Right", 'D', 0u);
  pcKeyMgr->AddCharKey(ACTION_MAX_SPEED_INCREASE, "Max speed increase",
                       VK_OEM_PLUS, 0u);
  pcKeyMgr->AddCharKey(ACTION_MAX_SPEED_DECREASE, "Max speed decrease",
                       VK_OEM_MINUS, 0u);
  pcKeyMgr->AddCharKey(ACTION_MAX_SPEED_TOGGLE, "Max speed Toggle", VK_TAB, 0u);
  pcKeyMgr->AddButtonKey(ACTION_MAX_SPEED_TOGGLE, "Max speed Toggle",
                         JOYBTN(10), 0u, 0u);
  pcKeyMgr->AddCharKey(ACTION_TARGET_NEAREST, "Target nearest", 'G', 0u);
  pcKeyMgr->AddCharKey(ACTION_TARGET_NEAREST_HOSTILE, "Target nearest Hostile",
                       'J', 0u);
  pcKeyMgr->AddCharKey(ACTION_TARGET_WINGMANS_TARGET_NEXT,
                       "Target wingmans target (next window)", 'K', 0u);
  pcKeyMgr->AddCharKey(ACTION_TARGET_WINGMANS_TARGET_PREV,
                       "Target wingmans target (prev window)", 'K',
                       KEYMOD_SHIFT);
  pcKeyMgr->AddCharKey(ACTION_CYCLE_FOCUS_FORWARD,
                       "Cycle target focus (forward)", 'C', 0u);
  pcKeyMgr->AddCharKey(ACTION_CYCLE_FOCUS_REVERSE,
                       "Cycle target focus (reverse)", 'C', KEYMOD_SHIFT);
  pcKeyMgr->AddCharKey(ACTION_CYCLE_FRIENDLY_FORWARD,
                       "Cycle Friendly targets (forward)", 'F', 0u);
  pcKeyMgr->AddCharKey(ACTION_CYCLE_FRIENDLY_REVERSE,
                       "Cycle Friendly targets (reverse)", 'F', KEYMOD_SHIFT);
  pcKeyMgr->AddCharKey(ACTION_CYCLE_ALLIED_FORWARD,
                       "Cycle Allied targets (forward)", 'L', 0u);
  pcKeyMgr->AddCharKey(ACTION_CYCLE_ALLIED_REVERSE,
                       "Cycle Allied targets (reverse)", 'L', KEYMOD_SHIFT);
  pcKeyMgr->AddCharKey(ACTION_CYCLE_ALL_FORWARD,
                       "Cycle through targets (forward)", 'T', 0u);
  pcKeyMgr->AddCharKey(ACTION_CYCLE_ALL_REVERSE,
                       "Cycle through targets (reverse)", 'T', KEYMOD_SHIFT);
  pcKeyMgr->AddCharKey(ACTION_CYCLE_UNFRIENDLY_FORWARD,
                       "Cycle Unfriendly targets (forward)", 'U', 0u);
  pcKeyMgr->AddCharKey(ACTION_CYCLE_UNFRIENDLY_REVERSE,
                       "Cycle Unfriendly targets (reverse)", 'U', KEYMOD_SHIFT);
  pcKeyMgr->AddCharKey(ACTION_CYCLE_NEUTRAL_FORWARD,
                       "Cycle Neutral targets (forward)", 'N', 0u);
  pcKeyMgr->AddCharKey(ACTION_CYCLE_NEUTRAL_REVERSE,
                       "Cycle Neutral targets (reverse)", 'N', KEYMOD_SHIFT);
  pcKeyMgr->AddCharKey(ACTION_CYCLE_HOSTILE_FORWARD,
                       "Cycle Hostile targets (forward)", 'H', 0u);
  pcKeyMgr->AddCharKey(ACTION_CYCLE_HOSTILE_REVERSE,
                       "Cycle Hostile targets (reverse)", 'H', KEYMOD_SHIFT);
  pcKeyMgr->AddCharKey(ACTION_SET_TARGET_TO_HOSTILE, "Set target to Hostile",
                       'H', KEYMOD_CTRL);
  pcKeyMgr->AddCharKey(ACTION_SET_TARGET_TO_FRIENDLY, "Set target to Friendly",
                       'F', KEYMOD_CTRL);
  pcKeyMgr->AddCharKey(ACTION_SET_TARGET_TO_UNFRIENDLY,
                       "Set target to Unfriendly", 'U', KEYMOD_CTRL);
  pcKeyMgr->AddCharKey(ACTION_SET_TARGET_TO_ALLIED, "Set target to Allied", 'L',
                       KEYMOD_CTRL);
  pcKeyMgr->AddCharKey(ACTION_SET_TARGET_TO_NEUTRAL, "Set target to Neutral",
                       'N', KEYMOD_CTRL);
  pcKeyMgr->AddCharKey(ACTION_TARGET_SET_1, "User target set (1)", VK_F5, 0u);
  pcKeyMgr->AddCharKey(ACTION_TARGET_SET_2, "User target set (2)", VK_F6, 0u);
  pcKeyMgr->AddCharKey(ACTION_TARGET_SET_3, "User target set (3)", VK_F7, 0u);
  pcKeyMgr->AddCharKey(ACTION_TARGET_SET_4, "User target set (4)", VK_F8, 0u);
  pcKeyMgr->AddCharKey(ACTION_SAVE_TARGET_0, "Save target (0)", '0',
                       KEYMOD_CTRL);
  pcKeyMgr->AddCharKey(ACTION_SAVE_TARGET_1, "Save target (1)", '1',
                       KEYMOD_CTRL);
  pcKeyMgr->AddCharKey(ACTION_SAVE_TARGET_2, "Save target (2)", '2',
                       KEYMOD_CTRL);
  pcKeyMgr->AddCharKey(ACTION_SAVE_TARGET_3, "Save target (3)", '3',
                       KEYMOD_CTRL);
  pcKeyMgr->AddCharKey(ACTION_SAVE_TARGET_4, "Save target (4)", '4',
                       KEYMOD_CTRL);
  pcKeyMgr->AddCharKey(ACTION_SAVE_TARGET_5, "Save target (5)", '5',
                       KEYMOD_CTRL);
  pcKeyMgr->AddCharKey(ACTION_SAVE_TARGET_6, "Save target (6)", '6',
                       KEYMOD_CTRL);
  pcKeyMgr->AddCharKey(ACTION_SAVE_TARGET_7, "Save target (7)", '7',
                       KEYMOD_CTRL);
  pcKeyMgr->AddCharKey(ACTION_SAVE_TARGET_8, "Save target (8)", '8',
                       KEYMOD_CTRL);
  pcKeyMgr->AddCharKey(ACTION_SAVE_TARGET_9, "Save target (9)", '9',
                       KEYMOD_CTRL);
  pcKeyMgr->AddCharKey(ACTION_RECALL_TARGET_0, "Recall target (0)", '0', 0u);
  pcKeyMgr->AddCharKey(ACTION_RECALL_TARGET_1, "Recall target (1)", '1', 0u);
  pcKeyMgr->AddCharKey(ACTION_RECALL_TARGET_2, "Recall target (2)", '2', 0u);
  pcKeyMgr->AddCharKey(ACTION_RECALL_TARGET_3, "Recall target (3)", '3', 0u);
  pcKeyMgr->AddCharKey(ACTION_RECALL_TARGET_4, "Recall target (4)", '4', 0u);
  pcKeyMgr->AddCharKey(ACTION_RECALL_TARGET_5, "Recall target (5)", '5', 0u);
  pcKeyMgr->AddCharKey(ACTION_RECALL_TARGET_6, "Recall target (6)", '6', 0u);
  pcKeyMgr->AddCharKey(ACTION_RECALL_TARGET_7, "Recall target (7)", '7', 0u);
  pcKeyMgr->AddCharKey(ACTION_RECALL_TARGET_8, "Recall target (8)", '8', 0u);
  pcKeyMgr->AddCharKey(ACTION_RECALL_TARGET_9, "Recall target (9)", '9', 0u);
  pcKeyMgr->AddCharKey(ACTION_JOYSTICK_SKEW,
                       "Switch joystick to skew controls (while key pressed)",
                       VK_TAB, KEYMOD_CTRL);
  pcKeyMgr->AddButtonKey(ACTION_JOYSTICK_SKEW,
                         "Switch joystick to skew controls (while key pressed)",
                         JOYBTN(7), 0u, 0u);
}

// Asks the key manager to report the actions that this class carries out, with
// the group in which the key window lists each.
// FUNCTION: AOA_2_8_0 0x444690
// ?SetNotifies@CInputProc@@QAEXPAVCKeyMgr@@@Z
void CInputProc::SetNotifies(CKeyMgr* pcKeyMgr) {
  pcKeyMgr->SetNotify(KEYGROUP_WEAPONS, ACTION_FIRE, this);
  pcKeyMgr->SetNotify(KEYGROUP_WEAPONS, ACTION_FIRE_MISSILE, this);
  pcKeyMgr->SetNotify(KEYGROUP_WEAPONS, ACTION_SEQUENTIAL_FIRE_TOGGLE, this);
  pcKeyMgr->SetNotify(KEYGROUP_MOVEMENT, ACTION_PITCH_UP, this);
  pcKeyMgr->SetNotify(KEYGROUP_MOVEMENT, ACTION_PITCH_DOWN, this);
  pcKeyMgr->SetNotify(KEYGROUP_MOVEMENT, ACTION_YAW_LEFT, this);
  pcKeyMgr->SetNotify(KEYGROUP_MOVEMENT, ACTION_YAW_RIGHT, this);
  pcKeyMgr->SetNotify(KEYGROUP_MOVEMENT, ACTION_ROLL_LEFT, this);
  pcKeyMgr->SetNotify(KEYGROUP_MOVEMENT, ACTION_ROLL_RIGHT, this);
  pcKeyMgr->SetNotify(KEYGROUP_MOVEMENT, ACTION_VECTOR_LOCK_TOGGLE, this);
  pcKeyMgr->SetNotify(KEYGROUP_MOVEMENT, ACTION_THRUST_FORWARD, this);
  pcKeyMgr->SetNotify(KEYGROUP_MOVEMENT, ACTION_THRUST_REVERSE, this);
  pcKeyMgr->SetNotify(KEYGROUP_MOVEMENT, ACTION_IMMEDIATE_VECTOR_STOP, this);
  pcKeyMgr->SetNotify(KEYGROUP_MOVEMENT, ACTION_VECTOR_BRAKE, this);
  pcKeyMgr->SetNotify(KEYGROUP_MOVEMENT, ACTION_MATCH_TARGET_SPEED, this);
  pcKeyMgr->SetNotify(KEYGROUP_MOVEMENT, ACTION_SKEW_UP, this);
  pcKeyMgr->SetNotify(KEYGROUP_MOVEMENT, ACTION_SKEW_DOWN, this);
  pcKeyMgr->SetNotify(KEYGROUP_MOVEMENT, ACTION_SKEW_LEFT, this);
  pcKeyMgr->SetNotify(KEYGROUP_MOVEMENT, ACTION_SKEW_RIGHT, this);
  pcKeyMgr->SetNotify(KEYGROUP_MOVEMENT, ACTION_MAX_SPEED_INCREASE, this);
  pcKeyMgr->SetNotify(KEYGROUP_MOVEMENT, ACTION_MAX_SPEED_DECREASE, this);
  pcKeyMgr->SetNotify(KEYGROUP_MOVEMENT, ACTION_MAX_SPEED_TOGGLE, this);
  pcKeyMgr->SetNotify(KEYGROUP_TARGETING, ACTION_TARGET_NEAREST, this);
  pcKeyMgr->SetNotify(KEYGROUP_TARGETING, ACTION_TARGET_NEAREST_HOSTILE, this);
  pcKeyMgr->SetNotify(KEYGROUP_TARGETING, ACTION_TARGET_WINGMANS_TARGET_NEXT,
                      this);
  pcKeyMgr->SetNotify(KEYGROUP_TARGETING, ACTION_TARGET_WINGMANS_TARGET_PREV,
                      this);
  pcKeyMgr->SetNotify(KEYGROUP_DISPLAY | KEYGROUP_TARGETING,
                      ACTION_RECALL_DISPOSITIONS, this);
  pcKeyMgr->SetNotify(KEYGROUP_TARGETING, ACTION_CYCLE_FOCUS_FORWARD, this);
  pcKeyMgr->SetNotify(KEYGROUP_TARGETING, ACTION_CYCLE_FOCUS_REVERSE, this);
  pcKeyMgr->SetNotify(KEYGROUP_TARGETING, ACTION_CYCLE_FRIENDLY_FORWARD, this);
  pcKeyMgr->SetNotify(KEYGROUP_TARGETING, ACTION_CYCLE_FRIENDLY_REVERSE, this);
  pcKeyMgr->SetNotify(KEYGROUP_TARGETING, ACTION_CYCLE_ALLIED_FORWARD, this);
  pcKeyMgr->SetNotify(KEYGROUP_TARGETING, ACTION_CYCLE_ALLIED_REVERSE, this);
  pcKeyMgr->SetNotify(KEYGROUP_TARGETING, ACTION_CYCLE_ALL_FORWARD, this);
  pcKeyMgr->SetNotify(KEYGROUP_TARGETING, ACTION_CYCLE_ALL_REVERSE, this);
  pcKeyMgr->SetNotify(KEYGROUP_TARGETING, ACTION_CYCLE_UNFRIENDLY_FORWARD,
                      this);
  pcKeyMgr->SetNotify(KEYGROUP_TARGETING, ACTION_CYCLE_UNFRIENDLY_REVERSE,
                      this);
  pcKeyMgr->SetNotify(KEYGROUP_TARGETING, ACTION_CYCLE_NEUTRAL_FORWARD, this);
  pcKeyMgr->SetNotify(KEYGROUP_TARGETING, ACTION_CYCLE_NEUTRAL_REVERSE, this);
  pcKeyMgr->SetNotify(KEYGROUP_TARGETING, ACTION_CYCLE_HOSTILE_FORWARD, this);
  pcKeyMgr->SetNotify(KEYGROUP_TARGETING, ACTION_CYCLE_HOSTILE_REVERSE, this);
  pcKeyMgr->SetNotify(KEYGROUP_TARGETING, ACTION_SET_TARGET_TO_HOSTILE, this);
  pcKeyMgr->SetNotify(KEYGROUP_TARGETING, ACTION_SET_TARGET_TO_FRIENDLY, this);
  pcKeyMgr->SetNotify(KEYGROUP_TARGETING, ACTION_SET_TARGET_TO_UNFRIENDLY,
                      this);
  pcKeyMgr->SetNotify(KEYGROUP_TARGETING, ACTION_SET_TARGET_TO_ALLIED, this);
  pcKeyMgr->SetNotify(KEYGROUP_TARGETING, ACTION_SET_TARGET_TO_NEUTRAL, this);
  pcKeyMgr->SetNotify(KEYGROUP_TARGETING, ACTION_TARGET_SET_1, this);
  pcKeyMgr->SetNotify(KEYGROUP_TARGETING, ACTION_TARGET_SET_2, this);
  pcKeyMgr->SetNotify(KEYGROUP_TARGETING, ACTION_TARGET_SET_3, this);
  pcKeyMgr->SetNotify(KEYGROUP_TARGETING, ACTION_TARGET_SET_4, this);
  pcKeyMgr->SetNotify(KEYGROUP_TARGETING, ACTION_SAVE_TARGET_0, this);
  pcKeyMgr->SetNotify(KEYGROUP_TARGETING, ACTION_SAVE_TARGET_1, this);
  pcKeyMgr->SetNotify(KEYGROUP_TARGETING, ACTION_SAVE_TARGET_2, this);
  pcKeyMgr->SetNotify(KEYGROUP_TARGETING, ACTION_SAVE_TARGET_3, this);
  pcKeyMgr->SetNotify(KEYGROUP_TARGETING, ACTION_SAVE_TARGET_4, this);
  pcKeyMgr->SetNotify(KEYGROUP_TARGETING, ACTION_SAVE_TARGET_5, this);
  pcKeyMgr->SetNotify(KEYGROUP_TARGETING, ACTION_SAVE_TARGET_6, this);
  pcKeyMgr->SetNotify(KEYGROUP_TARGETING, ACTION_SAVE_TARGET_7, this);
  pcKeyMgr->SetNotify(KEYGROUP_TARGETING, ACTION_SAVE_TARGET_8, this);
  pcKeyMgr->SetNotify(KEYGROUP_TARGETING, ACTION_SAVE_TARGET_9, this);
  pcKeyMgr->SetNotify(KEYGROUP_TARGETING, ACTION_RECALL_TARGET_0, this);
  pcKeyMgr->SetNotify(KEYGROUP_TARGETING, ACTION_RECALL_TARGET_1, this);
  pcKeyMgr->SetNotify(KEYGROUP_TARGETING, ACTION_RECALL_TARGET_2, this);
  pcKeyMgr->SetNotify(KEYGROUP_TARGETING, ACTION_RECALL_TARGET_3, this);
  pcKeyMgr->SetNotify(KEYGROUP_TARGETING, ACTION_RECALL_TARGET_4, this);
  pcKeyMgr->SetNotify(KEYGROUP_TARGETING, ACTION_RECALL_TARGET_5, this);
  pcKeyMgr->SetNotify(KEYGROUP_TARGETING, ACTION_RECALL_TARGET_6, this);
  pcKeyMgr->SetNotify(KEYGROUP_TARGETING, ACTION_RECALL_TARGET_7, this);
  pcKeyMgr->SetNotify(KEYGROUP_TARGETING, ACTION_RECALL_TARGET_8, this);
  pcKeyMgr->SetNotify(KEYGROUP_TARGETING, ACTION_RECALL_TARGET_9, this);
  pcKeyMgr->SetNotify(KEYGROUP_MOVEMENT, ACTION_JOYSTICK_SKEW, this);
}

// Ends what a held key does; from 2.9.2 on it also launches the torpedo, or
// gives up if it is not armed or the target too far or out of view.
// FUNCTION: AOA_2_8_0 0x444A00
// ?OnKeyUp@CInputProc@@UAEXPAVCKeyInfo@@@Z
void CInputProc::OnKeyUp(CKeyInfo* pcKey) {
  if (m_bMenuShown) return;
  SShipState* psState = g_pcWorld->m_psFlight;
  bool bChase = g_pcWorld->GetSelf()->m_bChaseTarget;
  if (!psState) psState = g_pcWorld->GetSelf()->GetState();
  switch (pcKey->GetAction()) {
#if AOA_VERSION >= AOA_2_9_2
    case ACTION_FIRE_MISSILE:
      if (g_pcWorld->GetSelf()->m_pcSceneObj &&
          g_pcWorld->GetSelf()->m_pcSceneObj->GetArmTime() >= 0) {
        CGameShip* pcTgt = g_pcWorld->m_pcTargets->GetFocusShip();
        if (pcTgt && pcTgt->m_pcGfxObj && !pcTgt->m_pcGfxObj->m_bInView)
          ShowSceneMessage(g_pcLocale->GetText(LTEXT_TARGET_NOT_VISIBLE));
        if (pcTgt && pcTgt->m_pcGfxObj && pcTgt->m_pcGfxObj->m_bInView &&
            pcTgt->m_pcGfxObj->GetTimeToMeet() <=
                g_pcWorld->GetTorpedoRangeTime() &&
            g_pcWorld->GetSelf()->m_pcSceneObj->GetArmTime() <=
                TORPEDO_ARMED_TIME) {
          ShowSceneMessage(g_pcLocale->GetText(LTEXT_TORPEDO_AWAY));
          g_pcSound->Play(ceSoundTORPEDO_FIRE, SOUND_ONCE);
          g_pcWorld->LaunchTorpedo(
              g_pcWorld->GetSelf()->m_pcSceneObj->GetTorpedoMount());
          g_pcWorld->GetSelf()->m_pcSceneObj->m_bArming = false;
        } else {
          ShowSceneMessage(g_pcLocale->GetText(LTEXT_TORPEDO_ABORTED));
          g_pcWorld->GetSelf()->m_pcSceneObj->m_iArmTime = -1;
        }
        CGameShip* pcSelf = g_pcWorld->GetSelf();
        pcSelf->m_dwNextRangeText = 0u;
        pcSelf->m_iArmText = TORPEDO_ARM_SECONDS;
      }
      break;
#endif
    case ACTION_MATCH_TARGET_SPEED:
      psState->m_dwControls &= ~CONTROL_MATCH_SPEED;
      break;
    case ACTION_VECTOR_BRAKE:
      psState->m_dwControls &= ~CONTROL_BRAKE;
      psState->m_vTargetVelocity.x = psState->m_vVelocity.x;
      psState->m_vTargetVelocity.y = psState->m_vVelocity.y;
      psState->m_vTargetVelocity.z = psState->m_vVelocity.z;
      break;
    case ACTION_FIRE:
      g_pcWorld->SetSelfGunState(CURRENT_GUN_GROUP, false);
      break;
    case ACTION_JOYSTICK_SKEW:
      g_iJoyMode = JOYMODE_TURN;
      psState->m_dwControls &= ~CONTROL_MOVE_ASIDE;
      break;
    case ACTION_PITCH_UP:
      psState->m_fTargetPitch = 0;
      psState->m_dwControls &= ~CONTROL_PITCH;
      if (bChase) g_pcScene->m_pcChaseView->TurnPitch(0, 0);
      break;
    case ACTION_PITCH_DOWN:
      psState->m_fTargetPitch = 0;
      psState->m_dwControls &= ~CONTROL_PITCH;
      if (bChase) g_pcScene->m_pcChaseView->TurnPitch(0, 0);
      break;
    case ACTION_YAW_LEFT:
      psState->m_fTargetYaw = 0;
      psState->m_dwControls &= ~CONTROL_YAW;
      if (bChase) g_pcScene->m_pcChaseView->TurnYaw(0, 0);
      break;
    case ACTION_YAW_RIGHT:
      psState->m_fTargetYaw = 0;
      psState->m_dwControls &= ~CONTROL_YAW;
      if (bChase) g_pcScene->m_pcChaseView->TurnYaw(0, 0);
      break;
    case ACTION_ROLL_RIGHT:
      psState->m_fTargetRoll = 0;
      psState->m_dwControls &= ~CONTROL_ROLL;
      if (bChase) g_pcScene->m_pcChaseView->TurnRoll(0, 0);
      break;
    case ACTION_ROLL_LEFT:
      psState->m_fTargetRoll = 0;
      psState->m_dwControls &= ~CONTROL_ROLL;
      if (bChase) g_pcScene->m_pcChaseView->TurnRoll(0, 0);
      break;
    case ACTION_SKEW_UP:
      psState->m_dwControls &= ~CONTROL_UP;
      break;
    case ACTION_SKEW_DOWN:
      psState->m_dwControls &= ~CONTROL_DOWN;
      break;
    case ACTION_SKEW_LEFT:
      psState->m_dwControls &= ~CONTROL_LEFT;
      break;
    case ACTION_SKEW_RIGHT:
      psState->m_dwControls &= ~CONTROL_RIGHT;
      break;
    case ACTION_THRUST_FORWARD:
      psState->m_dwControls &= ~CONTROL_FORWARD;
      if (bChase) g_pcScene->m_pcChaseView->m_fDistSpeed = 0;
      break;
    case ACTION_THRUST_REVERSE:
      psState->m_dwControls &= ~CONTROL_BACK;
      if (bChase) g_pcScene->m_pcChaseView->m_fDistSpeed = 0;
      break;
  }
}

// Carries out the action of a key, some only once for each press, the others as
// long as it is held.
// FUNCTION: AOA_2_8_0 0x444D40
// ?OnKeyDown@CInputProc@@UAEXPAVCKeyInfo@@@Z
void CInputProc::OnKeyDown(CKeyInfo* pcKey) {
  if (m_bMenuShown) return;
  bool bTurned = false;  // by hand, which ends the autopilot
  int iSlot = 0;
  BYTE ucContext = 0u;
  SShipState* psState = g_pcWorld->m_psFlight;
  bool bChase = g_pcWorld->GetSelf()->m_bChaseTarget;
  if (!psState) psState = g_pcWorld->GetSelf()->GetState();
  // once for each press
  if (pcKey->m_sData.iHeldTime == 0) {
    switch (pcKey->GetAction()) {
      case ACTION_MAX_SPEED_TOGGLE:
        if (!g_pcScene->IsPilotOn()) {
          if (psState->m_dwControls & CONTROL_LOCK_THROTTLE) {
            g_pcWorld->m_dwLockedThrottle = MAX_THROTTLE;
            psState->m_sLimits.m_usMaxSpeed =
                (unsigned short)g_pcWorld->UnlockThrottle();
            psState->m_dwControls &= ~CONTROL_LOCK_THROTTLE;
          } else {
            g_pcWorld->m_dwSavedThrottle = psState->m_sLimits.m_usMaxSpeed;
            psState->m_sLimits.m_usMaxSpeed =
                (unsigned short)g_pcWorld->LockThrottle();
            psState->m_dwControls |= CONTROL_LOCK_THROTTLE;
          }
        }
        break;
      case ACTION_FIRE_MISSILE:
#if AOA_VERSION >= AOA_2_9_2
        if (g_pcWorld->GetSelf()->m_pcSceneObj &&
            g_pcWorld->GetSelf()->m_pcSceneObj->GetTorpedoMount() >= 0) {
          CGameShip* pcTgt = g_pcWorld->m_pcTargets->GetFocusShip();
          if (pcTgt && pcTgt->m_pcGfxObj && !pcTgt->m_pcGfxObj->m_bInView)
            ShowSceneMessage(g_pcLocale->GetText(LTEXT_TORPEDO_NOT_VISIBLE));
          else {
            ShowSceneMessage(g_pcLocale->GetText(LTEXT_TORPEDO_STARTING));
            g_pcWorld->GetSelf()->m_pcSceneObj->m_iArmTime = TORPEDO_ARM_TIME;
          }
          break;
        }
#endif
        g_pcWorld->LaunchActiveMissiles(g_pcWorld->GetSelf());
        break;
      case ACTION_RECALL_DISPOSITIONS:
        RecallDispositions();
        break;
      case ACTION_TARGET_NEAREST:
        g_pcWorld->m_pcTargets->TargetNearest(DISP_NONE);
        break;
      case ACTION_TARGET_NEAREST_HOSTILE:
        g_pcWorld->m_pcTargets->TargetNearest(DISP_HOSTILE);
        break;
      case ACTION_TARGET_WINGMANS_TARGET_NEXT:
        g_pcComm->AskWingmanTarget(
            0u,
            g_pcWorld->m_pcTargets
                ->m_pdwWindowTarget[(BYTE)g_pcWorld->m_pcTargets->m_cWindow],
            1);
        break;
      case ACTION_TARGET_WINGMANS_TARGET_PREV:
        g_pcComm->AskWingmanTarget(
            0u,
            g_pcWorld->m_pcTargets
                ->m_pdwWindowTarget[(BYTE)g_pcWorld->m_pcTargets->m_cWindow],
            -1);
        break;
      case ACTION_SEQUENTIAL_FIRE_TOGGLE:
        g_pcWorld->GetSelf()->ToggleSequentialFire();
        break;
      case ACTION_SET_TARGET_TO_HOSTILE:
        g_pcWorld->m_pcTargets->MakeTarget(DISP_HOSTILE, TARGETWINDOW_CURRENT);
        StoreFocusDisp(DISP_HOSTILE);
        break;
      case ACTION_SET_TARGET_TO_FRIENDLY:
        g_pcWorld->m_pcTargets->MakeTarget(DISP_FRIENDLY, TARGETWINDOW_CURRENT);
        StoreFocusDisp(DISP_FRIENDLY);
        break;
      case ACTION_SET_TARGET_TO_UNFRIENDLY:
        g_pcWorld->m_pcTargets->MakeTarget(DISP_UNFRIENDLY,
                                           TARGETWINDOW_CURRENT);
        StoreFocusDisp(DISP_UNFRIENDLY);
        break;
      case ACTION_SET_TARGET_TO_ALLIED:
        g_pcWorld->m_pcTargets->MakeTarget(DISP_ALLIED, TARGETWINDOW_CURRENT);
        StoreFocusDisp(DISP_ALLIED);
        break;
      case ACTION_SET_TARGET_TO_NEUTRAL:
        g_pcWorld->m_pcTargets->MakeTarget(DISP_NEUTRAL, TARGETWINDOW_CURRENT);
        StoreFocusDisp(DISP_NEUTRAL);
        break;
      case ACTION_TARGET_SET_4:
        ucContext++;
      case ACTION_TARGET_SET_3:
        ucContext++;
      case ACTION_TARGET_SET_2:
        ucContext++;
      case ACTION_TARGET_SET_1:
        g_pcWorld->m_pcTargets->SetContext(ucContext);
        break;
      case ACTION_SAVE_TARGET_9:
        iSlot++;
      case ACTION_SAVE_TARGET_8:
        iSlot++;
      case ACTION_SAVE_TARGET_7:
        iSlot++;
      case ACTION_SAVE_TARGET_6:
        iSlot++;
      case ACTION_SAVE_TARGET_5:
        iSlot++;
      case ACTION_SAVE_TARGET_4:
        iSlot++;
      case ACTION_SAVE_TARGET_3:
        iSlot++;
      case ACTION_SAVE_TARGET_2:
        iSlot++;
      case ACTION_SAVE_TARGET_1:
        iSlot++;
      case ACTION_SAVE_TARGET_0:
        g_pcWorld->m_pcTargets->SetSlotTarget(iSlot, TARGETWINDOW_CURRENT);
        break;
      case ACTION_RECALL_TARGET_9:
        iSlot++;
      case ACTION_RECALL_TARGET_8:
        iSlot++;
      case ACTION_RECALL_TARGET_7:
        iSlot++;
      case ACTION_RECALL_TARGET_6:
        iSlot++;
      case ACTION_RECALL_TARGET_5:
        iSlot++;
      case ACTION_RECALL_TARGET_4:
        iSlot++;
      case ACTION_RECALL_TARGET_3:
        iSlot++;
      case ACTION_RECALL_TARGET_2:
        iSlot++;
      case ACTION_RECALL_TARGET_1:
        iSlot++;
      case ACTION_RECALL_TARGET_0:
        g_pcWorld->m_pcTargets->RecallSlotTarget(iSlot, TARGETWINDOW_CURRENT);
        break;
      case ACTION_JOYSTICK_SKEW:
        g_iJoyMode = JOYMODE_SKEW;
        break;
      case ACTION_VECTOR_LOCK_TOGGLE:
        psState->m_dwControls ^= CONTROL_HOLD;
        if (psState->m_dwControls & CONTROL_HOLD) {
          // forward or backward along the nose
          CVector vVel(psState->m_vVelocity.x, psState->m_vVelocity.y,
                       psState->m_vVelocity.z);
          CVector vDir(psState->m_vDir.x, psState->m_vDir.y, psState->m_vDir.z);
          psState->m_dwDirection =
              vVel.x * vDir.x + vVel.y * vDir.y + vVel.z * vDir.z >= 0.0f ? 1u
                                                                          : -1;
        }
        break;
      case ACTION_IMMEDIATE_VECTOR_STOP:
        if (!g_pcWorld->GetSelf()->IsOnline() ||
            (g_pcWorld->GetSelf()->GetPlayer() &&
             g_pcWorld->GetSelf()->GetPlayer()->m_dwAccess > ACCESS_REF)) {
          psState->m_vVelocity.x = 0;
          psState->m_vVelocity.y = 0;
          psState->m_vVelocity.z = 0;
          psState->m_vTurnRate.x = 0;
          psState->m_vTurnRate.y = 0;
          psState->m_vTurnRate.z = 0;
          psState->m_fTargetYaw = 0;
          psState->m_fTargetPitch = 0;
          psState->m_fTargetRoll = 0;
          psState->m_vTargetVelocity.x = 0;
          psState->m_vTargetVelocity.y = 0;
          psState->m_vTargetVelocity.z = 0;
          psState->m_vTurnAccel.x = 0;
          psState->m_vTurnAccel.y = 0;
          psState->m_vTurnAccel.z = 0;
          psState->m_fSpeed = 0;
        }
        break;
    }
  }
  // as long as the key is held
  switch (pcKey->GetAction()) {
    case ACTION_MAX_SPEED_INCREASE:
      if (psState->m_sLimits.m_usMaxSpeed < MAX_THROTTLE)
        psState->m_sLimits.m_usMaxSpeed += SPEED_STEP;
      break;
    case ACTION_MAX_SPEED_DECREASE:
      if (psState->m_sLimits.m_usMaxSpeed > SPEED_STEP)
        psState->m_sLimits.m_usMaxSpeed -= SPEED_STEP;
      break;
    case ACTION_MATCH_TARGET_SPEED:
      psState->m_dwControls |= CONTROL_MATCH_SPEED;
      break;
    case ACTION_VECTOR_BRAKE:
      if (g_pcWorld->GetSelf()->m_bInSafeZone &&
          psState->m_fSpeed < INSTANT_BRAKE_SPEED) {
        psState->SetVelocity(0, 0, 0);
        break;
      }
      if (g_pcWorld->GetSelf()->m_bInSafeZone)
        ShowSceneMessage(
            LOCAL_TEXT(LTEXT_TOO_FAST_TO_BRAKE,
                       "You are too fast to brake instantly (>500)"));
      psState->m_dwControls |= CONTROL_BRAKE;
      break;
    case ACTION_FIRE:
      if (!g_pcScene->SetPilotTarget(0))
        g_pcWorld->SetSelfGunState(CURRENT_GUN_GROUP, true);
      break;
    case ACTION_CYCLE_FOCUS_FORWARD:
      g_pcWorld->m_pcTargets->StepWindow(true);
      break;
    case ACTION_CYCLE_FOCUS_REVERSE:
      g_pcWorld->m_pcTargets->StepWindow(false);
      break;
    case ACTION_CYCLE_ALL_FORWARD:
      g_pcWorld->m_pcTargets->StepTarget(true, DISP_NONE, TARGETWINDOW_CURRENT);
      break;
    case ACTION_CYCLE_ALL_REVERSE:
      g_pcWorld->m_pcTargets->StepTarget(false, DISP_NONE,
                                         TARGETWINDOW_CURRENT);
      break;
    case ACTION_CYCLE_FRIENDLY_FORWARD:
      g_pcWorld->m_pcTargets->StepTarget(true, DISP_FRIENDLY,
                                         TARGETWINDOW_CURRENT);
      break;
    case ACTION_CYCLE_FRIENDLY_REVERSE:
      g_pcWorld->m_pcTargets->StepTarget(false, DISP_FRIENDLY,
                                         TARGETWINDOW_CURRENT);
      break;
    case ACTION_CYCLE_ALLIED_FORWARD:
      g_pcWorld->m_pcTargets->StepTarget(true, DISP_ALLIED,
                                         TARGETWINDOW_CURRENT);
      break;
    case ACTION_CYCLE_ALLIED_REVERSE:
      g_pcWorld->m_pcTargets->StepTarget(false, DISP_ALLIED,
                                         TARGETWINDOW_CURRENT);
      break;
    case ACTION_CYCLE_UNFRIENDLY_FORWARD:
      g_pcWorld->m_pcTargets->StepTarget(true, DISP_UNFRIENDLY,
                                         TARGETWINDOW_CURRENT);
      break;
    case ACTION_CYCLE_UNFRIENDLY_REVERSE:
      g_pcWorld->m_pcTargets->StepTarget(false, DISP_UNFRIENDLY,
                                         TARGETWINDOW_CURRENT);
      break;
    case ACTION_CYCLE_NEUTRAL_FORWARD:
      g_pcWorld->m_pcTargets->StepTarget(true, DISP_NEUTRAL,
                                         TARGETWINDOW_CURRENT);
      break;
    case ACTION_CYCLE_NEUTRAL_REVERSE:
      g_pcWorld->m_pcTargets->StepTarget(false, DISP_NEUTRAL,
                                         TARGETWINDOW_CURRENT);
      break;
    case ACTION_CYCLE_HOSTILE_FORWARD:
      g_pcWorld->m_pcTargets->StepTarget(true, DISP_HOSTILE,
                                         TARGETWINDOW_CURRENT);
      break;
    case ACTION_CYCLE_HOSTILE_REVERSE:
      g_pcWorld->m_pcTargets->StepTarget(false, DISP_HOSTILE,
                                         TARGETWINDOW_CURRENT);
      break;
    case ACTION_PITCH_UP:
      psState->m_dwControls |= CONTROL_PITCH;
      psState->m_fTargetPitch = -(float)psState->m_sLimits.m_usMaxPitchRate;
      if (g_cLoginInfo.IsInvertY())
        psState->m_fTargetPitch = -psState->m_fTargetPitch;
      if (bChase) g_pcScene->m_pcChaseView->TurnPitch(CHASE_TURN_SPEED, 0);
      bTurned = true;
      break;
    case ACTION_PITCH_DOWN:
      psState->m_dwControls |= CONTROL_PITCH;
      psState->m_fTargetPitch = psState->m_sLimits.m_usMaxPitchRate;
      if (g_cLoginInfo.IsInvertY())
        psState->m_fTargetPitch = -psState->m_fTargetPitch;
      if (bChase) g_pcScene->m_pcChaseView->TurnPitch(-CHASE_TURN_SPEED, 0);
      bTurned = true;
      break;
    case ACTION_YAW_LEFT:
      psState->m_dwControls |= CONTROL_YAW;
      psState->m_fTargetYaw = -(float)psState->m_sLimits.m_usMaxYawRate;
      if (bChase) g_pcScene->m_pcChaseView->TurnYaw(CHASE_TURN_SPEED, 0);
      bTurned = true;
      break;
    case ACTION_YAW_RIGHT:
      psState->m_dwControls |= CONTROL_YAW;
      psState->m_fTargetYaw = psState->m_sLimits.m_usMaxYawRate;
      if (bChase) g_pcScene->m_pcChaseView->TurnYaw(-CHASE_TURN_SPEED, 0);
      bTurned = true;
      break;
    case ACTION_ROLL_LEFT:
      psState->m_dwControls |= CONTROL_ROLL;
      psState->m_fTargetRoll = -(float)psState->m_sLimits.m_usMaxRollRate;
      if (bChase) g_pcScene->m_pcChaseView->TurnRoll(-CHASE_TURN_SPEED, 0);
      break;
    case ACTION_ROLL_RIGHT:
      psState->m_dwControls |= CONTROL_ROLL;
      psState->m_fTargetRoll = psState->m_sLimits.m_usMaxRollRate;
      if (bChase) g_pcScene->m_pcChaseView->TurnRoll(CHASE_TURN_SPEED, 0);
      break;
    case ACTION_THRUST_FORWARD:
      psState->m_dwControls |= CONTROL_FORWARD;
      if (bChase) g_pcScene->m_pcChaseView->m_fDistSpeed = -CHASE_DIST_SPEED;
      break;
    case ACTION_THRUST_REVERSE:
      psState->m_dwControls |= CONTROL_BACK;
      if (bChase) g_pcScene->m_pcChaseView->m_fDistSpeed = CHASE_DIST_SPEED;
      break;
    case ACTION_SKEW_UP:
      psState->m_dwControls |= CONTROL_UP;
      break;
    case ACTION_SKEW_DOWN:
      psState->m_dwControls |= CONTROL_DOWN;
      break;
    case ACTION_SKEW_LEFT:
      psState->m_dwControls |= CONTROL_LEFT;
      break;
    case ACTION_SKEW_RIGHT:
      psState->m_dwControls |= CONTROL_RIGHT;
      break;
  }
  if (bTurned && g_pcScene->IsPilotOn()) g_pcScene->SetPilotTarget(0);
}
