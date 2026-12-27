// The speed display at the top of the screen (0x47c5f0-0x47cbd8). MentorGoal.cpp
// lies between it and PointProjection.cpp in the exe, so it was a file of its
// own; it holds no assert, and its name is a guess from the window's name.
#include "Str.hpp"
#include "WinTypes.hpp"
#include "AoAAssert.hpp"
#include "SpeedDisplay.hpp"
#include "GfxMatrix.hpp"
#include "AoAGame.h"
#include "Dx7Api.hpp"

// FUNCTION: AOA_2_8_0 0x47c5f0
// ??0CSpeedDisplay@@QAE@XZ
CSpeedDisplay::CSpeedDisplay() : CGfxWin(NULL)
{
    m_pcTextMgr = NULL;
    m_pc3D = NULL;
    SetName("Speed Display");
    Attach(this);
    m_iFrame = 0;
    m_iBack = 0;
    m_iBar = 0;
    m_uMax = 0;
    m_uSpeed = 0;
    m_dwMaxText = 0;
    m_dwSpeedText = 0;
    m_dwFrameColor = 0x96181b26;
    m_dwBarColor = 0xff0064ff;
    m_dwBackColor = 0xff050523;
    m_cList.Setup(true, true, false, 0);
    m_iFrame = m_cList.AddFrame(true);
    m_iBack = m_cList.Enable(true);
    m_iBar = m_cList.Enable(true);
    m_cList.SetColor(m_iFrame, 8, m_dwFrameColor);
    m_cList.SetColor(m_iBack, 4, m_dwBackColor);
    m_cList.SetColor(m_iBar, 4, m_dwBarColor);
    SetSize(150, 14);
    Show(true);
}

// SYNTHETIC: AOA_2_8_0 0x47c780
// ??_GCSpeedDisplay@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x47c7a0
// ??1CSpeedDisplay@@UAE@XZ

// FUNCTION: AOA_2_8_0 0x47c840
// ?Read@CSpeedDisplay@@UAE_NPAVCDataStream@@_N@Z
bool CSpeedDisplay::Read(CDataStream* pcStream, bool bSize)
{
    bool bRead = CGfxWin::Read(pcStream, false);
    Show(true);
    return bRead;
}

// FUNCTION: AOA_2_8_0 0x47c870
// ?Setup@CSpeedDisplay@@QAEXPAVCDxTextMgr@@PAVCDxImageMgr@@PAVCDx3DSurface@@@Z
void CSpeedDisplay::Setup(CDxTextMgr* pcText, CDxImageMgr* pcImages, CDx3DSurface* pc3D)
{
    m_pcTextMgr = pcText;
    m_pc3D = pc3D;
    m_pcImages = pcImages;
    MoveTo((int)(m_pc3D->m_pTarget->m_dwSurfWidth - m_sWindow.GetWidth()) >> 1, 15);
    m_dwMaxText = pcText->CreateText("6000", 3, 1, 0);
    m_dwSpeedText = pcText->CreateText("6000", 3, 1, 0);
}

// FUNCTION: AOA_2_8_0 0x47c8f0
// ?SetSpeed@CSpeedDisplay@@QAEXII@Z
void CSpeedDisplay::SetSpeed(unsigned int uSpeed, unsigned int uMax)
{
    m_uMax = uMax;
    m_uSpeed = uSpeed;
    Layout();
}

// FUNCTION: AOA_2_8_0 0x47c910
// ?Layout@CSpeedDisplay@@QAEXXZ
void CSpeedDisplay::Layout()
{
    SRect sRect = m_sScreen;
    if (m_pcTextMgr)
    {
        POINT sPos;
        if (m_dwMaxText)
        {
            sPos.x = sRect.left + 26;
            sPos.y = sRect.top + 2;
            m_pcTextMgr->PlaceNumber(0, m_dwMaxText, m_uMax, 0xff868686, 16, &sPos, false, 1);
        }
        if (m_dwSpeedText)
        {
            sPos.x = sRect.right - 24;
            sPos.y = sRect.top + 2;
            m_pcTextMgr->PlaceNumber(0, m_dwSpeedText, m_uSpeed, 0xffbbbbbb, 16, &sPos, false, 0);
        }
    }
    int iMargin = (m_sWindow.GetHeight() - 5) >> 1;
    sRect.left += 28;
    sRect.right -= 28;
    sRect.top += iMargin;
    sRect.bottom -= iMargin;
    unsigned int uWidth = sRect.GetWidth();
    m_cList.SetPosition(m_iBack, &sRect, 0, 1.0f);
    if (m_uMax)
    {
        unsigned int uBar = m_uSpeed * uWidth / m_uMax;
        if (uBar < uWidth)
            sRect.right = sRect.left + uBar - 1;
    }
    sRect.top++;
    sRect.bottom--;
    m_cList.SetPosition(m_iBar, &sRect, 0, 1.0f);
}

// FUNCTION: AOA_2_8_0 0x47ca90
// ?OnWinMoved@CSpeedDisplay@@UAEXPAUSWinRef@@PAUSRect@@@Z
void CSpeedDisplay::OnWinMoved(SWinRef* pcRef, SRect* psWindow)
{
    m_cList.SetFramePosition(m_iFrame, (RECT*)&m_sScreen, 4.0f, 0, 1.0f);
    Layout();
}

// FUNCTION: AOA_2_8_0 0x47cac0
// ?OnWinSized@CSpeedDisplay@@UAEXPAUSWinRef@@PAUSRect@@1@Z
void CSpeedDisplay::OnWinSized(SWinRef* pcRef, SRect* psWindow, SRect* psScreen)
{
    m_cList.SetFramePosition(m_iFrame, (RECT*)&m_sScreen, 4.0f, 0, 1.0f);
    Layout();
}

// FUNCTION: AOA_2_8_0 0x47caf0
// ?Draw@CSpeedDisplay@@QAEXPAUIDirect3DDevice7@@_N@Z
void CSpeedDisplay::Draw(IDirect3DDevice7* piDevice, bool bScene)
{
    if (!m_pcTextMgr || !m_bVisible)
        return;
    m_pcImages->Unknown534390();
    CDxStageStates* pcStages = &m_pc3D->m_cStageStates;
    pcStages->Set(0, D3DTSS_COLOROP, D3DTOP_SELECTARG2);
    pcStages->Set(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
    pcStages->Set(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG2);
    pcStages->Set(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
    CDxRenderStates* pcStates = &g_pcGfx->m_c3DSurface.m_cRenderStates;
    pcStates->Set(D3DRENDERSTATE_ZENABLE, FALSE);
    pcStates->Set(D3DRENDERSTATE_ZWRITEENABLE, FALSE);
    pcStates->Set(D3DRENDERSTATE_ALPHABLENDENABLE, TRUE);
    if (bScene)
        piDevice->BeginScene();
    m_cList.Draw(piDevice, 0);
    if (bScene)
        piDevice->EndScene();
    pcStates->Set(D3DRENDERSTATE_ALPHABLENDENABLE, FALSE);
    pcStates->Set(D3DRENDERSTATE_ZENABLE, TRUE);
    pcStates->Set(D3DRENDERSTATE_ZWRITEENABLE, TRUE);
}
