// FLAGS: /MD /W3 /GX /O2 /Ob2 /DWIN32 /DNDEBUG /D_WINDOWS /D_AFXDLL /D_MBCS
// Vertex lists that many small sources share, one for each vertex format, drawn
// in the order of their looks (original:
// D:\dv\aoa\src\DirectXCode\DxFVFGroupMgr.cpp, 0x52e210-0x52fa2f).
#include "../AoAClientCode/StdAfx.h"
#include "../UtilCode/AoAAssert.hpp"
#include "DxFVFGroupMgr.hpp"
#include "DxQuad.hpp"

#define LIST_VERTICES 0x1000
#define LIST_INDICES  0x2800

// Lists of ids copy with memcpy from the start (compare SquadMgr.hpp).
inline CVarArray<DWORD>::CVarArray()
{
    m_uCount = 0;
    m_uFree = 0;
    m_uGrowBy = 2;
    m_pacList = NULL;
    m_bSimpleCopy = true;
}

// The exe makes the list of free blocks without an argument.
inline CIndexList<SDxFVFBlock>::CIndexList() : m_cPtrList(true)
{
    m_cPtrList.SetGrowBy(32);
    m_cFree.SetGrowBy(32);
    m_uCurrent = (unsigned int)-1;
}

// FUNCTION: 0x52e210
// FUNCTION: 0x52e240
CVarArray<SDxDrawStats> CDxFVFGroupMgr::s_cStats(true);

// FUNCTION: 0x52e290 ??0CDxFVFGroupMgr@@QAE@XZ
CDxFVFGroupMgr::CDxFVFGroupMgr()
{
    m_cGroups.SkipFirst();
    m_iGroup = 0;
}

// FUNCTION: 0x52e3a0 ??1CDxFVFGroupMgr@@QAE@XZ
// Near miss: the exe calls the last Remove of the first list, this build expands it.
CDxFVFGroupMgr::~CDxFVFGroupMgr()
{
}

// the look that is the same, made if there is none
inline SDxFVFLook* CDxFVFGroupMgr::GetLook(const SDxFVFLook& rsLook)
{
    for (SDxFVFLook* psLook = m_cLooks.GetFirst(); psLook; psLook = m_cLooks.GetNext())
        if (*psLook == rsLook)
            return psLook;
    unsigned int uLook = 0;
    psLook = m_cLooks.AddNew(&uLook);
    *psLook = rsLook;
    psLook->m_uNumber = uLook;
    return psLook;
}

// the number of the list for a vertex format, made if there is none
inline unsigned int CDxFVFGroupMgr::GetItem(DWORD dwFVF)
{
    for (SDxFVFItem* psItem = m_cItems.GetFirst(); psItem; psItem = m_cItems.GetNext())
        if (psItem->cFVF.GetContentFlags() == dwFVF)
            return m_cItems.m_uCurrent;
    unsigned int uItem = 0;
    psItem = m_cItems.AddNew(&uItem);
    psItem->cFVF.SetFVF(dwFVF);
    psItem->cFVF.AddVertices(LIST_VERTICES, false);
    psItem->cFVF.AddIndices(LIST_INDICES, false);
    return uItem;
}

// FUNCTION: 0x52e550 ?Add@CDxFVFGroupMgr@@QAEIABUSDxFVFLook@@HPAVIDxFVFSource@@@Z
unsigned int CDxFVFGroupMgr::Add(const SDxFVFLook& rsLook, int iArg, IDxFVFSource* pcSource)
{
    SDxFVFLook* psLook = GetLook(rsLook);
    unsigned int uItem = GetItem(psLook->m_dwFVF);
    SDxFVFItem* psItem = m_cItems.m_cPtrList[uItem];

    unsigned int uBlock = 0;
    SDxFVFBlock* psBlock = psItem->m_cBlocks.AddNew(&uBlock);
    psItem->m_cSort.Add(SSortItem(psLook->m_uNumber, uBlock));
    psBlock->m_uNumber = uBlock;
    psBlock->m_uLook = psLook->m_uNumber;
    psBlock->m_iUnk0c = iArg;
    psBlock->m_pcSource = pcSource;
    return uBlock;
}

// FUNCTION: 0x52e710 ??4SDxFVFLook@@QAEAAU0@ABU0@@Z
SDxFVFLook& SDxFVFLook::operator=(const SDxFVFLook& rsLook)
{
    m_uNumber = rsLook.m_uNumber;
    m_dwTexture = rsLook.m_dwTexture;
    m_dwFVF = rsLook.m_dwFVF;
    m_bUnk10 = rsLook.m_bUnk10;
    m_iGroup = rsLook.m_iGroup;
    for (int i = 0; i < ceTSSCount; i++)
        m_acStageStates[i] = rsLook.m_acStageStates[i];
    m_cStates = rsLook.m_cStates;
    return *this;
}

// whether two lists of states are the same
static inline bool SameStates(const CMeshStates& rcStates, const CMeshStates& rcOther)
{
    if (rcStates.GetCount() != rcOther.GetCount())
        return false;
    for (unsigned int i = 0; i < rcStates.GetCount(); i++)
        if (rcStates.m_pacList[i] != rcOther.m_pacList[i])
            return false;
    return true;
}

// FUNCTION: 0x52e800 ??8SDxFVFLook@@QBE_NABU0@@Z
bool SDxFVFLook::operator==(const SDxFVFLook& rsLook) const
{
    if (m_dwTexture != rsLook.m_dwTexture || m_dwFVF != rsLook.m_dwFVF || m_bUnk10 != rsLook.m_bUnk10 ||
        m_iGroup != rsLook.m_iGroup)
        return false;
    for (unsigned int i = 0; i < ceTSSCount; i++)
    {
        if (m_acStageStates[i].m_uCount != rsLook.m_acStageStates[i].m_uCount)
            return false;
        for (unsigned int j = 0; j < m_acStageStates[i].m_uCount; j++)
            if (m_acStageStates[i].m_pacList[j] != rsLook.m_acStageStates[i].m_pacList[j])
                return false;
    }
    if (m_cStates.m_uCount != rsLook.m_cStates.m_uCount)
        return false;
    for (unsigned int j = 0; j < m_cStates.m_uCount; j++)
        if (m_cStates.m_pacList[j] != rsLook.m_cStates.m_pacList[j])
            return false;
    return true;
}

// FUNCTION: 0x52e8f0 ?Remove@CDxFVFGroupMgr@@QAEXIPAVIDxFVFSource@@@Z
void CDxFVFGroupMgr::Remove(unsigned int uBlock, IDxFVFSource* pcSource)
{
    for (SDxFVFItem* psItem = m_cItems.GetFirst(); psItem; psItem = m_cItems.GetNext())
    {
        SDxFVFBlock* psBlock = psItem->m_cBlocks.IsUsed(uBlock) ? psItem->m_cBlocks.m_cPtrList[uBlock] : NULL;
        if (psBlock && (pcSource == NULL || psBlock->m_pcSource == pcSource))
        {
            for (unsigned int i = 0; i < psItem->m_cSort.GetCount(); i++)
            {
                if (psItem->m_cSort[i].m_dwData == uBlock)
                {
                    psItem->m_cSort.Remove(i, i);
                    break;
                }
            }
            psItem->m_cBlocks.Delete(uBlock);
        }
    }
}

// FUNCTION: 0x52eab0 ?AddGroup@CDxFVFGroupMgr@@QAEIXZ
unsigned int CDxFVFGroupMgr::AddGroup()
{
    unsigned int uGroup;
    m_cGroups.AddNew(&uGroup)->SetIdentity();
    return uGroup;
}

// FUNCTION: 0x52ead0 ?RemoveGroup@CDxFVFGroupMgr@@QAEXI@Z
void CDxFVFGroupMgr::RemoveGroup(unsigned int uGroup)
{
    m_cGroups.Delete(uGroup);
}

// FUNCTION: 0x52ebf0 ?SetGroupFrame@CDxFVFGroupMgr@@QAEXIPAVCMatrix@@@Z
void CDxFVFGroupMgr::SetGroupFrame(unsigned int uGroup, CMatrix* pcMatrix)
{
    CMatrix* pcGroup = m_cGroups.m_cPtrList[uGroup];
    if (pcGroup && pcMatrix)
        *pcGroup = *pcMatrix;
}

// FUNCTION: 0x52ec20 ?UpdateAndRender@CDxFVFGroupMgr@@QAEXPAUIDirect3DDevice7@@@Z
void CDxFVFGroupMgr::UpdateAndRender(IDirect3DDevice7* piDevice)
{
    WORD uVCount;
    CMatrix cIdentity(true);
    m_iGroup = 0;
    piDevice->SetTransform(D3DTRANSFORMSTATE_WORLD, (D3DMATRIX*)&cIdentity);
    s_cStats.Empty();
    for (SDxFVFItem* psFVFItem = m_cItems.GetFirst(); psFVFItem; psFVFItem = m_cItems.GetNext())
    {
        psFVFItem->m_cSort.Sort();
        unsigned int uBlocks = psFVFItem->m_cSort.GetCount();
        DWORD* pdwOrder = psFVFItem->m_cSort.m_pdwOrder;
        unsigned int u = 0;
        WORD wVertex = 0;
        WORD wIndex = 0;
        uVCount = 0;
        WORD uICount = 0;
        WORD wFirstVertex = 0;
        WORD wFirstIndex = 0;
        unsigned int uLook = 0;
        while (u < uBlocks)
        {
            SDxFVFBlock* psBlock = psFVFItem->m_cBlocks.m_cPtrList[psFVFItem->m_cSort[pdwOrder[u]].m_dwData];
            if (psBlock == NULL || psBlock->m_pcSource == NULL)
            {
                u++;
                continue;
            }
            if (u > 0 && psBlock->m_uLook != uLook)
            {
                Draw(uLook, psFVFItem, wFirstVertex, wVertex - wFirstVertex, wFirstIndex, wIndex - wFirstIndex);
                wFirstVertex = wVertex;
                wFirstIndex = wIndex;
            }
            if (psBlock->m_pcSource->Fill(&psFVFItem->cFVF, wVertex, wIndex, wVertex - wFirstVertex, &uVCount, &uICount))
            {
                wIndex += uICount;
                wVertex += uVCount;
                uLook = psBlock->m_uLook;
                u++;
            }
            else
            {
                // the list is full: draw it and start again
                Draw(psBlock->m_uLook, psFVFItem, wFirstVertex, wVertex - wFirstVertex, wFirstIndex, wIndex - wFirstIndex);
#line 193 "D:\\dv\\aoa\\src\\DirectXCode\\DxFVFGroupMgr.cpp"
                AOA_ASSERT(uVCount <= psFVFItem->cFVF.GetVertexCount());
                AOA_ASSERT(uICount <= psFVFItem->cFVF.GetIndexCount());
                wVertex = 0;
                wIndex = 0;
                uVCount = 0;
                uICount = 0;
                wFirstVertex = 0;
                wFirstIndex = 0;
            }
        }
        Draw(uLook, psFVFItem, wFirstVertex, wVertex - wFirstVertex, wFirstIndex, wIndex - wFirstIndex);
    }
}

// FUNCTION: 0x52eed0 ?Draw@CDxFVFGroupMgr@@AAEXIPAUSDxFVFItem@@GGGG@Z
void CDxFVFGroupMgr::Draw(unsigned int uLook, SDxFVFItem* psItem, WORD wFirstVertex, WORD wVertices,
                          WORD wFirstIndex, WORD wIndices)
{
    if (wVertices == 0 || wIndices == 0)
        return;
    unsigned int uStats = s_cStats.AddNew(1);
    SDxDrawStats* psStats = &s_cStats[uStats];
    psStats->Clear();
    psStats->m_dwIndices += wIndices;
    psStats->m_dwVertices += wVertices;
    IDirect3DDevice7* piDevice = g_pDx7Api->m_c3DSurface.m_pDevice;
    CMatrix cIdentity(true);
    cIdentity.SetIdentity();
    SDxFVFLook* pcCat = m_cLooks.m_cPtrList[uLook];
#line 258 "D:\\dv\\aoa\\src\\DirectXCode\\DxFVFGroupMgr.cpp"
    AOA_ASSERT(pcCat);
    if (pcCat->m_iGroup != m_iGroup)
    {
        CMatrix* pcMatrix = m_cGroups.IsUsed(pcCat->m_iGroup) ? m_cGroups.m_cPtrList[pcCat->m_iGroup] : &cIdentity;
        piDevice->SetTransform(D3DTRANSFORMSTATE_WORLD, (D3DMATRIX*)pcMatrix);
        m_iGroup = pcCat->m_iGroup;
    }
    if (pcCat->m_dwTexture != 0)
        g_pDx7Api->GetImageMgr()->SetTexture(pcCat->m_dwTexture, 0, 0);

    CDxStageStates& rcStageStates = g_pDx7Api->m_c3DSurface.m_cStageStates;
    for (unsigned int i = 0; i < SDxFVFLook::ceTSSCount; i++)
    {
        if (pcCat->m_acStageStates[i].GetCount() == 0)
        {
            psStats->m_dwStageChanges += rcStageStates.Set(i, D3DTSS_COLOROP, D3DTOP_DISABLE);
            break;
        }
        psStats->m_dwStageChanges += rcStageStates.SetAll(i, &pcCat->m_acStageStates[i], true);
    }
    CDxRenderStates& rcRenderStates = g_pDx7Api->m_c3DSurface.m_cRenderStates;
    psStats->m_dwStateChanges += rcRenderStates.SetAll(&pcCat->m_cStates, true);

    HRESULT hr = piDevice->DrawIndexedPrimitive(D3DPT_TRIANGLELIST, pcCat->m_dwFVF,
        psItem->cFVF.GetVertex(wFirstVertex), wVertices, &psItem->cFVF.m_cIndices[wFirstIndex], wIndices, 0);
    if (FAILED(hr))
        g_cLog.Printf("(CDxFVFGroupMgr::UpdateAndRender) failed to render FVF (%s)", DxErrorString(hr));
    rcRenderStates.Reset();
}

// FUNCTION: 0x52f0e0 ??1?$CIndexList@USDxFVFItem@@@@QAE@XZ
// FUNCTION: 0x52f230 ?AddNew@?$CIndexList@USDxFVFItem@@@@QAEPAUSDxFVFItem@@PAI_N@Z
// FUNCTION: 0x52f3c0 ??1?$CIndexList@USDxFVFLook@@@@QAE@XZ
// FUNCTION: 0x52f490 ?AddNew@?$CIndexList@USDxFVFLook@@@@QAEPAUSDxFVFLook@@PAI_N@Z
// FUNCTION: 0x52f5f0 ?GetNext@?$CIndexList@USDxFVFLook@@@@QAEPAUSDxFVFLook@@XZ
// FUNCTION: 0x52f620 ??1?$CIndexList@VCMatrix@@@@QAE@XZ
// FUNCTION: 0x52f6c0 ?AddNew@?$CIndexList@VCMatrix@@@@QAEPAVCMatrix@@PAI_N@Z
// FUNCTION: 0x52f7f0 ??1?$CIndexList@USDxFVFBlock@@@@QAE@XZ
// FUNCTION: 0x52f890 ?Add@?$CVarArray@USDxDrawStats@@@@QAEIIPBUSDxDrawStats@@@Z

// Compiled from headers in this file:
// FUNCTION: 0x551a00 ??0?$CSimpleVarArray@USMeshState@@@@QAE@XZ
