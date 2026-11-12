// AoA_Client_Comm.cpp: CClientComm, the client's connection to the servers.
#include "StdAfx.h"
#include <stddef.h>
#include "ClientComm.h"
#include "AoAGame.h"
#include "../UtilCode/AoAAssert.hpp"
#include "../UtilCode/Timer.hpp"

extern CTimer* g_pTimer;                            // 0x5e350c

// Layout checks.
typedef char CheckServerEntry[sizeof(SServerEntry) == 0x574 ? 1 : -1];
typedef char CheckGameServer[sizeof(SGameServer) == 0x80 ? 1 : -1];
typedef char CheckAoAComm[sizeof(CAoAComm) == 0xf54 ? 1 : -1];
typedef char CheckClientComm[sizeof(CClientComm) == 0x12c0 ? 1 : -1];

// FUNCTION: 0x433a30
void CClientComm::SetRecvFileState(int iState)
{
    g_cLog.Printf("recv file state being set to [%d]", iState);
    m_iRecvFileState = iState;
}

// FUNCTION: 0x433a60
void CClientComm::SendCommand3(int iArg)
{
    Send(0, 0, 3, iArg);
}

// FUNCTION: 0x433a80
void CClientComm::SetUnkf64(const char* pcStr)
{
    strcpy(m_acUnkf64, pcStr);
}

// FUNCTION: 0x433ab0
void CClientComm::SetServerAddr(const char* pcHost, int iId)
{
    SServerEntry* pEntry = FindServer(iId);
    if (pEntry != NULL)
        pEntry->m_cAddr.m_cAddr.sin_addr.s_addr = inet_addr(pcHost);
}

// FUNCTION: 0x433af0
int CClientComm::SetLoginServer(const char* pcHost, unsigned short usPort)
{
    if (m_pServers != NULL)
        delete m_pServers;
    m_pServers = new SServerEntry;
    m_pServers->m_pNext = NULL;
    m_pServers->m_iId = 1;
    CSockAddr* pAddr = &m_pServers->m_cAddr;
    pAddr->Set(inet_addr(pcHost), usPort);
    return m_pServers->m_iId;
}

// FUNCTION: 0x433bd0
int CClientComm::ConnectToStation(SStationLogin* pLogin, int iId, char cMode)
{
    SServerEntry* pEntry;
    for (pEntry = m_pServers; pEntry != NULL; pEntry = pEntry->m_pNext)
    {
        if (pEntry->m_iId == iId)
            break;
    }

    SOCKET hSocket = OpenUdpSocket(0, false);
    CloseSocket(m_hSocket);
    m_hSocket = hSocket;
    if (pEntry == NULL)
        return 3;

    CGameNet* pNet = g_pGame->m_acSelf[0].m_pNet;
    pNet->m_cServer = pEntry->m_cAddr;
    g_cLog.Printf("CClientComm::ConnectToStation [%s]", inet_ntoa(pNet->m_cServer.m_cAddr.sin_addr));

    if (m_pStationLogin != NULL)
    {
        delete m_pStationLogin;
        m_pStationLogin = NULL;
    }
    m_pStationLogin = new SStationLogin;
    *m_pStationLogin = *pLogin;

    SetTimeout(6000);
    m_cMode = cMode;
    m_bConnecting = true;
    m_bToStation = true;
    m_iState = 10;
    m_iState = Connect(m_pStationLogin, &pNet->m_cServer, cMode);
    g_cLog.Printf("CClientComm::ConnectToStation reports[%d]", m_iState);
    return m_iState;
}

// FUNCTION: 0x433d00
int CClientComm::RequestGameserverConnect(int iServer)
{
    m_iGameServer = iServer;
    m_bUnk11d4 = false;
    CGameNet* pNet = g_pGame->m_acSelf[0].m_pNet;
    pNet->m_cServer.Set(inet_addr(m_pGameServers[iServer].m_acHost),
                        m_pGameServers[iServer].m_usPort);
    g_cLog.Printf("CClientComm::RequestGameserverConnect %d", iServer);
    m_bConnecting = true;
    m_bToStation = false;
    m_iGameServer = iServer;
    m_dwUnka70 = 0;
    m_dwTimeout = g_pTimer->m_dwNow + 10000;
    m_cMode = 0;
    Connect(m_pStationLogin, &g_pGame->m_acSelf[0].m_pNet->m_cServer, 0);
    return 10;
}

// FUNCTION: 0x433dc0
int CClientComm::GetState(char* pcA, char* pcB, char* pcC)
{
    if (pcA != NULL)
        *pcA = m_cUnkf61;
    if (pcB != NULL)
        *pcB = m_cUnkf62;
    if (pcC != NULL)
        *pcC = m_cUnkf62;
    return m_iState;
}
