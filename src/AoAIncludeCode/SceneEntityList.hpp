// Lists of the game's objects that keep themselves up to date
// (D:\dv\aoa\src\AoAIncludeCode\SceneEntityList.cpp). One view on the game,
// shared by all lists, passes its ship events on.
#ifndef SCENEENTITYLIST_HPP
#define SCENEENTITYLIST_HPP

#include "VarArray.hpp"

class CAOAWorld;
class CGameShip;

// Append a zeroed element and return it; *puIndex gets its index. (A member of
// the original's CVarArray.)
template <class T>
inline T& AddItem(CVarArray<T>& rcArray, unsigned int* puIndex) {
  unsigned int uIndex = rcArray.Add(1, NULL);
  if (puIndex) *puIndex = uIndex;
  return rcArray.m_pacList[uIndex];
}

// An array with a few counters in front (a list's entries).
template <class T>
class CItemArray {
 public:
  CItemArray() : m_cEntries(true) {
    SetMostPerFrame(0);
    m_iFirst = 0;
    SetPassed(0);
    SetTime(0);
    SetGiven(0);
  }

  void SetMostPerFrame(DWORD dwMostPerFrame) {
    m_dwMostPerFrame = dwMostPerFrame;
  }
  DWORD GetTime() const { return m_dwTime; }
  void SetTime(DWORD dwNow) { m_dwTime = dwNow; }
  void SetPassed(int iPassed) { m_iPassed = iPassed; }
  void SetGiven(DWORD dwGiven) { m_dwGiven = dwGiven; }

  DWORD m_dwMostPerFrame;  // +0x00 how many GetNext gives in a frame, 0: all
  int m_iFirst;            // +0x04 where GetNext began in this frame
  int m_iPassed;    // +0x08 how many it has passed since; new entries go there
  DWORD m_dwGiven;  // +0x0C how many it has given in this one
  DWORD m_dwTime;   // +0x10 the frame's time
  CVarArray<T> m_cEntries;  // +0x14
};

typedef bool (*PFN_ENTITYFILTER)(CGameShip* pcShip, void* pvArg);
typedef void (*PFN_ENTITYREMOVED)(CGameShip* pcShip, void* pvArg);

struct SEntityEntry {
  CGameShip* m_pcShip;  // +0x00
  bool m_bActive;       // +0x04
  bool m_bUnused;       // +0x05
};

// The base of CSceneEntityList: the clean-up code of its constructor destroys
// the entries through an object that starts where the list does.
template <class T>
class CItemList {
 public:
#if AOA_VERSION >= AOA_2_9_2
  CItemList() {}
  virtual ~CItemList() {}                  // slot 0
  virtual void Update(CGameShip* pcShip);  // slot 1
  virtual bool Remove(CGameShip* pcShip);  // slot 2
#else
  virtual void Update(CGameShip* pcShip) = 0;  // slot 0
  virtual bool Remove(CGameShip* pcShip) = 0;  // slot 1
#endif
  virtual void RemoveAll();  // slot 2 0x4C4360

  CItemArray<T> m_cItems;  // +0x04
};

// Written behind the class, as the order of the copies in the exe shows.
#if AOA_VERSION >= AOA_2_9_2
template <class T>
void CItemList<T>::Update(CGameShip* pcShip) {
  for (unsigned int i = 0u; i < m_cItems.m_cEntries.GetCount(); i++)
    if (m_cItems.m_cEntries[i].m_pcShip == pcShip) return;
  unsigned int uIndex;
  T& rsEntry = AddItem(m_cItems.m_cEntries, &uIndex);
  rsEntry.m_bActive = true;
  rsEntry.m_bUnused = true;
  rsEntry.m_pcShip = pcShip;
  unsigned int uTo = m_cItems.m_iFirst + m_cItems.m_iPassed;
  m_cItems.m_cEntries.MoveItem(uIndex, uTo);
}

template <class T>
bool CItemList<T>::Remove(CGameShip* pcShip) {
  for (unsigned int i = 0u; i < m_cItems.m_cEntries.GetCount(); i++) {
    if (m_cItems.m_cEntries[i].m_pcShip == pcShip) {
      m_cItems.m_cEntries.Remove(i, i);
      return true;
    }
  }
  return false;
}
#endif

template <class T>
void CItemList<T>::RemoveAll() {
  m_cItems.m_cEntries.Remove(-1, -1);
}

// VTABLE: AOA_2_8_0 0x59DE88
class CSceneEntityList : public CItemList<SEntityEntry> {
 public:
  CSceneEntityList(bool bFill);            // 0x4C3BE0
  virtual void Update(CGameShip* pcShip);  // slot 0 0x4C3FF0
  virtual bool Remove(CGameShip* pcShip);  // slot 1 0x4C4220
  virtual ~CSceneEntityList();             // slot 3 0x4C3DA0
  void SetRemovalCallback(PFN_ENTITYREMOVED pCallback,
                          void* pvArg);  // 0x4C3E60
#if AOA_VERSION >= AOA_2_9_2
  // pCallback says which ships get into the list
  void SetValidateCallback(PFN_ENTITYFILTER pCallback,
                           void* pvArg);  // 2.9.2: 0x4C2E70
#endif
  bool IsWanted(CGameShip* pcShip);  // 0x4C3EB0
  void Fill();                       // 0x4C3F40

  void SetMostPerFrame(unsigned int uMostPerFrame) {
    m_cItems.SetMostPerFrame(uMostPerFrame);
  }
  void SetShips(bool b) { m_bShips = b; }
  void SetSolids(bool b) { m_bSolids = b; }
  void SetTurrets(bool b) { m_bTurrets = b; }

  // The next ship to look at this frame, NULL when there have been enough.
  // Each frame goes on where the last one stopped.
  CGameShip* GetNext(DWORD dwNow) {
    unsigned int uCount = m_cItems.m_cEntries.GetCount();
    if (!uCount) return NULL;
    if (dwNow != m_cItems.GetTime()) {
      unsigned int uFirst = (m_cItems.m_iFirst + m_cItems.m_iPassed) % uCount;
      m_cItems.SetTime(dwNow);
      m_cItems.SetPassed(0);
      m_cItems.SetGiven(0u);
      m_cItems.m_iFirst = uFirst;
    }
    unsigned int uMostPerFrame =
        m_cItems.m_dwMostPerFrame && m_cItems.m_dwMostPerFrame < uCount
            ? m_cItems.m_dwMostPerFrame
            : uCount;
    while (m_cItems.m_dwGiven < uMostPerFrame) {
      if (!m_cItems.m_dwMostPerFrame && m_cItems.m_iPassed == uCount) break;
      unsigned int uIndex = (m_cItems.m_iFirst + m_cItems.m_iPassed) % uCount;
      m_cItems.m_iPassed++;
      if (m_cItems.m_cEntries[uIndex].m_bActive) {
        m_cItems.m_dwGiven++;
        return m_cItems.m_cEntries[uIndex].m_pcShip;
      }
    }
    return NULL;
  }

  bool m_bSolids;   // +0x2C terrain that is TERRAIN_SOLID or _PASSABLE
  bool m_bTurrets;  // +0x2D
  bool m_bShips;    // +0x2E
  PFN_ENTITYFILTER m_pValidateCallback;  // +0x30
  void* m_pvValidateArg;                 // +0x34
  PFN_ENTITYREMOVED m_pRemovalCallback;  // +0x38
  void* m_pvRemovalArg;                  // +0x3C
};

// How many lists use the shared view.
class CRefCount {
 public:
  CRefCount() { m_iRefs = 1; }
  void AddRef() { m_iRefs++; }
#if AOA_VERSION >= AOA_2_9_2
  int Release() {
    SetRefs(m_iRefs - 1);
    return GetRefs();
  }
  // The count is never negative.
  void SetRefs(int iRefs) {
    m_iRefs = iRefs;
    if (iRefs < 0) m_iRefs = 0;
  }
  int GetRefs() const {
    int iRefs = m_iRefs;
    if (iRefs > 0) return iRefs;
    return 0;
  }
#else
  int Release() {
    m_iRefs--;
    if (m_iRefs < 0) m_iRefs = 0;
    return m_iRefs;
  }
#endif

  int m_iRefs;  // +0x00
};

#include "GameView.hpp"

// The view the lists share; it lives as long as any of them.
// VTABLE: AOA_2_8_0 0x59DE38
class CEntityListView : public CGameView {
 public:
  CEntityListView();
  virtual ~CEntityListView();                               // slot 0 0x4C3B00
  virtual void OnObjectAllocated(CGameShip* pcShip);        // 0x4C3A20
  virtual void OnSelfAdded(CGameShip* pcShip, bool bSelf);  // 0x4C3A50
  virtual void OnObjectCreated(CGameShip* pcShip);
  virtual void OnObjectLoaded(CGameShip* pcShip);
  virtual void OnPlayerLoaded(CGameShip* pcShip, bool bSelf);
  virtual void OnObjectRemoved(CGameShip* pcShip);            // 0x4C3A80
  virtual void OnSelfRemoved(CGameShip* pcShip, bool bSelf);  // 0x4C3AB0
  virtual void OnWorldGone();                                 // 0x4C3BA0

  void AddList(CSceneEntityList* pcList) {
    for (unsigned int i = 0u; i < m_cLists.GetCount(); i++)
      if (m_cLists[i] == pcList) return;
    m_cLists.Add(1u, &pcList);
  }
  void RemoveList(CSceneEntityList* pcList) {
    for (unsigned int i = 0u; i < m_cLists.GetCount(); i++) {
      if (m_cLists[i] == pcList) {
        m_cLists.Remove(i, i);
        return;
      }
    }
  }

  CRefCount m_cRefs;                      // +0x10
  CVarArray<CSceneEntityList*> m_cLists;  // +0x14
};

#endif
