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

class CClientComm : public CAoAComm
{
public:
    void RequestPassword(const char* pcEmail);                  // 0x438a00
    void SetRecvFileState(int iState);
    void SendCommand3(int iArg);
    void SetUnkf64(const char* pcStr);
    void SetServerAddr(const char* pcHost, int iId);
    int  SetLoginServer(const char* pcHost, unsigned short usPort);
    int  ConnectToStation(SStationLogin* pLogin, int iId, int iMode);
    int  RequestGameserverConnect(int iServer);
    int  GetState(char* pcA, char* pcB, char* pcC);
    void Send(int iA, int iB, int iType, int iArg);             // 0x433ed0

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
    BYTE           m_abUnrecovered1[0x8c];  // +0x1130
    SGameServer*   m_pGameServers;          // +0x11bc
    DWORD          m_dwUnk11c0;             // +0x11c0
    bool           m_bToStation;            // +0x11c4
    BYTE           m_abUnrecovered2[0x0f];  // +0x11c5
    bool           m_bUnk11d4;              // +0x11d4
    BYTE           m_abUnrecovered3[0xeb];  // +0x11d5
};

extern CClientComm* g_pClientComm;                   // 0x5e3500

#endif
