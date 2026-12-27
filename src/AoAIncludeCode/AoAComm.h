// The game's connection base (AoAIncludeCode, ctor 0x486f90, vtable 0x59d180).
// CClientComm derives from it. Class and member names are placeholders.
#ifndef AOACOMM_H
#define AOACOMM_H

#include "Comm.hpp"
#include "SockAddr.hpp"
#include "Mutex.hpp"
#include "VarArray.hpp"

// Login request sent to a station server (0x19e bytes; built by the login
// dialog, copied by CClientComm::ConnectToStation).
struct SStationLogin
{
    char m_acName[0x14];            // +0x00 handle (e-mail for a new account)
    char m_acPassword[0x13];        // +0x14
    BYTE m_abUnk27[0x3b];           // +0x27
    char m_acPassword2[0x13];       // +0x62 password of a newly created account
    BYTE m_abUnk75[3];              // +0x75
    bool m_bNewHandle;              // +0x78 handle chosen in the handle dialog
    bool m_bNewAccount;             // +0x79 account details entered
    bool m_bRelogin;                // +0x7a login details re-entered
    BYTE m_abUnk7b[0x21];           // +0x7b
    char m_acFirstName[0x20];       // +0x9c
    char m_acLastName[0x20];        // +0xbc
    char m_acEmail[0x3c];           // +0xdc
    BYTE m_abUnk118[0x86];          // +0x118
};

// What the account form collects (0x102 bytes; the strings' names are guesses).
struct SAccountInfo
{
    char m_acText0[0x40];               // +0x00 IDC_ACCOUNT_TEXT0
    char m_acText1[0x40];               // +0x40
    char m_acText2[0x40];               // +0x80
    bool m_bCheck0;                     // +0xc0
    bool m_bCheck1;                     // +0xc1
    char m_acProcessor[0x20];           // +0xc2
    char m_acVideoCard[0x20];           // +0xe2
};

// Packet type 0x20: report-log text for the server.
#define PACKET_REPORT_LOG 0x20
#pragma pack(push, 1)
struct SReportLogMsg
{
    WORD  m_wLen;                   // +0x0
    DWORD m_dwArg;                  // +0x2
    char  m_acText[0x1f0 - 6];      // +0x6
};
#pragma pack(pop)

// Things the comm object does from time to time (the names of their periods in
// the parameter table; see CClientComm::Init).
enum
{
    EVENT_CHECK_WATCHDOGS = 1,
    EVENT_RETRY_MESSAGES = 2,
    EVENT_UPDATE_POSITIONS = 3,
    EVENT_ZERO_OUT_OF_RANGE = 4,
    EVENT_RESET_COMM_STATS = 5,
    EVENT_CLEAR_INCOMING_DAMAGE = 6,
    EVENT_COMPUTE_EW = 7,
    EVENT_CHECK_MISSILE_LOCKS = 8,
    EVENT_REFRESH_WORLD_INTERNALS = 9,
    EVENT_SEND_SCORE_INFO = 14,
    EVENT_REQUEST_NOTIFY_LIST = 15,
    EVENT_CLIENT_PING_STATION = 16,
    EVENT_CHECK_BOUNTY_DIST = 20,
    EVENT_PROPAGATE_DELAYED_FIRE = 21,
    EVENT_REQUEST_GAME_SERVER_LIST = 23,
    EVENT_COUNT = 26
};

class CRemoteXmitHdlr;
class IChatListener;
class CGameSelf;
class CGameShip;
class CGamePlayer;
class CTeam;
class CStr;
struct SChatLineMsg;
struct SSquadNotePacket;
struct SObjectMissile;

// A packet that is sent again until the other side confirms it (0x20 bytes).
struct SRetryPacket
{
    SRetryPacket()
    {
        m_psNext = NULL;
        m_pcPacket = new CSockAddr;
        m_bAlways = false;
    }
    ~SRetryPacket();                // 0x486f70

    DWORD         m_dwId;           // +0x00
    CSockAddr*    m_pcPacket;       // +0x04 the id and the packet's own type are added to its body
    SRetryPacket* m_psNext;         // +0x08
    BYTE          m_ucSelf;         // +0x0c the self ship whose peer it goes to
    DWORD         m_dwUnk10;        // +0x10
    DWORD         m_dwAddr;         // +0x14
    BYTE          m_byType;         // +0x18
    bool          m_bAlways;        // +0x19 also while the self ship is not connected (the station)
    DWORD         m_dwUnk1c;        // +0x1c
};

// The squads whose records were asked for.
struct SSquadQuery
{
    char  m_acUnk00[0x40];          // +0x00
    DWORD m_dwSquad;                // +0x40
};
struct SSquadQueryNode
{
    SSquadQueryNode() { m_pNext = NULL; }

    SSquadQuery      m_sQuery;      // +0x00
    int              m_iId;         // +0x44
    SSquadQueryNode* m_pNext;       // +0x48
};
class CSquadQueryList               // like CStationReqQueue
{
public:
    CSquadQueryList()
    {
        m_pHead = NULL;
        m_pCur = NULL;
        m_pTail = NULL;
        m_iNextId = 1;
        m_iCount = 0;
    }
    ~CSquadQueryList();                 // 0x48d330
    void Clear()
    {
        while (m_pHead != NULL)
        {
            SSquadQueryNode* pNext = m_pHead->m_pNext;
            SSquadQueryNode* pNode = m_pHead;
            delete pNode;
            m_pHead = pNext;
        }
        m_iNextId = 1;
        m_pTail = NULL;
        m_pCur = NULL;
        m_iCount = 0;
    }
    int Add(SSquadQuery* psQuery);      // 0x48d370 returns the new entry's id

    SSquadQuery* GetFirst()
    {
        m_pCur = m_pHead;
        return (SSquadQuery*)m_pCur;
    }
    SSquadQuery* GetNext()
    {
        if (m_pCur != NULL)
            m_pCur = m_pCur->m_pNext;
        if (m_pCur == NULL)
            return NULL;
        return &m_pCur->m_sQuery;
    }

    SSquadQueryNode* m_pHead;           // +0x00
    SSquadQueryNode* m_pTail;           // +0x04
    SSquadQueryNode* m_pCur;            // +0x08 GetFirst/GetNext
    int              m_iNextId;         // +0x0c
    int              m_iCount;          // +0x10
};

// How often the parts of a position update go out depends on the range to the
// player who gets them.
#define UPDATE_RANGES 7

// VTABLE: AOA_2_8_0 0x59d180
class CAoAComm : public CComm
{
public:
    class CRemoteMsgQueue* GetMsgQueue() { return m_pcMsgQueue; }
    class CSquadMgr* GetSquadMgr() { return m_pSquadMgr; }
    CAoAComm();                                                 // 0x486f90
    virtual ~CAoAComm();                                        // 0x487240
    void Init(WORD wPort);                                      // 0x4876a0 (placeholder name)
    virtual void Poll() = 0;                                    // slot 2, body 0x488e40
    virtual void RequestTreatiesTo(const char* pcSquad) {}      // slot 3
    virtual void RequestTreatiesFrom(const char* pcSquad) {}    // slot 4
    virtual void RequestTreatiesWith(const char* pcSquad) {}    // slot 5
    virtual void SetSquad(DWORD dwSquad) {}                     // slot 6 (placeholder name)
    virtual bool IsPlayerKnown(const char* pcName, DWORD* pdwId);       // slot 7, 0x4886f0
    virtual void Unknown8() {}                                  // after a packet that came with an id
    virtual void Unknown9() {}                                  // a retried packet was confirmed
    virtual int  Unknown10(int iA, int iB) { return 0; }        // 0x435280
    virtual void Unknown11() {}
    virtual void ReceivePrivateChat() {}                         // a chat text for the flight scene came
    // Which of the own ships a packet came from; 0xff for an unknown sender.
    virtual BYTE GetWhoSentServer(CSockAddr* pcFrom) = 0;       // slot 13
    virtual void Unknown14();                                   // 0x4889b0
    virtual void BouncePing();                                  // 0x489750
    virtual bool IsBanned(DWORD dwAddr) { return false; }       // 0x435290
    void AddListener(CRemoteXmitHdlr* pListener);                 // 0x48d100
    void RemoveListener(CRemoteXmitHdlr* pListener);              // 0x48d240
    void AddChatListener(IChatListener* pListener);             // 0x487470
    void RemoveChatListener(IChatListener* pListener);          // 0x4875b0

    // Sending. SendRetry sends a packet again and again until it is confirmed.
    void SendToPeer(CSockAddr* pcPacket, bool bKeepBody);       // 0x4883f0 (placeholder name)
    void SendRetry(CSockAddr* pcPacket, BYTE ucSelf, bool bAlways);     // 0x488450
    void SendToPeer(CSockAddr* pcPacket, unsigned int uSize, BYTE byType, bool bKeepBody);      // 0x4895a0
    void SendRetry(CSockAddr* pcPacket, unsigned int uSize, BYTE byType, BYTE ucSelf, bool bAlways)
    {
        pcPacket->SetSize(uSize);
        pcPacket->SetType(byType);
        SendRetry(pcPacket, ucSelf, bAlways);
    }
    void RetryMessages();                                       // 0x488cf0 (placeholder name)
    void ZeroOutOfRange();                                      // 0x489860 (placeholder name)

    SRetryPacket* GetRetries() { return m_psRetries; }
    // expanded in Poll
    void SendConfirm(CSockAddr* pcPacket, DWORD dwId);
    void SendConfirm(DWORD dwId);
    void ReceiveRatings();
    void ReceiveShiftScore();
    void ReceiveHaveDied();
    void ReceiveEWEffect();
    void ReceiveMissilePredict();
    void ReceiveECMEffect();
    void ReceiveMissileFactors();
    void ReceiveTurretGroupStatus();
    void ReceiveSolicitation();
    void ReceiveInvite();
    void ReceiveSquadRoster();
    void ReceiveRemoteXmit();
    void ReceiveToggleInvulnerable();
    void ReceiveNewSquadLeader();
    void ReceiveObjectFlag();
    void ReceiveRemoveObjects();
    void ReceiveMessageBox();
    void ReceiveHandleMissing();
    void ReceiveToggleRetryInterface();
    void ReceiveLoadTune();
    void ReceivePing();                                         // 0x489900 (placeholder name)
    void ReceiveStationChat();                                  // 0x48ca40 (placeholder name)
    void SetNextEvent(BYTE byEvent);                            // 0x48b5f0 (placeholder name)
    void ClearEvent(BYTE byEvent);                              // 0x48b630 (placeholder name)

    // Connecting.
    void SetTimeout(DWORD dwMs);                                // 0x4899a0
    int  Connect(SStationLogin* pLogin, CSockAddr* pAddr, char cMode);  // 0x4899d0 (log "SendConnectRequest")
    void SetServerHost(const char* pcHost);                     // 0x4889d0
    void RunOffline();                                          // 0x488a10
    void BeginConnect();                                        // 0x488c70
    void EndConnect();                                          // 0x488cb0
    void StartStation();                                        // 0x48ba50 (log "SendPacketBeginSerialLoad")
    void SendKeepAlive(BYTE ucSelf, int eAlive);                // 0x488070
    void SendImQuitting(BYTE ucSelf, int iReason);              // 0x489d10
    void SendReportAttemptGameserverConnect(DWORD dwServer, BYTE bOk);  // 0x48c780
    void SendStationPing();                                     // 0x48c950 (placeholder name)

    // The account.
    void UpdateAccount(const char* pcName, const char* pcPassword, BYTE bNew);  // 0x48c2c0 (log "SendRequestHandleAttach")
    void CancelAccount(struct SAccountInfo* pInfo);             // 0x48c4c0
    void ChangePassword(DWORD dwId, const char* pcOld, const char* pcNew);      // 0x48ce00
    char* GetChatText();                                        // 0x48d0f0
    void SendChat(DWORD dwFrom, const char* pcText, BYTE bArg); // 0x48cfa0 (log "SendChatTextToStation")
    void Unknown565840(int iSelf, int iState);  // 0x565840 empty, folded (placeholder name)
    void SetCommParam(int iId, float fValue);   // 0x565840 empty, folded (placeholder name)
    void SendGetMOTDList();                                     // 0x48bef0
    void SendDeleteMOTD(DWORD dwIndex);                         // 0x48bf40 (placeholder name)
    void SendAddMOTD(const char* pcText);                       // 0x48bf90
    void SendRenumberMOTD();                                       // 0x48c040 (placeholder name)
    void SendRequestNotifyDetails(DWORD dwId);                  // 0x48c6e0 the name and rank of a player

    // The game.
    void RequestNewShipLoad(const char* pcShip);                // 0x488180
    // ucSelf 0xff: to all of them
    void SendImpactMissile(BYTE ucSelf, CGameShip* pcMissile, CGameShip* pcObj, BYTE bTarget);   // 0x488230
    void SendHitPowerup(DWORD dwNetId);                         // 0x488680
    // whether the terrain is loaded, to the server or to every player (placeholder name)
    void SendTerrainLoaded(BYTE bLoaded);                       // 0x488700
    void SendIHaveDied(DWORD dwKiller);                         // 0x489610
    void SendHitFlag(BYTE ucSelf, DWORD dwNetId, BYTE bOn, DWORD dwSelfId);     // 0x4896a0
    void SendRemoteCommand(const char* pcA, const char* pcB, BYTE ucTo);        // 0x489b00 (placeholder name)
    void SendCollisionKtx(BYTE ucSelf, DWORD dwNetIdS, DWORD dwNetIdT, const struct _D3DVECTOR* pvVelocity);   // 0x489c80
    void SendEmitSound(BYTE ucSelf, DWORD dwNetId, unsigned short usSound);     // 0x489fd0
    void SendDisableObject(BYTE ucSelf, unsigned short usId, long lMillis);     // 0x48a080
    void SendChatLine(SChatLineMsg* psMsg, BYTE ucSelf);        // 0x48b540 (placeholder name)
    void SystemMessage(const char* szMsg, BYTE ubTo);           // 0x48b650
    void AttentionMessage(const char* szMsg, BYTE ubTo);        // 0x48b800
    void SendRemoveObject(BYTE ucSelf, unsigned short usShip);  // 0x48b980
    void SendFireMissile(SObjectMissile* psMissile, BYTE ucSelf);       // 0x48bab0
    // Tells it which turrets work now, and for whom (placeholder name).
    void SendTurretStatus(BYTE ucSelf, DWORD* pdwTurrets, DWORD dwDormant, CTeam* pcTeam);       // 0x48bb40
    // asks for the target of the next (1) or previous (-1) wingman (placeholder name)
    void AskWingmanTarget(BYTE ucSelf, DWORD dwTarget, char cStep);     // 0x48bc10
    void SendShipKilled(BYTE ucSelf, CGameShip* pcShip);        // 0x48bc80 (placeholder name)
    void SendSpecMode(BYTE bySelf, BYTE bOn, DWORD dwTargetId, CGameShip* pcWhoIsSpeccing);      // 0x48bcf0
    void SendRemotePassword(BYTE ucSelf, const char* pcName, DWORD dwA, DWORD dwB);      // 0x48bdd0 (placeholder name)
    void SendRemoteLogout(BYTE ucSelf, DWORD dwArg);                   // 0x48be80 (placeholder name)
    void SendDirectMessage(BYTE ucSelf, DWORD dwFromId, DWORD dwUnk04, CStr* pcText);   // 0x48c090
    void SendSetMentorMode(BYTE ucSelf, DWORD dwNetId, BYTE bOn);       // 0x48c150
    void SendSpawnMentor(BYTE ucSelf, const char* pcName, const char* pcType, float fX,
                         float fY, float fZ);                   // 0x48c1d0 (log "SendSpawnMentorAI")
    void SendQuitToStation(CGameSelf* pcSelf, const char* pcCenter);    // 0x48c3e0
    void RequestObject(BYTE byWho, WORD wId, BYTE ucSelf);      // 0x48c510 (placeholder name)
    void SendRequestStats(BYTE ucSelf, BYTE byWho);             // 0x48c580
    void SendPlayerInfo(WORD wSelf, WORD wWho, CGamePlayer* pcPlayer);  // 0x48c660 (placeholder name)
    void SendRequestCustomConfigByPlayer(DWORD dwSelf, DWORD dwWho);    // 0x48c7e0
    void SendRequestCustomConfig(DWORD dwSelf, DWORD dwConfig, const char* pcShip);     // 0x48c880
    // Tells a connected self ship's client of pcShip.
    bool SendLoadObject(BYTE ucSelf, CGameShip* pcShip, BYTE bTarget);  // 0x48cb40
    void SendTransferFlag(DWORD dwFlag, DWORD dwHolder, BYTE bShow, BYTE bToTeam, float fX, float fY, float fZ);  // 0x48cea0 (placeholder name)

    // Squad requests to the station (names from their log strings; the B/C copies
    // reuse another function's log string, so their purpose is unconfirmed).
    void SendGetSquadRecord(DWORD dwSquad);                                  // 0x48a120
    void SendInviteToSquad(const char* pcHandle, const char* pcSquad);       // 0x48a220
    void SendUnInviteToSquad(const char* pcHandle, const char* pcSquad);     // 0x48a2e0
    void SendAcceptInvitation(const char* pcHandle, const char* pcSquad);    // 0x48a3a0
    void SendAcceptInvitationB(const char* pcHandle, const char* pcSquad);   // 0x48a460
    void SetSquadLeader(const char* pcHandle, const char* pcSquad);          // 0x48a520
    void SendSquadNote(SSquadNotePacket* psNote);                            // 0x48a5e0
    void SendPurgeSquad(const char* pcSquad);                                // 0x48a650
    void SendRetireSquad(const char* pcSquad);                               // 0x48a6f0
    void SendLeaveSquad(const char* pcHandle, const char* pcSquad);          // 0x48a790
    void SendRemovePlayerFromSquad(const char* pcHandle, const char* pcSquad);   // 0x48a850
    void SendSolicitInvitation(const char* pcHandle, const char* pcSquad);   // 0x48a910
    void SendUnSolicitInvitation(const char* pcHandle, const char* pcSquad); // 0x48a9d0
    void SendDenySolicitation(const char* pcHandle, const char* pcSquad);    // 0x48aa90
    void SendRemovePlayerFromSquadB(const char* pcName);                     // 0x48ab50
    void SendRemovePlayerFromSquadC(const char* pcName);                     // 0x48abf0
    void SendRequestSquadList(const char* pcName);                           // 0x48ac90
    void SendRequestSearchOfPlayerName(const char* pcName);                  // 0x48ad30
    void SendChangeMySquad(const char* pcHandle, const char* pcSquad);       // 0x48add0
    void SendRequestSearchOfSquadName(const char* pcName);                   // 0x48ae90
    void SendRemoveRequest(DWORD dwId);                                      // 0x48af30 (placeholder name)
    void SendRequestSquadListByPlayer();                                     // 0x48af90
    // All three log "SendProposeSquadTreaty"; the forwarders' callers tell them apart.
    void SendTreatyAction(const char* pcSquad, char* pcOther, int iAction);  // 0x48b000
    void SendTreatyReply(const char* pcSquad, char* pcOther, int iType);     // 0x48b0d0
    void SendProposeSquadTreaty(const char* pcSquad, char* pcOther, int iType);  // 0x48b1a0
    void SendMakeDeputy(char* pcHandle, const char* pcSquad, int iRank);     // 0x48b270 sets any rank
    void SendDenyAllInvites(const char* pcHandle, const char* pcSquad);      // 0x48b340
    void SendDenyAllInvitesB(const char* pcName);                            // 0x48b400
    void SendDenyAllInvitesC(const char* pcName);                            // 0x48b4a0

    void RemoveRetry(DWORD dwId)
    {
        SRetryPacket* psPrev = NULL;
        for (SRetryPacket* psPacket = m_psRetries; psPacket != NULL; psPacket = psPacket->m_psNext)
        {
            if (psPacket->m_dwId == dwId)
            {
                if (psPrev != NULL)
                    psPrev->m_psNext = psPacket->m_psNext;
                else
                    m_psRetries = m_psRetries->m_psNext;
                delete psPacket;
                return;
            }
            psPrev = psPacket;
        }
    }

    CSimpleVarArray<IChatListener*> m_cChatListeners;    // +0x338 (AddChatListener)
    int              m_iState;              // +0x34c connect result (10 = pending)
    CSockAddr        m_cPeer;               // +0x350
    BYTE             m_bySender;            // +0x8b8 GetWhoSentServer's last answer
    BYTE             m_abUnk8b9[3];
    CGameSelf*       m_pcSender;            // +0x8bc
    CGameSelf*       m_pcDefaultSender;     // +0x8c0
    DWORD            m_adwNextEvent[EVENT_COUNT];   // +0x8c4 when each event is due
    long             m_alEventPeriod[EVENT_COUNT];  // +0x92c ms, -1 for never
    SOCKET           m_hSocket;             // +0x994
    // Milliseconds between the parts of position updates (UPDATE_*), by range.
    int*             m_apiIntervals[UPDATE_RANGES];     // +0x998
    int*             m_apiIntervals2[UPDATE_RANGES];    // +0x9b4 the same for other kinds of
    int*             m_apiIntervals3[UPDATE_RANGES];    // +0x9d0 players (unknown which)
    int*             m_apiIntervals4[UPDATE_RANGES];    // +0x9ec
    BYTE             m_abUnka08[0x64];      // +0xa08
    DWORD            m_dwTimeout;           // +0xa6c tick count
    DWORD            m_dwUnka70;            // +0xa70 when to ask again
    CSockAddr*       m_pcPeerAddr;          // +0xa74 the station's address (may be NULL)
    DWORD            m_dwLastRequest;       // +0xa78 number of the last squad request
    int              m_iGameServer;         // +0xa7c
    char             m_acServerHost[0x18];  // +0xa80
    bool             m_bConnecting;         // +0xa98
    BYTE             m_abUnka99[3];         // +0xa99
    class CRemoteMsgQueue* m_pcMsgQueue;    // +0xa9c the MOTD messages
    class CSquadMgr* m_pSquadMgr;           // +0xaa0
    char             m_acChatLine[0x200];   // +0xaa4 "name: text" (GetChatText)
    char             m_acChatText[0x200];   // +0xca4 the text alone
    char             m_acChatFrom[0x20];    // +0xea4 the name
    bool             m_bPasswordChanged;    // +0xec4 last ChangePassword reply's ok flag
    BYTE             m_abUnkec5[3];
    CMutex           m_cMutexEc8;           // +0xec8
    CSquadQueryList  m_cSquadQueries;       // +0xecc
    bool             m_bUnkee0;             // +0xee0 cleared while files download, set when done
    BYTE             m_abUnkee1[0xf];
    DWORD            m_dwUnkef0;            // +0xef0
    DWORD            m_dwUnkef4;            // +0xef4
    float            m_afRangeSquare[UPDATE_RANGES];    // +0xef8 of m_apiIntervals
    DWORD            m_dwNextRetry;         // +0xf14 id of the next packet to be confirmed
    SRetryPacket*    m_psRetries;           // +0xf18
    BYTE             m_abUnkf1c[4];
    bool             m_bUnkf20;             // +0xf20 set by InitAppResources
    BYTE             m_abUnkf21[3];
    long             m_lTimeBetweenObjLoads;    // +0xf24 (TIMEBETWEENOBJLOADS)
    bool             m_bHostSet;            // +0xf28 by SetServerHost
    BYTE             m_abUnkf29[3];
    CVarArray<CRemoteXmitHdlr*> m_cListeners; // +0xf2c (AddListener)
    class CRemoteXmitHdlr* m_pcRemoteXmitHdlr;  // +0xf40
    CMutex           m_cMutexF44;           // +0xf44 while sending
    CMutex           m_cMutexF48;           // +0xf48 for m_psRetries
    DWORD            m_dwLastSend;          // +0xf4c tick of the last packet (CClientComm::PingThread)
    DWORD            m_dwUnkf50;            // +0xf50
};

#endif
