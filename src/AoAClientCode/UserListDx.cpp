// AoAClientCode\UserListDx.cpp: the in-game roster window (CTimeWinDx,
// ctor 0x47dad0). Only the per-frame update is decompiled so far.
#include "StdAfx.h"
#include "AoAScene.h"
#include "../DirectXCode/Dx7Api.hpp"

// FUNCTION: 0x47f750
void CTimeWinDx::Update(DWORD dwNow)
{
    if (m_pcList->m_bSection1Dirty)
        Unknown482300(dwNow);
    if (m_pcList->m_bSection2Dirty)
        Unknown481ee0(dwNow);
}

// FUNCTION: 0x483280
void CTimeWinDx::Draw(IDirect3DDevice7* piDevice)
{
    if (!m_bShown)
        return;
    CDxRenderStates* pcStates = &g_pDx7Api->m_cRenderStates;
    CDxStageStates* pcStages = &m_pc3D->m_cStageStates;
    pcStates->Set(D3DRENDERSTATE_SRCBLEND, D3DBLEND_SRCALPHA);
    pcStates->Set(D3DRENDERSTATE_DESTBLEND, D3DBLEND_INVSRCALPHA);
    pcStates->Set(D3DRENDERSTATE_ZENABLE, FALSE);
    pcStates->Set(D3DRENDERSTATE_ALPHABLENDENABLE, TRUE);
    pcStages->Set(0, D3DTSS_COLOROP, D3DTOP_SELECTARG2);
    pcStages->Set(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
    pcStages->Set(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG2);
    pcStages->Set(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
    m_cFrame.Draw(piDevice, -1);
    pcStages->Set(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
    pcStages->Set(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
    pcStages->Set(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
    pcStages->Set(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
    pcStages->Set(0, D3DTSS_MINFILTER, D3DTFN_POINT);
    pcStages->Set(0, D3DTSS_MAGFILTER, D3DTFG_POINT);
    for (unsigned int i = 0; i < m_cItems.m_uCount; i++)
    {
        SItem* psItem = &m_cItems.m_pacList[i];
        if (psItem->m_bShown)
        {
            g_pDx7Api->m_pImageMgr->SetTexture(psItem->m_dwTexture, 0, 0);
            int iVertices = psItem->m_iVertices;
            if (m_bHighlight && m_uHighlight == i)
                iVertices += 4;
            psItem->m_cList.DrawCount(piDevice, iVertices, (iVertices >> 2) * 6, 0);
        }
    }
    m_cTexture.Select(0);
    m_cBackground.Draw(piDevice, 0);
    int iVertices = 0;
    for (unsigned int j = 0; j < 20; j++)
    {
        if (m_pcList->m_asEntries[j].m_bActive)
        {
            iVertices += 4;
            if (j == 10)
                iVertices += 8;
        }
    }
    m_cRows.DrawCount(piDevice, iVertices, (iVertices >> 2) * 6, 0);
    pcStates->Set(D3DRENDERSTATE_ALPHABLENDENABLE, FALSE);
    pcStates->Set(D3DRENDERSTATE_ZENABLE, TRUE);
}
