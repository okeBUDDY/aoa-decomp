// Localization.cpp: the texts that the client shows in flight (new in 2.9.2).
// The file's name is ours.
#include "Localization.hpp"

#include "LogFile.hpp"

#if AOA_VERSION >= AOA_2_9_2
// GLOBAL: AOA_2_9_2 0x5D6A50
static SLocalText s_asEnglish[] = {
    {LTEXT_USERLIST_TOO_LARGE,
     "Unable to reduce User List size (size restriction)."},
    {LTEXT_USERLIST_AT_EDGE,
     "Unable to increase User List size (too close to edge)."},
    {LTEXT_FORMING_UP, "Roger, Falling in line."},
    {LTEXT_ESCORTING, "Escorting..."},
    {LTEXT_LOCKING_CLOSEST, "Locking on to closest Target"},
    {LTEXT_WAITING_FOR_ENEMIES, "Waiting for Enemies in Range"},
    {LTEXT_ENGAGING_TARGET, "Engaging your Target"},
    {LTEXT_FLYING_SUPPORT, "I'll fly support"},
    {LTEXT_TEAM_TO_SAFE_ZONE, "Reseting your team to safe zone"},
    {LTEXT_NOTIFY_SYSTEM_MESSAGE, "NOTIFY: System Message (Comm Win)"},
    {LTEXT_TARGET_NOT_VISIBLE, "Target not visibile"},
    {LTEXT_TORPEDO_AWAY, "Torpedo away!"},
    {LTEXT_TORPEDO_ABORTED, "Torpedo run aborted"},
    {LTEXT_TORPEDO_NOT_VISIBLE, "Target not visibile"},
    {LTEXT_TORPEDO_STARTING, "Starting Torpedo run"},
    {LTEXT_TOO_FAST_TO_BRAKE, "You are too fast to brake instantly (>500)"},
    {LTEXT_YOU_WILL_DIE, "You will DIE now!!"},
    {LTEXT_JOYSTICK_CURVE_KEY,
     "Joystick Curve display can be recalled using <F3>"},
    {LTEXT_ENTERING_SAFE_ZONE, "Entering Safe Zone"},
    {LTEXT_LEAVING_SAFE_ZONE, "Leaving Safe Zone"},
    {LTEXT_ENTERING_HEAT_ZONE, "Entering Heat Zone!"},
    {LTEXT_LEAVING_HEAT_ZONE, "Leaving Heat Zone!"},
    {LTEXT_ENTERING_RADIATION_ZONE, "Entering Radiation Zone!"},
    {LTEXT_LEAVING_RADIATION_ZONE, "Leaving Radiation Zone!"},
    {LTEXT_FLIGHT_BY_MOUSE, "Switching to flight using mouse."},
    {LTEXT_FLIGHT_BY_JOYSTICK, "Switching to flight using joystick."},
    {LTEXT_HUD_RESET, "Hud displays reset."},
    {LTEXT_DEFAULT_KEYMAP, "Default keymap loaded."},
    {LTEXT_STORE_SHIP_SETTINGS, "Store Ship Settings"},
    {LTEXT_RECALL_SHIP_SETTINGS, "Recall Ship Settings"},
    {LTEXT_KEYMAP_SAVED, "Keymap Saved"},
    {LTEXT_KEYMAP_RECALLED, "Keymap Recalled"},
    {LTEXT_KEYMAP_NOT_FOUND, "Keymap not found"},
    {LTEXT_MENTOR_NEEDS_SAFE_ZONE,
     "You must be in a Safe Zone to enter Mentor Mode"},
    {LTEXT_SERVER_NOT_RESPONDING, "Server Not Responding"},
    {LTEXT_DISABLED_FOR, "disabled for"},
    {LTEXT_SECONDS, "seconds"},
    {LTEXT_DISABLED, "disabled"},
    {LTEXT_ENABLED, "enabled"},
    {LTEXT_JOINED_TEAM, "You have joined team"},
    {LTEXT_WINGLEADER, "Wingleader:"},
    {LTEXT_FORM_UP, "Form up"},
    {LTEXT_ATTACK_MY_TARGET, "Attack My Target"},
    {LTEXT_ESCORT_MY_TARGET, "Escort My Target"},
    {LTEXT_PATROL, "Patrol"},
    {LTEXT_REARM, "Re-arm"},
    {LTEXT_FIRE_MISSILES, "Fire Missiles"},
    {LTEXT_KILLED_BY, "you have been killed by"},
    {LTEXT_KILLED, "you have been killed"},
    {LTEXT_IGNORE_ADDED, "added to ignore list"},
    {LTEXT_IGNORE_REMOVED, "removed from ignore list"},
    {LTEXT_IGNORE_WHOM, "Please specify a player to ignore"},
    {LTEXT_MESSAGES_RECEIVED, "messages received"},
    {LTEXT_ALREADY_DOCKED, "You are already docked"},
    {LTEXT_UNDOCKED, "Undocked, shields re-energized"},
    {LTEXT_TOO_FAST_TO_DOCK, "You are travelling to fast to dock"},
    {LTEXT_DOCKED, "Docked, You may change ships without penalty"},
    {LTEXT_NEAR_DOCK, "Near Dock, command: /dock to resupply"},
    {LTEXT_NEAR_RESUPPLY,
     "Near Resupply Center, command: /dock to Enter Station"},
    {LTEXT_PICKED_UP_BY, "Picked up by"},
    {LTEXT_HAS_BEEN_RESET, "has been reset"},
    {LTEXT_FLAG, "Flag"},
    {LTEXT_PICKED_UP_BY_TEAM, "Picked up by your team"},
    {LTEXT_CLAIMED_BY_TEAM, "has been claimed by your team"},
    {LTEXT_PICKED_UP, "picked up"},
    {LTEXT_SCORED, "SCORED"},
    {LTEXT_DROPPED, "dropped"},
    {LTEXT_TEAM, "Team"},
    {LTEXT_WINS_FLAG_GAME, "wins the Flag Game"},
    {LTEXT_POINTS_AWARDED, "points awarded"},
    {LTEXT_NOW_WINGLEADER_OF, "You are now Wingleader of"},
    {LTEXT_IS_NOW_WINGLEADER_OF, "is now Wingleader of"},
    {LTEXT_GAME_OVER, "GAME OVER"},
    {LTEXT_NO_DAMAGE_FROM_SAFE_ZONE, "SHOTS FROM SAFEZONE DO NO DAMAGE"},
    {LTEXT_NO_LAUNCH_IN_SAFE_ZONE, "Cannot launch from safezone"},
    {LTEXT_LAUNCH_NOT_VISIBLE, "Target not visibile"},
    {LTEXT_NO_LAUNCH_AT_FRIEND, "Cannot launch at Friendly/Allied"},
    {LTEXT_RACK_NOT_RECYCLED, "Rack has not recycled"},
    {LTEXT_SECONDS_REMAIN, "seconds remain"},
    {LTEXT_LOCK_TOO_WEAK, "Insufficient missile lock level"},
    {LTEXT_TOO_CLOSE_TO_LAUNCH, "Too close for missile launch"},
    {LTEXT_END, "<NOTRAN>"},
};
// GLOBAL: AOA_2_9_2 0x5D6CE0
static SLocalText s_asUnusedA[] = {
    {LTEXT_END, "<NOTRAN>"},
};
// GLOBAL: AOA_2_9_2 0x5D6CE8
static SLocalText s_asUnusedB[] = {
    {LTEXT_END, "<NOTRAN>"},
};
// GLOBAL: AOA_2_9_2 0x5E7770
static SLocalText* s_psTexts;

// FUNCTION: AOA_2_9_2 0x4BEBB0
// ??0CLocalization@@QAE@K@Z
CLocalization::CLocalization(DWORD dwLocale) {
  if (dwLocale >= LOCALE_COUNT) {
    g_cLog.Printf(
        "CLocalization::CLocalization Locale [%d] invalid, using english",
        dwLocale);
    dwLocale = LOCALE_ENGLISH;
  }
  m_dwLocale = dwLocale;
  switch (dwLocale) {
    case LOCALE_ENGLISH:
      s_psTexts = s_asEnglish;
      break;
    case LOCALE_UNUSED_A:
      s_psTexts = s_asUnusedA;
      break;
    case LOCALE_UNUSED_B:
      s_psTexts = s_asUnusedB;
      break;
    default:
      s_psTexts = s_asEnglish;
      g_cLog.Printf(
          "CLocalization::CLocalization locale spec [%d] out of range, using "
          "english",
          dwLocale);
      break;
  }
}

// FUNCTION: AOA_2_9_2 0x4BEC40
// ?GetText@CLocalization@@QAEPBDI@Z
const char* CLocalization::GetText(unsigned int uId) {
  int i = 0;
  while (s_psTexts[i].m_uId > 0u && s_psTexts[i].m_uId != uId) i++;
  return s_psTexts[i].m_pcText;
}
#endif
