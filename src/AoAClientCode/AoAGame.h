// The client's top-level game object (CAOAWorld, g_pcWorld) with its tables of
// ships and teams, and the records it is filled from. The comment of a class
// says where its name is from a text.
#ifndef AOAGAME_H
#define AOAGAME_H

#include "Dx7Api.hpp"
#include "GfxVector.hpp"
#include "Rect.hpp"
#include "SockAddr.hpp"
#include "Str.hpp"
#include "TextLengths.hpp"

class CMatrix;
class CGameShip;
class CPlayer;
// from 2.9.2 on:
class CPlayerCharacter;

class CTeam;

class CWarningNotify;

#define PINGS_KEPT 3
#define DISPLAY_MODE_LEN 60  // "1024x768x16"

// Whether a window of the flight view shows and its place, all zero for the
// default one (CAOAScene::ResetHudDisplays).
struct SPrefOption {
  bool m_bOn;     // +0x00
  SRect m_rcWin;  // +0x04
};

// The windows of the flight view, places in CPrefs::m_asOptions
// (CAOAScene::ResetHudDisplays)
#define HUD_CHAT 0
#define HUD_USERS 1
#define HUD_DAMAGE 2
#define HUD_DEBUG 3
#define HUD_SYSTEMS 4
// these two are switched on as well, but nothing reads them
#define HUD_UNUSED_A 5
#define HUD_UNUSED_B 6
#define HUD_PLAYER_INFO 7
#define HUD_TARGET_1 8
#define HUD_TARGET_2 9
#define HUD_TARGET_3 10
#define HUD_RADAR 11
#define HUD_RANGE 12
#define HUD_GAME_INFO 14
#define HUD_WEAPONS 15

#define HUD_COUNT 16

// Saved preferences.
class CPrefs {
 public:
  unsigned short GetPort() const { return m_usPort; }
  SPrefOption m_asOptions[HUD_COUNT];  // +0x000 (ResetHud)
  // Nothing reads the next seven. Their defaults (CAOAWorld::Init) stand in the
  // same order in the table of parameters (Params.cpp), from BASEECFALLOFF to
  // MAXPEERTOPEER, and LOCALPORT.
  BYTE m_ucBaseECFalloff;        // +0x140
  float m_fBaseECDFactor;        // +0x144
  BYTE m_ucMaxConsecutivePings;  // +0x148
  unsigned short m_usSyncEvery;  // +0x14A ms
  DWORD m_dwMinCareDistance;     // +0x14C
  bool m_bMaxPeerToPeer;         // +0x150
  unsigned short m_usLocalPort;  // +0x152
  unsigned short m_usPort;       // +0x154 server port
  in_addr m_cServerAddr;         // +0x158 last server address
  bool m_bUnusedA;
  bool m_bSaveLogin;  // +0x15D "remember account" box
  bool m_bUnusedB;
  bool m_bUnusedC;
  bool m_bUnusedD;                      // +0x160
  DWORD m_dwUnused;                     // +0x164
  char m_acMode[DISPLAY_MODE_LEN];      // +0x168 last display mode
  char m_acLastLogin[OBJECT_NAME_LEN];  // +0x1A4 last account used
  BYTE m_abPadding[0x88];               // +0x1E4
};

#include "Params.hpp"

// Round trip times of a peer (the first 0x30 bytes of CGameNet).
class CPingStats {
 public:
  CPingStats() { Reset(); }
  void Reset();  // 0x49C860

  void Add(DWORD dwPing);  // 0x49C8D0

  DWORD m_dwMin;                 // +0x00
  DWORD m_dwMax;                 // +0x04
  DWORD m_dwLast;                // +0x08
  DWORD m_adwPings[PINGS_KEPT];  // +0x0C the last ones; 0 for none
  DWORD m_dwUnusedA;             // +0x18
  bool m_bUnusedA;               // +0x1C cleared when an answer comes
  DWORD m_dwUnusedB;             // +0x20
  bool m_bUnusedB;               // +0x24
  bool m_bFirst;                 // +0x25 none came yet
  bool m_bAverageKnown;          // +0x26
  DWORD m_dwAverage;             // +0x28
  DWORD m_dwUnusedC;             // +0x2C
};

// How often each part of a position update may be sent (indices of
// SSentState::m_adwNext; an interval of 1 turns a part off).
enum {
  UPDATE_VELOCITY = 0,
  UPDATE_VELOCITY_SHORT = 1,  // just counted: how often the short forms did
  UPDATE_VELOCITY_CHAR = 2,
  UPDATE_WANT_VELOCITY = 3,
  UPDATE_WANT_VELOCITY_SHORT = 4,
  UPDATE_WANT_VELOCITY_CHAR = 5,
  UPDATE_POSITION = 6,
  UPDATE_TURN_Z = 7,
  UPDATE_TURN_Y = 8,
  UPDATE_TURN_X = 9,
  UPDATE_CONTROLS = 10,
  UPDATE_CONTROLS_SHORT = 11,
  UPDATE_TURN_NOW_Z = 12,
  UPDATE_TURN_NOW_Y = 13,
  UPDATE_TURN_NOW_X = 14,
  UPDATE_TURN_ACCEL_Z = 15,
  UPDATE_TURN_ACCEL_Y = 16,
  UPDATE_TURN_ACCEL_X = 17,
  UPDATE_ACCEL = 18,
  UPDATE_ACCEL_SHORT = 19,
  UPDATE_ACCEL_CHAR = 20,
  UPDATE_AXES = 21,  // the nose and the right side
  UPDATE_DIR_SHORT = 22,
  UPDATE_DIR_CHAR = 23,
  UPDATE_RIGHT = 24,
  UPDATE_RIGHT_SHORT = 25,
  UPDATE_RIGHT_CHAR = 26,
  UPDATE_GUNS = 28,
  UPDATE_GUESS = 29,
  UPDATE_THROTTLE = 30,
  UPDATE_TARGETS = 32,
  UPDATE_HITS = 33,
  UPDATE_PING = 34,
  UPDATE_FPS = 35,
  UPDATE_SHIELDS = 36,
  UPDATE_DAMAGE = 37,
  UPDATE_ECM = 38,
  UPDATE_CHECKSUM = 39,
  UPDATE_SCORE = 40,
  UPDATE_STATS = 41,
  UPDATE_HOSTILES = 42,
  UPDATE_ALLIED = 43,
  UPDATE_ALL = 47,   // the ship's movement as a whole
  UPDATE_ANY = 48,   // any update
  UPDATE_FULL = 49,  // everything, changed or not
  UPDATE_COUNT = 50
};

struct SIntVector {
  int x, y, z;
};

// What a peer was last sent of the own ship, and when it gets the next.
struct SSentState {
  SSentState() { Reset(); }
  void Reset();  // 0x495EC0

  SIntVector m_sVelocity;         // +0x00
  SIntVector m_sTargetVelocity;   // +0x0C
  SIntVector m_sPos;              // +0x18
  SIntVector m_sAccel;            // +0x24
  SIntVector m_sDir;              // +0x30 in units of 1 / 2,000,000
  SIntVector m_sRight;            // +0x3C
  float m_fTargetRoll;            // +0x48
  float m_fTargetPitch;           // +0x4C
  float m_fTargetYaw;             // +0x50
  float m_fRollAccel;             // +0x54
  float m_fPitchAccel;            // +0x58
  float m_fYawAccel;              // +0x5C
  float m_fRollRate;              // +0x60
  float m_fPitchRate;             // +0x64
  float m_fYawRate;               // +0x68
  DWORD m_dwControls;             // +0x6C
  unsigned short m_usMaxSpeed;    // +0x70
  float m_fGuess;                 // +0x74 sum of the point the ship aims at
  DWORD m_adwNext[UPDATE_COUNT];  // +0x78 timer ticks
  DWORD m_dwUnusedA;              // +0x140
  DWORD m_dwCalls;                // +0x144
  DWORD m_adwSent[UPDATE_COUNT];  // +0x148 how many were sent
  DWORD* m_pdwIntervals;          // +0x210 UPDATE_COUNT of them,
                                  // CGameNet::StartUpdates(DWORD*)
  DWORD m_dwUnusedB;              // +0x214
};

class CGameNet {
 public:
  CGameNet();                              // 0x4C2350
  ~CGameNet();                             // 0x4C23C0
  void Reset();                            // 0x4C23F0
  DWORD GetPing();                         // 0x49C880
  void StartUpdates(DWORD* pdwIntervals);  // 0x4C2440
  void Touch();                            // 0x4C2500
  CPingStats m_cPings;                     // +0x00
  CSockAddr m_cServer;                     // +0x30
  DWORD m_dwUnusedA;                       // +0x598
  SSentState* m_psSent;                    // +0x59C

  void SetServer(const CSockAddr& rcServer) { m_cServer = rcServer; }
  const char* GetServerHost() { return inet_ntoa(m_cServer.m_cAddr.sin_addr); }
  unsigned short GetServerPort() { return ntohs(m_cServer.m_cAddr.sin_port); }
  void SetLastHeard(DWORD dwTime);  // 0x4C24E0 only if it is later

  // +0x5A0 since when the traffic is counted; only 2.0.0 uses it (0x48BBD0)
  DWORD m_dwCountStart;
  DWORD m_dwLastHeard;  // +0x5A4 can lie ahead (AoA_StationDlg.cpp)
  DWORD m_dwUnusedC;    // +0x5A8
};

// What a player may do, CGamePlayer::m_dwAccess. The names are from the
// parameters with the passwords of the ranks ("CommandPasswordCoach" ..), which
// stand in this order.
#define ACCESS_PLAYER 0  // everybody
#define ACCESS_COACH 1
#define ACCESS_REF 2
#define ACCESS_MOD 3
#define ACCESS_SUPERMOD 4  // the offline player too

// in an entry of the list for CPlayer::SetSquadList: this is the active squad
#define SQUAD_ACTIVE 0x80000000u

// CGamePlayer::m_dwFlags
#define PLAYER_SQUAD_LEADER 4u
// the station's check box for squad invitations
#define PLAYER_DENIES_INVITES 8u
// and the one for players asking to join
#define PLAYER_DENIES_SOLICITATIONS 0x10u

#include "ChatListener.h"

template <class T, class ID>
class CLinkIDNode;  // LinkList.hpp

// Records gunshot hits for the HUD (two instances in CAOAWorld). Up to 250 (net
// id, gun) entries.
#define HITLOG_MAX 250
class CPerceivedDamage {
 public:
  CPerceivedDamage() { Clear(); }
#if AOA_VERSION >= AOA_2_9_2
  ~CPerceivedDamage() {}
#endif
  void Clear();                             // 0x495C00
  void AddEntry(DWORD dwNetId, char cGun);  // 0x495C20

  DWORD m_dwCount;                // +0x000
  DWORD m_adwNetIds[HITLOG_MAX];  // +0x004
  char m_acGuns[HITLOG_MAX];      // +0x3EC gun system id per entry
  BYTE m_abHits[HITLOG_MAX];      // +0x4E6
};

class CGfxObj;  // GfxObj.hpp

#include "AoA_SceneObj.hpp"

// The highest throttle that a player can set, the maximum speed
// (SFlightLimits::m_usMaxSpeed)
#define MAX_THROTTLE 30000u

// The bits of SShipState::m_dwControls
#define CONTROL_FORWARD 0x00001u
#define CONTROL_HOLD 0x00002u  // keep the speed (vector lock)
// a key turns the ship, so mouse and joystick don't
#define CONTROL_YAW 0x00004u
#define CONTROL_PITCH 0x00008u
#define CONTROL_ROLL 0x00010u
#define CONTROL_BACK 0x00020u
#define CONTROL_FIRE 0x00040u
#define CONTROL_BRAKE 0x00080u
#define CONTROL_LEFT 0x00100u
#define CONTROL_RIGHT 0x00200u
#define CONTROL_UP 0x00400u
#define CONTROL_DOWN 0x00800u
#define CONTROL_BACKWARDS 0x01000u  // m_dwDirection is negative, for the server
#define CONTROL_LOCKED_ON 0x02000u  // of a missile
#define CONTROL_KEEP_TURN 0x04000u
#define CONTROL_LOCK_THROTTLE 0x08000u  // the maximum speed is in force
#define CONTROL_TOO_FAST 0x10000u       // slow down first
#define CONTROL_FIRE_BLANK 0x20000u     // fires in a safe zone, does no damage
#define CONTROL_MATCH_SPEED 0x40000u    // fly as fast as the target
#define CONTROL_MOVE_ASIDE \
  (CONTROL_LEFT | CONTROL_RIGHT | CONTROL_UP | CONTROL_DOWN)

// Frame timing (AoA_Scene.cpp); m_dwTime is the current frame's time.
class CFrameStats {
 public:
  CFrameStats() {
    m_dwTime = 0u;
    m_dwDelta = 0u;
    m_dwFrames = 0u;
    m_dwTotal = 0u;
    m_dwRate = 1u;
    m_dwRateTime = 0u;
    m_dwRateFrames = 0u;
  }
  void Tick(DWORD dwNow);  // 0x40B150
  DWORD GetDelta() const { return m_dwDelta; }

  DWORD m_dwTime;        // +0x00
  DWORD m_dwDelta;       // +0x04 since the last frame
  DWORD m_dwFrames;      // +0x08
  DWORD m_dwTotal;       // +0x0C all deltas together
  DWORD m_dwRate;        // +0x10 frames per millisecond since the last one
  DWORD m_dwRateTime;    // +0x14
  DWORD m_dwRateFrames;  // +0x18
};
extern CFrameStats g_cFrameStats;  // 0x5E2E18

// A shake that dies away.
struct SShake {
  float m_fStrength;  // +0x00
  float m_fRate;      // +0x04 how fast it swings
  float m_fDecay;     // +0x08 how fast the strength goes down
  float m_fOffsetX;   // +0x0C the angles it swings to now
  float m_fOffsetY;   // +0x10
  float m_fOffsetZ;   // +0x14
  float m_fSwingX;    // +0x18 how far it is
  float m_fSwingY;    // +0x1C
  float m_fSwingZ;    // +0x20
};

// Moves the ships from tick to tick and shakes them (one global object,
// 0x5E34E0). The class name is from its log texts.
class CFlightEngine {
 public:
  // The position correction constants from the params file.
  struct SCorrection {
    float m_fRotation;     // ROTATIONALCORRECTIONCONSTANT
    float m_fPosition;     // POSITIONALCORRECTIONCONSTANT
    float m_fMaxPosError;  // MAXPOSITIONALERRORUNTILJUMP
    float m_fSkewDivisor;  // SKEWREDUCTIONDIVISOR
  };

  CFlightEngine();                              // 0x48D3E0
  ~CFlightEngine();                             // 0x448020 (empty, folded)
  void SetCorrection(SCorrection sCorrection);  // 0x48D410
  void StartShake(SShake* psShake, float fStrength, float fRate,
                  float fDecay);  // 0x4902E0
#if AOA_VERSION >= AOA_2_9_2
  static void UpdateAxes(struct SShipState* psState);
  static void UpdateTargetAxes(struct SShipState* psState);
#else
  void UpdateAxes(struct SShipState* psState);        // 0x48FBA0
  void UpdateTargetAxes(struct SShipState* psState);  // 0x48FEF0
#endif
  void Advance(struct SShipState* psState, float fTime);  // 0x48F2F0
  static void FixAxes(struct SShipState* psState);        // 0x490560
  static void FixTargetAxes(struct SShipState* psState);  // 0x4907D0
  // from 2.9.2 on:
  static void UpdateUp(struct SShipState* psState);  // from right and nose

  float GetNoseCosine(struct SShipState* psFrom,
                      struct SShipState* psTo);  // 0x490530
  // moves a ship's flight state on by the ping; with bCarryOn it never jumps to
  // the server's position and may be too fast (a missile on a client)
#if AOA_VERSION >= AOA_2_8_2
  void ProcessKinetics(class CGameShip* pcShip, float fPing, bool bCarryOn,
                       float fDist);
#else
  void ProcessKinetics(struct SShipState* psState, float fPing, bool bCarryOn,
                       float fDist);  // 0x48D430
#endif

  float m_fRotation;      // +0x00 SCorrection's values, 0.1 at first
  float m_fPosition;      // +0x04 0.02
  float m_fMaxPosError;   // +0x08 4500
  BYTE m_abPadding[0xC];  // +0x0C
  float m_fSkewDivisor;   // +0x18 4
  bool m_bUnusedA;        // +0x1C
  bool m_bUnusedB;        // +0x1D
};
typedef char CheckFlightEngine[sizeof(CFlightEngine) == 0x20u ? 1 : -1];
extern CFlightEngine* g_pcFlightEngine;  // 0x5E34E0

// How much of its acceleration and turning a ship keeps with its loaded
// missiles (ship +0x144).
struct SFlightScale {
  SFlightScale();  // 0x4C1100
  void Reset();    // 0x4C1120
  // Each of iCount torpedoes takes the part fPart off, the first iHeavy more
  float CalcAccel(int iCount, int iHeavy, float fPart);  // 0x4C1170
  void SetTurn(float fTurn);                             // 0x4C1140
  float GetAccel() const { return m_fAccel; }

  float m_fAccel;     // +0x00
  float m_fTurn;      // +0x04
  float m_fMaxAccel;  // +0x08 limits of m_fAccel
  float m_fMinAccel;  // +0x0C
  float m_fMaxTurn;   // +0x10 limits of m_fTurn
  float m_fMinTurn;   // +0x14
};

#define TURN_UNITS 5.6868f  // of a turn rate in one degree a second

// The ship's flight state (+0x04). The scene queues its address.
// Build 2.7.1 can log all of it (0x51F990): the names of the members from
// m_vTurnRate on, except the axes, follow the names in those texts.
struct SShipState {
  SShipState();                                    // 0x4C0E10
  void Reset();                                    // 0x4C0E30
  void SetVelocity(float fX, float fY, float fZ);  // 0x4C1020
  void SetPos(float fX, float fY, float fZ);       // 0x4C0FF0
  float DistanceTo(SShipState* psOther);           // 0x4C1080
  // from 2.9.2 on:
  float DistanceTo(float fX, float fY, float fZ);

  void KeepControls();  // 0x4C0FD0
  // point the ship's nose and right side
  void SetDirRight(float fDirX, float fDirY, float fDirZ, float fRightX,
                   float fRightY, float fRightZ) {
    m_vRight.x = fRightX;
    m_vRight.y = fRightY;
    m_vRight.z = fRightZ;
    m_vDir.x = fDirX;
    m_vDir.y = fDirY;
    m_vDir.z = fDirZ;
    m_vTargetRight.x = fRightX;
    m_vTargetRight.y = fRightY;
    m_vTargetRight.z = fRightZ;
    m_vTargetDir.x = fDirX;
    m_vTargetDir.y = fDirY;
    m_vTargetDir.z = fDirZ;
#if AOA_VERSION >= AOA_2_9_2
    CFlightEngine::UpdateAxes(this);
    CFlightEngine::UpdateTargetAxes(this);
#endif
  }
  // turns at these rates at once, without getting there bit by bit
  void SetSteadyTurn(float fZ, float fY, float fX) {
    m_vTurnRate.x = fX;
    m_vTurnRate.y = fY;
    m_vTurnRate.z = fZ;
    m_fTargetRoll = fZ;
    m_fTargetPitch = fY;
    m_fTargetYaw = fX;
  }
  void SetTargetVelocity(float fX, float fY, float fZ) {
    m_vTargetVelocity.x = fX;
    m_vTargetVelocity.y = fY;
    m_vTargetVelocity.z = fZ;
  }
  void SetTurnRate(float fX, float fY, float fZ) {
    m_vTurnRate.x = fX;
    m_vTurnRate.y = fY;
    m_vTurnRate.z = fZ;
  }
  const D3DVECTOR& GetPos() const { return m_vPos; }
  const D3DVECTOR& GetVelocity() const { return m_vVelocity; }
  void StopTurn() { m_fTargetYaw = m_fTargetPitch = m_fTargetRoll = 0.0f; }
  // turns at a rate in the units of GetTurnRate
  void SetYawRate(float fRate) {
    float fTurn = fRate * TURN_UNITS;
    m_fTargetYaw = fTurn;
    m_dwControls |= CONTROL_YAW;
  }
  void SetPitchRate(float fRate) {
    float fTurn = fRate * TURN_UNITS;
    m_fTargetPitch = fTurn;
    m_dwControls |= CONTROL_PITCH;
  }
  // from 2.8.2 on:
  void SetRollRate(float fRate) {
    float fTurn = fRate * TURN_UNITS;
    m_fTargetRoll = fTurn;
    m_dwControls |= CONTROL_ROLL;
  }

  void SetTargetTurn(float fX, float fY, float fZ) {
    m_fTargetRoll = fZ;
    m_fTargetPitch = fY;
    m_fTargetYaw = fX;
  }
  void StopTurning() {
    SetTurnRate(0.0f, 0.0f, 0.0f);
    StopTurn();
  }

  D3DVECTOR m_vRight;   // ship +0x004
  D3DVECTOR m_vDir;     // ship +0x010 heading
  D3DVECTOR m_vUp;      // ship +0x01C
  float m_fSpeed;       // ship +0x028 compared with the docking speed limit
  DWORD m_dwDirection;  // ship +0x02C 1 flying ahead, -1 backwards
  D3DVECTOR m_vPos;     // ship +0x030 position (CAOAWorld::IsNearSelf)
  // ship +0x03C yaw, pitch and roll; follows m_fTargetYaw, -Pitch and -Roll
  D3DVECTOR m_vTurnRate;
  D3DVECTOR m_vTurnAccel;  // ship +0x048 the same three, but always 0 here
  D3DVECTOR m_vVelocity;   // ship +0x054 (IsInWarningRange)
  D3DVECTOR m_vAccel;      // ship +0x060 a missile's push at the launch
  // ship +0x06C what damage leaves of the engine (0.1 to 1)
  float m_fEngineOutput;
  // Where the ship is heading: what the server sent last. ship +0x070 m_vPos
  // moves there; a warp gate's exit, a zone's size in x
  D3DVECTOR m_vTargetPos;
  D3DVECTOR m_vTargetRight;     // ship +0x07C m_aafAxis turns to this attitude
  D3DVECTOR m_vTargetDir;       // ship +0x088
  float m_aafTargetAxis[3][3];  // ship +0x094
  // ship +0x0B8 attitude: right, up and forward per world axis
  float m_aafAxis[3][3];
  float m_fTargetYaw;           // ship +0x0DC the turn that the pilot asks for
  float m_fTargetPitch;         // ship +0x0E0
  float m_fTargetRoll;          // ship +0x0E4
  D3DVECTOR m_vTargetVelocity;  // ship +0x0E8 that the pilot asks for
  DWORD m_dwControls;           // ship +0x0F4 CONTROL_*
  DWORD m_dwTime;               // ship +0x0F8
  bool m_bAffectedX;            // ship +0x0FC nothing reads these two
  bool m_bAffectedY;            // ship +0x0FD
  // ship +0x100 1 while CObjectAI turns the ship round; the type of a powerup
  // zone
  DWORD m_dwTurretStatus;
  DWORD m_dwControlsDisabledUntil;  // ship +0x104 no steering after a collision
  bool m_bUnusedC;          // ship +0x108 cleared when the ship is activated
  SFlightLimits m_sLimits;  // ship +0x10C the vessel's; the player, the station
                            // or the AI change them
  SShake m_sShake;          // ship +0x120 hit shake
  SFlightScale m_sFlightScale;  // ship +0x144
  BYTE m_abPadding[0xC];
  // ship +0x168 when m_dwControls is out of date
  DWORD m_dwControlsEnd;
};

#define UNUSED_ROWS 50
// What a ship keeps at +0x194 (0xD8 bytes). The client only clears and frees
// it, so its use is not known.
struct SShipUnusedTable {
  void Reset() {
    m_dwUnusedA = 0u;
    m_dwUnusedB = 0u;
    m_dwUnusedC = 0u;
    for (int i = 0; i < UNUSED_ROWS; i++) m_aiUnused[i] = 4;
    m_dwUnusedD = 0u;
  }

  DWORD m_dwUnusedA;
  DWORD m_dwUnusedB;
  DWORD m_dwUnusedC;
  DWORD m_dwUnusedD;
  int m_aiUnused[UNUSED_ROWS];  // +0x10
};

// Extra data of a terrain object (CGameShip::SetTerrainExtraInfo). Names from
// use.
struct STerrainExtraInfo {
  void SetGateExit(const D3DVECTOR& rvPos) { m_vGateExit = rvPos; }

  D3DVECTOR m_vPos;       // +0x00
  D3DVECTOR m_vDir;       // +0x0C
  D3DVECTOR m_vRight;     // +0x18
  float m_fSize;          // +0x24 of a zone
  DWORD m_dwPowerupType;  // +0x28 of a powerup zone
  int m_iType;            // +0x2C TERRAIN_*
  float m_fDensity;       // +0x30 of a powerup zone, in percent
  D3DVECTOR m_vGateExit;  // +0x34 for a warp gate
  BYTE m_abPadding[0xC0];
};

// What a terrain object is (CGameShip::m_iTerrainType; names from the objects
// made for them).
enum {
  TERRAIN_SOLID = 0,
  TERRAIN_TURRET = 1,
  TERRAIN_SAFE_ZONE = 2,
  TERRAIN_PASSABLE =
      3,  // a buoy, and models that their dummy marks as passable
  TERRAIN_HEAT_ZONE = 4,
  TERRAIN_RADIATION_ZONE = 5,
  TERRAIN_POWERUP_ZONE = 6,
  TERRAIN_WARPGATE = 7,
  TERRAIN_FLAG = 8,
  TERRAIN_DOCK = 11,
  TERRAIN_CUBE = 12,
};
// (#defines, so that the number of declarations stays as it was, docs/pch.md)
#define TERRAIN_CAPTURE_FLAG 9  // "Flag picked up by your team"
#define TERRAIN_TEAM_FLAG 10    // one of CAOAWorld::m_apcFlags
#define TERRAIN_TARGET 13       // of CAOAWorld::AddTargetOnlyObject
#if AOA_VERSION >= AOA_2_9_2
#define TERRAIN_ARENA_WARP 13  // a gate to another arena
#define TERRAIN_STOP_WARP 14   // the same; stops the ship that comes
// sets CGameShip::m_bPassable; also of CAOAWorld::AddTargetOnlyObject
#define TERRAIN_FLY_THROUGH 15
#define TERRAIN_SHOWN 16  // always seen (CAOATarget::IsVisible)
#define TERRAIN_NONE 17   // a ship, a missile or a powerup
#else
#define TERRAIN_NONE 14  // a ship, a missile or a powerup
#endif

#include "BlipTypes.h"

// What happens when a ship's shield is gone (CGameShip::m_dwDeathType; from the
// texts of DoSimpleDamage)
#define DEATH_DESTROYED 0u
#define DEATH_RESPAWN 1u
#define DEATH_DISABLED 2u
#define DEATH_DISABLED_TIMED 3u  // for a minute
#define DEATH_NEVER 4u

// The powerups (CGameShip::m_cPowerUp; from the texts of CollideWithPowerup)
#define POWERUP_MISSILE 0
#define POWERUP_SHIELD5 1
#define POWERUP_SHIELD10 2
#define POWERUP_SHIELD20 3
#define POWERUP_REPAIR 4
#define POWERUP_TYPES 5

// CGameShip::m_iDispSlot: EDisposition less one
#define DISPSLOT_FRIENDLY 0
#define DISPSLOT_UNFRIENDLY 1
#define DISPSLOT_NEUTRAL 2
#define DISPSLOT_HOSTILE 3
#define DISPSLOT_ALLIED 4
#define DISPSLOT_NONE 5

// What a ship does in a mission (its +0x328, 0x2C bytes).
struct SShipMission {
  SShipMission() {
    m_dwMode = 0u;
    m_dwTickTime = 0u;
    m_dwUnusedC = 0u;
#if AOA_VERSION >= AOA_2_9_2
    m_iWaypoint = 0;
#else
    m_iWaypoint = -1;
#endif
    m_pcMission = NULL;
    m_psGroup = NULL;
  }

  // The next two are read by the mission AI of 2.7.1 only (0x553C20).
  DWORD m_dwMode;      // +0x00 which of its three ways to act
  DWORD m_dwTickTime;  // +0x04 when it last acted
  DWORD m_dwUnusedC;
  int m_iWaypoint;  // +0x0C the waypoint it flies to, -1 before the start
#if AOA_VERSION < AOA_2_9_2
  CVarArray<class CGameShip*> m_cNeighbours;  // +0x10
#endif
  class CMission* m_pcMission;      // +0x24
  struct SMissionGroup* m_psGroup;  // +0x28 the ship's group in it
};

// A hit on a system, told to the server or by it.
struct SSystemDamage {
  class CGameShip* m_pcObj;     // +0x00
  unsigned short m_usSystemId;  // +0x04
  float m_fDeharm;              // +0x08
  float m_fCracking;            // +0x0C
};
// A list of them.
#define DAMAGELIST_START_ROOM 10u
struct SSystemDamageList {
  SSystemDamageList() {
    m_pasList = NULL;
    m_uCount = 0u;
    m_uAlloc = DAMAGELIST_START_ROOM;
    m_pasList = new SSystemDamage[m_uAlloc];
  }
  ~SSystemDamageList() { delete[] m_pasList; }
  // put rsEntry in front of entry uIndex; the list grows by half when full
  void Insert(unsigned int uIndex, const SSystemDamage& rsEntry) {
    if (m_uCount >= m_uAlloc) {
      SSystemDamage* psOld = m_pasList;
      m_uAlloc += m_uAlloc >> 1;
      m_pasList = new SSystemDamage[m_uAlloc];
      memcpy(m_pasList, psOld, m_uCount * sizeof(SSystemDamage));
      delete[] psOld;
    }
    if (uIndex >= m_uCount)
      m_pasList[m_uCount] = rsEntry;
    else {
      unsigned int i;
      for (i = m_uCount; i > uIndex; i--) m_pasList[i] = m_pasList[i - 1u];
      m_pasList[i] = rsEntry;
    }
    m_uCount++;
  }
  void Add(const SSystemDamage& rsEntry) { Insert(m_uCount, rsEntry); }

  unsigned int m_uCount;     // +0x00
  unsigned int m_uAlloc;     // +0x04
  SSystemDamage* m_pasList;  // +0x08
};

// CGameShip::SetName
#define SETNAME_QUIET 0
#define SETNAME_TELL_VIEWS 1  // through the world, which tells its views

// CGameShip::m_iFormation, how the ships of a mission's group fly
#define FORMATION_NONE 0
#define FORMATION_CROSS 1
#define FORMATION_COLUMN 2

// A ship in the game's tables (0x348 bytes).
// VTABLE: AOA_2_8_0 0x59D3A4
class CGameShip {
 public:
  CGameShip();           // 0x49C920
  virtual ~CGameShip();  // slot 0, 0x49CCA0
  virtual void Reset();  // slot 1, 0x49DAF0 back to an empty slot of the table
  virtual void Activate();  // slot 2, 0x49DD20
  virtual bool IsPlayer();  // slot 3, true for a CPlayer
  // The station disables its message list and chat edit when this is false.
  virtual bool IsOnline();          // slot 4
  virtual void PredictState();      // slot 5, 0x49F030 predict the flight state
  virtual void UpdateWatching() {}  // slot 6, 0x403850 empty

  void UpdateTimers(DWORD dwTime);   // 0x49D070
  void SetChaseTarget(bool bOn);     // 0x49CE10
  void SetTerrainType(int iType);    // 0x49CE30
  void ToggleSequentialFire();       // 0x49E850
  void FreeMission();                // 0x49E870
  class CAutoPilot* GetAutoPilot();  // 0x49E8D0
  DWORD GetLifeLeft();               // 0x49E940 0 when it has no end
  int GetShields();                  // 0x49E960
  signed char GetDamageLevel();      // 0x49E970 (name from its log text)
  float GetECM();                    // 0x49EA10
  float GetECCM();                   // 0x49EA50
  void SetLifeTime(DWORD dwTime);    // 0x49EAB0 0 clears it, else now + dwTime
  void SetVesselNames(const char* pcVessel,
                      const char* pcDatabase);  // 0x49EAE0
  // until 2.8.2:
  void SetGroup(struct SMissionGroup* psGroup, DWORD dwMissionId);  // 0x49ECA0

  void SetMission(const SShipMission* psData);  // 0x49ECC0
  // from 2.9.2 on:
  CPlayerCharacter* GetPlayerCharacter(bool bMake);
  SCharacter* GetCharacter(bool bMake);
  void FireOwnGun(class CGunSystemData* pcGun);
  void FireGun(class CGunSystemData* pcGun);
  void FreeCharacter();

  // log text: "CObject::ChangeGfxObj" (pcName NULL: the systems' own)
  bool ChangeGfxObj(const char* pcName);  // 0x49DD80
  // log text: "::DoMissileImpact"; this missile hits pcObj
  void DoMissileImpact(CGameShip* pcObj);  // 0x49DEE0
  void Refill();                           // 0x49E060 everything back to full
  // log text: "CObject::DoSimpleDamage"; true when m_fShield ran out
  bool DoSimpleDamage(float fDamage);  // 0x49E490
  void ComputeEW();                    // 0x49EBA0
  void UpdateSelf();                   // 0x49F1F0 the own ship's part of Update
  void TriggerPCGunshots();            // 0x49D180 (name from its log text)
  void TriggerNonPCGunshots();         // 0x49D5E0 the same for the other ships
  void SetDispSlot(int iSlot);         // 0x49EE20 DISPSLOT_*
  void AllocLoadTimes(unsigned int uCount);                // 0x49EF60 zeroed
  void SetTerrainExtraInfo(const STerrainExtraInfo* psT);  // 0x49EFC0

  void Update(DWORD dwFrameTime);  // 0x49CEA0
  void SyncModel(DWORD dwTime);    // 0x49D910
  void Project(CPlayer* pcViewer, CDx7Api::SView* pView,
               bool bSelf);                   // 0x49E180
  void SetAttitudeByTeam(CTeam* pcSelfTeam);  // 0x49EEA0 after a team change
  void SetEnabled(bool bOn);                  // 0x49F1A0
  void DoDamage(float fCracking, float fDetune);  // 0x49E1D0
  void SetAttacker(DWORD dwNetId);                // 0x49EA90
  int GetDispSlot() const { return m_iDispSlot; }
  void SetDisposition(int iDisposition);  // 0x49EDA0 EDisposition
  void SetName(const char* pcName,
               int iNotify);              // 0x49EB10 iNotify: SETNAME_..
  void SetShieldPercent(float fPercent);  // 0x49F1C0
  CGfxObj* GetGfxObj() const { return m_pcGfxObj; }
  int GetDisposition() const { return m_iDisposition; }
  float GetShield() const { return m_fShield; }
  float GetMaxShield() const { return m_fMaxShield; }
  int GetOwnTeamSlot() const { return m_iOwnTeamSlot; }
  int GetOtherTeamSlot() const { return m_iOtherTeamSlot; }
  int GetTerrainType() const { return m_iTerrainType; }
  void SetTerrain(bool b) { m_bTerrain = b; }
  void SetSimpleDamage(bool b) { m_bSimpleDamage = b; }
  void SetBlipType(int i) { m_iBlipType = i; }
  void SetOwnTeamSlot(int iSlot) { m_iOwnTeamSlot = iSlot; }
  void SetOtherTeamSlot(int iSlot) { m_iOtherTeamSlot = iSlot; }
  CGameShip* GetNext() const { return m_pcNext; }
  SShipState* GetState() { return &m_sState; }
  const char* GetName() const { return m_szName; }
  DWORD GetNetId() const { return m_dwNetId; }
  CTeam* GetTeam() const { return m_pcTeam; }
  CSceneObj* GetSceneObj() const { return m_pcSceneObj; }
  DWORD GetKiller() const { return m_dwKiller; }
  SShipMission* GetMission() const { return m_psMission; }
#if AOA_VERSION >= AOA_2_9_2
  int GetFormationSlot() const { return m_iFormationSlot; }
  DWORD GetArena() const { return m_dwArena; }
#endif
  bool IsClipping() const { return m_bClipping; }
  bool IsSolid() const { return m_bSolid; }
  bool IsEnabled() const { return m_bEnabled; }
  bool IsChaseTarget() const { return m_bChaseTarget; }
  CPlayer* GetOwner() const { return m_pcOwner; }
  // from 2.8.2 on:
  // The original makes an empty text with room for as many characters as the
  // name's first letter has as its code, so the name is lost.
  void SetSquadName(const char* pcName) {
    m_cSquadName = CStr((unsigned int)*pcName);
  }

  SShipState m_sState;     // +0x004 copied whole to a missile (0x168 bytes)
  DWORD m_dwLastAttacker;  // +0x16C net ID of the last ship that hit it
  DWORD m_dwLastHitTime;   // +0x170 frame time of the last hit
#if AOA_VERSION >= AOA_2_9_2
  bool m_bShowDeath;  // off for a missile that hit: no trail, no message
  bool m_bPassable;   // set by SetTerrainType for a kind to fly through
#endif
  DWORD m_dwNetId;        // +0x174 bit 31 set for the game's own ships
  DWORD* m_pdwLoadTimes;  // +0x178 per self ship, when it was last sent there
                          // (AllocLoadTimes)
  CGameShip* m_pcNext;    // +0x17C next in the game's ship list
  CGameShip* m_pcUnused;  // +0x180
  bool m_bChaseTarget;    // +0x184 the camera follows m_pcTarget
  bool m_bHeldInZone;     // +0x185 put back into the nearest safe zone when it
                          // leaves (SetHeldInZone)
#if AOA_VERSION >= AOA_2_9_2
  class CPlayerCharacter* m_pcPlayerCharacter;  // (GetPlayerCharacter)
  SCharacter* m_psCharacter;                    // (GetCharacter)
#endif
  CSceneObj* m_pcSceneObj;            // +0x188
  DWORD m_dwUnused;                   // +0x18C
  CGfxObj* m_pcGfxObj;                // +0x190
  SShipUnusedTable* m_psUnusedTable;  // +0x194
  BYTE m_bSequentialFire;  // +0x198 the coolest gun fires, not all of them
  bool m_bFiring;          // +0x199 the trigger was held in the last frame
  CStr m_cSquadName;       // +0x19C
  DWORD m_dwNextRepair;    // +0x1A8 when a docked ship is repaired next
#if AOA_VERSION >= AOA_2_9_2
  DWORD m_dwNextRangeText;  // when "Torpedo range in .. seconds" is due again
  DWORD m_dwUnusedD;
  int m_iArmText;   // the seconds of the last "seconds until torpedo armed"
  DWORD m_dwArena;  // ships of other arenas are not seen (ClearArenaObjects)
#endif
  int m_iDispSlot;     // +0x1AC DISPSLOT_*, follows m_iDisposition
  int m_iDisposition;  // +0x1B0 EDisposition
  int m_iBlipType;     // +0x1B4 BLIP_*
  bool m_bLogHits;     // +0x1B8 hits on it are logged
  // +0x1B9 reported to the warning indicator this frame
  bool m_bInWarningRange;
  DWORD m_dwFrameTime;  // +0x1BC
  int m_iDormant;       // +0x1C0 ms until it wakes, SHIP_AWAKE or SHIP_ASLEEP
  int GetCarryTime() const { return m_iCarryTime; }
  DWORD GetPingTime() const { return m_dwPing; }
  DWORD GetFps() const { return m_dwFps; }
  CGameShip* GetFlag() const { return m_pcFlag; }
  int m_iCarryTime;        // +0x1C4 ms that it may still carry its flag
  int m_iUnusedCountdown;  // +0x1C8
  float m_fShield;         // +0x1CC (SetShieldPercent)
  float m_fMaxShield;      // +0x1D0 the highest m_fShield so far
  bool m_bSimpleDamage;  // +0x1D4 one shield value, no systems (DoSimpleDamage)
  bool m_bPlayer;        // +0x1D5 set by CPlayer
  int m_iTerrainType;    // +0x1D8 TERRAIN_*
#if AOA_VERSION >= AOA_2_9_2
  int m_iSentTerrainType;  // the same, as it is sent with the ship
#endif
  bool m_bZone;         // +0x1DC
  DWORD m_dwDeathType;  // +0x1E0 DEATH_*
  CTeam* m_pcTeam;      // +0x1E4 the team the ship is on
  // +0x1E8 the terrain object it belongs to
  CGameShip* m_pcParent;
  bool m_bTerrain;             // +0x1EC no hit shake or damage scaling
  bool m_bMissile;             // +0x1ED
  bool m_bHidden;              // +0x1EE no trail, no explosion, no target
  bool m_bDead;                // +0x1EF
  bool m_bPowerup;             // +0x1F0
  char m_cPowerUp;             // +0x1F1 its type, POWERUP_*
  long m_lMaxPowerUps;         // +0x1F4 powerups that fit in its zone
  bool m_bHitBySelf;           // +0x1F8 its own shots can hit it
  DWORD m_dwPing;              // +0x1FC
  DWORD m_dwFps;               // +0x200
  int m_iShields;              // +0x204
  signed char m_cDamageLevel;  // +0x208 percent, as the server reports it
  bool m_bDamageAlarm;         // +0x209 shields are below m_fDamageAlarm
  float m_fECM;          // +0x20C from the server, used when m_bHasECM is set
  float m_fECCM;         // +0x210 the same with m_bHasECCM
  bool m_bHasECM;        // +0x214
  bool m_bHasECCM;       // +0x215
  float m_fDamageMod;    // +0x218 negative values reduce damage taken (1% per
                         // point)
  float m_fECMShift;     // +0x21C what its ECM takes off the own ship's lock
  bool m_bInvulnerable;  // +0x220
  bool m_bImmobile;      // +0x221 the chat command nomove
  bool m_bClipping;      // +0x222 the chat command clip: no collisions
  bool m_bActive;        // +0x223 the slot of the table is in use
  char m_szName[OBJECT_NAME_LEN];       // +0x224 (logged by the gunshot code)
  char m_szUpperName[OBJECT_NAME_LEN];  // +0x264 the name in upper case
  CStr m_cDatabaseName;                 // +0x2A4 of its vessel (SetVesselNames)
  CStr m_cVesselName;                   // +0x2B0
  CPlayer* m_pcTargetShip;              // +0x2BC the self ship it is after
                                        // (CAOAWorld::PlayLockWarning)
  CPlayer* m_pcOwner;                   // +0x2C0 the self ship that launched it
  DWORD m_dwLifeEnd;     // +0x2C4 when it dies by itself, 0 never (SetLifeTime)
  DWORD m_dwKiller;      // +0x2C8 net ID of the last attacker (SetAttacker)
  DWORD m_dwKillerTime;  // +0x2CC
  BYTE m_abPadding[4];
  bool m_bUnusedA;  // +0x2D4
#if AOA_VERSION >= AOA_2_9_2
  bool m_bUnusedE;
  bool m_bOtherArena;  // removed since it is not in the own arena
#endif
  bool m_bEnabled;     // +0x2D5 seen and hit; off while a taken powerup moves
  bool m_bInSafeZone;  // +0x2D6
  bool m_bInRadiationZone;  // +0x2D7
  bool m_bInHeatZone;       // +0x2D8
  bool m_bSolid;            // +0x2D9 takes part in collisions
  CGameShip* m_pcLastFlag;  // +0x2DC the flag it ran into last
  DWORD m_dwFlagTime;       // +0x2E0 until when that flag does not count again
  bool m_bUnusedB;          // +0x2E4
  STerrainExtraInfo* m_psTerrainExtra;  // +0x2E8
  class CObjectAI* m_pcAI;              // +0x2EC
  DWORD m_dwUnusedCountdown;            // +0x2F0
  bool m_bAITarget;        // +0x2F4 the AI ships attack it like a player
  float m_fDamageAlarm;    // +0x2F8 server param DAMAGEALARMPERCENTLEVEL / 100
  int m_iOwnTeamSlot;      // +0x2FC DISPSLOT_* while on the own ship's team
  int m_iOtherTeamSlot;    // +0x300 DISPSLOT_* while on another team
  bool m_bFollowsTeam;     // +0x304 its disposition depends on its team
                           // (SetAttitudeByTeam)
  float m_fBounty;         // +0x308
  bool m_bReportKill;      // +0x30C the server is told when its shield runs out
  bool m_bSelfNear;        // +0x30D another self ship is within range
  bool m_bKeepInSafeZone;  // +0x30E does not die when its owner enters a safe
                           // zone
  bool m_bPrivMode;        // +0x30F set by CAOAWorld::ProcessEnterPrivMode
  bool m_bSnapToServer;    // +0x310 jumps to the server's position
  bool m_bUnusedC;         // +0x311
  bool m_bDocked;          // +0x312 cleared by CAOAWorld::UnDockObject
  CGameShip* m_pcFlag;     // +0x314 the flag it carries
  int m_iReturnTime;       // +0x318 ms until m_bEnabled is set again
  class CAutoPilot* m_pcAutoPilot;         // +0x31C (GetAutoPilot)
  struct SMissionGroup* m_psMissionGroup;  // +0x320 its group in the mission
#if AOA_VERSION < AOA_2_9_2
  DWORD m_dwMissionId;  // +0x324
#endif
  SShipMission* m_psMission;  // +0x328
  bool m_bNearNotified;       // +0x32C "Near Dock"/"Near Resupply" shown
  bool m_bUnusedD;            // +0x32D
#if AOA_VERSION < AOA_2_9_2
  float m_fSpacing;  // +0x330 distances in its formation
  int m_iFormation;  // +0x334
#endif
  int m_iFormationSlot;             // +0x338
  SSystemDamageList m_cSystemHits;  // +0x33C told to the server
#if AOA_VERSION >= AOA_2_8_2
  DWORD m_dwGunStep;  // +0x348 ms from one gun's shot to the next one's
#endif
};

// A player record as the server sends it: a 4-byte header, then the player.
struct SYouHaveMadeAKill {
  DWORD m_dwObjectId;     // +0x00 set by 2.7.1 (0x4D6700), not read
  CGamePlayer m_cPlayer;  // +0x04
};

// cePacketUpdateStoredPlayer: a player record for another self ship. Packed.
#pragma pack(push, 1)
struct SPacketUpdateStoredPlayer {
  WORD m_wSelf;           // +0x00 0: the own ship
  CGamePlayer m_cPlayer;  // +0x02
};

#if AOA_VERSION >= AOA_2_9_2
// cePacketRemoveObject: before, it held the id alone.
struct SRemoveObject {
  unsigned short m_usShip;  // +0x00
  bool m_bDestroyed;        // +0x02
};
#endif

// cePacketCollisionKtx: one ship ran into another, which gets a new velocity.
struct SPacketCollisionKtx {
  DWORD m_dwId;           // +0x00
  DWORD uTagT;            // +0x04 the ship that is hit (the original's name)
  D3DVECTOR m_vVelocity;  // +0x08 its new velocity
};
#pragma pack(pop)

// The ids of the last few packets that a peer sent again (+0x36C), to handle
// each only once.
class CRecentIds {
 public:
  CRecentIds(unsigned int uMax);  // 0x4C3410
  ~CRecentIds();                  // 0x495F00
  void Reset();                   // 0x4C3450
  bool Add(DWORD dwId);           // 0x4C3470 false when it is there already

  DWORD* m_pdwList;      // +0x00
  unsigned int m_uNext;  // +0x04
  unsigned int m_uMax;   // +0x08
};

// The local player's ships (0x398 bytes): a ship plus its network peer and
// player record. The game reaches the first one as GetSelf().
// VTABLE: AOA_2_8_0 0x59D3C0
class CPlayer : public CGameShip {
 public:
  CPlayer();                                // 0x49F8B0
  virtual ~CPlayer();                       // 0x49FA20
  virtual void Reset();                     // 0x49FC10
  virtual void Activate();                  // 0x49FB30
  virtual bool IsPlayer() { return true; }  // 0x4DBBC0 (folded)
  virtual bool IsOnline();                  // 0x49FFB0
  virtual void UpdateWatching();            // 0x448020 (folded)
  CGameNet* GetPeer() { return m_pcNet; }
  CGamePlayer* GetPlayer() { return m_psPlayer; }
  // m_psPlayer->m_dwLoginTime; called by nothing, so only build 2.7.1 has it
  DWORD GetLoginTime();
  // Logs "CPlayer::SetPlayerInfo" and stores a copy as m_psPlayer.
  void SetPlayerInfo(CGamePlayer* pPlayer);  // 0x49FE80
  // SQUAD_ACTIVE in an entry marks the active squad.
  // until 2.8.2:
  void SetSquadList(DWORD* padwSquads, int iCount);  // 0x49FD40

  DWORD* GetEligibleSquadList(unsigned int* puEntries);  // 0x49FE50

  CGameNet* m_pcNet;       // +0x348
  void* m_pvUnusedBuffer;  // +0x34C
  DWORD m_dwUnusedA;       // +0x350
  // +0x354 self index of who wrote last
  BYTE m_ucLastSender;
  float m_fCareDistance;    // +0x358 10000 as MINCAREDISTANCE, 3000 while
                            // watching another (inferred)
  CGamePlayer* m_psPlayer;  // +0x35C the local player (name: 2.7.1)
  CGameShip* m_pcTarget;    // +0x360
  bool m_bOnline;           // +0x364 in the game of a server that answers
  bool m_bUnusedA;          // +0x365
  bool m_bUnusedB;          // +0x366
  bool m_bUnusedC;          // +0x367
  bool m_bPlayerInfoSet;    // +0x368 cleared while SetPlayerInfo runs
  // +0x36C ids of the repeated packets that came already
  CRecentIds* m_pcRetryIds;
  CStr m_cVersion;         // +0x370 client version, "%03d%03d%03d"
  DWORD m_dwActiveSquad;   // +0x37C
  DWORD* m_pdwSquads;      // +0x380 (SetSquadList)
  unsigned int m_uSquads;  // +0x384
  DWORD m_dwUnusedB;       // +0x388
  bool m_bRetries;  // +0x38C packets are sent again until they are confirmed
  void* m_pvCustomVessel;  // +0x390 an SSelfShipData for the next refit
  bool m_bRefitted;        // +0x394 m_pvCustomVessel was put on at this dock
};

// The top bits of a net ID say where its ship is kept
#define NETID_SELF 0x80000000u
#define NETID_SHIP 0x40000000u
#define NETID_LIST 0x20000000u
#define NETID_TABLE 0x10000000u
#define NETID_INDEX_MASK 0xFFFFu  // the ship's place in its list
#define NETID_PLAYER_MASK 0xFFu   // of a player's ship
#define SHIPID_TABLE 0x4000u      // in the lower half, of a ship in the table
#define SHIPID_INDEX_MASK 0xFFFu  // and its place there

// A terrain object that belongs to another one.
struct STerrainChild {
  STerrainChild() {
    m_pcShip = NULL;
    m_psNext = NULL;
  }

  CGameShip* m_pcShip;      // +0x00
  STerrainChild* m_psNext;  // +0x04
};

// A terrain object with the turrets and flags that belong to it: the turrets
// work for the team that has enough of its flags.
struct STerrainGroup {
  STerrainGroup() {
    m_pcParent = NULL;
    m_psNext = NULL;
    m_psChildren = NULL;
    m_bNowActive = true;
    m_bActive = true;
    m_fFlags = 0.0f;
    m_pcTeam = NULL;
  }

  CGameShip* m_pcParent;        // +0x00
  bool m_bActive;               // +0x04 as the clients were told
  bool m_bNowActive;            // +0x05
  CTeam* m_pcTeam;              // +0x08 whose flags they are
  float m_fFlags;               // +0x0C how many flags there are
  STerrainChild* m_psChildren;  // +0x10
  STerrainGroup* m_psNext;      // +0x14
};

// Where a terrain object is now, as the server sends it. Up to 9 in a message;
// id 0 ends them.
struct STerrainKinetics  // 0x34 bytes
{
  DWORD m_dwNetId;       // +0x00
  CVector m_vPos;        // +0x04
  CVector m_vDir;        // +0x10
  CVector m_vRight;      // +0x1C
  float m_fTargetRoll;   // +0x28
  float m_fTargetPitch;  // +0x2C
  float m_fTargetYaw;    // +0x30
};

class CGfxItemBase;

// The terrain objects (+0xDDC50).
class CTerrainObjectHandler {
 public:
  CTerrainObjectHandler();   // 0x4984B0
  ~CTerrainObjectHandler();  // 0x498510
  void Clear();              // 0x498520
  void CreateTerrainFromGfxInfo(CGfxItemBase* pcGfx,
                                const CMatrix* pcMatrix);  // 0x498630
  void ReadInTerrain(const char* pcFile);                  // 0x499030
  void WriteOutTerrain(const char* pcFile);                // 0x499490
  // bSave writes them all to temp.trn after it
  CGameShip* AddTerrainObject(const char* pcDatabase, const char* pcName,
                              STerrainExtraInfo* psInfo,
                              bool bSave);  // 0x499A50
  // the same, placed as psState
  CGameShip* AddObjectAt(const char* pcDatabase, const char* pcName,
                         SShipState* psState, int iType,
                         bool bSave);  // 0x49A100
  // These change the object at a place.
  void Destroy(SShipState* psState);                      // 0x49A1A0
  void Align(SShipState* psState);                        // 0x49A1F0
  void SetTurnRate(SShipState* psState, int iRate);       // 0x49A4D0
  void SetName(SShipState* psState, const char* pcName);  // 0x49A550
  void SetDamage(SShipState* psState, DWORD dwDamage);    // 0x49A5B0
  void SetDeathType(SShipState* psState, int iType);      // 0x49A630
  CGameShip* FindTerrain(SShipState* psState);            // 0x49AAA0
  CGameShip* GetLast();                                   // 0x49A990
  CGameShip* Add(const char* pcName);                     // 0x49A9B0
  void
  UpdateTurretGroups();  // 0x49A250 turns the turrets of the groups on or off
  void SetKineticsByPacket(
      const BYTE* pbMsg);  // 0x49A690 (a client comm message)
  void BuildGroups();      // 0x49A7C0
  void AddArenaObjects();  // 0x49AC30 the terrain's gates, docks and cubes

  void FreeGroups() {
    while (m_psGroups) {
      while (m_psGroups->m_psChildren) {
        STerrainChild* psNext = m_psGroups->m_psChildren->m_psNext;
        delete m_psGroups->m_psChildren;
        m_psGroups->m_psChildren = psNext;
      }
      STerrainGroup* psNextGroup = m_psGroups->m_psNext;
      delete m_psGroups;
      m_psGroups = psNextGroup;
    }
  }
  DWORD NewId() { return m_dwNextId++; }
  bool HasWarpGates() const { return m_bWarpGates; }

  CGameShip* m_pcFirst;       // +0x00
  bool m_bOffline;            // +0x04 set by CAOAWorld::GetObject
  bool m_bAllowOnline;        // +0x05
  DWORD m_dwNextId;           // +0x08 NETID_LIST to start
  STerrainGroup* m_psGroups;  // +0x0C
  float m_fFlagPercent;       // +0x10 server param "FLAGPERCENTONTEAM"
  long m_lObjectTeamStart;    // +0x14 server param "OBJECTTEAMSTARTAT"
  bool m_bWarpGates;     // +0x18 make the warp gates of the scene; never set
  bool m_bLoadReported;  // +0x19
};

struct CAOAZoneHandler;  // the terrain's zones (+0xDDC80; ZoneHandler.hpp)

// A target window's number: the one in use, and none (CAOATarget::FindWindow)
#define TARGETWINDOW_CURRENT 0xFFu
#define TARGETWINDOW_NONE 0xFFu
#define TARGETSLOT_COUNT 10  // targets that keys keep and call back
#define TARGETSLOT_CONTEXTS 4

// The target windows: which ship each of them shows, how far it is locked, and
// the search for the next one (+0xDDC9C of CAOAWorld). The class name is from
// its log texts.
class CAOATarget {
 public:
  CAOATarget(BYTE ucWindows);          // 0x4A1FC0
  ~CAOATarget();                       // 0x4A2290
  CGameShip* GetEntry(BYTE ucWindow);  // 0x4A2390
  // whether pcShip can be shown in a target window for iDisposition (0: any)
  bool IsTargetable(CGameShip* pcShip, int iDisposition);  // 0x4A3430
  // give a window the next (or previous) target of a disposition (0: of the
  // current target's; window 0xFF: the current one)
  void StepTarget(bool bNext, int iDisposition, BYTE ucWindow);  // 0x4A2E70
  float GetPercentLock(BYTE ucWindow);                           // 0x4A2670
  // log text: "::MakeTarget"; make a window's target the last one of
  // iDisposition
  void MakeTarget(int iDisposition, BYTE ucWindow);  // 0x4A26D0
  void TargetNearest(int iDisposition);              // 0x4A2890
  void UpdateLocks();                                // 0x4A2B50
  CGameShip* TargetNextTableShip();                  // 0x4A2DE0
  void RecallSlotTarget(
      BYTE ucSlot, BYTE ucWindow);  // 0x4A2FB0 the reverse of SetSlotTarget
  void SetContext(BYTE ucContext);  // 0x4A3500 (name from its log text)
  DWORD FindPrevTarget(int iDisposition);  // 0x4A3C40
  bool HasShip(DWORD dwNetId);             // 0x4A3190
  bool IsVisible(CGameShip* pcShip);       // 0x4A40C0
  CGameShip* GetFocusShip();               // 0x4A2510
  class CTargetWindow* GetWindow(BYTE ucWindow) { return m_cWindows[ucWindow]; }
  BYTE GetCurWindow() const { return m_cWindow; }
  BYTE GetEntryCount() const { return m_ucEntries; }
  BYTE FindWindow(DWORD dwNetId);  // 0x4A2350 0xFF when no window shows it
  void SetRange(int iNear, int iFar) {
    m_iNear = iNear;
    m_iFar = iFar;
  }
  void StepWindow(bool bForward);  // 0x4A2EF0 wraps at m_ucEntries
  void SetWindowTarget(BYTE ucWindow, DWORD dwNetId);  // 0x4A3530
  // lock a window (0xFF: the current one) at fPercent (0-100) of m_fLockScale
  void SetPercentLock(float fPercent, BYTE ucWindow);  // 0x4A31C0
  // say whether the lock of a window (0xFF: the current one) is complete; one
  // that is not starts anew
  void SetWindowLocked(char cLocked, BYTE ucWindow);  // 0x4A3260
  void SetSlotTarget(BYTE ucSlot, BYTE ucWindow);     // 0x4A2F30
  // show pcShip in a window (0xFF: the current one)
  void SetTarget(CGameShip* pcObj, BYTE ucWindow);  // 0x4A32D0
  void SetWindowShip(BYTE ucWindow, int iDisposition,
                     DWORD dwNetId);   // 0x4A36A0
  DWORD FindTarget(int iDisposition);  // 0x4A3850
  DWORD GetWindowTarget(BYTE ucWindow) { return m_pdwWindowTarget[ucWindow]; }
  // give every window a default target, then read the lock tuning values
  void ResetWindows();  // 0x4A3340

  DWORD m_dwUnused;
  float m_fLastUpdate;  // +0x04 when UpdateLocks last ran
  int GetNear() const { return m_iNear; }
  int GetFar() const { return m_iFar; }
  int m_iNear;               // +0x08 only what is at least so far away
  int m_iFar;                // +0x0C and at most so far can be targeted
  BYTE m_ucEntries;          // +0x10
  char m_cWindow;            // +0x11 the current target window
  DWORD* m_pdwWindowTarget;  // +0x14 net ID shown in each target window
  float* m_pfWindowLock;     // +0x18 lock level of each target window
  BYTE* m_pbWindowLocked;    // +0x1C whether its lock is complete
  DWORD* m_pdwDispTarget;    // +0x20 the last target of each disposition
  BYTE m_ucContext;          // +0x24 clamped to 4
  DWORD m_adwSlotTarget[TARGETSLOT_CONTEXTS * TARGETSLOT_COUNT +
                        1];  // +0x28 indexed (m_ucContext+1)*(slot+1)
  CVarArray<class CTargetWindow*> m_cWindows;  // +0xCC one per target window
  float m_fLockScale;            // +0xE0 what a 100% lock is (FULLLOCKONLEVEL)
  float m_fEcmShiftLockDegrade;  // +0xE4 ECMSHIFTLOCKDEGRADEFACTOR
  float m_fMissileLockAccel;     // +0xE8 MISSILELOCKACCELFACTOR
  float m_fLockAccumPerSecond;   // +0xEC LOCKACCUMPERSECOND
  float m_fEWBaseLockOnLevel;    // +0xF0 EWBaseLockOnLevel
  DWORD m_dwTableShip;           // +0xF4 the last table ship targeted
};

// New turn rates for the own ship (CAOAWorld::SetSelfTurnRates). A pair with
// a zero first word is left alone.
struct SPacketManueverChange {
  unsigned short m_usYawAccel;    // +0x00
  unsigned short m_usYawRate;     // +0x02
  unsigned short m_usPitchAccel;  // +0x04
  unsigned short m_usPitchRate;   // +0x06
  unsigned short m_usRollAccel;   // +0x08
  unsigned short m_usRollRate;    // +0x0A
};

// Request handed to CAOAWorld::ObjectToTeam (0x30 bytes, built on the stack).
struct SPacketObjectToTeam {
  DWORD m_dwObjectId;       // +0x00 the ship's net id
  DWORD m_dwTeamTag;        // +0x04
  DWORD m_dwOwner;          // +0x08 the team's owner; never set by the builders
  char m_szTeam[NAME_LEN];  // +0x0C
  bool m_bFound;            // +0x2C cleared by ObjectToTeam
  bool m_bEnabled;          // +0x2D

  void SetObject(DWORD dwObjectId) { m_dwObjectId = dwObjectId; }
  void SetTeam(const char* pcTeam, DWORD dwTag) {
    m_dwTeamTag = dwTag;
    strcpy(m_szTeam, pcTeam);
  }
};

// An entry of the member list that a team frees.
struct STeamMember {
  DWORD m_dwMember;       // +0x00 who it is; 2.7.1 looks for it (0x52C230)
  STeamMember* m_pcNext;  // +0x04
};

// A team (TeamHdlr).
class CTeam {
 public:
  CTeam();   // 0x4C9940 name "--"
  ~CTeam();  // 0x4C9980 frees the member list

  char m_szName[NAME_LEN];  // +0x00
  DWORD m_dwTag;            // +0x20
  bool m_bUnused;           // +0x24
  int m_iShips;             // +0x28 how many ships are on it
  CTeam* m_pcNext;          // +0x2C
  CPlayer* m_pcOwner;       // +0x30
  CPlayer* GetOwner() const { return m_pcOwner; }
  STeamMember* m_pcMembers;  // +0x34
};

// The game's team handler (+0xDDB54, "m_pcteamHdlr").
class CTeamHdlr {
 public:
  CTeamHdlr();                      // 0x4C99B0
  ~CTeamHdlr();                     // 0x4C99C0
  CTeam* Find(const char* pcName);  // 0x4C9D20 by name
  CTeam* FindByTag(DWORD dwTag);    // 0x4C9D80
  // log text: "CTeamHdlr::ObjectToTeam3"
  CTeam* ObjectToTeam(CGameShip* pcShip, const char* pcName,
                      DWORD dwTag);                // 0x4C9CD0
  CTeam* Create(const char* pcName, DWORD dwTag);  // 0x4C9A30
  void Remove(CGameShip* pcShip);  // 0x4C9B40 takes the ship off its team
  // log text: "CTeamHdlr::ObjectToTeam1"
  CTeam* ObjectToTeam(CGameShip* pcShip, CTeam* pcTeam);  // 0x4C9BD0

  // Takes pcTeam off the list and deletes it.
  void Delete(CTeam* pcTeam) {
    if (!m_pcFirst) return;
    CTeam* pcPrev = NULL;
    for (CTeam* pc = m_pcFirst; pc; pc = pc->m_pcNext) {
      if (pc == pcTeam) {
        if (pcPrev)
          pcPrev->m_pcNext = pc->m_pcNext;
        else
          m_pcFirst = pc->m_pcNext;
        delete pc;
        return;
      }
      pcPrev = pc;
    }
  }

  CTeam* m_pcFirst;   // +0x00
  DWORD m_dwLastTag;  // +0x04 the highest tag given out
};

// How a game is won (CGameRuleHdlr::m_dwGameType, from the texts of 2.7.1).
#define GAMETYPE_NONE 0u
#define GAMETYPE_TIME 1u       // the highest score when the time is up
#define GAMETYPE_SCORE 2u      // the first team to a score
#define GAMETYPE_LAST_TEAM 3u  // the last team standing
#define GAMETYPE_FLAG 4u       // the other team's flag

// The teams of a game with rules and their players (+0xDDCD4; the name is
// from its log texts).
class CGameRuleHdlr {
 public:
  // A player of a team.
  struct SPlayer {
    SPlayer() {
      m_pcNext = NULL;
      m_pcShip = NULL;
      m_dwDeaths = 0u;
      m_lScore = 0;
      m_bSpectating = false;
    }

    CGameShip* m_pcShip;  // +0x00
    DWORD m_dwDeaths;     // +0x04 counted by 2.7.1 only (0x513D90)
    long m_lScore;        // +0x08 when it joined the team
    bool m_bSpectating;   // +0x0C set by 2.7.1 only (0x5140B0): it is out
    SPlayer* m_pcNext;    // +0x10
  };
  struct STeam {
    STeam() {
      m_pcNext = NULL;
      m_pcPlayers = NULL;
    }

    SPlayer* m_pcPlayers;  // +0x00
    CTeam* m_pcTeam;       // +0x04
    STeam* m_pcNext;       // +0x08
  };

  CGameRuleHdlr();  // 0x4B8FB0
  ~CGameRuleHdlr() { RemoveAll(); }
  void RemoveAll();                                  // 0x4B8FD0
  void AddTeam(CTeam* pcTeam);                       // expanded inline
  void AddToTeam(CTeam* pcTeam, CGameShip* pcShip);  // 0x4B9030
  void Remove(CGameShip* pcShip);                    // 0x4B9140
  bool HasTeam(CTeam* pcTeam);                       // 0x4B91D0

  // The rules themselves are in 2.7.1 only (0x513CE0-0x514390).
  DWORD m_dwGameType;       // +0x00 GAMETYPE_*
  bool m_bActive;           // +0x04
  DWORD m_dwEndTime;        // +0x08 of GAMETYPE_TIME
  DWORD m_dwScoreToWin;     // +0x0C of GAMETYPE_SCORE
  DWORD m_dwDeathsAllowed;  // +0x10 of GAMETYPE_LAST_TEAM
  STeam* m_pcTeams;         // +0x14
};

// cePacketRemoteLogout: asks to leave private mode, or says so. Packed.
#pragma pack(push, 1)
struct SExitPrivMode {
  DWORD m_dwObjectId;  // +0x00 the ship's net id
};
#pragma pack(pop)

// cePacketRemotePassword: asks for private mode; the server's answer names the
// ship. Packed.
#pragma pack(push, 1)
struct SEnterPrivMode {
  char m_acPassword[OBJECT_NAME_LEN + 1];  // +0x00 only to the server
  DWORD m_dwObjectId;  // +0x41 the ship's net id; always sent as 0
  DWORD m_dwUnused;    // +0x45 only to the server
};
#pragma pack(pop)

#if AOA_VERSION >= AOA_2_9_2
#include "ChatMsg.h"
#endif
#include "AoA_MissionData.hpp"
#if AOA_VERSION >= AOA_2_9_2
#include "Character.hpp"
#endif

// The missions on disk, read and written by name. The class name and
// GetScenario are from its log messages.
class CScenarioHdlr {
 public:
  CScenarioHdlr();                                                // 0x4C34C0
  ~CScenarioHdlr();                                               // 0x4C34D0
  void Init(const char* pcFile, DWORD dwUnused);                  // 0x4C3510
  bool GetScenario(const char* pcName, CMission* pcMissionData);  // 0x4C35C0
  void SetScenario(const char* pcName, CMission* pcMission);      // 0x4C3770
  const char* GetNameList();                                      // 0x4C38D0

  class CDataHandler* m_pcDataHdlr;  // +0x00
  DWORD m_dwUnused;                  // +0x04
  char* m_pcNameList;                // +0x08 what GetNameList returns
  BYTE m_abPadding[0x40];
};

#define ARENA_NAME_LEN 0x3C
// An entry of the arena list the server sends (0x68 bytes).
struct SArenaListEntry {
  char m_szServer[NAME_LEN];      // +0x00 FindArenas compares it
  char m_szName[ARENA_NAME_LEN];  // +0x20 "_all" stands for every arena
  DWORD m_dwId;                   // +0x5C
  DWORD m_adwUnused[2];
};

// A squad and its members as the station sends them (job 12).
struct SSquadInfo  // 0x28 bytes
{
  char m_acName[NAME_LEN];  // +0x00
  DWORD m_dwId;             // +0x20
  DWORD m_dwLeader;         // +0x24
};
struct SSquadInfoMember  // 0x28 bytes
{
  char m_acName[NAME_LEN];  // +0x00
  DWORD m_dwUnused;         // +0x20
  DWORD m_dwId;             // +0x24
};

struct SIgnoredName {
  SIgnoredName() { m_psNext = NULL; }

  CStr m_cName;            // +0x00
  SIgnoredName* m_psNext;  // +0x0C
};

// The players whose messages are not shown (+0xDDC7C of CAOAWorld). The class
// name is from its log text.
class CIgnore {
 public:
  CIgnore();                                    // 0x4C49D0 (folded)
  ~CIgnore();                                   // 0x4956F0
  void AddToIgnoreList(const char* pcName);     // 0x495730
  void Remove(const char* pcName);              // 0x4957D0
  void ReadInIgnoreList(const char* pcFile);    // 0x495860
  void WriteOutIgnoreList(const char* pcFile);  // 0x495920
  void Clear() {
    while (m_psFirst) {
      SIgnoredName* psNext = m_psFirst->m_psNext;
      SAFE_DELETE(m_psFirst);
      m_psFirst = psNext;
    }
  }
  bool IsIgnored(const char* pcName);  // 0x4959A0

  SIgnoredName* m_psFirst;  // +0x00
};

// An object a spawner puts out from time to time.
struct SSpawnedObject {
  SSpawnedObject() {
    m_pcNext = NULL;
    m_pcShip = NULL;
  }

  CGameShip* m_pcShip;       // +0x00 NULL when it is gone
  char m_acName[NAME_LEN];   // +0x04
  char m_acType[NAME_LEN];   // +0x24
  float m_fX;                // +0x44 where it appears
  float m_fY;                // +0x48
  float m_fZ;                // +0x4C
  SSpawnedObject* m_pcNext;  // +0x50
};

// A spawner and its objects.
struct SSpawner {
  SSpawner() {
    m_pcObjects = NULL;
    m_pcNext = NULL;
  }
  ~SSpawner() { SAFE_DELETE(m_pcObjects); }

  CGameShip* m_pcShip;          // +0x00
  DWORD m_dwNextTime;           // +0x04 when it puts out the next one
  DWORD m_dwInterval;           // +0x08 give or take a quarter
  SSpawner* m_pcNext;           // +0x0C
  SSpawnedObject* m_pcObjects;  // +0x10
};

// Every spawner of a mission.
class CSpawnObjectHdlr {
 public:
  CSpawnObjectHdlr();  // 0x4C49D0
  ~CSpawnObjectHdlr() { RemoveAll(); }
  void RemoveAll();  // 0x4C49E0
  void Add(CGameShip* pcSpawner, const char* pcName, const char* pcType,
           float fX, float fY, float fZ,
           DWORD dwInterval);                  // 0x4C4A20
  void ClearSpawnedObject(CGameShip* pcShip);  // 0x4C4C40

  SSpawner* Find(CGameShip* pcShip) {
    for (SSpawner* pcSpawner = m_pcFirst; pcSpawner;
         pcSpawner = pcSpawner->m_pcNext)
      if (pcSpawner->m_pcShip == pcShip) return pcSpawner;
    return NULL;
  }

  SSpawner* m_pcFirst;  // +0x00
};
#pragma pack(push, 1)
#define PACKED_NAME_LEN 0x14
#define MISSILES_PER_LAUNCH 16
#define RATING_CONSTANTS 3
#define ITEM_DATABASE_LEN 0x24
#define REMOTE_PASSWORD_LEN 0x14
#define OBJECT_FILE_LEN 0x50
// the object database that all objects come from
#define OBJECT_DATABASE_FILE "AoAObjects.odb"
// the scripts of the computer players, and the one of all turrets
#define SCRIPT_FILE "scripts.aoa"
#define TURRET_SCRIPT "gen_turret.scr"
// The packet that LoadPlayer takes.
struct SLoadPlayer {
  char m_szVesselName[PACKED_NAME_LEN];    // +0x00
  char m_szDataBaseName[PACKED_NAME_LEN];  // +0x14
  DWORD m_dwNetId;                         // +0x28
  char m_szTeam[PACKED_NAME_LEN];          // +0x2C
  DWORD m_dwTeamTag;                       // +0x40
  BYTE m_ucOwnTeamSlot;                    // +0x44
  BYTE m_ucOtherTeamSlot;                  // +0x45
  CGamePlayer m_cPlayer;                   // +0x46
  float m_fX;                              // +0x1E4
  float m_fY;                              // +0x1E8
  float m_fZ;                              // +0x1EC
  bool m_bHasPlayer;                       // +0x1F0 m_cPlayer is filled in
  BYTE m_ucCustomConfig;                   // +0x1F1
#if AOA_VERSION >= AOA_2_9_2
  DWORD m_dwArena;  // +0x1B2 0: that of the own ship
#endif
};

// The packet that LoadObject takes.
struct SLoadObject {
  DWORD GetNetId() const { return m_dwNetId; }

  char m_szVesselName[NAME_LEN];    // +0x00
  char m_szDataBaseName[NAME_LEN];  // +0x20
  char m_szName[NAME_LEN];          // +0x40
  DWORD m_dwNetId;                  // +0x60
  int m_iTerrainType;               // +0x64
  DWORD m_dwLifeTime;               // +0x68 for CGameShip::SetLifeTime
  char m_szTeam[NAME_LEN];          // +0x6C
  DWORD m_dwTeamTag;                // +0x8C 0: gets a numbered team
  BYTE m_ucOwnTeamSlot;             // +0x90
  BYTE m_ucOtherTeamSlot;           // +0x91
  float m_fX;                       // +0x92
  float m_fY;                       // +0x96
  float m_fZ;                       // +0x9A
  CVector m_vGateExit;              // +0x9E for TERRAIN_WARPGATE
  DWORD m_dwOwnerId;                // +0xAA
  DWORD m_dwMaxYawAccel;            // +0xAE m_usMaxYawAccel of some
  BYTE m_abPadding[8];              // +0xB2
  bool m_bTarget;                   // +0xBA shown in the target window
#if AOA_VERSION >= AOA_2_9_2
  DWORD m_dwArena;  // +0xBB 0: the own ship's
#endif
};
#pragma pack(pop)

#pragma pack(push, 1)
// Turns an object into a missile, as the server sends it
// (CAOAWorld::ObjectToMissile).
struct SFireMissile {
  enum { ceMaxNameSize = 0x20 };

  float m_fLock;                        // +0x00 percent
  DWORD m_dwTarget;                     // +0x04
  DWORD m_dwOwner;                      // +0x08 the ship that fired it
  int m_iCount;                         // +0x0C missiles in this launch
  DWORD m_adwIds[MISSILES_PER_LAUNCH];  // +0x10 their net ids
  char m_szVesselName[NAME_LEN];        // +0x50
  // +0x70 the owner's system that it leaves from
  char m_szSystemName[NAME_LEN];
  WORD m_wSystemId;  // +0x90 the target's system that it is after
};
#pragma pack(pop)
// from 2.9.2 on:
// cePacketFireTorpedo: where the torpedo starts, and how.
struct SFireTorpedo {
  DWORD m_dwTarget;       // +0x00
  DWORD m_dwOwner;        // +0x04
  D3DVECTOR m_vPos;       // +0x08
  D3DVECTOR m_vVelocity;  // +0x14
  BYTE m_abUnused[4];     // +0x20
};

// A player's score as position updates carry it.
struct SShotStats {
  short m_sKills;        // +0x00
  short m_sDeaths;       // +0x02
  long m_lScore;         // +0x04
  float m_fRating;       // +0x08
  DWORD m_dwShotsFired;  // +0x0C
  DWORD m_dwShotsHit;    // +0x10
  WORD m_wServerStatA;   // +0x14
  DWORD m_dwRatingWon;   // +0x18
  DWORD m_dwRatingLost;  // +0x1C
  bool m_bValid;         // +0x20
  bool m_bFullStats;     // +0x21 with the shots (UPDATE_STATS)
};

class CCrc  // only its name is known, from a log text
{};

// The scores (+0xDDC8C).
class CScoreHdlr {
 public:
  CScoreHdlr(float fRatingConstant1, float fRatingConstant2,
             float fRatingConstant3);                              // 0x495CB0
  ~CScoreHdlr();                                                   // 0x495CF0
  WORD GetChecksum(CGamePlayer* psPlayer);                         // 0x495D10
  void GetStats(CGamePlayer* psPlayer, SShotStats* psStats);       // 0x495D80
  void SetStats(SShotStats sStats, CGamePlayer* psPlayer);         // 0x495E20
  void ProcessDeathStats(CPlayer* pcSelf, CGamePlayer* psPlayer);  // 0x495E70
  void SetRatingConstants(float fRatingConstant1, float fRatingConstant2,
                          float fRatingConstant3);  // 0x495EA0

  CCrc* m_pcCrc;  // +0x00 (its log text calls it so)
  float m_afRatingConstants[RATING_CONSTANTS];  // +0x04 server params
                                                // "RATINGCONSTANT_1" to 3
};

// What the flight scene shows of the objects around the player
#define SHOW_NAME_RANGE 45000.0f    // a ship's name
#define SHOW_SHAPE_RANGE 15000.0f   // beyond it only a dot
#define SHOW_TURRET_RANGE 41000.0f  // turrets and powerups
#define SHOW_FLAG_RANGE 81000.0f
// turrets, powerups and flags also when met so soon, in s
#define SHOW_MEET_TIME 30.0f

// Distances and speeds are shown in meters ("The max is 3000m/s", the lesson on
// speed says)
#define UNITS_PER_METER 10

// Hits shake no ship that is as large as this
#define SHAKE_MAX_RADIUS 1000.0f

// CGameShip::m_iDormant, when it isn't the time until the ship wakes
#define SHIP_AWAKE -1
#define SHIP_ASLEEP 0  // until the server wakes it

#define GROUP_TURRETS 50  // at most in one group
// Turrets that change hands, as the server sends them (log text
// "ProcessTurretGroupStatus").
struct SPacketTurretGroupStatus {
  DWORD m_dwAwake;                    // +0x00 0: they are shut down
  DWORD m_adwObjects[GROUP_TURRETS];  // +0x04 net ids, 0 ends the list
  char m_szTeam[NAME_LEN];            // +0xCC
};

// SAIEvent::m_dwType, after the scripts' keywords
#define EVENT_TIME 0
#define EVENT_DAMAGE 1  // never sent

// What happened, for the scripts: CAOAWorld::UpdateTimers hands it to
// CAIScriptHdlr::ProcessEvent.
struct SAIEvent {
  DWORD m_dwType;  // +0x00 EVENT_TIME
  DWORD m_dwTime;  // +0x04 g_pcTime->m_dwNow
};

// A player moved to another squad.
struct SPlayerSquadTransfer {
  DWORD m_dwPlayer;  // +0x00 the player's m_dwId
  DWORD m_dwLeader;  // +0x04 the new squad's leader
  DWORD m_dwSquad;   // +0x08 the new squad (0 = none)
};

// Turns an object's m_bHeldInZone on or off.
struct SHeldInZone {
  DWORD m_dwObjectId;  // +0x00
  BYTE m_bHeld;        // +0x04
};

// A squad leader change as the server sends it.
struct SNewSquadLeader {
  DWORD m_dwSquad;      // +0x00 compared with the player's m_dwSquad
  DWORD m_dwOldLeader;  // +0x04
  DWORD m_dwNewLeader;  // +0x08
};

// A game parameter the server sets by name (CAOAWorld::SetParam).
struct SPacketSetParam {
  char m_acName[OBJECT_NAME_LEN];  // +0x00 lower-cased in place
  float m_fValue;                  // +0x40
};

// A self ship's vessel and what it carries (CAOAWorld::SetSelfShip).
#pragma pack(push, 1)
struct SSelfShipData {
  struct SItem {
    WORD m_wId;  // +0x00 0: none; bit 15: a system's id, bit 14: a pod type's
    BYTE m_bySystem;  // +0x02 the ship system it goes to
  };
  enum { MAX_ITEMS = 0x80 };

  BYTE m_bySelf;                  // +0x00 index into m_acSelf (0: the own ship)
  char m_szVesselName[NAME_LEN];  // +0x01
  char m_szDataBaseName[ITEM_DATABASE_LEN];  // +0x21
  SItem m_asItems[MAX_ITEMS];                // +0x45
};
#pragma pack(pop)

// A growable pointer list kept inline in CAOAWorld: count, room (10 to start)
// and the buffer, grown by half when full.
template <class T>
struct CGrowList {
  enum { START_ROOM = 10 };

  CGrowList() {
    m_pacList = NULL;
    m_uCount = 0u;
    m_uAlloc = START_ROOM;
    m_pacList = new T[m_uAlloc];
  }
  ~CGrowList() { delete[] m_pacList; }

  void RemoveAll() {
    m_uCount = 0u;
    delete[] m_pacList;
    m_uAlloc = START_ROOM;
    m_pacList = new T[m_uAlloc];
  }

  unsigned int m_uCount;  // +0x00
  unsigned int m_uAlloc;  // +0x04
  T* m_pacList;           // +0x08

  void Insert(unsigned int uPos, const T& rcItem) {
    if (m_uCount >= m_uAlloc) {
      T* pOld = m_pacList;
      m_uAlloc += m_uAlloc >> 1;
      m_pacList = new T[m_uAlloc];
      memcpy(m_pacList, pOld, m_uCount * sizeof(T));
      delete[] pOld;
    }
    unsigned int i = m_uCount;
    if (uPos >= m_uCount)
      m_pacList[i] = rcItem;
    else {
      for (; i > uPos; i--) m_pacList[i] = m_pacList[i - 1u];
      m_pacList[i] = rcItem;
    }
    m_uCount++;
  }
  void Add(const T& rcItem) { Insert(m_uCount, rcItem); }
};

#pragma pack(push, 1)
// An order to the wing.
struct SWingTarget {
  enum { ORDER_FORM_UP = 8, ORDER_ATTACK = 12 };
  BYTE m_byOrder;  // +0x00
  DWORD m_dwFrom;  // +0x01 the net id of the one who gives it
};
#pragma pack(pop)

// from 2.9.2 on:
// What happened to a flag (CAOAWorld::ProcessFlagStatus).
struct SFlagStatus {
  DWORD m_dwHolder;        // +0x00 0 for none
  DWORD m_dwFlagId;        // +0x04
  float m_fX, m_fY, m_fZ;  // +0x08
  DWORD m_bEnabled : 1;    // +0x14
  DWORD m_bSilent : 1;     // no text in the scene
  DWORD m_bScored : 1;     // brought home
};

// A player goes to another arena.
struct SPlayerArena {
  DWORD m_dwArena;   // +0x00
  DWORD m_dwPlayer;  // +0x04
};

#pragma pack(push, 1)
// A flag was picked up, claimed or sent home.
struct SPacketHitFlag {
  DWORD m_dwFlagId;  // +0x00
  bool m_bSameTeam;  // +0x04 the flag is the holder's own
  DWORD m_dwHolder;  // +0x05
};
// A flag goes from its carrier to another ship, or back into space.
struct STransferFlag {
  DWORD m_dwFlagId;        // +0x00
  DWORD m_dwHolder;        // +0x04 0 for none
  bool m_bShow;            // +0x08
  float m_fX, m_fY, m_fZ;  // +0x09
  bool m_bToTeam;          // +0x15 it joins the holder's team
};
// from 2.9.2 on:
// The own ship goes to another arena of the server.
struct SChangeMyArena {
  DWORD m_dwArena;
};

// An order to the wingmen (0x105 bytes).
struct SWingCommand {
  DWORD m_dwTarget;      // +0x000
  DWORD m_dwUnused;      // +0x004 always 0
  BYTE m_abUnused[252];  // +0x008
  BYTE m_byCommand;      // +0x104 WINGCMD_*
};
// A player begins or ends watching another ship.
struct SPacketPlayerSpecMode {
  bool m_bOn;          // +0x00
  DWORD m_dwSelfId;    // +0x01
  DWORD m_dwTargetId;  // +0x05
};
#pragma pack(pop)

// from 2.9.2 on:
// What a leader can order its wingmen to do
#define WINGCMD_FORM_UP 0
#define WINGCMD_ATTACK_TARGET 1
#define WINGCMD_ESCORT_TARGET 2
#define WINGCMD_PATROL 3
#define WINGCMD_FIRE_MISSILES 4

// VTABLE: AOA_2_8_0 0x59DC68 IChatListener
// VTABLE: AOA_2_8_0 0x59DC88 CClassLinker<CAOAWorld>
// class CAOAWorld
class CAOAWorld : public CClassLinker<class CAOAWorld>, public IChatListener {
 public:
  CAOAWorld();  // 0x4A43A0
  virtual ~CAOAWorld();
  void FreeNames();  // expanded in the destructor
  void Init();       // 0x4A4AD0
  void SetNewSquadLeader(SNewSquadLeader* psNewSquadLeader);  // 0x4B19A0
  // Sets the first self's m_bSelfNear when another self ship is in range.
  void CheckSelfNear();                     // 0x4AFB60
  void SetHeldInZone(SHeldInZone* psHeld);  // 0x4B1AD0
  // Adds lShift to the score of the self ship dwId.
  void ShiftScore(DWORD dwId, long lShift);  // 0x4B1250
  void PlayerSquadTransfer(
      SPlayerSquadTransfer* psPlayerSquadTransfer);  // 0x4B0490
#if AOA_VERSION >= AOA_2_9_2
  // Removes the ships that fly in the mission.
  void RemoveMissionShips(CMission* pcMission);  // AOA_2_9_2 0x4A7580
#else
  void LoadMission(const char* pcName, DWORD dwUnused);  // 0x4B1E80
  void LoadMission(CMission* pcMission);                 // 0x4B1FA0
#endif
  void SetObjectTeam(CGameShip* pcShip, const char* pcTeam,
                     DWORD dwTag);                             // 0x4AF0E0
  void SetObjectTeam(CGameShip* pcShip, const CTeam* pcTeam);  // 0x4AF150
  void ObjectToTeam(SPacketObjectToTeam* pRequest);            // 0x4AF1C0
  // Self ships have bit 31 set in their net id.
  bool IsSelfShip(CGameShip* pcShip);          // 0x4AF420
  void SetObjectToBotTeam(CGameShip* pcShip);  // 0x4AF440
  // A line typed into a chat window: a command, or text for other players;
  // false if its command or names are wrong.
  bool ProcessUserCommand(const char* pcText,
                          struct SChatMsg* psMsg);  // 0x4AAE40
  // Whether the first self's account may use a command of dwLevel.
  bool CanUse(DWORD dwLevel) {
    return GetSelf()->GetPlayer()->m_dwAccess >= dwLevel;
  }
  void ProcessAsCommand(const char* pcText);  // 0x4AB250
  void AddTargetOnlyObject(const char* pcVessel, const char* pcName, float fX,
                           float fY, float fZ);
  void SwitchToNewScene(const char* pcScene);
  void ProcessEnterPrivMode(SEnterPrivMode* psEnter);  // 0x4AFD40
  void ProcessExitPrivMode(SExitPrivMode* psExit);     // 0x4AFDC0
  // Unknown tags get a shared "-ERR-" team owned by the first self.
  CTeam* GetTeamByTeamTag(DWORD dwTag);  // 0x4B0CC0
  // log text: "CAOAWorld::FindNewTeamLeader"; pcOld (if any) must be the leader
  void FindNewTeamLeader(CTeam* pcTeam, CGameShip* pcOld);  // 0x4B0AD0
  void SetAllAttitudesByTeam(
      CTeam* pcTeam);  // 0x4AF4C0 the self ship changed team
  // Ids from SHIPID_TABLE on live in a separate table.
  CGameShip* GetShip(unsigned int uId) {
    if (uId & SHIPID_TABLE)
      return m_cTableShips.m_pacList[uId & SHIPID_INDEX_MASK];
    return &m_acShips[uId];
  }
  // A net id's top bits say where the object lives: self ships, the fixed
  // ship array, the ship list, or the table of ids from SHIPID_TABLE on.
  CGameShip* FindShipByNetId(DWORD dwId) {
    if (!dwId) return NULL;
    if (dwId & NETID_SELF) {
      for (DWORD i = 0u; i < GetSelfCount(); i++)
        if (m_acSelf[i].GetNetId() == dwId) return &m_acSelf[i];
    } else if (dwId & NETID_SHIP) {
      for (DWORD i = 0u; i < GetShipCount(); i++)
        if (m_acShips[i].GetNetId() == dwId) return &m_acShips[i];
    } else if (dwId & NETID_LIST) {
      for (CGameShip* pcShip = m_pcTerrainObjects->m_pcFirst; pcShip != NULL;
           pcShip = pcShip->m_pcNext)
        if (pcShip->GetNetId() == dwId) return pcShip;
    } else if (dwId & NETID_TABLE) {
      for (DWORD i = 0u; i < m_cTableShips.GetCount(); i++)
        if (m_cTableShips[i]->GetNetId() == dwId) return m_cTableShips[i];
    }
    return NULL;
  }
  CPlayer* FindSelfByNetId(DWORD dwId) {
    if (dwId == 0u) return NULL;
    if (dwId & NETID_SELF)
      for (DWORD i = 0u; i < GetSelfCount(); i++)
        if (m_acSelf[i].GetNetId() == dwId) return &m_acSelf[i];
    return NULL;
  }
  class CAIScriptHdlr* GetAIScripts() { return m_pcScripts; }
  // from 2.9.2 on:
  class CCollisions* GetCollisions() { return m_pcCollisions; }
  CTeamHdlr* GetTeamHdlr() { return m_pcteamHdlr; }
  CTerrainObjectHandler* GetTerrainObjects() { return m_pcTerrainObjects; }

  BYTE GetSelfCount() { return m_ucMaxPlayers; }
#if AOA_VERSION >= AOA_2_9_2
  void SetTorpedoRunSpeed(float fSpeed) { m_fTorpedoRunSpeed = fSpeed; }
#endif
  WORD GetShipCount() { return m_usMaxObjects; }
  // the index of the first object that is not in use, lIndex if all are
  long FindFreeObject(long lIndex) {
    for (unsigned int i = 1u; i < MAX_OBJECTS; i++) {
      if (!m_acShips[i].m_bActive && !m_acShips[i].m_bTerrain) return i;
    }
    return lIndex;
  }
  // m_usMaxObjects goes past the index of pcShip
  void CountObject(CGameShip* pcShip) {
    unsigned short usIndex = (unsigned short)pcShip->m_dwNetId;
    if ((unsigned short)(usIndex & SHIPID_INDEX_MASK) >= m_usMaxObjects)
      m_usMaxObjects = usIndex + 1u;
  }
  void PrepareVesselSwap();  // from 2.8.2 on
  void SwapVessel(
      const char* pcVessel);  // 0x4A6700 the own ship gets another vessel
  void ProcessWingTarget(struct SWingTarget* psTarget);  // 0x4B47E0
  void SetupTfcGame(int bTfc);                           // 0x4B0470 only logs
  void UnDockObject(CGameShip* pcObj);                   // 0x4B0620
  void DockObject(CPlayer* pcObj, CGameShip* pcDockingWith);  // 0x4B0570
  CGameShip* GetTableShip(DWORD i);                           // 0x4B09F0
  void SetSelfPlayerInfo(SYouHaveMadeAKill* psMsg);           // 0x4B1210
  void IncShotsFired();                                       // 0x4B1230
  void IncShotsHit();                                         // 0x4B1240
  void ShakeSelf(CGameShip* pcShip);                          // 0x4AEE60
  void DeflectSelf(DWORD dwId,
                   D3DVECTOR* pvVelocity);              // 0x4B2200
  void SetObjectDormant(CGameShip* pcObj, int iState);  // 0x4A8630
  void UpdateSquadRoster(SSquadInfo* psInfo, SSquadInfoMember* psMembers,
                         unsigned int uCount);  // 0x4B16E0
  // from 2.9.2 on:
  void SetCharacter(SCharacter* psCharacter, CPlayer* pcPlayer);
  void SetPlayerCharacter(CPlayerCharacter* pcCharacter, CPlayer* pcPlayer);
  // removes the ships that are not in arena dwArena (the name is from its log
  // text)
  void ClearArenaObjects(DWORD dwArena);
  void SetObjectToRedTeam(CGameShip* pcShip);
  void ProcessFlagStatus(SFlagStatus* psStatus);
  void ChangePlayerArena(SPlayerArena* psChange);
  bool IsVisible(CGameShip* pcShip);
  bool IsTarget(CGameShip* pcShip);
  void LaunchTorpedo(int iMount);

  // Stores the arenas the server lists.
  void SetArenaList(SArenaListEntry* psEntries,
                    unsigned int uCount);  // 0x4B0660
  // Adds an AI ship (logs "CAOAWorld::AddAI [%s]..").
  CGameShip* AddAI(const char* pcType, float fX, float fY, float fZ,
                   const char* pcScript);  // 0x4AA2F0
  // Spawns a mentor ship named pcName: asks the server when online, else
  // adds it locally on the bot team.
  void SpawnMentor(const char* pcName, const char* pcType, float fX, float fY,
                   float fZ);  // 0x4A99C0
  // Puts pcShip on the first unused team named by a number from iNumber up.
  void SetObjectToNumberTeam(CGameShip* pcShip, int iNumber);  // 0x4B0A10
  // Moves the ships that aren't drawn this frame (log text names it
  // UpdateActiveTerrain).
  void UpdateActiveTerrain(DWORD dwFrameTime,
                           CDx7Api::SView* pView);  // 0x4B3030
  // Turns a gun group on or off for the own ship.
#define CURRENT_GUN_GROUP (-1)
  void SetSelfGunState(int iGroup, bool bOn);  // 0x4B2C10
  // Recharges every system of pcShip and refills its missile mount.
  void RechargeShip(CGameShip* pcShip);  // 0x4B2340
  // Once-a-second and 1.5-second game timers.
  void UpdateTimers();  // 0x4B23D0
  // Whether pvPos is within 5000 units of the own ship (positions are kept
  // at ten times scale).
  bool IsNearSelf(const D3DVECTOR* pvPos);  // 0x4A4A20
  // Plays the lock warning if ships are after the own ship; returns the
  // repeat delay, 100-1000 by the nearest one's distance, 500 if none.
  int PlayLockWarning();  // 0x4AFC30
  void UpdateMissions();  // 0x4B2460 every 1.5 seconds
  void UpdateMissionGroup(CMission* pcMission,
                          SMissionGroup* psEntry);                 // 0x4B2740
  void UpdateMissionShip(CMission* pcMission, CGameShip* pcShip);  // 0x4B28F0
  void ToggleInvulnerable();                                       // 0x4AFBF0
  // log text: "CAOAWorld::SetupSpecMode"; a self ship watches pcTarget, or
  // stops
  void SetupSpecMode(CPlayer* pcSelf, CGameShip* pcTarget,
                     bool bOn);           // 0x4B0D40
  void OnEnterSafeZone(CPlayer* pcSelf);  // 0x4AF590
  // log text: "::DoHaveDiedTrivia"; pcKiller may be NULL
  void DoHaveDiedTrivia(CGameShip* pcKilled, CGameShip* pcKiller);  // 0x4A7820
  void DoHaveDiedTrivia(DWORD dwKilled, DWORD dwKiller);            // 0x4A75A0
  void RefillSelf(int iSelf);                                       // 0x4A66E0
  void AddSystemDamage(const SSystemDamage& rsEntry);               // 0x4A5D10
  void WriteArenaMessage(const char* pcText);                       // 0x4AA2C0
  // The listed arenas on a server, NULL if there are none.
  CVarArray<SArenaListEntry>* FindArenas(CStr& rcServer);          // 0x4B0860
  void ProcessTurretGroupStatus(SPacketTurretGroupStatus* psMsg);  // 0x4B1330
  // log texts: "CAOAWorld::LoadMissionGroupPlayerMembers", "...SquadMembers"
  void LoadMissionGroupPlayerMembers(CPlayer* pcSelf, CMission* pcMission,
                                     SMissionGroup* psGroup);  // 0x4B24F0
  void LoadMissionGroupSquadMembers(SMissionGroup* psGroup,
                                    DWORD dwMissionId);  // 0x4B3DE0
  void LoadMissionGroupObjectMembers(SMissionGroup* psGroup,
                                     DWORD dwMissionId);  // 0x4B40D0
  void ReleaseShip(CGameShip* pcShip);   // 0x4AAC20 drops every reference to it
  void PickStartPos(CGameShip* pcShip);  // 0x4AFE40
  bool ChangeObjectGfx(CGameShip* pcShip, const char* pcName);  // 0x4A9AC0
  // What AllocNewObject makes. Target-only objects live in m_cTableShips,
  // terrain in m_pcTerrainObjects.
  enum {
    OBJECT_SHIP = 0,
    OBJECT_POWERUP = 1,
    OBJECT_TERRAIN = 2,
    OBJECT_MISSILE = 3,
    OBJECT_TARGET = 4,
  };
#if AOA_VERSION >= AOA_2_9_2
  enum { MAX_OBJECTS = 1000 };
#else
  enum { MAX_OBJECTS = 1024 };
#endif
  // The place in the table of ships or players; with ANY_FREE_PLACE it is the
  // id's low word, or a free one if there is no id.
#define ANY_FREE_PLACE (-1)
  CGameShip* AllocNewObject(int iType, long lIndex, DWORD dwId);  // 0x4A7CD0
  // log text: "[LoadPlayer complete]"
  CPlayer* LoadPlayer(SLoadPlayer* psPlayer);  // 0x4A86E0
  // Adds a ship of the bot team.
  CGameShip* AddBotShip(const char* pcName, const char* szVesselName,
                        const char* szDataBaseName, float fX, float fY,
                        float fZ);  // 0x4A9800
  // The next ones are named by their log texts.
  void SetEWEffectiveness(float fScale) { m_fEWEffectiveness = fScale; }
  void SetMissilePredict(float fPredict) { m_fMissilePredict = fPredict; }
  void SetECMAccel(float fAccel) { m_fECMAccel = fAccel; }
  void SetECMEffectiveness(float fEffectiveness) {
    m_fECMEffectiveness = fEffectiveness;
  }
  void ObjectToMissile(CGameShip* pcObj,
                       struct SFireMissile* psMissile);        // 0x4A6BE0
  void ProcessHitFlag(struct SPacketHitFlag* psHit);           // 0x4AF660
  void ProcessTransferFlag(struct STransferFlag* psTransfer);  // 0x4B0010
  void OnReceiveMissileLaunch(struct SFireMissile* psLaunch);  // 0x4B39C0
  CGameShip* LoadObject(struct SLoadObject* psObject);         // 0x4A8A80
  // Starts the mission that the server sent.
  void StartMission(char* szBuffer, unsigned int uSize);  // 0x4B1CB0
  // The self ship with that name; bWild matches the start only.
  CPlayer* FindSelfByName(CStr cName, bool bWild);  // 0x4B2D30
  // Puts pcShip in a group; the others in it become its neighbours.
  void SetShipGroup(SMissionGroup* psGroup, DWORD dwMissionId,
                    CGameShip* pcShip);     // 0x4B4490
  void ClearNeighbours(CGameShip* pcShip);  // 0x4B46B0
  // What NotifyViews reports to the game's views.
  enum {
    GAMEVIEW_OBJECT_ALLOCATED = 1,
    GAMEVIEW_SELF_ADDED = 2,
    GAMEVIEW_OBJECT_CREATED = 3,
    GAMEVIEW_PLAYER_LOADED = 4,
    GAMEVIEW_OBJECT_LOADED = 5,
    GAMEVIEW_OBJECT_NAME = 6,
    GAMEVIEW_OBJECT_REMOVED = 7,
    GAMEVIEW_SELF_REMOVED = 8,
    GAMEVIEW_OBJECT_VESSEL = 9,
    GAMEVIEW_OBJECT_GFX = 10,
    GAMEVIEW_OBJECT_DIED = 11,
    GAMEVIEW_KTX_PARAM = 12,
    GAMEVIEW_SELF_SPECTATES = 13,
    GAMEVIEW_WORLD_GONE = 14,
  };
  void SetSelfTurnRates(const SPacketManueverChange* psRates);  // 0x4A6510
  void SetSelfThrust(WORD wAccel,
                     WORD wMaxSpeed);          // 0x4A6380
  void EnumerateTurrets(CGameShip* pcObject);  // 0x4A6A60 gives each turret and
                                               // the ship itself its AI
  // A new object (built by 0x49A9B0) is announced to the views and the tracker.
  void OnObjectCreated(CGameShip* pcObject);  // 0x4A90B0
  void RemovePlayer(BYTE ucSelf);  // 0x4A92D0 (name from its log text)
#if AOA_VERSION >= AOA_2_9_2
  // bDestroyed: it blows up (log text: "Removing [%s] blowing up[%s]")
  void RemoveShip(unsigned short usNetId, bool bDestroyed = false);
  void RemoveObject(CGameShip* pcShip, bool bDestroyed = false);
#else
  void RemoveShip(unsigned short usNetId);  // 0x4A9460
  void RemoveObject(CGameShip* pcShip);     // 0x4A9490
#endif
  void ApplyDamageToSystem(SSystemDamage* psDamage, int iCount);  // 0x4A5BE0
  // Removes the objects of a 0-terminated net id list of up to 100.
  void RemoveObjects(const DWORD* pdwIds);  // 0x4A96B0
  void UpdateWarnings(int iUnused);         // 0x4A7B40
  bool IsInWarningRange(SShipState* psShip,
                        SShipState* psSelf);  // 0x4A48A0
  void ProcessZones(CPlayer* pcSelf);         // 0x4A5BC0
  void UpdateTerrain();                       // 0x4AEDF0 (AoA_World.cpp)
  void SetSquadLeader(DWORD dwSquad,
                      DWORD dwLeader);  // 0x4B1A60 (AoA_World.cpp)
  void FreeResources();                 // 0x4A7C60
  void Update();                        // 0x4AEE90 (AoA_World.cpp)
  class CSquadMgr* GetSquadMgr();       // 0x4B1C00
  virtual void UpdateView(CView* pcGenView, int iWhat,
                          int iSubject);  // slot 6 0x4A59C0
  // names a ship and tells the views
  void SetObjectName(CGameShip* pcShip,
                     const char* pcName);                       // 0x4A8490
  void AddInvite(struct SPacketPendingInvite* psInvite);        // 0x4A5E20
  void AddSolicitation(struct SPacketPendingInvite* psInvite);  // 0x4A6070
  CPlayer* FindSelfById(DWORD dwId);  // 0x4B2F00 (matches CGamePlayer::m_dwId)
  void LoadTune(char* pcFile);        // 0x4010F0 empty, folded
  CGameShip* FindObjectByName(const char* szName);  // 0x4B2F80
  void SetParam(SPacketSetParam* psParam);          // 0x4AA1D0
  // update a self ship, keeping the own ship's shield share
  void SetSelfShip(SSelfShipData* psData);  // 0x4A6930
  bool ChangeObjectVesselCustom(CPlayer* pcObject,
                                SSelfShipData* psConfig);  // 0x4A9D60
  void PreProcessPodAttach(CPlayer* pcObject,
                           class CSceneObj* pcType);  // 0x4AA590
  // load iCount missiles of type pcTypeName into the first mount with room
  void LoadObjectMissiles(CGameShip* pcObject, const char* pcTypeName,
                          int iCount);     // 0x4B3D30
  void SetPlayerName(const char* pcName);  // 0x4B21A0
  void SetSquadName(const char* pcName);   // 0x4B21D0
  // Sets up the first self ship for dwId; bOnline says whether a server is in
  // charge.
  CGameShip* GetObject(DWORD dwId, bool bOnline);  // 0x4A7C90
  // log text: "AllocNewPlayer". lIndex < 0 picks a free slot (or the id's low
  // word).
  CPlayer* AllocNewPlayer(long lIndex, DWORD dwId);  // 0x4A81A0
  enum { MAX_PLAYERS = 50 };
  // Electronic warfare: what a target's ECM takes off the lock at a distance,
  // and how far a scanner reaches (a fBreakEvenDist of -1 means
  // m_fEWBreakEvenDist).
  float GetECMShift(float fDist, float fECCM, float fECM, float fSpeed,
                    float fBreakEvenDist);  // 0x4A9240
  float GetECCMRange(float fDist, float fECM, float fUnused,
                     float fBreakEvenDist);  // 0x4A9290
  // Asks the server to turn mentor mode on or off for the first self.
  void SetMentorMode(bool bOn);  // 0x4A9980
  // Gives pcObject the vessel szVesselName from the object database
  // szDataBaseName.
  bool ChangeObjectVessel(CGameShip* pcObject, const char* szVesselName,
                          const char* szDataBaseName);  // 0x4AA140
  bool PreLoadObjectVessel(CGameShip* pcObject, const char* szVesselName,
                           const char* szDataBaseName);  // 0x4AA8C0
  bool ApplyObjectVessel(CGameShip* pcObject);           // 0x4AAAF0
  void SetOffline(bool bOffline);                        // 0x4A62C0
  void ResetHud();  // 0x4A62F0 clear the HUD option table, then switch the
                    // defaults on
  // lock the own ship's throttle or give the player's back
  DWORD LockThrottle() {
    m_bThrottleLocked = true;
    return m_dwLockedThrottle;
  }
  DWORD UnlockThrottle() {
    m_bThrottleLocked = false;
    return m_dwSavedThrottle;
  }
  unsigned int LaunchActiveMissiles(
      CGameShip* pcShip);  // 0x4B3160 (middle click)

  // Reached as g_pcWorld->GetSelf()->GetPeer() (assert text in LoginArena).
  CPlayer* GetSelf() { return &m_acSelf[0]; }
  CPerceivedDamage* GetHitLog() const { return m_pcHitLog; }
  bool IsServer() const { return m_bServer; }
  // The own index stands for the first.
  CPlayer* GetSelfByIndex(BYTE byIndex) {
    if (byIndex == (BYTE)m_acSelf[0].m_dwNetId) byIndex = 0u;
    return &m_acSelf[byIndex];
  }
  class CScoreHdlr* GetScores() { return m_pcScores; }
  DWORD GetSelfTag() { return GetSelf()->m_dwNetId; }
  CParams* GetParams() { return m_pcParams; }
  CWarningNotify* GetWarningNotify() const {
    return m_pcWarningIndicatorNotify;
  }
  CSpawnObjectHdlr* GetSpawnHdlr() const { return m_pcSpawnHdlr; }
  void RegisterWarningNotify(CWarningNotify* pcNotify);  // 0x4A4810
  // Clears the warning-indicator listener if it is pcNotify.
  void UnregisterWarningNotify(CWarningNotify* pcNotify);  // 0x4A4850
  bool DoesObjectHaveTurrets(CGameShip* pcObject);         // 0x4A6A00

  // +0x000 to +0x03F: CClassLinker; +0x040: the chat listener's vtable
  long m_lSelfShots;   // +0x000044 shots fired by the own ship (gunshot trace)
  long m_lWatchShots;  // +0x000048 shots fired by m_pcWatchShip
  CGameShip m_acShips[MAX_OBJECTS + 1];  // +0x00004C
  CPlayer m_acSelf[MAX_PLAYERS + 1];     // +0x0D2394 (count m_ucMaxPlayers)
  CVarArray<CGameShip*>
      m_cTableShips;  // +0x0DDADC ships with ids from SHIPID_TABLE on (type 4)
#if AOA_VERSION >= AOA_2_9_2
  float GetTorpedoRangeTime() const { return m_fTorpedoRangeTime; }
  float m_fTorpedoRunSpeed;               // server param "TorpedoRunSpeed"
  float m_fTorpedoRangeTime;              // server param "TorpedoRangeTime"
  class CUnusedBuffer* m_pcUnusedBuffer;  // nothing makes one
#endif
  // PreProcessPodAttach's divisors; ChangeObjectVesselCustom clears them for
  // each item
  float m_fShieldPods;    // +0x0DDAF0
  float m_fECMPods;       // +0x0DDAF4
  float m_fScannerPods;   // +0x0DDAF8
  float m_fWarningSlope;  // +0x0DDAFC how far off its aim a ship sets off the
                          // warning
  bool m_bServer;  // +0x0DDB00 this is the game server (always false in the
                   // client)
  float m_fEWBreakEvenDist;  // +0x0DDB04 server param "EWBreakEvenDistance"
  float m_fEWEffectiveness;  // +0x0DDB08 server param "EWEFFECTIVENESS"
  float m_fMissilePredict;   // +0x0DDB0C server param "MISSILEPREDICTFACTOR"
  float m_fECMAccel;         // +0x0DDB10 server param "ECMACCELFACTOR"
  // server params for the AIs
  float m_fECMEffectiveness;     // +0x0DDB14 percent
  float m_fMissileSelfDestruct;  // +0x0DDB18 server param
                                 // "MISSILESELFDESTRUCTLOCKFACTOR"
  float m_fAIBreakEvenDist;      // +0x0DDB1C
  float m_fAIFastSpeed;          // +0x0DDB20
  float m_fAIFastFactor;         // +0x0DDB24
  float m_fGuessRange;         // +0x0DDB28 how far off its target an AI may aim
  float m_fAIBaseAccelFactor;  // +0x0DDB2C server param "AIBaseAccelFactor",
                               // scales a missile's own rates
  float m_fMinLaunchDist;      // +0x0DDB30 server param "minlaunchdist"
  int m_iLaunchCount;          // +0x0DDB34 server param "launchcount"
  float m_fTurretOcv;  // +0x0DDB38 server param "turretocv" (percent / 100)
  // +0x0DDB3C ("m_pcWarningIndicatorNotify")
  CWarningNotify* m_pcWarningIndicatorNotify;
  DWORD m_dwLockedThrottle;  // +0x0DDB40 the throttle while it is locked
  // +0x0DDB44 the own ship's throttle when it was taken
  // over
  DWORD m_dwSavedThrottle;
  bool m_bThrottleLocked;  // +0x0DDB48
  class CAOATarget* GetTargets() { return m_pcTargets; }
  bool IsOffline() const { return m_bOffline; }
  // +0x0DDB4C the AIs and their scripts (scripts.aoa)
  class CAIScriptHdlr* m_pcScripts;
  class CScenarioHdlr* m_pcMissions;  // +0x0DDB50
  CTeamHdlr* m_pcteamHdlr;            // +0x0DDB54
  char** m_ppcNames;  // +0x0DDB58 ends with a name that starts with 0xFF
  // +0x0DDB5C the chat command auto: an AI flies the own ship
  bool m_bSelfOnAI;
  bool m_bOffline;         // +0x0DDB5D no server; missions are loaded locally
  bool m_bTrackTerrain;    // +0x0DDB5E UpdateTerrain runs each frame
  CGameShip* m_pcTerrain;  // +0x0DDB60 terrain under the player
  CPrefs* m_pcPrefs;       // +0x0DDB64
  class CSquadMgr* m_pcSquadMgr;  // +0x0DDB68 created by GetSquadMgr
  BYTE m_ucMaxPlayers;  // +0x0DDB6C (2 = offline test arena; also the m_acSelf
                        // count)
  BYTE m_ucUnused;      // +0x0DDB6D
  // +0x0DDB6E (200 offline; the m_acShips count)
  unsigned short m_usMaxObjects;
  DWORD m_dwUnusedA;  // +0x0DDB70
  DWORD m_dwUnusedB;  // +0x0DDB74
  // +0x0DDB78 settings.aoa
  class CDataHandler* m_pcSettings;
  char m_szRemotePassword[REMOTE_PASSWORD_LEN];  // +0x0DDB7C for the server's
                                                 // remote commands
  char m_szObjectFile[OBJECT_FILE_LEN];          // +0x0DDB90 "AoAObjects.odb"
  char m_szUnusedNation[OBJECT_FILE_LEN];        // +0x0DDBE0
  CVarArray<void*> m_cMaskedPlayers;  // +0x0DDC30 list of 2.7.1 (0x4FE3A0)
  class CCollisions* m_pcCollisions;  // +0x0DDC44
  // +0x0DDC48 hits by the own ship
  class CPerceivedDamage* m_pcHitLog;
  // +0x0DDC4C hits on the own ship
  class CPerceivedDamage* m_pcHitTakenLog;
  CTerrainObjectHandler* m_pcTerrainObjects;  // +0x0DDC50
  CStr m_cTerrain;                            // +0x0DDC54 terrain to load
  CStr m_cBackground;                         // +0x0DDC60
  bool m_bSoundOn;                            // +0x0DDC6C the chat command mute
  // +0x0DDC70 what the controls fly, NULL for the own ship
  SShipState* m_psFlight;
  SShipState* m_psQueuedState;  // +0x0DDC74 of the terrain object that the QT
                                // command found
  DWORD m_dwUnusedC;            // +0x0DDC78
  CIgnore* m_pcIgnoreList;      // +0x0DDC7C
  CAOAZoneHandler* m_pcZones;   // +0x0DDC80
  // +0x0DDC84 number of the next "Warp%ld" of 2.0.0's chat command (0x47CE12)
  DWORD m_dwNextWarpGate;
  CParams* m_pcParams;           // +0x0DDC88
  class CScoreHdlr* m_pcScores;  // +0x0DDC8C
  CVector m_vBeforeSpec;  // +0x0DDC90 where the own ship was before it watched
                          // another
  CAOATarget* m_pcTargets;  // +0x0DDC9C
  // +0x0DDCA0 filled by 2.7.1 only (0x4FBB90)
  CVarArray<CStr> m_cFighterNames;
  CSpawnObjectHdlr* m_pcSpawnHdlr;  // +0x0DDCB4 told when a ship is removed
  BYTE m_ucSelfSerial;  // +0x0DDCB8 bumped for each new self ship (high word of
                        // its net id)
  float m_fBountyPerSecond;  // +0x0DDCBC
  // +0x0DDCC0 the gunshot code logs its shots
  CGameShip* m_pcWatchShip;
  float m_fSelfNearRange;  // +0x0DDCC4
  DWORD m_dwNextSecond;    // +0x0DDCC8 of UpdateTimers
  // +0x0DDCCC cleared by LoadMission
  bool m_bMissionRunning;
  DWORD m_dwMissionSeconds;            // +0x0DDCD0 how long the mission has run
  class CGameRuleHdlr* m_pcGameRules;  // +0x0DDCD4
  bool m_bAnnounceLeader;              // +0x0DDCD8
  // +0x0DDCDC flags in the capture-the-flag game of 2.7.1 (0x507430)
  DWORD m_dwCaptureFlags;
  float m_fStartRange;       // +0x0DDCE0 how far from m_vStart ships start
  bool m_bCaptureFlagGame;   // +0x0DDCE4 that game of 2.7.1 is on
  D3DVECTOR m_vStart;        // +0x0DDCE8
  int m_iMaxFlags;           // +0x0DDCF4 server param "FlagsCanCarryAtOnce"
  long m_lCarryFlagTime;     // +0x0DDCF8 server param "CarryFlagTimer"
  bool m_bTeamFlagGame;      // +0x0DDCFC read by 2.7.1 only (0x5086C0)
  DWORD m_adwUnused[6];      // +0x0DDD00
  CGameShip* m_apcFlags[2];  // +0x0DDD18
  CGameShip* m_apcFlagCarriers[2];            // +0x0DDD20 who has them
  float m_fNearDockRange;                     // +0x0DDD28 "Near Dock" distance
  CVarArray<SArenaListEntry> m_cArenaList;    // +0x0DDD2C set by SetArenaList
  CVarArray<SArenaListEntry> m_cFoundArenas;  // +0x0DDD40 FindArenas' result
  bool m_bArenaListSet;                       // +0x0DDD54
  bool m_bAllArenas;                          // +0x0DDD55 the list holds "_all"
  void SetArenaMinLevel(int iLevel) { m_iArenaMinLevel = iLevel; }
  int m_iArenaMinLevel;  // +0x0DDD58 level limit of the selected arena
  // +0x0DDD5C how many of m_iTargetingAIs may still run in this frame (2.7.1,
  // 0x5570D0)
  DWORD m_dwTargetingAIsLeft;
  int m_iTargetingAIs;   // +0x0DDD60 server param
                         // "TargettingAIProcessCountPerFrame"
  float m_fMarkX;        // +0x0DDD64 where the DMARK command was given
  float m_fMarkY;        // +0x0DDD68
  float m_fMarkZ;        // +0x0DDD6C
  float m_fShieldShare;  // +0x0DDD70 own shield level / max across SetSelfShip
  long m_lMaxPerTeam;    // +0x0DDD74 server param "MaxPerTeam"
  DWORD m_dwUnusedG;     // +0x0DDD78
#if AOA_VERSION < AOA_2_9_2
  CGrowList<CMission*> m_cMissions;  // +0x0DDD7C
  CMission* m_pcMission;             // +0x0DDD88 the running one
  DWORD m_dwNextUpdate;  // +0x0DDD8C when UpdateTimers next runs UpdateMissions
#endif
  bool m_bUnusedHelpAllowed;             // +0x0DDD90
  char m_szPlayerName[OBJECT_NAME_LEN];  // +0x0DDD91 handle the game was
                                         // entered with
  char m_szSquadName[OBJECT_NAME_LEN];   // +0x0DDDD1
#if AOA_VERSION >= AOA_2_9_2
  class CWingmanHdlr* m_pcWingmen;
#endif
};

extern CAOAWorld* g_pcWorld;  // 0x5E34F4 (the original's name)
// from 2.9.2 on:
// The ship that is drawn for the own one in the view from behind, else NULL
extern CGameShip* g_pcViewShip;

// Releases the app's resources before an early exit (logs
// "ENTER [FreeAppResources]").
void FreeAppResources();  // 0x448770

#endif
