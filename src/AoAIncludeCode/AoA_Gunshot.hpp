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
    CGameShip* m_pcShip;                        // +0x00
    float      m_fScore;                        // +0x04
};

// One shot in flight (placeholder layout).
class CGunshot
{
public:
    DWORD     m_dwAge;                          // +0x00 ms in flight
    DWORD     m_dwLastProcess;                  // +0x04 time of the last hit test
    DWORD     m_dwLifetime;                     // +0x08 ms before it expires
    D3DVECTOR m_vOrigin;                        // +0x0c
    D3DVECTOR m_vPos;                           // +0x18
    D3DVECTOR m_vLastPos;                       // +0x24 position at the last hit test
    BYTE      m_abUnk30[0xc];
    D3DVECTOR m_vDir;                           // +0x3c
    BYTE      m_abUnk48[0x18];
    bool      m_bUnk60;                         // +0x60 score by the target's own distance
    BYTE      m_abUnk61[3];
    DWORD     m_dwOwner;                        // +0x64 net ID of the ship that fired
    BYTE      m_abUnk68[0x14];
    float     m_fTravel;                        // +0x7c distance since the last hit test
    float     m_fSpeed;                         // +0x80 units per second
    bool      m_bProcess;                       // +0x84 hit-test this frame
    BYTE      m_abUnk85[0x1f];
    CVarArray<SGunshotTarget> m_cTargets;       // +0xa4 ships in reach
};

// Receives shot events (one at a time).
class CGunshotNotify;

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
    float TargetScore(CGunshot* pcShot, CGameShip* pcShip);   // 0x491000
    bool InReach(CGunshot* pcShot, CGameShip* pcShip);        // 0x491110
    void Advance(DWORD dwTime);                 // 0x4913f0
    void Update();                              // 0x491b70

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
