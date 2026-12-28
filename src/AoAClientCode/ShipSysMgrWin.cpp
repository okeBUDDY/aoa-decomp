// AoAClientCode\ShipSysMgrWin.cpp: the window with a row for every ship
// system.
#if AOA_VERSION >= AOA_2_8_2
#include <new>  // 2.8.2 has a header of the C++ library here
#endif
// clang-format off: functions change places otherwise (docs/pch.md)
#include "StdAfx.h"
// clang-format on
#include "GunSystemData.hpp"
#include "ShipSysMgrWin.hpp"
#pragma hdrstop
#line 11 "D:\\dv\\aoa\\src\\AoAClientCode\\ShipSysMgrWin.cpp"
#if AOA_VERSION >= AOA_2_9_2
#line 11 "C:\\dv\\aoa\\src\\AoAClientCode\\ShipSysMgrWin.cpp"
#endif

#define ORDER_BTN_WIDTH 14  // under the title, turns the order of the bars
#define ORDER_BTN_HEIGHT 9
#define ORDER_BTN_RIGHT 32
#define ORDER_BTN_TOP 15
#define SYSWIN_SIDE_BORDER 1
#define BOTTOM_BORDER 2
#define BOTTOM_SPACE 5
#define POWER_BAR_MARGIN 5
#define POWER_BAR_HEIGHT 14
#define TITLE_LEFT 36
#define SYSWIN_TITLE_WIDTH 123
#define TITLE_INDENT 10
#define TITLE_TOP 4
#define TITLE_FONT "Tahoma", 12, 7

// how far the scales go: over the highest value
#define SYSWIN_START_RANGE 100.0f
#define CAPACITY_SPACE 20.0f
#define POWER_SPACE 5.0f
#define RANGE_SPACE 10.0f

#define SYSWIN_GROUND_COLOR 0x0A, 0x0A, 0x0A
#define SYSWIN_FRAME_COLOR 0x38, 0x35, 0x29
#define SYSWIN_LIGHT_COLOR 0x43, 0x4D, 0x5C
#define SYSWIN_TITLE_COLOR 0x98, 0x90, 0x6F
#define SYSWIN_UNUSED_COLOR 0xB4, 0xB4, 0x0B
#define BTN_ARROW_COLOR 0xA8, 0x93, 0x7E
#define BTN_ARROW_EDGE_COLOR 0x7D, 0x6D, 0x5E
#define BTN_ARROW_OFF_COLOR 0x35, 0x35, 0x35
#define SYSWIN_BTN_FACE_COLOR 0x47, 0x3E, 0x35
#define BTN_RIM_COLOR 0x2E, 0x28, 0x22
#define BTN_LIGHT_COLOR 0x51, 0x47, 0x3D
#define BTN_PINS_COLOR 0x3F, 0x37, 0x2F
#define BTN_INNER_COLOR 0x0A0A0Au
#define FRAME_TOP_OUTER 7  // the two lines of the frame's top edge
#define FRAME_TOP_INNER 8

// Expanded where it is used; the places of the destructor (0x42DA60) and the
// vtable show that it stood here.
CShipSysOrderBtn::CShipSysOrderBtn(const CStr& rcName) {
  Init();
  m_cText = rcName.Str();
}

// FUNCTION: AOA_2_8_0 0x42DB20
// ?Init@CShipSysOrderBtn@@UAEXXZ
void CShipSysOrderBtn::Init() {
  m_cColors.Set(ORDERBTN_COLORS, NULL);
  m_cColors[ORDERBTN_ARROW].SetRGB(BTN_ARROW_COLOR);
  m_cColors[ORDERBTN_ARROW_EDGE].SetRGB(BTN_ARROW_EDGE_COLOR);
  m_cColors[ORDERBTN_ARROW_OFF].SetRGB(BTN_ARROW_OFF_COLOR);
  m_cColors[ORDERBTN_FACE].SetRGB(SYSWIN_BTN_FACE_COLOR);
  m_cColors[ORDERBTN_RIM].SetRGB(BTN_RIM_COLOR);
  m_cColors[ORDERBTN_LIGHT].SetRGB(BTN_LIGHT_COLOR);
  m_cColors[ORDERBTN_PINS].SetRGB(BTN_PINS_COLOR);
  m_bRepeat = false;
  m_bToggle = true;
}

// FUNCTION: AOA_2_8_0 0x42DBE0
// ?DrawDown@CShipSysOrderBtn@@UAEXXZ
// A picture drawn pixel by pixel: the numbers are places in it.
void CShipSysOrderBtn::DrawDown() {
  int iX = m_rcClient.GetWidth() / 2 + m_rcClient.left - ORDER_BTN_WIDTH / 2;
  int iY = m_rcClient.top;
  DWORD dwBlack = BTN_INNER_COLOR;
  m_pcSurface->DrawHLineRGBA(iX - 2, iY + 5, 3,
                             m_cColors[ORDERBTN_PINS].GetARGB());
  m_pcSurface->DrawHLineRGBA(iX + 13, iY + 5, 3,
                             m_cColors[ORDERBTN_PINS].GetARGB());
  m_pcSurface->DrawHLineRGBA(iX + 2, iY, 10, m_cColors[ORDERBTN_RIM].GetARGB());
  m_pcSurface->DrawPixelRGBA(iX + 1, iY + 1, m_cColors[ORDERBTN_RIM].GetARGB());
  m_pcSurface->DrawPixelRGBA(iX + 12, iY + 1,
                             m_cColors[ORDERBTN_RIM].GetARGB());
  m_pcSurface->DrawVLineRGBA(iX, iY + 2, 3, m_cColors[ORDERBTN_RIM].GetARGB());
  m_pcSurface->DrawVLineRGBA(iX + 13, iY + 2, 3,
                             m_cColors[ORDERBTN_RIM].GetARGB());
  m_pcSurface->DrawVLineRGBA(iX + 1, iY + 2, 3,
                             m_cColors[ORDERBTN_FACE].GetARGB());
  m_pcSurface->DrawVLineRGBA(iX + 12, iY + 2, 3,
                             m_cColors[ORDERBTN_FACE].GetARGB());
  m_pcSurface->DrawVLineRGBA(iX + 2, iY + 1, 4,
                             m_cColors[ORDERBTN_FACE].GetARGB());
  m_pcSurface->DrawVLineRGBA(iX + 11, iY + 1, 4,
                             m_cColors[ORDERBTN_FACE].GetARGB());
  m_pcSurface->DrawHLineRGBA(iX + 3, iY + 1, 8,
                             m_cColors[ORDERBTN_LIGHT].GetARGB());
  m_pcSurface->DrawHLineRGBA(iX + 5, iY + 2, 4,
                             m_cColors[ORDERBTN_LIGHT].GetARGB());
  m_pcSurface->DrawPixelRGBA(iX + 4, iY + 2, m_cColors[ORDERBTN_RIM].GetARGB());
  m_pcSurface->DrawPixelRGBA(iX + 9, iY + 2, m_cColors[ORDERBTN_RIM].GetARGB());
  m_pcSurface->DrawPixelRGBA(iX + 3, iY + 4, m_cColors[ORDERBTN_RIM].GetARGB());
  m_pcSurface->DrawPixelRGBA(iX + 10, iY + 4,
                             m_cColors[ORDERBTN_RIM].GetARGB());
  m_pcSurface->DrawVLineRGBA(iX + 3, iY + 5, 2,
                             m_cColors[ORDERBTN_FACE].GetARGB());
  m_pcSurface->DrawVLineRGBA(iX + 10, iY + 5, 2,
                             m_cColors[ORDERBTN_FACE].GetARGB());
  m_pcSurface->DrawVLineRGBA(iX + 2, iY + 5, 3,
                             m_cColors[ORDERBTN_RIM].GetARGB());
  m_pcSurface->DrawVLineRGBA(iX + 11, iY + 5, 3,
                             m_cColors[ORDERBTN_RIM].GetARGB());
  m_pcSurface->DrawVLineRGBA(iX + 4, iY + 6, 2,
                             m_cColors[ORDERBTN_FACE].GetARGB());
  m_pcSurface->DrawVLineRGBA(iX + 9, iY + 6, 2,
                             m_cColors[ORDERBTN_FACE].GetARGB());
  m_pcSurface->DrawHLineRGBA(iX + 5, iY + 7, 4,
                             m_cColors[ORDERBTN_FACE].GetARGB());
  m_pcSurface->DrawHLineRGBA(iX + 4, iY + 8, 6,
                             m_cColors[ORDERBTN_RIM].GetARGB());
  m_pcSurface->DrawHLineRGBA(iX + 2, iY + 7, 2,
                             m_cColors[ORDERBTN_RIM].GetARGB());
  m_pcSurface->DrawHLineRGBA(iX + 10, iY + 7, 2,
                             m_cColors[ORDERBTN_RIM].GetARGB());
  m_pcSurface->DrawHLineRGBA(iX + 5, iY + 6, 4, dwBlack);
  m_pcSurface->DrawVLineRGBA(iX + 4, iY + 4, 2, dwBlack);
  m_pcSurface->DrawVLineRGBA(iX + 3, iY + 2, 2, dwBlack);
  m_pcSurface->DrawPixelRGBA(iX + 5, iY + 5, dwBlack);
  m_pcSurface->DrawVLineRGBA(iX + 9, iY + 4, 2, dwBlack);
  m_pcSurface->DrawVLineRGBA(iX + 10, iY + 2, 2, dwBlack);
  m_pcSurface->DrawPixelRGBA(iX + 8, iY + 5, dwBlack);
  m_pcSurface->DrawHLineRGBA(iX + 5, iY + 3, 4,
                             m_cColors[ORDERBTN_ARROW].GetARGB());
  m_pcSurface->DrawHLineRGBA(iX + 6, iY + 4, 2,
                             m_cColors[ORDERBTN_ARROW].GetARGB());
  m_pcSurface->DrawHLineRGBA(iX + 6, iY + 5, 2,
                             m_cColors[ORDERBTN_ARROW_EDGE].GetARGB());
  m_pcSurface->DrawPixelRGBA(iX + 5, iY + 4,
                             m_cColors[ORDERBTN_ARROW_EDGE].GetARGB());
  m_pcSurface->DrawPixelRGBA(iX + 4, iY + 3,
                             m_cColors[ORDERBTN_ARROW_EDGE].GetARGB());
  m_pcSurface->DrawPixelRGBA(iX + 8, iY + 4,
                             m_cColors[ORDERBTN_ARROW_EDGE].GetARGB());
  m_pcSurface->DrawPixelRGBA(iX + 9, iY + 3,
                             m_cColors[ORDERBTN_ARROW_EDGE].GetARGB());
}

// FUNCTION: AOA_2_8_0 0x42E540
// ?DrawUp@CShipSysOrderBtn@@UAEXXZ
// A picture drawn pixel by pixel: the numbers are places in it.
void CShipSysOrderBtn::DrawUp() {
  int iX = m_rcClient.GetWidth() / 2 + m_rcClient.left - ORDER_BTN_WIDTH / 2;
  int iY = m_rcClient.top;
  DWORD dwBlack = BTN_INNER_COLOR;
  m_pcSurface->DrawHLineRGBA(iX - 2, iY + 5, 3,
                             m_cColors[ORDERBTN_PINS].GetARGB());
  m_pcSurface->DrawHLineRGBA(iX + 13, iY + 5, 3,
                             m_cColors[ORDERBTN_PINS].GetARGB());
  m_pcSurface->DrawHLineRGBA(iX + 2, iY, 10, m_cColors[ORDERBTN_RIM].GetARGB());
  m_pcSurface->DrawPixelRGBA(iX + 1, iY + 1, m_cColors[ORDERBTN_RIM].GetARGB());
  m_pcSurface->DrawPixelRGBA(iX + 12, iY + 1,
                             m_cColors[ORDERBTN_RIM].GetARGB());
  m_pcSurface->DrawVLineRGBA(iX, iY + 2, 3, m_cColors[ORDERBTN_RIM].GetARGB());
  m_pcSurface->DrawVLineRGBA(iX + 13, iY + 2, 3,
                             m_cColors[ORDERBTN_RIM].GetARGB());
  m_pcSurface->DrawVLineRGBA(iX + 1, iY + 2, 3,
                             m_cColors[ORDERBTN_FACE].GetARGB());
  m_pcSurface->DrawVLineRGBA(iX + 12, iY + 2, 3,
                             m_cColors[ORDERBTN_FACE].GetARGB());
  m_pcSurface->DrawVLineRGBA(iX + 2, iY + 1, 4,
                             m_cColors[ORDERBTN_FACE].GetARGB());
  m_pcSurface->DrawVLineRGBA(iX + 11, iY + 1, 4,
                             m_cColors[ORDERBTN_FACE].GetARGB());
  m_pcSurface->DrawHLineRGBA(iX + 3, iY + 1, 8,
                             m_cColors[ORDERBTN_LIGHT].GetARGB());
  m_pcSurface->DrawHLineRGBA(iX + 5, iY + 2, 4,
                             m_cColors[ORDERBTN_LIGHT].GetARGB());
  m_pcSurface->DrawPixelRGBA(iX + 4, iY + 2, m_cColors[ORDERBTN_RIM].GetARGB());
  m_pcSurface->DrawPixelRGBA(iX + 9, iY + 2, m_cColors[ORDERBTN_RIM].GetARGB());
  m_pcSurface->DrawPixelRGBA(iX + 3, iY + 4, m_cColors[ORDERBTN_RIM].GetARGB());
  m_pcSurface->DrawPixelRGBA(iX + 10, iY + 4,
                             m_cColors[ORDERBTN_RIM].GetARGB());
  m_pcSurface->DrawVLineRGBA(iX + 3, iY + 5, 2,
                             m_cColors[ORDERBTN_FACE].GetARGB());
  m_pcSurface->DrawVLineRGBA(iX + 10, iY + 5, 2,
                             m_cColors[ORDERBTN_FACE].GetARGB());
  m_pcSurface->DrawVLineRGBA(iX + 2, iY + 5, 3,
                             m_cColors[ORDERBTN_RIM].GetARGB());
  m_pcSurface->DrawVLineRGBA(iX + 11, iY + 5, 3,
                             m_cColors[ORDERBTN_RIM].GetARGB());
  m_pcSurface->DrawVLineRGBA(iX + 4, iY + 6, 2,
                             m_cColors[ORDERBTN_FACE].GetARGB());
  m_pcSurface->DrawVLineRGBA(iX + 9, iY + 6, 2,
                             m_cColors[ORDERBTN_FACE].GetARGB());
  m_pcSurface->DrawHLineRGBA(iX + 5, iY + 7, 4,
                             m_cColors[ORDERBTN_FACE].GetARGB());
  m_pcSurface->DrawHLineRGBA(iX + 4, iY + 8, 6,
                             m_cColors[ORDERBTN_RIM].GetARGB());
  m_pcSurface->DrawHLineRGBA(iX + 2, iY + 7, 2,
                             m_cColors[ORDERBTN_RIM].GetARGB());
  m_pcSurface->DrawHLineRGBA(iX + 10, iY + 7, 2,
                             m_cColors[ORDERBTN_RIM].GetARGB());
  m_pcSurface->DrawHLineRGBA(iX + 5, iY + 6, 4, dwBlack);
  m_pcSurface->DrawVLineRGBA(iX + 4, iY + 4, 2, dwBlack);
  m_pcSurface->DrawVLineRGBA(iX + 3, iY + 2, 2, dwBlack);
  m_pcSurface->DrawPixelRGBA(iX + 5, iY + 5, dwBlack);
  m_pcSurface->DrawVLineRGBA(iX + 9, iY + 4, 2, dwBlack);
  m_pcSurface->DrawVLineRGBA(iX + 10, iY + 2, 2, dwBlack);
  m_pcSurface->DrawPixelRGBA(iX + 8, iY + 5, dwBlack);
  m_pcSurface->DrawHLineRGBA(iX + 5, iY + 3, 4,
                             m_cColors[ORDERBTN_ARROW_OFF].GetARGB());
  m_pcSurface->DrawHLineRGBA(iX + 6, iY + 4, 2,
                             m_cColors[ORDERBTN_ARROW_OFF].GetARGB());
  m_pcSurface->DrawHLineRGBA(iX + 6, iY + 5, 2,
                             m_cColors[ORDERBTN_ARROW_OFF].GetARGB());
  m_pcSurface->DrawPixelRGBA(iX + 5, iY + 4,
                             m_cColors[ORDERBTN_ARROW_OFF].GetARGB());
  m_pcSurface->DrawPixelRGBA(iX + 4, iY + 3,
                             m_cColors[ORDERBTN_ARROW_OFF].GetARGB());
  m_pcSurface->DrawPixelRGBA(iX + 8, iY + 4,
                             m_cColors[ORDERBTN_ARROW_OFF].GetARGB());
  m_pcSurface->DrawPixelRGBA(iX + 9, iY + 3,
                             m_cColors[ORDERBTN_ARROW_OFF].GetARGB());
}

// FUNCTION: AOA_2_8_0 0x42EEC0
// ??0CShipSysMgrWin@@QAE@XZ
CShipSysMgrWin::CShipSysMgrWin() {
  m_pcShip = NULL;
  SetBorder(SYSWIN_SIDE_BORDER, ceTitleHeight, SYSWIN_SIDE_BORDER,
            BOTTOM_BORDER, &SGfxColor(0u, 0u, 0u));
  m_fMin = 0.0f;
  m_fMax = SYSWIN_START_RANGE;
  m_pcPowerBar = NULL;
  m_pcSystems = NULL;
  ClearBackColor();
  m_bRedrawOnFocus = false;
  m_pcTitleFont = new CGdiFont;
  m_cColors.Set(SYSWIN_COLORS, NULL);
  m_cColors[SYSWIN_GROUND].SetRGB(SYSWIN_GROUND_COLOR);
  m_cColors[SYSWIN_FRAME].SetRGB(SYSWIN_FRAME_COLOR);
  m_cColors[SYSWIN_LIGHT].SetRGB(SYSWIN_LIGHT_COLOR);
  m_cColors[SYSWIN_TEXT].SetRGB(SYSWIN_TITLE_COLOR);
  m_cColors[SYSWIN_UNUSED].SetRGB(SYSWIN_UNUSED_COLOR);
  m_pcOrderBtn = NULL;
  m_pcCurList = &m_cFrames;
}

// FUNCTION: AOA_2_8_0 0x42F080
// ??1CShipSysMgrWin@@UAE@XZ
CShipSysMgrWin::~CShipSysMgrWin() {
  SAFE_DELETE(m_pcPowerBar);
  SAFE_DELETE(m_pcTitleFont);
}

// FUNCTION: AOA_2_8_0 0x42F2A0
// ?SetSurface@CShipSysMgrWin@@UAEXK@Z
void CShipSysMgrWin::SetSurface(unsigned long dwSurface) {
  CDxSurface* pcSurface = (CDxSurface*)dwSurface;
#line 261
  AOA_ASSERT(pcSurface);
#if AOA_VERSION < AOA_2_9_2
  m_pcTitleFont->SetSurface(pcSurface);
#endif
  m_pcTitleFont->SetBold(true);
  m_pcTitleFont->Create(TITLE_FONT);
#line 266
  AOA_ASSERT(m_pcTitleFont->IsValid());
}

// FUNCTION: AOA_2_8_0 0x42F3B0
// ?OnChildFocus@CShipSysMgrWin@@UAEXPAVCGfxWinBase@@_N@Z
void CShipSysMgrWin::OnChildFocus(CGfxWinBase* pcWin, bool bFocused) {
  AOA_ASSERT(pcWin);
}

// FUNCTION: AOA_2_8_0 0x42F3F0
// ?MoveFrame@CShipSysMgrWin@@QAEXPAVCShipSysBarFrame@@_N@Z
void CShipSysMgrWin::MoveFrame(CShipSysBarFrame* pcFrame, bool bDown) {
#line 279
  AOA_ASSERT(pcFrame);
  CPtrDNode<CShipSysBarFrame>* pcNode = m_pcCurList->FindNode(pcFrame);
  AOA_ASSERT(pcNode);
  if (bDown) {
    if (!pcNode->m_pcNext) return;
    pcNode->MoveAfter(pcNode->m_pcNext);
    if (m_pcMouseHdlr) {
      // the mouse stays on the row
      POINT ptMouse;
      GetCursorPos(&ptMouse);
      ptMouse.y += ceRowHeight;
      SetCursorPos(ptMouse.x, ptMouse.y);
    }
  } else {
    if (!pcNode->m_pcPrev) return;
    pcNode->MoveBefore(pcNode->m_pcPrev);
    if (m_pcMouseHdlr) {
      POINT ptMouse;
      GetCursorPos(&ptMouse);
      ptMouse.y -= ceRowHeight;
      SetCursorPos(ptMouse.x, ptMouse.y);
    }
  }
  Layout();
}

// FUNCTION: AOA_2_8_0 0x42F790
// ?OnChildPressed@CShipSysMgrWin@@UAEXPAVCGfxWinBase@@@Z
void CShipSysMgrWin::OnChildPressed(CGfxWinBase* pcChild) {
  if (pcChild == m_pcOrderBtn) {
    if (((CGfxWinBtn*)pcChild)->m_bDown)
      m_pcCurList = &m_cFrames;
    else
      m_pcCurList = &m_cFramesInShipOrder;
    Layout();
  }
}

// FUNCTION: AOA_2_8_0 0x42F7D0
// ?GetNeededHeight@CShipSysMgrWin@@QAEHXZ
int CShipSysMgrWin::GetNeededHeight() {
  CPtrDNode<CShipSysBarFrame>* pcNode = m_pcCurList->m_pcFirstNode;
  int iHeight = ceTitleHeight;
  for (; pcNode; pcNode = pcNode->m_pcNext) {
    CShipSysBarFrame* pcBar = pcNode->m_pcItem;
#line 350
    AOA_ASSERT(pcBar);
    iHeight += ceRowHeight;
  }
  return m_sBorder.top + m_sBorder.bottom + iHeight + BOTTOM_SPACE;
}

// Fits the power bar and the rows to the new size; rows that don't fit in are
// hidden.
// FUNCTION: AOA_2_8_0 0x42F830
// ?SetSize@CShipSysMgrWin@@UAE_NHH_N@Z
bool CShipSysMgrWin::SetSize(int iWidth, int iHeight, bool bForce) {
  int iMore = 0;
  if ((unsigned int)iWidth < ceMinWidth) iMore = ceMinWidth - iWidth;
  if (!CGfxWinBase::SetSize(iWidth + iMore, iHeight, bForce)) return false;
  int iBottom = m_rcClient.GetHeight();
  if (m_pcPowerBar) {
    m_pcPowerBar->SetWinPos(POWER_BAR_MARGIN, 0, true);
    m_pcPowerBar->SetSize(iWidth - 2 * POWER_BAR_MARGIN, POWER_BAR_HEIGHT,
                          true);
  }
  int iY = ceTitleHeight;
  for (CPtrDNode<CShipSysBarFrame>* pcNode = m_pcCurList->m_pcFirstNode; pcNode;
       pcNode = pcNode->m_pcNext) {
    CShipSysBarFrame* pcBar = pcNode->m_pcItem;
#line 384
    AOA_ASSERT(pcBar);
    pcBar->SetSize(m_rcClient.GetWidth(), ceRowHeight - 1, true);
    pcBar->SetWinPos(0, iY, true);
    int iNext = iY + ceRowHeight;
    if (iNext > iBottom)
      pcBar->Hide();
    else
      pcBar->Show();
    iY = iNext;
  }
  if (m_pcOrderBtn)
    m_pcOrderBtn->SetWinPos(
        m_rcClient.right - m_rcClient.left - ORDER_BTN_RIGHT, ORDER_BTN_TOP,
        true);
  return true;
}

// Gives the ship's systems the order of the rows and puts the rows below each
// other.
// FUNCTION: AOA_2_8_0 0x42F960
// ?Layout@CShipSysMgrWin@@QAEXXZ
void CShipSysMgrWin::Layout() {
  if (!m_pcSystems) return;
  CPtrDNode<CShipSysBarFrame>* pcNode = m_pcCurList->m_pcFirstNode;
  int i = 0;
  if (m_pcCurList == &m_cFrames) {
    for (; pcNode; pcNode = pcNode->m_pcNext) {
      CShipSystem* pcSystem = pcNode->m_pcItem->GetLinkToBase();
      if (pcSystem) {
        m_pcSystems->MoveSystem(pcSystem, i);
        pcNode->m_pcItem->SetOrder(i++);
      }
    }
  }
  pcNode = m_pcCurList->m_pcFirstNode;
  int iY = ceTitleHeight;
  int iBottom = m_rcClient.GetHeight();
  for (; pcNode; pcNode = pcNode->m_pcNext) {
    CShipSysBarFrame* pcBar = pcNode->m_pcItem;
#line 432
    AOA_ASSERT(pcBar);
    pcBar->SetWinPos(0, iY, true);
    int iNext = iY + ceRowHeight;
    if (iNext > iBottom)
      pcBar->Hide();
    else
      pcBar->Show();
    iY = iNext;
  }
  m_bDirty = true;
  m_bChildDirty = true;
}

// FUNCTION: AOA_2_8_0 0x42FA60
// ?DrawBackground@CShipSysMgrWin@@UAE_NXZ
bool CShipSysMgrWin::DrawBackground() {
  CGfxWinBase::DrawBackground();
  SRect& rsFrame = m_rcFrame;
  int iX = rsFrame.left + TITLE_LEFT;
  int iWidth = iX - rsFrame.left + 1;
  m_pcSurface->DrawHLineRGBA(rsFrame.left + 2, FRAME_TOP_OUTER, iWidth - 1,
                             m_cColors[SYSWIN_FRAME].GetARGB());
  m_pcSurface->DrawHLineRGBA(m_rcFrame.left, FRAME_TOP_INNER, iWidth,
                             m_cColors[SYSWIN_FRAME].GetARGB());
  iWidth = m_rcFrame.GetWidth();
  m_pcSurface->DrawHLineRGBA(m_rcFrame.left, m_rcFrame.bottom - 1, iWidth,
                             m_cColors[SYSWIN_FRAME].GetARGB());
  m_pcSurface->DrawHLineRGBA(m_rcFrame.left + 2, m_rcFrame.bottom, iWidth - 4,
                             m_cColors[SYSWIN_FRAME].GetARGB());
  // the title's box
  m_pcSurface->DrawHLineRGBA(iX + 2, 0, SYSWIN_TITLE_WIDTH - 3,
                             m_cColors[SYSWIN_FRAME].GetARGB());
  m_pcSurface->DrawHLineRGBA(iX + 5, 2, SYSWIN_TITLE_WIDTH - 9,
                             m_cColors[SYSWIN_LIGHT].GetARGB());
  m_pcSurface->DrawHLineRGBA(iX + 3, 3, 3, m_cColors[SYSWIN_LIGHT].GetARGB());
  m_pcSurface->DrawVLineRGBA(iX + 3, 4, 2, m_cColors[SYSWIN_LIGHT].GetARGB());
  m_pcSurface->DrawHLineRGBA(iX + 1, 1, 3, m_cColors[SYSWIN_FRAME].GetARGB());
  m_pcSurface->DrawVLineRGBA(iX, 2, 5, m_cColors[SYSWIN_FRAME].GetARGB());
  m_pcSurface->DrawVLineRGBA(iX + 1, 2, 5, m_cColors[SYSWIN_FRAME].GetARGB());
  HFONT hFont = m_pcTitleFont->GetHandle();
  HDC hDC = m_pcSurface->GetDC();
  SetBkMode(hDC, TRANSPARENT);
  SelectObject(hDC, hFont);
  SetTextColor(hDC, m_cColors[SYSWIN_TEXT].GetRef() & COLOR_RGB_MASK);
  SetTextCharacterExtra(hDC, 1);
  TEXTMETRIC tm;
  GetTextMetrics(hDC, &tm);
  if (IsStrEmpty(GetText())) SetText("No Title");
  TextOut(hDC, iX + TITLE_INDENT, TITLE_TOP - tm.tmInternalLeading,
          m_cText.Str(), m_cText.GetLength());
  m_pcSurface->ReleaseDC(hDC);
  iX += SYSWIN_TITLE_WIDTH;
  m_pcSurface->DrawHLineRGBA(iX - 3, 1, 3, m_cColors[SYSWIN_FRAME].GetARGB());
  m_pcSurface->DrawHLineRGBA(iX - 4, 4, -5, m_cColors[SYSWIN_LIGHT].GetARGB());
  m_pcSurface->DrawVLineRGBA(iX - 3, 4, 2, m_cColors[SYSWIN_LIGHT].GetARGB());
  m_pcSurface->DrawVLineRGBA(iX, 2, 5, m_cColors[SYSWIN_FRAME].GetARGB());
  m_pcSurface->DrawVLineRGBA(iX - 1, 2, 5, m_cColors[SYSWIN_FRAME].GetARGB());
#if AOA_VERSION >= AOA_2_9_2  // the same, worded otherwise
  iWidth = m_rcFrame.right - m_rcFrame.left - iX + 1;
#else
  iWidth = m_rcFrame.GetRange() - iX + 1;
#endif
  m_pcSurface->DrawHLineRGBA(iX - 1, FRAME_TOP_OUTER, iWidth - 1,
                             m_cColors[SYSWIN_FRAME].GetARGB());
  m_pcSurface->DrawHLineRGBA(iX, FRAME_TOP_INNER, iWidth,
                             m_cColors[SYSWIN_FRAME].GetARGB());
  return true;
}

// Takes the systems of another ship: a bar for its power plant and a frame with
// bars for each shield, scanner, ECM and gun.
// FUNCTION: AOA_2_8_0 0x4300F0
// ?LinkToObject@CShipSysMgrWin@@QAEXPAVCGameShip@@@Z
void CShipSysMgrWin::LinkToObject(CGameShip* pcObject) {
#line 510
  AOA_ASSERT(pcObject);
  m_pcShip = pcObject;
  ClearChildren();
  m_cFrames.RemoveAll();
  m_cFramesInShipOrder.RemoveAll();
  SAFE_DELETE(m_pcPowerBar);
  CShipSystemManager* pcSystems = pcObject->m_pcSceneObj;
  m_pcSystems = pcSystems;
  CPtrDNode<CShipSystem>* pcNode = pcSystems->m_cSystems.m_pcFirstNode;
  if (!pcNode) return;
  m_pcPowerBar = new CSysPowerBar;
  CShipSystem* pcData = pcSystems->GetNthPowerPlant(0);
  if (pcData) {
    m_pcPowerBar->SetLinker(pcData, 0u);
    m_fMax = pcData->GetMaxCharge() + CAPACITY_SPACE;
    m_fMin = 0.0f;
    UpdateRange();
    m_pcPowerBar->SetText(pcData->GetName());
  }
  AddChild(m_pcPowerBar, false);
  m_pcPowerBar->SetRange(m_fMin, m_fMax);
  m_pcPowerBar->InitDividers();
  m_pcPowerBar->Show();
  float fMax = 0.0f;
  for (; pcNode; pcNode = pcNode->m_pcNext) {
    pcData = pcNode->m_pcItem;
#line 547
    AOA_ASSERT(pcData);
    if (pcData->IsGunSystem() && !(char)((CGunSystemData*)pcData)->m_iGrade)
      continue;
    switch (pcData->m_iType) {
      case ceSystemShield:
      case ceSystemScanner:
      case ceSystemECM:
      case ceSystemGun: {
        CShipSysBarFrame* pcFrame = m_cFrames.AddItem(
            new CShipSysBarFrame(pcData), (DWORD&)pcData, true);
        pcFrame->SetPowerBar(m_pcPowerBar);
        AddToOrder(pcFrame);
        if (pcData->GetMaxCharge() > fMax) fMax = pcData->GetMaxCharge();
        if (pcFrame) {
          pcFrame->SetText(pcData->GetName());
          AddChild(pcFrame, false);
          pcFrame->InitParts();
          pcFrame->SetRange(m_fMin, m_fMax);
          pcFrame->Show();
        }
      } break;
      case ceSystemPowerPlant:
      case ceSystemEngine:
      case ceSystemHyperDrive:
      case ceSystemInternalFuel:
      case ceSystemHull:
      case ceSystemCommunication:
      case ceSystemCargo:
      case ceSystemHangar:
      case ceSystemMissile:
      case ceSystemRackMount:
      case ceSystemInternalHull:
      case ceSystemMissileLauncher:
      case ceSystemGravDrive:
      case ceSystemIDrive:
      case ceSystemEWCenter:
      case ceSystemBridge:
      case ceSystemFlagBridge:
      case ceSystemAuxCon:
      case ceSystemReactor:
        break;
      default:
        g_cLog.Printf("CShipSysMgrWin::LinkToObject Unhandled [%d]",
                      pcData->m_iType);
        break;
    }
  }
  m_pcPowerBar->SetPowerRange(0.0f, fMax + POWER_SPACE);
  m_pcOrderBtn = new CShipSysOrderBtn("Order Toggle");
  AddChild(m_pcOrderBtn, true);
  m_pcOrderBtn->SetSize(ORDER_BTN_WIDTH, ORDER_BTN_HEIGHT, true);
  m_pcOrderBtn->Press();
  m_pcOrderBtn->Show();
  SetSize(m_rcWin.GetWidth(), GetNeededHeight(), true);
  Layout();
}

// FUNCTION: AOA_2_8_0 0x430710
// ?SetMouseHdlr@CShipSysMgrWin@@QAEXPAVCGameWndMgr@@@Z
void CShipSysMgrWin::SetMouseHdlr(CGameWndMgr* pcMouseHdlr) {
#line 625
  AOA_ASSERT(pcMouseHdlr);
  m_pcMouseHdlr = pcMouseHdlr;
}

// FUNCTION: AOA_2_8_0 0x430750
// ?CheckBar@CShipSysMgrWin@@QAEXPAVCShipSysBarFrame@@@Z
void CShipSysMgrWin::CheckBar(CShipSysBarFrame* pcBar) {
  // the original's check is the wrong way round
  if (pcBar) {
#line 641
    g_cLog.Printf("[ASSERT ERROR] Msg[%s] %s:%d - SHUTTING DOWN", "pcBar",
                  __FILE__, __LINE__);
    _exit(2);
  }
}

// FUNCTION: AOA_2_8_0 0x430790
// ?SetRange@CShipSysMgrWin@@QAEXMM@Z
void CShipSysMgrWin::SetRange(float fMin, float fMax) {
  m_fMin = fMin;
  m_fMax = fMax + RANGE_SPACE;
  UpdateRange();
}

// FUNCTION: AOA_2_8_0 0x42DA60
// ??1CShipSysOrderBtn@@UAE@XZ
// SYNTHETIC: AOA_2_8_0 0x42DA40
// ??_GCShipSysOrderBtn@@UAEPAXI@Z
// SYNTHETIC: AOA_2_8_0 0x42F060
// ??_GCShipSysMgrWin@@UAEPAXI@Z
// TEMPLATE: AOA_2_8_0 0x430800
// ?Add@?$CPtrDataList@VCShipSysBarFrame@@@@QAEPAV?$CPtrDNode@VCShipSysBarFrame@@@@PAVCShipSysBarFrame@@_N@Z
// SYNTHETIC: AOA_2_8_0 0x4309A0
// ??_G?$CPtrDNode@VCShipSysBarFrame@@@@UAEPAXI@Z
// VTABLE: AOA_2_8_0 0x594F14
// class CPtrDNode<CShipSysBarFrame>
// TEMPLATE: AOA_2_8_0 0x430AD0
// ?Add@?$CPtrDataList@VCShipSysBarFrame@@@@QAEPAV?$CPtrDNode@VCShipSysBarFrame@@@@PAVCShipSysBarFrame@@ABK_N@Z
// FUNCTION: AOA_2_8_0 0x430CB0
// ?DrawPixelRGBA@CDxSurface@@QAEXHHK@Z
// FUNCTION: AOA_2_8_0 0x430CD0
// ?DrawHLineRGBA@CDxSurface@@QAEXHHHK@Z

// only in 2.9.2 at a place of their own
// FUNCTION: AOA_2_9_2 0x42CD20
// ?DrawVLineRGBA@CDxSurface@@QAEXHHHK@Z
