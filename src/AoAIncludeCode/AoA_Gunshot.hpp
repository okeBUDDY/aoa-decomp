// Shots in flight (AoAIncludeCode\AoA_Gunshot.cpp). The manager is a scene
// link (registers with an owner) that keeps a list of live shots. Class names
// are placeholders.
#ifndef AOA_GUNSHOT_HPP
#define AOA_GUNSHOT_HPP

#include "../UtilCode/AoAAssert.hpp"
#include "../UtilCode/LinkList.hpp"
#include "../UtilCode/VarArray.hpp"
#include "../AoAClientCode/SceneLink.h"

class CGameShip;

// A ship a shot may hit, with its score for the shot.
struct SGunshotTarget
{
    SGunshotTarget() { m_pcShip = NULL; m_fScore = 0; }

    CGameShip* m_pcShip;                        // +0x00
    float      m_fScore;                        // +0x04
};

// One shot in flight (placeholder layout; 0xb8 bytes).
class CGunshot
{
public:
    CGunshot() : m_cUnk90(true)
    {
        m_pcShooter = NULL;
        m_iUnk88 = 0;
        m_dwAge = 0;
        m_dwLastProcess = 0;
        m_cTargets.SetGrowBy(100);
        m_cTargets.SetSimpleCopy(true);
    }

    DWORD     m_dwAge;                          // +0x00 ms in flight
    DWORD     m_dwLastProcess;                  // +0x04 time of the last hit test
    DWORD     m_dwLifetime;                     // +0x08 ms before it expires
    D3DVECTOR m_vOrigin;                        // +0x0c
    D3DVECTOR m_vPos;                           // +0x18
    D3DVECTOR m_vLastPos;                       // +0x24 position at the last hit test
    D3DVECTOR m_vAim;                           // +0x30 the gun's direction when fired
    D3DVECTOR m_vDir;                           // +0x3c
    D3DVECTOR m_vRight;                         // +0x48
    D3DVECTOR m_vUp;                            // +0x54
    bool      m_bUnk60;                         // +0x60 fired by the own ship; score by the target's own distance
    BYTE      m_abUnk61[3];
    DWORD     m_dwOwner;                        // +0x64 net ID of the ship that fired
    DWORD     m_dwSystemId;                     // +0x68 the gun, passed to the hit logs
    DWORD     m_dwUnk6c;                        // +0x6c from the gun (CGunSystem::Fn4dbc10)
    DWORD     m_dwMuzzleSpeed;                  // +0x70 the gun's speed
    unsigned short m_usDamage;                  // +0x74 0 once the shot is spent
    BYTE      m_abUnk76[2];
    float     m_fDamageScale;                   // +0x78
    float     m_fTravel;                        // +0x7c distance since the last hit test
    float     m_fSpeed;                         // +0x80 units per second
    bool      m_bProcess;                       // +0x84 hit-test this frame
    BYTE      m_abUnk85[3];
    int       m_iUnk88;                         // +0x88 from the gun
    CGameShip* m_pcShooter;                     // +0x8c
    CVarArray<DWORD> m_cUnk90;                  // +0x90 (element type unknown)
    CVarArray<SGunshotTarget> m_cTargets;       // +0xa4 ships in reach
};

// The gfx items a ship system is linked to, by id (GfxCode; placeholder).
class CGfxItemRefs
{
public:
    class CGameShipLabel* Find(DWORD dwId);     // 0x540770
};

// A gun (one of a ship's systems; placeholder layout).
class CGunSystem
{
public:
    DWORD Fn4dbc10();                           // 0x4dbc10 a value by gun type
    float GetDamageScale() { return m_fDamageScale; }

    BYTE           m_abUnk00[0x40];
    CGfxItemRefs   m_cGfx;                      // +0x40
    BYTE           m_abUnk44[0x1c];
    const char*    m_pcName;                    // +0x60
    BYTE           m_abUnk64[0x40];
    DWORD          m_dwId;                      // +0xa4
    BYTE           m_abUnkA8[0x72];
    unsigned short m_usDamage;                  // +0x11a
    float          m_fDamageScale;              // +0x11c
    unsigned short m_usSpeed;                   // +0x120
    unsigned short m_usLifetime;                // +0x122
    BYTE           m_abUnk124[0x38];
    int            m_iUnk15c;                   // +0x15c
    int            m_iType;                     // +0x160 0x11 fires a beam instead
};

// Fires beam guns (Collisions.cpp area, global at 0x5e3da4; placeholder).
class CBeamHdlr
{
public:
    void Fire(CGunSystem* pcGun, class CGfxItemBase* pcItem);  // 0x4b8f10
    // a system's level reached 0 (placeholder name)
    void OnSystemDestroyed(class CShipSystem* pcSystem, class CGfxItemBase* pcItem);  // 0x4b8e80
    // a missile hit a system; does nothing (0x402060, folded; placeholder name)
    void OnMissileHit(class CShipSystem* pcWarhead, class CGfxItemBase* pcMissile, class CGfxItemBase* pcTarget, class CGfxItemBase* pcItem);
};
extern CBeamHdlr g_cBeams;                      // 0x5e3da4

// A hit query (ctor 0x4f8c90, GfxCode; placeholder name and fields).
struct SHitTest
{
    SHitTest();                                 // 0x4f8c90

    bool  m_bActive;                            // +0x00
    bool  m_bLabelled;                          // +0x01 the target is always labelled
    bool  m_bUnk02;                             // +0x02
    float m_fMaxRadius;                         // +0x04 smaller targets stop the shot
    float m_fScore;                             // +0x08
    DWORD m_dwFlags;                            // +0x0c
    bool  m_bUnk10;                             // +0x10
    CVarArray<DWORD> m_cUnk14;                  // +0x14 (element types unknown)
    CVarArray<DWORD> m_cUnk28;                  // +0x28
};

// Receives shot events (one at a time).
// What the gunshot manager reports to (one listener; layout unrecovered).
class CGunshotNotify
{
public:
    virtual void Unknown0();
};

class CGunshotMgr : public CSceneLink
{
public:
    CGunshotMgr();                              // 0x490a40
    virtual ~CGunshotMgr();                     // 0x490aa0

    void LoadParams();                          // 0x490bb0
    void SetNotify(CGunshotNotify* pcNotify);   // 0x490c90
    void ClearNotify(CGunshotNotify* pcNotify); // 0x490d00
    void SetProjPlane(float fProjPlane);        // 0x490fe0
    void ApplyProjPlane(float fProjPlane)
    {
        m_fProjPlane = fProjPlane;
        m_fProjScale = 3500.0f / fProjPlane;
    }
    // ship events (vtable slots 12, 13 and 15)
    void OnShipRemoved(CGameShip* pcShip);      // 0x490d60
    void OnShipKilled(CGameShip* pcShip, DWORD dwArg);   // 0x490ea0
    void OnShipAdded(CGameShip* pcShip, DWORD dwArg);   // 0x490d50
    void AddTarget(CGameShip* pcShip);          // 0x491340
    // A new shot from pcGun on pcShooter, with every ship in reach as a target.
    void Add(CGameShip* pcShooter, CGunSystem* pcGun);     // 0x491520
    float TargetScore(CGunshot* pcShot, CGameShip* pcShip);   // 0x491000
    bool InReach(CGunshot* pcShot, CGameShip* pcShip);        // 0x491110
    void Advance(DWORD dwTime);                 // 0x4913f0
    void Update();                              // 0x491b70
    bool HitTest(CGunshot* pcShot, CGameShip* pcShip, class CGameShipLabel* pcLabel, SHitTest* psHit);   // 0x491fb0
    // Shakes a ship that was hit, unless it is far off or exempt.
    void ShakeShip(CGameShip* pcShip);          // 0x492470
    // Applies a hit by pcShooter on pcTarget.
    void DoHit(CGameShip* pcShooter, CGameShip* pcTarget, float fDamage, float fScale);   // 0x4924c0
    // Adds to the local player's score for a hit on a worthwhile target.
    void DoFromSelfTrivia(class CGameSelf* pcSelf, CGameShip* pcTarget, float fDamage, float fArg);  // 0x4925c0

    CLinkIDList<CGunshot> m_cShots;             // +0x10
    CGunshotNotify* m_pcNotify;                 // +0x20
    float m_fProjPlane;                         // +0x24 DEFAULTGUNSHOTPROJPLANE
    float m_fProjScale;                         // +0x28 3500 / m_fProjPlane
    long  m_lMinDeltaTime;                      // +0x2c SHOTPROCESSMINDELTATIME
    float m_fMinTargetBounty;                   // +0x30 MINTARGETBOUNTYBEFORESCOREACCUM
    float m_fScoreAccumFactor;                  // +0x34 SCOREACCUMFACTOR
    float m_fMinRadius;                         // +0x38 MINRADIUSBEFORESCOREACCUM
};

extern CGunshotMgr* g_pcGunshots;               // 0x5e34fc

#endif
