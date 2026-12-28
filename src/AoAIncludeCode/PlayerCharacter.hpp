// What a ship carries of the character that its player has made (build 2.9.2).
#ifndef PLAYERCHARACTER_HPP
#define PLAYERCHARACTER_HPP

#include "WinTypes.hpp"

#define PLAYER_CHARACTER_VALUES 36

class CPlayerCharacter {
 public:
  CPlayerCharacter();
  ~CPlayerCharacter();
  const DWORD* GetValues() const;
  void SetValues(const DWORD* pdwValues);

  DWORD m_adwUnused[PLAYER_CHARACTER_VALUES];  // +0x000 only cleared
  DWORD m_adwValues[PLAYER_CHARACTER_VALUES];  // +0x090
  bool m_bEmpty;                               // +0x120 SetValues clears it
};

#endif
