// Account and login details for the player (PlayerLoginInfo.cpp, ~0x47afe0).
// Only the members the login code touches are recovered.
#ifndef PLAYERLOGININFO_HPP
#define PLAYERLOGININFO_HPP

#include "../UtilCode/Str.hpp"

class CPlayerLoginInfo
{
public:
    void Reset();                       // 0x47afe0

    DWORD m_adwUnrecovered0[11];        // +0x00
    CStr  m_cName;                      // +0x2c player name
    CStr  m_cPassword;                  // +0x38
    CStr  m_cLogin;                     // +0x44 e-mail address used to log in
    CStr  m_cStr50;                     // +0x50
    CStr  m_cStr5c;                     // +0x5c
    CStr  m_cStr68;                     // +0x68
    DWORD m_adwUnrecovered1[6];         // +0x74
    CStr  m_cStr8c;                     // +0x8c
    DWORD m_adwUnrecovered2[9];         // +0x98
    unsigned m_uFlags0         : 7;     // +0xbc
    unsigned m_bSavePassword   : 1;     //       "remember password" box
    unsigned m_uFlags8         : 7;
    unsigned m_bNewAccount     : 1;     //       set by the create-account button
    unsigned m_uFlags16        : 16;
    DWORD m_adwUnrecovered3[6];         // +0xc0
};

extern CPlayerLoginInfo g_cLoginInfo;   // 0x5e3848

#endif
