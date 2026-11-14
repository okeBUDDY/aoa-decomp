// The client's top-level game object (g_pGame) and the pieces of it the
// front end reaches into. Class names are placeholders; the object is huge
// (it embeds the world tables), so most of it is still unrecovered.
#ifndef AOAGAME_H
#define AOAGAME_H

#include "../UtilCode/SockAddr.hpp"
#include "../UtilCode/Str.hpp"
#include "../DirectXCode/Dx7Api.hpp"

class CGameSelf;
class CTeam;

class CWarningNotify;

// One switchable preference entry (0x14 bytes; only the switch is known).
struct SPrefOption
{
    bool           m_bOn;                   // +0x00
    BYTE           m_abUnrecovered1[0x13];  // +0x01
};

// Saved preferences.
class CPrefs
{
public:
    SPrefOption    m_asOptions[16];         // +0x000 (ResetHud)
    DWORD          m_adwUnrecovered140[5];  // +0x140
    unsigned short m_usPort;                // +0x154 server port
    WORD           m_wUnk156;
    in_addr        m_cServerAddr;           // +0x158 last server address
    bool           m_bUnk15c;
    bool           m_bSaveLogin;            // +0x15d "remember account" box
    BYTE           m_abUnk15e[2];
    DWORD          m_adwUnrecovered1[2];    // +0x160
    char           m_acMode[60];            // +0x168 last display mode
    char           m_acLastLogin[64];       // +0x1a4 last account used
};

#include "../AoAIncludeCode/Params.hpp"

// Firing state a peer keeps (placeholder layout).
struct SNetFireState
{
    BYTE  m_abUnk00[0xa0];
    DWORD m_dwUnkA0;                        // +0xa0 cleared when the guns stop
    BYTE  m_abUnkA4[0x94];
    DWORD m_dwUnk138;                       // +0x138 cleared when the guns stop
};

class CGameNet
{
public:
    DWORD GetPing();                    // 0x49c880
    DWORD     m_adwUnrecovered0[12];        // +0x00
    CSockAddr m_cServer;                    // +0x30
    DWORD     m_dwUnk598;                   // +0x598
    SNetFireState* m_psFire;                // +0x59c

    void SetTimeout(DWORD dwTime);          // 0x4c24e0
};

// An object the game hands out by id (0x4a7c90). Placeholder.
class CGameObj
{
public:
    void SetName(const char* pcName, bool bArg);    // 0x49eb10
};

// The local player object (packed: the id at +0x87 is unaligned).
#pragma pack(push, 1)
class CGamePlayer
{
public:
    BYTE  m_abUnk00[0x2d];
    BYTE  m_ucLevel;                    // +0x2d account level
    DWORD m_dwUnk2e;                    // +0x2e sent with SwitchToAlias
    DWORD m_dwFlags;                    // +0x32 bit 2 set by CAoAGame::MarkPlayer
    BYTE  m_abUnk36[2];
    DWORD m_dwUnk38;                    // +0x38 group id compared by CAoAGame::MarkPlayer
    DWORD m_dwUnk3c;                    // +0x3c counter (CAoAGame::IncPlayerUnk3c)
    DWORD m_dwUnk40;                    // +0x40 counter (CAoAGame::IncPlayerUnk40)
    BYTE  m_abUnk44[0xa];
    long  m_lScore;                     // +0x4e kill score (gunshot trivia adds to it)
    BYTE  m_abUnk52[0x35];
    DWORD m_dwId;                       // +0x87
    BYTE  m_abUnk8b[0xc];
    BYTE  m_byUnk97;                    // +0x97 sent with station requests
    BYTE  m_abUnk98[0x44];
    char  m_acLogin[64];                // +0xdc
};
#pragma pack(pop)

// A frame: three axes and a position (GfxCode; placeholder name).
class CFrame
{
public:
    void Transform(D3DVECTOR* pvVec);   // 0x53d690 rotate into this frame

    D3DVECTOR m_vRight;                 // +0x00
    float     m_fPad0c;
    D3DVECTOR m_vUp;                    // +0x10
    float     m_fPad1c;
    D3DVECTOR m_vDir;                   // +0x20
    float     m_fPad2c;
    D3DVECTOR m_vPos;                   // +0x30
};

// A vector with helpers (GfxCode; placeholder name).
class CVector : public D3DVECTOR
{
public:
    CVector() {}
    void Set(float fX, float fY, float fZ);  // 0x43e660 (AoA_Gfx.cpp; returns nothing, so not a ctor)
    CVector(const D3DVECTOR& rvVec);    // 0x43faa0
    float Normalize();                  // 0x44dda0
};

// The frame a model carries: a vtable-only first base, then the CFrame.
class CFrameIface
{
public:
    virtual void Unknown0();
};
class CModelFrame : public CFrameIface, public CFrame
{
};

// A 4x4 transform built from angles or a frame (GfxCode; placeholder).
class CMatrix
{
public:
    CMatrix(int iIdentity);             // 0x50af10
    void SetRotation(float fYaw, float fPitch, float fRoll, int iArg);  // 0x41df90
    void SetFrame(CFrame* pcFrame);     // 0x450cc0
    void SetPos(const D3DVECTOR* pvPos);   // 0x450ca0

    BYTE m_ab[0x48];
};

// A ship's 3D model (label +0x2c). Placeholder.
class CShipModel
{
public:
    CFrame* GetFrame() { return &m_cFrame; }
    void SetMatrix(CMatrix* pcMatrix, int iArg);    // 0x4fafd0
    // Draws the label for pcViewer at a scale from the view distance.
    void DrawLabel(CShipModel* pcViewer, int iViewDist, D3DVECTOR* pvCamPos);  // 0x504920

    BYTE        m_abUnrecovered[0x4c];
    CModelFrame m_cFrame;               // +0x4c
};

template <class T, class ID> class CLinkIDNode;     // LinkList.hpp

// Records gunshot hits for the HUD (two instances in CAoAGame). The original's
// log text calls it CPerceivedDamage. Up to 250 (net id, gun) entries.
#define HITLOG_MAX  250
class CHitLog
{
public:
    void Add(DWORD dwNetId, bool bArg);         // 0x495c20

    DWORD m_dwCount;                    // +0x000
    DWORD m_adwNetIds[HITLOG_MAX];      // +0x004
    char  m_acGuns[HITLOG_MAX];         // +0x3ec gun system id per entry
    BYTE  m_abHits[HITLOG_MAX];         // +0x4e6
};

// The object a ship hands out as its label: name and model. Placeholder.
class CGameShipLabel
{
public:
    void Unknown4f9320(int iArg);              // 0x4f9320
    CFrame* GetWorldFrame();                   // 0x4f9660 the model frame in world space (cached)
    D3DVECTOR* GetWorldDir();                  // 0x4f96c0
    D3DVECTOR* GetWorldPos();                  // 0x4f95d0

    BYTE       m_abUnrecovered[0x20];
    CStr       m_cName;                 // +0x20
    CShipModel m_cModel;                // +0x2c (frame position at +0xac)
    BYTE       m_abUnrecovered1[0x44];  // +0xb8
    D3DVECTOR  m_vVelocity;             // +0xfc
    BYTE       m_abUnrecovered2[0x48];  // +0x108
    bool       m_bHittable;             // +0x150 gunshots test it (always for the own ship)
    bool       m_bLinked;               // +0x151 set on the own label's linked labels during a gunshot update
    BYTE       m_abUnrecovered3[0x12];  // +0x152
    float      m_fUnk164;               // +0x164 (the gunshot score treats 500 as a limit)
    float      m_fUnk168;               // +0x168 distance used instead of the frame position
    BYTE       m_abUnrecovered4[0xc8];  // +0x16c
    // First node of a CLinkIDList of labels linked to this one (+0x234).
    CLinkIDNode<CGameShipLabel, unsigned int>* m_pcLinkedFirst;
};

#include "../AoADBaseCode/AoA_ShipSystem.hpp"

// Control bits in SShipState::m_dwControls.
#define SHIP_CTRL_LOCK_X   0x04
#define SHIP_CTRL_LOCK_Y   0x08
#define SHIP_CTRL_LOCK_Z   0x10

// Frame timing (AoA_Scene.cpp); m_dwTime is the current frame's time.
class CFrameStats
{
public:
    void Tick(DWORD dwNow);

    DWORD m_dwTime;                   // +0x00
};
extern CFrameStats g_cFrameStats;     // 0x5e2e18

// A decaying shake (strength, rate, limit, then random offsets). Placeholder.
struct SShake
{
    float m_fStrength;                  // +0x00
    float m_fRate;                      // +0x04
    float m_fLimit;                     // +0x08
    float m_fOffsetX;                   // +0x0c
    float m_fOffsetY;                   // +0x10
};

// Starts and runs shakes (global at 0x5e34e0). Placeholder.
class CShakeMgr
{
public:
    void Start(SShake* psShake, float fStrength, float fRate, float fLimit);   // 0x4902e0
};
extern CShakeMgr* g_pcShakeMgr;         // 0x5e34e0

// The ship's flight state (+0x04). The scene queues its address.
struct SShipState
{
    // sets the velocity (the arguments' types are unknown; docking passes zeros)
    void SetVelocity(int iX, int iY, int iZ);   // 0x4c1020
    float DistanceTo(SShipState* psOther);      // 0x4c1080

    BYTE           m_abUnk000[0x24];    // ship +0x004
    float          m_fSpeed;            // ship +0x028 compared with the docking speed limit
    DWORD          m_dwUnk02c;          // ship +0x02c
    D3DVECTOR      m_vPos;              // ship +0x030 position (CAoAGame::IsNearSelf)
    BYTE           m_abUnk03c[0xa0];    // ship +0x03c
    float          m_fTurnX;            // ship +0x0dc
    float          m_fTurnY;            // ship +0x0e0
    float          m_fTurnZ;            // ship +0x0e4
    BYTE           m_abUnk0e8[0xc];
    DWORD          m_dwControls;        // ship +0x0f4
    BYTE           m_abUnk0f8[0x14];
    short          m_sThrottle;         // ship +0x10c
    WORD           m_wUnk10e;
    unsigned short m_usTurnRateZ;       // ship +0x110
    unsigned short m_usTurnUnkZ;        // ship +0x112 set with Z (CAoAGame::SetSelfTurnRates)
    unsigned short m_usTurnRateY;       // ship +0x114
    unsigned short m_usTurnUnkY;        // ship +0x116
    unsigned short m_usTurnRateX;       // ship +0x118
    unsigned short m_usTurnUnkX;        // ship +0x11a
    BYTE           m_abUnk11c[4];
    SShake         m_sShake;            // ship +0x120 hit shake
    BYTE           m_abUnk134[0x38];
    DWORD          m_dwLastAttacker;    // ship +0x16c net ID of the last ship that hit it
    DWORD          m_dwLastHitTime;     // ship +0x170 frame time of the last hit
};

// A ship in the game's tables (0x348 bytes). Placeholder names.
class CGameShip
{
public:
    CGameShip();
    virtual void Unknown0();
    virtual void Unknown1();
    virtual void Unknown2();
    virtual bool Unknown3();            // slot 3
    // The station disables its message list and chat edit when this is false.
    virtual bool IsChatEnabled();       // slot 4

    void Update(DWORD dwFrameTime);     // 0x49cea0
    void Update2(DWORD dwNow);          // 0x49d910
    void Project(CGameSelf* pcViewer, CDx7Api::SView* pView, int iSelf);  // 0x49e180
    void Fn49eea0(CTeam* pcSelfTeam);   // 0x49eea0 after a team change
    void Fn49f1a0(bool bArg);           // 0x49f1a0
    void TakeDamage(float fDamage, float fScale);   // 0x49e1d0
    void SetAttacker(DWORD dwNetId);    // 0x49ea90
    void SetWindowMode(int iMode);      // 0x49eda0 mode 1-5, anything else 6
    void SetName(const char* pcName, bool bArg);    // 0x49eb10
    void SetShieldPercent(float fPercent);          // 0x49f1c0 (placeholder name)

    SShipState      m_sState;           // +0x004
    DWORD           m_dwNetId;          // +0x174 bit 31 set for the game's own ships
    DWORD           m_dwUnk178;         // +0x178
    CGameShip*      m_pNext;            // +0x17c next in the game's ship list
    BYTE            m_abUnk180[4];      // +0x180
    bool            m_bChaseTarget;     // +0x184 the camera follows m_pTarget
    bool            m_bUnk185;          // +0x185 set by CAoAGame::SetObjectFlag185
    BYTE            m_abUnk186[2];
    CShipSystems*   m_pcSystems;        // +0x188
    DWORD           m_dwUnk18c;         // +0x18c
    CGameShipLabel* m_pLabel;           // +0x190
    BYTE            m_abUnk194[0x18];   // +0x194
    int             m_iWindowSlot;      // +0x1ac 0-5, from m_iWindowMode by SetWindowMode
    int             m_iWindowMode;      // +0x1b0
    BYTE            m_abUnk1b4[4];      // +0x1b4
    bool            m_bUnk1b8;          // +0x1b8 hits on it are logged
    bool            m_bInWarningRange;  // +0x1b9 reported to the warning indicator this frame
    BYTE            m_abUnk1ba[6];      // +0x1ba
    int             m_iUnk1c0;          // +0x1c0 -1 for a dock or resupply center that is open
    BYTE            m_abUnk1c4[0x10];   // +0x1c4
    bool            m_bUnk1d4;          // +0x1d4 set from the vessel class by CAoAGame::ApplyObjectVessel
    BYTE            m_abUnk1d5[3];
    int             m_iUnk1d8;          // +0x1d8 states 8-10 ignore gunshots
    BYTE            m_abUnk1dc[8];      // +0x1dc
    CTeam*          m_pTeam;            // +0x1e4 the team the ship is on
    BYTE            m_abUnk1e8[4];      // +0x1e8
    bool            m_bUnk1ec;          // +0x1ec no hit shake or damage scaling
    bool            m_bUnk1ed;          // +0x1ed always labelled
    bool            m_bUnk1ee;          // +0x1ee
    bool            m_bDead;            // +0x1ef
    BYTE            m_abUnk1f0[8];      // +0x1f0
    bool            m_bUnk1f8;          // +0x1f8 its own shots can hit it
    BYTE            m_abUnk1f9[3];      // +0x1f9
    DWORD           m_dwPing;           // +0x1fc
    DWORD           m_dwFps;            // +0x200
    int             m_iShields;         // +0x204
    BYTE            m_abUnk208[0x10];   // +0x208
    float           m_fUnk218;          // +0x218 negative values reduce damage taken (1% per point)
    BYTE            m_abUnk21c[4];      // +0x21c
    bool            m_bInvulnerable;    // +0x220
    BYTE            m_abUnk221[2];      // +0x221
    bool            m_bUnk223;          // +0x223
    char            m_szName[0x20];     // +0x224 (size unknown; logged by the gunshot code)
    BYTE            m_abUnk244[0x78];   // +0x244
    CGameSelf*      m_pcUnk2bc;         // +0x2bc the self ship it is after (CAoAGame::PlayLockWarning)
    CGameSelf*      m_pcOwner;          // +0x2c0 the self ship that launched it
    BYTE            m_abUnk2c4[4];      // +0x2c4
    DWORD           m_dwUnk2c8;         // +0x2c8
    BYTE            m_abUnk2cc[9];      // +0x2cc
    bool            m_bUnk2d5;          // +0x2d5
    bool            m_bInSafeZone;      // +0x2d6
    bool            m_bInRadiationZone; // +0x2d7
    bool            m_bInHeatZone;      // +0x2d8
    BYTE            m_abUnk2d9[0x2b];   // +0x2d9
    bool            m_bUnk304;          // +0x304 takes part in team attitudes
    BYTE            m_abUnk305[3];
    float           m_fBounty;          // +0x308
    BYTE            m_abUnk30c[1];      // +0x30c
    bool            m_bSelfNear;        // +0x30d another self ship is within range
    bool            m_bUnk30e;          // +0x30e
    bool            m_bPrivMode;        // +0x30f set by CAoAGame::ProcessEnterPrivMode
    BYTE            m_abUnk310[2];      // +0x310
    bool            m_bDocked;          // +0x312 cleared by CAoAGame::UnDockObject
    BYTE            m_abUnk313[0x19];   // +0x313
    bool            m_bNearNotified;    // +0x32c "Near Dock"/"Near Resupply" shown
    BYTE            m_abUnk32d[0x1b];   // +0x32d
};

// A player record as the server sends it: a 4-byte header, then the player.
struct SPlayerInfoMsg
{
    DWORD       m_dwUnk00;
    CGamePlayer m_cPlayer;              // +0x04
};

// The local player's ships (0x398 bytes): a ship plus its network peer and
// player record. The game reaches the first one as GetSelf().
class CGameSelf : public CGameShip
{
public:
    CGameNet* GetPeer() { return m_pNet; }
    // Logs "CPlayer::SetPlayerInfo" and stores a copy as m_pPlayer.
    void SetPlayerInfo(CGamePlayer* pPlayer);   // 0x49fe80
    // Bit 31 of an entry marks the active squad (CPlayer::SetSquadList).
    void SetSquadList(DWORD* padwSquads, int iCount);   // 0x49fd40
    DWORD* GetEligibleSquadList(unsigned int* puEntries);  // 0x49fe50

    CGameNet*    m_pNet;                // +0x348
    DWORD        m_adwUnk34c[4];        // +0x34c
    CGamePlayer* m_pPlayer;             // +0x35c the local player
    CGameShip*   m_pTarget;             // +0x360
    bool         m_bLostServer;         // +0x364 set when the server answers again ("back from the dead")
    BYTE         m_abUnk365[3];         // +0x365
    bool         m_bPlayerInfoSet;      // +0x368 cleared while SetPlayerInfo runs (placeholder)
    BYTE         m_abUnk369[0x2b];      // +0x369
    bool         m_bUnk394;             // +0x394 cleared on docking
    BYTE         m_abUnk395[3];
};

// The terrain object the ship list picks for a position. Placeholder.
class CGameTerrain
{
public:
    BYTE m_abUnk000[0x224];
    char m_szName[0x40];                // +0x224 (size unknown)
};

// The game's ship list (+0xddc50). Placeholder.
#define NETID_SELF   0x80000000
#define NETID_SHIP   0x40000000
#define NETID_LIST   0x20000000
#define NETID_TABLE  0x10000000

class CGameShipList
{
public:
    CGameTerrain* FindTerrain(SShipState* psState);     // 0x49aaa0
    void SetTerrain(void* pTerrain);    // 0x498630
    CGameShip* GetLast();               // 0x49a990
    void Fn49a250();                    // 0x49a250
    void Fn49a690(const BYTE* pbMsg);   // 0x49a690 (a client comm message)

    CGameShip* m_pFirst;                // +0x00
    bool       m_bOffline;              // +0x04 set by CAoAGame::GetObject
};

// A singly linked list of ids (+0xddc80). Placeholder.
struct SGameIdNode
{
    DWORD        m_dwId;                // +0x00
    DWORD        m_dwUnk04;
    SGameIdNode* m_pNext;               // +0x08
};
struct SGameIdList
{
    SGameIdNode* m_pFirst;
};

// The arena the game is in (+0xddc9c). Placeholder.
class CArenaInfo
{
public:
    CGameShip* GetEntry(int i);                 // 0x4a2390
    // whether pcShip can be shown in a target window of mode iWindowMode (0: any)
    bool  IsTargetable(CGameShip* pcShip, int iWindowMode); // 0x4a3430
    void  ResetEntry(int iArg1, int iArg2, int i);  // 0x4a2e70
    bool  HasShip(DWORD dwNetId);               // 0x4a3190
    bool  IsVisible(CGameShip* pcShip);         // 0x4a40c0
    CGameShip* GetFocusShip();                  // 0x4a2510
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
    void SetTarget(CGameShip* pcShip, BYTE ucWindow);    // 0x4a32d0
    void SetWindowShip(BYTE ucWindow, int iMode, DWORD dwNetId);   // 0x4a36a0 (placeholder name)
    DWORD FindTarget(int iMode);                         // 0x4a3850 (placeholder name)
    // give every window a default target, then read the lock tuning values
    void ResetWindows();                                 // 0x4a3340 (placeholder name)

    DWORD m_adwUnk00[2];
    int   m_iSizeX;                     // +0x08
    int   m_iSizeY;                     // +0x0c
    BYTE  m_ucEntries;                  // +0x10
    char  m_cWindow;                    // +0x11 the current target window
    BYTE  m_abUnk12[2];
    DWORD* m_pdwWindowTarget;           // +0x14 net ID shown in each target window
    float* m_pfWindowLock;              // +0x18 lock level of each target window
    BYTE* m_pbWindowFlag;               // +0x1c per-window on/off flag
    DWORD m_dwUnk20;                    // +0x20
    BYTE  m_ucUnk24;                    // +0x24 clamped to 4
    BYTE  m_abUnk25[3];
    DWORD m_adwUnk28[44];               // +0x28 indexed (m_ucUnk24+1)*(slot+1)
    class CTargetWindow** m_ppWindows;  // +0xd8 one per target window
    DWORD m_dwUnkDC;                    // +0xdc
    float m_fLockScale;                 // +0xe0 what a 100% lock is (FULLLOCKONLEVEL)
    float m_fEcmShiftLockDegrade;       // +0xe4 ECMSHIFTLOCKDEGRADEFACTOR
    float m_fMissileLockAccel;          // +0xe8 MISSILELOCKACCELFACTOR
    float m_fLockAccumPerSecond;        // +0xec LOCKACCUMPERSECOND
    float m_fEWBaseLockOnLevel;         // +0xf0 EWBaseLockOnLevel
};

// A target window's view (0x4c8f00's class). Placeholder.
class CTargetWindow
{
public:
    void SetSystems(CShipSystems* pcSystems);   // 0x4c8f00
};

// Owned by CAoAGame, ticked first in CAoAGame::Update. Placeholder names.
class CGameTracker
{
public:
    void Update();                                              // 0x4b6080
    void Notify(CGameSelf* pcSelf, DWORD dwArg, int iArg);      // 0x4b6f50
    void Track(CGameShip* pcShip, CGameSelf* pcSelf, DWORD dwArg);  // 0x4b6de0
    void OnObjectCreated(CGameObj* pcObject);                   // 0x4b5dc0
};

// New turn rates for the own ship (CAoAGame::SetSelfTurnRates). A pair with
// a zero first word is left alone. Placeholder names.
struct STurnRates
{
    unsigned short m_usUnkX;            // +0x00
    unsigned short m_usRateX;           // +0x02
    unsigned short m_usUnkY;            // +0x04
    unsigned short m_usRateY;           // +0x06
    unsigned short m_usUnkZ;            // +0x08
    unsigned short m_usRateZ;           // +0x0a
};

// Request handed to CAoAGame::ObjectToTeam (0x30 bytes, built on the stack).
struct SObjectTeam
{
    DWORD m_dwObjectId;                 // +0x00 the ship's net id
    DWORD m_dwTeamTag;                  // +0x04
    DWORD m_dwUnk08;                    // +0x08 never set by the builders
    char  m_szTeam[0x20];               // +0x0c
    bool  m_bFound;                     // +0x2c cleared by ObjectToTeam
    bool  m_bUnk2d;                     // +0x2d
    BYTE  m_abPad2e[2];
};

// A team name with its tag, as passed to SetObjectTeam.
struct STeamName
{
    char  m_szName[0x20];               // +0x00
    DWORD m_dwTag;                      // +0x20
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
    DWORD      m_dwUnk28;               // +0x28
    DWORD      m_dwUnk2c;               // +0x2c
    CGameSelf* m_pcOwner;               // +0x30
    void*      m_pMembers;              // +0x34
};

// The game's team handler (+0xddb54, "m_pcteamHdlr"). Placeholder.
class CTeamList
{
public:
    CTeam* Find(const char* pcName);    // 0x4c9d20 by name
    CTeam* FindByTag(DWORD dwTag);      // 0x4c9d80
    CTeam* Create(const char* pcName, DWORD dwTag);     // 0x4c9a30
    void   Remove(CGameShip* pcShip);   // 0x4c9b40 takes the ship off its team
    void   Add(CGameShip* pcShip, CTeam* pcTeam);       // 0x4c9bd0
};

// Something at +0xddcd4 that tracks teams for the HUD. Placeholder.
class CTeamView
{
public:
    void Fn4b9030(CTeam* pcTeam, CGameShip* pcShip);   // 0x4b9030
    void Fn4b9140(CGameShip* pcShip);   // 0x4b9140
    bool Fn4b91d0(CTeam* pcTeam);       // 0x4b91d0

    DWORD m_dwUnk00;
    bool  m_bActive;                    // +0x04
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

// A mission (0x98 bytes). Placeholder.
class CMission
{
public:
    CMission(int iArg);                         // 0x4c9da0
    virtual ~CMission();
    BYTE m_abUnrecovered[0x94];
};

// Placeholder: reads missions by name.
class CMissionLoader
{
public:
    bool Load(const char* pcName, CMission* pcMission);   // 0x4c35c0
};

// An entry of the arena list the server sends (0x68 bytes, placeholder layout).
struct SArenaListEntry
{
    BYTE m_abUnk00[0x20];
    char m_szName[0x48];                // +0x20 "_all" stands for every arena
};

// Placeholder: decides whether a ship counts as friendly.
class CGameAllies
{
public:
    int IsAllied(CGameShip* pcShip);            // 0x4e1ad0
    void OnSelfShip(CGameSelf* pcSelf);         // 0x4e1b00 (placeholder name)
    void Update(int iArg);                      // 0x4e1a30 (30 each game tick)
    void OnSecond(struct SAlliesTick* psTick);  // 0x4e21b0 once a second
};

// What CAoAGame::UpdateTimers hands CGameAllies::OnSecond (placeholder layout).
struct SAlliesTick
{
    DWORD m_dwUnk00;                    // +0x00 always 0
    DWORD m_dwTime;                     // +0x04 g_pTimer->m_dwNow
};

// A player moved to another squad (placeholder layout).
struct SPlayerSquadTransfer
{
    DWORD m_dwPlayer;                   // +0x00 the player's m_dwId
    DWORD m_dwLeader;                   // +0x04 the new squad's leader
    DWORD m_dwSquad;                    // +0x08 the new squad (0 = none)
};

// Sets an object's m_bUnk185 (placeholder layout).
struct SObjectFlag
{
    DWORD m_dwObjectId;                 // +0x00
    BYTE  m_bFlag;                      // +0x04
};

// A squad leader change as the server sends it (placeholder layout).
struct SNewSquadLeader
{
    DWORD m_dwSquad;                    // +0x00 compared with the player's m_dwUnk38
    DWORD m_dwOldLeader;                // +0x04
    DWORD m_dwNewLeader;                // +0x08
};

// A view the game forwards ship events to (assert text "pcGenView"). Slots 0-5
// are not recovered; the bool arguments say whether the ship is the own one.
class IGenView
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void OnEvent1(CGameShip* pShip);                // slot 6
    virtual void OnEvent2(CGameShip* pShip, bool bSelf);    // slot 7
    virtual void OnEvent3(CGameShip* pShip);                // slot 8
    virtual void OnEvent5(CGameShip* pShip);                // slot 9
    virtual void OnEvent6(CGameShip* pShip, bool bSelf);    // slot 10
    virtual void OnEvent4(CGameShip* pShip, bool bSelf);    // slot 11
    virtual void OnEvent7(CGameShip* pShip);                // slot 12
    virtual void OnEvent8(CGameShip* pShip, bool bSelf);    // slot 13
    virtual void OnEvent9(CGameShip* pShip, bool bSelf);    // slot 14
    virtual void OnEvent10(CGameShip* pShip, bool bSelf);   // slot 15
    virtual void OnEvent12(CGameShip* pShip, bool bSelf);   // slot 16
    virtual void OnEvent11(CGameShip* pShip, bool bSelf);   // slot 17
    virtual void OnEvent13(CGameShip* pShip, bool bSelf);   // slot 18
    virtual void OnEvent14();                               // slot 19
};

// A game parameter the server sets by name (CAoAGame::SetParam).
struct SGameParam
{
    char  m_acName[0x40];               // +0x00 lower-cased in place
    float m_fValue;                     // +0x40
};

// A self ship's state from the server (CAoAGame::SetSelfShip). Placeholder:
// only the index is known.
struct SSelfShipData
{
    BYTE m_bySelf;                      // +0x00 index into m_acSelf (0: the own ship)
};

// A growable pointer list kept inline in CAoAGame: count, room (10 to start)
// and the buffer, grown by half when full (placeholder name).
template <class T>
struct CGrowList
{
    unsigned int m_uCount;               // +0x00
    unsigned int m_uAlloc;               // +0x04
    T*           m_pList;                // +0x08
};

// A 0xc0-byte record of an SGameGroup (placeholder).
struct SGameGroupEntry
{
    BYTE m_abUnrecovered[0xc0];
};

// A group of ships that CAoAGame::Update4b2460 refreshes every 1.5 seconds
// (placeholder name and layout).
struct SGameGroup
{
    DWORD                       m_dwUnk00;      // +0x00
    CVarArray<CGameShip*>       m_cShips;       // +0x04
    BYTE                        m_abUnrecovered[0x58];  // +0x18
    CVarArray<SGameGroupEntry>  m_cEntries;     // +0x70
};

// Damage the server reports for one system of an object (placeholder names).
struct SSystemDamage
{
    CGameShip*     m_pcObject;           // +0x00
    unsigned short m_usSystemId;         // +0x04
    WORD           m_wPad06;
    float          m_fArg3;              // +0x08 TakeDamage's third argument
    float          m_fDamage;            // +0x0c
};

class CAoAGame : public CSceneObjBase
{
public:
    void SetNewSquadLeader(SNewSquadLeader* psNewSquadLeader);   // 0x4b19a0
    // Sets the first self's m_bSelfNear when another self ship is in range.
    void CheckSelfNear();                       // 0x4afb60
    void SetObjectFlag185(SObjectFlag* psFlag); // 0x4b1ad0 (placeholder name)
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
    void ProcessEnterPrivMode(SEnterPrivMode* psEnter);    // 0x4afd40
    void ProcessExitPrivMode(SExitPrivMode* psExit);       // 0x4afdc0
    // Unknown tags get a shared "-ERR-" team owned by the first self.
    CTeam* GetTeamByTeamTag(DWORD dwTag);       // 0x4b0cc0
    void Fn4b0ad0(CTeam* pcTeam, CGameShip* pcShip);    // 0x4b0ad0
    void SetAllAttitudesByTeam(CTeam* pcTeam);  // 0x4af4c0 the self ship changed team
    CGameSelf* FindSelfByNetId(DWORD dwId)
    {
        if (dwId != 0 && (dwId & NETID_SELF))
            for (DWORD i = 0; i < m_ucGameType; i++)
                if (m_acSelf[i].m_dwNetId == dwId)
                    return &m_acSelf[i];
        return NULL;
    }
    CGameSelf* FindSelf(DWORD dwId)
    {
        for (DWORD i = 0; i < m_ucGameType; i++)
            if (m_acSelf[i].m_dwNetId == dwId)
                return &m_acSelf[i];
        return NULL;
    }
    // A net id's top bits say where the object lives: self ships, the fixed
    // ship array, the ship list, or the table of ids 0x4000 and up.
    CGameShip* FindShipByNetId(DWORD dwId)
    {
        if (dwId != 0)
        {
            if (dwId & NETID_SELF)
            {
                for (DWORD i = 0; i < m_ucGameType; i++)
                    if (m_acSelf[i].m_dwNetId == dwId)
                        return &m_acSelf[i];
            }
            else if (dwId & NETID_SHIP)
            {
                for (DWORD i = 0; i < m_usLimit; i++)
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
                for (DWORD i = 0; i < m_dwTableShips; i++)
                    if (m_ppShipTable[i]->m_dwNetId == dwId)
                        return m_ppShipTable[i];
            }
        }
        return NULL;
    }
    void SetupTfcGame(int bTfc);                // 0x4b0470 only logs
    void UnDockObject(CGameShip* pcObj);        // 0x4b0620
    void DockObject(CGameSelf* pcSelf, CGameShip* pcDock);    // 0x4b0570
    CGameShip* GetTableShip(DWORD i);           // 0x4b09f0
    void SetSelfPlayerInfo(SPlayerInfoMsg* psMsg);  // 0x4b1210
    void IncPlayerUnk3c();                      // 0x4b1230
    void IncPlayerUnk40();                      // 0x4b1240
    void NotifyTracker(DWORD dwArg);            // 0x4aee60
    void TrackObject(DWORD dwId, DWORD dwArg);  // 0x4b2200 (placeholder name)
    void SetObjectDormant(CGameShip* pcObj, int iState);    // 0x4a8630
    // Stores the arenas the server lists (placeholder name).
    void SetArenaList(SArenaListEntry* psEntries, unsigned int uCount);  // 0x4b0660
    // Adds an AI ship (logs "CAOAWorld::AddAI [%s].."). Placeholder parameter names.
    CGameShip* AddAI(const char* pcType, DWORD dwArg2, DWORD dwArg3, DWORD dwArg4, const char* pcArg5);  // 0x4aa2f0
    // Spawns a mentor ship named pcName: asks the server when online, else
    // adds it locally on the bot team (placeholder parameter names).
    void SpawnMentor(const char* pcName, const char* pcType, DWORD dwArg3, DWORD dwArg4, DWORD dwArg5);  // 0x4a99c0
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
    void Update4b2460();                        // 0x4b2460 every 1.5 seconds
    void Update4b2740(SGameGroup* psGroup, SGameGroupEntry* psEntry);  // 0x4b2740
    void Update4b28f0(SGameGroup* psGroup, CGameShip* pcShip);         // 0x4b28f0
    void ToggleInvulnerable();                  // 0x4afbf0
    void SetTarget(CGameSelf* pcSelf, CGameShip* pcTarget, int iArg);  // 0x4b0d40
    void OnEnterSafeZone(CGameSelf* pcSelf);    // 0x4af590
    DWORD Lookup439e30(DWORD dwId);             // 0x439e30
    void Eject(CGameSelf* pcSelf, DWORD dwArg); // 0x4a7820
    // What NotifyViews reports to the game's views (placeholder names).
    enum
    {
        GAMEVIEW_SELF_ADDED     = 2,
        GAMEVIEW_OBJECT_CREATED = 3,
        GAMEVIEW_OBJECT_VESSEL  = 9,
        GAMEVIEW_SELF_REMOVED   = 8,
        GAMEVIEW_SELF_CONTROLS  = 12,
    };
    void SetSelfTurnRates(const STurnRates* psRates);   // 0x4a6510
    void SetSelfThrottle(WORD wUnk10e, short sThrottle);   // 0x4a6380 (placeholder name)
    void PrepareObject(CGameShip* pcShip);      // 0x4a6a60 (placeholder name)
    // A new object (built by 0x49a9b0) is announced to the views and the tracker.
    void OnObjectCreated(CGameObj* pcObject);   // 0x4a90b0
    void RemoveSelf(BYTE ucNetId);              // 0x4a92d0
    void RemoveShip(unsigned short usNetId);    // 0x4a9460
    void RemoveObject(CGameShip* pcShip);       // 0x4a9490 (placeholder name)
    // log text: "ApplyDamageToSystem"
    void ApplyDamageToSystem(SSystemDamage* psDamage, int iCount);   // 0x4a5be0
    // Removes the objects of a 0-terminated net id list of up to 100 (placeholder name).
    void RemoveObjects(const DWORD* pdwIds);    // 0x4a96b0
    CGameShip* GetShipAt(int i);                // 0x439cd0
    void Update4b23d0();                        // 0x4b23d0
    void Update4b3030(DWORD dwFrameTime, CDx7Api::SView* pView);   // 0x4b3030
    void Update4a7b40(int iArg);                // 0x4a7b40
    bool IsInWarningRange(SShipState* psShip, SShipState* psSelf);  // 0x4a48a0 (placeholder name)
    void Update4a5bc0(CGameSelf* pcSelf);       // 0x4a5bc0
    void UpdateTerrain();                       // 0x4aedf0 (AoA_World.cpp)
    void MarkPlayer(DWORD dwGroup, DWORD dwId); // 0x4b1a60 (AoA_World.cpp)
    void FreeResources();                   // 0x4a7c60
    void Update();                          // 0x4aee90 (AoA_World.cpp)
    class CGameListenerList* GetListenerList();     // 0x4b1c00
    void NotifyView(IGenView* pcGenView, int iEvent, CGameShip* pShip);  // 0x4a59c0
    void AddInvite(struct SSquadInvite* psInvite);          // 0x4a5e20
    void AddSolicitation(struct SSquadInvite* psInvite);    // 0x4a6070
    CGameSelf* FindSelfById(DWORD dwId);            // 0x4b2f00 (matches CGamePlayer::m_dwId)
    CGameShip* FindObjectByName(const char* szName);    // 0x4b2f80
    // load iCount missiles of type pcType into the first mount with room
    void SetParam(SGameParam* psParam);             // 0x4aa1d0
    // update a self ship, keeping the own ship's shield share (placeholder names)
    void SetSelfShip(SSelfShipData* psData);        // 0x4a6930
    void ApplyShipUpdate(CGameSelf* pcSelf, SSelfShipData* psData);  // 0x4a9d60
    void LoadObjectMissiles(CGameShip* pcObject, const char* pcType, int iCount);  // 0x4b3d30
    void SetPlayerName(const char* pcName);         // 0x4b21a0
    void SetSquadName(const char* pcName);          // 0x4b21d0
    // Sets up the first self ship for dwId; bOnline says whether a server is in charge.
    CGameObj* GetObject(DWORD dwId, bool bOnline);  // 0x4a7c90
    // log text: "AllocNewPlayer". lIndex < 0 picks a free slot (or the id's low word).
    CGameSelf* AddSelf(long lIndex, DWORD dwId);      // 0x4a81a0 (placeholder name)
    enum { MAX_PLAYERS = 50 };
    // Placeholder names: two blends of the arguments with m_fBlendDefault /
    // m_fBlendScale (a weight of -1 means "use the default").
    float Blend4a9240(float fBase, float fA, float fB, float fUnused, float fWeight);   // 0x4a9240
    float Blend4a9290(float fBase, float fScale, float fUnused, float fWeight);         // 0x4a9290
    // Asks the server to turn mentor mode on or off for the first self.
    void SetMentorMode(bool bOn);                   // 0x4a9980
    // Gives pcObject the vessel szVesselName from the object database szDataBaseName.
    bool ChangeObjectVessel(CGameObj* pcObject, const char* szVesselName, const char* szDataBaseName);  // 0x4aa140
    bool LoadObjectVessel(CGameObj* pcObject, const char* szVesselName, const char* szDataBaseName);    // 0x4aa8c0
    bool ApplyObjectVessel(CGameObj* pcObject);     // 0x4aaaf0
    void SetUnk4a62c0(bool bArg);                   // 0x4a62c0
    void ResetHud();                                // 0x4a62f0 clear the HUD option table, then switch the defaults on
    void SelectGunGroup(int iGroup, bool bArg);     // 0x4b2c10 (-1: the default group)
    void Fn4b3160(CGameSelf* pcSelf);               // 0x4b3160 (middle click)

    // Reached as g_pcWorld->GetSelf()->GetPeer() (assert text in LoginArena).
    CGameSelf* GetSelf() { return &m_acSelf[0]; }
    // Ids 0x4000 and up live in a separate table.
    CGameShip* GetShip(unsigned int uId)
    {
        if (uId & 0x4000)
            return m_ppShipTable[uId & 0xfff];
        return &m_acShips[uId];
    }
    void RegisterWarningNotify(CWarningNotify* pcNotify);     // 0x4a4810
    // Clears the warning-indicator listener if it is pcNotify.
    void UnregisterWarningNotify(CWarningNotify* pcNotify);   // 0x4a4850
    bool DoesObjectHaveTurrets(CGameShip* pcSceneObj);       // 0x4a6a00

    // +0x000 to +0x03f: the scene-object base
    DWORD        m_dwUnk40;                 // +0x000040
    long         m_lSelfShots;              // +0x000044 shots fired by the own ship (gunshot trace)
    long         m_lWatchShots;             // +0x000048 shots fired by m_pcWatchShip
    CGameShip    m_acShips[1025];           // +0x00004c
    CGameSelf    m_acSelf[51];              // +0x0d2394 (count m_ucGameType)
    DWORD        m_dwTableShips;            // +0x0ddadc entries in m_ppShipTable
    DWORD        m_adwUnrecovered1[2];      // +0x0ddae0
    CGameShip**  m_ppShipTable;             // +0x0ddae8 ships with ids 0x4000 and up
    DWORD        m_adwUnrecovered1a[5];     // +0x0ddaec
    bool         m_bUnkddb00;               // +0x0ddb00 refresh the ship list after a team change
    BYTE         m_abUnkddb01[3];
    float        m_fBlendDefault;           // +0x0ddb04 weight used when a caller passes -1
    float        m_fBlendScale;             // +0x0ddb08
    DWORD        m_adwUnrecovered1c[9];     // +0x0ddb0c
    float        m_fMinLaunchDist;          // +0x0ddb30 server param "minlaunchdist"
    int          m_iLaunchCount;            // +0x0ddb34 server param "launchcount"
    float        m_fTurretOcv;              // +0x0ddb38 server param "turretocv" (percent / 100)
    CWarningNotify* m_pcWarningIndicatorNotify;       // +0x0ddb3c ("m_pcWarningIndicatorNotify")
    DWORD        m_dwUnkddb40;              // +0x0ddb40
    DWORD        m_dwSavedThrottle;         // +0x0ddb44 the own ship's throttle when it was taken over
    bool         m_bUnkddb48;               // +0x0ddb48 throttle locked
    BYTE         m_abUnkddb49[3];           // +0x0ddb49
    class CGameAllies* m_pcAllies;          // +0x0ddb4c placeholder name
    class CMissionLoader* m_pcMissions;     // +0x0ddb50 placeholder name
    CTeamList*   m_pTeams;                  // +0x0ddb54
    BYTE         m_abUnkddb58[4];           // +0x0ddb58
    bool         m_bUnkddb5c;               // +0x0ddb5c
    bool         m_bUnkddb5d;               // +0x0ddb5d missions are loaded locally
    bool         m_bTrackTerrain;           // +0x0ddb5e UpdateTerrain runs each frame
    BYTE         m_abUnkddb5f;              // +0x0ddb5f
    CGameTerrain* m_pcTerrain;              // +0x0ddb60 terrain under the player
    CPrefs*      m_pPrefs;                  // +0x0ddb64
    class CGameListenerList* m_pcSquadMgr;  // +0x0ddb68 created by GetListenerList
    BYTE         m_ucGameType;              // +0x0ddb6c (2 = offline test arena; also the m_acSelf count)
    BYTE         m_ucUnkddb6d;              // +0x0ddb6d
    unsigned short m_usLimit;               // +0x0ddb6e (200 offline; the m_acShips count)
    DWORD        m_adwUnrecovered2[53];     // +0x0ddb70
    class CGameTracker* m_pcTracker;        // +0x0ddc44 placeholder name
    class CHitLog* m_pcHitLog;              // +0x0ddc48 hits by the own ship (placeholder)
    class CHitLog* m_pcHitTakenLog;         // +0x0ddc4c hits on the own ship (placeholder)
    CGameShipList* m_pShips;                // +0x0ddc50
    CStr         m_cTerrain;                // +0x0ddc54 terrain to load
    CStr         m_cBackground;             // +0x0ddc60
    DWORD        m_adwUnrecovered2b[5];     // +0x0ddc6c
    SGameIdList* m_pIdList;                 // +0x0ddc80
    DWORD        m_dwUnkddc84;              // +0x0ddc84
    CParams*     m_pParams;                 // +0x0ddc88
    DWORD        m_adwUnrecovered3[4];      // +0x0ddc8c
    CArenaInfo*  m_pcArena;                 // +0x0ddc9c
    DWORD        m_adwUnrecovered3b[6];     // +0x0ddca0
    BYTE         m_ucSelfSerial;            // +0x0ddcb8 bumped for each new self ship (high word of its net id)
    BYTE         m_abUnkddcb9[3];           // +0x0ddcb9
    DWORD        m_dwUnkddcbc;              // +0x0ddcbc
    CGameShip*   m_pcWatchShip;             // +0x0ddcc0 the gunshot code logs its shots (placeholder)
    float        m_fSelfNearRange;          // +0x0ddcc4 (placeholder name)
    DWORD        m_dwUnkddcc8;              // +0x0ddcc8
    bool         m_bMissionRunning;         // +0x0ddccc cleared by LoadMission (placeholder name)
    BYTE         m_abUnkddccd[3];
    DWORD        m_dwUnkddcd0;              // +0x0ddcd0
    class CTeamView* m_pcTeamView;          // +0x0ddcd4 placeholder name
    DWORD        m_adwUnrecovered3c[20];    // +0x0ddcd8
    float        m_fNearRange;              // +0x0ddd28 "Near Dock" distance
    CVarArray<SArenaListEntry> m_cArenaList; // +0x0ddd2c set by SetArenaList
    DWORD        m_adwUnrecovered3e[5];     // +0x0ddd40
    bool         m_bArenaListSet;           // +0x0ddd54
    bool         m_bAllArenas;              // +0x0ddd55 the list holds "_all"
    BYTE         m_abUnkddd56[2];           // +0x0ddd56
    int          m_iArenaMinLevel;          // +0x0ddd58 level limit of the selected arena
    BYTE         m_abUnkddd5c[0x14];        // +0x0ddd5c
    float        m_fShieldShare;            // +0x0ddd70 own shield level / max across SetSelfShip
    DWORD        m_dwUnkddd74;              // +0x0ddd74
    DWORD        m_dwUnkddd78;              // +0x0ddd78
    CGrowList<SGameGroup*> m_cGroups;       // +0x0ddd7c
    DWORD        m_dwUnkddd88;              // +0x0ddd88
    DWORD        m_dwNextUpdate;            // +0x0ddd8c when UpdateTimers next runs Update4b2460
    BYTE         m_ucUnkddd90;              // +0x0ddd90
    char         m_szPlayerName[0x40];      // +0x0ddd91 handle the game was entered with
    char         m_szSquadName[0x40];       // +0x0dddd1
};

extern CAoAGame* g_pGame;                   // 0x5e34f4
// The original's name for g_pGame, seen in an assert string.
#define g_pcWorld g_pGame

// Releases the app's resources before an early exit (logs
// "ENTER [FreeAppResources]").
void FreeAppResources();                    // 0x448770

#endif
