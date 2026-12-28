#line 2 "D:\\dv\\aoa\\src\\DirectXCode\\DxPoster.cpp"
// The camera-facing pictures of an object (original:
// D:\dv\aoa\src\DirectXCode\DxPoster.cpp).
#include "DxPoster.hpp"
#if AOA_VERSION >= AOA_2_9_2
#include <new>  // its operator delete can't throw
#endif
#include <d3d.h>
#include <math.h>
#include "AoAAssert.hpp"
#include "GfxDummy.hpp"
#include "Str.hpp"
#include "WinTypes.hpp"

// GLOBAL: AOA_2_8_0 0x5DE354
unsigned int CDxPoster::s_uNextGroup = 1u;
// GLOBAL: AOA_2_8_0 0x607850
bool CDxPoster::s_bFrozen = false;

// FUNCTION: AOA_2_8_0 0x53DCC0
// ??0CDxPoster@@QAE@XZ
// FUNCTION: AOA_2_9_2 0x579E40
// ??0CDxPoster@@QAE@ABV?$CRefPtr@VCDxFVFGroupMgr@@@@@Z
#if AOA_VERSION >= AOA_2_9_2
CDxPoster::CDxPoster(const CDxFVFGroupMgrPtr& rcBlocks) {
  m_cBlocks = rcBlocks;
#else
CDxPoster::CDxPoster() {
#endif
  m_dwFrame = 0u;
  m_bChanged = false;
  m_dwUnused = 0u;
}

// FUNCTION: AOA_2_8_0 0x53DD50
// ??1CDxPoster@@QAE@XZ
CDxPoster::~CDxPoster() {}

// FUNCTION: AOA_2_8_0 0x53DE30
// ?FindGroup@CDxPoster@@QAEPAUSDxPosterGroup@@IPBD_N@Z
SDxPosterGroup* CDxPoster::FindGroup(unsigned int uId, const char* pcName,
                                     bool bAdd) {
  if (uId != 0u) {
    for (unsigned int i = 0u; i < m_cGroups.m_uCount; i++)
      if (m_cGroups[i].m_uId == uId) return &m_cGroups[i];
  }
  if (pcName != NULL) {
    for (unsigned int i = 0u; i < m_cGroups.m_uCount; i++)
      if (m_cGroups[i].m_cName.Compare(pcName, false)) return &m_cGroups[i];
  }
  if (bAdd) {
    SDxPosterGroup* psGroup = &m_cGroups[m_cGroups.Add(1u, NULL)];
    psGroup->m_uId = s_uNextGroup++;
    psGroup->m_cName.Set(pcName);
    if (g_pcGfx->m_bActive)
      psGroup->m_dwTexture =
          g_pcGfx->m_pcImageMgr->Load(pcName, false, false, false);
    return psGroup;
  }
  return NULL;
}

// FUNCTION: AOA_2_8_0 0x53DF20
// ?Add@CDxPoster@@QAEPAVCDxQuad@@PBD0K@Z
CDxQuad* CDxPoster::Add(const char* pcName, const char* pcTexture,
                        DWORD dwUnused) {
  unsigned int uSlot;
  CDxQuad* pcQuad = m_cQuads.AddNew(&uSlot);
  uSlot++;
  pcQuad->m_uId = uSlot;
  pcQuad->m_cName = pcName;
  m_cOrder.Add(SSortItem(0u, uSlot));
  SDxPosterGroup* psGroup = FindGroup(0u, pcTexture, true);
#line 429
  AOA_ASSERT(psGroup);
  DWORD dwTexture = psGroup->m_dwTexture;
  pcQuad->m_dwTexture = dwTexture;

  SDxFVFLook sLook;
  sLook.m_bUnusedSwitch = true;
  sLook.m_dwFVF = CGfxList::MakeFVF(false, true, false, false, 1);
  sLook.m_dwTexture = psGroup->m_dwTexture;
  CDxStageStates::MakeList(&sLook.m_acStageStates[0], true, true, false, true);
  CDxRenderStates::MakeList(&sLook.m_cStates, true, false, NO_ALPHA_TEST);
  sLook.m_cStates.Add(SMeshState(D3DRENDERSTATE_LIGHTING, FALSE));
  sLook.m_cStates.Add(SMeshState(D3DRENDERSTATE_ZENABLE, FALSE));
#if AOA_VERSION >= AOA_2_9_2
  pcQuad->m_uBlock = m_cBlocks->Add(sLook, 0, pcQuad);
#else
  pcQuad->m_uBlock = g_pcGfx->m_cQuadBlocks.Add(sLook, 0, pcQuad);
#endif
  return pcQuad;
}

// FUNCTION: AOA_2_8_0 0x53E190
// ?AddDummy@CDxPoster@@QAEPAVCDxQuad@@PAVCGfxDummy@@@Z
// The named locals count: they give the room to expand the last destructor.
CDxQuad* CDxPoster::AddDummy(CGfxDummy* pcDummy) {
  unsigned int uSlot;
  CDxQuad* pcQuad = m_cQuads.AddNew(&uSlot);
  uSlot++;
  pcQuad->m_uId = uSlot;
  const char* pcName = pcDummy->m_cName.Str();
  pcQuad->m_cName = pcName;
  m_cOrder.Add(SSortItem(0u, uSlot));
  // the ones with the same texture are drawn together
  const char* pcTexture = pcDummy->m_cImage.Str();
  SDxPosterGroup* psGroup = FindGroup(0u, pcTexture, true);
#line 457
  AOA_ASSERT(psGroup);
  DWORD dwTexture = psGroup->m_dwTexture;
  pcQuad->m_dwTexture = dwTexture;
  CDxTex* pcFrame = g_pcGfx->GetImageMgr()->GetTexture(psGroup->m_dwTexture, 0);
  // the part of the texture that it shows
  if (pcFrame != NULL) {
    SIZE sSize = pcFrame->GetSize();
    const SRect& rcSrc = pcDummy->m_sSrc;
#if AOA_VERSION >= AOA_2_9_2
    pcQuad->SetUV(SFVFUV(rcSrc.left / (float)(int)sSize.cx,
                         rcSrc.top / (float)(int)sSize.cy),
                  SFVFUV((rcSrc.right + 1) / (float)(int)sSize.cx,
                         (rcSrc.bottom + 1) / (float)(int)sSize.cy));
#else
    pcQuad->SetPart(SFVFUV(rcSrc.left / (float)(int)sSize.cx,
                           rcSrc.top / (float)(int)sSize.cy),
                    SFVFUV((rcSrc.right + 1) / (float)(int)sSize.cx,
                           (rcSrc.bottom + 1) / (float)(int)sSize.cy));
#endif
  }
  bool bTurns = pcDummy->m_sFlags.m_bTurns;
  pcQuad->m_bTurns = bTurns;
  bool bUpright = pcDummy->m_sFlags.m_bUpright;
  pcQuad->m_bUpright = bUpright;
  pcQuad->m_sColor = pcDummy->m_sColor;

  // a place among the squares that are drawn with the same states
  SDxFVFLook sLook;
  sLook.m_bUnusedSwitch = true;
  DWORD dwFVF = CGfxList::MakeFVF(false, true, false, false, 1);
  sLook.m_dwFVF = dwFVF;
  sLook.m_dwTexture = psGroup->m_dwTexture;
  for (unsigned int i = 0u; i < SDxFVFLook::ceTSSCount; i++) {
    const CSimpleVarArray<SMeshState>& rcStates =
        (CSimpleVarArray<SMeshState>&)pcDummy->m_cStageStates[i];
    sLook.m_acStageStates[i] = rcStates;
  }
  const CSimpleVarArray<SMeshState>& rcMore =
      (CSimpleVarArray<SMeshState>&)pcDummy->m_cStates;
  sLook.m_cStates = rcMore;
#if AOA_VERSION >= AOA_2_9_2
  unsigned int uBlock = m_cBlocks->Add(sLook, 0, pcQuad);
#else
  unsigned int uBlock = g_pcGfx->m_cQuadBlocks.Add(sLook, 0, pcQuad);
#endif
  pcQuad->m_uBlock = uBlock;
  return pcQuad;
}

// FUNCTION: AOA_2_8_0 0x53E580
// ?GetSize@CDxSurface@@QAE?AVCSize@@XZ

// FUNCTION: AOA_2_8_0 0x53E5A0
// ?Clear@CDxPoster@@QAEXXZ
void CDxPoster::Clear() {
  m_cOrder.RemoveAll();
  m_cQuads.DeleteAll();
}

// FUNCTION: AOA_2_8_0 0x53E630
// ?Show@CDxPoster@@QAEXI_N@Z
void CDxPoster::Show(unsigned int uQuad, bool bShown) {
  if (uQuad == 0u) return;
  CDxQuad* pcQuad = GetQuad(uQuad);
  if (pcQuad != NULL) {
    pcQuad->m_bShown = bShown;
    m_bChanged = true;
  }
}

// FUNCTION: AOA_2_8_0 0x53E670
// ?Update@CDxPoster@@QAEXPAUSView@CDx7Api@@PAVCFrame@@@Z
void CDxPoster::Update(CDx7Api::SView* psView, CFrame* pcFrame) {
  if (s_bFrozen) return;
  m_dwFrame = psView->m_dwTime;
  for (CDxQuad* pcQuad = m_cQuads.GetFirst(); pcQuad != NULL;
       pcQuad = m_cQuads.GetNext())
    pcQuad->Update(psView, pcFrame);
  m_bChanged = false;
}

// TEMPLATE: AOA_2_8_0 0x53E700
// ??1?$CVarArray@USDxPosterGroup@@@@QAE@XZ
// TEMPLATE: AOA_2_8_0 0x53E740
// ?Add@?$CVarArray@USDxPosterGroup@@@@QAEIIPBUSDxPosterGroup@@@Z
// TEMPLATE: AOA_2_8_0 0x53E950
// ??1?$CIndexList@VCDxQuad@@@@QAE@XZ

// Empty: the shared lists draw them. Folded with 0x565840 in the exe.
void CDxPoster::Draw(IDirect3DDevice7* piDevice, DWORD dwFlags) {}

// only in 2.9.2 at a place of their own
// SYNTHETIC: AOA_2_9_2 0x57ABB0
// ??_ESDxPosterGroup@@QAEPAXI@Z
