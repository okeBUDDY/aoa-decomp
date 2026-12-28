// AoAComm.cpp: CAOAComm, what the game says to its peers and to
// the station, and the packets that both the client and a server would handle
// (0x486F70-0x48D3D7; the class name is from the log texts, the file's from its
// place beside the class).

// the headers below need these first
#if AOA_VERSION >= AOA_2_8_2
#include <new>  // its operator delete throws nothing
#endif
#include "Str.hpp"
#include "WinTypes.hpp"

#include "AOAStationDlg.h"
#include "AoAGame.h"
#include "AoA_Notify.hpp"
#include "ChatListener.h"
#include "ClientComm.h"
#include "FlagPlace.hpp"
#include "PacketTypes.h"
#include "Params.hpp"
#include "RemoteXmitHdlr.hpp"
#include "SquadMgr.hpp"
#include "TerrainNames.hpp"
#include "Timer.hpp"

#define CONNECT_RETRY_TIME 2000u  // ms between two connect requests
#define MOTD_SIZE 0x1F1u          // bytes of a message of the day as it is sent
#define STATIONCHAT_MAX 300u      // characters of a chat line to the station

extern CTimer* g_pcTime;     // 0x5E350C
extern int g_iVersionMajor;  // 0x5D16DC
extern int g_iVersionMinor;  // 0x5D16E0
extern int g_iVersionBuild;  // 0x5E3B40

#define STATION_TEXT_LEN 0x164  // of a line of the station's chat
#define NEW_PASSWORD_LEN 0x14
#define SERIAL_LOAD_SIZE 4u  // nothing is written into the packet
#define LOAD_TIMES_KEPT 50u  // of the last objects, for the statistics
// Where the offline arena's guards appear, two at each of two rings
#define GUARD1_POS -16871.0f, 88916.0f, 0.0f
#define GUARD2_POS -16871.0f, 68916.0f, 2000.0f
#define GUARD3_POS 37647.0f, 65916.0f, 0.0f
#define GUARD4_POS 37647.0f, 65916.0f, 2000.0f

#pragma pack(push, 1)
struct SPing  // 0x08 and 0x09
{
  DWORD m_dwTime;  // +0x00 of the sender's clock
  WORD m_wPing;    // +0x04 how long the last one took
  BYTE ubPlayer;   // +0x06
  BYTE m_byPadding;
  WORD m_wReservedA;  // +0x08
  WORD m_wReservedB;  // +0x0A
};

struct SConnectReq  // 0x1BD bytes
{
  BYTE m_byType;  // +0x00
  int m_iMinor;   // +0x01
  int m_iMajor;   // +0x05
  int m_iBuild;   // +0x09
  BYTE m_byPadding;
  bool m_bWithAccount;  // +0x0E the player has answered an account dialog
  BYTE m_abUnused[0x10];
  CGamePlayer m_cPlayer;  // +0x1F
};

struct SPacketGameserverConnectStatus {
  bool m_bOk;        // +0x00
  DWORD m_dwServer;  // +0x01
};

struct SPacketRequestSendObject {
  BYTE m_byWho;  // +0x00
  WORD m_wId;    // +0x01
};

struct SPacketSetToTargetsTarget {
  DWORD m_dwTarget;  // +0x00
  char m_cStep;      // +0x04
};

struct SPacketShiftScore {
  DWORD m_dwId;   // +0x00 the player's
  long m_lShift;  // +0x04
};

struct SPacketRatingConstants {
  float m_fConstant1;  // RATINGCONSTANT_1 to 3 of the server
  float m_fConstant2;
  float m_fConstant3;
};

// The factors that decide how well missiles and jammers work.
struct SPacketEWEffectiveness {
  float m_fEffectiveness;
};

struct SPacketMissilePredictFactor {
  float m_fFactor;
};

struct SPacketECMEffectiveness {
  float m_fEffectiveness;
};

struct SPacketSetECM {
  float m_fEWEffectiveness;   // +0x00
  float m_fECMEffectiveness;  // +0x04
  float m_fECMAccel;          // +0x08
};

struct SRemoveObjects {
  DWORD m_adwIds[1];  // more follow, a 0 ends them
};

struct SToggleRetries {
  BYTE m_byOn;
};

struct SPacketMessageAck {
  DWORD m_dwId;  // of the packet that arrived
};

struct SPacketObjectHasDied {
  DWORD m_dwKilled;  // +0x00
  DWORD m_dwKiller;  // +0x04
};

// What SendRetry adds behind the body.
struct SRetryTrailer {
  DWORD m_dwId;   // +0x00
  BYTE m_byType;  // +0x04 the packet's own type
};

struct SStationChat {
  char m_acText[STATION_TEXT_LEN];    // +0x000 "name: text"
  char m_acUnusedText[NAME_LEN + 1];  // +0x164
  DWORD m_dwFrom;                     // +0x185
  bool m_bStationOnly;  // +0x189 not shown as a message to the player as well
};

struct SSpawnMentor {
  char m_acName[OBJECT_NAME_LEN + 1];  // +0x00
  char m_acType[OBJECT_NAME_LEN + 1];  // +0x41
  float m_fX, m_fY, m_fZ;              // +0x82
};

struct SPacketStationPing {
  DWORD m_dwId;                 // +0x00
  char m_acName[NAME_LEN + 1];  // +0x04
  int m_iMinor;                 // +0x25
  int m_iMajor;                 // +0x29
  int m_iBuild;                 // +0x2D
};

struct SAttachHandle {
  char m_acHandle[NAME_LEN];            // +0x00
  char m_acPassword[NEW_PASSWORD_LEN];  // +0x20
  bool m_bNew;                          // +0x34
};

struct SRequestConfig {
  DWORD m_dwConfig;             // +0x00
  char m_acShip[NAME_LEN + 1];  // +0x04
};
#pragma pack(pop)

// The body of a packet for the station or for a self ship's peer.
#define STATION_MSG(type) ((type*)m_pcPeerAddr->m_abData)
#define TORPEDO_START_SPEED 1.1f  // times that of the ship
#define PEER_MSG(type, pcSelf) ((type*)(pcSelf)->m_pcNet->m_cServer.m_abData)

// The offline arena's flags, named for the enemies that defend them.
// GLOBAL: AOA_2_8_0 0x5CD620
SFlagPlace g_asFlags[] = {
    {"One Ym Khtat", {-60000.0f, 0.0f, -60000.0f}},
    {"One Zkole", {0.0f, 0.0f, -60000.0f}},
    {"Three Vermoks", {60000.0f, 0.0f, -60000.0f}},
    {"Four Mkulats", {-60000.0f, 60000.0f, -60000.0f}},
    {"Two Zkole", {0.0f, 60000.0f, -60000.0f}},
    {"Two Kafic", {60000.0f, 60000.0f, -60000.0f}},
    {"Three Ym Khtat", {-60000.0f, -60000.0f, -60000.0f}},
    {"Three Vasa Chovo", {0.0f, -60000.0f, -60000.0f}},
    {"Two Naroch", {60000.0f, -60000.0f, -60000.0f}},
    {"~", {0.0f, 0.0f, 0.0f}},
};

// How often each part of a position update goes out, in milliseconds, by the
// range to the player that gets it: the range, then a period for each part (1:
// always). Four tables are copied to the comm object, but only the first is
// ever used; the last one has a single row.
#define INTERVALS_USED 0
#define INTERVALS_UNUSED_A 1
#define INTERVALS_UNUSED_B 2
#define INTERVALS_UNUSED_C 3
#define INTERVAL_TABLES 4
#define INTERVAL_COLUMNS 50
#define INTERVAL_ROWS 36
// The columns of a row; the rest of it is empty.
#define INTERVALCOL_RANGE 0
#define INTERVALCOL_TURN_Z 1
#define INTERVALCOL_TURN_Y 2
#define INTERVALCOL_TURN_X 3
#define INTERVALCOL_TURN_NOW_Z 4
#define INTERVALCOL_TURN_NOW_Y 5
#define INTERVALCOL_TURN_NOW_X 6
#define INTERVALCOL_TURN_ACCEL_Z 7
#define INTERVALCOL_TURN_ACCEL_Y 8
#define INTERVALCOL_TURN_ACCEL_X 9
#define INTERVALCOL_ALL 10
#define INTERVALCOL_CONTROLS 11
#define INTERVALCOL_WANT_VELOCITY 12
#define INTERVALCOL_VELOCITY 13
#define INTERVALCOL_ACCEL 14
#define INTERVALCOL_POSITION 15
#define INTERVALCOL_AXES 16
#define INTERVALCOL_RIGHT 17
#define INTERVALCOL_ANY 18
#define INTERVALCOL_FULL 19
#define INTERVALCOL_GUNS 20
#define INTERVALCOL_GUESS 21
#define INTERVALCOL_TARGETS 22
#define INTERVALCOL_THROTTLE 23
#define INTERVALCOL_HITS 24
#define INTERVALCOL_PING 25
#define INTERVALCOL_FPS 26
#define INTERVALCOL_SHIELDS 27
#define INTERVALCOL_DAMAGE 28
#define INTERVALCOL_ECM 29
#define INTERVALCOL_CHECKSUM 30
#define INTERVALCOL_SCORE 31
#define INTERVALCOL_STATS 32
#define INTERVALCOL_HOSTILES 33
#define INTERVALCOL_ALLIED 34
// GLOBAL: AOA_2_8_0 0x596100
static const int
    s_aaaiIntervals[INTERVAL_TABLES][INTERVAL_ROWS][INTERVAL_COLUMNS] = {
        {
            {0,   250, 200,  200,  200,  150,  150, 200, 150,  150,  150,  150,
             150, 150, 150,  150,  150,  150,  150, 450, 150,  1,    1000, 1000,
             200, 1,   2500, 2500, 2500, 1000, 1,   1,   4000, 3000, 3000},
            {30000, 300,  200,  200,  300, 200,  200, 300,  200,
             200,   150,  150,  250,  275, 275,  200, 200,  200,
             200,   500,  150,  400,  1,   2000, 300, 2500, 2500,
             2500,  2500, 1000, 4000, 1,   1,    1,   1},
            {60000, 350,  250,  250,  350, 250,  250, 350,  250,
             250,   200,  200,  250,  350, 350,  250, 250,  250,
             300,   800,  150,  450,  1,   2000, 500, 2500, 2500,
             2500,  2500, 1500, 4000, 1,   1,    1,   1},
            {120000, 1,    1,    1,    375, 275,  275, 375,  275,
             275,    225,  225,  275,  375, 375,  375, 300,  300,
             300,    1400, 200,  500,  1,   2000, 500, 2500, 2500,
             2500,   2500, 3000, 4000, 1,   1,    1,   1},
            {180000, 1,    1,    1,    600, 400,  400,  1,    1,
             1,      350,  350,  400,  500, 500,  400,  600,  600,
             375,    1500, 300,  600,  1,   2000, 1000, 3000, 3000,
             3000,   3000, 3000, 5000, 1,   1,    1,    1},
            {300000, 1,    1,    1,    1200, 1000, 1000, 1,    1,
             1,      500,  200,  500,  700,  1,    500,  1000, 1000,
             1000,   3000, 300,  500,  1,    5000, 3000, 3000, 3000,
             3000,   3000, 4500, 6000, 1,    1,    1,    1},
            {2000000, 1,     1,    1,     8000, 8000, 8000, 1,     1,
             1,       1,     1,    1,     1,    1,    5000, 10000, 10000,
             2000,    10000, 1,    1,     1,    6000, 1,    4000,  4000,
             4000,    4000,  4500, 10000, 1,    1,    1,    1},
            {2000000000, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,     1, 1, 1, 1, 1,
             1,          1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 20000, 1, 1, 1, 1},
        },
        {
            {0},
            {30000, 1,   1,   1,   1500, 400,  400, 1,    1, 1,   400, 500,
             1500,  500, 500, 500, 500,  500,  500, 1500, 1, 600, 1,   2000,
             1,     1,   1,   1,   1,    1000, 1,   1,    1, 1,   1,   -2},
            {60000, 1,    1,    1,    1,    1000, 1000, 1,    1,
             1,     1000, 1000, 2500, 1000, 1000, 1000, 1500, 1500,
             1000,  4000, 1,    1500, 1,    4000, 1,    1,    1,
             1,     1,    2000, 1,    1,    1,    1,    1,    -2},
            {120000, 1,    1,    1,    1,    1800, 1800, 1,    1,
             1,      2000, 2500, 3000, 1800, 3000, 1800, 2000, 2000,
             1800,   3500, 1,    2600, 1,    4000, 1,    1,    1,
             1,      1,    3000, 1,    1,    1,    1,    1,    -2},
            {180000, 1,    1,    1,    1,    2400, 2400, 1,    1,
             1,      3400, 3500, 4000, 2500, 2500, 1500, 2500, 2500,
             1500,   5500, 1,    3000, 1,    4000, 1,    1,    1,
             1,      1,    4000, 1,    1,    1,    1,    1,    -2},
            {300000, 1,    1,    1,     1,    1,    1,    1,    1,
             1,      8500, 8500, 10000, 5000, 5000, 5000, 5000, 5000,
             5000,   8500, 1,    5000,  1,    5000, 1,    1,    1,
             1,      1,    5000, 1,     1,    1,    1,    1,    -2},
            {2000000, 1,    1,    1,    1,    1,    1,    1,    1,
             1,       6000, 6000, 6000, 6000, 6000, 6000, 6000, 6000,
             6000,    1,    1,    6000, 1,    6000, 1,    1,    1,
             1,       1,    6000, 1,    1,    1,    1,    1,    -2},
            {2000000000, 1, 1, 1, 1, 1, 1,     1, 1, 1, 1, 1,
             1,          1, 1, 1, 1, 1, 1,     1, 1, 1, 1, 1,
             1,          1, 1, 1, 1, 1, 20000, 1, 1, 1, 1, -2},
        },
        {
            {0},
            {30000, 1,    1,    1,    300, 200,  200, 300,  200,
             200,   150,  150,  250,  275, 275,  200, 200,  200,
             200,   500,  150,  400,  1,   2000, 300, 2500, 2500,
             2500,  2500, 1000, 4000, 1,   1,    1,   1,    -2},
            {60000, 1,    1,    1,    350, 250,  250, 350,  250,
             250,   200,  200,  250,  350, 350,  250, 250,  250,
             300,   800,  150,  450,  1,   2000, 500, 2500, 2500,
             2500,  2500, 1500, 4000, 1,   1,    1,   1,    -2},
            {120000, 1,    1,    1,    375, 275,  275, 375,  275,
             275,    225,  225,  275,  375, 375,  375, 300,  300,
             300,    1400, 200,  500,  1,   2000, 500, 2500, 2500,
             2500,   2500, 3000, 4000, 1,   1,    1,   1,    -2},
            {180000, 1,    1,    1,    600, 400,  400,  1,    1,
             1,      350,  350,  400,  500, 500,  400,  600,  600,
             375,    1500, 300,  600,  1,   2000, 1000, 3000, 3000,
             3000,   3000, 3000, 5000, 1,   1,    1,    1,    -2},
            {300000, 1,    1,    1,    1200, 1000, 1000, 1,    1,
             1,      500,  200,  500,  700,  1,    500,  1000, 1000,
             1000,   3000, 300,  500,  1,    5000, 3000, 3000, 3000,
             3000,   3000, 4500, 6000, 1,    1,    1,    1,    -2},
            {2000000, 1,     1,    1,     8000, 8000, 8000, 1,     1,
             1,       1,     1,    1,     1,    1,    5000, 10000, 10000,
             2000,    10000, 1,    1,     1,    6000, 1,    4000,  4000,
             4000,    4000,  4500, 10000, 1,    1,    1,    1,     -2},
            {2000000000, 1, 1, 1, 1, 1, 1,     1, 1, 1, 1, 1,
             1,          1, 1, 1, 1, 1, 1,     1, 1, 1, 1, 1,
             1,          1, 1, 1, 1, 1, 20000, 1, 1, 1, 1, -2},
        },
        {
            {30000, 1,     1,     1,    1000, 1000,  1000, 1,    1,
             1,     3000,  3000,  5000, 5000, 5000,  3000, 5000, 5000,
             3000,  30000, 1,     5000, 1,    10000, 1,    1,    1,
             1,     1,     10000, 1,    1,    1,     1,    1,    -2},
        },
};

// FUNCTION: AOA_2_8_0 0x486F70
// ??1SPacketRetry@@QAE@XZ
SPacketRetry::~SPacketRetry() { SAFE_DELETE(m_pcPacket); }

// FUNCTION: AOA_2_8_0 0x486F90
// ??0CAOAComm@@QAE@XZ
CAOAComm::CAOAComm() {
  m_psRetries = NULL;
  m_pcPeerAddr = NULL;
  m_dwLastRequest = 0u;
  m_pcMsgQueue = NULL;
  m_pcDefaultSender = NULL;
  m_cListeners.SetSimpleCopy(true);
  AddListener(m_pcRemoteXmitHdlr = new CRemoteXmitHdlr);
  m_pcNotify = NULL;
  m_bPingStation = true;
  for (int i = 0; i < UPDATE_RANGES; i++) m_apdwIntervals[i] = NULL;
  m_cReceiveMutex.Lock();
}

// SYNTHETIC: AOA_2_8_0 0x487220
// ??_GCAOAComm@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x487240
// ??1CAOAComm@@UAE@XZ
CAOAComm::~CAOAComm() {
  CloseSocket(m_hSocket);
  SAFE_DELETE(m_pcDefaultSender);
  for (int i = 0; i < UPDATE_RANGES; i++) {
    SAFE_DELETE(m_apdwIntervals[i]);
    SAFE_DELETE(m_apdwUnusedIntervalsA[i]);
    SAFE_DELETE(m_apdwUnusedIntervalsB[i]);
    SAFE_DELETE(m_apdwUnusedIntervalsC[i]);
  }
  while (m_psRetries != NULL) {
    SPacketRetry* psPacket = m_psRetries;
    m_psRetries = psPacket->m_psNext;
    delete psPacket;
  }
  SAFE_DELETE(m_pcPeerAddr);
  m_iGameServer = 0;
  SAFE_DELETE(m_pcMsgQueue);
  SAFE_DELETE(m_pcRemoteXmitHdlr);
  SAFE_DELETE(m_pcNotify);
}

// FUNCTION: AOA_2_8_0 0x487470
void CAOAComm::AddChatListener(IChatListener* pListener) {
  if (pListener == NULL) return;
  for (unsigned int i = 0u; i < m_cChatListeners.GetCount(); i++) {
    if (m_cChatListeners[i] == pListener) return;
  }
  m_cChatListeners.Add(pListener);
}

// FUNCTION: AOA_2_8_0 0x4875B0
void CAOAComm::RemoveChatListener(IChatListener* pListener) {
  if (pListener == NULL) return;
  for (unsigned int i = 0u; i < m_cChatListeners.GetCount(); i++) {
    if (m_cChatListeners[i] == pListener) m_cChatListeners.Remove(i, i);
  }
}

// a period of s_aaaiIntervals; iRow is the place where a row begins, not its
// number
#define INTERVAL(iTable, iRow, iColumn) \
  s_aaaiIntervals[iTable][0][(iRow) + (iColumn)]

// FUNCTION: AOA_2_8_0 0x4876A0
// ?Init@CAOAComm@@QAEXG@Z
void CAOAComm::Init(WORD wPort) {
  int i;
  strcpy(m_acChatText, "! cleared !");
  SAFE_DELETE(m_pcPeerAddr);
  strcpy(m_acServerHost, STATION_ADDRESS);
  // nothing is sent at fixed times yet
  for (i = 0; i < EVENT_COUNT; i++) {
    m_alEventPeriod[i] = EVENT_NEVER;
    SetNextEvent(i);
  }
  m_pcNotify = new CAOANotify;
  m_pcNotify->Init("notify.dat");
  m_bAcceptPackets = false;
  m_dwUnusedC = 0u;
  m_dwUnusedD = 0u;
  m_psRetries = NULL;
  m_dwNextRetry = 1u;
  m_dwTimeout = 0u;
  m_dwNextConnectTry = 0u;
  g_pcWorld->GetParams()->GetValue("TIMEBETWEENOBJLOADS",
                                   &m_lTimeBetweenObjLoads);
  // How often each part of a ship's state is sent, for each range of distance.
  // Only the first of the four tables is used.
  const int* piRange = s_aaaiIntervals[INTERVALS_USED][0];
  int iRow = 0;
  for (i = 0; iRow < UPDATE_RANGES * INTERVAL_COLUMNS;
       i++, piRange += INTERVAL_COLUMNS, iRow += INTERVAL_COLUMNS) {
    const int* paiRowA = &INTERVAL(INTERVALS_UNUSED_A, iRow, INTERVALCOL_RANGE);
    const int* paiRowB = &INTERVAL(INTERVALS_UNUSED_B, iRow, INTERVALCOL_RANGE);
    const int* paiRowC = &INTERVAL(INTERVALS_UNUSED_C, 0, INTERVALCOL_RANGE);
    const int* paiRow = &INTERVAL(INTERVALS_USED, iRow, INTERVALCOL_RANGE);
    float fRange = (float)*piRange;
    m_afRangeSquare[i] = fRange * fRange;
    m_apdwIntervals[i] = new DWORD[UPDATE_COUNT];
    m_apdwUnusedIntervalsA[i] = new DWORD[UPDATE_COUNT];
    m_apdwUnusedIntervalsB[i] = new DWORD[UPDATE_COUNT];
    m_apdwUnusedIntervalsC[i] = new DWORD[UPDATE_COUNT];
    memset(m_apdwIntervals[i], 0, UPDATE_COUNT * sizeof(DWORD));
    memset(m_apdwUnusedIntervalsA[i], 0, UPDATE_COUNT * sizeof(DWORD));
    memset(m_apdwUnusedIntervalsB[i], 0, UPDATE_COUNT * sizeof(DWORD));
    memset(m_apdwUnusedIntervalsC[i], 0, UPDATE_COUNT * sizeof(DWORD));
    m_apdwIntervals[i][UPDATE_TURN_Z] = paiRow[INTERVALCOL_TURN_Z];
    m_apdwIntervals[i][UPDATE_TURN_Y] = paiRow[INTERVALCOL_TURN_Y];
    m_apdwIntervals[i][UPDATE_TURN_X] = paiRow[INTERVALCOL_TURN_X];
    m_apdwIntervals[i][UPDATE_TURN_NOW_Z] = paiRow[INTERVALCOL_TURN_NOW_Z];
    m_apdwIntervals[i][UPDATE_TURN_NOW_Y] = paiRow[INTERVALCOL_TURN_NOW_Y];
    m_apdwIntervals[i][UPDATE_TURN_NOW_X] = paiRow[INTERVALCOL_TURN_NOW_X];
    m_apdwIntervals[i][UPDATE_TURN_ACCEL_Z] = paiRow[INTERVALCOL_TURN_ACCEL_Z];
    m_apdwIntervals[i][UPDATE_TURN_ACCEL_Y] = paiRow[INTERVALCOL_TURN_ACCEL_Y];
    m_apdwIntervals[i][UPDATE_TURN_ACCEL_X] = paiRow[INTERVALCOL_TURN_ACCEL_X];
    m_apdwIntervals[i][UPDATE_ALL] = paiRow[INTERVALCOL_ALL];
    m_apdwIntervals[i][UPDATE_CONTROLS] = paiRow[INTERVALCOL_CONTROLS];
    m_apdwIntervals[i][UPDATE_WANT_VELOCITY] =
        paiRow[INTERVALCOL_WANT_VELOCITY];
    m_apdwIntervals[i][UPDATE_VELOCITY] = paiRow[INTERVALCOL_VELOCITY];
    m_apdwIntervals[i][UPDATE_ACCEL] = paiRow[INTERVALCOL_ACCEL];
    m_apdwIntervals[i][UPDATE_POSITION] = paiRow[INTERVALCOL_POSITION];
    m_apdwIntervals[i][UPDATE_AXES] = paiRow[INTERVALCOL_AXES];
    m_apdwIntervals[i][UPDATE_RIGHT] = paiRow[INTERVALCOL_RIGHT];
    m_apdwIntervals[i][UPDATE_ANY] = paiRow[INTERVALCOL_ANY];
    m_apdwIntervals[i][UPDATE_FULL] = paiRow[INTERVALCOL_FULL];
    m_apdwIntervals[i][UPDATE_GUNS] = paiRow[INTERVALCOL_GUNS];
    m_apdwIntervals[i][UPDATE_GUESS] = paiRow[INTERVALCOL_GUESS];
    m_apdwIntervals[i][UPDATE_TARGETS] = paiRow[INTERVALCOL_TARGETS];
    m_apdwIntervals[i][UPDATE_THROTTLE] = paiRow[INTERVALCOL_THROTTLE];
    m_apdwIntervals[i][UPDATE_HITS] = paiRow[INTERVALCOL_HITS];
    m_apdwIntervals[i][UPDATE_PING] = paiRow[INTERVALCOL_PING];
    m_apdwIntervals[i][UPDATE_FPS] = paiRow[INTERVALCOL_FPS];
    m_apdwIntervals[i][UPDATE_SHIELDS] = paiRow[INTERVALCOL_SHIELDS];
    m_apdwIntervals[i][UPDATE_DAMAGE] = paiRow[INTERVALCOL_DAMAGE];
    m_apdwIntervals[i][UPDATE_ECM] = paiRow[INTERVALCOL_ECM];
    m_apdwIntervals[i][UPDATE_CHECKSUM] = paiRow[INTERVALCOL_CHECKSUM];
    m_apdwIntervals[i][UPDATE_SCORE] = paiRow[INTERVALCOL_SCORE];
    m_apdwIntervals[i][UPDATE_STATS] = paiRow[INTERVALCOL_STATS];
    m_apdwIntervals[i][UPDATE_HOSTILES] = paiRow[INTERVALCOL_HOSTILES];
    m_apdwIntervals[i][UPDATE_ALLIED] = paiRow[INTERVALCOL_ALLIED];
    m_apdwUnusedIntervalsA[i][UPDATE_TURN_Z] = paiRowA[INTERVALCOL_TURN_Z];
    m_apdwUnusedIntervalsA[i][UPDATE_TURN_Y] = paiRowA[INTERVALCOL_TURN_Y];
    m_apdwUnusedIntervalsA[i][UPDATE_TURN_X] = paiRowA[INTERVALCOL_TURN_X];
    m_apdwUnusedIntervalsA[i][UPDATE_TURN_NOW_Z] =
        paiRowA[INTERVALCOL_TURN_NOW_Z];
    m_apdwUnusedIntervalsA[i][UPDATE_TURN_NOW_Y] =
        paiRowA[INTERVALCOL_TURN_NOW_Y];
    m_apdwUnusedIntervalsA[i][UPDATE_TURN_NOW_X] =
        paiRowA[INTERVALCOL_TURN_NOW_X];
    m_apdwUnusedIntervalsA[i][UPDATE_TURN_ACCEL_Z] =
        paiRowA[INTERVALCOL_TURN_ACCEL_Z];
    m_apdwUnusedIntervalsA[i][UPDATE_TURN_ACCEL_Y] =
        paiRowA[INTERVALCOL_TURN_ACCEL_Y];
    m_apdwUnusedIntervalsA[i][UPDATE_TURN_ACCEL_X] =
        paiRowA[INTERVALCOL_TURN_ACCEL_X];
    m_apdwUnusedIntervalsA[i][UPDATE_ALL] = paiRowA[INTERVALCOL_ALL];
    m_apdwUnusedIntervalsA[i][UPDATE_CONTROLS] = paiRowA[INTERVALCOL_CONTROLS];
    m_apdwUnusedIntervalsA[i][UPDATE_WANT_VELOCITY] =
        paiRowA[INTERVALCOL_WANT_VELOCITY];
    m_apdwUnusedIntervalsA[i][UPDATE_VELOCITY] = paiRowA[INTERVALCOL_VELOCITY];
    m_apdwUnusedIntervalsA[i][UPDATE_ACCEL] = paiRowA[INTERVALCOL_ACCEL];
    m_apdwUnusedIntervalsA[i][UPDATE_POSITION] = paiRowA[INTERVALCOL_POSITION];
    m_apdwUnusedIntervalsA[i][UPDATE_AXES] = paiRowA[INTERVALCOL_AXES];
    m_apdwUnusedIntervalsA[i][UPDATE_RIGHT] = paiRowA[INTERVALCOL_RIGHT];
    m_apdwUnusedIntervalsA[i][UPDATE_ANY] = paiRowA[INTERVALCOL_ANY];
    m_apdwUnusedIntervalsA[i][UPDATE_FULL] = paiRowA[INTERVALCOL_FULL];
    m_apdwUnusedIntervalsA[i][UPDATE_GUNS] = paiRowA[INTERVALCOL_GUNS];
    m_apdwUnusedIntervalsA[i][UPDATE_GUESS] = paiRowA[INTERVALCOL_GUESS];
    m_apdwUnusedIntervalsA[i][UPDATE_TARGETS] = paiRowA[INTERVALCOL_TARGETS];
    m_apdwUnusedIntervalsA[i][UPDATE_THROTTLE] = paiRowA[INTERVALCOL_THROTTLE];
    m_apdwUnusedIntervalsA[i][UPDATE_HITS] = paiRowA[INTERVALCOL_HITS];
    m_apdwUnusedIntervalsA[i][UPDATE_PING] = paiRowA[INTERVALCOL_PING];
    m_apdwUnusedIntervalsA[i][UPDATE_FPS] = paiRowA[INTERVALCOL_FPS];
    m_apdwUnusedIntervalsA[i][UPDATE_SHIELDS] = paiRowA[INTERVALCOL_SHIELDS];
    m_apdwUnusedIntervalsA[i][UPDATE_DAMAGE] = paiRowA[INTERVALCOL_DAMAGE];
    m_apdwUnusedIntervalsA[i][UPDATE_ECM] = paiRowA[INTERVALCOL_ECM];
    m_apdwUnusedIntervalsA[i][UPDATE_CHECKSUM] = paiRowA[INTERVALCOL_CHECKSUM];
    m_apdwUnusedIntervalsA[i][UPDATE_SCORE] = paiRowA[INTERVALCOL_SCORE];
    m_apdwUnusedIntervalsA[i][UPDATE_STATS] = paiRowA[INTERVALCOL_STATS];
    m_apdwUnusedIntervalsA[i][UPDATE_HOSTILES] = paiRowA[INTERVALCOL_HOSTILES];
    m_apdwUnusedIntervalsA[i][UPDATE_ALLIED] = paiRowA[INTERVALCOL_ALLIED];
    m_apdwUnusedIntervalsB[i][UPDATE_TURN_Z] = paiRowB[INTERVALCOL_TURN_Z];
    m_apdwUnusedIntervalsB[i][UPDATE_TURN_Y] = paiRowB[INTERVALCOL_TURN_Y];
    m_apdwUnusedIntervalsB[i][UPDATE_TURN_X] = paiRowB[INTERVALCOL_TURN_X];
    m_apdwUnusedIntervalsB[i][UPDATE_TURN_NOW_Z] =
        paiRowB[INTERVALCOL_TURN_NOW_Z];
    m_apdwUnusedIntervalsB[i][UPDATE_TURN_NOW_Y] =
        paiRowB[INTERVALCOL_TURN_NOW_Y];
    m_apdwUnusedIntervalsB[i][UPDATE_TURN_NOW_X] =
        paiRowB[INTERVALCOL_TURN_NOW_X];
    m_apdwUnusedIntervalsB[i][UPDATE_TURN_ACCEL_Z] =
        paiRowB[INTERVALCOL_TURN_ACCEL_Z];
    m_apdwUnusedIntervalsB[i][UPDATE_TURN_ACCEL_Y] =
        paiRowB[INTERVALCOL_TURN_ACCEL_Y];
    m_apdwUnusedIntervalsB[i][UPDATE_TURN_ACCEL_X] =
        paiRowB[INTERVALCOL_TURN_ACCEL_X];
    m_apdwUnusedIntervalsB[i][UPDATE_ALL] = paiRowB[INTERVALCOL_ALL];
    m_apdwUnusedIntervalsB[i][UPDATE_CONTROLS] = paiRowB[INTERVALCOL_CONTROLS];
    m_apdwUnusedIntervalsB[i][UPDATE_WANT_VELOCITY] =
        paiRowB[INTERVALCOL_WANT_VELOCITY];
    m_apdwUnusedIntervalsB[i][UPDATE_VELOCITY] = paiRowB[INTERVALCOL_VELOCITY];
    m_apdwUnusedIntervalsB[i][UPDATE_ACCEL] = paiRowB[INTERVALCOL_ACCEL];
    m_apdwUnusedIntervalsB[i][UPDATE_POSITION] = paiRowB[INTERVALCOL_POSITION];
    m_apdwUnusedIntervalsB[i][UPDATE_AXES] = paiRowB[INTERVALCOL_AXES];
    m_apdwUnusedIntervalsB[i][UPDATE_RIGHT] = paiRowB[INTERVALCOL_RIGHT];
    m_apdwUnusedIntervalsB[i][UPDATE_ANY] = paiRowB[INTERVALCOL_ANY];
    m_apdwUnusedIntervalsB[i][UPDATE_FULL] = paiRowB[INTERVALCOL_FULL];
    m_apdwUnusedIntervalsB[i][UPDATE_GUNS] = paiRowB[INTERVALCOL_GUNS];
    m_apdwUnusedIntervalsB[i][UPDATE_GUESS] = paiRowB[INTERVALCOL_GUESS];
    m_apdwUnusedIntervalsB[i][UPDATE_TARGETS] = paiRowB[INTERVALCOL_TARGETS];
    m_apdwUnusedIntervalsB[i][UPDATE_THROTTLE] = paiRowB[INTERVALCOL_THROTTLE];
    m_apdwUnusedIntervalsB[i][UPDATE_HITS] = paiRowB[INTERVALCOL_HITS];
    m_apdwUnusedIntervalsB[i][UPDATE_PING] = paiRowB[INTERVALCOL_PING];
    m_apdwUnusedIntervalsB[i][UPDATE_FPS] = paiRowB[INTERVALCOL_FPS];
    m_apdwUnusedIntervalsB[i][UPDATE_SHIELDS] = paiRowB[INTERVALCOL_SHIELDS];
    m_apdwUnusedIntervalsB[i][UPDATE_DAMAGE] = paiRowB[INTERVALCOL_DAMAGE];
    m_apdwUnusedIntervalsB[i][UPDATE_ECM] = paiRowB[INTERVALCOL_ECM];
    m_apdwUnusedIntervalsB[i][UPDATE_CHECKSUM] = paiRowB[INTERVALCOL_CHECKSUM];
    m_apdwUnusedIntervalsB[i][UPDATE_SCORE] = paiRowB[INTERVALCOL_SCORE];
    m_apdwUnusedIntervalsB[i][UPDATE_STATS] = paiRowB[INTERVALCOL_STATS];
    m_apdwUnusedIntervalsB[i][UPDATE_HOSTILES] = paiRowB[INTERVALCOL_HOSTILES];
    m_apdwUnusedIntervalsB[i][UPDATE_ALLIED] = paiRowB[INTERVALCOL_ALLIED];
    m_apdwUnusedIntervalsC[i][UPDATE_TURN_Z] = paiRowC[INTERVALCOL_TURN_Z];
    m_apdwUnusedIntervalsC[i][UPDATE_TURN_Y] = paiRowC[INTERVALCOL_TURN_Y];
    m_apdwUnusedIntervalsC[i][UPDATE_TURN_X] = paiRowC[INTERVALCOL_TURN_X];
    m_apdwUnusedIntervalsC[i][UPDATE_TURN_NOW_Z] =
        paiRowC[INTERVALCOL_TURN_NOW_Z];
    m_apdwUnusedIntervalsC[i][UPDATE_TURN_NOW_Y] =
        paiRowC[INTERVALCOL_TURN_NOW_Y];
    m_apdwUnusedIntervalsC[i][UPDATE_TURN_NOW_X] =
        paiRowC[INTERVALCOL_TURN_NOW_X];
    m_apdwUnusedIntervalsC[i][UPDATE_TURN_ACCEL_Z] =
        paiRowC[INTERVALCOL_TURN_ACCEL_Z];
    m_apdwUnusedIntervalsC[i][UPDATE_TURN_ACCEL_Y] =
        paiRowC[INTERVALCOL_TURN_ACCEL_Y];
    m_apdwUnusedIntervalsC[i][UPDATE_TURN_ACCEL_X] =
        paiRowC[INTERVALCOL_TURN_ACCEL_X];
    m_apdwUnusedIntervalsC[i][UPDATE_ALL] = paiRowC[INTERVALCOL_ALL];
    m_apdwUnusedIntervalsC[i][UPDATE_CONTROLS] = paiRowC[INTERVALCOL_CONTROLS];
    m_apdwUnusedIntervalsC[i][UPDATE_WANT_VELOCITY] =
        paiRowC[INTERVALCOL_WANT_VELOCITY];
    m_apdwUnusedIntervalsC[i][UPDATE_VELOCITY] = paiRowC[INTERVALCOL_VELOCITY];
    m_apdwUnusedIntervalsC[i][UPDATE_ACCEL] = paiRowC[INTERVALCOL_ACCEL];
    m_apdwUnusedIntervalsC[i][UPDATE_POSITION] = paiRowC[INTERVALCOL_POSITION];
    m_apdwUnusedIntervalsC[i][UPDATE_AXES] = paiRowC[INTERVALCOL_AXES];
    m_apdwUnusedIntervalsC[i][UPDATE_RIGHT] = paiRowC[INTERVALCOL_RIGHT];
    m_apdwUnusedIntervalsC[i][UPDATE_ANY] = paiRowC[INTERVALCOL_ANY];
    m_apdwUnusedIntervalsC[i][UPDATE_FULL] = paiRowC[INTERVALCOL_FULL];
    m_apdwUnusedIntervalsC[i][UPDATE_GUNS] = paiRowC[INTERVALCOL_GUNS];
    m_apdwUnusedIntervalsC[i][UPDATE_GUESS] = paiRowC[INTERVALCOL_GUESS];
    m_apdwUnusedIntervalsC[i][UPDATE_TARGETS] = paiRowC[INTERVALCOL_TARGETS];
    m_apdwUnusedIntervalsC[i][UPDATE_THROTTLE] = paiRowC[INTERVALCOL_THROTTLE];
    m_apdwUnusedIntervalsC[i][UPDATE_HITS] = paiRowC[INTERVALCOL_HITS];
    m_apdwUnusedIntervalsC[i][UPDATE_PING] = paiRowC[INTERVALCOL_PING];
    m_apdwUnusedIntervalsC[i][UPDATE_FPS] = paiRowC[INTERVALCOL_FPS];
    m_apdwUnusedIntervalsC[i][UPDATE_SHIELDS] = paiRowC[INTERVALCOL_SHIELDS];
    m_apdwUnusedIntervalsC[i][UPDATE_DAMAGE] = paiRowC[INTERVALCOL_DAMAGE];
    m_apdwUnusedIntervalsC[i][UPDATE_ECM] = paiRowC[INTERVALCOL_ECM];
    m_apdwUnusedIntervalsC[i][UPDATE_CHECKSUM] = paiRowC[INTERVALCOL_CHECKSUM];
    m_apdwUnusedIntervalsC[i][UPDATE_SCORE] = paiRowC[INTERVALCOL_SCORE];
    m_apdwUnusedIntervalsC[i][UPDATE_STATS] = paiRowC[INTERVALCOL_STATS];
    m_apdwUnusedIntervalsC[i][UPDATE_HOSTILES] = paiRowC[INTERVALCOL_HOSTILES];
    m_apdwUnusedIntervalsC[i][UPDATE_ALLIED] = paiRowC[INTERVALCOL_ALLIED];
  }
#if AOA_VERSION >= AOA_2_9_2
  g_pcWorld->GetParams()->GetValue("MaxLoadRange", &m_iMaxLoadRange);
#endif
  // without a socket there is no game
  m_hSocket = OpenUdpSocket(wPort, false);
  if (m_hSocket == 0u) {
    g_cLog.Printf("Could not get descriptor for port [%d] shutting down",
                  wPort);
    _exit(1);
  }
  // stands in as the sender until a real one is known
  m_pcDefaultSender = new CPlayer;
  m_pcDefaultSender->m_pcNet = new CGameNet;
  m_pcDefaultSender->SetName("!-PROXY-!", SETNAME_TELL_VIEWS);
  m_pcSender = m_pcDefaultSender;
  m_pcMsgQueue = new CRemoteMsgQueue;
  m_bHostSet = false;
  m_cSquadQueries.Clear();
}

#if AOA_VERSION >= AOA_2_9_2
// (these two stand further down in the older builds)
bool CAOAComm::IsPlayerKnown(const char* pcName, DWORD* pdwId) { return false; }

void CAOAComm::ReceiveExtraPacket() {
  g_cLog.Printf("No extra packet handler");
}
#endif

// FUNCTION: AOA_2_8_0 0x488070
void CAOAComm::SendKeepAlive(BYTE ucSelf, int eAlive) {
  if (!g_pcWorld->m_acSelf[ucSelf].IsOnline()) return;
  CGameNet* pcPeer = g_pcWorld->m_acSelf[ucSelf].m_pcNet;
  if (pcPeer == NULL) {
    g_cLog.Printf("WARNING ::SendKeepAlive pcPeer NULL");
    return;
  }
  if (eAlive < 0 || eAlive >= ALIVE_KINDS) {
    g_cLog.Printf("WARNING ::SendKeepAlive bad eAlive type %d", eAlive);
    return;
  }
  pcPeer->m_cServer.m_abData[0] = (BYTE)eAlive;
  m_dwLastSend = g_pcTime->m_dwNow;
  SendToPeer(&g_pcWorld->m_acSelf[ucSelf].m_pcNet->m_cServer, sizeof(BYTE),
             cePacketKeepAlive, false);
}

// FUNCTION: AOA_2_8_0 0x488180
void CAOAComm::RequestNewShipLoad(const char* pcShip) {
  g_cLog.Printf("Requesting new ship [%s]", pcShip);
  if (!g_pcWorld->GetSelf()->IsOnline()) {
    g_cLog.Printf("WARNING ::RequestNewShipLoad player 0 not connected");
    return;
  }
  strcpy(PEER_MSG(char, g_pcWorld->GetSelf()), pcShip);
  SendRetry(&g_pcWorld->GetSelf()->m_pcNet->m_cServer, OBJECT_NAME_LEN,
            cePacketRequestShipLoad, 0u, false);
}

// FUNCTION: AOA_2_8_0 0x488230
// ?SendImpactMissile@CAOAComm@@QAEXEPAVCGameShip@@0E@Z
void CAOAComm::SendImpactMissile(BYTE ucSelf, CGameShip* pcObjMissile,
                                 CGameShip* pcObj, BYTE bTarget) {
  if (pcObjMissile == NULL) {
    g_cLog.Printf("WARNING ::SendImpactMissile pcObjMissile NULL");
    return;
  }
  if (ucSelf == SELF_ALL) {
    for (int i = 1; i < g_pcWorld->m_ucMaxPlayers; i++) {
      CPlayer* pcSelf = &g_pcWorld->m_acSelf[i];
#if AOA_VERSION >= AOA_2_9_2
      if (pcSelf->m_bActive && pcSelf->m_pcNet != NULL &&
          pcObjMissile->m_dwArena == pcSelf->m_dwArena) {
#else
      if (pcSelf->m_bActive && pcSelf->m_pcNet != NULL) {
#endif
        SPacketImpactMissile* psMsg = PEER_MSG(SPacketImpactMissile, pcSelf);
        psMsg->m_dwMissile = pcObjMissile->m_dwNetId;
        if (pcObj != NULL)
          psMsg->m_dwTarget = pcObj->m_dwNetId;
        else
          psMsg->m_dwTarget = 0u;
        psMsg->m_fX = pcObjMissile->m_sState.m_vPos.x;
        psMsg->m_fY = pcObjMissile->m_sState.m_vPos.y;
        psMsg->m_fZ = pcObjMissile->m_sState.m_vPos.z;
        psMsg->m_bTarget = bTarget;
        SendRetry(&pcSelf->m_pcNet->m_cServer, sizeof(SPacketImpactMissile),
                  cePacketImpactMissile, (BYTE)pcSelf->m_dwNetId, false);
      }
    }
  } else {
    CPlayer* pcSelf = &g_pcWorld->m_acSelf[ucSelf];
    if (pcSelf->m_bActive && pcSelf->m_pcNet != NULL) {
      SPacketImpactMissile* psMsg = PEER_MSG(SPacketImpactMissile, pcSelf);
      psMsg->m_dwMissile = pcObjMissile->m_dwNetId;
      if (pcObj != NULL)
        psMsg->m_dwTarget = pcObj->m_dwNetId;
      else
        psMsg->m_dwTarget = 0u;
      psMsg->m_fX = pcObjMissile->m_sState.m_vPos.x;
      psMsg->m_fY = pcObjMissile->m_sState.m_vPos.y;
      psMsg->m_fZ = pcObjMissile->m_sState.m_vPos.z;
      psMsg->m_bTarget = bTarget;
      SendRetry(&pcSelf->m_pcNet->m_cServer, sizeof(SPacketImpactMissile),
                cePacketImpactMissile, (BYTE)pcSelf->m_dwNetId, false);
    }
  }
}

// FUNCTION: AOA_2_8_0 0x4883F0
// ?SendToPeer@CAOAComm@@QAEXPAVCSockAddr@@_N@Z
void CAOAComm::SendToPeer(CSockAddr* pcPacket, bool bKeepBody) {
  m_cSendMutex.Lock();
  m_dwLastSend = g_pcTime->m_dwNow;
  SendPacket(m_hSocket, pcPacket, bKeepBody);
  pcPacket->AddSent(m_uLastSentSize);
  m_cSendMutex.Unlock();
}

// FUNCTION: AOA_2_8_0 0x488450
// ?SendRetry@CAOAComm@@QAEXPAVCSockAddr@@E_N@Z
void CAOAComm::SendRetry(CSockAddr* pcPacket, BYTE ucSelf, bool bAlways) {
  if (pcPacket == NULL) return;
  SPacketRetry* psRetry;
  for (psRetry = m_psRetries; psRetry != NULL; psRetry = psRetry->m_psNext) {
    // without the id and the type at the end
    if (memcmp(pcPacket->m_abData, psRetry->m_pcPacket->m_abData,
               pcPacket->m_uSize - sizeof(SRetryTrailer)) == 0 &&
        ucSelf == psRetry->m_ucSelf) {
      g_cLog.Printf("CAOAComm::SendRetry duplicate retry attempted");
      return;
    }
  }
  psRetry = new SPacketRetry;
  *psRetry->m_pcPacket = *pcPacket;
  psRetry->m_dwId = m_dwNextRetry;
  m_dwNextRetry++;
  psRetry->m_byType = pcPacket->m_cTrailer.m_byType;
  psRetry->m_bAlways = bAlways;
  psRetry->m_dwAddr = pcPacket->m_cAddr.sin_addr.s_addr;
  if (psRetry->m_dwAddr == 0u) {
    delete psRetry;
    return;
  }
  m_cRetryMutex.Lock();
  psRetry->m_psNext = m_psRetries;
  m_psRetries = psRetry;
  m_cRetryMutex.Unlock();
  SetNextEvent(EVENT_RETRY_MESSAGES);
  psRetry->m_ucSelf = ucSelf;
  SRetryTrailer* psTrailer = (SRetryTrailer*)&psRetry->m_pcPacket
                                 ->m_abData[psRetry->m_pcPacket->m_uSize];
  psRetry->m_pcPacket->m_uSize += sizeof(SRetryTrailer);
  psTrailer->m_dwId = psRetry->m_dwId;
  psTrailer->m_byType = psRetry->m_pcPacket->m_cTrailer.m_byType;
  psRetry->m_pcPacket->m_cTrailer.m_byType = cePacketRetry;
  SendToPeer(psRetry->m_pcPacket, true);
}

// FUNCTION: AOA_2_8_0 0x488680
void CAOAComm::SendHitPowerup(DWORD dwNetId) {
  CPlayer* pcSelf = g_pcWorld->GetSelf();
  if (!pcSelf->IsOnline()) {
    g_cLog.Printf("WARNING: server not connected on SendHitPowerup");
    return;
  }
  *PEER_MSG(DWORD, pcSelf) = dwNetId;
  SendRetry(&pcSelf->m_pcNet->m_cServer, sizeof(DWORD), cePacketHitPowerup, 0u,
            false);
}

#if AOA_VERSION < AOA_2_9_2
// FUNCTION: AOA_2_8_0 0x4886F0
bool CAOAComm::IsPlayerKnown(const char* pcName, DWORD* pdwId) { return false; }
#endif

// FUNCTION: AOA_2_8_0 0x488700
// ?SendToggleRetryInterface@CAOAComm@@QAEXE@Z
void CAOAComm::SendToggleRetryInterface(BYTE bOn) {
  if (m_pcPeerAddr != NULL) {
    bool* pbMsg = STATION_MSG(bool);
    *pbMsg = bOn;
    if (bOn)
      SendRetry(m_pcPeerAddr, sizeof(bool), cePacketToggleRetryInterface, 0u,
                true);
    else {
#if AOA_VERSION >= AOA_2_9_2
      CSockAddr* pcPacket = m_pcPeerAddr;
      pcPacket->SetSize(sizeof(bool));
      pcPacket->SetType(cePacketToggleRetryInterface);
      SendToPeer(pcPacket, false);
      *pbMsg = false;
      SendToPeer(m_pcPeerAddr, sizeof(bool), cePacketToggleRetryInterface,
                 false);
      *pbMsg = false;
      SendToPeer(m_pcPeerAddr, sizeof(bool), cePacketToggleRetryInterface,
                 false);
#else
      SendToPeer(m_pcPeerAddr, sizeof(bool), cePacketToggleRetryInterface,
                 false);
      *pbMsg = false;
      SendToPeer(m_pcPeerAddr, sizeof(bool), cePacketToggleRetryInterface,
                 false);
      *pbMsg = false;
      CSockAddr* pcPacket = m_pcPeerAddr;
      pcPacket->SetSize(sizeof(bool));
      pcPacket->SetType(cePacketToggleRetryInterface);
      SendToPeer(pcPacket, false);
#endif
    }
  }
  CPlayer* pcSelf = g_pcWorld->GetSelf();
  if (pcSelf->IsOnline()) {
    bool* pbMsg = PEER_MSG(bool, pcSelf);
    *pbMsg = bOn;
    if (bOn)
#if AOA_VERSION >= AOA_2_9_2
      SendRetry(&pcSelf->GetPeer()->m_cServer, sizeof(bool),
                cePacketToggleRetryInterface, 0u, false);
    else {
      SendToPeer(&pcSelf->GetPeer()->m_cServer, sizeof(bool),
                 cePacketToggleRetryInterface, false);
#else
      SendRetry(&pcSelf->m_pcNet->m_cServer, sizeof(bool),
                cePacketToggleRetryInterface, 0u, false);
    else {
      SendToPeer(&pcSelf->m_pcNet->m_cServer, sizeof(bool),
                 cePacketToggleRetryInterface, false);
#endif
      *pbMsg = false;
      SendToPeer(&pcSelf->m_pcNet->m_cServer, sizeof(bool),
                 cePacketToggleRetryInterface, false);
      *pbMsg = false;
      SendToPeer(&pcSelf->m_pcNet->m_cServer, sizeof(bool),
                 cePacketToggleRetryInterface, false);
    }
  }
}

#if AOA_VERSION < AOA_2_9_2
// FUNCTION: AOA_2_8_0 0x4889B0
// ?ReceiveExtraPacket@CAOAComm@@UAEXXZ
void CAOAComm::ReceiveExtraPacket() {
  g_cLog.Printf("No extra packet handler");
}
#endif

// FUNCTION: AOA_2_8_0 0x4889D0
void CAOAComm::SetServerHost(const char* pcHost) {
  m_bHostSet = true;
  strcpy(m_acServerHost, pcHost);
}

// Fills the offline arena: a flag for each fight, and two pairs of guards.
// 2.9.2 only logs.
// FUNCTION: AOA_2_8_0 0x488A10
// ?RunOffline@CAOAComm@@QAEXXZ
void CAOAComm::RunOffline() {
#if AOA_VERSION >= AOA_2_9_2
  g_cLog.Printf("loading AI flags");
#else
  long lInterval;
  CGameShip* pcRing;
  for (int i = 0; g_asFlags[i].m_szName[0] != '~'; i++) {
    SLoadObject sObject;
    memset(&sObject, 0, sizeof(sObject));
    strcpy(sObject.m_szVesselName, "BotFlag");
    strcpy(sObject.m_szDataBaseName, OBJECT_DATABASE_FILE);
    sObject.m_dwNetId = 0u;
    sObject.m_dwLifeTime = 0u;
    strcpy(sObject.m_szName, g_asFlags[i].m_szName);
    sObject.m_fX = g_asFlags[i].m_vPos.x;
    sObject.m_fY = g_asFlags[i].m_vPos.y;
    sObject.m_fZ = g_asFlags[i].m_vPos.z;
    sObject.m_vGateExit.x = 0.0f;
    sObject.m_vGateExit.y = 0.0f;
    sObject.m_vGateExit.z = 0.0f;
    sObject.m_dwTeamTag = 0u;
    sObject.m_ucOwnTeamSlot = DISPSLOT_UNFRIENDLY;
    sObject.m_ucOtherTeamSlot = DISPSLOT_UNFRIENDLY;
    sObject.m_iTerrainType = TERRAIN_FLAG;
    g_pcWorld->LoadObject(&sObject);
  }
  g_pcWorld->m_pcParams->GetValue("SPAWNAISEVERY", &lInterval);
  pcRing = g_pcWorld->FindObjectByName("NavRing1");
  if (pcRing != NULL) {
    g_pcWorld->m_pcSpawnHdlr->Add(pcRing, "Guard1 [bot]", "Grathven",
                                  GUARD1_POS, lInterval);
    g_pcWorld->m_pcSpawnHdlr->Add(pcRing, "Guard2 [bot]", "Grathven",
                                  GUARD2_POS, lInterval);
  }
  pcRing = g_pcWorld->FindObjectByName("NavRing2");
  if (pcRing != NULL) {
    g_pcWorld->m_pcSpawnHdlr->Add(pcRing, "Guard3 [bot]", "Vasa Chovo",
                                  GUARD3_POS, lInterval);
    g_pcWorld->m_pcSpawnHdlr->Add(pcRing, "Guard4 [bot]", "Vasa Chovo",
                                  GUARD4_POS, lInterval);
  } else
    g_cLog.Printf("Nav2 not found");
#endif
}

// FUNCTION: AOA_2_8_0 0x488C70
void CAOAComm::BeginConnect() { while (RecvPacket(m_hSocket, &m_cPeer)); }

// FUNCTION: AOA_2_8_0 0x488CB0
void CAOAComm::EndConnect() {
  while (RecvPacket(m_hSocket, &m_cPeer));
  m_bConnecting = false;
}

// FUNCTION: AOA_2_8_0 0x488CF0
// ?RetryMessages@CAOAComm@@QAEXXZ
void CAOAComm::RetryMessages() {
  if (m_psRetries == NULL) return;
  m_cRetryMutex.Lock();
  SPacketRetry* psRetry;
restart:
  psRetry = GetRetries();
  if (psRetry != NULL) {
    do {
      if (!(psRetry->m_bAlways ||
            g_pcWorld->m_acSelf[psRetry->m_ucSelf].IsOnline())) {
        RemoveRetry(psRetry->m_dwId);
        goto restart;
      }
      if (g_pcWorld->m_acSelf[psRetry->m_ucSelf].m_bRetries)
        SendToPeer(psRetry->m_pcPacket, true);
      psRetry = psRetry->m_psNext;
    } while (psRetry != NULL);
  }
  m_cRetryMutex.Unlock();
}

// The messages that Poll handles itself.
inline void CAOAComm::SendConfirm(CSockAddr* pcPacket, DWORD dwId) {
  *(DWORD*)pcPacket->m_abData = dwId;
  SendToPeer(pcPacket, sizeof(DWORD), cePacketMessageAck, false);
}

// Confirms to the sender of the packet that has just come in.
inline void CAOAComm::SendConfirm(DWORD dwId) {
  CSockAddr cPacket;
  cPacket.Set(inet_addr(m_cPeer.GetHost()), m_cPeer.GetPort());
  SendConfirm(&cPacket, dwId);
}

// The three constants of the rating formula.
inline void CAOAComm::ReceiveRatings() {
  SPacketRatingConstants* psMsg = (SPacketRatingConstants*)m_cPeer.m_abData;
  g_pcWorld->m_pcScores->SetRatingConstants(
      psMsg->m_fConstant1, psMsg->m_fConstant2, psMsg->m_fConstant3);
}

// A correction of one player's score.
inline void CAOAComm::ReceiveShiftScore() {
  SPacketShiftScore* psMsg = (SPacketShiftScore*)m_cPeer.m_abData;
  g_pcWorld->ShiftScore(psMsg->m_dwId, psMsg->m_lShift);
}

// Who killed whom.
inline void CAOAComm::ReceiveHaveDied() {
  SPacketObjectHasDied* psMsg = (SPacketObjectHasDied*)m_cPeer.m_abData;
  g_pcWorld->DoHaveDiedTrivia(psMsg->m_dwKilled, psMsg->m_dwKiller);
}

// How well electronic warfare works.
inline void CAOAComm::ReceiveEWEffect() {
  g_pcWorld->SetEWEffectiveness(
      ((SPacketEWEffectiveness*)m_cPeer.m_abData)->m_fEffectiveness);
  g_cLog.Printf("Set EW effectiveness to- %f", g_pcWorld->m_fEWEffectiveness);
}

// The server parameter MISSILEPREDICTFACTOR.
inline void CAOAComm::ReceiveMissilePredict() {
  g_pcWorld->SetMissilePredict(
      ((SPacketMissilePredictFactor*)m_cPeer.m_abData)->m_fFactor);
  g_cLog.Printf("Set Missile Predict Factor to- %f",
                g_pcWorld->m_fMissilePredict);
}

// How well countermeasures work.
inline void CAOAComm::ReceiveECMEffect() {
  g_pcWorld->SetECMEffectiveness(
      ((SPacketECMEffectiveness*)m_cPeer.m_abData)->m_fEffectiveness);
  g_cLog.Printf("Set ECM effectiveness to- %f", g_pcWorld->m_fECMEffectiveness);
}

// All these factors in one packet.
inline void CAOAComm::ReceiveMissileFactors() {
  SPacketSetECM* psMsg = (SPacketSetECM*)m_cPeer.m_abData;
  g_pcWorld->SetEWEffectiveness(psMsg->m_fEWEffectiveness);
  g_pcWorld->SetECMEffectiveness(psMsg->m_fECMEffectiveness);
  g_pcWorld->SetECMAccel(psMsg->m_fECMAccel);
  g_cLog.Printf("overall[%.2f] Missile[%.2f] Accel Factor[%.2f]",
                psMsg->m_fEWEffectiveness, psMsg->m_fECMEffectiveness,
                psMsg->m_fECMAccel);
}

// Wakes a group of turrets or puts it to sleep, and gives its team.
inline void CAOAComm::ReceiveTurretGroupStatus() {
  g_pcWorld->ProcessTurretGroupStatus(
      (SPacketTurretGroupStatus*)m_cPeer.m_abData);
}

// One entry of the list of players who ask to join.
inline void CAOAComm::ReceiveSolicitation() {
  g_pcWorld->AddSolicitation((SPacketPendingInvite*)m_cPeer.m_abData);
}

// One entry of the list of invitations.
inline void CAOAComm::ReceiveInvite() {
  g_pcWorld->AddInvite((SPacketPendingInvite*)m_cPeer.m_abData);
}

// Not expected any more.
inline void CAOAComm::ReceiveSquadRoster() {
  g_cLog.Printf("WARNING -- CAOAComm::ReceiveSquadRoster");
}

// A line of a remote log, handed to the listeners.
inline void CAOAComm::ReceiveRemoteXmit() {
  unsigned int i;
  SStationText* psMsg = (SStationText*)m_cPeer.m_abData;
  g_cLog.Printf("cePacketRemoteXmit data[%d] Enum[%d] [%s]",
                (WORD)psMsg->m_sValid,
                ((SStationText*)m_cPeer.m_abData)->m_iType,
                ((SStationText*)m_cPeer.m_abData)->m_acText);
  for (i = 0u; i < m_cListeners.GetCount(); i++)
    m_cListeners[i]->ReceiveRemoteLogData(psMsg, m_pcSender->m_pcPlayer);
}

// Turns the protection from damage on or off.
inline void CAOAComm::ReceiveToggleInvulnerable() {
  g_pcWorld->ToggleInvulnerable();
}

// A squad has another leader.
inline void CAOAComm::ReceiveNewSquadLeader() {
  g_pcWorld->SetNewSquadLeader((SNewSquadLeader*)m_cPeer.m_abData);
}

// Whether an object is held in its zone.
inline void CAOAComm::ReceiveHeldInZone() {
  g_pcWorld->SetHeldInZone((SHeldInZone*)m_cPeer.m_abData);
}

// A list of objects to remove.
inline void CAOAComm::ReceiveRemoveObjects() {
  g_pcWorld->RemoveObjects(((SRemoveObjects*)m_cPeer.m_abData)->m_adwIds);
}

// A text that the station shows in a box.
inline void CAOAComm::ReceiveMessageBox() {
  unsigned int i;
  for (i = 0u; i < m_cChatListeners.GetCount(); i++)
    m_cChatListeners[i]->StationMessageBox((char*)m_cPeer.m_abData);
}

// The server does not know the handle.
inline void CAOAComm::ReceiveHandleMissing() {
  unsigned int i;
  for (i = 0u; i < m_cChatListeners.GetCount(); i++)
    m_cChatListeners[i]->OnHandleMissing(
        ((SAttachHandle*)m_cPeer.m_abData)->m_acHandle,
        ((SAttachHandle*)m_cPeer.m_abData)->m_acPassword);
}

// Whether packets to this sender are repeated until they are confirmed.
inline void CAOAComm::ReceiveToggleRetryInterface() {
  SToggleRetries* psMsg = (SToggleRetries*)m_cPeer.m_abData;
  m_pcSender->m_bRetries = psMsg->m_byOn;
  g_cLog.Printf("CAOAComm::ReceiveToggleRetryInterface [%s]:[%s]",
                m_pcSender->m_szName, psMsg->m_byOn ? "ENABLED" : "DISABLED");
}

// The name of a tune to load.
inline void CAOAComm::ReceiveLoadTune() {
  g_cLog.Printf("CAOAComm::ReceiveLoadTune()");
  char* pcFile = (char*)m_cPeer.m_abData;
  pcFile[TEXT_LEN] = '\0';
  g_pcWorld->LoadTune(pcFile);
}

// FUNCTION: AOA_2_8_0 0x488E40
// ?Poll@CAOAComm@@UAEXXZ
void CAOAComm::Poll() {
  m_cReceiveMutex.Unlock();
  m_cReceiveMutex.Lock();
  while (RecvPacket(m_hSocket, &m_cPeer)) {
    if (!m_bAcceptPackets) continue;
    g_pcWorld->GetSelf()->m_pcNet->m_cServer.AddRecv(m_uLastRecvSize);
    if (IsBanned(m_cPeer.GetAddr())) {
      g_cLog.Printf("!!Received from BANNED [%s]", m_cPeer.GetHost());
      continue;
    }
    bool bRetried = false;
    BYTE ucFrom;
    // A packet that is sent until it is confirmed: a trailer with its real type
    // and a number stands behind it. Confirm it, and skip it when it has been
    // here before
    if (m_cPeer.m_cTrailer.m_byType == cePacketRetry) {
      ucFrom = GetWhoSentServer(&m_cPeer);
      if (ucFrom != SELF_NO_ONE) {
        m_cPeer.SetSize(m_cPeer.m_uSize - sizeof(SRetryTrailer));
        m_cPeer.SetType(
            ((SRetryTrailer*)&m_cPeer.m_abData[m_cPeer.m_uSize])->m_byType);
        DWORD dwId =
            ((SRetryTrailer*)&m_cPeer.m_abData[m_cPeer.m_uSize])->m_dwId;
        SendConfirm(dwId);
        bRetried = true;
        if (!m_pcSender->m_pcRetryIds->Add(dwId)) continue;
      }
    } else
      ucFrom = GetWhoSentServer(&m_cPeer);
    if (ucFrom == SELF_NO_ONE) {
      g_cLog.Printf("!!Received [%d] from NO ONE [%s:%d]",
                    m_cPeer.m_cTrailer.m_byType, m_cPeer.GetHost(),
                    m_cPeer.GetPort());
      continue;
    }
    m_pcSender->m_pcNet->Touch();
    switch (m_cPeer.m_cTrailer.m_byType) {
      case cePacketMessageAck:
        m_cRetryMutex.Lock();
        RemoveRetry(((SPacketMessageAck*)m_cPeer.m_abData)->m_dwId);
        m_cRetryMutex.Unlock();
        OnPacketConfirmed();
        break;
      case cePacketPong:
        ReceivePing();
        break;
      case cePacketPing:
        BouncePing();
        break;
      case cePacketRatingConstants:
        ReceiveRatings();
        break;
      case cePacketShiftScore:
        ReceiveShiftScore();
        break;
      case cePacketObjectHasDied:
        ReceiveHaveDied();
        break;
      case cePacketEWEffectiveness:
        ReceiveEWEffect();
        break;
      case cePacketMissilePredictFactor:
        ReceiveMissilePredict();
        break;
      case cePacketECMEffectiveness:
        ReceiveECMEffect();
        break;
      case cePacketSetECM:
        ReceiveMissileFactors();
        break;
      case cePacketTurretGroupStatus:
        ReceiveTurretGroupStatus();
        break;
      case cePacketPendingSolicitation:
        ReceiveSolicitation();
        break;
      case cePacketPendingInvite:
        ReceiveInvite();
        break;
      case cePacketSquadRoster:
        ReceiveSquadRoster();
        break;
      case cePacketRemoteXmit:
        ReceiveRemoteXmit();
        break;
      case cePacketToggleNodam:
        ReceiveToggleInvulnerable();
        break;
      case cePacketNewSquadLeader:
        ReceiveNewSquadLeader();
        break;
      case cePacketHeldInZone:
        ReceiveHeldInZone();
        break;
      case cePacketRemoveObjects:
        ReceiveRemoveObjects();
        break;
      case cePacketStationChat:
        ReceiveStationChat();
        break;
      case cePacketMessageBox:
        ReceiveMessageBox();
        break;
      case cePacketHandleMissing:
        ReceiveHandleMissing();
        break;
      case cePacketToggleRetryInterface:
        ReceiveToggleRetryInterface();
        break;
      case cePacketLoadTune:
        ReceiveLoadTune();
        break;
      default:
        ReceiveExtraPacket();
        break;
    }
    if (bRetried) OnRetriedPacket();
  }
}

// FUNCTION: AOA_2_8_0 0x4895A0
// ?SendToPeer@CAOAComm@@QAEXPAVCSockAddr@@IE_N@Z
void CAOAComm::SendToPeer(CSockAddr* pcPacket, unsigned int uSize, BYTE byType,
                          bool bKeepBody) {
  pcPacket->SetSize(uSize);
  pcPacket->SetType(byType);
  SendToPeer(pcPacket, bKeepBody);
}

// FUNCTION: AOA_2_8_0 0x489610
void CAOAComm::SendIHaveDied(DWORD dwKiller) {
  if (!g_pcWorld->GetSelf()->IsOnline()) {
    g_cLog.Printf("CAOAComm::SendIHaveDied offline");
    return;
  }
  memset(PEER_MSG(DWORD, g_pcWorld->GetSelf()), 0, sizeof(DWORD));
  *PEER_MSG(DWORD, g_pcWorld->GetSelf()) = dwKiller;
  SendRetry(&g_pcWorld->GetSelf()->m_pcNet->m_cServer, sizeof(DWORD),
            cePacketIHaveDied, 0u, false);
}

// FUNCTION: AOA_2_8_0 0x4896A0
void CAOAComm::SendHitFlag(BYTE ucSelf, DWORD dwFlag, BYTE bSameTeam,
                           DWORD dwHolder) {
  CPlayer* pcSelf = &g_pcWorld->m_acSelf[ucSelf];
  if (pcSelf->m_pcNet == NULL) {
    g_cLog.Printf("WARNING ::SendHitFlag NULL Peer");
    return;
  }
  if (!pcSelf->IsOnline()) {
    g_cLog.Printf("WARNING ::SendHitFlag Not Conected");
    return;
  }
  CSockAddr* pcPacket = &pcSelf->m_pcNet->m_cServer;
  SPacketHitFlag* psMsg = (SPacketHitFlag*)pcPacket->m_abData;
  psMsg->m_dwFlagId = dwFlag;
  psMsg->m_bSameTeam = bSameTeam;
  psMsg->m_dwHolder = dwHolder;
  SendRetry(pcPacket, sizeof(SPacketHitFlag), cePacketHitFlag, 0u, false);
}

// FUNCTION: AOA_2_8_0 0x489750
void CAOAComm::BouncePing() {
  // P is named in the warning below
  SPing* P = (SPing*)m_cPeer.m_abData;
  if (m_pcSender->m_pcNet == NULL) {
    m_dwUnusedC = 0u;
    m_dwUnusedD = 0u;
    P->m_wReservedB = 0u;
    P->m_wReservedA = 0u;
  }
  P->ubPlayer = (BYTE)g_pcWorld->GetSelf()->m_dwNetId;
  CPlayer* pcSelf = &g_pcWorld->m_acSelf[m_bySender];
  if (pcSelf->m_pcNet == NULL)
    g_cLog.Printf(
        "WARNING ::BouncePing tried to set history on a NULL sPing struct! "
        "last:[%d] P->ubPlayer[%d]",
        m_bySender, P->ubPlayer);
  else if (pcSelf->IsOnline())
    pcSelf->m_pcNet->m_cPings.Add(P->m_wPing);
  SendToPeer(&m_cPeer, sizeof(SPing), cePacketPong, false);
}

// Stops the ships nobody has told anything about for a while.
// FUNCTION: AOA_2_8_0 0x489860
void CAOAComm::ZeroOutOfRange() {
  if (!g_pcWorld->GetSelf()->IsOnline()) return;
  DWORD dwNow = g_pcTime->m_dwNow;
  for (unsigned int i = 1u; i < g_pcWorld->m_ucMaxPlayers; i++) {
    CPlayer* pcSelf = &g_pcWorld->m_acSelf[i];
    if (pcSelf->m_bActive && pcSelf->m_sState.m_dwControlsEnd < dwNow) {
      pcSelf->m_sState.m_vAccel.x = 0.0f;
      pcSelf->m_sState.m_vAccel.y = 0.0f;
      pcSelf->m_sState.m_vAccel.z = 0.0f;
      pcSelf->m_sState.m_vVelocity.x = 0.0f;
      pcSelf->m_sState.m_vVelocity.y = 0.0f;
      pcSelf->m_sState.m_vVelocity.z = 0.0f;
      pcSelf->m_sState.m_fSpeed = 0.0f;
      pcSelf->m_sState.m_dwControls = 0u;
    }
  }
}

// FUNCTION: AOA_2_8_0 0x489900
void CAOAComm::ReceivePing() {
  SPing* psPing = (SPing*)m_cPeer.m_abData;
  CGameNet* pcPeer = g_pcWorld->m_acSelf[psPing->ubPlayer].m_pcNet;
  if (pcPeer == NULL) {
    g_cLog.Printf(
        "!!!!!!! WARNING: BouncePing tried to set history on a NULL sPing "
        "struct! last:[%d] psPing->ubPlayer[%d]",
        m_bySender, psPing->ubPlayer);
    return;
  }
  if (!g_pcWorld->m_acSelf[psPing->ubPlayer].IsOnline()) {
    g_cLog.Printf("Received a ping from %d but they're not connected!?",
                  psPing->ubPlayer);
    return;
  }
  pcPeer->m_cPings.m_bUnusedB = true;
  pcPeer->m_cPings.Add(g_pcTime->m_dwNow - psPing->m_dwTime);
  pcPeer->m_cPings.m_bUnusedA = false;
}

// FUNCTION: AOA_2_8_0 0x4899A0
void CAOAComm::SetTimeout(DWORD dwMs) {
  m_dwTimeout = g_pcTime->m_dwNow + dwMs;
  m_dwNextConnectTry = 0u;
}

// FUNCTION: AOA_2_8_0 0x4899D0
int CAOAComm::SendConnectRequest(CGamePlayer* pLogin, CSockAddr* pAddr,
                                 char cWithAccount) {
  if (g_pcTime->Now() > m_dwTimeout) {
    m_bConnecting = false;
    return CONNECT_TIMEOUT;
  }
  if (g_pcTime->m_dwNow < m_dwNextConnectTry) return m_iState;
  m_dwNextConnectTry = g_pcTime->m_dwNow + CONNECT_RETRY_TIME;
  SConnectReq* psMsg = (SConnectReq*)pAddr->m_abData;
  memset(psMsg, 0, sizeof(*psMsg));
  psMsg->m_cPlayer = *pLogin;
  psMsg->m_byType = 0u;
  m_bConnecting = true;
  psMsg->m_iMajor = g_iVersionMajor;
  psMsg->m_iMinor = g_iVersionMinor;
  psMsg->m_iBuild = g_iVersionBuild;
  psMsg->m_bWithAccount = cWithAccount != 0;
  g_cLog.Printf("CAOAComm::SendConnectRequest to %s:%d", pAddr->GetHost(),
                pAddr->GetPort());
  SendToPeer(pAddr, sizeof(SConnectReq), cePacketConnectReq, false);
  return CONNECT_PENDING;
}

// FUNCTION: AOA_2_8_0 0x489B00
void CAOAComm::SendRemoteCommand(const char* pcCommand, const char* pcPassword,
                                 BYTE ucTo) {
  char acCommand[CHAT_TEXT_LEN];
  strcpy(acCommand, pcCommand);
  strcat(acCommand, pcPassword);
  SPacketMessage sMsg;
  g_cLog.Printf("sending [%s] to %d as remote command", acCommand, ucTo);
  strcpy(sMsg.m_acText, acCommand);
  sMsg.m_ucFrom = (BYTE)g_pcWorld->GetSelf()->m_dwNetId;
  sMsg.m_wFlags = MESSAGE_SERVER;
  SendChatLine(&sMsg, 0u);
}

// FUNCTION: AOA_2_8_0 0x489C80
// ?SendCollisionKtx@CAOAComm@@QAEXEKKPBU_D3DVECTOR@@@Z
void CAOAComm::SendCollisionKtx(BYTE ucSelf, DWORD dwNetIdS, DWORD dwNetIdT,
                                const D3DVECTOR* pvVelocity) {
  if (g_pcWorld->m_acSelf[ucSelf].m_pcNet == NULL) {
    g_cLog.Printf("WARNING: CAOAComm::SendCollisionKtx peer %d not valid",
                  ucSelf);
    return;
  }
  CSockAddr* pcPacket = &g_pcWorld->m_acSelf[ucSelf].m_pcNet->m_cServer;
  SPacketCollisionKtx* psMsg = (SPacketCollisionKtx*)pcPacket->m_abData;
  psMsg->m_dwId = dwNetIdS;
  psMsg->uTagT = dwNetIdT;
  psMsg->m_vVelocity.x = pvVelocity->x;
  psMsg->m_vVelocity.y = pvVelocity->y;
  psMsg->m_vVelocity.z = pvVelocity->z;
  SendRetry(pcPacket, sizeof(SPacketCollisionKtx), cePacketCollisionKtx, ucSelf,
            false);
}

// FUNCTION: AOA_2_8_0 0x489D10
void CAOAComm::SendImQuitting(BYTE ucSelf, int iReason) {
  g_cLog.Printf("NORMAL ::SendImQuitting sent friendly quit message [%d]",
                iReason);
  CPlayer* pcSelf = &g_pcWorld->m_acSelf[ucSelf];
  if (pcSelf->m_pcNet == NULL) {
    g_cLog.Printf("WARNING ::SendImQuitting NULL Peer");
    return;
  }
  if (!pcSelf->IsOnline()) {
    g_cLog.Printf("WARNING ::SendImQuitting Not Conected");
    return;
  }
  CSockAddr* pcPacket = &pcSelf->m_pcNet->m_cServer;
  BYTE* pucMsg = pcPacket->m_abData;
  *pucMsg = (BYTE)iReason;
  SendToPeer(pcPacket, sizeof(BYTE), cePacketImQuitting, false);
  *pucMsg = (BYTE)iReason;
  SendToPeer(pcPacket, sizeof(BYTE), cePacketImQuitting, false);
  *pucMsg = (BYTE)iReason;
  SendToPeer(pcPacket, sizeof(BYTE), cePacketImQuitting, false);
  pcPacket = m_pcPeerAddr;
  if (pcPacket == NULL) {
    g_cLog.Printf("CAOAComm::SendImQuitting station packet NULL");
    return;
  }
  pucMsg = pcPacket->m_abData;
  *pucMsg = (BYTE)iReason;
  SendToPeer(m_pcPeerAddr, sizeof(BYTE), cePacketImQuitting, false);
  *pucMsg = (BYTE)iReason;
  SendToPeer(m_pcPeerAddr, sizeof(BYTE), cePacketImQuitting, false);
  *pucMsg = (BYTE)iReason;
  SendToPeer(m_pcPeerAddr, sizeof(BYTE), cePacketImQuitting, false);
}

// FUNCTION: AOA_2_8_0 0x489FD0
void CAOAComm::SendEmitSound(BYTE ucSelf, DWORD dwNetId,
                             unsigned short usSound) {
  CPlayer* pcSelf = &g_pcWorld->m_acSelf[ucSelf];
  if (pcSelf->m_pcNet == NULL) {
    g_cLog.Printf("WARNING ::SendEmitSound NULL Peer");
    return;
  }
  if (!pcSelf->IsOnline()) {
    g_cLog.Printf("WARNING ::SendEmitSound Not Connected");
    return;
  }
  CSockAddr* pcPacket = &pcSelf->m_pcNet->m_cServer;
  SPacketEmitSound* psMsg = (SPacketEmitSound*)pcPacket->m_abData;
  psMsg->m_usSound = usSound;
  psMsg->m_dwNetId = dwNetId;
  SendRetry(pcPacket, sizeof(SPacketEmitSound), cePacketEmitSound, ucSelf,
            false);
}

// FUNCTION: AOA_2_8_0 0x48A080
void CAOAComm::SendDisableObject(BYTE ucSelf, unsigned short usId,
                                 long lMillis) {
  CPlayer* pcPlayer = &g_pcWorld->m_acSelf[ucSelf];
  if (pcPlayer == NULL) {
    g_cLog.Printf("PANIC -- CAOAComm::SendDisableObject null pcPlayer [%d]",
                  ucSelf);
    return;
  }
  if (pcPlayer->m_pcNet != NULL && pcPlayer->IsOnline()) {
    CSockAddr* pcPacket = &pcPlayer->m_pcNet->m_cServer;
    SPacketDisableObject* psMsg = (SPacketDisableObject*)pcPacket->m_abData;
    psMsg->m_usId = usId;
    psMsg->m_lMillis = lMillis;
    SendRetry(pcPacket, sizeof(SPacketDisableObject), cePacketDisableObject,
              ucSelf, false);
  }
}

// FUNCTION: AOA_2_8_0 0x48A120
void CAOAComm::SendGetSquadRecord(DWORD dwSquad) {
  if (m_pcPeerAddr == NULL) {
    g_cLog.Printf(
        "WARNING CAOAComm::SendGetSquadRecord for [%d] but station packet is "
        "null",
        dwSquad);
    return;
  }
  SSquadQuery* psQuery = m_cSquadQueries.GetFirst();
  while (psQuery != NULL) {
    if (psQuery->m_dwSquad == dwSquad) return;
    psQuery = m_cSquadQueries.GetNext();
  }
  psQuery = new SSquadQuery;
  memset(psQuery, 0, sizeof(*psQuery));
  psQuery->m_dwSquad = dwSquad;
  m_cSquadQueries.Add(psQuery);
  delete psQuery;
  SPacketSquadCommand* psMsg = STATION_MSG(SPacketSquadCommand);
  memset(psMsg, 0, sizeof(*psMsg));
  psMsg->m_dwRequest = ++m_dwLastRequest;
  psMsg->m_cCommand = SQUAD_GET_RECORD;
  psMsg->m_dwSquad = dwSquad;
  SendRetry(m_pcPeerAddr, sizeof(SPacketSquadCommand), cePacketSquadCommand, 0u,
            true);
}

// FUNCTION: AOA_2_8_0 0x48A220
void CAOAComm::SendInviteToSquad(const char* pcHandle, const char* pcSquad) {
  if (m_pcPeerAddr == NULL) {
    g_cLog.Printf("WARNING CAOAComm::SendInviteToSquad station packet is null");
    return;
  }
  SPacketSquadCommand* psMsg = STATION_MSG(SPacketSquadCommand);
  memset(psMsg, 0, sizeof(*psMsg));
  psMsg->m_dwRequest = ++m_dwLastRequest;
  psMsg->m_cCommand = SQUAD_INVITE;
  strcpy(psMsg->m_acHandle, pcHandle);
  strcpy(psMsg->m_acSquad, pcSquad);
  SendRetry(m_pcPeerAddr, sizeof(SPacketSquadCommand), cePacketSquadCommand, 0u,
            true);
}

// FUNCTION: AOA_2_8_0 0x48A2E0
void CAOAComm::SendUnInviteToSquad(const char* pcHandle, const char* pcSquad) {
  if (m_pcPeerAddr == NULL) {
    g_cLog.Printf(
        "WARNING CAOAComm::SendUnInviteToSquad station packet is null");
    return;
  }
  SPacketSquadCommand* psMsg = STATION_MSG(SPacketSquadCommand);
  memset(psMsg, 0, sizeof(*psMsg));
  psMsg->m_dwRequest = ++m_dwLastRequest;
  psMsg->m_cCommand = SQUAD_UNINVITE;
  strcpy(psMsg->m_acHandle, pcHandle);
  strcpy(psMsg->m_acSquad, pcSquad);
  SendRetry(m_pcPeerAddr, sizeof(SPacketSquadCommand), cePacketSquadCommand, 0u,
            true);
}

// FUNCTION: AOA_2_8_0 0x48A3A0
void CAOAComm::SendAcceptInvitation(const char* pcHandle, const char* pcSquad) {
  if (m_pcPeerAddr == NULL) {
    g_cLog.Printf(
        "WARNING CAOAComm::SendAcceptInvitation station packet is null");
    return;
  }
  SPacketSquadCommand* psMsg = STATION_MSG(SPacketSquadCommand);
  memset(psMsg, 0, sizeof(*psMsg));
  psMsg->m_dwRequest = ++m_dwLastRequest;
  psMsg->m_cCommand = SQUAD_ACCEPT;
  strcpy(psMsg->m_acHandle, pcHandle);
  strcpy(psMsg->m_acSquad, pcSquad);
  SendRetry(m_pcPeerAddr, sizeof(SPacketSquadCommand), cePacketSquadCommand, 0u,
            true);
}

// FUNCTION: AOA_2_8_0 0x48A460
void CAOAComm::SendAcceptSolicitation(const char* pcHandle,
                                      const char* pcSquad) {
  if (m_pcPeerAddr == NULL) {
    g_cLog.Printf(
        "WARNING CAOAComm::SendAcceptInvitation station packet is null");
    return;
  }
  SPacketSquadCommand* psMsg = STATION_MSG(SPacketSquadCommand);
  memset(psMsg, 0, sizeof(*psMsg));
  psMsg->m_dwRequest = ++m_dwLastRequest;
  psMsg->m_cCommand = SQUAD_ACCEPT_SOLICIT;
  strcpy(psMsg->m_acHandle, pcHandle);
  strcpy(psMsg->m_acSquad, pcSquad);
  SendRetry(m_pcPeerAddr, sizeof(SPacketSquadCommand), cePacketSquadCommand, 0u,
            true);
}

// FUNCTION: AOA_2_8_0 0x48A520
void CAOAComm::SetSquadLeader(const char* pcHandle, const char* pcSquad) {
  if (m_pcPeerAddr == NULL) {
    g_cLog.Printf("WARNING CAOAComm::SetSquadLeader station packet is null");
    return;
  }
  SPacketSquadCommand* psMsg = STATION_MSG(SPacketSquadCommand);
  memset(psMsg, 0, sizeof(*psMsg));
  psMsg->m_dwRequest = ++m_dwLastRequest;
  psMsg->m_cCommand = SQUAD_SET_LEADER;
  strcpy(psMsg->m_acHandle, pcHandle);
  strcpy(psMsg->m_acSquad, pcSquad);
  SendRetry(m_pcPeerAddr, sizeof(SPacketSquadCommand), cePacketSquadCommand, 0u,
            true);
}

// FUNCTION: AOA_2_8_0 0x48A5E0
void CAOAComm::SendCreateSquad(SPacketSquadCommand* psRequest) {
  if (m_pcPeerAddr == NULL) {
    g_cLog.Printf("WARNING CAOAComm::SetSquadLeader station packet is null");
    return;
  }
  SPacketSquadCommand* psMsg = STATION_MSG(SPacketSquadCommand);
  *psMsg = *psRequest;
  psMsg->m_dwRequest = ++m_dwLastRequest;
  psMsg->m_cCommand = SQUAD_CREATE;
  SendRetry(m_pcPeerAddr, sizeof(SPacketSquadCommand), cePacketSquadCommand, 0u,
            true);
}

// FUNCTION: AOA_2_8_0 0x48A650
void CAOAComm::SendPurgeSquad(const char* pcSquad) {
  if (m_pcPeerAddr == NULL) {
    g_cLog.Printf("WARNING CAOAComm::SendPurgeSquad station packet is null");
    return;
  }
  SPacketSquadCommand* psMsg = STATION_MSG(SPacketSquadCommand);
  memset(psMsg, 0, sizeof(*psMsg));
  psMsg->m_dwRequest = ++m_dwLastRequest;
  psMsg->m_cCommand = SQUAD_PURGE;
  strcpy(psMsg->m_acHandle, pcSquad);
  SendRetry(m_pcPeerAddr, sizeof(SPacketSquadCommand), cePacketSquadCommand, 0u,
            true);
}

// FUNCTION: AOA_2_8_0 0x48A6F0
void CAOAComm::SendRetireSquad(const char* pcSquad) {
  if (m_pcPeerAddr == NULL) {
    g_cLog.Printf("WARNING CAOAComm::SendRetireSquad station packet is null");
    return;
  }
  SPacketSquadCommand* psMsg = STATION_MSG(SPacketSquadCommand);
  memset(psMsg, 0, sizeof(*psMsg));
  psMsg->m_dwRequest = ++m_dwLastRequest;
  psMsg->m_cCommand = SQUAD_RETIRE;
  strcpy(psMsg->m_acHandle, pcSquad);
  SendRetry(m_pcPeerAddr, sizeof(SPacketSquadCommand), cePacketSquadCommand, 0u,
            true);
}

// FUNCTION: AOA_2_8_0 0x48A790
void CAOAComm::SendLeaveSquad(const char* pcHandle, const char* pcSquad) {
  if (m_pcPeerAddr == NULL) {
    g_cLog.Printf("WARNING CAOAComm::SendLeaveSquad station packet is null");
    return;
  }
  SPacketSquadCommand* psMsg = STATION_MSG(SPacketSquadCommand);
  memset(psMsg, 0, sizeof(*psMsg));
  psMsg->m_dwRequest = ++m_dwLastRequest;
  psMsg->m_cCommand = SQUAD_LEAVE;
  strcpy(psMsg->m_acHandle, pcHandle);
  strcpy(psMsg->m_acSquad, pcSquad);
  SendRetry(m_pcPeerAddr, sizeof(SPacketSquadCommand), cePacketSquadCommand, 0u,
            true);
}

// FUNCTION: AOA_2_8_0 0x48A850
void CAOAComm::SendRemovePlayerFromSquad(const char* pcHandle,
                                         const char* pcSquad) {
  if (m_pcPeerAddr == NULL) {
    g_cLog.Printf(
        "WARNING CAOAComm::SendRemovePlayerFromSquad station packet is null");
    return;
  }
  SPacketSquadCommand* psMsg = STATION_MSG(SPacketSquadCommand);
  memset(psMsg, 0, sizeof(*psMsg));
  psMsg->m_dwRequest = ++m_dwLastRequest;
  psMsg->m_cCommand = SQUAD_REMOVE_PLAYER;
  strcpy(psMsg->m_acHandle, pcHandle);
  strcpy(psMsg->m_acSquad, pcSquad);
  SendRetry(m_pcPeerAddr, sizeof(SPacketSquadCommand), cePacketSquadCommand, 0u,
            true);
}

// FUNCTION: AOA_2_8_0 0x48A910
void CAOAComm::SendSolicitInvitation(const char* pcHandle,
                                     const char* pcSquad) {
  if (m_pcPeerAddr == NULL) {
    g_cLog.Printf(
        "WARNING CAOAComm::SendSolicitInvitation station packet is null");
    return;
  }
  SPacketSquadCommand* psMsg = STATION_MSG(SPacketSquadCommand);
  memset(psMsg, 0, sizeof(*psMsg));
  psMsg->m_dwRequest = ++m_dwLastRequest;
  psMsg->m_cCommand = SQUAD_SOLICIT;
  strcpy(psMsg->m_acHandle, pcHandle);
  strcpy(psMsg->m_acSquad, pcSquad);
  SendRetry(m_pcPeerAddr, sizeof(SPacketSquadCommand), cePacketSquadCommand, 0u,
            true);
}

// FUNCTION: AOA_2_8_0 0x48A9D0
void CAOAComm::SendUnSolicitInvitation(const char* pcHandle,
                                       const char* pcSquad) {
  if (m_pcPeerAddr == NULL) {
    g_cLog.Printf(
        "WARNING CAOAComm::SendUnSolicitInvitation station packet is null");
    return;
  }
  SPacketSquadCommand* psMsg = STATION_MSG(SPacketSquadCommand);
  memset(psMsg, 0, sizeof(*psMsg));
  psMsg->m_dwRequest = ++m_dwLastRequest;
  psMsg->m_cCommand = SQUAD_UNSOLICIT;
  strcpy(psMsg->m_acHandle, pcHandle);
  strcpy(psMsg->m_acSquad, pcSquad);
  SendRetry(m_pcPeerAddr, sizeof(SPacketSquadCommand), cePacketSquadCommand, 0u,
            true);
}

// FUNCTION: AOA_2_8_0 0x48AA90
void CAOAComm::SendDenySolicitation(const char* pcHandle, const char* pcSquad) {
  if (m_pcPeerAddr == NULL) {
    g_cLog.Printf(
        "WARNING CAOAComm::SendDenySolicitation station packet is null");
    return;
  }
  SPacketSquadCommand* psMsg = STATION_MSG(SPacketSquadCommand);
  memset(psMsg, 0, sizeof(*psMsg));
  psMsg->m_dwRequest = ++m_dwLastRequest;
  psMsg->m_cCommand = SQUAD_DENY_SOLICIT;
  strcpy(psMsg->m_acHandle, pcHandle);
  strcpy(psMsg->m_acSquad, pcSquad);
  SendRetry(m_pcPeerAddr, sizeof(SPacketSquadCommand), cePacketSquadCommand, 0u,
            true);
}

// FUNCTION: AOA_2_8_0 0x48AB50
void CAOAComm::SendDenyAllSolicitations(const char* pcName) {
  if (m_pcPeerAddr == NULL) {
    g_cLog.Printf(
        "WARNING CAOAComm::SendRemovePlayerFromSquad station packet is null");
    return;
  }
  SPacketSquadCommand* psMsg = STATION_MSG(SPacketSquadCommand);
  memset(psMsg, 0, sizeof(*psMsg));
  psMsg->m_dwRequest = ++m_dwLastRequest;
  psMsg->m_cCommand = SQUAD_DENY_ALL_SOLICITS;
  strcpy(psMsg->m_acHandle, pcName);
  SendRetry(m_pcPeerAddr, sizeof(SPacketSquadCommand), cePacketSquadCommand, 0u,
            true);
}

// FUNCTION: AOA_2_8_0 0x48ABF0
void CAOAComm::SendUndenyAllSolicitations(const char* pcName) {
  if (m_pcPeerAddr == NULL) {
    g_cLog.Printf(
        "WARNING CAOAComm::SendRemovePlayerFromSquad station packet is null");
    return;
  }
  SPacketSquadCommand* psMsg = STATION_MSG(SPacketSquadCommand);
  memset(psMsg, 0, sizeof(*psMsg));
  psMsg->m_dwRequest = ++m_dwLastRequest;
  psMsg->m_cCommand = SQUAD_UNDENY_ALL_SOLICITS;
  strcpy(psMsg->m_acHandle, pcName);
  SendRetry(m_pcPeerAddr, sizeof(SPacketSquadCommand), cePacketSquadCommand, 0u,
            true);
}

// FUNCTION: AOA_2_8_0 0x48AC90
void CAOAComm::SendRequestSquadList(const char* pcName) {
  if (m_pcPeerAddr == NULL) {
    g_cLog.Printf(
        "WARNING CAOAComm::SendRequestSquadList station packet is null");
    return;
  }
  SPacketSquadCommand* psMsg = STATION_MSG(SPacketSquadCommand);
  memset(psMsg, 0, sizeof(*psMsg));
  psMsg->m_dwRequest = ++m_dwLastRequest;
  psMsg->m_cCommand = SQUAD_LIST;
  strcpy(psMsg->m_acHandle, pcName);
  SendRetry(m_pcPeerAddr, sizeof(SPacketSquadCommand), cePacketSquadCommand, 0u,
            true);
}

// FUNCTION: AOA_2_8_0 0x48AD30
void CAOAComm::SendRequestSearchOfPlayerName(const char* pcName) {
  if (m_pcPeerAddr == NULL) {
    g_cLog.Printf(
        "WARNING CAOAComm::SendRequestSearchOfPlayerName station packet is "
        "null");
    return;
  }
  SPacketSquadCommand* psMsg = STATION_MSG(SPacketSquadCommand);
  memset(psMsg, 0, sizeof(*psMsg));
  psMsg->m_dwRequest = ++m_dwLastRequest;
  psMsg->m_cCommand = SQUAD_SEARCH_PLAYER;
  strcpy(psMsg->m_acHandle, pcName);
  SendRetry(m_pcPeerAddr, sizeof(SPacketSquadCommand), cePacketSquadCommand, 0u,
            true);
}

// FUNCTION: AOA_2_8_0 0x48ADD0
#if AOA_VERSION >= AOA_2_8_2
void CAOAComm::SendChangeMySquad(const char* pcSquad) {
#else
void CAOAComm::SendChangeMySquad(const char* pcHandle, const char* pcSquad) {
#endif
  if (m_pcPeerAddr == NULL) {
    g_cLog.Printf("WARNING CAOAComm::SendChangeMySquad station packet is null");
    return;
  }
  SPacketSquadCommand* psMsg = STATION_MSG(SPacketSquadCommand);
  memset(psMsg, 0, sizeof(*psMsg));
  psMsg->m_dwRequest = ++m_dwLastRequest;
  psMsg->m_cCommand = SQUAD_CHANGE_MINE;
#if AOA_VERSION >= AOA_2_8_2
  strcpy(psMsg->m_acHandle, pcSquad);
#else
  strcpy(psMsg->m_acHandle, pcHandle);
  strcpy(psMsg->m_acSquad, pcSquad);
#endif
  SendRetry(m_pcPeerAddr, sizeof(SPacketSquadCommand), cePacketSquadCommand, 0u,
            true);
}

// FUNCTION: AOA_2_8_0 0x48AE90
void CAOAComm::SendRequestSearchOfSquadName(const char* pcName) {
  if (m_pcPeerAddr == NULL) {
    g_cLog.Printf(
        "WARNING CAOAComm::SendRequestSearchOfSquadName station packet is "
        "null");
    return;
  }
  SPacketSquadCommand* psMsg = STATION_MSG(SPacketSquadCommand);
  memset(psMsg, 0, sizeof(*psMsg));
  psMsg->m_dwRequest = ++m_dwLastRequest;
  psMsg->m_cCommand = SQUAD_SEARCH_SQUAD;
  strcpy(psMsg->m_acHandle, pcName);
  SendRetry(m_pcPeerAddr, sizeof(SPacketSquadCommand), cePacketSquadCommand, 0u,
            true);
}

// FUNCTION: AOA_2_8_0 0x48AF30
void CAOAComm::SendDeleteSquadMessage(DWORD dwId) {
  if (m_pcPeerAddr == NULL) {
    g_cLog.Printf(
        "WARNING CAOAComm::SendRequestSquadList station packet is null");
    return;
  }
  DWORD* pdwMsg = STATION_MSG(DWORD);
  memset(pdwMsg, 0, sizeof(*pdwMsg));
  *pdwMsg = dwId;
  SendRetry(m_pcPeerAddr, sizeof(DWORD), cePacketDeleteSquadMessage, 0u, true);
}

#if AOA_VERSION >= AOA_2_8_2
// FUNCTION: AOA_2_9_2 0x488410
// FUNCTION: AOA_2_8_2 0x48BAD0
// ?SendDeleteAllSquadMessages@CAOAComm@@QAEXXZ
void CAOAComm::SendDeleteAllSquadMessages() {
  if (m_pcPeerAddr == NULL) {
    g_cLog.Printf(
        "WARNING CAOAComm::SendRequestSquadList station packet is null");
    return;
  }
  DWORD* pdwMsg = STATION_MSG(DWORD);
  memset(pdwMsg, 0, sizeof(*pdwMsg));
  *pdwMsg = 0u;
  SendRetry(m_pcPeerAddr, sizeof(DWORD), cePacketDeleteAllSquadMessages, 0u,
            true);
}
#endif

// FUNCTION: AOA_2_8_0 0x48AF90
void CAOAComm::SendRequestSquadListByPlayer() {
  if (m_pcPeerAddr == NULL) {
    g_cLog.Printf(
        "WARNING CAOAComm::SendRequestSquadListByPlayer station packet is "
        "null");
    return;
  }
  SPacketSquadCommand* psMsg = STATION_MSG(SPacketSquadCommand);
  memset(psMsg, 0, sizeof(*psMsg));
  psMsg->m_dwRequest = ++m_dwLastRequest;
  psMsg->m_cCommand = SQUAD_LIST_BY_PLAYER;
  SendRetry(m_pcPeerAddr, sizeof(SPacketSquadCommand), cePacketSquadCommand, 0u,
            true);
}

#if AOA_VERSION >= AOA_2_8_2
// Accept the invitation or solicitation of a squad message, or turn it down.
// FUNCTION: AOA_2_9_2 0x4884D0
// FUNCTION: AOA_2_8_2 0x48BB90
// ?SendActOnSquadMOTD@CAOAComm@@QAEXK_N@Z
void CAOAComm::SendActOnSquadMOTD(DWORD dwId, bool bAccept) {
  if (m_pcPeerAddr == NULL) {
    g_cLog.Printf(
        "WARNING CAOAComm::SendActOnSquadMOTD station packet is null");
    return;
  }
  SActOnSquadMessage* psMsg = STATION_MSG(SActOnSquadMessage);
  memset(psMsg, 0, sizeof(*psMsg));
  psMsg->m_dwId = dwId;
  psMsg->m_bAccept = bAccept != 0;
  SendRetry(m_pcPeerAddr, sizeof(SActOnSquadMessage), cePacketActOnSquadMessage,
            0u, true);
}
#endif

// FUNCTION: AOA_2_8_0 0x48B000
void CAOAComm::SendProposeSquadTreaty(const char* pcSquad, char* pcOther,
                                      int iKind) {
  if (m_pcPeerAddr == NULL) {
    g_cLog.Printf(
        "WARNING CAOAComm::SendProposeSquadTreaty station packet is null");
    return;
  }
  SPacketSquadCommand* psMsg = STATION_MSG(SPacketSquadCommand);
  memset(psMsg, 0, sizeof(*psMsg));
  psMsg->m_dwRequest = ++m_dwLastRequest;
  psMsg->m_cCommand = SQUAD_TREATY_PROPOSE;
  strcpy(psMsg->m_acHandle, pcSquad);
  strcpy(psMsg->m_acSquad, pcOther);
  psMsg->m_iKind = iKind;
  SendRetry(m_pcPeerAddr, sizeof(SPacketSquadCommand), cePacketSquadCommand, 0u,
            true);
}

// FUNCTION: AOA_2_8_0 0x48B0D0
void CAOAComm::SendAcceptSquadTreaty(const char* pcSquad, char* pcOther,
                                     int iKind) {
  if (m_pcPeerAddr == NULL) {
    g_cLog.Printf(
        "WARNING CAOAComm::SendProposeSquadTreaty station packet is null");
    return;
  }
  SPacketSquadCommand* psMsg = STATION_MSG(SPacketSquadCommand);
  memset(psMsg, 0, sizeof(*psMsg));
  psMsg->m_dwRequest = ++m_dwLastRequest;
  psMsg->m_cCommand = SQUAD_TREATY_ACCEPT;
  strcpy(psMsg->m_acHandle, pcSquad);
  strcpy(psMsg->m_acSquad, pcOther);
  psMsg->m_iKind = iKind;
  SendRetry(m_pcPeerAddr, sizeof(SPacketSquadCommand), cePacketSquadCommand, 0u,
            true);
}

// FUNCTION: AOA_2_8_0 0x48B1A0
void CAOAComm::SendCancelSquadTreaty(const char* pcSquad, char* pcOther,
                                     int iKind) {
  if (m_pcPeerAddr == NULL) {
    g_cLog.Printf(
        "WARNING CAOAComm::SendProposeSquadTreaty station packet is null");
    return;
  }
  SPacketSquadCommand* psMsg = STATION_MSG(SPacketSquadCommand);
  memset(psMsg, 0, sizeof(*psMsg));
  psMsg->m_dwRequest = ++m_dwLastRequest;
  psMsg->m_cCommand = SQUAD_TREATY_CANCEL;
  strcpy(psMsg->m_acHandle, pcSquad);
  strcpy(psMsg->m_acSquad, pcOther);
  psMsg->m_iKind = iKind;
  SendRetry(m_pcPeerAddr, sizeof(SPacketSquadCommand), cePacketSquadCommand, 0u,
            true);
}

// FUNCTION: AOA_2_8_0 0x48B270
void CAOAComm::SendMakeDeputy(char* pcHandle, const char* pcSquad, int iRank) {
  if (m_pcPeerAddr == NULL) {
    g_cLog.Printf("WARNING CAOAComm::SendMakeDeputy station packet is null");
    return;
  }
  SPacketSquadCommand* psMsg = STATION_MSG(SPacketSquadCommand);
  memset(psMsg, 0, sizeof(*psMsg));
  psMsg->m_dwRequest = ++m_dwLastRequest;
  psMsg->m_cCommand = SQUAD_SET_RANK;
  strcpy(psMsg->m_acHandle, pcHandle);
  strcpy(psMsg->m_acSquad, pcSquad);
  psMsg->m_iKind = iRank;
  SendRetry(m_pcPeerAddr, sizeof(SPacketSquadCommand), cePacketSquadCommand, 0u,
            true);
}

// FUNCTION: AOA_2_8_0 0x48B340
void CAOAComm::SendDenyInvite(const char* pcHandle, const char* pcSquad) {
  if (m_pcPeerAddr == NULL) {
    g_cLog.Printf(
        "WARNING CAOAComm::SendDenyAllInvites station packet is null");
    return;
  }
  SPacketSquadCommand* psMsg = STATION_MSG(SPacketSquadCommand);
  memset(psMsg, 0, sizeof(*psMsg));
  psMsg->m_dwRequest = ++m_dwLastRequest;
  psMsg->m_cCommand = SQUAD_DENY_INVITE;
  strcpy(psMsg->m_acHandle, pcHandle);
  strcpy(psMsg->m_acSquad, pcSquad);
  SendRetry(m_pcPeerAddr, sizeof(SPacketSquadCommand), cePacketSquadCommand, 0u,
            true);
}

// FUNCTION: AOA_2_8_0 0x48B400
void CAOAComm::SendDenyAllInvites(const char* pcName) {
  if (m_pcPeerAddr == NULL) {
    g_cLog.Printf(
        "WARNING CAOAComm::SendDenyAllInvites station packet is null");
    return;
  }
  SPacketSquadCommand* psMsg = STATION_MSG(SPacketSquadCommand);
  memset(psMsg, 0, sizeof(*psMsg));
  psMsg->m_dwRequest = ++m_dwLastRequest;
  psMsg->m_cCommand = SQUAD_DENY_ALL_INVITES;
  strcpy(psMsg->m_acHandle, pcName);
  SendRetry(m_pcPeerAddr, sizeof(SPacketSquadCommand), cePacketSquadCommand, 0u,
            true);
}

// FUNCTION: AOA_2_8_0 0x48B4A0
void CAOAComm::SendUndenyAllInvites(const char* pcName) {
  if (m_pcPeerAddr == NULL) {
    g_cLog.Printf(
        "WARNING CAOAComm::SendDenyAllInvites station packet is null");
    return;
  }
  SPacketSquadCommand* psMsg = STATION_MSG(SPacketSquadCommand);
  memset(psMsg, 0, sizeof(*psMsg));
  psMsg->m_dwRequest = ++m_dwLastRequest;
  psMsg->m_cCommand = SQUAD_UNDENY_ALL_INVITES;
  strcpy(psMsg->m_acHandle, pcName);
  SendRetry(m_pcPeerAddr, sizeof(SPacketSquadCommand), cePacketSquadCommand, 0u,
            true);
}

// FUNCTION: AOA_2_8_0 0x48B540
void CAOAComm::SendChatLine(SPacketMessage* psMsg, BYTE ucSelf) {
  if (!g_pcWorld->m_acSelf[ucSelf].IsOnline()) return;
  *PEER_MSG(SPacketMessage, &g_pcWorld->m_acSelf[ucSelf]) = *psMsg;
  SetNextEvent(EVENT_RETRY_MESSAGES);
  SendRetry(&g_pcWorld->m_acSelf[ucSelf].m_pcNet->m_cServer,
            sizeof(SPacketMessage), cePacketMessage, ucSelf, false);
}

// FUNCTION: AOA_2_8_0 0x48B5F0
void CAOAComm::SetNextEvent(BYTE byEvent) {
  long lPeriod = m_alEventPeriod[byEvent];
  if (lPeriod == EVENT_NEVER)
    m_adwNextEvent[byEvent] = (DWORD)EVENT_NEVER;
  else
    m_adwNextEvent[byEvent] = g_pcTime->GetNow() + m_alEventPeriod[byEvent];
}

// FUNCTION: AOA_2_8_0 0x48B630
void CAOAComm::ClearEvent(BYTE byEvent) {
  m_adwNextEvent[byEvent] = (DWORD)EVENT_NEVER;
}

// FUNCTION: AOA_2_8_0 0x48B650
void CAOAComm::SystemMessage(const char* szMsg, BYTE ubTo) {
  if (ubTo > g_pcWorld->m_ucMaxPlayers) {
    g_cLog.Printf("WARNING CAOAComm::SystemMessage ubTo[%d]", ubTo);
    return;
  }
  if (szMsg == NULL) {
    g_cLog.Printf("WARNING CAOAComm::SystemMessage szMsg null");
    return;
  }
  SPacketMessage sMsg;
  if (strlen(szMsg) < sizeof(sMsg.m_acText))
    strcpy(sMsg.m_acText, szMsg);
  else {
    g_cLog.Printf("WARNING CAOAComm::SystemMessage message [%s] truncated",
                  szMsg);
    memcpy(sMsg.m_acText, szMsg, sizeof(sMsg.m_acText));
    sMsg.m_acText[sizeof(sMsg.m_acText) - 1u] = '\0';
  }
  sMsg.m_wFlags = MESSAGE_SERVER;
  sMsg.m_ucFrom = 0u;
  SendChatLine(&sMsg, ubTo);
}

// FUNCTION: AOA_2_8_0 0x48B800
void CAOAComm::AttentionMessage(const char* szMsg, BYTE ubTo) {
  if (szMsg == NULL) {
    g_cLog.Printf("WARNING CAOAComm::AttentionMessage szMsg null");
    return;
  }
  SPacketMessage sMsg;
  if (strlen(szMsg) < sizeof(sMsg.m_acText))
    strcpy(sMsg.m_acText, szMsg);
  else {
    g_cLog.Printf("WARNING CAOAComm::AttentionMessage message [%s] truncated",
                  szMsg);
    memcpy(sMsg.m_acText, szMsg, sizeof(sMsg.m_acText));
    sMsg.m_acText[sizeof(sMsg.m_acText) - 1u] = '\0';
  }
  sMsg.m_wFlags = MESSAGE_SCENE;
  sMsg.m_ucFrom = 0u;
  SendChatLine(&sMsg, ubTo);
}

// FUNCTION: AOA_2_8_0 0x48B980
#if AOA_VERSION >= AOA_2_9_2
void CAOAComm::SendRemoveObject(BYTE ucSelf, unsigned short usShip,
                                BYTE bDestroyed) {
#else
void CAOAComm::SendRemoveObject(BYTE ucSelf, unsigned short usShip) {
#endif
  CPlayer* pcSelf = &g_pcWorld->m_acSelf[ucSelf];
  if (!pcSelf->IsOnline()) {
    g_cLog.Printf("WARNING ::SendRemoveObject %s not connected",
                  pcSelf->m_szName);
    return;
  }
  if (pcSelf->m_pcNet == NULL) {
    g_cLog.Printf("WARNING CAOAComm::SendRemoveObject nul peer %s",
                  pcSelf->m_szName);
    return;
  }
#if AOA_VERSION >= AOA_2_9_2
  PEER_MSG(SRemoveObject, &g_pcWorld->m_acSelf[ucSelf])->m_usShip = usShip;
  PEER_MSG(SRemoveObject, &g_pcWorld->m_acSelf[ucSelf])->m_bDestroyed =
      bDestroyed != 0;
  SendRetry(&g_pcWorld->m_acSelf[ucSelf].m_pcNet->m_cServer,
            sizeof(SRemoveObject), cePacketRemoveObject, ucSelf, false);
#else
  *PEER_MSG(unsigned short, &g_pcWorld->m_acSelf[ucSelf]) = usShip;
  SendRetry(&g_pcWorld->m_acSelf[ucSelf].m_pcNet->m_cServer,
            sizeof(unsigned short), cePacketRemoveObject, ucSelf, false);
#endif
}

// FUNCTION: AOA_2_8_0 0x48BA50
void CAOAComm::SendPacketBeginSerialLoad() {
  if (m_pcPeerAddr == NULL) {
    g_cLog.Printf("WARNING CAOAComm::SendPacketBeginSerialLoad station null");
    return;
  }
  g_cLog.Printf("CAOAComm::SendPacketBeginSerialLoad");
  SendRetry(m_pcPeerAddr, SERIAL_LOAD_SIZE, cePacketBeginSerialLoad, 0u, true);
}

// FUNCTION: AOA_2_8_0 0x48BAB0
void CAOAComm::SendFireMissile(SFireMissile* psMissile, BYTE ucSelf) {
  CPlayer* pcSelf = &g_pcWorld->m_acSelf[ucSelf];
  if (pcSelf == NULL) {
    g_cLog.Printf("WARNING ::SendFireMissile Null back from world [%d]",
                  ucSelf);
    return;
  }
  *PEER_MSG(SFireMissile, pcSelf) = *psMissile;
  SendRetry(&pcSelf->m_pcNet->m_cServer, sizeof(SFireMissile),
            cePacketFireMissile, ucSelf, false);
}

#if AOA_VERSION >= AOA_2_9_2
// FUNCTION: AOA_2_9_2 0x4890B0
// ?SendFireTorpedo@CAOAComm@@QAEXEPAVCGameShip@@0H@Z
void CAOAComm::SendFireTorpedo(BYTE ucSelf, CGameShip* pcFrom, CGameShip* pcTo,
                               int iUnused) {
  if (!pcFrom || !pcTo) {
    g_cLog.Printf("WARNING: NULL From[%d]/To[%d] in CAOAComm::SendFireTorpedo",
                  pcFrom, pcTo);
    return;
  }
  CPlayer* pcSelf = &g_pcWorld->m_acSelf[ucSelf];
  if (pcSelf == NULL) {
    g_cLog.Printf("WARNING ::SendFireMissile Null back from world [%d]",
                  ucSelf);
    return;
  }
  SFireTorpedo* psMsg = PEER_MSG(SFireTorpedo, pcSelf);
  psMsg->m_dwTarget = pcTo->m_dwNetId;
  psMsg->m_dwOwner = pcFrom->m_dwNetId;
  psMsg->m_vPos.x = pcFrom->m_sState.m_vPos.x;
  psMsg->m_vPos.y = pcFrom->m_sState.m_vPos.y;
  psMsg->m_vPos.z = pcFrom->m_sState.m_vPos.z;
  psMsg->m_vVelocity.x = pcFrom->m_sState.m_vVelocity.x * TORPEDO_START_SPEED;
  psMsg->m_vVelocity.y = pcFrom->m_sState.m_vVelocity.y * TORPEDO_START_SPEED;
  psMsg->m_vVelocity.z = pcFrom->m_sState.m_vVelocity.z * TORPEDO_START_SPEED;
  SendRetry(&pcSelf->m_pcNet->m_cServer, sizeof(SFireTorpedo),
            cePacketFireTorpedo, ucSelf, false);
}
#endif

// FUNCTION: AOA_2_8_0 0x48BB40
void CAOAComm::SendTurretStatus(BYTE ucSelf, DWORD* pdwTurrets, DWORD dwAwake,
                                CTeam* pcTeam) {
  CPlayer* pcSelf = &g_pcWorld->m_acSelf[ucSelf];
  if (!pcSelf->IsOnline()) return;
  CSockAddr* pcPacket = &pcSelf->m_pcNet->m_cServer;
  SPacketTurretGroupStatus* psMsg =
      (SPacketTurretGroupStatus*)pcPacket->m_abData;
  memset(psMsg, 0, sizeof(*psMsg));
  psMsg->m_dwAwake = dwAwake;
  for (int i = 0; i < GROUP_TURRETS; i++)
    psMsg->m_adwObjects[i] = pdwTurrets[i];
  if (pcTeam != NULL)
    strcpy(psMsg->m_szTeam, pcTeam->m_szName);
  else
    strcpy(psMsg->m_szTeam, "---");
  SendRetry(pcPacket, sizeof(SPacketTurretGroupStatus),
            cePacketTurretGroupStatus, ucSelf, false);
}

// FUNCTION: AOA_2_8_0 0x48BC10
void CAOAComm::AskWingmanTarget(BYTE ucSelf, DWORD dwTarget, char cStep) {
  CPlayer* pcSelf = &g_pcWorld->m_acSelf[ucSelf];
  if (pcSelf != NULL && pcSelf->IsOnline()) {
    CSockAddr* pcPacket = &pcSelf->m_pcNet->m_cServer;
    SPacketSetToTargetsTarget* psMsg =
        (SPacketSetToTargetsTarget*)pcPacket->m_abData;
    psMsg->m_dwTarget = dwTarget;
    psMsg->m_cStep = cStep;
    SendRetry(pcPacket, sizeof(SPacketSetToTargetsTarget),
              cePacketSetToTargetsTarget, ucSelf, false);
  }
}

// FUNCTION: AOA_2_8_0 0x48BC80
void CAOAComm::SendShipKilled(BYTE ucSelf, CGameShip* pcShip) {
  CPlayer* pcSelf = &g_pcWorld->m_acSelf[ucSelf];
  if (pcSelf != NULL && pcSelf->IsOnline()) {
    CSockAddr* pcPacket = &pcSelf->m_pcNet->m_cServer;
    DWORD* pdwMsg = (DWORD*)pcPacket->m_abData;
    *pdwMsg = pcShip->m_dwNetId;
    SendRetry(pcPacket, sizeof(DWORD), cePacketIDestroyedObject, ucSelf, false);
  }
}

// FUNCTION: AOA_2_8_0 0x48BCF0
void CAOAComm::SendSpecMode(BYTE bySelf, BYTE bOn, DWORD dwTargetId,
                            CGameShip* pcWhoIsSpeccing) {
  CPlayer* pcSelf = &g_pcWorld->m_acSelf[bySelf];
  if (pcSelf->m_pcNet == NULL) {
    g_cLog.Printf("WARNING ::SendSpecMode [%d] NULL Peer", bySelf);
    return;
  }
  if (!pcSelf->IsOnline()) {
    g_cLog.Printf("WARNING ::SendSpecMode [%d] Not Conected", bySelf);
    return;
  }
  if (pcWhoIsSpeccing == NULL) {
    g_cLog.Printf("WARNING ::SendSpecMode pcWhoIsSpeccing NULL");
    return;
  }
  CSockAddr* pcPacket = &pcSelf->m_pcNet->m_cServer;
  SPacketPlayerSpecMode* psMsg = (SPacketPlayerSpecMode*)pcPacket->m_abData;
  psMsg->m_dwTargetId = dwTargetId;
  psMsg->m_dwSelfId = pcWhoIsSpeccing->m_dwNetId;
  psMsg->m_bOn = bOn;
  SendRetry(pcPacket, sizeof(SPacketPlayerSpecMode), cePacketPlayerSpecMode,
            bySelf, false);
}

// FUNCTION: AOA_2_8_0 0x48BDD0
void CAOAComm::SendRemotePassword(BYTE ucSelf, const char* pcPassword,
                                  DWORD dwObjectId, DWORD dwUnused) {
  if (!g_pcWorld->m_acSelf[ucSelf].IsOnline()) return;
  CSockAddr* pcPacket = &g_pcWorld->m_acSelf[ucSelf].m_pcNet->m_cServer;
  SEnterPrivMode* psMsg = (SEnterPrivMode*)pcPacket->m_abData;
  strcpy(psMsg->m_acPassword, pcPassword);
  psMsg->m_acPassword[sizeof(psMsg->m_acPassword) - 1u] = '\0';
  psMsg->m_dwObjectId = dwObjectId;
  psMsg->m_dwUnused = dwUnused;
  SendRetry(pcPacket, sizeof(SEnterPrivMode), cePacketRemotePassword, ucSelf,
            false);
}

// FUNCTION: AOA_2_8_0 0x48BE80
void CAOAComm::SendRemoteLogout(BYTE ucSelf, DWORD dwObjectId) {
  if (!g_pcWorld->m_acSelf[ucSelf].IsOnline()) return;
  CSockAddr* pcPacket = &g_pcWorld->m_acSelf[ucSelf].m_pcNet->m_cServer;
  ((SExitPrivMode*)pcPacket->m_abData)->m_dwObjectId = dwObjectId;
  SendRetry(pcPacket, sizeof(SExitPrivMode), cePacketRemoteLogout, ucSelf,
            false);
}

// FUNCTION: AOA_2_8_0 0x48BEF0
void CAOAComm::SendGetMOTDList() {
  if (m_pcPeerAddr == NULL) {
    g_cLog.Printf("CAOAComm::SendGetMOTDList station packet NULL");
    return;
  }
  *STATION_MSG(DWORD) = 0u;
  SendRetry(m_pcPeerAddr, sizeof(DWORD), cePacketGetMOTDList, 0u, true);
}

// FUNCTION: AOA_2_8_0 0x48BF40
void CAOAComm::SendDeleteMOTD(DWORD dwIndex) {
  if (m_pcPeerAddr == NULL) {
    g_cLog.Printf("CAOAComm::SendGetMOTDList station packet NULL");
    return;
  }
  *STATION_MSG(DWORD) = dwIndex;
  SendRetry(m_pcPeerAddr, sizeof(DWORD), cePacketDeleteMOTD, 0u, true);
}

// FUNCTION: AOA_2_8_0 0x48BF90
void CAOAComm::SendAddMOTD(const char* pcText) {
  if (m_pcPeerAddr == NULL) {
    g_cLog.Printf("CAOAComm::SendGetMOTDList station packet NULL");
    return;
  }
  if (strlen(pcText) > MOTD_SIZE - 2u) {
    g_cLog.Printf("CAOAComm::SendAddMOTD Msg [%s] is too long", pcText);
    return;
  }
  char* pcMsg = STATION_MSG(char);
  memset(pcMsg, 0, MOTD_SIZE);
  strcpy(pcMsg, pcText);
  SendRetry(m_pcPeerAddr, MOTD_SIZE, cePacketAddMOTD, 0u, true);
}

// FUNCTION: AOA_2_8_0 0x48C040
void CAOAComm::SendRenumberMOTD() {
  if (m_pcPeerAddr == NULL) {
    g_cLog.Printf("CAOAComm::SendGetMOTDList station packet NULL");
    return;
  }
  *STATION_MSG(BYTE) = 0u;
  SendRetry(m_pcPeerAddr, sizeof(BYTE), cePacketRenumberMOTD, 0u, true);
}

// FUNCTION: AOA_2_8_0 0x48C090
void CAOAComm::SendDirectMessage(BYTE ucSelf, DWORD dwFromId, DWORD dwReserved,
                                 CStr* pcText) {
  if (g_pcWorld->m_acSelf[ucSelf].m_pcNet == NULL) {
    g_cLog.Printf("WARNING ::SendDirectMessage [%d] null peer", ucSelf);
    return;
  }
  CSockAddr* pcPacket = &g_pcWorld->m_acSelf[ucSelf].m_pcNet->m_cServer;
  SDirectMessage* psMsg = (SDirectMessage*)pcPacket->m_abData;
  psMsg->m_dwFrom = dwFromId;
  psMsg->m_dwReserved = dwReserved;
  strcpy(psMsg->m_acText, pcText->Str());
  psMsg->m_acText[TEXT_LEN] = '\0';
  SendRetry(pcPacket, sizeof(SDirectMessage), cePacketDirectMessage, ucSelf,
            false);
}

// FUNCTION: AOA_2_8_0 0x48C150
void CAOAComm::SendSetMentorMode(BYTE ucSelf, DWORD dwNetId, BYTE bOn) {
  if (g_pcWorld->m_acSelf[ucSelf].m_pcNet == NULL) {
    g_cLog.Printf("WARNING CAOAComm::SendSetMentorMode [%d]", ucSelf);
    return;
  }
  CSockAddr* pcPacket = &g_pcWorld->m_acSelf[ucSelf].m_pcNet->m_cServer;
  SMentorMode* psMsg = (SMentorMode*)pcPacket->m_abData;
  psMsg->m_dwNetId = dwNetId;
  psMsg->m_bOn = bOn;
  SendRetry(pcPacket, sizeof(SMentorMode), cePacketSetMentorMode, ucSelf,
            false);
}

// FUNCTION: AOA_2_8_0 0x48C1D0
void CAOAComm::SendSpawnMentorAI(BYTE ucSelf, const char* pcName,
                                 const char* pcType, float fX, float fY,
                                 float fZ) {
  if (g_pcWorld->m_acSelf[ucSelf].m_pcNet == NULL) {
    g_cLog.Printf("WARNING CAOAComm::SendSpawnMentorAI [%d]", ucSelf);
    return;
  }
  CSockAddr* pcPacket = &g_pcWorld->m_acSelf[ucSelf].m_pcNet->m_cServer;
  SSpawnMentor* psMsg = (SSpawnMentor*)pcPacket->m_abData;
  strcpy(psMsg->m_acName, pcName);
  psMsg->m_acName[OBJECT_NAME_LEN] = '\0';
  strcpy(psMsg->m_acType, pcType);
  psMsg->m_acType[OBJECT_NAME_LEN] = '\0';
  psMsg->m_fX = fX;
  psMsg->m_fY = fY;
  psMsg->m_fZ = fZ;
  SendRetry(pcPacket, sizeof(SSpawnMentor), cePacketSpawnMentorAI, ucSelf,
            false);
}

#if AOA_VERSION >= AOA_2_9_2
// FUNCTION: AOA_2_9_2 0x489970
// ?SendLoadMission@CAOAComm@@QAEXEPBD@Z
void CAOAComm::SendLoadMission(BYTE ucSelf, const char* pcName) {
  if (pcName == NULL) return;
  CGameNet* pcNet = g_pcWorld->m_acSelf[ucSelf].m_pcNet;
  if (pcNet == NULL) return;
  CSockAddr* pcServer = &pcNet->m_cServer;
  SLoadMission* psMsg = (SLoadMission*)pcServer->m_abData;
  memset(psMsg, 0, sizeof(SLoadMission));
  strcpy(psMsg->m_acName, pcName);
  psMsg->m_cEnd = '\0';
  SendRetry(pcServer, sizeof(SLoadMission), cePacketLoadMission, ucSelf, false);
}

// FUNCTION: AOA_2_9_2 0x489A10
// ?SendUnloadMission@CAOAComm@@QAEXEPBD@Z
void CAOAComm::SendUnloadMission(BYTE ucSelf, const char* pcName) {
  if (pcName == NULL) return;
  CGameNet* pcNet = g_pcWorld->m_acSelf[ucSelf].m_pcNet;
  if (pcNet == NULL) return;
  CSockAddr* pcServer = &pcNet->m_cServer;
  SLoadMission* psMsg = (SLoadMission*)pcServer->m_abData;
  memset(psMsg, 0, sizeof(SLoadMission));
  strcpy(psMsg->m_acName, pcName);
  psMsg->m_cEnd = '\0';
  SendRetry(pcServer, sizeof(SLoadMission), cePacketUnloadMission, ucSelf,
            false);
}
#endif

// FUNCTION: AOA_2_8_0 0x48C2C0
void CAOAComm::SendRequestHandleAttach(const char* szHandle,
                                       const char* psPassword, BYTE bNew) {
  if (m_pcPeerAddr == NULL) {
    g_cLog.Printf("CAOAComm::SendRequestHandleAttach station packet NULL");
    return;
  }
  if (szHandle == NULL) {
    g_cLog.Printf("CAOAComm::SendRequestHandleAttach null szHandle");
    return;
  }
  if (psPassword == NULL) {
    g_cLog.Printf("CAOAComm::SendRequestHandleAttach null psPassword");
    return;
  }
  SAttachHandle* psMsg = STATION_MSG(SAttachHandle);
  memset(psMsg, 0, sizeof(*psMsg));
  strcpy(psMsg->m_acHandle, szHandle);
  strcpy(psMsg->m_acPassword, psPassword);
  psMsg->m_bNew = bNew;
  g_cLog.Printf("CAOAComm::SendRequestHandleAttach [%s][%s][%s]", szHandle,
                psPassword, bNew ? "TRUE" : "FALSE");
  SendRetry(m_pcPeerAddr, sizeof(SAttachHandle), cePacketRequestHandleAttach,
            0u, true);
}

// FUNCTION: AOA_2_8_0 0x48C3E0
void CAOAComm::SendQuitToStation(CPlayer* pcObj, const char* pcCenter) {
  if (pcObj != NULL && pcObj->IsPlayer()) {
    if (pcObj->m_pcNet == NULL) {
      g_cLog.Printf("WARNING CAOAComm::SendQuitToStation NULL Peer");
      return;
    }
    if (!pcObj->IsOnline()) {
      g_cLog.Printf("WARNING CAOAComm::SendQuitToStation Not Conected");
      return;
    }
    CSockAddr* pcPacket = &pcObj->m_pcNet->m_cServer;
    char* pcMsg = (char*)pcPacket->m_abData;
    memset(pcMsg, 0, NAME_LEN + 1u);
    strcpy(pcMsg, pcCenter);
    pcMsg[NAME_LEN] = '\0';
    SendRetry(pcPacket, NAME_LEN + sizeof(BYTE), cePacketQuitToStation, 0u,
              false);
  } else
    g_cLog.Printf("CAOAComm::SendQuitToStation bad pcObj");
}

// GUESS: not in the exe, the linker dropped it. Known from: the place of
// atof among the exe's imports. Made up: the rest.
float ReadInterval(const char* pcText) { return (float)atof(pcText); }

// FUNCTION: AOA_2_8_0 0x48C4C0
void CAOAComm::CancelAccount(SAccountInfo* pInfo) {
  if (pInfo != NULL && m_pcPeerAddr != NULL) {
    *STATION_MSG(SAccountInfo) = *pInfo;
    SendRetry(m_pcPeerAddr, sizeof(SAccountInfo), cePacketAccountInfo, 0u,
              true);
  }
}

// FUNCTION: AOA_2_8_0 0x48C510
void CAOAComm::RequestObject(BYTE byWho, WORD wId, BYTE ucSelf) {
  CPlayer* pcSelf = &g_pcWorld->m_acSelf[ucSelf];
  if (pcSelf != NULL && g_pcWorld->m_acSelf[ucSelf].m_pcNet != NULL) {
    CSockAddr* pcPacket = &g_pcWorld->m_acSelf[ucSelf].m_pcNet->m_cServer;
    SPacketRequestSendObject* psMsg =
        (SPacketRequestSendObject*)pcPacket->m_abData;
    psMsg->m_byWho = byWho;
    psMsg->m_wId = wId;
    SendRetry(pcPacket, sizeof(SPacketRequestSendObject),
              cePacketRequestSendObject, ucSelf, false);
  }
}

// FUNCTION: AOA_2_8_0 0x48C580
void CAOAComm::SendRequestStats(BYTE ucSelf, BYTE byWho) {
  CPlayer* pcSelf = &g_pcWorld->m_acSelf[ucSelf];
  if (pcSelf->m_pcNet == NULL) {
    g_cLog.Printf("WARNING ::SendRequestStats [%d] NULL Peer", ucSelf);
    return;
  }
  if (!pcSelf->IsOnline()) {
    g_cLog.Printf("WARNING ::SendRequestStats [%d] Not Conected", ucSelf);
    return;
  }
  CSockAddr* pcPacket = &pcSelf->m_pcNet->m_cServer;
  pcPacket->m_abData[0] = byWho;
  SendToPeer(pcPacket, sizeof(BYTE), cePacketRequestStats, false);
}

// FUNCTION: AOA_2_8_0 0x48C660
void CAOAComm::SendPlayerInfo(WORD wSelf, WORD wWho, CGamePlayer* pcPlayer) {
  CPlayer* pcSelf = &g_pcWorld->m_acSelf[wSelf];
  if (!pcSelf->IsOnline()) return;
  CSockAddr* pcPacket = &pcSelf->m_pcNet->m_cServer;
  SPacketUpdateStoredPlayer* psMsg =
      (SPacketUpdateStoredPlayer*)pcPacket->m_abData;
  psMsg->m_cPlayer = *pcPlayer;
  psMsg->m_wSelf = wWho;
  SendRetry(pcPacket, sizeof(SPacketUpdateStoredPlayer),
            cePacketUpdateStoredPlayer, (BYTE)wSelf, false);
}

// FUNCTION: AOA_2_8_0 0x48C6E0
void CAOAComm::SendRequestNotifyDetails(DWORD dwId) {
  if (m_pcPeerAddr == NULL) {
    g_cLog.Printf("CAOAComm::SendRequestNotifyDetails Station Packet NULL");
    return;
  }
  SPacketNotifyRequestDetails* psMsg = STATION_MSG(SPacketNotifyRequestDetails);
  memset(psMsg, 0, sizeof(*psMsg));
  psMsg->m_dwId = dwId;
  SendToPeer(m_pcPeerAddr, sizeof(SPacketNotifyRequestDetails),
             cePacketNotifyRequestDetails, false);
}

// FUNCTION: AOA_2_8_0 0x48C780
void CAOAComm::SendReportAttemptGameserverConnect(DWORD dwServer, BYTE bOk) {
  if (m_pcPeerAddr == NULL) {
    g_cLog.Printf(
        "WARNING CAOAComm::SendReportAttemptGameserverConnect connecting to "
        "gameserver but have not connected to station yet");
    return;
  }
  SPacketGameserverConnectStatus* psMsg =
      STATION_MSG(SPacketGameserverConnectStatus);
  psMsg->m_bOk = bOk;
  psMsg->m_dwServer = dwServer;
  SendRetry(m_pcPeerAddr, sizeof(SPacketGameserverConnectStatus),
            cePacketGameserverConnectStatus, 0u, true);
}

// FUNCTION: AOA_2_8_0 0x48C7E0
void CAOAComm::SendRequestCustomConfigByPlayer(DWORD dwSelf, DWORD dwWho) {
  CPlayer* pcSelf = &g_pcWorld->m_acSelf[dwSelf];
  if (!pcSelf->IsOnline()) {
    g_cLog.Printf(
        "CAOAComm::SendRequestCustomConfigByPlayer [%ld] not connected",
        dwSelf);
    return;
  }
  DWORD* pdwMsg = PEER_MSG(DWORD, pcSelf);
  memset(pdwMsg, 0, sizeof(*pdwMsg));
  *pdwMsg = dwWho;
  g_cLog.Printf("CAOAComm::SendRequestCustomConfigByPlayer asking for [%ld]",
                dwWho);
  SendRetry(&pcSelf->m_pcNet->m_cServer, sizeof(DWORD),
            cePacketRequestCustomConfigByPlayer, (BYTE)dwSelf, false);
}

// FUNCTION: AOA_2_8_0 0x48C880
void CAOAComm::SendRequestCustomConfig(DWORD dwSelf, DWORD dwConfig,
                                       const char* pcShip) {
  CPlayer* pcSelf = &g_pcWorld->m_acSelf[dwSelf];
  if (!pcSelf->IsOnline()) {
    g_cLog.Printf(
        "WARNING CAOAComm::SendRequestCustomConfig [%d] not connected", dwSelf);
    return;
  }
  SRequestConfig* psMsg = PEER_MSG(SRequestConfig, pcSelf);
  memset(psMsg, 0, sizeof(*psMsg));
  psMsg->m_dwConfig = dwConfig;
  strcpy(psMsg->m_acShip, pcShip);
  psMsg->m_acShip[NAME_LEN] = '\0';
  SendRetry(&pcSelf->m_pcNet->m_cServer, sizeof(SRequestConfig),
            cePacketRequestCustomConfig, (BYTE)dwSelf, false);
}

#if AOA_VERSION >= AOA_2_9_2
// FUNCTION: AOA_2_9_2 0x48A100
// ?SendWingCommand@CAOAComm@@QAEXEKK@Z
void CAOAComm::SendWingCommand(BYTE byCommand, DWORD dwUnused, DWORD dwTarget) {
  CPlayer* pcSelf = g_pcWorld->GetSelf();
  if (pcSelf->m_pcNet == NULL) {
    g_cLog.Printf("WARNING ::SendWingCommand [%d] NULL Peer", 0);
    return;
  }
  if (!pcSelf->IsOnline()) {
    g_cLog.Printf("WARNING ::SendWingCommand [%d] Not Conected", 0);
    return;
  }
  CSockAddr* pcAddr = &pcSelf->m_pcNet->m_cServer;
  SWingCommand* psMsg = (SWingCommand*)pcAddr->m_abData;
  memset(psMsg, 0, sizeof(*psMsg));
  psMsg->m_byCommand = byCommand;
  psMsg->m_dwTarget = dwTarget;
  psMsg->m_dwUnused = dwUnused;
  SendRetry(pcAddr, sizeof(SWingCommand), cePacketWingCommand, 0u, true);
}
#endif

#if AOA_VERSION >= AOA_2_8_2
// FUNCTION: AOA_2_9_2 0x48A1B0
// FUNCTION: AOA_2_8_2 0x48D570
// ?SendStationReady@CAOAComm@@QAEXXZ
void CAOAComm::SendStationReady() {
  if (m_pcPeerAddr != NULL && m_bPingStation) {
    DWORD* pdwMsg = STATION_MSG(DWORD);
    memset(pdwMsg, 0, sizeof(*pdwMsg));
    SendRetry(m_pcPeerAddr, sizeof(DWORD), cePacketStationReady, 0u, true);
  }
}
#endif

#if AOA_VERSION >= AOA_2_9_2
// FUNCTION: AOA_2_9_2 0x48A1F0
// ?SendChangeMyArena@CAOAComm@@QAEXK@Z
void CAOAComm::SendChangeMyArena(DWORD dwArena) {
  CPlayer* pcSelf = g_pcWorld->GetSelf();
  if (!pcSelf->IsOnline()) {
    g_cLog.Printf("CAOAComm::SendChangeMyArena not connected");
    return;
  }
  SChangeMyArena* psMsg = PEER_MSG(SChangeMyArena, pcSelf);
  memset(psMsg, 0, sizeof(*psMsg));
  psMsg->m_dwArena = dwArena;
  SendRetry(&pcSelf->m_pcNet->m_cServer, sizeof(SChangeMyArena),
            cePacketChangeMyArena, 0u, false);
}
#endif

// FUNCTION: AOA_2_8_0 0x48C950
void CAOAComm::SendStationPing() {
  if (m_pcPeerAddr != NULL && m_bPingStation) {
    SPacketStationPing* psMsg = STATION_MSG(SPacketStationPing);
    memset(psMsg, 0, sizeof(*psMsg));
    psMsg->m_dwId = g_pcWorld->GetSelf()->m_pcPlayer->m_dwId;
    strcpy(psMsg->m_acName, g_pcWorld->GetSelf()->m_szName);
    psMsg->m_acName[NAME_LEN] = '\0';
    psMsg->m_iMajor = g_iVersionMajor;
    psMsg->m_iMinor = g_iVersionMinor;
    psMsg->m_iBuild = g_iVersionBuild;
    SendToPeer(m_pcPeerAddr, sizeof(SPacketStationPing), cePacketStationPing,
               false);
  }
}

// FUNCTION: AOA_2_8_0 0x48CA40
void CAOAComm::ReceiveStationChat() {
  SStationChat* psMsg = (SStationChat*)m_cPeer.m_abData;
  unsigned int i;
  psMsg->m_acText[sizeof(psMsg->m_acText) - 1u] = '\0';
  psMsg->m_acUnusedText[sizeof(psMsg->m_acUnusedText) - 1u] = '\0';
  strcpy(m_acChatLine, psMsg->m_acText);
  memset(m_acChatFrom, 0, sizeof(m_acChatFrom));
  memset(m_acChatText, 0, sizeof(m_acChatText));
  for (i = 0u; i < strlen(psMsg->m_acText); i++) {
    if (psMsg->m_acText[i] == ':') break;
    m_acChatFrom[i] = psMsg->m_acText[i];
  }
  i += 2u;  // the colon and the blank behind it
  unsigned int uTo = 0u;
  while (i < strlen(psMsg->m_acText)) {
    m_acChatText[uTo] = psMsg->m_acText[i];
    i++;
    uTo++;
  }
  for (i = 0u; i < m_cChatListeners.GetCount(); i++)
    m_cChatListeners[i]->OnChatText();
  if (!psMsg->m_bStationOnly) ReceivePrivateChat();
}

// FUNCTION: AOA_2_8_0 0x48CB40
// ?SendLoadObject@CAOAComm@@QAE_NEPAVCGameShip@@E@Z
bool CAOAComm::SendLoadObject(BYTE ucSelf, CGameShip* pcShip, BYTE bTarget) {
  if (!g_pcWorld->m_acSelf[ucSelf].IsOnline()) {
    g_cLog.Printf("CAOAComm::SendLoadObject [%s:%d] target wasn't connected",
                  g_pcWorld->m_acSelf[ucSelf].m_szName, ucSelf);
    return false;
  }
#if AOA_VERSION >= AOA_2_9_2
  if (g_pcWorld->m_acSelf[ucSelf].m_dwArena != pcShip->m_dwArena) return false;
  if (pcShip->m_sState.DistanceTo(&g_pcWorld->m_acSelf[ucSelf].m_sState) >
          m_iMaxLoadRange &&
      pcShip->m_iTerrainType != TERRAIN_FLY_THROUGH) {
    g_cLog.Printf("Too far away, not loading");
    return false;
  }
#endif
  DWORD* pdwLoads = pcShip->m_pdwLoadTimes;
  if (pdwLoads != NULL) {
    if (pdwLoads[ucSelf] + m_lTimeBetweenObjLoads > g_pcTime->m_dwNow)
      return false;
  } else {
    pcShip->AllocLoadTimes(LOAD_TIMES_KEPT);
    pdwLoads = pcShip->m_pdwLoadTimes;
  }
  pdwLoads[ucSelf] = g_pcTime->m_dwNow;
  CSockAddr* pcPacket = &g_pcWorld->m_acSelf[ucSelf].m_pcNet->m_cServer;
  SLoadObject* psMsg = (SLoadObject*)pcPacket->m_abData;
  memset(psMsg, 0, sizeof(*psMsg));
  strcpy(psMsg->m_szVesselName, pcShip->m_cVesselName.Str());
  strcpy(psMsg->m_szDataBaseName, pcShip->m_cDatabaseName.Str());
  strcpy(psMsg->m_szName, pcShip->m_szName);
  psMsg->m_dwNetId = pcShip->m_dwNetId;
  psMsg->m_dwLifeTime = pcShip->GetLifeLeft();
  psMsg->m_fX = pcShip->m_sState.m_vPos.x;
  psMsg->m_fY = pcShip->m_sState.m_vPos.y;
  psMsg->m_fZ = pcShip->m_sState.m_vPos.z;
  psMsg->m_bTarget = bTarget;
#if AOA_VERSION >= AOA_2_9_2
  psMsg->m_dwArena = pcShip->m_dwArena;
#endif
  if (pcShip->m_pcTeam != NULL) {
    strcpy(psMsg->m_szTeam, pcShip->m_pcTeam->m_szName);
    psMsg->m_dwTeamTag = pcShip->m_pcTeam->m_dwTag;
  } else
    psMsg->m_dwTeamTag = 0u;
  psMsg->m_ucOwnTeamSlot = pcShip->GetOwnTeamSlot();
  psMsg->m_ucOtherTeamSlot = pcShip->GetOtherTeamSlot();
#if AOA_VERSION >= AOA_2_9_2
  psMsg->m_iTerrainType = pcShip->m_iSentTerrainType;
#else
  psMsg->m_iTerrainType = pcShip->m_iTerrainType;
#endif
  if (psMsg->m_iTerrainType == TERRAIN_WARPGATE) {
    if (pcShip->m_psTerrainExtra == NULL)
      g_cLog.Printf(
          "WARNING CAOAComm::SendLoadObject Warp terrain had no extra info");
    else {
      psMsg->m_vGateExit.x = pcShip->m_psTerrainExtra->m_vGateExit.x;
      psMsg->m_vGateExit.y = pcShip->m_psTerrainExtra->m_vGateExit.y;
      psMsg->m_vGateExit.z = pcShip->m_psTerrainExtra->m_vGateExit.z;
    }
  }
  if (pcShip->m_bTerrain)
    psMsg->m_dwMaxYawAccel = pcShip->m_sState.m_sLimits.m_usMaxYawAccel;
  if (pcShip->m_pcOwner != NULL)
    psMsg->m_dwOwnerId = pcShip->m_pcOwner->m_dwNetId;
  else
    psMsg->m_dwOwnerId = 0u;
  SendRetry(pcPacket, sizeof(SLoadObject), cePacketLoadObject, ucSelf, false);
  return true;
}

// FUNCTION: AOA_2_8_0 0x48CE00
void CAOAComm::ChangePassword(DWORD dwId, const char* pcOld,
                              const char* pcNew) {
  if (m_pcPeerAddr != NULL) {
    SChangePasswordMsg* psMsg = STATION_MSG(SChangePasswordMsg);
    memset(psMsg, 0, sizeof(*psMsg));
    psMsg->m_dwId = dwId;
    strcpy(psMsg->m_acOld, pcOld);
    strcpy(psMsg->m_acNew, pcNew);
    SendRetry(m_pcPeerAddr, sizeof(SChangePasswordMsg), cePacketChangePassword,
              0u, true);
  }
}

// FUNCTION: AOA_2_8_0 0x48CEA0
void CAOAComm::SendTransferFlag(DWORD dwFlag, DWORD dwHolder, BYTE bShow,
                                BYTE bToTeam, float fX, float fY, float fZ) {
  for (int i = 1; i < g_pcWorld->m_ucMaxPlayers; i++) {
    CPlayer* pcSelf = &g_pcWorld->m_acSelf[i];
    if (pcSelf->IsOnline()) {
      STransferFlag* psMsg = PEER_MSG(STransferFlag, pcSelf);
      memset(psMsg, 0, sizeof(*psMsg));
      psMsg->m_dwFlagId = dwFlag;
      psMsg->m_bShow = bShow;
      psMsg->m_bToTeam = bToTeam;
      psMsg->m_fX = fX;
      psMsg->m_dwHolder = dwHolder;
      psMsg->m_fY = fY;
      psMsg->m_fZ = fZ;
      SendRetry(&pcSelf->m_pcNet->m_cServer, sizeof(STransferFlag),
                cePacketTransferFlag, i, false);
    }
  }
}

// FUNCTION: AOA_2_8_0 0x48CFA0
void CAOAComm::SendChatTextToStation(DWORD dwFrom, const char* pcText,
                                     BYTE bStationOnly) {
  if (m_pcPeerAddr == NULL) {
    g_cLog.Printf("CAOAComm::SendChatTextToStation station packet NULL");
    return;
  }
  if (strlen(pcText) > STATIONCHAT_MAX) {
    g_cLog.Printf("CAOAComm::SendChatTextToStation strlen oor [%ld]",
                  strlen(pcText));
    return;
  }
  CPlayer* pcSelf = g_pcWorld->FindSelfById(dwFrom);
  if (pcSelf == NULL) {
    g_cLog.Printf("CAOAComm::SendChatTextToStation null P %ld", dwFrom);
    return;
  }
  SStationChat* psMsg = STATION_MSG(SStationChat);
  memset(psMsg, 0, sizeof(*psMsg));
  sprintf(psMsg->m_acText, "%s: %s\n", pcSelf->m_szName, pcText);
  psMsg->m_dwFrom = dwFrom;
  psMsg->m_bStationOnly = bStationOnly;
  SendRetry(m_pcPeerAddr, sizeof(SStationChat), cePacketStationChat, 0u, true);
  strcpy(m_acChatLine, psMsg->m_acText);
  for (unsigned int i = 0u; i < m_cChatListeners.GetCount(); i++)
    m_cChatListeners[i]->OnChatText();
}

// FUNCTION: AOA_2_8_0 0x48D0F0
char* CAOAComm::GetChatText() { return m_acChatLine; }

// FUNCTION: AOA_2_8_0 0x48D100
void CAOAComm::AddListener(CRemoteXmitHdlr* pListener) {
  if (pListener == NULL) return;
  for (unsigned int i = 0u; i < m_cListeners.GetCount(); i++) {
    if (m_cListeners[i] == pListener) return;
  }
  m_cListeners.Add(pListener);
}

// FUNCTION: AOA_2_8_0 0x48D240
void CAOAComm::RemoveListener(CRemoteXmitHdlr* pListener) {
  for (unsigned int i = 0u; i < m_cListeners.GetCount(); i++) {
    if (m_cListeners[i] == pListener) {
      m_cListeners.Remove(i, i);
      return;
    }
  }
}

// TEMPLATE: AOA_2_8_0 0x48D330
// ??1?$CIDQueue@USSquadQuery@@@@QAE@XZ
// TEMPLATE: AOA_2_8_0 0x48D370
// ?Add@?$CIDQueue@USSquadQuery@@@@QAEHPAUSSquadQuery@@@Z

// Empty in the original; both folded with 0x565840.
void CAOAComm::OnLoadStep(int iSelf, int iStep) {}

void CAOAComm::SetCommParam(int iId, float fValue) {}
