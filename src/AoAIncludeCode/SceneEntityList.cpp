// Lists of the game's objects that keep themselves up to date: the original's
// D:\dv\aoa\src\AoAIncludeCode\SceneEntityList.cpp (0x4c3a20-0x4c4381).
#include "../AoAClientCode/StdAfx.h"
#include "../UtilCode/AoAAssert.hpp"
#include "../AoAClientCode/AoAGame.h"
#include "SceneEntityList.hpp"

static CEntityListView* g_pcListView;       // 0x5e41ec

// FILLER: the original's constructor holds something that takes up inlining budget here,
// so that CSceneEntityList's constructor calls AddItem (0x4c4340) instead of expanding it.
// What it was is unknown; seven empty calls (six are not enough) stand in for it.
inline void InlineFiller() {}

CEntityListView::CEntityListView()
    : m_cLists(true)
{
#line 42 "D:\\dv\\aoa\\src\\AoAIncludeCode\\SceneEntityList.cpp"
    InlineFiller(); InlineFiller(); InlineFiller(); InlineFiller(); InlineFiller(); InlineFiller(); InlineFiller(); AOA_ASSERT(g_pcWorld);
    g_pcWorld->AddView((CClassView*)this);
}

// FUNCTION: 0x4c3a20 ?OnEvent1@CEntityListView@@UAEXPAVCGameShip@@@Z
void CEntityListView::OnEvent1(CGameShip* pcShip)
{
    for (unsigned int i = 0; i < m_cLists.GetCount(); i++)
        m_cLists[i]->Update(pcShip);
}

// FUNCTION: 0x4c3a50 ?OnEvent2@CEntityListView@@UAEXPAVCGameShip@@_N@Z
void CEntityListView::OnEvent2(CGameShip* pcShip, bool bSelf)
{
    for (unsigned int i = 0; i < m_cLists.GetCount(); i++)
        m_cLists[i]->Update(pcShip);
}

void CEntityListView::OnEvent3(CGameShip* pcShip)
{
    for (unsigned int i = 0; i < m_cLists.GetCount(); i++)
        m_cLists[i]->Update(pcShip);
}

void CEntityListView::OnEvent5(CGameShip* pcShip)
{
    for (unsigned int i = 0; i < m_cLists.GetCount(); i++)
        m_cLists[i]->Update(pcShip);
}

void CEntityListView::OnEvent4(CGameShip* pcShip, bool bSelf)
{
    for (unsigned int i = 0; i < m_cLists.GetCount(); i++)
        m_cLists[i]->Update(pcShip);
}

// FUNCTION: 0x4c3a80 ?OnEvent7@CEntityListView@@UAEXPAVCGameShip@@@Z
void CEntityListView::OnEvent7(CGameShip* pcShip)
{
    for (unsigned int i = 0; i < m_cLists.GetCount(); i++)
        m_cLists[i]->Remove(pcShip);
}

// FUNCTION: 0x4c3ab0 ?OnEvent8@CEntityListView@@UAEXPAVCGameShip@@_N@Z
void CEntityListView::OnEvent8(CGameShip* pcShip, bool bSelf)
{
    for (unsigned int i = 0; i < m_cLists.GetCount(); i++)
        m_cLists[i]->Remove(pcShip);
}

// FUNCTION: 0x4c3ae0 ??_GCEntityListView@@UAEPAXI@Z
// FUNCTION: 0x4c3b00 ??1CEntityListView@@UAE@XZ
CEntityListView::~CEntityListView()
{
    if (g_pGame)
        g_pGame->RemoveView((CClassView*)this);
}

// FUNCTION: 0x4c3ba0 ?OnEvent14@CEntityListView@@UAEXXZ
void CEntityListView::OnEvent14()
{
    for (unsigned int i = 0; i < m_cLists.GetCount(); i++)
        m_cLists[i]->RemoveAll();
    m_cLists.Remove(-1, -1);
}

// FUNCTION: 0x4c4310 ??0?$CLinkedView@VCAoAGame@@@@QAE@XZ
// FUNCTION: 0x4c4340 ?AddItem@?$CPtrDataList@V?$CClassViewOf@VCAoAGame@@@@@@QAEPAV?$CClassViewOf@VCAoAGame@@@@PAV2@ABK_N@Z
// 10 bytes off: ours restores ebx and ebp after the last call, not before it.
// FUNCTION: 0x455d10 ?SetLinker@?$CLinkedView@VCAoAGame@@@@UAEXPAV?$CClassLinker@VCAoAGame@@@@K@Z
// FUNCTION: 0x455e00 ??_G?$CLinkedView@VCAoAGame@@@@UAEPAXI@Z
// FUNCTION: 0x40e380 ?Unlink@?$CLinkedView@VCAoAGame@@@@UAEXK@Z
// FUNCTION: 0x4c3be0 ??0CSceneEntityList@@QAE@_N@Z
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

// FUNCTION: 0x4c3d80 ??_GCSceneEntityList@@UAEPAXI@Z
// FUNCTION: 0x4c3da0 ??1CSceneEntityList@@UAE@XZ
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

// FUNCTION: 0x4c3e60 ?SetRemovalCallback@CSceneEntityList@@QAEXP6AXPAVCGameShip@@PAX@Z1@Z
void CSceneEntityList::SetRemovalCallback(PFN_ENTITYREMOVED pCallback, void* pvArg)
{
#line 163
    AOA_ASSERT((m_pRemovalCallback == NULL) || (pCallback == NULL));
    m_pRemovalCallback = pCallback;
    m_pvRemovalArg = pvArg;
}

#pragma auto_inline(off)
// FUNCTION: 0x4c3eb0 ?IsWanted@CSceneEntityList@@QAE_NPAVCGameShip@@@Z
bool CSceneEntityList::IsWanted(CGameShip* pcShip)
{
    if (!pcShip || !pcShip->m_bUnk223)
        return false;
    bool bWanted = false;
    switch (pcShip->m_iUnk1d8)
    {
    case 1:
        if (m_bType1)
            bWanted = true;
        break;
    case 0:
    case 3:
        if (m_bSelfs && pcShip->m_bUnk1ec)
            bWanted = true;
        break;
    default:
        if (m_bOthers && (pcShip->Unknown3() || !pcShip->m_bUnk1ec))
            return true;
        break;
    }
    if (bWanted && m_pFilter)
        return m_pFilter(pcShip, m_pvFilterArg);
    return bWanted;
}

// FUNCTION: 0x4c3f40 ?Fill@CSceneEntityList@@QAEXXZ
void CSceneEntityList::Fill()
{
    unsigned int i;
    for (i = 0; i < g_pGame->m_usLimit; i++)
        Update(g_pGame->GetShip(i));
    for (CGameShip* pcShip = g_pGame->m_pShips->m_pFirst; pcShip; pcShip = pcShip->m_pNext)
        Update(pcShip);
    for (i = 0; i < g_pGame->m_ucGameType; i++)
        Update(&g_pGame->m_acSelf[i]);
}

#pragma auto_inline(on)
// FUNCTION: 0x4c3ff0 ?Update@CSceneEntityList@@UAEXPAVCGameShip@@@Z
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
        rsEntry.m_bUnk04 = true;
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

// FUNCTION: 0x4c4220 ?Remove@CSceneEntityList@@UAE_NPAVCGameShip@@@Z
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

// FUNCTION: 0x4c4360 ?RemoveAll@CSceneEntityList@@UAEXXZ
void CSceneEntityList::RemoveAll()
{
    m_cItems.m_cEntries.Remove(-1, -1);
}
// FUNCTION: 0x455e50 ?Add@?$CPtrDataList@V?$CClassViewOf@VCAoAGame@@@@@@QAEPAV?$CPtrDNode@V?$CClassViewOf@VCAoAGame@@@@@@PAV?$CClassViewOf@VCAoAGame@@@@ABK_N@Z
