// A window that shows the textures one at a time (DirectXCode, 0x562b20-
// 0x563523; no assert names the file).
#include "Str.hpp"
#include "WinTypes.hpp"
#include "AoAAssert.hpp"
#include "Dx7Api.hpp"
#include "DxTexShow.hpp"

#define MAX_TEXTURE     100         // the last handle to look for
#define PICTURE_SIZE    256
#define BORDER_WIDTH    2
#define BUTTON_WIDTH    64
#define BUTTON_HEIGHT   20
#define FRAME_WIDTH     128         // the texture with the window's own pictures
#define FRAME_HEIGHT    64
#define COLOR_RED       0xffff0000
#define COLOR_GREEN     0xff00ff00
#define COLOR_GRAY      0xff303030

// FUNCTION: AOA_2_8_0 0x562b20
// ??0CDxTexShow@@QAE@XZ
CDxTexShow::CDxTexShow() : CGfxWin(NULL), m_cBlock(0)
{
    SetName("TextureShow");
    m_pcFrame = NULL;
    m_cPicture.Setup(true, true, false, 1);
    m_cPicture.Enable(true);
    m_cPicture.SetAllColors(SGfxColor(255, 255, 255));
    m_cPicture.SetTexCoords(0, 0, (const float*)&SFVFUV(0.0f, 0.0f), (const float*)&SFVFUV(1.0f, 1.0f));
    m_cBlock.Setup(true, true, false, 1);
    m_iBorder = m_cBlock.AddFrame(4, 0);
    m_uTexture = 1;
    Show(false);
    SetCanActivate(true);
    Attach(this);
    AddChild(&m_cPrev, false);
    AddChild(&m_cNext, false);
    AddChild(&m_cInfo, false);
    m_cNext.AddListener(this, NULL);
    m_cPrev.AddListener(this, NULL);
    SetPosSize(0, 0, PICTURE_SIZE + 2 * BORDER_WIDTH, PICTURE_SIZE + 2 * BORDER_WIDTH + BUTTON_HEIGHT);
    m_cPrev.SetSize(BUTTON_WIDTH, BUTTON_HEIGHT);
    m_cPrev.MoveTo(0, m_sWindow.GetHeight() - BUTTON_HEIGHT);
    m_cNext.SetSize(BUTTON_WIDTH, BUTTON_HEIGHT);
    m_cNext.MoveTo(m_sWindow.GetWidth() - m_cNext.m_sWindow.GetWidth(), m_sWindow.GetHeight() - BUTTON_HEIGHT);
    m_cInfo.MoveTo(m_cPrev.m_sWindow.GetWidth(), m_cPrev.m_sWindow.top);
    m_cInfo.SetSize(2 * BUTTON_WIDTH, BUTTON_HEIGHT);
}

// SYNTHETIC: AOA_2_8_0 0x562dd0
// ??_GCDxTexShow@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x562df0
// ??1CDxTexShow@@UAE@XZ

// FUNCTION: AOA_2_8_0 0x562f60
// ?OnWinSized@CDxTexShow@@UAEXPAUSWinRef@@PAUSRect@@1@Z
void CDxTexShow::OnWinSized(SWinRef* pcRef, SRect* psWindow, SRect* psScreen)
{
    if (pcRef->m_iId == GetId())
    {
        SWinPoint sWidth(BORDER_WIDTH, BORDER_WIDTH);
        SRect sRect = m_sScreen;
        m_cBlock.SetFrame(m_iBorder, &sRect, &sWidth);
        sRect.left += BORDER_WIDTH;
        sRect.top += BORDER_WIDTH;
        sRect.SetHeight(PICTURE_SIZE);
        sRect.SetWidth(PICTURE_SIZE);
        m_cPicture.SetPosition(0, &sRect, 0.0f, 1.0f);
    }
}

// FUNCTION: AOA_2_8_0 0x563010
// ?OnWinScreenMoved@CDxTexShow@@UAEXPAUSWinRef@@PAUSRect@@@Z
void CDxTexShow::OnWinScreenMoved(SWinRef* pcRef, SRect* psScreen)
{
    if (pcRef->m_iId == GetId())
    {
        SWinPoint sWidth(BORDER_WIDTH, BORDER_WIDTH);
        SRect sRect = m_sScreen;
        m_cBlock.SetFrame(m_iBorder, &sRect, &sWidth);
        sRect.left += BORDER_WIDTH;
        sRect.top += BORDER_WIDTH;
        sRect.SetHeight(PICTURE_SIZE);
        sRect.SetWidth(PICTURE_SIZE);
        m_cPicture.SetPosition(0, &sRect, 0.0f, 1.0f);
    }
}

// FUNCTION: AOA_2_8_0 0x5630c0
// ?OnPress@CDxTexShow@@UAEXPAVCWinBtn@@_N1@Z
void CDxTexShow::OnPress(CWinBtn* pcBtn, bool bDown, bool bInside)
{
    if (!bDown)
        return;
    if (pcBtn->GetId() == m_cPrev.GetId())
    {
        while (m_uTexture > 0)
        {
            m_uTexture--;
            if (g_pcGfx->m_pcImageMgr->GetTexture(m_uTexture, 0))
                break;
        }
    }
    else if (pcBtn->GetId() == m_cNext.GetId())
    {
        while (m_uTexture < MAX_TEXTURE)
        {
            m_uTexture++;
            if (g_pcGfx->m_pcImageMgr->GetTexture(m_uTexture, 0))
                break;
        }
    }
    CDxImageMgr* pcImageMgr = g_pcGfx->m_pcImageMgr;
    CDxTex* pcFrame = pcImageMgr->GetTexture(m_uTexture, 0);
    CStr cText;
    if (pcFrame)
    {
        CSize sSize = pcFrame->GetSize();
        cText.Format("ID: %d (%dx%dx%x)", m_uTexture, sSize.cx, sSize.cy, pcFrame->m_pcSurface->GetBitCounts());
    }
    else
        cText.Format("ID: %d", m_uTexture);
    m_cInfo.SetText(cText);
}

// FUNCTION: AOA_2_8_0 0x563240
// ?OnRestore@CDxTexShow@@UAEXXZ
void CDxTexShow::OnRestore()
{
    if (m_pcFrame)
        m_pcFrame->Free();
    m_pcFrame = g_pcGfx->m_pcImageMgr->AllocTextCompatibleTexture(FRAME_WIDTH, FRAME_HEIGHT);
    m_pcFrame->m_pcSurface->FillArea(COLOR_RED);
    m_cInfo.SetBlock(&m_cBlock, m_pcFrame);
    m_cNext.SetBlock(&m_cBlock, m_pcFrame, &(SWinPoint&)CSize(m_pcFrame->GetSize()));
    m_cPrev.SetBlock(&m_cBlock, m_pcFrame, &(SWinPoint&)CSize(m_pcFrame->GetSize()));

    SDxFrameUse* psUse = m_pcFrame->Alloc(16, 16, 0);
    m_pcFrame->m_pcSurface->BlendRect(&psUse->rcArea, COLOR_GRAY);
    m_cNext.SetState(DXBTN_UP, NULL, &psUse->rcArea, NULL);
    m_cPrev.SetState(DXBTN_UP, NULL, &psUse->rcArea, NULL);
    SRect sTex = *&psUse->rcArea;
    m_cBlock.SetFrameTex(m_iBorder, &sTex, &sTex, &sTex, &sTex, FRAME_WIDTH, FRAME_HEIGHT);
    m_cBlock.SetColor(m_iBorder, COLOR_GREEN);

    m_cPrev.m_cText.SetFont(5);
    m_cNext.m_cText.SetFont(5);
    m_cPrev.m_cText.SetText("Prev");
    m_cPrev.m_cText.Show(true);
    m_cNext.m_cText.SetText("Next");
    m_cNext.m_cText.Show(true);
    m_cInfo.SetFont(2);
    m_cInfo.SetAlign(DXTEXT_CENTER);
    m_cInfo.SetText("Info...");
}

// FUNCTION: AOA_2_8_0 0x563450
// ?Draw@CDxTexShow@@UAEXXZ
void CDxTexShow::Draw()
{
    if (!m_bVisible)
        return;
    CDxStageStates& rcStageStates = g_pcGfx->m_c3DSurface.m_cStageStates;
    rcStageStates.SetModulate(0);
    rcStageStates.Set(0, D3DTSS_MINFILTER, D3DTFN_POINT);
    rcStageStates.Set(0, D3DTSS_MAGFILTER, D3DTFG_POINT);
    rcStageStates.Set(0, D3DTSS_ADDRESS, D3DTADDRESS_CLAMP);
    g_pcGfx->m_c3DSurface.m_cRenderStates.Set(D3DRENDERSTATE_ALPHABLENDENABLE, TRUE);
    IDirect3DDevice7* piDevice = g_pcGfx->m_c3DSurface.m_pDevice;
    CDxImageMgr* pcImageMgr = g_pcGfx->m_pcImageMgr;
    if (pcImageMgr->GetTexture(m_uTexture, 0))
    {
        g_pcGfx->m_pcImageMgr->SetCurrentTexture(m_uTexture, 0, 0);
        m_cPicture.Draw(piDevice, (DWORD)-1);
    }
    m_pcFrame->Select(0);
    m_cBlock.Draw(g_pcGfx->m_c3DSurface.m_pDevice);
}
