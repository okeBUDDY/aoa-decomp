// Original: AoAIncludeCode\KeyInfo.hpp (name assumed)
#ifndef KEYINFO_HPP
#define KEYINFO_HPP

#include "DataStream.hpp"
#include "Str.hpp"
#include "VarArray.hpp"

#define KEYINFO_MAGIC 0x61438000
#define KEYINFO_VERSION 2
#define KEYINFO_VERSION_BITS 0xFFF  // of the header; the rest is KEYINFO_MAGIC

#define MAXKEYDESCLEN 60

// The modifier bits of a key (CKeyMgr::m_byModifiers).
#define KEYMOD_ALT 0x01
#define KEYMOD_LCTRL 0x02
#define KEYMOD_RCTRL 0x04
#define KEYMOD_CTRL 0x06
#define KEYMOD_SHIFT 0x10
#define KEYMOD_EXTENDED 0x40

// The directions of a hat switch (CKeyInfo::SetHat)
#define HAT_UP 0x01
#define HAT_RIGHT 0x04
#define HAT_DOWN 0x10
#define HAT_LEFT 0x40

// Joystick button n, from 1 as in "Btn1" (CKeyInfo::m_uMask)
#define JOYBTN(n) (1 << ((n) - 1))
#define JOYBTN_COUNT 32

// SKeyData::byFlags
#define KEYFLAG_DOWN 0x01     // pressed
#define KEYFLAG_REPEATS 0x02  // repeats while the stick is held

// What CKeyInfo::Compare looks at
#define KEYCMP_KEY 0x01
#define KEYCMP_MODS 0x02
#define KEYCMP_JOYSTICK 0x04  // buttons and hats
#define KEYCMP_ACTION 0x08
#define KEYCMP_BINDING (KEYCMP_KEY | KEYCMP_MODS | KEYCMP_JOYSTICK)
#define KEYCMP_ALL (KEYCMP_BINDING | KEYCMP_ACTION)

// Persisted block: CKeyInfo writes/reads exactly sizeof(SKeyData) bytes.
struct SKeyData {
  char acDesc[MAXKEYDESCLEN];  // +0x00
  char cKey;                   // +0x3C
  unsigned char byMods;        // +0x3D
  unsigned char byFlags;       // +0x3E  KEYFLAG_..
  short sAction;               // +0x40 ACTION_..
  int iHeldTime;               // +0x44
  int iUnk48;                  // +0x48
};

class CKeyInfo {
 public:
  CKeyInfo(short sAction = 0);

  unsigned int IsHatMapped(long lIndex);
  bool Compare(const CKeyInfo& rcOther, unsigned char byFlags);
  static bool ModsMatch(unsigned char byWant, unsigned char byHave) {
    if (byWant & KEYMOD_CTRL) {
      if ((byHave & KEYMOD_CTRL) == KEYMOD_CTRL)
        byHave &= (byWant | (0xFF & ~KEYMOD_CTRL));
      return byWant == byHave;
    }
    return byWant == byHave;
  }
  bool Matches(char cKey, unsigned char byMods, short sAction);
  bool IsId(int iId);
  unsigned char GetChar() const { return m_sData.cKey; }
  void SetChar(unsigned char c) { m_sData.cKey = c; }
  void SetMods(unsigned char byMods) { m_sData.byMods = byMods; }
  int GetId() const { return m_iId; }
  unsigned short GetAction() const { return m_sData.sAction; }
  void SetHat(int i, unsigned char byDirs);  // HAT_.. together
  int GetHat(int i);
  void Press(unsigned int uTime);
  void Release(unsigned int uTime);
  void SetDescription(const CStr& rcText);
  const char* GetDescription() const { return m_sData.acDesc; }
  void Write(CDataStream& rcStream);
  void Read(CDataStream& rcStream);
  // take the key and modifiers of rcOther (placeholder name)
  void CopyBinding(const CKeyInfo& rcOther);  // 0x4B9AC0
  // everything but the number
  CKeyInfo& operator=(const CKeyInfo& rcOther);  // 0x4BE910
  // no key at all (placeholder name)
  void Unmap() {
    m_sData.cKey = 0;
    m_sData.byMods = 0;
    m_uMask = 0;
    for (unsigned int i = 0; i < 4; i++) SetHat(i, 0);
  }
  void SetRepeats(bool bOn) {
    if (bOn)
      m_sData.byFlags |= KEYFLAG_REPEATS;
    else
      m_sData.byFlags &= ~KEYFLAG_REPEATS;
  }
  unsigned int GetMask() const { return m_uMask; }
  void SetMask(unsigned int uMask) { m_uMask = uMask; }
  bool IsDown() const { return (m_sData.byFlags & KEYFLAG_DOWN) != 0; }

  SKeyData m_sData;                  // +0x00
  unsigned int m_uMask;              // +0x4C
  CVarArray<unsigned char> m_cHats;  // +0x50 the directions of each hat switch
  int m_iId;                         // +0x64
  unsigned int m_uDownTime;          // +0x68

  static int s_iNextId;  // 0x5D6BD0
};

#endif
