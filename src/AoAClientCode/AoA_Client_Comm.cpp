// /Ob2: only it merges the inlined ctor of s_cSystemDamage and its atexit call
// into one static-init function (0x4379B0), and no other function here changes.
// AoA_Client_Comm.cpp: CClientComm, the client's connection to the servers.
#if AOA_VERSION >= AOA_2_8_2
#include <new>  // 2.8.2 has a header of the C++ library here
#endif
// clang-format off: functions change places otherwise (docs/pch.md)
#include "Str.hpp"
#include "WinTypes.hpp"
#include <fstream.h>
#include <stddef.h>
#include <process.h>
#include <io.h>
#include <sys/stat.h>
#include "Random.hpp"
#include "Timer.hpp"
#include "LogFile.hpp"
#include "AoAComm.h"
#include "PacketTypes.h"
#include "TargetFilter.hpp"
#include "ChatMsg.h"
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
#if AOA_VERSION == AOA_2_9_2
#pragma hdrstop
#endif
#include "AoAGame.h"
#include "TerrainNames.hpp"
#include "AIScript.hpp"
#include "AOAStationDlg.h"
#include "AoAAssert.hpp"
#include "AoAClient.h"
#include "Params.hpp"
#include "Compress.hpp"
#include "GunSystemData.hpp"
#include "Localization.hpp"
#include "MissionProcessHdlr.hpp"
// clang-format on

#define SQUAD_NUMBER_LEN 16  // of a squad's number as text
// the server and the place to go on from after a restart of the client
#define NOTIFY_STATE_FILE "notify_state.dat"
#define PING_SLEEP 10u                  // ms
#define KEEP_ALIVE_TIME 4000u           // ms without a packet of our own
#define DEFAULT_WATCHDOG 1000           // ms, CLIENTWATCHDOG
#define DEFAULT_GRACE 7000              // ms that a server may be silent
#define STATION_CONNECT_TIME 6000u      // ms to get into the station
#define GAMESERVER_CONNECT_TIME 10000u  // ms to get into an arena
#define NOTIFY_STATE_TIME 20000u        // ms that notify_state.dat stays good
#define POWERUP_RETURN_TIME 5000        // ms
#define RECV_BUFFER_SIZE 0x2000         // for one read of a station connection
#define HTTP_HEADER_SIZE 0x1000u
#define HTTP_REQUEST_ROOM 64000u  // the answer itself goes to the file
#define HTTP_LENGTH_FIELD "Content-Length:"
#define HTTP_LINE_ENDS 4  // the characters that end the header
#define DEFAULT_SERVER_PORT 5033u
#define MAX_DOWNLOAD_ERRORS 10u       // then the download ends
#define HIDDEN_SERVER_LEVEL 99        // no player gets there, so it isn't shown
#define CONNECTION_PACKETS_END 0x1Eu  // the types below it are for connecting
#define DEAD_LEVEL 0.01f              // of the hull and shields after a death
#define ITEM_BOX_COLOR 0x0F0F0F00u
#define PER_MILLE_F 1000.0f
#define DOWNLOAD_REFRESH_STEP 20  // per mille, for the bar of the update window
#define DOWNLOAD_REFRESH_PERCENT 2  // the same with the first data of a file
// The station's names of files
#define FILE_NAME_BLANK '$'  // stands for a blank
#define PATCH_FILE_MARK '_'  // in front of a patch, with the old checksum
#define LOOSE_FILE_MARK '~'  // as the data file: the file lies on its own
#pragma hdrstop
#include "StrUtil.hpp"
#line 944 "Z:\\src\\AoAClientCode\\AoA_Client_Comm.cpp"
#if AOA_VERSION >= AOA_2_8_2
#line 944 "D:\\dv\\aoa\\src\\AoAClientCode\\AoA_Client_Comm.cpp"
#endif
#if AOA_VERSION >= AOA_2_9_2
#line 943 "C:\\dv\\aoa\\src\\AoAClientCode\\AoA_Client_Comm.cpp"
#endif

// SArenaInfo's implicit destructor (four strings), emitted here
// FUNCTION: AOA_2_8_0 0x436160
// ??1SArenaInfo@@QAE@XZ

extern HWND g_hResDlg;    // 0x5E3504 (the update dialog)
void RefreshUpdateWnd();  // 0x445AB0

// Layout checks.
typedef char CheckServerEntry[sizeof(SServerEntry) == 0x574u ? 1 : -1];
typedef char CheckGameServer[sizeof(SGameServer) == 0x80u ? 1 : -1];
#if AOA_VERSION >= AOA_2_9_2
typedef char CheckAoAComm[sizeof(CAOAComm) == 0xF58u ? 1 : -1];
typedef char CheckClientComm[sizeof(CClientComm) == 0x1468u ? 1 : -1];
typedef char CheckCharacter[sizeof(SCharacter) == 0xA198u ? 1 : -1];
#else
typedef char CheckAoAComm[sizeof(CAOAComm) == 0xF54u ? 1 : -1];
typedef char CheckClientComm[sizeof(CClientComm) == 0x12C0u ? 1 : -1];
#endif

// GLOBAL: AOA_2_8_0 0x5E2EA4
static CClientComm* s_pThis;  // the one that sends the pings

#if AOA_VERSION >= AOA_2_9_2
#define TRANSFER_QUEUE_MAX 30
#define TRANSFER_FREE -1   // SQueuedTransfer::m_iType
#define TRANSFER_WAIT 10u  // ms between two looks at s_bTransfersLocked

// A job for the station that has to wait for the one that runs.
struct SQueuedTransfer {
  char m_acName[OBJECT_NAME_LEN];      // +0x00
  char m_acPassword[OBJECT_NAME_LEN];  // +0x40
  int m_iType;                         // +0x80 JOB_.. or TRANSFER_FREE
  SOCRequest m_sOCRequest;             // +0x84
  char* m_pcExtra;                     // +0x174 sent along, or NULL
  unsigned int m_uExtra;               // +0x178 its size
};
// GLOBAL: AOA_2_9_2 0x5E3A78
static SQueuedTransfer s_asTransfers[TRANSFER_QUEUE_MAX];
// GLOBAL: AOA_2_9_2 0x5E6700
static bool s_bTransfersLocked;  // a job is just being put in the queue
// GLOBAL: AOA_2_9_2 0x5E6714
static bool s_bTransferring;  // the log texts call it "xfer lock"

inline void FreeQueue() {
  for (int i = 0; i < TRANSFER_QUEUE_MAX; i++)
    s_asTransfers[i].m_iType = TRANSFER_FREE;
}

inline void UnlockTransfer() {
  g_cLog.Printf("unlocking xfer lock");
  s_bTransferring = false;
}
#endif

inline void CClientComm::FreeRecs() {
  while (m_psRecords != NULL) {
    SClientCommRec* pNext = m_psRecords->m_psNext;
    delete m_psRecords;
    m_psRecords = pNext;
  }
}

#if AOA_VERSION < AOA_2_9_2
// The loop of the ping thread.
inline void CClientComm::SendPings() {
  bool* pbRunning = &s_pThis->m_bPingsRunning;
  *pbRunning = true;
  g_cLog.Printf("what is 6x7?");
  while (s_pThis != NULL && m_bRunPings) {
    Sleep(PING_SLEEP);
    if (g_pcTime == NULL) break;
    if (s_pThis == NULL) return;
    if (g_pcTime->m_dwNow > m_dwLastSend + KEEP_ALIVE_TIME) {
      SendKeepAlive(0u, ALIVE_NOT_FLYING);
      m_dwLastSend = g_pcTime->m_dwNow;
    }
  }
  if (s_pThis != NULL) *pbRunning = false;
}
#endif

// FUNCTION: AOA_2_8_0 0x432AF0
// ??0CClientComm@@QAE@XZ
CClientComm::CClientComm() {
  s_pThis = this;
#if AOA_VERSION >= AOA_2_9_2
  FreeQueue();
#endif
  m_bFilletArchives = true;
  m_dwDownloadTotal = 0u;
  m_pcRecvBuffer = NULL;
  m_pcHttpHeader = NULL;
  m_psServers = NULL;
  m_pcStationLogin = NULL;
  m_pcPacker = NULL;
  m_pbUnusedBuffer = NULL;
  m_pcPackResources = NULL;
  m_psGameServers = NULL;
  m_dwGameServerCount = 0u;
  m_bToStation = true;
  m_lWatchdog = DEFAULT_WATCHDOG;
  m_lGrace = DEFAULT_GRACE;
  m_psRecords = NULL;
  m_bCountingFiles = true;
  m_pcOCHdlr = NULL;
  m_acRestartText[0] = '\0';
  m_bRunPings = true;
  m_bPingsRunning = false;
  m_bSquadNoticeShown = false;
  m_usStationPort = 0u;
  m_dwVerifyTotal = 0u;
  m_dwVerifyDone = 0u;
#if AOA_VERSION >= AOA_2_9_2
  s_bTransferring = false;
  s_bTransfersLocked = false;
  memset(&m_sTransfer, 0, sizeof(m_sTransfer));
#endif
}

// SYNTHETIC: AOA_2_8_0 0x432C30
// ??_GCClientComm@@UAEPAXI@Z

// FUNCTION: AOA_2_8_0 0x432C50
// ??1CClientComm@@UAE@XZ
CClientComm::~CClientComm() {
  s_pThis = NULL;
  m_bRunPings = false;
  FreeRecs();
  SAFE_DELETE(m_psServers);
  SAFE_DELETE(m_pcPeerAddr);
  SAFE_DELETE(m_pcStationLogin);
  SAFE_DELETE(m_pcPacker);
  SAFE_DELETE(m_pbUnusedBuffer);
  SAFE_DELETE(m_pcPackResources);
  SAFE_DELETE(m_pcRecvBuffer);
  SAFE_DELETE(m_pcHttpHeader);
  SAFE_DELETE(m_psGameServers);
  SAFE_DELETE(m_pcOCHdlr);
}

// The thread that sends the pings while the comm is running.
// FUNCTION: AOA_2_8_0 0x432E70
// ?PingThread@CClientComm@@SAXPAX@Z
void __cdecl CClientComm::PingThread(void* pArg) {
#if AOA_VERSION >= AOA_2_9_2
  if (s_pThis != NULL)
    s_pThis->KeepAliveThread();
  else
    _endthread();
#else
  if (s_pThis != NULL) {
    s_pThis->SendPings();
    _endthread();
  } else
    _endthread();
#endif
}

#if AOA_VERSION >= AOA_2_9_2
// The loop of the ping thread, which sends the queued jobs too.
// FUNCTION: AOA_2_9_2 0x42EF80
// ?KeepAliveThread@CClientComm@@QAEXXZ
void CClientComm::KeepAliveThread() {
  m_bPingsRunning = true;
  g_cLog.Printf("nothing to see here, move along");
  while (s_pThis != NULL && m_bRunPings) {
    Sleep(PING_SLEEP);
    if (g_pcTime == NULL) break;
    if (!s_bTransferring) {
      for (int i = 0; i < TRANSFER_QUEUE_MAX; i++) {
        if (s_asTransfers[i].m_iType != TRANSFER_FREE) {
          g_cLog.Printf("CClientComm::KeepAliveThread sending Q job [%d]", i);
          SendRequestTCPData(
              s_asTransfers[i].m_acName[0] != '\0' ? s_asTransfers[i].m_acName
                                                   : NULL,
              s_asTransfers[i].m_acPassword[0] != '\0'
                  ? s_asTransfers[i].m_acPassword
                  : NULL,
              s_asTransfers[i].m_iType, &s_asTransfers[i].m_sOCRequest,
              s_asTransfers[i].m_pcExtra, s_asTransfers[i].m_uExtra);
          s_asTransfers[i].m_iType = TRANSFER_FREE;
          break;
        }
      }
    }
    if (s_pThis == NULL) break;
    if (g_pcTime != NULL &&
        g_pcTime->m_dwNow > m_dwLastSend + KEEP_ALIVE_TIME) {
      SendKeepAlive(0u, ALIVE_NOT_FLYING);
      m_dwLastSend = g_pcTime->m_dwNow;
    }
  }
  if (s_pThis != NULL) m_bPingsRunning = false;
  _endthread();
}
#endif

// The buffers for the station and how often each regular task runs, as the
// parameters say.
// FUNCTION: AOA_2_8_0 0x432F30
// ?Init@CClientComm@@QAEXG@Z
void CClientComm::Init(WORD wPort) {
  CAOAComm::Init(wPort);
  if (!m_bPingsRunning) {
    m_bRunPings = true;
    _beginthread(PingThread, 0u, NULL);
  }
  m_dwUnusedE = (DWORD)-1;
  m_byLoadStep = LOADSTEP_START;
  m_dwConnectError = 0u;
  m_iRecvFileState = ceRecvFileStateDone;
  m_iDataFile = 0;
  m_dwDataFiles = 0u;
  m_uDownloadErrors = 0u;
  m_dwRecvDone = 0u;
  m_dwRecvTotal = 0u;
  m_dwRecvStart = 0u;
  m_dwGameServerCount = 0u;
  m_bCountingFiles = true;
  m_pcRecvBuffer = new char[RECV_BUFFER_SIZE];
  m_pcHttpHeader = new char[HTTP_HEADER_SIZE];
  m_acHttpRequest[0] = '\0';
  m_acLocalFile[0] = '\0';
  m_acDataFile[0] = '\0';
  m_byNewClient = false;
  // how often each regular task runs
  g_pcWorld->GetParams()->GetValue("EVENTCHECKWATCHDOGS",
                                   &m_alEventPeriod[EVENT_CHECK_WATCHDOGS]);
  g_pcWorld->GetParams()->GetValue("EVENTRETRYMESSAGES",
                                   &m_alEventPeriod[EVENT_RETRY_MESSAGES]);
  g_pcWorld->GetParams()->GetValue("EVENTUPDATEPOSITIONS",
                                   &m_alEventPeriod[EVENT_UPDATE_POSITIONS]);
  g_pcWorld->GetParams()->GetValue("EVENTZEROOUTOFRANGE",
                                   &m_alEventPeriod[EVENT_ZERO_OUT_OF_RANGE]);
  g_pcWorld->GetParams()->GetValue(
      "EVENTCLEARINCOMINGDAMAGE",
      &m_alEventPeriod[EVENT_CLEAR_INCOMING_DAMAGE]);
  g_pcWorld->GetParams()->GetValue("EVENTCOMPUTEEW",
                                   &m_alEventPeriod[EVENT_COMPUTE_EW]);
  g_pcWorld->GetParams()->GetValue("EVENTCHECKMISSILELOCKS",
                                   &m_alEventPeriod[EVENT_CHECK_MISSILE_LOCKS]);
  g_pcWorld->GetParams()->GetValue(
      "EVENTREFRESHWORLDINTERNALS",
      &m_alEventPeriod[EVENT_REFRESH_WORLD_INTERNALS]);
  g_pcWorld->GetParams()->GetValue("EVENTSENDSCOREINFO",
                                   &m_alEventPeriod[EVENT_SEND_SCORE_INFO]);
  g_pcWorld->GetParams()->GetValue("EVENTREQUESTNOTIFYLIST",
                                   &m_alEventPeriod[EVENT_REQUEST_NOTIFY_LIST]);
  g_pcWorld->GetParams()->GetValue("EVENTCHECKBOUNTYDIST",
                                   &m_alEventPeriod[EVENT_CHECK_BOUNTY_DIST]);
  g_pcWorld->GetParams()->GetValue("EVENTRESETCOMMSTATS",
                                   &m_alEventPeriod[EVENT_RESET_COMM_STATS]);
  g_pcWorld->GetParams()->GetValue(
      "EventPropogateDelayedFire",
      &m_alEventPeriod[EVENT_PROPAGATE_DELAYED_FIRE]);
  g_pcWorld->GetParams()->GetValue("EventClientPingStation",
                                   &m_alEventPeriod[EVENT_CLIENT_PING_STATION]);
  g_pcWorld->GetParams()->GetValue(
      "EventSendRequestGameServerList",
      &m_alEventPeriod[EVENT_REQUEST_GAME_SERVER_LIST]);
  g_pcWorld->GetParams()->GetValue("CLIENTWATCHDOG", &m_lWatchdog);
  g_pcWorld->GetParams()->GetValue("CLIENTGRACE", &m_lGrace);
  for (unsigned int i = 0u; i < EVENT_COUNT; i++) SetNextEvent(i);
  g_pcWorld->GetParams()->GetValue("STATION_TCPJOBPORT", &m_usStationPort);
  m_psServers = NULL;
  m_iState = CONNECT_PENDING;
  m_pcStationLogin = NULL;
  m_cConnectParamA = 0;
  m_cConnectParamB = 0;
  m_pcPacker = new CSystemPacker;
  m_byConnectParamC = 0u;
  m_iUnused = -1;
  m_pbUnusedBuffer = NULL;
  m_pcPackResources = new CPackResourceList;
  m_pcOCHdlr = new COCHdlr;
  m_acRestartText[0] = '\0';
  m_bNotifyAutoLogin = false;
  m_bResumeFlight = false;
  m_cNotifyAddr.s_addr = 0u;

  // started again to fly on: log in without asking, and go back to the place
  FILE* pFile = fopen(NOTIFY_STATE_FILE, "r");
  if (pFile != NULL) {
    DWORD dwTime;
    fscanf(pFile, "%d %d %f %f %f %d", &m_cNotifyAddr, &dwTime,
           &m_afNotifyPos[0], &m_afNotifyPos[1], &m_afNotifyPos[2],
           &m_iNotifyNumber);
    fclose(pFile);
    _unlink(NOTIFY_STATE_FILE);
    DWORD dwLimit = dwTime + NOTIFY_STATE_TIME;
    if (g_pcTime->Now() < dwLimit) {
      g_cLog.Printf("CClientComm::Init BF enable");
      _unlink(EXE_CHECK_FILE);
      g_bAutoLogin = true;
      m_bNotifyAutoLogin = true;
    } else
      g_cLog.Printf("CClientComm::Init BF enable [%ld][%ld]", g_pcTime->m_dwNow,
                    dwLimit);
  } else
    g_cLog.Printf("notify_state.dat not found");
}

// FUNCTION: AOA_2_8_0 0x4333D0
// ?RequestTreatiesTo@CClientComm@@UAEXPBD@Z
void CClientComm::RequestTreatiesTo(const char* pcSquad) {
  SendRequestTCPData(pcSquad, NULL, JOB_TREATIES_TO, NULL);
}

// FUNCTION: AOA_2_8_0 0x4333F0
// ?RequestTreatiesFrom@CClientComm@@UAEXPBD@Z
void CClientComm::RequestTreatiesFrom(const char* pcSquad) {
  SendRequestTCPData(pcSquad, NULL, JOB_TREATIES_FROM, NULL);
}

// FUNCTION: AOA_2_8_0 0x433410
// ?RequestTreatiesWith@CClientComm@@UAEXPBD@Z
void CClientComm::RequestTreatiesWith(const char* pcSquad) {
  SendRequestTCPData(pcSquad, NULL, JOB_TREATIES_WITH, NULL);
}

#if AOA_VERSION >= AOA_2_8_2
// FUNCTION: AOA_2_8_2 0x432270
// FUNCTION: AOA_2_9_2 0x42F5E0
// ?SendGetSquadRoster@CClientComm@@QAEXPBD@Z
void CClientComm::SendGetSquadRoster(const char* pcSquad) {
  if (pcSquad != NULL) {
#if AOA_VERSION < AOA_2_9_2
    g_cLog.Printf("CClientComm::SendGetSquadRoster [%s]", pcSquad);
#endif
    SendRequestTCPData(pcSquad, NULL, JOB_SQUAD, NULL);
  }
}
#else
// FUNCTION: AOA_2_8_0 0x433430
// ?SetSquad@CClientComm@@UAEXK@Z
void CClientComm::SetSquad(DWORD dwSquad) {
  char acNumber[SQUAD_NUMBER_LEN];
  if (dwSquad != 0u) {
    sprintf(acNumber, "%d", dwSquad);
    SendRequestTCPData(acNumber, NULL, JOB_SQUAD, NULL);
  }
}
#endif

// Count a failed download and start the current file again.
#define RETRY_DOWNLOAD() \
  {                      \
    m_uDownloadErrors++; \
    DownloadNextFile();  \
  }

// Asks a web server for a file. The answer comes in through TCPRead.
// FUNCTION: AOA_2_8_0 0x433470
// ?DownloadFile@CClientComm@@QAEXPBD00KG@Z
void CClientComm::DownloadFile(const char* pcFile, const char* pcHost,
                               const char* pcName, DWORD dwSize, WORD wPort) {
  strcpy(m_acDataFile, pcName);
  strcpy(m_acLocalFile, pcFile);
  sprintf(m_acHttpRequest,
          "GET http://%s/aoaresource/%s HTTP/1.1\r\nhost: %s\r\n\r\n", pcHost,
          m_acLocalFile, pcHost);
  m_dwRecvTotal = dwSize;
  m_dwRecvDone = 0u;
  m_dwUnusedB = 0u;
  hostent* psHost = gethostbyname(pcHost);
  if (psHost == NULL) {
    g_cLog.Printf("PANIC ::DownloadFile could not resolve host to IP [%s]",
                  pcHost);
    RETRY_DOWNLOAD();
    return;
  }
  _chmod(pcFile, S_IWRITE);
  FILE* pFile = fopen(pcFile, "w");
  if (pFile == NULL) {
    g_cLog.Printf("PANIC ::DownloadFile could not open %s", pcFile);
    RETRY_DOWNLOAD();
    return;
  }
  fclose(pFile);

  SStationRequest cReq;
  memset(&cReq, 0, sizeof(cReq));
  m_iRecvFileState = ceRecvFileStateRequested;
  cReq.m_dwState = REQUEST_HTTP;
  cReq.m_hSocket = socket(AF_INET, SOCK_STREAM, 0);
  if (cReq.m_hSocket == INVALID_SOCKET) {
    g_cLog.Printf("PANIC ::DownloadFile Got Connect Error %d on resource get",
                  m_dwConnectError);
    if (gethostbyname(pcHost) == NULL) {
      g_cLog.Printf("PANIC ::DownloadFile could not resolve host to IP [%s]",
                    pcHost);
      RETRY_DOWNLOAD();
      return;
    }
    RETRY_DOWNLOAD();
    return;
  }
  WSAAsyncSelect(cReq.m_hSocket, g_hMain, WM_STATION_SOCKET,
                 FD_READ | FD_CONNECT | FD_CLOSE);
  sockaddr_in cAddr;
  cAddr.sin_family = AF_INET;
  cAddr.sin_port = htons(wPort);
  memcpy(&cAddr.sin_addr, psHost->h_addr, psHost->h_length);
  cReq.m_uSize = HTTP_REQUEST_ROOM;
  connect(cReq.m_hSocket, (sockaddr*)&cAddr, sizeof(cAddr));
  m_cStationReqs.Add(&cReq);
}

#if AOA_VERSION >= AOA_2_9_2
// The other side has closed the connection.
inline void CClientComm::TCPClose(SOCKET hSocket) {
  SStationRequest* psReq = FindStationReq(hSocket);
  if (psReq == NULL) return;
  switch (psReq->m_dwState) {
    case REQUEST_HTTP:
      if (m_iRecvFileState != ceRecvFileStateDone) {
        g_cLog.Printf("WARNING ::DoWMCommand server closed socket too soon");
        closesocket(hSocket);
        m_iDataFile++;
        RETRY_DOWNLOAD();
      }
      break;
    case REQUEST_JOB:
      g_cLog.Printf("CClientComm::TCPClose shutting down server data socket");
      ShutdownTCPBySocket(hSocket);
      break;
    default:
      g_cLog.Printf("Unhandled TCPClose mode [%d]", psReq->m_dwState);
      break;
  }
}
#endif

// The log text calls it "::DoWMCommand".
// FUNCTION: AOA_2_8_0 0x433760
// ?DoWMCommand@CClientComm@@QAE_NIIJ@Z
bool CClientComm::DoWMCommand(UINT uMsg, WPARAM wParam, LPARAM lParam) {
  switch (WSAGETSELECTEVENT(lParam)) {
    case FD_READ:
      TCPRead((short)wParam);
      break;
    case FD_CONNECT:
      m_dwConnectError = WSAGETSELECTERROR(lParam);
      if (m_dwConnectError == 0u) {
        TCPConnect((short)wParam);
        break;
      }
      g_cLog.Printf("PANIC ::DoWMCommand Got Connect Error %d on resource get",
                    m_dwConnectError);
      ShutdownTCPBySocket((short)wParam);
#if AOA_VERSION >= AOA_2_9_2
      if ((short)wParam == m_sTransfer.m_hSocket) UnlockTransfer();
#endif
      m_uDownloadErrors++;
      m_iRecvFileState = ceRecvFileStateDone;
      break;
    case FD_CLOSE: {
      SOCKET hSocket = (short)wParam;
#if AOA_VERSION >= AOA_2_9_2
      TCPClose(hSocket);
      if (hSocket == m_sTransfer.m_hSocket) {
        m_sTransfer.m_hSocket = 0u;
        UnlockTransfer();
      }
#else
      SStationRequest* psReq = FindStationReq(hSocket);
      if (psReq != NULL && psReq->m_dwState == REQUEST_HTTP &&
          m_iRecvFileState != ceRecvFileStateDone) {
        g_cLog.Printf("WARNING ::DoWMCommand server closed socket too soon");
        closesocket(hSocket);
        m_iDataFile++;
        RETRY_DOWNLOAD();
      }
#endif
    } break;
    default:
      g_cLog.Printf("PANIC ::DoWMCommand reached default on %d",
                    WSAGETSELECTEVENT(lParam));
      break;
  }
  return true;
}

// FUNCTION: AOA_2_8_0 0x4338F0
// ?GetRecvProgress@CClientComm@@QAEXPAK0000@Z
void CClientComm::GetRecvProgress(DWORD* pdwFileTotal, DWORD* pdwFileDone,
                                  DWORD* pdwRate, DWORD* pdwTotal,
                                  DWORD* pdwDone) {
  DWORD dwSecs = (g_pcTime->Now() - m_dwRecvStart) / MS_PER_SECOND;
  if (dwSecs != 0u)
    *pdwRate = (g_pcTime->m_dwNow - m_dwRecvStart) / MS_PER_SECOND == 0u
                   ? 0u
                   : m_dwRecvDone / dwSecs;
  else
    *pdwRate = 0u;

  *pdwFileTotal = m_dwRecvTotal;
  *pdwFileDone = m_dwRecvDone;
  if (*pdwFileDone > *pdwFileTotal) *pdwFileDone = *pdwFileTotal;
  *pdwTotal = m_dwDownloadTotal;
  *pdwDone = m_dwDownloadDone;
  if (*pdwDone > *pdwTotal) *pdwDone = *pdwTotal;
}

// FUNCTION: AOA_2_8_0 0x4339A0
// ?GetVerifyProgress@CClientComm@@QAEXPAK0@Z
void CClientComm::GetVerifyProgress(DWORD* pdwTotal, DWORD* pdwDone) {
  *pdwTotal = m_dwVerifyTotal;
  *pdwDone = m_dwVerifyDone;
}

// FUNCTION: AOA_2_8_0 0x4339C0
// ?GetDataFileText@CClientComm@@QAEPADXZ
char* CClientComm::GetDataFileText() {
  strcpy(m_acDataFileText, m_acDataFile);
  for (unsigned int i = 0u; i < strlen(m_acDataFileText); i++) {
    if (m_acDataFileText[i] == FILE_NAME_BLANK) m_acDataFileText[i] = ' ';
  }
  return m_acDataFileText;
}

// FUNCTION: AOA_2_8_0 0x433A30
// ?SetRecvFileState@CClientComm@@QAEXH@Z
void CClientComm::SetRecvFileState(int iState) {
  g_cLog.Printf("recv file state being set to [%d]", iState);
  m_iRecvFileState = iState;
}

// FUNCTION: AOA_2_8_0 0x433A60
// ?SendOuterchange@CClientComm@@QAEXPBUSOCRequest@@@Z
void CClientComm::SendOuterchange(const SOCRequest* pcData) {
  SendRequestTCPData(NULL, NULL, JOB_OUTERCHANGE, pcData);
}

// FUNCTION: AOA_2_8_0 0x433A80
// ?SetVessel@CClientComm@@QAEXPBD@Z
void CClientComm::SetVessel(const char* pcStr) { strcpy(m_acVessel, pcStr); }

// FUNCTION: AOA_2_8_0 0x433AB0
// ?SetServerAddr@CClientComm@@QAEXPBDH@Z
void CClientComm::SetServerAddr(const char* pcHost, int iId) {
  SServerEntry* pEntry = FindServer(iId);
  if (pEntry != NULL)
    pEntry->m_cAddr.m_cAddr.sin_addr.s_addr = inet_addr(pcHost);
}

// FUNCTION: AOA_2_8_0 0x433AF0
// ?SetLoginServer@CClientComm@@QAEHPBDG@Z
int CClientComm::SetLoginServer(const char* pcHost, unsigned short usPort) {
  if (m_psServers != NULL) delete m_psServers;
  m_psServers = new SServerEntry;
  m_psServers->m_psNext = NULL;
  m_psServers->m_iId = 1;
  CSockAddr* pAddr = &m_psServers->m_cAddr;
  pAddr->Set(inet_addr(pcHost), usPort);
  return m_psServers->m_iId;
}

// The first request to a station; CheckEvents repeats it until there is an
// answer or the time is up.
// FUNCTION: AOA_2_8_0 0x433BD0
// ?ConnectToStation@CClientComm@@QAEHPAVCGamePlayer@@HD@Z
int CClientComm::ConnectToStation(CGamePlayer* pLogin, int iId,
                                  char cWithAccount) {
  SServerEntry* pEntry;
  for (pEntry = m_psServers; pEntry != NULL; pEntry = pEntry->m_psNext) {
    if (pEntry->m_iId == iId) break;
  }

  SOCKET hSocket = OpenUdpSocket(0u, false);
  CloseSocket(m_hSocket);
  m_hSocket = hSocket;
  if (pEntry == NULL) return CONNECT_NO_SERVER;

  CGameNet* pNet = g_pcWorld->m_acSelf[0].m_pcNet;
  pNet->m_cServer = pEntry->m_cAddr;
  g_cLog.Printf("CClientComm::ConnectToStation [%s]",
                inet_ntoa(pNet->m_cServer.m_cAddr.sin_addr));

  SAFE_DELETE(m_pcStationLogin);
  m_pcStationLogin = new CGamePlayer;
  *m_pcStationLogin = *pLogin;

  SetTimeout(STATION_CONNECT_TIME);
  m_cWithAccount = cWithAccount;
  m_bConnecting = true;
  m_bToStation = true;
  m_iState = CONNECT_PENDING;
  m_iState =
      SendConnectRequest(m_pcStationLogin, &pNet->m_cServer, cWithAccount);
  g_cLog.Printf("CClientComm::ConnectToStation reports[%d]", m_iState);
  return m_iState;
}

// FUNCTION: AOA_2_8_0 0x433D00
// ?RequestGameserverConnect@CClientComm@@QAEHH@Z
int CClientComm::RequestGameserverConnect(int iServer) {
  m_iGameServer = iServer;
  m_acRestartText[0] = '\0';
  CGameNet* pNet = g_pcWorld->m_acSelf[0].m_pcNet;
  pNet->m_cServer.Set(inet_addr(m_psGameServers[iServer].m_acHost),
                      m_psGameServers[iServer].GetPort());
  g_cLog.Printf("CClientComm::RequestGameserverConnect %d", iServer);
  m_bConnecting = true;
  m_bToStation = false;
  m_iGameServer = iServer;
  m_dwTimeout = g_pcTime->m_dwNow + GAMESERVER_CONNECT_TIME;
  m_dwNextConnectTry = 0u;
  m_cWithAccount = 0;
  CSockAddr* pAddr = &g_pcWorld->m_acSelf[0].m_pcNet->m_cServer;
  SendConnectRequest(m_pcStationLogin, pAddr, 0);
  return CONNECT_PENDING;
}

// FUNCTION: AOA_2_8_0 0x433DC0
// ?GetState@CClientComm@@QAEHPAD00@Z
int CClientComm::GetState(char* pcParamA, char* pcParamB, char* pcParamB2) {
  if (pcParamA != NULL) *pcParamA = m_cConnectParamA;
  if (pcParamB != NULL) *pcParamB = m_cConnectParamB;
  if (pcParamB2 != NULL) *pcParamB2 = m_cConnectParamB;
  return m_iState;
}

// Sends a piece of the log to the server.
// FUNCTION: AOA_2_8_0 0x433E00
// ?SendReportLogData@CClientComm@@QAEXPBDIK@Z
void CClientComm::SendReportLogData(const char* pcText, unsigned int uLen,
                                    DWORD dwKind) {
  if (g_pcWorld == NULL) return;
  CPlayer* pcSelf = g_pcWorld->GetSelf();
  if (!pcSelf->IsOnline()) {
    g_cLog.Printf(
        "WARNING ::SendReportLogData attempted but server not connected");
    return;
  }
  if (uLen > sizeof(SPacketRemoteXmit)) {
    g_cLog.Printf("WARNING ::SendReportLogData Out of Range uData[%d]", uLen);
    return;
  }
  memset(pcSelf->m_pcNet->m_cServer.m_abData, 0, sizeof(SPacketRemoteXmit));
  SPacketRemoteXmit* pcMsg =
      (SPacketRemoteXmit*)pcSelf->m_pcNet->m_cServer.m_abData;
  pcMsg->m_dwKind = dwKind;
  pcMsg->m_wLen = (WORD)uLen;
  memcpy(pcMsg->m_acText, pcText, uLen);
  CSockAddr* pcPacket = &pcSelf->m_pcNet->m_cServer;
  pcPacket->m_uSize = offsetof(SPacketRemoteXmit, m_acText) + uLen;
  pcPacket->m_cTrailer.m_byType = cePacketRemoteXmit;
  SendToPeer(pcPacket, false);
}

#if AOA_VERSION >= AOA_2_9_2
// A job for the station over TCP, with more data behind the request if it
// needs them. While another job runs it is put in the queue; else TCPConnect
// sends it as soon as the connection stands.
// FUNCTION: AOA_2_9_2 0x4300F0
// ?SendRequestTCPData@CClientComm@@QAEXPBD0HPBUSOCRequest@@PBXI@Z
void CClientComm::SendRequestTCPData(const char* pcName, const char* pcPassword,
                                     int iType, const SOCRequest* pcData,
                                     const void* pvExtra, unsigned int uExtra) {
  if (m_pcPeerAddr == NULL) return;
  if (s_bTransferring) {
    while (s_bTransfersLocked) {
      g_cLog.Printf("waiting for xfer lock");
      Sleep(TRANSFER_WAIT);
    }
    s_bTransfersLocked = true;
    for (int i = 0; i < TRANSFER_QUEUE_MAX; i++) {
      if (s_asTransfers[i].m_iType == TRANSFER_FREE) {
        g_cLog.Printf("xfer busy, queing on entry [%d] [%d]", i, iType);
        s_asTransfers[i].m_acName[0] = '\0';
        if (pcName != NULL) strcpy(s_asTransfers[i].m_acName, pcName);
        s_asTransfers[i].m_acPassword[0] = '\0';
        if (pcPassword != NULL)
          strcpy(s_asTransfers[i].m_acPassword, pcPassword);
        s_asTransfers[i].m_iType = iType;
        if (pcData != NULL)
          s_asTransfers[i].m_sOCRequest = *pcData;
        else
          memset(&s_asTransfers[i].m_sOCRequest, 0,
                 sizeof(s_asTransfers[i].m_sOCRequest));
        if (pvExtra != NULL) {
          s_asTransfers[i].m_pcExtra = new char[uExtra];
          memcpy(s_asTransfers[i].m_pcExtra, pvExtra, uExtra);
          s_asTransfers[i].m_uExtra = uExtra;
        } else {
          s_asTransfers[i].m_pcExtra = NULL;
          s_asTransfers[i].m_uExtra = 0u;
        }
        break;
      }
    }
    s_bTransfersLocked = false;
    return;
  }
  s_bTransferring = true;
  g_cLog.Printf("got xfer lock [%d]", iType);
  SOCKET hSocket = m_sTransfer.m_hSocket;
  memset(&m_sTransfer, 0, sizeof(m_sTransfer));
  m_sTransfer.m_hSocket = hSocket;
  if (pcName != NULL) strcpy(m_sTransfer.m_acName, pcName);
  if (pcPassword != NULL) strcpy(m_sTransfer.m_acPassword, pcPassword);
  m_sTransfer.m_byType = (BYTE)iType;
  CGamePlayer* pcPlayer = g_pcWorld->GetSelf()->m_pcPlayer;
  m_sTransfer.m_dwPlayerId = pcPlayer->m_dwId;
  if (pcData != NULL) m_sTransfer.m_sOCRequest = *pcData;
  if (pvExtra != NULL) {
    CCompress cCompress;
    m_sTransfer.m_pcSendData = new char[uExtra];
    m_sTransfer.m_uSendSize = uExtra;
    memcpy(m_sTransfer.m_pcSendData, pvExtra, uExtra);
    m_sTransfer.m_pcSendData =
        (char*)cCompress.Compress((BYTE*)m_sTransfer.m_pcSendData,
                                  &m_sTransfer.m_uSendSize, true, true, true);
  }
  m_sTransfer.m_byType = (BYTE)iType;
  m_sTransfer.m_byPlayerAccess =
      (BYTE)g_pcWorld->GetSelf()->m_pcPlayer->m_dwAccess;
  if (pcName != NULL) strcpy(m_sTransfer.m_acName, pcName);
  if (pcPassword != NULL) strcpy(m_sTransfer.m_acPassword, pcPassword);
  m_sTransfer.m_dwState = REQUEST_JOB;
  if (m_sTransfer.m_hSocket != 0u) {
    g_cLog.Printf("already connected");
    TCPConnect(m_sTransfer.m_hSocket);
  } else {
    g_cLog.Printf("sending connect");
    m_sTransfer.m_hSocket = socket(AF_INET, SOCK_STREAM, 0);
    WSAAsyncSelect(m_sTransfer.m_hSocket, g_hMain, WM_STATION_SOCKET,
                   FD_READ | FD_CONNECT | FD_CLOSE);
    sockaddr_in cAddr;
    cAddr.sin_family = AF_INET;
    cAddr.sin_port = htons(m_usStationPort);
    cAddr.sin_addr = m_pcPeerAddr->m_cAddr.sin_addr;
    g_cLog.Printf("CClientComm::SendRequestTCPData type[%d] socket[0x%08X]",
                  iType, m_sTransfer.m_hSocket);
    connect(m_sTransfer.m_hSocket, (sockaddr*)&cAddr, sizeof(cAddr));
    g_cLog.Printf("CClientComm::SendRequestTCPData connect sent");
  }
  g_cLog.Printf("out of CClientComm::SendRequestTCPData");
}
#else
// A job for the station over TCP. It is only stored here; TCPConnect sends it
// once the connection stands.
// FUNCTION: AOA_2_8_0 0x433ED0
// ?SendRequestTCPData@CClientComm@@QAEXPBD0EPBUSOCRequest@@@Z
void CClientComm::SendRequestTCPData(const char* pcName, const char* pcPassword,
                                     BYTE byType, const SOCRequest* pcData) {
  if (m_pcPeerAddr != NULL) {
    SStationRequest cReq;
    memset(&cReq, 0, sizeof(cReq));
    if (pcName != NULL) strcpy(cReq.m_acName, pcName);
    if (pcPassword != NULL) strcpy(cReq.m_acPassword, pcPassword);
    cReq.m_byType = byType;
    cReq.m_dwPlayerId = g_pcWorld->GetSelf()->m_pcPlayer->m_dwId;
    if (pcData != NULL) cReq.m_sOCRequest = *pcData;
    cReq.m_byType = byType;
    cReq.m_byPlayerAccess = (BYTE)g_pcWorld->GetSelf()->m_pcPlayer->m_dwAccess;
    if (pcName != NULL) strcpy(cReq.m_acName, pcName);
    if (pcPassword != NULL) strcpy(cReq.m_acPassword, pcPassword);
    cReq.m_dwState = REQUEST_JOB;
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
#endif

// The bodies of those packets that are handled right here.
#pragma pack(push, 1)
struct SLoadShip {
  char m_acVessel[OBJECT_NAME_LEN];    // +0x00
  char m_acDatabase[OBJECT_NAME_LEN];  // +0x40
  BYTE m_bySelf;                       // +0x80
};
struct SSetCommParam {
  int m_iId;       // +0x0
  float m_fValue;  // +0x4
};
struct SChangeGfx {
  BYTE m_bySelf;                   // +0x0
  char m_acName[OBJECT_NAME_LEN];  // +0x1
};
struct SPacketThrustChange {
  WORD m_wAccel;  // +0x0
  WORD m_wVel;    // +0x2
};
struct SSetPosition {
  float m_fX, m_fY, m_fZ;
};
struct SPacketObjectCollision {
  DWORD m_dwId;            // +0x0
  float m_fX, m_fY, m_fZ;  // +0x4 the new velocity
};
struct SPacketResetShip {
  BYTE m_bySelf;
};
struct SPacketMissileManuever {
  float m_fFirst, m_fSecond;
};
struct SPacketPlaySound {
  int m_iSound;     // +0x0
  BYTE m_ucVolume;  // +0x4
};
struct SPacketSetGunDamage {
  WORD m_wGrade;      // +0x0
  float m_fCracking;  // +0x2
  float m_fDeharm;    // +0x6
};
struct SPacketMovePowerupTo {
  WORD m_wId;              // +0x0
  float m_fX, m_fY, m_fZ;  // +0x2
};
// The packets that carry one number.
#if AOA_VERSION < AOA_2_9_2
struct SRemoveObject {
  unsigned short m_usShip;
};
#endif

struct SPacketChangeMood {
  int m_iMood;  // MUSICMOOD_*
};

struct SPacketECMChange {
  int m_iECM;
};

struct SPacketECCMChange {
  int m_iECCM;
};

struct SPacketMOTDPreview {
  DWORD m_dwCount;
};

struct SMsgSquad {
  DWORD m_dwSquad;
};

#pragma pack(pop)

extern float g_fMissileManueverA, g_fMissileManueverB;  // FlightEngine.cpp

// One function for each kind of packet, called from ReceiveExtraPacket.
inline void CClientComm::ReceiveLoadObject() {
#if AOA_VERSION >= AOA_2_9_2
  SLoadObject* psMsg = (SLoadObject*)m_cPeer.m_abData;
  g_cLog.Printf("CClientComm::ReceiveLoadObject Being asked to load [%s:%s]",
                psMsg->m_szVesselName, psMsg->m_szName);
  g_pcWorld->LoadObject(psMsg);
#else
  g_pcWorld->LoadObject((SLoadObject*)m_cPeer.m_abData);
#endif
  if (!g_pcScene->m_bFlightModeActive) {
    g_pcWorld->GetParams()->GetValue("FLIGHTLOOPWATCHDOGTIMEOUT",
                                     &m_lFlightWatchdog);
    m_lFlightWatchdog += g_pcTime->Now();
    m_byLoadStep = LOADSTEP_START;
    OnLoadStep(0, LOADSTEP_START);
  }
}

inline void CClientComm::ReceiveEnterFlightLoop() {
  g_cLog.Printf(
      "CClientComm::ReceiveEnterFlightLoop Setting up flight game loop");
  RequestNewShipLoad(m_acVessel);
  g_pcScene->SetupFlightMode();
  g_pcWorld->GetSelf()->m_bPlayerInfoSet = false;
}

inline void CClientComm::ReceiveChangeVessel() {
  SLoadShip* psMsg = (SLoadShip*)m_cPeer.m_abData;
  CPlayer* pcSelf = &g_pcWorld->m_acSelf[psMsg->m_bySelf];
  g_pcWorld->GetAIScripts()->RemoveObject(pcSelf);
  g_pcWorld->ChangeObjectVessel(pcSelf, psMsg->m_acVessel, psMsg->m_acDatabase);
}

inline void CClientComm::ReceiveRemoveSelf() {
  g_pcWorld->RemovePlayer(m_cPeer.m_abData[0]);
}

inline void CClientComm::ReceiveRemoveShip() {
  SRemoveObject* psMsg = (SRemoveObject*)m_cPeer.m_abData;
#if AOA_VERSION >= AOA_2_9_2
  g_pcWorld->RemoveShip(psMsg->m_usShip, psMsg->m_bDestroyed == true);
#else
  g_pcWorld->RemoveShip(psMsg->m_usShip);
#endif
}

inline void CClientComm::ReceiveCommParam() {
  SSetCommParam* psMsg = (SSetCommParam*)m_cPeer.m_abData;
  g_cLog.Printf("setting comm param [%d] to [%f]", psMsg->m_iId,
                psMsg->m_fValue);
  SetCommParam(psMsg->m_iId, psMsg->m_fValue);
}

inline void CClientComm::ReceiveChangeGfx() {
  g_cLog.Printf("ReceiveChangeGfx");
  SChangeGfx* psMsg = (SChangeGfx*)m_cPeer.m_abData;
  g_pcWorld->ChangeObjectGfx(&g_pcWorld->m_acSelf[psMsg->m_bySelf],
                             psMsg->m_acName);
}

inline void CClientComm::ReceiveChangeManeuver() {
  SPacketManueverChange* psRates = (SPacketManueverChange*)m_cPeer.m_abData;
  g_cLog.Printf("Change Manuever received: [%d:%d] [%d:%d] [%d:%d]",
                psRates->m_usYawAccel, psRates->m_usYawRate,
                psRates->m_usPitchAccel, psRates->m_usPitchRate,
                psRates->m_usRollAccel, psRates->m_usRollRate);
  g_pcWorld->SetSelfTurnRates(psRates);
}

inline void CClientComm::ReceiveChangeThrust() {
  SPacketThrustChange* psMsg = (SPacketThrustChange*)m_cPeer.m_abData;
  g_cLog.Printf("Change Thrust received [Acc %d:Vel %d]", psMsg->m_wAccel,
                psMsg->m_wVel);
  g_pcWorld->SetSelfThrust(psMsg->m_wAccel, psMsg->m_wVel);
}

inline void CClientComm::ReceiveSelfPosition() {
  SSetPosition* psMsg = (SSetPosition*)m_cPeer.m_abData;
  g_pcWorld->GetSelf()->GetState()->SetPos(psMsg->m_fX, psMsg->m_fY,
                                           psMsg->m_fZ);
}

inline void CClientComm::ReceiveChangeECM() {
  SPacketECMChange* psMsg = (SPacketECMChange*)m_cPeer.m_abData;
  g_cLog.Printf("Change ECM received: [%d]", psMsg->m_iECM);
  CPlayer* pcSelf = g_pcWorld->GetSelf();
  pcSelf->m_fECM = (float)psMsg->m_iECM;
  pcSelf->m_bHasECM = true;
}

inline void CClientComm::ReceiveChangeECCM() {
  SPacketECCMChange* psMsg = (SPacketECCMChange*)m_cPeer.m_abData;
  g_cLog.Printf("Change ECCM received: [%d]", psMsg->m_iECCM);
  CPlayer* pcSelf = g_pcWorld->GetSelf();
  pcSelf->m_fECCM = (float)psMsg->m_iECCM;
  pcSelf->m_bHasECCM = true;
}

inline void CClientComm::ReceiveIHit() {
  SPacketObjectCollision* psMsg = (SPacketObjectCollision*)m_cPeer.m_abData;
  CGameShip* pcShip = g_pcWorld->FindShipByNetId(psMsg->m_dwId);
  g_cLog.Printf("I hit [%s] (now {%.1f, %.1f, %.1f}!", pcShip->m_szName,
                psMsg->m_fX, psMsg->m_fY, psMsg->m_fZ);
  g_pcWorld->GetSelf()->GetState()->SetVelocity(psMsg->m_fX, psMsg->m_fY,
                                                psMsg->m_fZ);
  g_pcWorld->ShakeSelf(pcShip);
}

inline void CClientComm::ReceiveShipReset() {
  SPacketResetShip sMsg = *(SPacketResetShip*)m_cPeer.m_abData;
  g_cLog.Printf("Server commanding a ship reset of [%d]", sMsg.m_bySelf);
  g_pcWorld->RefillSelf(sMsg.m_bySelf);
}

inline void CClientComm::ReceiveHangUp() {
  g_cLog.Printf("being commanded to hang up. doing it");
  g_pcWorld->GetSelf()->m_bOnline = false;
}

inline void CClientComm::ReceiveMissileManuever() {
  g_fMissileManueverA = ((SPacketMissileManuever*)m_cPeer.m_abData)->m_fFirst;
  g_fMissileManueverB = ((SPacketMissileManuever*)m_cPeer.m_abData)->m_fSecond;
}

inline void CClientComm::ReceivePlaySound() {
  g_pcSound->SetVolume(((SPacketPlaySound*)m_cPeer.m_abData)->m_iSound,
                       ((SPacketPlaySound*)m_cPeer.m_abData)->m_ucVolume);
  g_pcSound->Play(((SPacketPlaySound*)m_cPeer.m_abData)->m_iSound, false, true);
}

inline void CClientComm::ReceiveGunGrade() {
  SPacketSetGunDamage* psMsg = (SPacketSetGunDamage*)m_cPeer.m_abData;
  g_asGunGrades[psMsg->m_wGrade].fDeharm = psMsg->m_fDeharm;
  g_asGunGrades[psMsg->m_wGrade].usCracking =
      (unsigned short)psMsg->m_fCracking;
}

inline void CClientComm::ReceiveSelfPlayerInfo() {
  g_pcWorld->SetSelfPlayerInfo((SYouHaveMadeAKill*)m_cPeer.m_abData);
}

inline void CClientComm::ReceiveToggleHitBySelf() {
  g_pcWorld->GetSelf()->m_bHitBySelf = !g_pcWorld->GetSelf()->m_bHitBySelf;
}

inline void CClientComm::ReceiveSwapVessel() {
  g_pcWorld->SwapVessel((char*)m_cPeer.m_abData);
}

inline void CClientComm::ReceiveMovePowerupTo() {
  SPacketMovePowerupTo* psMsg = (SPacketMovePowerupTo*)m_cPeer.m_abData;
  CGameShip* pcShip = g_pcWorld->GetShip(psMsg->m_wId);
  if (!pcShip->m_bActive) {
    g_cLog.Printf("WARNING ::ReceiveMovePowerupTo obj not active %d",
                  psMsg->m_wId);
    return;
  }
  pcShip->SetEnabled(false);
  pcShip->m_iReturnTime = POWERUP_RETURN_TIME;
  pcShip->GetState()->SetPos(psMsg->m_fX, psMsg->m_fY, psMsg->m_fZ);
}

inline void CClientComm::ReceiveSpecMode() {
  SPacketPlayerSpecMode* psMsg = (SPacketPlayerSpecMode*)m_cPeer.m_abData;
  CPlayer* pcSelf = g_pcWorld->FindSelfByNetId(psMsg->m_dwSelfId);
  if (pcSelf == NULL) return;
  if (!pcSelf->m_bActive) {
    g_cLog.Printf("WARNING ::ReceiveSpecMode [%ld] not active",
                  psMsg->m_dwSelfId);
    return;
  }
  g_pcWorld->SetupSpecMode(pcSelf,
                           g_pcWorld->FindShipByNetId(psMsg->m_dwTargetId),
                           psMsg->m_bOn != 0);
}

inline void CClientComm::ReceiveServerRequestConnectAck() {
  g_cLog.Printf(
      "WARNING ::ReceiveServerRequestConnectAck What am I doing here?");
}

inline void CClientComm::ReceiveSquadReturn() {
#if AOA_VERSION >= AOA_2_9_2  // the same, worded otherwise
  SSquadReturn* psMsg = (SSquadReturn*)m_cPeer.m_abData;
  g_pcWorld->GetSquadMgr()->ProcessReturnCommand(psMsg);
#else
  g_pcWorld->GetSquadMgr()->ProcessReturnCommand(
      (SSquadReturn*)m_cPeer.m_abData);
#endif
}

inline void CClientComm::ReceiveHTTPResourceList() {
  g_cLog.Printf("PANIC- CClientComm::ReceiveHTTPResourceList");
}

inline void CClientComm::ReceiveHTTPStartTransfer() {
  g_cLog.Printf("PANIC- CClientComm::ReceiveHTTPStartTransfer");
}

inline void CClientComm::ReceiveAyeAye() {
  ShowSceneMessage("Aye Aye, sir!");
  g_pcWorld->LaunchActiveMissiles(g_pcWorld->GetSelf());
  g_pcWorld->m_pcTargets->StepWindow(true);
}

inline void CClientComm::ReceiveSetParam() {
  g_cLog.Printf("CClientComm::ReceiveSetParam()");
  g_pcWorld->SetParam((SPacketSetParam*)m_cPeer.m_abData);
}

inline void CClientComm::ReceiveUpdateStoredPlayer() {
  g_cLog.Printf("CClientComm::ReceiveUpdateStoredPlayer");
  SPacketUpdateStoredPlayer* psMsg =
      (SPacketUpdateStoredPlayer*)m_cPeer.m_abData;
  CPlayer* pcSelf;
  if (psMsg->m_wSelf != 0u)
    pcSelf = &g_pcWorld->m_acSelf[psMsg->m_wSelf];
  else
    pcSelf = g_pcWorld->GetSelf();
  if (pcSelf != NULL)
    pcSelf->SetPlayerInfo(&psMsg->m_cPlayer);
  else
    g_cLog.Printf(
        "WARNING CClientComm::ReceiveUpdateStoredPlayer was asked to update "
        "NULL player [%d]",
        psMsg->m_wSelf);
}

inline void CClientComm::ReceiveSetMusicMood() {
  SPacketChangeMood* psMsg = (SPacketChangeMood*)m_cPeer.m_abData;
  g_pcScene->SetMusicMood(psMsg->m_iMood);
}

inline void CClientComm::ReceiveMissileLaunch() {
  g_pcWorld->OnReceiveMissileLaunch((SFireMissile*)m_cPeer.m_abData);
}

inline void CClientComm::ReceiveConnectRequest() {
  g_cLog.Printf("connect request from [%s]?!",
                inet_ntoa(m_cPeer.m_cAddr.sin_addr));
}

inline void CClientComm::ReceivePlayersOnlineGameInfo() {
  g_cLog.Printf("PANIC- cePacketPlayersOnlineGameInfo");
}

inline void CClientComm::ReceiveNotifyDetails() {
  SPacketNotifyRequestDetails* psMsg =
      (SPacketNotifyRequestDetails*)m_cPeer.m_abData;
  if (m_pcNotify != NULL)
    m_pcNotify->UpdatePlayer(psMsg->m_acName, psMsg->m_dwId, psMsg->m_byRank,
                             1);
}

inline void CClientComm::ReceiveHitFlag() {
  g_pcWorld->ProcessHitFlag((SPacketHitFlag*)m_cPeer.m_abData);
}

inline void CClientComm::ReceiveExitPrivMode() {
  g_pcWorld->ProcessExitPrivMode((SExitPrivMode*)m_cPeer.m_abData);
}

inline void CClientComm::ReceiveTransferFlag() {
  g_pcWorld->ProcessTransferFlag((STransferFlag*)m_cPeer.m_abData);
}

inline void CClientComm::ReceiveOCResult() {
  g_cLog.Printf("PANIC -- CClientComm::ReceiveOCResult");
}

inline void CClientComm::ReceiveSelfShip() {
  g_pcWorld->SetSelfShip((SSelfShipData*)m_cPeer.m_abData);
}

inline void CClientComm::ReceiveWingTarget() {
  g_pcWorld->ProcessWingTarget((SWingTarget*)m_cPeer.m_abData);
}

inline void CClientComm::ReceiveTfcGame() {
  g_pcWorld->SetupTfcGame((int)m_cPeer.m_abData);
}

#if AOA_VERSION >= AOA_2_8_2
#if AOA_VERSION < AOA_2_9_2
// Only logs; the switch itself hands the list on.
inline void CClientComm::ReceivePlayerAliases() {
  g_cLog.Printf("cePacketPlayerAliases:");
}
#endif

inline void CClientComm::ReceiveRefreshSquadRoster() {
  g_cLog.Printf(
      "!!!!!!!!!! CClientComm::ReceiveRefreshSquadRoster() for god's sake tell "
      "Jolly saw this!!");
}
#endif

inline void CClientComm::ReceiveSquadTransfer() {
  g_pcWorld->PlayerSquadTransfer((SPlayerSquadTransfer*)m_cPeer.m_abData);
}

#if AOA_VERSION >= AOA_2_9_2
inline void CClientComm::ReceiveEnterMissionGroup() {
  g_pcMissionHdlr->EnterMissionGroup((SEnterMissionGroup*)m_cPeer.m_abData);
}

inline void CClientComm::ReceiveUnloadMission() {
  g_pcMissionHdlr->UnloadMission((const char*)m_cPeer.m_abData);
}

inline void CClientComm::ReceiveFlagStatus() {
  g_pcWorld->ProcessFlagStatus((SFlagStatus*)m_cPeer.m_abData);
}

inline void CClientComm::ReceivePlayerArena() {
  g_pcWorld->ChangePlayerArena((SPlayerArena*)m_cPeer.m_abData);
}
#endif

// Hands a packet that CAOAComm::CheckEvents doesn't know to the function
// for its type.
// FUNCTION: AOA_2_8_0 0x434080
// ?ReceiveExtraPacket@CClientComm@@UAEXXZ
void CClientComm::ReceiveExtraPacket() {
  switch (m_cPeer.m_cTrailer.m_byType) {
    case cePacketAckConnect:
      ReceiveAckConnect();
      break;
    case cePacketLoadObject:
      ReceiveLoadObject();
      break;
    case cePacketLoadPlayer:
      ReceiveLoadPlayer();
      break;
    case cePacketEnterFlightLoop:
      ReceiveEnterFlightLoop();
      break;
    case cePacketLoadShip:
      ReceiveChangeVessel();
      break;
    case cePacketRemovePlayer:
      ReceiveRemoveSelf();
      break;
    case cePacketRemoveObject:
      ReceiveRemoveShip();
      break;
    case cePacketSetCommParam:
      ReceiveCommParam();
      break;
    case cePacketChangeGfx:
      ReceiveChangeGfx();
      break;
    case cePacketImpactMissile:
      ReceiveMissileImpact();
      break;
    case cePacketManueverChange:
      ReceiveChangeManeuver();
      break;
    case cePacketThrustChange:
      ReceiveChangeThrust();
      break;
    case cePacketSetPosition:
      ReceiveSelfPosition();
      break;
    case cePacketECMChange:
      ReceiveChangeECM();
      break;
    case cePacketECCMChange:
      ReceiveChangeECCM();
      break;
    case cePacketYouDie:
      ReceiveYouDie();
      break;
    case cePacketObjectCollision:
      ReceiveIHit();
      break;
    case cePacketResetShip:
      ReceiveShipReset();
      break;
    case cePacketWYSIWIGDamage:
      ReceiveWYSIWIGDamage();
      break;
    case cePacketHangUp:
      ReceiveHangUp();
      break;
    case cePacketMissileManuever:
      ReceiveMissileManuever();
      break;
    case cePacketPlaySound:
      ReceivePlaySound();
      break;
    case cePacketSetGunDamage:
      ReceiveGunGrade();
      break;
    case cePacketYouHaveMadeAKill:
      ReceiveSelfPlayerInfo();
      break;
    case cePacketSpawnPowerUp:
      ReceiveSpawnPowerup();
      break;
    case cePacketToggleHitBySelf:
      ReceiveToggleHitBySelf();
      break;
    case cePacketSwapVessel:
      ReceiveSwapVessel();
      break;
    case cePacketDisableObject:
      ReceiveDisableObject();
      break;
    case cePacketObjectToTeam:
      ReceiveObjectToTeam();
      break;
    case cePacketMovePowerupTo:
      ReceiveMovePowerupTo();
      break;
    case cePacketPlayerSpecMode:
      ReceiveSpecMode();
      break;
    case cePacketServerRequestConnectAck:
      ReceiveServerRequestConnectAck();
      break;
    case cePacketSquadReturn:
      ReceiveSquadReturn();
      break;
    case cePacketHTTPResourceList:
      ReceiveHTTPResourceList();
      break;
    case cePacketStartHTTPTransfer:
      ReceiveHTTPStartTransfer();
      break;
    case cePacketPreMappedResourceFiles:
      ReceiveNameList();
      break;
    case cePacketExecuteFireMissile:
      ReceiveAyeAye();
      break;
    case cePacketSetParam:
      ReceiveSetParam();
      break;
    case cePacketUpdateStoredPlayer:
      ReceiveUpdateStoredPlayer();
      break;
    case cePacketChangeMood:
      ReceiveSetMusicMood();
      break;
    case cePacketSetTarget:
      ReceiveTargetWindow();
      break;
    case cePacketEmitSound:
      ReceiveEmitSound();
      break;
    case cePacketCollisionKtx:
      ReceiveCollision();
      break;
    case cePacketMessage:
      ReceiveMessage();
      break;
    case cePacketFireMissile:
      ReceiveMissileLaunch();
      break;
    case cePacketConnectReq:
      ReceiveConnectRequest();
      break;
    case cePacketPositionUpdate:
    case cePacketPositionUpdate2:
      ReceivePositionUpdate();
      break;
    case cePacketPlayersOnlineGameInfo:
      ReceivePlayersOnlineGameInfo();
      break;
    case cePacketNotifyDetails:
      ReceiveNotifyDetails();
      break;
    case cePacketMOTDPreview:
      ReceiveMOTDPreview();
      break;
    case cePacketHitFlag:
      ReceiveHitFlag();
      break;
    case cePacketRestart:
      ReceiveRunUpdate();
      break;
    case cePacketMOTD:
      ReceiveMOTD();
      break;
    case cePacketRemotePassword:
      ReceiveEnterPrivMode();
      break;
    case cePacketRemoteLogout:
      ReceiveExitPrivMode();
      break;
    case cePacketDirectMessage:
      ReceiveDirectMessage();
      break;
    case cePacketSquadList:
      ReceiveSquadList();
      break;
    case cePacketSquadMOTD:
      ReceiveSquadMOTD();
      break;
    case cePacketSquadMgrActive:
      ReceiveSquadMgrActive();
      break;
    case cePacketSetKinetics:
      ReceiveSetKinetics();
      break;
    case cePacketTransferFlag:
      ReceiveTransferFlag();
      break;
    case cePacketChangePassword:
      ReceiveChangePassword();
      break;
    case cePacketSetMentorMode:
      ReceiveSetMentorMode();
      break;
    case cePacketOCResult:
      ReceiveOCResult();
      break;
    case cePacketSelfShip:
      ReceiveSelfShip();
      break;
    case cePacketHandleList: {
#if AOA_VERSION == AOA_2_8_2
      ReceivePlayerAliases();
#endif
      for (unsigned int i = 0u; i < m_cChatListeners.GetCount(); i++)
        m_cChatListeners[i]->OnHandleList((char (*)[NAME_LEN])m_cPeer.m_abData);
    } break;
    case cePacketSwitchToAlias:
      ReceivePlayerInfo();
      break;
    case cePacketRefreshWorld:
      SendRequestTCPData(NULL, NULL, JOB_ARENAS, NULL);
      break;
    case cePacketQuitToStation:
      ReceiveRestart();
      break;
#if AOA_VERSION < AOA_2_9_2
    case cePacketWingTarget:
      ReceiveWingTarget();
      break;
#endif
    case cePacketTfcGame:
      ReceiveTfcGame();
      break;
    case cePacketSquadTransfer:
      ReceiveSquadTransfer();
      break;
    case cePacketSquad:
#if AOA_VERSION >= AOA_2_8_2
      ReceiveRefreshSquadRoster();
#else
      ReceiveSquad();
#endif
      break;
#if AOA_VERSION >= AOA_2_9_2
    case cePacketLoadMission:
      ReceiveLoadMission();
      break;
    case cePacketEnterMissionGroup:
      ReceiveEnterMissionGroup();
      break;
    case cePacketUnloadMission:
      ReceiveUnloadMission();
      break;
    case cePacketFlagStatus:
      ReceiveFlagStatus();
      break;
    case cePacketPlayerArena:
      ReceivePlayerArena();
      break;
#endif
    case cePacketIgnored:
#if AOA_VERSION >= AOA_2_9_2
    case cePacketWingTarget:
#endif
      break;
    default: {
      char* pcHost = inet_ntoa(m_cPeer.m_cAddr.sin_addr);
      g_cLog.Printf(
          "::ReceiveExtraPacket Unhandled packet type[%d] from [%s]:#%d !",
          m_cPeer.m_cTrailer.m_byType, pcHost, m_bySender);
      break;
    }
  }
}

// FUNCTION: AOA_2_8_0 0x434D20
// ?IsPlayerKnown@CClientComm@@UAE_NPBDPAK@Z
bool CClientComm::IsPlayerKnown(const char* pcName, DWORD* pdwId) {
  if (m_pcNotify == NULL) {
    g_cLog.Printf("WARNING CClientComm::IsPlayerKnown m_pcNotify null");
    return false;
  }
  SNotifyKey cKey;
  bool bKnown = m_pcNotify->GetFileRecord(&cKey, pcName);
  if (pdwId != NULL) *pdwId = !bKnown ? 0u : cKey.GetId();
  return bKnown;
}

// Whether a packet comes from the station or the game server. From anyone else
// only the packets for connecting are taken.
// FUNCTION: AOA_2_8_0 0x434DE0
// ?GetWhoSentServer@CClientComm@@UAEEPAVCSockAddr@@@Z
BYTE CClientComm::GetWhoSentServer(CSockAddr* pcFrom) {
  m_bySender = 0u;
  m_pcSender = m_pcDefaultSender;
  if (m_pcPeerAddr != NULL &&
      pcFrom->m_cAddr.sin_addr.s_addr ==
          m_pcPeerAddr->m_cAddr.sin_addr.s_addr &&
      pcFrom->GetPort() == m_pcPeerAddr->GetPort()) {
    m_bySender = 0u;
    return 0u;
  }

  CGameNet* pcNet = g_pcWorld->GetSelf()->m_pcNet;
  if (pcNet->m_cServer.m_cAddr.sin_addr.s_addr ==
          pcFrom->m_cAddr.sin_addr.s_addr &&
      pcNet->m_cServer.GetPort() == pcFrom->GetPort()) {
    if (g_pcWorld->GetSelf()->IsOnline()) {
      m_pcSender = g_pcWorld->GetSelf();
      return m_bySender;
    }
    g_pcWorld->GetSelf()->m_bOnline = true;
    g_cLog.Printf("CAOAComm::GetWhoSentServer Back from the dead");
    g_pcScene->HideServerLost();
  }

  if (pcFrom->m_cTrailer.m_byType < CONNECTION_PACKETS_END) {
    m_bySender = 0u;
    return 0u;
  }
  m_bySender = SELF_NO_ONE;
  return SELF_NO_ONE;
}

// The answer to our request to connect, from the station or from an arena.
// FUNCTION: AOA_2_8_0 0x434F00
// ?ReceiveAckConnect@CClientComm@@QAEHXZ
int CClientComm::ReceiveAckConnect() {
  if (!m_bConnecting) {
    g_cLog.Printf("CClientComm::ReceiveAckConnect ack recieved out of band");
    return 0;
  }
  g_pcWorld->GetSelf()->m_pcNet->Touch();
  SAckConnect* psMsg = (SAckConnect*)m_cPeer.m_abData;
  int iResult = psMsg->m_iResult;
  BYTE byType = psMsg->m_byType;
  BYTE byIndex = psMsg->m_byIndex;
  DWORD dwNetId = psMsg->m_dwNetId;
  m_cConnectParamA = psMsg->m_cConnectParamA;
  m_cConnectParamB = psMsg->m_cConnectParamB;
  m_byConnectParamC = psMsg->m_byConnectParamC;
  CGamePlayer* psLogin = &psMsg->m_cPlayer;
  SAFE_DELETE(m_pcStationLogin);
  m_pcStationLogin = new CGamePlayer;
  *m_pcStationLogin = *psLogin;
  g_cLoginInfo.m_cName.Set(psLogin->m_szName);
  m_iState = iResult;
  CPlayer* pcSelf = (CPlayer*)g_pcWorld->GetObject(dwNetId, true);
  m_bConnecting = false;
  if (iResult == CONNECT_OK || iResult == CONNECT_OK_ALSO) {
    m_iState = CONNECT_OK;
    pcSelf->m_pcNet->SetServer(m_cPeer);
    g_cLog.Printf("::ReceiveAckConnect [%s][%d]",
                  pcSelf->m_pcNet->GetServerHost(),
                  pcSelf->m_pcNet->GetServerPort());
    switch (byType) {
      case ACK_STATION: {
        pcSelf->m_bPlayerInfoSet = false;
        pcSelf->SetPlayerInfo(&psMsg->m_cPlayer);
        pcSelf->m_bPlayerInfoSet = true;
        g_cLog.Printf("STATUS FLAGS: 0x%08X", psMsg->m_cPlayer.m_dwFlags);
#if AOA_VERSION >= AOA_2_8_2
        if (psMsg->m_cPlayer.m_dwSquad != 0u) {
          g_cLog.Printf("Setting initial Squad [%s]",
                        psMsg->m_cPlayer.m_acSquad);
          pcSelf->SetSquadName(psMsg->m_cPlayer.m_acSquad);
        } else {
          g_cLog.Printf("No squad");
          pcSelf->SetSquadName("");
        }
#else
        if (psMsg->m_cPlayer.m_dwSquad != 0u) {
          g_cLog.Printf("I %s the leader of squad %ld",
                        (psMsg->m_cPlayer.m_dwFlags & PLAYER_SQUAD_LEADER)
                            ? "am"
                            : "am not",
                        psMsg->m_cPlayer.m_dwSquad);
          SetSquad(psMsg->m_cPlayer.m_dwSquad);
        } else
          g_cLog.Printf("No squad");
#endif
        g_cLog.Printf("::ReceiveAckConnect Got Stationserver ack");
        for (int i = 0; i < EVENT_COUNT; i++) SetNextEvent(i);
        SAFE_DELETE(m_pcPeerAddr);
        m_pcPeerAddr = new CSockAddr;
        m_pcPeerAddr->Set(m_cPeer.m_cAddr.sin_addr.s_addr, m_cPeer.GetPort());
      } break;
      case ACK_GAME_SERVER: {
        SendReportAttemptGameserverConnect(m_iGameServer, TRUE);
        g_cLog.Printf("::ReceiveAckConnect Got gameserver ack me[%d]:[0x%08X]",
                      byIndex, dwNetId);
        for (int i = 0; i < EVENT_COUNT; i++) SetNextEvent(i);
        g_pcWorld->GetParams()->GetValue("FLIGHTLOOPWATCHDOGTIMEOUT",
                                         &m_lFlightWatchdog);
        m_lFlightWatchdog += g_pcTime->Now();
        pcSelf->m_pcNet->StartUpdates(m_apdwIntervals[0]);
#if AOA_VERSION >= AOA_2_9_2
        RunOffline();
        g_cLog.m_bReady = false;
#endif
      } break;
      default:
        g_cLog.Printf("::ReceiveAckConnect unhandled default ack type [%d]",
                      byType);
        break;
    }
  } else
    g_cLog.Printf("Got result %d from connect request", iResult);
  return iResult;
}

// FUNCTION: AOA_2_8_0 0x4352A0
// ?ReceiveYouDie@CClientComm@@QAEXXZ
void CClientComm::ReceiveYouDie() {
  // The message body is one byte: the index of the own ship that gets the kill.
  g_cLog.Printf("ordered to croak; [%d] gets credit", m_cPeer.m_abData[0]);
  CPlayer* pcSelf = g_pcWorld->GetSelf();
  if (pcSelf->m_pcSceneObj == NULL) {
    g_cLog.Printf("PANIC -- CClientComm::ReceiveYouDie GetSceneObject NULL");
    return;
  }
  if (m_cPeer.m_abData[0] != 0u)
    pcSelf->SetAttacker(g_pcWorld->m_acSelf[m_cPeer.m_abData[0]].m_dwNetId);
  else
    pcSelf->SetAttacker(0u);
  CShipSystem* pcShields = pcSelf->m_pcSceneObj->Get(ceSystemShield);
  CShipSystem* pcHull = pcSelf->m_pcSceneObj->Get(ceSystemInternalHull);
  if (pcHull == NULL) {
    g_cLog.Printf("PANIC -- CClientComm::ReceiveYouDie No internal hull");
    return;
  }
  if (pcShields == NULL) {
    g_cLog.Printf("PANIC -- CClientComm::ReceiveYouDie No shields");
    return;
  }
  pcShields->m_fLevel = DEAD_LEVEL;
  pcHull->m_fLevel = DEAD_LEVEL;
}

// Another player hit us with a gun. A hit that is already in the log of hits
// taken is left out.
// FUNCTION: AOA_2_8_0 0x4353C0
// ?ReceiveWYSIWIGDamage@CClientComm@@QAEXXZ
void CClientComm::ReceiveWYSIWIGDamage() {
  SPacketWYSIWIGDamage* pMsg = (SPacketWYSIWIGDamage*)m_cPeer.m_abData;
  CPlayer* pcShooter = &g_pcWorld->m_acSelf[pMsg->m_byShooter];
  CPerceivedDamage* pcLog = g_pcWorld->m_pcHitTakenLog;
  for (DWORD i = 0u; i < pcLog->m_dwCount; i++) {
    if (pcLog->m_acGuns[i] == (char)pMsg->m_byGun &&
        g_pcWorld->FindSelfByNetId(pcLog->m_adwNetIds[i]) == pcShooter)
      return;
  }
  for (DWORD j = 0u; j < pMsg->m_byHits; j++) {
    if (g_pcSound->SetSoundByKinetics(ceSoundIMPACT1,
                                      &g_pcWorld->GetSelf()->m_sState,
                                      &pcShooter->m_sState))
      g_pcSound->Play(ceSoundIMPACT1, false, true);
    g_pcGunShotsMgr->ShakeShip(g_pcWorld->GetSelf());
    if (pcShooter->m_pcSceneObj != NULL) {
      CShipSystem* pcSys = pcShooter->m_pcSceneObj->FindById(pMsg->m_byGun);
      if (pcSys != NULL) {
        if (pcSys->IsGunSystem()) {
          CGunSystemData* pcGun = (CGunSystemData*)pcSys;
          g_pcGunShotsMgr->DoHit(pcShooter, g_pcWorld->GetSelf(),
                                 pcGun->m_usCracking, pcGun->GetDeharm());
        } else
          g_cLog.Printf(
              "WARNING CClientComm::ReceiveWYSIWIGDamage Sys not gun [%d]",
              pMsg->m_byGun);
      } else
        g_cLog.Printf("WARNING CClientComm::ReceiveWYSIWIGDamage Sys null [%d]",
                      pMsg->m_byGun);
    } else
      g_cLog.Printf("WARNING CClientComm::ReceiveWYSIWIGDamage S null");
  }
}

// the power ups by type (AoA_World.cpp)
extern const char* g_apcPowerUpDatabase[];
extern const char* g_apcPowerUpVessel[];
extern const char* g_apcPowerUpName[];

// A powerup appears in space. While the arena still loads, this also puts off
// the time at which the flight starts without the server (CheckEvents).
// FUNCTION: AOA_2_8_0 0x4355D0
// ?ReceiveSpawnPowerup@CClientComm@@QAEXXZ
void CClientComm::ReceiveSpawnPowerup() {
  SPacketSpawnPowerUp* psMsg = (SPacketSpawnPowerUp*)m_cPeer.m_abData;
  CGameShip* pcObj = g_pcWorld->AllocNewObject(
      CAOAWorld::OBJECT_POWERUP, ANY_FREE_PLACE, psMsg->m_dwNetId);
  g_cLog.Printf("element 0x%08X [%d,%d,%d]", pcObj->m_dwNetId, psMsg->m_iX,
                psMsg->m_iY, psMsg->m_iZ);
  if (psMsg->m_cType >= POWERUP_TYPES) {
    g_cLog.Printf("WARNING ::ReceiveSpawnPowerup bad type [%d]",
                  psMsg->m_cType);
    return;
  }
  g_pcWorld->GetAIScripts()->RemoveObject(pcObj);
  g_pcWorld->ChangeObjectVessel(pcObj, g_apcPowerUpVessel[psMsg->m_cType],
                                g_apcPowerUpDatabase[psMsg->m_cType]);
  pcObj->SetName(g_apcPowerUpName[psMsg->m_cType], SETNAME_TELL_VIEWS);
  pcObj->m_bPowerup = true;
  pcObj->m_cPowerUp = psMsg->m_cType;
  pcObj->m_iBlipType = BLIP_POWERUP;
  pcObj->SetDispSlot(DISPSLOT_FRIENDLY);
  pcObj->SetTerrainType(TERRAIN_POWERUP_ZONE);
  pcObj->m_dwDeathType = DEATH_NEVER;
  pcObj->m_sState.SetPos((float)psMsg->m_iX, (float)psMsg->m_iY,
                         (float)psMsg->m_iZ);
  if (!g_pcScene->m_bFlightModeActive) {
    g_pcWorld->GetParams()->GetValue("FLIGHTLOOPWATCHDOGTIMEOUT",
                                     &m_lFlightWatchdog);
    m_lFlightWatchdog += g_pcTime->Now();
    m_byLoadStep = LOADSTEP_START;
    OnLoadStep(0, LOADSTEP_START);
  }
}

#if AOA_VERSION >= AOA_2_9_2
// FUNCTION: AOA_2_9_2 0x431EA0
// ?ReceiveCollision@CClientComm@@QAEXXZ
void CClientComm::ReceiveCollision() {
#else
inline void CClientComm::ReceiveCollision() {
#endif
  // K is named in the assert below
  SPacketCollisionKtx* K = (SPacketCollisionKtx*)m_cPeer.m_abData;
  D3DVECTOR vVelocity;
  vVelocity.x = K->m_vVelocity.x;
  vVelocity.y = K->m_vVelocity.y;
  vVelocity.z = K->m_vVelocity.z;
#line LINE_IN(1780, 1785, 1999)
  AOA_ASSERT(K->uTagT == g_pcWorld->GetSelfTag());
  g_pcWorld->DeflectSelf(K->m_dwId, &vVelocity);
}

// A ship is put to sleep for a time or for good, or wakes up; the pilot is
// told.
// FUNCTION: AOA_2_8_0 0x435740
// ?ReceiveDisableObject@CClientComm@@QAEXXZ
void CClientComm::ReceiveDisableObject() {
  SPacketDisableObject* pMsg = (SPacketDisableObject*)m_cPeer.m_abData;
  if (pMsg->m_usId > DISABLE_OBJECT_MAX_ID) {
    g_cLog.Printf("WARNING ::ReceiveDisableObject Object too high [%d]",
                  pMsg->m_usId);
    return;
  }
  CGameShip* pcObj = g_pcWorld->GetShip(pMsg->m_usId);
  if (pcObj == NULL) {
    g_cLog.Printf("PANIC -- CClientComm::ReceiveDisableObject O null [%d]",
                  pMsg->m_usId);
    return;
  }
  if (!pcObj->m_bActive) {
    g_cLog.Printf("WARNING ::ReceiveDisableObject Dormant non-active [%d]",
                  pMsg->m_usId);
    return;
  }
  if (pMsg->m_lMillis < 0)
    pcObj->m_iDormant = SHIP_AWAKE;
  else
    pcObj->m_iDormant = pMsg->m_lMillis;

  CStr cText;
#if AOA_VERSION >= AOA_2_9_2
  int iDormant = pcObj->m_iDormant;
  switch (iDormant) {
    case SHIP_AWAKE:
      cText.Format("%s %s", pcObj->m_szName,
                   g_pcLocale->GetText(LTEXT_ENABLED));
      break;
    case SHIP_ASLEEP:
      cText.Format("%s %s", pcObj->m_szName,
                   g_pcLocale->GetText(LTEXT_DISABLED));
      break;
    default:
      cText.Format("%s %s %d %s", pcObj->m_szName,
                   g_pcLocale->GetText(LTEXT_DISABLED_FOR),
                   iDormant / MS_PER_SECOND,
                   g_pcLocale->GetText(LTEXT_SECONDS));
      break;
#else
  switch (pcObj->m_iDormant) {
    case SHIP_AWAKE:
      cText.Format("%s enabled", pcObj->m_szName);
      break;
    case SHIP_ASLEEP:
      cText.Format("%s disabled", pcObj->m_szName);
      break;
    default:
      cText.Format("%s disabled for %d seconds", pcObj->m_szName,
                   pcObj->m_iDormant / MS_PER_SECOND);
      break;
#endif
  }
  ShowSceneMessage(cText.m_pcStr);
}

// FUNCTION: AOA_2_8_0 0x4358F0
// ?ReceiveObjectToTeam@CClientComm@@QAEXXZ
void CClientComm::ReceiveObjectToTeam() {
  g_pcWorld->ObjectToTeam((SPacketObjectToTeam*)m_cPeer.m_abData);
  if (g_pcWorld->GetSelf()->GetNetId() ==
      ((SPacketObjectToTeam*)m_cPeer.m_abData)->m_dwObjectId) {
    g_pcWorld->GetSelf()->GetTeam()->m_pcOwner = g_pcWorld->FindSelfByNetId(
        ((SPacketObjectToTeam*)m_cPeer.m_abData)->m_dwOwner);
    CStr cText;
#if AOA_VERSION >= AOA_2_9_2
    cText.Format("%s %s ", g_pcLocale->GetText(LTEXT_JOINED_TEAM),
                 g_pcWorld->GetSelf()->GetTeam()->m_szName);
    cText.AppendFormat(" %s %s", g_pcLocale->GetText(LTEXT_WINGLEADER),
                       g_pcWorld->GetSelf()->GetTeam()->m_pcOwner->m_szName);
#else
    cText.Format("You have joined team %s ",
                 g_pcWorld->GetSelf()->GetTeam()->m_szName);
    cText.AppendFormat(" Wingleader: %s",
                       g_pcWorld->GetSelf()->GetTeam()->m_pcOwner->m_szName);
#endif
    ShowSceneMessage(cText.Str());
  }
}

// FUNCTION: AOA_2_8_0 0x435A40
// ?ReceiveEmitSound@CClientComm@@QAEXXZ
void CClientComm::ReceiveEmitSound() {
  SPacketEmitSound* pMsg = (SPacketEmitSound*)m_cPeer.m_abData;
  CGameShip* pcObj = g_pcWorld->FindShipByNetId(pMsg->m_dwNetId);
  if (pcObj == g_pcWorld->GetSelf()) return;
  if (pcObj == NULL)
    pcObj = g_pcWorld->GetSelf();
  else if (!pcObj->m_bActive) {
    g_cLog.Printf(
        "WARNING CClientCommReceiveEmitSound trying to emit from non-active "
        "[0x%08X][%s]",
        pMsg->m_dwNetId, pcObj->m_szName);
    return;
  }
  if (pMsg->m_usSound > EMIT_SOUND_MAX) {
    g_cLog.Printf(
        "WARNING CClientCommReceiveEmitSound trying to play invalid sound [%d]",
        pMsg->m_usSound);
    return;
  }
  if (g_pcSound->SetSoundByKinetics(
          ceSoundGUN2, &g_pcWorld->GetSelf()->m_sState, &pcObj->m_sState))
    g_pcSound->Play(pMsg->m_usSound, false, true);
}

// FUNCTION: AOA_2_8_0 0x435C10
// ?ReceiveNameList@CClientComm@@QAEXXZ
void CClientComm::ReceiveNameList() {
  char** ppcNames = new char*[NAME_LIST_MAX];
  for (int i = 0; i < NAME_LIST_MAX; i++) ppcNames[i] = new char[NAME_LIST_LEN];
  SPacketPreMappedResourceFiles* pMsg =
      (SPacketPreMappedResourceFiles*)m_cPeer.m_abData;
  for (i = 0; i < pMsg->m_byCount; i++)
    strcpy(ppcNames[i], pMsg->m_aacNames[i]);
  m_pcPackResources->SetNames(ppcNames, pMsg->m_byCount);
  for (i = 0; i < NAME_LIST_MAX; i++) delete ppcNames[i];
  delete ppcNames;
}

// Puts a target into one of the target windows, and says whose target it is if
// the message names a player.
// FUNCTION: AOA_2_8_0 0x435CE0
// ?ReceiveTargetWindow@CClientComm@@QAEXXZ
void CClientComm::ReceiveTargetWindow() {
  SPacketSetTarget* pMsg = (SPacketSetTarget*)m_cPeer.m_abData;
  if (pMsg->m_cWindow != TARGETWINDOW_KEEP)
    g_pcWorld->m_pcTargets->m_cWindow = pMsg->m_cWindow;
  char cWindow = g_pcWorld->m_pcTargets->m_cWindow + pMsg->m_cStep;
  if (cWindow < 0)
    cWindow = g_pcWorld->m_pcTargets->m_ucEntries - 1u;
  else if (cWindow >= (char)g_pcWorld->m_pcTargets->m_ucEntries)
    cWindow = 0;
  if (pMsg->m_cStep != 0) g_pcWorld->m_pcTargets->StepWindow(pMsg->m_cStep > 0);
  g_pcWorld->m_pcTargets->SetWindowTarget(cWindow, pMsg->m_dwTargetId);
  CPlayer* pcOwner = g_pcWorld->FindSelfByNetId(pMsg->m_dwOwnerId);
  if (pcOwner != NULL) {
    char acText[LINE_LEN];
    sprintf(acText, "%s's target now in window %d", pcOwner->m_szName,
            cWindow + 1);
    ShowSceneMessage(acText);
  }
  if (pMsg->m_cDisposition != DISPOSITION_KEEP) {
    CGameShip* pcShip = g_pcWorld->FindShipByNetId(pMsg->m_dwTargetId);
    if (pcShip != NULL) pcShip->SetDisposition(pMsg->m_cDisposition);
  }
}

// The arenas for the list in the station. Those that are not in the message are
// gone.
// FUNCTION: AOA_2_8_0 0x435F30
// ?ReceiveGameserverList@CClientComm@@QAEXPAUSGameServer@@I@Z
void CClientComm::ReceiveGameserverList(SGameServer* psEntries,
                                        unsigned int uCount) {
  if (psEntries == NULL) {
    g_cLog.Printf("CClientComm::ReceiveGameserverList null psEntries");
    return;
  }
  SAFE_DELETE(m_psGameServers);
  m_dwGameServerCount = uCount;
  if (uCount == 0u) return;

  int iMax = 0;
  unsigned int i;
  for (i = 0u; i < uCount; i++) {
    if (psEntries[i].m_byIndex > iMax) iMax = psEntries[i].m_byIndex;
  }
  m_pcNotify->FlagArenas();
  m_psGameServers = new SGameServer[iMax + 1];
  SArenaInfo sInfo;
  for (i = 0u; i < uCount; i++) {
    m_psGameServers[psEntries[i].m_byIndex] = psEntries[i];
    sInfo.m_dwId = psEntries[i].m_byIndex;
    sInfo.m_cName = psEntries[i].m_acName;
    sInfo.m_cHost = psEntries[i].m_acHost;
    sInfo.m_usPort = psEntries[i].m_usPort;
    sInfo.m_cBackground = psEntries[i].m_acBackground;
    sInfo.m_cTerrain = psEntries[i].m_acTerrain;
    sInfo.m_iPlayers = psEntries[i].m_dwPlayers;
    sInfo.m_iMinLevel = psEntries[i].m_iMinLevel;
    if (sInfo.m_iMinLevel < HIDDEN_SERVER_LEVEL)
      m_pcNotify->SetGameServerInfo(&sInfo);
  }
  m_pcNotify->PurgeFlaggedArenas();
}

// STreaty's implicit dtor (two CStr dtors), emitted here for the treaty lists
// FUNCTION: AOA_2_8_0 0x436320
// ??1STreaty@@QAE@XZ

// FUNCTION: AOA_2_8_0 0x4361F0
// ?ReceiveTreatiesTo@CClientComm@@QAEXPAUSTreatyRec@@I@Z
void CClientComm::ReceiveTreatiesTo(STreatyRec* pacRecs, unsigned int uCount) {
  CVarArray<STreaty> cList;
  STreaty cTreaty;
  for (unsigned int i = 0u; i < uCount; i++) {
    cTreaty.m_cOwnSquad = pacRecs[i].m_acOwnSquad;
    cTreaty.m_cOtherSquad = pacRecs[i].m_acOtherSquad;
    cTreaty.m_iKind = pacRecs[i].m_cKind;
    cList.Add(cTreaty);
  }
  g_pcWorld->GetSquadMgr()->SetTreatiesTo(&cList);
}

// FUNCTION: AOA_2_8_0 0x436380
// ?ReceiveTreatiesFrom@CClientComm@@QAEXPAUSTreatyRec@@I@Z
void CClientComm::ReceiveTreatiesFrom(STreatyRec* pacRecs,
                                      unsigned int uCount) {
  CVarArray<STreaty> cList;
  STreaty cTreaty;
  for (unsigned int i = 0u; i < uCount; i++) {
    cTreaty.m_cOwnSquad = pacRecs[i].m_acOwnSquad;
    cTreaty.m_cOtherSquad = pacRecs[i].m_acOtherSquad;
    cTreaty.m_iKind = pacRecs[i].m_cKind;
    cList.Add(cTreaty);
  }
  g_pcWorld->GetSquadMgr()->SetTreatiesFrom(&cList);
}

// FUNCTION: AOA_2_8_0 0x4364B0
// ?ReceiveTreatiesWith@CClientComm@@QAEXPAUSTreatyRec@@I@Z
void CClientComm::ReceiveTreatiesWith(STreatyRec* pacRecs,
                                      unsigned int uCount) {
  CVarArray<STreaty> cList;
  STreaty cTreaty;
  for (unsigned int i = 0u; i < uCount; i++) {
    cTreaty.m_cOwnSquad = pacRecs[i].m_acOwnSquad;
    cTreaty.m_cOtherSquad = pacRecs[i].m_acOtherSquad;
    cTreaty.m_iKind = pacRecs[i].m_cKind;
    cList.Add(cTreaty);
  }
  g_pcWorld->GetSquadMgr()->SetTreatiesWith(&cList);
}

// Puts the squad's number in the place of its name.
static inline void SetSquadName(CPlayer* pcSelf, unsigned int uSquadId) {
  pcSelf->m_cSquadName = CStr(uSquadId);
}
// Who is online now. Players who are not in the message are taken off the list.
// FUNCTION: AOA_2_8_0 0x4365E0
// ?ReceiveOnlineGameInfo@CClientComm@@QAEXPAUSOnlinePlayer@@I@Z
void CClientComm::ReceiveOnlineGameInfo(SOnlinePlayer* psPlayers,
                                        unsigned int uCount) {
  m_pcNotify->FlagRecords();
  if (psPlayers != NULL && uCount != 0u) {
    for (unsigned int i = 0u; i < uCount; i++) {
      CPlayer* pcSelf = g_pcWorld->FindSelfById(psPlayers[i].m_dwId);
      if (pcSelf != NULL) SetSquadName(pcSelf, psPlayers[i].m_acSquad[0]);
      if (m_pcNotify->UnflagRecord(psPlayers[i].m_dwId)) {
        if (m_pcNotify->Find(psPlayers[i].m_dwId) == NULL) {
          g_cLog.Printf(
              "PANIC -- CClientComm::ReceiveOnlineGameInfo Record [%d] "
              "unmarked but return was null",
              psPlayers[i].m_dwId);
          continue;
        }
      } else {
        SNotifyKey cKey;
        if (!m_pcNotify->GetFileRecord(&cKey, psPlayers[i].m_dwId)) {
          cKey.m_cName = psPlayers[i].m_acName;
          cKey.SetId(psPlayers[i].m_dwId);
          cKey.SetRank(psPlayers[i].m_byRank);
        }
        m_pcNotify->AddNotificationEntry(&cKey);
      }
#if AOA_VERSION >= AOA_2_8_2
      m_pcNotify->SetPlayerState(psPlayers[i].m_dwId, psPlayers[i].m_acSquad,
#else
      m_pcNotify->SetPlayerState(psPlayers[i].m_dwId, psPlayers[i].m_iSquad,
#endif
                                 psPlayers[i].m_usMinutesOnline,
                                 psPlayers[i].m_byArena, psPlayers[i].m_byRank);
    }
  }
  m_pcNotify->PurgeFlagged();
}

#if AOA_VERSION >= AOA_2_8_2
// Expanded in TCPRead; the texts of the last one stand here in 2.8.2.
void CClientComm::ReceiveTCPSquadList(SSquadListRecord* psSquads,
                                      unsigned int uCount) {
  g_pcWorld->GetSquadMgr()->DoSquadListArrival(uCount, psSquads);
}

void CClientComm::ReceiveTCPSquadMessages(SSquadMessageRecord* psMessages,
                                          unsigned int uCount) {
  g_pcWorld->GetSquadMgr()->DoSquadMessagesArrival(uCount, psMessages);
}

void CClientComm::ReceiveTCPSquadRoster(SSquadRosterHeader* psSquad,
                                        SSquadRosterRecord* psMembers,
                                        unsigned int uCount) {
  if (psSquad != NULL && psMembers != NULL) {
#if AOA_VERSION < AOA_2_9_2
    g_cLog.Printf("CClientComm::ReceiveTCPSquadRoster Got Roster- %s [%d] [%d]",
                  psSquad->m_acName, psSquad->m_dwId, psSquad->m_dwLeader);
    for (unsigned int i = 0u; i < uCount; i++)
      g_cLog.Printf("%s [%d] [%d]", psMembers[i].m_acName, psMembers[i].m_dwId,
                    psMembers[i].m_cRank);
#endif
    g_pcWorld->GetSquadMgr()->DoSquadRosterArrival(psSquad, psMembers, uCount);
  }
}
#endif

// Compares the files of the game with the list of the server and starts to load
// those that differ, as a patch where there is one for the old file. The
// patches are noted in ~flist with both checksums.
// FUNCTION: AOA_2_8_0 0x436790
// ?ReceiveTCPUpdateMatrix@CClientComm@@QAEXPBDPAUSDownload@@I@Z
void CClientComm::ReceiveTCPUpdateMatrix(const char* pcHost, SDownload* psFiles,
                                         unsigned int uCount) {
  m_dwDownloadTotal = 0u;
  m_dwDownloadDone = 0u;
  m_dwDownloadCount = 0u;
  m_dwVerifyTotal = uCount;
  m_iRecvFileState = ceRecvFileStateVerifying;
  RefreshUpdateWnd();
  strcpy(m_acDownloadHost, pcHost);
  m_cDownloads.Empty();
  m_iDownload = 0;
  FILE* pFile = fopen("~flist", "w");
  if (pFile == NULL) {
    g_cLog.Printf("PANIC- could not open temporary list file");
    return;
  }
  for (m_dwVerifyDone = 0u; m_dwVerifyDone < uCount; m_dwVerifyDone++) {
    RefreshUpdateWnd();
    SDownload sFile = psFiles[m_dwVerifyDone];
    char acNew[NAME_LEN];
    DWORD dwSize;
    WORD wOldCrc;
    if (NeedsDownload(sFile.m_acFile, sFile.m_acName, sFile.m_dwCrc, &dwSize,
                      &wOldCrc)) {
#if AOA_VERSION >= AOA_2_8_2
      if (!strcmp(sFile.m_acFile, "music.mp3")) {
        g_cLog.Printf("Musicfile out of date, unlinking");
        _unlink("music.wav");
      }
#endif
      unsigned int i;
      for (i = 0u; i < DOWNLOAD_PATCHES; i++) {
        if (wOldCrc != 0u && wOldCrc == sFile.m_adwOldCrc[i]) {
          sprintf(acNew, "_%04X_%s", wOldCrc, sFile.m_acFile);
          strcpy(sFile.m_acFile, acNew);
          sFile.m_dwSize = sFile.m_adwPatchSize[i];
          strcpy(sFile.m_acFile, acNew);
          break;
        }
      }
      m_cDownloads.Add(sFile);
      if (i != DOWNLOAD_PATCHES)
        fprintf(pFile, "%s %x %x\n", sFile.m_acFile, (WORD)sFile.m_dwCrc,
                sFile.m_adwPatchCrc[i]);
      m_dwDownloadTotal += sFile.m_dwSize;
      m_dwDownloadCount++;
    }
  }
  fclose(pFile);
  if (m_cDownloads.GetCount() == 0u) {
    m_iRecvFileState = ceRecvFileStateDone;
    return;
  }
  m_iDownload = m_cDownloads.GetCount() - 1u;
  DownloadNextFile();
}

// SYNTHETIC: AOA_2_8_0 0x435380
// ??_GSServerEntry@@QAEPAXI@Z

// The base's inline virtuals; the kept copies come from this obj's vtable
// (emitted by the constructor above).
// FUNCTION: AOA_2_8_0 0x435280
// ?UnusedQuery@CAOAComm@@UAEHHH@Z
// FUNCTION: AOA_2_8_0 0x435290
// ?IsBanned@CAOAComm@@UAE_NK@Z

#if AOA_VERSION >= AOA_2_9_2
// FUNCTION: AOA_2_9_2 0x4331F0
// ?SetCharacter@CClientComm@@QAEXPAUSCharacter@@@Z
void CClientComm::SetCharacter(SCharacter* psCharacter) {
  g_pcWorld->SetCharacter(psCharacter, g_pcWorld->GetSelf());
}
// FUNCTION: AOA_2_9_2 0x433210
// ?GetCharacter@CClientComm@@QAEPAUSCharacter@@XZ
SCharacter* CClientComm::GetCharacter() {
  return g_pcWorld->GetSelf()->GetCharacter(false);
}
#endif

// FUNCTION: AOA_2_8_0 0x436A60
// ?ReceiveMOTDPreview@CClientComm@@QAEXXZ
void CClientComm::ReceiveMOTDPreview() {
  SPacketMOTDPreview* psMsg = (SPacketMOTDPreview*)m_cPeer.m_abData;
  m_pcMsgQueue->m_dwTotal = psMsg->m_dwCount;
}
// FUNCTION: AOA_2_8_0 0x436A70
// ?ReceiveMOTD@CClientComm@@QAEXXZ
void CClientComm::ReceiveMOTD() {
  CStr cText(((SPacketMOTD*)m_cPeer.m_abData)->m_acText);
  m_pcMsgQueue->SetMessageHasArrived(cText);
}

// FUNCTION: AOA_2_8_0 0x436B00
// ?ReceiveEnterPrivMode@CClientComm@@QAEXXZ
void CClientComm::ReceiveEnterPrivMode() {
  ((SEnterPrivMode*)m_cPeer.m_abData)->m_acPassword[OBJECT_NAME_LEN] = '\0';
  g_pcWorld->ProcessEnterPrivMode((SEnterPrivMode*)m_cPeer.m_abData);
}

// FUNCTION: AOA_2_8_0 0x436B20
// ?ReceiveRunUpdate@CClientComm@@QAEXXZ
void CClientComm::ReceiveRunUpdate() {
  SPacketRestart* psMsg = (SPacketRestart*)m_cPeer.m_abData;
  _unlink(NOTIFY_STATE_FILE);
  _unlink(EXE_CHECK_FILE);
  g_pcScene->RunUpdate(psMsg->m_acExe, psMsg->m_acPackedExe, psMsg->m_acNewExe);
}

// FUNCTION: AOA_2_8_0 0x436B60
// ?ReceiveDirectMessage@CClientComm@@QAEXXZ
void CClientComm::ReceiveDirectMessage() {
  SDirectMessage* psMsg = (SDirectMessage*)m_cPeer.m_abData;
  psMsg->m_acText[sizeof(psMsg->m_acText) - 1u] = '\0';
  CTargetFilter cFilter;
  cFilter.SetAll(true);
  g_pcScene->MessageFrom(psMsg->m_dwFrom, &cFilter, psMsg->m_acText);
}

// FUNCTION: AOA_2_8_2 0x433B70
// FUNCTION: AOA_2_9_2 0x42ECB0
// ??1CMutex@@QAE@XZ
// FUNCTION: AOA_2_9_2 0x433490
// ?SetSquadName@CGameShip@@QAEXPBD@Z
// FUNCTION: AOA_2_8_2 0x438C20
// ?SetSquadName@CGameShip@@QAEXPBD@Z

// FUNCTION: AOA_2_8_0 0x436C40
// ?ReceiveSquadList@CClientComm@@QAEXXZ
void CClientComm::ReceiveSquadList() {
  SSquadList* pMsg = (SSquadList*)m_cPeer.m_abData;
  CPlayer* pcSelf = g_pcWorld->FindSelfById(pMsg->m_dwPlayerId);
  if (pcSelf != NULL) {
#if AOA_VERSION >= AOA_2_8_2
    pcSelf->SetSquadName(pMsg->m_acSquad);
    pcSelf->m_pcPlayer->m_dwSquad = pMsg->m_dwSquad;
    if (pMsg->m_bLeader)
      pcSelf->m_pcPlayer->m_dwFlags |= PLAYER_SQUAD_LEADER;
    else
      pcSelf->m_pcPlayer->m_dwFlags &= ~PLAYER_SQUAD_LEADER;
#else
    pcSelf->SetSquadList(pMsg->m_adwSquads, pMsg->m_iCount);
    if (pcSelf == &g_pcWorld->m_acSelf[0])
      g_pcWorld->GetSquadMgr()->OnOwnSquadList();
#endif
  } else {
    g_cLog.Printf(
        "WARNING CClientComm::ReceiveSquadList non-existant player [0x%08x]",
        pMsg->m_dwPlayerId);
  }
}

// FUNCTION: AOA_2_8_0 0x436CB0
// ?ReceiveSquadMOTD@CClientComm@@QAEXXZ
void CClientComm::ReceiveSquadMOTD() {
  SSquadMessage* pMsg = (SSquadMessage*)m_cPeer.m_abData;
  g_pcWorld->GetSquadMgr()->AddMessage(pMsg);
#if AOA_VERSION >= AOA_2_8_2
  SendRequestTCPData(NULL, NULL, JOB_OWN_SQUADS, NULL);
  SendGetSquadRoster(g_pcWorld->m_acSelf[0].m_pcPlayer->m_acSquad);
#endif
  if (pMsg->m_bShowNow) {
    m_bSquadNoticeShown = true;
    g_cAOAStationDlg.StationMessageBox(pMsg->m_acText);
  }
  if (pMsg->m_bNotify && !m_bSquadNoticeShown) {
    m_bSquadNoticeShown = true;
    g_cAOAStationDlg.StationMessageBox(
        "New squad messages, please select \"Squads\" to view them");
  }
}

// FUNCTION: AOA_2_8_0 0x436D20
// ?ReceiveSquadMgrActive@CClientComm@@QAEXXZ
void CClientComm::ReceiveSquadMgrActive() {
  g_cAOAStationDlg.SetSquadMgrActive(m_cPeer.m_abData[0] != 0u);
}

// FUNCTION: AOA_2_8_0 0x436D40
// ?ReceiveSetKinetics@CClientComm@@QAEXXZ
void CClientComm::ReceiveSetKinetics() {
  BYTE* pbMsg = m_cPeer.m_abData;
  g_pcWorld->m_pcTerrainObjects->SetKineticsByPacket(pbMsg);
}

// FUNCTION: AOA_2_8_0 0x436D60
// ?ReceiveChangePassword@CClientComm@@QAEXXZ
void CClientComm::ReceiveChangePassword() {
  SChangePasswordMsg* pMsg = (SChangePasswordMsg*)m_cPeer.m_abData;
  m_bPasswordChanged = pMsg->m_bOk != 0;
  if (pMsg->m_bOk) {
    g_cLoginInfo.m_cPassword.Set(pMsg->m_acNew);
    g_pcScene->SaveLoginInfo();
  }
  for (unsigned int i = 0u; i < m_cChatListeners.m_uCount; i++)
    m_cChatListeners.m_pacList[i]->OnPasswordChanged();
}

// FUNCTION: AOA_2_8_0 0x436DD0
// ?ReceiveSetMentorMode@CClientComm@@QAEXXZ
void CClientComm::ReceiveSetMentorMode() {
  SMentorMode* pMsg = (SMentorMode*)m_cPeer.m_abData;
  CGameShip* pcShip = g_pcWorld->FindShipByNetId(pMsg->m_dwNetId);
  if (pcShip != &g_pcWorld->m_acSelf[0]) pcShip->SetEnabled(pMsg->m_bOn != 0);
}

// FUNCTION: AOA_2_8_0 0x436F10
// ?ReceivePlayerInfo@CClientComm@@QAEXXZ
void CClientComm::ReceivePlayerInfo() {
  CGamePlayer* pLogin = &((SSwitchToAlias*)m_cPeer.m_abData)->m_cPlayer;
  g_pcWorld->m_acSelf[0].m_bPlayerInfoSet = false;
  g_pcWorld->m_acSelf[0].SetPlayerInfo(pLogin);
  g_pcWorld->m_acSelf[0].m_bPlayerInfoSet = true;
  strcpy(g_pcWorld->m_pcPrefs->m_acLastLogin, pLogin->m_szName);
  g_pcWorld->FreeResources();
  SAFE_DELETE(m_pcStationLogin);
  m_pcStationLogin = new CGamePlayer;
  *m_pcStationLogin = *pLogin;
  g_cLoginInfo.m_cName.Set(pLogin->m_szName);
}

// FUNCTION: AOA_2_8_0 0x436FD0
// ?ReceiveRestart@CClientComm@@QAEXXZ
void CClientComm::ReceiveRestart() {
  strcpy(m_acRestartText, (char*)m_cPeer.m_abData);
  SendImQuitting(0u, QUIT_RESTART);
  g_pcScene->Quit();
  m_bResumeFlight = true;
}

// FUNCTION: AOA_2_8_0 0x437020
// ?ReceivePrivateChat@CClientComm@@UAEXXZ
void CClientComm::ReceivePrivateChat() {
  CTargetFilter cFilter;
  cFilter.SetStation(true);
  cFilter.m_cStationFrom = m_acChatFrom;
  g_pcScene->MessageFrom(0, &cFilter, m_acChatText);
}

// Keeps the download of the station's files going. Its texts lie in front of
// those of CheckEvents: in 2.8 it had a copy of its own, which the linker
// dropped.
#if AOA_VERSION >= AOA_2_9_2
inline
#endif
    void CClientComm::HousekeepResourceSync() {
  if (m_iRecvFileState == ceRecvFileStateDone) return;
  if (m_uDownloadErrors > MAX_DOWNLOAD_ERRORS) {
    g_cLog.Printf("PANIC ::HousekeepResourceSync() RETRY COUNT EXCEEDED");
    m_uDownloadErrors = 0u;
  }
  if (m_bNotifyAutoLogin) m_iRecvFileState = ceRecvFileStateDone;
  switch (m_iRecvFileState) {
    case ceRecvFileStateRequesting:
      g_cLog.Printf("::HousekeepResourceSync ceRecvFileStateRequesting");
      SendRequestTCPData(NULL, NULL, JOB_DOWNLOADS, NULL);
      m_iRecvFileState = ceRecvFileStateRequested;
      break;
    case ceRecvFileStateRequested:
    case ceRecvFileStateReceiving:
    case ceRecvFileStateDone:
      break;
    default:
      g_cLog.Printf(
          "WARNING ::HousekeepResourceSync default case reached on [%d]",
          m_iRecvFileState);
      break;
  }
}

#if AOA_VERSION >= AOA_2_9_2
// GUESS: not in the exe, the linker dropped it. Known from: the texts
// of HousekeepResourceSync stand in front of CheckEvents's. Made up: the rest.
void SyncResources(CClientComm* pcComm) { pcComm->HousekeepResourceSync(); }
#endif

// Handles the packets that have come in and does everything that is due at
// fixed times. While a connection is being made it only repeats the request.
// FUNCTION: AOA_2_8_0 0x437110
// ?CheckEvents@CClientComm@@UAEXXZ
void CClientComm::CheckEvents() {
  unsigned short j;
  DWORD dwNow = g_pcTime->Now();
  HousekeepResourceSync();
  CAOAComm::CheckEvents();
  if (m_bConnecting) {
    CSockAddr* pAddr = &g_pcWorld->GetSelf()->GetPeer()->m_cServer;
    m_iState = SendConnectRequest(m_pcStationLogin, pAddr, m_cWithAccount);
    return;
  }
  // the server did not send the start of the flight in time: start without it
  if (!g_pcScene->m_bFlightModeActive && !m_bToStation &&
      g_pcTime->GetNow() > (DWORD)m_lFlightWatchdog) {
#if AOA_VERSION >= AOA_2_9_2
    g_cLog.Printf("Artificial flight loop entry");
#endif
    ReceiveEnterFlightLoop();
  }
  // everything that happens at fixed times
  for (int i = 0; i < EVENT_COUNT; i++) {
    if (m_adwNextEvent[i] >= dwNow) continue;
    SetNextEvent(i);
    switch (i) {
      case EVENT_CHECK_WATCHDOGS:
        if (g_pcWorld->GetSelf()->IsOnline() &&
            g_pcScene->m_bFlightModeActive) {
          int iSilent = g_pcTime->GetNow() -
                        g_pcWorld->GetSelf()->GetPeer()->m_dwLastHeard;
          if (iSilent > 0 && iSilent > m_lGrace) {
            g_pcWorld->GetSelf()->m_bOnline = false;
            g_pcScene->ShowServerLost();
          }
        }
        break;
      case EVENT_RETRY_MESSAGES:
        RetryMessages();
        break;
      case EVENT_UPDATE_POSITIONS:
        if (g_pcWorld->GetSelf()->IsOnline() && g_pcScene->m_bFlightModeActive)
          SendPositionUpdate();
        break;
      case EVENT_ZERO_OUT_OF_RANGE:
        ZeroOutOfRange();
        break;
      case EVENT_CLEAR_INCOMING_DAMAGE:
        // also the boxes of systems get back their normal color
        if (g_pcWorld->m_pcHitTakenLog != NULL)
          g_pcWorld->m_pcHitTakenLog->Clear();
        for (j = 0u; j < g_pcWorld->GetShipCount(); j++) {
          CSceneObj* pcSystems = g_pcWorld->GetShip(j)->GetSceneObj();
          if (pcSystems != NULL) {
            for (CShipSystem* pcSystem = pcSystems->GetAt(0); pcSystem != NULL;
                 pcSystem = pcSystems->GetNext()) {
              CGfxItemBase* pcItem = (CGfxItemBase*)GetGfxLink(pcSystem);
              if (pcItem != NULL &&
                  pcItem->m_eType == CGfxItemBase::ceTypeDummy) {
                CDxBox* pcBox =
                    (CDxBox*)pcItem->GetLinkByData(CGfxItemBase::ceLinkDxMesh);
                if (pcBox != NULL) pcBox->SetColor(ITEM_BOX_COLOR);
              }
            }
          }
        }
        break;
      case EVENT_COMPUTE_EW:
        g_pcWorld->GetSelf()->ComputeEW();
        break;
      case EVENT_CHECK_MISSILE_LOCKS:
        m_alEventPeriod[EVENT_CHECK_MISSILE_LOCKS] =
            g_pcWorld->PlayLockWarning();
        break;
      case EVENT_REFRESH_WORLD_INTERNALS:
        if (!g_pcWorld->m_bArenaListSet && g_pcScene->m_bFlightModeActive)
          SendRequestTCPData(NULL, NULL, JOB_ARENAS, NULL);
        break;
      case EVENT_SEND_SCORE_INFO:
        SendPlayerInfo(0u, 0u, g_pcWorld->GetSelf()->GetPlayer());
        ClearEvent(i);
        break;
      case EVENT_REQUEST_NOTIFY_LIST:
        if (!g_pcScene->m_bFlightModeActive &&
            m_iRecvFileState == ceRecvFileStateDone)
          SendRequestTCPData(NULL, NULL, JOB_ONLINE, NULL);
        break;
      case EVENT_CHECK_BOUNTY_DIST:
        g_pcWorld->CheckSelfNear();
        break;
      case EVENT_RESET_COMM_STATS:
        if (g_pcWorld->GetSelf()->GetPeer() != NULL)
          g_pcWorld->GetSelf()->GetPeer()->m_cServer.NewSample(
              g_pcTime->GetNow());
        if (m_bResumeFlight) {
          FILE* pFile = fopen(NOTIFY_STATE_FILE, "w");
          if (pFile != NULL && m_pcPeerAddr != NULL) {
            fprintf(pFile, "%d %d %f %f %f %d",
                    m_pcPeerAddr->m_cAddr.sin_addr.s_addr, g_pcTime->GetNow(),
                    g_pcWorld->GetSelf()->GetState()->m_vPos.x,
                    g_pcWorld->GetSelf()->GetState()->m_vPos.y,
                    g_pcWorld->GetSelf()->GetState()->m_vPos.z,
                    m_iNotifyNumber);
            fclose(pFile);
          }
        }
        break;
      case EVENT_PROPAGATE_DELAYED_FIRE:
        if (g_pcWorld->GetSelf()->GetSceneObj() != NULL) {
          for (CPtrDNode<CShipSystem>* pcNode = g_pcWorld->GetSelf()
                                                    ->GetSceneObj()
                                                    ->m_cSystems.GetFirstNode();
               pcNode != NULL; pcNode = pcNode->GetNext()) {
            if (pcNode->GetItem()->IsGunSystem()) {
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
        if (!g_pcScene->m_bFlightModeActive &&
            m_iRecvFileState == ceRecvFileStateDone)
          SendRequestTCPData(NULL, NULL, JOB_GAME_SERVERS, NULL);
        break;
      default:
        g_cLog.Printf("CClientComm::CheckEvents Unknown event type [%d]", i);
        break;
    }
  }
}

// A missile exploded, at a target or, without one, on its own.
// FUNCTION: AOA_2_8_0 0x437700
// ?ReceiveMissileImpact@CClientComm@@QAEXXZ
void CClientComm::ReceiveMissileImpact() {
  SPacketImpactMissile* psMsg = (SPacketImpactMissile*)m_cPeer.m_abData;
  CGameShip* pcMissile = g_pcWorld->FindShipByNetId(psMsg->m_dwMissile);
  if (pcMissile == NULL) {
    g_cLog.Printf("WARNING ::ReceiveMissileImpact tag[0x%08X] not found",
                  psMsg->m_dwMissile);
    return;
  }
  if (!pcMissile->m_bActive) return;
  if (psMsg->m_dwTarget == 0u) {
    pcMissile->m_bDead = true;
    return;
  }
  if (psMsg->m_dwTarget == g_pcWorld->GetSelf()->m_dwNetId) {
    pcMissile->DoMissileImpact(g_pcWorld->GetSelf());
    return;
  }
  CGameShip* pcTarget = g_pcWorld->FindShipByNetId(psMsg->m_dwTarget);
  if (pcTarget == NULL) {
    g_cLog.Printf(
        "WARNING ::ReceiveMissileImpact bad missile impact tag [0x%08X]",
        psMsg->m_dwTarget);
    return;
  }
  pcMissile->DoMissileImpact(pcTarget);
}

// The system damage that came with a position update.
// The static init (ctor inlined + atexit) and its atexit destructor.
// SYNTHETIC: AOA_2_8_0 0x4379B0
// $E
// SYNTHETIC: AOA_2_8_0 0x4379F0
// $E
// GLOBAL: AOA_2_8_0 0x5E2E98
static SSystemDamageList s_cSystemDamage;
// GLOBAL: AOA_2_8_0 0x5E2EAC
bool g_bUpdateAborted = false;

// One position update; a packet can hold several (this header, then the data
// that CSystemPacker makes).
#define POSITION_SELF 0x8000u  // of another player's ship
#define POSITION_TIME 0x7FFFu
// in m_dwFlags, whose bits are the PACK_* of SystemPacker.cpp
#define POSITION_HAS_PLACE 0x40u      // PACK_POSITION
#define POSITION_HAS_AXES 0x7E00000u  // PACK_DIR and PACK_RIGHT in all forms
#define POSITION_HAS_VELOCITY 7u      // PACK_VELOCITY in all forms
#define POSITION_MAX_PLAYER 50u       // the highest m_wId of a player
#define POSITION_MAX_OBJECT 1000u
struct SPosUpdateHeader {
  WORD m_wTime;      // +0x0 trip time, POSITION_SELF
  WORD m_wId;        // +0x2
  DWORD m_dwFlags;   // +0x4 what the data holds
  BYTE m_abData[1];  // +0x8
};

// Unpacks the positions of ships that a packet holds, one after the other, and
// passes on what comes with them: damage, scores, ECM, shields. A ship that is
// not known yet is asked for.
// FUNCTION: AOA_2_8_0 0x437A00
// ?ReceivePositionUpdate@CClientComm@@QAEXXZ
void CClientComm::ReceivePositionUpdate() {
  SPosUpdateHeader* psMsg = (SPosUpdateHeader*)m_cPeer.m_abData;
  unsigned int uDone = 0u;
  m_bResumeFlight = true;
  do {
    CGameShip* pcShip;
    CPlayer* pcPlayer;
    bool bSelf;
    // a player or another object?
    if (psMsg->m_wTime & POSITION_SELF) {
#if AOA_VERSION >= AOA_2_9_2
      if (psMsg->m_wId > POSITION_MAX_PLAYER) {
        g_cLog.Printf(
            "WARNING CClientComm::ReceivePositionUpdate player out of range "
            "[%d]",
            psMsg->m_wId);
        return;
      }
#endif
      pcShip = &g_pcWorld->m_acSelf[psMsg->m_wId];
      pcPlayer = (CPlayer*)pcShip;
      if ((BYTE)psMsg->m_wId == 0u ||
          (BYTE)psMsg->m_wId == (BYTE)g_pcWorld->GetSelfTag())
        g_cLog.Printf(
            "PANIC ::ReceivePositionUpdate receive pos update for myself");
      bSelf = true;
    } else {
#if AOA_VERSION >= AOA_2_9_2
      if (psMsg->m_wId > POSITION_MAX_OBJECT) {
        g_cLog.Printf(
            "WARNING CClientComm::ReceivePositionUpdate object out of range "
            "[%d]",
            psMsg->m_wId);
        return;
      }
#endif
      pcShip = g_pcWorld->GetShip(psMsg->m_wId);
      pcPlayer = NULL;
      bSelf = false;
    }
#if AOA_VERSION >= AOA_2_9_2
    // it is back in the own arena
    if (pcShip->m_bOtherArena) {
      pcShip->SetEnabled(true);
      pcShip->m_bOtherArena = false;
    }
#endif
    SShipState* psState = &pcShip->m_sState;
    // an object that is not known here: ask the server for it
    if (!pcShip->m_bActive) {
      if (!g_pcWorld->m_bTrackTerrain && !bSelf) {
        g_cLog.Printf("::ReceivePositionUpdate update %04X was %s 0x%08X",
                      psMsg->m_wId, pcShip->m_szName, pcShip->m_dwNetId);
        RequestObject(0u, psMsg->m_wId, 0u);
      }
      return;
    }
    int iTime = psMsg->m_wTime & POSITION_TIME;
    if (iTime < 0) {
      g_cLog.Printf("PANIC ::ReceivePositionUpdate TripTime negative [%d]",
                    iTime);
      iTime = 0;
    }
    float fTime = iTime / MS_PER_SECOND_F;
    // unpack straight into the ship's state; the rest comes in structures
    SPositionStatus sStatus;
    memset(&sStatus, 0, sizeof(sStatus));
    SShotStats sStats;
    SPositionData sData;
    sData.m_psState = psState;
    sData.m_pcShip = pcShip;
    sData.m_pcHitLog = NULL;
    sData.m_psStatus = &sStatus;
    sData.m_psStats = &sStats;
    s_cSystemDamage.m_uCount = 0u;
    sData.m_pcSystemDamage = &s_cSystemDamage;
#if AOA_VERSION >= AOA_2_9_2
    DWORD* pdwFlags = &psMsg->m_dwFlags;
    int iLen = m_pcPacker->Decode(psMsg->m_abData, &sData, *pdwFlags);
    psMsg = (SPosUpdateHeader*)(psMsg->m_abData + iLen);
    uDone += offsetof(SPosUpdateHeader, m_abData) + iLen;
    if (pcShip->m_dwArena != g_pcWorld->GetSelf()->m_dwArena) return;
#else
    int iLen = m_pcPacker->Decode(psMsg->m_abData, &sData, psMsg->m_dwFlags);
#endif
    if (s_cSystemDamage.m_uCount != 0u)
      g_pcWorld->ApplyDamageToSystem(s_cSystemDamage.m_pasList,
                                     s_cSystemDamage.m_uCount);
    if (sData.m_psStats->m_bValid) {
      if (pcPlayer == NULL)
        g_cLog.Printf(
            "WARNING ::ReceivePositionUpdate stats valid but null pcPlayer");
      else {
        g_pcWorld->GetScores()->SetStats(*sData.m_psStats,
                                         pcPlayer->GetPlayer());
        pcPlayer->m_fBounty = sData.m_sBounty;
      }
    }
    // the scores are not the same on both sides: ask for them
    if (sData.m_bHasChecksum) {
      if (pcPlayer == NULL)
        g_cLog.Printf(
            "WARNING ::ReceivePositionUpdate got a score checksum but null "
            "pcPlayer");
      else if (sData.m_wChecksum !=
               g_pcWorld->m_pcScores->GetChecksum(pcPlayer->GetPlayer()))
        SendRequestStats(0u, (BYTE)pcPlayer->m_dwNetId);
    }
    if (sData.m_cEcm) {
      pcShip->m_fECM = sData.m_cEcm;
      pcShip->m_bHasECM = true;
    }
    if (sData.m_cEccm) {
      pcShip->m_fECCM = sData.m_cEccm;
      pcShip->m_bHasECCM = true;
    }
    if (sStatus.m_byFps) pcShip->m_dwFps = sStatus.m_byFps;
    if (sStatus.m_dwPing) pcShip->m_dwPing = sStatus.m_dwPing;
    if (sStatus.m_sShields) pcShip->m_iShields = sStatus.m_sShields;
    if (sStatus.m_cDamageLevel) pcShip->m_cDamageLevel = sStatus.m_cDamageLevel;
    CObjectAI* pcAI = g_pcWorld->GetAIScripts()->FindAI(pcShip);
    if (pcAI != NULL)
      pcAI->SetGuess(sData.m_fGuessX, sData.m_fGuessY, sData.m_fGuessZ);
    // the update is as old as its trip took, so move the ship on by that time
#if AOA_VERSION >= AOA_2_9_2
    if (*pdwFlags & POSITION_HAS_VELOCITY) {
      psState->m_vVelocity.x += psState->m_vAccel.x * fTime;
      psState->m_vVelocity.y += psState->m_vAccel.y * fTime;
      psState->m_vVelocity.z += psState->m_vAccel.z * fTime;
    }
    if (*pdwFlags & POSITION_HAS_PLACE) {
#else
    if (psMsg->m_dwFlags & POSITION_HAS_PLACE) {
#endif
      psState->m_vTargetPos.x += psState->m_vVelocity.x * fTime;
      psState->m_vTargetPos.y += psState->m_vVelocity.y * fTime;
      psState->m_vTargetPos.z += psState->m_vVelocity.z * fTime;
    }
#if AOA_VERSION >= AOA_2_9_2
    if (*pdwFlags & POSITION_HAS_AXES) {
#else
    if (psMsg->m_dwFlags & POSITION_HAS_AXES) {
#endif
      g_pcFlightEngine->UpdateTargetAxes(psState);
      g_pcFlightEngine->Advance(psState, fTime);
    }
#if AOA_VERSION < AOA_2_9_2
    psMsg = (SPosUpdateHeader*)(psMsg->m_abData + iLen);
    uDone += offsetof(SPosUpdateHeader, m_abData) + iLen;
#endif
  } while (uDone < m_cPeer.m_uSize);
}

// Sends the own ship's position, status and scores to the server; the packer
// leaves out what has not changed since the last time.
// FUNCTION: AOA_2_8_0 0x437DC0
// ?SendPositionUpdate@CClientComm@@QAEXXZ
void CClientComm::SendPositionUpdate() {
  DWORD dwLen = 0u;
  CPlayer* pcSelf = g_pcWorld->GetSelf();
  if (!pcSelf->IsOnline()) return;
  SPositionStatus sStatus;
  SShotStats sStats;
  SPositionData sData;
  sData.m_psState = &pcSelf->m_sState;
  sData.m_pcShip = pcSelf;
  sData.m_pcHitLog =
      g_pcWorld->m_pcHitLog->m_dwCount ? g_pcWorld->m_pcHitLog : NULL;
  CShipSystem* pcShield = pcSelf->m_pcSceneObj->FindByName("Shield");
  if (pcShield != NULL)
    sStatus.m_sShields = (short)pcShield->m_fLevel;
  else
    sStatus.m_sShields = 0;
  sData.m_psStatus = &sStatus;
  sStatus.m_dwPing = g_pcWorld->GetSelf()->m_pcNet->GetPing();
  sStatus.m_byFps = (BYTE)g_pcScene->m_dwFps;
  sStatus.m_cDamageLevel = pcSelf->GetDamageLevel();
  sData.m_cEcm = (char)pcSelf->GetECM();
  sData.m_cEccm = (char)pcSelf->GetECCM();
  sData.m_psStats = &sStats;
  g_pcWorld->GetScores()->GetStats(pcSelf->m_pcPlayer, &sStats);
  sData.m_sBounty = (short)pcSelf->m_fBounty;
  sData.m_bHasChecksum = false;
  CSockAddr* pcPacket = &pcSelf->m_pcNet->m_cServer;
  sData.m_pcSystemDamage = &pcSelf->m_cSystemHits;
  if (pcSelf->m_bInSafeZone) g_pcWorld->m_pcHitLog->Clear();
  SPosUpdateHeader* psMsg = (SPosUpdateHeader*)pcPacket->m_abData;
  m_pcPacker->PackSystemInfo(psMsg->m_abData, &dwLen, &psMsg->m_dwFlags, &sData,
                             pcSelf->m_pcNet->m_psSent);
  if (dwLen > 0u) {
    psMsg->m_wId = (BYTE)g_pcWorld->GetSelfTag();
    psMsg->m_wTime = POSITION_SELF;
    pcPacket->m_uSize = offsetof(SPosUpdateHeader, m_abData) + dwLen;
    pcPacket->m_cTrailer.m_byType = cePacketPositionUpdate;
    SendToPeer(pcPacket, false);
  }
}

// Whether a message with these flags comes from a player: no kind of its own,
// but players, teams or dispositions.
static inline bool IsPlayerMessage(WORD wFlags) {
  return ((wFlags & MESSAGE_KIND) == 0u) &
         ((wFlags & (WORD)~MESSAGE_KIND) != 0u);
}

// A line of chat: from the game, the server, or a player to all, to some
// players, to a team or to a disposition.
// FUNCTION: AOA_2_8_0 0x437F70
// ?ReceiveMessage@CClientComm@@QAEXXZ
void CClientComm::ReceiveMessage() {
  SPacketMessage* psMsg = (SPacketMessage*)m_cPeer.m_abData;
  psMsg->m_cEnd = 0;
  CTargetFilter cFilter;
  if (psMsg->m_wFlags & MESSAGE_KIND) {
    switch (psMsg->m_wFlags) {
      case MESSAGE_SCENE:
        ShowSceneMessage(psMsg->m_acText);
        return;
      case MESSAGE_SERVER:
        cFilter.SetSystem(true);
        g_pcScene->MessageFrom(0, &cFilter, psMsg->m_acText);
        break;
      case MESSAGE_ALL: {
        CPlayer* pcSelf = g_pcWorld->GetSelfByIndex(psMsg->m_ucFrom);
        if (g_pcWorld->m_pcIgnoreList->IsIgnored(pcSelf->m_szName))
          g_cLog.Printf(
              "CClientComm::ReceiveMessage message from ignored player [%s]",
              pcSelf->m_szName);
        else if (pcSelf != NULL && pcSelf->m_bActive) {
          cFilter.SetAll(true);
          g_pcScene->MessageFrom(pcSelf->GetNetId(), &cFilter, psMsg->m_acText);
        }
      } break;
    }
  } else if (IsPlayerMessage(psMsg->m_wFlags)) {
    CPlayer* pcSelf = g_pcWorld->GetSelfByIndex(psMsg->m_ucFrom);
    if (pcSelf == NULL || !pcSelf->m_bActive) return;
    g_pcSound->Play(ceSoundBEEP1, false, true);
    if (psMsg->m_wFlags & MESSAGE_PLAYERS) {
      if (pcSelf->m_iDisposition == DISP_FRIENDLY ||
          pcSelf->m_iDisposition == DISP_ALLIED) {
        g_pcSound->Play(ceSoundBEEP1, false, true);
        cFilter.AddPlayerId(pcSelf->GetNetId());
      } else
        cFilter.AddPlayerId(pcSelf->GetNetId());
    }
    if (psMsg->m_wFlags & MESSAGE_TEAMS) {
      g_pcSound->Play(ceSoundBEEP1, false, true);
      CTeam* pTeam = g_pcWorld->GetSelf()->m_pcTeam;
      cFilter.AddTeamTag(pTeam->m_dwTag);
    }
    if (psMsg->m_wFlags & MESSAGE_DISPS) {
      int iDisposition = pcSelf->m_iDisposition;
      if (iDisposition == DISP_FRIENDLY || iDisposition == DISP_ALLIED) {
        g_pcSound->Play(ceSoundBEEP1, false, true);
#if AOA_VERSION >= AOA_2_9_2
      }
      cFilter.AddDisp((EDisposition)iDisposition);
#else
        cFilter.AddDisp((EDisposition)iDisposition);
      } else
        cFilter.AddDisp((EDisposition)iDisposition);
#endif
    }
    g_pcScene->MessageFrom(pcSelf->GetNetId(), &cFilter, psMsg->m_acText);
  }
}

#if AOA_VERSION >= AOA_2_9_2
inline void CClientComm::ReceiveLoadPlayer() {
#else
// FUNCTION: AOA_2_8_0 0x438300
// ?ReceiveLoadPlayer@CClientComm@@QAEXXZ
void CClientComm::ReceiveLoadPlayer() {
#endif
  SLoadPlayer* psMsg = (SLoadPlayer*)m_cPeer.m_abData;
  CPlayer* pcSelf = g_pcWorld->LoadPlayer(psMsg);
#if AOA_VERSION < AOA_2_9_2
  if (m_pcNotify != NULL) {
    SNotifyKey cKey;
    if (!m_pcNotify->GetFileRecord(&cKey, psMsg->m_cPlayer.m_dwId))
      SendRequestNotifyDetails(psMsg->m_cPlayer.m_dwId);
  }
#endif
#if AOA_VERSION < AOA_2_8_2
  if (psMsg->m_cPlayer.m_dwSquad != 0u)
    SendGetSquadRecord(psMsg->m_cPlayer.m_dwSquad);
#endif
  if (!g_pcScene->m_bFlightModeActive) {
    g_pcWorld->GetParams()->GetValue("FLIGHTLOOPWATCHDOGTIMEOUT",
                                     &m_lFlightWatchdog);
    m_lFlightWatchdog += g_pcTime->Now();
    m_byLoadStep = LOADSTEP_PLAYER;
    OnLoadStep(0, LOADSTEP_PLAYER);
  }
  if (psMsg->m_ucCustomConfig != 0u)
    SendRequestCustomConfigByPlayer(0u, (BYTE)pcSelf->m_dwNetId);
}

#if AOA_VERSION < AOA_2_8_2
// FUNCTION: AOA_2_8_0 0x438420
// ?ReceiveSquad@CClientComm@@QAEXXZ
void CClientComm::ReceiveSquad() {
  SMsgSquad* psMsg = (SMsgSquad*)m_cPeer.m_abData;
  SetSquad(psMsg->m_dwSquad);
}
#endif

#if AOA_VERSION >= AOA_2_9_2
// FUNCTION: AOA_2_9_2 0x434C80
// ?ReceiveLoadMission@CClientComm@@QAEXXZ
void CClientComm::ReceiveLoadMission() {
  SLoadMission* psMsg = (SLoadMission*)m_cPeer.m_abData;
  psMsg->m_cEnd = 0;
  g_cLog.Printf("CClientComm::ReceiveLoadMission loading [%s]",
                psMsg->m_acName);
  g_pcMissionHdlr->LoadNamedMission(psMsg->m_acName);
}
#endif

// Unpacks a file that has arrived, puts it in its place and starts the next
// one.
// FUNCTION: AOA_2_8_0 0x438430
// ?TranslateDownloadedResource@CClientComm@@QAEXXZ
void CClientComm::TranslateDownloadedResource() {
  CCompress cCompress;
  CCipher cCipher(NULL);
  unsigned int uSize;
  g_cLog.Printf("CClientComm::TranslateDownloadedResource [%s][%s] ",
                m_acLocalFile, m_acDataFile);
  if (m_acLocalFile[0] != PATCH_FILE_MARK) {
    if (m_acDataFile[0] != LOOSE_FILE_MARK) {
      // a record of an archive
      CDataHandler cFile(m_acDataFile, 0);
      if (!cFile.m_bOpen) {
        g_cLog.Printf(
            "PANIC ::TranslateDownloadedResource Datafile [%s] did not exist. "
            "not possible",
            m_acDataFile);
        RETRY_DOWNLOAD();
        return;
      }
      FILE* pFile = fopen(m_acLocalFile, "rb");
      if (pFile == NULL) {
        g_cLog.Printf(
            "PANIC ::TranslateDownloadedResource (1)could not open fil [%s]",
            m_acLocalFile);
        RETRY_DOWNLOAD();
        return;
      }
      uSize = GetFileLength(pFile);
      char* pcData = new char[uSize];
      fread(pcData, uSize, 1u, pFile);
      fclose(pFile);
      _unlink(m_acLocalFile);
      cCipher.Decrypt((BYTE*)pcData, uSize);
      pcData = cCompress.Expand(pcData, &uSize);
      for (unsigned int i = 0u; i < strlen(m_acLocalFile); i++) {
        if (m_acLocalFile[i] == FILE_NAME_BLANK) m_acLocalFile[i] = ' ';
      }
      cFile.PutData(m_acLocalFile, pcData, uSize, 1u, DATA_CIPHER_FILE_KEY,
                    DATA_COMPRESS);
      cFile.UpdateCrc(m_acLocalFile);
      delete pcData;
    } else {
      FILE* pFile = fopen(m_acLocalFile, "rb");
      if (pFile == NULL) {
        g_cLog.Printf(
            "PANIC ::TranslateDownloadedResource (2)could not open fil [%s]",
            m_acLocalFile);
        RETRY_DOWNLOAD();
        return;
      }
      uSize = GetFileLength(pFile);
      char* pcData = new char[uSize];
      fread(pcData, uSize, 1u, pFile);
      fclose(pFile);
      _unlink(m_acLocalFile);
      cCipher.Decrypt((BYTE*)pcData, uSize);
      pcData = cCompress.Expand(pcData, &uSize);
      for (unsigned int i = 0u; i < strlen(m_acLocalFile); i++) {
        if (m_acLocalFile[i] == FILE_NAME_BLANK) m_acLocalFile[i] = ' ';
      }
      pFile = fopen(m_acLocalFile, "wb");
      if (pFile == NULL) {
        g_cLog.Printf(
            "PANIC ::TranslateDownloadedResource could not re-open for output "
            "[%s]",
            m_acLocalFile);
        RETRY_DOWNLOAD();
        delete pcData;
        return;
      }
      fwrite(pcData, uSize, 1u, pFile);
      fclose(pFile);
      delete pcData;
    }
  }
  m_dwRecvDone = 0u;
  m_dwRecvTotal = 0u;
  m_iDataFile++;
  // the next file, or the end; a new client starts the program that installs it
  if (m_iDownload != 0 &&
      strcmp(m_cDownloads[m_iDownload].m_acFile, PACKED_CLIENT_FILE) != 0) {
    m_iDownload--;
    DownloadNextFile();
  } else {
    m_iRecvFileState = ceRecvFileStateDone;
    g_cLog.Printf("Resetting");
    g_pcScene->RunUpdate(UPDATER_FILE, PACKED_CLIENT_FILE, CLIENT_FILE);
  }
  RefreshUpdateWnd();
}

// FUNCTION: AOA_2_8_0 0x438930
// ?SendSwitchToAlias@CClientComm@@QAEXPBD@Z
void CClientComm::SendSwitchToAlias(const char* szAlias) {
  if (m_pcPeerAddr == NULL) {
    g_cLog.Printf("CClientComm::SendSwitchToAlias station packet NULL");
    return;
  }
  if (szAlias == NULL) {
    g_cLog.Printf("CClientComm::SendSwitchToAlias null szAlias");
    return;
  }
  SSwitchToAlias* pMsg = (SSwitchToAlias*)m_pcPeerAddr->m_abData;
  memset(pMsg, 0, sizeof(SSwitchToAlias));
  strcpy(pMsg->m_acHandle, szAlias);
  pMsg->m_dwRecord = g_pcWorld->m_acSelf[0].m_pcPlayer->m_dwRecord;
  SendRetry(m_pcPeerAddr, sizeof(SSwitchToAlias), cePacketSwitchToAlias, 0u,
            true);
}
// FUNCTION: AOA_2_8_0 0x4389F0
// ?RequestGameServers@CClientComm@@QAEXXZ
void CClientComm::RequestGameServers() {
  SendRequestTCPData(NULL, NULL, JOB_GAME_SERVERS, NULL);
}

#if AOA_VERSION >= AOA_2_9_2
// Asks where a warp gate leads; the scene stands still until the answer.
// FUNCTION: AOA_2_9_2 0x435290
// ?RequestWarpTargets@CClientComm@@QAEXPBD@Z
void CClientComm::RequestWarpTargets(const char* pcGate) {
  SendRequestTCPData(pcGate, NULL, JOB_WARP_TARGETS, NULL);
  g_pcScene->StopForWarp();
}
#endif

// FUNCTION: AOA_2_8_0 0x438A00
// ?SendRequestPassword@CClientComm@@QAEXPBD@Z
void CClientComm::SendRequestPassword(const char* pcEmail) {
  CSockAddr cAddr;
  cAddr.Set(inet_addr(STATION_ADDRESS), DEFAULT_SERVER_PORT);
  if (m_pcPeerAddr != NULL) cAddr = *m_pcPeerAddr;
  if (pcEmail == NULL) {
    g_cLog.Printf("CClientComm::SendRequestPassword null szAlias");
    return;
  }
  strcpy((char*)cAddr.m_abData, pcEmail);
  cAddr.m_abData[EMAIL_LEN] = 0u;
  cAddr.m_uSize = EMAIL_LEN + 1u;
  cAddr.m_cTrailer.m_byType = cePacketRequestPassword;
  SendToPeer(&cAddr, false);
}

// Whether a file on the station's download list is missing here or out of date.
// FUNCTION: AOA_2_8_0 0x438AC0
// ?NeedsDownload@CClientComm@@QAE_NPBD0KPAKPAG@Z
bool CClientComm::NeedsDownload(const char* pcFile, const char* pcName,
                                DWORD dwCrc, DWORD* pdwSize, WORD* pwOldCrc) {
  if (pwOldCrc != NULL) *pwOldCrc = 0u;
  if (m_bNotifyAutoLogin) return false;

  char acFile[OBJECT_NAME_LEN];
  memset(acFile, 0, sizeof(acFile));
  unsigned int uLen = strlen(pcFile);
  for (unsigned int i = 0u; i < uLen; i++) {
    if (pcFile[i] != FILE_NAME_BLANK)
      acFile[i] = pcFile[i];
    else
      acFile[i] = ' ';
  }
  strcpy(m_acLocalFile, acFile);
  strcpy(m_acDataFile, pcName);
  *pdwSize = 0u;
  m_bCountDownload = false;
  // the game itself: note its check sum for the next start
  if (strcmp(acFile, PACKED_CLIENT_FILE) == 0) {
    strcpy(acFile, CLIENT_FILE);
    _chmod(EXE_CHECK_FILE, S_IWRITE);
    FILE* pFile = fopen(EXE_CHECK_FILE, "wb");
    if (pFile == NULL) {
      g_cLog.Printf(
          "PANIC ::ReceiveHTTPResourceList could not open <execchk.bin> for "
          "write");
      m_uDownloadErrors++;
    } else {
      fwrite(&dwCrc, sizeof(WORD), 1u, pFile);
      fclose(pFile);
    }
  }
  // a file of its own, or a record of an archive
  if (pcName[0] == LOOSE_FILE_MARK) {
    _chmod(acFile, S_IWRITE);
    FILE* pFile = fopen(acFile, "rb");
    if (pFile == NULL) {
      g_cLog.Printf("!fil");
      return true;
    }
    unsigned int uSize = GetFileLength(pFile);
    *pdwSize = uSize;
    m_bCountDownload = true;
    BYTE* pbData = new BYTE[uSize];
    fread(pbData, uSize, 1u, pFile);
    fclose(pFile);
    WORD wCrc = CalcCrc16(pbData, uSize, 0u);
    if (pwOldCrc != NULL) *pwOldCrc = wCrc;
    delete pbData;
    if (wCrc != (WORD)dwCrc) {
      g_cLog.Printf("[0x%04X != 0x%04X][%s] bad checksum, requesting", wCrc,
                    (WORD)dwCrc, acFile);
      return true;
    }
  } else {
    _chmod(pcName, S_IWRITE);
    CDataHandler cFile(pcName, 0);
    m_pcPackResources->AddToManifest(acFile, pcName);
    if (!cFile.m_bOpen) {
      g_cLog.Printf("Datafile did not exist, creating", pcName);
      cFile.ReadIn(pcName, true);
      return true;
    }
    SDataEntry sEntry;
    if (cFile.FindEntry(acFile, &sEntry)) {
      *pdwSize = sEntry.m_dwSize;
      m_bCountDownload = true;
    }
    if (cFile.GetEntryCrc(acFile) != (WORD)dwCrc) {
      if (pwOldCrc != NULL) *pwOldCrc = cFile.GetEntryCrc(acFile);
      g_cLog.Printf("[%d != %d] bad checksum, requesting [%s]->[%s]",
                    cFile.GetEntryCrc(acFile), (WORD)dwCrc, pcName, acFile);
      return true;
    }
  }
  return false;
}

// What the station gets of every request but those for the outerchange.
#define STATION_REQUEST_SIZE                 \
  (offsetof(SStationRequest, m_sOCRequest) - \
   offsetof(SStationRequest, m_acName))

// The connection to the station or a web server stands: send the request.
// FUNCTION: AOA_2_8_0 0x438EC0
// ?TCPConnect@CClientComm@@QAEXI@Z
void CClientComm::TCPConnect(SOCKET hSocket) {
  SStationRequest* psReq = FindStationReq(hSocket);
  if (psReq == NULL) {
    g_cLog.Printf(
        "<3> PANIC CClientComm::TCPConnect this socket was not set up! "
        "[0x%08X]",
        hSocket);
    return;
  }
#if AOA_VERSION >= AOA_2_9_2
  g_cLog.Printf("CClientComm::TCPConnect [0x%08X] mode[%d]", hSocket,
                psReq->m_dwState);
#endif
  switch (psReq->m_dwState) {
#if AOA_VERSION >= AOA_2_9_2
    case REQUEST_HTTP:
      memset(m_pcHttpHeader, 0, HTTP_HEADER_SIZE);
      if (send(hSocket, m_acHttpRequest, strlen(m_acHttpRequest), 0) ==
          SOCKET_ERROR)
        break;
      // fall through
    case REQUEST_JOB:
      if (psReq->m_byType == JOB_OUTERCHANGE) {
        if (!SendAll(hSocket, psReq->m_acName,
                     sizeof(SStationRequest) -
                         offsetof(SStationRequest, m_acName))) {
          g_cLog.Printf("TCP Connect error <1>");
          ShutdownTCPBySocket(hSocket);
        }
      } else if (psReq->m_uSendSize != 0u) {
        if (SendAll(hSocket, psReq->m_acName, STATION_REQUEST_SIZE) &&
            SendAll(hSocket, (char*)&psReq->m_uSendSize,
                    sizeof(psReq->m_uSendSize)) &&
            SendAll(hSocket, psReq->m_pcSendData, psReq->m_uSendSize)) {
          delete[] psReq->m_pcSendData;
        } else {
          delete[] psReq->m_pcSendData;
          g_cLog.Printf("TCP Connect error <2>");
          ShutdownTCPBySocket(hSocket);
        }
      } else if (!SendAll(hSocket, psReq->m_acName, STATION_REQUEST_SIZE)) {
        g_cLog.Printf("TCP Connect error <3>");
        ShutdownTCPBySocket(hSocket);
      }
      break;
#else
    case REQUEST_JOB:
      if (psReq->m_byType == JOB_OUTERCHANGE)
        send(hSocket, psReq->m_acName,
             sizeof(SStationRequest) - offsetof(SStationRequest, m_acName), 0);
      else
        send(hSocket, psReq->m_acName,
             offsetof(SStationRequest, m_sOCRequest) -
                 offsetof(SStationRequest, m_acName),
             0);
      break;
    case REQUEST_HTTP:
      memset(m_pcHttpHeader, 0, HTTP_HEADER_SIZE);
      send(hSocket, m_acHttpRequest, strlen(m_acHttpRequest), 0);
      break;
#endif
    default:
      g_cLog.Printf("WARNING CClientComm::TCPConnect default case reached [%d]",
                    psReq->m_dwState);
      break;
  }
}

#if AOA_VERSION >= AOA_2_9_2
inline void CClientComm::ReceiveCharacterList(SCharacterEntry* psEntries,
                                              unsigned int uCount) {
  for (unsigned int i = 0u; i < m_cChatListeners.GetCount(); i++)
    m_cChatListeners[i]->OnCharacterListReturned(psEntries, uCount);
}

inline void CClientComm::ReceiveCharacter(SCharacter* psCharacter) {
  g_pcWorld->SetCharacter(psCharacter, g_pcWorld->GetSelf());
}

// Hands an answer of the station to all chat listeners.
#define PASS_TRAITS(Handler)                                              \
  {                                                                       \
    for (unsigned int i = 0u; i < m_cChatListeners.GetCount(); i++)       \
      m_cChatListeners[i]->Handler((STraitEntry*)psReq->m_pcData,         \
                                   psReq->m_uSize / sizeof(STraitEntry)); \
  }
#define PASS_TEXT(Handler)                                          \
  {                                                                 \
    for (unsigned int i = 0u; i < m_cChatListeners.GetCount(); i++) \
      m_cChatListeners[i]->Handler(psReq->m_pcData);                \
  }
#endif

// Reads what has arrived on a TCP socket: an answer of the station, which is
// handed on when it is complete, or a part of a file from the web.
// FUNCTION: AOA_2_8_0 0x438FB0
// ?TCPRead@CClientComm@@QAEXI@Z
void CClientComm::TCPRead(SOCKET hSocket) {
  SStationRequest* psReq = FindStationReq(hSocket);
#if AOA_VERSION >= AOA_2_9_2
  if (psReq == NULL) return;
#else
  if (psReq == NULL) {
    g_cLog.Printf(
        "<2> PANIC CClientComm::TCPRead this socket was not set up! [0x%08X]",
        hSocket);
    return;
  }
#endif
  CMutexLock cLock(m_cTcpMutex);
  CMutexLock cLock2(m_cReceiveMutex);
  char* pcData = m_pcRecvBuffer;
  int iLen = recv(hSocket, pcData, RECV_BUFFER_SIZE, 0);
  if (iLen == SOCKET_ERROR) {
    g_cLog.Printf("PANIC CClientComm::TCPRead had invalid length return");
    return;
  }
  if (iLen == 0) {
    g_cLog.Printf("PANIC CClientComm::TCPRead socket closed on header");
    ShutdownTCPBySocket(hSocket);
    return;
  }
  // the first four bytes of an answer are its size
  if (psReq->m_uSize == 0u) {
    if (iLen < (int)sizeof(psReq->m_uSize)) {
      g_cLog.Printf(
          "PANIC CClientComm::TCPRead Recieved less than 4 bytes on first");
      ShutdownTCPBySocket(hSocket);
      return;
    }
    psReq->m_uSize = *(unsigned int*)pcData;
    pcData += sizeof(psReq->m_uSize);
    iLen -= sizeof(psReq->m_uSize);
    psReq->m_pcData = new char[psReq->m_uSize];
#if AOA_VERSION >= AOA_2_9_2
    g_cLog.Printf("CClientComm::TCPRead [0x%08X] first received [%ld]:[%ld]",
                  hSocket, iLen, psReq->m_uSize);
#endif
    if (iLen == 0 && psReq->m_uReceived < psReq->m_uSize) return;
  }
  switch (psReq->m_dwState) {
    // an answer of the station: gather it, unpack it, hand it on
    case REQUEST_JOB: {
      memcpy(psReq->m_pcData + psReq->m_uReceived, pcData, iLen);
      psReq->m_uReceived += iLen;
#if AOA_VERSION >= AOA_2_9_2
      g_cLog.Printf("CClientComm::TCPRead received [0x%08X] [%ld] [%ld]of[%ld]",
                    hSocket, iLen, psReq->m_uReceived, psReq->m_uSize);
#endif
      if (psReq->m_uReceived < psReq->m_uSize) break;
      psReq->m_bDone = true;
      CCompress cCompress;
#if AOA_VERSION >= AOA_2_9_2
      if (psReq->m_uSize != 0u) {
        DWORD* pdwData = (DWORD*)psReq->m_pcData;
        g_cLog.Printf("<in>data[0x%08X 0x%08X 0x%08X] [%d][%d]", pdwData[0],
                      pdwData[1], pdwData[2], psReq->m_uSize, psReq->m_byType);
        psReq->m_pcData = cCompress.Expand(psReq->m_pcData, &psReq->m_uSize);
        pdwData = (DWORD*)psReq->m_pcData;
        g_cLog.Printf("<out>data [0x%08X 0x%08X 0x%08X] [%d][%d]", pdwData[0],
                      pdwData[1], pdwData[2], psReq->m_uSize, psReq->m_byType);
        switch (psReq->m_byType) {
#else
      psReq->m_pcData = cCompress.Expand(psReq->m_pcData, &psReq->m_uSize);
      switch ((char)psReq->m_byType) {
#endif
          case JOB_FILE: {
            FILE* pFile = fopen(psReq->m_acName, "wb");
            fwrite(psReq->m_pcData, psReq->m_uSize, 1u, pFile);
            fclose(pFile);
          } break;
          case JOB_MISSION:
#if AOA_VERSION >= AOA_2_9_2
            g_pcMissionHdlr->ReceiveMission(psReq->m_pcData, psReq->m_uSize);
#else
          g_pcWorld->StartMission(psReq->m_pcData, psReq->m_uSize);
#endif
            break;
          case JOB_RECORD: {
            CDataHandler cFile(psReq->m_acPassword, 0);
            if (cFile.m_bOpen)
              cFile.PutData(psReq->m_acName, psReq->m_pcData, psReq->m_uSize,
                            1u, DATA_CIPHER_FILE_KEY, DATA_COMPRESS);
            else
              g_cLog.Printf("CClientComm::TCPRead [%s] not valid for [%s]",
                            psReq->m_acPassword, psReq->m_acName);
          }
            // fall through
          case JOB_OUTERCHANGE:
            psReq->m_uSize -= OC_REPLY_SIZE;
#if AOA_VERSION >= AOA_2_9_2
            g_cLog.Printf(
                "CClientComm::TCPRead data[0x%08X 0x%08X 0x%08X ] expected[%d] "
                "type[%d] on[0x%08X]",
                ((DWORD*)psReq->m_pcData)[0], ((DWORD*)psReq->m_pcData)[1],
                ((DWORD*)psReq->m_pcData)[2], psReq->m_uSize,
                *(DWORD*)(psReq->m_pcData + psReq->m_uSize), hSocket);
#endif
            m_pcOCHdlr->HandleStructureReturned(
                psReq->m_pcData, psReq->m_uSize,
                (SOCReply*)(psReq->m_pcData + psReq->m_uSize));
            break;
          case JOB_ARENAS:
            g_pcWorld->SetArenaList((SArenaListEntry*)psReq->m_pcData,
                                    psReq->m_uSize / sizeof(SArenaListEntry));
            break;
          case JOB_GAME_SERVERS:
            ReceiveGameserverList((SGameServer*)psReq->m_pcData,
                                  psReq->m_uSize / sizeof(SGameServer));
            break;
          case JOB_TREATIES_TO:
            ReceiveTreatiesTo((STreatyRec*)psReq->m_pcData,
                              psReq->m_uSize / sizeof(STreatyRec));
            break;
          case JOB_TREATIES_FROM:
            ReceiveTreatiesFrom((STreatyRec*)psReq->m_pcData,
                                psReq->m_uSize / sizeof(STreatyRec));
            break;
          case JOB_TREATIES_WITH:
            ReceiveTreatiesWith((STreatyRec*)psReq->m_pcData,
                                psReq->m_uSize / sizeof(STreatyRec));
            break;
          case JOB_ONLINE:
            ReceiveOnlineGameInfo((SOnlinePlayer*)psReq->m_pcData,
                                  psReq->m_uSize / sizeof(SOnlinePlayer));
#if AOA_VERSION >= AOA_2_8_2
            break;
          case JOB_SQUAD: {
            unsigned int uCount =
                (psReq->m_uSize - sizeof(SSquadRosterHeader)) /
                sizeof(SSquadRosterRecord);
            ReceiveTCPSquadRoster(
                (SSquadRosterHeader*)psReq->m_pcData,
                (SSquadRosterRecord*)(psReq->m_pcData +
                                      sizeof(SSquadRosterHeader)),
                uCount);
          } break;
#else
          // fall through
        case JOB_SQUAD: {
          unsigned int uCount =
              (psReq->m_uSize - sizeof(SSquadInfo)) / sizeof(SSquadInfoMember);
          SSquadInfo* psInfo = (SSquadInfo*)psReq->m_pcData;
          SSquadInfoMember* psMembers =
              (SSquadInfoMember*)(psReq->m_pcData + sizeof(SSquadInfo));
          if (psInfo != NULL && psMembers != NULL)
            g_pcWorld->UpdateSquadRoster(psInfo, psMembers, uCount);
        } break;
#endif
          case JOB_DOWNLOADS: {
            unsigned int uCount =
                (psReq->m_uSize - DOWNLOAD_HOST_LEN) / sizeof(SDownload);
            char* pcHost = psReq->m_pcData;
            ReceiveTCPUpdateMatrix(
                pcHost, (SDownload*)(pcHost + DOWNLOAD_HOST_LEN), uCount);
          } break;
#if AOA_VERSION >= AOA_2_8_2
          case JOB_OWN_SQUADS:
            ReceiveTCPSquadList((SSquadListRecord*)psReq->m_pcData,
                                psReq->m_uSize / sizeof(SSquadListRecord));
            break;
          case JOB_SQUAD_MESSAGES:
            ReceiveTCPSquadMessages(
                (SSquadMessageRecord*)psReq->m_pcData,
                psReq->m_uSize / sizeof(SSquadMessageRecord));
            break;
#endif
#if AOA_VERSION >= AOA_2_9_2
          case JOB_CHARACTERS:
            ReceiveCharacterList((SCharacterEntry*)psReq->m_pcData,
                                 psReq->m_uSize / sizeof(SCharacterEntry));
            break;
          case JOB_CHARACTER:
            ReceiveCharacter((SCharacter*)psReq->m_pcData);
            break;
          case JOB_NATIONS:
            PASS_TRAITS(OnNations);
            break;
          case JOB_RACES:
            PASS_TRAITS(OnRaces);
            break;
          case JOB_TRAITS_UNUSED_A:
            PASS_TRAITS(OnUnusedTraitsA);
            break;
          case JOB_NATION_TEXT:
            PASS_TEXT(OnNationText);
            break;
          case JOB_ATTRIBUTE_TEXT:
            PASS_TEXT(OnAttributeText);
            break;
          case JOB_SKILL_TEXT:
            PASS_TEXT(OnSkillText);
            break;
          case JOB_BACKGROUND_TEXT:
            PASS_TEXT(OnBackgroundText);
            break;
          case JOB_PERK_TEXT:
            PASS_TEXT(OnPerkText);
            break;
          case JOB_RACE_TEXT:
            PASS_TEXT(OnRaceText);
            break;
          case JOB_TEXT_UNUSED:
            PASS_TEXT(OnUnusedText);
            break;
          case JOB_TRAITS_UNUSED_B:
            PASS_TRAITS(OnUnusedTraitsB);
            break;
          case JOB_SKILLS:
            PASS_TRAITS(OnSkills);
            break;
          case JOB_PERKS:
            PASS_TRAITS(OnPerks);
            break;
          case JOB_BACKGROUNDS:
            PASS_TRAITS(OnBackgrounds);
            break;
          case JOB_ATTRIBUTES:
            PASS_TRAITS(OnAttributes);
            break;
          case JOB_PLAYER_CHARACTER:
            g_pcWorld->SetPlayerCharacter((CPlayerCharacter*)psReq->m_pcData,
                                          g_pcWorld->GetSelf());
            break;
          case JOB_WARP_TARGETS:
            g_pcScene->PresentWarpMenu((SWarpTarget*)psReq->m_pcData,
                                       psReq->m_uSize / sizeof(SWarpTarget));
            break;
          default:
            g_cLog.Printf("echoback heard");
            break;
        }
      }
      g_cLog.Printf("CClientComm::TCPRead into notify");
      UnlockTransfer();
      g_cLog.Printf("CClientComm::TCPRead out notify");
#else
        default:
          g_cLog.Printf("CClientComm::TCPRead Unhandled [%d]", m_iTCPJob);
          break;
      }
      ShutdownTCPBySocket(hSocket);
#endif
    } break;
    // a file from the web: first the header, up to an empty line, then the file
    case REQUEST_HTTP:
      if (m_iRecvFileState == ceRecvFileStateRequested) {
        strcat(m_pcHttpHeader, pcData);
        for (int i = 0; i < iLen - (HTTP_LINE_ENDS - 1); i++) {
          if (pcData[i] == '\r' && pcData[i + 1] == '\n' &&
              pcData[i + 2] == '\r' && pcData[i + 3] == '\n') {
            char* pcLength = strstr(m_pcHttpHeader, HTTP_LENGTH_FIELD);
            if (pcLength != NULL) {
              long lSize;
              sscanf(pcLength + sizeof(HTTP_LENGTH_FIELD) - 1u, "%ld", &lSize);
              g_cLog.Printf("Content-Length: %d", lSize);
              m_dwRecvTotal = lSize;
            }
            SetRecvStart(g_pcTime->m_dwNow);
            if (i < iLen - HTTP_LINE_ENDS) {
              m_iRecvFileState = ceRecvFileStateReceiving;
              _chmod(m_acLocalFile, S_IWRITE);
              FILE* pFile = fopen(m_acLocalFile, "ab");
              if (pFile == NULL) {
                g_cLog.Printf("PANIC ::DoWMCommand could not open fil %s",
                              m_acLocalFile);
                ShutdownTCPBySocket(hSocket);
                m_uDownloadErrors++;
                continue;
              }
              fwrite(pcData + i + HTTP_LINE_ENDS, iLen - i - HTTP_LINE_ENDS, 1u,
                     pFile);
              fclose(pFile);
              m_dwRecvDone += iLen - i - HTTP_LINE_ENDS;
              if (m_bCountDownload)
                m_dwDownloadDone += iLen - i - HTTP_LINE_ENDS;
              if (m_dwRecvDone >= m_dwRecvTotal) {
                psReq->m_bDone = true;
                ShutdownTCPBySocket(hSocket);
                TranslateDownloadedResource();
              } else if ((int)((m_dwDownloadDone * PERCENT_PER_WHOLE) /
                               m_dwDownloadTotal) %
                             DOWNLOAD_REFRESH_PERCENT ==
                         0)
                RefreshUpdateWnd();
            }
          }
        }
      } else {
        FILE* pFile = fopen(m_acLocalFile, "ab");
        if (pFile == NULL) {
          g_cLog.Printf("PANIC ::DoWMCommand could not open fil %s",
                        m_acLocalFile);
          ShutdownTCPBySocket(hSocket);
          m_uDownloadErrors++;
          break;
        }
        fwrite(pcData, iLen, 1u, pFile);
        fclose(pFile);
        m_dwRecvDone += iLen;
        if (m_bCountDownload) m_dwDownloadDone += iLen;
        if (m_dwRecvDone < m_dwRecvTotal && iLen != 0) {
          if ((int)(m_dwDownloadDone * PER_MILLE_F / m_dwDownloadTotal) %
                  DOWNLOAD_REFRESH_STEP ==
              0)
            RefreshUpdateWnd();
          break;
        }
        ShutdownTCPBySocket(hSocket);
        psReq->m_bDone = true;
        TranslateDownloadedResource();
      }
      break;
    default:
      g_cLog.Printf(
          "WARNING CClientComm::TCPRead Unhandled default [%d] SHUTTING DOWN "
          "SOCKET",
          psReq->m_dwState);
      ShutdownTCPBySocket(hSocket);
      break;
  }
}

// FUNCTION: AOA_2_8_0 0x4397C0
// ?ShutdownTCPBySocket@CClientComm@@QAEXI@Z
void CClientComm::ShutdownTCPBySocket(SOCKET hSocket) {
#if AOA_VERSION >= AOA_2_9_2
  if (hSocket == m_sTransfer.m_hSocket) {
    closesocket(hSocket);
    m_sTransfer.m_hSocket = 0u;
    s_bTransfersLocked = true;
    FreeQueue();
    s_bTransferring = false;
    SAFE_DELETE(m_sTransfer.m_pcData);
    return;
  }
#endif
  for (SStationRequest* psReq = m_cStationReqs.GetFirst(); psReq != NULL;
       psReq = m_cStationReqs.GetNext()) {
    if (psReq->m_hSocket == hSocket) {
      if (!psReq->m_bDone) {
        g_cLog.Printf(
            "WARNING CClientComm::ShutdownTCPBySocket [0x%08X] did not "
            "succeed!",
            hSocket);
        for (unsigned int i = 0u; i < m_cChatListeners.GetCount(); i++)
          m_cChatListeners[i]->OnRequestFailed(psReq->m_byType);
      }
      closesocket(hSocket);
      SAFE_DELETE(psReq->m_pcData);
      m_cStationReqs.Remove(psReq);
      return;
    }
  }
}

// Out-of-line copies of inline and template code that the linker kept
// from this obj (or from an earlier obj with the same code):
// FUNCTION: AOA_2_8_0 0x4398F0
// ??1?$CIDQueue@USStationRequest@@@@QAE@XZ
// TEMPLATE: AOA_2_8_0 0x439940
// ??1?$CVarArray@USTreaty@@@@QAE@XZ

// Compiled from headers in this file:
// FUNCTION: AOA_2_8_0 0x4397B0
// ??1CMutexLock@@QAE@XZ
// FUNCTION: AOA_2_8_0 0x439980
// ?Add@?$CIDQueue@USStationRequest@@@@QAEHPAUSStationRequest@@@Z
// TEMPLATE: AOA_2_8_0 0x439A00
// ?Remove@?$CVarArray@USDownload@@@@QAEXJJ@Z
// TEMPLATE: AOA_2_8_0 0x439B30
// ?Add@?$CVarArray@USDownload@@@@QAEIIPBUSDownload@@@Z
// FUNCTION: AOA_2_8_0 0x439CD0
// ?GetShip@CAOAWorld@@QAEPAVCGameShip@@I@Z
// FUNCTION: AOA_2_8_0 0x439D10
// ?FindShipByNetId@CAOAWorld@@QAEPAVCGameShip@@K@Z
// FUNCTION: AOA_2_8_0 0x439E30
// ?FindSelfByNetId@CAOAWorld@@QAEPAVCPlayer@@K@Z
// TEMPLATE: AOA_2_8_0 0x439E90
// ?Add@?$CVarArray@USTreaty@@@@QAEIIPBUSTreaty@@@Z
// FUNCTION: AOA_2_8_0 0x4CBBD0
// ??0STreaty@@QAE@XZ
// TEMPLATE: AOA_2_9_2 0x4368D0
// ?GetNext@?$CIDQueue@USStationRequest@@@@QAEPAUSStationRequest@@PAH@Z
