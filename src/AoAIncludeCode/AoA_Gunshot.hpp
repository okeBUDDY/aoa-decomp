// Shots in flight (AoAIncludeCode\AoA_Gunshot.cpp). CGunshot keeps the
// list of live shots and hears from the game when a ship comes or goes.
#ifndef AOA_GUNSHOT_HPP
#define AOA_GUNSHOT_HPP

#include "AoAAssert.hpp"
#include "GameView.hpp"
#include "GfxItemBase.hpp"
#include "LinkList.hpp"
#include "VarArray.hpp"

#define TARGETS_GROW_BY 100u
#define PROJ_SCALE_PLANE 3500.0f  // the plane at which the scale is 1

class CGameShip;

// A ship a shot may hit, and the radius of the shot towards it.
struct SGunshotTarget {
  SGunshotTarget() {
    m_pcShip = NULL;
    m_fHitRadius = 0;
  }

  CGameShip* m_pcShip;  // +0x00
  float m_fHitRadius;   // +0x04
};

// One shot in flight, 0xB8 bytes.
class CGunshotItem {
 public:
  void SetPos(const D3DVECTOR& rvPos) {
    m_vPos = rvPos;
    m_vLastPos = rvPos;
  }
  void SetTravel(float fTravel) { m_fTravel = fTravel; }
  void SetSpeed(float fSpeed) { m_fSpeed = fSpeed; }

  CGunshotItem() : m_cSkipIds(true) {
    m_pcShooter = NULL;
    m_iGrade = 0;
    m_dwAge = 0u;
    m_dwLastProcess = 0u;
    m_cTargets.SetGrowBy(TARGETS_GROW_BY);
    m_cTargets.SetSimpleCopy(true);
  }

  DWORD m_dwAge;          // +0x00 ms in flight
  DWORD m_dwLastProcess;  // +0x04 time of the last hit test
  DWORD m_dwLifetime;     // +0x08 ms before it expires
  D3DVECTOR m_vOrigin;    // +0x0C
  D3DVECTOR m_vPos;       // +0x18
  D3DVECTOR m_vLastPos;   // +0x24 position at the last hit test
  D3DVECTOR m_vAim;       // +0x30 the gun's direction when fired
  D3DVECTOR m_vDir;       // +0x3C
  D3DVECTOR m_vRight;     // +0x48
  D3DVECTOR m_vUp;        // +0x54
  bool m_bOwnShot;     // +0x60 fired by the own ship; score by the target's own
                       // distance
  DWORD m_dwOwner;     // +0x64 net ID of the ship that fired
  DWORD m_dwSystemId;  // +0x68 the gun, passed to the hit logs
  DWORD m_dwCaliber;   // +0x6C from the gun (CGunSystemData::GetCaliber)
  DWORD m_dwMuzzleSpeed;        // +0x70 the gun's speed
  unsigned short m_usCracking;  // +0x74 0 once the shot is spent
  float m_fDeharm;              // +0x78
  float m_fTravel;              // +0x7C distance since the last hit test
  float m_fSpeed;               // +0x80 units per second
  bool m_bProcess;              // +0x84 hit-test this frame
  int m_iGrade;                 // +0x88 from the gun
  CGameShip* m_pcShooter;       // +0x8C
  CVarArray<DWORD> m_cSkipIds;  // +0x90 the items it went through
  CVarArray<SGunshotTarget> m_cTargets;  // +0xA4 ships in reach
};

class CGunSystemData;

// Fires beam guns (Collisions.cpp area, global at 0x5E3DA4).
class CBeamHdlr {
 public:
  CBeamHdlr() {}
  void Fire(CGunSystemData* pcGun, class CGfxItemBase* pcItem);  // 0x4B8F10
  // a system's level reached 0
  void OnSystemDestroyed(class CShipSystem* pcSystem,
                         class CGfxItemBase* pcItem);  // 0x4B8E80
  // a missile hit a system; does nothing (0x402060, folded)
  void OnMissileHit(class CShipSystem* pcWarhead, class CGfxItemBase* pcMissile,
                    class CGfxItemBase* pcTarget, class CGfxItemBase* pcItem);
};
extern CBeamHdlr g_cBeams;  // 0x5E3DA4

// What CGunshot reports hits to; it has one listener.
class CGfxItemBase;
// VTABLE: AOA_2_8_0 0x59F544
class CGunshotNotify {
 public:
  // a shot hit pcItem
  virtual void OnHit(DWORD dwTime, CGfxItemBase* pcItem, CGunshotItem* pcShot,
                     struct SGfxHit* psHit) {}
};

// All shots in flight (the name is from log texts).
// VTABLE: AOA_2_8_0 0x59D208
class CGunshot : public CGameView {
 public:
  CGunshot();           // 0x490A40
  virtual ~CGunshot();  // 0x490AA0

  void LoadParams();                           // 0x490BB0
  void SetNotify(CGunshotNotify* pcNotify);    // 0x490C90
  void ClearNotify(CGunshotNotify* pcNotify);  // 0x490D00
  void SetProjPlane(float fProjPlane);         // 0x490FE0
  void ApplyProjPlane(float fProjPlane) {
    m_fProjPlane = fProjPlane;
    m_fProjScale = PROJ_SCALE_PLANE / m_fProjPlane;
  }
  virtual void OnObjectRemoved(CGameShip* pcShip);  // 0x490D60 the ship is gone
  virtual void OnSelfRemoved(CGameShip* pcShip,
                             bool bSelf);  // 0x490EA0 the ship was destroyed
  virtual void OnObjectGfxChanged(CGameShip* pcShip,
                                  bool bSelf);  // 0x490D50 a new ship
  void AddTarget(CGameShip* pcShip);            // 0x491340
  // A new shot from pcGun on pcShooter, with every ship in reach as a target.
  void Add(CGameShip* pcShooter, CGunSystemData* pcGun);        // 0x491520
  float GetHitRadius(CGunshotItem* pcShot, CGameShip* pcShip);  // 0x491000
  void AddTarget(CGunshotItem*& pcShot, CGameShip* pcShip);
  bool InReach(CGunshotItem* pcShot, CGameShip* pcShip);  // 0x491110
  void Advance(DWORD dwTime);                             // 0x4913F0
  void Update();                                          // 0x491B70
  bool HitTest(CGunshotItem* pcShot, CGameShip* pcShip,
               class CGfxItemBase* pcItem, CGfxHitTest* pcHit);  // 0x491FB0
  void Notify(class CGfxItemBase* pcItem, CGunshotItem* pcShot,
              SGfxHit* psHit);  // inline in AoA_Gunshot.cpp
  // Shakes a ship that was hit, unless it is far off or exempt.
  void ShakeShip(CGameShip* pcShip);  // 0x492470
  // Applies a hit by pcShooter on pcTarget.
  void DoHit(CGameShip* pcShooter, CGameShip* pcTarget, float fCracking,
             float fDeharm);  // 0x4924C0
  // Adds to the local player's score for a hit on a worthwhile target.
  void DoFromSelfTrivia(class CPlayer* pcSelf, CGameShip* pcTarget,
                        float fCracking, float fDeharm);  // 0x4925C0

  CLinkIDList<CGunshotItem> m_cShots;  // +0x10
  CGunshotNotify* m_pcNotify;          // +0x20
  float m_fProjPlane;                  // +0x24 DEFAULTGUNSHOTPROJPLANE
  float m_fProjScale;                  // +0x28 3500 / m_fProjPlane
  long m_lMinDeltaTime;                // +0x2C SHOTPROCESSMINDELTATIME
  float m_fMinTargetBounty;            // +0x30 MINTARGETBOUNTYBEFORESCOREACCUM
  float m_fScoreAccumFactor;           // +0x34 SCOREACCUMFACTOR
  float m_fMinRadius;                  // +0x38 MINRADIUSBEFORESCOREACCUM
};

extern CGunshot* g_pcGunShotsMgr;  // 0x5E34FC

#endif
