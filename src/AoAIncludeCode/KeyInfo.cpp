#line 2 "D:\\dv\\aoa\\src\\AoAIncludeCode\\KeyInfo.cpp"
#if AOA_VERSION >= AOA_2_9_2
#line 2 "C:\\dv\\aoa\\src\\AoAIncludeCode\\KeyInfo.cpp"
#endif
// Original: D:\dv\aoa\src\AoAIncludeCode\KeyInfo.cpp
#include "KeyInfo.hpp"
#include <string.h>

// GLOBAL: AOA_2_8_0 0x5D6BD0
int CKeyInfo::s_iNextId = 1;

// FUNCTION: AOA_2_8_0 0x4B9200
// ??0CKeyInfo@@QAE@F@Z
CKeyInfo::CKeyInfo(short sAction) {
  memset(&m_sData, 0, sizeof(m_sData));
  m_uDownTime = 0u;
  m_sData.sAction = sAction;
  m_uMask = 0u;
  m_iId = s_iNextId;
  s_iNextId++;
  m_cHats.SetSimpleCopy(true);
  m_cHats.SetSize(JOYHAT_COUNT);
  m_cHats.SetBytes();
}

// FUNCTION: AOA_2_8_0 0x4B92C0
// ?IsHatMapped@CKeyInfo@@QAEIJ@Z
unsigned int CKeyInfo::IsHatMapped(long lIndex) {
  if (lIndex >= (long)m_cHats.m_uCount) {
    g_cLog.Printf("Error (CKeyInfo::IsHatMapped) lIndex(%d) >= Max(%d)", lIndex,
                  m_cHats.m_uCount);
    return 0u;
  }
  if (lIndex < 0) {
    unsigned int uMask = 0u;
    for (unsigned int i = 0u; i < m_cHats.m_uCount; i++)
      if (m_cHats.m_pacList[i]) uMask |= 1u << i;
    return uMask;
  }
  if (m_cHats.m_pacList[lIndex]) return 1u << lIndex;
  return 0u;
}

// FUNCTION: AOA_2_8_0 0x4B9330
// ?Compare@CKeyInfo@@QAE_NABV1@E@Z
bool CKeyInfo::Compare(const CKeyInfo& rcOther, unsigned char byFlags) {
  if ((byFlags & KEYCMP_KEY) && m_sData.cKey != rcOther.m_sData.cKey)
    return false;
  if ((byFlags & KEYCMP_ACTION) && m_sData.sAction != rcOther.m_sData.sAction)
    return false;
  if (byFlags & KEYCMP_MODS) {
    unsigned char byOther = rcOther.m_sData.byMods;
    unsigned char byMine = m_sData.byMods;
    if ((byOther & KEYMOD_CTRL) && (byMine & KEYMOD_CTRL) == KEYMOD_CTRL)
      byMine &= (byOther | (0xFFu & ~KEYMOD_CTRL));
    if (byOther != byMine) return false;
  }
  if (byFlags & KEYCMP_JOYSTICK) {
    bool bMask = (m_uMask & rcOther.m_uMask) != 0u;
    bool bHats = true;
    for (unsigned int i = 0u; i < m_cHats.m_uCount; i++) {
      if (m_cHats.m_pacList[i] != rcOther.m_cHats.m_pacList[i]) {
        bHats = false;
        break;
      }
    }
    if (m_uMask != 0u && !bMask) return false;
    return bHats | bMask;
  }
  return true;
}

// FUNCTION: AOA_2_8_0 0x4B9400
// ?Matches@CKeyInfo@@QAE_NDEF@Z
bool CKeyInfo::Matches(char cKey, unsigned char byMods, short sAction) {
  if (m_sData.cKey == cKey && ModsMatch(byMods, m_sData.byMods) &&
      m_sData.sAction == sAction)
    return true;
  return false;
}

// FUNCTION: AOA_2_8_0 0x4B9450
// ?IsId@CKeyInfo@@QAE_NH@Z
bool CKeyInfo::IsId(int iId) { return iId == m_iId; }

// FUNCTION: AOA_2_8_0 0x4B9470
// ?SetHat@CKeyInfo@@QAEXHE@Z
void CKeyInfo::SetHat(int i, unsigned char byDirs) {
  m_cHats.m_pacList[i] = byDirs;
}

// FUNCTION: AOA_2_8_0 0x4B9490
// ?GetHat@CKeyInfo@@QAEHH@Z
int CKeyInfo::GetHat(int i) { return m_cHats.m_pacList[i]; }

// FUNCTION: AOA_2_8_0 0x4B94B0
// ?Press@CKeyInfo@@QAEXI@Z
void CKeyInfo::Press(unsigned int uTime) {
  if (m_uDownTime <= 0u) {
    m_uDownTime = uTime;
    m_sData.byFlags |= KEYFLAG_DOWN;
  }
  m_sData.iHeldTime = uTime - m_uDownTime;
}

// FUNCTION: AOA_2_8_0 0x4B94D0
// ?Release@CKeyInfo@@QAEXI@Z
void CKeyInfo::Release(unsigned int uTime) {
  if (m_sData.byFlags & KEYFLAG_DOWN) {
    m_sData.iHeldTime = uTime - m_uDownTime;
    m_uDownTime = 0u;
    m_sData.byFlags &= ~KEYFLAG_DOWN;
    return;
  }
  m_uDownTime = 0u;
}

// FUNCTION: AOA_2_8_0 0x4B9500
// ?SetDescription@CKeyInfo@@QAEXABVCStr@@@Z
void CKeyInfo::SetDescription(const CStr& rcText) {
#line 213
  AOA_ASSERT(rcText.GetLength() < MAXKEYDESCLEN);
  if (m_sData.acDesc != NULL) {
    if ((const char*)rcText != NULL)
      strcpy(m_sData.acDesc, rcText);
    else
      m_sData.acDesc[0] = '\0';
  }
}

// FUNCTION: AOA_2_8_0 0x4B9570
// ?Write@CKeyInfo@@QAEXAAVCDataStream@@@Z
void CKeyInfo::Write(CDataStream& rcStream) {
  rcStream.Write((uint32)(KEYINFO_MAGIC | KEYINFO_VERSION));
  rcStream.WriteData(&m_sData, sizeof(m_sData));
  rcStream.Write(m_uMask);
  rcStream.Write(m_cHats.m_uCount);
  rcStream.WriteData(m_cHats.m_pacList, m_cHats.m_uCount);
}

// FUNCTION: AOA_2_8_0 0x4B97E0
// ?Read@CKeyInfo@@QAEXAAVCDataStream@@@Z
void CKeyInfo::Read(CDataStream& rcStream) {
  uint32 uHeader;
  rcStream.Read(uHeader);
  if ((uHeader & ~KEYINFO_VERSION_BITS) != KEYINFO_MAGIC)
    rcStream.Rewind(sizeof(uHeader));
  rcStream.ReadData(&m_sData, sizeof(m_sData));
  if ((uHeader & KEYINFO_VERSION_BITS) >= KEYINFO_VERSION_BUTTONS)
    rcStream.Read(m_uMask);
  m_sData.iHeldTime = 0;
  m_uDownTime = 0u;
  if ((uHeader & KEYINFO_VERSION_BITS) >= KEYINFO_VERSION_HATS) {
    uint32 uCount;
    rcStream.Read(uCount);
    if (uCount != 0u) {
      m_cHats.SetSize(uCount);
      rcStream.ReadData(m_cHats.m_pacList, m_cHats.m_uCount);
    }
  }
}

// FUNCTION: AOA_2_8_0 0x4B9AC0
// ?CopyBinding@CKeyInfo@@QAEXABV1@@Z
void CKeyInfo::CopyBinding(const CKeyInfo& rcOther) {
  if (&rcOther != this) {
    m_sData.cKey = rcOther.m_sData.cKey;
    m_sData.byMods = rcOther.m_sData.byMods;
    SetMask(rcOther.GetMask());
    m_cHats = rcOther.m_cHats;
  }
}

// Template instantiations (Remove's copy in the exe, 0x4852D0, comes from
// UserListDx.cpp):
// TEMPLATE: AOA_2_8_0 0x4B9C10
// ?Add@?$CVarArray@E@@QAEIIPBE@Z
