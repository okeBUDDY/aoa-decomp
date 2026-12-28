// The names of the sound files (0x4C4920-0x4C49C2). The original file name is
// not known.
#include "SoundNames.hpp"
#include "LogFile.hpp"
#include "Str.hpp"
#include "WinTypes.hpp"

// GLOBAL: AOA_2_8_0 0x5D97E0
const char* g_apcSoundNames[] = {"switch1.wav",
                                 "alarm1.wav",
                                 "missilefire1.wav",
                                 "missilealarm1.wav",
                                 "off1.wav",
                                 "collide2.wav",
                                 "impact1.wav",
                                 "beep1.wav",
                                 "back1.wav",
                                 "gun1.wav",
                                 "gun2.wav",
                                 "gun3.wav",
                                 "gun4.wav",
                                 "gun5.wav",
                                 "gun6.wav",
                                 "gun7.wav",
                                 "cannon1.wav",
                                 "warning1.wav",
                                 "laugh1.wav",
                                 "pikaspeech.wav",
                                 "gameoverman.wav",
                                 "knockeddown.wav",
                                 "closeencounter.wav",
                                 "abandonship.wav",
                                 "armwarheads.wav",
                                 "collision.wav",
                                 "covrfire.wav",
                                 "firing.wav",
                                 "lights.wav",
                                 "skull.wav",
                                 "mistake.wav",
                                 "homerhell.wav",
                                 "hell.wav",
                                 "cscheck.wav",
                                 "getout.wav",
                                 "ahhell.wav",
                                 "online.wav",
                                 "chime.wav",
                                 "main_event.wav",
                                 "primal1.wav",
                                 "gamegame.wav",
                                 "warp1.wav",
                                 "hitflag.wav",
                                 "alshorn.wav",
                                 "shipexplode.wav",
                                 "enginehit1.wav",
                                 "capture_pickup.wav",
                                 "all_your_base.wav",
                                 "ha_ha_ha.wav",
                                 "chess2.wav",
                                 "playgame.wav",
                                 "logoff.wav",
                                 "act_of_god.wav",
                                 "ash.wav",
                                 "docking.wav",
                                 "gasup.wav",
#if AOA_VERSION >= AOA_2_9_2
                                 "torpedo_fire.wav",
#endif
                                 ""};

// FUNCTION: AOA_2_8_0 0x4C4920
// ?Find@CSoundNames@@QAEHPAVCStr@@@Z
int CSoundNames::Find(CStr* pcName) {
  for (int i = 0; i < SOUND_NAMES; i++)
    if (pcName->Compare(g_apcSoundNames[i], true)) return i;
  return SOUND_NOT_FOUND;
}

// FUNCTION: AOA_2_8_0 0x4C4960
// ?GetNameByIndex@CSoundNames@@QAEXHPAVCStr@@@Z
void CSoundNames::GetNameByIndex(int iIndex, CStr* pcStr) {
  if (!pcStr) {
    g_cLog.Printf("WARNING ::GetNameByIndex null pcStr");
    return;
  }
  pcStr->Free();
  if (iIndex > 0 && iIndex < SOUND_NAMES) pcStr->Set(g_apcSoundNames[iIndex]);
}
