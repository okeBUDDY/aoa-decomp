// AoAComm.cpp: CAOAComm, what the game says to its peers and to
// the station, and the packets that both the client and a server would handle (0x486f70-0x48d3d7;
// the class name is from the log texts, the file's from its place beside the class).
#include "Str.hpp"
#include "WinTypes.hpp"
#include "ClientComm.h"
#include "AoAGame.h"
#include "ChatListener.h"
#include "AOAStationDlg.h"
#include "AoA_Notify.hpp"
#include "FlagPlace.hpp"
#include "Params.hpp"
#include "SquadMgr.hpp"
#include "RemoteXmitHdlr.hpp"
#include "Timer.hpp"

extern CTimer* g_pcTime;            // 0x5e350c
extern int g_iVersionMajor;         // 0x5d16dc
extern int g_iVersionMinor;         // 0x5d16e0
extern int g_iVersionBuild;         // 0x5e3b40

// Packet types (the names of those without a log text are placeholders).
enum
{
    PACKET_PONG                 = 0x09,
    PACKET_CONNECT              = 0x0a,
    PACKET_CONFIRM              = 0x0f,
    PACKET_RETRY                = 0x1b,     // the packet's own type and an id follow the body
    PACKET_GAMESERVER_CONNECT   = 0x1d,
    PACKET_CHAT_LINE            = 0x21,
    PACKET_LOAD_OBJECT          = 0x25,
    PACKET_FIRE_MISSILE         = 0x2a,
    PACKET_IMPACT_MISSILE       = 0x30,
    PACKET_REQUEST_OBJECT       = 0x34,
    PACKET_HAVE_DIED            = 0x37,
    PACKET_REQUEST_SHIP_LOAD    = 0x3c,
    PACKET_HIT_POWERUP          = 0x44,
    PACKET_REMOVE_OBJECT        = 0x45,
    PACKET_COLLISION            = 0x48,
    PACKET_DISABLE_OBJECT       = 0x49,
    PACKET_REQUEST_STATS        = 0x4d,
    PACKET_QUITTING             = 0x4e,
    PACKET_KEEP_ALIVE           = 0x4f,
    PACKET_EMIT_SOUND           = 0x51,
    PACKET_HIT_FLAG             = 0x52,
    PACKET_SPEC_MODE            = 0x54,
    PACKET_GET_MOTD_LIST        = 0x5d,
    PACKET_DELETE_MOTD          = 0x5e,
    PACKET_ADD_MOTD             = 0x5f,
    PACKET_CLEAR_MOTD           = 0x60,
    PACKET_PLAYER_INFO          = 0x6e,
    PACKET_TURRET_STATUS        = 0x70,
    PACKET_WINGMAN_TARGET       = 0x72,
    PACKET_SHIP_KILLED          = 0x74,
    PACKET_NOTIFY_DETAILS       = 0x79,
    PACKET_SQUAD_REQUEST        = 0x7a,
    PACKET_BEGIN_SERIAL_LOAD    = 0x80,
    PACKET_REMOTE_PASSWORD      = 0x85,
    PACKET_REMOTE_LOGOUT        = 0x86,
    PACKET_DIRECT_MESSAGE       = 0x87,
    PACKET_REMOVE_REQUEST       = 0x8a,
    PACKET_CHANGE_PASSWORD      = 0x8e,
    PACKET_TRANSFER_FLAG        = 0x8f,
    PACKET_STATION_CHAT         = 0x90,
    PACKET_MENTOR_MODE          = 0x92,
    PACKET_SPAWN_MENTOR         = 0x93,
    PACKET_STATION_PING         = 0x94,
    PACKET_ATTACH_HANDLE        = 0x9b,
    PACKET_REQUEST_CONFIG       = 0xa0,
    PACKET_QUIT_TO_STATION      = 0xa1,
    PACKET_TERRAIN_LOADED       = 0xa2,
    PACKET_ACCOUNT_INFO         = 0xa3,
    PACKET_REQUEST_CONFIG_BY_PLAYER = 0xa4
};

// What a squad request asks for.
enum
{
    SQUAD_GET_RECORD        = 0x01,
    SQUAD_INVITE            = 0x02,
    SQUAD_ACCEPT            = 0x03,
    SQUAD_ACCEPT_SOLICIT          = 0x04,
    SQUAD_SOLICIT           = 0x05,
    SQUAD_UNSOLICIT         = 0x06,
    SQUAD_DENY_SOLICIT      = 0x07,
    SQUAD_DENY_ALL_SOLICITS   = 0x08,
    SQUAD_UNDENY_ALL_SOLICITS   = 0x09,
    SQUAD_DENY_INVITE      = 0x0a,
    SQUAD_DENY_ALL_INVITES    = 0x0b,
    SQUAD_UNDENY_ALL_INVITES    = 0x0c,
    SQUAD_SET_LEADER        = 0x0d,
    SQUAD_CREATE              = 0x0e,
    SQUAD_PURGE             = 0x0f,
    SQUAD_LEAVE             = 0x10,
    SQUAD_REMOVE_PLAYER     = 0x11,
    SQUAD_UNINVITE          = 0x12,
    SQUAD_LIST              = 0x13,
    SQUAD_RETIRE            = 0x14,
    SQUAD_SEARCH_PLAYER     = 0x15,
    SQUAD_SEARCH_SQUAD      = 0x16,
    SQUAD_CHANGE_MINE       = 0x17,
    SQUAD_TREATY_ACCEPT      = 0x18,
    SQUAD_TREATY_CANCEL    = 0x19,
    SQUAD_TREATY_PROPOSE     = 0x1a,
    SQUAD_SET_RANK          = 0x1b,
    SQUAD_LIST_BY_PLAYER    = 0x1c
};

#pragma pack(push, 1)
struct SPing                            // 0x08 and 0x09
{
    DWORD m_dwTime;                     // +0x00 of the sender's clock
    WORD  m_wPing;                      // +0x04 how long the last one took
    BYTE  ubPlayer;                     // +0x06
    BYTE  m_byUnk07;
    WORD  m_wUnk08;                     // +0x08
    WORD  m_wUnk0a;                     // +0x0a
};

struct SConnectRequest                  // 0x1bd bytes
{
    BYTE          m_byType;             // +0x00
    int           m_iMinor;             // +0x01
    int           m_iMajor;             // +0x05
    int           m_iBuild;             // +0x09
    BYTE          m_byUnk0d;
    bool          m_bMode;              // +0x0e
    BYTE          m_abUnk0f[0x10];
    SStationLogin m_sLogin;             // +0x1f
};

struct SGameserverConnect
{
    bool  m_bOk;                        // +0x00
    DWORD m_dwServer;                   // +0x01
};

struct SImpactMissile
{
    DWORD m_dwMissile;                  // +0x00
    DWORD m_dwTarget;                   // +0x04 0 for none
    float m_fX, m_fY, m_fZ;             // +0x08 where the missile is
    bool  m_bTarget;                    // +0x14
};

struct SRequestObject
{
    BYTE m_byWho;                       // +0x00
    WORD m_wId;                         // +0x01
};

struct SPlayerInfo
{
    WORD        m_wWho;                 // +0x00
    CGamePlayer m_cPlayer;              // +0x02
};

struct SWingmanTarget
{
    DWORD m_dwTarget;                   // +0x00
    char  m_cStep;                      // +0x04
};

struct SNotifyDetailsRequest
{
    DWORD m_dwId;                       // +0x00
    BYTE  m_abUnk04[0x25];
};

struct SRemotePassword
{
    char  m_acName[0x41];               // +0x00
    DWORD m_dwA;                        // +0x41
    DWORD m_dwB;                        // +0x45
};

struct SShiftScore
{
    DWORD m_dwId;                       // +0x00 the player's
    long  m_lShift;                     // +0x04
};

struct SHaveDied
{
    DWORD m_dwKilled;                   // +0x00
    DWORD m_dwKiller;                   // +0x04
};

// What SendRetry adds behind the body.
struct SRetryTrailer
{
    DWORD m_dwId;                       // +0x00
    BYTE  m_byType;                     // +0x04 the packet's own type
};

struct SCollisionMsg
{
    DWORD     m_dwNetIdS;               // +0x00
    DWORD     m_dwNetIdT;               // +0x04
    float     m_fX;                     // +0x08 the target's new velocity
    float     m_fY;                     // +0x0c
    float     m_fZ;                     // +0x10
};

struct SChangePasswordMsg
{
    DWORD m_dwId;                       // +0x00
    char  m_acOld[0x21];                // +0x04
    char  m_acNew[0x22];                // +0x25
};

struct SStationChat
{
    char  m_acText[0x164];              // +0x000 "name: text"
    char  m_acUnk164[0x21];             // +0x164
    DWORD m_dwFrom;                     // +0x185
    bool  m_bUnk189;                    // +0x189
};

struct SMentorMode
{
    DWORD m_dwNetId;                    // +0x00
    bool  m_bOn;                        // +0x04
    BYTE  m_abUnk05[3];
};

struct SSpawnMentor
{
    char  m_acName[0x41];               // +0x00
    char  m_acType[0x41];               // +0x41
    float m_fX, m_fY, m_fZ;             // +0x82
};

struct SStationPing
{
    DWORD m_dwId;                       // +0x00
    char  m_acName[0x21];               // +0x04
    int   m_iMinor;                     // +0x25
    int   m_iMajor;                     // +0x29
    int   m_iBuild;                     // +0x2d
};

struct SAttachHandle
{
    char  m_acHandle[0x20];             // +0x00
    char  m_acPassword[0x14];           // +0x20
    bool  m_bNew;                       // +0x34
};

struct SRequestConfig
{
    DWORD m_dwConfig;                   // +0x00
    char  m_acShip[0x21];               // +0x04
};
#pragma pack(pop)

// The body of a packet for the station or for a self ship's peer.
#define STATION_MSG(type) ((type*)m_pcPeerAddr->m_abData)
#define PEER_MSG(type, pcSelf) ((type*)(pcSelf)->m_pNet->m_cServer.m_abData)

// The offline arena's flags, named for the enemies that defend them.
// GLOBAL: AOA_2_8_0 0x5cd620
SFlagPlace g_asFlags[] =
{
    { "One Ym Khtat", { -60000.0f, 0.0f, -60000.0f } },
    { "One Zkole", { 0.0f, 0.0f, -60000.0f } },
    { "Three Vermoks", { 60000.0f, 0.0f, -60000.0f } },
    { "Four Mkulats", { -60000.0f, 60000.0f, -60000.0f } },
    { "Two Zkole", { 0.0f, 60000.0f, -60000.0f } },
    { "Two Kafic", { 60000.0f, 60000.0f, -60000.0f } },
    { "Three Ym Khtat", { -60000.0f, -60000.0f, -60000.0f } },
    { "Three Vasa Chovo", { 0.0f, -60000.0f, -60000.0f } },
    { "Two Naroch", { 60000.0f, -60000.0f, -60000.0f } },
    { "~", { 0.0f, 0.0f, 0.0f } },
};

// How often each part of a position update goes out, in milliseconds, by the range to
// the player that gets it: the range, then a period for each part (1: always; the order is
// that of the assignments in Init). The four tables are for different kinds of
// players; the last one has a single row.
#define INTERVAL_COLUMNS 50
#define INTERVAL_ROWS    36
// GLOBAL: AOA_2_8_0 0x596100
static const int s_aaaiIntervals[4][INTERVAL_ROWS][INTERVAL_COLUMNS] =
{
    {
        { 0, 250, 200, 200, 200, 150, 150, 200, 150, 150, 150, 150, 150, 150, 150, 150, 150, 150, 150, 450,
          150, 1, 1000, 1000, 200, 1, 2500, 2500, 2500, 1000, 1, 1, 4000, 3000, 3000 },
        { 30000, 300, 200, 200, 300, 200, 200, 300, 200, 200, 150, 150, 250, 275, 275, 200, 200, 200, 200,
          500, 150, 400, 1, 2000, 300, 2500, 2500, 2500, 2500, 1000, 4000, 1, 1, 1, 1 },
        { 60000, 350, 250, 250, 350, 250, 250, 350, 250, 250, 200, 200, 250, 350, 350, 250, 250, 250, 300,
          800, 150, 450, 1, 2000, 500, 2500, 2500, 2500, 2500, 1500, 4000, 1, 1, 1, 1 },
        { 120000, 1, 1, 1, 375, 275, 275, 375, 275, 275, 225, 225, 275, 375, 375, 375, 300, 300, 300, 1400,
          200, 500, 1, 2000, 500, 2500, 2500, 2500, 2500, 3000, 4000, 1, 1, 1, 1 },
        { 180000, 1, 1, 1, 600, 400, 400, 1, 1, 1, 350, 350, 400, 500, 500, 400, 600, 600, 375, 1500, 300,
          600, 1, 2000, 1000, 3000, 3000, 3000, 3000, 3000, 5000, 1, 1, 1, 1 },
        { 300000, 1, 1, 1, 1200, 1000, 1000, 1, 1, 1, 500, 200, 500, 700, 1, 500, 1000, 1000, 1000, 3000,
          300, 500, 1, 5000, 3000, 3000, 3000, 3000, 3000, 4500, 6000, 1, 1, 1, 1 },
        { 2000000, 1, 1, 1, 8000, 8000, 8000, 1, 1, 1, 1, 1, 1, 1, 1, 5000, 10000, 10000, 2000, 10000, 1, 1,
          1, 6000, 1, 4000, 4000, 4000, 4000, 4500, 10000, 1, 1, 1, 1 },
        { 2000000000, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
          20000, 1, 1, 1, 1 },
    },
    {
        { 0 },
        { 30000, 1, 1, 1, 1500, 400, 400, 1, 1, 1, 400, 500, 1500, 500, 500, 500, 500, 500, 500, 1500, 1,
          600, 1, 2000, 1, 1, 1, 1, 1, 1000, 1, 1, 1, 1, 1, -2 },
        { 60000, 1, 1, 1, 1, 1000, 1000, 1, 1, 1, 1000, 1000, 2500, 1000, 1000, 1000, 1500, 1500, 1000, 4000,
          1, 1500, 1, 4000, 1, 1, 1, 1, 1, 2000, 1, 1, 1, 1, 1, -2 },
        { 120000, 1, 1, 1, 1, 1800, 1800, 1, 1, 1, 2000, 2500, 3000, 1800, 3000, 1800, 2000, 2000, 1800,
          3500, 1, 2600, 1, 4000, 1, 1, 1, 1, 1, 3000, 1, 1, 1, 1, 1, -2 },
        { 180000, 1, 1, 1, 1, 2400, 2400, 1, 1, 1, 3400, 3500, 4000, 2500, 2500, 1500, 2500, 2500, 1500,
          5500, 1, 3000, 1, 4000, 1, 1, 1, 1, 1, 4000, 1, 1, 1, 1, 1, -2 },
        { 300000, 1, 1, 1, 1, 1, 1, 1, 1, 1, 8500, 8500, 10000, 5000, 5000, 5000, 5000, 5000, 5000, 8500, 1,
          5000, 1, 5000, 1, 1, 1, 1, 1, 5000, 1, 1, 1, 1, 1, -2 },
        { 2000000, 1, 1, 1, 1, 1, 1, 1, 1, 1, 6000, 6000, 6000, 6000, 6000, 6000, 6000, 6000, 6000, 1, 1,
          6000, 1, 6000, 1, 1, 1, 1, 1, 6000, 1, 1, 1, 1, 1, -2 },
        { 2000000000, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
          20000, 1, 1, 1, 1, -2 },
    },
    {
        { 0 },
        { 30000, 1, 1, 1, 300, 200, 200, 300, 200, 200, 150, 150, 250, 275, 275, 200, 200, 200, 200, 500,
          150, 400, 1, 2000, 300, 2500, 2500, 2500, 2500, 1000, 4000, 1, 1, 1, 1, -2 },
        { 60000, 1, 1, 1, 350, 250, 250, 350, 250, 250, 200, 200, 250, 350, 350, 250, 250, 250, 300, 800,
          150, 450, 1, 2000, 500, 2500, 2500, 2500, 2500, 1500, 4000, 1, 1, 1, 1, -2 },
        { 120000, 1, 1, 1, 375, 275, 275, 375, 275, 275, 225, 225, 275, 375, 375, 375, 300, 300, 300, 1400,
          200, 500, 1, 2000, 500, 2500, 2500, 2500, 2500, 3000, 4000, 1, 1, 1, 1, -2 },
        { 180000, 1, 1, 1, 600, 400, 400, 1, 1, 1, 350, 350, 400, 500, 500, 400, 600, 600, 375, 1500, 300,
          600, 1, 2000, 1000, 3000, 3000, 3000, 3000, 3000, 5000, 1, 1, 1, 1, -2 },
        { 300000, 1, 1, 1, 1200, 1000, 1000, 1, 1, 1, 500, 200, 500, 700, 1, 500, 1000, 1000, 1000, 3000,
          300, 500, 1, 5000, 3000, 3000, 3000, 3000, 3000, 4500, 6000, 1, 1, 1, 1, -2 },
        { 2000000, 1, 1, 1, 8000, 8000, 8000, 1, 1, 1, 1, 1, 1, 1, 1, 5000, 10000, 10000, 2000, 10000, 1, 1,
          1, 6000, 1, 4000, 4000, 4000, 4000, 4500, 10000, 1, 1, 1, 1, -2 },
        { 2000000000, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
          20000, 1, 1, 1, 1, -2 },
    },
    {
        { 30000, 1, 1, 1, 1000, 1000, 1000, 1, 1, 1, 3000, 3000, 5000, 5000, 5000, 3000, 5000, 5000, 3000,
          30000, 1, 5000, 1, 10000, 1, 1, 1, 1, 1, 10000, 1, 1, 1, 1, 1, -2 },
    },
};

// FUNCTION: AOA_2_8_0 0x486f70
// ??1SRetryPacket@@QAE@XZ
SRetryPacket::~SRetryPacket()
{
    if (m_pcPacket != NULL)
    {
        delete m_pcPacket;
        m_pcPacket = NULL;
    }
}

// FUNCTION: AOA_2_8_0 0x486f90
// ??0CAOAComm@@QAE@XZ
CAOAComm::CAOAComm()
{
    m_psRetries = NULL;
    m_pcPeerAddr = NULL;
    m_dwLastRequest = 0;
    m_pcMsgQueue = NULL;
    m_pcDefaultSender = NULL;
    m_cListeners.SetSimpleCopy(true);
    AddListener(m_pcRemoteXmitHdlr = new CRemoteXmitHdlr);
    m_pcNotify = NULL;
    m_bPingStation = true;
    for (int i = 0; i < UPDATE_RANGES; i++)
        m_apiIntervals[i] = NULL;
    m_cMutexEc8.Lock();
}

// SYNTHETIC: AOA_2_8_0 0x487220
// ??_GCAOAComm@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x487240
// ??1CAOAComm@@UAE@XZ
CAOAComm::~CAOAComm()
{
    CloseSocket(m_hSocket);
    if (m_pcDefaultSender != NULL)
    {
        delete m_pcDefaultSender;
        m_pcDefaultSender = NULL;
    }
    for (int i = 0; i < UPDATE_RANGES; i++)
    {
        if (m_apiIntervals[i] != NULL)
        {
            delete m_apiIntervals[i];
            m_apiIntervals[i] = NULL;
        }
        if (m_apiIntervals2[i] != NULL)
        {
            delete m_apiIntervals2[i];
            m_apiIntervals2[i] = NULL;
        }
        if (m_apiIntervals3[i] != NULL)
        {
            delete m_apiIntervals3[i];
            m_apiIntervals3[i] = NULL;
        }
        if (m_apiIntervals4[i] != NULL)
        {
            delete m_apiIntervals4[i];
            m_apiIntervals4[i] = NULL;
        }
    }
    while (m_psRetries != NULL)
    {
        SRetryPacket* psPacket = m_psRetries;
        m_psRetries = psPacket->m_psNext;
        delete psPacket;
    }
    if (m_pcPeerAddr != NULL)
    {
        delete m_pcPeerAddr;
        m_pcPeerAddr = NULL;
    }
    m_iGameServer = 0;
    if (m_pcMsgQueue != NULL)
    {
        delete m_pcMsgQueue;
        m_pcMsgQueue = NULL;
    }
    if (m_pcRemoteXmitHdlr != NULL)
    {
        delete m_pcRemoteXmitHdlr;
        m_pcRemoteXmitHdlr = NULL;
    }
    if (m_pcNotify != NULL)
    {
        delete m_pcNotify;
        m_pcNotify = NULL;
    }
}

// FUNCTION: AOA_2_8_0 0x487470
void CAOAComm::AddChatListener(IChatListener* pListener)
{
    if (pListener == NULL)
        return;
    for (unsigned int i = 0; i < m_cChatListeners.GetCount(); i++)
    {
        if (m_cChatListeners[i] == pListener)
            return;
    }
    m_cChatListeners.Add(pListener);
}

// FUNCTION: AOA_2_8_0 0x4875b0
void CAOAComm::RemoveChatListener(IChatListener* pListener)
{
    if (pListener == NULL)
        return;
    for (unsigned int i = 0; i < m_cChatListeners.GetCount(); i++)
    {
        if (m_cChatListeners[i] == pListener)
            m_cChatListeners.Remove(i, i);
    }
}

// a period of s_aaaiIntervals; iRow is the place where a row begins, not its number
#define INTERVAL(iTable, iRow, iColumn) s_aaaiIntervals[iTable][0][(iRow) + (iColumn)]

// FUNCTION: AOA_2_8_0 0x4876a0
// ?Init@CAOAComm@@QAEXG@Z
void CAOAComm::Init(WORD wPort)
{
    int i;
    strcpy(m_acChatText, "! cleared !");
    if (m_pcPeerAddr != NULL)
    {
        delete m_pcPeerAddr;
        m_pcPeerAddr = NULL;
    }
    strcpy(m_acServerHost, "66.154.81.18");
    for (i = 0; i < EVENT_COUNT; i++)
    {
        m_alEventPeriod[i] = -1;
        SetNextEvent(i);
    }
    m_pcNotify = new CAOANotify;
    m_pcNotify->Init("notify.dat");
    m_bAcceptPackets = false;
    m_dwUnkef0 = 0;
    m_dwUnkef4 = 0;
    m_psRetries = NULL;
    m_dwNextRetry = 1;
    m_dwTimeout = 0;
    m_dwNextConnectTry = 0;
    g_pcWorld->GetParams()->GetValue("TIMEBETWEENOBJLOADS", &m_lTimeBetweenObjLoads);
    const int* piRange = s_aaaiIntervals[0][0];
    int iRow = 0;
    for (i = 0; iRow < UPDATE_RANGES * INTERVAL_COLUMNS; i++, piRange += INTERVAL_COLUMNS, iRow += INTERVAL_COLUMNS)
    {
        const int* paiRow = &INTERVAL(0, iRow, 0);
        float fRange = (float)*piRange;
        m_afRangeSquare[i] = fRange * fRange;
        m_apiIntervals[i] = new int[UPDATE_COUNT];
        m_apiIntervals2[i] = new int[UPDATE_COUNT];
        m_apiIntervals3[i] = new int[UPDATE_COUNT];
        m_apiIntervals4[i] = new int[UPDATE_COUNT];
        memset(m_apiIntervals[i], 0, UPDATE_COUNT * sizeof(int));
        memset(m_apiIntervals2[i], 0, UPDATE_COUNT * sizeof(int));
        memset(m_apiIntervals3[i], 0, UPDATE_COUNT * sizeof(int));
        memset(m_apiIntervals4[i], 0, UPDATE_COUNT * sizeof(int));
        m_apiIntervals[i][UPDATE_TURN_Z] = paiRow[1];
        m_apiIntervals[i][UPDATE_TURN_Y] = paiRow[2];
        m_apiIntervals[i][UPDATE_TURN_X] = paiRow[3];
        m_apiIntervals[i][UPDATE_TURN_NOW_Z] = paiRow[4];
        m_apiIntervals[i][UPDATE_TURN_NOW_Y] = paiRow[5];
        m_apiIntervals[i][UPDATE_TURN_NOW_X] = paiRow[6];
        m_apiIntervals[i][UPDATE_UNK48_Z] = paiRow[7];
        m_apiIntervals[i][UPDATE_UNK48_Y] = paiRow[8];
        m_apiIntervals[i][UPDATE_UNK48_X] = paiRow[9];
        m_apiIntervals[i][UPDATE_ALL] = paiRow[10];
        m_apiIntervals[i][UPDATE_CONTROLS] = paiRow[11];
        m_apiIntervals[i][UPDATE_WANT_VELOCITY] = paiRow[12];
        m_apiIntervals[i][UPDATE_VELOCITY] = paiRow[13];
        m_apiIntervals[i][UPDATE_ACCEL] = paiRow[14];
        m_apiIntervals[i][UPDATE_POSITION] = paiRow[15];
        m_apiIntervals[i][UPDATE_AXES] = paiRow[16];
        m_apiIntervals[i][UPDATE_RIGHT] = paiRow[17];
        m_apiIntervals[i][UPDATE_ANY] = paiRow[18];
        m_apiIntervals[i][UPDATE_FULL] = paiRow[19];
        m_apiIntervals[i][UPDATE_GUNS] = paiRow[20];
        m_apiIntervals[i][UPDATE_GUESS] = paiRow[21];
        m_apiIntervals[i][UPDATE_TARGETS] = paiRow[22];
        m_apiIntervals[i][UPDATE_THROTTLE] = paiRow[23];
        m_apiIntervals[i][UPDATE_HITS] = paiRow[24];
        m_apiIntervals[i][UPDATE_PING] = paiRow[25];
        m_apiIntervals[i][UPDATE_FPS] = paiRow[26];
        m_apiIntervals[i][UPDATE_SHIELDS] = paiRow[27];
        m_apiIntervals[i][UPDATE_DAMAGE] = paiRow[28];
        m_apiIntervals[i][UPDATE_ECM] = paiRow[29];
        m_apiIntervals[i][UPDATE_CHECKSUM] = paiRow[30];
        m_apiIntervals[i][UPDATE_SCORE] = paiRow[31];
        m_apiIntervals[i][UPDATE_STATS] = paiRow[32];
        m_apiIntervals[i][UPDATE_UNK42] = paiRow[33];
        m_apiIntervals[i][UPDATE_ALLIED] = paiRow[34];
        m_apiIntervals2[i][UPDATE_TURN_Z] = INTERVAL(1, iRow, 1);
        m_apiIntervals2[i][UPDATE_TURN_Y] = INTERVAL(1, iRow, 2);
        m_apiIntervals2[i][UPDATE_TURN_X] = INTERVAL(1, iRow, 3);
        m_apiIntervals2[i][UPDATE_TURN_NOW_Z] = INTERVAL(1, iRow, 4);
        m_apiIntervals2[i][UPDATE_TURN_NOW_Y] = INTERVAL(1, iRow, 5);
        m_apiIntervals2[i][UPDATE_TURN_NOW_X] = INTERVAL(1, iRow, 6);
        m_apiIntervals2[i][UPDATE_UNK48_Z] = INTERVAL(1, iRow, 7);
        m_apiIntervals2[i][UPDATE_UNK48_Y] = INTERVAL(1, iRow, 8);
        m_apiIntervals2[i][UPDATE_UNK48_X] = INTERVAL(1, iRow, 9);
        m_apiIntervals2[i][UPDATE_ALL] = INTERVAL(1, iRow, 10);
        m_apiIntervals2[i][UPDATE_CONTROLS] = INTERVAL(1, iRow, 11);
        m_apiIntervals2[i][UPDATE_WANT_VELOCITY] = INTERVAL(1, iRow, 12);
        m_apiIntervals2[i][UPDATE_VELOCITY] = INTERVAL(1, iRow, 13);
        m_apiIntervals2[i][UPDATE_ACCEL] = INTERVAL(1, iRow, 14);
        m_apiIntervals2[i][UPDATE_POSITION] = INTERVAL(1, iRow, 15);
        m_apiIntervals2[i][UPDATE_AXES] = INTERVAL(1, iRow, 16);
        m_apiIntervals2[i][UPDATE_RIGHT] = INTERVAL(1, iRow, 17);
        m_apiIntervals2[i][UPDATE_ANY] = INTERVAL(1, iRow, 18);
        m_apiIntervals2[i][UPDATE_FULL] = INTERVAL(1, iRow, 19);
        m_apiIntervals2[i][UPDATE_GUNS] = INTERVAL(1, iRow, 20);
        m_apiIntervals2[i][UPDATE_GUESS] = INTERVAL(1, iRow, 21);
        m_apiIntervals2[i][UPDATE_TARGETS] = INTERVAL(1, iRow, 22);
        m_apiIntervals2[i][UPDATE_THROTTLE] = INTERVAL(1, iRow, 23);
        m_apiIntervals2[i][UPDATE_HITS] = INTERVAL(1, iRow, 24);
        m_apiIntervals2[i][UPDATE_PING] = INTERVAL(1, iRow, 25);
        m_apiIntervals2[i][UPDATE_FPS] = INTERVAL(1, iRow, 26);
        m_apiIntervals2[i][UPDATE_SHIELDS] = INTERVAL(1, iRow, 27);
        m_apiIntervals2[i][UPDATE_DAMAGE] = INTERVAL(1, iRow, 28);
        m_apiIntervals2[i][UPDATE_ECM] = INTERVAL(1, iRow, 29);
        m_apiIntervals2[i][UPDATE_CHECKSUM] = INTERVAL(1, iRow, 30);
        m_apiIntervals2[i][UPDATE_SCORE] = INTERVAL(1, iRow, 31);
        m_apiIntervals2[i][UPDATE_STATS] = INTERVAL(1, iRow, 32);
        m_apiIntervals2[i][UPDATE_UNK42] = INTERVAL(1, iRow, 33);
        m_apiIntervals2[i][UPDATE_ALLIED] = INTERVAL(1, iRow, 34);
        m_apiIntervals3[i][UPDATE_TURN_Z] = INTERVAL(2, iRow, 1);
        m_apiIntervals3[i][UPDATE_TURN_Y] = INTERVAL(2, iRow, 2);
        m_apiIntervals3[i][UPDATE_TURN_X] = INTERVAL(2, iRow, 3);
        m_apiIntervals3[i][UPDATE_TURN_NOW_Z] = INTERVAL(2, iRow, 4);
        m_apiIntervals3[i][UPDATE_TURN_NOW_Y] = INTERVAL(2, iRow, 5);
        m_apiIntervals3[i][UPDATE_TURN_NOW_X] = INTERVAL(2, iRow, 6);
        m_apiIntervals3[i][UPDATE_UNK48_Z] = INTERVAL(2, iRow, 7);
        m_apiIntervals3[i][UPDATE_UNK48_Y] = INTERVAL(2, iRow, 8);
        m_apiIntervals3[i][UPDATE_UNK48_X] = INTERVAL(2, iRow, 9);
        m_apiIntervals3[i][UPDATE_ALL] = INTERVAL(2, iRow, 10);
        m_apiIntervals3[i][UPDATE_CONTROLS] = INTERVAL(2, iRow, 11);
        m_apiIntervals3[i][UPDATE_WANT_VELOCITY] = INTERVAL(2, iRow, 12);
        m_apiIntervals3[i][UPDATE_VELOCITY] = INTERVAL(2, iRow, 13);
        m_apiIntervals3[i][UPDATE_ACCEL] = INTERVAL(2, iRow, 14);
        m_apiIntervals3[i][UPDATE_POSITION] = INTERVAL(2, iRow, 15);
        m_apiIntervals3[i][UPDATE_AXES] = INTERVAL(2, iRow, 16);
        m_apiIntervals3[i][UPDATE_RIGHT] = INTERVAL(2, iRow, 17);
        m_apiIntervals3[i][UPDATE_ANY] = INTERVAL(2, iRow, 18);
        m_apiIntervals3[i][UPDATE_FULL] = INTERVAL(2, iRow, 19);
        m_apiIntervals3[i][UPDATE_GUNS] = INTERVAL(2, iRow, 20);
        m_apiIntervals3[i][UPDATE_GUESS] = INTERVAL(2, iRow, 21);
        m_apiIntervals3[i][UPDATE_TARGETS] = INTERVAL(2, iRow, 22);
        m_apiIntervals3[i][UPDATE_THROTTLE] = INTERVAL(2, iRow, 23);
        m_apiIntervals3[i][UPDATE_HITS] = INTERVAL(2, iRow, 24);
        m_apiIntervals3[i][UPDATE_PING] = INTERVAL(2, iRow, 25);
        m_apiIntervals3[i][UPDATE_FPS] = INTERVAL(2, iRow, 26);
        m_apiIntervals3[i][UPDATE_SHIELDS] = INTERVAL(2, iRow, 27);
        m_apiIntervals3[i][UPDATE_DAMAGE] = INTERVAL(2, iRow, 28);
        m_apiIntervals3[i][UPDATE_ECM] = INTERVAL(2, iRow, 29);
        m_apiIntervals3[i][UPDATE_CHECKSUM] = INTERVAL(2, iRow, 30);
        m_apiIntervals3[i][UPDATE_SCORE] = INTERVAL(2, iRow, 31);
        m_apiIntervals3[i][UPDATE_STATS] = INTERVAL(2, iRow, 32);
        m_apiIntervals3[i][UPDATE_UNK42] = INTERVAL(2, iRow, 33);
        m_apiIntervals3[i][UPDATE_ALLIED] = INTERVAL(2, iRow, 34);
        m_apiIntervals4[i][UPDATE_TURN_Z] = INTERVAL(3, 0, 1);
        m_apiIntervals4[i][UPDATE_TURN_Y] = INTERVAL(3, 0, 2);
        m_apiIntervals4[i][UPDATE_TURN_X] = INTERVAL(3, 0, 3);
        m_apiIntervals4[i][UPDATE_TURN_NOW_Z] = INTERVAL(3, 0, 4);
        m_apiIntervals4[i][UPDATE_TURN_NOW_Y] = INTERVAL(3, 0, 5);
        m_apiIntervals4[i][UPDATE_TURN_NOW_X] = INTERVAL(3, 0, 6);
        m_apiIntervals4[i][UPDATE_UNK48_Z] = INTERVAL(3, 0, 7);
        m_apiIntervals4[i][UPDATE_UNK48_Y] = INTERVAL(3, 0, 8);
        m_apiIntervals4[i][UPDATE_UNK48_X] = INTERVAL(3, 0, 9);
        m_apiIntervals4[i][UPDATE_ALL] = INTERVAL(3, 0, 10);
        m_apiIntervals4[i][UPDATE_CONTROLS] = INTERVAL(3, 0, 11);
        m_apiIntervals4[i][UPDATE_WANT_VELOCITY] = INTERVAL(3, 0, 12);
        m_apiIntervals4[i][UPDATE_VELOCITY] = INTERVAL(3, 0, 13);
        m_apiIntervals4[i][UPDATE_ACCEL] = INTERVAL(3, 0, 14);
        m_apiIntervals4[i][UPDATE_POSITION] = INTERVAL(3, 0, 15);
        m_apiIntervals4[i][UPDATE_AXES] = INTERVAL(3, 0, 16);
        m_apiIntervals4[i][UPDATE_RIGHT] = INTERVAL(3, 0, 17);
        m_apiIntervals4[i][UPDATE_ANY] = INTERVAL(3, 0, 18);
        m_apiIntervals4[i][UPDATE_FULL] = INTERVAL(3, 0, 19);
        m_apiIntervals4[i][UPDATE_GUNS] = INTERVAL(3, 0, 20);
        m_apiIntervals4[i][UPDATE_GUESS] = INTERVAL(3, 0, 21);
        m_apiIntervals4[i][UPDATE_TARGETS] = INTERVAL(3, 0, 22);
        m_apiIntervals4[i][UPDATE_THROTTLE] = INTERVAL(3, 0, 23);
        m_apiIntervals4[i][UPDATE_HITS] = INTERVAL(3, 0, 24);
        m_apiIntervals4[i][UPDATE_PING] = INTERVAL(3, 0, 25);
        m_apiIntervals4[i][UPDATE_FPS] = INTERVAL(3, 0, 26);
        m_apiIntervals4[i][UPDATE_SHIELDS] = INTERVAL(3, 0, 27);
        m_apiIntervals4[i][UPDATE_DAMAGE] = INTERVAL(3, 0, 28);
        m_apiIntervals4[i][UPDATE_ECM] = INTERVAL(3, 0, 29);
        m_apiIntervals4[i][UPDATE_CHECKSUM] = INTERVAL(3, 0, 30);
        m_apiIntervals4[i][UPDATE_SCORE] = INTERVAL(3, 0, 31);
        m_apiIntervals4[i][UPDATE_STATS] = INTERVAL(3, 0, 32);
        m_apiIntervals4[i][UPDATE_UNK42] = INTERVAL(3, 0, 33);
        m_apiIntervals4[i][UPDATE_ALLIED] = INTERVAL(3, 0, 34);
    }
    m_hSocket = OpenUdpSocket(wPort, false);
    if (m_hSocket == 0)
    {
        g_cLog.Printf("Could not get descriptor for port [%d] shutting down", wPort);
        _exit(1);
    }
    m_pcDefaultSender = new CPlayer;
    m_pcDefaultSender->m_pNet = new CGameNet;
    m_pcDefaultSender->SetName("!-PROXY-!", 1);
    m_pcSender = m_pcDefaultSender;
    m_pcMsgQueue = new CRemoteMsgQueue;
    m_bHostSet = false;
    m_cSquadQueries.Clear();
}

// FUNCTION: AOA_2_8_0 0x488070
void CAOAComm::SendKeepAlive(BYTE ucSelf, int eAlive)
{
    if (!g_pcWorld->m_acSelf[ucSelf].IsChatEnabled())
        return;
    CGameNet* pcPeer = g_pcWorld->m_acSelf[ucSelf].m_pNet;
    if (pcPeer == NULL)
    {
        g_cLog.Printf("WARNING ::SendKeepAlive pcPeer NULL");
        return;
    }
    if (eAlive < 0 || eAlive >= 2)
    {
        g_cLog.Printf("WARNING ::SendKeepAlive bad eAlive type %d", eAlive);
        return;
    }
    pcPeer->m_cServer.m_abData[0] = (BYTE)eAlive;
    m_dwLastSend = g_pcTime->m_dwNow;
    SendToPeer(&g_pcWorld->m_acSelf[ucSelf].m_pNet->m_cServer, 1, PACKET_KEEP_ALIVE, false);
}

// FUNCTION: AOA_2_8_0 0x488180
void CAOAComm::RequestNewShipLoad(const char* pcShip)
{
    g_cLog.Printf("Requesting new ship [%s]", pcShip);
    if (!g_pcWorld->GetSelf()->IsChatEnabled())
    {
        g_cLog.Printf("WARNING ::RequestNewShipLoad player 0 not connected");
        return;
    }
    strcpy(PEER_MSG(char, g_pcWorld->GetSelf()), pcShip);
    SendRetry(&g_pcWorld->GetSelf()->m_pNet->m_cServer, 0x40, PACKET_REQUEST_SHIP_LOAD, 0, false);
}

// FUNCTION: AOA_2_8_0 0x488230
void CAOAComm::SendImpactMissile(BYTE ucSelf, CGameShip* pcObjMissile, CGameShip* pcObj, BYTE bTarget)
{
    if (pcObjMissile == NULL)
    {
        g_cLog.Printf("WARNING ::SendImpactMissile pcObjMissile NULL");
        return;
    }
    if (ucSelf == 0xff)
    {
        for (int i = 1; i < g_pcWorld->m_ucMaxPlayers; i++)
        {
            CPlayer* pcSelf = &g_pcWorld->m_acSelf[i];
            if (pcSelf->m_bActive && pcSelf->m_pNet != NULL)
            {
                SImpactMissile* psMsg = PEER_MSG(SImpactMissile, pcSelf);
                psMsg->m_dwMissile = pcObjMissile->m_dwNetId;
                if (pcObj != NULL)
                    psMsg->m_dwTarget = pcObj->m_dwNetId;
                else
                    psMsg->m_dwTarget = 0;
                psMsg->m_fX = pcObjMissile->m_sState.m_vPos.x;
                psMsg->m_fY = pcObjMissile->m_sState.m_vPos.y;
                psMsg->m_fZ = pcObjMissile->m_sState.m_vPos.z;
                psMsg->m_bTarget = bTarget;
                SendRetry(&pcSelf->m_pNet->m_cServer, sizeof(SImpactMissile), PACKET_IMPACT_MISSILE, (BYTE)pcSelf->m_dwNetId, false);
            }
        }
    }
    else
    {
        CPlayer* pcSelf = &g_pcWorld->m_acSelf[ucSelf];
        if (pcSelf->m_bActive && pcSelf->m_pNet != NULL)
        {
            SImpactMissile* psMsg = PEER_MSG(SImpactMissile, pcSelf);
            psMsg->m_dwMissile = pcObjMissile->m_dwNetId;
            if (pcObj != NULL)
                psMsg->m_dwTarget = pcObj->m_dwNetId;
            else
                psMsg->m_dwTarget = 0;
            psMsg->m_fX = pcObjMissile->m_sState.m_vPos.x;
            psMsg->m_fY = pcObjMissile->m_sState.m_vPos.y;
            psMsg->m_fZ = pcObjMissile->m_sState.m_vPos.z;
            psMsg->m_bTarget = bTarget;
            SendRetry(&pcSelf->m_pNet->m_cServer, sizeof(SImpactMissile), PACKET_IMPACT_MISSILE, (BYTE)pcSelf->m_dwNetId, false);
        }
    }
}

// FUNCTION: AOA_2_8_0 0x4883f0
// ?SendToPeer@CAOAComm@@QAEXPAVCSockAddr@@_N@Z
void CAOAComm::SendToPeer(CSockAddr* pcPacket, bool bKeepBody)
{
    m_cMutexF44.Lock();
    m_dwLastSend = g_pcTime->m_dwNow;
    SendPacket(m_hSocket, pcPacket, bKeepBody);
    pcPacket->AddSent(m_uLastSentSize);
    m_cMutexF44.Unlock();
}

// FUNCTION: AOA_2_8_0 0x488450
// ?SendRetry@CAOAComm@@QAEXPAVCSockAddr@@E_N@Z
void CAOAComm::SendRetry(CSockAddr* pcPacket, BYTE ucSelf, bool bAlways)
{
    if (pcPacket == NULL)
        return;
    SRetryPacket* psRetry;
    for (psRetry = m_psRetries; psRetry != NULL; psRetry = psRetry->m_psNext)
    {
        // without the id and the type at the end
        if (memcmp(pcPacket->m_abData, psRetry->m_pcPacket->m_abData, pcPacket->m_uSize - sizeof(SRetryTrailer)) == 0 && ucSelf == psRetry->m_ucSelf)
        {
            g_cLog.Printf("CAOAComm::SendRetry duplicate retry attempted");
            return;
        }
    }
    psRetry = new SRetryPacket;
    *psRetry->m_pcPacket = *pcPacket;
    psRetry->m_dwId = m_dwNextRetry;
    m_dwNextRetry++;
    psRetry->m_byType = pcPacket->m_cTrailer.m_byType;
    psRetry->m_bAlways = bAlways;
    psRetry->m_dwAddr = pcPacket->m_cAddr.sin_addr.s_addr;
    if (psRetry->m_dwAddr == 0)
    {
        delete psRetry;
        return;
    }
    m_cMutexF48.Lock();
    psRetry->m_psNext = m_psRetries;
    m_psRetries = psRetry;
    m_cMutexF48.Unlock();
    SetNextEvent(EVENT_RETRY_MESSAGES);
    psRetry->m_ucSelf = ucSelf;
    SRetryTrailer* psTrailer = (SRetryTrailer*)&psRetry->m_pcPacket->m_abData[psRetry->m_pcPacket->m_uSize];
    psRetry->m_pcPacket->m_uSize += sizeof(SRetryTrailer);
    psTrailer->m_dwId = psRetry->m_dwId;
    psTrailer->m_byType = psRetry->m_pcPacket->m_cTrailer.m_byType;
    psRetry->m_pcPacket->m_cTrailer.m_byType = PACKET_RETRY;
    SendToPeer(psRetry->m_pcPacket, true);
}

// FUNCTION: AOA_2_8_0 0x488680
void CAOAComm::SendHitPowerup(DWORD dwNetId)
{
    CPlayer* pcSelf = g_pcWorld->GetSelf();
    if (!pcSelf->IsChatEnabled())
    {
        g_cLog.Printf("WARNING: server not connected on SendHitPowerup");
        return;
    }
    *PEER_MSG(DWORD, pcSelf) = dwNetId;
    SendRetry(&pcSelf->m_pNet->m_cServer, sizeof(DWORD), PACKET_HIT_POWERUP, 0, false);
}

// FUNCTION: AOA_2_8_0 0x4886f0
bool CAOAComm::IsPlayerKnown(const char* pcName, DWORD* pdwId)
{
    return false;
}

// FUNCTION: AOA_2_8_0 0x488700
// ?SendTerrainLoaded@CAOAComm@@QAEXE@Z
void CAOAComm::SendTerrainLoaded(BYTE bLoaded)
{
    if (m_pcPeerAddr != NULL)
    {
        bool* pbMsg = STATION_MSG(bool);
        *pbMsg = bLoaded;
        if (bLoaded)
            SendRetry(m_pcPeerAddr, sizeof(bool), PACKET_TERRAIN_LOADED, 0, true);
        else
        {
            SendToPeer(m_pcPeerAddr, sizeof(bool), PACKET_TERRAIN_LOADED, false);
            *pbMsg = false;
            SendToPeer(m_pcPeerAddr, sizeof(bool), PACKET_TERRAIN_LOADED, false);
            *pbMsg = false;
            CSockAddr* pcPacket = m_pcPeerAddr;
            pcPacket->SetSize(sizeof(bool));
            pcPacket->SetType(PACKET_TERRAIN_LOADED);
            SendToPeer(pcPacket, false);
        }
    }
    CPlayer* pcSelf = g_pcWorld->GetSelf();
    if (pcSelf->IsChatEnabled())
    {
        bool* pbMsg = PEER_MSG(bool, pcSelf);
        *pbMsg = bLoaded;
        if (bLoaded)
            SendRetry(&pcSelf->m_pNet->m_cServer, sizeof(bool), PACKET_TERRAIN_LOADED, 0, false);
        else
        {
            SendToPeer(&pcSelf->m_pNet->m_cServer, sizeof(bool), PACKET_TERRAIN_LOADED, false);
            *pbMsg = false;
            SendToPeer(&pcSelf->m_pNet->m_cServer, sizeof(bool), PACKET_TERRAIN_LOADED, false);
            *pbMsg = false;
            SendToPeer(&pcSelf->m_pNet->m_cServer, sizeof(bool), PACKET_TERRAIN_LOADED, false);
        }
    }
}

// FUNCTION: AOA_2_8_0 0x4889b0
void CAOAComm::ReceiveExtraPacket()
{
    g_cLog.Printf("No extra packet handler");
}

// FUNCTION: AOA_2_8_0 0x4889d0
void CAOAComm::SetServerHost(const char* pcHost)
{
    m_bHostSet = true;
    strcpy(m_acServerHost, pcHost);
}

// Fills the offline arena: a flag for each fight, and two pairs of guards.
// FUNCTION: AOA_2_8_0 0x488a10
void CAOAComm::RunOffline()
{
    long lInterval;
    CGameShip* pcRing;
    for (int i = 0; g_asFlags[i].m_szName[0] != '~'; i++)
    {
        SLoadObject sObject;
        memset(&sObject, 0, sizeof(sObject));
        strcpy(sObject.m_szVesselName, "BotFlag");
        strcpy(sObject.m_szDataBaseName, "AoAObjects.odb");
        sObject.m_dwNetId = 0;
        sObject.m_dwTime = 0;
        strcpy(sObject.m_szName, g_asFlags[i].m_szName);
        sObject.m_fX = g_asFlags[i].m_vPos.x;
        sObject.m_fY = g_asFlags[i].m_vPos.y;
        sObject.m_fZ = g_asFlags[i].m_vPos.z;
        sObject.m_vGateExit.x = 0.0f;
        sObject.m_vGateExit.y = 0.0f;
        sObject.m_vGateExit.z = 0.0f;
        sObject.m_dwTeamTag = 0;
        sObject.m_ucOwnTeamSlot = 1;
        sObject.m_ucOtherTeamSlot = 1;
        sObject.m_iTerrainType = TERRAIN_FLAG;
        g_pcWorld->LoadObject(&sObject);
    }
    g_pcWorld->m_pParams->GetValue("SPAWNAISEVERY", &lInterval);
    pcRing = g_pcWorld->FindObjectByName("NavRing1");
    if (pcRing != NULL)
    {
        g_pcWorld->m_pcSpawnHdlr->Add(pcRing, "Guard1 [bot]", "Grathven", -16871.0f, 88916.0f, 0.0f, lInterval);
        g_pcWorld->m_pcSpawnHdlr->Add(pcRing, "Guard2 [bot]", "Grathven", -16871.0f, 68916.0f, 2000.0f, lInterval);
    }
    pcRing = g_pcWorld->FindObjectByName("NavRing2");
    if (pcRing != NULL)
    {
        g_pcWorld->m_pcSpawnHdlr->Add(pcRing, "Guard3 [bot]", "Vasa Chovo", 37647.0f, 65916.0f, 0.0f, lInterval);
        g_pcWorld->m_pcSpawnHdlr->Add(pcRing, "Guard4 [bot]", "Vasa Chovo", 37647.0f, 65916.0f, 2000.0f, lInterval);
    }
    else
        g_cLog.Printf("Nav2 not found");
}

// FUNCTION: AOA_2_8_0 0x488c70
void CAOAComm::BeginConnect()
{
    while (RecvPacket(m_hSocket, &m_cPeer))
        ;
}

// FUNCTION: AOA_2_8_0 0x488cb0
void CAOAComm::EndConnect()
{
    while (RecvPacket(m_hSocket, &m_cPeer))
        ;
    m_bConnecting = false;
}

// FUNCTION: AOA_2_8_0 0x488cf0
// ?RetryMessages@CAOAComm@@QAEXXZ
void CAOAComm::RetryMessages()
{
    if (m_psRetries == NULL)
        return;
    m_cMutexF48.Lock();
    SRetryPacket* psRetry;
restart:
    psRetry = GetRetries();
    if (psRetry != NULL)
    {
        do
        {
            if (!(psRetry->m_bAlways || g_pcWorld->m_acSelf[psRetry->m_ucSelf].IsChatEnabled()))
            {
                RemoveRetry(psRetry->m_dwId);
                goto restart;
            }
            if (g_pcWorld->m_acSelf[psRetry->m_ucSelf].m_bRetries)
                SendToPeer(psRetry->m_pcPacket, true);
            psRetry = psRetry->m_psNext;
        } while (psRetry != NULL);
    }
    m_cMutexF48.Unlock();
}

// The messages that Poll handles itself (placeholder names, but for those in log texts).
inline void CAOAComm::SendConfirm(CSockAddr* pcPacket, DWORD dwId)
{
    *(DWORD*)pcPacket->m_abData = dwId;
    SendToPeer(pcPacket, sizeof(DWORD), PACKET_CONFIRM, false);
}

inline void CAOAComm::SendConfirm(DWORD dwId)
{
    CSockAddr cPacket;
    cPacket.Set(inet_addr(m_cPeer.GetHost()), m_cPeer.GetPort());
    SendConfirm(&cPacket, dwId);
}

inline void CAOAComm::ReceiveRatings()
{
    float* pfMsg = (float*)m_cPeer.m_abData;
    g_pcWorld->m_pcDeathStats->SetRatings(pfMsg[0], pfMsg[1], pfMsg[2]);
}

inline void CAOAComm::ReceiveShiftScore()
{
    SShiftScore* psMsg = (SShiftScore*)m_cPeer.m_abData;
    g_pcWorld->ShiftScore(psMsg->m_dwId, psMsg->m_lShift);
}

inline void CAOAComm::ReceiveHaveDied()
{
    SHaveDied* psMsg = (SHaveDied*)m_cPeer.m_abData;
    g_pcWorld->DoHaveDiedTrivia(psMsg->m_dwKilled, psMsg->m_dwKiller);
}

inline void CAOAComm::ReceiveEWEffect()
{
    g_pcWorld->SetEWEffectiveness(*(float*)m_cPeer.m_abData);
    g_cLog.Printf("Set EW effectiveness to- %f", g_pcWorld->m_fEWEffectiveness);
}

inline void CAOAComm::ReceiveMissilePredict()
{
    g_pcWorld->SetMissilePredict(*(float*)m_cPeer.m_abData);
    g_cLog.Printf("Set Missile Predict Factor to- %f", g_pcWorld->m_fMissilePredict);
}

inline void CAOAComm::ReceiveECMEffect()
{
    g_pcWorld->SetECMEffectiveness(*(float*)m_cPeer.m_abData);
    g_cLog.Printf("Set ECM effectiveness to- %f", g_pcWorld->m_fECMEffectiveness);
}

inline void CAOAComm::ReceiveMissileFactors()
{
    float* pfMsg = (float*)m_cPeer.m_abData;
    g_pcWorld->SetEWEffectiveness(pfMsg[0]);
    g_pcWorld->SetECMEffectiveness(pfMsg[1]);
    g_pcWorld->SetECMAccel(pfMsg[2]);
    g_cLog.Printf("overall[%.2f] Missile[%.2f] Accel Factor[%.2f]", pfMsg[0], pfMsg[1], pfMsg[2]);
}

inline void CAOAComm::ReceiveTurretGroupStatus()
{
    g_pcWorld->ProcessTurretGroupStatus((STurretGroupStatus*)m_cPeer.m_abData);
}

inline void CAOAComm::ReceiveSolicitation()
{
    g_pcWorld->AddSolicitation((SSquadInvite*)m_cPeer.m_abData);
}

inline void CAOAComm::ReceiveInvite()
{
    g_pcWorld->AddInvite((SSquadInvite*)m_cPeer.m_abData);
}

inline void CAOAComm::ReceiveSquadRoster()
{
    g_cLog.Printf("WARNING -- CAOAComm::ReceiveSquadRoster");
}

inline void CAOAComm::ReceiveRemoteXmit()
{
    unsigned int i;
    SStationText* psMsg = (SStationText*)m_cPeer.m_abData;
    g_cLog.Printf("cePacketRemoteXmit data[%d] Enum[%d] [%s]", (WORD)psMsg->m_sValid, ((SStationText*)m_cPeer.m_abData)->m_iType, ((SStationText*)m_cPeer.m_abData)->m_acText);
    for (i = 0; i < m_cListeners.GetCount(); i++)
        m_cListeners[i]->ReceiveRemoteLogData(psMsg, m_pcSender->m_pPlayer);
}

inline void CAOAComm::ReceiveToggleInvulnerable()
{
    g_pcWorld->ToggleInvulnerable();
}

inline void CAOAComm::ReceiveNewSquadLeader()
{
    g_pcWorld->SetNewSquadLeader((SNewSquadLeader*)m_cPeer.m_abData);
}

inline void CAOAComm::ReceiveHeldInZone()
{
    g_pcWorld->SetHeldInZone((SHeldInZone*)m_cPeer.m_abData);
}

inline void CAOAComm::ReceiveRemoveObjects()
{
    g_pcWorld->RemoveObjects((DWORD*)m_cPeer.m_abData);
}

inline void CAOAComm::ReceiveMessageBox()
{
    unsigned int i;
    for (i = 0; i < m_cChatListeners.GetCount(); i++)
        m_cChatListeners[i]->StationMessageBox((char*)m_cPeer.m_abData);
}

inline void CAOAComm::ReceiveHandleMissing()
{
    unsigned int i;
    for (i = 0; i < m_cChatListeners.GetCount(); i++)
        m_cChatListeners[i]->OnHandleMissing(((SAttachHandle*)m_cPeer.m_abData)->m_acHandle, ((SAttachHandle*)m_cPeer.m_abData)->m_acPassword);
}

inline void CAOAComm::ReceiveToggleRetryInterface()
{
    BYTE* pbMsg = (BYTE*)m_cPeer.m_abData;
    m_pcSender->m_bRetries = *pbMsg;
    g_cLog.Printf("CAOAComm::ReceiveToggleRetryInterface [%s]:[%s]", m_pcSender->m_szName, *pbMsg ? "ENABLED" : "DISABLED");
}

inline void CAOAComm::ReceiveLoadTune()
{
    g_cLog.Printf("CAOAComm::ReceiveLoadTune()");
    char* pcFile = (char*)m_cPeer.m_abData;
    pcFile[0x100] = '\0';
    g_pcWorld->LoadTune(pcFile);
}

// FUNCTION: AOA_2_8_0 0x488e40
// ?Poll@CAOAComm@@UAEXXZ
void CAOAComm::Poll()
{
    m_cMutexEc8.Unlock();
    m_cMutexEc8.Lock();
    while (RecvPacket(m_hSocket, &m_cPeer))
    {
        if (!m_bAcceptPackets)
            continue;
        g_pcWorld->GetSelf()->m_pNet->m_cServer.AddRecv(m_uLastRecvSize);
        if (IsBanned(m_cPeer.GetAddr()))
        {
            g_cLog.Printf("!!Received from BANNED [%s]", m_cPeer.GetHost());
            continue;
        }
        bool bRetried = false;
        BYTE ucFrom;
        if (m_cPeer.m_cTrailer.m_byType == PACKET_RETRY)
        {
            ucFrom = GetWhoSentServer(&m_cPeer);
            if (ucFrom != 0xff)
            {
                m_cPeer.SetSize(m_cPeer.m_uSize - 5);
                m_cPeer.SetType(m_cPeer.m_abData[m_cPeer.m_uSize + 4]);
                DWORD dwId = *(DWORD*)&m_cPeer.m_abData[m_cPeer.m_uSize];
                SendConfirm(dwId);
                bRetried = true;
                if (!m_pcSender->m_pcRetryIds->Add(dwId))
                    continue;
            }
        }
        else
            ucFrom = GetWhoSentServer(&m_cPeer);
        if (ucFrom == 0xff)
        {
            g_cLog.Printf("!!Received [%d] from NO ONE [%s:%d]", m_cPeer.m_cTrailer.m_byType,
                          m_cPeer.GetHost(), m_cPeer.GetPort());
            continue;
        }
        m_pcSender->m_pNet->Touch();
        switch (m_cPeer.m_cTrailer.m_byType)
        {
        case PACKET_CONFIRM:
            m_cMutexF48.Lock();
            RemoveRetry(*(DWORD*)m_cPeer.m_abData);
            m_cMutexF48.Unlock();
            OnPacketConfirmed();
            break;
        case PACKET_PONG:
            ReceivePing();
            break;
        case 0x08:
            BouncePing();
            break;
        case 0x55:
            ReceiveRatings();
            break;
        case 0x56:
            ReceiveShiftScore();
            break;
        case 0x38:
            ReceiveHaveDied();
            break;
        case 0x67:
            ReceiveEWEffect();
            break;
        case 0x68:
            ReceiveMissilePredict();
            break;
        case 0x66:
            ReceiveECMEffect();
            break;
        case 0x69:
            ReceiveMissileFactors();
            break;
        case PACKET_TURRET_STATUS:
            ReceiveTurretGroupStatus();
            break;
        case 0x5b:
            ReceiveSolicitation();
            break;
        case 0x5c:
            ReceiveInvite();
            break;
        case 0x7d:
            ReceiveSquadRoster();
            break;
        case PACKET_REPORT_LOG:
            ReceiveRemoteXmit();
            break;
        case 0x81:
            ReceiveToggleInvulnerable();
            break;
        case 0x82:
            ReceiveNewSquadLeader();
            break;
        case 0x83:
            ReceiveHeldInZone();
            break;
        case 0x8d:
            ReceiveRemoveObjects();
            break;
        case PACKET_STATION_CHAT:
            ReceiveStationChat();
            break;
        case 0x9c:
            ReceiveMessageBox();
            break;
        case 0x9e:
            ReceiveHandleMissing();
            break;
        case 0xa2:
            ReceiveToggleRetryInterface();
            break;
        case 0xac:
            ReceiveLoadTune();
            break;
        default:
            ReceiveExtraPacket();
            break;
        }
        if (bRetried)
            OnRetriedPacket();
    }
}

// FUNCTION: AOA_2_8_0 0x4895a0
// ?SendToPeer@CAOAComm@@QAEXPAVCSockAddr@@IE_N@Z
void CAOAComm::SendToPeer(CSockAddr* pcPacket, unsigned int uSize, BYTE byType, bool bKeepBody)
{
    pcPacket->SetSize(uSize);
    pcPacket->SetType(byType);
    SendToPeer(pcPacket, bKeepBody);
}

// FUNCTION: AOA_2_8_0 0x489610
void CAOAComm::SendIHaveDied(DWORD dwKiller)
{
    if (!g_pcWorld->GetSelf()->IsChatEnabled())
    {
        g_cLog.Printf("CAOAComm::SendIHaveDied offline");
        return;
    }
    memset(PEER_MSG(DWORD, g_pcWorld->GetSelf()), 0, sizeof(DWORD));
    *PEER_MSG(DWORD, g_pcWorld->GetSelf()) = dwKiller;
    SendRetry(&g_pcWorld->GetSelf()->m_pNet->m_cServer, sizeof(DWORD), PACKET_HAVE_DIED, 0, false);
}

// FUNCTION: AOA_2_8_0 0x4896a0
void CAOAComm::SendHitFlag(BYTE ucSelf, DWORD dwNetId, BYTE bOn, DWORD dwSelfId)
{
    CPlayer* pcSelf = &g_pcWorld->m_acSelf[ucSelf];
    if (pcSelf->m_pNet == NULL)
    {
        g_cLog.Printf("WARNING ::SendHitFlag NULL Peer");
        return;
    }
    if (!pcSelf->IsChatEnabled())
    {
        g_cLog.Printf("WARNING ::SendHitFlag Not Conected");
        return;
    }
    CSockAddr* pcPacket = &pcSelf->m_pNet->m_cServer;
    SHitFlag* psMsg = (SHitFlag*)pcPacket->m_abData;
    psMsg->m_dwFlag = dwNetId;
    psMsg->m_bSameTeam = bOn;
    psMsg->m_dwHolder = dwSelfId;
    SendRetry(pcPacket, sizeof(SHitFlag), PACKET_HIT_FLAG, 0, false);
}

// FUNCTION: AOA_2_8_0 0x489750
void CAOAComm::BouncePing()
{
    SPing* P = (SPing*)m_cPeer.m_abData;
    if (m_pcSender->m_pNet == NULL)
    {
        m_dwUnkef0 = 0;
        m_dwUnkef4 = 0;
        P->m_wUnk0a = 0;
        P->m_wUnk08 = 0;
    }
    P->ubPlayer = (BYTE)g_pcWorld->GetSelf()->m_dwNetId;
    CPlayer* pcSelf = &g_pcWorld->m_acSelf[m_bySender];
    if (pcSelf->m_pNet == NULL)
        g_cLog.Printf("WARNING ::BouncePing tried to set history on a NULL sPing struct! last:[%d] P->ubPlayer[%d]",
                      m_bySender, P->ubPlayer);
    else if (pcSelf->IsChatEnabled())
        pcSelf->m_pNet->m_cPings.Add(P->m_wPing);
    SendToPeer(&m_cPeer, sizeof(SPing), PACKET_PONG, false);
}

// Stops the ships nobody has told anything about for a while.
// FUNCTION: AOA_2_8_0 0x489860
void CAOAComm::ZeroOutOfRange()
{
    if (!g_pcWorld->GetSelf()->IsChatEnabled())
        return;
    DWORD dwNow = g_pcTime->m_dwNow;
    for (unsigned int i = 1; i < g_pcWorld->m_ucMaxPlayers; i++)
    {
        CPlayer* pcSelf = &g_pcWorld->m_acSelf[i];
        if (pcSelf->m_bActive && pcSelf->m_sState.m_dwControlsEnd < dwNow)
        {
            pcSelf->m_sState.m_vAccel.x = 0.0f;
            pcSelf->m_sState.m_vAccel.y = 0.0f;
            pcSelf->m_sState.m_vAccel.z = 0.0f;
            pcSelf->m_sState.m_vVelocity.x = 0.0f;
            pcSelf->m_sState.m_vVelocity.y = 0.0f;
            pcSelf->m_sState.m_vVelocity.z = 0.0f;
            pcSelf->m_sState.m_fSpeed = 0.0f;
            pcSelf->m_sState.m_dwControls = 0;
        }
    }
}

// FUNCTION: AOA_2_8_0 0x489900
void CAOAComm::ReceivePing()
{
    SPing* psPing = (SPing*)m_cPeer.m_abData;
    CGameNet* pcPeer = g_pcWorld->m_acSelf[psPing->ubPlayer].m_pNet;
    if (pcPeer == NULL)
    {
        g_cLog.Printf("!!!!!!! WARNING: BouncePing tried to set history on a NULL sPing struct! last:[%d] psPing->ubPlayer[%d]",
                      m_bySender, psPing->ubPlayer);
        return;
    }
    if (!g_pcWorld->m_acSelf[psPing->ubPlayer].IsChatEnabled())
    {
        g_cLog.Printf("Received a ping from %d but they're not connected!?", psPing->ubPlayer);
        return;
    }
    pcPeer->m_cPings.m_bUnk24 = true;
    pcPeer->m_cPings.Add(g_pcTime->m_dwNow - psPing->m_dwTime);
    pcPeer->m_cPings.m_bUnk1c = false;
}

// FUNCTION: AOA_2_8_0 0x4899a0
void CAOAComm::SetTimeout(DWORD dwMs)
{
    m_dwTimeout = g_pcTime->m_dwNow + dwMs;
    m_dwNextConnectTry = 0;
}

// FUNCTION: AOA_2_8_0 0x4899d0
int CAOAComm::SendConnectRequest(SStationLogin* pLogin, CSockAddr* pAddr, char cMode)
{
    if (g_pcTime->Now() > m_dwTimeout)
    {
        m_bConnecting = false;
        return CONNECT_TIMEOUT;
    }
    if (g_pcTime->m_dwNow < m_dwNextConnectTry)
        return m_iState;
    m_dwNextConnectTry = g_pcTime->m_dwNow + 2000;
    SConnectRequest* psMsg = (SConnectRequest*)pAddr->m_abData;
    memset(psMsg, 0, sizeof(*psMsg));
    psMsg->m_sLogin = *pLogin;
    psMsg->m_byType = 0;
    m_bConnecting = true;
    psMsg->m_iMajor = g_iVersionMajor;
    psMsg->m_iMinor = g_iVersionMinor;
    psMsg->m_iBuild = g_iVersionBuild;
    psMsg->m_bMode = cMode != 0;
    g_cLog.Printf("CAOAComm::SendConnectRequest to %s:%d", pAddr->GetHost(), pAddr->GetPort());
    SendToPeer(pAddr, sizeof(SConnectRequest), PACKET_CONNECT, false);
    return CONNECT_PENDING;
}

// FUNCTION: AOA_2_8_0 0x489b00
void CAOAComm::SendRemoteCommand(const char* pcA, const char* pcB, BYTE ucTo)
{
    char acCommand[0x200];
    strcpy(acCommand, pcA);
    strcat(acCommand, pcB);
    SChatLineMsg sMsg;
    g_cLog.Printf("sending [%s] to %d as remote command", acCommand, ucTo);
    strcpy(sMsg.m_acText, acCommand);
    sMsg.m_ucFrom = (BYTE)g_pcWorld->GetSelf()->m_dwNetId;
    sMsg.m_wFlags = 2;
    SendChatLine(&sMsg, 0);
}

// FUNCTION: AOA_2_8_0 0x489c80
// ?SendCollisionKtx@CAOAComm@@QAEXEKKPBU_D3DVECTOR@@@Z
void CAOAComm::SendCollisionKtx(BYTE ucSelf, DWORD dwNetIdS, DWORD dwNetIdT, const D3DVECTOR* pvVelocity)
{
    if (g_pcWorld->m_acSelf[ucSelf].m_pNet == NULL)
    {
        g_cLog.Printf("WARNING: CAOAComm::SendCollisionKtx peer %d not valid", ucSelf);
        return;
    }
    CSockAddr* pcPacket = &g_pcWorld->m_acSelf[ucSelf].m_pNet->m_cServer;
    SCollisionMsg* psMsg = (SCollisionMsg*)pcPacket->m_abData;
    psMsg->m_dwNetIdS = dwNetIdS;
    psMsg->m_dwNetIdT = dwNetIdT;
    psMsg->m_fX = pvVelocity->x;
    psMsg->m_fY = pvVelocity->y;
    psMsg->m_fZ = pvVelocity->z;
    SendRetry(pcPacket, sizeof(SCollisionMsg), PACKET_COLLISION, ucSelf, false);
}

// FUNCTION: AOA_2_8_0 0x489d10
void CAOAComm::SendImQuitting(BYTE ucSelf, int iReason)
{
    g_cLog.Printf("NORMAL ::SendImQuitting sent friendly quit message [%d]", iReason);
    CPlayer* pcSelf = &g_pcWorld->m_acSelf[ucSelf];
    if (pcSelf->m_pNet == NULL)
    {
        g_cLog.Printf("WARNING ::SendImQuitting NULL Peer");
        return;
    }
    if (!pcSelf->IsChatEnabled())
    {
        g_cLog.Printf("WARNING ::SendImQuitting Not Conected");
        return;
    }
    CSockAddr* pcPacket = &pcSelf->m_pNet->m_cServer;
    BYTE* pucMsg = pcPacket->m_abData;
    *pucMsg = (BYTE)iReason;
    SendToPeer(pcPacket, 1, PACKET_QUITTING, false);
    *pucMsg = (BYTE)iReason;
    SendToPeer(pcPacket, 1, PACKET_QUITTING, false);
    *pucMsg = (BYTE)iReason;
    SendToPeer(pcPacket, 1, PACKET_QUITTING, false);
    pcPacket = m_pcPeerAddr;
    if (pcPacket == NULL)
    {
        g_cLog.Printf("CAOAComm::SendImQuitting station packet NULL");
        return;
    }
    pucMsg = pcPacket->m_abData;
    *pucMsg = (BYTE)iReason;
    SendToPeer(m_pcPeerAddr, 1, PACKET_QUITTING, false);
    *pucMsg = (BYTE)iReason;
    SendToPeer(m_pcPeerAddr, 1, PACKET_QUITTING, false);
    *pucMsg = (BYTE)iReason;
    SendToPeer(m_pcPeerAddr, 1, PACKET_QUITTING, false);
}

// FUNCTION: AOA_2_8_0 0x489fd0
void CAOAComm::SendEmitSound(BYTE ucSelf, DWORD dwNetId, unsigned short usSound)
{
    CPlayer* pcSelf = &g_pcWorld->m_acSelf[ucSelf];
    if (pcSelf->m_pNet == NULL)
    {
        g_cLog.Printf("WARNING ::SendEmitSound NULL Peer");
        return;
    }
    if (!pcSelf->IsChatEnabled())
    {
        g_cLog.Printf("WARNING ::SendEmitSound Not Connected");
        return;
    }
    CSockAddr* pcPacket = &pcSelf->m_pNet->m_cServer;
    SEmitSound* psMsg = (SEmitSound*)pcPacket->m_abData;
    psMsg->m_usSound = usSound;
    psMsg->m_dwNetId = dwNetId;
    SendRetry(pcPacket, 6, PACKET_EMIT_SOUND, ucSelf, false);
}

// FUNCTION: AOA_2_8_0 0x48a080
void CAOAComm::SendDisableObject(BYTE ucSelf, unsigned short usId, long lMillis)
{
    CPlayer* pcPlayer = &g_pcWorld->m_acSelf[ucSelf];
    if (pcPlayer == NULL)
    {
        g_cLog.Printf("PANIC -- CAOAComm::SendDisableObject null pcPlayer [%d]", ucSelf);
        return;
    }
    if (pcPlayer->m_pNet != NULL && pcPlayer->IsChatEnabled())
    {
        CSockAddr* pcPacket = &pcPlayer->m_pNet->m_cServer;
        SDisableObject* psMsg = (SDisableObject*)pcPacket->m_abData;
        psMsg->m_usId = usId;
        psMsg->m_lMillis = lMillis;
        SendRetry(pcPacket, sizeof(SDisableObject), PACKET_DISABLE_OBJECT, ucSelf, false);
    }
}

// FUNCTION: AOA_2_8_0 0x48a120
void CAOAComm::SendGetSquadRecord(DWORD dwSquad)
{
    if (m_pcPeerAddr == NULL)
    {
        g_cLog.Printf("WARNING CAOAComm::SendGetSquadRecord for [%d] but station packet is null", dwSquad);
        return;
    }
    SSquadQuery* psQuery = m_cSquadQueries.GetFirst();
    while (psQuery != NULL)
    {
        if (psQuery->m_dwSquad == dwSquad)
            return;
        psQuery = m_cSquadQueries.GetNext();
    }
    psQuery = new SSquadQuery;
    memset(psQuery, 0, sizeof(*psQuery));
    psQuery->m_dwSquad = dwSquad;
    m_cSquadQueries.Add(psQuery);
    delete psQuery;
    SSquadRequest* psMsg = STATION_MSG(SSquadRequest);
    memset(psMsg, 0, sizeof(*psMsg));
    psMsg->m_dwRequest = ++m_dwLastRequest;
    psMsg->m_cCommand = SQUAD_GET_RECORD;
    psMsg->m_dwSquad = dwSquad;
    SendRetry(m_pcPeerAddr, sizeof(SSquadRequest), PACKET_SQUAD_REQUEST, 0, true);
}

// FUNCTION: AOA_2_8_0 0x48a220
void CAOAComm::SendInviteToSquad(const char* pcHandle, const char* pcSquad)
{
    if (m_pcPeerAddr == NULL)
    {
        g_cLog.Printf("WARNING CAOAComm::SendInviteToSquad station packet is null");
        return;
    }
    SSquadRequest* psMsg = STATION_MSG(SSquadRequest);
    memset(psMsg, 0, sizeof(*psMsg));
    psMsg->m_dwRequest = ++m_dwLastRequest;
    psMsg->m_cCommand = SQUAD_INVITE;
    strcpy(psMsg->m_acHandle, pcHandle);
    strcpy(psMsg->m_acSquad, pcSquad);
    SendRetry(m_pcPeerAddr, sizeof(SSquadRequest), PACKET_SQUAD_REQUEST, 0, true);
}

// FUNCTION: AOA_2_8_0 0x48a2e0
void CAOAComm::SendUnInviteToSquad(const char* pcHandle, const char* pcSquad)
{
    if (m_pcPeerAddr == NULL)
    {
        g_cLog.Printf("WARNING CAOAComm::SendUnInviteToSquad station packet is null");
        return;
    }
    SSquadRequest* psMsg = STATION_MSG(SSquadRequest);
    memset(psMsg, 0, sizeof(*psMsg));
    psMsg->m_dwRequest = ++m_dwLastRequest;
    psMsg->m_cCommand = SQUAD_UNINVITE;
    strcpy(psMsg->m_acHandle, pcHandle);
    strcpy(psMsg->m_acSquad, pcSquad);
    SendRetry(m_pcPeerAddr, sizeof(SSquadRequest), PACKET_SQUAD_REQUEST, 0, true);
}

// FUNCTION: AOA_2_8_0 0x48a3a0
void CAOAComm::SendAcceptInvitation(const char* pcHandle, const char* pcSquad)
{
    if (m_pcPeerAddr == NULL)
    {
        g_cLog.Printf("WARNING CAOAComm::SendAcceptInvitation station packet is null");
        return;
    }
    SSquadRequest* psMsg = STATION_MSG(SSquadRequest);
    memset(psMsg, 0, sizeof(*psMsg));
    psMsg->m_dwRequest = ++m_dwLastRequest;
    psMsg->m_cCommand = SQUAD_ACCEPT;
    strcpy(psMsg->m_acHandle, pcHandle);
    strcpy(psMsg->m_acSquad, pcSquad);
    SendRetry(m_pcPeerAddr, sizeof(SSquadRequest), PACKET_SQUAD_REQUEST, 0, true);
}

// FUNCTION: AOA_2_8_0 0x48a460
void CAOAComm::SendAcceptSolicitation(const char* pcHandle, const char* pcSquad)
{
    if (m_pcPeerAddr == NULL)
    {
        g_cLog.Printf("WARNING CAOAComm::SendAcceptInvitation station packet is null");
        return;
    }
    SSquadRequest* psMsg = STATION_MSG(SSquadRequest);
    memset(psMsg, 0, sizeof(*psMsg));
    psMsg->m_dwRequest = ++m_dwLastRequest;
    psMsg->m_cCommand = SQUAD_ACCEPT_SOLICIT;
    strcpy(psMsg->m_acHandle, pcHandle);
    strcpy(psMsg->m_acSquad, pcSquad);
    SendRetry(m_pcPeerAddr, sizeof(SSquadRequest), PACKET_SQUAD_REQUEST, 0, true);
}

// FUNCTION: AOA_2_8_0 0x48a520
void CAOAComm::SetSquadLeader(const char* pcHandle, const char* pcSquad)
{
    if (m_pcPeerAddr == NULL)
    {
        g_cLog.Printf("WARNING CAOAComm::SetSquadLeader station packet is null");
        return;
    }
    SSquadRequest* psMsg = STATION_MSG(SSquadRequest);
    memset(psMsg, 0, sizeof(*psMsg));
    psMsg->m_dwRequest = ++m_dwLastRequest;
    psMsg->m_cCommand = SQUAD_SET_LEADER;
    strcpy(psMsg->m_acHandle, pcHandle);
    strcpy(psMsg->m_acSquad, pcSquad);
    SendRetry(m_pcPeerAddr, sizeof(SSquadRequest), PACKET_SQUAD_REQUEST, 0, true);
}

// FUNCTION: AOA_2_8_0 0x48a5e0
void CAOAComm::SendCreateSquad(SSquadRequest* psNote)
{
    if (m_pcPeerAddr == NULL)
    {
        g_cLog.Printf("WARNING CAOAComm::SetSquadLeader station packet is null");
        return;
    }
    SSquadRequest* psMsg = STATION_MSG(SSquadRequest);
    *psMsg = *psNote;
    psMsg->m_dwRequest = ++m_dwLastRequest;
    psMsg->m_cCommand = SQUAD_CREATE;
    SendRetry(m_pcPeerAddr, sizeof(SSquadRequest), PACKET_SQUAD_REQUEST, 0, true);
}

// FUNCTION: AOA_2_8_0 0x48a650
void CAOAComm::SendPurgeSquad(const char* pcSquad)
{
    if (m_pcPeerAddr == NULL)
    {
        g_cLog.Printf("WARNING CAOAComm::SendPurgeSquad station packet is null");
        return;
    }
    SSquadRequest* psMsg = STATION_MSG(SSquadRequest);
    memset(psMsg, 0, sizeof(*psMsg));
    psMsg->m_dwRequest = ++m_dwLastRequest;
    psMsg->m_cCommand = SQUAD_PURGE;
    strcpy(psMsg->m_acHandle, pcSquad);
    SendRetry(m_pcPeerAddr, sizeof(SSquadRequest), PACKET_SQUAD_REQUEST, 0, true);
}

// FUNCTION: AOA_2_8_0 0x48a6f0
void CAOAComm::SendRetireSquad(const char* pcSquad)
{
    if (m_pcPeerAddr == NULL)
    {
        g_cLog.Printf("WARNING CAOAComm::SendRetireSquad station packet is null");
        return;
    }
    SSquadRequest* psMsg = STATION_MSG(SSquadRequest);
    memset(psMsg, 0, sizeof(*psMsg));
    psMsg->m_dwRequest = ++m_dwLastRequest;
    psMsg->m_cCommand = SQUAD_RETIRE;
    strcpy(psMsg->m_acHandle, pcSquad);
    SendRetry(m_pcPeerAddr, sizeof(SSquadRequest), PACKET_SQUAD_REQUEST, 0, true);
}

// FUNCTION: AOA_2_8_0 0x48a790
void CAOAComm::SendLeaveSquad(const char* pcHandle, const char* pcSquad)
{
    if (m_pcPeerAddr == NULL)
    {
        g_cLog.Printf("WARNING CAOAComm::SendLeaveSquad station packet is null");
        return;
    }
    SSquadRequest* psMsg = STATION_MSG(SSquadRequest);
    memset(psMsg, 0, sizeof(*psMsg));
    psMsg->m_dwRequest = ++m_dwLastRequest;
    psMsg->m_cCommand = SQUAD_LEAVE;
    strcpy(psMsg->m_acHandle, pcHandle);
    strcpy(psMsg->m_acSquad, pcSquad);
    SendRetry(m_pcPeerAddr, sizeof(SSquadRequest), PACKET_SQUAD_REQUEST, 0, true);
}

// FUNCTION: AOA_2_8_0 0x48a850
void CAOAComm::SendRemovePlayerFromSquad(const char* pcHandle, const char* pcSquad)
{
    if (m_pcPeerAddr == NULL)
    {
        g_cLog.Printf("WARNING CAOAComm::SendRemovePlayerFromSquad station packet is null");
        return;
    }
    SSquadRequest* psMsg = STATION_MSG(SSquadRequest);
    memset(psMsg, 0, sizeof(*psMsg));
    psMsg->m_dwRequest = ++m_dwLastRequest;
    psMsg->m_cCommand = SQUAD_REMOVE_PLAYER;
    strcpy(psMsg->m_acHandle, pcHandle);
    strcpy(psMsg->m_acSquad, pcSquad);
    SendRetry(m_pcPeerAddr, sizeof(SSquadRequest), PACKET_SQUAD_REQUEST, 0, true);
}

// FUNCTION: AOA_2_8_0 0x48a910
void CAOAComm::SendSolicitInvitation(const char* pcHandle, const char* pcSquad)
{
    if (m_pcPeerAddr == NULL)
    {
        g_cLog.Printf("WARNING CAOAComm::SendSolicitInvitation station packet is null");
        return;
    }
    SSquadRequest* psMsg = STATION_MSG(SSquadRequest);
    memset(psMsg, 0, sizeof(*psMsg));
    psMsg->m_dwRequest = ++m_dwLastRequest;
    psMsg->m_cCommand = SQUAD_SOLICIT;
    strcpy(psMsg->m_acHandle, pcHandle);
    strcpy(psMsg->m_acSquad, pcSquad);
    SendRetry(m_pcPeerAddr, sizeof(SSquadRequest), PACKET_SQUAD_REQUEST, 0, true);
}

// FUNCTION: AOA_2_8_0 0x48a9d0
void CAOAComm::SendUnSolicitInvitation(const char* pcHandle, const char* pcSquad)
{
    if (m_pcPeerAddr == NULL)
    {
        g_cLog.Printf("WARNING CAOAComm::SendUnSolicitInvitation station packet is null");
        return;
    }
    SSquadRequest* psMsg = STATION_MSG(SSquadRequest);
    memset(psMsg, 0, sizeof(*psMsg));
    psMsg->m_dwRequest = ++m_dwLastRequest;
    psMsg->m_cCommand = SQUAD_UNSOLICIT;
    strcpy(psMsg->m_acHandle, pcHandle);
    strcpy(psMsg->m_acSquad, pcSquad);
    SendRetry(m_pcPeerAddr, sizeof(SSquadRequest), PACKET_SQUAD_REQUEST, 0, true);
}

// FUNCTION: AOA_2_8_0 0x48aa90
void CAOAComm::SendDenySolicitation(const char* pcHandle, const char* pcSquad)
{
    if (m_pcPeerAddr == NULL)
    {
        g_cLog.Printf("WARNING CAOAComm::SendDenySolicitation station packet is null");
        return;
    }
    SSquadRequest* psMsg = STATION_MSG(SSquadRequest);
    memset(psMsg, 0, sizeof(*psMsg));
    psMsg->m_dwRequest = ++m_dwLastRequest;
    psMsg->m_cCommand = SQUAD_DENY_SOLICIT;
    strcpy(psMsg->m_acHandle, pcHandle);
    strcpy(psMsg->m_acSquad, pcSquad);
    SendRetry(m_pcPeerAddr, sizeof(SSquadRequest), PACKET_SQUAD_REQUEST, 0, true);
}

// FUNCTION: AOA_2_8_0 0x48ab50
void CAOAComm::SendDenyAllSolicitations(const char* pcName)
{
    if (m_pcPeerAddr == NULL)
    {
        g_cLog.Printf("WARNING CAOAComm::SendRemovePlayerFromSquad station packet is null");
        return;
    }
    SSquadRequest* psMsg = STATION_MSG(SSquadRequest);
    memset(psMsg, 0, sizeof(*psMsg));
    psMsg->m_dwRequest = ++m_dwLastRequest;
    psMsg->m_cCommand = SQUAD_DENY_ALL_SOLICITS;
    strcpy(psMsg->m_acHandle, pcName);
    SendRetry(m_pcPeerAddr, sizeof(SSquadRequest), PACKET_SQUAD_REQUEST, 0, true);
}

// FUNCTION: AOA_2_8_0 0x48abf0
void CAOAComm::SendUndenyAllSolicitations(const char* pcName)
{
    if (m_pcPeerAddr == NULL)
    {
        g_cLog.Printf("WARNING CAOAComm::SendRemovePlayerFromSquad station packet is null");
        return;
    }
    SSquadRequest* psMsg = STATION_MSG(SSquadRequest);
    memset(psMsg, 0, sizeof(*psMsg));
    psMsg->m_dwRequest = ++m_dwLastRequest;
    psMsg->m_cCommand = SQUAD_UNDENY_ALL_SOLICITS;
    strcpy(psMsg->m_acHandle, pcName);
    SendRetry(m_pcPeerAddr, sizeof(SSquadRequest), PACKET_SQUAD_REQUEST, 0, true);
}

// FUNCTION: AOA_2_8_0 0x48ac90
void CAOAComm::SendRequestSquadList(const char* pcName)
{
    if (m_pcPeerAddr == NULL)
    {
        g_cLog.Printf("WARNING CAOAComm::SendRequestSquadList station packet is null");
        return;
    }
    SSquadRequest* psMsg = STATION_MSG(SSquadRequest);
    memset(psMsg, 0, sizeof(*psMsg));
    psMsg->m_dwRequest = ++m_dwLastRequest;
    psMsg->m_cCommand = SQUAD_LIST;
    strcpy(psMsg->m_acHandle, pcName);
    SendRetry(m_pcPeerAddr, sizeof(SSquadRequest), PACKET_SQUAD_REQUEST, 0, true);
}

// FUNCTION: AOA_2_8_0 0x48ad30
void CAOAComm::SendRequestSearchOfPlayerName(const char* pcName)
{
    if (m_pcPeerAddr == NULL)
    {
        g_cLog.Printf("WARNING CAOAComm::SendRequestSearchOfPlayerName station packet is null");
        return;
    }
    SSquadRequest* psMsg = STATION_MSG(SSquadRequest);
    memset(psMsg, 0, sizeof(*psMsg));
    psMsg->m_dwRequest = ++m_dwLastRequest;
    psMsg->m_cCommand = SQUAD_SEARCH_PLAYER;
    strcpy(psMsg->m_acHandle, pcName);
    SendRetry(m_pcPeerAddr, sizeof(SSquadRequest), PACKET_SQUAD_REQUEST, 0, true);
}

// FUNCTION: AOA_2_8_0 0x48add0
void CAOAComm::SendChangeMySquad(const char* pcHandle, const char* pcSquad)
{
    if (m_pcPeerAddr == NULL)
    {
        g_cLog.Printf("WARNING CAOAComm::SendChangeMySquad station packet is null");
        return;
    }
    SSquadRequest* psMsg = STATION_MSG(SSquadRequest);
    memset(psMsg, 0, sizeof(*psMsg));
    psMsg->m_dwRequest = ++m_dwLastRequest;
    psMsg->m_cCommand = SQUAD_CHANGE_MINE;
    strcpy(psMsg->m_acHandle, pcHandle);
    strcpy(psMsg->m_acSquad, pcSquad);
    SendRetry(m_pcPeerAddr, sizeof(SSquadRequest), PACKET_SQUAD_REQUEST, 0, true);
}

// FUNCTION: AOA_2_8_0 0x48ae90
void CAOAComm::SendRequestSearchOfSquadName(const char* pcName)
{
    if (m_pcPeerAddr == NULL)
    {
        g_cLog.Printf("WARNING CAOAComm::SendRequestSearchOfSquadName station packet is null");
        return;
    }
    SSquadRequest* psMsg = STATION_MSG(SSquadRequest);
    memset(psMsg, 0, sizeof(*psMsg));
    psMsg->m_dwRequest = ++m_dwLastRequest;
    psMsg->m_cCommand = SQUAD_SEARCH_SQUAD;
    strcpy(psMsg->m_acHandle, pcName);
    SendRetry(m_pcPeerAddr, sizeof(SSquadRequest), PACKET_SQUAD_REQUEST, 0, true);
}

// FUNCTION: AOA_2_8_0 0x48af30
void CAOAComm::SendRemoveRequest(DWORD dwId)
{
    if (m_pcPeerAddr == NULL)
    {
        g_cLog.Printf("WARNING CAOAComm::SendRequestSquadList station packet is null");
        return;
    }
    DWORD* pdwMsg = STATION_MSG(DWORD);
    memset(pdwMsg, 0, sizeof(*pdwMsg));
    *pdwMsg = dwId;
    SendRetry(m_pcPeerAddr, sizeof(DWORD), PACKET_REMOVE_REQUEST, 0, true);
}

// FUNCTION: AOA_2_8_0 0x48af90
void CAOAComm::SendRequestSquadListByPlayer()
{
    if (m_pcPeerAddr == NULL)
    {
        g_cLog.Printf("WARNING CAOAComm::SendRequestSquadListByPlayer station packet is null");
        return;
    }
    SSquadRequest* psMsg = STATION_MSG(SSquadRequest);
    memset(psMsg, 0, sizeof(*psMsg));
    psMsg->m_dwRequest = ++m_dwLastRequest;
    psMsg->m_cCommand = SQUAD_LIST_BY_PLAYER;
    SendRetry(m_pcPeerAddr, sizeof(SSquadRequest), PACKET_SQUAD_REQUEST, 0, true);
}

// FUNCTION: AOA_2_8_0 0x48b000
void CAOAComm::SendProposeSquadTreaty(const char* pcSquad, char* pcOther, int iAction)
{
    if (m_pcPeerAddr == NULL)
    {
        g_cLog.Printf("WARNING CAOAComm::SendProposeSquadTreaty station packet is null");
        return;
    }
    SSquadRequest* psMsg = STATION_MSG(SSquadRequest);
    memset(psMsg, 0, sizeof(*psMsg));
    psMsg->m_dwRequest = ++m_dwLastRequest;
    psMsg->m_cCommand = SQUAD_TREATY_PROPOSE;
    strcpy(psMsg->m_acHandle, pcSquad);
    strcpy(psMsg->m_acSquad, pcOther);
    psMsg->m_iKind = iAction;
    SendRetry(m_pcPeerAddr, sizeof(SSquadRequest), PACKET_SQUAD_REQUEST, 0, true);
}

// FUNCTION: AOA_2_8_0 0x48b0d0
void CAOAComm::SendAcceptSquadTreaty(const char* pcSquad, char* pcOther, int iType)
{
    if (m_pcPeerAddr == NULL)
    {
        g_cLog.Printf("WARNING CAOAComm::SendProposeSquadTreaty station packet is null");
        return;
    }
    SSquadRequest* psMsg = STATION_MSG(SSquadRequest);
    memset(psMsg, 0, sizeof(*psMsg));
    psMsg->m_dwRequest = ++m_dwLastRequest;
    psMsg->m_cCommand = SQUAD_TREATY_ACCEPT;
    strcpy(psMsg->m_acHandle, pcSquad);
    strcpy(psMsg->m_acSquad, pcOther);
    psMsg->m_iKind = iType;
    SendRetry(m_pcPeerAddr, sizeof(SSquadRequest), PACKET_SQUAD_REQUEST, 0, true);
}

// FUNCTION: AOA_2_8_0 0x48b1a0
void CAOAComm::SendCancelSquadTreaty(const char* pcSquad, char* pcOther, int iType)
{
    if (m_pcPeerAddr == NULL)
    {
        g_cLog.Printf("WARNING CAOAComm::SendProposeSquadTreaty station packet is null");
        return;
    }
    SSquadRequest* psMsg = STATION_MSG(SSquadRequest);
    memset(psMsg, 0, sizeof(*psMsg));
    psMsg->m_dwRequest = ++m_dwLastRequest;
    psMsg->m_cCommand = SQUAD_TREATY_CANCEL;
    strcpy(psMsg->m_acHandle, pcSquad);
    strcpy(psMsg->m_acSquad, pcOther);
    psMsg->m_iKind = iType;
    SendRetry(m_pcPeerAddr, sizeof(SSquadRequest), PACKET_SQUAD_REQUEST, 0, true);
}

// FUNCTION: AOA_2_8_0 0x48b270
void CAOAComm::SendMakeDeputy(char* pcHandle, const char* pcSquad, int iRank)
{
    if (m_pcPeerAddr == NULL)
    {
        g_cLog.Printf("WARNING CAOAComm::SendMakeDeputy station packet is null");
        return;
    }
    SSquadRequest* psMsg = STATION_MSG(SSquadRequest);
    memset(psMsg, 0, sizeof(*psMsg));
    psMsg->m_dwRequest = ++m_dwLastRequest;
    psMsg->m_cCommand = SQUAD_SET_RANK;
    strcpy(psMsg->m_acHandle, pcHandle);
    strcpy(psMsg->m_acSquad, pcSquad);
    psMsg->m_iKind = iRank;
    SendRetry(m_pcPeerAddr, sizeof(SSquadRequest), PACKET_SQUAD_REQUEST, 0, true);
}

// FUNCTION: AOA_2_8_0 0x48b340
void CAOAComm::SendDenyInvite(const char* pcHandle, const char* pcSquad)
{
    if (m_pcPeerAddr == NULL)
    {
        g_cLog.Printf("WARNING CAOAComm::SendDenyAllInvites station packet is null");
        return;
    }
    SSquadRequest* psMsg = STATION_MSG(SSquadRequest);
    memset(psMsg, 0, sizeof(*psMsg));
    psMsg->m_dwRequest = ++m_dwLastRequest;
    psMsg->m_cCommand = SQUAD_DENY_INVITE;
    strcpy(psMsg->m_acHandle, pcHandle);
    strcpy(psMsg->m_acSquad, pcSquad);
    SendRetry(m_pcPeerAddr, sizeof(SSquadRequest), PACKET_SQUAD_REQUEST, 0, true);
}

// FUNCTION: AOA_2_8_0 0x48b400
void CAOAComm::SendDenyAllInvites(const char* pcName)
{
    if (m_pcPeerAddr == NULL)
    {
        g_cLog.Printf("WARNING CAOAComm::SendDenyAllInvites station packet is null");
        return;
    }
    SSquadRequest* psMsg = STATION_MSG(SSquadRequest);
    memset(psMsg, 0, sizeof(*psMsg));
    psMsg->m_dwRequest = ++m_dwLastRequest;
    psMsg->m_cCommand = SQUAD_DENY_ALL_INVITES;
    strcpy(psMsg->m_acHandle, pcName);
    SendRetry(m_pcPeerAddr, sizeof(SSquadRequest), PACKET_SQUAD_REQUEST, 0, true);
}

// FUNCTION: AOA_2_8_0 0x48b4a0
void CAOAComm::SendUndenyAllInvites(const char* pcName)
{
    if (m_pcPeerAddr == NULL)
    {
        g_cLog.Printf("WARNING CAOAComm::SendDenyAllInvites station packet is null");
        return;
    }
    SSquadRequest* psMsg = STATION_MSG(SSquadRequest);
    memset(psMsg, 0, sizeof(*psMsg));
    psMsg->m_dwRequest = ++m_dwLastRequest;
    psMsg->m_cCommand = SQUAD_UNDENY_ALL_INVITES;
    strcpy(psMsg->m_acHandle, pcName);
    SendRetry(m_pcPeerAddr, sizeof(SSquadRequest), PACKET_SQUAD_REQUEST, 0, true);
}

// FUNCTION: AOA_2_8_0 0x48b540
void CAOAComm::SendChatLine(SChatLineMsg* psMsg, BYTE ucSelf)
{
    if (!g_pcWorld->m_acSelf[ucSelf].IsChatEnabled())
        return;
    *PEER_MSG(SChatLineMsg, &g_pcWorld->m_acSelf[ucSelf]) = *psMsg;
    SetNextEvent(EVENT_RETRY_MESSAGES);
    SendRetry(&g_pcWorld->m_acSelf[ucSelf].m_pNet->m_cServer, sizeof(SChatLineMsg), PACKET_CHAT_LINE, ucSelf, false);
}

// FUNCTION: AOA_2_8_0 0x48b5f0
void CAOAComm::SetNextEvent(BYTE byEvent)
{
    long lPeriod = m_alEventPeriod[byEvent];
    if (lPeriod == -1)
        m_adwNextEvent[byEvent] = (DWORD)-1;
    else
        m_adwNextEvent[byEvent] = g_pcTime->GetNow() + m_alEventPeriod[byEvent];
}

// FUNCTION: AOA_2_8_0 0x48b630
void CAOAComm::ClearEvent(BYTE byEvent)
{
    m_adwNextEvent[byEvent] = (DWORD)-1;
}

// FUNCTION: AOA_2_8_0 0x48b650
void CAOAComm::SystemMessage(const char* szMsg, BYTE ubTo)
{
    if (ubTo > g_pcWorld->m_ucMaxPlayers)
    {
        g_cLog.Printf("WARNING CAOAComm::SystemMessage ubTo[%d]", ubTo);
        return;
    }
    if (szMsg == NULL)
    {
        g_cLog.Printf("WARNING CAOAComm::SystemMessage szMsg null");
        return;
    }
    SChatLineMsg sMsg;
    if (strlen(szMsg) < sizeof(sMsg.m_acText))
        strcpy(sMsg.m_acText, szMsg);
    else
    {
        g_cLog.Printf("WARNING CAOAComm::SystemMessage message [%s] truncated", szMsg);
        memcpy(sMsg.m_acText, szMsg, sizeof(sMsg.m_acText));
        sMsg.m_acText[sizeof(sMsg.m_acText) - 1] = '\0';
    }
    sMsg.m_wFlags = 2;
    sMsg.m_ucFrom = 0;
    SendChatLine(&sMsg, ubTo);
}

// FUNCTION: AOA_2_8_0 0x48b800
void CAOAComm::AttentionMessage(const char* szMsg, BYTE ubTo)
{
    if (szMsg == NULL)
    {
        g_cLog.Printf("WARNING CAOAComm::AttentionMessage szMsg null");
        return;
    }
    SChatLineMsg sMsg;
    if (strlen(szMsg) < sizeof(sMsg.m_acText))
        strcpy(sMsg.m_acText, szMsg);
    else
    {
        g_cLog.Printf("WARNING CAOAComm::AttentionMessage message [%s] truncated", szMsg);
        memcpy(sMsg.m_acText, szMsg, sizeof(sMsg.m_acText));
        sMsg.m_acText[sizeof(sMsg.m_acText) - 1] = '\0';
    }
    sMsg.m_wFlags = 3;
    sMsg.m_ucFrom = 0;
    SendChatLine(&sMsg, ubTo);
}

// FUNCTION: AOA_2_8_0 0x48b980
void CAOAComm::SendRemoveObject(BYTE ucSelf, unsigned short usShip)
{
    CPlayer* pcSelf = &g_pcWorld->m_acSelf[ucSelf];
    if (!pcSelf->IsChatEnabled())
    {
        g_cLog.Printf("WARNING ::SendRemoveObject %s not connected", pcSelf->m_szName);
        return;
    }
    if (pcSelf->m_pNet == NULL)
    {
        g_cLog.Printf("WARNING CAOAComm::SendRemoveObject nul peer %s", pcSelf->m_szName);
        return;
    }
    *PEER_MSG(unsigned short, &g_pcWorld->m_acSelf[ucSelf]) = usShip;
    SendRetry(&g_pcWorld->m_acSelf[ucSelf].m_pNet->m_cServer, sizeof(unsigned short), PACKET_REMOVE_OBJECT, ucSelf, false);
}

// FUNCTION: AOA_2_8_0 0x48ba50
void CAOAComm::SendPacketBeginSerialLoad()
{
    if (m_pcPeerAddr == NULL)
    {
        g_cLog.Printf("WARNING CAOAComm::SendPacketBeginSerialLoad station null");
        return;
    }
    g_cLog.Printf("CAOAComm::SendPacketBeginSerialLoad");
    SendRetry(m_pcPeerAddr, 4, PACKET_BEGIN_SERIAL_LOAD, 0, true);
}

// FUNCTION: AOA_2_8_0 0x48bab0
void CAOAComm::SendFireMissile(SObjectMissile* psMissile, BYTE ucSelf)
{
    CPlayer* pcSelf = &g_pcWorld->m_acSelf[ucSelf];
    if (pcSelf == NULL)
    {
        g_cLog.Printf("WARNING ::SendFireMissile Null back from world [%d]", ucSelf);
        return;
    }
    *PEER_MSG(SObjectMissile, pcSelf) = *psMissile;
    SendRetry(&pcSelf->m_pNet->m_cServer, sizeof(SObjectMissile), PACKET_FIRE_MISSILE, ucSelf, false);
}

// FUNCTION: AOA_2_8_0 0x48bb40
void CAOAComm::SendTurretStatus(BYTE ucSelf, DWORD* pdwTurrets, DWORD dwDormant, CTeam* pcTeam)
{
    CPlayer* pcSelf = &g_pcWorld->m_acSelf[ucSelf];
    if (!pcSelf->IsChatEnabled())
        return;
    CSockAddr* pcPacket = &pcSelf->m_pNet->m_cServer;
    STurretGroupStatus* psMsg = (STurretGroupStatus*)pcPacket->m_abData;
    memset(psMsg, 0, sizeof(*psMsg));
    psMsg->m_dwDormant = dwDormant;
    for (int i = 0; i < 50; i++)
        psMsg->m_adwObjects[i] = pdwTurrets[i];
    if (pcTeam != NULL)
        strcpy(psMsg->m_szTeam, pcTeam->m_szName);
    else
        strcpy(psMsg->m_szTeam, "---");
    SendRetry(pcPacket, sizeof(STurretGroupStatus), PACKET_TURRET_STATUS, ucSelf, false);
}

// FUNCTION: AOA_2_8_0 0x48bc10
void CAOAComm::AskWingmanTarget(BYTE ucSelf, DWORD dwTarget, char cStep)
{
    CPlayer* pcSelf = &g_pcWorld->m_acSelf[ucSelf];
    if (pcSelf != NULL && pcSelf->IsChatEnabled())
    {
        CSockAddr* pcPacket = &pcSelf->m_pNet->m_cServer;
        SWingmanTarget* psMsg = (SWingmanTarget*)pcPacket->m_abData;
        psMsg->m_dwTarget = dwTarget;
        psMsg->m_cStep = cStep;
        SendRetry(pcPacket, sizeof(SWingmanTarget), PACKET_WINGMAN_TARGET, ucSelf, false);
    }
}

// FUNCTION: AOA_2_8_0 0x48bc80
void CAOAComm::SendShipKilled(BYTE ucSelf, CGameShip* pcShip)
{
    CPlayer* pcSelf = &g_pcWorld->m_acSelf[ucSelf];
    if (pcSelf != NULL && pcSelf->IsChatEnabled())
    {
        CSockAddr* pcPacket = &pcSelf->m_pNet->m_cServer;
        DWORD* pdwMsg = (DWORD*)pcPacket->m_abData;
        *pdwMsg = pcShip->m_dwNetId;
        SendRetry(pcPacket, sizeof(DWORD), PACKET_SHIP_KILLED, ucSelf, false);
    }
}

// FUNCTION: AOA_2_8_0 0x48bcf0
void CAOAComm::SendSpecMode(BYTE bySelf, BYTE bOn, DWORD dwTargetId, CGameShip* pcWhoIsSpeccing)
{
    CPlayer* pcSelf = &g_pcWorld->m_acSelf[bySelf];
    if (pcSelf->m_pNet == NULL)
    {
        g_cLog.Printf("WARNING ::SendSpecMode [%d] NULL Peer", bySelf);
        return;
    }
    if (!pcSelf->IsChatEnabled())
    {
        g_cLog.Printf("WARNING ::SendSpecMode [%d] Not Conected", bySelf);
        return;
    }
    if (pcWhoIsSpeccing == NULL)
    {
        g_cLog.Printf("WARNING ::SendSpecMode pcWhoIsSpeccing NULL");
        return;
    }
    CSockAddr* pcPacket = &pcSelf->m_pNet->m_cServer;
    SSpecMode* psMsg = (SSpecMode*)pcPacket->m_abData;
    psMsg->m_dwTargetId = dwTargetId;
    psMsg->m_dwSelfId = pcWhoIsSpeccing->m_dwNetId;
    psMsg->m_bOn = bOn;
    SendRetry(pcPacket, sizeof(SSpecMode), PACKET_SPEC_MODE, bySelf, false);
}

// FUNCTION: AOA_2_8_0 0x48bdd0
void CAOAComm::SendRemotePassword(BYTE ucSelf, const char* pcName, DWORD dwA, DWORD dwB)
{
    if (!g_pcWorld->m_acSelf[ucSelf].IsChatEnabled())
        return;
    CSockAddr* pcPacket = &g_pcWorld->m_acSelf[ucSelf].m_pNet->m_cServer;
    SRemotePassword* psMsg = (SRemotePassword*)pcPacket->m_abData;
    strcpy(psMsg->m_acName, pcName);
    psMsg->m_acName[0x40] = '\0';
    psMsg->m_dwA = dwA;
    psMsg->m_dwB = dwB;
    SendRetry(pcPacket, sizeof(SRemotePassword), PACKET_REMOTE_PASSWORD, ucSelf, false);
}

// FUNCTION: AOA_2_8_0 0x48be80
void CAOAComm::SendRemoteLogout(BYTE ucSelf, DWORD dwArg)
{
    if (!g_pcWorld->m_acSelf[ucSelf].IsChatEnabled())
        return;
    CSockAddr* pcPacket = &g_pcWorld->m_acSelf[ucSelf].m_pNet->m_cServer;
    *(DWORD*)pcPacket->m_abData = dwArg;
    SendRetry(pcPacket, sizeof(DWORD), PACKET_REMOTE_LOGOUT, ucSelf, false);
}

// FUNCTION: AOA_2_8_0 0x48bef0
void CAOAComm::SendGetMOTDList()
{
    if (m_pcPeerAddr == NULL)
    {
        g_cLog.Printf("CAOAComm::SendGetMOTDList station packet NULL");
        return;
    }
    *STATION_MSG(DWORD) = 0;
    SendRetry(m_pcPeerAddr, sizeof(DWORD), PACKET_GET_MOTD_LIST, 0, true);
}

// FUNCTION: AOA_2_8_0 0x48bf40
void CAOAComm::SendDeleteMOTD(DWORD dwIndex)
{
    if (m_pcPeerAddr == NULL)
    {
        g_cLog.Printf("CAOAComm::SendGetMOTDList station packet NULL");
        return;
    }
    *STATION_MSG(DWORD) = dwIndex;
    SendRetry(m_pcPeerAddr, sizeof(DWORD), PACKET_DELETE_MOTD, 0, true);
}

// FUNCTION: AOA_2_8_0 0x48bf90
void CAOAComm::SendAddMOTD(const char* pcText)
{
    if (m_pcPeerAddr == NULL)
    {
        g_cLog.Printf("CAOAComm::SendGetMOTDList station packet NULL");
        return;
    }
    if (strlen(pcText) > 0x1ef)
    {
        g_cLog.Printf("CAOAComm::SendAddMOTD Msg [%s] is too long", pcText);
        return;
    }
    char* pcMsg = STATION_MSG(char);
    memset(pcMsg, 0, 0x1f1);
    strcpy(pcMsg, pcText);
    SendRetry(m_pcPeerAddr, 0x1f1, PACKET_ADD_MOTD, 0, true);
}

// FUNCTION: AOA_2_8_0 0x48c040
void CAOAComm::SendRenumberMOTD()
{
    if (m_pcPeerAddr == NULL)
    {
        g_cLog.Printf("CAOAComm::SendGetMOTDList station packet NULL");
        return;
    }
    *STATION_MSG(BYTE) = 0;
    SendRetry(m_pcPeerAddr, 1, PACKET_CLEAR_MOTD, 0, true);
}

// FUNCTION: AOA_2_8_0 0x48c090
void CAOAComm::SendDirectMessage(BYTE ucSelf, DWORD dwFromId, DWORD dwUnk04, CStr* pcText)
{
    if (g_pcWorld->m_acSelf[ucSelf].m_pNet == NULL)
    {
        g_cLog.Printf("WARNING ::SendDirectMessage [%d] null peer", ucSelf);
        return;
    }
    CSockAddr* pcPacket = &g_pcWorld->m_acSelf[ucSelf].m_pNet->m_cServer;
    SDirectMessage* psMsg = (SDirectMessage*)pcPacket->m_abData;
    psMsg->m_dwFrom = dwFromId;
    psMsg->m_dwUnk04 = dwUnk04;
    strcpy(psMsg->m_acText, pcText->Str());
    psMsg->m_acText[0x100] = '\0';
    SendRetry(pcPacket, sizeof(SDirectMessage), PACKET_DIRECT_MESSAGE, ucSelf, false);
}

// FUNCTION: AOA_2_8_0 0x48c150
void CAOAComm::SendSetMentorMode(BYTE ucSelf, DWORD dwNetId, BYTE bOn)
{
    if (g_pcWorld->m_acSelf[ucSelf].m_pNet == NULL)
    {
        g_cLog.Printf("WARNING CAOAComm::SendSetMentorMode [%d]", ucSelf);
        return;
    }
    CSockAddr* pcPacket = &g_pcWorld->m_acSelf[ucSelf].m_pNet->m_cServer;
    SMentorMode* psMsg = (SMentorMode*)pcPacket->m_abData;
    psMsg->m_dwNetId = dwNetId;
    psMsg->m_bOn = bOn;
    SendRetry(pcPacket, sizeof(SMentorMode), PACKET_MENTOR_MODE, ucSelf, false);
}

// FUNCTION: AOA_2_8_0 0x48c1d0
void CAOAComm::SendSpawnMentorAI(BYTE ucSelf, const char* pcName, const char* pcType, float fX, float fY, float fZ)
{
    if (g_pcWorld->m_acSelf[ucSelf].m_pNet == NULL)
    {
        g_cLog.Printf("WARNING CAOAComm::SendSpawnMentorAI [%d]", ucSelf);
        return;
    }
    CSockAddr* pcPacket = &g_pcWorld->m_acSelf[ucSelf].m_pNet->m_cServer;
    SSpawnMentor* psMsg = (SSpawnMentor*)pcPacket->m_abData;
    strcpy(psMsg->m_acName, pcName);
    psMsg->m_acName[0x40] = '\0';
    strcpy(psMsg->m_acType, pcType);
    psMsg->m_acType[0x40] = '\0';
    psMsg->m_fX = fX;
    psMsg->m_fY = fY;
    psMsg->m_fZ = fZ;
    SendRetry(pcPacket, sizeof(SSpawnMentor), PACKET_SPAWN_MENTOR, ucSelf, false);
}

// FUNCTION: AOA_2_8_0 0x48c2c0
void CAOAComm::SendRequestHandleAttach(const char* szHandle, const char* psPassword, BYTE bNew)
{
    if (m_pcPeerAddr == NULL)
    {
        g_cLog.Printf("CAOAComm::SendRequestHandleAttach station packet NULL");
        return;
    }
    if (szHandle == NULL)
    {
        g_cLog.Printf("CAOAComm::SendRequestHandleAttach null szHandle");
        return;
    }
    if (psPassword == NULL)
    {
        g_cLog.Printf("CAOAComm::SendRequestHandleAttach null psPassword");
        return;
    }
    SAttachHandle* psMsg = STATION_MSG(SAttachHandle);
    memset(psMsg, 0, sizeof(*psMsg));
    strcpy(psMsg->m_acHandle, szHandle);
    strcpy(psMsg->m_acPassword, psPassword);
    psMsg->m_bNew = bNew;
    g_cLog.Printf("CAOAComm::SendRequestHandleAttach [%s][%s][%s]", szHandle, psPassword, bNew ? "TRUE" : "FALSE");
    SendRetry(m_pcPeerAddr, sizeof(SAttachHandle), PACKET_ATTACH_HANDLE, 0, true);
}

// FUNCTION: AOA_2_8_0 0x48c3e0
void CAOAComm::SendQuitToStation(CPlayer* pcObj, const char* pcCenter)
{
    if (pcObj != NULL && pcObj->IsPlayer())
    {
        if (pcObj->m_pNet == NULL)
        {
            g_cLog.Printf("WARNING CAOAComm::SendQuitToStation NULL Peer");
            return;
        }
        if (!pcObj->IsChatEnabled())
        {
            g_cLog.Printf("WARNING CAOAComm::SendQuitToStation Not Conected");
            return;
        }
        CSockAddr* pcPacket = &pcObj->m_pNet->m_cServer;
        char* pcMsg = (char*)pcPacket->m_abData;
        memset(pcMsg, 0, 0x21);
        strcpy(pcMsg, pcCenter);
        pcMsg[0x20] = '\0';
        SendRetry(pcPacket, 0x21, PACKET_QUIT_TO_STATION, 0, false);
    }
    else
        g_cLog.Printf("CAOAComm::SendQuitToStation bad pcObj");
}

// FUNCTION: AOA_2_8_0 0x48c4c0
void CAOAComm::CancelAccount(SAccountInfo* pInfo)
{
    if (pInfo != NULL && m_pcPeerAddr != NULL)
    {
        *STATION_MSG(SAccountInfo) = *pInfo;
        SendRetry(m_pcPeerAddr, sizeof(SAccountInfo), PACKET_ACCOUNT_INFO, 0, true);
    }
}

// FUNCTION: AOA_2_8_0 0x48c510
void CAOAComm::RequestObject(BYTE byWho, WORD wId, BYTE ucSelf)
{
    CPlayer* pcSelf = &g_pcWorld->m_acSelf[ucSelf];
    if (pcSelf != NULL && g_pcWorld->m_acSelf[ucSelf].m_pNet != NULL)
    {
        CSockAddr* pcPacket = &g_pcWorld->m_acSelf[ucSelf].m_pNet->m_cServer;
        SRequestObject* psMsg = (SRequestObject*)pcPacket->m_abData;
        psMsg->m_byWho = byWho;
        psMsg->m_wId = wId;
        SendRetry(pcPacket, sizeof(SRequestObject), PACKET_REQUEST_OBJECT, ucSelf, false);
    }
}

// FUNCTION: AOA_2_8_0 0x48c580
void CAOAComm::SendRequestStats(BYTE ucSelf, BYTE byWho)
{
    CPlayer* pcSelf = &g_pcWorld->m_acSelf[ucSelf];
    if (pcSelf->m_pNet == NULL)
    {
        g_cLog.Printf("WARNING ::SendRequestStats [%d] NULL Peer", ucSelf);
        return;
    }
    if (!pcSelf->IsChatEnabled())
    {
        g_cLog.Printf("WARNING ::SendRequestStats [%d] Not Conected", ucSelf);
        return;
    }
    CSockAddr* pcPacket = &pcSelf->m_pNet->m_cServer;
    pcPacket->m_abData[0] = byWho;
    SendToPeer(pcPacket, 1, PACKET_REQUEST_STATS, false);
}

// FUNCTION: AOA_2_8_0 0x48c660
void CAOAComm::SendPlayerInfo(WORD wSelf, WORD wWho, CGamePlayer* pcPlayer)
{
    CPlayer* pcSelf = &g_pcWorld->m_acSelf[wSelf];
    if (!pcSelf->IsChatEnabled())
        return;
    CSockAddr* pcPacket = &pcSelf->m_pNet->m_cServer;
    SPlayerInfo* psMsg = (SPlayerInfo*)pcPacket->m_abData;
    psMsg->m_cPlayer = *pcPlayer;
    psMsg->m_wWho = wWho;
    SendRetry(pcPacket, sizeof(SPlayerInfo), PACKET_PLAYER_INFO, (BYTE)wSelf, false);
}

// FUNCTION: AOA_2_8_0 0x48c6e0
void CAOAComm::SendRequestNotifyDetails(DWORD dwId)
{
    if (m_pcPeerAddr == NULL)
    {
        g_cLog.Printf("CAOAComm::SendRequestNotifyDetails Station Packet NULL");
        return;
    }
    SNotifyDetailsRequest* psMsg = STATION_MSG(SNotifyDetailsRequest);
    memset(psMsg, 0, sizeof(*psMsg));
    psMsg->m_dwId = dwId;
    SendToPeer(m_pcPeerAddr, sizeof(SNotifyDetailsRequest), PACKET_NOTIFY_DETAILS, false);
}

// FUNCTION: AOA_2_8_0 0x48c780
void CAOAComm::SendReportAttemptGameserverConnect(DWORD dwServer, BYTE bOk)
{
    if (m_pcPeerAddr == NULL)
    {
        g_cLog.Printf("WARNING CAOAComm::SendReportAttemptGameserverConnect connecting to gameserver but have not connected to station yet");
        return;
    }
    SGameserverConnect* psMsg = STATION_MSG(SGameserverConnect);
    psMsg->m_bOk = bOk;
    psMsg->m_dwServer = dwServer;
    SendRetry(m_pcPeerAddr, sizeof(SGameserverConnect), PACKET_GAMESERVER_CONNECT, 0, true);
}

// FUNCTION: AOA_2_8_0 0x48c7e0
void CAOAComm::SendRequestCustomConfigByPlayer(DWORD dwSelf, DWORD dwWho)
{
    CPlayer* pcSelf = &g_pcWorld->m_acSelf[dwSelf];
    if (!pcSelf->IsChatEnabled())
    {
        g_cLog.Printf("CAOAComm::SendRequestCustomConfigByPlayer [%ld] not connected", dwSelf);
        return;
    }
    DWORD* pdwMsg = PEER_MSG(DWORD, pcSelf);
    memset(pdwMsg, 0, sizeof(*pdwMsg));
    *pdwMsg = dwWho;
    g_cLog.Printf("CAOAComm::SendRequestCustomConfigByPlayer asking for [%ld]", dwWho);
    SendRetry(&pcSelf->m_pNet->m_cServer, sizeof(DWORD), PACKET_REQUEST_CONFIG_BY_PLAYER, (BYTE)dwSelf, false);
}

// FUNCTION: AOA_2_8_0 0x48c880
void CAOAComm::SendRequestCustomConfig(DWORD dwSelf, DWORD dwConfig, const char* pcShip)
{
    CPlayer* pcSelf = &g_pcWorld->m_acSelf[dwSelf];
    if (!pcSelf->IsChatEnabled())
    {
        g_cLog.Printf("WARNING CAOAComm::SendRequestCustomConfig [%d] not connected", dwSelf);
        return;
    }
    SRequestConfig* psMsg = PEER_MSG(SRequestConfig, pcSelf);
    memset(psMsg, 0, sizeof(*psMsg));
    psMsg->m_dwConfig = dwConfig;
    strcpy(psMsg->m_acShip, pcShip);
    psMsg->m_acShip[0x20] = '\0';
    SendRetry(&pcSelf->m_pNet->m_cServer, sizeof(SRequestConfig), PACKET_REQUEST_CONFIG, (BYTE)dwSelf, false);
}

// FUNCTION: AOA_2_8_0 0x48c950
void CAOAComm::SendStationPing()
{
    if (m_pcPeerAddr != NULL && m_bPingStation)
    {
        SStationPing* psMsg = STATION_MSG(SStationPing);
        memset(psMsg, 0, sizeof(*psMsg));
        psMsg->m_dwId = g_pcWorld->GetSelf()->m_pPlayer->m_dwId;
        strcpy(psMsg->m_acName, g_pcWorld->GetSelf()->m_szName);
        psMsg->m_acName[0x20] = '\0';
        psMsg->m_iMajor = g_iVersionMajor;
        psMsg->m_iMinor = g_iVersionMinor;
        psMsg->m_iBuild = g_iVersionBuild;
        SendToPeer(m_pcPeerAddr, sizeof(SStationPing), PACKET_STATION_PING, false);
    }
}

// FUNCTION: AOA_2_8_0 0x48ca40
void CAOAComm::ReceiveStationChat()
{
    SStationChat* psMsg = (SStationChat*)m_cPeer.m_abData;
    unsigned int i;
    psMsg->m_acText[sizeof(psMsg->m_acText) - 1] = '\0';
    psMsg->m_acUnk164[sizeof(psMsg->m_acUnk164) - 1] = '\0';
    strcpy(m_acChatLine, psMsg->m_acText);
    memset(m_acChatFrom, 0, sizeof(m_acChatFrom));
    memset(m_acChatText, 0, sizeof(m_acChatText));
    for (i = 0; i < strlen(psMsg->m_acText); i++)
    {
        if (psMsg->m_acText[i] == ':')
            break;
        m_acChatFrom[i] = psMsg->m_acText[i];
    }
    i += 2;
    unsigned int uTo = 0;
    while (i < strlen(psMsg->m_acText))
    {
        m_acChatText[uTo] = psMsg->m_acText[i];
        i++;
        uTo++;
    }
    for (i = 0; i < m_cChatListeners.GetCount(); i++)
        m_cChatListeners[i]->OnChatText();
    if (!psMsg->m_bUnk189)
        ReceivePrivateChat();
}

// FUNCTION: AOA_2_8_0 0x48cb40
// ?SendLoadObject@CAOAComm@@QAE_NEPAVCGameShip@@E@Z
bool CAOAComm::SendLoadObject(BYTE ucSelf, CGameShip* pcShip, BYTE bTarget)
{
    if (!g_pcWorld->m_acSelf[ucSelf].IsChatEnabled())
    {
        g_cLog.Printf("CAOAComm::SendLoadObject [%s:%d] target wasn't connected", g_pcWorld->m_acSelf[ucSelf].m_szName, ucSelf);
        return false;
    }
    DWORD* pdwLoads = pcShip->m_pdwLoadTimes;
    if (pdwLoads != NULL)
    {
        if (pdwLoads[ucSelf] + m_lTimeBetweenObjLoads > g_pcTime->m_dwNow)
            return false;
    }
    else
    {
        pcShip->AllocLoadTimes(50);
        pdwLoads = pcShip->m_pdwLoadTimes;
    }
    pdwLoads[ucSelf] = g_pcTime->m_dwNow;
    CSockAddr* pcPacket = &g_pcWorld->m_acSelf[ucSelf].m_pNet->m_cServer;
    SLoadObject* psMsg = (SLoadObject*)pcPacket->m_abData;
    memset(psMsg, 0, sizeof(*psMsg));
    strcpy(psMsg->m_szVesselName, pcShip->m_cVesselName.Str());
    strcpy(psMsg->m_szDataBaseName, pcShip->m_cDatabaseName.Str());
    strcpy(psMsg->m_szName, pcShip->m_szName);
    psMsg->m_dwNetId = pcShip->m_dwNetId;
    psMsg->m_dwTime = pcShip->GetLifeLeft();
    psMsg->m_fX = pcShip->m_sState.m_vPos.x;
    psMsg->m_fY = pcShip->m_sState.m_vPos.y;
    psMsg->m_fZ = pcShip->m_sState.m_vPos.z;
    psMsg->m_bTarget = bTarget;
    if (pcShip->m_pTeam != NULL)
    {
        strcpy(psMsg->m_szTeam, pcShip->m_pTeam->m_szName);
        psMsg->m_dwTeamTag = pcShip->m_pTeam->m_dwTag;
    }
    else
        psMsg->m_dwTeamTag = 0;
    psMsg->m_ucOwnTeamSlot = pcShip->GetOwnTeamSlot();
    psMsg->m_ucOtherTeamSlot = pcShip->GetOtherTeamSlot();
    psMsg->m_iTerrainType = pcShip->m_iTerrainType;
    if (psMsg->m_iTerrainType == TERRAIN_WARPGATE)
    {
        if (pcShip->m_psTerrainExtra == NULL)
            g_cLog.Printf("WARNING CAOAComm::SendLoadObject Warp terrain had no extra info");
        else
        {
            psMsg->m_vGateExit.x = pcShip->m_psTerrainExtra->m_vGateExit.x;
            psMsg->m_vGateExit.y = pcShip->m_psTerrainExtra->m_vGateExit.y;
            psMsg->m_vGateExit.z = pcShip->m_psTerrainExtra->m_vGateExit.z;
        }
    }
    if (pcShip->m_bTerrain)
        psMsg->m_dwTurnAccelX = pcShip->m_sState.m_usTurnAccelX;
    if (pcShip->m_pcOwner != NULL)
        psMsg->m_dwOwnerId = pcShip->m_pcOwner->m_dwNetId;
    else
        psMsg->m_dwOwnerId = 0;
    SendRetry(pcPacket, sizeof(SLoadObject), PACKET_LOAD_OBJECT, ucSelf, false);
    return true;
}

// FUNCTION: AOA_2_8_0 0x48ce00
void CAOAComm::ChangePassword(DWORD dwId, const char* pcOld, const char* pcNew)
{
    if (m_pcPeerAddr != NULL)
    {
        SChangePasswordMsg* psMsg = STATION_MSG(SChangePasswordMsg);
        memset(psMsg, 0, sizeof(*psMsg));
        psMsg->m_dwId = dwId;
        strcpy(psMsg->m_acOld, pcOld);
        strcpy(psMsg->m_acNew, pcNew);
        SendRetry(m_pcPeerAddr, sizeof(SChangePasswordMsg), PACKET_CHANGE_PASSWORD, 0, true);
    }
}

// FUNCTION: AOA_2_8_0 0x48cea0
void CAOAComm::SendTransferFlag(DWORD dwFlag, DWORD dwHolder, BYTE bShow, BYTE bToTeam, float fX, float fY, float fZ)
{
    for (int i = 1; i < g_pcWorld->m_ucMaxPlayers; i++)
    {
        CPlayer* pcSelf = &g_pcWorld->m_acSelf[i];
        if (pcSelf->IsChatEnabled())
        {
            STransferFlag* psMsg = PEER_MSG(STransferFlag, pcSelf);
            memset(psMsg, 0, sizeof(*psMsg));
            psMsg->m_dwFlag = dwFlag;
            psMsg->m_bShow = bShow;
            psMsg->m_bToTeam = bToTeam;
            psMsg->m_fX = fX;
            psMsg->m_dwHolder = dwHolder;
            psMsg->m_fY = fY;
            psMsg->m_fZ = fZ;
            SendRetry(&pcSelf->m_pNet->m_cServer, sizeof(STransferFlag), PACKET_TRANSFER_FLAG, i, false);
        }
    }
}

// FUNCTION: AOA_2_8_0 0x48cfa0
void CAOAComm::SendChatTextToStation(DWORD dwFrom, const char* pcText, BYTE bArg)
{
    if (m_pcPeerAddr == NULL)
    {
        g_cLog.Printf("CAOAComm::SendChatTextToStation station packet NULL");
        return;
    }
    if (strlen(pcText) > 300)
    {
        g_cLog.Printf("CAOAComm::SendChatTextToStation strlen oor [%ld]", strlen(pcText));
        return;
    }
    CPlayer* pcSelf = g_pcWorld->FindSelfById(dwFrom);
    if (pcSelf == NULL)
    {
        g_cLog.Printf("CAOAComm::SendChatTextToStation null P %ld", dwFrom);
        return;
    }
    SStationChat* psMsg = STATION_MSG(SStationChat);
    memset(psMsg, 0, sizeof(*psMsg));
    sprintf(psMsg->m_acText, "%s: %s\n", pcSelf->m_szName, pcText);
    psMsg->m_dwFrom = dwFrom;
    psMsg->m_bUnk189 = bArg;
    SendRetry(m_pcPeerAddr, sizeof(SStationChat), PACKET_STATION_CHAT, 0, true);
    strcpy(m_acChatLine, psMsg->m_acText);
    for (unsigned int i = 0; i < m_cChatListeners.GetCount(); i++)
        m_cChatListeners[i]->OnChatText();
}

// FUNCTION: AOA_2_8_0 0x48d0f0
char* CAOAComm::GetChatText()
{
    return m_acChatLine;
}

// FUNCTION: AOA_2_8_0 0x48d100
void CAOAComm::AddListener(CRemoteXmitHdlr* pListener)
{
    if (pListener == NULL)
        return;
    for (unsigned int i = 0; i < m_cListeners.GetCount(); i++)
    {
        if (m_cListeners[i] == pListener)
            return;
    }
    m_cListeners.Add(pListener);
}

// FUNCTION: AOA_2_8_0 0x48d240
void CAOAComm::RemoveListener(CRemoteXmitHdlr* pListener)
{
    for (unsigned int i = 0; i < m_cListeners.GetCount(); i++)
    {
        if (m_cListeners[i] == pListener)
        {
            m_cListeners.Remove(i, i);
            return;
        }
    }
}

// TEMPLATE: AOA_2_8_0 0x48d330
// ??1?$CIDQueue@USSquadQuery@@@@QAE@XZ
// TEMPLATE: AOA_2_8_0 0x48d370
// ?Add@?$CIDQueue@USSquadQuery@@@@QAEHPAUSSquadQuery@@@Z

// Empty in the original; both folded with 0x565840.
void CAOAComm::Unknown565840(int iSelf, int iState)
{
}

void CAOAComm::SetCommParam(int iId, float fValue)
{
}
