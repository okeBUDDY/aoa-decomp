#line 2 "D:\\dv\\aoa\\src\\AoAIncludeCode\\SceneEntityList.cpp"
#if AOA_VERSION >= AOA_2_9_2
#line 2 "C:\\dv\\aoa\\src\\AoAIncludeCode\\SceneEntityList.cpp"
#endif
// Lists of the game's objects that keep themselves up to date: the original's
// D:\dv\aoa\src\AoAIncludeCode\SceneEntityList.cpp (0x4C3A20-0x4C4381).
// clang-format off: functions change places otherwise (docs/pch.md)
#if AOA_VERSION >= AOA_2_8_2
#include <new>  // its operator delete throws nothing
#endif
#include "Str.hpp"
#include "WinTypes.hpp"
// clang-format on
#include "SceneEntityList.hpp"
#include "AoAAssert.hpp"
#include "AoAGame.h"
#include "Random.hpp"
#include "TerrainNames.hpp"

// GLOBAL: AOA_2_8_0 0x5E41EC
static CEntityListView* g_pcListView;
DWORD g_dwUnused2;  // 0x5E41F0 nothing in the exe refers to it

// FUNCTION: AOA_2_8_0 0x4C3A20
// ?OnObjectAllocated@CEntityListView@@UAEXPAVCGameShip@@@Z
void CEntityListView::OnObjectAllocated(CGameShip* pcShip) {
  for (unsigned int i = 0u; i < m_cLists.GetCount(); i++)
    m_cLists[i]->Update(pcShip);
}

// FUNCTION: AOA_2_8_0 0x4C3A50
// ?OnSelfAdded@CEntityListView@@UAEXPAVCGameShip@@_N@Z
void CEntityListView::OnSelfAdded(CGameShip* pcShip, bool bSelf) {
  for (unsigned int i = 0u; i < m_cLists.GetCount(); i++)
    m_cLists[i]->Update(pcShip);
}

void CEntityListView::OnObjectCreated(CGameShip* pcShip) {
  for (unsigned int i = 0u; i < m_cLists.GetCount(); i++)
    m_cLists[i]->Update(pcShip);
}

void CEntityListView::OnObjectLoaded(CGameShip* pcShip) {
  for (unsigned int i = 0u; i < m_cLists.GetCount(); i++)
    m_cLists[i]->Update(pcShip);
}

void CEntityListView::OnPlayerLoaded(CGameShip* pcShip, bool bSelf) {
  for (unsigned int i = 0u; i < m_cLists.GetCount(); i++)
    m_cLists[i]->Update(pcShip);
}

// FUNCTION: AOA_2_8_0 0x4C3A80
// ?OnObjectRemoved@CEntityListView@@UAEXPAVCGameShip@@@Z
void CEntityListView::OnObjectRemoved(CGameShip* pcShip) {
  for (unsigned int i = 0u; i < m_cLists.GetCount(); i++)
    m_cLists[i]->Remove(pcShip);
}

// FUNCTION: AOA_2_8_0 0x4C3AB0
// ?OnSelfRemoved@CEntityListView@@UAEXPAVCGameShip@@_N@Z
void CEntityListView::OnSelfRemoved(CGameShip* pcShip, bool bSelf) {
  for (unsigned int i = 0u; i < m_cLists.GetCount(); i++)
    m_cLists[i]->Remove(pcShip);
}

CEntityListView::CEntityListView() : m_cLists(true) {
#line 42
  AOA_ASSERT(g_pcWorld);
  g_pcWorld->AddView(this);
}

// SYNTHETIC: AOA_2_8_0 0x4C3AE0
// ??_GCEntityListView@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x4C3B00
// ??1CEntityListView@@UAE@XZ
CEntityListView::~CEntityListView() {
  if (g_pcWorld) g_pcWorld->RemoveView(this);
}

// FUNCTION: AOA_2_8_0 0x4C3BA0
// ?OnWorldGone@CEntityListView@@UAEXXZ
void CEntityListView::OnWorldGone() {
  for (unsigned int i = 0u; i < m_cLists.GetCount(); i++)
    m_cLists[i]->RemoveAll();
  m_cLists.Remove(-1, -1);
}

// TEMPLATE: AOA_2_8_0 0x4C4310
// ??0?$CLinkedView@VCAOAWorld@@@@QAE@XZ
// TEMPLATE: AOA_2_8_0 0x4C4340
// ?AddItem@?$CPtrDataList@V?$CLinkedView@VCAOAWorld@@@@@@QAEPAV?$CLinkedView@VCAOAWorld@@@@PAV2@ABK_N@Z
// TEMPLATE: AOA_2_8_0 0x455D10
// ?SetLinker@?$CLinkedView@VCAOAWorld@@@@UAEXPAV?$CClassLinker@VCAOAWorld@@@@K@Z
// SYNTHETIC: AOA_2_8_0 0x455E00
// ??_G?$CLinkedView@VCAOAWorld@@@@UAEPAXI@Z
// VTABLE: AOA_2_8_0 0x59552C
// class CLinkedView<CAOAWorld>
// TEMPLATE: AOA_2_8_0 0x40E380
// ?Unlink@?$CLinkedView@VCAOAWorld@@@@UAEXK@Z
// FUNCTION: AOA_2_8_0 0x4C3BE0
// ??0CSceneEntityList@@QAE@_N@Z
CSceneEntityList::CSceneEntityList(bool bFill) {
  m_bSolids = false;
  m_bTurrets = false;
  m_bShips = false;
  m_pValidateCallback = NULL;
  m_pvValidateArg = NULL;
  m_pRemovalCallback = NULL;
  m_pvRemovalArg = NULL;
  if (!g_pcListView)
    g_pcListView = new CEntityListView;
  else
    g_pcListView->m_cRefs.AddRef();
  g_pcListView->AddList(this);
  if (bFill) Fill();
}

// SYNTHETIC: AOA_2_8_0 0x4C3D80
// ??_GCSceneEntityList@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x4C3DA0
// ??1CSceneEntityList@@UAE@XZ
CSceneEntityList::~CSceneEntityList() {
  if (g_pcListView) {
    g_pcListView->RemoveList(this);
    if (g_pcListView->m_cRefs.Release() <= 0) {
      SAFE_DELETE(g_pcListView);
    }
  }
}

#if AOA_VERSION >= AOA_2_9_2
// FUNCTION: AOA_2_9_2 0x4C2E70
// ?SetValidateCallback@CSceneEntityList@@QAEXP6A_NPAVCGameShip@@PAX@Z1@Z
void CSceneEntityList::SetValidateCallback(PFN_ENTITYFILTER pCallback,
                                           void* pvArg) {
#line 151
  AOA_ASSERT((m_pValidateCallback == NULL) || (pCallback == NULL));
  m_pValidateCallback = pCallback;
  m_pvValidateArg = pvArg;
}

#endif
// FUNCTION: AOA_2_8_0 0x4C3E60
// ?SetRemovalCallback@CSceneEntityList@@QAEXP6AXPAVCGameShip@@PAX@Z1@Z
void CSceneEntityList::SetRemovalCallback(PFN_ENTITYREMOVED pCallback,
                                          void* pvArg) {
#line 163
  AOA_ASSERT((m_pRemovalCallback == NULL) || (pCallback == NULL));
  m_pRemovalCallback = pCallback;
  m_pvRemovalArg = pvArg;
}

// FUNCTION: AOA_2_8_0 0x4C3EB0
// ?IsWanted@CSceneEntityList@@QAE_NPAVCGameShip@@@Z
bool CSceneEntityList::IsWanted(CGameShip* pcShip) {
#if AOA_VERSION >= AOA_2_9_2
  if (!pcShip || !pcShip->m_bActive || !pcShip->m_bEnabled) return false;
#else
  if (pcShip == NULL || !pcShip->m_bActive) return false;
#endif
  bool bWanted = false;
  switch (pcShip->m_iTerrainType) {
    case TERRAIN_TURRET:
      if (m_bTurrets) {
        bWanted = true;
      }
      break;
    case TERRAIN_SOLID:
    case TERRAIN_PASSABLE:
      if (m_bSolids && pcShip->m_bTerrain) {
        bWanted = true;
      }
      break;
    default:
      if (m_bShips && (pcShip->IsPlayer() || !pcShip->m_bTerrain)) {
#if AOA_VERSION >= AOA_2_9_2
        bWanted = true;
#else
        return true;
#endif
      }
      break;
  }
  if (bWanted && m_pValidateCallback != NULL) {
    return m_pValidateCallback(pcShip, m_pvValidateArg);
  }
  return bWanted;
}

// FUNCTION: AOA_2_8_0 0x4C3F40
// ?Fill@CSceneEntityList@@QAEXXZ
void CSceneEntityList::Fill() {
  unsigned int i;
  for (i = 0u; i < g_pcWorld->m_usMaxObjects; i++) {
    CGameShip* pcObj = g_pcWorld->GetShip(i);
    Update(pcObj);
  }
  for (CGameShip* pcShip = g_pcWorld->m_pcTerrainObjects->m_pcFirst;
       pcShip != NULL; pcShip = pcShip->GetNext()) {
    Update(pcShip);
  }
  for (i = 0u; i < g_pcWorld->m_ucMaxPlayers; i++) {
    CGameShip* pcSelf = &g_pcWorld->m_acSelf[i];
    Update(pcSelf);
  }
}

// FUNCTION: AOA_2_8_0 0x4C3FF0
// ?Update@CSceneEntityList@@UAEXPAVCGameShip@@@Z
void CSceneEntityList::Update(CGameShip* pcShip) {
  unsigned int i;
  if (IsWanted(pcShip)) {
    for (i = 0u; i < m_cItems.m_cEntries.GetCount(); i++)
      if (m_cItems.m_cEntries[i].m_pcShip == pcShip) return;
    unsigned int uIndex;
    SEntityEntry& rsEntry = AddItem(m_cItems.m_cEntries, &uIndex);
    rsEntry.m_pcShip = pcShip;
    rsEntry.m_bActive = true;
    rsEntry.m_bUnused = true;
    m_cItems.m_cEntries.MoveItem(uIndex,
                                 m_cItems.m_iFirst + m_cItems.m_iPassed);
  } else {
    for (i = 0u; i < m_cItems.m_cEntries.GetCount(); i++) {
      if (m_cItems.m_cEntries[i].m_pcShip == pcShip) {
        m_cItems.m_cEntries.Remove(i, i);
        return;
      }
    }
  }
}

// FUNCTION: AOA_2_8_0 0x4C4220
// ?Remove@CSceneEntityList@@UAE_NPAVCGameShip@@@Z
bool CSceneEntityList::Remove(CGameShip* pcShip) {
  for (unsigned int i = 0u; i < m_cItems.m_cEntries.GetCount(); i++) {
    if (m_cItems.m_cEntries[i].m_pcShip == pcShip) {
      m_cItems.m_cEntries.Remove(i, i);
      if (m_pRemovalCallback) m_pRemovalCallback(pcShip, m_pvRemovalArg);
      return true;
    }
  }
  return false;
}

#if AOA_VERSION >= AOA_2_9_2
// TEMPLATE: AOA_2_9_2 0x4C3390
// ??1?$CItemList@USEntityEntry@@@@UAE@XZ
// TEMPLATE: AOA_2_9_2 0x4C33F0
// ??_G?$CItemList@USEntityEntry@@@@UAEPAXI@Z
// TEMPLATE: AOA_2_9_2 0x4C3430
// ?Update@?$CItemList@USEntityEntry@@@@UAEXPAVCGameShip@@@Z
// TEMPLATE: AOA_2_9_2 0x4C3620
// ?Remove@?$CItemList@USEntityEntry@@@@UAE_NPAVCGameShip@@@Z
#endif
// TEMPLATE: AOA_2_8_0 0x4C4360
// ?RemoveAll@?$CItemList@USEntityEntry@@@@UAEXXZ
// TEMPLATE: AOA_2_8_0 0x455E50
// ?Add@?$CPtrDataList@V?$CLinkedView@VCAOAWorld@@@@@@QAEPAV?$CPtrDNode@V?$CLinkedView@VCAOAWorld@@@@@@PAV?$CLinkedView@VCAOAWorld@@@@ABK_N@Z
