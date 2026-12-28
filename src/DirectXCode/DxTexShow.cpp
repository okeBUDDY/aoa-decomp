// A window that shows the textures one at a time (DirectXCode, 0x562B20-
// 0x563523; no assert names the file).
#include "DxTexShow.hpp"
#include "AoAAssert.hpp"
#include "Dx7Api.hpp"
#include "Str.hpp"
#include "WinTypes.hpp"

#define MAX_TEXTURE 100u  // the last handle to look for
#define PICTURE_SIZE 256
#define BORDER_WIDTH 2
#define BUTTON_WIDTH 64
#define BUTTON_HEIGHT 20
#define TEXSHOW_FRAME_WIDTH 128  // the texture with the window's own pictures
#define FRAME_HEIGHT 64
#define COLOR_RED 0xFFFF0000u
#define COLOR_GREEN 0xFF00FF00u
#define COLOR_GRAY 0xFF303030u
#define BUTTON_SIZE 16
#define PICTURE_COLOR 255u, 255u, 255u

// FUNCTION: AOA_2_8_0 0x562B20
// ??0CDxTexShow@@QAE@XZ
CDxTexShow::CDxTexShow() : CGfxWin(NULL), m_cBlock(0) {
  SetName("TextureShow");
  m_pcFrame = NULL;
  m_cPicture.Setup(VERTEX_SCREEN_COLOR_PICTURE);
  m_cPicture.AddRect(true);
  m_cPicture.SetAllColors(SGfxColor(PICTURE_COLOR));
  m_cPicture.SetTexCoords(0, 0, (const float*)&SFVFUV(0.0f, 0.0f),
                          (const float*)&SFVFUV(1.0f, 1.0f));
  m_cBlock.Setup(VERTEX_SCREEN_COLOR_PICTURE);
  m_iBorder = m_cBlock.AddFrame(FRAME_PARTS_SIDES, 0);
  m_uTexture = 1u;
  Show(false);
  SetCanActivate(true);
  Attach(this);
  AddChild(&m_cPrev, false);
  AddChild(&m_cNext, false);
  AddChild(&m_cInfo, false);
  m_cNext.AddListener(this, NULL);
  m_cPrev.AddListener(this, NULL);
  SetPosSize(0, 0, PICTURE_SIZE + 2 * BORDER_WIDTH,
             PICTURE_SIZE + 2 * BORDER_WIDTH + BUTTON_HEIGHT);
  m_cPrev.SetSize(BUTTON_WIDTH, BUTTON_HEIGHT);
  m_cPrev.MoveTo(0, m_sWindow.GetHeight() - BUTTON_HEIGHT);
  m_cNext.SetSize(BUTTON_WIDTH, BUTTON_HEIGHT);
  m_cNext.MoveTo(m_sWindow.GetWidth() - m_cNext.m_sWindow.GetWidth(),
                 m_sWindow.GetHeight() - BUTTON_HEIGHT);
  m_cInfo.MoveTo(m_cPrev.m_sWindow.GetWidth(), m_cPrev.m_sWindow.top);
  m_cInfo.SetSize(2 * BUTTON_WIDTH, BUTTON_HEIGHT);
}

// SYNTHETIC: AOA_2_8_0 0x562DD0
// ??_GCDxTexShow@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x562DF0
// ??1CDxTexShow@@UAE@XZ

// FUNCTION: AOA_2_8_0 0x562F60
// ?OnWinSized@CDxTexShow@@UAEXPAUSWinRef@@PAUSRect@@1@Z
void CDxTexShow::OnWinSized(SWinRef* pcRef, SRect* psWindow, SRect* psScreen) {
  if (pcRef->m_iId == GetId()) {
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
void CDxTexShow::OnWinScreenMoved(SWinRef* pcRef, SRect* psScreen) {
  CDxTexShow::OnWinSized(pcRef, NULL, psScreen);
}

// FUNCTION: AOA_2_8_0 0x5630C0
// ?OnPress@CDxTexShow@@UAEXPAVCWinBtn@@_N1@Z
void CDxTexShow::OnPress(CWinBtn* pcBtn, bool bDown, bool bInside) {
  if (!bDown) return;
  if (pcBtn->GetId() == m_cPrev.GetId()) {
    while (m_uTexture > 0u) {
      m_uTexture--;
      if (g_pcGfx->m_pcImageMgr->GetTexture(m_uTexture, 0)) break;
    }
  } else if (pcBtn->GetId() == m_cNext.GetId()) {
    while (m_uTexture < MAX_TEXTURE) {
      m_uTexture++;
      if (g_pcGfx->m_pcImageMgr->GetTexture(m_uTexture, 0)) break;
    }
  }
  CDxImageMgr* pcImageMgr = g_pcGfx->m_pcImageMgr;
  CDxTex* pcFrame = pcImageMgr->GetTexture(m_uTexture, 0);
  CStr cText;
  if (pcFrame) {
    CSize sSize = pcFrame->GetSize();
    cText.Format("ID: %d (%dx%dx%x)", m_uTexture, sSize.cx, sSize.cy,
                 pcFrame->m_pcSurface->GetBitCounts());
  } else
    cText.Format("ID: %d", m_uTexture);
  m_cInfo.SetText(cText);
}

// Makes the window's own texture with its frame and the two buttons.
// FUNCTION: AOA_2_8_0 0x563240
// ?OnRestore@CDxTexShow@@UAEXXZ
void CDxTexShow::OnRestore() {
  if (m_pcFrame) m_pcFrame->Free();
  m_pcFrame = g_pcGfx->m_pcImageMgr->AllocTextCompatibleTexture(
      TEXSHOW_FRAME_WIDTH, FRAME_HEIGHT);
  m_pcFrame->m_pcSurface->FillArea(COLOR_RED);
  m_cInfo.SetBlock(&m_cBlock, m_pcFrame);
  m_cNext.SetBlock(&m_cBlock, m_pcFrame,
                   &(SWinPoint&)CSize(m_pcFrame->GetSize()));
  m_cPrev.SetBlock(&m_cBlock, m_pcFrame,
                   &(SWinPoint&)CSize(m_pcFrame->GetSize()));

  SDxFrameUse* psUse = m_pcFrame->Alloc(BUTTON_SIZE, BUTTON_SIZE, 0);
  m_pcFrame->m_pcSurface->FillRGBA(&psUse->rcArea, COLOR_GRAY);
  m_cNext.SetState(DXBTN_UP, NULL, &psUse->rcArea, NULL);
  m_cPrev.SetState(DXBTN_UP, NULL, &psUse->rcArea, NULL);
  SRect sTex = psUse->rcArea;
  m_cBlock.SetFrameTex(m_iBorder, &sTex, &sTex, &sTex, &sTex,
                       TEXSHOW_FRAME_WIDTH, FRAME_HEIGHT);
  m_cBlock.SetColor(m_iBorder, COLOR_GREEN);

  m_cPrev.m_cText.SetFont(DXFONT_MEDIUM_SANS);
  m_cNext.m_cText.SetFont(DXFONT_MEDIUM_SANS);
  m_cPrev.m_cText.SetText("Prev");
  m_cPrev.m_cText.Show(true);
  m_cNext.m_cText.SetText("Next");
  m_cNext.m_cText.Show(true);
  m_cInfo.SetFont(DXFONT_SMALL);
  m_cInfo.SetAlign(DXTEXT_CENTER);
  m_cInfo.SetText("Info...");
}

// FUNCTION: AOA_2_8_0 0x563450
// ?Draw@CDxTexShow@@UAEXXZ
void CDxTexShow::Draw() {
  if (!m_bVisible) return;
  CDxStageStates& rcStageStates = g_pcGfx->m_c3DSurface.m_cStageStates;
  rcStageStates.SetModulate(0u);
  rcStageStates.Set(0u, D3DTSS_MINFILTER, D3DTFN_POINT);
  rcStageStates.Set(0u, D3DTSS_MAGFILTER, D3DTFG_POINT);
  rcStageStates.Set(0u, D3DTSS_ADDRESS, D3DTADDRESS_CLAMP);
  g_pcGfx->m_c3DSurface.m_cRenderStates.Set(D3DRENDERSTATE_ALPHABLENDENABLE,
                                            TRUE);
  IDirect3DDevice7* piDevice = g_pcGfx->m_c3DSurface.m_piDevice;
  CDxImageMgr* pcImageMgr = g_pcGfx->m_pcImageMgr;
  if (pcImageMgr->GetTexture(m_uTexture, 0)) {
    g_pcGfx->m_pcImageMgr->SetCurrentTexture(m_uTexture, 0, 0);
    m_cPicture.Draw(piDevice, (DWORD)-1);
  }
  m_pcFrame->Select(0u);
  m_cBlock.Draw(g_pcGfx->m_c3DSurface.m_piDevice);
}
