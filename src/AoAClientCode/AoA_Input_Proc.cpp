#line 2 "D:\\dv\\aoa\\src\\AoAClientCode\\AoA_Input_Proc.cpp"
// D:\dv\aoa\src\AoAClientCode\AoA_Input_Proc.cpp: the flight controls.
#include "Str.hpp"
#include "WinTypes.hpp"
#include "AoAScene.h"
#include "AoAGame.h"
#include "ClientComm.h"
#include "AoAAssert.hpp"
#include "KeyMgr.hpp"
#include "PlayerLoginInfo.hpp"
#include "ChaseView.hpp"
#include "AoA_Input_Proc.hpp"

// not in the headers of VC6
#define VK_OEM_PLUS     0xbb
#define VK_OEM_MINUS    0xbd

// The modifier bits of a key (CKeyMgr::m_byModifiers).
#define KEYMOD_LCTRL    0x02
#define KEYMOD_CTRL     0x06
#define KEYMOD_SHIFT    0x10
#define KEYMOD_EXTENDED 0x40

// The flight actions, named after their descriptions.
enum
{
    ACTION_FIRE                        = 0x01,
    ACTION_FIRE_MISSILE                = 0x02,
    ACTION_SEQUENTIAL_FIRE_TOGGLE      = 0x03,
    ACTION_PITCH_UP                    = 0x04,
    ACTION_PITCH_DOWN                  = 0x05,
    ACTION_YAW_LEFT                    = 0x06,
    ACTION_YAW_RIGHT                   = 0x07,
    ACTION_ROLL_LEFT                   = 0x08,
    ACTION_ROLL_RIGHT                  = 0x09,
    ACTION_VECTOR_LOCK_TOGGLE          = 0x0a,
    ACTION_THRUST_FORWARD              = 0x0b,
    ACTION_THRUST_REVERSE              = 0x0c,
    ACTION_IMMEDIATE_VECTOR_STOP       = 0x0d,
    ACTION_VECTOR_BRAKE                = 0x0e,
    ACTION_MATCH_TARGET_SPEED          = 0x0f,
    ACTION_SKEW_UP                     = 0x10,
    ACTION_SKEW_DOWN                   = 0x11,
    ACTION_SKEW_LEFT                   = 0x12,
    ACTION_SKEW_RIGHT                  = 0x13,
    ACTION_MAX_SPEED_INCREASE          = 0x14,
    ACTION_MAX_SPEED_DECREASE          = 0x15,
    ACTION_TARGET_NEAREST              = 0x1a,
    ACTION_CYCLE_FOCUS_FORWARD         = 0x1b,
    ACTION_CYCLE_FOCUS_REVERSE         = 0x1c,
    ACTION_CYCLE_FRIENDLY_FORWARD      = 0x1d,
    ACTION_CYCLE_FRIENDLY_REVERSE      = 0x1e,
    ACTION_CYCLE_ALLIED_FORWARD        = 0x1f,
    ACTION_CYCLE_ALLIED_REVERSE        = 0x20,
    ACTION_CYCLE_ALL_FORWARD           = 0x21,
    ACTION_CYCLE_ALL_REVERSE           = 0x22,
    ACTION_CYCLE_UNFRIENDLY_FORWARD    = 0x23,
    ACTION_CYCLE_UNFRIENDLY_REVERSE    = 0x24,
    ACTION_CYCLE_NEUTRAL_FORWARD       = 0x25,
    ACTION_CYCLE_NEUTRAL_REVERSE       = 0x26,
    ACTION_CYCLE_HOSTILE_FORWARD       = 0x27,
    ACTION_CYCLE_HOSTILE_REVERSE       = 0x28,
    ACTION_SET_TARGET_TO_HOSTILE       = 0x29,
    ACTION_SET_TARGET_TO_FRIENDLY      = 0x2a,
    ACTION_SET_TARGET_TO_UNFRIENDLY    = 0x2b,
    ACTION_SET_TARGET_TO_ALLIED        = 0x2c,
    ACTION_SET_TARGET_TO_NEUTRAL       = 0x2d,
    ACTION_TARGET_SET_1                = 0x2e,
    ACTION_TARGET_SET_2                = 0x2f,
    ACTION_TARGET_SET_3                = 0x30,
    ACTION_TARGET_SET_4                = 0x31,
    ACTION_SAVE_TARGET_0               = 0x32,
    ACTION_RECALL_TARGET_0             = 0x33,
    ACTION_SAVE_TARGET_1               = 0x34,
    ACTION_RECALL_TARGET_1             = 0x35,
    ACTION_SAVE_TARGET_2               = 0x36,
    ACTION_RECALL_TARGET_2             = 0x37,
    ACTION_SAVE_TARGET_3               = 0x38,
    ACTION_RECALL_TARGET_3             = 0x39,
    ACTION_SAVE_TARGET_4               = 0x3a,
    ACTION_RECALL_TARGET_4             = 0x3b,
    ACTION_SAVE_TARGET_5               = 0x3c,
    ACTION_RECALL_TARGET_5             = 0x3d,
    ACTION_SAVE_TARGET_6               = 0x3e,
    ACTION_RECALL_TARGET_6             = 0x3f,
    ACTION_SAVE_TARGET_7               = 0x40,
    ACTION_RECALL_TARGET_7             = 0x41,
    ACTION_SAVE_TARGET_8               = 0x42,
    ACTION_RECALL_TARGET_8             = 0x43,
    ACTION_SAVE_TARGET_9               = 0x44,
    ACTION_RECALL_TARGET_9             = 0x45,
    ACTION_JOYSTICK_SKEW               = 0x49,
    ACTION_MAX_SPEED_TOGGLE            = 0x7f,
    ACTION_TARGET_NEAREST_HOSTILE      = 0xa1,
    ACTION_TARGET_WINGMANS_TARGET_NEXT = 0xa2,
    ACTION_TARGET_WINGMANS_TARGET_PREV = 0xa3,
    ACTION_RECALL_DISPOSITIONS         = 0xa5,
};

// GLOBAL: AOA_2_8_0 0x5e2f78
int g_iJoyMode;                      // 0 the stick turns the ship, 1 it skews

// Gives the self ships the target window slots stored for their players.
// FUNCTION: AOA_2_8_0 0x443f90
// ?RecallDispositions@@YAXXZ
void RecallDispositions()
{
    if (g_pcWorld->m_bUnkddb00)
        return;
    for (unsigned int i = 0; i < g_pcWorld->m_ucGameType; i++)
    {
        CGameSelf* pcSelf = &g_pcWorld->m_acSelf[i];
        if (pcSelf->GetPlayer())
        {
            int iUnk1b4 = g_cLoginInfo.GetPlayerUnk08(pcSelf->GetPlayer()->m_dwId);
            int iState = g_cLoginInfo.GetPlayerState(pcSelf->GetPlayer()->m_dwId);
            if (iUnk1b4)
                pcSelf->m_iUnk1b4 = iUnk1b4;
            if (iState)
            {
                int iSlot;
                switch (iState)
                {
                case 1:  iSlot = 0; break;
                case 2:  iSlot = 1; break;
                case 3:  iSlot = 2; break;
                case 4:  iSlot = 3; break;
                case 5:  iSlot = 4; break;
                default: iSlot = 5; break;
                }
                pcSelf->SetWindowSlot(iSlot);
            }
        }
    }
}

// FUNCTION: AOA_2_8_0 0x444080
// ??0CInputProc@@QAE@XZ
CInputProc::CInputProc()
{
    m_iUnk04 = -1;
    m_bMenuShown = false;
}

// FUNCTION: AOA_2_8_0 0x4440a0
// ?AddKeys@CInputProc@@QAEXPAVCKeyMgr@@@Z
void CInputProc::AddKeys(CKeyMgr* pcKeyMgr)
{
#line 83
    AOA_ASSERT(pcKeyMgr);
    pcKeyMgr->AddCharKey(ACTION_FIRE, "Fire primary weapons", VK_SPACE, 0);
    pcKeyMgr->AddButtonKey(ACTION_FIRE, "Fire primary weapons", 0x1, 0, 0);
    pcKeyMgr->AddCharKey(ACTION_FIRE_MISSILE, "Fire Missle", 'M', 0);
    pcKeyMgr->AddButtonKey(ACTION_FIRE_MISSILE, "Fire Missle", 0x2, 0, 0);
    pcKeyMgr->AddCharKey(ACTION_SEQUENTIAL_FIRE_TOGGLE, "Sequential fire toggle", 'Z', 0);
    pcKeyMgr->AddButtonKey(ACTION_SEQUENTIAL_FIRE_TOGGLE, "Sequential fire toggle", 0x8, 0, 0);
    pcKeyMgr->AddCharKey(ACTION_RECALL_DISPOSITIONS, "Recall stored disposition and player icon assignments", 'P', KEYMOD_CTRL);
    pcKeyMgr->AddCharKey(ACTION_PITCH_UP, "Pitch Up", VK_UP, KEYMOD_EXTENDED);
    pcKeyMgr->AddCharKey(ACTION_PITCH_DOWN, "Pitch Down", VK_DOWN, KEYMOD_EXTENDED);
    pcKeyMgr->AddCharKey(ACTION_YAW_LEFT, "Yaw Left", VK_LEFT, KEYMOD_EXTENDED);
    pcKeyMgr->AddCharKey(ACTION_YAW_RIGHT, "Yaw Right", VK_RIGHT, KEYMOD_EXTENDED);
    pcKeyMgr->AddCharKey(ACTION_ROLL_LEFT, "Roll Left", 'Q', 0);
    pcKeyMgr->AddCharKey(ACTION_ROLL_RIGHT, "Roll Right", 'E', 0);
    pcKeyMgr->AddCharKey(ACTION_VECTOR_LOCK_TOGGLE, "Vector lock toggle", 'W', KEYMOD_LCTRL);
    pcKeyMgr->AddCharKey(ACTION_THRUST_FORWARD, "Thrust forward", 'W', 0);
    pcKeyMgr->AddButtonKey(ACTION_THRUST_FORWARD, "Thrust forward", 0x20, 0, 0);
    pcKeyMgr->AddCharKey(ACTION_THRUST_REVERSE, "Thrust reverse", 'S', 0);
    pcKeyMgr->AddButtonKey(ACTION_THRUST_REVERSE, "Thrust reverse", 0x10, 0, 0);
    pcKeyMgr->AddCharKey(ACTION_IMMEDIATE_VECTOR_STOP, "Immediate vector stop", 'X', KEYMOD_SHIFT);
    pcKeyMgr->AddCharKey(ACTION_VECTOR_BRAKE, "Vector brake", 'X', 0);
    pcKeyMgr->AddButtonKey(ACTION_VECTOR_BRAKE, "Vector brake", 0x80, 0, 0);
    pcKeyMgr->AddCharKey(ACTION_MATCH_TARGET_SPEED, "Match target speed", VK_NUMPAD0, 0);
    pcKeyMgr->AddCharKey(ACTION_SKEW_UP, "Skew Up", 'R', 0);
    pcKeyMgr->AddCharKey(ACTION_SKEW_DOWN, "Skew Down", 'V', 0);
    pcKeyMgr->AddCharKey(ACTION_SKEW_LEFT, "Skew Left", 'A', 0);
    pcKeyMgr->AddCharKey(ACTION_SKEW_RIGHT, "Skew Right", 'D', 0);
    pcKeyMgr->AddCharKey(ACTION_MAX_SPEED_INCREASE, "Max speed increase", VK_OEM_PLUS, 0);
    pcKeyMgr->AddCharKey(ACTION_MAX_SPEED_DECREASE, "Max speed decrease", VK_OEM_MINUS, 0);
    pcKeyMgr->AddCharKey(ACTION_MAX_SPEED_TOGGLE, "Max speed Toggle", VK_TAB, 0);
    pcKeyMgr->AddButtonKey(ACTION_MAX_SPEED_TOGGLE, "Max speed Toggle", 0x200, 0, 0);
    pcKeyMgr->AddCharKey(ACTION_TARGET_NEAREST, "Target nearest", 'G', 0);
    pcKeyMgr->AddCharKey(ACTION_TARGET_NEAREST_HOSTILE, "Target nearest Hostile", 'J', 0);
    pcKeyMgr->AddCharKey(ACTION_TARGET_WINGMANS_TARGET_NEXT, "Target wingmans target (next window)", 'K', 0);
    pcKeyMgr->AddCharKey(ACTION_TARGET_WINGMANS_TARGET_PREV, "Target wingmans target (prev window)", 'K', KEYMOD_SHIFT);
    pcKeyMgr->AddCharKey(ACTION_CYCLE_FOCUS_FORWARD, "Cycle target focus (forward)", 'C', 0);
    pcKeyMgr->AddCharKey(ACTION_CYCLE_FOCUS_REVERSE, "Cycle target focus (reverse)", 'C', KEYMOD_SHIFT);
    pcKeyMgr->AddCharKey(ACTION_CYCLE_FRIENDLY_FORWARD, "Cycle Friendly targets (forward)", 'F', 0);
    pcKeyMgr->AddCharKey(ACTION_CYCLE_FRIENDLY_REVERSE, "Cycle Friendly targets (reverse)", 'F', KEYMOD_SHIFT);
    pcKeyMgr->AddCharKey(ACTION_CYCLE_ALLIED_FORWARD, "Cycle Allied targets (forward)", 'L', 0);
    pcKeyMgr->AddCharKey(ACTION_CYCLE_ALLIED_REVERSE, "Cycle Allied targets (reverse)", 'L', KEYMOD_SHIFT);
    pcKeyMgr->AddCharKey(ACTION_CYCLE_ALL_FORWARD, "Cycle through targets (forward)", 'T', 0);
    pcKeyMgr->AddCharKey(ACTION_CYCLE_ALL_REVERSE, "Cycle through targets (reverse)", 'T', KEYMOD_SHIFT);
    pcKeyMgr->AddCharKey(ACTION_CYCLE_UNFRIENDLY_FORWARD, "Cycle Unfriendly targets (forward)", 'U', 0);
    pcKeyMgr->AddCharKey(ACTION_CYCLE_UNFRIENDLY_REVERSE, "Cycle Unfriendly targets (reverse)", 'U', KEYMOD_SHIFT);
    pcKeyMgr->AddCharKey(ACTION_CYCLE_NEUTRAL_FORWARD, "Cycle Neutral targets (forward)", 'N', 0);
    pcKeyMgr->AddCharKey(ACTION_CYCLE_NEUTRAL_REVERSE, "Cycle Neutral targets (reverse)", 'N', KEYMOD_SHIFT);
    pcKeyMgr->AddCharKey(ACTION_CYCLE_HOSTILE_FORWARD, "Cycle Hostile targets (forward)", 'H', 0);
    pcKeyMgr->AddCharKey(ACTION_CYCLE_HOSTILE_REVERSE, "Cycle Hostile targets (reverse)", 'H', KEYMOD_SHIFT);
    pcKeyMgr->AddCharKey(ACTION_SET_TARGET_TO_HOSTILE, "Set target to Hostile", 'H', KEYMOD_CTRL);
    pcKeyMgr->AddCharKey(ACTION_SET_TARGET_TO_FRIENDLY, "Set target to Friendly", 'F', KEYMOD_CTRL);
    pcKeyMgr->AddCharKey(ACTION_SET_TARGET_TO_UNFRIENDLY, "Set target to Unfriendly", 'U', KEYMOD_CTRL);
    pcKeyMgr->AddCharKey(ACTION_SET_TARGET_TO_ALLIED, "Set target to Allied", 'L', KEYMOD_CTRL);
    pcKeyMgr->AddCharKey(ACTION_SET_TARGET_TO_NEUTRAL, "Set target to Neutral", 'N', KEYMOD_CTRL);
    pcKeyMgr->AddCharKey(ACTION_TARGET_SET_1, "User target set (1)", VK_F5, 0);
    pcKeyMgr->AddCharKey(ACTION_TARGET_SET_2, "User target set (2)", VK_F6, 0);
    pcKeyMgr->AddCharKey(ACTION_TARGET_SET_3, "User target set (3)", VK_F7, 0);
    pcKeyMgr->AddCharKey(ACTION_TARGET_SET_4, "User target set (4)", VK_F8, 0);
    pcKeyMgr->AddCharKey(ACTION_SAVE_TARGET_0, "Save target (0)", '0', KEYMOD_CTRL);
    pcKeyMgr->AddCharKey(ACTION_SAVE_TARGET_1, "Save target (1)", '1', KEYMOD_CTRL);
    pcKeyMgr->AddCharKey(ACTION_SAVE_TARGET_2, "Save target (2)", '2', KEYMOD_CTRL);
    pcKeyMgr->AddCharKey(ACTION_SAVE_TARGET_3, "Save target (3)", '3', KEYMOD_CTRL);
    pcKeyMgr->AddCharKey(ACTION_SAVE_TARGET_4, "Save target (4)", '4', KEYMOD_CTRL);
    pcKeyMgr->AddCharKey(ACTION_SAVE_TARGET_5, "Save target (5)", '5', KEYMOD_CTRL);
    pcKeyMgr->AddCharKey(ACTION_SAVE_TARGET_6, "Save target (6)", '6', KEYMOD_CTRL);
    pcKeyMgr->AddCharKey(ACTION_SAVE_TARGET_7, "Save target (7)", '7', KEYMOD_CTRL);
    pcKeyMgr->AddCharKey(ACTION_SAVE_TARGET_8, "Save target (8)", '8', KEYMOD_CTRL);
    pcKeyMgr->AddCharKey(ACTION_SAVE_TARGET_9, "Save target (9)", '9', KEYMOD_CTRL);
    pcKeyMgr->AddCharKey(ACTION_RECALL_TARGET_0, "Recall target (0)", '0', 0);
    pcKeyMgr->AddCharKey(ACTION_RECALL_TARGET_1, "Recall target (1)", '1', 0);
    pcKeyMgr->AddCharKey(ACTION_RECALL_TARGET_2, "Recall target (2)", '2', 0);
    pcKeyMgr->AddCharKey(ACTION_RECALL_TARGET_3, "Recall target (3)", '3', 0);
    pcKeyMgr->AddCharKey(ACTION_RECALL_TARGET_4, "Recall target (4)", '4', 0);
    pcKeyMgr->AddCharKey(ACTION_RECALL_TARGET_5, "Recall target (5)", '5', 0);
    pcKeyMgr->AddCharKey(ACTION_RECALL_TARGET_6, "Recall target (6)", '6', 0);
    pcKeyMgr->AddCharKey(ACTION_RECALL_TARGET_7, "Recall target (7)", '7', 0);
    pcKeyMgr->AddCharKey(ACTION_RECALL_TARGET_8, "Recall target (8)", '8', 0);
    pcKeyMgr->AddCharKey(ACTION_RECALL_TARGET_9, "Recall target (9)", '9', 0);
    pcKeyMgr->AddCharKey(ACTION_JOYSTICK_SKEW, "Switch joystick to skew controls (while key pressed)", VK_TAB, KEYMOD_CTRL);
    pcKeyMgr->AddButtonKey(ACTION_JOYSTICK_SKEW, "Switch joystick to skew controls (while key pressed)", 0x40, 0, 0);
}

// FUNCTION: AOA_2_8_0 0x444690
// ?SetNotifies@CInputProc@@QAEXPAVCKeyMgr@@@Z
void CInputProc::SetNotifies(CKeyMgr* pcKeyMgr)
{
    pcKeyMgr->SetNotify(16, ACTION_FIRE, this);
    pcKeyMgr->SetNotify(16, ACTION_FIRE_MISSILE, this);
    pcKeyMgr->SetNotify(16, ACTION_SEQUENTIAL_FIRE_TOGGLE, this);
    pcKeyMgr->SetNotify(1, ACTION_PITCH_UP, this);
    pcKeyMgr->SetNotify(1, ACTION_PITCH_DOWN, this);
    pcKeyMgr->SetNotify(1, ACTION_YAW_LEFT, this);
    pcKeyMgr->SetNotify(1, ACTION_YAW_RIGHT, this);
    pcKeyMgr->SetNotify(1, ACTION_ROLL_LEFT, this);
    pcKeyMgr->SetNotify(1, ACTION_ROLL_RIGHT, this);
    pcKeyMgr->SetNotify(1, ACTION_VECTOR_LOCK_TOGGLE, this);
    pcKeyMgr->SetNotify(1, ACTION_THRUST_FORWARD, this);
    pcKeyMgr->SetNotify(1, ACTION_THRUST_REVERSE, this);
    pcKeyMgr->SetNotify(1, ACTION_IMMEDIATE_VECTOR_STOP, this);
    pcKeyMgr->SetNotify(1, ACTION_VECTOR_BRAKE, this);
    pcKeyMgr->SetNotify(1, ACTION_MATCH_TARGET_SPEED, this);
    pcKeyMgr->SetNotify(1, ACTION_SKEW_UP, this);
    pcKeyMgr->SetNotify(1, ACTION_SKEW_DOWN, this);
    pcKeyMgr->SetNotify(1, ACTION_SKEW_LEFT, this);
    pcKeyMgr->SetNotify(1, ACTION_SKEW_RIGHT, this);
    pcKeyMgr->SetNotify(1, ACTION_MAX_SPEED_INCREASE, this);
    pcKeyMgr->SetNotify(1, ACTION_MAX_SPEED_DECREASE, this);
    pcKeyMgr->SetNotify(1, ACTION_MAX_SPEED_TOGGLE, this);
    pcKeyMgr->SetNotify(4, ACTION_TARGET_NEAREST, this);
    pcKeyMgr->SetNotify(4, ACTION_TARGET_NEAREST_HOSTILE, this);
    pcKeyMgr->SetNotify(4, ACTION_TARGET_WINGMANS_TARGET_NEXT, this);
    pcKeyMgr->SetNotify(4, ACTION_TARGET_WINGMANS_TARGET_PREV, this);
    pcKeyMgr->SetNotify(6, ACTION_RECALL_DISPOSITIONS, this);
    pcKeyMgr->SetNotify(4, ACTION_CYCLE_FOCUS_FORWARD, this);
    pcKeyMgr->SetNotify(4, ACTION_CYCLE_FOCUS_REVERSE, this);
    pcKeyMgr->SetNotify(4, ACTION_CYCLE_FRIENDLY_FORWARD, this);
    pcKeyMgr->SetNotify(4, ACTION_CYCLE_FRIENDLY_REVERSE, this);
    pcKeyMgr->SetNotify(4, ACTION_CYCLE_ALLIED_FORWARD, this);
    pcKeyMgr->SetNotify(4, ACTION_CYCLE_ALLIED_REVERSE, this);
    pcKeyMgr->SetNotify(4, ACTION_CYCLE_ALL_FORWARD, this);
    pcKeyMgr->SetNotify(4, ACTION_CYCLE_ALL_REVERSE, this);
    pcKeyMgr->SetNotify(4, ACTION_CYCLE_UNFRIENDLY_FORWARD, this);
    pcKeyMgr->SetNotify(4, ACTION_CYCLE_UNFRIENDLY_REVERSE, this);
    pcKeyMgr->SetNotify(4, ACTION_CYCLE_NEUTRAL_FORWARD, this);
    pcKeyMgr->SetNotify(4, ACTION_CYCLE_NEUTRAL_REVERSE, this);
    pcKeyMgr->SetNotify(4, ACTION_CYCLE_HOSTILE_FORWARD, this);
    pcKeyMgr->SetNotify(4, ACTION_CYCLE_HOSTILE_REVERSE, this);
    pcKeyMgr->SetNotify(4, ACTION_SET_TARGET_TO_HOSTILE, this);
    pcKeyMgr->SetNotify(4, ACTION_SET_TARGET_TO_FRIENDLY, this);
    pcKeyMgr->SetNotify(4, ACTION_SET_TARGET_TO_UNFRIENDLY, this);
    pcKeyMgr->SetNotify(4, ACTION_SET_TARGET_TO_ALLIED, this);
    pcKeyMgr->SetNotify(4, ACTION_SET_TARGET_TO_NEUTRAL, this);
    pcKeyMgr->SetNotify(4, ACTION_TARGET_SET_1, this);
    pcKeyMgr->SetNotify(4, ACTION_TARGET_SET_2, this);
    pcKeyMgr->SetNotify(4, ACTION_TARGET_SET_3, this);
    pcKeyMgr->SetNotify(4, ACTION_TARGET_SET_4, this);
    pcKeyMgr->SetNotify(4, ACTION_SAVE_TARGET_0, this);
    pcKeyMgr->SetNotify(4, ACTION_SAVE_TARGET_1, this);
    pcKeyMgr->SetNotify(4, ACTION_SAVE_TARGET_2, this);
    pcKeyMgr->SetNotify(4, ACTION_SAVE_TARGET_3, this);
    pcKeyMgr->SetNotify(4, ACTION_SAVE_TARGET_4, this);
    pcKeyMgr->SetNotify(4, ACTION_SAVE_TARGET_5, this);
    pcKeyMgr->SetNotify(4, ACTION_SAVE_TARGET_6, this);
    pcKeyMgr->SetNotify(4, ACTION_SAVE_TARGET_7, this);
    pcKeyMgr->SetNotify(4, ACTION_SAVE_TARGET_8, this);
    pcKeyMgr->SetNotify(4, ACTION_SAVE_TARGET_9, this);
    pcKeyMgr->SetNotify(4, ACTION_RECALL_TARGET_0, this);
    pcKeyMgr->SetNotify(4, ACTION_RECALL_TARGET_1, this);
    pcKeyMgr->SetNotify(4, ACTION_RECALL_TARGET_2, this);
    pcKeyMgr->SetNotify(4, ACTION_RECALL_TARGET_3, this);
    pcKeyMgr->SetNotify(4, ACTION_RECALL_TARGET_4, this);
    pcKeyMgr->SetNotify(4, ACTION_RECALL_TARGET_5, this);
    pcKeyMgr->SetNotify(4, ACTION_RECALL_TARGET_6, this);
    pcKeyMgr->SetNotify(4, ACTION_RECALL_TARGET_7, this);
    pcKeyMgr->SetNotify(4, ACTION_RECALL_TARGET_8, this);
    pcKeyMgr->SetNotify(4, ACTION_RECALL_TARGET_9, this);
    pcKeyMgr->SetNotify(1, ACTION_JOYSTICK_SKEW, this);
}

// FUNCTION: AOA_2_8_0 0x444a00
// ?OnKeyUp@CInputProc@@UAEXPAVCKeyInfo@@@Z
void CInputProc::OnKeyUp(CKeyInfo* pcKey)
{
    if (m_bMenuShown)
        return;
    SShipState* psState = g_pcWorld->m_psFlight;
    bool bChase = g_pcWorld->GetSelf()->m_bChaseTarget;
    if (!psState)
        psState = g_pcWorld->GetSelf()->GetState();
    switch (pcKey->GetAction())
    {
    case ACTION_MATCH_TARGET_SPEED:
        psState->m_dwControls &= ~0x40000;
        break;
    case ACTION_VECTOR_BRAKE:
        psState->m_dwControls &= ~0x80;
        psState->m_vUnk0e8.x = psState->m_vUnk054.x;
        psState->m_vUnk0e8.y = psState->m_vUnk054.y;
        psState->m_vUnk0e8.z = psState->m_vUnk054.z;
        break;
    case ACTION_FIRE:
        g_pcWorld->SetSelfGunState(-1, false);
        break;
    case ACTION_JOYSTICK_SKEW:
        g_iJoyMode = 0;
        psState->m_dwControls &= ~0xf00;
        break;
    case ACTION_PITCH_UP:
        psState->m_fTurnY = 0;
        psState->m_dwControls &= ~0x8;
        if (bChase)
            g_pcScene->m_pcChaseView->TurnPitch(0, 0);
        break;
    case ACTION_PITCH_DOWN:
        psState->m_fTurnY = 0;
        psState->m_dwControls &= ~0x8;
        if (bChase)
            g_pcScene->m_pcChaseView->TurnPitch(0, 0);
        break;
    case ACTION_YAW_LEFT:
        psState->m_fTurnX = 0;
        psState->m_dwControls &= ~0x4;
        if (bChase)
            g_pcScene->m_pcChaseView->TurnYaw(0, 0);
        break;
    case ACTION_YAW_RIGHT:
        psState->m_fTurnX = 0;
        psState->m_dwControls &= ~0x4;
        if (bChase)
            g_pcScene->m_pcChaseView->TurnYaw(0, 0);
        break;
    case ACTION_ROLL_RIGHT:
        psState->m_fTurnZ = 0;
        psState->m_dwControls &= ~0x10;
        if (bChase)
            g_pcScene->m_pcChaseView->TurnRoll(0, 0);
        break;
    case ACTION_ROLL_LEFT:
        psState->m_fTurnZ = 0;
        psState->m_dwControls &= ~0x10;
        if (bChase)
            g_pcScene->m_pcChaseView->TurnRoll(0, 0);
        break;
    case ACTION_SKEW_UP:
        psState->m_dwControls &= ~0x400;
        break;
    case ACTION_SKEW_DOWN:
        psState->m_dwControls &= ~0x800;
        break;
    case ACTION_SKEW_LEFT:
        psState->m_dwControls &= ~0x100;
        break;
    case ACTION_SKEW_RIGHT:
        psState->m_dwControls &= ~0x200;
        break;
    case ACTION_THRUST_FORWARD:
        psState->m_dwControls &= ~1;
        if (bChase)
            g_pcScene->m_pcChaseView->m_fDistSpeed = 0;
        break;
    case ACTION_THRUST_REVERSE:
        psState->m_dwControls &= ~0x20;
        if (bChase)
            g_pcScene->m_pcChaseView->m_fDistSpeed = 0;
        break;
    }
}

// Remembers the window mode just given to the focus ship, if a player flies it.
static inline void StoreFocusDisp(int iMode)
{
    CGameShip* pcShip = g_pcWorld->m_pcArena->GetFocusShip();
    if (pcShip && pcShip->Unknown3() && !g_pcWorld->m_bUnkddb00)
    {
        CGamePlayer* pcPlayer = ((CGameSelf*)pcShip)->GetPlayer();
        if (pcPlayer)
            g_cLoginInfo.StorePlayerDisp(pcPlayer->m_dwId, iMode);
    }
}

// FUNCTION: AOA_2_8_0 0x444d40
// ?OnKeyDown@CInputProc@@UAEXPAVCKeyInfo@@@Z
void CInputProc::OnKeyDown(CKeyInfo* pcKey)
{
    if (m_bMenuShown)
        return;
    bool bTurned = false;            // by hand, which ends the autopilot
    int iSlot = 0;
    BYTE ucContext = 0;
    SShipState* psState = g_pcWorld->m_psFlight;
    bool bChase = g_pcWorld->GetSelf()->m_bChaseTarget;
    if (!psState)
        psState = g_pcWorld->GetSelf()->GetState();
    // once for each press
    if (pcKey->m_sData.iHeldTime == 0)
    {
        switch (pcKey->GetAction())
        {
        case ACTION_MAX_SPEED_TOGGLE:
            if (!g_pcScene->IsPilotOn())
            {
                if (psState->m_dwControls & 0x8000)
                {
                    g_pcWorld->m_dwLockedThrottle = 30000;
                    psState->m_sThrottle = (short)g_pcWorld->UnlockThrottle();
                    psState->m_dwControls &= ~0x8000;
                }
                else
                {
                    g_pcWorld->m_dwSavedThrottle = (unsigned short)psState->m_sThrottle;
                    psState->m_sThrottle = (short)g_pcWorld->LockThrottle();
                    psState->m_dwControls |= 0x8000;
                }
            }
            break;
        case ACTION_FIRE_MISSILE:
            g_pcWorld->LaunchActiveMissiles(g_pcWorld->GetSelf());
            break;
        case ACTION_RECALL_DISPOSITIONS:
            RecallDispositions();
            break;
        case ACTION_TARGET_NEAREST:
            g_pcWorld->m_pcArena->TargetNearest(0);
            break;
        case ACTION_TARGET_NEAREST_HOSTILE:
            g_pcWorld->m_pcArena->TargetNearest(4);
            break;
        case ACTION_TARGET_WINGMANS_TARGET_NEXT:
            g_pcComm->AskWingmanTarget(0, g_pcWorld->m_pcArena->m_pdwWindowTarget[(BYTE)g_pcWorld->m_pcArena->m_cWindow], 1);
            break;
        case ACTION_TARGET_WINGMANS_TARGET_PREV:
            g_pcComm->AskWingmanTarget(0, g_pcWorld->m_pcArena->m_pdwWindowTarget[(BYTE)g_pcWorld->m_pcArena->m_cWindow], -1);
            break;
        case ACTION_SEQUENTIAL_FIRE_TOGGLE:
            g_pcWorld->GetSelf()->ToggleUnk198();
            break;
        case ACTION_SET_TARGET_TO_HOSTILE:
            g_pcWorld->m_pcArena->MakeTarget(4, 0xff);
            StoreFocusDisp(4);
            break;
        case ACTION_SET_TARGET_TO_FRIENDLY:
            g_pcWorld->m_pcArena->MakeTarget(1, 0xff);
            StoreFocusDisp(1);
            break;
        case ACTION_SET_TARGET_TO_UNFRIENDLY:
            g_pcWorld->m_pcArena->MakeTarget(2, 0xff);
            StoreFocusDisp(2);
            break;
        case ACTION_SET_TARGET_TO_ALLIED:
            g_pcWorld->m_pcArena->MakeTarget(5, 0xff);
            StoreFocusDisp(5);
            break;
        case ACTION_SET_TARGET_TO_NEUTRAL:
            g_pcWorld->m_pcArena->MakeTarget(3, 0xff);
            StoreFocusDisp(3);
            break;
        case ACTION_TARGET_SET_4:
            ucContext++;
        case ACTION_TARGET_SET_3:
            ucContext++;
        case ACTION_TARGET_SET_2:
            ucContext++;
        case ACTION_TARGET_SET_1:
            g_pcWorld->m_pcArena->SetContext(ucContext);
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
            g_pcWorld->m_pcArena->SetSlotTarget(iSlot, 0xff);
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
            g_pcWorld->m_pcArena->RecallSlotTarget(iSlot, 0xff);
            break;
        case ACTION_JOYSTICK_SKEW:
            g_iJoyMode = 1;
            break;
        case ACTION_VECTOR_LOCK_TOGGLE:
            psState->m_dwControls ^= 2;
            if (psState->m_dwControls & 2)
            {
                // forward or backward along the nose
                CVector vVel(psState->m_vUnk054.x, psState->m_vUnk054.y, psState->m_vUnk054.z);
                CVector vDir(psState->m_vDir.x, psState->m_vDir.y, psState->m_vDir.z);
                psState->m_dwUnk02c = vVel.x * vDir.x + vVel.y * vDir.y + vVel.z * vDir.z >= 0.0f ? 1 : -1;
            }
            break;
        case ACTION_IMMEDIATE_VECTOR_STOP:
            if (!g_pcWorld->GetSelf()->IsChatEnabled()
                || (g_pcWorld->GetSelf()->GetPlayer() && g_pcWorld->GetSelf()->GetPlayer()->m_dwUnk97 > 2))
            {
                psState->m_vUnk054.x = 0;
                psState->m_vUnk054.y = 0;
                psState->m_vUnk054.z = 0;
                psState->m_vUnk03c.x = 0;
                psState->m_vUnk03c.y = 0;
                psState->m_vUnk03c.z = 0;
                psState->m_fTurnX = 0;
                psState->m_fTurnY = 0;
                psState->m_fTurnZ = 0;
                psState->m_vUnk0e8.x = 0;
                psState->m_vUnk0e8.y = 0;
                psState->m_vUnk0e8.z = 0;
                psState->m_vUnk048.x = 0;
                psState->m_vUnk048.y = 0;
                psState->m_vUnk048.z = 0;
                psState->m_fSpeed = 0;
            }
            break;
        }
    }
    // as long as the key is held
    switch (pcKey->GetAction())
    {
    case ACTION_MAX_SPEED_INCREASE:
        if ((unsigned short)psState->m_sThrottle < 30000)
            psState->m_sThrottle += 10;
        break;
    case ACTION_MAX_SPEED_DECREASE:
        if ((unsigned short)psState->m_sThrottle > 10)
            psState->m_sThrottle -= 10;
        break;
    case ACTION_MATCH_TARGET_SPEED:
        psState->m_dwControls |= 0x40000;
        break;
    case ACTION_VECTOR_BRAKE:
        if (g_pcWorld->GetSelf()->m_bInSafeZone && psState->m_fSpeed < 5000.0f)
        {
            psState->SetVelocity(0, 0, 0);
            break;
        }
        if (g_pcWorld->GetSelf()->m_bInSafeZone)
            ShowSceneMessage("You are too fast to brake instantly (>500)");
        psState->m_dwControls |= 0x80;
        break;
    case ACTION_FIRE:
        if (!g_pcScene->SetPilotTarget(0))
            g_pcWorld->SetSelfGunState(-1, true);
        break;
    case ACTION_CYCLE_FOCUS_FORWARD:
        g_pcWorld->m_pcArena->StepWindow(true);
        break;
    case ACTION_CYCLE_FOCUS_REVERSE:
        g_pcWorld->m_pcArena->StepWindow(false);
        break;
    case ACTION_CYCLE_ALL_FORWARD:
        g_pcWorld->m_pcArena->ResetEntry(true, 0, 0xff);
        break;
    case ACTION_CYCLE_ALL_REVERSE:
        g_pcWorld->m_pcArena->ResetEntry(false, 0, 0xff);
        break;
    case ACTION_CYCLE_FRIENDLY_FORWARD:
        g_pcWorld->m_pcArena->ResetEntry(true, 1, 0xff);
        break;
    case ACTION_CYCLE_FRIENDLY_REVERSE:
        g_pcWorld->m_pcArena->ResetEntry(false, 1, 0xff);
        break;
    case ACTION_CYCLE_ALLIED_FORWARD:
        g_pcWorld->m_pcArena->ResetEntry(true, 5, 0xff);
        break;
    case ACTION_CYCLE_ALLIED_REVERSE:
        g_pcWorld->m_pcArena->ResetEntry(false, 5, 0xff);
        break;
    case ACTION_CYCLE_UNFRIENDLY_FORWARD:
        g_pcWorld->m_pcArena->ResetEntry(true, 2, 0xff);
        break;
    case ACTION_CYCLE_UNFRIENDLY_REVERSE:
        g_pcWorld->m_pcArena->ResetEntry(false, 2, 0xff);
        break;
    case ACTION_CYCLE_NEUTRAL_FORWARD:
        g_pcWorld->m_pcArena->ResetEntry(true, 3, 0xff);
        break;
    case ACTION_CYCLE_NEUTRAL_REVERSE:
        g_pcWorld->m_pcArena->ResetEntry(false, 3, 0xff);
        break;
    case ACTION_CYCLE_HOSTILE_FORWARD:
        g_pcWorld->m_pcArena->ResetEntry(true, 4, 0xff);
        break;
    case ACTION_CYCLE_HOSTILE_REVERSE:
        g_pcWorld->m_pcArena->ResetEntry(false, 4, 0xff);
        break;
    case ACTION_PITCH_UP:
        psState->m_dwControls |= 0x8;
        psState->m_fTurnY = -(float)psState->m_usTurnRateY;
        if (g_cLoginInfo.IsInvertY())
            psState->m_fTurnY = -psState->m_fTurnY;
        if (bChase)
            g_pcScene->m_pcChaseView->TurnPitch(0.8f, 0);
        bTurned = true;
        break;
    case ACTION_PITCH_DOWN:
        psState->m_dwControls |= 0x8;
        psState->m_fTurnY = psState->m_usTurnRateY;
        if (g_cLoginInfo.IsInvertY())
            psState->m_fTurnY = -psState->m_fTurnY;
        if (bChase)
            g_pcScene->m_pcChaseView->TurnPitch(-0.8f, 0);
        bTurned = true;
        break;
    case ACTION_YAW_LEFT:
        psState->m_dwControls |= 0x4;
        psState->m_fTurnX = -(float)psState->m_usTurnRateX;
        if (bChase)
            g_pcScene->m_pcChaseView->TurnYaw(0.8f, 0);
        bTurned = true;
        break;
    case ACTION_YAW_RIGHT:
        psState->m_dwControls |= 0x4;
        psState->m_fTurnX = psState->m_usTurnRateX;
        if (bChase)
            g_pcScene->m_pcChaseView->TurnYaw(-0.8f, 0);
        bTurned = true;
        break;
    case ACTION_ROLL_LEFT:
        psState->m_dwControls |= 0x10;
        psState->m_fTurnZ = -(float)psState->m_usTurnRateZ;
        if (bChase)
            g_pcScene->m_pcChaseView->TurnRoll(-0.8f, 0);
        break;
    case ACTION_ROLL_RIGHT:
        psState->m_dwControls |= 0x10;
        psState->m_fTurnZ = psState->m_usTurnRateZ;
        if (bChase)
            g_pcScene->m_pcChaseView->TurnRoll(0.8f, 0);
        break;
    case ACTION_THRUST_FORWARD:
        psState->m_dwControls |= 0x1;
        if (bChase)
            g_pcScene->m_pcChaseView->m_fDistSpeed = -720.0f;
        break;
    case ACTION_THRUST_REVERSE:
        psState->m_dwControls |= 0x20;
        if (bChase)
            g_pcScene->m_pcChaseView->m_fDistSpeed = 720.0f;
        break;
    case ACTION_SKEW_UP:
        psState->m_dwControls |= 0x400;
        break;
    case ACTION_SKEW_DOWN:
        psState->m_dwControls |= 0x800;
        break;
    case ACTION_SKEW_LEFT:
        psState->m_dwControls |= 0x100;
        break;
    case ACTION_SKEW_RIGHT:
        psState->m_dwControls |= 0x200;
        break;
    }
    if (bTurned && g_pcScene->IsPilotOn())
        g_pcScene->SetPilotTarget(0);

}
