// D:\dv\aoa\src\DirectXCode\DxImageMgr.cpp (0x533080-0x535354): the textures
// and the surfaces with pictures.

// the headers below need these first
#include <stdio.h>
#include "Dx7Api.hpp"
#include "Str.hpp"
#include "WinTypes.hpp"

#include "AoA_Notify.hpp"
#if AOA_VERSION >= AOA_2_9_2
#include "DataFile.hpp"
#endif
#include "DxImageInfo.hpp"
#include "DxImageMgr.hpp"
#include "GfxMesh.hpp"
#line 18 "D:\\dv\\aoa\\src\\DirectXCode\\DxImageMgr.cpp"

#define DEVICE_STAGES 8u
#define TEXTURES_STEP 16u  // how the lists grow
#define MAX_PAGE_SIZE 512

// GLOBAL: AOA_2_8_0 0x607840
unsigned int CDxImageMgr::s_uNextTexture;

inline bool CDxStageStates::Get(DWORD dwStage, DWORD dwType, DWORD* pdwValue) {
  int iPlace = FindMeshState(m_cChanged[dwStage], dwType);
  if (iPlace >= 0) {
    *pdwValue = m_cChanged[dwStage][iPlace].m_dwValue;
    return true;
  }
  iPlace = FindMeshState(m_cDefaults[dwStage], dwType);
  if (iPlace >= 0) {
    *pdwValue = m_cDefaults[dwStage][iPlace].m_dwValue;
    return true;
  }
  return false;
}

// the node with the name pcName, or NULL
inline CLinkIDNode<SDxImageInfo, CStr>* FindImageNode(
    CLinkIDList<SDxImageInfo, CStr>& rcImages, const char* pcName) {
  if (pcName) {
    for (CLinkIDNode<SDxImageInfo, CStr>* pcNode = rcImages.m_pcFirstNode;
         pcNode; pcNode = pcNode->m_pcNext)
      if (pcNode->m_cID.Compare(pcName, false)) return pcNode;
  }
  return NULL;
}

// the picture pcName if it was read before
inline SDxImageInfo* FindImage(CLinkIDList<SDxImageInfo, CStr>& rcImages,
                               const char* pcName) {
  CLinkIDNode<SDxImageInfo, CStr>* pcNode = FindImageNode(rcImages, pcName);
  return pcNode ? pcNode->GetItem() : NULL;
}

// FUNCTION: AOA_2_8_0 0x533080
// ??0CDxImageMgr@@QAE@XZ
CDxImageMgr::CDxImageMgr()
    : m_cTexList(true), m_cFreeTextures(true), m_cStages(true) {
  m_pcCurSurface = NULL;
  s_uNextTexture = 0u;
  m_bBound = false;
  m_cStages.SetSize(DEVICE_STAGES);
  m_cStages.Fill(0u);
  m_dwColorOp = 0u;
  m_dwColorArg1 = 0u;
  m_dwColorArg2 = 0u;
  m_cTexList.SetGrowBy(TEXTURES_STEP);
  m_cTexList.Add((CDxTex*)NULL);
  m_cFreeTextures.SetGrowBy(TEXTURES_STEP);
  m_dwTextSurface = 0u;
}

#if AOA_VERSION < AOA_2_9_2
inline void CDxImageMgr::RemoveTextures() {
  for (unsigned int i = 1u; i < m_cTexList.GetCount(); i++)
    if (m_cTexList[i]) delete m_cTexList[i];
  m_cTexList.Remove(1, -1);
  m_cFreeTextures.RemoveAll();
}
#endif

// SYNTHETIC: AOA_2_8_0 0x533190
// ??_GCDxImageMgr@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x5331B0
// ??1CDxImageMgr@@UAE@XZ
CDxImageMgr::~CDxImageMgr() {
#if AOA_VERSION < AOA_2_9_2
  m_cStages.SetBytes();
#endif
  RemoveTextures();
}

#if AOA_VERSION >= AOA_2_9_2
// FUNCTION: AOA_2_9_2 0x564F30
// ?RemoveTextures@CDxImageMgr@@QAEXXZ
void CDxImageMgr::RemoveTextures() {
  ClearStages();
  for (unsigned int i = 1u; i < m_cTexList.GetCount(); i++)
    if (m_cTexList[i]) delete m_cTexList[i];
  // keeps the empty first one and the buffer
  unsigned int uRest = m_cTexList.m_uCount - 1u;
  m_cTexList.m_uCount = 1u;
  m_cTexList.m_uFree += uRest;
  m_cFreeTextures.RemoveAll();
}
#endif

// 2.9.2 also asks whether there is a view at all
#if AOA_VERSION >= AOA_2_9_2
#define HAS_VIEW(pcView) (pcView) &&
#else
#define HAS_VIEW(pcView)
#endif

// whether a texture was given a size
static inline bool HasSize(CDxTexView* pcTex) {
  return pcTex->m_cSize.lx || pcTex->m_cSize.ly;
}

// FUNCTION: AOA_2_8_0 0x5333F0
// ?AddTex@CDxImageMgr@@QAEPAUSDxFrameUse@@PAVCDxTexView@@HHH_N@Z
SDxFrameUse* CDxImageMgr::AddTex(CDxTexView* pcTexView, int cx, int cy,
                                 int iBits, bool bNew) {
#line 73
  AOA_ASSERT(pcTexView);
  SDxBlockReq sBlock;
  SDxTexSize cMaxSize = g_cDxSettings.m_sMaxTexSize;
#line 80
  AOA_ASSERT(cMaxSize.lx && cMaxSize.ly);
  if (!bNew) {
    if (cx > cMaxSize.lx) cx = cMaxSize.lx;
    if (cy > cMaxSize.ly) cy = cMaxSize.ly;
  }

  // is a picture of that name there already?
  unsigned int i;
  CStr& rcName = pcTexView->m_cName;
  if (!rcName.IsEmpty()) {
    for (i = 1u; i < m_cTexList.GetCount(); i++) {
#line 97
      AOA_ASSERT(m_cTexList[i]);
      SDxFrameUse* psUse = m_cTexList[i]->FindUse(rcName);
      if (psUse) {
        m_cTexList[i]->AddUse(pcTexView, psUse->uId);
        return psUse;
      }
    }
  }

  // a free place in a texture of the same kind
  unsigned int uTex = 0u;
  if (!bNew) {
    i = 1u;
    while (i < m_cTexList.GetCount()) {
      CDxTex* pcOld = m_cTexList[i];
      AOA_ASSERT(m_cTexList[i]);
      CDxSurface* pcSurface = pcOld->m_pcSurface;
      if (pcTexView->IsCompatible(pcSurface)) {
        SDxBlockReq sTry;
        if (pcOld->FindBlock(cx, cy, &sTry)) {
          sBlock = sTry;
          uTex = i;
          break;
        }
      }
      if (++i >= m_cTexList.GetCount()) break;
    }
  }

  // or else a new texture
  CDxTex* pcTex = NULL;
  if (uTex) pcTex = m_cTexList[uTex];
  if (!pcTex) {
    pcTex = AddTexture();
    SDxTexSize cSize;
    cSize.lx = cx;
    cSize.ly = cy;
    if (HAS_VIEW(pcTexView) HasSize(pcTexView))
      cSize = pcTexView->m_cSize;
    else if (!bNew) {
      cSize.lx = min(cMaxSize.lx, MAX_PAGE_SIZE);
      cSize.ly = min(cMaxSize.ly, MAX_PAGE_SIZE);
    }
    bool bOK;
    if (HAS_VIEW(pcTexView) pcTexView->m_pcSurface)
      bOK = pcTex->AllocCompatibleTexture(
          cSize.lx, cSize.ly,
          pcTexView->m_pcSurface->m_cSurfaceList[0u].piDxSurface, 0);
    else
      bOK = pcTex->AllocTexture(cSize.lx, cSize.ly, iBits,
                                pcTexView->m_uAlphaBits, false,
                                pcTexView->m_b3DDevice, false);
#if AOA_VERSION >= AOA_2_9_2
    if (pcTexView)
#endif
    {
      pcTex->m_pcSurface->m_dwKind = pcTexView->m_dwKind;
      pcTexView->OnFrameMade(pcTex);
    }
    sBlock.Reset();
    bOK = pcTex->FindBlock(cx, cy, &sBlock);
    // if it came out smaller, then all of it
    if (!bOK) {
      DWORD dwWidth = pcTex->m_pcSurface->m_dwSurfWidth;
      DWORD dwHeight = pcTex->m_pcSurface->m_dwSurfHeight;
      bOK = pcTex->FindBlock(dwWidth, dwHeight, &sBlock);
    }
#line 171
    AOA_ASSERT(bOK == true);
  }
  return pcTex->AllocBlock(pcTexView, sBlock);
}

// FUNCTION: AOA_2_8_0 0x533740
// ?AllocCompatibleTexture@CDxImageMgr@@QAEPAUCDxTex@@HHPAUIDirectDrawSurface7@@@Z
CDxTex* CDxImageMgr::AllocCompatibleTexture(int cx, int cy,
                                            IDirectDrawSurface7* piLike) {
  CDxTex* pcTex = AddTexture();
  if (!pcTex->AllocCompatibleTexture(cx, cy, piLike, 0)) {
    g_cLog.Printf(
        "(Warning) CDxImageMgr::AllocCompatibleTexture: Unable to create "
        "compatible texture(%s)",
        pcTex->m_cName.Str());
    return NULL;
  }
  return pcTex;
}

// FUNCTION: AOA_2_8_0 0x533790
// ?AllocTextCompatibleTexture@CDxImageMgr@@QAEPAUCDxTex@@HH@Z
CDxTex* CDxImageMgr::AllocTextCompatibleTexture(int cx, int cy) {
  if (!m_dwTextSurface) {
    g_cLog.Printf(
        "(Warning) CDxImageMgr::AllocTextCompatibleTexture: text compatible "
        "texture not defined.");
    return NULL;
  }
  CDxSurface* pcFontSurface = GetSurface(m_dwTextSurface, NULL);
#line 204
  AOA_ASSERT(pcFontSurface);
  IDirectDrawSurface7* piLike = pcFontSurface->m_cSurfaceList[0u].piDxSurface;
  CDxTex* pcTex = AddTexture();
  if (!pcTex->AllocCompatibleTexture(cx, cy, piLike, 0)) {
    g_cLog.Printf(
        "(Warning) CDxImageMgr::AllocTextCompatibleTexture: Unable to create "
        "compatible texture(%s)",
        pcTex->m_cName.Str());
    return NULL;
  }
  return pcTex;
}

// FUNCTION: AOA_2_8_0 0x533880
// ?LoadTexture@CDxImageMgr@@QAEPAUCDxTex@@PBD0_N1@Z
CDxTex* CDxImageMgr::LoadTexture(const char* pcName, const char* pcData,
                                 bool bSystem, bool b3DDevice) {
  SDxImageInfo* psInfo = FindImage(m_cImages, pcName);
  if (!psInfo && pcData) {
    CLinkIDNode<SDxImageInfo, CStr>* pcNode = m_cImages.AddNode();
    pcNode->SetNodeID(CStr(pcName));
    psInfo = pcNode->GetItem();
  }
  if (psInfo && pcData) {
    psInfo->Free();
    psInfo->cTgaInfo.Load(psInfo->m_pcPixels, pcData);
#line 236
    AOA_ASSERT(psInfo->cTgaInfo.IsValidHeader());
  }
  CDxTex* pcTex = GetTexture(0u, pcName);
  if (!pcTex) pcTex = AddTexture(pcName);
  if (psInfo && psInfo->m_pcPixels)
    pcTex->CreateContentFromRawData(
        psInfo->m_pcPixels, psInfo->cTgaInfo.m_iWidth,
        psInfo->cTgaInfo.m_iHeight, psInfo->cTgaInfo.m_iBits, bSystem,
        b3DDevice, NULL);
  return pcTex;
}

// FUNCTION: AOA_2_8_0 0x533A60
// ?AddTexture@CDxImageMgr@@QAEPAUCDxTex@@XZ
CDxTex* CDxImageMgr::AddTexture() {
  CStr cName;
  cName.Format("Tex%d", s_uNextTexture++);
  return AddTexture(cName.m_pcStr);
}

// FUNCTION: AOA_2_8_0 0x533AF0
// ?AddTexture@CDxImageMgr@@QAEPAUCDxTex@@PBD@Z
CDxTex* CDxImageMgr::AddTexture(const char* szName) {
  // clang-format off: the text is compiled
#line 281
  AOA_ASSERT(GetTexture( 0, szName ) == NULL);
  // clang-format on
  unsigned int uSlot;
  if (m_cFreeTextures.GetCount()) {
    unsigned int uLast = m_cFreeTextures.GetCount() - 1u;
    uSlot = m_cFreeTextures[uLast];
    m_cFreeTextures.Remove(uLast, uLast);
  } else
    uSlot = m_cTexList.Add((CDxTex*)NULL);
  CDxTex* pcTex = new CDxTex;
  m_cTexList[uSlot] = pcTex;
  pcTex->m_dwHandle = uSlot;
  pcTex->SetName(szName);
  pcTex->SetMgr(this);
  if (pcTex->m_cName.CompareWild("space*", false) && uSlot != 1u)
    m_cTexList.MoveItem(uSlot, 1u);
  return pcTex;
}

// FUNCTION: AOA_2_8_0 0x533CF0
// ?Alloc@CDxImageMgr@@QAEPAUSDxFrameUse@@PAVCDxTexView@@HHH@Z
SDxFrameUse* CDxImageMgr::Alloc(CDxTexView* pcView, int cx, int cy,
                                int iFlags) {
  DWORD dwFrame = pcView->m_dwCurFrame;
  bool bNew = (BYTE)iFlags & ALLOC_NEW_TEXTURE;
  if (!bNew && dwFrame) {
    CDxTex* pcTex = pcView->GetFrame(dwFrame);
#line 320
    AOA_ASSERT(pcTex);
    if (pcTex->Fits(dwFrame, cx, cy, 1)) return pcTex->GetUse(dwFrame);
  }
  if (dwFrame) pcView->RemoveFrames(dwFrame, true);
  unsigned int uBits = pcView->m_uBitCount;
#if AOA_VERSION >= AOA_2_9_2
  if (!uBits) uBits = g_pcGfx->m_sRows.m_uBitCount;
#else
  if (!uBits) uBits = g_pcGfx->m_uBitCount;
#endif
  return AddTex(pcView, cx, cy, uBits, bNew);
}

// FUNCTION: AOA_2_8_0 0x533DB0
// ?RemoveTexture@CDxImageMgr@@QAEXPAUCDxTex@@@Z
void CDxImageMgr::RemoveTexture(CDxTex* pcTex) {
  if (!pcTex) return;
  Unbind(pcTex);
  unsigned int uSlot = pcTex->m_dwHandle;
  if (uSlot < m_cTexList.m_uCount) {
#if AOA_VERSION >= AOA_2_9_2
    for (unsigned int i = 0u; i < m_cStages.GetCount(); i++)
      if (m_cStages[i] == pcTex) m_cStages[i] = NULL;
#else
    Unbind(pcTex);
#endif
    delete pcTex;
    m_cTexList[uSlot] = NULL;
    m_cFreeTextures.Add(uSlot);
  }
}

// FUNCTION: AOA_2_8_0 0x533F00
// ?Select@CDxImageMgr@@QAEXPBD@Z
void CDxImageMgr::Select(const char* szFilename) {
#line 421
  AOA_ASSERT(szFilename);
  CStr cName(szFilename);
  cName.MakeLower();
  if (m_cArchives.Find(cName)) return;
  FILE* pFile = fopen(szFilename, "rb");
  if (!pFile) return;
  fclose(pFile);
  CLinkIDNode<CDataHandler, CStr>* pcNode = m_cArchives.AddNode();
  pcNode->SetNodeID(cName);
  CDataHandler* pcArchive = pcNode->GetItem();
  pcArchive->SetCaseSensitive(false);
  pcArchive->ReadIn(szFilename, false);
}

// FUNCTION: AOA_2_8_0 0x5340D0
// ?GetImageInfo@CDxImageMgr@@QAEPAUSDxImageInfo@@PBD@Z
SDxImageInfo* CDxImageMgr::GetImageInfo(const char* pcName) {
  SDxImageInfo* psInfo = FindImage(m_cImages, pcName);
  if (psInfo) return psInfo;
#if AOA_VERSION >= AOA_2_9_2
  // a file of its own comes before the archives
  CDataFile cFile(pcName, FILE_READ | FILE_BINARY | FILE_LOAD);
  if (cFile.IsLoaded()) {
    const char* pcData = cFile.GetText();
    if (pcData) {
      CLinkIDNode<SDxImageInfo, CStr>* pcNode = m_cImages.AddNode();
      pcNode->SetNodeID(CStr(pcName));
      psInfo = pcNode->GetItem();
      psInfo->cTgaInfo.Load(psInfo->m_pcPixels, pcData);
      return psInfo;
    }
  }
#endif
  for (CLinkIDNode<CDataHandler, CStr>* pcArchive = m_cArchives.m_pcFirstNode;
       pcArchive; pcArchive = pcArchive->m_pcNext) {
    char* pcData = pcArchive->m_pcItem->GetEntry(pcName, NULL);
    if (pcData) {
      CLinkIDNode<SDxImageInfo, CStr>* pcNode = m_cImages.AddNode();
      pcNode->SetNodeID(CStr(pcName));
      psInfo = pcNode->GetItem();
      psInfo->cTgaInfo.Load(psInfo->m_pcPixels, pcData);
      delete[] pcData;
      break;
    }
  }
  return psInfo;
}

// FUNCTION: AOA_2_8_0 0x534230
// ?Bind@CDxImageMgr@@QAEXPAUCDxTex@@K@Z
void CDxImageMgr::Bind(CDxTex* pcFrame, DWORD dwStage) {
  if (pcFrame == m_cStages[dwStage] || !g_pcGfx) return;
  IDirect3DDevice7* piDev = g_pcGfx->m_c3DSurface.m_piDevice;
#line 476
  AOA_ASSERT(piDev);
  piDev->SetTexture(dwStage,
                    pcFrame->m_pcSurface
                        ? pcFrame->m_pcSurface->m_cSurfaceList[0u].piDxSurface
                        : NULL);
  m_cStages[dwStage] = pcFrame;
  if (!m_bBound) {
    CDxStageStates& rcStates = g_pcGfx->m_c3DSurface.m_cStageStates;
    DWORD dwOp;
    if (rcStates.Get(dwStage, D3DTSS_COLOROP, &dwOp) &&
        dwOp == D3DTOP_DISABLE) {
      if (m_dwColorArg1) rcStates.Set(dwStage, D3DTSS_COLORARG1, m_dwColorArg1);
      if (m_dwColorArg2) rcStates.Set(dwStage, D3DTSS_COLORARG2, m_dwColorArg2);
      if (m_dwColorOp) rcStates.Set(dwStage, D3DTSS_COLOROP, m_dwColorOp);
    }
    m_bBound = true;
  }
}

// FUNCTION: AOA_2_8_0 0x534390
// ?UnbindAll@CDxImageMgr@@QAEXXZ
void CDxImageMgr::UnbindAll() {
  if (m_bBound && g_pcGfx) {
    CDxStageStates& rcStates = g_pcGfx->m_c3DSurface.m_cStageStates;
    rcStates.Get(0u, D3DTSS_COLOROP, &m_dwColorOp);
    rcStates.Get(0u, D3DTSS_COLORARG1, &m_dwColorArg1);
    rcStates.Get(0u, D3DTSS_COLORARG2, &m_dwColorArg2);
    rcStates.Set(0u, D3DTSS_COLOROP, D3DTOP_DISABLE);
    g_pcGfx->m_c3DSurface.GetDevice()->SetTexture(0u, NULL);
    ClearStages();
    m_bBound = false;
  }
}

// FUNCTION: AOA_2_8_0 0x534520
// ?Restore@CDxImageMgr@@QAEXXZ
void CDxImageMgr::Restore() {
  for (unsigned int i = 1u; i < m_cTexList.GetCount(); i++) {
#line 524
    AOA_ASSERT(m_cTexList[i]);
    m_cTexList[i]->Restore();
  }
}

// FUNCTION: AOA_2_8_0 0x534580
// ?Unbind@CDxImageMgr@@QAEXPAUCDxTex@@@Z
void CDxImageMgr::Unbind(CDxTex* pcTex) {
  for (unsigned int i = 0u; i < m_cStages.GetCount(); i++)
    if (m_cStages[i] == pcTex) m_cStages[i] = NULL;
}

// FUNCTION: AOA_2_8_0 0x5345B0
// ?Load@CDxImageMgr@@UAEKPBD_N11@Z
DWORD CDxImageMgr::Load(const char* pcFile, bool bReload, bool bSystem,
                        bool b3DDevice) {
  CStr cName(pcFile);
  if (cName.Compare("Space4.tga", false) &&
      g_cDxSettings.m_sMaxTexSize.IsSmaller(MAX_PAGE_SIZE))
    cName = "Space4-2.tga";
  const char* pcName = cName.m_pcStr;
  CDxTex* pcTex = GetTexture(0u, pcName);
  if (!bReload && pcTex) return pcTex->m_dwHandle;
  if (!GetImageInfo(pcName)) {
    g_cLog.Printf("Error (Load Texture) file not found(%s)", pcName);
    return 0u;
  }
  pcTex = LoadTexture(pcName, NULL, bSystem, b3DDevice);
  return pcTex ? pcTex->m_dwHandle : 0u;
}

// a new, empty surface with the name of its file; it is the current one then
static inline CDxSurface* AddSurface(CDxImageMgr* pcMgr, const char* pcFile) {
  CLinkIDNode<CDxSurface, unsigned int>* pcNode = pcMgr->m_cSurfaces.AddNode();
  pcMgr->m_pcCurSurface = pcNode;
  CDxSurface* pcSurface = pcNode->m_pcItem;
  pcNode->SetNodeID(pcSurface->m_dwId);
  pcSurface->SetName(pcFile);
  return pcSurface;
}

// FUNCTION: AOA_2_8_0 0x534700
// ?LoadPicture@CDxImageMgr@@UAEKPBD_N11@Z
DWORD CDxImageMgr::LoadPicture(const char* pcFile, bool bReload, bool bSystem,
                               bool b3DDevice) {
  SDxImageInfo* psImageData = GetImageInfo(pcFile);
#line 574
  AOA_ASSERT(psImageData);
  CDxSurface* pcSurface = GetSurface(0u, pcFile);
  if (!bReload && pcSurface) return pcSurface->m_dwId;
  pcSurface = AddSurface(this, pcFile);
  pcSurface->Load(psImageData->cTgaInfo.GetWidth(),
                  psImageData->cTgaInfo.GetHeight(),
                  psImageData->cTgaInfo.GetBits(), psImageData->GetPixels(),
                  bSystem, b3DDevice);
  return pcSurface ? pcSurface->m_dwId : 0u;
}

// FUNCTION: AOA_2_8_0 0x5347D0
// ?LoadPlainImage@CDxImageMgr@@UAEKPBD_NPAUIDirectDrawSurface7@@@Z
DWORD CDxImageMgr::LoadPlainImage(const char* pcFile, bool bReload,
                                  IDirectDrawSurface7* piCompatibleSurface) {
#line 595
  AOA_ASSERT(piCompatibleSurface);
  g_cLog.Printf("CDxImageMgr::LoadPlainImage Trying to load[%s]", pcFile);
  SDxImageInfo* psImageData = GetImageInfo(pcFile);
#if AOA_VERSION >= AOA_2_8_2
  if (!psImageData) {
    g_cLog.Printf(
        "WARNING (CDxImageMgr::LoadPlainImage) unable to find texture (%s)",
        pcFile);
    return 0u;
  }
#else
#line 601
  AOA_ASSERT(psImageData);
#endif
  CDxSurface* pcSurface = GetSurface(0u, pcFile);
  if (!bReload && pcSurface) return pcSurface->m_dwId;
  pcSurface = AddSurface(this, pcFile);
  if (!pcSurface->CreateLike(piCompatibleSurface,
                             psImageData->cTgaInfo.GetWidth(),
                             psImageData->cTgaInfo.GetHeight(), false, true))
    g_cLog.Printf(
        "(Warning) CDxImageMgr::LoadPlainImage: Unable to create compatible "
        "surface (%s)",
        pcFile);
  else {
    SRect rcAll;
    rcAll.left = 0;
    rcAll.top = 0;
    rcAll.right = psImageData->cTgaInfo.GetWidth() - 1;
    rcAll.bottom = psImageData->cTgaInfo.GetHeight() - 1;
    POINT pt = {0, 0};
    pcSurface->CopyFromBuffer(psImageData->GetPixels(),
                              psImageData->cTgaInfo.GetBits(), &rcAll,
                              rcAll.GetWidth(), &pt);
  }
  return pcSurface ? pcSurface->m_dwId : 0u;
}

// FUNCTION: AOA_2_8_0 0x534940
// ?SetCurrentTexture@CDxImageMgr@@UAE_NKPBDH@Z
bool CDxImageMgr::SetCurrentTexture(DWORD dwHandle, const char* pcName,
                                    int iUnused) {
  CDxTex* pcTex = GetTexture(dwHandle, pcName);
  if (pcTex)
    pcTex->Select(0u);
  else
    g_cLog.Printf("[CDxImageMgr::SetCurrentTexture] Texture(%d:%s) not found!",
                  dwHandle, pcName ? pcName : "noname");
  return pcTex ? true : false;
}

// FUNCTION: AOA_2_8_0 0x5349A0
// ?GetTextureSurface@CDxImageMgr@@UAEPAVCDxSurface@@KPBD@Z
CDxSurface* CDxImageMgr::GetTextureSurface(DWORD dwHandle, const char* pcName) {
  CDxTex* pcTex = GetTexture(dwHandle, pcName);
  if (pcTex) return pcTex->m_pcSurface;
  return NULL;
}

#if AOA_VERSION >= AOA_2_9_2
// FUNCTION: AOA_2_9_2 0x5662D0
// ?MustNotCall@CDxImageMgr@@UAEHKPBD@Z
int CDxImageMgr::MustNotCall(DWORD dwHandle, const char* pcName) {
#else
// FUNCTION: AOA_2_8_0 0x5349C0
// ?MustNotCall@CDxImageMgr@@UAEHXZ
int CDxImageMgr::MustNotCall() {
#endif
#line LINE_IN(681, 685, 685)
  AOA_ASSERT(false);
  return 0;
}

// FUNCTION: AOA_2_8_0 0x5349F0
// ?ForgetCurrent@CDxImageMgr@@UAEXXZ
void CDxImageMgr::ForgetCurrent() { ClearStages(); }

// FUNCTION: AOA_2_8_0 0x534A10
// ?GetTexture@CDxImageMgr@@QAEPAUCDxTex@@KPBD@Z
CDxTex* CDxImageMgr::GetTexture(DWORD dwHandle, const char* pcName) {
  if (dwHandle) {
    if (dwHandle < m_cTexList.GetCount()) return m_cTexList[dwHandle];
  } else if (pcName) {
    for (unsigned int i = 1u; i < m_cTexList.GetCount(); i++) {
      if (m_cTexList[i]) {
        if (m_cTexList[i]->HasName(pcName)) return m_cTexList[i];
      }
    }
  }
  return NULL;
}

// Out-of-line copies of inline and template code:
// FUNCTION: AOA_2_8_0 0x5344F0
// ?FindMeshState@@YAHAAV?$CVarArray@USMeshState@@@@K@Z
// TEMPLATE: AOA_2_8_0 0x534A80
// ?AddNode@?$CLinkIDList@VCDxSurface@@I@@QAEPAV?$CLinkIDNode@VCDxSurface@@I@@XZ
// SYNTHETIC: AOA_2_8_0 0x534BE0
// ??_G?$CLinkIDNode@VCDxSurface@@I@@UAEPAXI@Z
// VTABLE: AOA_2_8_0 0x59F3D0
// class CLinkIDNode<CDxSurface, unsigned int>
// TEMPLATE: AOA_2_8_0 0x534D10
// ??0?$CLinkIDNode@USDxImageInfo@@VCStr@@@@QAE@PAV?$CLinkIDList@USDxImageInfo@@VCStr@@@@@Z
// SYNTHETIC: AOA_2_8_0 0x534E40
// ??_G?$CLinkIDNode@USDxImageInfo@@VCStr@@@@UAEPAXI@Z
// VTABLE: AOA_2_8_0 0x59F3D8
// class CLinkIDNode<SDxImageInfo, class CStr>
// TEMPLATE: AOA_2_8_0 0x534E60
// ??1?$CLinkIDNode@USDxImageInfo@@VCStr@@@@UAE@XZ
// TEMPLATE: AOA_2_8_0 0x534FF0
// ??0?$CLinkIDNode@VCDataHandler@@VCStr@@@@QAE@PAV?$CLinkIDList@VCDataHandler@@VCStr@@@@@Z
// SYNTHETIC: AOA_2_8_0 0x535120
// ??_G?$CLinkIDNode@VCDataHandler@@VCStr@@@@UAEPAXI@Z
// VTABLE: AOA_2_8_0 0x59F3E0
// class CLinkIDNode<CDataHandler, class CStr>
// TEMPLATE: AOA_2_8_0 0x535140
// ??1?$CLinkIDNode@VCDataHandler@@VCStr@@@@UAE@XZ
