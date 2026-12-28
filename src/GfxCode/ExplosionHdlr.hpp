// Explosions of ships, mines and missiles: the object's look falls apart into
// debris (original: D:\dv\aoa\src\GfxCode\ExplosionHdlr.cpp,
// 0x507920-0x50A250).
// The file's name is the original's.
#ifndef EXPLOSIONHDLR_HPP
#define EXPLOSIONHDLR_HPP

#include "DxSmokeEmitter.hpp"
#include "GfxObj.hpp"
#include "LinkList.hpp"

// A piece of debris (an assert has psDebrisElement->pcDxMesh).
struct SDebrisElement {
  SDebrisElement() {
    m_fSpeed = 0.0f;
    m_uEffectId = 0u;
    m_dwUnusedA = 0u;
    m_dwStart = 0u;
    m_dwUnusedB = 0u;
    pcDxMesh = NULL;
    m_iSpedUp = 0;
    m_vEffect.x = 0.0f;
    m_vEffect.y = 0.0f;
    m_vEffect.z = 0.0f;
  }
  ~SDebrisElement();  // 0x5078C0

  float m_fSpeed;            // +0x00 along m_vDir
  unsigned int m_uEffectId;  // +0x04 the trail
  DWORD m_dwUnusedA;
  DWORD m_dwStart;  // +0x0C
  DWORD m_dwUnusedB;
  CVector m_vEffect;        // +0x14 where the trail starts
  int m_iSpedUp;            // +0x20 m_fSpeed has its end value
  CVector m_vSpeed;         // +0x24 the object's own
  CVector m_vDir;           // +0x30 away from the middle
  class CDxMesh* pcDxMesh;  // +0x3C
  CGfxMesh m_cMesh;         // +0x40
};

// An exploding object and its debris.
class CExplosion {
 public:
#if AOA_VERSION >= AOA_2_9_2
  enum EKind { ceFighter = 1, ceMine = 2, ceMissile = 4, ceCapShip = 6 };
#else
  enum EKind { ceFighter = 1, ceMine = 2, ceMissile = 4 };
#endif

  CGfxObj m_cObj;                                       // +0x000 a copy
  CLinkIDList<SDebrisElement, unsigned int> m_cDebris;  // +0x33C
  DWORD m_dwStart;                                      // +0x34C
  DWORD m_dwLifetime;                                   // +0x350
  DWORD m_dwDelay;           // +0x354 before the object breaks
  DWORD m_dwBreakFrom;       // +0x358 after the delay
  DWORD m_dwBreakTime;       // +0x35C how long it may break after that
  unsigned int m_uEffectId;  // +0x360
  DWORD m_dwDebrisSpeed;     // +0x364 along SDebrisElement::m_vDir
  int m_iSpeedUpTime;        // +0x368 ms, when the debris gets faster
  float m_fSpeedUp;          // +0x36C and by how much
  float m_fThickness;
  DWORD m_dwLastTime;  // +0x374 of the last update
  EKind m_eKind;       // +0x378
};

typedef CLinkIDNode<SDebrisElement, unsigned int> CDebrisNode;
typedef CLinkIDNode<CExplosion, unsigned int> CExplosionNode;

class CDxObjMgr;

class CExplosionHdlr {
 public:
  CExplosionHdlr();  // 0x507920
#if AOA_VERSION >= AOA_2_9_2
  void ExplodeCapShip(CGfxObj* pcGfxObj, DWORD dwTime);
#endif
  void ExplodeFighter(CGfxObj* pcObj, DWORD dwTime);  // 0x507950
  void ExplodeMine(CGfxObj* pcObj, DWORD dwTime);     // 0x507B40
  void ExplodeMissile(CGfxObj* pcObj, DWORD dwTime);  // 0x507C50

  // moves the explosions on and removes the old ones; the view is of the last
  // frame
  void Update(CDx7Api::SView* psView);  // 0x507DD0
  // breaks up to iMaxPieces pieces of some triangles each off pcFrom, in as
  // many tries; gives the first new piece
  CDebrisNode* Break(CGfxObj* pcFrom, CExplosion* pcExplosion,
                     const CVector& rvPos, int iMaxPieces);  // 0x508520
#if AOA_VERSION >= AOA_2_9_2
  // the same with the bigger pieces of a capital ship
  CDebrisNode* BreakCapShip(CGfxObj* pcFrom, CExplosion* pcExplosion,
                            const CVector& rvPos, int iMaxPieces);
#endif

  void SetSfxMgr(CGfxSfxMgr* pcSfxMgr) { m_pcSfxMgr = pcSfxMgr; }

  float GetNearest() const { return m_fNearest; }
  float GetFarthest() const { return m_fFarthest; }
  void LowerNearest(float fDist) {
    if (m_fNearest > fDist) m_fNearest = fDist;
  }
  void RaiseFarthest(float fDist) {
    if (m_fFarthest < fDist) m_fFarthest = fDist;
  }
  // widens the range to a sphere fDist in front of the viewer
  void AddRange(float fDist, float fRadius) {
    if (fDist >= -fRadius) {
      float fNear = fDist - fRadius;
      float fFar = fRadius + fDist;
      LowerNearest(fNear);
      RaiseFarthest(fFar);
    }
  }
  // starts an effect that follows an item
  CGfxSfx* StartSfx(const char* szFile, int iItemId) {
    CVector vPos(0.0f, 0.0f, 0.0f);
    return m_pcSfxMgr->Add(szFile, &vPos, iItemId, NULL, NULL);
  }

  float m_fNearest;   // +0x00 of the last update
  float m_fFarthest;  // +0x04
  CLinkIDList<CExplosion, unsigned int> m_cExplosions;  // +0x08
  DWORD m_dwTime;  // +0x18 of the last update
  DWORD m_dwUnused;
  void SetObjMgr(CDxObjMgr* pcObjMgr) { m_pcObjMgr = pcObjMgr; }
  CDxObjMgr* m_pcObjMgr;   // +0x20
  CGfxSfxMgr* m_pcSfxMgr;  // +0x24
};

#if AOA_VERSION < AOA_2_9_2  // the sizes there are not all known yet
typedef char CExplosionSizeCheck
    [sizeof(CExplosion) == 0x37Cu && sizeof(SDebrisElement) == 0x2D8u ? 1 : -1];
#endif

#endif
