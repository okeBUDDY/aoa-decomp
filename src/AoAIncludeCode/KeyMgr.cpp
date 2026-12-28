#line 2 "D:\\dv\\aoa\\src\\AoAIncludeCode\\KeyMgr.cpp"
#if AOA_VERSION >= AOA_2_9_2
#line 2 "C:\\dv\\aoa\\src\\AoAIncludeCode\\KeyMgr.cpp"
#endif
// Original: AoAIncludeCode\KeyMgr.cpp (input key bindings and DirectInput
// state).

// the headers below need these first
#include "Str.hpp"
#include "WinTypes.hpp"

#include "AoAAssert.hpp"
#include "GameWndMgr.hpp"
#include "GfxTxtWin.hpp"
#include "GfxWinTable.hpp"
#include "KeyActions.hpp"
#include "KeyInfo.hpp"
#include "KeyMgr.hpp"
#include "PtrDList.hpp"
#include "StrParser.hpp"
#include "Timer.hpp"
#include "WinDropList.hpp"
#include "WinMgr.hpp"

// The lParam of a key message
#define KEYDATA_EXTENDED_SHIFT 24
#define KEYDATA_FLAGS_SHIFT 16  // of the KF_.. bits
#define KEYDATA_REPEAT_MASK 0xFF
#define FIRST_PRESS 1u  // the repeat count of a key that wasn't down before

#define KEYSTATE_TOGGLED 1  // GetKeyState: the lock of the key is on
#define MAP_KEY_TO_CHAR 2u  // MapVirtualKey: from a key to its character
#define BUTTON_TEXT_LEN 0x10u

// whether a character is the virtual key code of its own key
inline bool IsKeyChar(unsigned char c) {
  return (c >= '0' && c <= '9') || (c >= 'A' && c <= 'Z');
}

// The places in the names of keys: "F12", "Num_7", "Btn3", "Hat1-R"
#define F_KEY_NAME_LEN 3u
#define F_KEY_LIMIT 24u  // F24 itself is not taken
#define NUM_KEY_DIGIT_POS 4
#define BTN_NUMBER_POS 3
#define HAT_NUMBER_POS 3
#define HAT_SIDE_POS 5
#define LAST_DIGIT 9u
#define MAX_ACTIONS 300u  // room for actions that somebody waits for

// FUNCTION: AOA_2_8_0 0x4B9D30
// ??0CKeyMgr@@QAE@XZ
#if AOA_VERSION >= AOA_2_9_2
CKeyMgr::CKeyMgr() : m_cListeners(true), m_cJoyKey(0) {
#else
CKeyMgr::CKeyMgr() : m_cJoyKey(0) {
#endif
  m_byModifiers = 0u;
  m_byUnused = 0u;
  m_pcHelpWin = NULL;
  m_pcHelpBox = NULL;
  m_bKeyDown = false;
  ReadLockKeys();
  m_byLastChar = 0u;
  m_cTypedChar = 0;
  SetActionCount(MAX_ACTIONS);
  CKeyEvents& rcUp = m_cUp;
  CKeyEvents& rcDown = m_cDown;
  rcUp.m_bUniqueIDs = true;
  rcDown.m_bUniqueIDs = true;
  RestoreDefaults();
#if AOA_VERSION >= AOA_2_9_2
  // GUESS: as in ReadLockKeys; which calls are expanded shows how much
  if (false)
    g_cLog.Printf("KeyMgr: mods[%x] down[%d] char[%x] typed[%x] unused[%x]",
                  m_byModifiers, m_bKeyDown, m_byLastChar, m_cTypedChar,
                  m_byUnused);
#endif
}

// The compiler makes the destructor: it does not set the vtables again.
// FUNCTION: AOA_2_8_0 0x4B9F90
// ??1CKeyMgr@@UAE@XZ

// FUNCTION: AOA_2_8_0 0x4BA240
// ?ReadLockKeys@CKeyMgr@@QAEXXZ
void CKeyMgr::ReadLockKeys() {
  m_byCapsLock = (unsigned char)(GetKeyState(VK_CAPITAL) & KEYSTATE_TOGGLED);
  m_byScrollLock = (unsigned char)(GetKeyState(VK_SCROLL) & KEYSTATE_TOGGLED);
  m_byNumLock = (unsigned char)(GetKeyState(VK_NUMLOCK) & KEYSTATE_TOGGLED);
  m_byModifiers = 0u;
  m_cJoyKey.SetMods(0u);
#if AOA_VERSION >= AOA_2_9_2
  // GUESS: the constructor calls this function where the shorter text would be
  // expanded, so there was more here that leaves no code, like the logs that
  // other files of this build have switched off. The text is ours.
  if (false)
    g_cLog.Printf("Lock keys: caps[%d] scroll[%d] num[%d] mods[%x] char[%x]",
                  m_byCapsLock, m_byScrollLock, m_byNumLock, m_byModifiers,
                  m_byLastChar);
#endif
}

// FUNCTION: AOA_2_8_0 0x4BA290
// ?ReleaseAllKeys@CKeyMgr@@QAEXXZ
void CKeyMgr::ReleaseAllKeys() {
  m_cDown.RemoveAll();
  for (CPtrDNode<CKeyInfo>* pcNode = m_cHeld.m_pcFirstNode; pcNode;
       pcNode = pcNode->m_pcNext)
    m_cUp.Add(pcNode->m_pcItem, false);
  PressCharKeys();
}

// FUNCTION: AOA_2_8_0 0x4BA380
// ?SetJoyState@CKeyMgr@@QAEXPBUSJoyState@@@Z
void CKeyMgr::SetJoyState(const SJoyState* psState) {
  bool bInUse = false;  // a button is down or the first hat is off its center
  if (!(m_sJoy == *psState)) {
    m_sJoy = *psState;
    m_cJoyKey.m_uMask = m_sJoy.m_dwButtons;
    for (unsigned int i = 0u; i < JOYHAT_COUNT; i++)
      m_cJoyKey.SetHat(i, m_sJoy.m_abHats[i]);
    UpdateJoyKeys(false);
    bInUse = m_sJoy.m_dwButtons != 0u || m_sJoy.m_abHats[0];
  } else
    UpdateJoyKeys(true);
  if (bInUse) ShowHeldKeys();
  SendKeys();
}

// FUNCTION: AOA_2_8_0 0x4BA440
// ?UpdateJoyKeys@CKeyMgr@@QAEX_N@Z
void CKeyMgr::UpdateJoyKeys(bool bSame) {
  CPtrDNode<CKeyInfo>* pcNode = m_cHeld.GetFirstNode();
  if (!bSame) {
    for (; pcNode; pcNode = pcNode->GetNext()) {
      CKeyInfo* pcKey = pcNode->GetItem();
      bool bOff = !pcKey->Compare(m_cJoyKey, KEYCMP_MODS | KEYCMP_JOYSTICK);
      if (pcKey->m_sData.cKey == 0 && pcKey->IsDown() && bOff)
        if (pcKey) m_cUp.AddOnce(pcKey);
    }
  }
  if (m_cJoyKey.m_uMask || m_cJoyKey.IsHatMapped(JOYHAT_ANY)) {
    for (pcNode = m_acCharKeys[0].GetFirstNode(); pcNode;
         pcNode = pcNode->GetNext()) {
      CKeyInfo* pcKey = pcNode->GetItem();
      if (pcKey->m_sData.cKey == 0 &&
          pcKey->Compare(m_cJoyKey, KEYCMP_MODS | KEYCMP_JOYSTICK)) {
        if ((((pcKey->m_sData.byFlags >> KEYFLAG_REPEATS_SHIFT) & bSame) &
             1u) ||
            !(pcKey->m_sData.byFlags & KEYFLAG_DOWN))
          if (pcKey) m_cDown.AddOnce(pcKey);
      }
    }
  }
}

// Follows the keyboard messages of Windows: which modifiers are held and which
// key was pressed last.
// FUNCTION: AOA_2_8_0 0x4BA580
// ?OnMessage@CKeyMgr@@QAEXIIJ@Z
void CKeyMgr::OnMessage(UINT uMsg, WPARAM wParam, LPARAM lParam) {
  m_byLastChar = 0u;
  m_cTypedChar = 0;
  if (uMsg == WM_CHAR) {
    if (!(m_byModifiers & (KEYMOD_CTRL | KEYMOD_ALT)))
      m_cTypedChar = (char)wParam;
    return;
  }
  MapVirtualKey(wParam, MAP_KEY_TO_CHAR);  // nothing uses the result
  // the right Ctrl and Alt keys are extended keys
  bool bExtended = ((DWORD)lParam >> KEYDATA_EXTENDED_SHIFT) & 1u;
  if (bExtended)
    m_byModifiers |= KEYMOD_EXTENDED;
  else
    m_byModifiers &= ~KEYMOD_EXTENDED;
  unsigned char byKey = (unsigned char)wParam;
  if (uMsg == WM_SYSKEYUP) {
    if (byKey != VK_SHIFT)
      m_bKeyDown = false;
    else
      m_byModifiers &= ~KEYMOD_SHIFT;
    if (!(lParam & (KF_ALTDOWN << KEYDATA_FLAGS_SHIFT)))
      m_byModifiers &= ~KEYMOD_ALT;
  } else if (uMsg == WM_SYSKEYDOWN) {
    if (lParam & (KF_ALTDOWN << KEYDATA_FLAGS_SHIFT))
      m_byModifiers |= KEYMOD_ALT;
    if (byKey == VK_SHIFT)
      m_byModifiers |= KEYMOD_SHIFT;
    else
      m_bKeyDown = true;
  } else if (uMsg == WM_KEYUP) {
    switch (byKey) {
      case VK_CAPITAL:
        m_byCapsLock = 0u;
        break;
      case VK_NUMLOCK:
        m_byNumLock = 0u;
        break;
      case VK_MENU:
        m_byModifiers &= ~KEYMOD_ALT;
        break;
      case VK_CONTROL:
        if (bExtended)
          m_byModifiers &= ~KEYMOD_RCTRL;
        else
          m_byModifiers &= ~KEYMOD_LCTRL;
        break;
      case VK_SHIFT:
        m_byModifiers &= ~KEYMOD_SHIFT;
        break;
      case VK_SCROLL:
        m_byScrollLock = 0u;
      default:
        m_bKeyDown = false;
        break;
    }
  } else if (uMsg == WM_KEYDOWN) {
    switch (byKey) {
      case VK_MENU:
        m_byModifiers |= KEYMOD_ALT;
        break;
      case VK_CONTROL:
        if (bExtended)
          m_byModifiers |= KEYMOD_RCTRL;
        else
          m_byModifiers |= KEYMOD_LCTRL;
        break;
      case VK_SHIFT:
        m_byModifiers |= KEYMOD_SHIFT;
        break;
      case VK_CAPITAL:
        m_byCapsLock = 1u;
        break;
      case VK_NUMLOCK:
        m_byNumLock = 1u;
        break;
      case VK_SCROLL:
        m_byScrollLock = 1u;
      default:
        m_bKeyDown = true;
        break;
    }
  }
  // a modifier may change what the joystick's buttons do; other keys are noted
  // as the last one
  m_cJoyKey.m_sData.byMods = m_byModifiers;
  unsigned int uRepeat = lParam & KEYDATA_REPEAT_MASK;
  switch (byKey) {
    case VK_SHIFT:
    case VK_CONTROL:
    case VK_MENU:
      if (uRepeat == FIRST_PRESS) UpdateJoyKeys(false);
      break;
    case VK_CAPITAL:
    case VK_NUMLOCK:
      break;
    default:
      m_byLastChar = byKey;
      break;
  }
  m_cJoyKey.SetChar(m_byLastChar);
  if (m_bKeyDown && uRepeat == FIRST_PRESS && m_byLastChar != VK_RETURN)
    ShowHeldKeys();
}

#if AOA_VERSION >= AOA_2_9_2
// FUNCTION: AOA_2_9_2 0x4B7D90
// ?AddListener@CKeyMgr@@QAEXPAVIKeyNotify@@@Z
void CKeyMgr::AddListener(IKeyNotify* pcListener) {
  if (!pcListener) return;
  for (unsigned int i = 0u; i < m_cListeners.GetCount(); i++)
    if (m_cListeners[i] == pcListener) return;
  m_cListeners.Add(pcListener);
}
#endif

// FUNCTION: AOA_2_8_0 0x4BA990
// ?PressCharKeys@CKeyMgr@@QAEPAVCKeyInfo@@XZ
CKeyInfo* CKeyMgr::PressCharKeys() {
  if (m_byLastChar == 0u) return NULL;
  CKeyInfo* pcFirst = NULL;
  if (m_cJoyKey.m_sData.cKey == 0) return NULL;
  if (m_bKeyDown) {
    for (CPtrDNode<CKeyInfo>* pcNode = m_acCharKeys[m_byLastChar].m_pcFirstNode;
         pcNode; pcNode = pcNode->m_pcNext) {
      CKeyInfo* pcKey = pcNode->m_pcItem;
      if (pcKey->Compare(m_cJoyKey, KEYCMP_KEY | KEYCMP_MODS)) {
        if (pcFirst == NULL) pcFirst = pcKey;
        if (pcKey) m_cDown.AddOnce(pcKey);
      }
    }
  }
  return pcFirst;
}

// FUNCTION: AOA_2_8_0 0x4BAA60
// ?SendKeys@CKeyMgr@@QAEXXZ
void CKeyMgr::SendKeys() {
  unsigned int uNow = g_pcTime->Now();
  CPtrDNode<CKeyInfo>* pcNode;
  if (!m_bKeyDown) {
    for (pcNode = m_cHeld.GetFirstNode(); pcNode; pcNode = pcNode->GetNext()) {
      CKeyInfo* pcKey = pcNode->GetItem();
      if (pcKey->m_sData.cKey != 0 &&
          pcKey->m_sData.cKey == m_cJoyKey.m_sData.cKey && pcKey->IsDown())
        if (pcKey) m_cUp.AddOnce(pcKey);
    }
  }
  for (pcNode = m_cUp.GetFirstNode(); pcNode; pcNode = pcNode->GetNext())
    OnKey(uNow, pcNode->GetItem(), false);
  for (pcNode = m_cDown.GetFirstNode(); pcNode; pcNode = pcNode->GetNext())
    OnKey(uNow, pcNode->GetItem(), true);
  m_byModifiers &= ~KEYMOD_EXTENDED;
  m_cJoyKey.m_sData.byMods = m_byModifiers;
  m_cUp.RemoveAll();
  m_cDown.RemoveAll();
}

// FUNCTION: AOA_2_8_0 0x4BACC0
// ?OnKey@CKeyMgr@@QAEXIPAVCKeyInfo@@_N@Z
void CKeyMgr::OnKey(unsigned int uTime, CKeyInfo* pcKey, bool bDown) {
  IKeyNotify* pcNotify =
      m_cNotifyArray.m_pacList[(unsigned short)pcKey->m_sData.sAction].pcNotify;
  if (bDown) {
#if AOA_VERSION >= AOA_2_9_2
    for (unsigned int i = 0u; i < m_cListeners.GetCount(); i++)
      m_cListeners[i]->OnAnyKeyDown(pcKey->GetChar());
#endif
    pcKey->Press(uTime);
    if (!m_cHeld.FindNode(pcKey)) m_cHeld.Add(pcKey, false);
    if (pcNotify) pcNotify->OnKeyDown(pcKey);
  } else if (pcKey->m_sData.byFlags & KEYFLAG_DOWN) {
    pcKey->Release(uTime);
    CPtrDNode<CKeyInfo>* pcNode = m_cHeld.FindNode(pcKey);
    if (pcNode) delete pcNode;
    if (pcNotify) pcNotify->OnKeyUp(pcKey);
  }
}

// FUNCTION: AOA_2_8_0 0x4BAD70
// ?AddKey@CKeyMgr@@QAEPAVCKeyInfo@@ABV2@@Z
CKeyInfo* CKeyMgr::AddKey(const CKeyInfo& rcKey) {
  CKeyInfo* pcKey = m_pcKeys->AddKey(rcKey);
  if (pcKey) {
    AddToChar(pcKey);
    m_cAllKeys.Add(pcKey, false);
    NotifyViews(KEYVIEW_ADDED, (int)pcKey);
  }
  return pcKey;
}

// FUNCTION: AOA_2_8_0 0x4BAFD0
// ?AddCharKey@CKeyMgr@@QAEPAVCKeyInfo@@FPBDEE@Z
CKeyInfo* CKeyMgr::AddCharKey(short sAction, const char* pcDesc,
                              unsigned char cKey, unsigned char byMods) {
  CKeyInfo* pcKey = m_pcKeys->AddCharKey(sAction, pcDesc, cKey, byMods);
  if (pcKey) LinkKey(pcKey);
  return pcKey;
}

// FUNCTION: AOA_2_8_0 0x4BB1A0
// ?AddButtonKey@CKeyMgr@@QAEPAVCKeyInfo@@FPBDIEE@Z
CKeyInfo* CKeyMgr::AddButtonKey(short sAction, const char* pcDesc,
                                unsigned int uMask, unsigned char byMods,
                                unsigned char byFlags) {
  CKeyInfo* pcKey =
      m_pcKeys->AddButtonKey(sAction, pcDesc, uMask, byMods, byFlags);
  if (pcKey) LinkJoyKey(pcKey);
  return pcKey;
}

// FUNCTION: AOA_2_8_0 0x4BB360
// ?AddHatKey@CKeyMgr@@QAEPAVCKeyInfo@@FPBDHEEE@Z
CKeyInfo* CKeyMgr::AddHatKey(short sAction, const char* pcDesc, int iHat,
                             unsigned char byDirs, unsigned char byMods,
                             unsigned char byFlags) {
  CKeyInfo* pcKey =
      m_pcKeys->AddHatKey(sAction, pcDesc, iHat, byDirs, byMods, byFlags);
  if (pcKey) LinkJoyKey(pcKey);
  return pcKey;
}

// FUNCTION: AOA_2_8_0 0x4BB530
// ?BindKey@CKeyMgr@@QAEPAVCKeyInfo@@HPAV2@@Z
CKeyInfo* CKeyMgr::BindKey(int iKeyId, CKeyInfo* pcDefault) {
  CKeyInfo* pcMatchKey = FindById(iKeyId);
#line LINE_IN(620, 620, 643)
  AOA_ASSERT(pcMatchKey);
  unsigned char cOld = pcMatchKey->m_sData.cKey;
  CKeyInfo* pcSame = m_pcKeys->BindKey(iKeyId, *pcDefault);
  if (cOld != (unsigned char)pcDefault->m_sData.cKey) {
    CPtrDNode<CKeyInfo>* pcNode = m_acCharKeys[cOld].FindNode(pcMatchKey);
    if (pcNode) pcNode->DeleteNode();
    AddChar(pcDefault->m_sData.cKey, pcMatchKey);
  }
  NotifyViews(KEYVIEW_CHANGED, (int)pcMatchKey);
  return pcSame;
}

// FUNCTION: AOA_2_8_0 0x4BB800
// ?FindSame@CKeyMgr@@QAEHPAVCKeyInfo@@HPAV?$CVarArray@PAVCKeyInfo@@@@@Z
int CKeyMgr::FindSame(CKeyInfo* pcKey, int iFlags,
                      CVarArray<CKeyInfo*>* pcFound) {
  if (pcFound) pcFound->Remove(-1, -1);
  int iCount = 0;
  for (CKeyNode* pcNode = m_pcKeys->GetFirstNode(); pcNode;
       pcNode = pcNode->m_pcNext) {
    if (pcNode->GetItem()->Compare(*pcKey, (unsigned char)iFlags)) {
      iCount++;
      if (pcFound) pcFound->Add(pcNode->GetItem());
    }
  }
  return iCount;
}

// FUNCTION: AOA_2_8_0 0x4BB960
// ?UnmapKey@CKeyMgr@@QAEXPAVCKeyInfo@@@Z
void CKeyMgr::UnmapKey(CKeyInfo* pcKey) {
  if (pcKey) {
    CKeyInfo* pcFound = m_pcKeys->UnmapKey(pcKey);
    if (pcFound) NotifyViews(KEYVIEW_CHANGED, (int)pcFound);
  }
}

// FUNCTION: AOA_2_8_0 0x4BBB30
// ?RemoveKey@CKeyMgr@@QAEXPAVCKeyInfo@@@Z
void CKeyMgr::RemoveKey(CKeyInfo* pcKey) {
  if (pcKey) {
    CPtrDNode<CKeyInfo>* pcNode = m_cAllKeys.FindNode(pcKey);
    if (pcNode) {
      NotifyViews(KEYVIEW_REMOVED, (int)pcNode->GetItem());
      pcNode->DeleteNode();
    }
    pcNode = m_acCharKeys[(unsigned char)pcKey->m_sData.cKey].FindNode(pcKey);
    if (pcNode) pcNode->DeleteNode();
    m_pcKeys->RemoveKey(pcKey);
  }
}

// FUNCTION: AOA_2_8_0 0x4BBCA0
// ?ListFireGroupKeys@CKeyMgr@@QAEXPAVCGfxWinTable@@@Z
void CKeyMgr::ListFireGroupKeys(CGfxWinTable* pcTable) {
  pcTable->RemoveRows();
  CStr cText((unsigned int)LINE_LEN, true);
  int iRow = 0;
  for (CPtrDNode<CKeyInfo>* pcNode = m_cAllKeys.GetFirstNode(); pcNode;
       pcNode = pcNode->GetNext()) {
    CKeyInfo* pcKey = pcNode->GetItem();
    int iAction = pcKey->GetAction();
    if (iAction >= ACTION_FIRE_GROUP_1 && iAction <= ACTION_FIRE_GROUP_6) {
      cText.Empty();
      pcTable->SetCell(0, iRow, pcKey->m_sData.acDesc, (unsigned long)pcKey);
      pcTable->SetRowData(iRow, (unsigned long)pcKey);
      iRow++;
    }
  }
}

// Describe pcKey, or the keys held now if it is NULL.
// FUNCTION: AOA_2_8_0 0x4BBD70
// ?KeyToText@CKeyMgr@@QAE_NPAVCStr@@PAVCKeyInfo@@@Z
bool CKeyMgr::KeyToText(CStr* pcText, CKeyInfo* pcKey) {
  unsigned char byKey = 0u;
  unsigned char byMods;
  unsigned int uButtons;
  bool bHats = false;
  // the given key, or what is pressed right now
  if (pcKey) {
    uButtons = pcKey->m_uMask;
    byMods = pcKey->m_sData.byMods;
    bHats = pcKey->IsHatMapped(JOYHAT_ANY) > 0u;
    if (uButtons == 0u && !bHats) byKey = pcKey->GetChar();
  } else {
    uButtons = m_sJoy.m_dwButtons;
    byMods = m_byModifiers;
    for (unsigned int i = 0u; i < JOYHAT_COUNT; i++)
      bHats |= m_sJoy.m_abHats[i] != 0u;
    if (uButtons == 0u && !bHats) {
      if (m_bKeyDown)
        byKey = m_byLastChar;
      else
        byKey = 0u;
    }
  }
  // a key that only changes others has no text of its own
  switch (byKey) {
    case 0u:
      if (uButtons != 0u || bHats) break;
    case VK_SHIFT:
    case VK_CONTROL:
    case VK_MENU:
    case VK_CAPITAL:
    case VK_NUMLOCK:
      return false;
  }
  // the keys that are held with it
  if (byMods & KEYMOD_ALT) *pcText += "Alt + ";
  if (byMods & KEYMOD_SHIFT) *pcText += "Shift + ";
  if ((byMods & KEYMOD_LCTRL) && (byMods & KEYMOD_RCTRL))
    *pcText += "Ctrl + ";
  else if (byMods & KEYMOD_LCTRL)
    *pcText += "LCtrl + ";
  else if (byMods & KEYMOD_RCTRL)
    *pcText += "RCtrl + ";
  // the key itself
  if (byKey) {
    if (IsKeyChar(byKey))
      pcText->Format("%s%c", pcText->Str(), byKey);
    else if (byKey >= VK_F1 && byKey <= VK_F24)
      pcText->Format("%sF%d", pcText->Str(), byKey - VK_F1 + 1u);
    else if (byKey >= VK_NUMPAD0 && byKey <= VK_NUMPAD9)
      pcText->Format("%sNum_%d", pcText->Str(), byKey - VK_NUMPAD0);
    else if (byMods & KEYMOD_EXTENDED) {
      switch (byKey) {
        case VK_DIVIDE:
          *pcText += "Num_/";
          break;
        case VK_RWIN:
          *pcText += "RWin";
          break;
        case VK_LWIN:
          *pcText += "LWin";
          break;
        case VK_APPS:
          // the original's slip: this drops the held keys
          *pcText = "AppMenu";
          break;
        case VK_PRIOR:
          *pcText += "PageUp";
          break;
        case VK_NEXT:
          *pcText += "PageDown";
          break;
        case VK_END:
          *pcText += "End";
          break;
        case VK_HOME:
          *pcText += "Home";
          break;
        case VK_LEFT:
          *pcText += "Left_Arrow";
          break;
        case VK_UP:
          *pcText += "Up_Arrow";
          break;
        case VK_RIGHT:
          *pcText += "Right_Arrow";
          break;
        case VK_DOWN:
          *pcText += "Down_Arrow";
          break;
        case VK_RETURN:
          *pcText += "Num_Enter";
          break;
        case VK_INSERT:
          *pcText += "Insert";
          break;
        case VK_DELETE:
          *pcText += "Delete";
          break;
        default:
          *pcText += "*eUnk*";
          return false;
      }
    } else {
      switch (byKey) {
        case VK_ESCAPE:
          *pcText += "ESC";
          break;
        case VK_PAUSE:
          *pcText += "Pause";
          break;
        case VK_SCROLL:
          *pcText += "Scroll_Lock";
          break;
        case VK_OEM_3:
          *pcText += "~";
          break;
        case VK_OEM_MINUS:
          *pcText += "-";
          break;
        case VK_OEM_PLUS:
          *pcText += "=";
          break;
        case VK_OEM_5:
          *pcText += "\\";
          break;
        case VK_BACK:
          *pcText += "Backspace";
          break;
        case VK_TAB:
          *pcText += "Tab";
          break;
        case VK_OEM_4:
          *pcText += "[";
          break;
        case VK_OEM_6:
          *pcText += "]";
          break;
        case VK_OEM_1:
          *pcText += ";";
          break;
        case VK_OEM_7:
          *pcText += "'";
          break;
        case VK_RETURN:
          *pcText += "Enter";
          break;
        case VK_OEM_COMMA:
          *pcText += ",";
          break;
        case VK_OEM_PERIOD:
          *pcText += ".";
          break;
        case VK_OEM_2:
          *pcText += "/";
          break;
        case VK_SPACE:
          *pcText += "Spacebar";
          break;
        case VK_PRINT:
          *pcText += "PrintScrn";
          break;
        case VK_MULTIPLY:
          *pcText += "Num_*";
          break;
        case VK_SUBTRACT:
          *pcText += "Num_-";
          break;
        case VK_ADD:
          *pcText += "Num_+";
          break;
        case VK_HOME:
          *pcText += "Num_Home";
          break;
        case VK_UP:
          *pcText += "Num_Up_Arrow";
          break;
        case VK_PRIOR:
          *pcText += "Num_PageUp";
          break;
        case VK_LEFT:
          *pcText += "Num_Left_Arrow";
          break;
        case VK_CLEAR:
          *pcText += "Num_Empty";
          break;
        case VK_RIGHT:
          *pcText += "Num_Right_Arrow";
          break;
        case VK_END:
          *pcText += "Num_End";
          break;
        case VK_DOWN:
          *pcText += "Num_Down_Arrow";
          break;
        case VK_NEXT:
          *pcText += "Num_PageDown";
          break;
        case VK_INSERT:
          *pcText += "Num_Insert";
          break;
        case VK_DELETE:
          *pcText += "Num_Delete";
          break;
        case VK_DECIMAL:
          *pcText += "Num_.";
          break;
        default:
          *pcText += "*Unk*";
          return false;
      }
    }
  }
  // the buttons of the joystick
  if (uButtons) {
    if (byKey && !IsStrEmpty(*pcText)) *pcText += " + ";
    CStr cButton(BUTTON_TEXT_LEN);
    bool bAny = false;
    for (int i = 0; i < JOYBTN_COUNT; i++) {
      if (uButtons & (1u << i)) {
        if (bAny) *pcText += " + ";
        cButton.Format("Btn%d", i + 1);
        *pcText += cButton;
        bAny = true;
      }
    }
  }
  // and its hats; of each only one direction is written
  if (bHats) {
    if ((byKey || uButtons) && !IsStrEmpty(*pcText)) *pcText += " + ";
    for (unsigned int i = 0u; i < JOYHAT_COUNT; i++) {
      int iDirs = pcKey ? pcKey->GetHat(i) : m_sJoy.m_abHats[i];
      CStr cHat;
      cHat.Format("Hat%d-", i);
      if (iDirs & HAT_UP) {
        *pcText += cHat;
        *pcText += "Up";
      } else if (iDirs & HAT_RIGHT) {
        *pcText += cHat;
        *pcText += "Right";
      } else if (iDirs & HAT_DOWN) {
        *pcText += cHat;
        *pcText += "Down";
      } else if (iDirs & HAT_LEFT) {
        *pcText += cHat;
        *pcText += "Left";
      }
    }
  }
  return true;
}

// Turns a text into capitals.
static inline void MakeUpper(CStr& rcText) {
  if (rcText.m_pcStr != 0) strupr(rcText.m_pcStr);
}

// Reads a key from its text in the key file, such as "Ctrl+Num_5".
// FUNCTION: AOA_2_8_0 0x4BD190
// ?TextToKey@CKeyMgr@@QAE_NPAVCStr@@PAVCKeyInfo@@@Z
bool CKeyMgr::TextToKey(CStr* pcText, CKeyInfo* pcKey) {
  CStrParser cParser;
  cParser.SetSeparators("+ \n");
  cParser.SetText(pcText->Str());
  pcKey->m_sData.cKey = 0;
  pcKey->m_uMask = 0u;
  pcKey->m_sData.byMods = 0u;
  if (cParser.GetWordCount() == 0u) return false;
  g_cLog.Printf("TextToKey: Input[%s]", pcText->Str());
  CStr cWord((unsigned int)NAME_LEN);
  // each word is a key that is held, a key, a button or a hat
  for (unsigned int i = 0u; i < cParser.GetWordCount(); i++) {
    unsigned char byKey;
    cParser.GetWord(cWord, i);
    MakeUpper(cWord);
    if (cWord.Compare("Alt", false))
      pcKey->m_sData.byMods |= KEYMOD_ALT;
    else if (cWord.Compare("Shift", false))
      pcKey->m_sData.byMods |= KEYMOD_SHIFT;
    else if (cWord.Compare("Ctrl", false))
      pcKey->m_sData.byMods |= KEYMOD_CTRL;
    else if (cWord.Compare("LCtrl", false))
      pcKey->m_sData.byMods |= KEYMOD_LCTRL;
    else if (cWord.Compare("RCtrl", false))
      pcKey->m_sData.byMods |= KEYMOD_RCTRL;
    else if (cWord.GetLength() == 1u && IsKeyChar(byKey = cWord.Str()[0]))
      pcKey->SetChar(byKey);
    else if (cWord.GetLength() <= F_KEY_NAME_LEN &&
             ((byKey = cWord.Str()[0]) == 'F' || byKey == 'f') &&
             (byKey = (unsigned char)atoi(cWord.Str() + 1)) < F_KEY_LIMIT &&
             byKey > 0u)
      pcKey->SetChar(byKey + VK_F1 - 1u);
    else {
      // digits of the number pad, and its two keys that send an extended code
      bool bFound = false;
      if (cWord.CompareWild("Num_*", false)) {
        char cKey = cWord.Str()[NUM_KEY_DIGIT_POS];
        byKey = (unsigned char)atoi(cWord.Str() + NUM_KEY_DIGIT_POS);
        if (byKey == 0u) {
          if (cKey == '0') {
            pcKey->SetChar(VK_NUMPAD0);
            bFound = true;
          }
        } else if (byKey <= LAST_DIGIT) {
          pcKey->SetChar(byKey + VK_NUMPAD0);
          bFound = true;
        }
        if (!bFound && cKey == '/') {
          pcKey->SetChar(VK_DIVIDE);
          pcKey->m_sData.byMods |= KEYMOD_EXTENDED;
          bFound = true;
        }
        if (!bFound && cWord.Compare("Num_Enter", false)) {
          pcKey->SetChar(VK_RETURN);
          pcKey->m_sData.byMods |= KEYMOD_EXTENDED;
          bFound = true;
        }
      }
      if (bFound) continue;
      // keys that send an extended code
      if (cWord.Compare("RWin", false)) {
        pcKey->SetChar(VK_RWIN);
        pcKey->m_sData.byMods |= KEYMOD_EXTENDED;
      } else if (cWord.Compare("LWin", false)) {
        pcKey->SetChar(VK_LWIN);
        pcKey->m_sData.byMods |= KEYMOD_EXTENDED;
      } else if (cWord.Compare("AppMenu", false)) {
        pcKey->SetChar(VK_APPS);
        pcKey->m_sData.byMods |= KEYMOD_EXTENDED;
      } else if (cWord.Compare("PageUp", false)) {
        pcKey->SetChar(VK_PRIOR);
        pcKey->m_sData.byMods |= KEYMOD_EXTENDED;
      } else if (cWord.Compare("PageDown", false)) {
        pcKey->SetChar(VK_NEXT);
        pcKey->m_sData.byMods |= KEYMOD_EXTENDED;
      } else if (cWord.Compare("End", false)) {
        pcKey->SetChar(VK_END);
        pcKey->m_sData.byMods |= KEYMOD_EXTENDED;
      } else if (cWord.Compare("Home", false)) {
        pcKey->SetChar(VK_HOME);
        pcKey->m_sData.byMods |= KEYMOD_EXTENDED;
      } else if (cWord.Compare("Left_Arrow", false)) {
        pcKey->SetChar(VK_LEFT);
        pcKey->m_sData.byMods |= KEYMOD_EXTENDED;
      } else if (cWord.Compare("Up_Arrow", false)) {
        pcKey->SetChar(VK_UP);
        pcKey->m_sData.byMods |= KEYMOD_EXTENDED;
      } else if (cWord.Compare("Right_Arrow", false)) {
        pcKey->SetChar(VK_RIGHT);
        pcKey->m_sData.byMods |= KEYMOD_EXTENDED;
      } else if (cWord.Compare("Down_Arrow", false)) {
        pcKey->SetChar(VK_DOWN);
        pcKey->m_sData.byMods |= KEYMOD_EXTENDED;
      } else if (cWord.Compare("Num_Enter", false)) {
        pcKey->SetChar(VK_RETURN);
        pcKey->m_sData.byMods |= KEYMOD_EXTENDED;
      } else if (cWord.Compare("Insert", false)) {
        pcKey->SetChar(VK_INSERT);
        pcKey->m_sData.byMods |= KEYMOD_EXTENDED;
      } else if (cWord.Compare("Delete", false)) {
        pcKey->SetChar(VK_DELETE);
        pcKey->m_sData.byMods |= KEYMOD_EXTENDED;
        // the other keys
      } else if (cWord.Compare("ESC", false))
        pcKey->SetChar(VK_ESCAPE);
      else if (cWord.Compare("Pause", false))
        pcKey->SetChar(VK_PAUSE);
      else if (cWord.Compare("Scroll_Lock", false))
        pcKey->SetChar(VK_SCROLL);
      else if (cWord.Compare("~", false))
        pcKey->SetChar(VK_OEM_3);
      else if (cWord.Compare("-", false))
        pcKey->SetChar(VK_OEM_MINUS);
      else if (cWord.Compare("=", false))
        pcKey->SetChar(VK_OEM_PLUS);
      else if (cWord.Compare("\\", false))
        pcKey->SetChar(VK_OEM_5);
      else if (cWord.Compare("Backspace", false))
        pcKey->SetChar(VK_BACK);
      else if (cWord.Compare("Tab", false))
        pcKey->SetChar(VK_TAB);
      else if (cWord.Compare("[", false))
        pcKey->SetChar(VK_OEM_4);
      else if (cWord.Compare("]", false))
        pcKey->SetChar(VK_OEM_6);
      else if (cWord.Compare(";", false))
        pcKey->SetChar(VK_OEM_1);
      else if (cWord.Compare("'", false))
        pcKey->SetChar(VK_OEM_7);
      else if (cWord.Compare("Enter", false))
        pcKey->SetChar(VK_RETURN);
      else if (cWord.Compare(",", false))
        pcKey->SetChar(VK_OEM_COMMA);
      else if (cWord.Compare(".", false))
        pcKey->SetChar(VK_OEM_PERIOD);
      else if (cWord.Compare("/", false))
        pcKey->SetChar(VK_OEM_2);
      else if (cWord.Compare("Spacebar", false))
        pcKey->SetChar(VK_SPACE);
      else if (cWord.Compare("PrintScrn", false))
        pcKey->SetChar(VK_PRINT);
      else if (cWord.Compare("Num_*", false))
        pcKey->SetChar(VK_MULTIPLY);
      else if (cWord.Compare("Num_-", false))
        pcKey->SetChar(VK_SUBTRACT);
      // the "+" behind it was taken as a separator
      else if (cWord.Compare("Num_", false))
        pcKey->SetChar(VK_ADD);
      else if (cWord.Compare("Num_Home", false))
        pcKey->SetChar(VK_HOME);
      else if (cWord.Compare("Num_Up_Arrow", false))
        pcKey->SetChar(VK_UP);
      else if (cWord.Compare("Num_PageUp", false))
        pcKey->SetChar(VK_PRIOR);
      else if (cWord.Compare("Num_Left_Arrow", false))
        pcKey->SetChar(VK_LEFT);
      else if (cWord.Compare("Num_Empty", false))
        pcKey->SetChar(VK_CLEAR);
      else if (cWord.Compare("Num_Right_Arrow", false))
        pcKey->SetChar(VK_RIGHT);
      else if (cWord.Compare("Num_End", false))
        pcKey->SetChar(VK_END);
      else if (cWord.Compare("Num_Down_Arrow", false))
        pcKey->SetChar(VK_DOWN);
      else if (cWord.Compare("Num_PageDown", false))
        pcKey->SetChar(VK_NEXT);
      else if (cWord.Compare("Num_Insert", false))
        pcKey->SetChar(VK_INSERT);
      else if (cWord.Compare("Num_Delete", false))
        pcKey->SetChar(VK_DELETE);
      else if (cWord.Compare("Num_.", false))
        pcKey->SetChar(VK_DECIMAL);
      else {
        // joystick
        if (cWord.CompareWild("Btn*", false)) {
          byKey = (unsigned char)atoi(cWord.Str() + BTN_NUMBER_POS);
          if (byKey > 0u && byKey <= JOYBTN_COUNT) {
            pcKey->m_uMask = pcKey->m_uMask | JOYBTN(byKey);
            continue;
          }
        }
        if (cWord.CompareWild("Hat*", false)) {
          int iHat = cWord.Str()[HAT_NUMBER_POS] - '0';
          if (cWord.Str()[HAT_SIDE_POS] == 'R') {
            pcKey->SetHat(iHat, HAT_RIGHT);
            continue;
          }
          if (cWord.Str()[HAT_SIDE_POS] == 'L') {
            pcKey->SetHat(iHat, HAT_LEFT);
            continue;
          }
          if (cWord.Str()[HAT_SIDE_POS] == 'U') {
            pcKey->SetHat(iHat, HAT_UP);
            continue;
          }
          if (cWord.Str()[HAT_SIDE_POS] == 'D') {
            pcKey->SetHat(iHat, HAT_DOWN);
            continue;
          }
        }
        g_cLog.Printf("WARNING: Unknown KeyText [%s]", pcText->Str());
        return false;
      }
    }
  }
  // log what was understood
  cWord.Empty();
  KeyToText(&cWord, pcKey);
  g_cLog.Printf("TextToKey: Output[%s] [%x]", cWord.Str(), pcKey->GetChar());
  return true;
}

// FUNCTION: AOA_2_8_0 0x4BDC70
// ?SetNotify@CKeyMgr@@QAEXKGPAVIKeyNotify@@@Z
void CKeyMgr::SetNotify(DWORD dwGroups, unsigned short usAction,
                        IKeyNotify* pcNotify) {
  unsigned int uCount = m_cNotifyArray.GetCount();
  unsigned int uiAction = usAction;
  if (uiAction >= uCount) {
    g_cLog.Printf("WARNING [KeyMgr]: Action[%d] exceed expected count.",
                  uiAction);
    m_cNotifyArray.Add((unsigned short)(usAction - uCount + 1u), NULL);
  }
  if (m_cNotifyArray[uiAction].pcNotify && pcNotify) {
    g_cLog.Printf("WARNING [KeyMgr]: Action[%d] notify already exisits [0x%x]",
                  uiAction, m_cNotifyArray[uiAction].pcNotify);
    // clang-format off: the text is compiled
#line LINE_IN(1643, 1643, 1666)
    AOA_ASSERT(m_cNotifyArray[ uiAction ].pcNotify == NULL);
    // clang-format on
  }
  m_cNotifyArray[uiAction].pcNotify = pcNotify;
  m_cNotifyArray[uiAction].m_dwGroups = dwGroups;
}

// FUNCTION: AOA_2_8_0 0x4BDD40
// ?SetActionName@CKeyMgr@@QAEXKPBD@Z
void CKeyMgr::SetActionName(DWORD dwMask, const char* pcName) {
  unsigned int uIndex = 0u;
  if (dwMask) {
    uIndex = 1u;
    while (!(dwMask & 1u)) {
      dwMask >>= 1;
      uIndex++;
    }
  }
  if (uIndex >= m_cActionNames.GetCount())
    m_cActionNames.Add(uIndex - m_cActionNames.GetCount() + 1u, NULL);
  m_cActionNames[uIndex].Set(pcName);
}

// FUNCTION: AOA_2_8_0 0x4BDDA0
// ?IsTypingChar@CKeyMgr@@QAE_NXZ
bool CKeyMgr::IsTypingChar() {
  if ((m_byLastChar >= 'A' && m_byLastChar <= 'Z') ||
      (m_byLastChar >= '0' && m_byLastChar <= '9') || m_byLastChar == '\r' ||
      m_byLastChar == ' ')
    return true;
  return false;
}

// FUNCTION: AOA_2_8_0 0x4BDDD0
// ?FindById@CKeyMgr@@QAEPAVCKeyInfo@@H@Z
CKeyInfo* CKeyMgr::FindById(int iId) { return m_pcKeys->FindKeyById(iId); }

// FUNCTION: AOA_2_8_0 0x4BDE30
// ?Find@CKeyMgr@@QAEPAVCKeyInfo@@ABV2@H@Z
CKeyInfo* CKeyMgr::Find(const CKeyInfo& rcKey, int iFlags) {
  for (CKeyNode* pcNode = m_pcKeys->m_pcFirstNode; pcNode;
       pcNode = pcNode->m_pcNext) {
    if (pcNode->m_pcItem->Compare(rcKey, (unsigned char)iFlags))
      return pcNode->m_pcItem;
  }
  return NULL;
}

#define KEYMAP_MAGIC 0x58F1D001u
#define KEYMAP_VERSION 0x58F20002u
#define KEYMAP_VERSION1 0x58F20001u
#define KEYINFO_CHUNK 0x51C50001u

// FUNCTION: AOA_2_8_0 0x4BDE70
// ?Write@CKeyMgr@@QAEXAAVCDataStream@@@Z
void CKeyMgr::Write(CDataStream& rcStream) {
  rcStream.Write((uint32)KEYMAP_MAGIC);
  rcStream.Write((uint32)KEYMAP_VERSION);
  WriteConfigs(rcStream);
}

// FUNCTION: AOA_2_8_0 0x4BE0D0
// ?Read@CKeyMgr@@QAE_NAAVCDataStream@@@Z
bool CKeyMgr::Read(CDataStream& rcStream) {
  uint32 uMagic;
  rcStream.Read(uMagic);
  if (uMagic != KEYMAP_MAGIC) {
    g_cLog.Printf("INVALID keymap: Bad Header [%x]", uMagic);
    return false;
  }
  uint32 uVersion;
  rcStream.Read(uVersion);
  if (uVersion != KEYMAP_VERSION) {
    g_cLog.Printf("Invalid keymap version [%x] current [%x]", uVersion,
                  KEYMAP_VERSION);
    return false;
  }
  ReadConfigs(rcStream);
  return true;
}

// The start of a version 1 key map.
struct SKeyMapHeader {
  uint32 m_uMagic;
  uint32 m_uVersion;
  int m_iKeys;
};

// FUNCTION: AOA_2_8_0 0x4BE3D0
// ?ReadOld@CKeyMgr@@QAE_NAAVCDataStream@@I@Z
bool CKeyMgr::ReadOld(CDataStream& rcStream, unsigned int uConfig) {
  SKeyMapHeader sHeader;
  rcStream.ReadData(&sHeader, sizeof(sHeader));
  if (sHeader.m_uMagic != KEYMAP_MAGIC) {
    g_cLog.Printf("INVALID keymap: Bad Header [%x]", sHeader.m_uMagic);
    return false;
  }
  if (sHeader.m_uVersion != KEYMAP_VERSION1) {
    g_cLog.Printf("WRONG keymap version [%x] expecting [%x]",
                  sHeader.m_uVersion, KEYMAP_VERSION1);
    return false;
  }
  CStr cName((unsigned int)LINE_LEN);
  cName.Read(rcStream);
  ClearKeys();
  m_pcKeys = FindConfig(uConfig);
  if (!m_pcKeys) m_pcKeys = MakeConfig(uConfig);
  m_pcKeys->Clear();
  CKeyInfo cKey(0);
  for (int i = 0; i < sHeader.m_iKeys; i++) {
    uint32 uChunk;
    rcStream.Read(uChunk);
    if (uChunk != KEYINFO_CHUNK) {
      g_cLog.Printf("INVALID keyinfo chunk [%x]", uChunk);
      return false;
    }
    cKey.Read(rcStream);
    AddKey(cKey);
  }
  return true;
}

CKeyList::CKeyList() {
  m_pcLastFound = NULL;
  m_pcKeyMgr = NULL;
}

// FUNCTION: AOA_2_8_0 0x4BE750
// ?SaveConfig@CKeyMgr@@UAEXPAVCKeyList@@I@Z
void CKeyMgr::SaveConfig(CKeyList* pcKeys, unsigned int uConfig) {
  if (m_pcKeys != pcKeys) {
    pcKeys->Clear();
    for (CPtrDNode<CKeyInfo>* pcNode = m_cAllKeys.GetFirstNode(); pcNode;
         pcNode = pcNode->GetNext())
      pcKeys->AddKey(*pcNode->GetItem());
  }
}

// FUNCTION: AOA_2_8_0 0x4BE910
// ??4CKeyInfo@@QAEAAV0@ABV0@@Z
INLINE_FROM_2_9_2 CKeyInfo& CKeyInfo::operator=(const CKeyInfo& rcOther) {
  memcpy(&m_sData, &rcOther.m_sData, sizeof(m_sData));
  m_sData.iHeldTime = 0;
  m_uDownTime = 0u;
  SetMask(rcOther.GetMask());
  m_cHats = rcOther.m_cHats;
  return *this;
}

// FUNCTION: AOA_2_8_0 0x4BEA70
// ?ApplyConfig@CKeyMgr@@UAEXPAVCKeyList@@I@Z
void CKeyMgr::ApplyConfig(CKeyList* pcKeys, unsigned int uConfig) {
  m_pcKeys = pcKeys;
  LoadKeys();
  for (CKeyNode* pcNode = m_cDefaultKeys.GetFirstNode(); pcNode;
       pcNode = pcNode->GetNext()) {
    CKeyInfo* pcKey = pcNode->GetItem();
    if (!m_pcKeys->FindByAction(pcKey->GetAction())) {
      g_cLog.Printf("KeyMgr: inserting newer key entry(%d:%s)",
                    pcKey->GetAction(), pcKey->GetDescription());
      CPtrDNode<CKeyInfo>* pcNew = m_cAllKeys.Add(pcKey, false);
      AddToChar(pcNew->GetItem());
    }
  }
}

// FUNCTION: AOA_2_8_0 0x4BEB60
// ?InitConfig@CKeyMgr@@UAEXPAVCKeyList@@I@Z
void CKeyMgr::InitConfig(CKeyList* pcKeys, unsigned int uConfig) {
  pcKeys->m_pcKeyMgr = this;
}

// FUNCTION: AOA_2_8_0 0x4BEB70
// ?RestoreDefaults@CKeyMgr@@QAEXXZ
void CKeyMgr::RestoreDefaults() {
  m_pcKeys = GetCurConfig();
  if (!m_pcKeys) m_pcKeys = MakeConfig(0u);
  m_pcKeys->Clear();
  m_pcKeys->CopyFrom(m_cDefaultKeys);
  LoadKeys();
}

// FUNCTION: AOA_2_8_0 0x4BEDB0
// ?UseDefaults@CKeyMgr@@QAEX_N@Z
void CKeyMgr::UseDefaults(bool bDefaults) {
  if (bDefaults) {
    m_pcKeys = &m_cDefaultKeys;
    LoadKeys();
  } else
    m_pcKeys = GetConfig(GetCurConfigId());
}

// FUNCTION: AOA_2_8_0 0x4BEF40
// ?BindKey@CKeyMgr@@QAE_NFH@Z
bool CKeyMgr::BindKey(short sAction, int iKeyId) {
  CKeyInfo* pcDefault = FindDefaultKey(sAction);
  if (!pcDefault) return false;
  BindKey(iKeyId, pcDefault);
  return true;
}

// FUNCTION: AOA_2_8_0 0x4BEF90
// ?SetHelpBox@CKeyMgr@@QAEXPAVCWinTextBox@@@Z
void CKeyMgr::SetHelpBox(CWinTextBox* pcBox) {
  m_pcHelpBox = pcBox;
  ShowHeldKeys();
}

// FUNCTION: AOA_2_8_0 0x4BEFB0
// ?ShowHeldKeys@CKeyMgr@@QAEXXZ
void CKeyMgr::ShowHeldKeys() {
  if (m_pcHelpWin || m_pcHelpBox) {
    CStr cText((unsigned int)LINE_LEN);
    KeyToText(&cText, NULL);
    if (m_pcHelpWin) {
      m_pcHelpWin->ClearLastRow();
      m_pcHelpWin->Printf(cText.Str());
    }
    if (m_pcHelpBox) m_pcHelpBox->SetText(cText);
  }
}

// FUNCTION: AOA_2_8_0 0x4BF0A0
// ?ShowGroup@CKeyMgr@@QAEXH@Z
void CKeyMgr::ShowGroup(int iGroup) {
  NotifyViews(KEYVIEW_GROUP, iGroup);
  for (CPtrDNode<CKeyInfo>* pcNode = m_cAllKeys.GetFirstNode(); pcNode;
       pcNode = pcNode->GetNext()) {
    CKeyInfo* pcKey = pcNode->GetItem();
    if (m_cNotifyArray.m_pacList[pcKey->GetAction()].m_dwGroups & iGroup)
      NotifyViews(KEYVIEW_ADDED, (int)pcKey);
  }
}

// FUNCTION: AOA_2_8_0 0x4BF300
// ?FindKeyById@CKeyList@@QAEPAVCKeyInfo@@H@Z
INLINE_FROM_2_9_2 CKeyInfo* CKeyList::FindKeyById(int iId) {
  CKeyNode* pcNode = FindNodeById(iId);
  return pcNode ? pcNode->GetItem() : NULL;
}

// FUNCTION: AOA_2_8_0 0x4BF360
// ?UpdateView@CKeyMgr@@UAEXPAV?$CLinkedView@VCKeyMgr@@@@HH@Z
void CKeyMgr::UpdateView(CLinkedView<CKeyMgr>* pcGenView, int iWhat,
                         int iSubject) {
#line LINE_IN(2046, 2046, 2069)
  AOA_ASSERT(pcGenView);
  CKeyView* pcView = (CKeyView*)pcGenView;
  if (iWhat == KEYVIEW_GROUP) {
    pcView->OnGroup(iSubject);
    return;
  }
  CKeyInfo* pcKey = (CKeyInfo*)iSubject;
  switch (pcKey->GetAction()) {
    // the views do not show these
    case ACTION_IMMEDIATE_VECTOR_STOP:
    case ACTION_GFX_TEST_1:
    case ACTION_CENTER_SIGHT:
    case ACTION_LOGO:
    case ACTION_DEBUG_DISPLAY:
    case ACTION_PLAYER_SHIP:
    case ACTION_UNUSED_DISPLAY:
    case ACTION_EJECT:
    case ACTION_TEST_1:
    case ACTION_TEST_2:
    case ACTION_TEST_3:
    case ACTION_TEST_4:
    case ACTION_TEST_5:
    case ACTION_MENTOR:
      return;
  }
  switch (iWhat) {
    case KEYVIEW_ADDED:
      pcView->OnKeyAdded(pcKey, m_cNotifyArray[pcKey->GetAction()].m_dwGroups);
      break;
    case KEYVIEW_CHANGED:
      pcView->OnKeyChanged(pcKey,
                           m_cNotifyArray[pcKey->GetAction()].m_dwGroups);
      break;
    case KEYVIEW_REMOVED:
      pcView->OnKeyRemoved(pcKey);
      break;
    default:
      pcView->OnUpdate(iWhat);
      break;
  }
}

// FUNCTION: AOA_2_8_0 0x4BF4E0
// ?IsDown@CKeyMgr@@QAE_NH@Z
bool CKeyMgr::IsDown(int iAction) {
  for (CPtrDNode<CKeyInfo>* pcNode = m_cHeld.GetFirstNode(); pcNode;
       pcNode = pcNode->GetNext()) {
    if (pcNode->GetItem()->GetAction() == iAction) return true;
  }
  return false;
}

// FUNCTION: AOA_2_8_0 0x4BF510
// ?AddKey@CKeyList@@QAEPAVCKeyInfo@@ABV2@@Z
CKeyInfo* CKeyList::AddKey(const CKeyInfo& rcKey) {
  if (FindMatch(rcKey, KEYCMP_ALL)) return NULL;
  CKeyNode* pcNode = AddNode();
#line LINE_IN(2131, 2131, 2154)
  AOA_ASSERT(pcNode);
  CKeyInfo* pcKey = pcNode->GetItem();
  *pcKey = rcKey;
  return pcKey;
}

// FUNCTION: AOA_2_8_0 0x4BF600
// ?AddCharKey@CKeyList@@QAEPAVCKeyInfo@@FPBDDE@Z
CKeyInfo* CKeyList::AddCharKey(short sAction, const char* pcDesc, char cKey,
                               unsigned char byMods) {
  CKeyNode* pcNode = FindBinding(cKey, byMods, sAction);
  if (pcNode) {
    g_cLog.Printf("Key is already mapped [%s]",
                  pcNode->GetItem()->m_sData.acDesc);
    return NULL;
  }
  pcNode = AddNode();
#line LINE_IN(2150, 2150, 2173)
  AOA_ASSERT(pcNode);
  CKeyInfo* pcKey = pcNode->GetItem();
  pcKey->m_sData.sAction = sAction;
  pcKey->m_sData.cKey = cKey;
  pcKey->SetDescription(CStr(pcDesc));
  pcKey->m_sData.byMods = byMods;
  return pcKey;
}

// FUNCTION: AOA_2_8_0 0x4BF790
// ?AddButtonKey@CKeyList@@QAEPAVCKeyInfo@@FPBDIEE@Z
CKeyInfo* CKeyList::AddButtonKey(short sAction, const char* pcDesc,
                                 unsigned int uMask, unsigned char byMods,
                                 unsigned char byFlags) {
  CKeyNode* pcNode = FindBinding(0, byMods, sAction);
  if (pcNode) {
    g_cLog.Printf("Key is already mapped [%s]",
                  pcNode->GetItem()->m_sData.acDesc);
    return NULL;
  }
  pcNode = AddNode();
#line LINE_IN(2174, 2174, 2197)
  AOA_ASSERT(pcNode);
  CKeyInfo* pcKey = pcNode->GetItem();
  pcKey->m_sData.sAction = sAction;
  pcKey->m_sData.cKey = 0;
  pcKey->SetDescription(CStr(pcDesc));
  pcKey->m_sData.byMods = byMods;
  pcKey->m_uMask = uMask;
  pcKey->SetRepeats((byFlags & KEYFLAG_REPEATS) != 0u);
  return pcKey;
}

// FUNCTION: AOA_2_8_0 0x4BF930
// ?AddHatKey@CKeyList@@QAEPAVCKeyInfo@@FPBDHEEE@Z
CKeyInfo* CKeyList::AddHatKey(short sAction, const char* pcDesc, int iHat,
                              unsigned char byDirs, unsigned char byMods,
                              unsigned char byFlags) {
  CKeyNode* pcNode = FindBinding(0, byMods, sAction);
  if (pcNode) {
    g_cLog.Printf("Key is already mapped [%s]",
                  pcNode->GetItem()->m_sData.acDesc);
    return NULL;
  }
  pcNode = AddNode();
#line LINE_IN(2201, 2201, 2224)
  AOA_ASSERT(pcNode);
  CKeyInfo* pcKey = pcNode->GetItem();
  pcKey->m_sData.sAction = sAction;
  pcKey->m_sData.cKey = 0;
  pcKey->SetDescription(CStr(pcDesc));
  pcKey->m_sData.byMods = byMods;
  pcKey->SetHat(iHat, byDirs);
  pcKey->SetRepeats((byFlags & KEYFLAG_REPEATS) != 0u);
  return pcKey;
}

// node of the first key that Compare()s equal to rcKey under iFlags, trying
// the last one found first; remembers the match.
// FUNCTION: AOA_2_8_0 0x4BFAE0
// ?FindMatch@CKeyList@@QAEPAV?$CLinkIDNode@VCKeyInfo@@E@@ABVCKeyInfo@@H@Z
CKeyNode* CKeyList::FindMatch(const CKeyInfo& rcKey, int iFlags) {
  if (m_pcLastFound &&
      m_pcLastFound->GetItem()->Compare(rcKey, (unsigned char)iFlags))
    return m_pcLastFound;
  for (CKeyNode* pcNode = m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext) {
    if (pcNode->GetItem()->Compare(rcKey, (unsigned char)iFlags)) {
      m_pcLastFound = pcNode;
      return pcNode;
    }
  }
  return NULL;
}

// FUNCTION: AOA_2_8_0 0x4BFB40
// ?FindNodeById@CKeyList@@QAEPAV?$CLinkIDNode@VCKeyInfo@@E@@H@Z
CKeyNode* CKeyList::FindNodeById(int iId) {
  if (m_pcLastFound && m_pcLastFound->GetItem()->IsId(iId))
    return m_pcLastFound;
  for (CKeyNode* pcNode = m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext) {
    if (pcNode->GetItem()->IsId(iId)) {
      m_pcLastFound = pcNode;
      return pcNode;
    }
  }
  return NULL;
}

// FUNCTION: AOA_2_8_0 0x4BFBA0
// ?CopyTo@CKeyList@@QAEXPAV?$CPtrDataList@VCKeyInfo@@@@@Z
void CKeyList::CopyTo(CPtrDataList<CKeyInfo>* pcList) {
  pcList->RemoveAll();
  for (CKeyNode* pcNode = GetFirstNode(); pcNode; pcNode = pcNode->GetNext()) {
    CKeyInfo* pcKey = pcNode->GetItem();
    pcList->Add(pcKey, false);
  }
}

// FUNCTION: AOA_2_8_0 0x4BFC70
// ?Read@CKeyList@@QAEXAAVCDataStream@@@Z
void CKeyList::Read(CDataStream& rcStream) {
#line LINE_IN(2421, 2421, 2444)
  AOA_ASSERT(m_pcKeyMgr);
  uint32 uMagic;
  rcStream.Read(uMagic);
  if (uMagic != KEYLIST_ID) {
    g_cLog.Printf("ERROR [KeyMap]: Invalid Data Chunk.");
    return;
  }
  Clear();
  uint32 uCount;
  rcStream.Read(uCount);
  CKeyMgr* pcKeyMgr = m_pcKeyMgr;
  unsigned int i;
  for (i = 0u; i < uCount; i++) {
    CKeyNode* pcNode = AddNode();
    CKeyInfo* pcKey = pcNode->GetItem();
    pcKey->Read(rcStream);
    if (!pcKeyMgr->IsActionUsed(pcKey->GetAction())) {
      g_cLog.Printf("Removing Obsolete action [%d] [%s]", pcKey->GetAction(),
                    pcKey->m_sData.acDesc);
      RemoveKey(pcNode);
    } else {
      CKeyInfo* pcDefault =
          pcKeyMgr->m_cDefaultKeys.FindKey(*pcKey, KEYCMP_ALL);
      if (pcDefault) pcKey->SetDescription(CStr(pcDefault->m_sData.acDesc));
    }
  }
  unsigned int uActions = pcKeyMgr->m_cNotifyArray.GetCount();
  for (i = 0u; i < uActions; i++) {
    if (pcKeyMgr->IsActionUsed(i) && !FindByAction((short)i)) {
      CKeyInfo* pcDefault = pcKeyMgr->FindDefaultKey((short)i);
      if (pcDefault) {
        g_cLog.Printf("Adding previously unmapped action [%d] [%s]",
                      pcDefault->GetAction(), pcDefault->m_sData.acDesc);
        AddKey(*pcDefault);
      }
    }
  }
}

// Compiled from the headers (inlines, template members and deleting
// destructors).
// TEMPLATE: AOA_2_8_0 0x4929C0
// ?Add@?$CVarArray@USKeyNotify@@@@QAEIIPBUSKeyNotify@@@Z
// TEMPLATE: AOA_2_8_0 0x4C0BD0
// ?Add@?$CVarArray@VCActionName@@@@QAEIIPBVCActionName@@@Z
// FUNCTION: AOA_2_8_0 0x4C0DB0
// ??0CActionName@@QAE@XZ
// TEMPLATE: AOA_2_8_0 0x4C0010
// ?AddNode@?$CLinkIDList@VCKeyInfo@@E@@QAEPAV?$CLinkIDNode@VCKeyInfo@@E@@XZ
// TEMPLATE: AOA_2_8_0 0x4C0170
// ??1?$CMultiConfig@VCKeyList@@I@@UAE@XZ
// VTABLE: AOA_2_8_0 0x59DE18
// class CMultiConfig<CKeyList, unsigned int>
// SYNTHETIC: AOA_2_8_0 0x4C0720
// ??_G?$CMultiConfig@VCKeyList@@I@@UAEPAXI@Z
// TEMPLATE: AOA_2_8_0 0x4C0220
// ??1?$CClassLinker@VCKeyMgr@@@@UAE@XZ
// VTABLE: AOA_2_8_0 0x59DDFC
// class CClassLinker<CKeyMgr>
// SYNTHETIC: AOA_2_8_0 0x4C0740
// ??_G?$CClassLinker@VCKeyMgr@@@@UAEPAXI@Z
// SYNTHETIC: AOA_2_8_0 0x4B9F70
// ??_GCKeyMgr@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x4BD060
// ??YCStr@@QAEAAV0@ABV0@@Z
// FUNCTION: AOA_2_8_0 0x4BD100
// ??YCStr@@QAEAAV0@PBD@Z
// TEMPLATE: AOA_2_8_0 0x4C0400
// ?Set@?$CVarArray@USKeyNotify@@@@QAEXIPBUSKeyNotify@@@Z
// TEMPLATE: AOA_2_8_0 0x4C0B90
// ?Fill@?$CVarArray@USKeyNotify@@@@QAEXE@Z
// TEMPLATE: AOA_2_8_0 0x4C08A0
// ?Set@?$CVarArray@E@@QAEXIPBE@Z
// TEMPLATE: AOA_2_8_0 0x4C09C0
// ??0?$CLinkIDNode@VCKeyInfo@@E@@QAE@PAV?$CLinkIDList@VCKeyInfo@@E@@@Z
// SYNTHETIC: AOA_2_8_0 0x4C05F0
// ??_G?$CLinkIDNode@VCKeyInfo@@E@@UAEPAXI@Z
// VTABLE: AOA_2_8_0 0x59DE28
// class CLinkIDNode<CKeyInfo, unsigned char>
// TEMPLATE: AOA_2_8_0 0x4C0440
// ?Add@?$CPtrDataList@VCKeyInfo@@@@QAEPAV?$CPtrDNode@VCKeyInfo@@@@PAVCKeyInfo@@_N@Z
// TEMPLATE: AOA_2_8_0 0x4C0AE0
// ?RemoveAll@?$CPtrDataList@V?$CLinkedView@VCKeyMgr@@@@@@QAEXXZ
// TEMPLATE: AOA_2_8_0 0x4C05E0
// ?SetNodeID@?$CPtrDNode@VCKeyInfo@@@@UAEXABE@Z
// SYNTHETIC: AOA_2_8_0 0x4C0760
// ??_G?$CPtrDNode@VCKeyInfo@@@@UAEPAXI@Z
// VTABLE: AOA_2_8_0 0x59DE30
// class CPtrDNode<CKeyInfo>
// SYNTHETIC: AOA_2_8_0 0x4C0E00
// ??_ECKeyMgr@@WBI@AEPAXI@Z
// TEMPLATE: AOA_2_9_2 0x415540
// ?Remove@?$CVarArray@E@@QAEXJJ@Z

// only in 2.9.2 at a place of their own
// TEMPLATE: AOA_2_9_2 0x4BE290
// ?RebuildIndex@?$CClassLinker@VCKeyMgr@@@@QAEXXZ
