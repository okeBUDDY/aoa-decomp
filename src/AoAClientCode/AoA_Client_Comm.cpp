// FLAGS: /MD /W3 /GX /O2 /Ob2 /DWIN32 /DNDEBUG /D_WINDOWS /D_AFXDLL /D_MBCS
// /Ob2: only it merges the inlined ctor of s_cSystemDamage and its atexit call into one static-init function (0x4379b0), and no other function here changes.
// AoA_Client_Comm.cpp: CClientComm, the client's connection to the servers.
#include "WinTypes.hpp"
#include "Str.hpp"
#include <fstream.h>
#include <stddef.h>
#include <process.h>
#include <io.h>
#include <sys/stat.h>
#include "Random.hpp"
#include "Timer.hpp"
#include "AoAComm.h"
#include "TargetFilter.hpp"
#include "ServerEntry.h"
#include "Dx7Api.hpp"
#include "PlayerLoginInfo.hpp"
#include "aoa_sound.hpp"
#include "AoA_Notify.hpp"
#include "AoA_DispMgr.hpp"
#include "ClientComm.h"
#include "OCHdlr.hpp"
#include "AoAScene.h"
#include "DxBox.hpp"
#include "AoA_Gunshot.hpp"
#include "AoAGame.h"
#include "AIScript.hpp"
#include "AOAStationDlg.h"
#include "AoAAssert.hpp"
#include "AoAClient.h"
#include "Params.hpp"
#include "Compress.hpp"
#include "GunSystemData.hpp"
#pragma hdrstop
#line 36 "Z:\\src\\AoAClientCode\\AoA_Client_Comm.cpp"

// SArenaInfo's implicit destructor (four strings), emitted here
// FUNCTION: AOA_2_8_0 0x436160
// ??1SArenaInfo@@QAE@XZ

// The packet switch (0x434080) calls every handler that is not written in place,
// however small, so only functions marked inline were expanded in this file.
#pragma auto_inline(off)

extern HWND g_hResDlg;                           // 0x5e3504 (the update dialog)
void RefreshUpdateWnd();                            // 0x445ab0 (placeholder name)
long GetFileLength(FILE* pf);                        // 0x56d650
extern CTimer* g_pcTime;                            // 0x5e350c

// Layout checks.
typedef char CheckServerEntry[sizeof(SServerEntry) == 0x574 ? 1 : -1];
typedef char CheckGameServer[sizeof(SGameServer) == 0x80 ? 1 : -1];
typedef char CheckAoAComm[sizeof(CAOAComm) == 0xf54 ? 1 : -1];
typedef char CheckClientComm[sizeof(CClientComm) == 0x12c0 ? 1 : -1];

// GLOBAL: AOA_2_8_0 0x5e2ea4
CClientComm* CClientComm::s_pThis;
DWORD g_dwUnused;                      // 0x5e2ea8 nothing in the exe refers to it (placeholder name)

#define SAFE_DELETE(p) { if ((p) != NULL) { delete (p); (p) = NULL; } }

inline void CClientComm::FreeRecs()
{
    while (m_pUnkfa4 != NULL)
    {
        SClientCommRec* pNext = m_pUnkfa4->m_pNext;
        delete m_pUnkfa4;
        m_pUnkfa4 = pNext;
    }
}

inline void CClientComm::SendPings()
{
    bool* pbRunning = &s_pThis->m_bPingsRunning;
    *pbRunning = true;
    g_cLog.Printf("what is 6x7?");
    while (s_pThis != NULL && m_bRunPings)
    {
        Sleep(10);
        if (g_pcTime == NULL)
            break;
        if (s_pThis == NULL)
            return;
        if (g_pcTime->m_dwNow > m_dwLastSend + 4000)
        {
            SendKeepAlive(0, 1);
            m_dwLastSend = g_pcTime->m_dwNow;
        }
    }
    if (s_pThis != NULL)
        *pbRunning = false;
}

// FUNCTION: AOA_2_8_0 0x432af0
// ??0CClientComm@@QAE@XZ
CClientComm::CClientComm()
{
    s_pThis = this;
    m_bUnk1131 = true;
    m_bToStation = true;
    m_bUnkfd4 = true;
    m_bRunPings = true;
    m_dwDownloadTotal = 0;
    m_pcRecvBuffer = NULL;
    m_pcHttpHeader = NULL;
    m_pServers = NULL;
    m_pStationLogin = NULL;
    m_pcPacker = NULL;
    m_pUnkf5c = NULL;
    m_pcFileNames = NULL;
    m_pGameServers = NULL;
    m_dwGameServerCount = 0;
    m_lWatchdog = 1000;
    m_lGrace = 7000;
    m_pUnkfa4 = NULL;
    m_pcOCHdlr = NULL;
    m_acRestartText[0] = '\0';
    m_bPingsRunning = false;
    m_bSquadNoticeShown = false;
    m_usStationPort = 0;
    m_dwVerifyTotal = 0;
    m_dwVerifyDone = 0;
}

// SYNTHETIC: AOA_2_8_0 0x432c30
// ??_GCClientComm@@UAEPAXI@Z

// FUNCTION: AOA_2_8_0 0x432c50
// ??1CClientComm@@UAE@XZ
CClientComm::~CClientComm()
{
    s_pThis = NULL;
    m_bRunPings = false;
    FreeRecs();
    SAFE_DELETE(m_pServers);
    SAFE_DELETE(m_pcPeerAddr);
    SAFE_DELETE(m_pStationLogin);
    SAFE_DELETE(m_pcPacker);
    SAFE_DELETE(m_pUnkf5c);
    SAFE_DELETE(m_pcFileNames);
    SAFE_DELETE(m_pcRecvBuffer);
    SAFE_DELETE(m_pcHttpHeader);
    SAFE_DELETE(m_pGameServers);
    SAFE_DELETE(m_pcOCHdlr);
}

// Thread that sends 0x488070 every four seconds while the comm is running.
// FUNCTION: AOA_2_8_0 0x432e70
// ?PingThread@CClientComm@@SAXPAX@Z
void __cdecl CClientComm::PingThread(void* pArg)
{
    if (s_pThis != NULL)
    {
        s_pThis->SendPings();
        _endthread();
    }
    else
        _endthread();
}

// FUNCTION: AOA_2_8_0 0x432f30
// ?Init@CClientComm@@QAEXG@Z
void CClientComm::Init(WORD wPort)
{
    CAOAComm::Init(wPort);
    if (!m_bPingsRunning)
    {
        m_bRunPings = true;
        _beginthread(PingThread, 0, NULL);
    }
    m_dwUnkf50 = (DWORD)-1;
    m_byUnk11c5 = 3;
    m_dwConnectError = 0;
    m_iRecvFileState = 4;
    m_iSocketsLost = 0;
    m_dwUnkf9c = 0;
    m_uDownloadErrors = 0;
    m_dwRecvDone = 0;
    m_dwRecvTotal = 0;
    m_dwRecvStart = 0;
    m_dwGameServerCount = 0;
    m_bUnkfd4 = true;
    m_pcRecvBuffer = new char[0x2000];
    m_pcHttpHeader = new char[0x1000];
    m_acHttpRequest[0] = '\0';
    m_acLocalFile[0] = '\0';
    m_acDataFile[0] = '\0';
    m_bUnk1130 = false;
    g_pcWorld->GetParams()->GetValue("EVENTCHECKWATCHDOGS", &m_alEventPeriod[EVENT_CHECK_WATCHDOGS]);
    g_pcWorld->GetParams()->GetValue("EVENTRETRYMESSAGES", &m_alEventPeriod[EVENT_RETRY_MESSAGES]);
    g_pcWorld->GetParams()->GetValue("EVENTUPDATEPOSITIONS", &m_alEventPeriod[EVENT_UPDATE_POSITIONS]);
    g_pcWorld->GetParams()->GetValue("EVENTZEROOUTOFRANGE", &m_alEventPeriod[EVENT_ZERO_OUT_OF_RANGE]);
    g_pcWorld->GetParams()->GetValue("EVENTCLEARINCOMINGDAMAGE", &m_alEventPeriod[EVENT_CLEAR_INCOMING_DAMAGE]);
    g_pcWorld->GetParams()->GetValue("EVENTCOMPUTEEW", &m_alEventPeriod[EVENT_COMPUTE_EW]);
    g_pcWorld->GetParams()->GetValue("EVENTCHECKMISSILELOCKS", &m_alEventPeriod[EVENT_CHECK_MISSILE_LOCKS]);
    g_pcWorld->GetParams()->GetValue("EVENTREFRESHWORLDINTERNALS", &m_alEventPeriod[EVENT_REFRESH_WORLD_INTERNALS]);
    g_pcWorld->GetParams()->GetValue("EVENTSENDSCOREINFO", &m_alEventPeriod[EVENT_SEND_SCORE_INFO]);
    g_pcWorld->GetParams()->GetValue("EVENTREQUESTNOTIFYLIST", &m_alEventPeriod[EVENT_REQUEST_NOTIFY_LIST]);
    g_pcWorld->GetParams()->GetValue("EVENTCHECKBOUNTYDIST", &m_alEventPeriod[EVENT_CHECK_BOUNTY_DIST]);
    g_pcWorld->GetParams()->GetValue("EVENTRESETCOMMSTATS", &m_alEventPeriod[EVENT_RESET_COMM_STATS]);
    g_pcWorld->GetParams()->GetValue("EventPropogateDelayedFire", &m_alEventPeriod[EVENT_PROPAGATE_DELAYED_FIRE]);
    g_pcWorld->GetParams()->GetValue("EventClientPingStation", &m_alEventPeriod[EVENT_CLIENT_PING_STATION]);
    g_pcWorld->GetParams()->GetValue("EventSendRequestGameServerList", &m_alEventPeriod[EVENT_REQUEST_GAME_SERVER_LIST]);
    g_pcWorld->GetParams()->GetValue("CLIENTWATCHDOG", &m_lWatchdog);
    g_pcWorld->GetParams()->GetValue("CLIENTGRACE", &m_lGrace);
    for (unsigned int i = 0; i < EVENT_COUNT; i++)
        SetNextEvent(i);
    g_pcWorld->GetParams()->GetValue("STATION_TCPJOBPORT", &m_usStationPort);
    m_pServers = NULL;
    m_iState = CONNECT_PENDING;
    m_pStationLogin = NULL;
    m_cUnkf61 = 0;
    m_cUnkf62 = 0;
    m_pcPacker = new CSystemPacker;
    m_bUnkf63 = 0;
    m_iUnkf90 = -1;
    m_pUnkf5c = NULL;
    m_pcFileNames = new CDataFileNames;
    m_pcOCHdlr = new COCHdlr;
    m_acRestartText[0] = '\0';
    m_bNotifyAutoLogin = false;
    m_bResumeFlight = false;
    m_cNotifyAddr.s_addr = 0;

    FILE* pFile = fopen("notify_state.dat", "r");
    if (pFile != NULL)
    {
        DWORD dwTime;
        fscanf(pFile, "%d %d %f %f %f %d", &m_cNotifyAddr, &dwTime, &m_afNotifyPos[0], &m_afNotifyPos[1],
               &m_afNotifyPos[2], &m_iNotifyUnk11f4);
        fclose(pFile);
        _unlink("notify_state.dat");
        DWORD dwLimit = dwTime + 20000;
        if (g_pcTime->Now() < dwLimit)
        {
            g_cLog.Printf("CClientComm::Init BF enable");
            _unlink("execchk.bin");
            g_bAutoLogin = true;
            m_bNotifyAutoLogin = true;
        }
        else
            g_cLog.Printf("CClientComm::Init BF enable [%ld][%ld]", g_pcTime->m_dwNow, dwLimit);
    }
    else
        g_cLog.Printf("notify_state.dat not found");
}

// FUNCTION: AOA_2_8_0 0x4333d0
// ?RequestTreatiesTo@CClientComm@@UAEXPBD@Z
void CClientComm::RequestTreatiesTo(const char* pcName)
{
    Send(pcName, NULL, 8, NULL);
}

// FUNCTION: AOA_2_8_0 0x4333f0
// ?RequestTreatiesFrom@CClientComm@@UAEXPBD@Z
void CClientComm::RequestTreatiesFrom(const char* pcName)
{
    Send(pcName, NULL, 9, NULL);
}

// FUNCTION: AOA_2_8_0 0x433410
// ?RequestTreatiesWith@CClientComm@@UAEXPBD@Z
void CClientComm::RequestTreatiesWith(const char* pcName)
{
    Send(pcName, NULL, 10, NULL);
}

// FUNCTION: AOA_2_8_0 0x433430
// ?SetSquad@CClientComm@@UAEXK@Z
void CClientComm::SetSquad(DWORD dwSquad)
{
    char acBuf[16];
    if (dwSquad != 0)
    {
        sprintf(acBuf, "%d", dwSquad);
        Send(acBuf, NULL, 12, NULL);
    }
}

// Count a failed download and start the current file again.
#define RETRY_DOWNLOAD() { m_uDownloadErrors++; StartDownload(); }

// FUNCTION: AOA_2_8_0 0x433470
// ?DownloadFile@CClientComm@@QAEXPBD00KG@Z
void CClientComm::DownloadFile(const char* pcFile, const char* pcHost, const char* pcName, DWORD dwSize, WORD wPort)
{
    strcpy(m_acDataFile, pcName);
    strcpy(m_acLocalFile, pcFile);
    sprintf(m_acHttpRequest, "GET http://%s/aoaresource/%s HTTP/1.1\r\nhost: %s\r\n\r\n", pcHost, m_acLocalFile, pcHost);
    m_dwRecvTotal = dwSize;
    m_dwRecvDone = 0;
    m_dwUnkfa8 = 0;
    hostent* psHost = gethostbyname(pcHost);
    if (psHost == NULL)
    {
        g_cLog.Printf("PANIC ::DownloadFile could not resolve host to IP [%s]", pcHost);
        RETRY_DOWNLOAD();
        return;
    }
    _chmod(pcFile, S_IWRITE);
    FILE* pFile = fopen(pcFile, "w");
    if (pFile == NULL)
    {
        g_cLog.Printf("PANIC ::DownloadFile could not open %s", pcFile);
        RETRY_DOWNLOAD();
        return;
    }
    fclose(pFile);

    SStationRequest cReq;
    memset(&cReq, 0, sizeof(cReq));
    m_iRecvFileState = 1;
    cReq.m_dwState = 0;
    cReq.m_hSocket = socket(AF_INET, SOCK_STREAM, 0);
    if (cReq.m_hSocket == INVALID_SOCKET)
    {
        g_cLog.Printf("PANIC ::DownloadFile Got Connect Error %d on resource get", m_dwConnectError);
        if (gethostbyname(pcHost) == NULL)
        {
            g_cLog.Printf("PANIC ::DownloadFile could not resolve host to IP [%s]", pcHost);
            RETRY_DOWNLOAD();
            return;
        }
        RETRY_DOWNLOAD();
        return;
    }
    WSAAsyncSelect(cReq.m_hSocket, g_hMain, WM_STATION_SOCKET, FD_READ | FD_CONNECT | FD_CLOSE);
    sockaddr_in cAddr;
    cAddr.sin_family = AF_INET;
    cAddr.sin_port = htons(wPort);
    memcpy(&cAddr.sin_addr, psHost->h_addr, psHost->h_length);
    cReq.m_uSize = 64000;
    connect(cReq.m_hSocket, (sockaddr*)&cAddr, sizeof(cAddr));
    m_cStationReqs.Add(&cReq);
}

// The log text calls it "::DoWMCommand".
// FUNCTION: AOA_2_8_0 0x433760
// ?DoWMCommand@CClientComm@@QAE_NIIJ@Z
bool CClientComm::DoWMCommand(UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    switch (WSAGETSELECTEVENT(lParam))
    {
    case FD_READ:
        TCPRead((short)wParam);
        break;
    case FD_CONNECT:
        m_dwConnectError = WSAGETSELECTERROR(lParam);
        if (m_dwConnectError == 0)
        {
            TCPConnect((short)wParam);
            break;
        }
        g_cLog.Printf("PANIC ::DoWMCommand Got Connect Error %d on resource get", m_dwConnectError);
        ShutdownTCPBySocket((short)wParam);
        m_uDownloadErrors++;
        m_iRecvFileState = 4;
        break;
    case FD_CLOSE:
        {
            SOCKET hSocket = (short)wParam;
            SStationRequest* psReq = FindStationReq(hSocket);
            if (psReq != NULL && psReq->m_dwState == 0 && m_iRecvFileState != 4)
            {
                g_cLog.Printf("WARNING ::DoWMCommand server closed socket too soon");
                closesocket(hSocket);
                m_iSocketsLost++;
                RETRY_DOWNLOAD();
            }
        }
        break;
    default:
        g_cLog.Printf("PANIC ::DoWMCommand reached default on %d", WSAGETSELECTEVENT(lParam));
        break;
    }
    return true;
}

// FUNCTION: AOA_2_8_0 0x4338f0
// ?GetRecvProgress@CClientComm@@QAEXPAK0000@Z
void CClientComm::GetRecvProgress(DWORD* pdwTotal, DWORD* pdwDone, DWORD* pdwRate,
                                  DWORD* pdwA, DWORD* pdwB)
{
    DWORD dwSecs = (g_pcTime->Now() - m_dwRecvStart) / 1000;
    if (dwSecs != 0)
        *pdwRate = (g_pcTime->m_dwNow - m_dwRecvStart) / 1000 == 0 ? 0 : m_dwRecvDone / dwSecs;
    else
        *pdwRate = 0;

    *pdwTotal = m_dwRecvTotal;
    *pdwDone = m_dwRecvDone;
    if (*pdwDone > *pdwTotal)
        *pdwDone = *pdwTotal;
    *pdwA = m_dwDownloadTotal;
    *pdwB = m_dwDownloadDone;
    if (*pdwB > *pdwA)
        *pdwB = *pdwA;
}

// FUNCTION: AOA_2_8_0 0x4339a0
// ?GetVerifyProgress@CClientComm@@QAEXPAK0@Z
void CClientComm::GetVerifyProgress(DWORD* pdwA, DWORD* pdwB)
{
    *pdwA = m_dwVerifyTotal;
    *pdwB = m_dwVerifyDone;
}

// FUNCTION: AOA_2_8_0 0x4339c0
// ?GetDataFileText@CClientComm@@QAEPADXZ
char* CClientComm::GetDataFileText()
{
    strcpy(m_acDataFileText, m_acDataFile);
    for (unsigned int i = 0; i < strlen(m_acDataFileText); i++)
    {
        if (m_acDataFileText[i] == '$')
            m_acDataFileText[i] = ' ';
    }
    return m_acDataFileText;
}

// FUNCTION: AOA_2_8_0 0x433a30
// ?SetRecvFileState@CClientComm@@QAEXH@Z
void CClientComm::SetRecvFileState(int iState)
{
    g_cLog.Printf("recv file state being set to [%d]", iState);
    m_iRecvFileState = iState;
}

// FUNCTION: AOA_2_8_0 0x433a60
// ?SendCommand3@CClientComm@@QAEXPBUSOCRequest@@@Z
void CClientComm::SendCommand3(const SOCRequest* pcData)
{
    Send(NULL, NULL, 3, pcData);
}

// FUNCTION: AOA_2_8_0 0x433a80
// ?SetVessel@CClientComm@@QAEXPBD@Z
void CClientComm::SetVessel(const char* pcStr)
{
    strcpy(m_acVessel, pcStr);
}

// FUNCTION: AOA_2_8_0 0x433ab0
// ?SetServerAddr@CClientComm@@QAEXPBDH@Z
void CClientComm::SetServerAddr(const char* pcHost, int iId)
{
    SServerEntry* pEntry = FindServer(iId);
    if (pEntry != NULL)
        pEntry->m_cAddr.m_cAddr.sin_addr.s_addr = inet_addr(pcHost);
}

// FUNCTION: AOA_2_8_0 0x433af0
// ?SetLoginServer@CClientComm@@QAEHPBDG@Z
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

// FUNCTION: AOA_2_8_0 0x433bd0
// ?ConnectToStation@CClientComm@@QAEHPAUSStationLogin@@HD@Z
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

    CGameNet* pNet = g_pcWorld->m_acSelf[0].m_pNet;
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
    m_iState = SendConnectRequest(m_pStationLogin, &pNet->m_cServer, cMode);
    g_cLog.Printf("CClientComm::ConnectToStation reports[%d]", m_iState);
    return m_iState;
}

// FUNCTION: AOA_2_8_0 0x433d00
// ?RequestGameserverConnect@CClientComm@@QAEHH@Z
int CClientComm::RequestGameserverConnect(int iServer)
{
    m_iGameServer = iServer;
    m_acRestartText[0] = '\0';
    CGameNet* pNet = g_pcWorld->m_acSelf[0].m_pNet;
    pNet->m_cServer.Set(inet_addr(m_pGameServers[iServer].m_acHost),
                        m_pGameServers[iServer].GetPort());
    g_cLog.Printf("CClientComm::RequestGameserverConnect %d", iServer);
    m_bConnecting = true;
    m_bToStation = false;
    m_iGameServer = iServer;
    m_dwTimeout = g_pcTime->m_dwNow + 10000;
    m_dwNextConnectTry = 0;
    m_cMode = 0;
    CSockAddr* pAddr = &g_pcWorld->m_acSelf[0].m_pNet->m_cServer;
    SendConnectRequest(m_pStationLogin, pAddr, 0);
    return 10;
}

// FUNCTION: AOA_2_8_0 0x433dc0
// ?GetState@CClientComm@@QAEHPAD00@Z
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

// FUNCTION: AOA_2_8_0 0x433e00
// ?SendReportLogData@CClientComm@@QAEXPBDIK@Z
void CClientComm::SendReportLogData(const char* pcText, unsigned int uLen, DWORD dwArg)
{
    if (g_pcWorld == NULL)
        return;
    CPlayer* pcSelf = g_pcWorld->GetSelf();
    if (!pcSelf->IsChatEnabled())
    {
        g_cLog.Printf("WARNING ::SendReportLogData attempted but server not connected");
        return;
    }
    if (uLen > sizeof(SReportLogMsg))
    {
        g_cLog.Printf("WARNING ::SendReportLogData Out of Range uData[%d]", uLen);
        return;
    }
    memset(pcSelf->m_pNet->m_cServer.m_abData, 0, sizeof(SReportLogMsg));
    SReportLogMsg* pcMsg = (SReportLogMsg*)pcSelf->m_pNet->m_cServer.m_abData;
    pcMsg->m_dwArg = dwArg;
    pcMsg->m_wLen = (WORD)uLen;
    memcpy(pcMsg->m_acText, pcText, uLen);
    CSockAddr* pcPacket = &pcSelf->m_pNet->m_cServer;
    pcPacket->m_uSize = uLen + 6;
    pcPacket->m_cTrailer.m_byType = PACKET_REPORT_LOG;
    SendToPeer(pcPacket, false);
}

// FUNCTION: AOA_2_8_0 0x433ed0
// ?Send@CClientComm@@QAEXPBD0EPBUSOCRequest@@@Z
void CClientComm::Send(const char* pcName, const char* pcPassword, BYTE byType,
                       const SOCRequest* pcData)
{
    if (m_pcPeerAddr != NULL)
    {
        SStationRequest cReq;
        memset(&cReq, 0, sizeof(cReq));
        if (pcName != NULL)
            strcpy(cReq.m_acName, pcName);
        if (pcPassword != NULL)
            strcpy(cReq.m_acPassword, pcPassword);
        cReq.m_byType = byType;
        cReq.m_dwPlayerId = g_pcWorld->GetSelf()->m_pPlayer->m_dwId;
        if (pcData != NULL)
            cReq.m_cData = *pcData;
        cReq.m_byType = byType;
        cReq.m_byPlayerAccess = (BYTE)g_pcWorld->GetSelf()->m_pPlayer->m_dwAccess;
        if (pcName != NULL)
            strcpy(cReq.m_acName, pcName);
        if (pcPassword != NULL)
            strcpy(cReq.m_acPassword, pcPassword);
        cReq.m_dwState = 1;
        cReq.m_hSocket = socket(AF_INET, SOCK_STREAM, 0);
        WSAAsyncSelect(cReq.m_hSocket, g_hMain, WM_STATION_SOCKET,
                       FD_READ | FD_CONNECT | FD_CLOSE);

        sockaddr_in cAddr;
        cAddr.sin_family = AF_INET;
        cAddr.sin_port = htons(m_usStationPort);
        cAddr.sin_addr = m_pcPeerAddr->m_cAddr.sin_addr;
        connect(cReq.m_hSocket, (sockaddr*)&cAddr, sizeof(cAddr));
        m_cStationReqs.Add(&cReq);
    }
}

// What the client does with each packet of a game or station server (the names
// after the numbers come from the handlers' log texts or are placeholders).
enum
{
    PACKET_CONNECT_REQUEST    = 0x0a,
    PACKET_ACK_CONNECT        = 0x0b,
    PACKET_SQUAD_PLAYER       = 0x0d,
    PACKET_NAME_LIST          = 0x10,
    PACKET_RUN_UPDATE         = 0x12,
    PACKET_SERVER_REQUEST_ACK = 0x14,
    PACKET_HTTP_RESOURCES     = 0x16,
    PACKET_HTTP_START         = 0x18,
    PACKET_POSITION_UPDATE    = 0x1f,
    PACKET_MESSAGE            = 0x21,
    PACKET_POSITION_UPDATE_2  = 0x23,
    PACKET_SELF_POSITION      = 0x24,
    PACKET_LOAD_OBJECT        = 0x25,
    PACKET_LOAD_PLAYER        = 0x26,
    PACKET_CHANGE_VESSEL      = 0x27,
    PACKET_MISSILE_LAUNCH     = 0x2a,
    PACKET_ENTER_FLIGHT_LOOP  = 0x2c,
    PACKET_REMOVE_SELF        = 0x2d,
    PACKET_COMM_PARAM         = 0x2e,
    PACKET_CHANGE_GFX         = 0x2f,
    PACKET_MISSILE_IMPACT     = 0x30,
    PACKET_CHANGE_MANEUVER    = 0x32,
    PACKET_CHANGE_THRUST      = 0x33,
    PACKET_CHANGE_ECM         = 0x35,
    PACKET_CHANGE_ECCM        = 0x36,
    PACKET_YOU_DIE            = 0x39,
    PACKET_I_HIT              = 0x3a,
    PACKET_SHIP_RESET         = 0x3b,
    PACKET_WYSIWYG_DAMAGE     = 0x3d,
    PACKET_HANG_UP            = 0x3e,
    PACKET_UNKNOWN_3F         = 0x3f,
    PACKET_PLAY_SOUND         = 0x40,
    PACKET_GUN_GRADE          = 0x41,
    PACKET_PLAYER_INFO_SELF   = 0x42,
    PACKET_SPAWN_POWERUP      = 0x43,
    PACKET_REMOVE_SHIP        = 0x45,
    PACKET_TOGGLE_1F8         = 0x46,
    PACKET_SWAP_VESSEL        = 0x47,
    PACKET_COLLISION          = 0x48,
    PACKET_DISABLE_OBJECT     = 0x49,
    PACKET_OBJECT_TO_TEAM     = 0x50,
    PACKET_EMIT_SOUND         = 0x51,
    PACKET_HIT_FLAG           = 0x52,
    PACKET_MOVE_POWERUP       = 0x53,
    PACKET_SPEC_MODE          = 0x54,
    PACKET_AYE_AYE            = 0x6a,
    PACKET_SET_PARAM          = 0x6d,
    PACKET_STORED_PLAYER      = 0x6e,
    PACKET_SAFE_ZONE          = 0x71,
    PACKET_TARGET_WINDOW      = 0x73,
    PACKET_ONLINE_GAME_INFO   = 0x78,
    PACKET_LISTENER_COMMAND   = 0x7b,
    PACKET_MOTD_COUNT         = 0x7e,
    PACKET_MOTD_MESSAGE       = 0x7f,
    PACKET_ENTER_PRIV_MODE    = 0x85,
    PACKET_EXIT_PRIV_MODE     = 0x86,
    PACKET_DIRECT_MESSAGE     = 0x87,
    PACKET_SQUAD_LIST         = 0x88,
    PACKET_SQUAD_MESSAGE      = 0x89,
    PACKET_SQUAD_MGR_ACTIVE   = 0x8b,
    PACKET_SHIP_LIST          = 0x8c,
    PACKET_PASSWORD_REPLY     = 0x8e,
    PACKET_TRANSFER_FLAG      = 0x8f,
    PACKET_IGNORED_91         = 0x91,
    PACKET_SHIP_FLAG          = 0x92,
    PACKET_OC_RESULT          = 0x96,
    PACKET_SELF_SHIP          = 0x99,
    PACKET_HANDLE_LIST        = 0x9a,
    PACKET_PLAYER_INFO        = 0x9d,
    PACKET_REFRESH_WORLD      = 0x9f,
    PACKET_RESTART            = 0xa1,
    PACKET_WING_TARGET        = 0xa7,
    PACKET_TFC_GAME           = 0xa9,
    PACKET_SQUAD_TRANSFER     = 0xaa,
    PACKET_SQUAD              = 0xab
};

// The bodies of those packets that are handled right here.
#pragma pack(push, 1)
struct SVesselChange
{
    char m_acVessel[0x40];          // +0x00
    char m_acDatabase[0x40];        // +0x40
    BYTE m_bySelf;                  // +0x80
};
struct SCommParam
{
    int   m_iId;                    // +0x0
    float m_fValue;                 // +0x4
};
struct SGfxChange
{
    BYTE m_bySelf;                  // +0x0
    char m_acName[0x20];            // +0x1
};
struct SThrustChange
{
    WORD  m_wAccel;                 // +0x0
    WORD  m_wVel;                   // +0x2
};
struct SPosition
{
    float m_fX, m_fY, m_fZ;
};
struct SIHit
{
    DWORD m_dwId;                   // +0x0
    float m_fX, m_fY, m_fZ;         // +0x4 the new velocity
};
struct SShipReset
{
    BYTE m_bySelf;
};
struct SUnknown3f
{
    float m_f0, m_f4;
};
struct SPlaySound
{
    int  m_iSound;                  // +0x0
    BYTE m_ucVolume;                // +0x4
};
struct SGunGradeMsg
{
    WORD  m_wGrade;                 // +0x0
    float m_fDamage;                // +0x2
    float m_fDamageScale;           // +0x6
};
struct SCollision
{
    DWORD     m_dwId;               // +0x0
    DWORD     uTagT;                // +0x4
    D3DVECTOR m_vPos;               // +0x8
};
struct SMovePowerup
{
    WORD  m_wId;                    // +0x0
    float m_fX, m_fY, m_fZ;         // +0x2
};
struct SStoredPlayer
{
    WORD m_wSelf;                   // +0x0 0: the own ship
    BYTE m_abPlayer[1];             // +0x2 a CGamePlayer
};
struct SSquadPlayer
{
    DWORD m_dwId;                   // +0x00
    char  m_acName[0x24];           // +0x04
    BYTE  m_byRank;                 // +0x28
};
#pragma pack(pop)

// GLOBAL: AOA_2_8_0 0x5ceb44
static float s_fUnk5ceb44 = 1.0f;         // nothing reads these two
// GLOBAL: AOA_2_8_0 0x5ceb48
static float s_fUnk5ceb48 = 1.0f;

inline void CClientComm::ReceiveLoadObject()
{
    g_pcWorld->LoadObject((SLoadObject*)m_cPeer.m_abData);
    if (!g_pcScene->m_bFlightModeActive)
    {
        g_pcWorld->GetParams()->GetValue("FLIGHTLOOPWATCHDOGTIMEOUT", &m_lFlightWatchdog);
        m_lFlightWatchdog += g_pcTime->Now();
        m_byUnk11c5 = 3;
        Unknown565840(0, 3);
    }
}

inline void CClientComm::ReceiveEnterFlightLoop()
{
    g_cLog.Printf("CClientComm::ReceiveEnterFlightLoop Setting up flight game loop");
    RequestNewShipLoad(m_acVessel);
    g_pcScene->SetupFlightMode();
    g_pcWorld->GetSelf()->m_bPlayerInfoSet = false;
}

inline void CClientComm::ReceiveChangeVessel()
{
    SVesselChange* psMsg = (SVesselChange*)m_cPeer.m_abData;
    CPlayer* pcSelf = &g_pcWorld->m_acSelf[psMsg->m_bySelf];
    g_pcWorld->GetAllies()->RemoveObject(pcSelf);
    g_pcWorld->ChangeObjectVessel(pcSelf, psMsg->m_acVessel, psMsg->m_acDatabase);
}

inline void CClientComm::ReceiveRemoveSelf()
{
    g_pcWorld->RemoveSelf(*(BYTE*)m_cPeer.m_abData);
}

inline void CClientComm::ReceiveRemoveShip()
{
    g_pcWorld->RemoveShip(*(WORD*)m_cPeer.m_abData);
}

inline void CClientComm::ReceiveCommParam()
{
    SCommParam* psMsg = (SCommParam*)m_cPeer.m_abData;
    g_cLog.Printf("setting comm param [%d] to [%f]", psMsg->m_iId, psMsg->m_fValue);
    SetCommParam(psMsg->m_iId, psMsg->m_fValue);
}

inline void CClientComm::ReceiveChangeGfx()
{
    g_cLog.Printf("ReceiveChangeGfx");
    SGfxChange* psMsg = (SGfxChange*)m_cPeer.m_abData;
    g_pcWorld->ChangeObjectGfx(&g_pcWorld->m_acSelf[psMsg->m_bySelf], psMsg->m_acName);
}

inline void CClientComm::ReceiveChangeManeuver()
{
    STurnRates* psRates = (STurnRates*)m_cPeer.m_abData;
    g_cLog.Printf("Change Manuever received: [%d:%d] [%d:%d] [%d:%d]", psRates->m_usAccelX, psRates->m_usRateX,
                  psRates->m_usAccelY, psRates->m_usRateY, psRates->m_usAccelZ, psRates->m_usRateZ);
    g_pcWorld->SetSelfTurnRates(psRates);
}

inline void CClientComm::ReceiveChangeThrust()
{
    SThrustChange* psMsg = (SThrustChange*)m_cPeer.m_abData;
    g_cLog.Printf("Change Thrust received [Acc %d:Vel %d]", psMsg->m_wAccel, psMsg->m_wVel);
    g_pcWorld->SetSelfThrottle(psMsg->m_wAccel, psMsg->m_wVel);
}

inline void CClientComm::ReceiveSelfPosition()
{
    SPosition* psMsg = (SPosition*)m_cPeer.m_abData;
    g_pcWorld->GetSelf()->m_sState.SetPos(psMsg->m_fX, psMsg->m_fY, psMsg->m_fZ);
}

inline void CClientComm::ReceiveChangeECM()
{
    int* piMsg = (int*)m_cPeer.m_abData;
    g_cLog.Printf("Change ECM received: [%d]", *piMsg);
    CPlayer* pcSelf = g_pcWorld->GetSelf();
    pcSelf->m_fECM = (float)*piMsg;
    pcSelf->m_bHasECM = true;
}

inline void CClientComm::ReceiveChangeECCM()
{
    int* piMsg = (int*)m_cPeer.m_abData;
    g_cLog.Printf("Change ECCM received: [%d]", *piMsg);
    CPlayer* pcSelf = g_pcWorld->GetSelf();
    pcSelf->m_fECCM = (float)*piMsg;
    pcSelf->m_bHasECCM = true;
}

inline void CClientComm::ReceiveIHit()
{
    SIHit* psMsg = (SIHit*)m_cPeer.m_abData;
    CGameShip* pcShip = g_pcWorld->FindShipByNetId(psMsg->m_dwId);
    g_cLog.Printf("I hit [%s] (now {%.1f, %.1f, %.1f}!", pcShip->m_szName, psMsg->m_fX, psMsg->m_fY, psMsg->m_fZ);
    g_pcWorld->GetSelf()->m_sState.SetVelocity(psMsg->m_fX, psMsg->m_fY, psMsg->m_fZ);
    g_pcWorld->NotifyTracker((DWORD)pcShip);
}

inline void CClientComm::ReceiveShipReset()
{
    SShipReset sMsg = *(SShipReset*)m_cPeer.m_abData;
    g_cLog.Printf("Server commanding a ship reset of [%d]", sMsg.m_bySelf);
    g_pcWorld->RefillSelf(sMsg.m_bySelf);
}

inline void CClientComm::ReceiveHangUp()
{
    g_cLog.Printf("being commanded to hang up. doing it");
    g_pcWorld->GetSelf()->m_bLostServer = false;
}

inline void CClientComm::ReceiveUnknown3f()
{
    s_fUnk5ceb44 = ((SUnknown3f*)m_cPeer.m_abData)->m_f0;
    s_fUnk5ceb48 = ((SUnknown3f*)m_cPeer.m_abData)->m_f4;
}

inline void CClientComm::ReceivePlaySound()
{
    g_pcSound->SetVolume(((SPlaySound*)m_cPeer.m_abData)->m_iSound, ((SPlaySound*)m_cPeer.m_abData)->m_ucVolume);
    g_pcSound->Play(((SPlaySound*)m_cPeer.m_abData)->m_iSound, 0, 1);
}

inline void CClientComm::ReceiveGunGrade()
{
    SGunGradeMsg* psMsg = (SGunGradeMsg*)m_cPeer.m_abData;
    g_asGunGrades[psMsg->m_wGrade].fDamageScale = psMsg->m_fDamageScale;
    g_asGunGrades[psMsg->m_wGrade].usDamage = (unsigned short)psMsg->m_fDamage;
}

inline void CClientComm::ReceiveSelfPlayerInfo()
{
    g_pcWorld->SetSelfPlayerInfo((SPlayerInfoMsg*)m_cPeer.m_abData);
}

inline void CClientComm::ReceiveToggleHitBySelf()
{
    g_pcWorld->GetSelf()->m_bHitBySelf = !g_pcWorld->GetSelf()->m_bHitBySelf;
}

inline void CClientComm::ReceiveSwapVessel()
{
    g_pcWorld->SwapVessel((char*)m_cPeer.m_abData);
}

inline void CClientComm::ReceiveMovePowerupTo()
{
    SMovePowerup* psMsg = (SMovePowerup*)m_cPeer.m_abData;
    CGameShip* pcShip = g_pcWorld->GetShip(psMsg->m_wId);
    if (!pcShip->m_bActive)
    {
        g_cLog.Printf("WARNING ::ReceiveMovePowerupTo obj not active %d", psMsg->m_wId);
        return;
    }
    pcShip->SetEnabled(false);
    pcShip->m_iReturnTime = 5000;
    pcShip->m_sState.SetPos(psMsg->m_fX, psMsg->m_fY, psMsg->m_fZ);
}

inline void CClientComm::ReceiveSpecMode()
{
    SSpecMode* psMsg = (SSpecMode*)m_cPeer.m_abData;
    CPlayer* pcSelf = g_pcWorld->FindSelfByNetId(psMsg->m_dwSelfId);
    if (pcSelf == NULL)
        return;
    if (!pcSelf->m_bActive)
    {
        g_cLog.Printf("WARNING ::ReceiveSpecMode [%ld] not active", psMsg->m_dwSelfId);
        return;
    }
    g_pcWorld->SetupSpecMode(pcSelf, g_pcWorld->FindShipByNetId(psMsg->m_dwTargetId), psMsg->m_bOn != 0);
}

inline void CClientComm::ReceiveServerRequestConnectAck()
{
    g_cLog.Printf("WARNING ::ReceiveServerRequestConnectAck What am I doing here?");
}

inline void CClientComm::ReceiveListenerCommand()
{
    g_pcWorld->GetSquadMgr()->ProcessReturnCommand((SSquadReturn*)m_cPeer.m_abData);
}

inline void CClientComm::ReceiveHTTPResourceList()
{
    g_cLog.Printf("PANIC- CClientComm::ReceiveHTTPResourceList");
}

inline void CClientComm::ReceiveHTTPStartTransfer()
{
    g_cLog.Printf("PANIC- CClientComm::ReceiveHTTPStartTransfer");
}

inline void CClientComm::ReceiveAyeAye()
{
    ShowSceneMessage("Aye Aye, sir!");
    g_pcWorld->LaunchActiveMissiles(g_pcWorld->GetSelf());
    g_pcWorld->m_pcArena->StepWindow(true);
}

inline void CClientComm::ReceiveSetParam()
{
    g_cLog.Printf("CClientComm::ReceiveSetParam()");
    g_pcWorld->SetParam((SGameParam*)m_cPeer.m_abData);
}

inline void CClientComm::ReceiveUpdateStoredPlayer()
{
    g_cLog.Printf("CClientComm::ReceiveUpdateStoredPlayer");
    SStoredPlayer* psMsg = (SStoredPlayer*)m_cPeer.m_abData;
    CPlayer* pcSelf;
    if (psMsg->m_wSelf != 0)
        pcSelf = &g_pcWorld->m_acSelf[psMsg->m_wSelf];
    else
        pcSelf = g_pcWorld->GetSelf();
    if (pcSelf != NULL)
        pcSelf->SetPlayerInfo((CGamePlayer*)psMsg->m_abPlayer);
    else
        g_cLog.Printf("WARNING CClientComm::ReceiveUpdateStoredPlayer was asked to update NULL player [%d]", psMsg->m_wSelf);
}

inline void CClientComm::ReceiveSafeZone()
{
    g_pcScene->SetMusicMood(*(int*)m_cPeer.m_abData);
}

inline void CClientComm::ReceiveCollision()
{
    SCollision* K = (SCollision*)m_cPeer.m_abData;
    D3DVECTOR vPos;
    vPos.x = K->m_vPos.x;
    vPos.y = K->m_vPos.y;
    vPos.z = K->m_vPos.z;
    #line 1780
    AOA_ASSERT(K->uTagT == g_pcWorld->GetSelfTag());
    g_pcWorld->TrackObject(K->m_dwId, (DWORD)&vPos);
}

inline void CClientComm::ReceiveMissileLaunch()
{
    g_pcWorld->OnReceiveMissileLaunch((SObjectMissile*)m_cPeer.m_abData);
}

inline void CClientComm::ReceiveConnectRequest()
{
    g_cLog.Printf("connect request from [%s]?!", inet_ntoa(m_cPeer.m_cAddr.sin_addr));
}

inline void CClientComm::ReceivePlayersOnlineGameInfo()
{
    g_cLog.Printf("PANIC- cePacketPlayersOnlineGameInfo");
}

inline void CClientComm::ReceiveSquadPlayer()
{
    SSquadPlayer* psMsg = (SSquadPlayer*)m_cPeer.m_abData;
    if (m_pcNotify != NULL)
        m_pcNotify->UpdatePlayer(psMsg->m_acName, psMsg->m_dwId, psMsg->m_byRank, 1);
}

inline void CClientComm::ReceiveHitFlag()
{
    g_pcWorld->ProcessHitFlag((SHitFlag*)m_cPeer.m_abData);
}

inline void CClientComm::ReceiveExitPrivMode()
{
    g_pcWorld->ProcessExitPrivMode((SExitPrivMode*)m_cPeer.m_abData);
}

inline void CClientComm::ReceiveTransferFlag()
{
    g_pcWorld->ProcessTransferFlag((STransferFlag*)m_cPeer.m_abData);
}

inline void CClientComm::ReceiveOCResult()
{
    g_cLog.Printf("PANIC -- CClientComm::ReceiveOCResult");
}

inline void CClientComm::ReceiveSelfShip()
{
    g_pcWorld->SetSelfShip((SSelfShipData*)m_cPeer.m_abData);
}

inline void CClientComm::ReceiveWingTarget()
{
    g_pcWorld->ProcessWingTarget((SWingTarget*)m_cPeer.m_abData);
}

inline void CClientComm::ReceiveTfcGame()
{
    g_pcWorld->SetupTfcGame((int)m_cPeer.m_abData);
}

inline void CClientComm::ReceiveSquadTransfer()
{
    g_pcWorld->PlayerSquadTransfer((SPlayerSquadTransfer*)m_cPeer.m_abData);
}

// FUNCTION: AOA_2_8_0 0x434080
// ?ReceiveExtraPacket@CClientComm@@UAEXXZ
void CClientComm::ReceiveExtraPacket()
{
    switch (m_cPeer.m_cTrailer.m_byType)
    {
    case PACKET_ACK_CONNECT:
        ReceiveAckConnect();
        break;
    case PACKET_LOAD_OBJECT:
        ReceiveLoadObject();
        break;
    case PACKET_LOAD_PLAYER:
        ReceiveLoadPlayer();
        break;
    case PACKET_ENTER_FLIGHT_LOOP:
        ReceiveEnterFlightLoop();
        break;
    case PACKET_CHANGE_VESSEL:
        ReceiveChangeVessel();
        break;
    case PACKET_REMOVE_SELF:
        ReceiveRemoveSelf();
        break;
    case PACKET_REMOVE_SHIP:
        ReceiveRemoveShip();
        break;
    case PACKET_COMM_PARAM:
        ReceiveCommParam();
        break;
    case PACKET_CHANGE_GFX:
        ReceiveChangeGfx();
        break;
    case PACKET_MISSILE_IMPACT:
        ReceiveMissileImpact();
        break;
    case PACKET_CHANGE_MANEUVER:
        ReceiveChangeManeuver();
        break;
    case PACKET_CHANGE_THRUST:
        ReceiveChangeThrust();
        break;
    case PACKET_SELF_POSITION:
        ReceiveSelfPosition();
        break;
    case PACKET_CHANGE_ECM:
        ReceiveChangeECM();
        break;
    case PACKET_CHANGE_ECCM:
        ReceiveChangeECCM();
        break;
    case PACKET_YOU_DIE:
        ReceiveYouDie();
        break;
    case PACKET_I_HIT:
        ReceiveIHit();
        break;
    case PACKET_SHIP_RESET:
        ReceiveShipReset();
        break;
    case PACKET_WYSIWYG_DAMAGE:
        ReceiveWYSIWIGDamage();
        break;
    case PACKET_HANG_UP:
        ReceiveHangUp();
        break;
    case PACKET_UNKNOWN_3F:
        ReceiveUnknown3f();
        break;
    case PACKET_PLAY_SOUND:
        ReceivePlaySound();
        break;
    case PACKET_GUN_GRADE:
        ReceiveGunGrade();
        break;
    case PACKET_PLAYER_INFO_SELF:
        ReceiveSelfPlayerInfo();
        break;
    case PACKET_SPAWN_POWERUP:
        ReceiveSpawnPowerup();
        break;
    case PACKET_TOGGLE_1F8:
        ReceiveToggleHitBySelf();
        break;
    case PACKET_SWAP_VESSEL:
        ReceiveSwapVessel();
        break;
    case PACKET_DISABLE_OBJECT:
        ReceiveDisableObject();
        break;
    case PACKET_OBJECT_TO_TEAM:
        ReceiveObjectToTeam();
        break;
    case PACKET_MOVE_POWERUP:
        ReceiveMovePowerupTo();
        break;
    case PACKET_SPEC_MODE:
        ReceiveSpecMode();
        break;
    case PACKET_SERVER_REQUEST_ACK:
        ReceiveServerRequestConnectAck();
        break;
    case PACKET_LISTENER_COMMAND:
        ReceiveListenerCommand();
        break;
    case PACKET_HTTP_RESOURCES:
        ReceiveHTTPResourceList();
        break;
    case PACKET_HTTP_START:
        ReceiveHTTPStartTransfer();
        break;
    case PACKET_NAME_LIST:
        ReceiveNameList();
        break;
    case PACKET_AYE_AYE:
        ReceiveAyeAye();
        break;
    case PACKET_SET_PARAM:
        ReceiveSetParam();
        break;
    case PACKET_STORED_PLAYER:
        ReceiveUpdateStoredPlayer();
        break;
    case PACKET_SAFE_ZONE:
        ReceiveSafeZone();
        break;
    case PACKET_TARGET_WINDOW:
        ReceiveTargetWindow();
        break;
    case PACKET_EMIT_SOUND:
        ReceiveEmitSound();
        break;
    case PACKET_COLLISION:
        ReceiveCollision();
        break;
    case PACKET_MESSAGE:
        ReceiveMessage();
        break;
    case PACKET_MISSILE_LAUNCH:
        ReceiveMissileLaunch();
        break;
    case PACKET_CONNECT_REQUEST:
        ReceiveConnectRequest();
        break;
    case PACKET_POSITION_UPDATE:
    case PACKET_POSITION_UPDATE_2:
        ReceivePositionUpdate();
        break;
    case PACKET_ONLINE_GAME_INFO:
        ReceivePlayersOnlineGameInfo();
        break;
    case PACKET_SQUAD_PLAYER:
        ReceiveSquadPlayer();
        break;
    case PACKET_MOTD_COUNT:
        ReceiveMotdCount();
        break;
    case PACKET_HIT_FLAG:
        ReceiveHitFlag();
        break;
    case PACKET_RUN_UPDATE:
        ReceiveRunUpdate();
        break;
    case PACKET_MOTD_MESSAGE:
        ReceiveMotdMessage();
        break;
    case PACKET_ENTER_PRIV_MODE:
        ReceiveEnterPrivMode();
        break;
    case PACKET_EXIT_PRIV_MODE:
        ReceiveExitPrivMode();
        break;
    case PACKET_DIRECT_MESSAGE:
        ReceiveDirectMessage();
        break;
    case PACKET_SQUAD_LIST:
        ReceiveSquadList();
        break;
    case PACKET_SQUAD_MESSAGE:
        ReceiveSquadMessage();
        break;
    case PACKET_SQUAD_MGR_ACTIVE:
        ReceiveSquadMgrActive();
        break;
    case PACKET_SHIP_LIST:
        ReceiveShipListMsg();
        break;
    case PACKET_TRANSFER_FLAG:
        ReceiveTransferFlag();
        break;
    case PACKET_PASSWORD_REPLY:
        ReceiveChangePassword();
        break;
    case PACKET_SHIP_FLAG:
        ReceiveShipFlag();
        break;
    case PACKET_OC_RESULT:
        ReceiveOCResult();
        break;
    case PACKET_SELF_SHIP:
        ReceiveSelfShip();
        break;
    case PACKET_HANDLE_LIST:
        {
            for (unsigned int i = 0; i < m_cChatListeners.GetCount(); i++)
                m_cChatListeners[i]->OnHandleList((char (*)[0x20])m_cPeer.m_abData);
        }
        break;
    case PACKET_PLAYER_INFO:
        ReceivePlayerInfo();
        break;
    case PACKET_REFRESH_WORLD:
        Send(NULL, NULL, 4, NULL);
        break;
    case PACKET_RESTART:
        ReceiveRestart();
        break;
    case PACKET_WING_TARGET:
        ReceiveWingTarget();
        break;
    case PACKET_TFC_GAME:
        ReceiveTfcGame();
        break;
    case PACKET_SQUAD_TRANSFER:
        ReceiveSquadTransfer();
        break;
    case PACKET_SQUAD:
        ReceiveSquad();
        break;
    case PACKET_IGNORED_91:
        break;
    default:
    {
        char* pcHost = inet_ntoa(m_cPeer.m_cAddr.sin_addr);
        g_cLog.Printf("::ReceiveExtraPacket Unhandled packet type[%d] from [%s]:#%d !", m_cPeer.m_cTrailer.m_byType,
                      pcHost, m_bySender);
        break;
    }
    }
}

// FUNCTION: AOA_2_8_0 0x434d20
// ?IsPlayerKnown@CClientComm@@UAE_NPBDPAK@Z
bool CClientComm::IsPlayerKnown(const char* pcName, DWORD* pdwId)
{
    if (m_pcNotify == NULL)
    {
        g_cLog.Printf("WARNING CClientComm::IsPlayerKnown m_pcNotify null");
        return false;
    }
    SNotifyKey cKey;
    bool bKnown = m_pcNotify->FindPlayer(&cKey, pcName);
    if (pdwId != NULL)
        *pdwId = !bKnown ? 0 : cKey.GetId();
    return bKnown;
}

// FUNCTION: AOA_2_8_0 0x434de0
// ?GetWhoSentServer@CClientComm@@UAEEPAVCSockAddr@@@Z
BYTE CClientComm::GetWhoSentServer(CSockAddr* pcFrom)
{
    m_bySender = 0;
    m_pcSender = m_pcDefaultSender;
    if (m_pcPeerAddr != NULL &&
        pcFrom->m_cAddr.sin_addr.s_addr == m_pcPeerAddr->m_cAddr.sin_addr.s_addr &&
        pcFrom->GetPort() == m_pcPeerAddr->GetPort())
    {
        m_bySender = 0;
        return 0;
    }

    CGameNet* pcNet = g_pcWorld->GetSelf()->m_pNet;
    if (pcNet->m_cServer.m_cAddr.sin_addr.s_addr == pcFrom->m_cAddr.sin_addr.s_addr &&
        pcNet->m_cServer.GetPort() == pcFrom->GetPort())
    {
        if (g_pcWorld->GetSelf()->IsChatEnabled())
        {
            m_pcSender = g_pcWorld->GetSelf();
            return m_bySender;
        }
        g_pcWorld->GetSelf()->m_bLostServer = true;
        g_cLog.Printf("CAOAComm::GetWhoSentServer Back from the dead");
        g_pcScene->HideServerLost();
    }

    if (pcFrom->m_cTrailer.m_byType < 0x1e)
    {
        m_bySender = 0;
        return 0;
    }
    m_bySender = 0xff;
    return 0xff;
}

// FUNCTION: AOA_2_8_0 0x434f00
// ?ReceiveAckConnect@CClientComm@@QAEHXZ
int CClientComm::ReceiveAckConnect()
{
    if (!m_bConnecting)
    {
        g_cLog.Printf("CClientComm::ReceiveAckConnect ack recieved out of band");
        return 0;
    }
    g_pcWorld->GetSelf()->m_pNet->Touch();
    SAckConnect* psMsg = (SAckConnect*)m_cPeer.m_abData;
    int iResult = psMsg->m_iResult;
    BYTE byType = psMsg->m_byType;
    BYTE byIndex = psMsg->m_byIndex;
    DWORD dwNetId = psMsg->m_dwNetId;
    m_cUnkf61 = psMsg->m_cUnk0a;
    m_cUnkf62 = psMsg->m_cUnk0b;
    m_bUnkf63 = psMsg->m_byUnk0c;
    SStationLogin* psLogin = &psMsg->m_sLogin;
    if (m_pStationLogin != NULL)
    {
        delete m_pStationLogin;
        m_pStationLogin = NULL;
    }
    m_pStationLogin = new SStationLogin;
    *m_pStationLogin = *psLogin;
    g_cLoginInfo.m_cName.Set(psLogin->m_acName);
    m_iState = iResult;
    CPlayer* pcSelf = (CPlayer*)g_pcWorld->GetObject(dwNetId, true);
    m_bConnecting = false;
    if (iResult == CONNECT_OK || iResult == 15)
    {
        m_iState = CONNECT_OK;
        pcSelf->m_pNet->SetServer(m_cPeer);
        g_cLog.Printf("::ReceiveAckConnect [%s][%d]", pcSelf->m_pNet->GetServerHost(),
                      pcSelf->m_pNet->GetServerPort());
        switch (byType)
        {
        case 1:
            {
                pcSelf->m_bPlayerInfoSet = false;
                pcSelf->SetPlayerInfo((CGamePlayer*)psMsg->m_sLogin.m_acName);
                pcSelf->m_bPlayerInfoSet = true;
#define ACK_PLAYER ((CGamePlayer*)&psMsg->m_sLogin)
                g_cLog.Printf("STATUS FLAGS: 0x%08X", ACK_PLAYER->m_dwFlags);
                if (ACK_PLAYER->m_dwSquad != 0)
                {
                    g_cLog.Printf("I %s the leader of squad %ld", (ACK_PLAYER->m_dwFlags & PLAYER_SQUAD_LEADER) ? "am" : "am not",
                                  ACK_PLAYER->m_dwSquad);
                    SetSquad(ACK_PLAYER->m_dwSquad);
                }
                else
                    g_cLog.Printf("No squad");
                g_cLog.Printf("::ReceiveAckConnect Got Stationserver ack");
                for (int i = 0; i < EVENT_COUNT; i++)
                    SetNextEvent(i);
                if (m_pcPeerAddr != NULL)
                {
                    delete m_pcPeerAddr;
                    m_pcPeerAddr = NULL;
                }
                m_pcPeerAddr = new CSockAddr;
                m_pcPeerAddr->Set(m_cPeer.m_cAddr.sin_addr.s_addr, m_cPeer.GetPort());
            }
            break;
        case 0:
            {
                SendReportAttemptGameserverConnect(m_iGameServer, 1);
                g_cLog.Printf("::ReceiveAckConnect Got gameserver ack me[%d]:[0x%08X]", byIndex, dwNetId);
                for (int i = 0; i < EVENT_COUNT; i++)
                    SetNextEvent(i);
                g_pcWorld->GetParams()->GetValue("FLIGHTLOOPWATCHDOGTIMEOUT", &m_lFlightWatchdog);
                m_lFlightWatchdog += g_pcTime->Now();
                pcSelf->m_pNet->StartFire((DWORD)m_apiIntervals[0]);
            }
            break;
        default:
            g_cLog.Printf("::ReceiveAckConnect unhandled default ack type [%d]", byType);
            break;
        }
    }
    else
        g_cLog.Printf("Got result %d from connect request", iResult);
    return iResult;
}

// FUNCTION: AOA_2_8_0 0x4352a0
// ?ReceiveYouDie@CClientComm@@QAEXXZ
void CClientComm::ReceiveYouDie()
{
    // The message body is one byte: the index of the own ship that gets the kill.
    g_cLog.Printf("ordered to croak; [%d] gets credit", m_cPeer.m_abData[0]);
    CPlayer* pcSelf = g_pcWorld->GetSelf();
    if (pcSelf->m_pcSceneObj == NULL)
    {
        g_cLog.Printf("PANIC -- CClientComm::ReceiveYouDie GetSceneObject NULL");
        return;
    }
    if (m_cPeer.m_abData[0] != 0)
        pcSelf->SetAttacker(g_pcWorld->m_acSelf[m_cPeer.m_abData[0]].m_dwNetId);
    else
        pcSelf->SetAttacker(0);
    CShipSystem* pcShields = pcSelf->m_pcSceneObj->Get(ceSystemShield);
    CShipSystem* pcHull = pcSelf->m_pcSceneObj->Get(ceSystemInternalHull);
    if (pcHull == NULL)
    {
        g_cLog.Printf("PANIC -- CClientComm::ReceiveYouDie No internal hull");
        return;
    }
    if (pcShields == NULL)
    {
        g_cLog.Printf("PANIC -- CClientComm::ReceiveYouDie No shields");
        return;
    }
    pcShields->m_fLevel = 0.01f;
    pcHull->m_fLevel = 0.01f;
}

// FUNCTION: AOA_2_8_0 0x4353c0
// ?ReceiveWYSIWIGDamage@CClientComm@@QAEXXZ
void CClientComm::ReceiveWYSIWIGDamage()
{
    SWysiwygDamage* pMsg = (SWysiwygDamage*)m_cPeer.m_abData;
    CPlayer* pcShooter = &g_pcWorld->m_acSelf[pMsg->m_byShooter];
    CPerceivedDamage* pcLog = g_pcWorld->m_pcHitTakenLog;
    for (DWORD i = 0; i < pcLog->m_dwCount; i++)
    {
        if (pcLog->m_acGuns[i] == (char)pMsg->m_byGun &&
            g_pcWorld->FindSelfByNetId(pcLog->m_adwNetIds[i]) == pcShooter)
            return;
    }
    for (DWORD j = 0; j < pMsg->m_byHits; j++)
    {
        if (g_pcSound->IsAudible(6, &g_pcWorld->GetSelf()->m_sState, &pcShooter->m_sState))
            g_pcSound->Play(6, 0, 1);
        g_pcGunShotsMgr->ShakeShip(g_pcWorld->GetSelf());
        if (pcShooter->m_pcSceneObj != NULL)
        {
            CShipSystem* pcSys = pcShooter->m_pcSceneObj->FindById(pMsg->m_byGun);
            if (pcSys != NULL)
            {
                if (pcSys->IsGunSystem())
                {
                    CGunSystemData* pcGun = (CGunSystemData*)pcSys;
                    g_pcGunShotsMgr->DoHit(pcShooter, g_pcWorld->GetSelf(), pcGun->m_usDamage, pcGun->GetDamageScale());
                }
                else
                    g_cLog.Printf("WARNING CClientComm::ReceiveWYSIWIGDamage Sys not gun [%d]", pMsg->m_byGun);
            }
            else
                g_cLog.Printf("WARNING CClientComm::ReceiveWYSIWIGDamage Sys null [%d]", pMsg->m_byGun);
        }
        else
            g_cLog.Printf("WARNING CClientComm::ReceiveWYSIWIGDamage S null");
    }
}

// the power ups by type (AoA_World.cpp)
#define POWERUP_TYPES 5
extern const char* g_apcPowerUpDatabase[];
extern const char* g_apcPowerUpVessel[];
extern const char* g_apcPowerUpName[];

// FUNCTION: AOA_2_8_0 0x4355d0
// ?ReceiveSpawnPowerup@CClientComm@@QAEXXZ
void CClientComm::ReceiveSpawnPowerup()
{
    SSpawnPowerup* psMsg = (SSpawnPowerup*)m_cPeer.m_abData;
    CGameShip* pcObj = g_pcWorld->AllocNewObject(CAOAWorld::OBJECT_POWERUP, -1, psMsg->m_dwNetId);
    g_cLog.Printf("element 0x%08X [%d,%d,%d]", pcObj->m_dwNetId, psMsg->m_iX, psMsg->m_iY, psMsg->m_iZ);
    if (psMsg->m_cType >= POWERUP_TYPES)
    {
        g_cLog.Printf("WARNING ::ReceiveSpawnPowerup bad type [%d]", psMsg->m_cType);
        return;
    }
    g_pcWorld->GetAllies()->RemoveObject((CGameShip*)pcObj);
    g_pcWorld->ChangeObjectVessel(pcObj, g_apcPowerUpVessel[psMsg->m_cType], g_apcPowerUpDatabase[psMsg->m_cType]);
    pcObj->SetName(g_apcPowerUpName[psMsg->m_cType], 1);
    pcObj->m_bPowerup = true;
    pcObj->m_cPowerUp = psMsg->m_cType;
    pcObj->m_iBlipType = 10;
    pcObj->SetWindowSlot(0);
    pcObj->SetTerrainType(6);
    pcObj->m_dwDeathType = 4;
    pcObj->m_sState.SetPos((float)psMsg->m_iX, (float)psMsg->m_iY, (float)psMsg->m_iZ);
    if (!g_pcScene->m_bFlightModeActive)
    {
        g_pcWorld->GetParams()->GetValue("FLIGHTLOOPWATCHDOGTIMEOUT", &m_lFlightWatchdog);
        m_lFlightWatchdog += g_pcTime->Now();
        m_byUnk11c5 = 3;
        Unknown565840(0, 3);
    }
}

// FUNCTION: AOA_2_8_0 0x435740
// ?ReceiveDisableObject@CClientComm@@QAEXXZ
void CClientComm::ReceiveDisableObject()
{
    SDisableObject* pMsg = (SDisableObject*)m_cPeer.m_abData;
    if (pMsg->m_usId > DISABLE_OBJECT_MAX_ID)
    {
        g_cLog.Printf("WARNING ::ReceiveDisableObject Object too high [%d]", pMsg->m_usId);
        return;
    }
    CGameShip* pcObj = g_pcWorld->GetShip(pMsg->m_usId);
    if (pcObj == NULL)
    {
        g_cLog.Printf("PANIC -- CClientComm::ReceiveDisableObject O null [%d]", pMsg->m_usId);
        return;
    }
    if (!pcObj->m_bActive)
    {
        g_cLog.Printf("WARNING ::ReceiveDisableObject Dormant non-active [%d]", pMsg->m_usId);
        return;
    }
    if (pMsg->m_lMillis < 0)
        pcObj->m_iDormant = -1;
    else
        pcObj->m_iDormant = pMsg->m_lMillis;

    CStr cText;
    switch (pcObj->m_iDormant)
    {
    case -1:
        cText.Format("%s enabled", pcObj->m_szName);
        break;
    case 0:
        cText.Format("%s disabled", pcObj->m_szName);
        break;
    default:
        cText.Format("%s disabled for %d seconds", pcObj->m_szName, pcObj->m_iDormant / 1000);
        break;
    }
    ShowSceneMessage(cText.m_pcStr);
}

// FUNCTION: AOA_2_8_0 0x4358f0
// ?ReceiveObjectToTeam@CClientComm@@QAEXXZ
void CClientComm::ReceiveObjectToTeam()
{
    g_pcWorld->ObjectToTeam((SObjectTeam*)m_cPeer.m_abData);
    if (g_pcWorld->GetSelf()->GetNetId() == ((SObjectTeam*)m_cPeer.m_abData)->m_dwObjectId)
    {
        g_pcWorld->GetSelf()->GetTeam()->m_pcOwner = g_pcWorld->FindPlayer(((SObjectTeam*)m_cPeer.m_abData)->m_dwOwner);
        CStr cText;
        cText.Format("You have joined team %s ", g_pcWorld->GetSelf()->GetTeam()->m_szName);
        cText.AppendFormat(" Wingleader: %s", g_pcWorld->GetSelf()->GetTeam()->m_pcOwner->m_szName);
        ShowSceneMessage(cText.Str());
    }
}

// FUNCTION: AOA_2_8_0 0x435a40
// ?ReceiveEmitSound@CClientComm@@QAEXXZ
// near-miss: logic matches; the original keeps this in esi and g_pcWorld in edi,
// VC6 swaps them here (permuter found nothing better).
void CClientComm::ReceiveEmitSound()
{
    SEmitSound* pMsg = (SEmitSound*)m_cPeer.m_abData;
    CGameShip* pcObj = g_pcWorld->FindShipByNetId(pMsg->m_dwNetId);
    if (pcObj == g_pcWorld->GetSelf())
        return;
    if (pcObj == NULL)
        pcObj = g_pcWorld->GetSelf();
    else if (!pcObj->m_bActive)
    {
        g_cLog.Printf("WARNING CClientCommReceiveEmitSound trying to emit from non-active [0x%08X][%s]",
                      pMsg->m_dwNetId, pcObj->m_szName);
        return;
    }
    if (pMsg->m_usSound > EMIT_SOUND_MAX)
    {
        g_cLog.Printf("WARNING CClientCommReceiveEmitSound trying to play invalid sound [%d]", pMsg->m_usSound);
        return;
    }
    if (g_pcSound->IsAudible(10, &g_pcWorld->GetSelf()->m_sState, &pcObj->m_sState))
        g_pcSound->Play(pMsg->m_usSound, 0, 1);
}

// FUNCTION: AOA_2_8_0 0x435c10
// ?ReceiveNameList@CClientComm@@QAEXXZ
void CClientComm::ReceiveNameList()
{
    char** ppcNames = new char*[NAME_LIST_MAX];
    for (int i = 0; i < NAME_LIST_MAX; i++)
        ppcNames[i] = new char[NAME_LIST_LEN];
    SNameList* pMsg = (SNameList*)m_cPeer.m_abData;
    for (i = 0; i < pMsg->m_byCount; i++)
        strcpy(ppcNames[i], pMsg->m_aacNames[i]);
    m_pcFileNames->SetNames(ppcNames, pMsg->m_byCount);
    for (i = 0; i < NAME_LIST_MAX; i++)
        delete ppcNames[i];
    delete ppcNames;
}

// FUNCTION: AOA_2_8_0 0x435ce0
// ?ReceiveTargetWindow@CClientComm@@QAEXXZ
void CClientComm::ReceiveTargetWindow()
{
    STargetWindow* pMsg = (STargetWindow*)m_cPeer.m_abData;
    if (pMsg->m_cWindow != -1)
        g_pcWorld->m_pcArena->m_cWindow = pMsg->m_cWindow;
    char cWindow = g_pcWorld->m_pcArena->m_cWindow + pMsg->m_cStep;
    if (cWindow < 0)
        cWindow = g_pcWorld->m_pcArena->m_ucEntries - 1;
    else if (cWindow >= (char)g_pcWorld->m_pcArena->m_ucEntries)
        cWindow = 0;
    if (pMsg->m_cStep != 0)
        g_pcWorld->m_pcArena->StepWindow(pMsg->m_cStep > 0);
    g_pcWorld->m_pcArena->SetWindowTarget(cWindow, pMsg->m_dwTargetId);
    CPlayer* pcOwner = g_pcWorld->FindSelfByNetId(pMsg->m_dwOwnerId);
    if (pcOwner != NULL)
    {
        char acText[128];
        sprintf(acText, "%s's target now in window %d", pcOwner->m_szName, cWindow + 1);
        ShowSceneMessage(acText);
    }
    if (pMsg->m_cMode != -1)
    {
        CGameShip* pcShip = g_pcWorld->FindShipByNetId(pMsg->m_dwTargetId);
        if (pcShip != NULL)
            pcShip->SetWindowMode(pMsg->m_cMode);
    }
}

// FUNCTION: AOA_2_8_0 0x435f30
// ?ReceiveGameserverList@CClientComm@@QAEXPAUSGameServer@@I@Z
void CClientComm::ReceiveGameserverList(SGameServer* psEntries, unsigned int uCount)
{
    if (psEntries == NULL)
    {
        g_cLog.Printf("CClientComm::ReceiveGameserverList null psEntries");
        return;
    }
    if (m_pGameServers != NULL)
    {
        delete m_pGameServers;
        m_pGameServers = NULL;
    }
    m_dwGameServerCount = uCount;
    if (uCount == 0)
        return;

    int iMax = 0;
    unsigned int i;
    for (i = 0; i < uCount; i++)
    {
        if (psEntries[i].m_byIndex > iMax)
            iMax = psEntries[i].m_byIndex;
    }
    m_pcNotify->FlagArenas();
    m_pGameServers = new SGameServer[iMax + 1];
    SArenaInfo sInfo;
    for (i = 0; i < uCount; i++)
    {
        m_pGameServers[psEntries[i].m_byIndex] = psEntries[i];
        sInfo.m_dwId = psEntries[i].m_byIndex;
        sInfo.m_cName = psEntries[i].m_acName;
        sInfo.m_cHost = psEntries[i].m_acHost;
        sInfo.m_usPort = psEntries[i].m_usPort;
        sInfo.m_cBackground = psEntries[i].m_acBackground;
        sInfo.m_cTerrain = psEntries[i].m_acTerrain;
        sInfo.m_iPlayers = psEntries[i].m_dwPlayers;
        sInfo.m_iMinLevel = psEntries[i].m_iMinLevel;
        if (sInfo.m_iMinLevel < 99)
            m_pcNotify->SetGameServerInfo(&sInfo);
    }
    m_pcNotify->PurgeFlaggedArenas();
}

// STreaty's implicit dtor (two CStr dtors), emitted here for the treaty lists
// FUNCTION: AOA_2_8_0 0x436320
// ??1STreaty@@QAE@XZ

// FUNCTION: AOA_2_8_0 0x4361f0
// ?ReceiveTreatiesTo@CClientComm@@QAEXPAUSTreatyRec@@I@Z
void CClientComm::ReceiveTreatiesTo(STreatyRec* pacRecs, unsigned int uCount)
{
    CVarArray<STreaty> cList;
    STreaty cTreaty;
    for (unsigned int i = 0; i < uCount; i++)
    {
        cTreaty.m_cOwnSquad = pacRecs[i].m_acOwnSquad;
        cTreaty.m_cOtherSquad = pacRecs[i].m_acOtherSquad;
        cTreaty.m_iKind = pacRecs[i].m_cKind;
        cList.Add(cTreaty);
    }
    g_pcWorld->GetSquadMgr()->SetTreatiesTo(&cList);
}

// FUNCTION: AOA_2_8_0 0x436380
// ?ReceiveTreatiesFrom@CClientComm@@QAEXPAUSTreatyRec@@I@Z
void CClientComm::ReceiveTreatiesFrom(STreatyRec* pacRecs, unsigned int uCount)
{
    CVarArray<STreaty> cList;
    STreaty cTreaty;
    for (unsigned int i = 0; i < uCount; i++)
    {
        cTreaty.m_cOwnSquad = pacRecs[i].m_acOwnSquad;
        cTreaty.m_cOtherSquad = pacRecs[i].m_acOtherSquad;
        cTreaty.m_iKind = pacRecs[i].m_cKind;
        cList.Add(cTreaty);
    }
    g_pcWorld->GetSquadMgr()->SetTreatiesFrom(&cList);
}

// FUNCTION: AOA_2_8_0 0x4364b0
// ?ReceiveTreatiesWith@CClientComm@@QAEXPAUSTreatyRec@@I@Z
void CClientComm::ReceiveTreatiesWith(STreatyRec* pacRecs, unsigned int uCount)
{
    CVarArray<STreaty> cList;
    STreaty cTreaty;
    for (unsigned int i = 0; i < uCount; i++)
    {
        cTreaty.m_cOwnSquad = pacRecs[i].m_acOwnSquad;
        cTreaty.m_cOtherSquad = pacRecs[i].m_acOtherSquad;
        cTreaty.m_iKind = pacRecs[i].m_cKind;
        cList.Add(cTreaty);
    }
    g_pcWorld->GetSquadMgr()->SetTreatiesWith(&cList);
}

static inline void SetSquadName(CPlayer* pcSelf, unsigned int u) { pcSelf->m_cSquadName = CStr(u); }
// FUNCTION: AOA_2_8_0 0x4365e0
// ?ReceiveOnlineGameInfo@CClientComm@@QAEXPAUSOnlinePlayer@@I@Z
void CClientComm::ReceiveOnlineGameInfo(SOnlinePlayer* psPlayers, unsigned int uCount)
{
    m_pcNotify->FlagRecords();
    if (psPlayers != NULL && uCount != 0)
    {
        for (unsigned int i = 0; i < uCount; i++)
        {
            CPlayer* pcSelf = g_pcWorld->FindSelfById(psPlayers[i].m_dwId);
            if (pcSelf != NULL)
                SetSquadName(pcSelf, (char)psPlayers[i].m_iUnk24);
            if (m_pcNotify->UnflagRecord(psPlayers[i].m_dwId))
            {
                if (m_pcNotify->Find(psPlayers[i].m_dwId) == NULL)
                {
                    g_cLog.Printf("PANIC -- CClientComm::ReceiveOnlineGameInfo Record [%d] unmarked but return was null",
                                  psPlayers[i].m_dwId);
                    continue;
                }
            }
            else
            {
                SNotifyKey cKey;
                if (!m_pcNotify->GetFileRecord(&cKey, psPlayers[i].m_dwId))
                {
                    cKey.m_cName = psPlayers[i].m_acName;
                    cKey.SetId(psPlayers[i].m_dwId);
                    cKey.SetRank(psPlayers[i].m_byRank);
                }
                m_pcNotify->AddNotificationEntry(&cKey);
            }
            m_pcNotify->SetPlayerState(psPlayers[i].m_dwId, psPlayers[i].m_iSquad, psPlayers[i].m_usMinutesOnline,
                                        psPlayers[i].m_byArena, psPlayers[i].m_byRank);
        }
    }
    m_pcNotify->PurgeFlagged();
}

// FUNCTION: AOA_2_8_0 0x436790
// ?ReceiveDownloadList@CClientComm@@QAEXPBDPAUSDownload@@I@Z
void CClientComm::ReceiveDownloadList(const char* pcHost, SDownload* psFiles, unsigned int uCount)
{
    m_dwDownloadTotal = 0;
    m_dwDownloadDone = 0;
    m_dwDownloadCount = 0;
    m_dwVerifyTotal = uCount;
    m_iRecvFileState = 3;
    RefreshUpdateWnd();
    strcpy(m_acDownloadHost, pcHost);
    m_cDownloads.Empty();
    m_iDownload = 0;
    FILE* pFile = fopen("~flist", "w");
    if (pFile == NULL)
    {
        g_cLog.Printf("PANIC- could not open temporary list file");
        return;
    }
    for (m_dwVerifyDone = 0; m_dwVerifyDone < uCount; m_dwVerifyDone++)
    {
        RefreshUpdateWnd();
        SDownload sFile = psFiles[m_dwVerifyDone];
        char acNew[0x20];
        DWORD dwUnk;
        WORD wOldCrc;
        if (NeedsDownload(sFile.m_acFile, sFile.m_acName, sFile.m_dwCrc, &dwUnk, &wOldCrc))
        {
            unsigned int i;
            for (i = 0; i < DOWNLOAD_PATCHES; i++)
            {
                if (wOldCrc != 0 && wOldCrc == sFile.m_adwOldCrc[i])
                {
                    sprintf(acNew, "_%04X_%s", wOldCrc, sFile.m_acFile);
                    strcpy(sFile.m_acFile, acNew);
                    sFile.m_dwSize = sFile.m_adwPatchSize[i];
                    strcpy(sFile.m_acFile, acNew);
                    break;
                }
            }
            m_cDownloads.Add(sFile);
            if (i != DOWNLOAD_PATCHES)
                fprintf(pFile, "%s %x %x\n", sFile.m_acFile, (WORD)sFile.m_dwCrc, sFile.m_adwPatchCrc[i]);
            m_dwDownloadTotal += sFile.m_dwSize;
            m_dwDownloadCount++;
        }
    }
    fclose(pFile);
    if (m_cDownloads.GetCount() == 0)
    {
        m_iRecvFileState = 4;
        return;
    }
    m_iDownload = m_cDownloads.GetCount() - 1;
    StartDownload();
}

// SYNTHETIC: AOA_2_8_0 0x435380
// ??_GSServerEntry@@QAEPAXI@Z

// The base's inline virtuals; the kept copies come from this obj's vtable
// (emitted by the constructor above).
// FUNCTION: AOA_2_8_0 0x435280
// ?Unknown10@CAOAComm@@UAEHHH@Z
// FUNCTION: AOA_2_8_0 0x435290
// ?IsBanned@CAOAComm@@UAE_NK@Z

// FUNCTION: AOA_2_8_0 0x436a60
// ?ReceiveMotdCount@CClientComm@@QAEXXZ
void CClientComm::ReceiveMotdCount()
{
    m_pcMsgQueue->m_dwTotal = *(DWORD*)m_cPeer.m_abData;
}
// FUNCTION: AOA_2_8_0 0x436a70
// ?ReceiveMotdMessage@CClientComm@@QAEXXZ
void CClientComm::ReceiveMotdMessage()
{
    CStr cText(((SMotdMessage*)m_cPeer.m_abData)->m_acText);
    m_pcMsgQueue->SetMessageHasArrived(cText);
}

// FUNCTION: AOA_2_8_0 0x436b00
// ?ReceiveEnterPrivMode@CClientComm@@QAEXXZ
void CClientComm::ReceiveEnterPrivMode()
{
    m_cPeer.m_abData[0x40] = 0;     // end the 0x40-character name
    g_pcWorld->ProcessEnterPrivMode((SEnterPrivMode*)m_cPeer.m_abData);
}

// FUNCTION: AOA_2_8_0 0x436b20
// ?ReceiveRunUpdate@CClientComm@@QAEXXZ
void CClientComm::ReceiveRunUpdate()
{
    SRunUpdate* psMsg = (SRunUpdate*)m_cPeer.m_abData;
    _unlink("notify_state.dat");
    _unlink("execchk.bin");
    g_pcScene->RunUpdate(psMsg->m_acExe, psMsg->m_acArg1, psMsg->m_acArg2);
}

// FUNCTION: AOA_2_8_0 0x436b60
// ?ReceiveDirectMessage@CClientComm@@QAEXXZ
void CClientComm::ReceiveDirectMessage()
{
    SDirectMessage* psMsg = (SDirectMessage*)m_cPeer.m_abData;
    psMsg->m_acText[sizeof(psMsg->m_acText) - 1] = '\0';
    CTargetFilter cFilter;
    cFilter.SetAll(true);
    g_pcScene->MessageFrom(psMsg->m_dwFrom, &cFilter, psMsg->m_acText);
}

// FUNCTION: AOA_2_8_0 0x436c40
// ?ReceiveSquadList@CClientComm@@QAEXXZ
void CClientComm::ReceiveSquadList()
{
    SSquadList* pMsg = (SSquadList*)m_cPeer.m_abData;
    CPlayer* pcSelf = g_pcWorld->FindSelfById(pMsg->m_dwPlayerId);
    if (pcSelf != NULL)
    {
        pcSelf->SetSquadList(pMsg->m_adwSquads, pMsg->m_iCount);
        if (pcSelf == &g_pcWorld->m_acSelf[0])
            g_pcWorld->GetSquadMgr()->OnOwnSquadList();
    }
    else
    {
        g_cLog.Printf("WARNING CClientComm::ReceiveSquadList non-existant player [0x%08x]",
                      pMsg->m_dwPlayerId);
    }
}

// FUNCTION: AOA_2_8_0 0x436cb0
// ?ReceiveSquadMessage@CClientComm@@QAEXXZ
void CClientComm::ReceiveSquadMessage()
{
    SSquadMessage* pMsg = (SSquadMessage*)m_cPeer.m_abData;
    g_pcWorld->GetSquadMgr()->AddMessage(pMsg);
    if (pMsg->m_bShowNow)
    {
        m_bSquadNoticeShown = true;
        g_cAOAStationDlg.StationMessageBox(pMsg->m_acText);
    }
    if (pMsg->m_bNotify && !m_bSquadNoticeShown)
    {
        m_bSquadNoticeShown = true;
        g_cAOAStationDlg.StationMessageBox("New squad messages, please select \"Squads\" to view them");
    }
}

// FUNCTION: AOA_2_8_0 0x436d20
// ?ReceiveSquadMgrActive@CClientComm@@QAEXXZ
void CClientComm::ReceiveSquadMgrActive()
{
    g_cAOAStationDlg.SetSquadMgrActive(m_cPeer.m_abData[0] != 0);
}

// FUNCTION: AOA_2_8_0 0x436d40
// ?ReceiveShipListMsg@CClientComm@@QAEXXZ
void CClientComm::ReceiveShipListMsg()
{
    g_pcWorld->m_pShips->SetKineticsByPacket(m_cPeer.m_abData);
}

// FUNCTION: AOA_2_8_0 0x436d60
// ?ReceiveChangePassword@CClientComm@@QAEXXZ
void CClientComm::ReceiveChangePassword()
{
    SChangePasswordReply* pMsg = (SChangePasswordReply*)m_cPeer.m_abData;
    m_bPasswordChanged = pMsg->m_bOk != 0;
    if (pMsg->m_bOk)
    {
        g_cLoginInfo.m_cPassword.Set(pMsg->m_acPassword);
        g_pcScene->SaveLoginInfo();
    }
    for (unsigned int i = 0; i < m_cChatListeners.m_uCount; i++)
        m_cChatListeners.m_pacList[i]->OnPasswordChanged();
}

// FUNCTION: AOA_2_8_0 0x436dd0
// ?ReceiveShipFlag@CClientComm@@QAEXXZ
void CClientComm::ReceiveShipFlag()
{
    SShipFlagMsg* pMsg = (SShipFlagMsg*)m_cPeer.m_abData;
    CGameShip* pcShip = g_pcWorld->FindShipByNetId(pMsg->m_dwNetId);
    if (pcShip != &g_pcWorld->m_acSelf[0])
        pcShip->SetEnabled(pMsg->m_byFlag != 0);
}

// FUNCTION: AOA_2_8_0 0x436f10
// ?ReceivePlayerInfo@CClientComm@@QAEXXZ
void CClientComm::ReceivePlayerInfo()
{
    SStationLogin* pLogin = &((SLoginPlayerMsg*)m_cPeer.m_abData)->m_sLogin;
    g_pcWorld->m_acSelf[0].m_bPlayerInfoSet = false;
    g_pcWorld->m_acSelf[0].SetPlayerInfo((CGamePlayer*)pLogin);
    g_pcWorld->m_acSelf[0].m_bPlayerInfoSet = true;
    strcpy(g_pcWorld->m_pPrefs->m_acLastLogin, pLogin->m_acName);
    g_pcWorld->FreeResources();
    if (m_pStationLogin != NULL)
    {
        delete m_pStationLogin;
        m_pStationLogin = NULL;
    }
    m_pStationLogin = new SStationLogin;
    *m_pStationLogin = *pLogin;
    g_cLoginInfo.m_cName.Set(pLogin->m_acName);
}

// FUNCTION: AOA_2_8_0 0x436fd0
// ?ReceiveRestart@CClientComm@@QAEXXZ
void CClientComm::ReceiveRestart()
{
    strcpy(m_acRestartText, (char*)m_cPeer.m_abData);
    SendImQuitting(0, 2);
    g_pcScene->Quit();
    m_bResumeFlight = true;
}

// FUNCTION: AOA_2_8_0 0x437020
// ?ReceivePrivateChat@CClientComm@@UAEXXZ
void CClientComm::ReceivePrivateChat()
{
    CTargetFilter cFilter;
    cFilter.SetStation(true);
    cFilter.m_cStationFrom = m_acChatFrom;
    g_pcScene->MessageFrom(0, &cFilter, m_acChatText);
}

// (the texts of this one lie in front of Poll's: it had a copy of its own, which the linker dropped)
#pragma auto_inline(on)
// Keeps the download of the station's files going.
void CClientComm::HousekeepResourceSync()
{
    if (m_iRecvFileState == 4)
        return;
    if (m_uDownloadErrors > 10)
    {
        g_cLog.Printf("PANIC ::HousekeepResourceSync() RETRY COUNT EXCEEDED");
        m_uDownloadErrors = 0;
    }
    if (m_bNotifyAutoLogin)
        m_iRecvFileState = 4;
    switch (m_iRecvFileState)
    {
    case 0:
        g_cLog.Printf("::HousekeepResourceSync ceRecvFileStateRequesting");
        Send(NULL, NULL, 14, NULL);
        m_iRecvFileState = 1;
        break;
    case 1:
    case 2:
    case 4:
        break;
    default:
        g_cLog.Printf("WARNING ::HousekeepResourceSync default case reached on [%d]", m_iRecvFileState);
        break;
    }
}
#pragma auto_inline(off)

// FUNCTION: AOA_2_8_0 0x437110
// ?Poll@CClientComm@@UAEXXZ
void CClientComm::Poll()
{
    unsigned short j;
    DWORD dwNow = g_pcTime->Now();
    HousekeepResourceSync();
    CAOAComm::Poll();
    if (m_bConnecting)
    {
        CSockAddr* pAddr = &g_pcWorld->GetSelf()->m_pNet->m_cServer;
        m_iState = SendConnectRequest(m_pStationLogin, pAddr, m_cMode);
        return;
    }
    if (!g_pcScene->m_bFlightModeActive && !m_bToStation && g_pcTime->m_dwNow > (DWORD)m_lFlightWatchdog)
    {
        g_cLog.Printf("CClientComm::ReceiveEnterFlightLoop Setting up flight game loop");
        RequestNewShipLoad(m_acVessel);
        g_pcScene->SetupFlightMode();
        g_pcWorld->GetSelf()->m_bPlayerInfoSet = false;
    }
    for (int i = 0; i < EVENT_COUNT; i++)
    {
        if (m_adwNextEvent[i] >= dwNow)
            continue;
        SetNextEvent(i);
        switch (i)
        {
        case EVENT_CHECK_WATCHDOGS:
            if (g_pcWorld->GetSelf()->IsChatEnabled() && g_pcScene->m_bFlightModeActive)
            {
                int iSilent = g_pcTime->m_dwNow - g_pcWorld->GetSelf()->m_pNet->m_dwLastHeard;
                if (iSilent > 0 && iSilent > m_lGrace)
                {
                    g_pcWorld->GetSelf()->m_bLostServer = false;
                    g_pcScene->ShowServerLost();
                }
            }
            break;
        case EVENT_RETRY_MESSAGES:
            RetryMessages();
            break;
        case EVENT_UPDATE_POSITIONS:
            if (g_pcWorld->GetSelf()->IsChatEnabled() && g_pcScene->m_bFlightModeActive)
                SendPositionUpdate();
            break;
        case EVENT_ZERO_OUT_OF_RANGE:
            ZeroOutOfRange();
            break;
        case EVENT_CLEAR_INCOMING_DAMAGE:
            if (g_pcWorld->m_pcHitTakenLog != NULL)
                g_pcWorld->m_pcHitTakenLog->Clear();
            for (j = 0; j < g_pcWorld->m_usMaxObjects; j++)
            {
                CSceneObj* pcSystems = g_pcWorld->GetShip(j)->m_pcSceneObj;
                if (pcSystems != NULL)
                {
                    for (CShipSystem* pcSystem = pcSystems->GetAt(0); pcSystem != NULL; pcSystem = pcSystems->GetNext())
                    {
                        CGfxItemBase* pcItem = (CGfxItemBase*)pcSystem->LookUpLink(CGfxItemBase::ceLinkGfxItemBase);
                        if (pcItem != NULL && pcItem->m_eType == CGfxItemBase::ceTypeDummy)
                        {
                            CDxBox* pcBox = (CDxBox*)pcItem->GetLinkByData(CGfxItemBase::ceLinkDxMesh);
                            if (pcBox != NULL)
                                pcBox->SetColor(0x0f0f0f00);
                        }
                    }
                }
            }
            break;
        case EVENT_COMPUTE_EW:
            g_pcWorld->GetSelf()->ComputeEW();
            break;
        case EVENT_CHECK_MISSILE_LOCKS:
            m_alEventPeriod[EVENT_CHECK_MISSILE_LOCKS] = g_pcWorld->PlayLockWarning();
            break;
        case EVENT_REFRESH_WORLD_INTERNALS:
            if (!g_pcWorld->m_bArenaListSet && g_pcScene->m_bFlightModeActive)
                Send(NULL, NULL, 4, NULL);
            break;
        case EVENT_SEND_SCORE_INFO:
            SendPlayerInfo(0, 0, g_pcWorld->GetSelf()->m_pPlayer);
            ClearEvent(i);
            break;
        case EVENT_REQUEST_NOTIFY_LIST:
            if (!g_pcScene->m_bFlightModeActive && m_iRecvFileState == 4)
                Send(NULL, NULL, 11, NULL);
            break;
        case EVENT_CHECK_BOUNTY_DIST:
            g_pcWorld->CheckSelfNear();
            break;
        case EVENT_RESET_COMM_STATS:
            if (g_pcWorld->GetSelf()->m_pNet != NULL)
                g_pcWorld->GetSelf()->m_pNet->m_cServer.NewSample(g_pcTime->m_dwNow);
            if (m_bResumeFlight)
            {
                FILE* pFile = fopen("notify_state.dat", "w");
                if (pFile != NULL && m_pcPeerAddr != NULL)
                {
                    fprintf(pFile, "%d %d %f %f %f %d", m_pcPeerAddr->m_cAddr.sin_addr.s_addr, g_pcTime->m_dwNow,
                            g_pcWorld->GetSelf()->m_sState.m_vPos.x, g_pcWorld->GetSelf()->m_sState.m_vPos.y,
                            g_pcWorld->GetSelf()->m_sState.m_vPos.z, m_iNotifyUnk11f4);
                    fclose(pFile);
                }
            }
            break;
        case EVENT_PROPAGATE_DELAYED_FIRE:
            if (g_pcWorld->GetSelf()->m_pcSceneObj != NULL)
            {
                for (CPtrDNode<CShipSystem>* pcNode = g_pcWorld->GetSelf()->m_pcSceneObj->m_cSystems.m_pcFirstNode;
                     pcNode != NULL; pcNode = pcNode->m_pcNext)
                {
                    if (pcNode->GetItem()->IsGunSystem())
                    {
                        CGunSystemData* pcGun = (CGunSystemData*)pcNode->GetItem();
                        pcGun->m_bTriggerToSend = pcGun->m_bTriggered;
                    }
                }
            }
            break;
        case EVENT_CLIENT_PING_STATION:
            SendStationPing();
            break;
        case EVENT_REQUEST_GAME_SERVER_LIST:
            if (!g_pcScene->m_bFlightModeActive && m_iRecvFileState == 4)
                Send(NULL, NULL, 5, NULL);
            break;
        default:
            g_cLog.Printf("CClientComm::CheckEvents Unknown event type [%d]", i);
            break;
        }
    }
}

// FUNCTION: AOA_2_8_0 0x437700
// ?ReceiveMissileImpact@CClientComm@@QAEXXZ
void CClientComm::ReceiveMissileImpact()
{
    SMissileImpact* psMsg = (SMissileImpact*)m_cPeer.m_abData;
    CGameShip* pcMissile = g_pcWorld->FindObject(psMsg->m_dwMissile);
    if (pcMissile == NULL)
    {
        g_cLog.Printf("WARNING ::ReceiveMissileImpact tag[0x%08X] not found", psMsg->m_dwMissile);
        return;
    }
    if (!pcMissile->m_bActive)
        return;
    if (psMsg->m_dwTarget == 0)
    {
        pcMissile->m_bDead = true;
        return;
    }
    if (psMsg->m_dwTarget == g_pcWorld->GetSelf()->m_dwNetId)
    {
        pcMissile->DoMissileImpact(g_pcWorld->GetSelf());
        return;
    }
    CGameShip* pcTarget = g_pcWorld->FindObject(psMsg->m_dwTarget);
    if (pcTarget == NULL)
    {
        g_cLog.Printf("WARNING ::ReceiveMissileImpact bad missile impact tag [0x%08X]", psMsg->m_dwTarget);
        return;
    }
    pcMissile->DoMissileImpact(pcTarget);
}

// The system damage that came with a position update (placeholder name).
// The static init (ctor inlined + atexit) and its atexit destructor.
#pragma auto_inline(on)
// SYNTHETIC: AOA_2_8_0 0x4379b0
// $E
// SYNTHETIC: AOA_2_8_0 0x4379f0
// $E
// GLOBAL: AOA_2_8_0 0x5e2e98
static SSystemDamageList s_cSystemDamage;
// GLOBAL: AOA_2_8_0 0x5e2eac
bool g_bUpdateAborted = false;
#pragma auto_inline(off)


// One position update; a packet can hold several (this header, then the data
// that CPositionCoder makes).
#define POSITION_SELF 0x8000        // of another player's ship
#define POSITION_TIME 0x7fff
#define POSITION_DRIFT 0x40
#define POSITION_TURNS 0x7e00000
struct SPositionUpdate
{
    WORD  m_wTime;                  // +0x0 trip time, POSITION_SELF
    WORD  m_wId;                    // +0x2
    DWORD m_dwFlags;                // +0x4 what the data holds
    BYTE  m_abData[1];              // +0x8
};

// FUNCTION: AOA_2_8_0 0x437a00
// ?ReceivePositionUpdate@CClientComm@@QAEXXZ
void CClientComm::ReceivePositionUpdate()
{
    SPositionUpdate* psMsg = (SPositionUpdate*)m_cPeer.m_abData;
    unsigned int uDone = 0;
    m_bResumeFlight = true;
    do
    {
        CGameShip* pcShip;
        CPlayer* pcPlayer;
        bool bSelf;
        if (psMsg->m_wTime & POSITION_SELF)
        {
            pcShip = &g_pcWorld->m_acSelf[psMsg->m_wId];
            pcPlayer = (CPlayer*)pcShip;
            if ((BYTE)psMsg->m_wId == 0 || (BYTE)psMsg->m_wId == (BYTE)g_pcWorld->GetSelfTag())
                g_cLog.Printf("PANIC ::ReceivePositionUpdate receive pos update for myself");
            bSelf = true;
        }
        else
        {
            pcShip = g_pcWorld->GetShip(psMsg->m_wId);
            pcPlayer = NULL;
            bSelf = false;
        }
        SShipState* psState = &pcShip->m_sState;
        if (!pcShip->m_bActive)
        {
            if (!g_pcWorld->m_bTrackTerrain && !bSelf)
            {
                g_cLog.Printf("::ReceivePositionUpdate update %04X was %s 0x%08X", psMsg->m_wId, pcShip->m_szName, pcShip->m_dwNetId);
                RequestObject(0, psMsg->m_wId, 0);
            }
            return;
        }
        int iTime = psMsg->m_wTime & POSITION_TIME;
        if (iTime < 0)
        {
            g_cLog.Printf("PANIC ::ReceivePositionUpdate TripTime negative [%d]", iTime);
            iTime = 0;
        }
        float fTime = iTime / 1000.0f;
        SPositionStatus sStatus;
        memset(&sStatus, 0, sizeof(sStatus));
        SShotStats sStats;
        SPositionData sData;
        sData.m_psState = psState;
        sData.m_pcShip = pcShip;
        sData.m_pcHitLog = NULL;
        sData.m_psStatus = &sStatus;
        sData.m_psStats = &sStats;
        s_cSystemDamage.m_uCount = 0;
        sData.m_pcEntries = &s_cSystemDamage;
        int iLen = m_pcPacker->Decode(psMsg->m_abData, &sData, psMsg->m_dwFlags);
        if (s_cSystemDamage.m_uCount != 0)
            g_pcWorld->ApplyDamageToSystem(s_cSystemDamage.m_pList, s_cSystemDamage.m_uCount);
        if (sData.m_psStats->m_bValid)
        {
            if (pcPlayer == NULL)
                g_cLog.Printf("WARNING ::ReceivePositionUpdate stats valid but null pcPlayer");
            else
            {
                g_pcWorld->GetDeathStats()->SetStats(*sData.m_psStats, pcPlayer->GetPlayer());
                pcPlayer->m_fBounty = sData.m_sBounty;
            }
        }
        if (sData.m_bHasChecksum)
        {
            if (pcPlayer == NULL)
                g_cLog.Printf("WARNING ::ReceivePositionUpdate got a score checksum but null pcPlayer");
            else if (sData.m_wChecksum != g_pcWorld->m_pcDeathStats->GetChecksum(pcPlayer->GetPlayer()))
                SendRequestStats(0, (BYTE)pcPlayer->m_dwNetId);
        }
        if (sData.m_cEcm)
        {
            pcShip->m_fECM = sData.m_cEcm;
            pcShip->m_bHasECM = true;
        }
        if (sData.m_cEccm)
        {
            pcShip->m_fECCM = sData.m_cEccm;
            pcShip->m_bHasECCM = true;
        }
        if (sStatus.m_byFps)
            pcShip->m_dwFps = sStatus.m_byFps;
        if (sStatus.m_dwPing)
            pcShip->m_dwPing = sStatus.m_dwPing;
        if (sStatus.m_sShields)
            pcShip->m_iShields = sStatus.m_sShields;
        if (sStatus.m_cDamageLevel)
            pcShip->m_cDamageLevel = sStatus.m_cDamageLevel;
        CObjectAI* pcAI = g_pcWorld->GetAllies()->FindAI(pcShip);
        if (pcAI != NULL)
            pcAI->SetGuess(sData.m_fGuessX, sData.m_fGuessY, sData.m_fGuessZ);
        if (psMsg->m_dwFlags & POSITION_DRIFT)
        {
            psState->m_vServerPos.x += psState->m_vVelocity.x * fTime;
            psState->m_vServerPos.y += psState->m_vVelocity.y * fTime;
            psState->m_vServerPos.z += psState->m_vVelocity.z * fTime;
        }
        if (psMsg->m_dwFlags & POSITION_TURNS)
        {
            g_pcFlightEngine->UpdateServerAxes(psState);
            g_pcFlightEngine->Advance(psState, fTime);
        }
        psMsg = (SPositionUpdate*)(psMsg->m_abData + iLen);
        uDone += iLen + 8;
    } while (uDone < m_cPeer.m_uSize);
}

// FUNCTION: AOA_2_8_0 0x437dc0
// ?SendPositionUpdate@CClientComm@@QAEXXZ
void CClientComm::SendPositionUpdate()
{
    DWORD dwLen = 0;
    CPlayer* pcSelf = g_pcWorld->GetSelf();
    if (!pcSelf->IsChatEnabled())
        return;
    SPositionStatus sStatus;
    SShotStats sStats;
    SPositionData sData;
    sData.m_psState = &pcSelf->m_sState;
    sData.m_pcShip = pcSelf;
    sData.m_pcHitLog = g_pcWorld->m_pcHitLog->m_dwCount ? g_pcWorld->m_pcHitLog : NULL;
    CShipSystem* pcShield = pcSelf->m_pcSceneObj->FindByName("Shield");
    if (pcShield != NULL)
        sStatus.m_sShields = (short)pcShield->m_fLevel;
    else
        sStatus.m_sShields = 0;
    sData.m_psStatus = &sStatus;
    sStatus.m_dwPing = g_pcWorld->GetSelf()->m_pNet->GetPing();
    sStatus.m_byFps = (BYTE)g_pcScene->m_dwFps;
    sStatus.m_cDamageLevel = pcSelf->GetDamageLevel();
    sData.m_cEcm = (char)pcSelf->GetECM();
    sData.m_cEccm = (char)pcSelf->GetECCM();
    sData.m_psStats = &sStats;
    g_pcWorld->GetDeathStats()->GetStats(pcSelf->m_pPlayer, &sStats);
    sData.m_sBounty = (short)pcSelf->m_fBounty;
    sData.m_bHasChecksum = false;
    CSockAddr* pcPacket = &pcSelf->m_pNet->m_cServer;
    sData.m_pcEntries = &pcSelf->m_cSystemHits;
    if (pcSelf->m_bInSafeZone)
        g_pcWorld->m_pcHitLog->Clear();
    SPositionUpdate* psMsg = (SPositionUpdate*)pcPacket->m_abData;
    m_pcPacker->PackSystemInfo(psMsg->m_abData, &dwLen, &psMsg->m_dwFlags, &sData, pcSelf->m_pNet->m_psFire);
    if (dwLen > 0)
    {
        psMsg->m_wId = (BYTE)g_pcWorld->GetSelfTag();
        psMsg->m_wTime = POSITION_SELF;
        pcPacket->m_uSize = dwLen + 8;
        pcPacket->m_cTrailer.m_byType = PACKET_POSITION_UPDATE;
        SendToPeer(pcPacket, false);
    }
}

// Whether a message that is sent to wTo comes from a player: no kind of its own, but a target, team or window.
static inline bool IsPlayerMessage(WORD wTo)
{
    return ((wTo & MESSAGE_KIND) == 0) & ((wTo & 0xfff0) != 0);
}

// FUNCTION: AOA_2_8_0 0x437f70
// ?ReceiveMessage@CClientComm@@QAEXXZ
void CClientComm::ReceiveMessage()
{
    SChatMessage* psMsg = (SChatMessage*)m_cPeer.m_abData;
    m_cPeer.m_abData[0x125] = 0;
    CTargetFilter cFilter;
    if (psMsg->m_wTo & MESSAGE_KIND)
    {
        switch (psMsg->m_wTo)
        {
        case 3:
            ShowSceneMessage(psMsg->m_acText);
            return;
        case 2:
            cFilter.SetSystem(true);
            g_pcScene->MessageFrom(0, &cFilter, psMsg->m_acText);
            break;
        case 1:
            {
                CPlayer* pcSelf = g_pcWorld->GetSelfByIndex(psMsg->m_byFrom);
                if (g_pcWorld->m_pcIgnoreList->IsIgnored(pcSelf->m_szName))
                    g_cLog.Printf("CClientComm::ReceiveMessage message from ignored player [%s]", pcSelf->m_szName);
                else if (pcSelf != NULL && pcSelf->m_bActive)
                {
                    cFilter.SetAll(true);
                    g_pcScene->MessageFrom(pcSelf->GetNetId(), &cFilter, psMsg->m_acText);
                }
            }
            break;
        }
    }
    else if (IsPlayerMessage(psMsg->m_wTo))
    {
        CPlayer* pcSelf = g_pcWorld->GetSelfByIndex(psMsg->m_byFrom);
        if (pcSelf == NULL || !pcSelf->m_bActive)
            return;
        g_pcSound->Play(7, 0, 1);
        if (psMsg->m_wTo & MESSAGE_TARGET)
        {
            if (pcSelf->m_iWindowMode == 1 || pcSelf->m_iWindowMode == 5)
            {
                g_pcSound->Play(7, 0, 1);
                cFilter.AddPlayerId(pcSelf->GetNetId());
            }
            else
                cFilter.AddPlayerId(pcSelf->GetNetId());
        }
        if (psMsg->m_wTo & MESSAGE_TEAM)
        {
            g_pcSound->Play(7, 0, 1);
            CTeam* pTeam = g_pcWorld->GetSelf()->m_pTeam;
            cFilter.AddTeamTag(pTeam->m_dwTag);
        }
        if (psMsg->m_wTo & MESSAGE_WINDOW)
        {
            int iMode = pcSelf->m_iWindowMode;
            if (iMode == 1 || iMode == 5)
            {
                g_pcSound->Play(7, 0, 1);
                cFilter.AddDisp(iMode);
            }
            else
                cFilter.AddDisp(iMode);
        }
        g_pcScene->MessageFrom(pcSelf->GetNetId(), &cFilter, psMsg->m_acText);
    }
}

// FUNCTION: AOA_2_8_0 0x438300
// ?ReceiveLoadPlayer@CClientComm@@QAEXXZ
void CClientComm::ReceiveLoadPlayer()
{
    SLoadPlayer* psMsg = (SLoadPlayer*)m_cPeer.m_abData;
    CPlayer* pcSelf = g_pcWorld->LoadPlayer(psMsg);
    if (m_pcNotify != NULL)
    {
        SNotifyKey cKey;
        if (!m_pcNotify->GetFileRecord(&cKey, psMsg->m_cPlayer.m_dwId))
            SendRequestNotifyDetails(psMsg->m_cPlayer.m_dwId);
    }
    if (psMsg->m_cPlayer.m_dwSquad != 0)
        SendGetSquadRecord(psMsg->m_cPlayer.m_dwSquad);
    if (!g_pcScene->m_bFlightModeActive)
    {
        g_pcWorld->GetParams()->GetValue("FLIGHTLOOPWATCHDOGTIMEOUT", &m_lFlightWatchdog);
        m_lFlightWatchdog += g_pcTime->Now();
        m_byUnk11c5 = 4;
        Unknown565840(0, 4);
    }
    if (psMsg->m_ucCustomConfig != 0)
        SendRequestCustomConfigByPlayer(0, (BYTE)pcSelf->m_dwNetId);
}

// FUNCTION: AOA_2_8_0 0x438420
// ?ReceiveSquad@CClientComm@@QAEXXZ
void CClientComm::ReceiveSquad()
{
    SetSquad(*(DWORD*)m_cPeer.m_abData);
}

// FUNCTION: AOA_2_8_0 0x438430
// ?TranslateDownloadedResource@CClientComm@@QAEXXZ
void CClientComm::TranslateDownloadedResource()
{
    CCompress cCompress;
    CCipher cCipher(NULL);
    unsigned int uSize;
    g_cLog.Printf("CClientComm::TranslateDownloadedResource [%s][%s] ", m_acLocalFile, m_acDataFile);
    if (m_acLocalFile[0] != '_')
    {
        if (m_acDataFile[0] != '~')
        {
            CDataHandler cFile(m_acDataFile, 0);
            if (!cFile.m_bOpen)
            {
                g_cLog.Printf("PANIC ::TranslateDownloadedResource Datafile [%s] did not exist. not possible", m_acDataFile);
                RETRY_DOWNLOAD();
                return;
            }
            FILE* pFile = fopen(m_acLocalFile, "rb");
            if (pFile == NULL)
            {
                g_cLog.Printf("PANIC ::TranslateDownloadedResource (1)could not open fil [%s]", m_acLocalFile);
                RETRY_DOWNLOAD();
                return;
            }
            uSize = GetFileLength(pFile);
            char* pcData = new char[uSize];
            fread(pcData, uSize, 1, pFile);
            fclose(pFile);
            _unlink(m_acLocalFile);
            cCipher.Decrypt((BYTE*)pcData, uSize);
            pcData = cCompress.Expand(pcData, &uSize);
            for (unsigned int i = 0; i < strlen(m_acLocalFile); i++)
            {
                if (m_acLocalFile[i] == '$')
                    m_acLocalFile[i] = ' ';
            }
            cFile.WriteRecord(m_acLocalFile, pcData, uSize, 1, 1, 0);
            cFile.UpdateCrc(m_acLocalFile);
            delete pcData;
        }
        else
        {
            FILE* pFile = fopen(m_acLocalFile, "rb");
            if (pFile == NULL)
            {
                g_cLog.Printf("PANIC ::TranslateDownloadedResource (2)could not open fil [%s]", m_acLocalFile);
                RETRY_DOWNLOAD();
                return;
            }
            uSize = GetFileLength(pFile);
            char* pcData = new char[uSize];
            fread(pcData, uSize, 1, pFile);
            fclose(pFile);
            _unlink(m_acLocalFile);
            cCipher.Decrypt((BYTE*)pcData, uSize);
            pcData = cCompress.Expand(pcData, &uSize);
            for (unsigned int i = 0; i < strlen(m_acLocalFile); i++)
            {
                if (m_acLocalFile[i] == '$')
                    m_acLocalFile[i] = ' ';
            }
            pFile = fopen(m_acLocalFile, "wb");
            if (pFile == NULL)
            {
                g_cLog.Printf("PANIC ::TranslateDownloadedResource could not re-open for output [%s]", m_acLocalFile);
                RETRY_DOWNLOAD();
                delete pcData;
                return;
            }
            fwrite(pcData, uSize, 1, pFile);
            fclose(pFile);
            delete pcData;
        }
    }
    m_dwRecvDone = 0;
    m_dwRecvTotal = 0;
    m_iSocketsLost++;
    if (m_iDownload != 0 && strcmp(m_cDownloads[m_iDownload].m_acFile, "AoAClient.ex_") != 0)
    {
        m_iDownload--;
        StartDownload();
    }
    else
    {
        m_iRecvFileState = 4;
        g_cLog.Printf("Resetting");
        g_pcScene->RunUpdate("renexe.exe", "AoAClient.ex_", "AoAClient.exe");
    }
    RefreshUpdateWnd();
}

// FUNCTION: AOA_2_8_0 0x438930
// ?SendSwitchToAlias@CClientComm@@QAEXPBD@Z
void CClientComm::SendSwitchToAlias(const char* szAlias)
{
    if (m_pcPeerAddr == NULL)
    {
        g_cLog.Printf("CClientComm::SendSwitchToAlias station packet NULL");
        return;
    }
    if (szAlias == NULL)
    {
        g_cLog.Printf("CClientComm::SendSwitchToAlias null szAlias");
        return;
    }
    SSwitchToAlias* pMsg = (SSwitchToAlias*)m_pcPeerAddr->m_abData;
    memset(pMsg, 0, sizeof(SSwitchToAlias));
    strcpy(pMsg->m_acHandle, szAlias);
    pMsg->m_dwRecord = g_pcWorld->m_acSelf[0].m_pPlayer->m_dwRecord;
    SendRetry(m_pcPeerAddr, sizeof(SSwitchToAlias), PACKET_SWITCH_TO_ALIAS, 0, true);
}
// FUNCTION: AOA_2_8_0 0x4389f0
// ?SendRequest5@CClientComm@@QAEXXZ
void CClientComm::SendRequest5()
{
    Send(NULL, NULL, 5, NULL);
}

// FUNCTION: AOA_2_8_0 0x438a00
// ?SendRequestPassword@CClientComm@@QAEXPBD@Z
void CClientComm::SendRequestPassword(const char* pcEmail)
{
    CSockAddr cAddr;
    cAddr.Set(inet_addr("66.154.81.18"), 5033);
    if (m_pcPeerAddr != NULL)
        cAddr = *m_pcPeerAddr;
    if (pcEmail == NULL)
    {
        g_cLog.Printf("CClientComm::SendRequestPassword null szAlias");
        return;
    }
    strcpy((char*)cAddr.m_abData, pcEmail);
    cAddr.m_abData[0x3c] = 0;
    cAddr.m_uSize = 0x3d;
    cAddr.m_cTrailer.m_byType = PACKET_REQUEST_PASSWORD;
    SendToPeer(&cAddr, false);
}

// Whether a file on the station's download list is missing here or out of date.
// FUNCTION: AOA_2_8_0 0x438ac0
// ?NeedsDownload@CClientComm@@QAE_NPBD0KPAKPAG@Z
bool CClientComm::NeedsDownload(const char* pcFile, const char* pcName, DWORD dwCrc, DWORD* pdwSize, WORD* pwOldCrc)
{
    if (pwOldCrc != NULL)
        *pwOldCrc = 0;
    if (m_bNotifyAutoLogin)
        return false;

    char acFile[0x40];
    memset(acFile, 0, sizeof(acFile));
    unsigned int uLen = strlen(pcFile);
    for (unsigned int i = 0; i < uLen; i++)
    {
        if (pcFile[i] != '$')
            acFile[i] = pcFile[i];
        else
            acFile[i] = ' ';
    }
    strcpy(m_acLocalFile, acFile);
    strcpy(m_acDataFile, pcName);
    *pdwSize = 0;
    m_bCountDownload = false;
    if (strcmp(acFile, "AoAClient.ex_") == 0)
    {
        strcpy(acFile, "AoAClient.exe");
        _chmod("execchk.bin", S_IWRITE);
        FILE* pFile = fopen("execchk.bin", "wb");
        if (pFile == NULL)
        {
            g_cLog.Printf("PANIC ::ReceiveHTTPResourceList could not open <execchk.bin> for write");
            m_uDownloadErrors++;
        }
        else
        {
            fwrite(&dwCrc, sizeof(WORD), 1, pFile);
            fclose(pFile);
        }
    }
    if (pcName[0] == '~')
    {
        _chmod(acFile, S_IWRITE);
        FILE* pFile = fopen(acFile, "rb");
        if (pFile == NULL)
        {
            g_cLog.Printf("!fil");
            return true;
        }
        unsigned int uSize = GetFileLength(pFile);
        *pdwSize = uSize;
        m_bCountDownload = true;
        BYTE* pbData = new BYTE[uSize];
        fread(pbData, uSize, 1, pFile);
        fclose(pFile);
        WORD wCrc = CalcCrc16(pbData, uSize, 0);
        if (pwOldCrc != NULL)
            *pwOldCrc = wCrc;
        delete pbData;
        if (wCrc != (WORD)dwCrc)
        {
            g_cLog.Printf("[0x%04X != 0x%04X][%s] bad checksum, requesting", wCrc, (WORD)dwCrc, acFile);
            return true;
        }
    }
    else
    {
        _chmod(pcName, S_IWRITE);
        CDataHandler cFile(pcName, 0);
        m_pcFileNames->AddName(acFile, pcName);
        if (!cFile.m_bOpen)
        {
            g_cLog.Printf("Datafile did not exist, creating", pcName);
            cFile.ReadIn(pcName, 1);
            return true;
        }
        SDataEntry sEntry;
        if (cFile.FindEntry(acFile, &sEntry))
        {
            *pdwSize = sEntry.m_dwSize;
            m_bCountDownload = true;
        }
        if (cFile.GetEntryCrc(acFile) != (WORD)dwCrc)
        {
            if (pwOldCrc != NULL)
                *pwOldCrc = cFile.GetEntryCrc(acFile);
            g_cLog.Printf("[%d != %d] bad checksum, requesting [%s]->[%s]", cFile.GetEntryCrc(acFile), (WORD)dwCrc,
                          pcName, acFile);
            return true;
        }
    }
    return false;
}


// FUNCTION: AOA_2_8_0 0x438ec0
// ?TCPConnect@CClientComm@@QAEXI@Z
void CClientComm::TCPConnect(SOCKET hSocket)
{
    SStationRequest* psReq = FindStationReq(hSocket);
    if (psReq == NULL)
    {
        g_cLog.Printf("<3> PANIC CClientComm::TCPConnect this socket was not set up! [0x%08X]", hSocket);
        return;
    }
    switch (psReq->m_dwState)
    {
    case 1:
        if (psReq->m_byType == 3)
            send(hSocket, psReq->m_acName, sizeof(SStationRequest) - offsetof(SStationRequest, m_acName), 0);
        else
            send(hSocket, psReq->m_acName, 0x8e, 0);
        break;
    case 0:
        memset(m_pcHttpHeader, 0, 0x1000);
        send(hSocket, m_acHttpRequest, strlen(m_acHttpRequest), 0);
        break;
    default:
        g_cLog.Printf("WARNING CClientComm::TCPConnect default case reached [%d]", psReq->m_dwState);
        break;
    }
}

// FUNCTION: AOA_2_8_0 0x438fb0
// ?TCPRead@CClientComm@@QAEXI@Z
void CClientComm::TCPRead(SOCKET hSocket)
{
    SStationRequest* psReq = FindStationReq(hSocket);
    if (psReq == NULL)
    {
        g_cLog.Printf("<2> PANIC CClientComm::TCPRead this socket was not set up! [0x%08X]", hSocket);
        return;
    }
    CMutexLock cLock(m_cMutex112c);
    CMutexLock cLock2(m_cMutexEc8);
    char* pcData = m_pcRecvBuffer;
    int iLen = recv(hSocket, pcData, 0x2000, 0);
    if (iLen == SOCKET_ERROR)
    {
        g_cLog.Printf("PANIC CClientComm::TCPRead had invalid length return");
        return;
    }
    if (iLen == 0)
    {
        g_cLog.Printf("PANIC CClientComm::TCPRead socket closed on header");
        ShutdownTCPBySocket(hSocket);
        return;
    }
    if (psReq->m_uSize == 0)
    {
        if (iLen < 4)
        {
            g_cLog.Printf("PANIC CClientComm::TCPRead Recieved less than 4 bytes on first");
            ShutdownTCPBySocket(hSocket);
            return;
        }
        psReq->m_uSize = *(unsigned int*)pcData;
        pcData += 4;
        iLen -= 4;
        psReq->m_pcData = new char[psReq->m_uSize];
        if (iLen == 0 && psReq->m_uReceived < psReq->m_uSize)
            return;
    }
    switch (psReq->m_dwState)
    {
    case 1:
        {
            memcpy(psReq->m_pcData + psReq->m_uReceived, pcData, iLen);
            psReq->m_uReceived += iLen;
            if (psReq->m_uReceived < psReq->m_uSize)
                break;
            psReq->m_bDone = true;
            CCompress cCompress;
            psReq->m_pcData = cCompress.Expand(psReq->m_pcData, &psReq->m_uSize);
            switch ((char)psReq->m_byType)
            {
            case 0:
                {
                    FILE* pFile = fopen(psReq->m_acName, "wb");
                    fwrite(psReq->m_pcData, psReq->m_uSize, 1, pFile);
                    fclose(pFile);
                }
                break;
            case 1:
                g_pcWorld->StartMission(psReq->m_pcData, psReq->m_uSize);
                break;
            case 2:
                {
                    CDataHandler cFile(psReq->m_acPassword, 0);
                    if (cFile.m_bOpen)
                        cFile.WriteRecord(psReq->m_acName, psReq->m_pcData, psReq->m_uSize, 1, 1, 0);
                    else
                        g_cLog.Printf("CClientComm::TCPRead [%s] not valid for [%s]", psReq->m_acPassword, psReq->m_acName);
                }
                // fall through
            case 3:
                psReq->m_uSize -= OC_REPLY_SIZE;
                m_pcOCHdlr->HandleStructureReturned(psReq->m_pcData, psReq->m_uSize,
                                                    (SOCReply*)(psReq->m_pcData + psReq->m_uSize));
                break;
            case 4:
                g_pcWorld->SetArenaList((SArenaListEntry*)psReq->m_pcData, psReq->m_uSize / sizeof(SArenaListEntry));
                break;
            case 5:
                ReceiveGameserverList((SGameServer*)psReq->m_pcData, psReq->m_uSize / sizeof(SGameServer));
                break;
            case 8:
                ReceiveTreatiesTo((STreatyRec*)psReq->m_pcData, psReq->m_uSize / sizeof(STreatyRec));
                break;
            case 9:
                ReceiveTreatiesFrom((STreatyRec*)psReq->m_pcData, psReq->m_uSize / sizeof(STreatyRec));
                break;
            case 10:
                ReceiveTreatiesWith((STreatyRec*)psReq->m_pcData, psReq->m_uSize / sizeof(STreatyRec));
                break;
            case 11:
                ReceiveOnlineGameInfo((SOnlinePlayer*)psReq->m_pcData, psReq->m_uSize / sizeof(SOnlinePlayer));
                // fall through
            case 12:
                {
                    unsigned int uCount = (psReq->m_uSize - sizeof(SSquadInfo)) / sizeof(SSquadInfoMember);
                    SSquadInfo* psInfo = (SSquadInfo*)psReq->m_pcData;
                    SSquadInfoMember* psMembers = (SSquadInfoMember*)(psReq->m_pcData + sizeof(SSquadInfo));
                    if (psInfo != NULL && psMembers != NULL)
                        g_pcWorld->SetSquadInfo(psInfo, psMembers, uCount);
                }
                break;
            case 14:
                {
                    unsigned int uCount = (psReq->m_uSize - DOWNLOAD_HOST_LEN) / sizeof(SDownload);
                    char* pcHost = psReq->m_pcData;
                    ReceiveDownloadList(pcHost, (SDownload*)(pcHost + DOWNLOAD_HOST_LEN), uCount);
                }
                break;
            default:
                g_cLog.Printf("CClientComm::TCPRead Unhandled [%d]", m_iTCPJob);
                break;
            }
            ShutdownTCPBySocket(hSocket);
        }
        break;
    case 0:
        if (m_iRecvFileState == 1)
        {
            strcat(m_pcHttpHeader, pcData);
            for (int i = 0; i < iLen - 3; i++)
            {
                if (pcData[i] == '\r' && pcData[i + 1] == '\n' && pcData[i + 2] == '\r' && pcData[i + 3] == '\n')
                {
                    char* pcLength = strstr(m_pcHttpHeader, "Content-Length:");
                    if (pcLength != NULL)
                    {
                        long lSize;
                        sscanf(pcLength + 15, "%ld", &lSize);
                        g_cLog.Printf("Content-Length: %d", lSize);
                        m_dwRecvTotal = lSize;
                    }
                    SetRecvStart(g_pcTime->m_dwNow);
                    if (i < iLen - 4)
                    {
                        m_iRecvFileState = 2;
                        _chmod(m_acLocalFile, S_IWRITE);
                        FILE* pFile = fopen(m_acLocalFile, "ab");
                        if (pFile == NULL)
                        {
                            g_cLog.Printf("PANIC ::DoWMCommand could not open fil %s", m_acLocalFile);
                            ShutdownTCPBySocket(hSocket);
                            m_uDownloadErrors++;
                            continue;
                        }
                        fwrite(pcData + i + 4, iLen - i - 4, 1, pFile);
                        fclose(pFile);
                        m_dwRecvDone += iLen - i - 4;
                        if (m_bCountDownload)
                            m_dwDownloadDone += iLen - i - 4;
                        if (m_dwRecvDone >= m_dwRecvTotal)
                        {
                            psReq->m_bDone = true;
                            ShutdownTCPBySocket(hSocket);
                            TranslateDownloadedResource();
                        }
                        else if ((int)(m_dwDownloadDone * 100.0f / m_dwDownloadTotal) % 2 == 0)
                            RefreshUpdateWnd();
                    }
                }
            }
        }
        else
        {
            FILE* pFile = fopen(m_acLocalFile, "ab");
            if (pFile == NULL)
            {
                g_cLog.Printf("PANIC ::DoWMCommand could not open fil %s", m_acLocalFile);
                ShutdownTCPBySocket(hSocket);
                m_uDownloadErrors++;
                break;
            }
            fwrite(pcData, iLen, 1, pFile);
            fclose(pFile);
            m_dwRecvDone += iLen;
            if (m_bCountDownload)
                m_dwDownloadDone += iLen;
            if (m_dwRecvDone < m_dwRecvTotal && iLen != 0)
            {
                if ((int)(m_dwDownloadDone * 1000.0f / m_dwDownloadTotal) % 20 == 0)
                    RefreshUpdateWnd();
                break;
            }
            ShutdownTCPBySocket(hSocket);
            psReq->m_bDone = true;
            TranslateDownloadedResource();
        }
        break;
    default:
        g_cLog.Printf("WARNING CClientComm::TCPRead Unhandled default [%d] SHUTTING DOWN SOCKET", psReq->m_dwState);
        ShutdownTCPBySocket(hSocket);
        break;
    }
}

// FUNCTION: AOA_2_8_0 0x4397c0
// ?ShutdownTCPBySocket@CClientComm@@QAEXI@Z
void CClientComm::ShutdownTCPBySocket(SOCKET hSocket)
{
    for (SStationRequest* psReq = m_cStationReqs.GetFirst(); psReq != NULL; psReq = m_cStationReqs.GetNext())
    {
        if (psReq->m_hSocket == hSocket)
        {
            if (!psReq->m_bDone)
            {
                g_cLog.Printf("WARNING CClientComm::ShutdownTCPBySocket [0x%08X] did not succeed!", hSocket);
                for (unsigned int i = 0; i < m_cChatListeners.GetCount(); i++)
                    m_cChatListeners[i]->OnRequestFailed(psReq->m_byType);
            }
            closesocket(hSocket);
            if (psReq->m_pcData != NULL)
            {
                delete psReq->m_pcData;
                psReq->m_pcData = NULL;
            }
            m_cStationReqs.Remove(psReq);
            return;
        }
    }
}

// Out-of-line copies of inline and template code that the linker kept
// from this obj (or from an earlier obj with the same code):
// FUNCTION: AOA_2_8_0 0x4398f0
// ??1?$CIDQueue@USStationRequest@@@@QAE@XZ
// TEMPLATE: AOA_2_8_0 0x439940
// ??1?$CVarArray@USTreaty@@@@QAE@XZ

// Compiled from headers in this file:
// FUNCTION: AOA_2_8_0 0x4397b0
// ??1CMutexLock@@QAE@XZ
// FUNCTION: AOA_2_8_0 0x439980
// ?Add@?$CIDQueue@USStationRequest@@@@QAEHPAUSStationRequest@@@Z
// TEMPLATE: AOA_2_8_0 0x439a00
// ?Remove@?$CVarArray@USDownload@@@@QAEXJJ@Z
// TEMPLATE: AOA_2_8_0 0x439b30
// ?Add@?$CVarArray@USDownload@@@@QAEIIPBUSDownload@@@Z
// FUNCTION: AOA_2_8_0 0x439cd0
// ?GetShip@CAOAWorld@@QAEPAVCGameShip@@I@Z
// FUNCTION: AOA_2_8_0 0x439d10
// ?FindShipByNetId@CAOAWorld@@QAEPAVCGameShip@@K@Z
// FUNCTION: AOA_2_8_0 0x439e30
// ?FindSelfByNetId@CAOAWorld@@QAEPAVCPlayer@@K@Z
// TEMPLATE: AOA_2_8_0 0x439e90
// ?Add@?$CVarArray@USTreaty@@@@QAEIIPBUSTreaty@@@Z
// FUNCTION: AOA_2_8_0 0x4cbbd0
// ??0STreaty@@QAE@XZ
