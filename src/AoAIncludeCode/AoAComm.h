// The game's connection base (AoAIncludeCode, ctor 0x486f90, vtable 0x59d180).
// CClientComm derives from it. Class and member names are placeholders.
#ifndef AOACOMM_H
#define AOACOMM_H

#include "../UtilCode/Comm.hpp"
#include "../UtilCode/SockAddr.hpp"
#include "../UtilCode/Mutex.hpp"
#include "../UtilCode/VarArray.hpp"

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

class ICommListener;
class IChatListener;
class CGameSelf;

class CAoAComm : public CComm
{
public:
    class CSquadMgr* GetSquadMgr() { return m_pSquadMgr; }
    CAoAComm();                                                             // 0x486f90
    virtual ~CAoAComm();                                                    // 0x487240
    void Init(WORD wPort);                                                  // 0x4876a0 (placeholder name)
    virtual void Poll();                                                    // slot 2
    virtual void RequestTreatiesTo(const char* pcSquad);                           // slot 3
    virtual void RequestTreatiesFrom(const char* pcSquad);                           // slot 4
    virtual void RequestTreatiesWith(const char* pcSquad);                           // slot 5
    virtual void SetSquad(DWORD dwSquad);                                   // slot 6 (placeholder name)
    virtual bool IsPlayerKnown(const char* pcName, DWORD* pdwId);                   // slot 7
    virtual void Unknown8() {}
    virtual void Unknown9() {}
    virtual int  Unknown10(int iA, int iB) { return 0; }                    // 0x435280
    virtual void Unknown11() {}
    virtual void Unknown12() {}
    // Which of the own ships a packet came from; 0xff for an unknown sender.
    virtual BYTE GetWhoSentServer(CSockAddr* pcFrom) = 0;                   // slot 13
    virtual void Unknown14();                                               // 0x4889b0
    virtual void Unknown15();                                               // 0x489750
    virtual bool Unknown16(int iArg) { return false; }                      // 0x435290
    void AddListener(ICommListener* pListener);                             // 0x48d100
    void RemoveListener(ICommListener* pListener);                          // 0x48d240
    void AddChatListener(IChatListener* pListener);                         // 0x487470
    void RemoveChatListener(IChatListener* pListener);                      // 0x4875b0
    void UpdateAccount(const char* pcName, const char* pcPassword, int iArg);   // 0x48c2c0
    void CancelAccount(struct SAccountInfo* pInfo);                         // 0x48c4c0
    void ChangePassword(DWORD dwId, const char* pcOld, const char* pcNew);  // 0x48ce00
    char* GetChatText();                                                    // 0x48d0f0
    void SendChat(int iFrom, const char* pcText, int iArg);                 // 0x48cfa0
    void SetTimeout(DWORD dwMs);                                            // 0x4899a0
    int  Connect(SStationLogin* pLogin, CSockAddr* pAddr, char cMode);      // 0x4899d0
    void SetServerHost(const char* pcHost);                                 // 0x4889d0
    void RunOffline();                                                      // 0x488a10
    void BeginConnect();                                                    // 0x488c70
    void EndConnect();                                                      // 0x488cb0
    void StartStation();                                                    // 0x48ba50
    void Unknown489d10(int iA, int iB);                                     // 0x489d10
    void Unknown488070(int iA, int iB);                                     // 0x488070 (ping thread sends it)
    void SendChangeMySquad(const char* pcHandle, const char* pcSquad);     // 0x48add0
    void SendToPeer(CSockAddr* pcPacket, int iArg);                         // 0x4883f0 (placeholder name)
    void SendToPeer2(CSockAddr* pcPacket, int iA, int iB);                  // 0x488450 (placeholder name)

    CVarArray<IChatListener*> m_cChatListeners;    // +0x338 (AddChatListener)
    int              m_iState;              // +0x34c connect result (10 = pending)
    CSockAddr        m_cPeer;               // +0x350
    BYTE             m_bySender;            // +0x8b8 GetWhoSentServer's last answer
    BYTE             m_abUnk8b9[3];
    CGameSelf*       m_pcSender;            // +0x8bc
    CGameSelf*       m_pcDefaultSender;     // +0x8c0
    DWORD            m_adwNextEvent[EVENT_COUNT];   // +0x8c4 when each event is due
    long             m_alEventPeriod[EVENT_COUNT];  // +0x92c ms, -1 for never
    SOCKET           m_hSocket;             // +0x994
    DWORD            m_dwUnk998;            // +0x998
    BYTE             m_abUnrecovered1[0xd0];// +0x99c
    DWORD            m_dwTimeout;           // +0xa6c tick count
    DWORD            m_dwUnka70;            // +0xa70
    CSockAddr*       m_pcPeerAddr;          // +0xa74 a second server address (may be NULL)
    DWORD            m_dwUnka78;            // +0xa78
    int              m_iGameServer;         // +0xa7c
    BYTE             m_abUnrecovered3[0x18];// +0xa80
    bool             m_bConnecting;         // +0xa98
    BYTE             m_abUnka99[3];         // +0xa99
    class CRemoteMsgQueue* m_pcMsgQueue;    // +0xa9c the MOTD messages
    class CSquadMgr* m_pSquadMgr;           // +0xaa0
    BYTE             m_abUnrecovered7[0x200];// +0xaa4
    char             m_acChatText[0x200];   // +0xca4 GetChatText
    char             m_acChatFrom[0x20];    // +0xea4
    bool             m_bPasswordChanged;    // +0xec4 last ChangePassword reply's ok flag
    BYTE             m_abUnkec5[3];
    CMutex           m_cMutexEc8;           // +0xec8
    BYTE             m_abUnrecovered5[0x14];// +0xecc
    bool             m_bUnkee0;             // +0xee0 cleared while files download, set when done
    BYTE             m_abUnkee1[0x3f];      // +0xee1
    bool             m_bUnkf20;             // +0xf20 set by InitAppResources
    BYTE             m_abUnkf21[0x0b];      // +0xf21
    CVarArray<void*> m_cUnkf2c;             // +0xf2c
    void*            m_pUnkf40;             // +0xf40
    CMutex           m_cMutexF44;           // +0xf44
    CMutex           m_cMutexF48;           // +0xf48
    DWORD            m_dwLastPing;          // +0xf4c tick of the last ping (CClientComm::PingThread)
    DWORD            m_dwUnkf50;            // +0xf50
};

#endif
