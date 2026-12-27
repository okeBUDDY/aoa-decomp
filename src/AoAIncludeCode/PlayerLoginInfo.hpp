// Account and login details for the player (AoAIncludeCode\PlayerLoginInfo.cpp, ~0x47afe0).
// Saved to <name>\<name>_.lgn; see docs/AUTOLOGIN.md for the file format.
#ifndef PLAYERLOGININFO_HPP
#define PLAYERLOGININFO_HPP

#include "Str.hpp"
#include "VarArray.hpp"

class CDataStream;

// 64-byte record list stored in the .lgn, one per player id (mostly unrecovered)
struct SPlayerMark
{
    // zeroes every field (the out-of-line Add 0x47bec0 runs it on each new element)
    SPlayerMark()
    {
        m_iId = 0;
        m_dwDisp = 0;
        m_dwBlipType = m_dwDisp;
        memset(m_acData, 0, sizeof(m_acData));
    }

    int   m_iId;           // +0x00 player id
    DWORD m_dwDisp;       // +0x04 (placeholder)
    DWORD m_dwBlipType;       // +0x08
    char  m_acData[52];    // +0x0c
};

// 8-byte record list stored in the .lgn (contents not recovered yet)
struct SNotifySetting
{
    DWORD m_dwId;
    DWORD m_dwNotify;
};

// Login option bits (+0xbc). Default after Reset is 0x22fb.
struct SLoginFlags
{
    unsigned m_bFlag0          : 1;
    unsigned m_bFlag1          : 1;
    unsigned m_bFlag2          : 1;     // cleared on read
    unsigned m_bMusic          : 1;     // passed to the scene on entering the arena (0x455370)
    unsigned m_bBillboarding          : 1;
    unsigned m_bNebulae          : 1;
    unsigned m_bSound          : 1;     // init sound on entering the arena
    unsigned m_bSavePassword   : 1;     // "remember password" box
    unsigned m_bOffline        : 1;     // set by Login(1): local test arena, no game server
    unsigned m_bGraphicsMode   : 1;     // switch display mode (else windowed)
    unsigned m_bSimpleSafeZone         : 1;
    unsigned m_bMouseFlight         : 1;
    unsigned m_bInvertY         : 1;
    unsigned m_bJoystick         : 1;
    unsigned m_bJoyThrottleTrim         : 1;
    unsigned m_bNewAccount     : 1;     // set by the create-account button
    unsigned m_uFlags16        : 16;
};

class CPlayerLoginInfo
{
public:
    CPlayerLoginInfo();                 // 0x47aed0
    void Reset();                       // 0x47afe0
    void Write(CDataStream& rcStream);  // 0x47b380
    bool Read(CDataStream& rcStream);   // 0x47b7b0
    void SetNotify(int iId, int iState);   // 0x47b230
    void StorePlayerDisp(int uPlayerGlobalUniqueID, int eDisposition);  // 0x47b100
    void StorePlayerBlipType(int uPlayerGlobalUniqueID, int eBlipType); // 0x47b1a0
    DWORD GetPlayerDisp(int iId);              // 0x47b2c0 (placeholder name)
    DWORD GetPlayerBlipType(int iId);              // 0x47b320 (placeholder name)

    // index of iId's record, remembered in m_iId; -1 if there is none
    int FindRecord(int iId)
    {
        int iIndex = m_iId;
        int iCount = m_cPlayerMarks.m_uCount;
        if (iIndex >= 0 && iIndex < iCount && m_cPlayerMarks.m_pacList[iIndex].m_iId == iId)
            return iIndex;
        int iFound = -1;
        for (int i = 0; i < iCount; i++)
        {
            if (m_cPlayerMarks.m_pacList[i].m_iId == iId)
            {
                iFound = i;
                break;
            }
        }
        if (iFound)
            m_iId = iFound;
        return iFound;
    }

    // like FindRecord, but adds a record for iId when there is none
    int FindOrAddRecord(int iId)
    {
        int iIndex = m_iId;
        int iCount = m_cPlayerMarks.m_uCount;
        if (iIndex >= 0 && iIndex < iCount && m_cPlayerMarks.m_pacList[iIndex].m_iId == iId)
            return iIndex;
        int iFound = -1;
        for (int i = 0; i < iCount; i++)
        {
            if (m_cPlayerMarks.m_pacList[i].m_iId == iId)
            {
                iFound = i;
                break;
            }
        }
        if (iFound < 0)
        {
            iFound = m_cPlayerMarks.Add(1, NULL);
            m_cPlayerMarks.m_pacList[iFound].m_iId = iId;
        }
        if (iFound)
            m_iId = iFound;
        return iFound;
    }

    // Index of a player's notify setting, or -1; bAdd makes a new one.
    int FindNotify(DWORD dwId, bool bAdd);
    DWORD GetNotify(DWORD dwId)
    {
        int iIndex = FindNotify(dwId, false);
        return iIndex >= 0 ? m_cNotifies.m_pacList[iIndex].m_dwNotify : 0;
    }

    // flag tests as shifts of the whole word
    bool IsMusic() const { return (m_dwFlags >> 3) & 1; }
    bool IsBillboarding() const { return (m_dwFlags >> 4) & 1; }
    bool IsNebulae() const { return (m_dwFlags >> 5) & 1; }
    bool IsSound() const { return (m_dwFlags >> 6) & 1; }
    const CStr& GetLoginStr() const { return m_cLogin; }
    const char* GetLogin() const { return m_cLogin.Str(); }
    const char* GetPassword() const { return m_cPassword.Str(); }
    bool IsSavePassword() const { return (m_dwFlags >> 7) & 1; }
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
    bool IsOffline() const { return (m_dwFlags >> 8) & 1; }
    bool IsGraphicsMode() const { return (m_dwFlags >> 9) & 1; }
    bool IsMouseFlight() const { return (m_dwFlags >> 11) & 1; }
    bool IsInvertY() const { return (m_dwFlags >> 12) & 1; }
    bool IsJoystick() const { return (m_dwFlags >> 13) & 1; }
    bool IsJoyThrottleTrim() const { return (m_dwFlags >> 14) & 1; }
    bool IsNewAccount() const { return (m_dwFlags >> 15) & 1; }

    float GetJoyCurve() const { return m_fJoyCurve; }

    int          m_iId;                 // +0x00 cached record index (-1 after Reset)
    CVarArray<SPlayerMark> m_cPlayerMarks;   // +0x04
    int          m_i18;                 // +0x18
    unsigned int m_u1c;                 // +0x1c
    int          m_i20;                 // +0x20
    int          m_i24;                 // +0x24
    float GetGamma() const { return m_fGamma; }
    float        m_fGamma;                 // +0x28 (0.5 after Reset)
    const CStr& GetNameStr() const { return m_cName; }
    const char* GetName() { return m_cName.Str(); }
    CStr         m_cName;               // +0x2c player name
    CStr         m_cPassword;           // +0x38
    CStr         m_cLogin;              // +0x44 e-mail address used to log in
    CStr         m_cStr50;              // +0x50
    CStr         m_cStr5c;              // +0x5c
    CStr         m_cStr68;              // +0x68
    CStr         m_cResolution;         // +0x74 "1024x768"
    CStr         m_cDevice;             // +0x80 "Primary"
    CStr         m_cVessel;              // +0x8c "Ym Khtat"
    CStr         m_cStr98;              // +0x98
    DWORD        m_dwA4;                // +0xa4
    unsigned int m_uVersionMajor;      // +0xa8 game version that wrote the file
    unsigned int m_uVersionMinor;      // +0xac
    unsigned int m_uVersionBuild;      // +0xb0
    float        m_fJoyCurve;                 // +0xb4 curve of the joystick (0.5 after Reset)
    unsigned int m_uReticle;            // +0xb8
    union
    {
        DWORD       m_dwFlags;          // +0xbc
        SLoginFlags m_sFlags;
    };
    CVarArray<SNotifySetting> m_cNotifies;   // +0xc0
    bool         m_bNewLogin;                 // +0xd4
    bool         m_bNewVersion;                 // +0xd5
};

extern CPlayerLoginInfo g_cLoginInfo;   // 0x5e3848

#endif
