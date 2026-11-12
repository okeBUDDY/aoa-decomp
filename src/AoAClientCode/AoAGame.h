// The client's top-level game object (g_pGame) and the pieces of it the
// front end reaches into. Class names are placeholders; the object is huge
// (it embeds the world tables), so most of it is still unrecovered.
#ifndef AOAGAME_H
#define AOAGAME_H

#include "../UtilCode/SockAddr.hpp"
#include "../UtilCode/Str.hpp"

class CWarningNotify;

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

#include "../AoAIncludeCode/Params.hpp"

class CGameNet
{
public:
    DWORD     m_adwUnrecovered0[12];        // +0x00
    CSockAddr m_cServer;                    // +0x30

    void SetTimeout(DWORD dwTime);          // 0x4c24e0
};

// An object the game hands out by id (0x4a7c90). Placeholder.
class CGameObj
{
public:
    void SetName(const char* pcName, bool bArg);    // 0x49eb10
};

class CAoAGame
{
public:
    void FreeResources();                   // 0x4a7c60
    void Update();                          // 0x4aee90 (AoA_World.cpp)
    class CGameListenerList* GetListenerList();     // 0x4b1c00
    void SetPlayerName(const char* pcName);         // 0x4b21a0
    void SetSquadName(const char* pcName);          // 0x4b21d0
    CGameObj* GetObject(DWORD dwId, int iArg);      // 0x4a7c90
    // Loads the object database pcFile for the player pcHandle.
    void LoadObjects(CGameObj* pObj, const char* pcHandle, const char* pcFile);  // 0x4aa140
    void SetUnk4a62c0(bool bArg);                   // 0x4a62c0

    // Reached as g_pcWorld->GetSelf()->GetPeer() (assert text in LoginArena).
    CAoAGame* GetSelf() { return this; }
    CGameNet* GetPeer() { return m_pNet; }
    // Clears the warning-indicator listener if it is pcNotify.
    void UnregisterWarningNotify(CWarningNotify* pcNotify);   // 0x4a4850

    DWORD        m_adwUnrecovered0[215479]; // +0x000000
    CGameNet*    m_pNet;                    // +0x0d26dc
    DWORD        m_adwUnrecovered1[11543];  // +0x0d26e0
    CWarningNotify* m_pWarningNotify;       // +0x0ddb3c ("m_pcWarningIndicatorNotify")
    DWORD        m_adwUnrecovered1b[9];     // +0x0ddb40
    CPrefs*      m_pPrefs;                  // +0x0ddb64
    DWORD        m_dwUnkddb68;              // +0x0ddb68
    BYTE         m_ucGameType;              // +0x0ddb6c (2 = offline test arena)
    BYTE         m_ucUnkddb6d;              // +0x0ddb6d
    short        m_sLimit;                  // +0x0ddb6e (200 offline)
    DWORD        m_adwUnrecovered2[57];     // +0x0ddb70
    CStr         m_cTerrain;                // +0x0ddc54 terrain to load
    CStr         m_cBackground;             // +0x0ddc60
    DWORD        m_adwUnrecovered2b[7];     // +0x0ddc6c
    CParams*     m_pParams;                 // +0x0ddc88
};

extern CAoAGame* g_pGame;                   // 0x5e34f4
// The original's name for g_pGame, seen in an assert string.
#define g_pcWorld g_pGame

// Releases the app's resources before an early exit (logs
// "ENTER [FreeAppResources]").
void FreeAppResources();                    // 0x448770

#endif
