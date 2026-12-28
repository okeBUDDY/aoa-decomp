// The offline prototype mission of 2.8.2: the player and a wing meet a second
// one and attack a carrier group (0x469090-0x46AE10 of 2.8.2). 2.8.0 has only
// one text of it left.
#ifndef HYBATTLE_HPP
#define HYBATTLE_HPP

#include "AoAGame.h"
#if AOA_VERSION >= AOA_2_9_2
#include "Formation.hpp"
#endif
#include "GameView.hpp"
#include "GfxVector.hpp"
#include "IndexList.hpp"
#include "LinkList.hpp"
#include "Str.hpp"
#include "VarArray.hpp"

// VTABLE: AOA_2_8_2 0x5968F8
// VTABLE: AOA_2_9_2 0x5906EC
class CHyBattle : public CGameView {
 public:
#if AOA_VERSION < AOA_2_9_2
  // Where the ships of a group fly, off their leader. Place 0 is the leader's.
  class CFormation {
   public:
    enum ELayout {
      ceLayoutWedge = 0,
      ceLayoutWideWedge = 1,
      ceLayoutFours = 2
    };
    struct SPlace {
      CVector m_vOffset;  // +0x00
      bool m_bFree;       // +0x0C
    };

    CFormation();
    void SetOffset(CVector* pvOut, unsigned int uIndex);  // 0x469240
    // moves all places
    void SetLayout(int iLayout) {
      m_iLayout = iLayout;
      switch (iLayout) {
        case ceLayoutWedge:
          m_vSpacing.Set(250.0f, 0.0f, 300.0f);
          break;
        default:
          m_vSpacing.Set(800.0f, 500.0f, 800.0f);
          break;
      }
      unsigned int uIndex = 1u;
      for (SPlace* psPlace = m_cPlaces.GetFirst(); psPlace;
           psPlace = m_cPlaces.GetNext())
        SetOffset(&psPlace->m_vOffset, uIndex++);
    }
    // the number of a place that nobody has
    unsigned int AddShip() {
      SPlace* psPlace;
      for (psPlace = m_cPlaces.GetFirst(); psPlace;
           psPlace = m_cPlaces.GetNext())
        if (psPlace->m_bFree) return m_cPlaces.m_uCurrent;
      unsigned int uIndex;
      psPlace = m_cPlaces.AddNew(&uIndex);
      psPlace->m_bFree = false;
      SetOffset(&psPlace->m_vOffset, uIndex);
      return uIndex;
    }

    const CVector& GetOffset(unsigned int uPlace) {
      if (m_cPlaces.IsUsed(uPlace)) return m_cPlaces[uPlace]->m_vOffset;
      return s_vNoOffset;
    }

    static const CVector s_vNoOffset;

    int m_iLayout;                 // +0x00 ELayout
    CVector m_vSpacing;            // +0x04
    CIndexList<SPlace> m_cPlaces;  // +0x10
  };
#endif

  struct SGroup;
  struct SMember {
    SMember() {
      m_iMissiles = 0;
      m_uPlace = 0u;
      m_pcShip = NULL;
      m_psGroup = NULL;
    }
    int m_iMissiles;        // +0x00 that it may still launch
    unsigned int m_uPlace;  // +0x04 in the formation
    CGameShip* m_pcShip;    // +0x08
    SGroup* m_psGroup;      // +0x0C
  };

  // Ships that fly together; the first one leads
  struct SGroup : public CFormation {
    SGroup() : m_cMembers(true) {
      m_dwMissileTime = 0u;
      m_iDisposition = 1;
      m_dwUnusedA = 0u;
      m_bOnWay = true;
      m_dwUnusedB = 0u;
      m_vGoal.Set(0.0f, 0.0f, 0.0f);
    }

    CStr& GetName() { return m_cName; }
    bool IsNamed(const char* pcName) {
      return GetName().Compare(pcName, false);
    }
    CGameShip* GetLeader() { return m_cMembers[0].m_pcShip; }
    DWORD GetLeaderId() { return GetLeader()->GetNetId(); }
    unsigned int GetShipCount() { return m_cMembers.GetCount(); }
    SMember& GetMember(unsigned int i) { return m_cMembers[i]; }

    DWORD m_dwMissileTime;          // +0x40 of its last missiles
    int m_iDisposition;             // +0x44 EDisposition
    DWORD m_dwUnusedA;              // +0x48
    CVarArray<SMember> m_cMembers;  // +0x4C
    CStr m_cName;                   // +0x60 also its team's
    bool m_bOnWay;                  // +0x6C false once it attacks
    DWORD m_dwUnusedB;              // +0x70
    CVector m_vGoal;                // +0x74 of the leader, off its target
  };

  CHyBattle();                                                // 0x469340
  virtual ~CHyBattle();                                       // 0x469400
  virtual void OnObjectRemoved(CGameShip* pcShip);            // empty
  virtual void OnSelfRemoved(CGameShip* pcShip, bool bSelf);  // 0x46A540

  // uCount new ships for psGroup; the leader starts at pvPos
  void AddShips(SGroup* psGroup, const char* pcName, const CVector* pvPos,
                const CVector* pvDir, int iFormation, unsigned int uCount,
                const char* pcVessel);  // 0x469510
  void Load(const char* pcMission);     // 0x469880
  void Update(DWORD dwNow);             // 0x469EE0
  void Attack(const char* pcGroup);     // 0x46A3E0
  // since the mission began
  DWORD GetTime(DWORD dwNow) { return dwNow - m_dwStartTime; }

  // the group of that name, or NULL
  SGroup* FindGroup(const char* pcName) {
    for (CLinkIDNode<SGroup, unsigned int>* pcNode = m_cGroups.GetFirstNode();
         pcNode; pcNode = pcNode->GetNext()) {
      if (pcNode->GetItem()->IsNamed(pcName)) return pcNode->GetItem();
    }
    return NULL;
  }

  static int s_iIntroduced;  // whether the mission's first text has been shown

  DWORD m_dwStartTime;            // +0x10
  DWORD m_dwUpdateTime;           // +0x14 of the last Update
  CVector m_vStart;               // +0x18 of the player
  CVector m_vEscort;              // +0x24 where Beta starts
  CVector m_vUnused;              // +0x30
  CVector m_vMeeting;             // +0x3C "Nav Gamma_1"
  CVector m_vCarrier;             // +0x48
  CLinkIDList<SGroup> m_cGroups;  // +0x54
};

#endif
