// The player's character of build 2.9.2, as the station sends and takes it.
#ifndef CHARACTER_HPP
#define CHARACTER_HPP

#include "TextLengths.hpp"
#include "WinTypes.hpp"

#define TRAIT_MAX 50  // of each kind that a character can have
#define GENDER_LEN 0x10
#define CHARACTER_POINTS 50.0f  // that a new character can spend

// A nation, a race, or something that a character can learn (0x28 bytes).
struct STraitEntry {
  char m_acName[NAME_LEN];  // +0x00
  DWORD m_dwId;             // +0x20
  unsigned int m_uCost;     // +0x24 in points
};

// One of the characters of an account (0x44 bytes).
struct SCharacterEntry {
  char m_acName[NAME_LEN];  // +0x00
  BYTE m_abUnused[0x24];    // +0x20
};

// The traits of one kind and their values.
struct STraitList {
  STraitEntry m_asTraits[TRAIT_MAX];  // +0x000
  float m_afValues[TRAIT_MAX];        // +0x7D0
};

#define ORGANIZATION_LEN 0xE0

// A character (0xA198 bytes).
struct SCharacter {
  char m_acName[OBJECT_NAME_LEN];           // +0x0000
  BYTE m_abUnusedA[4];                      // +0x0040
  char m_acRace[NAME_LEN];                  // +0x0044
  char m_acNation[NAME_LEN];                // +0x0064
  char m_acGender[GENDER_LEN];              // +0x0084
  char m_acOrganization[ORGANIZATION_LEN];  // +0x0094
  float m_fPoints;                          // +0x0174 not spent yet
  STraitList m_sSkills;                     // +0x0178
  STraitList m_sAttributes;                 // +0x0A10
  STraitList m_sPerks;                      // +0x12A8
  STraitList m_sBackgrounds;                // +0x1B40
  BYTE m_abUnusedB[0x7DC0];                 // +0x23D8
};

#define WARP_NAME_LEN 0x20
#define WARP_ARENA_NAME_LEN 0x24

// A place that a warp gate leads to (0x94 bytes).
struct SWarpTarget {
  char m_acName[WARP_NAME_LEN];         // +0x00
  DWORD m_dwArena;                      // +0x20
  char m_acArena[WARP_ARENA_NAME_LEN];  // +0x24
  char m_acPlace[WARP_NAME_LEN];        // +0x48
  char m_acNebulae[WARP_NAME_LEN];  // +0x68 the background there, "" to keep
                                    // ours
  float m_fX;                       // +0x88 where the ship comes out
  float m_fY;                       // +0x8C
  float m_fZ;                       // +0x90
};

#endif
