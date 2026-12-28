// Texture stage state cache. Its original file name is not known
// (0x55EC60-0x55FF3F).
#include <d3d.h>
#include "Dx3DSurface.hpp"
#include "GfxMesh.hpp"
#include "Str.hpp"
#include "WinTypes.hpp"

#define KNOWN_STAGES 3u
#define STAGE_STATE_COUNT 32u

inline int CDxStageStates::FindChanged(DWORD dwStage, DWORD dwType) {
  if (dwStage >= m_cChanged.m_uCount) return -1;
  CMeshStates& rcChanged = m_cChanged[dwStage];
  return FindMeshState(rcChanged, dwType);
}

// FUNCTION: AOA_2_8_0 0x55EC60
// ??0CDxStageStates@@QAE@XZ
CDxStageStates::CDxStageStates() { m_piDevice = NULL; }

// FUNCTION: AOA_2_8_0 0x55EC90
// ?Init@CDxStageStates@@QAEXPAUIDirect3DDevice7@@@Z
void CDxStageStates::Init(IDirect3DDevice7* pDevice) {
  m_piDevice = pDevice;
  ReadDefaults();
}

// FUNCTION: AOA_2_8_0 0x55ECA0
// ?Reset@CDxStageStates@@QAEXK@Z
void CDxStageStates::Reset(DWORD dwStage) {
#if AOA_VERSION >= AOA_2_9_2
  IDirect3DDevice7* piDevice = m_piDevice;
#else
  IDirect3DDevice7*& piDevice = m_piDevice;
#endif
  if (piDevice == NULL || dwStage >= m_cDefaults.m_uCount) return;
  CMeshStates& rcChanged = m_cChanged[dwStage];
  CMeshStates& rcDefaults = m_cDefaults[dwStage];
  for (unsigned int i = 0u; i < rcChanged.m_uCount; i++) {
    SMeshState* psState = &rcDefaults[rcChanged[i].m_dwType];
    if (psState->m_dwType != 0u)
      piDevice->SetTextureStageState(
          dwStage, (D3DTEXTURESTAGESTATETYPE)psState->m_dwType,
          psState->m_dwValue);
  }
  rcChanged.RemoveAll();
}

// FUNCTION: AOA_2_8_0 0x55ED30
// ?SetAll@CDxStageStates@@QAEHKPAV?$CVarArray@USMeshState@@@@_N@Z
int CDxStageStates::SetAll(DWORD dwStage, CVarArray<SMeshState>* pcStates,
                           bool bReset) {
  int iPlace = 0;
#if AOA_VERSION >= AOA_2_9_2
  IDirect3DDevice7* piDevice = m_piDevice;
#else
  IDirect3DDevice7*& piDevice = m_piDevice;
#endif
  if (piDevice == NULL || dwStage >= m_cDefaults.m_uCount) return 0;
  int iChanges = 0;
  CMeshStates& rcDefaults = m_cDefaults[dwStage];
  CMeshStates& rcChanged = m_cChanged[dwStage];
  if (bReset) {
    unsigned int uCount = rcChanged.m_uCount;
    for (unsigned int i = 0u; i < uCount; i++) {
      if (FindMeshState(*pcStates, rcChanged[iPlace].m_dwType) < 0) {
        SMeshState* psState = &rcDefaults[rcChanged[iPlace].m_dwType];
        piDevice->SetTextureStageState(
            dwStage, (D3DTEXTURESTAGESTATETYPE)psState->m_dwType,
            psState->m_dwValue);
        rcChanged.Remove(iPlace, iPlace);
        iChanges++;
      } else
        iPlace++;
    }
  }
  for (unsigned int i = 0u; i < pcStates->m_uCount; i++) {
    int iPlace = FindChanged(dwStage, (*pcStates)[i].m_dwType);
    if (rcDefaults[(*pcStates)[i].m_dwType].m_dwValue ==
        (*pcStates)[i].m_dwValue) {
      if (iPlace < 0) continue;
      rcChanged.Remove(iPlace, iPlace);
    } else if (iPlace >= 0) {
      if (rcChanged[iPlace].m_dwValue == (*pcStates)[i].m_dwValue) continue;
      rcChanged[iPlace].m_dwValue = (*pcStates)[i].m_dwValue;
    } else
      rcChanged.Add((*pcStates)[i]);
    piDevice->SetTextureStageState(
        dwStage, (D3DTEXTURESTAGESTATETYPE)(*pcStates)[i].m_dwType,
        (*pcStates)[i].m_dwValue);
    iChanges++;
  }
  return iChanges;
}

// FUNCTION: AOA_2_8_0 0x55F020
// ?Set@CDxStageStates@@QAEHKW4_D3DTEXTURESTAGESTATETYPE@@K@Z
BOOL CDxStageStates::Set(DWORD dwStage, D3DTEXTURESTAGESTATETYPE eType,
                         DWORD dwValue) {
#if AOA_VERSION >= AOA_2_9_2
  IDirect3DDevice7* piDevice = m_piDevice;
#else
  IDirect3DDevice7*& piDevice = m_piDevice;
#endif
  if (piDevice == NULL || dwStage >= m_cDefaults.m_uCount) return FALSE;
  CMeshStates& rcDefaults = m_cDefaults[dwStage];
  CMeshStates& rcChanged = m_cChanged[dwStage];
  int iPlace = FindChanged(dwStage, eType);
  if (rcDefaults[eType].m_dwValue == dwValue) {
    if (iPlace < 0) return FALSE;
    rcChanged.Remove(iPlace, iPlace);
  } else if (iPlace >= 0) {
    if (rcChanged[iPlace].m_dwValue == dwValue) return FALSE;
    rcChanged[iPlace].m_dwValue = dwValue;
  } else
    rcChanged.Add(SMeshState(eType, dwValue));
  piDevice->SetTextureStageState(dwStage, eType, dwValue);
  return TRUE;
}

// FUNCTION: AOA_2_8_0 0x55F180
// ?MakeList@CDxStageStates@@SAXPAV?$CVarArray@USMeshState@@@@_N111@Z
void CDxStageStates::MakeList(CVarArray<SMeshState>* pcStates, bool bModulate,
                              bool bLinear, bool bMip, bool bWrap) {
  if (bModulate) {
    PUT_STATE(pcStates, D3DTSS_COLOROP, D3DTOP_MODULATE);
    PUT_STATE(pcStates, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
  } else {
    PUT_STATE(pcStates, D3DTSS_COLOROP, D3DTOP_SELECTARG1);
  }
  PUT_STATE(pcStates, D3DTSS_COLORARG1, D3DTA_TEXTURE);
  if (bLinear) {
    PUT_STATE(pcStates, D3DTSS_MAGFILTER, D3DTFG_LINEAR);
    PUT_STATE(pcStates, D3DTSS_MINFILTER, D3DTFN_LINEAR);
  } else {
    PUT_STATE(pcStates, D3DTSS_MAGFILTER, D3DTFG_POINT);
    PUT_STATE(pcStates, D3DTSS_MINFILTER, D3DTFN_POINT);
  }
  if (bMip) {
    PUT_STATE(pcStates, D3DTSS_ADDRESS, D3DTADDRESS_CLAMP);
  } else {
    PUT_STATE(pcStates, D3DTSS_ADDRESS, D3DTADDRESS_WRAP);
  }
  if (bWrap) {
    if (bModulate) {
      PUT_STATE(pcStates, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
      PUT_STATE(pcStates, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
    } else {
      PUT_STATE(pcStates, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);
    }
    PUT_STATE(pcStates, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
  } else {
    PUT_STATE(pcStates, D3DTSS_ALPHAOP, D3DTOP_DISABLE);
  }
}

// FUNCTION: AOA_2_8_0 0x55F620
// ?MakePlainList@CDxStageStates@@SAXPAV?$CVarArray@USMeshState@@@@_N@Z
void CDxStageStates::MakePlainList(CVarArray<SMeshState>* pcStates,
                                   bool bAlpha) {
  PUT_STATE(pcStates, D3DTSS_COLOROP, D3DTOP_SELECTARG2);
  PUT_STATE(pcStates, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
  if (bAlpha) {
    PUT_STATE(pcStates, D3DTSS_ALPHAOP, D3DTOP_SELECTARG2);
    PUT_STATE(pcStates, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
  } else {
    PUT_STATE(pcStates, D3DTSS_ALPHAOP, D3DTOP_DISABLE);
  }
}

// FUNCTION: AOA_2_8_0 0x55F7A0
// ?SetModulate@CDxStageStates@@QAEXK@Z
void CDxStageStates::SetModulate(DWORD dwStage) {
  CMeshStates& rcChanged = m_cChanged[dwStage];
  int iPlace = FindMeshState(rcChanged, D3DTSS_COLOROP);
  if (iPlace < 0 || rcChanged[iPlace].m_dwValue != D3DTOP_MODULATE)
    Set(dwStage, D3DTSS_COLOROP, D3DTOP_MODULATE);
  iPlace = FindMeshState(rcChanged, D3DTSS_COLORARG1);
  if (iPlace >= 0 && rcChanged[iPlace].m_dwValue != D3DTA_TEXTURE)
    Set(dwStage, D3DTSS_COLORARG1, D3DTA_TEXTURE);
  iPlace = FindMeshState(rcChanged, D3DTSS_COLORARG2);
  if (iPlace >= 0 && rcChanged[iPlace].m_dwValue != D3DTA_DIFFUSE)
    Set(dwStage, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
  iPlace = FindMeshState(rcChanged, D3DTSS_ALPHAOP);
  if (iPlace >= 0 && rcChanged[iPlace].m_dwValue != D3DTOP_MODULATE)
    Set(dwStage, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
  iPlace = FindMeshState(rcChanged, D3DTSS_ALPHAARG1);
  if (iPlace >= 0 && rcChanged[iPlace].m_dwValue != D3DTA_TEXTURE)
    Set(dwStage, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
  iPlace = FindMeshState(rcChanged, D3DTSS_ALPHAARG2);
  if (iPlace >= 0 && rcChanged[iPlace].m_dwValue != D3DTA_DIFFUSE)
    Set(dwStage, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
}

#if AOA_VERSION >= AOA_2_9_2
// FUNCTION: AOA_2_9_2 0x567C70
// ?SetPlain@CDxStageStates@@QAEXK@Z
void CDxStageStates::SetPlain(DWORD dwStage) {
  CMeshStates& rcChanged = m_cChanged[dwStage];
  int iPlace = FindMeshState(rcChanged, D3DTSS_COLOROP);
  if (iPlace < 0 || rcChanged[iPlace].m_dwValue != D3DTOP_SELECTARG2)
    Set(dwStage, D3DTSS_COLOROP, D3DTOP_SELECTARG2);
  iPlace = FindMeshState(rcChanged, D3DTSS_COLORARG2);
  if (iPlace >= 0 && rcChanged[iPlace].m_dwValue != D3DTA_DIFFUSE)
    Set(dwStage, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
  iPlace = FindMeshState(rcChanged, D3DTSS_ALPHAOP);
  // a mistake of the original: it looks for one value and sets another
  if (iPlace < 0 || rcChanged[iPlace].m_dwValue != D3DTOP_SELECTARG2)
    Set(dwStage, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
  iPlace = FindMeshState(rcChanged, D3DTSS_ALPHAARG2);
  if (iPlace >= 0 && rcChanged[iPlace].m_dwValue != D3DTA_DIFFUSE)
    Set(dwStage, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
}
#endif

// FUNCTION: AOA_2_8_0 0x55F900
// ?ReadDefaults@CDxStageStates@@QAEXXZ
void CDxStageStates::ReadDefaults() {
  m_cDefaults.SetSize(KNOWN_STAGES);
  m_cChanged.SetSize(m_cDefaults.m_uCount);
  CStr cUnused1;
  CStr cUnused2;
#if AOA_VERSION >= AOA_2_9_2
  IDirect3DDevice7* piDevice = m_piDevice;
#else
  IDirect3DDevice7*& piDevice = m_piDevice;
#endif
  piDevice->SetTextureStageState(0u, D3DTSS_COLOROP, D3DTOP_SELECTARG1);
  piDevice->SetTextureStageState(0u, D3DTSS_COLORARG1, D3DTA_TEXTURE);
  piDevice->SetTextureStageState(0u, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
  piDevice->SetTextureStageState(0u, D3DTSS_MAGFILTER, D3DTFG_LINEAR);
  piDevice->SetTextureStageState(0u, D3DTSS_MINFILTER, D3DTFN_LINEAR);
  piDevice->SetTextureStageState(0u, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
  piDevice->SetTextureStageState(0u, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
  piDevice->SetTextureStageState(0u, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
  SMeshState sState;
  for (unsigned int i = 0u; i < m_cDefaults.GetCount(); i++) {
    m_cDefaults[i].SetSize(STAGE_STATE_COUNT);
    CMeshStates& rcDefaults = m_cDefaults[i];
    memset(rcDefaults.GetList(), 0, rcDefaults.GetCount() * sizeof(SMeshState));
#define READ_STATE(eType)                                                    \
  sState.m_dwType = eType;                                                   \
  if (piDevice->GetTextureStageState(i, eType, &sState.m_dwValue) == D3D_OK) \
    rcDefaults[sState.m_dwType] = sState;
    READ_STATE(D3DTSS_COLOROP)
    READ_STATE(D3DTSS_COLORARG1)
    READ_STATE(D3DTSS_COLORARG2)
    READ_STATE(D3DTSS_ALPHAOP)
    READ_STATE(D3DTSS_ALPHAARG1)
    READ_STATE(D3DTSS_ALPHAARG2)
    READ_STATE(D3DTSS_BUMPENVMAT00)
    READ_STATE(D3DTSS_BUMPENVMAT01)
    READ_STATE(D3DTSS_BUMPENVMAT10)
    READ_STATE(D3DTSS_BUMPENVMAT11)
    READ_STATE(D3DTSS_TEXCOORDINDEX)
    READ_STATE(D3DTSS_ADDRESS)
    READ_STATE(D3DTSS_ADDRESSU)
    READ_STATE(D3DTSS_ADDRESSV)
    READ_STATE(D3DTSS_BORDERCOLOR)
    READ_STATE(D3DTSS_MAGFILTER)
    READ_STATE(D3DTSS_MINFILTER)
    READ_STATE(D3DTSS_MIPFILTER)
    READ_STATE(D3DTSS_MIPMAPLODBIAS)
    READ_STATE(D3DTSS_MAXMIPLEVEL)
    READ_STATE(D3DTSS_MAXANISOTROPY)
    READ_STATE(D3DTSS_BUMPENVLSCALE)
    READ_STATE(D3DTSS_BUMPENVLOFFSET)
#undef READ_STATE
  }
}

// The nine functions from here on turn states into text. Nothing calls them, so
// the linker dropped them from this exe; they are written after the build of
// September 2001 (2.7.1), which still has them (docs/guesses.md). Their names
// are ours. Here they show by "TEXTURE", which stands in this file's place.

const char* GetRenderStateName(DWORD dwState, CStr& rcText) {
  rcText.Empty();
  switch (dwState) {
    case D3DRENDERSTATE_SRCBLEND:
      rcText.Set("SRCBLEND");
      break;
    case D3DRENDERSTATE_DESTBLEND:
      rcText.Set("DESTBLEND");
      break;
    case D3DRENDERSTATE_ALPHAREF:
      rcText.Set("ALPHAREF");
      break;
    case D3DRENDERSTATE_ALPHAFUNC:
      rcText.Set("ALPHAFUNC");
      break;
    case D3DRENDERSTATE_ALPHABLENDENABLE:
      rcText.Set("ALPHABLENDENABLE");
      break;
    case D3DRENDERSTATE_STIPPLEDALPHA:
      rcText.Set("STIPPLEDALPHA");
      break;
    case D3DRENDERSTATE_STIPPLEENABLE:
      rcText.Set("STIPPLEENABLE");
      break;
    case D3DRENDERSTATE_DITHERENABLE:
      rcText.Set("DITHERENABLE");
      break;
    case D3DRENDERSTATE_SPECULARENABLE:
      rcText.Set("SPECULARENABLE");
      break;
    case D3DRENDERSTATE_COLORKEYENABLE:
      rcText.Set("COLORKEYENABLE");
      break;
    case D3DRENDERSTATE_TRANSLUCENTSORTINDEPENDENT:
      rcText.Set("TRANSLUCENTSORTINDEPENDENT");
      break;
    case D3DRENDERSTATE_STENCILENABLE:
      rcText.Set("STENCILENABLE");
      break;
    case D3DRENDERSTATE_STENCILFAIL:
      rcText.Set("STENCILFAIL");
      break;
    case D3DRENDERSTATE_STENCILZFAIL:
      rcText.Set("STENCILZFAIL");
      break;
    case D3DRENDERSTATE_STENCILPASS:
      rcText.Set("STENCILPASS");
      break;
    case D3DRENDERSTATE_STENCILFUNC:
      rcText.Set("STENCILFUNC");
      break;
    case D3DRENDERSTATE_STENCILREF:
      rcText.Set("STENCILREF");
      break;
    case D3DRENDERSTATE_STENCILMASK:
      rcText.Set("STENCILMASK");
      break;
    case D3DRENDERSTATE_STENCILWRITEMASK:
      rcText.Set("STENCILWRITEMASK");
      break;
    case D3DRENDERSTATE_TEXTUREFACTOR:
      rcText.Set("TEXTUREFACTOR");
      break;
  }
  return rcText.Str();
}

const char* GetTextureOpName(DWORD dwOp, CStr& rcText) {
  switch (dwOp) {
    case D3DTOP_DISABLE:
      rcText.Set("DISABLE");
      break;
    case D3DTOP_SELECTARG1:
      rcText.Set("SELECTARG1");
      break;
    case D3DTOP_SELECTARG2:
      rcText.Set("SELECTARG2");
      break;
    case D3DTOP_MODULATE:
      rcText.Set("MODULATE");
      break;
    case D3DTOP_MODULATE2X:
      rcText.Set("MODULATE2X");
      break;
    case D3DTOP_MODULATE4X:
      rcText.Set("MODULATE4X");
      break;
    case D3DTOP_ADD:
      rcText.Set("ADD");
      break;
    case D3DTOP_ADDSIGNED:
      rcText.Set("ADDSIGNED");
      break;
    case D3DTOP_ADDSIGNED2X:
      rcText.Set("ADDSIGNED2X");
      break;
    case D3DTOP_SUBTRACT:
      rcText.Set("SUBTRACT");
      break;
    case D3DTOP_ADDSMOOTH:
      rcText.Set("ADDSMOOTH");
      break;
    case D3DTOP_BLENDDIFFUSEALPHA:
      rcText.Set("BLENDDIFFUSEALPHA");
      break;
    case D3DTOP_BLENDTEXTUREALPHA:
      rcText.Set("BLENDTEXTUREALPHA");
      break;
    case D3DTOP_BLENDFACTORALPHA:
      rcText.Set("BLENDFACTORALPHA");
      break;
    case D3DTOP_BLENDTEXTUREALPHAPM:
      rcText.Set("BLENDTEXTUREALPHAPM");
      break;
    case D3DTOP_BLENDCURRENTALPHA:
      rcText.Set("BLENDCURRENTALPHA");
      break;
    case D3DTOP_PREMODULATE:
      rcText.Set("PREMODULATE");
      break;
    case D3DTOP_MODULATEALPHA_ADDCOLOR:
      rcText.Set("MODULATEALPHA_ADDCOLOR");
      break;
    case D3DTOP_MODULATECOLOR_ADDALPHA:
      rcText.Set("MODULATECOLOR_ADDALPHA");
      break;
    case D3DTOP_MODULATEINVALPHA_ADDCOLOR:
      rcText.Set("MODULATEINVALPHA_ADDCOLOR");
      break;
    case D3DTOP_MODULATEINVCOLOR_ADDALPHA:
      rcText.Set("MODULATEINVCOLOR_ADDALPHA");
      break;
    case D3DTOP_BUMPENVMAP:
      rcText.Set("BUMPENVMAP");
      break;
    case D3DTOP_BUMPENVMAPLUMINANCE:
      rcText.Set("BUMPENVMAPLUMINANCE");
      break;
    case D3DTOP_DOTPRODUCT3:
      rcText.Set("DOTPRODUCT3");
      break;
    default:
      rcText.Set("UnknownOp");
      break;
  }
  return rcText.Str();
}

const char* GetTextureArgName(DWORD dwArg, CStr& rcText) {
  switch (dwArg & ~(D3DTA_COMPLEMENT | D3DTA_ALPHAREPLICATE)) {
    case D3DTA_SELECTMASK:
      rcText.Set("SELECTMASK");
      break;
    case D3DTA_DIFFUSE:
      rcText.Set("DIFFUSE");
      break;
    case D3DTA_CURRENT:
      rcText.Set("CURRENT");
      break;
    case D3DTA_TEXTURE:
      rcText.Set("TEXTURE");
      break;
    case D3DTA_TFACTOR:
      rcText.Set("TFACTOR");
      break;
    default:
      rcText.Set("UnkownFlag");
      break;
  }
  if (dwArg & D3DTA_ALPHAREPLICATE) rcText.Append(" | ALPHAREPLICATE");
  if (dwArg & D3DTA_COMPLEMENT) rcText.Append(" | COMPLEMENT");
  return rcText.Str();
}

const char* GetTextureAddressName(DWORD dwAddress, CStr& rcText) {
  switch (dwAddress) {
    case D3DTADDRESS_WRAP:
      rcText.Set("WRAP");
      break;
    case D3DTADDRESS_MIRROR:
      rcText.Set("MIRROR");
      break;
    case D3DTADDRESS_CLAMP:
      rcText.Set("CLAMP");
      break;
    case D3DTADDRESS_BORDER:
      rcText.Set("BORDER");
      break;
    default:
      rcText.Set("UnknownAddress");
      break;
  }
  return rcText.Str();
}

const char* GetMipFilterName(DWORD dwFilter, CStr& rcText) {
  switch (dwFilter) {
    case D3DTFP_NONE:
      rcText.Set("NONE");
      break;
    case D3DTFP_POINT:
      rcText.Set("POINT");
      break;
    case D3DTFP_LINEAR:
      rcText.Set("LINEAR");
      break;
    default:
      rcText.Set("UnknownMipFilter");
      break;
  }
  return rcText.Str();
}

const char* GetMinFilterName(DWORD dwFilter, CStr& rcText) {
  switch (dwFilter) {
    case D3DTFN_POINT:
      rcText.Set("POINT");
      break;
    case D3DTFN_LINEAR:
      rcText.Set("LINEAR");
      break;
    case D3DTFN_ANISOTROPIC:
      rcText.Set("ANISOTROPIC");
      break;
    default:
      rcText.Set("UnknownMinFilter");
      break;
  }
  return rcText.Str();
}

const char* GetMagFilterName(DWORD dwFilter, CStr& rcText) {
  switch (dwFilter) {
    case D3DTFG_POINT:
      rcText.Set("POINT");
      break;
    case D3DTFG_LINEAR:
      rcText.Set("LINEAR");
      break;
    case D3DTFG_ANISOTROPIC:
      rcText.Set("ANISOTROPIC");
      break;
    default:
      rcText.Set("UnknownMagFilter");
      break;
  }
  return rcText.Str();
}

const char* GetStageStateName(DWORD dwType, CStr& rcText) {
  rcText.Empty();
  switch (dwType) {
    case D3DTSS_COLOROP:
      rcText.Set("COLOROP");
      break;
    case D3DTSS_COLORARG1:
      rcText.Set("COLORARG1");
      break;
    case D3DTSS_COLORARG2:
      rcText.Set("COLORARG2");
      break;
    case D3DTSS_ALPHAOP:
      rcText.Set("ALPHAOP");
      break;
    case D3DTSS_ALPHAARG1:
      rcText.Set("ALPHAARG1");
      break;
    case D3DTSS_ALPHAARG2:
      rcText.Set("ALPHAARG2");
      break;
    case D3DTSS_BUMPENVMAT00:
      rcText.Set("BUMPENVMAT00");
      break;
    case D3DTSS_BUMPENVMAT01:
      rcText.Set("BUMPENVMAT01");
      break;
    case D3DTSS_BUMPENVMAT10:
      rcText.Set("BUMPENVMAT10");
      break;
    case D3DTSS_BUMPENVMAT11:
      rcText.Set("BUMPENVMAT11");
      break;
    case D3DTSS_TEXCOORDINDEX:
      rcText.Set("TEXCOORDINDEX");
      break;
    case D3DTSS_ADDRESS:
      rcText.Set("ADDRESS");
      break;
    case D3DTSS_ADDRESSU:
      rcText.Set("ADDRESSU");
      break;
    case D3DTSS_ADDRESSV:
      rcText.Set("ADDRESSV");
      break;
    case D3DTSS_BORDERCOLOR:
      rcText.Set("BORDERCOLOR");
      break;
    case D3DTSS_MAGFILTER:
      rcText.Set("MAGFILTER");
      break;
    case D3DTSS_MINFILTER:
      rcText.Set("MINFILTER");
      break;
    case D3DTSS_MIPFILTER:
      rcText.Set("MIPFILTER");
      break;
    case D3DTSS_MIPMAPLODBIAS:
      rcText.Set("MIPMAPLODBIAS");
      break;
    case D3DTSS_MAXMIPLEVEL:
      rcText.Set("MAXMIPLEVEL");
      break;
    case D3DTSS_MAXANISOTROPY:
      rcText.Set("MAXANISOTROPY");
      break;
    case D3DTSS_BUMPENVLSCALE:
      rcText.Set("BUMPENVLSCALE");
      break;
    case D3DTSS_BUMPENVLOFFSET:
      rcText.Set("BUMPENVLOFFSET");
      break;
  }
  return rcText.Str();
}

const char* GetStageStateText(DWORD dwType, DWORD dwValue, CStr& rcText) {
  rcText.Empty();
  switch (dwType) {
    case D3DTSS_COLOROP:
    case D3DTSS_ALPHAOP:
      rcText.Set(GetTextureOpName(dwValue, rcText));
      break;
    case D3DTSS_COLORARG1:
    case D3DTSS_COLORARG2:
    case D3DTSS_ALPHAARG1:
    case D3DTSS_ALPHAARG2:
      rcText.Set(GetTextureArgName(dwValue, rcText));
      break;
    case D3DTSS_BUMPENVMAT00:
    case D3DTSS_BUMPENVMAT01:
    case D3DTSS_BUMPENVMAT10:
    case D3DTSS_BUMPENVMAT11:
    case D3DTSS_BUMPENVLSCALE:
    case D3DTSS_BUMPENVLOFFSET:
      rcText.Format("%.3f", *(float*)&dwValue);
      break;
    case D3DTSS_TEXCOORDINDEX:
    case D3DTSS_MIPMAPLODBIAS:
    case D3DTSS_MAXMIPLEVEL:
    case D3DTSS_MAXANISOTROPY:
      rcText.Format("%d", dwValue);
      break;
    case D3DTSS_ADDRESS:
    case D3DTSS_ADDRESSU:
    case D3DTSS_ADDRESSV:
      rcText.Set(GetTextureAddressName(dwValue, rcText));
      break;
    case D3DTSS_MAGFILTER:
      rcText.Set(GetMagFilterName(dwValue, rcText));
      break;
    case D3DTSS_MINFILTER:
      rcText.Set(GetMinFilterName(dwValue, rcText));
      break;
    case D3DTSS_MIPFILTER:
      rcText.Set(GetMipFilterName(dwValue, rcText));
      break;
    case D3DTSS_BORDERCOLOR:
      rcText.Format("RGBA(%d %d %d %d)", RGBA_GETRED(dwValue),
                    RGBA_GETGREEN(dwValue), RGBA_GETBLUE(dwValue),
                    RGBA_GETALPHA(dwValue));
      break;
  }
  return rcText.Str();
}
