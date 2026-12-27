#line 2 "D:\\dv\\aoa\\src\\AoAIncludeCode\\SceneEntityList.cpp"
// Lists of the game's objects that keep themselves up to date: the original's
// D:\dv\aoa\src\AoAIncludeCode\SceneEntityList.cpp (0x4c3a20-0x4c4381).
#include "Str.hpp"
#include "WinTypes.hpp"
#include "AoAAssert.hpp"
#include "AoAGame.h"
#include "SceneEntityList.hpp"

// GLOBAL: AOA_2_8_0 0x5e41ec
static CEntityListView* g_pcListView;
DWORD g_adwUnused4[2];                      // 0x5e41f0 nothing in the exe refers to it (placeholder name)

// FUNCTION: AOA_2_8_0 0x4c3a20
// ?OnObjectAllocated@CEntityListView@@UAEXPAVCGameShip@@@Z
void CEntityListView::OnObjectAllocated(CGameShip* pcShip)
{
    for (unsigned int i = 0; i < m_cLists.GetCount(); i++)
        m_cLists[i]->Update(pcShip);
}

// FUNCTION: AOA_2_8_0 0x4c3a50
// ?OnSelfAdded@CEntityListView@@UAEXPAVCGameShip@@_N@Z
void CEntityListView::OnSelfAdded(CGameShip* pcShip, bool bSelf)
{
    for (unsigned int i = 0; i < m_cLists.GetCount(); i++)
        m_cLists[i]->Update(pcShip);
}

void CEntityListView::OnObjectCreated(CGameShip* pcShip)
{
    for (unsigned int i = 0; i < m_cLists.GetCount(); i++)
        m_cLists[i]->Update(pcShip);
}

void CEntityListView::OnObjectLoaded(CGameShip* pcShip)
{
    for (unsigned int i = 0; i < m_cLists.GetCount(); i++)
        m_cLists[i]->Update(pcShip);
}

void CEntityListView::OnPlayerLoaded(CGameShip* pcShip, bool bSelf)
{
    for (unsigned int i = 0; i < m_cLists.GetCount(); i++)
        m_cLists[i]->Update(pcShip);
}

// FUNCTION: AOA_2_8_0 0x4c3a80
// ?OnObjectRemoved@CEntityListView@@UAEXPAVCGameShip@@@Z
void CEntityListView::OnObjectRemoved(CGameShip* pcShip)
{
    for (unsigned int i = 0; i < m_cLists.GetCount(); i++)
        m_cLists[i]->Remove(pcShip);
}

// FUNCTION: AOA_2_8_0 0x4c3ab0
// ?OnSelfRemoved@CEntityListView@@UAEXPAVCGameShip@@_N@Z
void CEntityListView::OnSelfRemoved(CGameShip* pcShip, bool bSelf)
{
    for (unsigned int i = 0; i < m_cLists.GetCount(); i++)
        m_cLists[i]->Remove(pcShip);
}

CEntityListView::CEntityListView()
    : m_cLists(true)
{
#line 42
    AOA_ASSERT(g_pcWorld);
    g_pcWorld->AddView(this);
}

// SYNTHETIC: AOA_2_8_0 0x4c3ae0
// ??_GCEntityListView@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x4c3b00
// ??1CEntityListView@@UAE@XZ
CEntityListView::~CEntityListView()
{
    if (g_pcWorld)
        g_pcWorld->RemoveView(this);
}

// FUNCTION: AOA_2_8_0 0x4c3ba0
// ?OnWorldGone@CEntityListView@@UAEXXZ
void CEntityListView::OnWorldGone()
{
    for (unsigned int i = 0; i < m_cLists.GetCount(); i++)
        m_cLists[i]->RemoveAll();
    m_cLists.Remove(-1, -1);
}

// TEMPLATE: AOA_2_8_0 0x4c4310
// ??0?$CLinkedView@VCAOAWorld@@@@QAE@XZ
// TEMPLATE: AOA_2_8_0 0x4c4340
// ?AddItem@?$CPtrDataList@V?$CLinkedView@VCAOAWorld@@@@@@QAEPAV?$CLinkedView@VCAOAWorld@@@@PAV2@ABK_N@Z
// TEMPLATE: AOA_2_8_0 0x455d10
// ?SetLinker@?$CLinkedView@VCAOAWorld@@@@UAEXPAV?$CClassLinker@VCAOAWorld@@@@K@Z
// SYNTHETIC: AOA_2_8_0 0x455e00
// ??_G?$CLinkedView@VCAOAWorld@@@@UAEPAXI@Z
// VTABLE: AOA_2_8_0 0x59552c
// class CLinkedView<CAOAWorld>
// TEMPLATE: AOA_2_8_0 0x40e380
// ?Unlink@?$CLinkedView@VCAOAWorld@@@@UAEXK@Z
// FUNCTION: AOA_2_8_0 0x4c3be0
// ??0CSceneEntityList@@QAE@_N@Z
CSceneEntityList::CSceneEntityList(bool bFill)
{
    m_bSelfs = false;
    m_bType1 = false;
    m_bOthers = false;
    m_pFilter = NULL;
    m_pvFilterArg = NULL;
    m_pRemovalCallback = NULL;
    m_pvRemovalArg = NULL;
    if (!g_pcListView)
        g_pcListView = new CEntityListView;
    else
        g_pcListView->m_cRefs.AddRef();
    g_pcListView->AddList(this);
    if (bFill)
        Fill();
}

// SYNTHETIC: AOA_2_8_0 0x4c3d80
// ??_GCSceneEntityList@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x4c3da0
// ??1CSceneEntityList@@UAE@XZ
CSceneEntityList::~CSceneEntityList()
{
    if (g_pcListView)
    {
        g_pcListView->RemoveList(this);
        if (g_pcListView->m_cRefs.Release() <= 0)
        {
            if (g_pcListView)
            {
                delete g_pcListView;
                g_pcListView = NULL;
            }
        }
    }
}

// FUNCTION: AOA_2_8_0 0x4c3e60
// ?SetRemovalCallback@CSceneEntityList@@QAEXP6AXPAVCGameShip@@PAX@Z1@Z
void CSceneEntityList::SetRemovalCallback(PFN_ENTITYREMOVED pCallback, void* pvArg)
{
#line 163
    AOA_ASSERT((m_pRemovalCallback == NULL) || (pCallback == NULL));
    m_pRemovalCallback = pCallback;
    m_pvRemovalArg = pvArg;
}

// FUNCTION: AOA_2_8_0 0x4c3eb0
// ?IsWanted@CSceneEntityList@@QAE_NPAVCGameShip@@@Z
bool CSceneEntityList::IsWanted(CGameShip* pcShip)
{
    if (pcShip == NULL || !pcShip->m_bActive)
        return false;
    bool bWanted = false;
    switch (pcShip->m_iTerrainType)
    {
    case 1:
        if (m_bType1)
        {
            bWanted = true;
        }
        break;
    case 0:
    case 3:
        if (m_bSelfs && pcShip->m_bTerrain)
        {
            bWanted = true;
        }
        break;
    default:
        if (m_bOthers && (pcShip->IsPlayer() || !pcShip->m_bTerrain))
        {
            return true;
        }
        break;
    }
    if (bWanted && m_pFilter != NULL)
    {
        return m_pFilter(pcShip, m_pvFilterArg);
    }
    return bWanted;
}

// FUNCTION: AOA_2_8_0 0x4c3f40
// ?Fill@CSceneEntityList@@QAEXXZ
void CSceneEntityList::Fill()
{
    unsigned int i;
    for (i = 0; i < g_pcWorld->m_usMaxObjects; i++)
    {
        CGameShip* pcObj = g_pcWorld->GetShip(i);
        Update(pcObj);
    }
    for (CGameShip* pcShip = g_pcWorld->m_pShips->m_pFirst; pcShip != NULL; pcShip = pcShip->GetNext())
    {
        Update(pcShip);
    }
    for (i = 0; i < g_pcWorld->m_ucMaxPlayers; i++)
    {
        CGameShip* pcSelf = &g_pcWorld->m_acSelf[i];
        Update(pcSelf);
    }
}

// FUNCTION: AOA_2_8_0 0x4c3ff0
// ?Update@CSceneEntityList@@UAEXPAVCGameShip@@@Z
void CSceneEntityList::Update(CGameShip* pcShip)
{
    unsigned int i;
    if (IsWanted(pcShip))
    {
        for (i = 0; i < m_cItems.m_cEntries.GetCount(); i++)
            if (m_cItems.m_cEntries[i].m_pcShip == pcShip)
                return;
        unsigned int uIndex;
        SEntityEntry& rsEntry = AddItem(m_cItems.m_cEntries, &uIndex);
        rsEntry.m_pcShip = pcShip;
        rsEntry.m_bActive = true;
        rsEntry.m_bUnk05 = true;
        m_cItems.m_cEntries.MoveItem(uIndex, m_cItems.m_iFirst + m_cItems.m_iShown);
    }
    else
    {
        for (i = 0; i < m_cItems.m_cEntries.GetCount(); i++)
        {
            if (m_cItems.m_cEntries[i].m_pcShip == pcShip)
            {
                m_cItems.m_cEntries.Remove(i, i);
                return;
            }
        }
    }
}

// FUNCTION: AOA_2_8_0 0x4c4220
// ?Remove@CSceneEntityList@@UAE_NPAVCGameShip@@@Z
bool CSceneEntityList::Remove(CGameShip* pcShip)
{
    for (unsigned int i = 0; i < m_cItems.m_cEntries.GetCount(); i++)
    {
        if (m_cItems.m_cEntries[i].m_pcShip == pcShip)
        {
            m_cItems.m_cEntries.Remove(i, i);
            if (m_pRemovalCallback)
                m_pRemovalCallback(pcShip, m_pvRemovalArg);
            return true;
        }
    }
    return false;
}

// TEMPLATE: AOA_2_8_0 0x4c4360
// ?RemoveAll@?$CItemList@USEntityEntry@@@@UAEXXZ
// TEMPLATE: AOA_2_8_0 0x455e50
// ?Add@?$CPtrDataList@V?$CLinkedView@VCAOAWorld@@@@@@QAEPAV?$CPtrDNode@V?$CLinkedView@VCAOAWorld@@@@@@PAV?$CLinkedView@VCAOAWorld@@@@ABK_N@Z
