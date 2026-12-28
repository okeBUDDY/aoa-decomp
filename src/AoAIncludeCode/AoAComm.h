// The game's connection base (AoAIncludeCode, ctor 0x486F90, vtable 0x59D180).
// CClientComm derives from it.
#ifndef AOACOMM_H
#define AOACOMM_H

#include "ChatListener.h"
#include "Comm.hpp"
#include "IDQueue.hpp"
#include "Mutex.hpp"
#include "SockAddr.hpp"
#include "VarArray.hpp"

#define REPORT_MAX_SIZE 0x1F0  // of a cePacketRemoteXmit
#define SERVER_HOST_LEN 0x18
#define STATION_ADDRESS "66.154.81.18"  // unless the player gives another
#define CHAT_TEXT_LEN 0x200

// What the account form collects (0x102 bytes; the strings' names are guesses).
struct SAccountInfo {
  char m_acFirstName[OBJECT_NAME_LEN];  // +0x00 IDC_ACCOUNT_FIRST_NAME
  char m_acLastName[OBJECT_NAME_LEN];   // +0x40
  char m_acEmail[OBJECT_NAME_LEN];      // +0x80
  bool m_bNotifyUpdates;                // +0xC0
  bool m_bNotifyEvents;                 // +0xC1
  char m_acProcessor[NAME_LEN];         // +0xC2
  char m_acVideoCard[NAME_LEN];         // +0xE2
};

#pragma pack(push, 1)
struct SPacketRemoteXmit  // cePacketRemoteXmit
{
  WORD m_wLen;     // +0x0
  DWORD m_dwKind;  // +0x2 REPORT_*
  char m_acText[REPORT_MAX_SIZE - sizeof(WORD) - sizeof(DWORD)];  // +0x6
};
#pragma pack(pop)

// Things the comm object does from time to time (the names of their periods in
// the parameter table; see CClientComm::Init).
enum {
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

#define EVENT_NEVER -1  // as the period or the next time of an event

class CRemoteXmitHdlr;
class CPlayer;
class CGameShip;
class CGamePlayer;
class CTeam;
class CStr;
struct SPacketMessage;
struct SPacketSquadCommand;
struct SFireMissile;

// A packet that is sent again until the other side confirms it (0x20 bytes).
struct SPacketRetry {
  SPacketRetry() {
    m_psNext = NULL;
    m_pcPacket = new CSockAddr;
    m_bAlways = false;
  }
  ~SPacketRetry();  // 0x486F70

  DWORD m_dwId;           // +0x00
  CSockAddr* m_pcPacket;  // +0x04 the id and the packet's own type are added to
                          // its body
  SPacketRetry* m_psNext;  // +0x08
  BYTE m_ucSelf;           // +0x0C the self ship whose peer it goes to
  DWORD m_dwUnusedA;       // +0x10
  DWORD m_dwAddr;          // +0x14
  BYTE m_byType;           // +0x18
  bool m_bAlways;     // +0x19 also while the self ship is not connected (the
                      // station)
  DWORD m_dwUnusedB;  // +0x1C
};

// The squads whose records were asked for.
struct SSquadQuery {
  char m_acName[OBJECT_NAME_LEN];  // +0x00 or by its name (2.7.1: 0x4D2DE0)
  DWORD m_dwSquad;                 // +0x40
};

// The passwords with which a player gets a special rank, in the order of
// s_apcRankPasswords; the fifth has no parameter of its own.
#define RANK_PASSWORDS 5
#define RANK_PASSWORD_LEN 0x14

// CAOAComm::m_adwReceived. 2.0.0 leaves the third alone.
#define RECEIVED_BYTES 0
#define RECEIVED_PACKETS 1
#define RECEIVED_COUNTS 3

// How often the parts of a position update go out depends on the range to the
// player who gets them.
#define UPDATE_RANGES 7

// A number for one of the own ships (the server has many) can also be
#define SELF_NO_ONE 0xFFu  // the sender is unknown
#define SELF_ALL 0xFFu     // the packet goes to every player

// CAOAComm::SendKeepAlive. CClientComm::SendPings always sends
// ALIVE_NOT_FLYING.
#define ALIVE_FLYING 0
#define ALIVE_NOT_FLYING 1
#define ALIVE_KINDS 2

// VTABLE: AOA_2_8_0 0x59D180
class CAOAComm : public CComm {
 public:
  class CRemoteMsgQueue* GetMsgQueue() { return m_pcMsgQueue; }
  class CAOANotify* GetAOANotify() { return m_pcNotify; }
  CAOAComm();                      // 0x486F90
  virtual ~CAOAComm();             // 0x487240
  void Init(WORD wPort);           // 0x4876A0
  virtual void CheckEvents() = 0;  // slot 2, body 0x488E40
  virtual void RequestTreatiesTo(const char* pcSquad) {}    // slot 3
  virtual void RequestTreatiesFrom(const char* pcSquad) {}  // slot 4
  virtual void RequestTreatiesWith(const char* pcSquad) {}  // slot 5
  virtual void SetSquad(DWORD dwSquad) {}                   // slot 6
  virtual bool IsPlayerKnown(const char* pcName,
                             DWORD* pdwId);  // slot 7, 0x4886F0
#if AOA_VERSION >= AOA_2_9_2
  // slot 8; empty here and in the client, so the server launches it
  virtual void FireMissile(struct SFireMissile* psMissile) {}
#endif
  virtual void OnRetriedPacket() {}    // after a packet that came with an id
  virtual void OnPacketConfirmed() {}  // a retried packet was confirmed
  virtual int UnusedQuery(int, int) {
    return 0;
  }  // 0x435280 nothing calls this one and the next
  virtual void OnUnusedEvent() {}
  virtual void ReceivePrivateChat() {}  // a chat text for the flight scene came
  // Which of the own ships a packet came from; SELF_NO_ONE for an unknown
  // sender.
  virtual BYTE GetWhoSentServer(CSockAddr* pcFrom) = 0;  // slot 13
  virtual void ReceiveExtraPacket();                     // 0x4889B0
  virtual void BouncePing();                             // 0x489750
  virtual bool IsBanned(DWORD dwAddr) { return false; }  // 0x435290
  void AddListener(CRemoteXmitHdlr* pListener);          // 0x48D100
  void RemoveListener(CRemoteXmitHdlr* pListener);       // 0x48D240
  void AddChatListener(IChatListener* pListener);        // 0x487470
  void RemoveChatListener(IChatListener* pListener);     // 0x4875B0

  // Sending. SendRetry sends a packet again and again until it is confirmed.
  void SendToPeer(CSockAddr* pcPacket,
                  bool bKeepBody);                                 // 0x4883F0
  void SendRetry(CSockAddr* pcPacket, BYTE ucSelf, bool bAlways);  // 0x488450
  void SendToPeer(CSockAddr* pcPacket, unsigned int uSize, BYTE byType,
                  bool bKeepBody);  // 0x4895A0
  void SendRetry(CSockAddr* pcPacket, unsigned int uSize, BYTE byType,
                 BYTE ucSelf, bool bAlways) {
    pcPacket->SetSize(uSize);
    pcPacket->SetType(byType);
    SendRetry(pcPacket, ucSelf, bAlways);
  }
  void RetryMessages();   // 0x488CF0
  void ZeroOutOfRange();  // 0x489860

  SPacketRetry* GetRetries() { return m_psRetries; }
  // expanded in CheckEvents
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
  void ReceiveHeldInZone();
  void ReceiveRemoveObjects();
  void ReceiveMessageBox();
  void ReceiveHandleMissing();
  void ReceiveToggleRetryInterface();
  void ReceiveLoadTune();
  void ReceivePing();               // 0x489900
  void ReceiveStationChat();        // 0x48CA40
  void SetNextEvent(BYTE byEvent);  // 0x48B5F0
  void ClearEvent(BYTE byEvent);    // 0x48B630

  // Connecting.
  void SetTimeout(DWORD dwMs);  // 0x4899A0
  int SendConnectRequest(CGamePlayer* pLogin, CSockAddr* pAddr,
                         char cWithAccount);      // 0x4899D0
  void SetServerHost(const char* pcHost);         // 0x4889D0
  void RunOffline();                              // 0x488A10
  void BeginConnect();                            // 0x488C70
  void EndConnect();                              // 0x488CB0
  void SendPacketBeginSerialLoad();               // 0x48BA50
  void SendKeepAlive(BYTE ucSelf, int eAlive);    // 0x488070
  void SendImQuitting(BYTE ucSelf, int iReason);  // 0x489D10
  void SendReportAttemptGameserverConnect(DWORD dwServer,
                                          BYTE bOk);  // 0x48C780
  void SendStationPing();                             // 0x48C950

  // The account.
  void SendRequestHandleAttach(const char* szHandle, const char* psPassword,
                               BYTE bNew);         // 0x48C2C0
  void CancelAccount(struct SAccountInfo* pInfo);  // 0x48C4C0
  void ChangePassword(DWORD dwId, const char* pcOld,
                      const char* pcNew);  // 0x48CE00
  char* GetChatText();                     // 0x48D0F0
  // from 2.9.2 on:
  void SendWingCommand(BYTE byCommand, DWORD dwUnused, DWORD dwTarget);
  void SendChangeMyArena(DWORD dwArena);

  void SendChatTextToStation(DWORD dwFrom, const char* pcText,
                             BYTE bStationOnly);  // 0x48CFA0
  // how far loading an arena is, LOADSTEP_* (empty)
  void OnLoadStep(int iSelf, int iStep);  // 0x565840 (folded)
  void SetCommParam(int iId,
                    float fValue);       // 0x565840 empty, folded
  void SendGetMOTDList();                // 0x48BEF0
  void SendDeleteMOTD(DWORD dwIndex);    // 0x48BF40
  void SendAddMOTD(const char* pcText);  // 0x48BF90
  void SendRenumberMOTD();               // 0x48C040
  void SendRequestNotifyDetails(
      DWORD dwId);  // 0x48C6E0 the name and rank of a player

  // The game.
  void RequestNewShipLoad(const char* pcShip);  // 0x488180
  // ucSelf SELF_ALL: to all of them
  void SendImpactMissile(BYTE ucSelf, CGameShip* pcObjMissile, CGameShip* pcObj,
                         BYTE bTarget);  // 0x488230
  void SendHitPowerup(DWORD dwNetId);    // 0x488680
  // whether the station and the arena server repeat their packets until they
  // are confirmed; they do not while the terrain loads
  void SendToggleRetryInterface(BYTE bOn);  // 0x488700
  void SendIHaveDied(DWORD dwKiller);       // 0x489610
  void SendHitFlag(BYTE ucSelf, DWORD dwFlag, BYTE bSameTeam,
                   DWORD dwHolder);  // 0x4896A0
  void SendRemoteCommand(const char* pcCommand, const char* pcPassword,
                         BYTE ucTo);  // 0x489B00
  void SendCollisionKtx(BYTE ucSelf, DWORD dwNetIdS, DWORD dwNetIdT,
                        const struct _D3DVECTOR* pvVelocity);  // 0x489C80
  void SendEmitSound(BYTE ucSelf, DWORD dwNetId,
                     unsigned short usSound);  // 0x489FD0
  void SendDisableObject(BYTE ucSelf, unsigned short usId,
                         long lMillis);  // 0x48A080
  void SendChatLine(SPacketMessage* psMsg,
                    BYTE ucSelf);                       // 0x48B540
  void SystemMessage(const char* szMsg, BYTE ubTo);     // 0x48B650
  void AttentionMessage(const char* szMsg, BYTE ubTo);  // 0x48B800
#if AOA_VERSION >= AOA_2_9_2
  void SendRemoveObject(BYTE ucSelf, unsigned short usShip, BYTE bDestroyed);
#else
  void SendRemoveObject(BYTE ucSelf, unsigned short usShip);  // 0x48B980
#endif
  // from 2.9.2 on:
  // Has a client load or unload a mission.
  void SendLoadMission(BYTE ucSelf, const char* pcName);  // AOA_2_9_2 0x489970
  void SendUnloadMission(BYTE ucSelf,
                         const char* pcName);  // AOA_2_9_2 0x489A10

  void SendFireMissile(SFireMissile* psMissile, BYTE ucSelf);  // 0x48BAB0
  // from 2.9.2 on:
  void SendFireTorpedo(BYTE ucSelf, CGameShip* pcFrom, CGameShip* pcTo,
                       int iUnused);  // AOA_2_9_2 0x4890B0

  // Tells it which turrets work now, and for whom.
  void SendTurretStatus(BYTE ucSelf, DWORD* pdwTurrets, DWORD dwAwake,
                        CTeam* pcTeam);  // 0x48BB40
  // asks for the target of the next (1) or previous (-1) wingman
  void AskWingmanTarget(BYTE ucSelf, DWORD dwTarget, char cStep);  // 0x48BC10
  void SendShipKilled(BYTE ucSelf,
                      CGameShip* pcShip);  // 0x48BC80
  void SendSpecMode(BYTE bySelf, BYTE bOn, DWORD dwTargetId,
                    CGameShip* pcWhoIsSpeccing);  // 0x48BCF0
  void SendRemotePassword(BYTE ucSelf, const char* pcPassword, DWORD dwObjectId,
                          DWORD dwUnused);  // 0x48BDD0
  void SendRemoteLogout(BYTE ucSelf,
                        DWORD dwObjectId);  // 0x48BE80
  void SendDirectMessage(BYTE ucSelf, DWORD dwFromId, DWORD dwReserved,
                         CStr* pcText);                          // 0x48C090
  void SendSetMentorMode(BYTE ucSelf, DWORD dwNetId, BYTE bOn);  // 0x48C150
  void SendSpawnMentorAI(BYTE ucSelf, const char* pcName, const char* pcType,
                         float fX, float fY,
                         float fZ);  // 0x48C1D0 (log "SendSpawnMentorAI")
  void SendQuitToStation(CPlayer* pcObj, const char* pcCenter);  // 0x48C3E0
  void RequestObject(BYTE byWho, WORD wId,
                     BYTE ucSelf);                 // 0x48C510
  void SendRequestStats(BYTE ucSelf, BYTE byWho);  // 0x48C580
  void SendPlayerInfo(WORD wSelf, WORD wWho,
                      CGamePlayer* pcPlayer);                       // 0x48C660
  void SendRequestCustomConfigByPlayer(DWORD dwSelf, DWORD dwWho);  // 0x48C7E0
  void SendRequestCustomConfig(DWORD dwSelf, DWORD dwConfig,
                               const char* pcShip);  // 0x48C880
  // Tells a connected self ship's client of pcShip.
  bool SendLoadObject(BYTE ucSelf, CGameShip* pcShip,
                      BYTE bTarget);  // 0x48CB40
  void SendTransferFlag(DWORD dwFlag, DWORD dwHolder, BYTE bShow, BYTE bToTeam,
                        float fX, float fY,
                        float fZ);  // 0x48CEA0

  // Squad requests to the station. Most names are from their log texts; where a
  // text was copied from another function, the name follows the command that is
  // sent.
  void SendGetSquadRecord(DWORD dwSquad);  // 0x48A120
  void SendInviteToSquad(const char* pcHandle,
                         const char* pcSquad);  // 0x48A220
  void SendUnInviteToSquad(const char* pcHandle,
                           const char* pcSquad);  // 0x48A2E0
  void SendAcceptInvitation(const char* pcHandle,
                            const char* pcSquad);  // 0x48A3A0
  void SendAcceptSolicitation(const char* pcHandle,
                              const char* pcSquad);                // 0x48A460
  void SetSquadLeader(const char* pcHandle, const char* pcSquad);  // 0x48A520
  void SendCreateSquad(SPacketSquadCommand* psRequest);            // 0x48A5E0
  void SendPurgeSquad(const char* pcSquad);                        // 0x48A650
  void SendRetireSquad(const char* pcSquad);                       // 0x48A6F0
  void SendLeaveSquad(const char* pcHandle, const char* pcSquad);  // 0x48A790
  void SendRemovePlayerFromSquad(const char* pcHandle,
                                 const char* pcSquad);  // 0x48A850
  void SendSolicitInvitation(const char* pcHandle,
                             const char* pcSquad);  // 0x48A910
  void SendUnSolicitInvitation(const char* pcHandle,
                               const char* pcSquad);  // 0x48A9D0
  void SendDenySolicitation(const char* pcHandle,
                            const char* pcSquad);          // 0x48AA90
  void SendDenyAllSolicitations(const char* pcName);       // 0x48AB50
  void SendUndenyAllSolicitations(const char* pcName);     // 0x48ABF0
  void SendRequestSquadList(const char* pcName);           // 0x48AC90
  void SendRequestSearchOfPlayerName(const char* pcName);  // 0x48AD30
#if AOA_VERSION >= AOA_2_8_2
  void SendChangeMySquad(const char* pcSquad);
#else
  void SendChangeMySquad(const char* pcHandle,
                         const char* pcSquad);  // 0x48ADD0
#endif
  void SendRequestSearchOfSquadName(const char* pcName);  // 0x48AE90
  void SendDeleteSquadMessage(DWORD dwId);                // 0x48AF30
  void SendDeleteAllSquadMessages();  // this and the next two from 2.8.2 on
  void SendActOnSquadMOTD(DWORD dwId, bool bAccept);
  void SendStationReady();
  void SendRequestSquadListByPlayer();  // 0x48AF90
  // All three have the first one's name in their log text.
  void SendProposeSquadTreaty(const char* pcSquad, char* pcOther,
                              int iKind);  // 0x48B000
  void SendAcceptSquadTreaty(const char* pcSquad, char* pcOther,
                             int iKind);  // 0x48B0D0
  void SendCancelSquadTreaty(const char* pcSquad, char* pcOther,
                             int iKind);  // 0x48B1A0
  void SendMakeDeputy(char* pcHandle, const char* pcSquad,
                      int iRank);  // 0x48B270 sets any rank
  void SendDenyInvite(const char* pcHandle, const char* pcSquad);  // 0x48B340
  void SendDenyAllInvites(const char* pcName);                     // 0x48B400
  void SendUndenyAllInvites(const char* pcName);                   // 0x48B4A0

  void RemoveRetry(DWORD dwId) {
    SPacketRetry* psPrev = NULL;
    for (SPacketRetry* psPacket = m_psRetries; psPacket != NULL;
         psPacket = psPacket->m_psNext) {
      if (psPacket->m_dwId == dwId) {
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

  CSimpleVarArray<IChatListener*> m_cChatListeners;  // +0x338 (AddChatListener)
  int m_iState;                                      // +0x34C CONNECT_*
  CSockAddr m_cPeer;                                 // +0x350
  BYTE m_bySender;                    // +0x8B8 GetWhoSentServer's last answer
  CPlayer* m_pcSender;                // +0x8BC
  CPlayer* m_pcDefaultSender;         // +0x8C0
  DWORD m_adwNextEvent[EVENT_COUNT];  // +0x8C4 when each event is due
  long m_alEventPeriod[EVENT_COUNT];  // +0x92C ms, or EVENT_NEVER
  SOCKET m_hSocket;                   // +0x994
  // Milliseconds between the parts of position updates (UPDATE_*), by range.
  DWORD* m_apdwIntervals[UPDATE_RANGES];         // +0x998
  DWORD* m_apdwUnusedIntervalsA[UPDATE_RANGES];  // +0x9B4 filled like it, but
  DWORD* m_apdwUnusedIntervalsB[UPDATE_RANGES];  // +0x9D0 nothing reads these
  DWORD* m_apdwUnusedIntervalsC[UPDATE_RANGES];  // +0x9EC
  // +0xA08 set from the parameters up to 2.7.1
  char m_aacRankPasswords[RANK_PASSWORDS][RANK_PASSWORD_LEN];
  DWORD m_dwTimeout;         // +0xA6C tick count
  DWORD m_dwNextConnectTry;  // +0xA70 when to ask again
  CSockAddr* m_pcPeerAddr;   // +0xA74 the station's address (may be NULL)
  DWORD m_dwLastRequest;     // +0xA78 number of the last squad request
  int m_iGameServer;         // +0xA7C
  char m_acServerHost[SERVER_HOST_LEN];  // +0xA80
  bool m_bConnecting;                    // +0xA98
  class CRemoteMsgQueue* m_pcMsgQueue;   // +0xA9C the MOTD messages
  class CAOANotify* m_pcNotify;          // +0xAA0
  char m_acChatLine[CHAT_TEXT_LEN];      // +0xAA4 "name: text" (GetChatText)
  char m_acChatText[CHAT_TEXT_LEN];      // +0xCA4 the text alone
  char m_acChatFrom[NAME_LEN];           // +0xEA4 the name
  bool m_bPasswordChanged;  // +0xEC4 last ChangePassword reply's ok flag
  CMutex m_cReceiveMutex;   // +0xEC8
  CIDQueue<SSquadQuery> m_cSquadQueries;  // +0xECC
  bool m_bPingStation;  // +0xEE0 cleared while files download, set when done
  DWORD m_adwReceived[RECEIVED_COUNTS];  // +0xEE4 counted up to 2.0.0
  // How many percent of our packets the other side did not get, and of its
  // packets we did not; worked out by BouncePing up to 2.0.0.
  float m_fSendLoss;                     // +0xEF0
  float m_fReceiveLoss;                  // +0xEF4
  float m_afRangeSquare[UPDATE_RANGES];  // +0xEF8 of m_apdwIntervals
  DWORD m_dwNextRetry;        // +0xF14 id of the next packet to be confirmed
  SPacketRetry* m_psRetries;  // +0xF18
  BYTE m_abPadding[4];
  bool m_bAcceptPackets;                      // +0xF20 set by InitAppResources
  long m_lTimeBetweenObjLoads;                // +0xF24 (TIMEBETWEENOBJLOADS)
  bool m_bHostSet;                            // +0xF28 by SetServerHost
  CVarArray<CRemoteXmitHdlr*> m_cListeners;   // +0xF2C (AddListener)
  class CRemoteXmitHdlr* m_pcRemoteXmitHdlr;  // +0xF40
#if AOA_VERSION >= AOA_2_9_2
  // +0xF44 tick of the last packet (CClientComm::PingThread)
  DWORD m_dwLastSend;
  int m_iMaxLoadRange;  // +0xF48 (MaxLoadRange)
#endif
  CMutex m_cSendMutex;   // +0xF44 while sending
  CMutex m_cRetryMutex;  // +0xF48 for m_psRetries
#if AOA_VERSION < AOA_2_9_2
  // +0xF4C tick of the last packet (CClientComm::PingThread)
  DWORD m_dwLastSend;
#endif
  DWORD m_dwUnusedE;  // +0xF50
};

#endif
