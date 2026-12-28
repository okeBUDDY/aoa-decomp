// The collisions between the game's ships (Collisions.cpp).
#ifndef COLLISIONS_HPP
#define COLLISIONS_HPP

#include "AoAGame.h"
#include "GfxVector.hpp"
#include "PtrDList.hpp"

// An object that takes part in collisions.
struct SCollisionObj {
  SCollisionObj(CGameShip* pcObj) {
    m_pcObj = pcObj;
    m_vLastPos.Set(0.0f, 0.0f, 0.0f);
    m_dwLastTime = 0u;
  }

  CGameShip* m_pcObj;  // +0x00
  CVector m_vLastPos;  // +0x04 where a missile was at m_dwLastTime
  DWORD m_dwLastTime;  // +0x10
};

// The collisions between the game's ships (Collisions.cpp; the class name is
// from its log texts). Ticked first in CAOAWorld::Update.
class CCollisions {
 public:
  CCollisions();   // 0x4B5B60
  ~CCollisions();  // 0x4B5B80
  void Reset() {
    m_cObjects.RemoveAll();
    m_cMissiles.RemoveAll();
  }
  void ProcessCollisions();  // 0x4B6080
#if AOA_VERSION >= AOA_2_9_2
  void CollideObjects();  // the players against the solid objects
  void CollideWithArenaWarp(CGameShip* pcObj, CGameShip* pcWarp);
  void CollideWithStopWarp(CGameShip* pcObj, CGameShip* pcWarp);
#endif
  void UpdateMissiles();  // 0x4B6610
  // the shake, spin and sound of a collision, fHit is 0 to 1
  void ShakeShip(CGameShip* pcObj, CGameShip* pcOther, float fHit);  // 0x4B6F50
  // another client says that pcShip ran into pcSelf, which goes on with a part
  // of pvVelocity
  void DeflectShip(CGameShip* pcShip, CGameShip* pcSelf,
                   const CVector* pvVelocity);  // 0x4B6DE0
  void DoCollisionReflections(CGameShip* pcObjS, CGameShip* pcObjT,
                              struct SGfxTouch* psTouch);  // 0x4B7280
  // off a station's shield
  void DoShieldReflection(CGameShip* pcObjS, CGameShip* pcObjT,
                          const CVector* pvNormal);                  // 0x4B79A0
  void OnObjectCreated(CGameShip* pcObject);                         // 0x4B5DC0
  void OnObjectGone(CGameShip* pcShip);                              // 0x4B6030
  void CollideWithPowerup(CGameShip* pcObj, CGameShip* pcPowerup);   // 0x4B7F30
  void CollideWithWarp(CGameShip* pcObj, CGameShip* pcWarp);         // 0x4B8230
  void CollideWithFlag(CGameShip* pcObj, CGameShip* pcFlag);         // 0x4B8310
  void CollideWithCaptureFlag(CGameShip* pcObj, CGameShip* pcFlag);  // 0x4B8B90

  static CPtrDNode<SCollisionObj>* Find(CPtrDataList<SCollisionObj>& rcList,
                                        CGameShip* pcObj) {
    for (CPtrDNode<SCollisionObj>* pcNode = rcList.GetFirstNode(); pcNode;
         pcNode = pcNode->GetNext())
      if (pcNode->GetItem()->m_pcObj == pcObj) return pcNode;
    return NULL;
  }

  CPtrDataList<SCollisionObj> m_cObjects;   // +0x00
  CPtrDataList<SCollisionObj> m_cMissiles;  // +0x10
#if AOA_VERSION >= AOA_2_9_2
  bool m_bWarpMenu;  // +0x20 the menu of a warp gate is asked for
#endif
  long m_lFlagTime;  // +0x20 server param FLAGDISABLEDFOR
};

#endif
