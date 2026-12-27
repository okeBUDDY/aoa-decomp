// AoAClientCode\ShipSysMgrWin.cpp: the window with a row for every ship
// system. Placeholder names.
// clang-format off: the headers below need these first
#include "StdAfx.h"
// clang-format on
#include "ShipSysMgrWin.hpp"
#include "GunSystemData.hpp"
#pragma hdrstop
#line 51 "D:\\dv\\aoa\\src\\AoAClientCode\\ShipSysMgrWin.cpp"

// Expanded where it is used; the places of the destructor (0x42DA60) and the
// vtable show that it stood here.
CShipSysOrderBtn::CShipSysOrderBtn(const CStr& rcName) {
  Init();
  m_cText = rcName.Str();
}

// FUNCTION: AOA_2_8_0 0x42DB20
// ?Init@CShipSysOrderBtn@@UAEXXZ
void CShipSysOrderBtn::Init() {
  m_cColors.Set(7, NULL);
  m_cColors[ORDERBTN_ARROW].SetRGB(0xA8, 0x93, 0x7E);
  m_cColors[ORDERBTN_ARROW_EDGE].SetRGB(0x7D, 0x6D, 0x5E);
  m_cColors[ORDERBTN_ARROW_OFF].SetRGB(0x35, 0x35, 0x35);
  m_cColors[ORDERBTN_FACE].SetRGB(0x47, 0x3E, 0x35);
  m_cColors[ORDERBTN_RIM].SetRGB(0x2E, 0x28, 0x22);
  m_cColors[ORDERBTN_LIGHT].SetRGB(0x51, 0x47, 0x3D);
  m_cColors[ORDERBTN_PINS].SetRGB(0x3F, 0x37, 0x2F);
  m_bRepeat = false;
  m_bToggle = true;
}

// FUNCTION: AOA_2_8_0 0x42DBE0
// ?DrawDown@CShipSysOrderBtn@@UAEXXZ
void CShipSysOrderBtn::DrawDown() {
  int iX = m_rcClient.GetWidth() / 2 + m_rcClient.left - 7;
  int iY = m_rcClient.top;
  DWORD dwBlack = 0x0A0A0A;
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
void CShipSysOrderBtn::DrawUp() {
  int iX = m_rcClient.GetWidth() / 2 + m_rcClient.left - 7;
  int iY = m_rcClient.top;
  DWORD dwBlack = 0x0A0A0A;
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
  m_pcObject = NULL;
  SetBorder(1, ceTitleHeight, 1, 2, &SGfxColor(0, 0, 0));
  m_fMin = 0.0f;
  m_fMax = 100.0f;
  m_pcPowerBar = NULL;
  m_pcSystems = NULL;
  ClearBackColor();
  m_bRedrawOnFocus = false;
  m_pcTitleFont = new CGdiFont;
  m_cColors.Set(5, NULL);
  m_cColors[SYSWIN_GROUND].SetRGB(0x0A, 0x0A, 0x0A);
  m_cColors[SYSWIN_FRAME].SetRGB(0x38, 0x35, 0x29);
  m_cColors[SYSWIN_LIGHT].SetRGB(0x43, 0x4D, 0x5C);
  m_cColors[SYSWIN_TEXT].SetRGB(0x98, 0x90, 0x6F);
  m_cColors[4].SetRGB(0xB4, 0xB4, 0x0B);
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
  AOA_ASSERT(pcSurface);
  m_pcTitleFont->SetSurface(pcSurface);
  m_pcTitleFont->SetBold(true);
  m_pcTitleFont->Create("Tahoma", 12, 7);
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
      m_pcCurList = &m_cFrames2;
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
  return m_sBorder.top + m_sBorder.bottom + iHeight + 5;
}

// FUNCTION: AOA_2_8_0 0x42F830
// ?SetSize@CShipSysMgrWin@@UAE_NHH_N@Z
bool CShipSysMgrWin::SetSize(int iWidth, int iHeight, bool bRedraw) {
  int iMore = 0;
  if ((unsigned int)iWidth < ceMinWidth) iMore = ceMinWidth - iWidth;
  if (!CGfxWinBase::SetSize(iWidth + iMore, iHeight, bRedraw)) return false;
  int iBottom = m_rcClient.GetHeight();
  if (m_pcPowerBar) {
    m_pcPowerBar->SetScreenPos(5, 0, true);
    m_pcPowerBar->SetSize(iWidth - 10, 14, true);
  }
  int iY = ceTitleHeight;
  for (CPtrDNode<CShipSysBarFrame>* pcNode = m_pcCurList->m_pcFirstNode; pcNode;
       pcNode = pcNode->m_pcNext) {
    CShipSysBarFrame* pcBar = pcNode->m_pcItem;
#line 384
    AOA_ASSERT(pcBar);
    pcBar->SetSize(m_rcClient.GetWidth(), ceRowHeight - 1, true);
    pcBar->SetScreenPos(0, iY, true);
    int iNext = iY + ceRowHeight;
    if (iNext > iBottom)
      pcBar->Hide();
    else
      pcBar->Show();
    iY = iNext;
  }
  if (m_pcOrderBtn)
    m_pcOrderBtn->SetScreenPos(m_rcClient.right - m_rcClient.left - 32, 15,
                               true);
  return true;
}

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
    pcBar->SetScreenPos(0, iY, true);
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
  int iX = rsFrame.left + 36;
  int iWidth = iX - rsFrame.left + 1;
  m_pcSurface->DrawHLineRGBA(rsFrame.left + 2, 7, iWidth - 1,
                             m_cColors[SYSWIN_FRAME].GetARGB());
  m_pcSurface->DrawHLineRGBA(m_rcFrame.left, 8, iWidth,
                             m_cColors[SYSWIN_FRAME].GetARGB());
  iWidth = m_rcFrame.GetWidth();
  m_pcSurface->DrawHLineRGBA(m_rcFrame.left, m_rcFrame.bottom - 1, iWidth,
                             m_cColors[SYSWIN_FRAME].GetARGB());
  m_pcSurface->DrawHLineRGBA(m_rcFrame.left + 2, m_rcFrame.bottom, iWidth - 4,
                             m_cColors[SYSWIN_FRAME].GetARGB());
  // the title's box
  m_pcSurface->DrawHLineRGBA(iX + 2, 0, 120, m_cColors[SYSWIN_FRAME].GetARGB());
  m_pcSurface->DrawHLineRGBA(iX + 5, 2, 114, m_cColors[SYSWIN_LIGHT].GetARGB());
  m_pcSurface->DrawHLineRGBA(iX + 3, 3, 3, m_cColors[SYSWIN_LIGHT].GetARGB());
  m_pcSurface->DrawVLineRGBA(iX + 3, 4, 2, m_cColors[SYSWIN_LIGHT].GetARGB());
  m_pcSurface->DrawHLineRGBA(iX + 1, 1, 3, m_cColors[SYSWIN_FRAME].GetARGB());
  m_pcSurface->DrawVLineRGBA(iX, 2, 5, m_cColors[SYSWIN_FRAME].GetARGB());
  m_pcSurface->DrawVLineRGBA(iX + 1, 2, 5, m_cColors[SYSWIN_FRAME].GetARGB());
  HFONT hFont = m_pcTitleFont->GetHandle();
  HDC hDC = m_pcSurface->GetDC();
  SetBkMode(hDC, TRANSPARENT);
  SelectObject(hDC, hFont);
  SetTextColor(hDC, m_cColors[SYSWIN_TEXT].GetRef() & 0xFFFFFF);
  SetTextCharacterExtra(hDC, 1);
  TEXTMETRIC tm;
  GetTextMetrics(hDC, &tm);
  if (IsStrEmpty(GetText())) SetText("No Title");
  TextOut(hDC, iX + 10, 4 - tm.tmInternalLeading, m_cText.Str(),
          m_cText.GetLength());
  m_pcSurface->ReleaseDC(hDC);
  iX += 123;
  m_pcSurface->DrawHLineRGBA(iX - 3, 1, 3, m_cColors[SYSWIN_FRAME].GetARGB());
  m_pcSurface->DrawHLineRGBA(iX - 4, 4, -5, m_cColors[SYSWIN_LIGHT].GetARGB());
  m_pcSurface->DrawVLineRGBA(iX - 3, 4, 2, m_cColors[SYSWIN_LIGHT].GetARGB());
  m_pcSurface->DrawVLineRGBA(iX, 2, 5, m_cColors[SYSWIN_FRAME].GetARGB());
  m_pcSurface->DrawVLineRGBA(iX - 1, 2, 5, m_cColors[SYSWIN_FRAME].GetARGB());
  iWidth = m_rcFrame.GetRange() - iX + 1;
  m_pcSurface->DrawHLineRGBA(iX - 1, 7, iWidth - 1,
                             m_cColors[SYSWIN_FRAME].GetARGB());
  m_pcSurface->DrawHLineRGBA(iX, 8, iWidth, m_cColors[SYSWIN_FRAME].GetARGB());
  return true;
}

// FUNCTION: AOA_2_8_0 0x4300F0
// ?LinkToObject@CShipSysMgrWin@@QAEXPAVCGameShip@@@Z
void CShipSysMgrWin::LinkToObject(CGameShip* pcObject) {
#line 510
  AOA_ASSERT(pcObject);
  m_pcObject = pcObject;
  ClearChildren();
  m_cFrames.RemoveAll();
  m_cFrames2.RemoveAll();
  SAFE_DELETE(m_pcPowerBar);
  CShipSystemManager* pcSystems = pcObject->m_pcSceneObj;
  m_pcSystems = pcSystems;
  CPtrDNode<CShipSystem>* pcNode = pcSystems->m_cSystems.m_pcFirstNode;
  if (!pcNode) return;
  m_pcPowerBar = new CSysPowerBar;
  CShipSystem* pcData = pcSystems->GetNthUntyped(0);
  if (pcData) {
    m_pcPowerBar->SetLinker(pcData, 0);
    m_fMax = pcData->GetCapacity() + 20.0f;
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
        if (pcData->GetCapacity() > fMax) fMax = pcData->GetCapacity();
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
  m_pcPowerBar->SetPowerRange(0.0f, fMax + 5.0f);
  m_pcOrderBtn = new CShipSysOrderBtn("Order Toggle");
  AddChild(m_pcOrderBtn, true);
  m_pcOrderBtn->SetSize(14, 9, true);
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
    g_cLog.Printf("[ASSERT ERROR] Msg[%s] %s:%d - SHUTTING DOWN", "pcBar",
                  __FILE__, 642);
    _exit(2);
  }
}

// FUNCTION: AOA_2_8_0 0x430790
// ?SetRange@CShipSysMgrWin@@QAEXMM@Z
void CShipSysMgrWin::SetRange(float fMin, float fMax) {
  m_fMin = fMin;
  m_fMax = fMax + 10.0f;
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
