// Lists of the game's objects that keep themselves up to date
// (D:\dv\aoa\src\AoAIncludeCode\SceneEntityList.cpp). One view on the game,
// shared by all lists, passes its ship events on. Class names other than the
// file's are placeholders.
#ifndef SCENEENTITYLIST_HPP
#define SCENEENTITYLIST_HPP

#include "VarArray.hpp"
#include "GameView.hpp"

class CAOAWorld;
class CGameShip;

// Append a zeroed element and return it; *puIndex gets its index. (A member of
// the original's CVarArray.)
template <class T>
inline T& AddItem(CVarArray<T>& rcArray, unsigned int* puIndex)
{
    unsigned int uIndex = rcArray.Add(1, NULL);
    if (puIndex)
        *puIndex = uIndex;
    return rcArray.m_pacList[uIndex];
}

// An array with a few counters in front (a list's entries).
template <class T>
class CItemArray
{
public:
    CItemArray() : m_cEntries(true)
    {
        SetMost(0);
        m_iFirst = 0;
        SetShown(0);
        SetTime(0);
        SetGiven(0);
    }

    void  SetMost(DWORD dwMost) { m_dwMost = dwMost; }
    DWORD GetTime() const { return m_dwTime; }
    void  SetTime(DWORD dwNow) { m_dwTime = dwNow; }
    void  SetShown(int iShown) { m_iShown = iShown; }
    void  SetGiven(DWORD dwGiven) { m_dwGiven = dwGiven; }

    DWORD        m_dwMost;              // +0x00 how many GetNext gives in a frame, 0: all
    int          m_iFirst;              // +0x04 new entries go to m_iFirst + m_iShown
    int          m_iShown;              // +0x08
    DWORD        m_dwGiven;             // +0x0c how many it has given in this one
    DWORD        m_dwTime;              // +0x10 the frame's time
    CVarArray<T> m_cEntries;            // +0x14
};

typedef bool (*PFN_ENTITYFILTER)(CGameShip* pcShip, void* pvArg);
typedef void (*PFN_ENTITYREMOVED)(CGameShip* pcShip, void* pvArg);

struct SEntityEntry
{
    CGameShip* m_pcShip;                // +0x00
    bool       m_bActive;               // +0x04
    bool       m_bUnk05;                // +0x05
};

// The base of CSceneEntityList: the clean-up code of its constructor destroys
// the entries through an object that starts where the list does.
template <class T>
class CItemList
{
public:
    virtual void Update(CGameShip* pcShip) = 0;                 // slot 0
    virtual bool Remove(CGameShip* pcShip) = 0;                 // slot 1
    virtual void RemoveAll();                                   // slot 2 0x4c4360

    CItemArray<T> m_cItems;             // +0x04
};

template <class T>
void CItemList<T>::RemoveAll()
{
    m_cItems.m_cEntries.Remove(-1, -1);
}

// VTABLE: AOA_2_8_0 0x59de88
class CSceneEntityList : public CItemList<SEntityEntry>
{
public:
    CSceneEntityList(bool bFill);                               // 0x4c3be0
    virtual void Update(CGameShip* pcShip);                     // slot 0 0x4c3ff0
    virtual bool Remove(CGameShip* pcShip);                     // slot 1 0x4c4220
    virtual ~CSceneEntityList();                                // slot 3 0x4c3da0
    void SetRemovalCallback(PFN_ENTITYREMOVED pCallback, void* pvArg);  // 0x4c3e60
    bool IsWanted(CGameShip* pcShip);                           // 0x4c3eb0
    void Fill();                                                // 0x4c3f40

    void SetMost(unsigned int uMost) { m_cItems.SetMost(uMost); }
    void SetOthers(bool b) { m_bOthers = b; }
    void SetSelfs(bool b) { m_bSelfs = b; }
    void SetType1(bool b) { m_bType1 = b; }

    // The next ship to look at this frame, NULL when there have been enough.
    // Each frame goes on where the last one stopped.
    CGameShip* GetNext(DWORD dwNow)
    {
        unsigned int uCount = m_cItems.m_cEntries.GetCount();
        if (!uCount)
            return NULL;
        if (dwNow != m_cItems.GetTime())
        {
            unsigned int uFirst = (m_cItems.m_iFirst + m_cItems.m_iShown) % uCount;
            m_cItems.SetTime(dwNow);
            m_cItems.SetShown(0);
            m_cItems.SetGiven(0);
            m_cItems.m_iFirst = uFirst;
        }
        unsigned int uMost = m_cItems.m_dwMost && m_cItems.m_dwMost < uCount ? m_cItems.m_dwMost : uCount;
        while (m_cItems.m_dwGiven < uMost)
        {
            if (!m_cItems.m_dwMost && m_cItems.m_iShown == uCount)
                break;
            unsigned int uIndex = (m_cItems.m_iFirst + m_cItems.m_iShown) % uCount;
            m_cItems.m_iShown++;
            if (m_cItems.m_cEntries[uIndex].m_bActive)
            {
                m_cItems.m_dwGiven++;
                return m_cItems.m_cEntries[uIndex].m_pcShip;
            }
        }
        return NULL;
    }

    bool              m_bSelfs;             // +0x2c types 0 and 3
    bool              m_bType1;             // +0x2d
    bool              m_bOthers;            // +0x2e
    PFN_ENTITYFILTER  m_pFilter;            // +0x30
    void*             m_pvFilterArg;        // +0x34
    PFN_ENTITYREMOVED m_pRemovalCallback;   // +0x38
    void*             m_pvRemovalArg;       // +0x3c
};

// How many lists use the shared view.
class CRefCount
{
public:
    CRefCount() { m_iRefs = 1; }
    void AddRef() { m_iRefs++; }
    int Release()
    {
        m_iRefs--;
        if (m_iRefs < 0)
            m_iRefs = 0;
        return m_iRefs;
    }

    int m_iRefs;                        // +0x00
};

// The view the lists share; it lives as long as any of them.
// VTABLE: AOA_2_8_0 0x59de38
class CEntityListView : public CGameView
{
public:
    CEntityListView();
    virtual ~CEntityListView();                                 // slot 0 0x4c3b00
    virtual void OnObjectAllocated(CGameShip* pcShip);          // 0x4c3a20
    virtual void OnSelfAdded(CGameShip* pcShip, bool bSelf);    // 0x4c3a50
    virtual void OnObjectCreated(CGameShip* pcShip);
    virtual void OnObjectLoaded(CGameShip* pcShip);
    virtual void OnPlayerLoaded(CGameShip* pcShip, bool bSelf);
    virtual void OnObjectRemoved(CGameShip* pcShip);            // 0x4c3a80
    virtual void OnSelfRemoved(CGameShip* pcShip, bool bSelf);  // 0x4c3ab0
    virtual void OnWorldGone();                                 // 0x4c3ba0

    void AddList(CSceneEntityList* pcList)
    {
        for (unsigned int i = 0; i < m_cLists.GetCount(); i++)
            if (m_cLists[i] == pcList)
                return;
        m_cLists.Add(1, &pcList);
    }
    void RemoveList(CSceneEntityList* pcList)
    {
        for (unsigned int i = 0; i < m_cLists.GetCount(); i++)
        {
            if (m_cLists[i] == pcList)
            {
                m_cLists.Remove(i, i);
                return;
            }
        }
    }

    CRefCount                    m_cRefs;   // +0x10
    CVarArray<CSceneEntityList*> m_cLists;  // +0x14
};

#endif
