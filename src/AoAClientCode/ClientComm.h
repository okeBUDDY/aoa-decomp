// The client's connection to the game servers (AoA_Client_Comm.cpp, around
// 0x432af0-0x437000; class name from its log strings). Object size 0x12c0.
#ifndef CLIENTCOMM_H
#define CLIENTCOMM_H

#include "../AoAIncludeCode/AoAComm.h"

// One login/station server. The list is a chain owned by its head.
struct SServerEntry
{
    SServerEntry() { m_pNext = NULL; m_iId = 0; m_dwUnk56c = 0; }
    ~SServerEntry()
    {
        if (m_pNext != NULL)
        {
            delete m_pNext;
            m_pNext = NULL;
        }
    }

    int           m_iId;            // +0x000
    CSockAddr     m_cAddr;          // +0x004
    DWORD         m_dwUnk56c;       // +0x56c
    SServerEntry* m_pNext;          // +0x570
};

// One entry of the game server list.
struct SGameServer
{
    BYTE           m_abUnrecovered0[0x60];  // +0x00
    char           m_acHost[0x12];          // +0x60
    unsigned short m_usPort;                // +0x72
    BYTE           m_abUnrecovered1[0x0c];  // +0x74
};

// Connect results from CClientComm::ConnectToStation, RequestGameserverConnect
// and GetState. The names follow the dialogs shown for them.
enum
{
    CONNECT_OK = 0,
    CONNECT_NO_SERVER = 3,
    CONNECT_BAD_LOGIN = 4,
    CONNECT_NO_LOGIN = 5,
    CONNECT_TIMEOUT = 6,
    CONNECT_BAD_IP = 7,
    CONNECT_ERR8 = 8,
    CONNECT_NO_USER = 9,        // the server needs a handle for this account
    CONNECT_PENDING = 10,
    CONNECT_ERR11 = 11,
    CONNECT_ERR17 = 17,
    CONNECT_RELOGIN = 18,       // ask for the login details again
    CONNECT_NEW_ACCOUNT = 19,   // ask for the new account's details
    CONNECT_ERR20 = 20
};

class CGameSelf;

class CClientComm : public CAoAComm
{
public:
    void RequestPassword(const char* pcEmail);                  // 0x438a00
    void Unknown48b5f0(int iArg);                               // 0x48b5f0 (6 after a gunshot hit)
    void RequestResupply(CGameSelf* pcSelf, const char* pcCenter);   // 0x48c3e0 (placeholder name)
    void SwitchHandle(const char* pcHandle);                    // 0x438930
    void SetRecvFileState(int iState);
    void SendCommand3(int iArg);
    void SetUnkf64(const char* pcStr);
    void SetServerAddr(const char* pcHost, int iId);
    int  SetLoginServer(const char* pcHost, unsigned short usPort);
    int  ConnectToStation(SStationLogin* pLogin, int iId, char cMode);
    int  RequestGameserverConnect(int iServer);
    int  GetState(char* pcA, char* pcB, char* pcC);
    void Send(int iA, int iB, int iType, int iArg);             // 0x433ed0
    void SendInfo(const char* pcText, int iLen, int iArg);      // 0x433e00
    void OnSocketMessage(UINT uMsg, WPARAM wParam, LPARAM lParam);  // 0x433760 (WM_USER 0x800a)

    SServerEntry* FindServer(int iId)
    {
        for (SServerEntry* pEntry = m_pServers; pEntry != NULL; pEntry = pEntry->m_pNext)
        {
            if (pEntry->m_iId == iId)
                return pEntry;
        }
        return NULL;
    }

    SServerEntry*  m_pServers;              // +0xf54
    SStationLogin* m_pStationLogin;         // +0xf58
    DWORD          m_dwUnkf5c;              // +0xf5c
    char           m_cMode;                 // +0xf60
    char           m_cUnkf61;               // +0xf61
    char           m_cUnkf62;               // +0xf62
    BYTE           m_bUnkf63;               // +0xf63
    char           m_acUnkf64[0x4c];        // +0xf64
    int            m_iRecvFileState;        // +0xfb0
    BYTE           m_abUnrecovered0[0x178]; // +0xfb4
    CMutex         m_cMutex112c;            // +0x112c
    DWORD          m_dwUnk1130;             // +0x1130
    HWND           m_hActiveWnd;            // +0x1134 set on WM_ACTIVATE
    BYTE           m_abUnrecovered1[0x84];  // +0x1138
    SGameServer*   m_pGameServers;          // +0x11bc
    DWORD          m_dwUnk11c0;             // +0x11c0
    bool           m_bToStation;            // +0x11c4
    BYTE           m_abUnrecovered2[0x0f];  // +0x11c5
    bool           m_bUnk11d4;              // +0x11d4
    BYTE           m_abUnrecovered3[0x23];  // +0x11d5
    bool           m_bNotifyAutoLogin;      // +0x11f8 set from notify_state.dat
    bool           m_bUnk11f9;              // +0x11f9
    BYTE           m_abUnrecovered4[0x0e];  // +0x11fa
    in_addr        m_cNotifyAddr;           // +0x1208 server address from notify_state.dat
    BYTE           m_abUnrecovered5[0xb4];  // +0x120c
};

extern CClientComm* g_pClientComm;                   // 0x5e3500

#endif
