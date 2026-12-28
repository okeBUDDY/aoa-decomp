#line 2 "D:\\dv\\aoa\\src\\AoAClientCode\\ShipSysBarFrame.cpp"
#if AOA_VERSION >= AOA_2_9_2
#line 2 "C:\\dv\\aoa\\src\\AoAClientCode\\ShipSysBarFrame.cpp"
#endif
// AoAClientCode\ShipSysBarFrame.cpp: a ship system's row in the systems
// window.

// the headers below need these first
#include "StdAfx.h"

#include "ShipSysBarFrame.hpp"
#include "ShipSysMgrWin.hpp"

#define SYSROW_ARROW_WIDTH 8  // the arrow of a button
#define SYSROW_ARROW_HEIGHT 5
#define TEXT_BORDER 3, 2
#define TEXT_FONT "Tahoma", 8, 0
#define SYSROW_TEXT_COLOR 0x98, 0x90, 0x6F
#define ORDER_TEXT_LEN 4

// the parts of a row, from left to right; the bar gets the rest
#define LEFT_BORDER 3
#define NAME_GAP 2
#define SYSROW_NAME_WIDTH 45
#define SYSROW_BAR_GAP 3
#define ORDER_GAP 1
#define ORDER_WIDTH 22
#define BTN_GAP_SECOND 4
#define BTN_GAP 2
#define SYSROW_BTN_WIDTH 8
// rows that they leave free
#define BRACKET_SPACE 6
#define SYSROW_LINE_TOP 3
#define ORDER_SPACE 3
#define BTNS_SPACE 2
#define ARROW_BASE_COLOR 0x98u, 0x90u, 0x6Fu
#define ARROW_FACE_DOWN_COLOR 0xD7u, 0xCBu, 0x9Cu
#define ARROW_EDGE_COLOR 0x7Au, 0x74u, 0x59u
#define ARROW_FACE_COLOR 0x66u, 0x60u, 0x4Au
#define ROW_GROUND_COLOR 0x0Au, 0x0Au, 0x0Au
#define ROW_FRAME_COLOR 0x38u, 0x35u, 0x29u
#define ROW_LINES_COLOR 0x43u, 0x4Du, 0x5Cu
#define ROW_UNUSED_LIGHT_COLOR 0x98u, 0x90u, 0x6Fu
#define ROW_FOCUS_COLOR 0x7Au, 0x74u, 0x59u
#define ROW_UNUSED_GREEN_COLOR 0x00u, 0x5Au, 0x5Au

CShipSysArrowBtn::CShipSysArrowBtn(const CStr& rcName, bool bUp) {
  Init();
  m_cText = rcName.Str();
  m_bUp = bUp;
}

// FUNCTION: AOA_2_8_0 0x42B920
// ?Init@CShipSysArrowBtn@@UAEXXZ
void CShipSysArrowBtn::Init() {
  m_cColors.Set(ARROWBTN_COLORS, NULL);
  m_cColors[ARROWBTN_BASE].SetRGB(ARROW_BASE_COLOR);
  m_cColors[ARROWBTN_FACE_DOWN].SetRGB(ARROW_FACE_DOWN_COLOR);
  m_cColors[ARROWBTN_EDGE].SetRGB(ARROW_EDGE_COLOR);
  m_cColors[ARROWBTN_FACE].SetRGB(ARROW_FACE_COLOR);
  SetBorder(1, 1, &SGfxColor(0u, 0u, 0u));
  m_bUp = true;
}

// FUNCTION: AOA_2_8_0 0x42B9C0
// ?DrawDown@CShipSysArrowBtn@@UAEXXZ
// A picture drawn pixel by pixel: the numbers are places in it.
void CShipSysArrowBtn::DrawDown() {
  if (m_bUp) {
    int iX =
        m_rcClient.GetWidth() / 2 + m_rcClient.left - SYSROW_ARROW_WIDTH / 2;
    int iY =
        m_rcClient.GetHeight() / 2 + m_rcClient.top - SYSROW_ARROW_HEIGHT / 2;
    m_pcSurface->DrawHLineRGBA(iX + 1, iY, 3,
                               m_cColors[ARROWBTN_EDGE].GetARGB());
    m_pcSurface->DrawVLineRGBA(iX, iY + 1, 3,
                               m_cColors[ARROWBTN_EDGE].GetARGB());
    m_pcSurface->DrawPixelRGBA(iX + 4, iY + 1,
                               m_cColors[ARROWBTN_EDGE].GetARGB());
    m_pcSurface->DrawPixelRGBA(iX + 5, iY + 2,
                               m_cColors[ARROWBTN_EDGE].GetARGB());
    m_pcSurface->DrawPixelRGBA(iX + 6, iY + 3,
                               m_cColors[ARROWBTN_EDGE].GetARGB());
    m_pcSurface->DrawHLineRGBA(iX + 1, iY + 1, 3,
                               m_cColors[ARROWBTN_FACE_DOWN].GetARGB());
    m_pcSurface->DrawHLineRGBA(iX + 1, iY + 2, 4,
                               m_cColors[ARROWBTN_FACE_DOWN].GetARGB());
    m_pcSurface->DrawHLineRGBA(iX + 1, iY + 3, 5,
                               m_cColors[ARROWBTN_FACE_DOWN].GetARGB());
    m_pcSurface->DrawHLineRGBA(iX + 1, iY + 4, 5,
                               m_cColors[ARROWBTN_BASE].GetARGB());
  } else {
    int iX =
        m_rcClient.GetWidth() / 2 + m_rcClient.left - SYSROW_ARROW_WIDTH / 2;
    int iY =
        m_rcClient.GetHeight() / 2 + m_rcClient.top - SYSROW_ARROW_HEIGHT / 2;
    m_pcSurface->DrawHLineRGBA(iX + 1, iY + 4, 3,
                               m_cColors[ARROWBTN_EDGE].GetARGB());
    m_pcSurface->DrawVLineRGBA(iX, iY + 1, 3,
                               m_cColors[ARROWBTN_EDGE].GetARGB());
    m_pcSurface->DrawPixelRGBA(iX + 4, iY + 3,
                               m_cColors[ARROWBTN_EDGE].GetARGB());
    m_pcSurface->DrawPixelRGBA(iX + 5, iY + 2,
                               m_cColors[ARROWBTN_EDGE].GetARGB());
    m_pcSurface->DrawPixelRGBA(iX + 6, iY + 1,
                               m_cColors[ARROWBTN_EDGE].GetARGB());
    m_pcSurface->DrawHLineRGBA(iX + 1, iY + 3, 3,
                               m_cColors[ARROWBTN_FACE_DOWN].GetARGB());
    m_pcSurface->DrawHLineRGBA(iX + 1, iY + 2, 4,
                               m_cColors[ARROWBTN_FACE_DOWN].GetARGB());
    m_pcSurface->DrawHLineRGBA(iX + 1, iY + 1, 5,
                               m_cColors[ARROWBTN_FACE_DOWN].GetARGB());
    m_pcSurface->DrawHLineRGBA(iX + 1, iY, 5,
                               m_cColors[ARROWBTN_BASE].GetARGB());
  }
}

// FUNCTION: AOA_2_8_0 0x42BEA0
// ?DrawUp@CShipSysArrowBtn@@UAEXXZ
// A picture drawn pixel by pixel: the numbers are places in it.
void CShipSysArrowBtn::DrawUp() {
  if (m_bUp) {
    int iX =
        m_rcClient.GetWidth() / 2 + m_rcClient.left - SYSROW_ARROW_WIDTH / 2;
    int iY =
        m_rcClient.GetHeight() / 2 + m_rcClient.top - SYSROW_ARROW_HEIGHT / 2;
    m_pcSurface->DrawHLineRGBA(iX + 1, iY, 3,
                               m_cColors[ARROWBTN_EDGE].GetARGB());
    m_pcSurface->DrawVLineRGBA(iX, iY + 1, 3,
                               m_cColors[ARROWBTN_EDGE].GetARGB());
    m_pcSurface->DrawPixelRGBA(iX + 4, iY + 1,
                               m_cColors[ARROWBTN_EDGE].GetARGB());
    m_pcSurface->DrawPixelRGBA(iX + 5, iY + 2,
                               m_cColors[ARROWBTN_EDGE].GetARGB());
    m_pcSurface->DrawPixelRGBA(iX + 6, iY + 3,
                               m_cColors[ARROWBTN_EDGE].GetARGB());
    m_pcSurface->DrawHLineRGBA(iX + 1, iY + 1, 3,
                               m_cColors[ARROWBTN_FACE].GetARGB());
    m_pcSurface->DrawHLineRGBA(iX + 1, iY + 2, 4,
                               m_cColors[ARROWBTN_FACE].GetARGB());
    m_pcSurface->DrawHLineRGBA(iX + 1, iY + 3, 5,
                               m_cColors[ARROWBTN_FACE].GetARGB());
    m_pcSurface->DrawHLineRGBA(iX + 1, iY + 4, 5,
                               m_cColors[ARROWBTN_BASE].GetARGB());
  } else {
    int iX =
        m_rcClient.GetWidth() / 2 + m_rcClient.left - SYSROW_ARROW_WIDTH / 2;
    int iY =
        m_rcClient.GetHeight() / 2 + m_rcClient.top - SYSROW_ARROW_HEIGHT / 2;
    m_pcSurface->DrawHLineRGBA(iX + 1, iY + 4, 3,
                               m_cColors[ARROWBTN_EDGE].GetARGB());
    m_pcSurface->DrawVLineRGBA(iX, iY + 1, 3,
                               m_cColors[ARROWBTN_EDGE].GetARGB());
    m_pcSurface->DrawPixelRGBA(iX + 4, iY + 3,
                               m_cColors[ARROWBTN_EDGE].GetARGB());
    m_pcSurface->DrawPixelRGBA(iX + 5, iY + 2,
                               m_cColors[ARROWBTN_EDGE].GetARGB());
    m_pcSurface->DrawPixelRGBA(iX + 6, iY + 1,
                               m_cColors[ARROWBTN_EDGE].GetARGB());
    m_pcSurface->DrawHLineRGBA(iX + 1, iY + 3, 3,
                               m_cColors[ARROWBTN_FACE].GetARGB());
    m_pcSurface->DrawHLineRGBA(iX + 1, iY + 2, 4,
                               m_cColors[ARROWBTN_FACE].GetARGB());
    m_pcSurface->DrawHLineRGBA(iX + 1, iY + 1, 5,
                               m_cColors[ARROWBTN_FACE].GetARGB());
    m_pcSurface->DrawHLineRGBA(iX + 1, iY, 5,
                               m_cColors[ARROWBTN_BASE].GetARGB());
  }
}

CShipSysText::CShipSysText(const CStr& rcName) {
  Init();
  m_cText = rcName.Str();
}

// FUNCTION: AOA_2_8_0 0x42C410
// ?Init@CShipSysText@@UAEXXZ
void CShipSysText::Init() {
  m_cColors.Set(SYSTEXT_COLORS, NULL);
  m_cColors[SYSTEXT_GROUND].SetRGB(ROW_GROUND_COLOR);
  m_cColors[SYSTEXT_FRAME].SetRGB(ROW_FRAME_COLOR);
  SetBorder(TEXT_BORDER, NULL);
  SetFont(TEXT_FONT);
  m_iCharExtra = 1;
  m_bShowTail = false;
  SetPadding(1, 1);
  SetTextColor(SGfxColor(SYSROW_TEXT_COLOR));
}

// FUNCTION: AOA_2_8_0 0x42C520
// ?DrawBackground@CShipSysText@@UAE_NXZ
bool CShipSysText::DrawBackground() {
  if (m_sBorder.m_bOn) {
    // a border with its corners cut off
    int iX = m_rcFrame.left;
    int iY = m_rcFrame.top;
    int iHeight = m_rcFrame.GetHeight();
    m_pcSurface->DrawVLineRGBA(iX, iY + 1, iHeight - 2,
                               m_cColors[SYSTEXT_FRAME].GetARGB());
    m_pcSurface->DrawVLineRGBA(iX + 1, iY, iHeight,
                               m_cColors[SYSTEXT_FRAME].GetARGB());
    m_pcSurface->DrawPixelRGBA(iX + 2, iY + 1,
                               m_cColors[SYSTEXT_FRAME].GetARGB());
    m_pcSurface->DrawPixelRGBA(iX + 2, m_rcFrame.bottom - 1,
                               m_cColors[SYSTEXT_FRAME].GetARGB());
    int iRight = m_rcFrame.right;
    m_pcSurface->DrawVLineRGBA(iRight, iY + 1, iHeight - 2,
                               m_cColors[SYSTEXT_FRAME].GetARGB());
    m_pcSurface->DrawVLineRGBA(iRight - 1, iY, iHeight,
                               m_cColors[SYSTEXT_FRAME].GetARGB());
    m_pcSurface->DrawPixelRGBA(iRight - 2, iY + 1,
                               m_cColors[SYSTEXT_FRAME].GetARGB());
    m_pcSurface->DrawPixelRGBA(iRight - 2, m_rcFrame.bottom - 1,
                               m_cColors[SYSTEXT_FRAME].GetARGB());
    iX = m_rcFrame.left;
    int iWidth = m_rcFrame.GetWidth();
    m_pcSurface->DrawHLineRGBA(iX + 2, iY, iWidth - 4,
                               m_cColors[SYSTEXT_FRAME].GetARGB());
    m_pcSurface->DrawHLineRGBA(iX + 2, m_rcFrame.bottom, iWidth - 4,
                               m_cColors[SYSTEXT_FRAME].GetARGB());
  }
  return true;
}

// FUNCTION: AOA_2_8_0 0x42C830
// ?DrawContent@CShipSysText@@UAE_NXZ
bool CShipSysText::DrawContent() {
  if (!m_bDirty) return true;
  m_pcSurface->FillRGBA(&m_rcClient, m_cColors[SYSTEXT_GROUND].GetARGB());
  return CGfxTxtWin::DrawContent();
}

// GUESS: not in the exe, the linker dropped it. Known from: the deleting
// destructor (0x42C880) stands in front of the constructor below, and the
// vtable of CGfxWinBase in front of CShipSysView's, both the other way round
// without a constructor here. Setup is apart from them, too. Made up: that it
// has no argument.
CShipSysBarFrame::CShipSysBarFrame() : m_cUnused(true) { Setup(); }

// FUNCTION: AOA_2_8_0 0x42C8A0
// ??0CShipSysBarFrame@@QAE@PAVCShipSystem@@@Z
CShipSysBarFrame::CShipSysBarFrame(CShipSystem* pcSystem) : m_cUnused(true) {
  Setup();
  CShipSysView::SetLinker(pcSystem, 0u);
}

// FUNCTION: AOA_2_8_0 0x42CA60
// ?Setup@CShipSysBarFrame@@QAEXXZ
void CShipSysBarFrame::Setup() {
  memset(&m_sState, 0, sizeof(m_sState));
  m_pcPowerBar = NULL;
  m_cColors.Set(SYSROW_COLORS, NULL);
  m_cColors[SYSROW_GROUND].SetRGB(ROW_GROUND_COLOR);
  m_cColors[SYSROW_FRAME].SetRGB(ROW_FRAME_COLOR);
  m_cColors[SYSROW_LINES].SetRGB(ROW_LINES_COLOR);
  m_cColors[SYSROW_UNUSED_LIGHT].SetRGB(ROW_UNUSED_LIGHT_COLOR);
  m_cColors[SYSROW_FOCUS].SetRGB(ROW_FOCUS_COLOR);
  m_cColors[SYSROW_UNUSED_GREEN].SetRGB(ROW_UNUSED_GREEN_COLOR);
  m_cParts.Set(ceNumParts, NULL);
  m_cParts.Fill(0u);
  m_cWidths.Set(ceNumWidths, NULL);
  m_cWidths[ceWidthName] = SYSROW_NAME_WIDTH;
  m_cWidths[ceWidthOrder] = ORDER_WIDTH;
  m_cWidths[ceGapName] = NAME_GAP;
  m_cWidths[ceGapBar] = SYSROW_BAR_GAP;
  m_cWidths[ceGapOrder] = ORDER_GAP;
  m_cWidths[ceGapBtn1] = BTN_GAP;
  m_cWidths[ceGapBtn2] = BTN_GAP_SECOND;
  m_cWidths[ceWidthBtn] = SYSROW_BTN_WIDTH;
  m_iUnused = 60;
  SetBorder(LEFT_BORDER, 0, 0, 0, &SGfxColor(0u, 0u, 0u));
  m_bCanFocus = true;
  m_bDragX = false;
  m_bDragY = false;
  SetSizable(true, false);
  m_bRedrawOnFocus = true;
  ClearBackColor();
}

// FUNCTION: AOA_2_8_0 0x42B860
// ??1CShipSysArrowBtn@@UAE@XZ
// FUNCTION: AOA_2_8_0 0x42C3A0
// ??1CShipSysText@@UAE@XZ
// FUNCTION: AOA_2_8_0 0x42CC10
// ??1CShipSysBarFrame@@UAE@XZ
CShipSysBarFrame::~CShipSysBarFrame() {}

// Creates the parts of the row: name, bar, order and the two arrows that change
// the order.
// FUNCTION: AOA_2_8_0 0x42CD20
// ?InitParts@CShipSysBarFrame@@UAEXXZ
void CShipSysBarFrame::InitParts() {
  const int iNameSize = 32;
  const int iNamePadX = 3, iNamePadY = 1, iOrderPadX = 2, iOrderPadY = 0;
  CShipSysText* pcText = new CShipSysText("Name");
  SetPart(cePartName, pcText);
  CStr cName(iNameSize);
  GetLinkToBase()->AddTypeName(cName, true);
  pcText->Printf("%s", cName.Str());
  pcText->SetPadding(iNamePadX, iNamePadY);
  CShipSysBar* pcBar = new CShipSysBar("Stats", GetLinkToBase());
  pcBar->InitDividers();
  pcBar->SetPowerBar(m_pcPowerBar);
  SetPart(cePartBar, pcBar);
  pcText = new CShipSysText("Order");
  SetPart(cePartOrder, pcText);
  pcText->SetPadding(iOrderPadX, iOrderPadY);
  pcText->SetRow(0u, "-");
  CShipSysArrowBtn* pcBtn = new CShipSysArrowBtn("Order Up Btn", true);
  SetPart(cePartUp, pcBtn);
  pcBtn->SetMode(true, false);
  pcBtn->Hide();
  pcBtn = new CShipSysArrowBtn("Order Down Btn", false);
  SetPart(cePartDown, pcBtn);
  pcBtn->SetMode(true, false);
  pcBtn->Hide();
  for (int i = 0; i < ceNumParts; i++) {
    AddChild(m_cParts[i], true);
    GetPart(i)->ClearBackColor();
    GetPart(i)->SetDrag(false, false);
    GetPart(i)->Show();
  }
  Unfocus(true);
}

// FUNCTION: AOA_2_8_0 0x42D1F0
// ?OnUpdate@CShipSysBarFrame@@UAEXH@Z
void CShipSysBarFrame::OnUpdate(int iWhat) {
#line 399
  AOA_ASSERT(GetLinkToBase());
  switch (iWhat) {
    case SYSVIEW_ALL:
      OnUpdate(SYSVIEW_STATE);
      break;
    case SYSVIEW_STATE: {
      SShipSystemState sState;
      GetLinkToBase()->GetState(&sState);
      OnState(&sState);
    } break;
  }
}

// FUNCTION: AOA_2_8_0 0x42D270
// ?OnState@CShipSysBarFrame@@UAEXPAUSShipSystemState@@@Z
void CShipSysBarFrame::OnState(SShipSystemState* psState) {
  m_sState = *psState;
}

// FUNCTION: AOA_2_8_0 0x42D290
// ?OnChildPressed@CShipSysBarFrame@@UAEXPAVCGfxWinBase@@@Z
void CShipSysBarFrame::OnChildPressed(CGfxWinBase* pcChild) {
  CShipSysMgrWin* pcMgr = (CShipSysMgrWin*)m_pcParent;
  if (pcChild == m_cParts[cePartUp]) {
    if (((CGfxWinBtn*)pcChild)->m_bDown) pcMgr->MoveFrame(this, false);
  } else if (pcChild == m_cParts[cePartDown]) {
    if (((CGfxWinBtn*)pcChild)->m_bDown) pcMgr->MoveFrame(this, true);
  }
}

// FUNCTION: AOA_2_8_0 0x42D2E0
// ?SetRange@CShipSysBarFrame@@QAEXMM@Z
void CShipSysBarFrame::SetRange(float fMin, float fMax) {
  m_fMin = fMin;
  m_fMax = fMax;
  CShipSysBar* pcBar = GetBar();
  if (pcBar) {
    pcBar->m_fMin = fMin;
    pcBar->m_fMax = fMax;
  }
}

// FUNCTION: AOA_2_8_0 0x42D320
// ?Focus@CShipSysBarFrame@@UAEXXZ
void CShipSysBarFrame::Focus() {
  CGfxWinBase::Focus();
  m_cParts[cePartUp]->Show();
  m_cParts[cePartDown]->Show();
}

// FUNCTION: AOA_2_8_0 0x42D350
// ?Unfocus@CShipSysBarFrame@@UAEX_N@Z
void CShipSysBarFrame::Unfocus(bool bChildOnly) {
  CGfxWinBase::Unfocus(bChildOnly);
  m_cParts[cePartUp]->Hide();
  m_cParts[cePartDown]->Hide();
}

// FUNCTION: AOA_2_8_0 0x42D380
// ?DrawBackground@CShipSysBarFrame@@UAE_NXZ
bool CShipSysBarFrame::DrawBackground() {
  if (m_bFocused && m_bRedrawOnFocus && m_bCanFocus) {
    // brackets around the name and the bar
    int iX = m_rcFrame.left;
    int iY = m_rcFrame.top + 1;
    int iHeight = m_rcFrame.GetHeight() - BRACKET_SPACE;
    m_pcSurface->DrawHLineRGBA(iX + 1, iY, 2,
                               m_cColors[SYSROW_FOCUS].GetARGB());
    m_pcSurface->DrawHLineRGBA(iX, iY + 1, 2,
                               m_cColors[SYSROW_FOCUS].GetARGB());
    m_pcSurface->DrawVLineRGBA(iX, iY + 2, iHeight,
                               m_cColors[SYSROW_FOCUS].GetARGB());
    int iRight =
        m_rcFrame.right - m_cWidths[ceWidthBtn] - m_cWidths[ceGapBtn2] + 1;
    m_pcSurface->DrawHLineRGBA(iRight, iY, 2,
                               m_cColors[SYSROW_FOCUS].GetARGB());
    m_pcSurface->DrawHLineRGBA(iRight + 1, iY + 1, 2,
                               m_cColors[SYSROW_FOCUS].GetARGB());
    m_pcSurface->DrawVLineRGBA(iRight + 2, iY + 2, iHeight,
                               m_cColors[SYSROW_FOCUS].GetARGB());
    iY += iHeight + 2;
    m_pcSurface->DrawHLineRGBA(iX, iY, 2, m_cColors[SYSROW_FOCUS].GetARGB());
    m_pcSurface->DrawHLineRGBA(iX + 1, iY + 1, 2,
                               m_cColors[SYSROW_FOCUS].GetARGB());
    m_pcSurface->DrawHLineRGBA(iRight + 1, iY, 2,
                               m_cColors[SYSROW_FOCUS].GetARGB());
    m_pcSurface->DrawHLineRGBA(iRight, iY + 1, 2,
                               m_cColors[SYSROW_FOCUS].GetARGB());
  }
  return true;
}

// FUNCTION: AOA_2_8_0 0x42D680
// ?DrawContent@CShipSysBarFrame@@UAE_NXZ
bool CShipSysBarFrame::DrawContent() {
  if (m_bDirty) {
    // lines between the parts
    int iX = m_rcClient.left;
    int iY = m_rcClient.top + SYSROW_LINE_TOP;
    int iHeight = m_rcClient.GetHeight() - 2 * SYSROW_LINE_TOP;
    m_pcSurface->DrawVLineRGBA(iX, iY, iHeight,
                               m_cColors[SYSROW_LINES].GetARGB());
    iX += m_cWidths[ceGapName] + m_cWidths[ceWidthName];
    m_pcSurface->DrawVLineRGBA(iX + 1, iY, iHeight,
                               m_cColors[SYSROW_LINES].GetARGB());
    iX += m_cWidths[ceGapBar] + m_cParts[cePartBar]->m_rcWin.GetWidth() +
          m_cWidths[ceGapOrder] + m_cWidths[ceWidthOrder];
    m_pcSurface->DrawVLineRGBA(iX + 1, iY, iHeight,
                               m_cColors[SYSROW_LINES].GetARGB());
  }
  m_bDirty = false;
  return true;
}

// FUNCTION: AOA_2_8_0 0x42D7D0
// ?SetSize@CShipSysBarFrame@@UAE_NHH_N@Z
bool CShipSysBarFrame::SetSize(int iWidth, int iHeight, bool bForce) {
  // the bar gets what the others leave
  int iRest = iWidth - m_sBorder.left - m_sBorder.right;
  for (int i = 0; i < ceNumWidths; i++) iRest -= m_cWidths[i];
  if (!CGfxWinBase::SetSize(iWidth, iHeight, bForce)) return false;
  int iY = m_sBorder.top;
  int iX = m_cWidths[ceGapName];
  m_cParts[cePartName]->SetWinPos(iX, iY, true);
  m_cParts[cePartName]->SetSize(m_cWidths[ceWidthName], m_rcClient.GetHeight(),
                                true);
  iX += m_cWidths[ceWidthName] + m_cWidths[ceGapBar];
  m_cParts[cePartBar]->SetWinPos(iX, iY, true);
  m_cParts[cePartBar]->SetSize(iRest, m_rcClient.GetHeight(), true);
  iX += iRest + m_cWidths[ceGapOrder];
  m_cParts[cePartOrder]->SetWinPos(iX, iY + 1, true);
  m_cParts[cePartOrder]->SetSize(m_cWidths[ceWidthOrder],
                                 m_rcClient.GetHeight() - ORDER_SPACE, true);
  iX += m_cWidths[ceWidthOrder] + m_cWidths[ceGapBtn2] + m_cWidths[ceGapBtn1];
  int iBtnHeight = (m_rcClient.GetHeight() - BTNS_SPACE) / 2;
  m_cParts[cePartUp]->SetWinPos(iX, iY + 1, true);
  m_cParts[cePartUp]->SetSize(m_cWidths[ceWidthBtn], iBtnHeight, true);
  m_cParts[cePartDown]->SetWinPos(
      iX, m_rcWin.bottom - m_rcWin.top - m_sBorder.bottom - iBtnHeight, true);
  m_cParts[cePartDown]->SetSize(m_cWidths[ceWidthBtn], iBtnHeight, true);
  SShipSystemState sState;
  if (GetLinkToBase()) GetLinkToBase()->GetState(&sState);
  OnState(&sState);
  return true;
}

// FUNCTION: AOA_2_8_0 0x42D9E0
// ?SetOrder@CShipSysBarFrame@@QAEXH@Z
void CShipSysBarFrame::SetOrder(int iOrder) {
  CGfxTxtWin* pcText = (CGfxTxtWin*)m_cParts[cePartOrder];
  char szOrder[ORDER_TEXT_LEN] = {0, 0, 0, 0};
  sprintf(szOrder, "%2d", iOrder);
  pcText->SetRow(0u, szOrder);
}

// SYNTHETIC: AOA_2_8_0 0x42B840
// ??_GCShipSysArrowBtn@@UAEPAXI@Z
// SYNTHETIC: AOA_2_8_0 0x42C380
// ??_GCShipSysText@@UAEPAXI@Z
// SYNTHETIC: AOA_2_8_0 0x42C880
// ??_GCShipSysBarFrame@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x42EEB0
// ?DrawHover@CShipSysArrowBtn@@UAEXXZ

// emitted here from headers
// SYNTHETIC: AOA_2_8_0 0x42DA30
// ??_ECShipSysBarFrame@@WBCM@AEPAXI@Z
