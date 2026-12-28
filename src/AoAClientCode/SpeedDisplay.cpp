// The speed display at the top of the screen (0x47C5F0-0x47CBD8).
// MentorGoal.cpp lies between it and PointProjection.cpp in the exe, so it was
// a file of its own; it holds no assert, and its name is a guess from the
// window's name.
#include "SpeedDisplay.hpp"
#include "AoAAssert.hpp"
#include "AoAGame.h"
#include "Dx7Api.hpp"
#include "GfxMatrix.hpp"
#include "Str.hpp"
#include "TerrainNameTable.hpp"
#include "WinTypes.hpp"

#define SPEEDWIN_SIZE 150, 14
#define SPEED_WIN_TOP 15  // of the screen
#define SPEEDWIN_FRAME_BORDER 4.0f
#define SPEEDWIN_BAR_HEIGHT 5
#define BAR_SIDE_SPACE 28  // left and right of the bar, for the two numbers
#define MAX_SPEED_RIGHT 26
#define SPEED_LEFT 24  // from the right
#define SPEEDWIN_TEXT_TOP 2
#define WIDEST_SPEED "6000"

#define SPEEDWIN_FRAME_COLOR 0x96181B26u
#define SPEEDWIN_BAR_COLOR 0xFF0064FFu
#define SPEEDWIN_BACK_COLOR 0xFF050523u
#define MAX_SPEED_COLOR 0xFF868686u
#define SPEED_COLOR 0xFFBBBBBBu

// FUNCTION: AOA_2_8_0 0x47C5F0
// ??0CSpeedDisplay@@QAE@XZ
CSpeedDisplay::CSpeedDisplay() : CGfxWin(NULL) {
  m_pcTextMgr = NULL;
  m_pc3D = NULL;
  SetName("Speed Display");
  Attach(this);
  m_iFrame = 0;
  m_iBack = 0;
  m_iBar = 0;
  m_uMax = 0u;
  m_uSpeed = 0u;
  m_dwMaxText = 0u;
  m_dwSpeedText = 0u;
  m_dwFrameColor = SPEEDWIN_FRAME_COLOR;
  m_dwBarColor = SPEEDWIN_BAR_COLOR;
  m_dwBackColor = SPEEDWIN_BACK_COLOR;
  m_cList.Setup(VERTEX_SCREEN_COLOR);
  m_iFrame = m_cList.AddFrame(true);
  m_iBack = m_cList.AddRect(true);
  m_iBar = m_cList.AddRect(true);
  m_cList.SetColor(m_iFrame, FRAME_CORNERS, m_dwFrameColor);
  m_cList.SetColor(m_iBack, RECT_CORNERS, m_dwBackColor);
  m_cList.SetColor(m_iBar, RECT_CORNERS, m_dwBarColor);
  SetSize(SPEEDWIN_SIZE);
  Show(true);
}

// SYNTHETIC: AOA_2_8_0 0x47C780
// ??_GCSpeedDisplay@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x47C7A0
// ??1CSpeedDisplay@@UAE@XZ

// FUNCTION: AOA_2_8_0 0x47C840
// ?Read@CSpeedDisplay@@UAE_NPAVCDataStream@@_N@Z
bool CSpeedDisplay::Read(CDataStream* pcStream, bool bSize) {
  bool bRead = CGfxWin::Read(pcStream, false);
  Show(true);
  return bRead;
}

// FUNCTION: AOA_2_8_0 0x47C870
// ?Setup@CSpeedDisplay@@QAEXPAVCDxTextMgr@@PAVCDxImageMgr@@PAVCDx3DSurface@@@Z
void CSpeedDisplay::Setup(CDxTextMgr* pcText, CDxImageMgr* pcImages,
                          CDx3DSurface* pc3D) {
  m_pcTextMgr = pcText;
  m_pc3D = pc3D;
  m_pcImages = pcImages;
  MoveTo((int)(m_pc3D->m_pcTarget->m_dwSurfWidth - m_sWindow.GetWidth()) >> 1,
         SPEED_WIN_TOP);
  m_dwMaxText = pcText->CreateText(WIDEST_SPEED, DXFONT_SMALLEST, true, 0);
  m_dwSpeedText = pcText->CreateText(WIDEST_SPEED, DXFONT_SMALLEST, true, 0);
}

// FUNCTION: AOA_2_8_0 0x47C8F0
// ?SetSpeed@CSpeedDisplay@@QAEXII@Z
void CSpeedDisplay::SetSpeed(unsigned int uSpeed, unsigned int uMax) {
  m_uMax = uMax;
  m_uSpeed = uSpeed;
  Layout();
}

// Places both numbers and makes the bar as long as the speed is.
// FUNCTION: AOA_2_8_0 0x47C910
// ?Layout@CSpeedDisplay@@QAEXXZ
void CSpeedDisplay::Layout() {
  SRect sRect = m_sScreen;
  if (m_pcTextMgr) {
    POINT sPos;
    if (m_dwMaxText) {
      sPos.x = sRect.left + MAX_SPEED_RIGHT;
      sPos.y = sRect.top + SPEEDWIN_TEXT_TOP;
      m_pcTextMgr->PlaceNumber(0, m_dwMaxText, m_uMax, MAX_SPEED_COLOR,
                               TEXT_SIZE_UNUSED, &sPos, false, DXTEXT_RIGHT);
    }
    if (m_dwSpeedText) {
      sPos.x = sRect.right - SPEED_LEFT;
      sPos.y = sRect.top + SPEEDWIN_TEXT_TOP;
      m_pcTextMgr->PlaceNumber(0, m_dwSpeedText, m_uSpeed, SPEED_COLOR,
                               TEXT_SIZE_UNUSED, &sPos, false, DXTEXT_LEFT);
    }
  }
  int iMargin = (m_sWindow.GetHeight() - SPEEDWIN_BAR_HEIGHT) >> 1;
  sRect.left += BAR_SIDE_SPACE;
  sRect.right -= BAR_SIDE_SPACE;
  sRect.top += iMargin;
  sRect.bottom -= iMargin;
  unsigned int uWidth = sRect.GetWidth();
  m_cList.SetPosition(m_iBack, &sRect, 0, 1.0f);
  if (m_uMax) {
    unsigned int uBar = m_uSpeed * uWidth / m_uMax;
    if (uBar < uWidth) sRect.right = sRect.left + uBar - 1u;
  }
  sRect.top++;
  sRect.bottom--;
  m_cList.SetPosition(m_iBar, &sRect, 0, 1.0f);
}

// FUNCTION: AOA_2_8_0 0x47CA90
// ?OnWinMoved@CSpeedDisplay@@UAEXPAUSWinRef@@PAUSRect@@@Z
void CSpeedDisplay::OnWinMoved(SWinRef* pcRef, SRect* psWindow) {
  m_cList.SetFramePosition(m_iFrame, &m_sScreen, SPEEDWIN_FRAME_BORDER, 0,
                           1.0f);
  Layout();
}

// FUNCTION: AOA_2_8_0 0x47CAC0
// ?OnWinSized@CSpeedDisplay@@UAEXPAUSWinRef@@PAUSRect@@1@Z
void CSpeedDisplay::OnWinSized(SWinRef* pcRef, SRect* psWindow,
                               SRect* psScreen) {
  m_cList.SetFramePosition(m_iFrame, &m_sScreen, SPEEDWIN_FRAME_BORDER, 0,
                           1.0f);
  Layout();
}

// FUNCTION: AOA_2_8_0 0x47CAF0
// ?Draw@CSpeedDisplay@@QAEXPAUIDirect3DDevice7@@_N@Z
void CSpeedDisplay::Draw(IDirect3DDevice7* piDevice, bool bScene) {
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

#if AOA_VERSION >= AOA_2_9_2
typedef char CheckSpeedDisplay[sizeof(CSpeedDisplay) == 0x1C0u ? 1 : -1];
#else
typedef char CheckSpeedDisplay[sizeof(CSpeedDisplay) == 0x1ACu ? 1 : -1];
#endif
