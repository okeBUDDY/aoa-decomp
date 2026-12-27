// The client's top-level game object (g_pcWorld) and the pieces of it the
// front end reaches into. Class names are placeholders; the object is huge
// (it embeds the world tables), so most of it is still unrecovered.
#ifndef AOAGAME_H
#define AOAGAME_H

#include "SockAddr.hpp"
#include "Str.hpp"
#include "Dx7Api.hpp"
#include "GfxVector.hpp"
#include "Rect.hpp"

class CMatrix;
class CGameShip;
class CPlayer;
class CTeam;

class CWarningNotify;

// Whether a window of the flight view shows and its place, all zero for the
// default one (CAOAScene::ResetHudDisplays).
struct SPrefOption
{
    bool           m_bOn;                   // +0x00
    SRect          m_rcWin;                 // +0x04
};

// Saved preferences.
class CPrefs
{
public:
    unsigned short GetPort() const { return m_usPort; }
    SPrefOption    m_asOptions[16];         // +0x000 (ResetHud)
    // The numbers at +0x140 have defaults (CAOAWorld::Init) of unknown meaning.
    BYTE           m_ucUnk140;              // +0x140
    float          m_fUnk144;               // +0x144
    BYTE           m_ucUnk148;              // +0x148
    unsigned short m_usUnk14a;              // +0x14a
    DWORD          m_dwUnk14c;              // +0x14c
    bool           m_bUnk150;               // +0x150
    unsigned short m_usUnk152;              // +0x152 a port
    unsigned short m_usPort;                // +0x154 server port
    in_addr        m_cServerAddr;           // +0x158 last server address
    bool           m_bUnk15c;
    bool           m_bSaveLogin;            // +0x15d "remember account" box
    bool           m_bUnk15e;
    bool           m_bUnk15f;
    bool           m_bUnk160;               // +0x160
    DWORD          m_dwUnk164;              // +0x164
    char           m_acMode[60];            // +0x168 last display mode
    char           m_acLastLogin[64];       // +0x1a4 last account used
    BYTE           m_abUnk1e4[0x88];        // +0x1e4
};

#include "Params.hpp"

// Round trip times of a peer (the first 0x30 bytes of CGameNet). Placeholder.
class CPingStats
{
public:
    CPingStats() { Reset(); }
    void Reset();                           // 0x49c860 (placeholder name)

    void Add(DWORD dwPing);                 // 0x49c8d0 (placeholder name)

    DWORD m_dwMin;                          // +0x00 (these three: placeholder names)
    DWORD m_dwMax;                          // +0x04
    DWORD m_dwLast;                         // +0x08
    DWORD m_adwPings[3];                    // +0x0c the last ones; 0 for none
    DWORD m_dwUnk18;                        // +0x18
    bool  m_bUnk1c;                         // +0x1c cleared when an answer comes
    BYTE  m_abUnk1d[3];
    DWORD m_dwUnk20;                        // +0x20
    bool  m_bUnk24;                         // +0x24
    bool  m_bFirst;                         // +0x25 none came yet
    bool  m_bAverageKnown;                  // +0x26
    DWORD m_dwAverage;                      // +0x28
    DWORD m_dwUnk2c;                        // +0x2c
};

// How often each part of a position update may be sent (indices of
// SNetFireState::m_adwNext; an interval of 1 turns a part off).
enum
{
    UPDATE_VELOCITY         = 0,
    UPDATE_VELOCITY_SHORT   = 1,        // just counted: how often the short forms did
    UPDATE_VELOCITY_CHAR    = 2,
    UPDATE_WANT_VELOCITY    = 3,
    UPDATE_WANT_VELOCITY_SHORT = 4,
    UPDATE_WANT_VELOCITY_CHAR  = 5,
    UPDATE_POSITION         = 6,
    UPDATE_TURN_Z           = 7,
    UPDATE_TURN_Y           = 8,
    UPDATE_TURN_X           = 9,
    UPDATE_CONTROLS         = 10,
    UPDATE_CONTROLS_SHORT   = 11,
    UPDATE_TURN_NOW_Z       = 12,
    UPDATE_TURN_NOW_Y       = 13,
    UPDATE_TURN_NOW_X       = 14,
    UPDATE_UNK48_Z          = 15,
    UPDATE_UNK48_Y          = 16,
    UPDATE_UNK48_X          = 17,
    UPDATE_ACCEL            = 18,
    UPDATE_ACCEL_SHORT      = 19,
    UPDATE_ACCEL_CHAR       = 20,
    UPDATE_AXES             = 21,
    UPDATE_AXES_SHORT       = 22,
    UPDATE_AXES_CHAR        = 23,
    UPDATE_RIGHT            = 24,
    UPDATE_RIGHT_SHORT      = 25,
    UPDATE_RIGHT_CHAR       = 26,
    UPDATE_GUNS             = 28,
    UPDATE_GUESS            = 29,
    UPDATE_THROTTLE         = 30,
    UPDATE_TARGETS          = 32,
    UPDATE_HITS             = 33,
    UPDATE_PING             = 34,
    UPDATE_FPS              = 35,
    UPDATE_SHIELDS          = 36,
    UPDATE_DAMAGE           = 37,
    UPDATE_ECM              = 38,
    UPDATE_CHECKSUM         = 39,
    UPDATE_SCORE            = 40,
    UPDATE_STATS            = 41,
    UPDATE_UNK42            = 42,
    UPDATE_ALLIED           = 43,
    UPDATE_ALL              = 47,       // the ship's movement as a whole
    UPDATE_ANY              = 48,       // any update
    UPDATE_FULL             = 49,       // everything, changed or not
    UPDATE_COUNT            = 50
};

struct SIntVector                       // placeholder name
{
    int x, y, z;
};

// What a peer was last sent of the own ship, and when it gets the next (placeholder names).
struct SNetFireState
{
    SNetFireState() { Reset(); }
    void Reset();                           // 0x495ec0 (placeholder name)

    SIntVector m_sVelocity;                 // +0x00
    SIntVector m_sWantVelocity;             // +0x0c
    SIntVector m_sPos;                      // +0x18
    SIntVector m_sAccel;                    // +0x24
    SIntVector m_sDir;                      // +0x30 in units of 1 / 2,000,000
    SIntVector m_sRight;                    // +0x3c
    float      m_fTurnZ;                    // +0x48
    float      m_fTurnY;                    // +0x4c
    float      m_fTurnX;                    // +0x50
    float      m_fUnk048Z;                  // +0x54
    float      m_fUnk048Y;                  // +0x58
    float      m_fUnk048X;                  // +0x5c
    float      m_fTurnNowZ;                 // +0x60
    float      m_fTurnNowY;                 // +0x64
    float      m_fTurnNowX;                 // +0x68
    DWORD      m_dwControls;                // +0x6c
    short      m_sThrottle;                 // +0x70
    float      m_fGuess;                    // +0x74 sum of the point the ship aims at
    DWORD      m_adwNext[UPDATE_COUNT];     // +0x78 timer ticks
    DWORD      m_dwUnk140;                  // +0x140
    DWORD      m_dwCalls;                   // +0x144
    DWORD      m_adwSent[UPDATE_COUNT];     // +0x148 how many were sent
    DWORD*     m_pdwIntervals;              // +0x210 UPDATE_COUNT of them, CGameNet::StartFire's argument
    DWORD      m_dwUnk214;                  // +0x214
};

class CGameNet
{
public:
    CGameNet();                         // 0x4c2350
    ~CGameNet();                        // 0x4c23c0
    void Reset();                       // 0x4c23f0 (placeholder name)
    DWORD GetPing();                    // 0x49c880
    void StartFire(DWORD dwArg);        // 0x4c2440 (placeholder name)
    void Touch();                       // 0x4c2500 (placeholder name)
    CPingStats m_cPings;                    // +0x00
    CSockAddr m_cServer;                    // +0x30
    DWORD     m_dwUnk598;                   // +0x598
    SNetFireState* m_psFire;                // +0x59c

    void SetServer(const CSockAddr& rcServer) { m_cServer = rcServer; }
    const char* GetServerHost() { return inet_ntoa(m_cServer.m_cAddr.sin_addr); }
    unsigned short GetServerPort() { return ntohs(m_cServer.m_cAddr.sin_port); }
    void SetTimeout(DWORD dwTime);          // 0x4c24e0

    DWORD     m_dwUnk5a0;                   // +0x5a0
    DWORD     m_dwLastHeard;                // +0x5a4 the latest time given to SetTimeout
    DWORD     m_dwUnk5a8;                   // +0x5a8
};

// CGamePlayer::m_dwFlags
#define PLAYER_SQUAD_LEADER         4
#define PLAYER_DENIES_INVITES       8       // the station's check box for squad invitations
#define PLAYER_DENIES_SOLICITATIONS 0x10    // and the one for players asking to join

// The local player object (packed: the id at +0x87 is unaligned).
#pragma pack(push, 1)
class CGamePlayer
{
public:
    char  m_szName[0x2d];               // +0x00 (placeholder)
    BYTE  m_ucLevel;                    // +0x2d account level
    DWORD m_dwRecord;                   // +0x2e sent with SwitchToAlias
    DWORD m_dwFlags;                    // +0x32 PLAYER_... bits
    BYTE  m_abUnk36[2];
    DWORD m_dwSquad;                    // +0x38 0 for a player without one
    DWORD m_dwShotsFired;                    // +0x3c
    DWORD m_dwShotsHit;                    // +0x40
    WORD  m_wUnk44;                     // +0x44
    DWORD m_dwUnk46;                    // +0x46
    DWORD m_dwUnk4a;                    // +0x4a
    long  m_lScore;                     // +0x4e kill score (gunshot trivia adds to it)
    BYTE  m_abUnk52[4];
    float m_fX;                         // +0x56 where the player starts
    float m_fY;                         // +0x5a
    float m_fZ;                         // +0x5e
    BYTE  m_abUnk62[0x21];
    DWORD m_dwSecondsPlayed;            // +0x83
    DWORD m_dwId;                       // +0x87
    int   m_iKills;                     // +0x8b
    int   m_iDeaths;                    // +0x8f
    float m_fRating;                    // +0x93
    DWORD m_dwAccess;                    // +0x97 4 for the offline player
    BYTE  m_abUnk9b[0x41];
    char  m_acLogin[64];                // +0xdc
    int GetShotsFired() { return m_dwShotsFired; }
    int GetShotsHit() { return m_dwShotsHit; }
    long GetScore() { return (long)m_lScore; }
    int GetRating() { return (int)m_fRating; }
    int GetKills() { return (int)m_iKills; }
    DWORD GetAccess() { return m_dwAccess; }
    DWORD GetSquad() { return m_dwSquad; }
    int GetDeaths() { return (int)m_iDeaths; }
    BYTE  m_abUnk11c[0x82];             // +0x11c (0x19e in all)
};
#pragma pack(pop)

template <class T, class ID> class CLinkIDNode;     // LinkList.hpp

// Records gunshot hits for the HUD (two instances in CAOAWorld). Up to 250 (net id, gun) entries.
#define HITLOG_MAX  250
class CPerceivedDamage
{
public:
    CPerceivedDamage() { Clear(); }
    void Clear();                               // 0x495c00 (placeholder name)
    void AddEntry(DWORD dwNetId, char cGun);    // 0x495c20

    DWORD m_dwCount;                    // +0x000
    DWORD m_adwNetIds[HITLOG_MAX];      // +0x004
    char  m_acGuns[HITLOG_MAX];         // +0x3ec gun system id per entry
    BYTE  m_abHits[HITLOG_MAX];         // +0x4e6
};

class CGfxObj;                      // GfxObj.hpp

#include "AoA_SceneObj.hpp"
#include "ChatListener.h"

// Control bits in SShipState::m_dwControls.
#define SHIP_CTRL_LOCK_X   0x04
#define SHIP_CTRL_LOCK_Y   0x08
#define SHIP_CTRL_LOCK_Z   0x10

// Frame timing (AoA_Scene.cpp); m_dwTime is the current frame's time.
class CFrameStats
{
public:
    CFrameStats()
    {
        m_dwTime = 0;
        m_dwDelta = 0;
        m_dwFrames = 0;
        m_dwTotal = 0;
        m_dwRate = 1;
        m_dwRateTime = 0;
        m_dwRateFrames = 0;
    }
    void Tick(DWORD dwNow);           // 0x40b150
    DWORD GetDelta() const { return m_dwDelta; }

    DWORD m_dwTime;                   // +0x00
    DWORD m_dwDelta;                  // +0x04 since the last frame
    DWORD m_dwFrames;                 // +0x08
    DWORD m_dwTotal;                  // +0x0c all deltas together
    DWORD m_dwRate;                   // +0x10 frames per millisecond since the last one
    DWORD m_dwRateTime;               // +0x14
    DWORD m_dwRateFrames;             // +0x18
};
extern CFrameStats g_cFrameStats;     // 0x5e2e18

// A decaying shake (strength, rate, limit, then random offsets). Placeholder.
struct SShake
{
    float m_fStrength;                  // +0x00
    float m_fRate;                      // +0x04
    float m_fLimit;                     // +0x08
    float m_fOffsetX;                   // +0x0c the angles it swings to now
    float m_fOffsetY;                   // +0x10
    float m_fOffsetZ;                   // +0x14
    float m_fSwingX;                    // +0x18 how far it is
    float m_fSwingY;                    // +0x1c
    float m_fSwingZ;                    // +0x20
};

// Starts and runs shakes (global at 0x5e34e0). Placeholder.
class CFlightEngine
{
public:
    // The position correction constants from the params file.
    struct SCorrection
    {
        float m_fRotation;                      // ROTATIONALCORRECTIONCONSTANT
        float m_fPosition;                      // POSITIONALCORRECTIONCONSTANT
        float m_fMaxPosError;                   // MAXPOSITIONALERRORUNTILJUMP
        float m_fSkewDivisor;                   // SKEWREDUCTIONDIVISOR
    };

    CFlightEngine();                                // 0x48d3e0
    ~CFlightEngine();                               // 0x448020 (empty, folded)
    void SetCorrection(SCorrection sCorrection);    // 0x48d410 (placeholder name)
    void Start(SShake* psShake, float fStrength, float fRate, float fLimit);   // 0x4902e0
    // moves a ship's flight state on by the ping (placeholder name)
    void UpdateAxes(struct SShipState* psState);                               // 0x48fba0 (placeholder names)
    void UpdateServerAxes(struct SShipState* psState);     // 0x48fef0
    void Advance(struct SShipState* psState, float fTime); // 0x48f2f0
    static void FixAxes(struct SShipState* psState);       // 0x490560 (placeholder names)
    static void FixServerAxes(struct SShipState* psState); // 0x4907d0
    float Aim(struct SShipState* psFrom, struct SShipState* psTo);     // 0x490530 (placeholder name)
    void ProcessKinetics(struct SShipState* psState, float fPing, bool bMode, float fDist);   // 0x48d430

    float m_fRotation;                          // +0x00 SCorrection's values, 0.1 at first
    float m_fPosition;                          // +0x04 0.02
    float m_fMaxPosError;                       // +0x08 4500
    BYTE  m_abUnk0c[0xc];                       // +0x0c
    float m_fSkewDivisor;                       // +0x18 4
    bool  m_bUnk1c;                             // +0x1c
    bool  m_bUnk1d;                             // +0x1d
};
typedef char CheckFlightEngine[sizeof(CFlightEngine) == 0x20 ? 1 : -1];
extern CFlightEngine* g_pcFlightEngine;         // 0x5e34e0

// How much of its acceleration and turning a ship keeps with its loaded missiles
// (ship +0x144).
// Placeholder.
struct SFlightScale
{
    SFlightScale();                                 // 0x4c1100
    void Reset();                                   // 0x4c1120 (placeholder name)
    float Add(int iCount, int iArg, float fArg);    // 0x4c1170
    void Set(float fArg);                           // 0x4c1140
    float Get() const { return m_fAccel; }

    float m_fAccel;                                 // +0x00
    float m_fTurn;                                  // +0x04
    float m_fMaxAccel;                              // +0x08 limits of m_fAccel
    float m_fMinAccel;                              // +0x0c
    float m_fMaxTurn;                               // +0x10 limits of m_fTurn
    float m_fMinTurn;                               // +0x14
};

// The ship's flight state (+0x04). The scene queues its address.
struct SShipState
{
    SShipState();                               // 0x4c0e10
    void Reset();                               // 0x4c0e30 (placeholder name)
    void SetVelocity(float fX, float fY, float fZ);     // 0x4c1020
    void SetPos(float fX, float fY, float fZ);  // 0x4c0ff0
    float DistanceTo(SShipState* psOther);      // 0x4c1080
    void KeepControls();                        // 0x4c0fd0 (placeholder name)
    // point the ship's right side and nose (placeholder names)
    void SetAxes(float fRightX, float fRightY, float fRightZ, float fDirX, float fDirY, float fDirZ)
    {
        m_vRight.x = fRightX;
        m_vRight.y = fRightY;
        m_vRight.z = fRightZ;
        m_vDir.x = fDirX;
        m_vDir.y = fDirY;
        m_vDir.z = fDirZ;
        m_vServerRight.x = fRightX;
        m_vServerRight.y = fRightY;
        m_vServerRight.z = fRightZ;
        m_vServerDir.x = fDirX;
        m_vServerDir.y = fDirY;
        m_vServerDir.z = fDirZ;
    }
    // the same with the nose first (placeholder names)
    void SetDirRight(float fDirX, float fDirY, float fDirZ, float fRightX, float fRightY, float fRightZ)
    {
        m_vRight.x = fRightX;
        m_vRight.y = fRightY;
        m_vRight.z = fRightZ;
        m_vDir.x = fDirX;
        m_vDir.y = fDirY;
        m_vDir.z = fDirZ;
        m_vServerRight.x = fRightX;
        m_vServerRight.y = fRightY;
        m_vServerRight.z = fRightZ;
        m_vServerDir.x = fDirX;
        m_vServerDir.y = fDirY;
        m_vServerDir.z = fDirZ;
    }
    void SetRoll(float fZ, float fY, float fX)
    {
        m_vTurnNow.x = fX;
        m_vTurnNow.y = fY;
        m_vTurnNow.z = fZ;
        m_fTurnZ = fZ;
        m_fTurnY = fY;
        m_fTurnX = fX;
    }
    void SetWantVelocity(float fX, float fY, float fZ)
    {
        m_vWantVelocity.x = fX;
        m_vWantVelocity.y = fY;
        m_vWantVelocity.z = fZ;
    }
    void SetTurnNow(float fX, float fY, float fZ)
    {
        m_vTurnNow.x = fX;
        m_vTurnNow.y = fY;
        m_vTurnNow.z = fZ;
    }
    const D3DVECTOR& GetPos() const { return m_vPos; }
    const D3DVECTOR& GetVelocity() const { return m_vVelocity; }
    void StopTurn() { m_fTurnX = m_fTurnY = m_fTurnZ = 0.0f; }
    // turns at a rate in the units of GetTurnRate (placeholder names)
    void SetTurnRateX(float fRate)
    {
        float fTurn = fRate * 5.6868f;
        m_fTurnX = fTurn;
        m_dwControls |= 4;
    }
    void SetTurnRateY(float fRate)
    {
        float fTurn = fRate * 5.6868f;
        m_fTurnY = fTurn;
        m_dwControls |= 8;
    }
    void SetTurn(float fX, float fY, float fZ)
    {
        m_fTurnZ = fZ;
        m_fTurnY = fY;
        m_fTurnX = fX;
    }
    void StopRoll()
    {
        SetTurnNow(0.0f, 0.0f, 0.0f);
        StopTurn();
    }

    D3DVECTOR      m_vRight;            // ship +0x004
    D3DVECTOR      m_vDir;              // ship +0x010 heading
    D3DVECTOR      m_vUp;               // ship +0x01c
    float          m_fSpeed;            // ship +0x028 compared with the docking speed limit
    DWORD          m_dwDirection;       // ship +0x02c 1 flying ahead, -1 backwards
    D3DVECTOR      m_vPos;              // ship +0x030 position (CAOAWorld::IsNearSelf)
    D3DVECTOR      m_vTurnNow;          // ship +0x03c follows m_fTurnX, Y and Z
    D3DVECTOR      m_vUnk048;           // ship +0x048
    D3DVECTOR      m_vVelocity;         // ship +0x054 (IsInWarningRange)
    D3DVECTOR      m_vAccel;            // ship +0x060 a missile's push at the launch
    float          m_fEnginePower;      // ship +0x06c what damage leaves of the engine (0.1 to 1)
    D3DVECTOR      m_vServerPos;        // ship +0x070 m_vPos moves there; a warp gate's exit, a zone's size in x
    D3DVECTOR      m_vServerRight;      // ship +0x07c the attitude that the server sent, m_aafAxis turns to it
    D3DVECTOR      m_vServerDir;        // ship +0x088
    float          m_aafServerAxis[3][3]; // ship +0x094
    float          m_aafAxis[3][3];     // ship +0x0b8 attitude: right, up and forward per world axis
    float          m_fTurnX;            // ship +0x0dc
    float          m_fTurnY;            // ship +0x0e0
    float          m_fTurnZ;            // ship +0x0e4
    D3DVECTOR      m_vWantVelocity;     // ship +0x0e8 that the pilot asks for
    DWORD          m_dwControls;        // ship +0x0f4
    DWORD          m_dwTime;            // ship +0x0f8
    bool           m_bUnk0fc;           // ship +0x0fc
    bool           m_bUnk0fd;           // ship +0x0fd
    DWORD          m_dwPowerupType;     // ship +0x100 of a powerup; else 1 while CObjectAI turns the ship round
    DWORD          m_dwCollisionEnd;    // ship +0x104 no steering until then
    bool           m_bUnk108;           // ship +0x108 cleared when the ship is activated
    BYTE           m_abUnk109[3];
    short          m_sThrottle;         // ship +0x10c
    WORD           m_wAccel;            // ship +0x10e
    unsigned short m_usTurnRateZ;       // ship +0x110
    unsigned short m_usTurnAccelZ;      // ship +0x112
    unsigned short m_usTurnRateY;       // ship +0x114
    unsigned short m_usTurnAccelY;      // ship +0x116
    unsigned short m_usTurnRateX;       // ship +0x118
    unsigned short m_usTurnAccelX;      // ship +0x11a
    BYTE           m_abUnk11c[4];
    SShake         m_sShake;            // ship +0x120 hit shake
    SFlightScale   m_sFlightScale;     // ship +0x144
    BYTE           m_abUnk15c[0xc];
    DWORD          m_dwControlsEnd;     // ship +0x168 when m_dwControls is out of date (placeholder name)
};

// What a ship keeps at +0x194 (0xd8 bytes). Placeholder.
struct SShipUnk194
{
    void Reset()
    {
        m_dwUnk00 = 0;
        m_dwUnk04 = 0;
        m_dwUnk08 = 0;
        for (int i = 0; i < 50; i++)
            m_aiUnk10[i] = 4;
        m_dwUnk0c = 0;
    }

    DWORD m_dwUnk00;
    DWORD m_dwUnk04;
    DWORD m_dwUnk08;
    DWORD m_dwUnk0c;
    int   m_aiUnk10[50];                // +0x10
};

// Extra data of a terrain object (CGameShip::SetTerrainExtraInfo). Placeholder.
struct STerrainExtraInfo
{
    void SetGateExit(const D3DVECTOR& rvPos) { m_vGateExit = rvPos; }

    D3DVECTOR m_vPos;                   // +0x00
    D3DVECTOR m_vDir;                   // +0x0c
    D3DVECTOR m_vRight;                 // +0x18
    float     m_fSize;                  // +0x24 of a zone
    DWORD     m_dwPowerupType;          // +0x28 of a powerup zone
    int       m_iType;                  // +0x2c TERRAIN_*
    float     m_fDensity;               // +0x30 of a powerup zone, in percent
    D3DVECTOR m_vGateExit;              // +0x34 for a warp gate
    BYTE      m_abUnk40[0xc0];
};

// What a terrain object is (CGameShip::m_iTerrainType; names from the objects made for them).
enum
{
    TERRAIN_NONE            = 0,
    TERRAIN_TURRET          = 1,
    TERRAIN_SAFE_ZONE       = 2,
    TERRAIN_UNK3            = 3,        // a buoy and other things that anybody may pass
    TERRAIN_HEAT_ZONE       = 4,
    TERRAIN_RADIATION_ZONE  = 5,
    TERRAIN_POWERUP_ZONE    = 6,
    TERRAIN_WARPGATE        = 7,
    TERRAIN_FLAG            = 8,
    TERRAIN_DOCK            = 11,
    TERRAIN_CUBE            = 12,
};

// A record copied into a ship at +0x328 (0x2c bytes). Placeholder.
struct SShipGroup                       // what m_dwGroup points to
{
    BYTE  m_abUnk00[0x38];
    DWORD m_dwId;                       // +0x38
};
struct SShipMission
{
    SShipMission()
    {
        m_dwUnk00 = 0;
        m_dwUnk04 = 0;
        m_dwUnk08 = 0;
        m_iWaypoint = -1;
        m_pcMission = NULL;
        m_psGroup = NULL;
    }

    DWORD            m_dwUnk00;
    DWORD            m_dwUnk04;
    DWORD            m_dwUnk08;
    int              m_iWaypoint;               // +0x0c the waypoint it flies to, -1 before the start
    CVarArray<class CGameShip*> m_cNeighbours;  // +0x10 (placeholder name)
    class CMission*  m_pcMission;       // +0x24
    struct SMissionGroup* m_psGroup;    // +0x28 the ship's group in it
};

// A hit on a system, told to the server or by it (placeholder names).
struct SSystemDamage
{
    class CGameShip* m_pcObj;           // +0x00
    unsigned short   m_usSystemId;      // +0x04
    float            m_fDeharm;         // +0x08
    float            m_fCracking;       // +0x0c
};
// A list of them that starts with room for 10 (placeholder name).
struct SSystemDamageList
{
    SSystemDamageList()
    {
        m_pList = NULL;
        m_uCount = 0;
        m_uAlloc = 10;
        m_pList = new SSystemDamage[m_uAlloc];
    }
    ~SSystemDamageList() { delete [] m_pList; }
    // put rsEntry in front of entry uIndex; the list grows by half when full
    void Insert(unsigned int uIndex, const SSystemDamage& rsEntry)
    {
        if (m_uCount >= m_uAlloc)
        {
            SSystemDamage* psOld = m_pList;
            m_uAlloc += m_uAlloc >> 1;
            m_pList = new SSystemDamage[m_uAlloc];
            memcpy(m_pList, psOld, m_uCount * sizeof(SSystemDamage));
            delete [] psOld;
        }
        if (uIndex >= m_uCount)
            m_pList[m_uCount] = rsEntry;
        else
        {
            unsigned int i;
            for (i = m_uCount; i > uIndex; i--)
                m_pList[i] = m_pList[i - 1];
            m_pList[i] = rsEntry;
        }
        m_uCount++;
    }
    void Add(const SSystemDamage& rsEntry) { Insert(m_uCount, rsEntry); }

    unsigned int    m_uCount;           // +0x00
    unsigned int    m_uAlloc;           // +0x04
    SSystemDamage* m_pList;             // +0x08
};

// A ship in the game's tables (0x348 bytes). Placeholder names.
// VTABLE: AOA_2_8_0 0x59d3a4
class CGameShip
{
public:
    CGameShip();                        // 0x49c920
    virtual ~CGameShip();               // slot 0, 0x49cca0
    virtual void Reset();               // slot 1, 0x49daf0 back to an empty slot of the table
    virtual void Activate();            // slot 2, 0x49dd20
    virtual bool IsPlayer();            // slot 3, true for a CPlayer
    // The station disables its message list and chat edit when this is false.
    virtual bool IsChatEnabled();       // slot 4
    virtual void PredictState();        // slot 5, 0x49f030 predict the flight state
    virtual void UpdateWatching() {}          // slot 6, 0x403850 empty

    void UpdateTimers(DWORD dwArg);     // 0x49d070
    void SetChaseTarget(bool bOn);      // 0x49ce10 (placeholder name)
    void SetTerrainType(int iType);     // 0x49ce30
    void ToggleSequentialFire();        // 0x49e850
    void FreeMission();                 // 0x49e870
    class CAutoPilot* GetAutoPilot();   // 0x49e8d0
    DWORD GetLifeLeft();                // 0x49e940 0 when it has no end
    int GetShields();                   // 0x49e960
    signed char GetDamageLevel();       // 0x49e970 (name from its log text)
    float GetECM();                     // 0x49ea10
    float GetECCM();                    // 0x49ea50
    void SetLifeTime(DWORD dwTime);     // 0x49eab0 0 clears it, else now + dwTime
    void SetVesselNames(const char* pcVessel, const char* pcDatabase); // 0x49eae0
    void SetGroup(DWORD dwArg1, DWORD dwArg2);      // 0x49eca0
    void SetMission(const SShipMission* psData);    // 0x49ecc0
    // log text: "CObject::ChangeGfxObj" (pcName NULL: the systems' own)
    bool ChangeGfxObj(const char* pcName);          // 0x49dd80
    // log text: "::DoMissileImpact"; this missile hits pcObj
    void DoMissileImpact(CGameShip* pcObj);         // 0x49dee0
    void Refill();                      // 0x49e060 everything back to full (placeholder name)
    // log text: "CObject::DoSimpleDamage"; true when m_fShield ran out
    bool DoSimpleDamage(float fDamage); // 0x49e490
    void ComputeEW();                   // 0x49eba0
    void UpdateSelf();                  // 0x49f1f0 the own ship's part of Update
    void TriggerPCGunshots();           // 0x49d180 (name from its log text)
    void TriggerGunshots();             // 0x49d5e0 the same for the other ships
    void SetWindowSlot(int iSlot);      // 0x49ee20 the reverse of SetWindowMode
    void AllocLoadTimes(unsigned int uCount); // 0x49ef60 zeroed
    void SetTerrainExtraInfo(const STerrainExtraInfo* psT);  // 0x49efc0

    void Update(DWORD dwFrameTime);     // 0x49cea0
    void Update2(DWORD dwNow);          // 0x49d910
    void Project(CPlayer* pcViewer, CDx7Api::SView* pView, bool bSelf);  // 0x49e180
    void SetModeByTeam(CTeam* pcSelfTeam); // 0x49eea0 after a team change
    void SetEnabled(bool bArg);                     // 0x49f1a0
    void TakeDamage(float fDamage, float fScale);   // 0x49e1d0
    void SetAttacker(DWORD dwNetId);    // 0x49ea90
    int GetWindowSlot() const { return m_iWindowSlot; }
    void SetWindowMode(int iMode);      // 0x49eda0 mode 1-5, anything else 6
    // iNotify 1: through the game, which tells its views
    void SetName(const char* pcName, int iNotify);  // 0x49eb10
    void SetShieldPercent(float fPercent);          // 0x49f1c0 (placeholder name)
    CGfxObj* GetLabel() const { return m_pLabel; }
    int GetWindowMode() const { return m_iWindowMode; }
    float GetShield() const { return m_fShield; }
    float GetMaxShield() const { return m_fMaxShield; }
    int GetOwnTeamSlot() const { return m_iOwnTeamSlot; }
    int GetOtherTeamSlot() const { return m_iOtherTeamSlot; }
    int GetTerrainType() const { return m_iTerrainType; }
    void SetTerrain(bool b) { m_bTerrain = b; }
    void SetBlipType(int i) { m_iBlipType = i; }
    void SetOwnTeamSlot(int iSlot) { m_iOwnTeamSlot = iSlot; }
    void SetOtherTeamSlot(int iSlot) { m_iOtherTeamSlot = iSlot; }
    CGameShip* GetNext() const { return m_pNext; }
    SShipState* GetState() { return &m_sState; }
    const char* GetName() const { return m_szName; }
    DWORD GetNetId() const { return m_dwNetId; }
    CTeam* GetTeam() const { return m_pTeam; }
    CSceneObj* GetSceneObj() const { return m_pcSceneObj; }
    DWORD GetKiller() const { return m_dwKiller; }
    SShipMission* GetMission() const { return m_psMission; }
    bool IsClipping() const { return m_bClipping; }
    bool IsSolid() const { return m_bSolid; }
    bool IsEnabled() const { return m_bEnabled; }
    bool IsChaseTarget() const { return m_bChaseTarget; }
    CPlayer* GetOwner() const { return m_pcOwner; }

    SShipState      m_sState;           // +0x004 copied whole to a missile (0x168 bytes)
    DWORD           m_dwLastAttacker;   // +0x16c net ID of the last ship that hit it
    DWORD           m_dwLastHitTime;    // +0x170 frame time of the last hit
    DWORD           m_dwNetId;          // +0x174 bit 31 set for the game's own ships
    DWORD*          m_pdwLoadTimes;     // +0x178 per self ship, when it was last sent there (AllocLoadTimes)
    CGameShip*      m_pNext;            // +0x17c next in the game's ship list
    CGameShip*      m_pUnk180;          // +0x180
    bool            m_bChaseTarget;     // +0x184 the camera follows m_pTarget
    bool            m_bHeldInZone;      // +0x185 put back into the nearest safe zone when it leaves (SetHeldInZone)
    BYTE            m_abUnk186[2];
    CSceneObj* m_pcSceneObj;            // +0x188
    DWORD           m_dwUnk18c;         // +0x18c
    CGfxObj* m_pLabel;           // +0x190
    SShipUnk194*    m_psUnk194;         // +0x194
    BYTE            m_bSequentialFire;  // +0x198 the coolest gun fires, not all of them
    bool            m_bFiring;          // +0x199 the trigger was held in the last frame
    BYTE            m_abUnk19a[2];
    CStr            m_cSquadName;       // +0x19c
    DWORD           m_dwNextRepair;     // +0x1a8 when a docked ship is repaired next
    int             m_iWindowSlot;      // +0x1ac 0-5, from m_iWindowMode by SetWindowMode
    int             m_iWindowMode;      // +0x1b0
    int             m_iBlipType;          // +0x1b4
    bool            m_bLogHits;           // +0x1b8 hits on it are logged
    bool            m_bInWarningRange;  // +0x1b9 reported to the warning indicator this frame
    BYTE            m_abUnk1ba[2];      // +0x1ba
    DWORD           m_dwFrameTime;      // +0x1bc
    int             m_iDormant;         // +0x1c0 ms until it wakes, -1 awake, 0 for good
    int GetCarryTime() const { return m_iCarryTime; }
    DWORD GetPingTime() const { return m_dwPing; }
    DWORD GetFps() const { return m_dwFps; }
    CGameShip* GetFlag() const { return m_pcFlag; }
    int             m_iCarryTime;       // +0x1c4 ms that it may still carry its flag
    int             m_iUnk1c8;          // +0x1c8
    float           m_fShield;          // +0x1cc (SetShieldPercent)
    float           m_fMaxShield;       // +0x1d0 the highest m_fShield so far
    bool            m_bSimpleDamage;    // +0x1d4 one shield value, no systems (DoSimpleDamage)
    bool            m_bPlayer;          // +0x1d5 set by CPlayer
    BYTE            m_abUnk1d6[2];
    int             m_iTerrainType;     // +0x1d8 TERRAIN_*
    bool            m_bZone;            // +0x1dc
    BYTE            m_abUnk1dd[3];
    DWORD           m_dwDeathType;      // +0x1e0 as in the terrain file: 3 for turrets, 4 for the lasting ones
    CTeam*          m_pTeam;            // +0x1e4 the team the ship is on
    CGameShip*      m_pcParent;         // +0x1e8 the terrain object it belongs to (placeholder name)
    bool            m_bTerrain;         // +0x1ec no hit shake or damage scaling
    bool            m_bMissile;         // +0x1ed
    bool            m_bHidden;          // +0x1ee no trail, no explosion, no target
    bool            m_bDead;            // +0x1ef
    bool            m_bPowerup;         // +0x1f0
    char            m_cPowerUp;         // +0x1f1 its type
    BYTE            m_abUnk1f2[2];
    long            m_lMaxPowerUps;     // +0x1f4 powerups that fit in its zone
    bool            m_bHitBySelf;       // +0x1f8 its own shots can hit it
    BYTE            m_abUnk1f9[3];      // +0x1f9
    DWORD           m_dwPing;           // +0x1fc
    DWORD           m_dwFps;            // +0x200
    int             m_iShields;         // +0x204
    signed char     m_cDamageLevel;     // +0x208 percent, as the server reports it
    bool            m_bDamageAlarm;     // +0x209 shields are below m_fDamageAlarm
    BYTE            m_abUnk20a[2];
    float           m_fECM;             // +0x20c from the server, used when m_bHasECM is set
    float           m_fECCM;            // +0x210 the same with m_bHasECCM
    bool            m_bHasECM;          // +0x214
    bool            m_bHasECCM;         // +0x215
    BYTE            m_abUnk216[2];
    float           m_fDamageMod;       // +0x218 negative values reduce damage taken (1% per point)
    float           m_fECMShift;        // +0x21c what its ECM takes off the own ship's lock
    bool            m_bInvulnerable;    // +0x220
    bool            m_bImmobile;        // +0x221 the chat command nomove
    bool            m_bClipping;        // +0x222 the chat command clip: no collisions
    bool            m_bActive;          // +0x223 the slot of the table is in use
    char            m_szName[0x40];     // +0x224 (logged by the gunshot code)
    char            m_szUpperName[0x40];    // +0x264 the name in upper case
    CStr            m_cDatabaseName;        // +0x2a4 of its vessel (SetVesselNames)
    CStr            m_cVesselName;          // +0x2b0
    CPlayer*      m_pcTargetShip;     // +0x2bc the self ship it is after (CAOAWorld::PlayLockWarning)
    CPlayer*      m_pcOwner;          // +0x2c0 the self ship that launched it
    DWORD           m_dwLifeEnd;      // +0x2c4 when it dies by itself, 0 never (SetLifeTime)
    DWORD           m_dwKiller;       // +0x2c8 net ID of the last attacker (SetAttacker)
    DWORD           m_dwKillerTime;     // +0x2cc
    BYTE            m_abUnk2d0[4];
    bool            m_bUnk2d4;          // +0x2d4
    bool            m_bEnabled;         // +0x2d5 seen and hit; off while a taken powerup moves
    bool            m_bInSafeZone;      // +0x2d6
    bool            m_bInRadiationZone; // +0x2d7
    bool            m_bInHeatZone;      // +0x2d8
    bool            m_bSolid;           // +0x2d9 takes part in collisions
    BYTE            m_abUnk2da[2];
    CGameShip*      m_pcLastFlag;       // +0x2dc the flag it ran into last
    DWORD           m_dwFlagTime;       // +0x2e0 until when that flag does not count again
    bool            m_bUnk2e4;          // +0x2e4
    BYTE            m_abUnk2e5[3];
    STerrainExtraInfo* m_psTerrainExtra;    // +0x2e8
    class CObjectAI* m_pcAI;             // +0x2ec
    DWORD           m_dwUnk2f0;         // +0x2f0
    bool            m_bAITarget;        // +0x2f4 the AI ships attack it like a player
    BYTE            m_abUnk2f5[3];
    float           m_fDamageAlarm;     // +0x2f8 server param DAMAGEALARMPERCENTLEVEL / 100
    int             m_iOwnTeamSlot;     // +0x2fc window slot while on the own ship's team
    int             m_iOtherTeamSlot;   // +0x300 window slot while on another team
    bool            m_bFollowsTeam;     // +0x304 its window mode depends on its team (SetModeByTeam)
    BYTE            m_abUnk305[3];
    float           m_fBounty;          // +0x308
    bool            m_bReportKill;      // +0x30c the server is told when its shield runs out
    bool            m_bSelfNear;        // +0x30d another self ship is within range
    bool            m_bKeepInSafeZone;  // +0x30e does not die when its owner enters a safe zone
    bool            m_bPrivMode;        // +0x30f set by CAOAWorld::ProcessEnterPrivMode
    bool            m_bSnapToServer;    // +0x310 jumps to the server's position
    bool            m_bUnk311;          // +0x311
    bool            m_bDocked;          // +0x312 cleared by CAOAWorld::UnDockObject
    BYTE            m_abUnk313[1];
    CGameShip*      m_pcFlag;           // +0x314 the flag it carries (placeholder name)
    int             m_iReturnTime;      // +0x318 ms until m_bEnabled is set again
    class CAutoPilot*    m_pcAutoPilot; // +0x31c (GetAutoPilot)
    DWORD           m_dwGroup;          // +0x320 its SShipGroup
    DWORD           m_dwUnk324;         // +0x324
    SShipMission*    m_psMission;       // +0x328
    bool            m_bNearNotified;    // +0x32c "Near Dock"/"Near Resupply" shown
    bool            m_bUnk32d;          // +0x32d
    BYTE            m_abUnk32e[2];
    float           m_fSpacing;         // +0x330 distances in its formation (placeholder names)
    int             m_iFormation;       // +0x334
    int             m_iFormationSlot;   // +0x338
    SSystemDamageList  m_cSystemHits;   // +0x33c told to the server
};

// A player record as the server sends it: a 4-byte header, then the player.
struct SPlayerInfoMsg
{
    DWORD       m_dwUnk00;
    CGamePlayer m_cPlayer;              // +0x04
};

// The ids of the last few packets that a peer sent again (+0x36c), to handle each only
// once. Placeholder names.
class CRecentIds
{
public:
    CRecentIds(unsigned int uMax);      // 0x4c3410
    ~CRecentIds();                      // 0x495f00
    void Reset();                       // 0x4c3450 (placeholder name)
    bool Add(DWORD dwValue);            // 0x4c3470 false when it is there already

    DWORD*       m_pdwList;             // +0x00
    unsigned int m_uNext;               // +0x04
    unsigned int m_uMax;                // +0x08
};

// The local player's ships (0x398 bytes): a ship plus its network peer and
// player record. The game reaches the first one as GetSelf().
// VTABLE: AOA_2_8_0 0x59d3c0
class CPlayer : public CGameShip
{
public:
    CPlayer();                        // 0x49f8b0
    virtual ~CPlayer();               // 0x49fa20
    virtual void Reset();             // 0x49fc10
    virtual void Activate();          // 0x49fb30
    virtual bool IsPlayer() { return true; }    // 0x4dbbc0 (folded)
    virtual bool IsChatEnabled();       // 0x49ffb0
    virtual void UpdateWatching();      // 0x448020 (folded)
    CGameNet* GetPeer() { return m_pNet; }
    CGamePlayer* GetPlayer() { return m_pPlayer; }
    // Logs "CPlayer::SetPlayerInfo" and stores a copy as m_pPlayer.
    void SetPlayerInfo(CGamePlayer* pPlayer);   // 0x49fe80
    // Bit 31 of an entry marks the active squad (CPlayer::SetSquadList).
    void SetSquadList(DWORD* padwSquads, int iCount);   // 0x49fd40
    DWORD* GetEligibleSquadList(unsigned int* puEntries);  // 0x49fe50

    CGameNet*    m_pNet;                // +0x348
    void*        m_pvUnk34c;            // +0x34c
    DWORD        m_dwUnk350;            // +0x350
    BYTE         m_ucLastSender;        // +0x354 self index of who wrote last (placeholder name)
    BYTE         m_abUnk355[3];
    float        m_fUnk358;             // +0x358 10000 to start
    CGamePlayer* m_pPlayer;             // +0x35c the local player
    CGameShip*   m_pTarget;             // +0x360
    bool         m_bLostServer;         // +0x364 set when the server answers again ("back from the dead")
    bool         m_bUnk365;             // +0x365
    bool         m_bUnk366;             // +0x366
    bool         m_bUnk367;             // +0x367
    bool         m_bPlayerInfoSet;      // +0x368 cleared while SetPlayerInfo runs (placeholder)
    BYTE         m_abUnk369[3];
    CRecentIds* m_pcRetryIds;           // +0x36c ids of the repeated packets that came already
    CStr         m_cVersion;            // +0x370 client version, "%03d%03d%03d"
    DWORD        m_dwActiveSquad;       // +0x37c
    DWORD*       m_pdwSquads;           // +0x380 (SetSquadList)
    unsigned int m_uSquads;             // +0x384
    DWORD        m_dwUnk388;            // +0x388
    bool         m_bRetries;            // +0x38c packets are sent again until they are confirmed
    BYTE         m_abUnk38d[3];
    void*        m_pvCustomVessel;      // +0x390 an SSelfShipData for the next refit
    bool         m_bRefitted;           // +0x394 m_pvCustomVessel was put on at this dock
    BYTE         m_abUnk395[3];
};

// The game's ship list (+0xddc50). Placeholder.
#define NETID_SELF   0x80000000
#define NETID_SHIP   0x40000000
#define NETID_LIST   0x20000000
#define NETID_TABLE  0x10000000

// A terrain object that belongs to another one.
struct STerrainChild
{
    STerrainChild() { m_pcShip = NULL; m_psNext = NULL; }

    CGameShip*     m_pcShip;            // +0x00
    STerrainChild* m_psNext;            // +0x04
};

// A terrain object with the turrets and flags that belong to it: the turrets
// work for the team that has enough of its flags.
struct STerrainGroup
{
    STerrainGroup()
    {
        m_pcParent = NULL;
        m_psNext = NULL;
        m_psChildren = NULL;
        m_bNowActive = true;
        m_bActive = true;
        m_fFlags = 0.0f;
        m_pcTeam = NULL;
    }

    CGameShip*     m_pcParent;          // +0x00
    bool           m_bActive;           // +0x04 as the clients were told
    bool           m_bNowActive;        // +0x05
    CTeam*         m_pcTeam;            // +0x08 whose flags they are
    float          m_fFlags;            // +0x0c how many flags there are
    STerrainChild* m_psChildren;        // +0x10
    STerrainGroup* m_psNext;            // +0x14
};

// Where a terrain object is now, as the server sends it. Up to 9 in a message;
// id 0 ends them.
struct STerrainKinetics                 // 0x34 bytes
{
    DWORD     m_dwNetId;                // +0x00
    D3DVECTOR m_vPos;                   // +0x04
    D3DVECTOR m_vDir;                   // +0x10
    D3DVECTOR m_vRight;                 // +0x1c
    float     m_fTurnZ;                 // +0x28
    float     m_fTurnY;                 // +0x2c
    float     m_fTurnX;                 // +0x30
};

class CGfxItemBase;

// The terrain objects (+0xddc50).
class CTerrainObjectHandler
{
public:
    CTerrainObjectHandler();                    // 0x4984b0
    ~CTerrainObjectHandler();                   // 0x498510
    void Clear();                       // 0x498520 (placeholder name)
    void CreateTerrainFromGfxInfo(CGfxItemBase* pcGfx, const CMatrix* pcMatrix);  // 0x498630
    void ReadInTerrain(const char* pcFile);     // 0x499030
    void WriteOutTerrain(const char* pcFile);   // 0x499490
    // bSave writes them all to temp.trn after it
    CGameShip* AddTerrainObject(const char* pcDatabase, const char* pcName, STerrainExtraInfo* psInfo, bool bSave);  // 0x499a50
    // the same, placed as psState (placeholder name)
    CGameShip* AddObjectAt(const char* pcDatabase, const char* pcName, SShipState* psState, int iType, bool bSave);  // 0x49a100
    // These change the object at a place (placeholder names).
    void Destroy(SShipState* psState);          // 0x49a1a0
    void Align(SShipState* psState);            // 0x49a1f0
    void SetTurnRate(SShipState* psState, int iRate);   // 0x49a4d0
    void SetName(SShipState* psState, const char* pcName);  // 0x49a550
    void SetDamage(SShipState* psState, DWORD dwDamage);    // 0x49a5b0
    void SetDeathType(SShipState* psState, int iType);      // 0x49a630
    CGameShip* FindTerrain(SShipState* psState);    // 0x49aaa0
    CGameShip* GetLast();               // 0x49a990
    CGameShip* Add(const char* pcName); // 0x49a9b0 (placeholder name)
    void UpdateTurretGroups();          // 0x49a250 turns the turrets of the groups on or off
    void SetKineticsByPacket(const BYTE* pbMsg);  // 0x49a690 (a client comm message)
    void BuildGroups();                 // 0x49a7c0 (placeholder name)
    void AddArenaObjects();             // 0x49ac30 the terrain's gates, docks and cubes (placeholder name)

    void FreeGroups()
    {
        while (m_psGroups)
        {
            while (m_psGroups->m_psChildren)
            {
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
    bool IsUnk18() const { return m_bUnk18; }

    CGameShip* m_pFirst;                // +0x00
    bool       m_bOffline;              // +0x04 set by CAOAWorld::GetObject
    bool       m_bAllowOnline;          // +0x05
    DWORD      m_dwNextId;              // +0x08 NETID_LIST to start (placeholder name)
    STerrainGroup* m_psGroups;          // +0x0c
    float      m_fFlagPercent;          // +0x10 server param "FLAGPERCENTONTEAM"
    long       m_lObjectTeamStart;      // +0x14 server param "OBJECTTEAMSTARTAT"
    bool       m_bUnk18;                // +0x18
    bool       m_bLoadReported;         // +0x19
};

struct CAOAZoneHandler;                     // the terrain's zones (+0xddc80; ZoneHandler.hpp)

// The arena the game is in (+0xddc9c). Placeholder.
class CAOATarget
{
public:
    CAOATarget(BYTE ucWindows);                 // 0x4a1fc0
    ~CAOATarget();                              // 0x4a2290
    CGameShip* GetEntry(BYTE ucWindow);         // 0x4a2390
    // whether pcShip can be shown in a target window of mode iWindowMode (0: any)
    bool  IsTargetable(CGameShip* pcShip, int iWindowMode); // 0x4a3430
    // give a window the next (or previous) target of a mode (0xff: the current one)
    void  ResetEntry(bool bNext, int iMode, BYTE ucWindow);  // 0x4a2e70
    float GetPercentLock(BYTE ucWindow);        // 0x4a2670
    // log text: "::MakeTarget"; make a window's target the one of mode iMode
    void  MakeTarget(int iMode, BYTE ucWindow); // 0x4a26d0
    void  TargetNearest(int iMode);             // 0x4a2890 (placeholder name)
    void  UpdateLocks();                        // 0x4a2b50 (placeholder name)
    CGameShip* TargetNextTableShip();           // 0x4a2de0 (placeholder name)
    void  RecallSlotTarget(BYTE ucSlot, BYTE ucWindow);  // 0x4a2fb0 the reverse of SetSlotTarget
    void  SetContext(BYTE ucContext);           // 0x4a3500 (name from its log text)
    DWORD FindPrevTarget(int iMode);            // 0x4a3c40 (placeholder name)
    bool  HasShip(DWORD dwNetId);               // 0x4a3190
    bool  IsVisible(CGameShip* pcShip);         // 0x4a40c0
    CGameShip* GetFocusShip();                  // 0x4a2510
    class CTargetWindow* GetWindow(BYTE ucWindow) { return m_cWindows[ucWindow]; }
    BYTE GetCurWindow() const { return m_cWindow; }
    BYTE GetEntryCount() const { return m_ucEntries; }
    BYTE  FindWindow(DWORD dwNetId);            // 0x4a2350 0xff when no window shows it
    void SetSize(int x, int y) { m_iSizeX = x; m_iSizeY = y; }
    void StepWindow(bool bForward);             // 0x4a2ef0 wraps at m_ucEntries
    void SetWindowTarget(BYTE ucWindow, DWORD dwNetId);  // 0x4a3530
    // lock a window (0xff: the current one) at fPercent (0-100) of m_fLockScale
    void SetPercentLock(float fPercent, BYTE ucWindow);  // 0x4a31c0
    // set a window's flag (0xff: the current one); clearing it drops the lock
    void SetWindowFlag(char cOn, BYTE ucWindow);         // 0x4a3260
    void SetSlotTarget(BYTE ucSlot, BYTE ucWindow);      // 0x4a2f30
    // show pcShip in a window (0xff: the current one)
    void SetTarget(CGameShip* pcObj, BYTE ucWindow);     // 0x4a32d0
    void SetWindowShip(BYTE ucWindow, int iMode, DWORD dwNetId);   // 0x4a36a0 (placeholder name)
    DWORD FindTarget(int iMode);                         // 0x4a3850 (placeholder name)
    // give every window a default target, then read the lock tuning values
    DWORD GetWindowTarget(BYTE ucWindow) { return m_pdwWindowTarget[ucWindow]; }
    void ResetWindows();                                 // 0x4a3340 (placeholder name)

    DWORD m_dwUnk00;
    float m_fLastUpdate;                // +0x04 when UpdateLocks last ran
    int GetSizeX() const { return m_iSizeX; }
    int GetSizeY() const { return m_iSizeY; }
    int   m_iSizeX;                     // +0x08
    int   m_iSizeY;                     // +0x0c
    BYTE  m_ucEntries;                  // +0x10
    char  m_cWindow;                    // +0x11 the current target window
    BYTE  m_abUnk12[2];
    DWORD* m_pdwWindowTarget;           // +0x14 net ID shown in each target window
    float* m_pfWindowLock;              // +0x18 lock level of each target window
    BYTE* m_pbWindowFlag;               // +0x1c per-window on/off flag
    DWORD* m_pdwModeTarget;             // +0x20 the last target of each window mode
    BYTE  m_ucContext;                  // +0x24 clamped to 4
    BYTE  m_abUnk25[3];
    DWORD m_adwSlotTarget[41];          // +0x28 indexed (m_ucContext+1)*(slot+1)
    CVarArray<class CTargetWindow*> m_cWindows; // +0xcc one per target window
    float m_fLockScale;                 // +0xe0 what a 100% lock is (FULLLOCKONLEVEL)
    float m_fEcmShiftLockDegrade;       // +0xe4 ECMSHIFTLOCKDEGRADEFACTOR
    float m_fMissileLockAccel;          // +0xe8 MISSILELOCKACCELFACTOR
    float m_fLockAccumPerSecond;        // +0xec LOCKACCUMPERSECOND
    float m_fEWBaseLockOnLevel;         // +0xf0 EWBaseLockOnLevel
    DWORD m_dwTableShip;                // +0xf4 the last table ship targeted
};

// New turn rates for the own ship (CAOAWorld::SetSelfTurnRates). A pair with
// a zero first word is left alone. Placeholder names.
struct STurnRates
{
    unsigned short m_usAccelX;          // +0x00
    unsigned short m_usRateX;           // +0x02
    unsigned short m_usAccelY;          // +0x04
    unsigned short m_usRateY;           // +0x06
    unsigned short m_usAccelZ;          // +0x08
    unsigned short m_usRateZ;           // +0x0a
};

// Request handed to CAOAWorld::ObjectToTeam (0x30 bytes, built on the stack).
struct SObjectTeam
{
    DWORD m_dwObjectId;                 // +0x00 the ship's net id
    DWORD m_dwTeamTag;                  // +0x04
    DWORD m_dwOwner;                    // +0x08 the team's owner; never set by the builders
    char  m_szTeam[0x20];               // +0x0c
    bool  m_bFound;                     // +0x2c cleared by ObjectToTeam
    bool  m_bEnabled;                   // +0x2d
    BYTE  m_abPad2e[2];

    void SetObject(DWORD dwObjectId) { m_dwObjectId = dwObjectId; }
    void SetTeam(const char* pcTeam, DWORD dwTag)
    {
        m_dwTeamTag = dwTag;
        strcpy(m_szTeam, pcTeam);
    }
};

// A team name with its tag, as passed to SetObjectTeam.
struct STeamName
{
    char  m_szName[0x20];               // +0x00
    DWORD m_dwTag;                      // +0x20
};

// An entry of the member list that a team frees (placeholder layout).
struct STeamMember
{
    DWORD        m_dwUnk00;             // +0x00
    STeamMember* m_pcNext;              // +0x04
};

// A team (TeamHdlr; placeholder layout). Starts with an STeamName.
class CTeam
{
public:
    CTeam();                            // 0x4c9940 name "--"
    ~CTeam();                           // 0x4c9980 frees the member list

    char       m_szName[0x20];          // +0x00
    DWORD      m_dwTag;                 // +0x20
    bool       m_bUnk24;                // +0x24
    BYTE       m_abUnk25[3];
    int        m_iShips;                // +0x28 how many ships are on it
    CTeam*     m_pcNext;                // +0x2c
    CPlayer* m_pcOwner;               // +0x30
    CPlayer* GetOwner() const { return m_pcOwner; }
    STeamMember* m_pcMembers;           // +0x34
};

// The game's team handler (+0xddb54, "m_pcteamHdlr").
class CTeamHdlr
{
public:
    CTeamHdlr();                        // 0x4c99b0
    ~CTeamHdlr();                       // 0x4c99c0
    CTeam* Find(const char* pcName);    // 0x4c9d20 by name
    CTeam* FindByTag(DWORD dwTag);      // 0x4c9d80
    // log text: "CTeamHdlr::ObjectToTeam3"
    CTeam* ObjectToTeam(CGameShip* pcShip, const char* pcName, DWORD dwTag);    // 0x4c9cd0
    CTeam* Create(const char* pcName, DWORD dwTag);     // 0x4c9a30
    void   Remove(CGameShip* pcShip);   // 0x4c9b40 takes the ship off its team
    // log text: "CTeamHdlr::ObjectToTeam1"
    CTeam* ObjectToTeam(CGameShip* pcShip, CTeam* pcTeam);  // 0x4c9bd0

    // Takes pcTeam off the list and deletes it (placeholder name).
    void Delete(CTeam* pcTeam)
    {
        if (!m_pcFirst)
            return;
        CTeam* pcPrev = NULL;
        for (CTeam* pc = m_pcFirst; pc; pc = pc->m_pcNext)
        {
            if (pc == pcTeam)
            {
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

    CTeam* m_pcFirst;                   // +0x00
    DWORD  m_dwLastTag;                 // +0x04 the highest tag given out
};

// The teams of a game with rules and their players (+0xddcd4; the name is
// from its log texts, the members' names are placeholders).
class CGameRuleHdlr
{
public:
    // A player of a team.
    struct SPlayer
    {
        SPlayer() { m_pcNext = NULL; m_pcShip = NULL; m_dwUnk04 = 0; m_lScore = 0; m_bUnk0c = false; }

        CGameShip* m_pcShip;            // +0x00
        DWORD      m_dwUnk04;
        long       m_lScore;            // +0x08 when it joined the team
        bool       m_bUnk0c;
        SPlayer*   m_pcNext;            // +0x10
    };
    struct STeam
    {
        STeam() { m_pcNext = NULL; m_pcPlayers = NULL; }

        SPlayer* m_pcPlayers;           // +0x00
        CTeam*   m_pcTeam;              // +0x04
        STeam*   m_pcNext;              // +0x08
    };

    CGameRuleHdlr();                    // 0x4b8fb0
    ~CGameRuleHdlr() { RemoveAll(); }
    void RemoveAll();                   // 0x4b8fd0
    void AddTeam(CTeam* pcTeam);        // expanded inline
    void AddToTeam(CTeam* pcTeam, CGameShip* pcShip);   // 0x4b9030
    void Remove(CGameShip* pcShip);     // 0x4b9140
    bool HasTeam(CTeam* pcTeam);        // 0x4b91d0

    DWORD  m_dwUnk00;
    bool   m_bActive;                   // +0x04
    DWORD  m_dwUnk08;
    DWORD  m_dwUnk0c;
    DWORD  m_dwUnk10;
    STeam* m_pcTeams;                   // +0x14
};

// The message that leaves private mode. Packed.
#pragma pack(push, 1)
struct SExitPrivMode
{
    DWORD m_dwObjectId;                 // +0x00 the ship's net id
};
#pragma pack(pop)

// The server's "enter private mode" message. Packed.
#pragma pack(push, 1)
struct SEnterPrivMode
{
    BYTE  m_abUnk00[0x41];
    DWORD m_dwObjectId;                 // +0x41 the ship's net id
};
#pragma pack(pop)

#include "AoA_MissionData.hpp"

// The missions on disk, read and written by name. The class name and
// GetScenario are from its log messages; the other names are placeholders.
class CScenarioHdlr
{
public:
    CScenarioHdlr();                                    // 0x4c34c0
    ~CScenarioHdlr();                                   // 0x4c34d0
    void Init(const char* pcFile, DWORD dwArg);         // 0x4c3510
    bool GetScenario(const char* pcName, CMission* pcMissionData);  // 0x4c35c0
    void SetScenario(const char* pcName, CMission* pcMission);  // 0x4c3770
    const char* GetNameList();                          // 0x4c38d0

    class CDataHandler* m_pcDataHdlr;      // +0x00
    DWORD            m_dwUnk04;         // +0x04
    char*            m_pcNameList;      // +0x08 what GetNameList returns
    BYTE             m_abUnk0c[0x40];
};

// An entry of the arena list the server sends (0x68 bytes, placeholder layout).
struct SArenaListEntry
{
    char m_szServer[0x20];              // +0x00 FindArenas compares it (placeholder name)
    char m_szName[0x3c];                // +0x20 "_all" stands for every arena
    DWORD m_dwId;                       // +0x5c
    DWORD m_adwUnk60[2];
};

// A squad and its members as the station sends them (job 12).
struct SSquadInfo                       // 0x28 bytes
{
    char  m_acName[0x20];               // +0x00
    DWORD m_dwId;                       // +0x20
    DWORD m_dwLeader;                   // +0x24
};
struct SSquadInfoMember                 // 0x28 bytes
{
    char  m_acName[0x20];               // +0x00
    DWORD m_dwUnk20;                    // +0x20
    DWORD m_dwId;                       // +0x24
};

struct SIgnoredName
{
    SIgnoredName() { m_psNext = NULL; }

    CStr          m_cName;                      // +0x00
    SIgnoredName* m_psNext;                     // +0x0c
};

// The players whose messages are not shown (+0xddc7c). Placeholder.
class CIgnore
{
public:
    CIgnore();                              // 0x4c49d0 (folded)
    ~CIgnore();                             // 0x4956f0
    void AddToIgnoreList(const char* pcName);   // 0x495730
    void Remove(const char* pcName);            // 0x4957d0 (placeholder name)
    void ReadInIgnoreList(const char* pcFile);  // 0x495860
    void WriteOutIgnoreList(const char* pcFile);  // 0x495920
    void Clear()
    {
        while (m_psFirst)
        {
            SIgnoredName* psNext = m_psFirst->m_psNext;
            if (m_psFirst)
            {
                delete m_psFirst;
                m_psFirst = NULL;
            }
            m_psFirst = psNext;
        }
    }
    bool IsIgnored(const char* pcName);         // 0x4959a0

    SIgnoredName* m_psFirst;                    // +0x00
};

// An object a spawner puts out from time to time (placeholder layout).
struct SSpawnedObject
{
    SSpawnedObject() { m_pcNext = NULL; m_pcShip = NULL; }

    CGameShip*      m_pcShip;           // +0x00 NULL when it is gone
    char            m_acName[0x20];     // +0x04
    char            m_acType[0x20];     // +0x24
    float           m_fX;               // +0x44 where it appears
    float           m_fY;               // +0x48
    float           m_fZ;               // +0x4c
    SSpawnedObject* m_pcNext;           // +0x50
};

// A spawner and its objects (placeholder layout).
struct SSpawner
{
    SSpawner() { m_pcObjects = NULL; m_pcNext = NULL; }
    ~SSpawner()
    {
        if (m_pcObjects)
        {
            delete m_pcObjects;
            m_pcObjects = NULL;
        }
    }

    CGameShip*      m_pcShip;           // +0x00
    DWORD           m_dwNextTime;       // +0x04 when it puts out the next one
    DWORD           m_dwInterval;       // +0x08 give or take a quarter
    SSpawner*       m_pcNext;           // +0x0c
    SSpawnedObject* m_pcObjects;        // +0x10
};

// Every spawner of a mission.
class CSpawnObjectHdlr
{
public:
    CSpawnObjectHdlr();                         // 0x4c49d0
    ~CSpawnObjectHdlr() { RemoveAll(); }
    void RemoveAll();                           // 0x4c49e0 (placeholder name)
    void Add(CGameShip* pcSpawner, const char* pcName, const char* pcType, float fX,
             float fY, float fZ, DWORD dwInterval);   // 0x4c4a20 (placeholder name)
    void ClearSpawnedObject(CGameShip* pcShip); // 0x4c4c40

    SSpawner* Find(CGameShip* pcShip)
    {
        for (SSpawner* pcSpawner = m_pcFirst; pcSpawner; pcSpawner = pcSpawner->m_pcNext)
            if (pcSpawner->m_pcShip == pcShip)
                return pcSpawner;
        return NULL;
    }

    SSpawner* m_pcFirst;                        // +0x00
};
#pragma pack(push, 1)
// The packet that LoadPlayer takes (placeholder name).
struct SLoadPlayer
{
    char        m_szVesselName[0x14];       // +0x00
    char        m_szDataBaseName[0x14];     // +0x14
    DWORD       m_dwNetId;                  // +0x28
    char        m_szTeam[0x14];             // +0x2c
    DWORD       m_dwTeamTag;                // +0x40
    BYTE        m_ucOwnTeamSlot;            // +0x44
    BYTE        m_ucOtherTeamSlot;          // +0x45
    CGamePlayer m_cPlayer;                  // +0x46
    float       m_fX;                       // +0x1e4
    float       m_fY;                       // +0x1e8
    float       m_fZ;                       // +0x1ec
    bool        m_bHasPlayer;               // +0x1f0 m_cPlayer is filled in
    BYTE        m_ucCustomConfig;                 // +0x1f1
};

// The packet that LoadObject takes (placeholder name).
struct SLoadObject
{
    DWORD GetNetId() const { return m_dwNetId; }

    char        m_szVesselName[0x20];       // +0x00
    char        m_szDataBaseName[0x20];     // +0x20
    char        m_szName[0x20];             // +0x40
    DWORD       m_dwNetId;                  // +0x60
    int         m_iTerrainType;             // +0x64
    DWORD       m_dwTime;                   // +0x68 for CGameShip::SetLifeTime
    char        m_szTeam[0x20];             // +0x6c
    DWORD       m_dwTeamTag;                // +0x8c 0: gets a numbered team
    BYTE        m_ucOwnTeamSlot;            // +0x90
    BYTE        m_ucOtherTeamSlot;          // +0x91
    float       m_fX;                       // +0x92
    float       m_fY;                       // +0x96
    float       m_fZ;                       // +0x9a
    D3DVECTOR   m_vGateExit;                // +0x9e for terrain type 7
    DWORD       m_dwOwnerId;                // +0xaa
    DWORD       m_dwTurnAccelX;             // +0xae m_usTurnAccelX of some
    BYTE        m_abUnkb2[8];               // +0xb2
    bool        m_bTarget;                  // +0xba shown in the target window
};
#pragma pack(pop)

#pragma pack(push, 1)
// Turns an object into a missile, as the server sends it (CAOAWorld::ObjectToMissile).
struct SObjectMissile
{
    enum { ceMaxNameSize = 0x20 };

    float m_fLock;                          // +0x00 percent
    DWORD m_dwTarget;                       // +0x04
    DWORD m_dwOwner;                        // +0x08 the ship that fired it
    int   m_iCount;                         // +0x0c missiles in this launch
    DWORD m_adwIds[16];                     // +0x10 their net ids
    char  m_szVesselName[0x20];             // +0x50
    char  m_szSystemName[0x20];             // +0x70 the owner's system that it leaves from
    WORD  m_wSystemId;                      // +0x90 the target's system that it is after
};
#pragma pack(pop)
typedef SObjectMissile SFireMissile;        // the original's name in LaunchActiveMissiles

// A player's score as position updates carry it (placeholder layout).
struct SShotStats
{
    short m_sKills;                         // +0x00
    short m_sDeaths;                        // +0x02
    long  m_lScore;                         // +0x04
    float m_fRating;                        // +0x08
    DWORD m_dwShotsFired;                   // +0x0c
    DWORD m_dwShotsHit;                     // +0x10
    WORD  m_wUnk14;                         // +0x14
    DWORD m_dwUnk18;                        // +0x18
    DWORD m_dwUnk1c;                        // +0x1c
    bool  m_bValid;                         // +0x20
    bool  m_bFullStats;                         // +0x21 with the shots (UPDATE_STATS)
};

class CCrc                                  // only its name is known, from a log text
{
};

// The scores (+0xddc8c).
class CScoreHdlr
{
public:
    CScoreHdlr(float fRating1, float fRating2, float fRating3);    // 0x495cb0
    ~CScoreHdlr();                                             // 0x495cf0
    WORD GetChecksum(CGamePlayer* psPlayer);                    // 0x495d10 (placeholder name)
    void GetStats(CGamePlayer* psPlayer, SShotStats* psStats);  // 0x495d80
    void SetStats(SShotStats sStats, CGamePlayer* psPlayer);    // 0x495e20
    void ProcessDeathStats(CPlayer* pcSelf, CGamePlayer* psPlayer);   // 0x495e70
    void SetRatings(float fRating1, float fRating2, float fRating3);    // 0x495ea0

    CCrc*       m_pcCrc;                                        // +0x00 (its log text calls it so)
    float       m_afRating[3];                                  // +0x04 server params "RATINGCONSTANT_1" to 3
};

// Turrets that change hands, as the server sends them (log text
// "ProcessTurretGroupStatus"; placeholder layout).
struct STurretGroupStatus
{
    DWORD     m_dwDormant;                      // +0x00
    DWORD     m_adwObjects[50];                 // +0x04 net ids, 0 ends the list
    char      m_szTeam[0x20];                   // +0xcc
};

// What CAOAWorld::UpdateTimers hands CAIScriptHdlr::OnSecond (placeholder layout).
struct SAlliesTick
{
    DWORD m_dwUnk00;                    // +0x00 always 0
    DWORD m_dwTime;                     // +0x04 g_pcTime->m_dwNow
};

// A player moved to another squad (placeholder layout).
struct SPlayerSquadTransfer
{
    DWORD m_dwPlayer;                   // +0x00 the player's m_dwId
    DWORD m_dwLeader;                   // +0x04 the new squad's leader
    DWORD m_dwSquad;                    // +0x08 the new squad (0 = none)
};

// Turns an object's m_bHeldInZone on or off (placeholder names).
struct SHeldInZone
{
    DWORD m_dwObjectId;                 // +0x00
    BYTE  m_bFlag;                      // +0x04
};

// A squad leader change as the server sends it (placeholder layout).
struct SNewSquadLeader
{
    DWORD m_dwSquad;                    // +0x00 compared with the player's m_dwSquad
    DWORD m_dwOldLeader;                // +0x04
    DWORD m_dwNewLeader;                // +0x08
};

// A game parameter the server sets by name (CAOAWorld::SetParam).
struct SGameParam
{
    char  m_acName[0x40];               // +0x00 lower-cased in place
    float m_fValue;                     // +0x40
};

// A self ship's vessel and what it carries (CAOAWorld::SetSelfShip).
#pragma pack(push, 1)
struct SSelfShipData
{
    struct SItem
    {
        WORD m_wId;                     // +0x00 0: none; bit 15: a system's id, bit 14: a pod type's
        BYTE m_bySystem;                // +0x02 the ship system it goes to
    };
    enum { ITEMS = 0x80 };

    BYTE  m_bySelf;                     // +0x00 index into m_acSelf (0: the own ship)
    char  m_szVesselName[0x20];         // +0x01
    char  m_szDataBaseName[0x24];       // +0x21
    SItem m_asItems[ITEMS];             // +0x45
};
#pragma pack(pop)

// A growable pointer list kept inline in CAOAWorld: count, room (10 to start)
// and the buffer, grown by half when full (placeholder name).
template <class T>
struct CGrowList
{
    enum { ROOM = 10 };

    CGrowList()
    {
        m_pList = NULL;
        m_uCount = 0;
        m_uAlloc = ROOM;
        m_pList = new T[m_uAlloc];
    }
    ~CGrowList() { delete[] m_pList; }

    void RemoveAll()
    {
        m_uCount = 0;
        delete[] m_pList;
        m_uAlloc = ROOM;
        m_pList = new T[m_uAlloc];
    }

    unsigned int m_uCount;               // +0x00
    unsigned int m_uAlloc;               // +0x04
    T*           m_pList;                // +0x08

    void Insert(unsigned int uPos, const T& rcItem)
    {
        if (m_uCount >= m_uAlloc)
        {
            T* pOld = m_pList;
            m_uAlloc += m_uAlloc >> 1;
            m_pList = new T[m_uAlloc];
            memcpy(m_pList, pOld, m_uCount * sizeof(T));
            delete[] pOld;
        }
        unsigned int i = m_uCount;
        if (uPos >= m_uCount)
            m_pList[i] = rcItem;
        else
        {
            for (; i > uPos; i--)
                m_pList[i] = m_pList[i - 1];
            m_pList[i] = rcItem;
        }
        m_uCount++;
    }
    void Add(const T& rcItem) { Insert(m_uCount, rcItem); }
};

#pragma pack(push, 1)
// An order to the wing (placeholder name).
struct SWingTarget
{
    enum { ORDER_FORM_UP = 8, ORDER_ATTACK = 12 };
    BYTE  m_byOrder;                        // +0x00
    DWORD m_dwFrom;                         // +0x01 the net id of the one who gives it
};
#pragma pack(pop)

#pragma pack(push, 1)
// A flag was picked up, claimed or sent home (placeholder layout and names).
struct SHitFlag
{
    DWORD m_dwFlag;                         // +0x00
    bool  m_bSameTeam;                      // +0x04 the flag is the holder's own
    DWORD m_dwHolder;                       // +0x05
};
// A flag goes from its carrier to another ship, or back into space.
struct STransferFlag
{
    DWORD m_dwFlag;                         // +0x00
    DWORD m_dwHolder;                       // +0x04 0 for none
    bool  m_bShow;                          // +0x08
    float m_fX, m_fY, m_fZ;                 // +0x09
    bool  m_bToTeam;                        // +0x15 it joins the holder's team
};
// A player begins or ends watching another ship.
struct SSpecMode
{
    bool  m_bOn;                            // +0x00
    DWORD m_dwSelfId;                       // +0x01
    DWORD m_dwTargetId;                     // +0x05
};
#pragma pack(pop)

// VTABLE: AOA_2_8_0 0x59dc68 IChatListener
// VTABLE: AOA_2_8_0 0x59dc88 CClassLinker<CAOAWorld>
// class CAOAWorld
class CAOAWorld : public CClassLinker<class CAOAWorld>, public IChatListener
{
public:
    CAOAWorld();                                 // 0x4a43a0
    virtual ~CAOAWorld();
    void FreeNames();                           // expanded in the destructor (placeholder name)
    void Init();                                // 0x4a4ad0 (placeholder name)
    void SetNewSquadLeader(SNewSquadLeader* psNewSquadLeader);   // 0x4b19a0
    // Sets the first self's m_bSelfNear when another self ship is in range.
    void CheckSelfNear();                       // 0x4afb60
    void SetHeldInZone(SHeldInZone* psFlag);    // 0x4b1ad0 (placeholder name)
    // Adds iShift to the score of the self ship dwId.
    void ShiftScore(DWORD dwId, long lShift);   // 0x4b1250
    void PlayerSquadTransfer(SPlayerSquadTransfer* psPlayerSquadTransfer);   // 0x4b0490
    void LoadMission(const char* pcName, DWORD dwUnused);   // 0x4b1e80
    void StartMission(CMission* pcMission);     // 0x4b1fa0
    void SetObjectTeam(CGameShip* pcShip, const char* pcTeam, DWORD dwTag);  // 0x4af0e0
    void SetObjectTeam(CGameShip* pcShip, const STeamName* pTeam);         // 0x4af150
    void ObjectToTeam(SObjectTeam* pRequest);   // 0x4af1c0
    // Self ships have bit 31 set in their net id.
    bool IsSelfShip(CGameShip* pcShip);         // 0x4af420
    void SetObjectToBotTeam(CGameShip* pcShip); // 0x4af440
    // A line typed into a chat window: a command, or text for other players.
    bool ProcessUserCommand(const char* pcText, struct SChatMsg* psMsg);    // 0x4aae40
    // Whether the first self's account may use a command of dwLevel.
    bool CanUse(DWORD dwLevel) { return GetSelf()->GetPlayer()->m_dwAccess >= dwLevel; }
    void ProcessAsCommand(const char* pcText);  // 0x4ab250
    void AddTargetOnlyObject(const char* pcVessel, const char* pcName, float fX, float fY, float fZ);
    void SwitchToNewScene(const char* pcScene);
    void ProcessEnterPrivMode(SEnterPrivMode* psEnter);    // 0x4afd40
    void ProcessExitPrivMode(SExitPrivMode* psExit);       // 0x4afdc0
    // Unknown tags get a shared "-ERR-" team owned by the first self.
    CTeam* GetTeamByTeamTag(DWORD dwTag);       // 0x4b0cc0
    // log text: "CAOAWorld::FindNewTeamLeader"; pcOld (if any) must be the leader
    void FindNewTeamLeader(CTeam* pcTeam, CGameShip* pcOld);    // 0x4b0ad0
    void SetAllAttitudesByTeam(CTeam* pcTeam);  // 0x4af4c0 the self ship changed team
    // Ids 0x4000 and up live in a separate table.
    CGameShip* GetShip(unsigned int uId)
    {
        if (uId & 0x4000)
            return m_cTableShips.m_pacList[uId & 0xfff];
        return &m_acShips[uId];
    }
    // A net id's top bits say where the object lives: self ships, the fixed
    // ship array, the ship list, or the table of ids 0x4000 and up.
    CGameShip* FindShipByNetId(DWORD dwId)
    {
        if (dwId == 0)
            return NULL;
        if (dwId & NETID_SELF)
        {
            for (DWORD i = 0; i < m_ucMaxPlayers; i++)
                if (m_acSelf[i].m_dwNetId == dwId)
                    return &m_acSelf[i];
        }
        else if (dwId & NETID_SHIP)
        {
            for (DWORD i = 0; i < m_usMaxObjects; i++)
                if (m_acShips[i].m_dwNetId == dwId)
                    return &m_acShips[i];
        }
        else if (dwId & NETID_LIST)
        {
            for (CGameShip* pcShip = m_pShips->m_pFirst; pcShip != NULL; pcShip = pcShip->m_pNext)
                if (pcShip->m_dwNetId == dwId)
                    return pcShip;
        }
        else if (dwId & NETID_TABLE)
        {
            for (DWORD i = 0; i < m_cTableShips.m_uCount; i++)
                if (m_cTableShips.m_pacList[i]->m_dwNetId == dwId)
                    return m_cTableShips.m_pacList[i];
        }
        return NULL;
    }
    CPlayer* FindSelfByNetId(DWORD dwId)
    {
        if (dwId != 0 && (dwId & NETID_SELF))
            for (DWORD i = 0; i < m_ucMaxPlayers; i++)
                if (m_acSelf[i].m_dwNetId == dwId)
                    return &m_acSelf[i];
        return NULL;
    }
    // The same through the accessors: some callers have this form (placeholder name).
    CPlayer* FindPlayer(DWORD dwId)
    {
        if (dwId == 0)
            return NULL;
        if (dwId & NETID_SELF)
            for (DWORD i = 0; i < GetSelfCount(); i++)
                if (m_acSelf[i].GetNetId() == dwId)
                    return &m_acSelf[i];
        return NULL;
    }
    CPlayer* FindSelf(DWORD dwId)
    {
        for (DWORD i = 0; i < m_ucMaxPlayers; i++)
            if (m_acSelf[i].m_dwNetId == dwId)
                return &m_acSelf[i];
        return NULL;
    }
    class CAIScriptHdlr* GetAllies() { return m_pcAllies; }
    BYTE GetSelfCount() { return m_ucMaxPlayers; }
    WORD GetShipCount() { return m_usMaxObjects; }
    // the index of the first object that is not in use, lIndex if all are
    long FindFreeObject(long lIndex)
    {
        for (unsigned int i = 1; i < MAX_OBJECTS; i++)
        {
            if (!m_acShips[i].m_bActive && !m_acShips[i].m_bTerrain)
                return i;
        }
        return lIndex;
    }
    // m_usMaxObjects goes past the index of pcShip
    void CountObject(CGameShip* pcShip)
    {
        unsigned short usIndex = (unsigned short)pcShip->m_dwNetId;
        if ((unsigned short)(usIndex & 0xfff) >= m_usMaxObjects)
            m_usMaxObjects = usIndex + 1;
    }
    // The same through the accessors: other callers have this form (placeholder name).
    CGameShip* FindObject(DWORD dwId)
    {
        if (!dwId)
            return NULL;
        if (dwId & NETID_SELF)
        {
            for (DWORD i = 0; i < GetSelfCount(); i++)
                if (m_acSelf[i].GetNetId() == dwId)
                    return &m_acSelf[i];
        }
        else if (dwId & NETID_SHIP)
        {
            for (DWORD i = 0; i < GetShipCount(); i++)
                if (m_acShips[i].GetNetId() == dwId)
                    return &m_acShips[i];
        }
        else if (dwId & NETID_LIST)
        {
            for (CGameShip* pcShip = m_pShips->m_pFirst; pcShip != NULL; pcShip = pcShip->m_pNext)
                if (pcShip->GetNetId() == dwId)
                    return pcShip;
        }
        else if (dwId & NETID_TABLE)
        {
            for (DWORD i = 0; i < m_cTableShips.GetCount(); i++)
                if (m_cTableShips[i]->GetNetId() == dwId)
                    return m_cTableShips[i];
        }
        return NULL;
    }
    void SwapVessel(const char* pcVessel);      // 0x4a6700 the own ship gets another vessel
    void ProcessWingTarget(struct SWingTarget* psTarget); // 0x4b47e0
    void SetupTfcGame(int bTfc);                // 0x4b0470 only logs
    void UnDockObject(CGameShip* pcObj);        // 0x4b0620
    void DockObject(CPlayer* pcObj, CGameShip* pcDockingWith); // 0x4b0570
    CGameShip* GetTableShip(DWORD i);           // 0x4b09f0
    void SetSelfPlayerInfo(SPlayerInfoMsg* psMsg);  // 0x4b1210
    void IncShotsFired();                      // 0x4b1230
    void IncShotsHit();                      // 0x4b1240
    void NotifyTracker(DWORD dwArg);            // 0x4aee60
    void TrackObject(DWORD dwId, DWORD dwArg);  // 0x4b2200 (placeholder name)
    void SetObjectDormant(CGameShip* pcObj, int iState);    // 0x4a8630
    // Stores the arenas the server lists (placeholder name).
    void SetSquadInfo(SSquadInfo* psInfo, SSquadInfoMember* psMembers, unsigned int uCount);  // 0x4b16e0 (placeholder name)
    void SetArenaList(SArenaListEntry* psEntries, unsigned int uCount);  // 0x4b0660
    // Adds an AI ship (logs "CAOAWorld::AddAI [%s].."). Placeholder parameter names.
    CGameShip* AddAI(const char* pcType, float fX, float fY, float fZ, const char* pcArg5);  // 0x4aa2f0
    // Spawns a mentor ship named pcName: asks the server when online, else
    // adds it locally on the bot team (placeholder parameter names).
    void SpawnMentor(const char* pcName, const char* pcType, float fX, float fY, float fZ);  // 0x4a99c0
    // Puts pcShip on the first unused team named by a number from iNumber up (placeholder name).
    void SetObjectToNumberTeam(CGameShip* pcShip, int iNumber);   // 0x4b0a10
    // Moves the ships that aren't drawn this frame (log text names it UpdateActiveTerrain).
    void UpdateActiveTerrain(DWORD dwFrameTime, CDx7Api::SView* pView);   // 0x4b3030
    // Turns gun iGun (-1: the current one) on or off for the own ship (placeholder name).
    void SetSelfGunState(int iGun, bool bOn);   // 0x4b2c10
    // Recharges every system of pcShip and refills its missile mount (placeholder name).
    void RechargeShip(CGameShip* pcShip);       // 0x4b2340
    // Once-a-second and 1.5-second game timers (placeholder name).
    void UpdateTimers();                        // 0x4b23d0
    // Whether pvPos is within 5000 units of the own ship (positions are kept
    // at ten times scale; placeholder name).
    bool IsNearSelf(const D3DVECTOR* pvPos);    // 0x4a4a20
    // Plays the lock warning if ships are after the own ship; returns the
    // repeat delay, 100-1000 by the nearest one's distance, 500 if none
    // (placeholder name).
    int PlayLockWarning();                      // 0x4afc30
    void UpdateMissions();                      // 0x4b2460 every 1.5 seconds
    void UpdateMissionGroup(CMission* pcMission, SMissionGroup* psEntry); // 0x4b2740
    void UpdateMissionShip(CMission* pcMission, CGameShip* pcShip); // 0x4b28f0
    void ToggleInvulnerable();                  // 0x4afbf0
    // log text: "CAOAWorld::SetupSpecMode"; a self ship watches pcTarget, or stops
    void SetupSpecMode(CPlayer* pcSelf, CGameShip* pcTarget, bool bOn);  // 0x4b0d40
    void OnEnterSafeZone(CPlayer* pcSelf);    // 0x4af590
    // log text: "::DoHaveDiedTrivia"; pcKiller may be NULL
    void DoHaveDiedTrivia(CGameShip* pcKilled, CGameShip* pcKiller);    // 0x4a7820
    void DoHaveDiedTrivia(DWORD dwKilled, DWORD dwKiller);              // 0x4a75a0
    void RefillSelf(int iSelf);                 // 0x4a66e0 (placeholder name)
    void AddSystemDamage(const SSystemDamage& rsEntry); // 0x4a5d10 (placeholder name)
    void WriteArenaMessage(const char* pcText); // 0x4aa2c0
    // The listed arenas on a server, NULL if there are none (placeholder name).
    CVarArray<SArenaListEntry>* FindArenas(CStr& rcServer);     // 0x4b0860
    void ProcessTurretGroupStatus(STurretGroupStatus* psMsg);   // 0x4b1330
    // log texts: "CAOAWorld::LoadMissionGroupPlayerMembers", "...SquadMembers"
    void LoadMissionGroupPlayerMembers(CPlayer* pcSelf, CMission* pcMission, SMissionGroup* psGroup);  // 0x4b24f0
    void LoadMissionGroupSquadMembers(SMissionGroup* psGroup, DWORD dwUnk24);    // 0x4b3de0
    void LoadMissionGroupBots(SMissionGroup* psGroup, DWORD dwUnk24);            // 0x4b40d0 (placeholder name)
    void ReleaseShip(CGameShip* pcShip);        // 0x4aac20 drops every reference to it (placeholder name)
    void PickStartPos(CGameShip* pcShip);           // 0x4afe40
    bool ChangeObjectGfx(CGameShip* pcShip, const char* pcName);    // 0x4a9ac0
    // What AllocNewObject makes. Target-only objects live in m_cTableShips, terrain in m_pShips.
    enum
    {
        OBJECT_SHIP = 0,
        OBJECT_POWERUP = 1,
        OBJECT_TERRAIN = 2,
        OBJECT_MISSILE = 3,
        OBJECT_TARGET = 4,
    };
    enum { MAX_OBJECTS = 1024 };
    // lIndex < 0 picks a free slot (or the id's low word).
    CGameShip* AllocNewObject(int iType, long lIndex, DWORD dwId);  // 0x4a7cd0
    // log text: "[LoadPlayer complete]"
    CPlayer* LoadPlayer(SLoadPlayer* psPlayer);   // 0x4a86e0
    // Adds a ship of the bot team (placeholder name).
    CGameShip* AddBotShip(const char* pcName, const char* szVesselName, const char* szDataBaseName,
                          float fX, float fY, float fZ);    // 0x4a9800
    // The next ones are named by their log texts; the packets' layouts are not known yet.
    void SetEWEffectiveness(float fScale)       { m_fEWEffectiveness = fScale; }
    void SetMissilePredict(float fPredict) { m_fMissilePredict = fPredict; }
    void SetECMAccel(float fAccel)         { m_fECMAccel = fAccel; }
    void SetECMEffectiveness(float fUnk)            { m_fECMEffectiveness = fUnk; }
    void ObjectToMissile(CGameShip* pcObj, struct SObjectMissile* psMissile);   // 0x4a6be0
    void ProcessHitFlag(struct SHitFlag* psHit);                    // 0x4af660
    void ProcessTransferFlag(struct STransferFlag* psTransfer);     // 0x4b0010
    void OnReceiveMissileLaunch(struct SObjectMissile* psLaunch);   // 0x4b39c0
    CGameShip* LoadObject(struct SLoadObject* psObject);              // 0x4a8a80
    // Starts the mission that the server sent.
    void StartMission(char* szBuffer, unsigned int uSize);  // 0x4b1cb0
    // The self ship with that name; bWild matches the start only.
    CPlayer* FindSelfByName(CStr cName, bool bWild);      // 0x4b2d30
    // sends a line typed into a chat window; false if its command or names are
    // wrong (placeholder name)
    // Puts pcShip in a group; the others in it become its neighbours (placeholder names).
    void SetShipGroup(struct SShipGroup* psGroup, DWORD dwArg, CGameShip* pcShip);  // 0x4b4490
    void ClearNeighbours(CGameShip* pcShip);    // 0x4b46b0 (placeholder name)
    // What NotifyViews reports to the game's views (placeholder names).
    enum
    {
        GAMEVIEW_OBJECT_ALLOCATED = 1,
        GAMEVIEW_SELF_ADDED       = 2,
        GAMEVIEW_OBJECT_CREATED   = 3,
        GAMEVIEW_PLAYER_LOADED    = 4,
        GAMEVIEW_OBJECT_LOADED    = 5,
        GAMEVIEW_OBJECT_NAME      = 6,
        GAMEVIEW_OBJECT_REMOVED   = 7,
        GAMEVIEW_SELF_REMOVED     = 8,
        GAMEVIEW_OBJECT_VESSEL    = 9,
        GAMEVIEW_OBJECT_GFX       = 10,
        GAMEVIEW_OBJECT_DIED      = 11,
        GAMEVIEW_KTX_PARAM        = 12,
        GAMEVIEW_SELF_SPECTATES   = 13,
        GAMEVIEW_WORLD_GONE       = 14,
    };
    void SetSelfTurnRates(const STurnRates* psRates);   // 0x4a6510
    void SetSelfThrottle(WORD wAccel, short sThrottle); // 0x4a6380 (placeholder name)
    void EnumerateTurrets(CGameShip* pcObject);         // 0x4a6a60 gives each turret and the ship itself its AI
    // A new object (built by 0x49a9b0) is announced to the views and the tracker.
    void OnObjectCreated(CGameShip* pcObject);   // 0x4a90b0
    void RemoveSelf(BYTE ucNetId);              // 0x4a92d0
    void RemoveShip(unsigned short usNetId);    // 0x4a9460
    void RemoveObject(CGameShip* pcShip);       // 0x4a9490 (placeholder name)
    void ApplyDamageToSystem(SSystemDamage* psDamage, int iCount);   // 0x4a5be0
    // Removes the objects of a 0-terminated net id list of up to 100 (placeholder name).
    void RemoveObjects(const DWORD* pdwIds);    // 0x4a96b0
    void UpdateWarnings(int iArg);              // 0x4a7b40
    bool IsInWarningRange(SShipState* psShip, SShipState* psSelf);  // 0x4a48a0 (placeholder name)
    void ProcessZones(CPlayer* pcSelf);       // 0x4a5bc0
    void UpdateTerrain();                       // 0x4aedf0 (AoA_World.cpp)
    void SetSquadLeader(DWORD dwSquad, DWORD dwLeader); // 0x4b1a60 (AoA_World.cpp)
    void FreeResources();                   // 0x4a7c60
    void Update();                          // 0x4aee90 (AoA_World.cpp)
    class CSquadMgr* GetSquadMgr();     // 0x4b1c00
    virtual void UpdateView(CView* pcGenView, int iWhat, int iArg);   // slot 6 0x4a59c0
    // names a ship and tells the views
    void SetObjectName(CGameShip* pcShip, const char* pcName);  // 0x4a8490 (placeholder name)
    void AddInvite(struct SSquadInvite* psInvite);          // 0x4a5e20
    void AddSolicitation(struct SSquadInvite* psInvite);    // 0x4a6070
    CPlayer* FindSelfById(DWORD dwId);            // 0x4b2f00 (matches CGamePlayer::m_dwId)
    void LoadTune(char* pcFile);                    // 0x4010f0 empty, folded (placeholder name)
    CGameShip* FindObjectByName(const char* szName);    // 0x4b2f80
    // load iCount missiles of type pcType into the first mount with room
    void SetParam(SGameParam* psParam);             // 0x4aa1d0
    // update a self ship, keeping the own ship's shield share (placeholder names)
    void SetSelfShip(SSelfShipData* psData);        // 0x4a6930
    bool ChangeObjectVesselCustom(CPlayer* pcObject, SSelfShipData* psConfig);  // 0x4a9d60
    void PreProcessPodAttach(CPlayer* pcObject, class CSceneObj* psType);       // 0x4aa590
    void LoadObjectMissiles(CGameShip* pcObject, const char* pcType, int iCount);  // 0x4b3d30
    void SetPlayerName(const char* pcName);         // 0x4b21a0
    void SetSquadName(const char* pcName);          // 0x4b21d0
    // Sets up the first self ship for dwId; bOnline says whether a server is in charge.
    CGameShip* GetObject(DWORD dwId, bool bOnline);  // 0x4a7c90
    // log text: "AllocNewPlayer". lIndex < 0 picks a free slot (or the id's low word).
    CPlayer* AddSelf(long lIndex, DWORD dwId);      // 0x4a81a0 (placeholder name)
    enum { MAX_PLAYERS = 50 };
    // Electronic warfare: what a target's ECM takes off the lock at a distance, and how
    // far a scanner reaches (a weight of -1 means m_fEWBreakEvenDist; placeholder names).
    float GetECMShift(float fBase, float fA, float fB, float fUnused, float fWeight); // 0x4a9240
    float GetECCMRange(float fBase, float fScale, float fUnused, float fWeight); // 0x4a9290
    // Asks the server to turn mentor mode on or off for the first self.
    void SetMentorMode(bool bOn);                   // 0x4a9980
    // Gives pcObject the vessel szVesselName from the object database szDataBaseName.
    bool ChangeObjectVessel(CGameShip* pcObject, const char* szVesselName, const char* szDataBaseName);  // 0x4aa140
    bool PreLoadObjectVessel(CGameShip* pcObject, const char* szVesselName, const char* szDataBaseName); // 0x4aa8c0
    bool ApplyObjectVessel(CGameShip* pcObject);     // 0x4aaaf0
    void SetOffline(bool bOffline);                  // 0x4a62c0
    void ResetHud();                                // 0x4a62f0 clear the HUD option table, then switch the defaults on
    // lock the own ship's throttle or give the player's back (placeholder names)
    DWORD LockThrottle()
    {
        m_bThrottleLocked = true;
        return m_dwLockedThrottle;
    }
    DWORD UnlockThrottle()
    {
        m_bThrottleLocked = false;
        return m_dwSavedThrottle;
    }
    unsigned int LaunchActiveMissiles(CGameShip* pcShip);   // 0x4b3160 (middle click)

    // Reached as g_pcWorld->GetSelf()->GetPeer() (assert text in LoginArena).
    CPlayer* GetSelf() { return &m_acSelf[0]; }
    CPerceivedDamage* GetHitLog() const { return m_pcHitLog; }
    bool IsServer() const { return m_bServer; }
    // The own index stands for the first (placeholder name).
    CPlayer* GetSelfByIndex(BYTE byIndex)
    {
        if (byIndex == (BYTE)m_acSelf[0].m_dwNetId)
            byIndex = 0;
        return &m_acSelf[byIndex];
    }
    class CScoreHdlr* GetDeathStats() { return m_pcDeathStats; }
    DWORD GetSelfTag() { return GetSelf()->m_dwNetId; }
    CParams* GetParams() { return m_pParams; }
    CWarningNotify* GetWarningNotify() const { return m_pcWarningIndicatorNotify; }
    CSpawnObjectHdlr* GetSpawnHdlr() const { return m_pcSpawnHdlr; }
    void RegisterWarningNotify(CWarningNotify* pcNotify);     // 0x4a4810
    // Clears the warning-indicator listener if it is pcNotify.
    void UnregisterWarningNotify(CWarningNotify* pcNotify);   // 0x4a4850
    bool DoesObjectHaveTurrets(CGameShip* pcObject);          // 0x4a6a00

    // +0x000 to +0x03f: the scene-object base; +0x040: the chat listener's vtable
    long         m_lSelfShots;              // +0x000044 shots fired by the own ship (gunshot trace)
    long         m_lWatchShots;             // +0x000048 shots fired by m_pcWatchShip
    CGameShip    m_acShips[1025];           // +0x00004c
    CPlayer    m_acSelf[51];                // +0x0d2394 (count m_ucMaxPlayers)
    CVarArray<CGameShip*> m_cTableShips;    // +0x0ddadc ships with ids 0x4000 and up (type 4)
    // PreProcessPodAttach's divisors; ChangeObjectVesselCustom clears them for each item (placeholder names)
    float        m_fShieldPods;             // +0x0ddaf0
    float        m_fECMPods;                // +0x0ddaf4
    float        m_fScannerPods;            // +0x0ddaf8
    float        m_fWarningSlope;           // +0x0ddafc how far off its aim a ship sets off the warning (placeholder name)
    bool         m_bServer;                 // +0x0ddb00 this is the game server (always false in the client)
    BYTE         m_abUnkddb01[3];
    float        m_fEWBreakEvenDist;        // +0x0ddb04 server param "EWBreakEvenDistance"
    float        m_fEWEffectiveness;        // +0x0ddb08 server param "EWEFFECTIVENESS"
    float        m_fMissilePredict;         // +0x0ddb0c server param "MISSILEPREDICTFACTOR"
    float        m_fECMAccel;               // +0x0ddb10 server param "ECMACCELFACTOR"
    // server params for the AIs (placeholder names)
    float        m_fECMEffectiveness;       // +0x0ddb14 percent
    float        m_fMissileSelfDestruct;    // +0x0ddb18 server param "MISSILESELFDESTRUCTLOCKFACTOR"
    float        m_fAIScanWeight;           // +0x0ddb1c
    float        m_fAIFastSpeed;            // +0x0ddb20
    float        m_fAIFastFactor;           // +0x0ddb24
    float        m_fGuessRange;             // +0x0ddb28 how far off its target an AI may aim
    float        m_fAIBaseAccelFactor;      // +0x0ddb2c server param "AIBaseAccelFactor", scales a missile's own rates
    float        m_fMinLaunchDist;          // +0x0ddb30 server param "minlaunchdist"
    int          m_iLaunchCount;            // +0x0ddb34 server param "launchcount"
    float        m_fTurretOcv;              // +0x0ddb38 server param "turretocv" (percent / 100)
    CWarningNotify* m_pcWarningIndicatorNotify;       // +0x0ddb3c ("m_pcWarningIndicatorNotify")
    DWORD        m_dwLockedThrottle;        // +0x0ddb40 the throttle while it is locked
    DWORD        m_dwSavedThrottle;         // +0x0ddb44 the own ship's throttle when it was taken over
    bool         m_bThrottleLocked;         // +0x0ddb48
    BYTE         m_abUnkddb49[3];           // +0x0ddb49
    class CAIScriptHdlr* GetScripts() { return m_pcAllies; }
    class CAOATarget* GetArena() { return m_pcArena; }
    bool IsOffline() const { return m_bOffline; }
    class CAIScriptHdlr* m_pcAllies;          // +0x0ddb4c placeholder name
    class CScenarioHdlr* m_pcMissions;      // +0x0ddb50 placeholder name
    CTeamHdlr*   m_pcteamHdlr;              // +0x0ddb54
    char**       m_ppcNames;                // +0x0ddb58 ends with a name that starts with 0xff (placeholder)
    bool         m_bSelfOnAI;               // +0x0ddb5c the chat command auto: an AI flies the own ship
    bool         m_bOffline;                // +0x0ddb5d no server; missions are loaded locally
    bool         m_bTrackTerrain;           // +0x0ddb5e UpdateTerrain runs each frame
    BYTE         m_abUnkddb5f;              // +0x0ddb5f
    CGameShip*   m_pcTerrain;               // +0x0ddb60 terrain under the player
    CPrefs*      m_pPrefs;                  // +0x0ddb64
    class CSquadMgr* m_pcSquadMgr;  // +0x0ddb68 created by GetSquadMgr
    BYTE         m_ucMaxPlayers;            // +0x0ddb6c (2 = offline test arena; also the m_acSelf count)
    BYTE         m_ucUnkddb6d;              // +0x0ddb6d
    unsigned short m_usMaxObjects;          // +0x0ddb6e (200 offline; the m_acShips count)
    DWORD        m_dwUnkddb70;              // +0x0ddb70
    DWORD        m_dwUnkddb74;              // +0x0ddb74
    class CDataHandler* m_pcSettings;          // +0x0ddb78 settings.aoa (placeholder name)
    char         m_szRemotePassword[0x14];     // +0x0ddb7c for the server's remote commands
    char         m_szObjectFile[0x50];      // +0x0ddb90 "AoAObjects.odb" (placeholder name)
    char         m_szUnkddbe0[0x50];        // +0x0ddbe0
    CVarArray<void*> m_cUnkddc30;           // +0x0ddc30
    class CCollisions* m_pcTracker;         // +0x0ddc44 placeholder name
    class CPerceivedDamage* m_pcHitLog;              // +0x0ddc48 hits by the own ship (placeholder)
    class CPerceivedDamage* m_pcHitTakenLog;         // +0x0ddc4c hits on the own ship (placeholder)
    CTerrainObjectHandler* m_pShips;                // +0x0ddc50
    CStr         m_cTerrain;                // +0x0ddc54 terrain to load
    CStr         m_cBackground;             // +0x0ddc60
    bool         m_bSoundOn;                // +0x0ddc6c the chat command mute
    SShipState*  m_psFlight;                // +0x0ddc70 what the controls fly, NULL for the own ship
    SShipState*  m_psQueuedState;           // +0x0ddc74 of the terrain object that the QT command found
    DWORD        m_dwUnkddc78;              // +0x0ddc78
    CIgnore* m_pcIgnoreList;            // +0x0ddc7c (placeholder name)
    CAOAZoneHandler* m_pIdList;                 // +0x0ddc80
    DWORD        m_dwUnkddc84;              // +0x0ddc84
    CParams*     m_pParams;                 // +0x0ddc88
    class CScoreHdlr* m_pcDeathStats;      // +0x0ddc8c placeholder name
    CVector      m_vBeforeSpec;             // +0x0ddc90 where the own ship was before it watched another
    CAOATarget*  m_pcArena;                 // +0x0ddc9c
    CVarArray<CStr> m_cUnkddca0;            // +0x0ddca0
    CSpawnObjectHdlr* m_pcSpawnHdlr;        // +0x0ddcb4 told when a ship is removed
    BYTE         m_ucSelfSerial;            // +0x0ddcb8 bumped for each new self ship (high word of its net id)
    BYTE         m_abUnkddcb9[3];           // +0x0ddcb9
    float        m_fBountyPerSecond;        // +0x0ddcbc (placeholder name)
    CGameShip*   m_pcWatchShip;             // +0x0ddcc0 the gunshot code logs its shots (placeholder)
    float        m_fSelfNearRange;          // +0x0ddcc4 (placeholder name)
    DWORD        m_dwNextSecond;            // +0x0ddcc8 of UpdateTimers
    bool         m_bMissionRunning;         // +0x0ddccc cleared by LoadMission (placeholder name)
    BYTE         m_abUnkddccd[3];
    DWORD        m_dwMissionSeconds;             // +0x0ddcd0 how long the mission has run
    class CGameRuleHdlr* m_pcGameRules;          // +0x0ddcd4 placeholder name
    bool         m_bAnnounceLeader;         // +0x0ddcd8 (placeholder name)
    BYTE         m_abUnkddcd9[3];
    DWORD        m_dwUnkddcdc;              // +0x0ddcdc
    float        m_fStartRange;             // +0x0ddce0 how far from m_vStart ships start (placeholder name)
    bool         m_bUnkddce4;               // +0x0ddce4
    D3DVECTOR    m_vStart;                  // +0x0ddce8 (placeholder name)
    int          m_iMaxFlags;               // +0x0ddcf4 server param "FlagsCanCarryAtOnce"
    long         m_lCarryFlagTime;          // +0x0ddcf8 server param "CarryFlagTimer"
    bool         m_bUnkddcfc;               // +0x0ddcfc
    DWORD        m_adwUnrecovered3c[6];     // +0x0ddd00
    CGameShip*   m_apcFlags[2];             // +0x0ddd18 (placeholder names)
    CGameShip*   m_apcFlagCarriers[2];      // +0x0ddd20 who has them
    float        m_fNearRange;              // +0x0ddd28 "Near Dock" distance
    CVarArray<SArenaListEntry> m_cArenaList; // +0x0ddd2c set by SetArenaList
    CVarArray<SArenaListEntry> m_cFoundArenas;  // +0x0ddd40 FindArenas' result
    bool         m_bArenaListSet;           // +0x0ddd54
    bool         m_bAllArenas;              // +0x0ddd55 the list holds "_all"
    BYTE         m_abUnkddd56[2];           // +0x0ddd56
    void SetArenaMinLevel(int iLevel) { m_iArenaMinLevel = iLevel; }
    int          m_iArenaMinLevel;          // +0x0ddd58 level limit of the selected arena
    DWORD        m_dwUnkddd5c;              // +0x0ddd5c
    int          m_iTargetingAIs;           // +0x0ddd60 server param "TargettingAIProcessCountPerFrame"
    float        m_fMarkX;                  // +0x0ddd64 where the DMARK command was given
    float        m_fMarkY;                  // +0x0ddd68
    float        m_fMarkZ;                  // +0x0ddd6c
    float        m_fShieldShare;            // +0x0ddd70 own shield level / max across SetSelfShip
    long         m_lMaxPerTeam;             // +0x0ddd74 server param "MaxPerTeam"
    DWORD        m_dwUnkddd78;              // +0x0ddd78
    CGrowList<CMission*> m_cMissions;      // +0x0ddd7c
    CMission*    m_pcMission;               // +0x0ddd88 the running one (placeholder name)
    DWORD        m_dwNextUpdate;            // +0x0ddd8c when UpdateTimers next runs UpdateMissions
    bool         m_bUnkddd90;               // +0x0ddd90
    char         m_szPlayerName[0x40];      // +0x0ddd91 handle the game was entered with
    char         m_szSquadName[0x40];       // +0x0dddd1
};

extern CAOAWorld* g_pcWorld;                   // 0x5e34f4
// The original's name for g_pcWorld, seen in an assert string.

// Releases the app's resources before an early exit (logs
// "ENTER [FreeAppResources]").
void FreeAppResources();                    // 0x448770

#endif
