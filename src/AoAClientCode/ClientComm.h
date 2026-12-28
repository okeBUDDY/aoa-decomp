// The client's connection to the game servers (AoA_Client_Comm.cpp, around
// 0x432AF0-0x437000; class name from its log strings). Object size 0x12C0.
#ifndef CLIENTCOMM_H
#define CLIENTCOMM_H

#include "AoAComm.h"
#include "ChatListener.h"
#include "ServerEntry.h"
#include "Str.hpp"

#define IP_TEXT_LEN 0x12  // of an address

// The files of an update of the client: the program that puts the new exe in
// place, the exe as it is sent and as it is started, and its checksum.
#define UPDATER_FILE "renexe.exe"
#define PACKED_CLIENT_FILE "AoAClient.ex_"
#define CLIENT_FILE "AoAClient.exe"
#define EXE_CHECK_FILE "execchk.bin"

// One entry of the game server list.
struct SGameServer {
  char m_acName[NAME_LEN];        // +0x00
  char m_acTerrain[NAME_LEN];     // +0x20
  char m_acBackground[NAME_LEN];  // +0x40
  char m_acHost[IP_TEXT_LEN];     // +0x60
  unsigned short m_usPort;        // +0x72
  unsigned short GetPort() const { return m_usPort; }
  DWORD m_dwPlayers;  // +0x74
  BYTE m_byIndex;     // +0x78 its place in m_psGameServers
  int m_iMinLevel;    // +0x7C under 99 for a server players can see
};

// Kinds of SendReportLogData; the server's texts come with one too.
#define REPORT_GFX_INFO 0u
#define REPORT_BUG 2u
#define REPORT_STATION_TEXT 3u  // for the text window of the station

#define BITS_PER_DWORD 32
#define PLAYER_BITS 256  // one for each player a message can go to
#define PLACE_AXES 3
#define DATA_FILE_NAME_LEN 0x18
#define LOCAL_FILE_LEN 0x1A
#define VESSEL_NAME_LEN 0x24

// Steps of the picture shown while an arena loads (OnLoadStep).
#define LOADSTEP_START 3u
#define LOADSTEP_PLAYER 4u  // the own player's data is here

// Reasons of SendImQuitting.
#define QUIT_LEFT 0
#define QUIT_RESTART 2  // the server wants the client started again

#define CONNECT_OK_ALSO 15  // from a server, taken like CONNECT_OK

// Connect results from CClientComm::ConnectToStation, RequestGameserverConnect
// and GetState. The names follow the dialogs shown for them.
enum {
  CONNECT_OK = 0,  // CONNECT_OK_ALSO does the same
  CONNECT_NO_SERVER = 3,
  CONNECT_REFUSED = 4,
  CONNECT_BAD_LOGIN = 5,
  CONNECT_TIMEOUT = 6,
  CONNECT_BAD_IP = 7,
  CONNECT_BAD_VERSION = 8,
  CONNECT_NO_USER = 9,  // the server needs a handle for this account
  CONNECT_PENDING = 10,
  CONNECT_BAD_EMAIL = 11,
  CONNECT_ACCOUNT_CREATED = 17,
  CONNECT_RELOGIN = 18,      // ask for the login details again
  CONNECT_NEW_ACCOUNT = 19,  // ask for the new account's details
  CONNECT_BAD_PASSWORD = 20
};

#define GAME_TITLE "Ace of Angels"  // over the message boxes
#define LEADERS_ONLY_TEXT "Only Squad Leaders may perform this function"

// Window message for the station request sockets (CClientComm::DoWMCommand).
#define WM_STATION_SOCKET (WM_APP + 0xA)
// Steps the dialog that updates the resource files (g_hResDlg).
#define WM_UPDATE WM_APP

// A file the station offers for download (0xA8 bytes). An earlier version of
// the file, known by its checksum, can be brought up to date with a patch.
#define DOWNLOAD_PATCHES 8u
struct SDownload {
  char m_acName[NAME_LEN];                 // +0x00 shown to the player
  char m_acFile[NAME_LEN];                 // +0x20
  DWORD m_dwCrc;                           // +0x40
  DWORD m_dwSize;                          // +0x44
  DWORD m_adwOldCrc[DOWNLOAD_PATCHES];     // +0x48
  DWORD m_adwPatchCrc[DOWNLOAD_PATCHES];   // +0x68
  DWORD m_adwPatchSize[DOWNLOAD_PATCHES];  // +0x88
};

#define TARGETWIN_COUNT 3  // target windows of the flight view

// What a position update carries besides the ship's state.
struct SPositionStatus {
  DWORD m_dwPing;              // +0x0
  BYTE m_byFps;                // +0x4
  short m_sShields;            // +0x6
  signed char m_cDamageLevel;  // +0x8
};
// The three ships in a player's target windows, as the player sees them (never
// set in the client).
struct STargetSlots {
  DWORD m_adwIds[TARGETWIN_COUNT];  // +0x00
  DWORD m_dwTarget;  // +0x0C the one in the selected window (TARGET_SELECTED)
  DWORD m_adwDispSlots[1];  // +0x10 DISPSLOT_* by the player's index
};
struct SPositionData {
  struct SShipState* m_psState;                // +0x00
  STargetSlots* m_psTargets;                   // +0x04
  class CPerceivedDamage* m_pcHitLog;          // +0x08
  SPositionStatus* m_psStatus;                 // +0x0C
  struct SShotStats* m_psStats;                // +0x10
  class CGameShip* m_pcShip;                   // +0x14
  struct SSystemDamageList* m_pcSystemDamage;  // +0x18
  BYTE* pubHostiles;    // +0x1C 1 for each player that is hostile (name from a
                        // log text)
  BYTE* pubAllied;      // +0x20 DISP_ALLIED for allies (name from a log text)
  int m_iPlayers;       // +0x24 the last index of both
  char m_cEcm;          // +0x28
  char m_cEccm;         // +0x29
  bool m_bHasChecksum;  // +0x2A
  WORD m_wChecksum;     // +0x2C of the player's score
  short m_sBounty;      // +0x2E
  float m_fGuessX;      // +0x30 where the ship aims
  float m_fGuessY;      // +0x34
  float m_fGuessZ;      // +0x38
};
// Packs and unpacks position updates.
class CSystemPacker {
 public:
  CSystemPacker();   // 0x495EE0
  ~CSystemPacker();  // 0x495F00
  void PackSystemInfo(BYTE* pbOut, DWORD* pdwLen, DWORD* pdwFlags,
                      SPositionData* psSU,
                      struct SSentState* psSent);  // 0x495F10
  int Decode(BYTE* pbData, SPositionData* psSU,
             DWORD dwFlags);  // 0x497B90 returns the length
  DWORD* m_pdwBuffer;         // +0x00
  DWORD m_dwSize;             // +0x04 how many
};
// An entry of a data file that the server lists, and the file it comes in.
struct SManifestEntry {
  SManifestEntry() { m_psNext = NULL; }

  char m_szFile[OBJECT_NAME_LEN];   // +0x00
  char m_szEntry[OBJECT_NAME_LEN];  // +0x40
  SManifestEntry* m_psNext;         // +0x80
};
// The game's data files (.aoa), and the manifest: the entries that the server
// lists. Up to 2.7.1 FilletToManifest threw every other entry out of the files.
// The names of the class, of that function and of AddToManifest stand in the
// log texts of 2.0.0 to 2.7.1.
class CPackResourceList {
 public:
  CPackResourceList();                         // 0x4959E0
  ~CPackResourceList();                        // 0x495A20
  void SetNames(char** ppcNames, int iCount);  // 0x495AA0
  void AddToManifest(const char* pcEntry,
                     const char* pcFile);  // 0x495B80
  void FreeNames() {
    if (m_ppcNames) {
      for (int i = 0; i < m_iCount; i++) {
        delete[] m_ppcNames[i];
        m_ppcNames[i] = NULL;
      }
      delete[] m_ppcNames;
      m_ppcNames = NULL;
    }
  }

  char** m_ppcNames;             // +0x00
  int m_iCount;                  // +0x04
  SManifestEntry* m_psManifest;  // +0x08
};
class COCHdlr;              // Outerchange requests (OCHdlr.hpp)
struct SSquadRosterHeader;  // (SquadMgr.hpp)
struct SSquadRosterRecord;
struct SSquadListRecord;
struct SSquadMessageRecord;

// A chain of records the client comm frees on shutdown.
struct SClientCommRec {
  int m_iLine;                     // +0x00 its place in the list, from 1
  DWORD m_dwSize;                  // +0x04 of the file
  WORD m_wUnused;                  // +0x08
  char m_acFile[OBJECT_NAME_LEN];  // +0x0A
  char m_acName[OBJECT_NAME_LEN];  // +0x4A
  SClientCommRec* m_psNext;        // +0x8C
};

class CPlayer;
class CGameShip;

// The MOTD messages the server sends (0x7E count, 0x7F messages).
class CRemoteMsgQueue {
 public:
  CRemoteMsgQueue();                      // 0x4C2F10
  ~CRemoteMsgQueue();                     // 0x4C2FB0
  CStr GetMessage(int iIndex);            // 0x4C3070
  void SetMessageHasArrived(CStr cText);  // 0x4C3170
  void Clear();
  // from 2.9.2 on:
  int GetTotal() const { return m_dwTotal; }

  DWORD m_dwTotal;              // +0x00 -1 before the first
  CVarArray<CStr> m_cMessages;  // +0x04
};

// One squad treaty as the station sends it (TCP jobs 8, 9 and 0xA).
#pragma pack(push, 1)
struct STreatyRec {
  char m_acOwnSquad[OBJECT_NAME_LEN];    // +0x00
  char m_acOtherSquad[OBJECT_NAME_LEN];  // +0x40
#if AOA_VERSION >= AOA_2_9_2
  BYTE m_cKind;  // +0x80 1 War .. 5 Alliance
#else
  char m_cKind;  // +0x80 1 War .. 5 Alliance
#endif
};
#pragma pack(pop)

// The same treaty as the squad manager keeps it (0x1C bytes).
struct STreaty {
  CStr m_cOwnSquad;    // +0x00
  CStr m_cOtherSquad;  // +0x0C
  int m_iKind;         // +0x18 TREATY_*
};

// A list of up to 28 names of 20 characters (handler 0x435C10).
#define NAME_LIST_MAX 28
#define NAME_LIST_LEN 20
struct SPacketPreMappedResourceFiles {
  BYTE m_byCount;                                 // +0x00
  char m_aacNames[NAME_LIST_MAX][NAME_LIST_LEN];  // +0x01
};

// SPacketMessage::m_wFlags: one of three kinds, or whom the player picked
#define MESSAGE_KIND 0x0Fu  // not 0 for one of the next three
#define MESSAGE_ALL 1u      // from a player to everyone
#define MESSAGE_SERVER 2u   // from the server, or a command for it
#define MESSAGE_SCENE 3u    // on the message line of the scene
#define MESSAGE_PLAYERS 0x10u
#define MESSAGE_TEAMS 0x20u
#define MESSAGE_DISPS 0x40u

// A chat line and the players it goes to (cePacketMessage).
#pragma pack(push, 1)
struct SPacketMessage  // 0x126 bytes
{
  SPacketMessage() {
    m_ucFrom = 0u;
    m_usTargets = 0u;
    m_wFlags = 0u;
    m_cEnd = 0;
    memset(m_adwTargets, 0, sizeof(m_adwTargets));
    memset(m_acText, 0, sizeof(m_acText));
  }
  // one bit for each player (self index)
  void AddTarget(BYTE ucSelf) {
    m_adwTargets[ucSelf / BITS_PER_DWORD] |= 1u << (ucSelf % BITS_PER_DWORD);
  }

  BYTE m_ucFrom;               // +0x00
  unsigned short m_usTargets;  // +0x01
  union {
    WORD m_wFlags;  // +0x03 MESSAGE_*
    struct {
      WORD m_wKind : 4;     // MESSAGE_ALL, _SERVER or _SCENE
      WORD m_bPlayers : 1;  // to the players of m_adwTargets, picked by name,
      WORD m_bTeams : 1;    // by team,
      WORD m_bDisps : 1;    // by disposition
      WORD m_bSquads : 1;
    };
  };
  DWORD m_adwTargets[PLAYER_BITS / BITS_PER_DWORD];  // +0x05
  char m_acText[TEXT_LEN];                           // +0x25
  char m_cEnd;  // +0x125 0, ends a text that fills m_acText
};
#pragma pack(pop)

// Hits by another self ship's gun as the shooter saw them (handler 0x4353C0).
struct SPacketWYSIWIGDamage {
  BYTE m_byShooter;  // +0x00 index into the self ships
  BYTE m_byHits;     // +0x01
  BYTE m_byGun;      // +0x02 gun system id
};

#define TARGETWINDOW_KEEP -1
#define DISPOSITION_KEEP -1

// The server moves a ship into an arena target window (handler 0x435CE0).
struct SPacketSetTarget {
  DWORD m_dwTargetId;   // +0x00 the ship put in the window
  DWORD m_dwOwnerId;    // +0x04 whose target it is
  char m_cStep;         // +0x08 window step, signed
  char m_cWindow;       // +0x09 TARGETWINDOW_KEEP: the current window
  char m_cDisposition;  // +0x0A DISPOSITION_KEEP: the ship's own
};

// A ship plays a sound for everyone in range (handler 0x435A40).
#if AOA_VERSION >= AOA_2_9_2
#define EMIT_SOUND_MAX 0x3Bu
#else
#define EMIT_SOUND_MAX 0x3Au
#endif
#pragma pack(push, 1)
struct SPacketEmitSound {
  DWORD m_dwNetId;           // +0x00 the emitting ship
  unsigned short m_usSound;  // +0x04
};
#pragma pack(pop)

// Enables or disables a dock or resupply object (handler 0x435740).
#if AOA_VERSION >= AOA_2_9_2
#define DISABLE_OBJECT_MAX_ID 1000u
#else
#define DISABLE_OBJECT_MAX_ID 0x400u
#endif
#pragma pack(push, 1)
struct SPacketDisableObject {
  unsigned short m_usId;  // +0x00
  long m_lMillis;  // +0x02 <0 enables, 0 disables, else disables for this long
};
#pragma pack(pop)

#define MOTD_LINE_LEN 0x80
// cePacketMOTD: one message of the day, as the list shows it.
struct SPacketMOTD {
  DWORD m_dwIndex;               // +0x00
  DWORD m_dwCount;               // +0x04
  char m_acText[MOTD_LINE_LEN];  // +0x08
};

#define MAX_LISTED_SQUADS 0x40

// 0x88 SquadList: a player's squads.
struct SSquadList {
  DWORD m_dwPlayerId;  // +0x00
  int m_iCount;        // +0x04
#if AOA_VERSION >= AOA_2_8_2
  DWORD m_adwSquads[MAX_LISTED_SQUADS];  // +0x08
  char m_acSquad[OBJECT_NAME_LEN];       // +0x108 the active squad
  DWORD m_dwSquad;                       // +0x148
  bool m_bLeader;                        // +0x14C
#else
  DWORD m_adwSquads[1];  // +0x08 bit 31 marks the active squad
#endif
};

// An invitation or solicitation from the server, one of a numbered series
// (CAOAWorld::AddInvite / AddSolicitation).
struct SPacketPendingInvite {
  DWORD m_dwIndex;                 // +0x00 "%ld of %ld"
  DWORD m_dwTotal;                 // +0x04
  DWORD m_dwId;                    // +0x08
  char m_szName[OBJECT_NAME_LEN];  // +0x0C
  bool m_bSeen;                    // +0x4C cleared when added
};

#pragma pack(push, 1)
// A text of the server for one player (packet 0x87).
struct SDirectMessage {
  DWORD m_dwFrom;               // +0x00
  DWORD m_dwReserved;           // +0x04
  char m_acText[TEXT_LEN + 1];  // +0x08
};

// Asks the client to end and run an updater (packet 0x12).
struct SPacketRestart {
  char m_acExe[OBJECT_NAME_LEN];        // +0x00
  char m_acPackedExe[OBJECT_NAME_LEN];  // +0x40
  char m_acNewExe[OBJECT_NAME_LEN];     // +0x80
};

#define SQUAD_REQUEST_TEXT_LEN 0x188
// A command for the station's squad database (packet 0x7A); the comm object
// fills in the header; SSquadReturn is the answer. 0x1D2 bytes.
struct SPacketSquadCommand {
  char m_cCommand;      // +0x000 SQUAD_*
  BYTE m_abAnswerA[3];  // +0x001 result and count (SSquadReturn)
  DWORD m_dwRequest;    // +0x004 a number for each
  BYTE m_abPaddingB[2];
  char m_acHandle[NAME_LEN];  // +0x00A or the squad, if that is all
  char m_acSquad[NAME_LEN];   // +0x02A
  union {
    char m_acText[SQUAD_REQUEST_TEXT_LEN];  // +0x04A of a new squad
    struct {
      char m_acSquadText[NAME_LEN];  // +0x04A
      // From here on the answer has a squad's record or what a search found.
      int m_iKind;              // +0x06A of a treaty, or a rank
      BYTE m_abAnswerB[0x3C];   // +0x06E a record's name and text
      DWORD m_dwSquad;          // +0x0AA the record's number
      BYTE m_abAnswerC[0x124];  // +0x0AE its leader; the rest of the finds
    };
  };
};
#pragma pack(pop)

#define SQUAD_MESSAGE_SQUAD_LEN 0x3E
// 0x89: a message for the squad manager's list of requests.
struct SSquadMessage {
  char m_acText[SQUAD_MESSAGE_LEN];  // +0x000
  DWORD m_dwId;                      // +0x104
  char m_acFrom[OBJECT_NAME_LEN];    // +0x108 squad name for REQUEST_INVITATION
  char m_acSquad[SQUAD_MESSAGE_SQUAD_LEN];  // +0x148
  bool m_bNotify;   // +0x186 show the "New squad messages" box
  bool m_bShowNow;  // +0x187 show the text in a message box
  BYTE m_byType;    // +0x188 ERequestKind
};

extern bool g_bUpdateAborted;  // 0x5E2EAC

#define ACK_GAME_SERVER 0u
#define ACK_STATION 1u
// The answer to a connect request (handler 0x434F00).
#pragma pack(push, 1)
struct SAckConnect {
  BYTE m_byIndex;          // +0x00
  BYTE m_byType;           // +0x01 ACK_..
  DWORD m_dwNetId;         // +0x02 the own ship's
  int m_iResult;           // +0x06 CONNECT_*
  char m_cConnectParamA;   // +0x0A
  char m_cConnectParamB;   // +0x0B
  BYTE m_byConnectParamC;  // +0x0C
  CGamePlayer m_cPlayer;   // +0x0D
};
#pragma pack(pop)

// A player who is online (0x54 bytes).
struct SOnlinePlayer {
  char m_acName[NAME_LEN];   // +0x00
  DWORD m_dwId;              // +0x20
  char m_acSquad[NAME_LEN];  // +0x24 the squad's name
  int m_iSquad;              // +0x44
  BYTE m_byArena;            // +0x48
  BYTE m_abPaddingA[3];
  unsigned short m_usMinutesOnline;  // +0x4C
  BYTE m_abPaddingB[2];
  BYTE m_byRank;  // +0x50
};

// The start of a download list: the web server's name.
#define HTTP_PORT 80u
#define DOWNLOAD_HOST_LEN 0x80
// An SOCReply as it follows the data of an Outerchange job.
#define OC_REPLY_SIZE 0x22u

// CClientComm::m_iRecvFileState (the first name is in a log text)
#define ceRecvFileStateRequesting 0  // ask the station for its list of files
// a file is asked for, its header is awaited
#define ceRecvFileStateRequested 1
#define ceRecvFileStateReceiving 2  // the file is coming in
#define ceRecvFileStateVerifying 3  // comparing the list with our own files
#define ceRecvFileStateDone 4       // nothing (more) to fetch

// VTABLE: AOA_2_8_0 0x5952F4
class CClientComm : public CAOAComm {
 public:
  CClientComm();                               // 0x432AF0
  virtual ~CClientComm();                      // 0x432C50
  static void __cdecl PingThread(void* pArg);  // 0x432E70
  void SendPings();        // the work of PingThread, expanded there
  void KeepAliveThread();  // the same from 2.9.2 on; the name is in a log text
  void Init(WORD wPort);   // 0x432F30
  virtual void CheckEvents();  // 0x437110
  virtual void RequestTreatiesTo(
      const char* pcSquad);  // 0x4333D0 station request 8
  virtual void RequestTreatiesFrom(
      const char* pcSquad);  // 0x4333F0 station request 9
  virtual void RequestTreatiesWith(
      const char* pcSquad);  // 0x433410 station request 10
#if AOA_VERSION >= AOA_2_8_2
  // Ask for a squad's roster.
  void SendGetSquadRoster(const char* pcSquad);
#else
  virtual void SetSquad(DWORD dwSquad);  // 0x433430 slot 6
#endif
  virtual bool IsPlayerKnown(const char* pcName, DWORD* pdwId);  // 0x434D20
  virtual BYTE GetWhoSentServer(CSockAddr* pcFrom);              // 0x434DE0
  void SendRequestPassword(const char* pcEmail);                 // 0x438A00
  void SendSwitchToAlias(const char* szAlias);                   // 0x438930
  void SetRecvFileState(int iState);
  // Message handlers; the body is in m_cPeer.m_abData.
  void ReceiveTreatiesTo(STreatyRec* pacRecs,
                         unsigned int uCount);  // 0x4361F0 (job 8)
  void ReceiveTreatiesFrom(STreatyRec* pacRecs,
                           unsigned int uCount);  // 0x436380 (job 9)
  void ReceiveTreatiesWith(STreatyRec* pacRecs,
                           unsigned int uCount);  // 0x4364B0 (job 0xA)
  // these two and ReceiveSquadMOTD are named in log texts of 2.3.1
  void ReceiveMOTDPreview();     // 0x436A60 (0x7E)
  void ReceiveMOTD();            // 0x436A70 (0x7F)
  void ReceiveEnterPrivMode();   // 0x436B00
  void ReceiveSquadMgrActive();  // 0x436D20
  void ReceiveSetKinetics();     // 0x436D40
#if AOA_VERSION >= AOA_2_8_2
  void ReceivePlayerAliases();
  void ReceiveRefreshSquadRoster();
  void ReceiveTCPSquadList(SSquadListRecord* psSquads, unsigned int uCount);
  void ReceiveTCPSquadMessages(SSquadMessageRecord* psMessages,
                               unsigned int uCount);
  void ReceiveTCPSquadRoster(SSquadRosterHeader* psSquad,
                             SSquadRosterRecord* psMembers,
                             unsigned int uCount);
#else
  void ReceiveSquad();  // 0x438420
#endif
  void RequestGameServers();  // 0x4389F0
  void ReceiveRunUpdate();    // 0x436B20 deletes the notify and execchk files
  void ReceiveRestart();      // 0x436FD0
  void ReceiveSquadList();    // 0x436C40 (0x88)
  void ReceiveSquadMOTD();    // 0x436CB0 (0x89)
  void ReceiveChangePassword();  // 0x436D60 (0x8E)
  void ReceiveNameList();        // 0x435C10
  void ReceivePlayerInfo();      // 0x436F10
  void ReceiveSetMentorMode();   // 0x436DD0
  void ReceiveDisableObject();   // 0x435740
  void ReceiveEmitSound();       // 0x435A40
  void ReceiveWYSIWIGDamage();   // 0x4353C0
  void ReceiveTargetWindow();    // 0x435CE0
  void ReceiveObjectToTeam();    // 0x4358F0
  void GetRecvProgress(DWORD* pdwFileTotal, DWORD* pdwFileDone, DWORD* pdwRate,
                       DWORD* pdwTotal, DWORD* pdwDone);    // 0x4338F0
  void GetVerifyProgress(DWORD* pdwTotal, DWORD* pdwDone);  // 0x4339A0
  char* GetDataFileText();                                  // 0x4339C0
  void SendOuterchange(const SOCRequest* pcData);
  void SetVessel(const char* pcStr);
  void SetServerAddr(const char* pcHost, int iId);
  int SetLoginServer(const char* pcHost, unsigned short usPort);
  int ConnectToStation(CGamePlayer* pLogin, int iId, char cWithAccount);
  int RequestGameserverConnect(int iServer);
  int GetState(char* pcParamA, char* pcParamB, char* pcParamB2);
  // 0x433ED0, named in a log text of 2.9.2
#if AOA_VERSION >= AOA_2_9_2
  void SendRequestTCPData(const char* pcName, const char* pcPassword, int iType,
                          const SOCRequest* pcData, const void* pvExtra = NULL,
                          unsigned int uExtra = 0u);
#else
  void SendRequestTCPData(const char* pcName, const char* pcPassword,
                          BYTE byType, const SOCRequest* pcData);
#endif
  void SendReportLogData(const char* pcText, unsigned int uLen,
                         DWORD dwKind);  // 0x433E00
  void ReceiveYouDie();                  // 0x4352A0
  bool DoWMCommand(UINT uMsg, WPARAM wParam,
                   LPARAM lParam);  // 0x433760 (WM_STATION_SOCKET)
  void DownloadFile(const char* pcFile, const char* pcHost, const char* pcName,
                    DWORD dwSize, WORD wPort);  // 0x433470
  int ReceiveAckConnect();                      // 0x434F00
  void ReceiveSpawnPowerup();                   // 0x4355D0
  void ReceiveGameserverList(SGameServer* psEntries,
                             unsigned int uCount);  // 0x435F30
  void SetRecvStart(DWORD dwNow) { m_dwRecvStart = dwNow; }
  void ReceiveOnlineGameInfo(struct SOnlinePlayer* psPlayers,
                             unsigned int uCount);  // 0x4365E0
  void ReceiveTCPUpdateMatrix(const char* pcHost, SDownload* psFiles,
                              unsigned int uCount);  // 0x436790
  void ReceiveDirectMessage();  // 0x436B60 (named after SendDirectMessage)
  virtual void ReceivePrivateChat();  // 0x437020
  void ReceiveMissileImpact();        // 0x437700
  virtual void
  ReceiveExtraPacket();  // 0x434080 one packet that the base does not know
  // the inline handlers of the packets that need only a few lines
  void ReceiveLoadObject();
  void ReceiveEnterFlightLoop();
  void ReceiveChangeVessel();
  void ReceiveRemoveSelf();
  void ReceiveRemoveShip();
  void ReceiveCommParam();
  void ReceiveChangeGfx();
  void ReceiveChangeManeuver();
  void ReceiveChangeThrust();
  void ReceiveSelfPosition();
  void ReceiveChangeECM();
  void ReceiveChangeECCM();
  void ReceiveIHit();
  void ReceiveShipReset();
  void ReceiveHangUp();
  void ReceiveMissileManuever();
  void ReceivePlaySound();
  void ReceiveGunGrade();
  void ReceiveSelfPlayerInfo();
  void ReceiveToggleHitBySelf();
  void ReceiveSwapVessel();
  void ReceiveMovePowerupTo();
  void ReceiveSpecMode();
  void ReceiveServerRequestConnectAck();
  void ReceiveSquadReturn();
  void ReceiveHTTPResourceList();
  void ReceiveHTTPStartTransfer();
  void ReceiveAyeAye();
  void ReceiveSetParam();
  void ReceiveUpdateStoredPlayer();
  void ReceiveSetMusicMood();
  void ReceiveCollision();
  void ReceiveMissileLaunch();
  void ReceiveConnectRequest();
  void ReceivePlayersOnlineGameInfo();
  void ReceiveNotifyDetails();
  void ReceiveHitFlag();
  void ReceiveExitPrivMode();
  void ReceiveTransferFlag();
  void ReceiveOCResult();
  void ReceiveSelfShip();
  void ReceiveWingTarget();
  void ReceiveTfcGame();
  void ReceiveSquadTransfer();
  void FreeRecs();                     // the list m_psRecords
  void ReceivePositionUpdate();        // 0x437A00
  void ReceiveMessage();               // 0x437F70
  void ReceiveLoadPlayer();            // 0x438300
  void TranslateDownloadedResource();  // 0x438430
  void SendPositionUpdate();           // 0x437DC0
  void HousekeepResourceSync();        // expanded in CheckEvents
  bool NeedsDownload(const char* pcFile, const char* pcName, DWORD dwCrc,
                     DWORD* pdwSize,
                     WORD* pwOldCrc);  // 0x438AC0
  void TCPConnect(SOCKET hSocket);     // 0x438EC0
  void TCPRead(SOCKET hSocket);        // 0x438FB0
  // from 2.9.2 on:
  void RequestWarpTargets(const char* pcGate);
  // our own character, or NULL
  void SetCharacter(SCharacter* psCharacter);
  SCharacter* GetCharacter();
  void TCPClose(SOCKET hSocket);
  void ReceiveLoadMission();
  // inline handlers of messages and of station jobs
  void ReceiveEnterMissionGroup();
  void ReceiveUnloadMission();
  void ReceiveFlagStatus();
  void ReceivePlayerArena();
  void ReceiveCharacter(SCharacter* psCharacter);
  void ReceiveCharacterList(SCharacterEntry* psEntries, unsigned int uCount);

  void ShutdownTCPBySocket(SOCKET hSocket);  // 0x4397C0

  SStationRequest* FindStationReq(SOCKET hSocket) {
#if AOA_VERSION >= AOA_2_9_2
    if (hSocket == m_sTransfer.m_hSocket) return &m_sTransfer;
#endif
    for (SStationRequest* psReq = m_cStationReqs.GetFirst(); psReq != NULL;
         psReq = m_cStationReqs.GetNext()) {
      if (psReq->m_hSocket == hSocket) return psReq;
    }
    return NULL;
  }
  // Fetch the current file of the download list.
  void DownloadNextFile() {
    g_bUpdateAborted = true;
    DownloadFile(m_cDownloads[m_iDownload].m_acFile, m_acDownloadHost,
                 m_cDownloads[m_iDownload].m_acName,
                 m_cDownloads[m_iDownload].m_dwSize, HTTP_PORT);
  }

  SServerEntry* FindServer(int iId) {
    for (SServerEntry* pEntry = m_psServers; pEntry != NULL;
         pEntry = pEntry->m_psNext) {
      if (pEntry->m_iId == iId) return pEntry;
    }
    return NULL;
  }

  SServerEntry* m_psServers;             // +0xF54
  CGamePlayer* m_pcStationLogin;         // +0xF58
  BYTE* m_pbUnusedBuffer;                // +0xF5C
  char m_cWithAccount;                   // +0xF60 see SendConnectRequest
  char m_cConnectParamA;                 // +0xF61
  char m_cConnectParamB;                 // +0xF62
  BYTE m_byConnectParamC;                // +0xF63
  char m_acVessel[VESSEL_NAME_LEN];      // +0xF64
  CSystemPacker* m_pcPacker;             // +0xF88
  CPackResourceList* m_pcPackResources;  // +0xF8C
  int m_iUnused;                         // +0xF90 -1 at the start
  unsigned int m_uDownloadErrors;        // +0xF94
  // The next file to fetch, and how many the server has. 2.3.1 asked for the
  // list from this file on; nothing reads them any more.
  int m_iDataFile;              // +0xF98
  DWORD m_dwDataFiles;          // +0xF9C
  long m_lFlightWatchdog;       // +0xFA0 when to give up on the flight loop
                                // (FLIGHTLOOPWATCHDOGTIMEOUT)
  SClientCommRec* m_psRecords;  // +0xFA4
  DWORD m_dwUnusedB;            // +0xFA8
  DWORD m_dwConnectError;       // +0xFAC of the last file or job socket
  int m_iRecvFileState;         // +0xFB0 ceRecvFileState..
  DWORD m_dwRecvDone;           // +0xFB4 bytes of the file received so far
  DWORD m_dwRecvTotal;          // +0xFB8 file size
  DWORD m_dwRecvStart;          // +0xFBC tick count at the start
  DWORD m_dwDownloadTotal;      // +0xFC0
  DWORD m_dwDownloadDone;       // +0xFC4 (capped at m_dwDownloadTotal)
  DWORD m_dwDownloadCount;      // +0xFC8 files to fetch
  DWORD m_dwVerifyTotal;        // +0xFCC
  DWORD m_dwVerifyDone;         // +0xFD0
  // +0xFD4 the list comes twice, first to add up the sizes; read up to 2.3.1
  bool m_bCountingFiles;
  bool m_bCountDownload;  // +0xFD5 the file counts toward m_dwDownloadDone
  char m_acHttpRequest[TEXT_LEN];         // +0xFD6
  char m_acDataFile[DATA_FILE_NAME_LEN];  // +0x10D6 the name of the file being
                                          // fetched
  char m_acDataFileText[DATA_FILE_NAME_LEN];  // +0x10EE copy of m_acDataFile
                                              // with '$' as ' '
  char m_acLocalFile[LOCAL_FILE_LEN];         // +0x1106
  char* m_pcHttpHeader;  // +0x1120 the HTTP reply's header (0x1000 bytes)
  char* m_pcRecvBuffer;  // +0x1124 receive buffer (0x2000 bytes)
  char* m_pcJobData;     // +0x1128 what a job got (2.3.1: 0x432600)
  CMutex m_cTcpMutex;    // +0x112C
  // +0x1130 the list has a new client, so the game must start again; read up to
  // 2.3.1
  BYTE m_byNewClient;
  // +0x1131 whether to fillet the data files after the update (see
  // CPackResourceList); read up to 2.3.1
  bool m_bFilletArchives;
  HWND m_hActiveWnd;  // +0x1134 set on WM_ACTIVATE
  int m_iTCPJob;      // +0x1138
  // Whose data the job gets, and the data file for it; read up to 2.3.1.
  char m_acJobName[OBJECT_NAME_LEN];      // +0x113C
  char m_acJobDataFile[OBJECT_NAME_LEN];  // +0x117C
  SGameServer* m_psGameServers;           // +0x11BC
  DWORD m_dwGameServerCount;  // +0x11C0 the entries of m_psGameServers
  bool m_bToStation;          // +0x11C4
  // +0x11C5 what OnLoadStep was told last; never read
  BYTE m_byLoadStep;
  long m_lWatchdog;                // +0x11C8 CLIENTWATCHDOG (1000)
  long m_lGrace;                   // +0x11CC CLIENTGRACE (7000)
  COCHdlr* m_pcOCHdlr;             // +0x11D0
  char m_acRestartText[NAME_LEN];  // +0x11D4
  int m_iNotifyNumber;      // +0x11F4 the last number of notify_state.dat
  bool m_bNotifyAutoLogin;  // +0x11F8 set from notify_state.dat
  bool m_bResumeFlight;     // +0x11F9
  float m_afNotifyPos[PLACE_AXES];  // +0x11FC where the ship was, from
                                    // notify_state.dat
  in_addr m_cNotifyAddr;     // +0x1208 server address from notify_state.dat
  bool m_bRunPings;          // +0x120C
  bool m_bPingsRunning;      // +0x120D
  bool m_bSquadNoticeShown;  // +0x120E
  BYTE m_byPadding;          // +0x120F
  unsigned short m_usStationPort;  // +0x1210 port for station requests
  CIDQueue<SStationRequest> m_cStationReqs;  // +0x1214
  char m_acDownloadHost[DOWNLOAD_HOST_LEN];  // +0x1228
  int m_iDownload;  // +0x12A8 index into m_cDownloads, counting down
  CVarArray<SDownload> m_cDownloads;  // +0x12AC
#if AOA_VERSION >= AOA_2_9_2
  // The station's jobs share one connection, so only one runs at a time.
  SStationRequest m_sTransfer;  // +0x12C4
  CMutex m_cUnusedMutex;        // +0x1464
#endif
};

extern CClientComm* g_pcComm;  // 0x5E3500

#endif
