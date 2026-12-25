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
    char           m_acName[0x20];          // +0x00
    char           m_acTerrain[0x20];       // +0x20
    char           m_acBackground[0x20];    // +0x40
    char           m_acHost[0x12];          // +0x60
    unsigned short m_usPort;                // +0x72
    DWORD          m_dwPlayers;             // +0x74
    BYTE           m_byIndex;               // +0x78 its place in m_pGameServers
    BYTE           m_abUnk79[3];
    int            m_iMinLevel;             // +0x7c under 99 for a server players can see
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
    unsigned int    m_uReceived;        // +0x04 bytes of the reply so far
    unsigned int    m_uSize;            // +0x08 size of the reply (its first four bytes)
    DWORD           m_dwState;          // +0x0c 0 = file download, 1 = station job
    bool            m_bDone;            // +0x10 the whole reply is here
    char*           m_pcData;           // +0x14 the reply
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
    SStationReqNode() { m_pNext = NULL; }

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
        m_pCur = NULL;
        m_pTail = NULL;
        m_iNextId = 1;
        m_iCount = 0;
    }
    ~CStationReqQueue();                // 0x4398f0
    int Add(SStationRequest* pcReq);    // 0x439980 returns the new request's id

    SStationRequest* GetFirst()
    {
        m_pCur = m_pHead;
        return (SStationRequest*)m_pCur;
    }
    SStationRequest* GetNext()
    {
        if (m_pCur != NULL)
            m_pCur = m_pCur->m_pNext;
        if (m_pCur == NULL)
            return NULL;
        return &m_pCur->m_cReq;
    }
    void Remove(SStationRequest* psReq)
    {
        if (m_pHead == NULL || psReq == NULL)
            return;
        SStationReqNode* pPrev = NULL;
        for (SStationReqNode* pCur = m_pHead; pCur != NULL; pCur = pCur->m_pNext)
        {
            if (&pCur->m_cReq == psReq)
            {
                SStationReqNode* pNext = pCur->m_pNext;
                if (pPrev != NULL)
                    pPrev->m_pNext = pNext;
                else
                    m_pHead = pNext;
                if (m_pTail == pCur)
                    m_pTail = pPrev;
                if (m_pCur == pCur)
                    m_pCur = pPrev;
                delete pCur;
                m_iCount--;
                return;
            }
            pPrev = pCur;
        }
    }

    SStationReqNode* m_pHead;           // +0x00
    SStationReqNode* m_pTail;           // +0x04
    SStationReqNode* m_pCur;            // +0x08 GetFirst/GetNext
    int              m_iNextId;         // +0x0c
    int              m_iCount;          // +0x10
};

// A file the station offers for download (0xa8 bytes). An earlier version of
// the file, known by its checksum, can be brought up to date with a patch.
#define DOWNLOAD_PATCHES 8
struct SDownload
{
    char  m_acName[0x20];               // +0x00 shown to the player
    char  m_acFile[0x20];               // +0x20
    DWORD m_dwCrc;                      // +0x40
    DWORD m_dwSize;                     // +0x44
    DWORD m_adwOldCrc[DOWNLOAD_PATCHES];    // +0x48
    DWORD m_adwPatchCrc[DOWNLOAD_PATCHES];  // +0x68
    DWORD m_adwPatchSize[DOWNLOAD_PATCHES]; // +0x88
};

// Objects the client comm owns (unknown types, named by their destructors).
// What a position update carries besides the ship's state (placeholder names).
struct SPositionStatus
{
    DWORD       m_dwPing;           // +0x0
    BYTE        m_byFps;            // +0x4
    short       m_sShields;         // +0x6
    signed char m_cDamageLevel;     // +0x8
};
// Whom a ship is after, and how much (never set; placeholder names).
struct STargetShares
{
    DWORD m_adwIds[3];              // +0x00
    DWORD m_dwTarget;               // +0x0c the one marked with bit 7
    DWORD m_adwShares[1];           // +0x10 by self index
};
struct SPositionData
{
    struct SShipState*     m_psState;       // +0x00
    STargetShares*         m_psTargets;     // +0x04
    class CHitLog*         m_pcHitLog;      // +0x08
    SPositionStatus*       m_psStatus;      // +0x0c
    struct SShotStats*     m_psStats;       // +0x10
    class CGameShip*       m_pcShip;        // +0x14
    struct SShipEntryList* m_pcEntries;     // +0x18
    BYTE*                  m_pubHostiles;   // +0x1c 1 for each player that is hostile (name from a log text)
    BYTE*                  m_pubAllied;     // +0x20 5 for allies (name from a log text)
    int                    m_iPlayers;      // +0x24 the last index of both
    char                   m_cEcm;          // +0x28
    char                   m_cEccm;         // +0x29
    bool                   m_bHasChecksum;  // +0x2a
    WORD                   m_wChecksum;     // +0x2c of the player's score
    short                  m_sBounty;       // +0x2e
    float                  m_fGuessX;       // +0x30 where the ship aims
    float                  m_fGuessY;       // +0x34
    float                  m_fGuessZ;       // +0x38
};
// Packs and unpacks position updates.
class CClientCommF88
{
public:
    CClientCommF88();               // 0x495ee0
    ~CClientCommF88();              // 0x495f00
    void Encode(BYTE* pbOut, DWORD* pdwLen, DWORD* pdwFlags, SPositionData* psData, struct SNetFireState* psFire);  // 0x495f10
    int  Decode(BYTE* pbData, SPositionData* psData, DWORD dwFlags);     // 0x497b90 returns the length
    DWORD* m_pdwBuffer;             // +0x00
    DWORD  m_dwSize;                // +0x04 how many
};
// A file that stands in for an entry of a data file (placeholder layout).
struct SNameEntry
{
    SNameEntry() { m_psNext = NULL; }

    char        m_szFile[0x40];     // +0x00
    char        m_szEntry[0x40];    // +0x40
    SNameEntry* m_psNext;           // +0x80
};
// The game's data files, and the files that stand in for their entries.
class CClientCommF8c
{
public:
    CClientCommF8c();                                       // 0x4959e0
    ~CClientCommF8c();                                      // 0x495a20
    void SetNames(char** ppcNames, int iCount);             // 0x495aa0
    void AddName(const char* pcEntry, const char* pcFile);  // 0x495b80 (placeholder name)
    void FreeNames()
    {
        if (m_ppcNames)
        {
            for (int i = 0; i < m_iCount; i++)
            {
                delete[] m_ppcNames[i];
                m_ppcNames[i] = NULL;
            }
            delete[] m_ppcNames;
            m_ppcNames = NULL;
        }
    }

    char**      m_ppcNames;         // +0x00
    int         m_iCount;           // +0x04
    SNameEntry* m_psFirst;          // +0x08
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

// A chat line and the players it goes to (message 0x21; placeholder names).
#pragma pack(push, 1)
struct SChatLineMsg                 // 0x126 bytes
{
    SChatLineMsg()
    {
        m_ucUnk0 = 0;
        m_usTargets = 0;
        m_wFlags = 0;
        m_ucUnk125 = 0;
        memset(m_adwTargets, 0, sizeof(m_adwTargets));
        memset(m_acText, 0, sizeof(m_acText));
    }
    // one bit for each player (self index)
    void AddTarget(BYTE ucSelf) { m_adwTargets[ucSelf / 32] |= 1 << (ucSelf % 32); }

    BYTE           m_ucUnk0;            // +0x00
    unsigned short m_usTargets;         // +0x01
    union
    {
        WORD       m_wFlags;            // +0x03
        struct
        {
            WORD   m_bAll      : 1;     // to everyone
            WORD   m_bUnk2     : 3;
            WORD   m_bPlayers  : 1;     // to the players of m_adwTargets, picked by name,
            WORD   m_bTeams    : 1;     // by team,
            WORD   m_bDisps    : 1;     // by disposition
            WORD   m_bSquads   : 1;
        };
    };
    DWORD          m_adwTargets[8];     // +0x05
    char           m_acText[0x100];     // +0x25
    BYTE           m_ucUnk125;          // +0x125
};
#pragma pack(pop)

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

extern bool g_bUpdateAborted;           // 0x5e2eac

// The answer to a connect request (handler 0x434f00).
#pragma pack(push, 1)
struct SAckConnect
{
    BYTE          m_byType;             // +0x00 0 = game server, 1 = station
    BYTE          m_byIndex;            // +0x01
    DWORD         m_dwNetId;            // +0x02 the own ship's
    int           m_iResult;            // +0x06 CONNECT_*
    char          m_cUnk0a;             // +0x0a
    char          m_cUnk0b;             // +0x0b
    BYTE          m_byUnk0c;            // +0x0c
    SStationLogin m_sLogin;             // +0x0d also read as the CGamePlayer
};

// A power up appears (handler 0x4355d0).
struct SSpawnPowerup
{
    int   m_iX;                         // +0x00
    int   m_iY;                         // +0x04
    int   m_iZ;                         // +0x08
    char  m_cType;                      // +0x0c
    DWORD m_dwNetId;                    // +0x0d
};
#pragma pack(pop)

// A missile hits something or, with no target, just ends (handler 0x437700).
struct SMissileImpact
{
    DWORD m_dwMissile;                  // +0x00
    DWORD m_dwTarget;                   // +0x04
};

// A chat message in flight (handler 0x437f70).
#define MESSAGE_KIND   0x0f             // 1 everyone, 2 from the server, 3 on the message line
#define MESSAGE_TARGET 0x10
#define MESSAGE_TEAM   0x20
#define MESSAGE_WINDOW 0x40
#pragma pack(push, 1)
struct SChatMessage
{
    BYTE m_byFrom;                      // +0x00 the self ship that sent it
    BYTE m_abUnk01[2];
    WORD m_wTo;                         // +0x03 MESSAGE_*
    BYTE m_abUnk05[0x20];
    char m_acText[0x101];               // +0x25
};
#pragma pack(pop)

#define PACKET_REQUEST_PASSWORD 0x11

// A player who is online (station job 11, 0x54 bytes).
struct SOnlinePlayer
{
    char           m_acName[0x20];      // +0x00
    DWORD          m_dwId;              // +0x20
    int            m_iArena;            // +0x24
    char           m_acUnk28[0x1c];     // +0x28
    int            m_iUnk44;            // +0x44
    BYTE           m_byUnk48;           // +0x48
    BYTE           m_abUnk49[3];
    unsigned short m_usUnk4c;           // +0x4c
    BYTE           m_abUnk4e[2];
    BYTE           m_byRank;            // +0x50
    BYTE           m_abUnk51[3];
};

// The start of a download list: the web server's name.
#define DOWNLOAD_HOST_LEN 0x80
// An SOCReply as it follows the data of an Outerchange job.
#define OC_REPLY_SIZE 0x22

class CClientComm : public CAoAComm
{
public:
    CClientComm();                                              // 0x432af0
    virtual ~CClientComm();                                     // 0x432c50
    static void __cdecl PingThread(void* pArg);                 // 0x432e70
    void Init(WORD wPort);                                      // 0x432f30 (placeholder name)
    virtual void Poll();                                        // 0x437110
    virtual void RequestTreatiesTo(const char* pcSquad);                 // 0x4333d0 station request 8
    virtual void RequestTreatiesFrom(const char* pcSquad);                 // 0x4333f0 station request 9
    virtual void RequestTreatiesWith(const char* pcSquad);                 // 0x433410 station request 10
    virtual void SetSquad(DWORD dwSquad);                       // 0x433430 slot 6 (placeholder name)
    virtual bool IsPlayerKnown(const char* pcName, DWORD* pdwId);       // 0x434d20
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
    void Unknown48c780(int iServer, int iArg);                  // 0x48c780 (after a game server's ack)
    void SystemMessage(const char* szMsg, BYTE ubTo);           // 0x48b650
    void AttentionMessage(const char* szMsg, BYTE ubTo);        // 0x48b800
    void Fn48cea0(DWORD dwNetId, int iArg2, int iArg3, int iArg4, float fX, float fY, float fZ);  // 0x48cea0
    void SendImpactMissile(BYTE ucSelf, CGameShip* pcMissile, CGameShip* pcObj, bool bTarget);   // 0x488230
    void SendHitPowerup(DWORD dwNetId);                         // 0x488680
    void SendHitFlag(BYTE ucSelf, DWORD dwNetId, bool bOn, DWORD dwSelfId);     // 0x4896a0
    void SendCollisionKtx(BYTE ucSelf, DWORD dwNetIdS, DWORD dwNetIdT, const struct _D3DVECTOR* pvVelocity);   // 0x489c80
    void SendEmitSound(BYTE ucSelf, DWORD dwNetId, unsigned short usSound);     // 0x489fd0
    void SendIHaveDied(DWORD dwKiller);                         // 0x489610 (log text "CAOAComm::SendIHaveDied")
    // Logs "WARNING CAOAComm::SendSetMentorMode" when self ucSelf has no peer.
    void SendSetMentorMode(BYTE ucSelf, DWORD dwNetId, bool bOn);   // 0x48c150
    // Logs "WARNING CAOAComm::SendSpawnMentor" when self ucSelf has no peer (placeholder parameter names).
    void SendSpawnMentor(BYTE ucSelf, const char* pcName, const char* pcType, float fX,
                         float fY, float fZ);   // 0x48c1d0
    // Tells self iSelf's peer that object usId changed its dormant state (placeholder).
    void SendObjectDormant(int iSelf, unsigned short usId, int iState);   // 0x48a080
    // log text: "::SendDirectMessage"; pcText goes to self iSelf's peer
    void SendDirectMessage(int iSelf, DWORD dwFromId, DWORD dwUnk18, CStr* pcText);    // 0x48c090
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
    bool OnSocketMessage(UINT uMsg, WPARAM wParam, LPARAM lParam);  // 0x433760 (WM_USER 0x800a)
    // log text: "::DownloadFile"
    void DownloadFile(const char* pcFile, const char* pcHost, const char* pcName, DWORD dwSize, WORD wPort);  // 0x433470
    void Unknown565840(int iSelf, int iState);                // 0x565840 empty, shared by the linker (placeholder name)
    int  ReceiveAckConnect();                                   // 0x434f00
    void ReceiveSpawnPowerup();                                 // 0x4355d0
    void ReceiveGameserverList(SGameServer* psEntries, unsigned int uCount);    // 0x435f30
    void ReceiveOnlineGameInfo(struct SOnlinePlayer* psPlayers, unsigned int uCount);   // 0x4365e0
    void ReceiveDownloadList(const char* pcHost, SDownload* psFiles, unsigned int uCount);  // 0x436790 (placeholder name)
    void ReceiveChatText();                                     // 0x436b60 (placeholder name)
    void ReceivePrivateChat();                                  // 0x437020 (placeholder name)
    void ReceiveMissileImpact();                                // 0x437700
    virtual void Unknown14();                                   // 0x434080 one packet that the base does not know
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
    void ReceiveUnknown3f();
    void ReceivePlaySound();
    void ReceiveGunGrade();
    void ReceiveSelfPlayerInfo();
    void ReceiveToggle1f8();
    void ReceiveSwapVessel();
    void ReceiveMovePowerupTo();
    void ReceiveSpecMode();
    void ReceiveServerRequestConnectAck();
    void ReceiveListenerCommand();
    void ReceiveHTTPResourceList();
    void ReceiveHTTPStartTransfer();
    void ReceiveAyeAye();
    void ReceiveSetParam();
    void ReceiveUpdateStoredPlayer();
    void ReceiveSafeZone();
    void ReceiveCollision();
    void ReceiveMissileLaunch();
    void ReceiveConnectRequest();
    void ReceivePlayersOnlineGameInfo();
    void ReceiveSquadPlayer();
    void ReceiveHitFlag();
    void ReceiveExitPrivMode();
    void ReceiveTransferFlag();
    void ReceiveOCResult();
    void ReceiveSelfShip();
    void ReceiveHandleList();
    void ReceiveWingTarget();
    void ReceiveTfcGame();
    void ReceiveSquadTransfer();
    void FreeRecs();                                            // the list at m_pUnkfa4 (placeholder name)
    void RequestObject(BYTE bySelf, WORD wId, int iArg);        // 0x48c510 (placeholder name)
    void SendRequestStats(int iArg, BYTE bySelf);               // 0x48c580
    void SendRequestCustomConfig(int iSelf, DWORD dwConfig, const char* pcShip);    // 0x48c880
    void ReceivePositionUpdate();                               // 0x437a00 (placeholder name)
    void SetCommParam(int iId, float fValue);                   // 0x565840 empty, shared by the linker (placeholder name)
    void ReceiveMessage();                                      // 0x437f70
    void ReceiveLoadPlayer();                                   // 0x438300 (placeholder name)
    void TranslateDownloadedResource();                         // 0x438430
    void Unknown48c7e0(int iArg, int iSelf);                    // 0x48c7e0
    void Unknown48cf0();                                        // 0x488cf0
    void Unknown489860();                                       // 0x489860
    void Unknown48c660(int iA, int iB, class CGamePlayer* pcPlayer);              // 0x48c660
    void Unknown48b630(int iEvent);                             // 0x48b630
    void Unknown48c950();                                       // 0x48c950
    // Tells a connected self ship's client of pcShip.
    // Tells it which turrets work now, and for whom (placeholder name).
    // whether the terrain is loaded, to the server or to every player (placeholder name)
    void SendTerrainLoaded(bool bLoaded);       // 0x488700
    void SendChatLine(SChatLineMsg* psMsg, BYTE ucSelf);     // 0x48b540 (placeholder name)
    void SendTurretStatus(BYTE ucSelf, DWORD* pdwTurrets, bool bActive, class CTeam* pcTeam);  // 0x48bb40
    bool SendLoadObject(BYTE ucSelf, class CGameShip* pcShip, DWORD dwArg);   // 0x48cb40
    void SendPositionUpdate();                                  // 0x437dc0 (placeholder name)
    void RequestNewShipLoad(const char* pcShip);                // 0x488180
    // Keeps the download of the station's files going.
    void HousekeepResourceSync()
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
    bool NeedsDownload(const char* pcFile, const char* pcName, DWORD dwCrc, DWORD* pdwSize, WORD* pwOldCrc);  // 0x438ac0 (placeholder name)
    void TCPConnect(SOCKET hSocket);                            // 0x438ec0
    void TCPRead(SOCKET hSocket);                               // 0x438fb0
    void ShutdownTCPBySocket(SOCKET hSocket);                   // 0x4397c0

    SStationRequest* FindStationReq(SOCKET hSocket)
    {
        for (SStationRequest* psReq = m_cStationReqs.GetFirst(); psReq != NULL; psReq = m_cStationReqs.GetNext())
        {
            if (psReq->m_hSocket == hSocket)
                return psReq;
        }
        return NULL;
    }
    // Fetch the current file of the download list.
    void StartDownload()
    {
        g_bUpdateAborted = true;
        DownloadFile(m_cDownloads[m_iDownload].m_acFile, m_acDownloadHost, m_cDownloads[m_iDownload].m_acName,
                     m_cDownloads[m_iDownload].m_dwSize, 80);
    }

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
    int            m_iUnkf90;               // +0xf90 -1 at the start
    unsigned int   m_uDownloadErrors;       // +0xf94
    int            m_iSocketsLost;          // +0xf98 downloads the server closed too soon
    DWORD          m_dwUnkf9c;              // +0xf9c
    long           m_lFlightWatchdog;       // +0xfa0 when to give up on the flight loop (FLIGHTLOOPWATCHDOGTIMEOUT)
    SClientCommRec* m_pUnkfa4;             // +0xfa4
    DWORD          m_dwUnkfa8;              // +0xfa8
    DWORD          m_dwConnectError;        // +0xfac of the last file or job socket
    int            m_iRecvFileState;        // +0xfb0
    DWORD          m_dwRecvDone;            // +0xfb4 bytes of the file received so far
    DWORD          m_dwRecvTotal;           // +0xfb8 file size
    DWORD          m_dwRecvStart;           // +0xfbc tick count at the start
    DWORD          m_dwUnkfc0;              // +0xfc0
    DWORD          m_dwUnkfc4;              // +0xfc4 (capped at m_dwUnkfc0)
    DWORD          m_dwDownloadCount;       // +0xfc8 files to fetch
    DWORD          m_dwUnkfcc;              // +0xfcc
    DWORD          m_dwUnkfd0;              // +0xfd0
    bool           m_bUnkfd4;               // +0xfd4
    bool           m_bUnkfd5;               // +0xfd5 the file counts toward m_dwUnkfc4
    char           m_acHttpRequest[0x100];  // +0xfd6
    char           m_acUnk10d6[0x18];       // +0x10d6 the name of the file being fetched
    char           m_acUnk10ee[0x18];       // +0x10ee copy of m_acUnk10d6 with '$' as ' '
    char           m_acLocalFile[0x1a];     // +0x1106
    char*          m_pUnk1120;              // +0x1120 the HTTP reply's header (0x1000 bytes)
    char*          m_pUnk1124;              // +0x1124 receive buffer (0x2000 bytes)
    BYTE           m_abUnk1128[4];          // +0x1128
    CMutex         m_cMutex112c;            // +0x112c
    BYTE           m_bUnk1130;              // +0x1130
    bool           m_bUnk1131;              // +0x1131
    BYTE           m_abUnk1132[2];          // +0x1132
    HWND           m_hActiveWnd;            // +0x1134 set on WM_ACTIVATE
    int            m_iUnk1138;              // +0x1138
    BYTE           m_abUnrecovered1[0x80];  // +0x113c
    SGameServer*   m_pGameServers;          // +0x11bc
    DWORD          m_dwUnk11c0;             // +0x11c0 the entries of m_pGameServers
    bool           m_bToStation;            // +0x11c4
    BYTE           m_byUnk11c5;             // +0x11c5 3 at the start
    BYTE           m_abUnk11c6[2];
    long           m_lWatchdog;             // +0x11c8 CLIENTWATCHDOG (1000)
    long           m_lGrace;                // +0x11cc CLIENTGRACE (7000)
    COCHdlr* m_pcOCHdlr;                   // +0x11d0
    char           m_acUnk11d4[0x20];       // +0x11d4
    int            m_iNotifyUnk11f4;        // +0x11f4 the last number of notify_state.dat
    bool           m_bNotifyAutoLogin;      // +0x11f8 set from notify_state.dat
    bool           m_bUnk11f9;              // +0x11f9
    BYTE           m_abUnk11fa[2];
    float          m_afNotify[3];           // +0x11fc three more from notify_state.dat
    in_addr        m_cNotifyAddr;           // +0x1208 server address from notify_state.dat
    bool           m_bUnk120c;              // +0x120c
    bool           m_bUnk120d;              // +0x120d
    bool           m_bUnk120e;              // +0x120e
    BYTE           m_byUnk120f;             // +0x120f
    unsigned short m_usStationPort;         // +0x1210 port for station requests
    CStationReqQueue m_cStationReqs;        // +0x1214
    char           m_acDownloadHost[0x80];  // +0x1228
    int            m_iDownload;             // +0x12a8 index into m_cDownloads, counting down
    CVarArray<SDownload> m_cDownloads;      // +0x12ac

    static CClientComm* s_pThis;            // 0x5e2ea4
};

extern CClientComm* g_pClientComm;                   // 0x5e3500

#endif
