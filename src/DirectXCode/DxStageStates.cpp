// Texture stage state cache. Its original file name is not known
// (0x55ec60-0x55ff3f).
#include "Str.hpp"
#include "WinTypes.hpp"
#include <d3d.h>
#include "Dx3DSurface.hpp"
#include "GfxMesh.hpp"

inline int CDxStageStates::FindChanged(DWORD dwStage, DWORD dwType)
{
    if (dwStage >= m_cChanged.m_uCount)
        return -1;
    CMeshStates& rcChanged = m_cChanged[dwStage];
    return FindMeshState(rcChanged, dwType);
}

// FUNCTION: AOA_2_8_0 0x55ec60
// ??0CDxStageStates@@QAE@XZ
CDxStageStates::CDxStageStates()
{
    m_pDevice = NULL;
}

// FUNCTION: AOA_2_8_0 0x55ec90
// ?Init@CDxStageStates@@QAEXPAUIDirect3DDevice7@@@Z
void CDxStageStates::Init(IDirect3DDevice7* pDevice)
{
    m_pDevice = pDevice;
    ReadDefaults();
}

// FUNCTION: AOA_2_8_0 0x55eca0
// ?Reset@CDxStageStates@@QAEXK@Z
void CDxStageStates::Reset(DWORD dwStage)
{
    if (m_pDevice == NULL || dwStage >= m_cDefaults.m_uCount)
        return;
    CMeshStates& rcChanged = m_cChanged[dwStage];
    CMeshStates& rcDefaults = m_cDefaults[dwStage];
    for (unsigned int i = 0; i < rcChanged.m_uCount; i++)
    {
        SMeshState* psState = &rcDefaults[rcChanged[i].m_dwType];
        if (psState->m_dwType != 0)
            m_pDevice->SetTextureStageState(dwStage, (D3DTEXTURESTAGESTATETYPE)psState->m_dwType, psState->m_dwValue);
    }
    rcChanged.Remove(-1, -1);
}

// FUNCTION: AOA_2_8_0 0x55ed30
// ?SetAll@CDxStageStates@@QAEHKPAV?$CVarArray@USMeshState@@@@_N@Z
int CDxStageStates::SetAll(DWORD dwStage, CVarArray<SMeshState>* pcStates, bool bReset)
{
    int iPlace = 0;
    if (m_pDevice == NULL || dwStage >= m_cDefaults.m_uCount)
        return 0;
    int iChanges = 0;
    CMeshStates& rcDefaults = m_cDefaults[dwStage];
    CMeshStates& rcChanged = m_cChanged[dwStage];
    if (bReset)
    {
        unsigned int uCount = rcChanged.m_uCount;
        for (unsigned int i = 0; i < uCount; i++)
        {
            if (FindMeshState(*pcStates, rcChanged[iPlace].m_dwType) < 0)
            {
                SMeshState* psState = &rcDefaults[rcChanged[iPlace].m_dwType];
                m_pDevice->SetTextureStageState(dwStage, (D3DTEXTURESTAGESTATETYPE)psState->m_dwType, psState->m_dwValue);
                rcChanged.Remove(iPlace, iPlace);
                iChanges++;
            }
            else
                iPlace++;
        }
    }
    for (unsigned int i = 0; i < pcStates->m_uCount; i++)
    {
        int iPlace = FindChanged(dwStage, (*pcStates)[i].m_dwType);
        if (rcDefaults[(*pcStates)[i].m_dwType].m_dwValue == (*pcStates)[i].m_dwValue)
        {
            if (iPlace < 0)
                continue;
            rcChanged.Remove(iPlace, iPlace);
        }
        else if (iPlace >= 0)
        {
            if (rcChanged[iPlace].m_dwValue == (*pcStates)[i].m_dwValue)
                continue;
            rcChanged[iPlace].m_dwValue = (*pcStates)[i].m_dwValue;
        }
        else
            rcChanged.Add((*pcStates)[i]);
        m_pDevice->SetTextureStageState(dwStage, (D3DTEXTURESTAGESTATETYPE)(*pcStates)[i].m_dwType, (*pcStates)[i].m_dwValue);
        iChanges++;
    }
    return iChanges;
}

// FUNCTION: AOA_2_8_0 0x55f020
// ?Set@CDxStageStates@@QAEHKW4_D3DTEXTURESTAGESTATETYPE@@K@Z
BOOL CDxStageStates::Set(DWORD dwStage, D3DTEXTURESTAGESTATETYPE eType, DWORD dwValue)
{
    if (m_pDevice == NULL || dwStage >= m_cDefaults.m_uCount)
        return FALSE;
    CMeshStates& rcDefaults = m_cDefaults[dwStage];
    CMeshStates& rcChanged = m_cChanged[dwStage];
    int iPlace = FindChanged(dwStage, eType);
    if (rcDefaults[eType].m_dwValue == dwValue)
    {
        if (iPlace < 0)
            return FALSE;
        rcChanged.Remove(iPlace, iPlace);
    }
    else if (iPlace >= 0)
    {
        if (rcChanged[iPlace].m_dwValue == dwValue)
            return FALSE;
        rcChanged[iPlace].m_dwValue = dwValue;
    }
    else
        rcChanged.Add(SMeshState(eType, dwValue));
    m_pDevice->SetTextureStageState(dwStage, eType, dwValue);
    return TRUE;
}

// FUNCTION: AOA_2_8_0 0x55f180
// ?MakeList@CDxStageStates@@SAXPAV?$CVarArray@USMeshState@@@@_N111@Z
void CDxStageStates::MakeList(CVarArray<SMeshState>* pcStates, bool bModulate, bool bLinear, bool bMip, bool bWrap)
{
    if (bModulate)
    {
        PUT_STATE(pcStates, D3DTSS_COLOROP, D3DTOP_MODULATE);
        PUT_STATE(pcStates, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
    }
    else
    {
        PUT_STATE(pcStates, D3DTSS_COLOROP, D3DTOP_SELECTARG1);
    }
    PUT_STATE(pcStates, D3DTSS_COLORARG1, D3DTA_TEXTURE);
    if (bLinear)
    {
        PUT_STATE(pcStates, D3DTSS_MAGFILTER, D3DTFG_LINEAR);
        PUT_STATE(pcStates, D3DTSS_MINFILTER, D3DTFN_LINEAR);
    }
    else
    {
        PUT_STATE(pcStates, D3DTSS_MAGFILTER, D3DTFG_POINT);
        PUT_STATE(pcStates, D3DTSS_MINFILTER, D3DTFN_POINT);
    }
    if (bMip)
    {
        PUT_STATE(pcStates, D3DTSS_ADDRESS, D3DTADDRESS_CLAMP);
    }
    else
    {
        PUT_STATE(pcStates, D3DTSS_ADDRESS, D3DTADDRESS_WRAP);
    }
    if (bWrap)
    {
        if (bModulate)
        {
            PUT_STATE(pcStates, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
            PUT_STATE(pcStates, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
        }
        else
        {
            PUT_STATE(pcStates, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);
        }
        PUT_STATE(pcStates, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
    }
    else
    {
        PUT_STATE(pcStates, D3DTSS_ALPHAOP, D3DTOP_DISABLE);
    }
}

// FUNCTION: AOA_2_8_0 0x55f620
// ?MakePlainList@CDxStageStates@@SAXPAV?$CVarArray@USMeshState@@@@_N@Z
void CDxStageStates::MakePlainList(CVarArray<SMeshState>* pcStates, bool bAlpha)
{
    PUT_STATE(pcStates, D3DTSS_COLOROP, D3DTOP_SELECTARG2);
    PUT_STATE(pcStates, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
    if (bAlpha)
    {
        PUT_STATE(pcStates, D3DTSS_ALPHAOP, D3DTOP_SELECTARG2);
        PUT_STATE(pcStates, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
    }
    else
    {
        PUT_STATE(pcStates, D3DTSS_ALPHAOP, D3DTOP_DISABLE);
    }
}

// FUNCTION: AOA_2_8_0 0x55f7a0
// ?SetModulate@CDxStageStates@@QAEXK@Z
void CDxStageStates::SetModulate(DWORD dwStage)
{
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

// FUNCTION: AOA_2_8_0 0x55f900
// ?ReadDefaults@CDxStageStates@@QAEXXZ
void CDxStageStates::ReadDefaults()
{
    m_cDefaults.SetSize(3);
    m_cChanged.SetSize(m_cDefaults.m_uCount);
    CStr cUnused1;
    CStr cUnused2;
    m_pDevice->SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_SELECTARG1);
    m_pDevice->SetTextureStageState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
    m_pDevice->SetTextureStageState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
    m_pDevice->SetTextureStageState(0, D3DTSS_MAGFILTER, D3DTFG_LINEAR);
    m_pDevice->SetTextureStageState(0, D3DTSS_MINFILTER, D3DTFN_LINEAR);
    m_pDevice->SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
    m_pDevice->SetTextureStageState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
    m_pDevice->SetTextureStageState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
    for (unsigned int i = 0; i < m_cDefaults.m_uCount; i++)
    {
        m_cDefaults[i].SetSize(32);
        CMeshStates& rcDefaults = m_cDefaults[i];
        memset(rcDefaults.GetList(), 0, rcDefaults.GetCount() * sizeof(SMeshState));
        SMeshState sState;
#define READ_STATE(eType) \
        sState.m_dwType = eType; \
        if (m_pDevice->GetTextureStageState(i, eType, &sState.m_dwValue) == D3D_OK) \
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
