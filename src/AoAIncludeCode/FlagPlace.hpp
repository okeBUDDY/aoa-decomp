// The flags of the offline arena.
#ifndef FLAGPLACE_HPP
#define FLAGPLACE_HPP

#include "TextLengths.hpp"

// The flags, one for each fight, and where they are, ending with "~".
struct SFlagPlace {
  struct SPos {
    float x, y, z;
  };  // no constructor, so that the list can be initialized

  char m_szName[NAME_LEN];
  SPos m_vPos;
};
extern SFlagPlace g_asFlags[];  // 0x5CD620 (AoAComm.cpp)

// places in g_asFlags, after the names of the flags: whom they call
#define FLAG_ONE_YM_KHTAT 0
#define FLAG_ONE_ZKOLE 1
#define FLAG_THREE_VERMOKS 2
#define FLAG_FOUR_MKULATS 3
#define FLAG_TWO_ZKOLE 4
#define FLAG_TWO_KAFIC 5
#define FLAG_THREE_YM_KHTAT 6
#define FLAG_THREE_VASA_CHOVO 7
#define FLAG_TWO_NAROCH 8

#endif
