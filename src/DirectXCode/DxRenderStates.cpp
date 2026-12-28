// Render state cache. Its original file name is not known (0x53E9F0-0x53F1DF).
#include <d3d.h>
#include "Dx7Api.hpp"
#include "GfxMesh.hpp"
#include "Str.hpp"
#include "WinTypes.hpp"

// 2.9.2 has numbers where the older builds have bools
#if AOA_VERSION >= AOA_2_9_2
#define TO_STATE(bOn) ((bOn) ? TRUE : FALSE)
#define SET_RESULT(bSet) return bSet
#else
#define TO_STATE(bOn) ((bOn) ? true : false)
#define SET_RESULT(bSet) return
#endif
#define RENDER_STATE_COUNT 153u  // one more than the last D3DRENDERSTATE_

// FUNCTION: AOA_2_8_0 0x53E9F0
// ??0CDxRenderStates@@QAE@XZ
CDxRenderStates::CDxRenderStates() : m_cDefaults(true), m_cChanged(true) {
  m_piDevice = NULL;
}

// FUNCTION: AOA_2_8_0 0x53EA20
// ?Init@CDxRenderStates@@QAEXPAUIDirect3DDevice7@@@Z
void CDxRenderStates::Init(IDirect3DDevice7* pDevice) {
  m_piDevice = pDevice;
#if AOA_VERSION >= AOA_2_9_2
  IDirect3DDevice7* piDevice = pDevice;
#else
  IDirect3DDevice7*& piDevice = m_piDevice;
#endif
  piDevice->SetRenderState(D3DRENDERSTATE_ZENABLE, TRUE);
  piDevice->SetRenderState(D3DRENDERSTATE_ZWRITEENABLE, TRUE);
  piDevice->SetRenderState(D3DRENDERSTATE_SHADEMODE, D3DSHADE_GOURAUD);
  piDevice->SetRenderState(D3DRENDERSTATE_CULLMODE, D3DCULL_CCW);
  piDevice->SetRenderState(D3DRENDERSTATE_DITHERENABLE, TRUE);
  piDevice->SetRenderState(D3DRENDERSTATE_TEXTUREPERSPECTIVE, TRUE);
  piDevice->SetRenderState(D3DRENDERSTATE_EXTENTS, FALSE);
  piDevice->SetRenderState(D3DRENDERSTATE_LIGHTING, TRUE);
  piDevice->SetRenderState(D3DRENDERSTATE_CLIPPING, TRUE);
  ReadDefaults();
}

// FUNCTION: AOA_2_8_0 0x53EAB0
// ?SetDefault@CDxRenderStates@@QAEXW4_D3DRENDERSTATETYPE@@K@Z
void CDxRenderStates::SetDefault(D3DRENDERSTATETYPE eState, DWORD dwValue) {
  m_cDefaults[eState].m_dwValue = dwValue;
  FindMeshState(m_cChanged, eState);
  Set(eState, dwValue);
}

// FUNCTION: AOA_2_8_0 0x53EAF0
// ?Reset@CDxRenderStates@@QAEXXZ
void CDxRenderStates::Reset() {
#if AOA_VERSION >= AOA_2_9_2
  IDirect3DDevice7* piDevice = m_piDevice;
#else
  IDirect3DDevice7*& piDevice = m_piDevice;
#endif
  if (piDevice == NULL) return;
  for (unsigned int i = 0u; i < m_cChanged.m_uCount; i++) {
    SMeshState* psState = &m_cDefaults[m_cChanged[i].m_dwType];
    if (psState->m_dwType != 0u)
      piDevice->SetRenderState((D3DRENDERSTATETYPE)psState->m_dwType,
                               psState->m_dwValue);
  }
  m_cChanged.RemoveAll();
}

// FUNCTION: AOA_2_8_0 0x53EB60
// ?MakeList@CDxRenderStates@@SAXPAV?$CVarArray@USMeshState@@@@_N1M@Z
void CDxRenderStates::MakeList(CVarArray<SMeshState>* pcStates, bool bBlend,
                               bool bAdd, float fAlphaRef) {
  PUT_STATE(pcStates, D3DRENDERSTATE_ALPHABLENDENABLE, TO_STATE(bBlend));
  PUT_STATE(pcStates, D3DRENDERSTATE_SRCBLEND, D3DBLEND_SRCALPHA);
  PUT_STATE(pcStates, D3DRENDERSTATE_DESTBLEND,
            bAdd ? D3DBLEND_ONE : D3DBLEND_INVSRCALPHA);
  DWORD dwAlphaTest;
  PUT_STATE(pcStates, D3DRENDERSTATE_ALPHATESTENABLE,
            (dwAlphaTest = TO_STATE(fAlphaRef >= 0.0f)));
  PUT_STATE(pcStates, D3DRENDERSTATE_ALPHAFUNC,
            (dwAlphaTest = dwAlphaTest ? D3DCMP_GREATEREQUAL : D3DCMP_ALWAYS));
  if (dwAlphaTest) {
    PUT_STATE(pcStates, D3DRENDERSTATE_ALPHAREF,
              (DWORD)(fAlphaRef * COLOR_MAX_F));
  }
}

// FUNCTION: AOA_2_8_0 0x53ED70
// ?SetAll@CDxRenderStates@@QAEHPAV?$CVarArray@USMeshState@@@@_N@Z
int CDxRenderStates::SetAll(CVarArray<SMeshState>* pcStates, bool bReset) {
  int iPlace = 0;
#if AOA_VERSION >= AOA_2_9_2
  IDirect3DDevice7* piDevice = m_piDevice;
#else
  IDirect3DDevice7*& piDevice = m_piDevice;
#endif
  if (piDevice == NULL) return 0;
  int iChanges = 0;
  if (bReset) {
    unsigned int uCount = m_cChanged.m_uCount;
    for (unsigned int i = 0u; i < uCount; i++) {
      if (FindMeshState(*pcStates, m_cChanged[iPlace].m_dwType) < 0) {
        SMeshState* psState = &m_cDefaults[m_cChanged[iPlace].m_dwType];
        piDevice->SetRenderState((D3DRENDERSTATETYPE)psState->m_dwType,
                                 psState->m_dwValue);
        m_cChanged.Remove(iPlace, iPlace);
        iChanges++;
      } else
        iPlace++;
    }
  }
  for (unsigned int i = 0u; i < pcStates->m_uCount; i++) {
    int iPlace = FindMeshState(m_cChanged, (*pcStates)[i].m_dwType);
    if (m_cDefaults[(*pcStates)[i].m_dwType].m_dwValue ==
        (*pcStates)[i].m_dwValue) {
      if (iPlace < 0) continue;
      m_cChanged.Remove(iPlace, iPlace);
    } else if (iPlace >= 0) {
      if (m_cChanged[iPlace].m_dwValue == (*pcStates)[i].m_dwValue) continue;
      m_cChanged[iPlace].m_dwValue = (*pcStates)[i].m_dwValue;
    } else
      m_cChanged.Add((*pcStates)[i]);
    piDevice->SetRenderState((D3DRENDERSTATETYPE)(*pcStates)[i].m_dwType,
                             (*pcStates)[i].m_dwValue);
    iChanges++;
  }
  return iChanges;
}

#if AOA_VERSION >= AOA_2_9_2
// FUNCTION: AOA_2_9_2 0x566DF0
// ?Set@CDxRenderStates@@QAEHW4_D3DRENDERSTATETYPE@@K@Z
BOOL CDxRenderStates::Set(D3DRENDERSTATETYPE eState, DWORD dwValue) {
#else
// FUNCTION: AOA_2_8_0 0x53EFF0
// ?Set@CDxRenderStates@@QAEXW4_D3DRENDERSTATETYPE@@K@Z
void CDxRenderStates::Set(D3DRENDERSTATETYPE eState, DWORD dwValue) {
#endif
#if AOA_VERSION >= AOA_2_9_2
  IDirect3DDevice7* piDevice = m_piDevice;
#else
  IDirect3DDevice7*& piDevice = m_piDevice;
#endif
  if (piDevice == NULL) SET_RESULT(FALSE);
  int iPlace = FindMeshState(m_cChanged, eState);
  if (m_cDefaults[eState].m_dwValue == dwValue) {
    if (iPlace >= 0) m_cChanged.Remove(iPlace, iPlace);
  } else if (iPlace >= 0) {
    if (m_cChanged[iPlace].m_dwValue != dwValue)
      m_cChanged[iPlace].m_dwValue = dwValue;
  } else
    m_cChanged.Add(SMeshState(eState, dwValue));
  piDevice->SetRenderState(eState, dwValue);
  SET_RESULT(TRUE);
}

// FUNCTION: AOA_2_8_0 0x53F110
// ?ReadDefaults@CDxRenderStates@@QAEXXZ
void CDxRenderStates::ReadDefaults() {
  CVarArray<SMeshState>& rcDef = m_cDefaults;
  rcDef.SetSize(RENDER_STATE_COUNT);
  memset(rcDef.GetList(), 0, rcDef.GetCount() * sizeof(SMeshState));
  CStr cUnused1;
  CStr cUnused2;
#if AOA_VERSION >= AOA_2_9_2
  IDirect3DDevice7* piDevice = m_piDevice;
#else
  IDirect3DDevice7*& piDevice = m_piDevice;
#endif
  SMeshState sState;
  for (unsigned int i = 0u; i < rcDef.m_uCount; i++) {
    sState.m_dwType = i;
    if (piDevice->GetRenderState((D3DRENDERSTATETYPE)i, &sState.m_dwValue) ==
        D3D_OK) {
      rcDef[sState.m_dwType] = sState;
    }
  }
}
