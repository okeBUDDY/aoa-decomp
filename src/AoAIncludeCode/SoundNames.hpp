// The names of the sound files the game knows by number.
#ifndef SOUNDNAMES_HPP
#define SOUNDNAMES_HPP

#include "Str.hpp"

#define SOUND_NAMES 56
#define SOUND_NOT_FOUND 58  // Find's answer for any other name

class CSoundNames {
 public:
  int Find(CStr* pcName);  // 0x4C4920 its index, or SOUND_NOT_FOUND
  void GetNameByIndex(int iIndex, CStr* pcStr);  // 0x4C4960
};

#endif
