// Lists of the game's objects that keep themselves up to date
// (D:\dv\aoa\src\AoAIncludeCode\SceneEntityList.cpp). One view on the game,
// shared by all lists, passes its ship events on. Class names other than the
// file's are placeholders.
#ifndef SCENEENTITYLIST_HPP
#define SCENEENTITYLIST_HPP

#include "../UtilCode/VarArray.hpp"
#include "GameView.hpp"

class CAoAGame;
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

// An array with a few counters in front (CSceneEntityList's entries).
template <class T>
class CItemArray
{
public:
    CItemArray() : m_cEntries(true)
    {
        m_dwUnk00 = 0;
        m_iFirst = 0;
        m_iShown = 0;
        m_dwUnk10 = 0;
        m_dwUnk0c = 0;
    }

    DWORD        m_dwUnk00;             // +0x00
    int          m_iFirst;              // +0x04 new entries go to m_iFirst + m_iShown
    int          m_iShown;              // +0x08
    DWORD        m_dwUnk0c;             // +0x0c
    DWORD        m_dwUnk10;             // +0x10
    CVarArray<T> m_cEntries;            // +0x14
};

typedef bool (*PFN_ENTITYFILTER)(CGameShip* pcShip, void* pvArg);
typedef void (*PFN_ENTITYREMOVED)(CGameShip* pcShip, void* pvArg);

struct SEntityEntry
{
    CGameShip* m_pcShip;                // +0x00
    bool       m_bUnk04;                // +0x04
    bool       m_bUnk05;                // +0x05
};

class CSceneEntityList
{
public:
    CSceneEntityList(bool bFill);                               // 0x4c3be0
    virtual void Update(CGameShip* pcShip);                     // slot 0 0x4c3ff0
    virtual bool Remove(CGameShip* pcShip);                     // slot 1 0x4c4220
    virtual void RemoveAll();                                   // slot 2 0x4c4360
    virtual ~CSceneEntityList();                                // slot 3 0x4c3da0
    void SetRemovalCallback(PFN_ENTITYREMOVED pCallback, void* pvArg);  // 0x4c3e60
    bool IsWanted(CGameShip* pcShip);                           // 0x4c3eb0
    void Fill();                                                // 0x4c3f40

    CItemArray<SEntityEntry> m_cItems;      // +0x04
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
class CEntityListView : public CGameView
{
public:
    CEntityListView();
    virtual ~CEntityListView();                                 // slot 0 0x4c3b00
    virtual void OnEvent1(CGameShip* pcShip);                   // 0x4c3a20
    virtual void OnEvent2(CGameShip* pcShip, bool bSelf);       // 0x4c3a50
    virtual void OnEvent3(CGameShip* pcShip);
    virtual void OnEvent5(CGameShip* pcShip);
    virtual void OnEvent4(CGameShip* pcShip, bool bSelf);
    virtual void OnEvent7(CGameShip* pcShip);                   // 0x4c3a80
    virtual void OnEvent8(CGameShip* pcShip, bool bSelf);       // 0x4c3ab0
    virtual void OnEvent14();                                   // 0x4c3ba0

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
