// The health display under the speed display, a copy of it (2.9.2 only,
// 0x523A40-0x523DAF; the file's name is a guess from the window's name). The
// linker joined the functions that are equal in both: it kept Read and
// OnWinMoved from here and Layout, OnWinSized and Draw from CSpeedDisplay.
#include "HealthDisplay.hpp"
#include "AoAAssert.hpp"
#include "AoAGame.h"
#include "Dx7Api.hpp"
#include "GfxMatrix.hpp"
#include "Str.hpp"
#include "WinTypes.hpp"

#define HEALTHWIN_SIZE 150, 14
#define HEALTH_WIN_TOP 31  // of the screen
#define HEALTHWIN_FRAME_BORDER 4.0f
#define HEALTHWIN_BAR_HEIGHT 5
#define BAR_SIDE_SPACE 28  // left and right of the bar, for the two numbers
#define MAX_HEALTH_RIGHT 26
#define HEALTH_LEFT 24  // from the right
#define HEALTHWIN_TEXT_TOP 2
#define WIDEST_HEALTH "6000"

#define HEALTHWIN_FRAME_COLOR 0x96181B26u
#define HEALTHWIN_BAR_COLOR 0xFF00FF64u
#define HEALTHWIN_BACK_COLOR 0xFF052305u
#define MAX_HEALTH_COLOR 0xFF868686u
#define HEALTH_COLOR 0xFFBBBBBBu

// FUNCTION: AOA_2_9_2 0x523A40
// ??0CHealthDisplay@@QAE@XZ
CHealthDisplay::CHealthDisplay() : CGfxWin(NULL) {
  m_pcTextMgr = NULL;
  m_pc3D = NULL;
  SetName("Health Display");
  Attach(this);
  m_iFrame = 0;
  m_iBack = 0;
  m_iBar = 0;
  m_uMax = 0u;
  m_uHealth = 0u;
  m_dwMaxText = 0u;
  m_dwHealthText = 0u;
  m_dwFrameColor = HEALTHWIN_FRAME_COLOR;
  m_dwBarColor = HEALTHWIN_BAR_COLOR;
  m_dwBackColor = HEALTHWIN_BACK_COLOR;
  m_cList.Setup(VERTEX_SCREEN_COLOR);
  m_iFrame = m_cList.AddFrame(true);
  m_iBack = m_cList.AddRect(true);
  m_iBar = m_cList.AddRect(true);
  m_cList.SetColor(m_iFrame, FRAME_CORNERS, m_dwFrameColor);
  m_cList.SetColor(m_iBack, RECT_CORNERS, m_dwBackColor);
  m_cList.SetColor(m_iBar, RECT_CORNERS, m_dwBarColor);
  SetSize(HEALTHWIN_SIZE);
  Show(true);
}

// SYNTHETIC: AOA_2_9_2 0x523BD0
// ??_GCHealthDisplay@@UAEPAXI@Z
// FUNCTION: AOA_2_9_2 0x523BF0
// ??1CHealthDisplay@@UAE@XZ

bool CHealthDisplay::Read(CDataStream* pcStream, bool bSize) {
  bool bRead = CGfxWin::Read(pcStream, false);
  Show(true);
  return bRead;
}

// FUNCTION: AOA_2_9_2 0x523CD0
// ?Setup@CHealthDisplay@@QAEXPAVCDxTextMgr@@PAVCDxImageMgr@@PAVCDx3DSurface@@@Z
void CHealthDisplay::Setup(CDxTextMgr* pcText, CDxImageMgr* pcImages,
                           CDx3DSurface* pc3D) {
  m_pcTextMgr = pcText;
  m_pc3D = pc3D;
  m_pcImages = pcImages;
  MoveTo((int)(m_pc3D->m_pcTarget->m_dwSurfWidth - m_sWindow.GetWidth()) >> 1,
         HEALTH_WIN_TOP);
  m_dwMaxText = pcText->CreateText(WIDEST_HEALTH, DXFONT_SMALLEST, true, 0);
  m_dwHealthText = pcText->CreateText(WIDEST_HEALTH, DXFONT_SMALLEST, true, 0);
}

// FUNCTION: AOA_2_9_2 0x523D50
// ?SetLevel@CHealthDisplay@@QAEXMM@Z
void CHealthDisplay::SetLevel(float fHealth, float fMax) {
  m_uMax = (unsigned int)fMax;
  m_uHealth = (unsigned int)fHealth;
  Layout();
}

void CHealthDisplay::Layout() {
  SRect sRect = m_sScreen;
  if (m_pcTextMgr) {
    POINT sPos;
    if (m_dwMaxText) {
      sPos.x = sRect.left + MAX_HEALTH_RIGHT;
      sPos.y = sRect.top + HEALTHWIN_TEXT_TOP;
      m_pcTextMgr->PlaceNumber(0, m_dwMaxText, m_uMax, MAX_HEALTH_COLOR,
                               TEXT_SIZE_UNUSED, &sPos, false, DXTEXT_RIGHT);
    }
    if (m_dwHealthText) {
      sPos.x = sRect.right - HEALTH_LEFT;
      sPos.y = sRect.top + HEALTHWIN_TEXT_TOP;
      m_pcTextMgr->PlaceNumber(0, m_dwHealthText, m_uHealth, HEALTH_COLOR,
                               TEXT_SIZE_UNUSED, &sPos, false, DXTEXT_LEFT);
    }
  }
  int iMargin = (m_sWindow.GetHeight() - HEALTHWIN_BAR_HEIGHT) >> 1;
  sRect.left += BAR_SIDE_SPACE;
  sRect.right -= BAR_SIDE_SPACE;
  sRect.top += iMargin;
  sRect.bottom -= iMargin;
  unsigned int uWidth = sRect.GetWidth();
  m_cList.SetPosition(m_iBack, &sRect, 0, 1.0f);
  if (m_uMax) {
    unsigned int uBar = m_uHealth * uWidth / m_uMax;
    if (uBar < uWidth) sRect.right = sRect.left + uBar - 1u;
  }
  sRect.top++;
  sRect.bottom--;
  m_cList.SetPosition(m_iBar, &sRect, 0, 1.0f);
}

void CHealthDisplay::OnWinMoved(SWinRef* pcRef, SRect* psWindow) {
  m_cList.SetFramePosition(m_iFrame, &m_sScreen, HEALTHWIN_FRAME_BORDER, 0,
                           1.0f);
  Layout();
}

void CHealthDisplay::OnWinSized(SWinRef* pcRef, SRect* psWindow,
                                SRect* psScreen) {
  m_cList.SetFramePosition(m_iFrame, &m_sScreen, HEALTHWIN_FRAME_BORDER, 0,
                           1.0f);
  Layout();
}

void CHealthDisplay::Draw(IDirect3DDevice7* piDevice, bool bScene) {
  if (!m_pcTextMgr || !m_bVisible) return;
  m_pcImages->UnbindAll();
  CDxStageStates* pcStages = &m_pc3D->m_cStageStates;
  pcStages->Set(0u, D3DTSS_COLOROP, D3DTOP_SELECTARG2);
  pcStages->Set(0u, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
  pcStages->Set(0u, D3DTSS_ALPHAOP, D3DTOP_SELECTARG2);
  pcStages->Set(0u, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
  CDxRenderStates* pcStates = &g_pcGfx->m_c3DSurface.m_cRenderStates;
  pcStates->Set(D3DRENDERSTATE_ZENABLE, FALSE);
  pcStates->Set(D3DRENDERSTATE_ZWRITEENABLE, FALSE);
  pcStates->Set(D3DRENDERSTATE_ALPHABLENDENABLE, TRUE);
  if (bScene) piDevice->BeginScene();
  m_cList.Draw(piDevice, 0u);
  if (bScene) piDevice->EndScene();
  pcStates->Set(D3DRENDERSTATE_ALPHABLENDENABLE, FALSE);
  pcStates->Set(D3DRENDERSTATE_ZENABLE, TRUE);
  pcStates->Set(D3DRENDERSTATE_ZWRITEENABLE, TRUE);
}
