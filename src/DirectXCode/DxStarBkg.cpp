// The stars behind everything (original: D:\dv\aoa\src\DirectXCode\DxStarBkg.cpp,
// 0x548380-0x54865d).
#include "../AoAClientCode/StdAfx.h"
#include "../UtilCode/AoAAssert.hpp"
#include "../AoAClientCode/AoAGame.h"
#include "Dx3DSurface.hpp"
#include "DxStarBkg.hpp"

#define STAR_VERTEX     (D3DFVF_XYZ | D3DFVF_DIFFUSE)
#define g_pcGfx         g_pDx7Api

// FUNCTION: 0x548380 ??0CDxStarmap@@QAE@XZ
CDxStarmap::CDxStarmap()
{
    m_iStarCount = 0;
    m_cLists.SetSize(ceListCount);
    for (unsigned int i = 0; i < m_cLists.GetCount(); i++)
    {
        DWORD dwFVF = STAR_VERTEX;
        D3DPRIMITIVETYPE eType = D3DPT_TRIANGLELIST;
        switch (i)
        {
        case ceListStars:
            eType = D3DPT_POINTLIST;
            break;
        case ceListQuads:
            dwFVF = STAR_VERTEX | D3DFVF_TEX1;
            break;
        }
        m_cLists[i].m_ePrimType = eType;
        m_cLists[i].SetFVF(dwFVF);
        m_cLists[i].Rebuild();
    }
}

// FUNCTION: 0x548450 ??1CDxStarmap@@QAE@XZ
CDxStarmap::~CDxStarmap()
{
}

// FUNCTION: 0x548490 ?SetTarget@CDxStarmap@@QAEXPAVCDx3DSurface@@@Z
void CDxStarmap::SetTarget(CDx3DSurface* pcTarget)
{
#line 48 "D:\\dv\\aoa\\src\\DirectXCode\\DxStarBkg.cpp"
    AOA_ASSERT(pcTarget);
    m_pcTarget = pcTarget;
}

// FUNCTION: 0x5484d0 ?Draw@CDxStarmap@@QAEXPAUIDirect3DDevice7@@@Z
void CDxStarmap::Draw(IDirect3DDevice7* piDevice)
{
    CDxStageStates* pcStages = &m_pcTarget->m_cStageStates;
    pcStages->Set(0, D3DTSS_COLOROP, D3DTOP_SELECTARG2);
    pcStages->Set(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
#line 59
    AOA_ASSERT(g_pcGfx);
    AOA_ASSERT(g_pcGfx->GetImageMgr());
    if (m_iStarCount)
        m_cLists[ceListStars].DrawCount(piDevice, m_iStarCount, -1, 0);
}

// FUNCTION: 0x548580 ?SetStars@CDxStarmap@@QAEXAAV?$CVarArray@USStar@CDxStarmap@@@@@Z
void CDxStarmap::SetStars(CVarArray<SStar>& cStarList)
{
#line 73
    AOA_ASSERT(m_pcTarget);
    AOA_ASSERT(cStarList.GetCount());
    for (unsigned int i = 0; i < m_cLists.GetCount(); i++)
        m_cLists[i].Empty();
    CGfxList* pcList = &m_cLists[ceListStars];
    m_iStarCount = cStarList.GetCount();
    pcList->AddVertices(m_iStarCount, false);
    for (unsigned int j = 0; j < cStarList.GetCount(); j++)
    {
        pcList->SetVertex(j, cStarList[j].m_vPos.x, cStarList[j].m_vPos.y, cStarList[j].m_vPos.z);
        pcList->SetColor(j, 1, cStarList[j].m_dwColor);
    }
}
