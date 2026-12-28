// Account and login details for the player (AoAIncludeCode\PlayerLoginInfo.cpp,
// ~0x47AFE0).
// Saved to <name>\<name>_.lgn; see docs/AUTOLOGIN.md for the file format.
#ifndef PLAYERLOGININFO_HPP
#define PLAYERLOGININFO_HPP

#include "Str.hpp"
#include "VarArray.hpp"

class CDataStream;

// What the user has chosen for another player: a disposition and a radar mark.
// The .lgn holds a list of these.
struct SPlayerMark {
  // zeroes every field (the out-of-line Add 0x47BEC0 runs it on each new
  // element)
  SPlayerMark() {
    m_iId = 0;
    m_dwDisposition = 0u;
    m_dwBlipType = m_dwDisposition;
    memset(m_acUnused, 0, sizeof(m_acUnused));
  }

  int m_iId;              // +0x00 player id
  DWORD m_dwDisposition;  // +0x04
  DWORD m_dwBlipType;     // +0x08
  char m_acUnused[52];    // +0x0C
};

// The five steps of the brightness (CPlayerLoginInfo::m_fGamma), as the texts
// of the buttons for it call them
#define GAMMA_NEG2 0.418f
#define GAMMA_NEG1 0.468f
#define GAMMA_NORMAL 0.5f
#define GAMMA_PLUS1 0.532f
#define GAMMA_PLUS2 0.552f

#define JOY_CURVE_DEFAULT 0.5f

// CPlayerLoginInfo::m_uReticle, CAOAGfx::m_dwReticle
#define RETICLE_DOT 0u  // and CDxCenterAim
#define RETICLE_CROSSHAIR 1u
#define RETICLE_KINDS 2u

// When to play the sound for a player that comes online
#define NOTIFY_NEVER 0u
#define NOTIFY_STATION 1u   // in the station
#define NOTIFY_SELECTED 2u  // on the server picked in the station's list
#define NOTIFY_ONLINE 3u    // anywhere

// When to tell the user that a player came online; also a list in the .lgn.
struct SNotifySetting {
  DWORD m_dwId;      // the player's
  DWORD m_dwNotify;  // NOTIFY_..
};

// Login option bits (+0xBC). Default after Reset is 0x22FB.
struct SLoginFlags {
  // The boxes under "E-Mail:" of the account form that 2.3.1 still has.
  unsigned m_bMailUpdates : 1;  // "Notify me of major game updates."
  unsigned m_bMailEvents : 1;   // "Notify me for game events."
  unsigned m_bUnusedC : 1;      // cleared on read
  // passed to the scene on entering the arena (0x455370)
  unsigned m_bMusic : 1;
  unsigned m_bBillboarding : 1;
  unsigned m_bNebulae : 1;
  unsigned m_bSound : 1;         // init sound on entering the arena
  unsigned m_bSavePassword : 1;  // "remember password" box
  unsigned m_bOffline : 1;  // set by Login(1): local test arena, no game server
  unsigned m_bGraphicsMode : 1;  // switch display mode (else windowed)
  unsigned m_bSimpleSafeZone : 1;
  unsigned m_bMouseFlight : 1;
  unsigned m_bInvertY : 1;
  unsigned m_bJoystick : 1;
  unsigned m_bJoyThrottleTrim : 1;
  unsigned m_bNewAccount : 1;  // set by the create-account button
  unsigned m_uUnusedBits : 16;
};

// The places of these bits in the whole word
#define LOGINBIT_MUSIC 3
#define LOGINBIT_BILLBOARDING 4
#define LOGINBIT_NEBULAE 5
#define LOGINBIT_SOUND 6
#define LOGINBIT_SAVE_PASSWORD 7
#define LOGINBIT_OFFLINE 8
#define LOGINBIT_GRAPHICS_MODE 9
#define LOGINBIT_MOUSE_FLIGHT 11
#define LOGINBIT_INVERT_Y 12
#define LOGINBIT_JOYSTICK 13
#define LOGINBIT_JOY_THROTTLE_TRIM 14
#define LOGINBIT_NEW_ACCOUNT 15

class CPlayerLoginInfo {
 public:
  CPlayerLoginInfo();                   // 0x47AED0
  void Reset();                         // 0x47AFE0
  void Write(CDataStream& rcStream);    // 0x47B380
  bool Read(CDataStream& rcStream);     // 0x47B7B0
  void SetNotify(int iId, int iState);  // 0x47B230
  void StorePlayerDisp(int uPlayerGlobalUniqueID,
                       int eDisposition);  // 0x47B100
  void StorePlayerBlipType(int uPlayerGlobalUniqueID,
                           int eBlipType);  // 0x47B1A0
  DWORD GetPlayerDisposition(int iId);      // 0x47B2C0
  DWORD GetPlayerBlipType(int iId);         // 0x47B320

  // index of iId's record, remembered in m_iLastRecord; -1 if there is none
  int FindRecord(int iId) {
    int iIndex = m_iLastRecord;
    int iCount = m_cPlayerMarks.m_uCount;
    if (iIndex >= 0 && iIndex < iCount &&
        m_cPlayerMarks.m_pacList[iIndex].m_iId == iId)
      return iIndex;
    int iFound = -1;
    for (int i = 0; i < iCount; i++) {
      if (m_cPlayerMarks.m_pacList[i].m_iId == iId) {
        iFound = i;
        break;
      }
    }
    if (iFound) m_iLastRecord = iFound;
    return iFound;
  }

  // like FindRecord, but adds a record for iId when there is none
  int FindOrAddRecord(int iId) {
    int iIndex = m_iLastRecord;
    int iCount = m_cPlayerMarks.m_uCount;
    if (iIndex >= 0 && iIndex < iCount &&
        m_cPlayerMarks.m_pacList[iIndex].m_iId == iId)
      return iIndex;
    int iFound = -1;
    for (int i = 0; i < iCount; i++) {
      if (m_cPlayerMarks.m_pacList[i].m_iId == iId) {
        iFound = i;
        break;
      }
    }
    if (iFound < 0) {
      iFound = m_cPlayerMarks.Add(1u, NULL);
      m_cPlayerMarks.m_pacList[iFound].m_iId = iId;
    }
    if (iFound) m_iLastRecord = iFound;
    return iFound;
  }

  // Index of a player's notify setting, or -1; bAdd makes a new one.
  int FindNotify(DWORD dwId, bool bAdd);
  DWORD GetNotify(DWORD dwId) {
    int iIndex = FindNotify(dwId, false);
    return iIndex >= 0 ? m_cNotifies.m_pacList[iIndex].m_dwNotify
                       : NOTIFY_NEVER;
  }

  // flag tests as shifts of the whole word
  bool IsMusic() const { return (m_dwFlags >> LOGINBIT_MUSIC) & 1u; }
  bool IsBillboarding() const {
    return (m_dwFlags >> LOGINBIT_BILLBOARDING) & 1u;
  }
  bool IsNebulae() const { return (m_dwFlags >> LOGINBIT_NEBULAE) & 1u; }
  bool IsSound() const { return (m_dwFlags >> LOGINBIT_SOUND) & 1u; }
  const CStr& GetLoginStr() const { return m_cLogin; }
  const char* GetLogin() const { return m_cLogin.Str(); }
  const char* GetPassword() const { return m_cPassword.Str(); }
  bool IsSavePassword() const {
    return (m_dwFlags >> LOGINBIT_SAVE_PASSWORD) & 1u;
  }
  void SetSavePassword(bool bOn) { m_sFlags.m_bSavePassword = bOn; }
  void SetNewAccount(bool bOn) { m_sFlags.m_bNewAccount = bOn; }
  void SetSound(bool bOn) { m_sFlags.m_bSound = bOn; }
  void SetMusic(bool bOn) { m_sFlags.m_bMusic = bOn; }
  void SetBillboarding(bool bOn) { m_sFlags.m_bBillboarding = bOn; }
  void SetSimpleSafeZone(bool bOn) { m_sFlags.m_bSimpleSafeZone = bOn; }
  void SetMouseFlight(bool bOn) { m_sFlags.m_bMouseFlight = bOn; }
  void SetJoystick(bool bOn) { m_sFlags.m_bJoystick = bOn; }
  void SetInvertY(bool bOn) { m_sFlags.m_bInvertY = bOn; }
  void SetJoyThrottleTrim(bool bOn) { m_sFlags.m_bJoyThrottleTrim = bOn; }
  bool IsOffline() const { return (m_dwFlags >> LOGINBIT_OFFLINE) & 1u; }
  bool IsGraphicsMode() const {
    return (m_dwFlags >> LOGINBIT_GRAPHICS_MODE) & 1u;
  }
  bool IsMouseFlight() const {
    return (m_dwFlags >> LOGINBIT_MOUSE_FLIGHT) & 1u;
  }
  bool IsInvertY() const { return (m_dwFlags >> LOGINBIT_INVERT_Y) & 1u; }
  bool IsJoystick() const { return (m_dwFlags >> LOGINBIT_JOYSTICK) & 1u; }
  bool IsJoyThrottleTrim() const {
    return (m_dwFlags >> LOGINBIT_JOY_THROTTLE_TRIM) & 1u;
  }
  bool IsNewAccount() const { return (m_dwFlags >> LOGINBIT_NEW_ACCOUNT) & 1u; }

  float GetJoyCurve() const { return m_fJoyCurve; }

  int m_iLastRecord;  // +0x00 index that FindRecord found last, or -1
  CVarArray<SPlayerMark> m_cPlayerMarks;  // +0x04
  // These four are of the form for a new account that build 2.7.1 still has.
  int m_iTimeZoneBias;           // +0x18
  unsigned int m_uProcessorMHz;  // +0x1C
  int m_iProcessor;              // +0x20
  int m_iHeardFrom;              // +0x24
  float GetGamma() const { return m_fGamma; }
  float m_fGamma;  // +0x28 GAMMA_NORMAL after Reset
  const CStr& GetNameStr() const { return m_cName; }
  const char* GetName() { return m_cName.Str(); }
  CStr m_cName;                  // +0x2C player name
  CStr m_cPassword;              // +0x38
  CStr m_cLogin;                 // +0x44 e-mail address used to log in
  CStr m_cFirstName;             // +0x50 "Real Name:" of that form
  CStr m_cUnusedTextA;           // +0x5C
  CStr m_cLastName;              // +0x68
  CStr m_cResolution;            // +0x74 "1024x768"
  CStr m_cDevice;                // +0x80 "Primary"
  CStr m_cVessel;                // +0x8C "Ym Khtat"
  CStr m_cUnusedTextB;           // +0x98
  DWORD m_dwUnused;              // +0xA4
  unsigned int m_uVersionMajor;  // +0xA8 game version that wrote the file
  unsigned int m_uVersionMinor;  // +0xAC
  unsigned int m_uVersionBuild;  // +0xB0
  float m_fJoyCurve;             // +0xB4 curve of the joystick
  unsigned int m_uReticle;       // +0xB8
  union {
    DWORD m_dwFlags;  // +0xBC
    SLoginFlags m_sFlags;
  };
  CVarArray<SNotifySetting> m_cNotifies;  // +0xC0
  bool m_bNewLogin;                       // +0xD4
  bool m_bNewVersion;                     // +0xD5
};

extern CPlayerLoginInfo g_cLoginInfo;  // 0x5E3848

#endif
