// Direct3D objects (original: D:\dv\aoa\Src\DirectXCode\DxObj.cpp).
#include "DxObj.hpp"
#include <d3d.h>
#include "DxImageInfo.hpp"
#if AOA_VERSION >= AOA_2_9_2
#include "GfxObj.hpp"
#endif
#include "Str.hpp"
#include "WinTypes.hpp"
#line 125 "D:\\dv\\aoa\\Src\\DirectXCode\\DxObj.cpp"

#define SMALL_SKIN_SIZE 128
#define MEDIUM_SKIN_SIZE 256
#define MESHES_STEP 10u  // how the lists grow
#define MATERIALS_STEP 5u
#define CAMERAS_STEP 3u
#define LIGHTS_STEP 3u
#define OBJECT_DUMMY_COLOR 0xFF76A5B8u
// on the screen, of a mesh for the nearest view
#define NEAREST_MAX_SIZE 2048.0f

// GLOBAL: AOA_2_8_0 0x60784C
bool g_bHideMeshes = false;

// GLOBAL: AOA_2_8_0 0x5DE2CC
int SDxObjId::s_iNextId = 1;

// FUNCTION: AOA_2_8_0 0x53B5B0
// ??0CDxObj@@QAE@XZ
// FUNCTION: AOA_2_8_0 0x53B6E0
// ??0CLifeLinker@@QAE@XZ
CDxObj::CDxObj() {
  m_bContentCreated = false;
  m_bUseMatrix = true;
  m_bCheckDrawn = true;
  m_bHideBoxes = false;
  m_bShown = true;
  m_bHideMeshes = g_bHideMeshes;
  m_adwUnused[0] = 0u;
  m_adwUnused[1] = 0u;
  m_adwUnused[2] = 0u;
  m_adwUnused[3] = 0u;
  m_cMeshes.SetGrowBy(MESHES_STEP);
  m_cMats.SetGrowBy(MATERIALS_STEP);
  m_cCams.SetGrowBy(CAMERAS_STEP);
  m_cLights.SetGrowBy(LIGHTS_STEP);
  m_pcMeshMgr = NULL;
  m_pcMatMgr = NULL;
  m_pcCamMgr = NULL;
  m_pcLightMgr = NULL;
  m_pcImageMgr = NULL;
  m_pc3DSurface = NULL;
}

// FUNCTION: AOA_2_8_0 0x53B720
// ?GetKind@CDxObj@@UAEHXZ

// SYNTHETIC: AOA_2_8_0 0x53B730
// ??_GCDxObj@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x53B750
// ??1CDxObj@@UAE@XZ
CDxObj::~CDxObj() { Clear(); }

// FUNCTION: AOA_2_8_0 0x53B940
// ?OnUnlink@CDxObj@@UAEXKK_N@Z
void CDxObj::OnUnlink(unsigned long dwOwnerId, unsigned long dwData,
                      bool bByPartner) {}

// Folded with 0x53B940.
void CDxObj::OnLink(unsigned long dwOwnerId, unsigned long dwData,
                    bool bByPartner) {}

#if AOA_VERSION >= AOA_2_9_2
// FUNCTION: AOA_2_9_2 0x568650
// ?SetSurface@CDxObj@@QAEXPAVCDx3DSurface@@@Z
void CDxObj::SetSurface(CDx3DSurface* pcSurface) {
  if (m_pc3DSurface != pcSurface) m_pc3DSurface = pcSurface;
}

// FUNCTION: AOA_2_9_2 0x568670
// ?Clear@CDxObj@@QAEXXZ
void CDxObj::Clear() {
  RemoveMats();
  RemoveCams();
  RemoveLights();
  RemoveMeshes();
  m_bContentCreated = false;
}
#endif

// FUNCTION: AOA_2_8_0 0x53B950
// ?Show@CDxObj@@QAEX_N@Z
void CDxObj::Show(bool bShow) {
  m_bShown = bShow;
  for (unsigned int i = 0u; i < m_cMeshes.GetCount(); i++)
    m_cMeshes[i]->m_bObjShown = bShow;
}

// FUNCTION: AOA_2_8_0 0x53B980
// ?SetGfxObj@CDxObj@@QAEXPAVCGfxObj@@@Z
void CDxObj::SetGfxObj(CGfxObj* pcObj) {
  Link(pcObj, ceLinkGfxObj, true);
  pcObj->SetLinkData(this, CGfxItemBase::ceLinkDxMesh);
  if (!m_bContentCreated) {
    Build(pcObj, true, 0u);
    return;
  }
  for (unsigned int i = 0u; i < m_cMeshes.GetCount(); i++) {
    CDxMesh* pcDxMesh = m_cMeshes[i];
    CGfxMesh* pcMesh = pcObj->FindMesh(pcDxMesh->GetName().m_pcStr);
    if (pcMesh && !pcDxMesh->IsLinked(pcMesh)) {
      pcDxMesh->SetGfxItem(pcMesh);
      CGfxMat* pcMat = &pcMesh->m_pcActiveRenderConfig->m_cMat;
      if (pcMat) pcDxMesh->SetMaterial(pcMat);
    }
  }
}

#if AOA_VERSION >= AOA_2_9_2
// FUNCTION: AOA_2_9_2 0x568830
// ?AddMesh@CDxObj@@QAEPAVCDxMesh@@ABVCStr@@@Z
CDxMesh* CDxObj::AddMesh(const CStr& rcName) {
  CDxMesh* pcDxMesh;
  if (rcName.IsEmpty())
    pcDxMesh = m_pcMeshMgr->Add();
  else
    pcDxMesh = m_pcMeshMgr->Add(rcName, false);
  m_cMeshes.Add(pcDxMesh);
  return pcDxMesh;
}

// FUNCTION: AOA_2_9_2 0x568900
// ?AddBox@CDxObj@@QAEPAVCDxBox@@ABVCStr@@@Z
CDxBox* CDxObj::AddBox(const CStr& rcName) {
  CDxBox* pcBox = m_cBoxes.AddNode()->m_pcItem;
  pcBox->SetName(rcName);
  return pcBox;
}
#endif

// FUNCTION: AOA_2_8_0 0x53BB30
// ?RemoveMeshes@CDxObj@@QAEXXZ
void CDxObj::RemoveMeshes() {
  CGfxObj* pcObj = (CGfxObj*)GetLinkByData(ceLinkGfxObj);
  if (!pcObj) return;
  for (CGfxMeshNode* pcNode = pcObj->m_cMeshes.m_pcFirstNode; pcNode;
       pcNode = pcNode->m_pcNext) {
    CGfxMesh* pcMesh = pcNode->m_pcItem;
    CDxMesh* pcDxMesh =
        (CDxMesh*)pcMesh->GetLinkByData(CGfxItemBase::ceLinkDxMesh);
    if (pcDxMesh) m_pcMeshMgr->Remove(pcDxMesh, pcMesh);
  }
  m_cMeshes.Remove(-1, -1);
}

#if AOA_VERSION >= AOA_2_9_2
// FUNCTION: AOA_2_9_2 0x5689F0
// ?RemoveMats@CDxObj@@QAEXXZ
void CDxObj::RemoveMats() {
  for (int i = 0, iCount = m_cMats.GetCount(); i < iCount; i++)
    m_pcMatMgr->Remove(m_cMats[i]);
  m_cMats.RemoveAll();
}
#endif

// FUNCTION: AOA_2_8_0 0x53BBE0
// ?RemoveCams@CDxObj@@QAEXXZ
void CDxObj::RemoveCams() {
  unsigned int uCount = m_cCams.GetCount();
  for (unsigned int i = 0u; i < uCount; i++) {
  }
  m_cCams.Remove(-1, -1);
}

// FUNCTION: AOA_2_8_0 0x53BC10
// ?RemoveLights@CDxObj@@QAEXXZ
void CDxObj::RemoveLights() {
  unsigned int uCount = m_cLights.GetCount();
  for (unsigned int i = 0u; i < uCount; i++) {
  }
  m_cLights.Remove(-1, -1);
}

// FUNCTION: AOA_2_8_0 0x53BC50
// ?Build@CDxObj@@QAEXPAVCGfxObj@@_NK@Z
void CDxObj::Build(CGfxObj* pcObj, bool bMaterials, DWORD dwFVF) {
  AOA_ASSERT(!m_bContentCreated);
  for (CGfxMeshNode* pcNode = pcObj->m_cMeshes.m_pcFirstNode; pcNode;
       pcNode = pcNode->m_pcNext) {
    CGfxMesh* pcMesh = pcNode->m_pcItem;
#if AOA_VERSION >= AOA_2_9_2
    CDxMesh* pcDxMesh = AddMesh(pcMesh->m_cName);
#else
    CDxMesh* pcDxMesh = AddMesh(pcMesh);
#endif
    if (pcMesh->m_cFaces.GetCount() > 0u) {
      if (dwFVF) {
        pcDxMesh->SetFVF(dwFVF);
        pcDxMesh->Build(pcMesh, false);
      } else
        pcDxMesh->Build(pcMesh, true);
      pcDxMesh->SetGfxItem(pcMesh);
      pcDxMesh->m_bObjShown = m_bShown;
      if (bMaterials) {
        // the material and the textures of its stages
        CGfxMat* pcMat = &pcMesh->m_pcActiveRenderConfig->m_cMat;
        if (pcMat) pcDxMesh->SetMaterial(pcMat);
        CGfxMatStage* pcStage = pcMat->GetStage(0u);
        if (pcStage) {
#if AOA_VERSION >= AOA_2_9_2
          SDxImageInfo* psInfo =
              g_pcGfx->GetImageMgr()->GetImageInfo(pcStage->GetImageName());
#else
          SDxImageInfo* psInfo =
              g_pcGfx->m_pcImageMgr->GetImageInfo(pcStage->m_cName.m_pcStr);
#endif
          if (psInfo) {
            // small pictures share a texture
            int cx = psInfo->cTgaInfo.m_iWidth;
            int cy = psInfo->cTgaInfo.m_iHeight;
#if AOA_VERSION >= AOA_2_9_2
            if (cx < SMALL_SKIN_SIZE || cy < SMALL_SKIN_SIZE)
              pcDxMesh->m_dwKind = DXPAGE_SMALL_SKIN;
            else if (cx < MEDIUM_SKIN_SIZE && cy < MEDIUM_SKIN_SIZE)
              pcDxMesh->m_dwKind = DXPAGE_MEDIUM_SKIN;
            else
              pcDxMesh->m_dwKind = DXPAGE_PICTURE;
            pcDxMesh->SetTexture(pcStage->m_cName.m_pcStr, true);
#else
            bool bTiled = pcMesh->m_bTiled;
            if (cx < SMALL_SKIN_SIZE || cy < SMALL_SKIN_SIZE)
              pcDxMesh->m_dwKind = DXPAGE_SMALL_SKIN;
            else if (cx < MEDIUM_SKIN_SIZE && cy < MEDIUM_SKIN_SIZE) {
              pcDxMesh->m_dwKind = DXPAGE_MEDIUM_SKIN;
              bTiled = true;
            } else {
              pcDxMesh->m_dwKind = DXPAGE_PICTURE;
              bTiled = true;
            }
            pcDxMesh->SetTexture(pcStage->m_cName.m_pcStr, bTiled);
#endif
          }
        }
        for (unsigned int i = 1u; i < pcMat->m_cStages.GetCount(); i++) {
          pcStage = pcMat->GetStage(i);
          if (pcStage && !pcStage->m_cName.IsEmpty()) {
            DWORD dwImage = m_pcImageMgr->Load(pcStage->m_cName.m_pcStr, false,
                                               false, false);
            if (dwImage) pcDxMesh->SetSlot(pcStage->m_uIndex, dwImage);
          }
        }
      }
    }
  }
  // a box of lines for each dummy
  m_cBoxes.RemoveAll();
  for (CGfxDummyNode* pcDummyNode = pcObj->m_cDummies.m_pcFirstNode;
       pcDummyNode; pcDummyNode = pcDummyNode->m_pcNext) {
    CGfxDummy* pcDummy = pcDummyNode->m_pcItem;
#if AOA_VERSION >= AOA_2_9_2
    CDxBox* pcBox = AddBox(pcDummy->m_cName);
#else
    const CStr& rcName = pcDummy->m_cName;
    CDxBox* pcBox = m_cBoxes.AddNode()->m_pcItem;
    pcBox->SetName(rcName);
#endif
    pcBox->SetGfxItem(pcDummy);
    pcBox->SetBox(&pcDummy->m_cBox, OBJECT_DUMMY_COLOR);
  }
  m_bContentCreated = true;
}

// FUNCTION: AOA_2_8_0 0x53C0C0
// ?Draw@CDxObj@@UAEXPAUIDirect3DDevice7@@PAVCGfxObj@@K@Z
void CDxObj::Draw(IDirect3DDevice7* piDevice, CGfxObj* pcObj, DWORD dwFlags) {
  unsigned int uObjs = pcObj ? 1u : m_cLinks.GetCount();
  if (!dwFlags) dwFlags = 0u;
  // (this loop does nothing)
  if (uObjs == 0u) {
    unsigned int uCount = m_cMeshes.GetCount();
    for (unsigned int i = 0u; i < uCount; i++) {
    }
    return;
  }
  // one object, or all that look like this one
  for (unsigned int i = 0u; i < uObjs; i++) {
    D3DMATRIX sMatrix;
    CGfxObj* pcDrawn = NULL;
    if (pcObj && IsLinked(pcObj))
      pcDrawn = pcObj;
    else {
      CLifeLinker* pcLink = m_cLinks[i].m_pcLink;
      if (pcLink->GetLinkData(this) == CGfxItemBase::ceLinkDxMesh)
        pcDrawn = (CGfxObj*)pcLink;
    }
    if (!pcDrawn || !pcDrawn->m_bEnabled ||
        (m_bCheckDrawn && !pcDrawn->IsDrawn()))
      continue;
    // its meshes
    if (!m_bHideMeshes) {
      if (m_bUseMatrix)
        CDxMesh::ToD3DMatrix(&sMatrix, pcDrawn->m_cNode.GetMatrix());
      for (CGfxMeshNode* pcNode = pcDrawn->m_cMeshes.m_pcFirstNode; pcNode;
           pcNode = pcNode->m_pcNext) {
        CGfxMesh* pcMesh = pcNode->m_pcItem;
#if AOA_VERSION >= AOA_2_9_2
        bool bDrawn = m_bCheckDrawn ? pcMesh->IsDrawn() : pcMesh->IsEnabled();
#else
        bool bDrawn = m_bCheckDrawn ? pcMesh->IsDrawn() : pcMesh->m_bEnabled;
#endif
        CDxMesh* pcDxMesh =
            (CDxMesh*)pcMesh->GetLinkByData(CGfxItemBase::ceLinkDxMesh);
#if AOA_VERSION >= AOA_2_9_2
        // without that question only the mesh for the nearest view is drawn
        if (!m_bCheckDrawn) {
          bool bNearest = pcMesh->m_fMaxSize > NEAREST_MAX_SIZE;
          bDrawn &= bNearest;
        }
#endif
        if (pcDxMesh && bDrawn) {
          pcDxMesh->m_bUseMatrix = m_bUseMatrix;
          pcDxMesh->DrawPrimitive(pcMesh, piDevice, dwFlags);
        }
      }
    }
    // the boxes of its dummies, in plain colors
    if (!m_bHideBoxes) {
      CDxStageStates* pcStages = &g_pcGfx->m_c3DSurface.m_cStageStates;
      CDxRenderStates* pcStates = &g_pcGfx->m_c3DSurface.m_cRenderStates;
      pcStates->Set(D3DRENDERSTATE_LIGHTING, FALSE);
      pcStages->Set(0u, D3DTSS_COLOROP, D3DTOP_SELECTARG2);
      pcStages->Set(0u, D3DTSS_ALPHAOP, D3DTOP_SELECTARG2);
      for (CGfxDummyNode* pcNode = pcDrawn->m_cDummies.m_pcFirstNode; pcNode;
           pcNode = pcNode->m_pcNext) {
        CGfxDummy* pcDummy = pcNode->m_pcItem;
        CDxBox* pcBox =
            (CDxBox*)pcDummy->GetLinkByData(CGfxItemBase::ceLinkDxMesh);
        if (pcBox && pcDummy && pcDummy->IsDrawn()) {
          CDxMesh::ToD3DMatrix(&sMatrix, pcDummy->GetWorldMatrix());
          piDevice->SetTransform(D3DTRANSFORMSTATE_WORLD, &sMatrix);
          pcBox->Draw(piDevice, false);
        }
      }
      pcStates->Set(D3DRENDERSTATE_LIGHTING, TRUE);
    }
  }
}

// FUNCTION: AOA_2_8_0 0x53C350
// ??0CDxObjMgr@@QAE@XZ
CDxObjMgr::CDxObjMgr() {
  m_pcCurrent = NULL;
  m_pc3DSurface = NULL;
}

// FUNCTION: AOA_2_8_0 0x53C370
// ??1CDxObjMgr@@QAE@XZ
CDxObjMgr::~CDxObjMgr() {}

// FUNCTION: AOA_2_8_0 0x53C420
// ?SetSurface@CDxObjMgr@@QAEXPAVCDx3DSurface@@@Z
void CDxObjMgr::SetSurface(CDx3DSurface* pcSurface) {
  if (m_pc3DSurface != pcSurface) {
    m_pc3DSurface = pcSurface;
    for (CDxObjNode* pcNode = m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
      pcNode->m_pcItem->SetSurface(pcSurface);
  }
}

// FUNCTION: AOA_2_8_0 0x53C450
// ?RemoveUnused@CDxObjMgr@@QAEXXZ
void CDxObjMgr::RemoveUnused() {
  CDxObjNode* pcNode = m_pcFirstNode;
  while (pcNode) {
    CDxObjNode* pcUnused = NULL;
    if (!pcNode->m_pcItem->GetLinkByData(CDxObj::ceLinkGfxObj))
      pcUnused = pcNode;
    pcNode = pcNode->m_pcNext;
    RemoveNode(pcUnused);
  }
}

// FUNCTION: AOA_2_8_0 0x53C4C0
// ?Remove@CDxObjMgr@@QAEXPAVCDxObj@@@Z
void CDxObjMgr::Remove(CDxObj* pcDxObj) {
  CDxObjNode* pcNode = m_pcFirstNode;
  while (pcNode) {
    CDxObjNode* pcFound = pcNode->m_pcItem == pcDxObj ? pcNode : NULL;
    pcNode = pcNode->m_pcNext;
    RemoveNode(pcFound);
  }
}

// FUNCTION: AOA_2_8_0 0x53C500
// ?OnFrame@CDxObjMgr@@QAEXK@Z
void CDxObjMgr::OnFrame(DWORD dwView) {
  for (CDxObjNode* pcNode = m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
    pcNode->m_pcItem->OnFrame(dwView);
}

// FUNCTION: AOA_2_8_0 0x53C530
// ?RemoveAll@CDxObjMgr@@QAEXXZ
void CDxObjMgr::RemoveAll() {
  CPtrDataList<CDxObj>::RemoveAll();
  m_pcCurrent = NULL;
}

// FUNCTION: AOA_2_8_0 0x53C5E0
// ?Find@CDxObjMgr@@QAEPAVCDxObj@@ABVCStr@@@Z
CDxObj* CDxObjMgr::Find(const CStr& rcName) {
  CDxObjNode* pcNode = FindName(rcName);
  return pcNode ? pcNode->GetItem() : NULL;
}

#if AOA_VERSION >= AOA_2_9_2
// FUNCTION: AOA_2_9_2 0x569210
// ?FindName@CDxObjMgr@@QAEPAV?$CPtrDNode@VCDxObj@@@@ABVCStr@@@Z
CDxObjNode* CDxObjMgr::FindName(const CStr& rcName) {
  if (m_pcCurrent && m_pcCurrent->m_pcItem->GetName() == rcName)
    return m_pcCurrent;
  for (CDxObjNode* pcNode = m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext) {
    if (pcNode->GetItem()->GetName().Compare(rcName.Str(), false)) {
      m_pcCurrent = pcNode;
      break;
    }
  }
  return pcNode;
}
#endif

// FUNCTION: AOA_2_8_0 0x53C690
// ?Add@CDxObjMgr@@QAEPAVCDxObj@@ABVCStr@@@Z
CDxObj* CDxObjMgr::Add(const CStr& rcName) {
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

// FUNCTION: AOA_2_8_0 0x53C750
// ?AddRef@CDxObjMgr@@QAEPAVCDxObj@@PAVCGfxObj@@_N@Z
CDxObj* CDxObjMgr::AddRef(CGfxObj* pcObj, bool bNew) {
  CDxObj* pcDxObj = (CDxObj*)pcObj->GetLinkByData(CGfxItemBase::ceLinkDxMesh);
  if (pcDxObj) {
    g_cLog.Printf(
        "Debug (CDxObjMgr::AddRef) GfxObj(0x%x:%s) already had DxObj(0x%x:%s) "
        "link.",
        pcObj, pcObj->m_cName.Str(), pcDxObj, pcDxObj->m_cName.Str());
    return pcDxObj;
  }
  pcDxObj = Find(pcObj->m_cName);
  if (!pcDxObj || (pcDxObj->GetLinkByData(CDxObj::ceLinkGfxObj) && bNew))
    pcDxObj = Add(pcObj->m_cName);
  pcDxObj->SetGfxObj(pcObj);
  return pcDxObj;
}

// FUNCTION: AOA_2_8_0 0x53C8B0
// ?Add@CDxObjMgr@@QAEXPAVCDxObj@@@Z
void CDxObjMgr::Add(CDxObj* pcDxObj) {
  CPtrDataList<CDxObj>::Add(pcDxObj, true);
  pcDxObj->SetSurface(m_pc3DSurface);
  pcDxObj->SetCamMgr(m_pcCamMgr);
  pcDxObj->SetLightMgr(m_pcLightMgr);
  pcDxObj->SetMatMgr(m_pcMatMgr);
  pcDxObj->SetImageMgr(m_pcImageMgr);
  pcDxObj->SetMeshMgr(m_pcMeshMgr);
}

// TEMPLATE: AOA_2_8_0 0x53C910
// ?AddNode@?$CLinkIDList@VCDxBox@@I@@QAEPAV?$CLinkIDNode@VCDxBox@@I@@XZ
// TEMPLATE: AOA_2_8_0 0x53CA70
// ?Add@?$CPtrDataList@VCDxObj@@@@QAEPAV?$CPtrDNode@VCDxObj@@@@PAVCDxObj@@_N@Z
// SYNTHETIC: AOA_2_8_0 0x53CC10
// ??_G?$CPtrDNode@VCDxObj@@@@UAEPAXI@Z
// VTABLE: AOA_2_8_0 0x59F50C
// class CPtrDNode<CDxObj>
// SYNTHETIC: AOA_2_8_0 0x53CD40
// ??_G?$CLinkIDNode@VCDxBox@@I@@UAEPAXI@Z
// VTABLE: AOA_2_8_0 0x59F504
// class CLinkIDNode<CDxBox, unsigned int>

// only in 2.9.2 at a place of their own
// TEMPLATE: AOA_2_9_2 0x5690A0
// ??1?$CLinkIDList@VCDxBox@@I@@QAE@XZ

#if AOA_VERSION >= AOA_2_9_2
// here and not in the header, where one more name turns functions of other
// files
typedef char
    CDxObjSizeCheck[sizeof(CDxObj) == 0xC0u && sizeof(CDxObjMgr) == 0x2Cu ? 1
                                                                          : -1];
#endif
