// AoAClientCode\MentorDisplay.cpp: the new-player help display (CMentorDisplay,
// ctor 0x46eb00). Only Draw is decompiled so far.
#include "StdAfx.h"
#include "AoAScene.h"
#include "../DirectXCode/Dx7Api.hpp"

// FUNCTION: 0x470000
void CMentorDisplay::Draw(IDirect3DDevice7* piDevice, bool bScene)
{
    if (!m_bShown)
        return;
    CDxStageStates* pcStages = &m_pc3D->m_cStageStates;
    pcStages->Set(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
    pcStages->Set(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
    pcStages->Set(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
    pcStages->Set(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
    pcStages->Set(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
    pcStages->Set(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
    CDxRenderStates* pcStates = &g_pDx7Api->m_cRenderStates;
    pcStates->Set(D3DRENDERSTATE_ALPHABLENDENABLE, TRUE);
    pcStates->Set(D3DRENDERSTATE_SRCBLEND, D3DBLEND_SRCALPHA);
    pcStates->Set(D3DRENDERSTATE_DESTBLEND, D3DBLEND_INVSRCALPHA);
    pcStates->Set(D3DRENDERSTATE_ZENABLE, FALSE);
    g_pDx7Api->m_pImageMgr->SetTexture(m_dwTexture, 0, 0);
    if (bScene)
        piDevice->BeginScene();
    m_cPartA.Draw(piDevice);
    m_cPartC.Draw(piDevice);
    m_cPartB.Draw(piDevice);
    m_cPartD.Draw(piDevice);
    if (bScene)
        piDevice->EndScene();
    pcStates->Set(D3DRENDERSTATE_ALPHABLENDENABLE, FALSE);
    pcStates->Set(D3DRENDERSTATE_ZENABLE, TRUE);
}
