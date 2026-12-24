// The client's connection to the game servers (AoA_Client_Comm.cpp, around
// 0x432af0-0x437000; class name from its log strings). Object size 0x12c0.
#ifndef CLIENTCOMM_H
#define CLIENTCOMM_H

#include "../AoAIncludeCode/AoAComm.h"
#include "../UtilCode/Str.hpp"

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
    CONNECT_REFUSED = 4,
    CONNECT_BAD_LOGIN = 5,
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

// Window message for the station request sockets (CClientComm::OnSocketMessage).
#define WM_STATION_SOCKET (WM_APP + 0xa)

// Extra data a station request can carry (unknown layout).
struct SStationReqData
{
    BYTE m_abData[0xee];
};

// A request to the station server, sent over its own TCP socket.
struct SStationRequest
{
    SOCKET          m_hSocket;          // +0x00
    DWORD           m_adwUnk04[2];      // +0x04
    DWORD           m_dwState;          // +0x0c 1 = connecting
    DWORD           m_adwUnk10[2];      // +0x10
    char            m_acName[0x3c];     // +0x18
    DWORD           m_dwPlayerId;       // +0x54
    char            m_acPassword[0x40]; // +0x58
    BYTE            m_byType;           // +0x98
    BYTE            m_byPlayerUnk97;    // +0x99
    BYTE            m_abUnk9a[0xc];     // +0x9a
    SStationReqData m_cData;            // +0xa6
};

// One queued request (0x19c bytes).
struct SStationReqNode
{
    SStationRequest  m_cReq;            // +0x000
    int              m_iId;             // +0x194
    SStationReqNode* m_pNext;           // +0x198

};

// The queue of pending station requests.
class CStationReqQueue
{
public:
    CStationReqQueue()
    {
        m_pHead = NULL;
        m_dwUnk08 = 0;
        m_pTail = NULL;
        m_iNextId = 1;
        m_iCount = 0;
    }
    ~CStationReqQueue()
    {
        while (m_pHead != NULL)
        {
            SStationReqNode* pNode = m_pHead;
            SStationReqNode* pNext = pNode->m_pNext;
            delete pNode;
            m_pHead = pNext;
        }
        m_iNextId = 1;
        m_pTail = NULL;
        m_dwUnk08 = 0;
        m_iCount = 0;
    }
    int Add(SStationRequest* pcReq);    // 0x439980 returns the new request's id

    SStationReqNode* m_pHead;           // +0x00
    SStationReqNode* m_pTail;           // +0x04
    DWORD            m_dwUnk08;         // +0x08
    int              m_iNextId;         // +0x0c
    int              m_iCount;          // +0x10
};

// A list the client comm empties with Remove(-1, -1) when it is destroyed
// (unknown contents; 0x14 bytes).
class CClientCommList
{
public:
    CClientCommList()
    {
        m_pHead = NULL;
        m_pTail = NULL;
        m_iUnk08 = 2;
        m_dwUnk0c = 0;
        m_bUnk10 = false;
    }
    ~CClientCommList() { Remove(-1, -1); }
    void Remove(int iA, int iB);        // 0x439a00

    void* m_pHead;                      // +0x00
    void* m_pTail;                      // +0x04
    int   m_iUnk08;                     // +0x08
    DWORD m_dwUnk0c;                    // +0x0c
    bool  m_bUnk10;                     // +0x10
};

// Objects the client comm owns (unknown types, named by their destructors).
class CClientCommF88 { public: ~CClientCommF88(); };   // dtor 0x495f00
class CClientCommF8c
{
public:
    ~CClientCommF8c();                                      // 0x495a20
    void SetNames(char** ppcNames, int iCount);             // 0x495aa0
};
class COCHdlr;                  // Outerchange requests (OCHdlr.hpp)

// A chain of records the client comm frees on shutdown.
struct SClientCommRec
{
    BYTE            m_abUnk00[0x8c];    // +0x00
    SClientCommRec* m_pNext;            // +0x8c
};

class CGameSelf;
class CGameShip;

// The MOTD messages the server sends (0x7e count, 0x7f messages).
class CRemoteMsgQueue
{
public:
    CRemoteMsgQueue();                      // 0x4c2f10
    ~CRemoteMsgQueue();                     // 0x4c2fb0
    CStr GetMessage(int iIndex);            // 0x4c3070
    void SetMessageHasArrived(CStr cText);  // 0x4c3170
    void Clear();

    DWORD m_dwTotal;                    // +0x00 -1 before the first
    CVarArray<CStr> m_cMessages;        // +0x04
};

// One squad treaty as the station sends it (TCP jobs 8, 9 and 0xa).
#pragma pack(push, 1)
struct STreatyRec
{
    char m_acOwnSquad[0x40];            // +0x00
    char m_acOtherSquad[0x40];          // +0x40
    char m_cKind;                       // +0x80 1 War .. 5 Alliance
};
#pragma pack(pop)

// The same treaty as the squad manager keeps it (0x1c bytes).
struct STreaty
{
    CStr m_cOwnSquad;                   // +0x00
    CStr m_cOtherSquad;                 // +0x0c
    int  m_iKind;                       // +0x18
};

// A list of up to 28 names of 20 characters (handler 0x435c10).
#define NAME_LIST_MAX   28
#define NAME_LIST_LEN   20
struct SNameList
{
    BYTE m_byCount;                                 // +0x00
    char m_aacNames[NAME_LIST_MAX][NAME_LIST_LEN];  // +0x01
};

// The player record the station sends after login (handler 0x436f10).
struct SLoginPlayerMsg
{
    BYTE          m_abUnk00[0x20];      // +0x00
    SStationLogin m_sLogin;             // +0x20 also read as the CGamePlayer
};

// An object id and a flag (handler 0x436dd0).
struct SShipFlagMsg
{
    DWORD m_dwNetId;                    // +0x00
    BYTE  m_byFlag;                     // +0x04
};

// Hits by another self ship's gun as the shooter saw them (handler 0x4353c0).
struct SWysiwygDamage
{
    BYTE m_byShooter;                   // +0x00 index into the self ships
    BYTE m_byHits;                      // +0x01
    BYTE m_byGun;                       // +0x02 gun system id
};

// The server moves a ship into an arena target window (handler 0x435ce0).
struct STargetWindow
{
    DWORD m_dwTargetId;                 // +0x00 the ship put in the window
    DWORD m_dwOwnerId;                  // +0x04 whose target it is
    char  m_cStep;                      // +0x08 window step, signed
    char  m_cWindow;                    // +0x09 -1 keeps the current window
    char  m_cMode;                      // +0x0a -1 leaves the ship's mode
};

// A ship plays a sound for everyone in range (handler 0x435a40).
#define EMIT_SOUND_MAX  0x3a
struct SEmitSound
{
    DWORD          m_dwNetId;           // +0x00 the emitting ship
    unsigned short m_usSound;           // +0x04
};

// Enables or disables a dock or resupply object (handler 0x435740).
#define DISABLE_OBJECT_MAX_ID   0x400
#pragma pack(push, 1)
struct SDisableObject
{
    unsigned short m_usId;              // +0x00
    long           m_lMillis;           // +0x02 <0 enables, 0 disables, else disables for this long
};
#pragma pack(pop)

// 0x7f MotdMessage.
struct SMotdMessage
{
    DWORD m_dwIndex;                    // +0x00
    DWORD m_dwCount;                    // +0x04
    char  m_acText[1];                  // +0x08
};

// 0x88 SquadList: a player's squads.
struct SSquadList
{
    DWORD m_dwPlayerId;                 // +0x00
    int   m_iCount;                     // +0x04
    DWORD m_adwSquads[1];               // +0x08 bit 31 marks the active squad
};

// 0x89: a message for the squad manager's list.
// An invitation or solicitation from the server, one of a numbered series
// (CAoAGame::AddInvite / AddSolicitation). Placeholder field names.
struct SSquadInvite
{
    DWORD m_dwIndex;                    // +0x00 "%ld of %ld"
    DWORD m_dwTotal;                    // +0x04
    DWORD m_dwId;                       // +0x08
    char  m_szName[0x40];               // +0x0c
    bool  m_bSeen;                      // +0x4c cleared when added
};

// The body of a squad note (packet 0x0e) as the squad manager fills it in;
// the comm object copies it after its own header. 0x1d2 bytes.
struct SSquadNotePacket
{
    BYTE  m_abUnk00[0xa];               // +0x000 filled in by the comm object
    char  m_acTo[0x20];                 // +0x00a
    char  m_acFrom[0x20];               // +0x02a
    char  m_acText[0x188];              // +0x04a
};

struct SSquadMessage
{
    char  m_acText[0x104];              // +0x000
    DWORD m_dwId;                       // +0x104
    char  m_acArgA[0x40];               // +0x108 squad name for type 1
    char  m_acArgB[0x3e];               // +0x148
    bool  m_bNotify;                    // +0x186 show the "New squad messages" box
    bool  m_bShowNow;                   // +0x187 show the text in a message box
    BYTE  m_byType;                     // +0x188 0 note, 1 invitation, 2 join request
};

// 0x9d SwitchToAlias: use another handle of the account.
#define PACKET_SWITCH_TO_ALIAS 0x9d
#pragma pack(push, 1)
struct SSwitchToAlias
{
    char  m_acHandle[0x1be];            // +0x000
    DWORD m_dwRecord;                   // +0x1be the own player record's +0x2e
};
#pragma pack(pop)

// 0x8e: the reply to a password change.
struct SChangePasswordReply
{
    BYTE  m_abUnk00[0x25];
    char  m_acPassword[0x21];           // +0x25 the new password
    bool  m_bOk;                        // +0x46
};

class CClientComm : public CAoAComm
{
public:
    CClientComm();                                              // 0x432af0
    virtual ~CClientComm();                                     // 0x432c50
    static void __cdecl PingThread(void* pArg);                 // 0x432e70
    void Init(WORD wPort);                                      // 0x432f30 (placeholder name)
    virtual void RequestTreatiesTo(const char* pcSquad);                 // 0x4333d0 station request 8
    virtual void RequestTreatiesFrom(const char* pcSquad);                 // 0x4333f0 station request 9
    virtual void RequestTreatiesWith(const char* pcSquad);                 // 0x433410 station request 10
    virtual void SetSquad(DWORD dwSquad);                       // 0x433430 slot 6 (placeholder name)
    virtual bool IsPlayerKnown(DWORD dwId, DWORD* pdwId);       // 0x434d20
    virtual BYTE GetWhoSentServer(CSockAddr* pcFrom);           // 0x434de0
    void SendRemoveRequest(DWORD dwId);                         // 0x48af30 (placeholder name)
    void Fn48af90();                                            // 0x48af90 the own squad changed
    void RequestPassword(const char* pcEmail);                  // 0x438a00
    void Unknown48b5f0(int iArg);                               // 0x48b5f0 (6 after a gunshot hit)
    void RequestResupply(CGameSelf* pcSelf, const char* pcCenter);   // 0x48c3e0 (placeholder name)
    void SendShipRemoved(BYTE ucSelf, unsigned short usShip);           // 0x48b980 (placeholder name)
    // log text: "::SendSpecMode"
    void SendSpecMode(BYTE bySelf, bool bOn, DWORD dwTargetId, CGameShip* pcShip);     // 0x48bcf0
    void SendShipKilled(int iArg, CGameShip* pcShip);           // 0x48bc80 (placeholder name)
    void SystemMessage(const char* szMsg, BYTE ubTo);           // 0x48b650
    void AttentionMessage(const char* szMsg, BYTE ubTo);        // 0x48b800
    void Fn48cea0(DWORD dwNetId, int iArg2, int iArg3, int iArg4, float fX, float fY, float fZ);  // 0x48cea0
    void SendIHaveDied(DWORD dwKiller);                         // 0x489610 (log text "CAOAComm::SendIHaveDied")
    // Logs "WARNING CAOAComm::SendSetMentorMode" when self ucSelf has no peer.
    void SendSetMentorMode(BYTE ucSelf, DWORD dwNetId, bool bOn);   // 0x48c150
    // Logs "WARNING CAOAComm::SendSpawnMentor" when self ucSelf has no peer (placeholder parameter names).
    void SendSpawnMentor(BYTE ucSelf, const char* pcName, const char* pcType, DWORD dwArg3,
                         DWORD dwArg4, DWORD dwArg5);   // 0x48c1d0
    // Tells self iSelf's peer that object usId changed its dormant state (placeholder).
    void SendObjectDormant(int iSelf, unsigned short usId, int iState);   // 0x48a080
    void SwitchHandle(const char* pcHandle);                    // 0x438930
    // Squad station requests (names from their log strings; the B/C copies
    // reuse another function's log string, so their purpose is unconfirmed).
    void SendGetSquadRecord(DWORD dwSquad);                                  // 0x48a120
    void SendInviteToSquad(const char* pcHandle, const char* pcSquad);       // 0x48a220
    void SendUnInviteToSquad(const char* pcHandle, const char* pcSquad);     // 0x48a2e0
    void SendAcceptInvitation(const char* pcHandle, const char* pcSquad);    // 0x48a3a0
    void SendAcceptInvitationB(const char* pcHandle, const char* pcSquad);   // 0x48a460
    void SetSquadLeader(const char* pcHandle, const char* pcSquad);          // 0x48a520
    void SendSquadNote(struct SSquadNotePacket* psNote);                     // 0x48a5e0 packet 0x0e
    void SendPurgeSquad(const char* pcSquad);                                // 0x48a650
    void SendRetireSquad(const char* pcSquad);                               // 0x48a6f0
    void SendLeaveSquad(const char* pcHandle, const char* pcSquad);          // 0x48a790
    void SendRemovePlayerFromSquad(const char* pcHandle, const char* pcSquad);   // 0x48a850
    void SendSolicitInvitation(const char* pcHandle, const char* pcSquad);   // 0x48a910
    void SendUnSolicitInvitation(const char* pcHandle, const char* pcSquad); // 0x48a9d0
    void SendDenySolicitation(const char* pcHandle, const char* pcSquad);    // 0x48aa90
    void SendRemovePlayerFromSquadB(const char* pcName);                     // 0x48ab50
    void SendRemovePlayerFromSquadC(const char* pcName);                     // 0x48abf0
    // Ask the server for the name and rank of player dwId.
    void SendRequestNotifyDetails(DWORD dwId);                               // 0x48c6e0
    void SendRequestSquadList(const char* pcName);                           // 0x48ac90
    void SendRequestSearchOfPlayerName(const char* pcName);                  // 0x48ad30
    void SendChangeMySquad(const char* pcHandle, const char* pcSquad);       // 0x48add0
    void SendRequestSearchOfSquadName(const char* pcName);                   // 0x48ae90
    void SendDenyAllInvites(const char* pcHandle, const char* pcSquad);      // 0x48b340
    void SendDenyAllInvitesB(const char* pcName);                            // 0x48b400
    void SendDenyAllInvitesC(const char* pcName);                            // 0x48b4a0
    // All three log "SendProposeSquadTreaty"; the forwarders' callers tell them apart.
    void SendTreatyAction(const char* pcSquad, char* pcOther, int iAction);  // 0x48b000
    void SendTreatyReply(const char* pcSquad, char* pcOther, int iType);     // 0x48b0d0
    void SendProposeSquadTreaty(const char* pcSquad, char* pcOther, int iType);  // 0x48b1a0
    void SendMakeDeputy(char* pcHandle, const char* pcSquad, int iRank);     // 0x48b270 sets any rank
    void SetRecvFileState(int iState);
    // Message handlers (placeholder names); the body is in m_cPeer.m_abData.
    void ReceiveTreatiesTo(STreatyRec* pacRecs, unsigned int uCount);    // 0x4361f0 (job 8)
    void ReceiveTreatiesFrom(STreatyRec* pacRecs, unsigned int uCount);  // 0x436380 (job 9)
    void ReceiveTreatiesWith(STreatyRec* pacRecs, unsigned int uCount);  // 0x4364b0 (job 0xa)
    void ReceiveMotdCount();                                    // 0x436a60 (0x7e)
    void ReceiveMotdMessage();                                  // 0x436a70 (0x7f)
    void ReceiveEnterPrivMode();                                // 0x436b00
    void ReceiveSquadMgrActive();                               // 0x436d20
    void ReceiveShipListMsg();                                  // 0x436d40
    void ReceiveSquad();                                        // 0x438420
    void SendRequest5();                                        // 0x4389f0
    void ReceiveUnk436b20();                                    // 0x436b20 deletes the notify and execchk files
    void ReceiveUnk436fd0();                                    // 0x436fd0
    void ReceiveSquadList();                                    // 0x436c40 (0x88)
    void ReceiveSquadMessage();                                 // 0x436cb0 (0x89)
    void ReceiveChangePassword();                               // 0x436d60 (0x8e)
    void ReceiveNameList();                                     // 0x435c10
    void ReceivePlayerInfo();                                   // 0x436f10
    void ReceiveShipFlag();                                     // 0x436dd0
    void ReceiveDisableObject();                                // 0x435740
    void ReceiveEmitSound();                                    // 0x435a40
    void ReceiveWYSIWIGDamage();                                // 0x4353c0
    void ReceiveTargetWindow();                                 // 0x435ce0
    void ReceiveObjectToTeam();                                 // 0x4358f0
    void GetRecvProgress(DWORD* pdwTotal, DWORD* pdwDone, DWORD* pdwRate,
                         DWORD* pdwA, DWORD* pdwB);             // 0x4338f0
    void GetUnkFcc(DWORD* pdwA, DWORD* pdwB);                   // 0x4339a0
    char* GetUnk10ee();                                         // 0x4339c0
    void SendCommand3(const SStationReqData* pcData);
    void SetUnkf64(const char* pcStr);
    void SetServerAddr(const char* pcHost, int iId);
    int  SetLoginServer(const char* pcHost, unsigned short usPort);
    int  ConnectToStation(SStationLogin* pLogin, int iId, char cMode);
    int  RequestGameserverConnect(int iServer);
    int  GetState(char* pcA, char* pcB, char* pcC);
    void Send(const char* pcName, const char* pcPassword, BYTE byType, const SStationReqData* pcData); // 0x433ed0
    void SendInfo(const char* pcText, unsigned int uLen, DWORD dwArg);   // 0x433e00 ("SendReportLogData")
    void ReceiveYouDie();                                       // 0x4352a0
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
    BYTE*          m_pUnkf5c;               // +0xf5c
    char           m_cMode;                 // +0xf60
    char           m_cUnkf61;               // +0xf61
    char           m_cUnkf62;               // +0xf62
    BYTE           m_bUnkf63;               // +0xf63
    char           m_acUnkf64[0x24];        // +0xf64
    CClientCommF88* m_pUnkf88;             // +0xf88
    CClientCommF8c* m_pUnkf8c;             // +0xf8c
    BYTE           m_abUnkf90[0x14];        // +0xf90
    SClientCommRec* m_pUnkfa4;             // +0xfa4
    BYTE           m_abUnkfa8[8];           // +0xfa8
    int            m_iRecvFileState;        // +0xfb0
    DWORD          m_dwRecvDone;            // +0xfb4 bytes of the file received so far
    DWORD          m_dwRecvTotal;           // +0xfb8 file size
    DWORD          m_dwRecvStart;           // +0xfbc tick count at the start
    DWORD          m_dwUnkfc0;              // +0xfc0
    DWORD          m_dwUnkfc4;              // +0xfc4 (capped at m_dwUnkfc0)
    BYTE           m_abUnkfc8[4];           // +0xfc8
    DWORD          m_dwUnkfcc;              // +0xfcc
    DWORD          m_dwUnkfd0;              // +0xfd0
    bool           m_bUnkfd4;               // +0xfd4
    BYTE           m_abUnkfd5[0x101];       // +0xfd5
    char           m_acUnk10d6[0x18];       // +0x10d6
    char           m_acUnk10ee[0x32];       // +0x10ee copy of m_acUnk10d6 with '$' as ' '
    BYTE*          m_pUnk1120;              // +0x1120
    BYTE*          m_pUnk1124;              // +0x1124
    BYTE           m_abUnk1128[4];          // +0x1128
    CMutex         m_cMutex112c;            // +0x112c
    BYTE           m_bUnk1130;              // +0x1130
    bool           m_bUnk1131;              // +0x1131
    BYTE           m_abUnk1132[2];          // +0x1132
    HWND           m_hActiveWnd;            // +0x1134 set on WM_ACTIVATE
    BYTE           m_abUnrecovered1[0x84];  // +0x1138
    SGameServer*   m_pGameServers;          // +0x11bc
    DWORD          m_dwUnk11c0;             // +0x11c0
    bool           m_bToStation;            // +0x11c4
    BYTE           m_abUnk11c5[3];          // +0x11c5
    DWORD          m_dwUnk11c8;             // +0x11c8 1000
    DWORD          m_dwUnk11cc;             // +0x11cc 7000
    COCHdlr* m_pcOCHdlr;                   // +0x11d0
    char           m_acUnk11d4[0x24];       // +0x11d4
    bool           m_bNotifyAutoLogin;      // +0x11f8 set from notify_state.dat
    bool           m_bUnk11f9;              // +0x11f9
    BYTE           m_abUnrecovered4[0x0e];  // +0x11fa
    in_addr        m_cNotifyAddr;           // +0x1208 server address from notify_state.dat
    bool           m_bUnk120c;              // +0x120c
    bool           m_bUnk120d;              // +0x120d
    bool           m_bUnk120e;              // +0x120e
    BYTE           m_byUnk120f;             // +0x120f
    unsigned short m_usStationPort;         // +0x1210 port for station requests
    CStationReqQueue m_cStationReqs;        // +0x1214
    BYTE           m_abUnrecovered5[0x84];  // +0x1228
    CClientCommList m_cUnk12ac;             // +0x12ac

    static CClientComm* s_pThis;            // 0x5e2ea4
};

extern CClientComm* g_pClientComm;                   // 0x5e3500

#endif
