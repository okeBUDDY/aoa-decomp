// Vertex lists that many small sources share, one for each vertex format, drawn
// in the order of their looks (original:
// D:\dv\aoa\src\DirectXCode\DxFVFGroupMgr.cpp, 0x52E210-0x52FA2F).
#include "DxFVFGroupMgr.hpp"
#include "AoAAssert.hpp"
#include "DxQuad.hpp"
#include "Str.hpp"
#include "WinTypes.hpp"
#line 10 "D:\\dv\\aoa\\src\\DirectXCode\\DxFVFGroupMgr.cpp"

#define LIST_VERTICES 0x1000u
#define LIST_INDICES 0x2800u
#define GROUPS_STEP 32u  // how the lists grow

// Lists of ids copy with memcpy from the start (compare SquadMgr.hpp).
#if AOA_VERSION >= AOA_2_9_2
inline CVarArray<CIndexList<SDxFVFBlock>::SFree>::CVarArray() {
#else
inline CVarArray<DWORD>::CVarArray() {
#endif
  m_uCount = 0u;
  m_uFree = 0u;
  m_uGrowBy = 2u;
  m_pacList = NULL;
  m_bSimpleCopy = true;
}

// The exe makes the list of free blocks without an argument.
inline CIndexList<SDxFVFBlock>::CIndexList() : m_cPtrList(true) {
  m_cPtrList.SetGrowBy(GROUPS_STEP);
  m_cFree.SetGrowBy(GROUPS_STEP);
  m_uCurrent = (unsigned int)-1;
#if AOA_VERSION >= AOA_2_8_2
  SkipFirst(false);
#endif
}

// SYNTHETIC: AOA_2_8_0 0x52E210
// $E
// SYNTHETIC: AOA_2_8_0 0x52E240
// $E
// SYNTHETIC: AOA_2_9_2 0x56EEB0
// $E
// SYNTHETIC: AOA_2_9_2 0x56EEF0
// $E
// GLOBAL: AOA_2_8_0 0x607828
CVarArray<SDxDrawStats> SDxDrawStats::s_cStats(true);

#if AOA_VERSION >= AOA_2_9_2
// SYNTHETIC: AOA_2_9_2 0x56EFD0
// ??_GIDxFVFSource@@UAEPAXI@Z
// FUNCTION: AOA_2_9_2 0x56EF50
// ??1IDxFVFSource@@UAE@XZ
IDxFVFSource::~IDxFVFSource() {
  if (m_cOwner.Get()) m_cOwner->Remove(m_uBlock, this);
}
#endif

// FUNCTION: AOA_2_8_0 0x52E290
// ??0CDxFVFGroupMgr@@QAE@XZ
CDxFVFGroupMgr::CDxFVFGroupMgr() {
  m_cGroups.SkipFirst();
  m_iGroup = 0;
}

// FUNCTION: AOA_2_8_0 0x52E3A0
// ??1CDxFVFGroupMgr@@QAE@XZ
CDxFVFGroupMgr::~CDxFVFGroupMgr() {}

// the look that is the same, made if there is none
#if AOA_VERSION >= AOA_2_9_2
// FUNCTION: AOA_2_9_2 0x56F300
// ?GetLook@CDxFVFGroupMgr@@AAEPAUSDxFVFLook@@ABU2@_N@Z
SDxFVFLook* CDxFVFGroupMgr::GetLook(const SDxFVFLook& rsLook, bool bAdd) {
#else
inline SDxFVFLook* CDxFVFGroupMgr::GetLook(const SDxFVFLook& rsLook) {
#endif
  for (SDxFVFLook* psLook = m_cLooks.GetFirst(); psLook;
       psLook = m_cLooks.GetNext())
    if (*psLook == rsLook) return psLook;
  unsigned int uLook = 0u;
  psLook = m_cLooks.AddNew(&uLook);
  *psLook = rsLook;
  psLook->m_uNumber = uLook;
  return psLook;
}

// the number of the list for a vertex format, made if there is none
#if AOA_VERSION >= AOA_2_9_2
// FUNCTION: AOA_2_9_2 0x56F530
// ?GetItemNumber@CDxFVFGroupMgr@@AAEIK_N@Z
unsigned int CDxFVFGroupMgr::GetItemNumber(DWORD dwFVF, bool bAdd) {
#else
inline unsigned int CDxFVFGroupMgr::GetItemNumber(DWORD dwFVF) {
#endif
  for (SDxFVFItem* psItem = m_cItems.GetFirst(); psItem;
       psItem = m_cItems.GetNext())
    if (psItem->cFVF.GetContentFlags() == dwFVF) return m_cItems.m_uCurrent;
  unsigned int uItem = 0u;
  psItem = m_cItems.AddNew(&uItem);
  psItem->cFVF.SetFVF(dwFVF);
  psItem->cFVF.AddVertices(LIST_VERTICES, false);
  psItem->cFVF.AddIndices(LIST_INDICES, false);
  return uItem;
}

// FUNCTION: AOA_2_8_0 0x52E550
// ?Add@CDxFVFGroupMgr@@QAEIABUSDxFVFLook@@HPAVIDxFVFSource@@@Z
unsigned int CDxFVFGroupMgr::Add(const SDxFVFLook& rsLook, int iUnused,
                                 IDxFVFSource* pcSource) {
#if AOA_VERSION >= AOA_2_9_2
  SDxFVFLook* psLook = GetLook(rsLook, true);
  unsigned int uItem = GetItemNumber(psLook->m_dwFVF, true);
#else
  SDxFVFLook* psLook = GetLook(rsLook);
  unsigned int uItem = GetItemNumber(psLook->m_dwFVF);
#endif
  SDxFVFItem* psItem = m_cItems.m_cPtrList[uItem];

  unsigned int uBlock = 0u;
  SDxFVFBlock* psBlock = psItem->m_cBlocks.AddNew(&uBlock);
  psItem->m_cSort.Add(SSortItem(psLook->m_uNumber, uBlock));
  psBlock->m_uNumber = uBlock;
  psBlock->m_uLook = psLook->m_uNumber;
  psBlock->m_iUnused = iUnused;
  psBlock->m_pcSource = pcSource;
#if AOA_VERSION >= AOA_2_9_2
  if (pcSource) psBlock->m_pcSource->m_cOwner = this;
#endif
  return uBlock;
}

#if AOA_VERSION >= AOA_2_9_2
// FUNCTION: AOA_2_9_2 0x5706B0
// ??1SDxFVFItem@@QAE@XZ
#endif

#if AOA_VERSION < AOA_2_9_2
// FUNCTION: AOA_2_8_0 0x52E710
// ??4SDxFVFLook@@QAEAAU0@ABU0@@Z
SDxFVFLook& SDxFVFLook::operator=(const SDxFVFLook& rsLook) {
  m_uNumber = rsLook.m_uNumber;
  m_dwTexture = rsLook.m_dwTexture;
  m_dwFVF = rsLook.m_dwFVF;
  m_bUnusedSwitch = rsLook.m_bUnusedSwitch;
  m_iGroup = rsLook.m_iGroup;
  for (int i = 0; i < ceTSSCount; i++)
    m_acStageStates[i] = rsLook.m_acStageStates[i];
  m_cStates = rsLook.m_cStates;
  return *this;
}

// FUNCTION: AOA_2_8_0 0x52E800
// ??8SDxFVFLook@@QBE_NABU0@@Z
bool SDxFVFLook::operator==(const SDxFVFLook& rsLook) const {
  if (m_dwTexture != rsLook.m_dwTexture || m_dwFVF != rsLook.m_dwFVF ||
      m_bUnusedSwitch != rsLook.m_bUnusedSwitch || m_iGroup != rsLook.m_iGroup)
    return false;
  for (unsigned int i = 0u; i < ceTSSCount; i++) {
    if (m_acStageStates[i].m_uCount != rsLook.m_acStageStates[i].m_uCount)
      return false;
    for (unsigned int j = 0u; j < m_acStageStates[i].m_uCount; j++)
      if (m_acStageStates[i].m_pacList[j] !=
          rsLook.m_acStageStates[i].m_pacList[j])
        return false;
  }
  if (m_cStates.m_uCount != rsLook.m_cStates.m_uCount) return false;
  for (unsigned int j = 0u; j < m_cStates.m_uCount; j++)
    if (m_cStates.m_pacList[j] != rsLook.m_cStates.m_pacList[j]) return false;
  return true;
}
#endif

// FUNCTION: AOA_2_8_0 0x52E8F0
// ?Remove@CDxFVFGroupMgr@@QAEXIPAVIDxFVFSource@@@Z
void CDxFVFGroupMgr::Remove(unsigned int uBlock, IDxFVFSource* pcSource) {
  for (SDxFVFItem* psItem = m_cItems.GetFirst(); psItem;
       psItem = m_cItems.GetNext()) {
    SDxFVFBlock* psBlock = psItem->m_cBlocks.IsUsed(uBlock)
                               ? psItem->m_cBlocks.m_cPtrList[uBlock]
                               : NULL;
    if (psBlock && (pcSource == NULL || psBlock->m_pcSource == pcSource)) {
      for (unsigned int i = 0u; i < psItem->m_cSort.GetCount(); i++) {
        if (psItem->m_cSort[i].m_dwData == uBlock) {
          psItem->m_cSort.Remove(i, i);
          break;
        }
      }
      psItem->m_cBlocks.Delete(uBlock);
    }
  }
}

// FUNCTION: AOA_2_8_0 0x52EAB0
// ?AddGroup@CDxFVFGroupMgr@@QAEIXZ
unsigned int CDxFVFGroupMgr::AddGroup() {
  unsigned int uGroup;
  m_cGroups.AddNew(&uGroup)->SetIdentity();
  return uGroup;
}

// FUNCTION: AOA_2_8_0 0x52EAD0
// ?RemoveGroup@CDxFVFGroupMgr@@QAEXI@Z
void CDxFVFGroupMgr::RemoveGroup(unsigned int uGroup) {
  m_cGroups.Delete(uGroup);
}

// FUNCTION: AOA_2_8_0 0x52EBF0
// ?SetGroupFrame@CDxFVFGroupMgr@@QAEXIPAVCMatrix@@@Z
void CDxFVFGroupMgr::SetGroupFrame(unsigned int uGroup, CMatrix* pcMatrix) {
  CMatrix* pcGroup = m_cGroups.m_cPtrList[uGroup];
  if (pcGroup && pcMatrix) *pcGroup = *pcMatrix;
}

// Copies the blocks into the list of their vertex format, sorted, and draws
// those that look the same together.
// FUNCTION: AOA_2_8_0 0x52EC20
// ?UpdateAndRender@CDxFVFGroupMgr@@QAEXPAUIDirect3DDevice7@@@Z
void CDxFVFGroupMgr::UpdateAndRender(IDirect3DDevice7* piDevice) {
  WORD uVCount;
  CMatrix cIdentity(true);
  m_iGroup = 0;
  piDevice->SetTransform(D3DTRANSFORMSTATE_WORLD, (D3DMATRIX*)&cIdentity);
  SDxDrawStats::s_cStats.Empty();
  for (SDxFVFItem* psFVFItem = m_cItems.GetFirst(); psFVFItem;
       psFVFItem = m_cItems.GetNext()) {
    psFVFItem->m_cSort.Sort();
    unsigned int uBlocks = psFVFItem->m_cSort.GetCount();
    DWORD* pdwOrder = psFVFItem->m_cSort.m_pdwOrder;
    unsigned int uBlock = 0u;
    WORD wIndex = 0u;
    WORD wVertex = 0u;
    uVCount = 0u;
    WORD uICount = 0u;
    WORD wFirstVertex = 0u;
    WORD wFirstIndex = 0u;
    unsigned int uLook = 0u;
    while (uBlock < uBlocks) {
      SDxFVFBlock* psBlock =
          psFVFItem->m_cBlocks
              .m_cPtrList[psFVFItem->m_cSort[pdwOrder[uBlock]].m_dwData];
      if (psBlock == NULL || psBlock->m_pcSource == NULL) {
        uBlock++;
        continue;
      }
      if (uBlock > 0u && psBlock->m_uLook != uLook) {
        Draw(uLook, psFVFItem, wFirstVertex, wVertex - wFirstVertex,
             wFirstIndex, wIndex - wFirstIndex);
        wFirstVertex = wVertex;
        wFirstIndex = wIndex;
      }
      if (psBlock->m_pcSource->Fill(&psFVFItem->cFVF, wVertex, wIndex,
                                    wVertex - wFirstVertex, &uVCount,
                                    &uICount)) {
        wIndex += uICount;
        wVertex += uVCount;
        uLook = psBlock->m_uLook;
        uBlock++;
      } else {
        // the list is full: draw it and start again
        Draw(psBlock->m_uLook, psFVFItem, wFirstVertex, wVertex - wFirstVertex,
             wFirstIndex, wIndex - wFirstIndex);
#line 193
        AOA_ASSERT(uVCount <= psFVFItem->cFVF.GetVertexCount());
        AOA_ASSERT(uICount <= psFVFItem->cFVF.GetIndexCount());
        wVertex = 0u;
        wIndex = 0u;
        uVCount = 0u;
        uICount = 0u;
        wFirstVertex = 0u;
        wFirstIndex = 0u;
      }
    }
    Draw(uLook, psFVFItem, wFirstVertex, wVertex - wFirstVertex, wFirstIndex,
         wIndex - wFirstIndex);
  }
}

// Draws a stretch of the list with the place, texture and states of a look.
// FUNCTION: AOA_2_8_0 0x52EED0
// ?Draw@CDxFVFGroupMgr@@AAEXIPAUSDxFVFItem@@GGGG@Z
void CDxFVFGroupMgr::Draw(unsigned int uLook, SDxFVFItem* psItem,
                          WORD wFirstVertex, WORD wVertices, WORD wFirstIndex,
                          WORD wIndices) {
  if (wVertices == 0u || wIndices == 0u) return;
  // count what is drawn
  SDxDrawStats* psStats = &SDxDrawStats::s_cStats.AddNewItem(NULL);
  psStats->Clear();
  psStats->m_dwIndices += wIndices;
  psStats->m_dwVertices += wVertices;
  IDirect3DDevice7* piDevice = g_pcGfx->m_c3DSurface.m_piDevice;
  CMatrix cIdentity(true);
  cIdentity.SetIdentity();
  SDxFVFLook* pcCat = m_cLooks.m_cPtrList[uLook];
#line 258
  AOA_ASSERT(pcCat);
  // its place, only when it is another one than before
  if (pcCat->m_iGroup != m_iGroup) {
    CMatrix* pcMatrix = m_cGroups.IsUsed(pcCat->m_iGroup)
                            ? m_cGroups.m_cPtrList[pcCat->m_iGroup]
                            : &cIdentity;
    piDevice->SetTransform(D3DTRANSFORMSTATE_WORLD, (D3DMATRIX*)pcMatrix);
    m_iGroup = pcCat->m_iGroup;
  }
  if (pcCat->m_dwTexture != 0u)
    g_pcGfx->GetImageMgr()->SetCurrentTexture(pcCat->m_dwTexture, 0, 0);

  // its states for the texture stages; the first without any is the last
  CDxStageStates& rcStageStates = g_pcGfx->m_c3DSurface.m_cStageStates;
  for (unsigned int i = 0u; i < SDxFVFLook::ceTSSCount; i++) {
    if (pcCat->m_acStageStates[i].GetCount() == 0u) {
      psStats->m_dwStageChanges +=
          rcStageStates.Set(i, D3DTSS_COLOROP, D3DTOP_DISABLE);
      break;
    }
    psStats->m_dwStageChanges +=
        rcStageStates.SetAll(i, &pcCat->m_acStageStates[i], true);
  }
  CDxRenderStates& rcRenderStates = g_pcGfx->m_c3DSurface.m_cRenderStates;
  psStats->m_dwStateChanges += rcRenderStates.SetAll(&pcCat->m_cStates, true);

  HRESULT hr = piDevice->DrawIndexedPrimitive(
      D3DPT_TRIANGLELIST, pcCat->m_dwFVF, psItem->cFVF.GetVertex(wFirstVertex),
      wVertices, &psItem->cFVF.m_cIndices[wFirstIndex], wIndices, 0u);
  if (FAILED(hr))
    g_cLog.Printf("(CDxFVFGroupMgr::UpdateAndRender) failed to render FVF (%s)",
                  DxErrorString(hr));
  rcRenderStates.Reset();
}

// TEMPLATE: AOA_2_8_2 0x530BF0
// ?SkipFirst@?$CIndexList@USDxFVFLook@@@@QAEX_N@Z
// TEMPLATE: AOA_2_8_0 0x52F0E0
// ??1?$CIndexList@USDxFVFItem@@@@QAE@XZ
// TEMPLATE: AOA_2_8_0 0x52F230
// ?AddNew@?$CIndexList@USDxFVFItem@@@@QAEPAUSDxFVFItem@@PAI_N@Z
// TEMPLATE: AOA_2_8_0 0x52F3C0
// ??1?$CIndexList@USDxFVFLook@@@@QAE@XZ
// TEMPLATE: AOA_2_8_0 0x52F490
// ?AddNew@?$CIndexList@USDxFVFLook@@@@QAEPAUSDxFVFLook@@PAI_N@Z
// TEMPLATE: AOA_2_8_0 0x52F5F0
// ?GetNext@?$CIndexList@USDxFVFLook@@@@QAEPAUSDxFVFLook@@XZ
// TEMPLATE: AOA_2_8_0 0x52F620
// ??1?$CIndexList@VCMatrix@@@@QAE@XZ
// TEMPLATE: AOA_2_8_0 0x52F6C0
// ?AddNew@?$CIndexList@VCMatrix@@@@QAEPAVCMatrix@@PAI_N@Z
// TEMPLATE: AOA_2_8_0 0x52F7F0
// ??1?$CIndexList@USDxFVFBlock@@@@QAE@XZ
// TEMPLATE: AOA_2_8_0 0x52F890
// ?Add@?$CVarArray@USDxDrawStats@@@@QAEIIPBUSDxDrawStats@@@Z

// Compiled from headers in this file:
// TEMPLATE: AOA_2_8_0 0x551A00
// ??0?$CSimpleVarArray@USMeshState@@@@QAE@XZ

// only in 2.9.2 at a place of their own
// SYNTHETIC: AOA_2_9_2 0x56F130
// ??_GCDxFVFGroupMgr@@UAEPAXI@Z
// TEMPLATE: AOA_2_9_2 0x5704B0
// ?SkipFirst@?$CIndexList@USDxFVFBlock@@@@QAEX_N@Z
// SYNTHETIC: AOA_2_9_2 0x570690
// ??_GSDxFVFLook@@QAEPAXI@Z
// FUNCTION: AOA_2_9_2 0x5707D0
// ??1SDxFVFLook@@QAE@XZ
// TEMPLATE: AOA_2_9_2 0x570880
// ?Add@?$CVarArray@PAUSDxFVFBlock@@@@QAEIIPBQAUSDxFVFBlock@@@Z
// TEMPLATE: AOA_2_9_2 0x570AF0
// ?DeleteFree@?$CIndexList@USDxFVFBlock@@@@QAEXXZ
// TEMPLATE: AOA_2_9_2 0x570B30
// ?Add@?$CVarArray@USFree@?$CIndexList@USDxFVFBlock@@@@@@QAEIIPBUSFree@?$CIndexList@USDxFVFBlock@@@@@Z

// only in 2.9.2 at a place of their own
// FUNCTION: AOA_2_9_2 0x56F150
// ??1CDxFVFGroupMgr@@UAE@XZ
// TEMPLATE: AOA_2_9_2 0x570840
// ?DeleteFree@?$CIndexList@USDxFVFItem@@@@QAEXXZ
// FUNCTION: AOA_2_9_2 0x570AE0
// ??1CRefCounted@@UAE@XZ
