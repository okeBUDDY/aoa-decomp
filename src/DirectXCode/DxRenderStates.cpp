// Render state cache. Its original file name is not known (0x53e9f0-0x53f1df).
#include "Str.hpp"
#include "WinTypes.hpp"
#include <d3d.h>
#include "Dx7Api.hpp"
#include "GfxMesh.hpp"

// FUNCTION: AOA_2_8_0 0x53e9f0
// ??0CDxRenderStates@@QAE@XZ
CDxRenderStates::CDxRenderStates()
    : m_cDefaults(true), m_cChanged(true)
{
    m_pDevice = NULL;
}

// FUNCTION: AOA_2_8_0 0x53ea20
// ?Init@CDxRenderStates@@QAEXPAUIDirect3DDevice7@@@Z
void CDxRenderStates::Init(IDirect3DDevice7* pDevice)
{
    m_pDevice = pDevice;
    m_pDevice->SetRenderState(D3DRENDERSTATE_ZENABLE, TRUE);
    m_pDevice->SetRenderState(D3DRENDERSTATE_ZWRITEENABLE, TRUE);
    m_pDevice->SetRenderState(D3DRENDERSTATE_SHADEMODE, D3DSHADE_GOURAUD);
    m_pDevice->SetRenderState(D3DRENDERSTATE_CULLMODE, D3DCULL_CCW);
    m_pDevice->SetRenderState(D3DRENDERSTATE_DITHERENABLE, TRUE);
    m_pDevice->SetRenderState(D3DRENDERSTATE_TEXTUREPERSPECTIVE, TRUE);
    m_pDevice->SetRenderState(D3DRENDERSTATE_EXTENTS, FALSE);
    m_pDevice->SetRenderState(D3DRENDERSTATE_LIGHTING, TRUE);
    m_pDevice->SetRenderState(D3DRENDERSTATE_CLIPPING, TRUE);
    ReadDefaults();
}

// FUNCTION: AOA_2_8_0 0x53eab0
// ?SetDefault@CDxRenderStates@@QAEXW4_D3DRENDERSTATETYPE@@K@Z
void CDxRenderStates::SetDefault(D3DRENDERSTATETYPE eState, DWORD dwValue)
{
    m_cDefaults[eState].m_dwValue = dwValue;
    FindMeshState(m_cChanged, eState);
    Set(eState, dwValue);
}

// FUNCTION: AOA_2_8_0 0x53eaf0
// ?Reset@CDxRenderStates@@QAEXXZ
void CDxRenderStates::Reset()
{
    if (m_pDevice == NULL)
        return;
    for (unsigned int i = 0; i < m_cChanged.m_uCount; i++)
    {
        SMeshState* psState = &m_cDefaults[m_cChanged[i].m_dwType];
        if (psState->m_dwType != 0)
            m_pDevice->SetRenderState((D3DRENDERSTATETYPE)psState->m_dwType, psState->m_dwValue);
    }
    m_cChanged.Remove(-1, -1);
}

// FUNCTION: AOA_2_8_0 0x53eb60
// ?MakeList@CDxRenderStates@@SAXPAV?$CVarArray@USMeshState@@@@_N1M@Z
void CDxRenderStates::MakeList(CVarArray<SMeshState>* pcStates, bool bBlend, bool bAdd, float fAlphaRef)
{
    PUT_STATE(pcStates, D3DRENDERSTATE_ALPHABLENDENABLE, bBlend ? true : false);
    PUT_STATE(pcStates, D3DRENDERSTATE_SRCBLEND, D3DBLEND_SRCALPHA);
    PUT_STATE(pcStates, D3DRENDERSTATE_DESTBLEND, bAdd ? D3DBLEND_ONE : D3DBLEND_INVSRCALPHA);
    DWORD dwTest;
    PUT_STATE(pcStates, D3DRENDERSTATE_ALPHATESTENABLE, (dwTest = fAlphaRef >= 0.0f ? true : false));
    PUT_STATE(pcStates, D3DRENDERSTATE_ALPHAFUNC, (dwTest = dwTest ? D3DCMP_GREATEREQUAL : D3DCMP_ALWAYS));
    if (dwTest)
    {
        PUT_STATE(pcStates, D3DRENDERSTATE_ALPHAREF, (DWORD)(fAlphaRef * 255.0f));
    }
}

// FUNCTION: AOA_2_8_0 0x53ed70
// ?SetAll@CDxRenderStates@@QAEHPAV?$CVarArray@USMeshState@@@@_N@Z
int CDxRenderStates::SetAll(CVarArray<SMeshState>* pcStates, bool bReset)
{
    int iPlace = 0;
    if (m_pDevice == NULL)
        return 0;
    int iChanges = 0;
    if (bReset)
    {
        unsigned int uCount = m_cChanged.m_uCount;
        for (unsigned int i = 0; i < uCount; i++)
        {
            if (FindMeshState(*pcStates, m_cChanged[iPlace].m_dwType) < 0)
            {
                SMeshState* psState = &m_cDefaults[m_cChanged[iPlace].m_dwType];
                m_pDevice->SetRenderState((D3DRENDERSTATETYPE)psState->m_dwType, psState->m_dwValue);
                m_cChanged.Remove(iPlace, iPlace);
                iChanges++;
            }
            else
                iPlace++;
        }
    }
    for (unsigned int i = 0; i < pcStates->m_uCount; i++)
    {
        int iPlace = FindMeshState(m_cChanged, (*pcStates)[i].m_dwType);
        if (m_cDefaults[(*pcStates)[i].m_dwType].m_dwValue == (*pcStates)[i].m_dwValue)
        {
            if (iPlace < 0)
                continue;
            m_cChanged.Remove(iPlace, iPlace);
        }
        else if (iPlace >= 0)
        {
            if (m_cChanged[iPlace].m_dwValue == (*pcStates)[i].m_dwValue)
                continue;
            m_cChanged[iPlace].m_dwValue = (*pcStates)[i].m_dwValue;
        }
        else
            m_cChanged.Add((*pcStates)[i]);
        m_pDevice->SetRenderState((D3DRENDERSTATETYPE)(*pcStates)[i].m_dwType, (*pcStates)[i].m_dwValue);
        iChanges++;
    }
    return iChanges;
}

// FUNCTION: AOA_2_8_0 0x53eff0
// ?Set@CDxRenderStates@@QAEXW4_D3DRENDERSTATETYPE@@K@Z
void CDxRenderStates::Set(D3DRENDERSTATETYPE eState, DWORD dwValue)
{
    if (m_pDevice == NULL)
        return;
    int iPlace = FindMeshState(m_cChanged, eState);
    if (m_cDefaults[eState].m_dwValue == dwValue)
    {
        if (iPlace >= 0)
            m_cChanged.Remove(iPlace, iPlace);
    }
    else if (iPlace >= 0)
    {
        if (m_cChanged[iPlace].m_dwValue != dwValue)
            m_cChanged[iPlace].m_dwValue = dwValue;
    }
    else
        m_cChanged.Add(SMeshState(eState, dwValue));
    m_pDevice->SetRenderState(eState, dwValue);
}

// FUNCTION: AOA_2_8_0 0x53f110
// ?ReadDefaults@CDxRenderStates@@QAEXXZ
void CDxRenderStates::ReadDefaults()
{
    CVarArray<SMeshState>& rcDef = m_cDefaults;
    rcDef.SetSize(153);
    memset(rcDef.GetList(), 0, rcDef.GetCount() * sizeof(SMeshState));
    CStr cUnused1;
    CStr cUnused2;
    for (unsigned int i = 0; i < rcDef.m_uCount; i++)
    {
        SMeshState sState;
        sState.m_dwType = i;
        if (m_pDevice->GetRenderState((D3DRENDERSTATETYPE)i, &sState.m_dwValue) == D3D_OK)
        {
            rcDef[sState.m_dwType] = sState;
        }
    }
}
