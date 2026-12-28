// The texts that the client shows in flight, by number (new in 2.9.2; the class
// name is in its log texts).
#ifndef LOCALIZATION_HPP
#define LOCALIZATION_HPP

#include "WinTypes.hpp"

#define LOCALE_ENGLISH 0u
#define LOCALE_UNUSED_A 1u  // both without texts
#define LOCALE_UNUSED_B 2u
#define LOCALE_COUNT 3u

#define LTEXT_USERLIST_TOO_LARGE 1u
#define LTEXT_USERLIST_AT_EDGE 2u
#define LTEXT_FORMING_UP 3u
#define LTEXT_ESCORTING 4u
#define LTEXT_LOCKING_CLOSEST 5u
#define LTEXT_WAITING_FOR_ENEMIES 6u
#define LTEXT_ENGAGING_TARGET 7u
#define LTEXT_FLYING_SUPPORT 8u
#define LTEXT_TEAM_TO_SAFE_ZONE 9u
#define LTEXT_NOTIFY_SYSTEM_MESSAGE 10u
#define LTEXT_TARGET_NOT_VISIBLE 11u
#define LTEXT_TORPEDO_AWAY 12u
#define LTEXT_TORPEDO_ABORTED 13u
#define LTEXT_TORPEDO_NOT_VISIBLE 14u
#define LTEXT_TORPEDO_STARTING 15u
#define LTEXT_TOO_FAST_TO_BRAKE 16u
#define LTEXT_YOU_WILL_DIE 17u
#define LTEXT_JOYSTICK_CURVE_KEY 18u
#define LTEXT_ENTERING_SAFE_ZONE 19u
#define LTEXT_LEAVING_SAFE_ZONE 20u
#define LTEXT_ENTERING_HEAT_ZONE 21u
#define LTEXT_LEAVING_HEAT_ZONE 22u
#define LTEXT_ENTERING_RADIATION_ZONE 23u
#define LTEXT_LEAVING_RADIATION_ZONE 24u
#define LTEXT_FLIGHT_BY_MOUSE 25u
#define LTEXT_FLIGHT_BY_JOYSTICK 26u
#define LTEXT_HUD_RESET 27u
#define LTEXT_DEFAULT_KEYMAP 28u
#define LTEXT_STORE_SHIP_SETTINGS 29u
#define LTEXT_RECALL_SHIP_SETTINGS 30u
#define LTEXT_KEYMAP_SAVED 31u
#define LTEXT_KEYMAP_RECALLED 32u
#define LTEXT_KEYMAP_NOT_FOUND 33u
#define LTEXT_MENTOR_NEEDS_SAFE_ZONE 34u
#define LTEXT_SERVER_NOT_RESPONDING 35u
#define LTEXT_DISABLED_FOR 36u
#define LTEXT_SECONDS 37u
#define LTEXT_DISABLED 38u
#define LTEXT_ENABLED 39u
#define LTEXT_JOINED_TEAM 40u
#define LTEXT_WINGLEADER 41u
#define LTEXT_FORM_UP 42u
#define LTEXT_ATTACK_MY_TARGET 43u
#define LTEXT_ESCORT_MY_TARGET 44u
#define LTEXT_PATROL 45u
#define LTEXT_REARM 46u
#define LTEXT_FIRE_MISSILES 47u
#define LTEXT_KILLED_BY 48u
#define LTEXT_KILLED 49u
#define LTEXT_IGNORE_ADDED 50u
#define LTEXT_IGNORE_REMOVED 51u
#define LTEXT_IGNORE_WHOM 52u
#define LTEXT_MESSAGES_RECEIVED 53u
#define LTEXT_ALREADY_DOCKED 54u
#define LTEXT_UNDOCKED 55u
#define LTEXT_TOO_FAST_TO_DOCK 56u
#define LTEXT_DOCKED 57u
#define LTEXT_NEAR_DOCK 58u
#define LTEXT_NEAR_RESUPPLY 59u
#define LTEXT_PICKED_UP_BY 60u
#define LTEXT_HAS_BEEN_RESET 61u
#define LTEXT_FLAG 62u
#define LTEXT_PICKED_UP_BY_TEAM 63u
#define LTEXT_CLAIMED_BY_TEAM 64u
#define LTEXT_PICKED_UP 65u
#define LTEXT_SCORED 66u
#define LTEXT_DROPPED 67u
#define LTEXT_TEAM 68u
#define LTEXT_WINS_FLAG_GAME 69u
#define LTEXT_POINTS_AWARDED 70u
#define LTEXT_NOW_WINGLEADER_OF 71u
#define LTEXT_IS_NOW_WINGLEADER_OF 72u
#define LTEXT_GAME_OVER 73u
#define LTEXT_NO_DAMAGE_FROM_SAFE_ZONE 74u
#define LTEXT_NO_LAUNCH_IN_SAFE_ZONE 75u
#define LTEXT_LAUNCH_NOT_VISIBLE 76u
#define LTEXT_NO_LAUNCH_AT_FRIEND 77u
#define LTEXT_RACK_NOT_RECYCLED 78u
#define LTEXT_SECONDS_REMAIN 79u
#define LTEXT_LOCK_TOO_WEAK 80u
#define LTEXT_TOO_CLOSE_TO_LAUNCH 81u
#define LTEXT_END 0xFFFFFFFFu

// The text in the player's language; the older builds have pcEnglish alone.
#if AOA_VERSION >= AOA_2_9_2
#define LOCAL_TEXT(uId, pcEnglish) g_pcLocalization->GetText(uId)
#else
#define LOCAL_TEXT(uId, pcEnglish) pcEnglish
#endif

#if AOA_VERSION >= AOA_2_9_2
// One text.
struct SLocalText {
  unsigned int m_uId;  // LTEXT_*
  const char* m_pcText;
};

class CLocalization {
 public:
  CLocalization(DWORD dwLocale);
  const char* GetText(unsigned int uId);

  DWORD m_dwLocale;  // +0x0 LOCALE_*
};

extern CLocalization* g_pcLocalization;  // 0x5E6DE4 of 2.9.2
#endif

#endif
