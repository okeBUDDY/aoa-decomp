// Picks targets for a ship's turrets (D:\dv\aoa\src\AoAAICode\TargetingAI.cpp).
// The class name is from CTurretAI's log text.
#ifndef TARGETINGAI_HPP
#define TARGETINGAI_HPP

#include "GfxVector.hpp"
#include "LifeLinker.hpp"
#include "RadixSort.hpp"
#include "SceneEntityList.hpp"
#include "UpdateCounter.hpp"

class CGameShip;
class CGfxObj;
class CGfxItemBase;
class CTargetingAI;

// Something that shoots at the targets it is given (0x4E9E80-0x4E9F61, its
// original file name is unknown).
// VTABLE: AOA_2_8_0 0x59E808
class CTargetSeeker {
 public:
  CTargetSeeker();           // 0x4E9E80
  virtual ~CTargetSeeker();  // slot 0, 0x4E9ED0
  virtual bool ChangeTarget(
      CGameShip* pcTarget);  // slot 1, 0x4E9F20 false: it has that one
  virtual CGfxItemBase* GetGfx() = 0;  // slot 2, what it shoots from

  void SetTargeting(CTargetingAI* pcTargeting);  // 0x4E9EF0
  CGameShip* GetTarget() const { return m_pcTarget; }

  bool m_bFree;                 // +0x04 waits for a target
  CGameShip* m_pcTarget;        // +0x08
  DWORD m_dwTargetTime;         // +0x0C when it got one
  DWORD m_dwChangeTime;         // +0x10
  CTargetingAI* m_pcTargeting;  // +0x14
};

// A ship that the targeting knows of.
struct STargetShip {
  STargetShip()
      : m_pcShip(NULL), m_dwTime(0u), m_bHidden(false), m_uSeekers(0u) {}

  CGameShip* m_pcShip;      // +0x00
  int m_iDistSq;            // +0x04
  DWORD m_dwTime;           // +0x08 when to try again, if hidden
  bool m_bHidden;           // +0x0C something is in the way
  unsigned int m_uSeekers;  // +0x10 how many shoot at it
};

// VTABLE: AOA_2_8_0 0x59E798
class CTargetingAI : public CLifeLinker  // 0x174 bytes, 0x59E798
{
 public:
  CTargetingAI();           // 0x4E7210
  virtual ~CTargetingAI();  // slot 3, 0x4E76A0

  void DropSeekers()  // the seekers forget us
  {
    for (unsigned int i = 0u; i < m_cSeekers.GetCount(); i++)
      m_cSeekers[i]->m_pcTargeting = NULL;
  }
  void SetGfxObj(CGfxObj* pcGfx);  // 0x4E7860 links the ship's graphics object
  void SetOffset(const CVector* pvOffset);  // 0x4E7A00 how far a seeker is from
                                            // the ship's middle
  void SetRange(DWORD dwRange);             // 0x4E7A60
  void AddTeam(DWORD dwTeam);               // 0x4E7A70
  void RemoveTeam(DWORD dwTeam);            // 0x4E7BA0
  void AddSeeker(CTargetSeeker* pcSeeker);  // 0x4E7C90
  void RemoveSeeker(CTargetSeeker* pcSeeker);  // 0x4E7DB0
  void Update(DWORD dwNow);                    // 0x4E7EA0
  void UpdateTarget(CGameShip* pcShip);        // 0x4E82F0
  void UpdateObstacle(CGameShip* pcShip);      // 0x4E8790
  void AssignTargets();                        // 0x4E89E0 the nearest first
  CTargetSeeker* FindSeeker(
      CGfxItemBase* pcTarget);  // 0x4E8A70 the nearest free one that can hit it
  // whether pcShip can be hit from pcFrom; with bLeave a seeker gives it up if
  // not
  bool CanHit(CGfxItemBase* pcFrom, CGameShip* pcShip,
              bool bLeave);  // 0x4E8D90
  void ChangeTarget(CGameShip* pcNew,
                    CGameShip* pcOld);  // 0x4E8F90 counts the seekers
  // whether something is in a shot's way
  bool IsBlocked(CGfxItemBase* pcTarget, const CVector& rvStart,
                 const CVector& rvDir, float fDist,
                 CGfxItemBase* pcSelf);  // 0x4E9020

  CGfxItemBase* GetGfx() {
    return (CGfxItemBase*)GetLinkByData(ceLinkSystemItem);
  }
  void RemoveTargetAt(unsigned int uIndex) {
    m_cTargets.Remove(uIndex, uIndex);
    m_cByDist.Remove(uIndex, uIndex);
  }
  void RemoveTarget(CGameShip* pcShip) {
    for (unsigned int i = 0u; i < m_cTargets.GetCount(); i++) {
      if (m_cTargets[i].m_pcShip == pcShip) {
        RemoveTargetAt(i);
        return;
      }
    }
  }
  STargetShip* FindTarget(CGameShip* pcShip) {
    for (unsigned int i = 0u; i < m_cTargets.GetCount(); i++)
      if (m_cTargets[i].m_pcShip == pcShip) return &m_cTargets[i];
    return NULL;
  }

  void SetNow(DWORD dwNow) { m_dwNow = dwNow; }
  void AddRule(DWORD dwRule) {
    for (unsigned int i = 0u; i < m_cRules.GetCount(); i++)
      if (m_cRules[i] == dwRule) return;
    m_cRules.Add(dwRule);
  }
  void SetPos(const CVector& rvPos) { m_vPos = rvPos; }

#if AOA_VERSION < AOA_2_9_2
  CSceneEntityList m_cObstacleList;  // +0x020
  CSceneEntityList m_cTargetList;    // +0x060
#endif
  CVarArray<STargetShip> m_cObstacles;   // +0x0A0 big things near the ship
  CVarArray<STargetShip> m_cTargets;     // +0x0B4
  CVarArray<CTargetSeeker*> m_cSeekers;  // +0x0C8
  CRadixSort m_cByDist;                  // +0x0DC m_cTargets' distances
  CVarArray<DWORD> m_cRules;             // +0x110
  CVarArray<DWORD> m_cTeams;             // +0x124 friends
  // +0x138 aims at player ships too; only 2.7.1 reads it (0x557610)
  bool m_bPlayers;
  bool m_bTurrets;      // +0x139 aims at turrets too
  bool m_bMissiles;     // +0x13A aims at missiles too
  bool m_bScripted;     // +0x13B aims at ships with a script too
  DWORD m_dwMinRadius;  // +0x13C
  DWORD m_dwRange;      // +0x140
  DWORD m_dwNow;        // +0x144 of the last Update
  // +0x148 m_dwRange and what the ship flies in three seconds
  DWORD m_dwMaxGap;
  DWORD m_dwUnusedA;           // +0x14C
  unsigned int m_uMaxSeekers;  // +0x150 on one target
#if AOA_VERSION >= AOA_2_9_2
  CUpdateUser m_cUpdate;
  CSceneEntityList m_cTargetList;
  CSceneEntityList m_cObstacleList;
  DWORD m_dwUnusedB;
#else
  DWORD m_dwUnusedB;      // +0x154
  CUpdateUser m_cUpdate;  // +0x158
#endif
  CVector m_vPos;  // +0x164 the ship's
  int m_iRadius;   // +0x170

  static CUpdateCounter s_cCounter;  // 0x5E42A0
};

typedef char CheckTargetingAI[sizeof(CTargetingAI) == 0x174u ? 1 : -1];

#endif
