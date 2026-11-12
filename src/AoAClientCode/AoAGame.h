// The client's top-level game object (g_pGame) and the pieces of it the
// front end reaches into. Class names are placeholders; the object is huge
// (it embeds the world tables), so most of it is still unrecovered.
#ifndef AOAGAME_H
#define AOAGAME_H

#include "../UtilCode/SockAddr.hpp"

// Saved preferences.
class CPrefs
{
public:
    DWORD          m_adwUnrecovered0[85];   // +0x000
    unsigned short m_usPort;                // +0x154 server port
    WORD           m_wUnk156;
    in_addr        m_cServerAddr;           // +0x158 last server address
    bool           m_bUnk15c;
    bool           m_bSaveLogin;            // +0x15d "remember account" box
    BYTE           m_abUnk15e[2];
    DWORD          m_adwUnrecovered1[17];   // +0x160
    char           m_acLastLogin[64];       // +0x1a4 last account used
};

// Game settings table (UtilCode). The getter does not use its object.
class CGameConfig
{
public:
    bool GetValue(const char* pcName, unsigned short* pusValue);   // 0x4c21c0
};

class CGameNet
{
public:
    DWORD     m_adwUnrecovered0[12];        // +0x00
    CSockAddr m_cServer;                    // +0x30
};

class CAoAGame
{
public:
    void FreeResources();                   // 0x4a7c60

    DWORD        m_adwUnrecovered0[215479]; // +0x000000
    CGameNet*    m_pNet;                    // +0x0d26dc
    DWORD        m_adwUnrecovered1[11553];  // +0x0d26e0
    CPrefs*      m_pPrefs;                  // +0x0ddb64
    DWORD        m_adwUnrecovered2[72];     // +0x0ddb68
    CGameConfig* m_pConfig;                 // +0x0ddc88
};

extern CAoAGame* g_pGame;                   // 0x5e34f4

// Releases the app's resources before an early exit (logs
// "ENTER [FreeAppResources]").
void FreeAppResources();                    // 0x448770

#endif
