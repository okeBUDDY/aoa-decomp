// Turns points in the world into points on the screen, and the speed display
// (original: D:\dv\aoa\src\AoAClientCode\PointProjection.cpp, 0x47c2f0-0x47cbd8).
#include "StdAfx.h"
#include "../UtilCode/AoAAssert.hpp"
#include "PointProjection.hpp"
#include "PointProjector.hpp"
#include "../GfxCode/GfxMatrix.hpp"
#include "AoAGame.h"
#include "../DirectXCode/Dx7Api.hpp"

// FUNCTION: 0x47c2f0 ??0CPointProjector@@QAE@XZ
CPointProjector::CPointProjector()
{
    m_psK = NULL;
    m_uWidth = 0;
    m_uHeight = 0;
    m_iCenterX = 0;
    m_iCenterY = 0;
    m_fViewDist = 0;
}

// FUNCTION: 0x47c310 ?SetSize@CPointProjector@@QAEXII@Z
void CPointProjector::SetSize(unsigned int uWidth, unsigned int uHeight)
{
    m_uWidth = uWidth;
    m_iCenterX = uWidth / 2;
    m_uHeight = uHeight;
    m_iCenterY = uHeight / 2;
}

// FUNCTION: 0x47c330 ?Project@CPointProjector@@QAEXPAVCVector@@I_N@Z
void CPointProjector::Project(CVector* pvPoints, unsigned int uCount, bool bPerspective)
{
#line 0x21 "D:\\dv\\aoa\\src\\AoAClientCode\\PointProjection.cpp"
    AOA_ASSERT(m_psK);
    CVector vRight, vUp, vDir;
    vRight.x = m_psK->m_aafAxis[0][0];
    vUp.x = m_psK->m_aafAxis[0][1];
    vDir.x = m_psK->m_aafAxis[0][2];
    vRight.y = m_psK->m_aafAxis[1][0];
    vUp.y = m_psK->m_aafAxis[1][1];
    vDir.y = m_psK->m_aafAxis[1][2];
    vRight.z = m_psK->m_aafAxis[2][0];
    vUp.z = m_psK->m_aafAxis[2][1];
    vDir.z = m_psK->m_aafAxis[2][2];
    float fPosX = m_psK->m_vPos.x;
    float fPosY = m_psK->m_vPos.y;
    float fPosZ = m_psK->m_vPos.z;
    for (unsigned int i = 0; i < uCount; i++)
    {
        float fX = 0;
        float fY = 0;
        float fDz = pvPoints[i].z - fPosZ;
        float fDy = pvPoints[i].y - fPosY;
        float fDx = pvPoints[i].x - fPosX;
        float fZ = fDx * vDir.x;
        fZ += fDy * vDir.y;
        fZ += fDz * vDir.z;
        if (fZ > 0)
        {
            fY = fDx * vUp.x;
            fY += fDy * vUp.y;
            fY += fDz * vUp.z;
            fY = -fY;
            fX = fDx * vRight.x;
            fX += fDy * vRight.y;
            fX += fDz * vRight.z;
            if (bPerspective)
            {
                fX = fX * m_fViewDist / fZ + m_iCenterX;
                fY = fY * m_fViewDist / fZ + m_iCenterY;
            }
        }
        pvPoints[i].x = fX;
        pvPoints[i].y = fY;
        pvPoints[i].z = fZ;
    }
}

// FUNCTION: 0x47c5f0 ??0CPointProjection@@QAE@XZ
CPointProjection::CPointProjection() : CGfxWin(NULL)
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

// FUNCTION: 0x47c780 ??_GCPointProjection@@UAEPAXI@Z
// Near miss: the exe keeps the first Remove of the list a call.
// FUNCTION: 0x47c7a0 ??1CPointProjection@@UAE@XZ

// FUNCTION: 0x47c840 ?Read@CPointProjection@@UAE_NPAVCDataStream@@_N@Z
bool CPointProjection::Read(CDataStream* pcStream, bool bSize)
{
    bool bRead = CGfxWin::Read(pcStream, false);
    Show(true);
    return bRead;
}

// FUNCTION: 0x47c870 ?Setup@CPointProjection@@QAEXPAVCDxTextMgr@@PAVCDxImageMgr@@PAVCDx3DSurface@@@Z
void CPointProjection::Setup(CDxTextMgr* pcText, CDxImageMgr* pcImages, CDx3DSurface* pc3D)
{
    m_pcTextMgr = pcText;
    m_pc3D = pc3D;
    m_pcImages = pcImages;
    MoveTo((int)(m_pc3D->m_pTarget->m_dwSurfWidth - m_sWindow.GetWidth()) >> 1, 15);
    m_dwMaxText = pcText->CreateText("6000", 3, 1, 0);
    m_dwSpeedText = pcText->CreateText("6000", 3, 1, 0);
}

// FUNCTION: 0x47c8f0 ?SetSpeed@CPointProjection@@QAEXII@Z
void CPointProjection::SetSpeed(unsigned int uSpeed, unsigned int uMax)
{
    m_uMax = uMax;
    m_uSpeed = uSpeed;
    Layout();
}

// FUNCTION: 0x47c910 ?Layout@CPointProjection@@QAEXXZ
void CPointProjection::Layout()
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

// FUNCTION: 0x47ca90 ?OnWinMoved@CPointProjection@@UAEXPAUSWinRef@@PAUSRect@@@Z
void CPointProjection::OnWinMoved(SWinRef* pcRef, SRect* psWindow)
{
    m_cList.SetFramePosition(m_iFrame, (RECT*)&m_sScreen, 4.0f, 0, 1.0f);
    Layout();
}

// FUNCTION: 0x47cac0 ?OnWinSized@CPointProjection@@UAEXPAUSWinRef@@PAUSRect@@1@Z
void CPointProjection::OnWinSized(SWinRef* pcRef, SRect* psWindow, SRect* psScreen)
{
    m_cList.SetFramePosition(m_iFrame, (RECT*)&m_sScreen, 4.0f, 0, 1.0f);
    Layout();
}

// FUNCTION: 0x47caf0 ?Draw@CPointProjection@@QAEXPAUIDirect3DDevice7@@_N@Z
void CPointProjection::Draw(IDirect3DDevice7* piDevice, bool bScene)
{
    if (!m_pcTextMgr || !m_bVisible)
        return;
    m_pcImages->Unknown534390();
    CDxStageStates* pcStages = &m_pc3D->m_cStageStates;
    pcStages->Set(0, D3DTSS_COLOROP, D3DTOP_SELECTARG2);
    pcStages->Set(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
    pcStages->Set(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG2);
    pcStages->Set(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
    CDxRenderStates* pcStates = &g_pDx7Api->m_c3DSurface.m_cRenderStates;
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
