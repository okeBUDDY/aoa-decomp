#line 2 "D:\\dv\\aoa\\Src\\DirectXCode\\DxObj.cpp"
// Direct3D objects (original: D:\dv\aoa\Src\DirectXCode\DxObj.cpp).
#include "Str.hpp"
#include "WinTypes.hpp"
#include <d3d.h>
#include "DxObj.hpp"
#include "DxImageInfo.hpp"

// GLOBAL: AOA_2_8_0 0x60784c
bool g_bHideMeshes = false;

// GLOBAL: AOA_2_8_0 0x5de2cc
int SDxObjId::s_iNextId = 1;

// FUNCTION: AOA_2_8_0 0x53b5b0
// ??0CDxObj@@QAE@XZ
// FUNCTION: AOA_2_8_0 0x53b6e0
// ??0CLifeLinker@@QAE@XZ
CDxObj::CDxObj()
{
    m_bContentCreated = false;
    m_bUseMatrix = true;
    m_bCheckDrawn = true;
    m_bHideBoxes = false;
    m_bShown = true;
    m_bHideMeshes = g_bHideMeshes;
    m_adwUnk38[0] = 0;
    m_adwUnk38[1] = 0;
    m_adwUnk38[2] = 0;
    m_adwUnk38[3] = 0;
    m_cMeshes.SetGrowBy(10);
    m_cMats.SetGrowBy(5);
    m_cUnk70.SetGrowBy(3);
    m_cUnk84.SetGrowBy(3);
    m_pcMeshMgr = NULL;
    m_pcMatMgr = NULL;
    m_pcCamMgr = NULL;
    m_pcLightMgr = NULL;
    m_pcImageMgr = NULL;
    m_pc3DSurface = NULL;
}

// FUNCTION: AOA_2_8_0 0x53b720
// ?GetKind@CDxObj@@UAEHXZ

// SYNTHETIC: AOA_2_8_0 0x53b730
// ??_GCDxObj@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x53b750
// ??1CDxObj@@UAE@XZ
CDxObj::~CDxObj()
{
    Clear();
}

// FUNCTION: AOA_2_8_0 0x53b940
// ?OnUnlink@CDxObj@@UAEXKK_N@Z
void CDxObj::OnUnlink(unsigned long dwOwnerId, unsigned long dwData, bool bLast)
{
}

// Folded with 0x53b940.
void CDxObj::OnLink(unsigned long dwOwnerId, unsigned long dwData, bool bLast)
{
}

// FUNCTION: AOA_2_8_0 0x53b950
// ?Show@CDxObj@@QAEX_N@Z
void CDxObj::Show(bool bShow)
{
    m_bShown = bShow;
    for (unsigned int i = 0; i < m_cMeshes.GetCount(); i++)
        m_cMeshes[i]->m_bObjShown = bShow;
}

// FUNCTION: AOA_2_8_0 0x53b980
// ?SetGfxObj@CDxObj@@QAEXPAVCGfxObj@@@Z
void CDxObj::SetGfxObj(CGfxObj* pcObj)
{
    Link(pcObj, ceLinkGfxObj, true);
    pcObj->SetLinkData(this, CGfxItemBase::ceLinkDxMesh);
    if (!m_bContentCreated)
    {
        Build(pcObj, true, 0);
        return;
    }
    for (unsigned int i = 0; i < m_cMeshes.GetCount(); i++)
    {
        CDxMesh* pcDxMesh = m_cMeshes[i];
        CGfxMesh* pcMesh = pcObj->FindMesh(pcDxMesh->GetName().m_pcStr);
        if (pcMesh && !pcDxMesh->IsLinked(pcMesh))
        {
            pcDxMesh->SetGfxItem(pcMesh);
            CGfxMat* pcMat = &pcMesh->m_pcActiveRenderConfig->m_cMat;
            if (pcMat)
                pcDxMesh->SetMaterial(pcMat);
        }
    }
}

// FUNCTION: AOA_2_8_0 0x53bb30
// ?RemoveMeshes@CDxObj@@QAEXXZ
void CDxObj::RemoveMeshes()
{
    CGfxObj* pcObj = (CGfxObj*)FindLink(ceLinkGfxObj);
    if (!pcObj)
        return;
    for (CGfxMeshNode* pcNode = pcObj->m_cMeshes.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
    {
        CGfxMesh* pcMesh = pcNode->m_pcItem;
        CDxMesh* pcDxMesh = (CDxMesh*)pcMesh->FindLink(CGfxItemBase::ceLinkDxMesh);
        if (pcDxMesh)
            m_pcMeshMgr->Remove(pcDxMesh, pcMesh);
    }
    m_cMeshes.Remove(-1, -1);
}

// FUNCTION: AOA_2_8_0 0x53bbe0
// ?RemoveUnk70@CDxObj@@QAEXXZ
void CDxObj::RemoveUnk70()
{
    unsigned int uCount = m_cUnk70.GetCount();
    for (unsigned int i = 0; i < uCount; i++)
    {
    }
    m_cUnk70.Remove(-1, -1);
}

// FUNCTION: AOA_2_8_0 0x53bc10
// ?RemoveUnk84@CDxObj@@QAEXXZ
void CDxObj::RemoveUnk84()
{
    unsigned int uCount = m_cUnk84.GetCount();
    for (unsigned int i = 0; i < uCount; i++)
    {
    }
    m_cUnk84.Remove(-1, -1);
}

// FUNCTION: AOA_2_8_0 0x53bc50
// ?Build@CDxObj@@QAEXPAVCGfxObj@@_NK@Z
void CDxObj::Build(CGfxObj* pcObj, bool bMaterials, DWORD dwFVF)
{
#line 301
    AOA_ASSERT(!m_bContentCreated);
    for (CGfxMeshNode* pcNode = pcObj->m_cMeshes.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
    {
        CGfxMesh* pcMesh = pcNode->m_pcItem;
        CDxMesh* pcDxMesh = AddMesh(pcMesh);
        if (pcMesh->m_cFaces.GetCount() > 0)
        {
            if (dwFVF)
            {
                pcDxMesh->SetFVF(dwFVF);
                pcDxMesh->Build(pcMesh, false);
            }
            else
                pcDxMesh->Build(pcMesh, true);
            pcDxMesh->SetGfxItem(pcMesh);
            pcDxMesh->m_bObjShown = m_bShown;
            if (bMaterials)
            {
                CGfxMat* pcMat = &pcMesh->m_pcActiveRenderConfig->m_cMat;
                if (pcMat)
                    pcDxMesh->SetMaterial(pcMat);
                CGfxMatStage* pcStage = pcMat->GetStage(0);
                if (pcStage)
                {
                    SDxImageInfo* psInfo = g_pcGfx->m_pcImageMgr->FindSize(pcStage->m_cName.m_pcStr);
                    if (psInfo)
                    {
                        int cx = psInfo->cTgaInfo.m_iWidth;
                        int cy = psInfo->cTgaInfo.m_iHeight;
                        bool bTiled = pcMesh->m_bTiled;
                        if (cx < 128 || cy < 128)
                            pcDxMesh->m_dwKind = 3;
                        else if (cx < 256 && cy < 256)
                        {
                            pcDxMesh->m_dwKind = 4;
                            bTiled = true;
                        }
                        else
                        {
                            pcDxMesh->m_dwKind = 0;
                            bTiled = true;
                        }
                        pcDxMesh->SetTexture(pcStage->m_cName.m_pcStr, bTiled);
                    }
                }
                for (unsigned int i = 1; i < pcMat->m_cStages.GetCount(); i++)
                {
                    pcStage = pcMat->GetStage(i);
                    if (pcStage && !pcStage->m_cName.IsEmpty())
                    {
                        DWORD dwImage = m_pcImageMgr->Load(pcStage->m_cName.m_pcStr, 0, 0, 0);
                        if (dwImage)
                            pcDxMesh->SetSlot(pcStage->m_iIndex, dwImage);
                    }
                }
            }
        }
    }
    m_cBoxes.RemoveAll();
    for (CGfxDummyNode* pcDummyNode = pcObj->m_cDummies.m_pcFirstNode; pcDummyNode; pcDummyNode = pcDummyNode->m_pcNext)
    {
        CGfxDummy* pcDummy = pcDummyNode->m_pcItem;
        const CStr& rcName = pcDummy->m_cName;
        CDxBox* pcBox = m_cBoxes.AddNode()->m_pcItem;
        pcBox->SetName(rcName);
        pcBox->SetGfxItem(pcDummy);
        pcBox->SetBox(&pcDummy->m_cBox, 0xff76a5b8);
    }
    m_bContentCreated = true;
}

// FUNCTION: AOA_2_8_0 0x53c0c0
// ?Draw@CDxObj@@UAEXPAUIDirect3DDevice7@@PAVCGfxObj@@K@Z
void CDxObj::Draw(IDirect3DDevice7* piDevice, CGfxObj* pcObj, DWORD dwFlags)
{
    unsigned int uObjs = pcObj ? 1 : m_cLinks.GetCount();
    if (!dwFlags)
        dwFlags = 0;
    if (uObjs == 0)
    {
        unsigned int uCount = m_cMeshes.GetCount();
        for (unsigned int i = 0; i < uCount; i++)
        {
        }
        return;
    }
    for (unsigned int i = 0; i < uObjs; i++)
    {
        D3DMATRIX sMatrix;
        CGfxObj* pcDrawn = NULL;
        if (pcObj && IsLinked(pcObj))
            pcDrawn = pcObj;
        else
        {
            CLifeLinker* pcLink = m_cLinks[i].m_pcLink;
            if (pcLink->GetLinkData(this) == CGfxItemBase::ceLinkDxMesh)
                pcDrawn = (CGfxObj*)pcLink;
        }
        if (!pcDrawn || !pcDrawn->m_bEnabled || (m_bCheckDrawn && !pcDrawn->IsDrawn()))
            continue;
        if (!m_bHideMeshes)
        {
            if (m_bUseMatrix)
                CDxMesh::ToD3DMatrix(&sMatrix, pcDrawn->m_cNode.GetMatrix());
            for (CGfxMeshNode* pcNode = pcDrawn->m_cMeshes.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
            {
                CGfxMesh* pcMesh = pcNode->m_pcItem;
                bool bDrawn = m_bCheckDrawn ? pcMesh->IsDrawn() : pcMesh->m_bEnabled;
                CDxMesh* pcDxMesh = (CDxMesh*)pcMesh->FindLink(CGfxItemBase::ceLinkDxMesh);
                if (pcDxMesh && bDrawn)
                {
                    pcDxMesh->m_bUseMatrix = m_bUseMatrix;
                    pcDxMesh->DrawPrimitive(pcMesh, piDevice, dwFlags);
                }
            }
        }
        if (!m_bHideBoxes)
        {
            CDxStageStates* pcStages = &g_pcGfx->m_c3DSurface.m_cStageStates;
            CDxRenderStates* pcStates = &g_pcGfx->m_c3DSurface.m_cRenderStates;
            pcStates->Set(D3DRENDERSTATE_LIGHTING, FALSE);
            pcStages->Set(0, D3DTSS_COLOROP, D3DTOP_SELECTARG2);
            pcStages->Set(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG2);
            for (CGfxDummyNode* pcNode = pcDrawn->m_cDummies.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
            {
                CGfxDummy* pcDummy = pcNode->m_pcItem;
                CDxBox* pcBox = (CDxBox*)pcDummy->FindLink(CGfxItemBase::ceLinkDxMesh);
                if (pcBox && pcDummy && pcDummy->IsDrawn())
                {
                    CDxMesh::ToD3DMatrix(&sMatrix, pcDummy->GetWorldMatrix());
                    piDevice->SetTransform(D3DTRANSFORMSTATE_WORLD, &sMatrix);
                    pcBox->Draw(piDevice, false);
                }
            }
            pcStates->Set(D3DRENDERSTATE_LIGHTING, TRUE);
        }
    }
}

// FUNCTION: AOA_2_8_0 0x53c350
// ??0CDxObjMgr@@QAE@XZ
CDxObjMgr::CDxObjMgr()
{
    m_pcCurrent = NULL;
    m_pc3DSurface = NULL;
}

// FUNCTION: AOA_2_8_0 0x53c370
// ??1CDxObjMgr@@QAE@XZ
CDxObjMgr::~CDxObjMgr()
{
}

// FUNCTION: AOA_2_8_0 0x53c420
// ?SetSurface@CDxObjMgr@@QAEXPAVCDx3DSurface@@@Z
void CDxObjMgr::SetSurface(CDx3DSurface* pcSurface)
{
    if (m_pc3DSurface != pcSurface)
    {
        m_pc3DSurface = pcSurface;
        for (CDxObjNode* pcNode = m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
            pcNode->m_pcItem->SetSurface(pcSurface);
    }
}

// FUNCTION: AOA_2_8_0 0x53c450
// ?RemoveUnused@CDxObjMgr@@QAEXXZ
void CDxObjMgr::RemoveUnused()
{
    CDxObjNode* pcNode = m_pcFirstNode;
    while (pcNode)
    {
        CDxObjNode* pcUnused = NULL;
        if (!pcNode->m_pcItem->FindLink(CDxObj::ceLinkGfxObj))
            pcUnused = pcNode;
        pcNode = pcNode->m_pcNext;
        RemoveNode(pcUnused);
    }
}

// FUNCTION: AOA_2_8_0 0x53c4c0
// ?Remove@CDxObjMgr@@QAEXPAVCDxObj@@@Z
void CDxObjMgr::Remove(CDxObj* pcDxObj)
{
    CDxObjNode* pcNode = m_pcFirstNode;
    while (pcNode)
    {
        CDxObjNode* pcFound = pcNode->m_pcItem == pcDxObj ? pcNode : NULL;
        pcNode = pcNode->m_pcNext;
        RemoveNode(pcFound);
    }
}

// FUNCTION: AOA_2_8_0 0x53c500
// ?OnFrame@CDxObjMgr@@QAEXK@Z
void CDxObjMgr::OnFrame(DWORD dwView)
{
    for (CDxObjNode* pcNode = m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
        pcNode->m_pcItem->OnFrame(dwView);
}

// FUNCTION: AOA_2_8_0 0x53c530
// ?RemoveAll@CDxObjMgr@@QAEXXZ
void CDxObjMgr::RemoveAll()
{
    CPtrDataList<CDxObj>::RemoveAll();
    m_pcCurrent = NULL;
}

// FUNCTION: AOA_2_8_0 0x53c5e0
// ?Find@CDxObjMgr@@QAEPAVCDxObj@@ABVCStr@@@Z
CDxObj* CDxObjMgr::Find(const CStr& rcName)
{
    CDxObjNode* pcNode = FindName(rcName);
    return pcNode ? pcNode->GetItem() : NULL;
}

// FUNCTION: AOA_2_8_0 0x53c690
// ?Add@CDxObjMgr@@QAEPAVCDxObj@@ABVCStr@@@Z
CDxObj* CDxObjMgr::Add(const CStr& rcName)
{
    CDxObj* pcDxObj = AddItem(new CDxObj, true);
    pcDxObj->SetName(rcName);
    pcDxObj->SetSurface(m_pc3DSurface);
    pcDxObj->SetCamMgr(m_pcCamMgr);
    pcDxObj->SetLightMgr(m_pcLightMgr);
    pcDxObj->SetMatMgr(m_pcMatMgr);
    pcDxObj->SetImageMgr(m_pcImageMgr);
    pcDxObj->SetMeshMgr(m_pcMeshMgr);
    return pcDxObj;
}

// FUNCTION: AOA_2_8_0 0x53c750
// ?AddRef@CDxObjMgr@@QAEPAVCDxObj@@PAVCGfxObj@@_N@Z
CDxObj* CDxObjMgr::AddRef(CGfxObj* pcObj, bool bNew)
{
    CDxObj* pcDxObj = (CDxObj*)pcObj->FindLink(CGfxItemBase::ceLinkDxMesh);
    if (pcDxObj)
    {
        g_cLog.Printf("Debug (CDxObjMgr::AddRef) GfxObj(0x%x:%s) already had DxObj(0x%x:%s) link.",
                      pcObj, pcObj->m_cName.Str(), pcDxObj, pcDxObj->m_cName.Str());
        return pcDxObj;
    }
    pcDxObj = Find(pcObj->m_cName);
    if (!pcDxObj || (pcDxObj->FindLink(CDxObj::ceLinkGfxObj) && bNew))
        pcDxObj = Add(pcObj->m_cName);
    pcDxObj->SetGfxObj(pcObj);
    return pcDxObj;
}

// FUNCTION: AOA_2_8_0 0x53c8b0
// ?Add@CDxObjMgr@@QAEXPAVCDxObj@@@Z
void CDxObjMgr::Add(CDxObj* pcDxObj)
{
    CPtrDataList<CDxObj>::Add(pcDxObj, true);
    pcDxObj->SetSurface(m_pc3DSurface);
    pcDxObj->SetCamMgr(m_pcCamMgr);
    pcDxObj->SetLightMgr(m_pcLightMgr);
    pcDxObj->SetMatMgr(m_pcMatMgr);
    pcDxObj->SetImageMgr(m_pcImageMgr);
    pcDxObj->SetMeshMgr(m_pcMeshMgr);
}

// TEMPLATE: AOA_2_8_0 0x53c910
// ?AddNode@?$CLinkIDList@VCDxBox@@I@@QAEPAV?$CLinkIDNode@VCDxBox@@I@@XZ
// TEMPLATE: AOA_2_8_0 0x53ca70
// ?Add@?$CPtrDataList@VCDxObj@@@@QAEPAV?$CPtrDNode@VCDxObj@@@@PAVCDxObj@@_N@Z
// SYNTHETIC: AOA_2_8_0 0x53cc10
// ??_G?$CPtrDNode@VCDxObj@@@@UAEPAXI@Z
// VTABLE: AOA_2_8_0 0x59f50c
// class CPtrDNode<CDxObj>
// SYNTHETIC: AOA_2_8_0 0x53cd40
// ??_G?$CLinkIDNode@VCDxBox@@I@@UAEPAXI@Z
// VTABLE: AOA_2_8_0 0x59f504
// class CLinkIDNode<CDxBox, unsigned int>
