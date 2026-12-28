#line 2 "D:\\dv\\aoa\\src\\AoAClientCode\\AoA_SquadListWin.cpp"
#if AOA_VERSION >= AOA_2_9_2
#line 2 "C:\\dv\\aoa\\src\\AoAClientCode\\AoA_SquadListWin.cpp"
#endif
// AoAClientCode\AoA_SquadListWin.cpp: the in-game list of squads and the
// window of one squad.
#if AOA_VERSION >= AOA_2_8_2
#include <new>  // 2.8.2 has a header of the C++ library here
#endif
// clang-format off: functions change places otherwise (docs/pch.md)
#include "Str.hpp"
#include "LogFile.hpp"
#include "AoA_SquadListWin.hpp"
// clang-format on
#include "AoAGfxChatWin.hpp"
#include "Dx7Api.hpp"
#include "GameWndMgr.hpp"
#include "WinTypes.hpp"

#define WINDOW_GRAY SGfxColor(10u, 10u, 10u)  // behind the tables
#define SQUAD_ICON_WIDTH 32
#define SQUAD_ONLINE_WIDTH 40
#define SQUAD_NAME_CHARS 12  // widths in characters
#define SQUAD_DISP_CHARS 2
#define SQUAD_SCORE_CHARS 10
#define DETAIL_BUTTONS 4u
#define SLIDER_STEP 5         // rows
#define POPUP_NAME_RED 0x98u  // a dull gold
#define POPUP_NAME_GREEN 0x8Cu
#define POPUP_NAME_BLUE 0x61u
#define POPUP_WIDTH 96
#define POPUP_HEIGHT 70
#define POPUP_LEAST_HEIGHT 40
#define POPUP_TOP_ROWS 6  // the rows and columns of its frame that are drawn on
#define POPUP_LEFT_COLUMNS 5
#define POPUP_RIGHT_COLUMNS 4
#define SQUADLIST_FONT "Verdana", 9, 0
#define SQUADLIST_SMALL_FONT "Small Fonts", 7, 0
#define COLUMNS_START_WIDTH 50
#define SQUAD_COLUMN_LEAST_WIDTH 65  // as narrow as the squads' names may get
#define SQUADLIST_LARGEST_SIZE 512, 512  // as large as the window can get
#define LIST_START_SIZE 100, 100
// Where the parts lie in the picture SquadList.tga, and in the window: place,
// then size.
#define GROUND_ORIGIN 13, 6
#define SQUADLIST_GROUND_SIZE 121, 87
#define SQUADLIST_TITLE_ORIGIN 40, 70
#define SQUADLIST_TITLE_SIZE 79, 12
#define TITLE_PLACE 22, 0
#define TABLE_ORIGIN 16, 12
#define SQUADLIST_TABLE_SIZE 115, 78
#define SQUADLIST_SCROLL_ORIGIN 134, 19
#define SQUADLIST_SCROLL_SIZE 5, 73
#define SQUADLIST_DETAILS_ORIGIN 38, 32
#define SQUADLIST_DETAILS_SIZE 75, 17
#define DETAILS_PLACE 24, 90
#define DETAILS_LEFT 19
#define SIDE_ORIGIN 0, 14
#define SIDE_SIZE 16, 73
#define LIST_BTN_SIZE 16, 16
#define COLUMN_BTNS_ORIGIN 0, 19
#define DETAIL_BTNS_LEFT 43
#define TOP_LEFT_SIZE 115, 12  // the four corners of the frame
#define TOP_RIGHT_HEIGHT 23
#define BOTTOM_LEFT_SIZE 115, 18
#define BOTTOM_HEIGHT 18
#define HEADER_LINE_INDENT 3  // two lines close the ground's top edge
#define HEADER_LINE_TOP 5
#define HEADER_LINE_BOTTOM 6
#define HEADER_LINE_CUT 2
// The same for the popup, whose picture lies at POPUP_ORIGIN in it.
#define POPUP_FONT "Verdana", 8, 5
#define POPUP_NAME_FONT "Verdana", 9, 6
#define POPUP_NAME_CHARS 12
#define SQUADLIST_TABLE_PADDING 2, 0
#define POPUP_ORIGIN 34, 18
#define TO_POPUP -34, -18
#define POPUP_GROUND_ORIGIN 37, 25
#define POPUP_GROUND_SIZE 91, 61
#define POPUP_NAME_ORIGIN 49, 20
#define POPUP_NAME_SIZE 57, 9
#define POPUP_TABLE_ORIGIN 39, 33
#define POPUP_TABLE_SIZE 87, 52
#define POPUP_CLOSE_ORIGIN 113, 23
#define POPUP_CLOSE_SIZE 14, 12
#define POPUP_TOP_HEIGHT 13
#define POPUP_TOP_LEFT_SIZE 80, 13
#define POPUP_BOTTOM_LEFT_ORIGIN 34, 81
#define POPUP_BOTTOM_LEFT_SIZE 80, 7
#define POPUP_BOTTOM_HEIGHT 7
#define POPUP_NAME_INDENT 5  // where the line under the name begins

// The table with its columns and the buttons that show or hide them. The
// three rows are the author's test squads.
// FUNCTION: AOA_2_8_0 0x417110
// ??0CSquadListWin@@QAE@XZ
CSquadListWin::CSquadListWin() {
  m_pcImgFrame = NULL;
  m_bReady = false;
  m_iColsWidth = COLUMNS_START_WIDTH;
  m_bAdjust = false;
  m_pcImageMgr = NULL;
  SetFont(SQUADLIST_FONT);
  AddChild(&m_cTable, false);
  ClearBackColor();
  m_sGroundColor.m_sColor.SetRGB(GROUND_RED, GROUND_GREEN, GROUND_BLUE);
  m_cTable.SetText("Squad Table");
  m_cTable.SetBackColor(WINDOW_GRAY);
  m_cTable.HideHeader();
  m_cTable.SetPadding(SQUADLIST_TABLE_PADDING);
  m_cTable.m_bWordWrap = false;
  m_cTable.SetNotify(this);
  m_cTable.Show();
  AddChild(&m_cTable.m_cSlider, false);
  m_cTable.m_cSlider.SetUpSize(SLIDER_STEP);
  m_cTable.m_cSlider.SetDownSize(SLIDER_STEP);
  m_cTable.m_cSlider.SetVisibleParts(true, true, true);
  m_cTable.m_cSlider.SetHasHover(true, true, true);

  m_cBtns.SetSize(ceNumBtns);
  unsigned int i;
  for (i = 0u; i < m_cBtns.GetCount(); i++) {
    AddChild(&m_cBtns[i], false);
    m_cBtns[i].AddListener(this, NULL);
    m_cBtns[i].SetMode(false, true);
    m_cBtns[i].Press();
  }
  m_cDetailBtns.SetSize(DETAIL_BUTTONS);
  for (i = 0u; i < m_cDetailBtns.GetCount(); i++) {
    AddChild(&m_cDetailBtns[i], false);
    m_cDetailBtns[i].AddListener(this, NULL);
    m_cDetailBtns[i].SetMode(false, true);
    m_cDetailBtns[i].SetMode(false, false);  // this one counts
  }

  SGfxTableCol* psColumn = m_cTable.AddColumn(CStr("Icon"), SQUAD_ICON_WIDTH);
  m_cBtns[ceBtnIcon].SetTag(psColumn->lColumn);
  psColumn->m_bOwnerDraw = true;
  psColumn = AddColumnOfChars(CStr("Squad"), SQUAD_NAME_CHARS);
  psColumn->m_bHover = true;
  psColumn = AddColumnOfChars(CStr("Disp"), SQUAD_DISP_CHARS);
  m_cBtns[ceBtnDisposition].SetTag(psColumn->lColumn);
  psColumn->m_iAlign = TABLE_ALIGN_CENTER;
  psColumn->m_iIndent = 1;
  psColumn = AddColumnOfChars(CStr("Score"), SQUAD_SCORE_CHARS);
  m_cBtns[ceBtnScore].SetTag(psColumn->lColumn);
  psColumn->m_iIndent = 1;
  psColumn->m_bOwnerDraw = true;
  psColumn = m_cTable.AddColumn(CStr("Online"), SQUAD_ONLINE_WIDTH);
  m_cBtns[ceBtnOnline].SetTag(psColumn->lColumn);
  psColumn->m_bOwnerDraw = true;

  m_cSmallFont.Create(SQUADLIST_SMALL_FONT);
  m_cSmallFont.SetItalic(true);
  m_cSmallFont.UseColor();
  m_cTable.AddRow(ceSquad, "YoYo", 0u);
  m_cTable.AddRow(ceSquad, "ModSquad of gods", 0u);
  m_cTable.AddRow(ceSquad, "Lurkers", 0u);
  Hide();
}

// SYNTHETIC: AOA_2_8_0 0x417750
// ??_GCSquadListWin@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x417770
// ??1CSquadDataView@@UAE@XZ
// SYNTHETIC: AOA_2_8_0 0x4177A0
// ??_GCSquadDataView@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x4177C0
// ??1CSquadListWin@@UAE@XZ
CSquadListWin::~CSquadListWin() {}

// FUNCTION: AOA_2_8_0 0x4178D0
// ?SetSurface@CSquadListWin@@UAEXK@Z
void CSquadListWin::SetSurface(unsigned long dwSurface) {
  CDxSurface* pcSurface = (CDxSurface*)dwSurface;
  CGfxWinBase::SetSurface(dwSurface);
  pcSurface->PackColor(&m_sGroundColor);
#if AOA_VERSION < AOA_2_9_2
  m_cSmallFont.SetSurface(pcSurface);
#endif
}

// Loads the window's picture and lays out the parts and buttons cut from
// it.
// FUNCTION: AOA_2_8_0 0x4179A0
// ?SetGfxEngine@CSquadListWin@@UAEXPAX@Z
void CSquadListWin::SetGfxEngine(void* pcGfxEngine) {
  CGfxWinBase::SetGfxEngine(pcGfxEngine);
  m_pcImageMgr = ((CDx7Api*)pcGfxEngine)->GetImageMgr();
  m_pcImgFrame = m_pcImageMgr->GetSurface(
      m_pcImageMgr->LoadPicture("SquadList.tga", false, true, false), NULL);
#line 164
  AOA_ASSERT(m_pcImgFrame);
  m_pcImgFrame->SetTransparencyColor(0u, 0u, -1);
  SetSize(m_pcImgFrame->m_dwSurfWidth, m_pcImgFrame->m_dwSurfHeight, true);

  m_rcGround.SetOrigin(GROUND_ORIGIN);
  m_rcGround.SetSize(SQUADLIST_GROUND_SIZE);
  m_rcTitle.SetOrigin(SQUADLIST_TITLE_ORIGIN);
  m_rcTitle.SetSize(SQUADLIST_TITLE_SIZE);
  SetPoint(m_ptTitle, TITLE_PLACE);
  m_rcTable.SetOrigin(TABLE_ORIGIN);
  m_rcTable.SetSize(SQUADLIST_TABLE_SIZE);
  m_rcScroll.SetOrigin(SQUADLIST_SCROLL_ORIGIN);
  m_rcScroll.SetSize(SQUADLIST_SCROLL_SIZE);
  m_rcDetails.SetOrigin(SQUADLIST_DETAILS_ORIGIN);
  m_rcDetails.SetSize(SQUADLIST_DETAILS_SIZE);
  m_rcSide.SetOrigin(SIDE_ORIGIN);
  m_rcSide.SetSize(SIDE_SIZE);
  SetPoint(m_ptDetails, DETAILS_PLACE);
  SetExtent(m_sBtnSize, LIST_BTN_SIZE);
  m_cTable.SetRect(&m_rcTable);

  m_rcTopLeft.SetOrigin(0, 0);
  m_rcTopLeft.SetSize(TOP_LEFT_SIZE);
  m_rcTopRight.SetOrigin(m_rcTopLeft.right + 1, 0);
  m_rcTopRight.SetSize(m_pcImgFrame->GetSurfWidth() - m_rcTopLeft.GetWidth(),
                       TOP_RIGHT_HEIGHT);
  m_rcBottomLeft.SetOrigin(0, m_pcImgFrame->GetSurfHeight() - BOTTOM_HEIGHT);
  m_rcBottomLeft.SetSize(BOTTOM_LEFT_SIZE);
  m_rcBottomRight.SetOrigin(m_rcBottomLeft.right + 1, m_rcBottomLeft.top);
  SRect& rrcCorner = m_rcBottomRight;
  rrcCorner.SetSize(m_pcImgFrame->GetSurfWidth() - m_rcBottomLeft.GetWidth(),
                    BOTTOM_HEIGHT);

  SRect rc;
  rc.SetOrigin(COLUMN_BTNS_ORIGIN);
  rc.SetSize(m_sBtnSize.cx, m_sBtnSize.cy);
  SRect rcDown;
  unsigned int i;
  for (i = 0u; i < m_cBtns.GetCount(); i++) {
    m_cBtns[i].SetRect(&rc);
    rcDown = rc;
    m_cBtns[i].SetUpImage((CGfxWinSurface*)m_pcImgFrame, &rc);
    rcDown.Offset(rc.GetWidth(), 0);
    m_cBtns[i].SetDownImage((CGfxWinSurface*)m_pcImgFrame, &rcDown);
    m_cBtns[i].Show();
    SetColumnVisible(m_cBtns[i].m_dwTag, m_cBtns[i].m_bDown);
    rc.Offset(0, rc.GetHeight());
  }
  rc.SetPos(m_ptDetails.x, m_ptDetails.y);
  rc.SetSize(m_sBtnSize.cx, m_sBtnSize.cy);
  SRect rcUp;
  rcUp.SetOrigin(DETAIL_BTNS_LEFT, m_rcDetails.top);
  rcUp.SetSize(m_sBtnSize.cx, m_sBtnSize.cy);
  for (i = 0u; i < m_cDetailBtns.GetCount(); i++) {
    m_cDetailBtns[i].SetRect(&rc);
    m_cDetailBtns[i].SetUpImage((CGfxWinSurface*)m_pcImgFrame, &rcUp);
    rcDown = rcUp;
    rcDown.Offset(0, m_rcDetails.GetHeight());
    m_cDetailBtns[i].SetDownImage((CGfxWinSurface*)m_pcImgFrame, &rcDown);
    m_cDetailBtns[i].Show();
    rc.Offset(rc.GetWidth(), 0);
    rcUp.Offset(rc.GetWidth(), 0);
  }
  m_bReady = true;
  AdjustWindowSize(true);
  SetSize(SQUADLIST_LARGEST_SIZE, true);
  CreateSurface();
  SetSize(LIST_START_SIZE, true);
}

// FUNCTION: AOA_2_8_0 0x417F70
// ?UpdateMinSize@CSquadListWin@@QAEXXZ
void CSquadListWin::UpdateMinSize() {
  if (!m_pcImgFrame ||
      !m_pcImgFrame->m_cSurfaceList[m_pcImgFrame->m_uActiveSurfaceIndex]
           .piDxSurface)
    return;
  m_iColsWidth = 0;
  for (unsigned int i = 0u; i < m_cTable.m_cCols.GetCount(); i++) {
    SGfxTableCol* psColumn = m_cTable.GetColumn(i);
    if (!psColumn->m_bHidden && i != ceSquad)
      m_iColsWidth += psColumn->m_iWidth;
  }
  int iWidth = m_rcWin.GetRange() - m_cTable.m_rcClient.GetRange() +
               m_iColsWidth + SQUAD_COLUMN_LEAST_WIDTH;
  if (iWidth < (int)m_pcImgFrame->m_dwSurfWidth)
    iWidth = m_pcImgFrame->m_dwSurfWidth;
  SetMinSize(iWidth, m_pcImgFrame->m_dwSurfHeight);
}

// FUNCTION: AOA_2_8_0 0x418030
// ?AdjustWindowSize@CSquadListWin@@QAEX_N@Z
void CSquadListWin::AdjustWindowSize(bool bAutoVertical) {
  if (!m_bReady) return;
  UpdateMinSize();
  SGfxTableCol* psColumn = m_cTable.GetColumn(ceSquad);
  int iHeight = m_cTable.m_iRowsHeight;
  iHeight -= m_rcTable.GetHeight();
  iHeight += m_rcWin.GetHeight() + SQUADLIST_BOTTOM_SPACE;
  if (!bAutoVertical) {
    if (iHeight > m_rcWin.GetHeight()) iHeight = m_rcWin.GetHeight();
  }
  SetSize(m_sMinSize.cx + psColumn->m_iWidth - SQUAD_COLUMN_LEAST_WIDTH,
          iHeight, true);
}

// FUNCTION: AOA_2_8_0 0x4180C0
// ?SetSize@CSquadListWin@@UAE_NHH_N@Z
bool CSquadListWin::SetSize(int iWidth, int iHeight, bool bForce) {
  int iOldWidth = m_rcWin.GetWidth();
  int iOldHeight = m_rcWin.GetHeight();
  bool bSized = CGfxWinBase::SetSize(iWidth, iHeight, bForce);
  if (!bSized) return bSized;
  int iWider = m_rcWin.GetWidth() - iOldWidth;
  int iTaller = m_rcWin.GetHeight() - iOldHeight;
  if (m_bReady && (iWider != 0 || iTaller != 0)) {
    m_ptDetails.Offset(0, iTaller);
    m_rcGround.right += iWider;
    m_rcGround.bottom += iTaller;
    m_rcTable.right += iWider;
    m_rcTable.bottom += iTaller;
    m_rcScroll.Offset(iWider, 0);
    m_rcScroll.bottom += iTaller;
    m_cTable.SetSize(m_rcTable.GetWidth(), m_rcTable.GetHeight(), true);
    m_cTable.m_cSlider.SetRect(&m_rcScroll);
    m_cTable.SetColumnWidth(ceSquad,
                            m_cTable.m_rcClient.GetWidth() - m_iColsWidth);
    for (unsigned int i = 0u; i < m_cDetailBtns.GetCount(); i++)
      m_cDetailBtns[i].MoveBy(0, iTaller, true);
  }
  return true;
}

// The first three share the code of CDamageDisp's.
void CSquadListWin::ScrollUp() {
  m_cTable.ScrollUp();
  if (m_cTable.m_bScrolled) m_bScrolled = true;
}

void CSquadListWin::ScrollDown() {
  m_cTable.ScrollDown();
  if (!m_cTable.m_bScrolled) m_bScrolled = false;
}

void CSquadListWin::ScrollToTop() {
  m_cTable.ScrollToTop();
  if (m_cTable.m_bScrolled) m_bScrolled = true;
}

// FUNCTION: AOA_2_8_0 0x418250
// ?ScrollToEnd@CSquadListWin@@UAEXXZ
void CSquadListWin::ScrollToEnd() {
  m_cTable.ScrollToEnd();
  if (!m_cTable.m_bScrolled) m_bScrolled = false;
}

// Draws the frame: its four corners from the picture, and the edges between
// them stretched to the window's size.
// FUNCTION: AOA_2_8_0 0x418280
// ?DrawBackground@CSquadListWin@@UAE_NXZ
bool CSquadListWin::DrawBackground() {
  if (m_bAdjust) {
    AdjustWindowSize(true);
    m_bAdjust = false;
  }
  CDxSurface* pcSurface = m_pcSurface;
  pcSurface->FillArea(0);
  if (m_bFocused) {
    m_cTable.SetBackColor(m_sGroundColor.m_sColor);
    pcSurface->FillRGBA(&m_rcGround, m_sGroundColor.m_sColor.GetARGB());
    pcSurface->DrawHLine(m_rcGround.left + HEADER_LINE_INDENT, HEADER_LINE_TOP,
                         m_rcGround.GetRange() - HEADER_LINE_CUT,
                         m_sGroundColor.m_dwPacked);
    pcSurface->DrawHLine(
        m_rcGround.left + HEADER_LINE_INDENT, HEADER_LINE_BOTTOM,
        m_rcGround.GetRange() - HEADER_LINE_CUT, m_sGroundColor.m_dwPacked);
  } else
    m_cTable.ClearBackColor();

  int iBottom = -m_rcBottomLeft.GetHeight() + m_rcWin.GetHeight();
  DrawPart(m_pcImgFrame, pcSurface, 0, 0, m_rcTopLeft);
  DrawPart(m_pcImgFrame, pcSurface, 0, iBottom, m_rcBottomLeft);
  int iRight = m_rcWin.GetWidth() - m_rcTopRight.GetWidth();
  DrawPart(m_pcImgFrame, pcSurface, iRight, 0, m_rcTopRight);
  DrawPart(m_pcImgFrame, pcSurface, iRight, iBottom, m_rcBottomRight);
  if (m_bFocused) m_pcImgFrame->Blit(pcSurface, &m_ptTitle, &m_rcTitle);

  // the edges between the corners go on with the last pixels of the corners
  int i;
  int iPos, iLen;
  iLen = iRight - m_rcTopLeft.right - 1;
  iPos = m_rcTopLeft.right + 1;
  for (i = FRAME_TOP_FIRST; i < FRAME_TOP_END; i++)
    pcSurface->DrawHLine(iPos, i, iLen, pcSurface->GetPixel(iPos - 1, i));
  {
    int iEnd = m_rcBottomLeft.GetHeight() + iBottom;
    for (i = iBottom; i < iEnd; i++) {
      DWORD dwColor = pcSurface->GetPixel(iPos - 1, i);
      if (dwColor) pcSurface->DrawHLine(iPos, i, iLen, dwColor);
    }
  }
  iLen = iBottom - m_rcTopLeft.bottom - 1;
  iPos = m_rcTopLeft.bottom + 1;
  for (i = FRAME_LEFT_FIRST; i < FRAME_LEFT_END; i++) {
    DWORD dwColor = pcSurface->GetPixel(i, iPos - 1);
    if (dwColor) pcSurface->DrawVLine(i, iPos, iLen, dwColor);
  }
  {
    iPos = m_rcTopRight.bottom + 1;
    int iEnd = m_rcFrame.right;
    iLen = iBottom - iPos;
    for (i = iEnd - FRAME_RIGHT_WIDTH; i <= iEnd; i++)
      pcSurface->DrawVLine(i, iPos, iLen, pcSurface->GetPixel(i, iPos - 1));
  }

  DrawPart(m_pcImgFrame, pcSurface, m_rcSide.left, m_rcSide.top, m_rcSide);
  DrawPart(m_pcImgFrame, pcSurface, DETAILS_LEFT, m_ptDetails.y, m_rcDetails);
  return true;
}

// FUNCTION: AOA_2_8_0 0x418600
// ?OnSquadAdded@CSquadListWin@@UAEXPAVCSquadInfo@@@Z
void CSquadListWin::OnSquadAdded(class CSquadInfo* psSquad) {
  m_cTable.AddRow(ceSquad, psSquad->GetName(), 0u);
}

// FUNCTION: AOA_2_8_0 0x418620
// ?OnPress@CSquadListWin@@UAEXK@Z
void CSquadListWin::OnPress(unsigned long dwTag) {
  if (dwTag <= ceNumColumns) ShowColumn(dwTag);
}

// FUNCTION: AOA_2_8_0 0x4186C0
// ?OnRelease@CSquadListWin@@UAEXK@Z
void CSquadListWin::OnRelease(unsigned long dwTag) {
  if (dwTag <= ceNumColumns) HideColumn(dwTag);
}

// A double click on a squad opens its own window, or brings it to the
// front.
// FUNCTION: AOA_2_8_0 0x418760
// ?OnClick@CSquadListWin@@UAEXKHHPAVCGameWndMgr@@@Z
void CSquadListWin::OnClick(unsigned long dwTag, int iColumn, int iRow,
                            CGameWndMgr* pcMouse) {
  if (pcMouse->IsHeld(MOUSE_HELD_DOUBLE) && pcMouse->m_sLeft.m_bPressed) {
    SGfxTableCell* psCell = m_cTable.GetItemCell(ceSquad, iRow);
    CStr& rcName = psCell->GetText();
    if (psCell) {
      CSquadPopupWin* pcWin = (CSquadPopupWin*)m_pcWinMgr->Find(rcName.Str());
      if (!pcWin) {
        pcWin = new CSquadPopupWin(m_pcImgFrame);
        pcWin->SetText(psCell->GetText().Str());
        m_pcWinMgr->Add(pcWin, true);
        pcWin->SetWinPos(pcMouse->GetX(), pcMouse->GetY(), true);
      } else {
        if (pcWin->IsVisible())
          pcMouse->SetCenter(pcWin->m_rcHit.left, pcWin->m_rcHit.top);
        pcWin->Focus();
      }
    }
  }
}

// FUNCTION: AOA_2_8_0 0x418890
// ?OnDrawCell@CSquadListWin@@UAEXKHHPAUSRect@@PAVCGfxWinSurface@@@Z
void CSquadListWin::OnDrawCell(unsigned long dwTag, int iColumn, int iRow,
                               SRect* prcCell, CGfxWinSurface* pcSurface) {}

void CSquadListWin::OnData(CSquadInfo* pcSquad, int iWhich) {}

void CSquadListWin::OnRemoved(CSquadInfo* pcSquad) {}

void CSquadListWin::OnChanged(CSquadInfo* pcSquad) {}

void CSquadListWin::OnUnusedEvent(CSquadInfo* pcSquad, int iUnused) {}

// FUNCTION: AOA_2_8_0 0x4188A0
// ??0CSquadPopupWin@@QAE@PAVCDxSurface@@@Z
CSquadPopupWin::CSquadPopupWin(CDxSurface* pcImageSurface) {
#line 635
  AOA_ASSERT(pcImageSurface);
  m_iColsWidth = 0;
  m_iNameRoom = 0;
  m_pcImgFrame = pcImageSurface;
  m_bReady = false;
  m_bAdjust = false;
  m_cCloseBtn.SetText("Close Btn");
  m_cCloseBtn.SetMode(false, false);
  AddChild(&m_cCloseBtn, false);
  m_cCloseBtn.AddListener(this, NULL);
  SetFont(POPUP_FONT);
  AddChild(&m_cTable, false);
  ClearBackColor();
  m_sGroundColor.m_sColor.SetRGB(GROUND_RED, GROUND_GREEN, GROUND_BLUE);
  m_cTable.SetText("SquadPopupWin Table");
  m_cTable.SetBackColor(WINDOW_GRAY);
  m_cTable.HideHeader();
  m_cTable.SetPadding(SQUADLIST_TABLE_PADDING);
  m_cTable.m_bWordWrap = false;
  m_cTable.SetNotify(this);
  m_cTable.Show();
  SGfxTableCol* psColumn =
      m_cTable.AddColumn(CStr("Squad"), GetFont()->m_iWidth * POPUP_NAME_CHARS);
  psColumn->m_bHover = true;
  m_cNameFont.Create(POPUP_NAME_FONT);
  m_cNameFont.SetColor(
      SGfxColor(POPUP_NAME_RED, POPUP_NAME_GREEN, POPUP_NAME_BLUE));
  m_cNameFont.UseColor();
  Show();
}

// SYNTHETIC: AOA_2_8_0 0x418BF0
// ??_GCSquadPopupWin@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x418C10
// ??1CSquadPopupWin@@UAE@XZ
CSquadPopupWin::~CSquadPopupWin() {}

// FUNCTION: AOA_2_8_0 0x418D40
// ?SetText@CSquadPopupWin@@UAEXPBD@Z
void CSquadPopupWin::SetText(const char* pcText) {
  CGfxWinBase::SetText(pcText);
  CDxSurface* pcSurface = m_pcSurface;
  if (pcSurface && pcSurface->m_bAllocated) {
    HDC hDC = pcSurface->GetDC();
    SetBkMode(hDC, TRANSPARENT);
    CGdiText cText;
    cText.m_hDC = hDC;
    cText.SetFont(&m_cNameFont);
    SRect rc;
    rc.left = m_rcName.left;
    rc.top = m_rcName.top;
    rc.right = m_rcName.left;
    rc.bottom = m_rcName.bottom;
    DrawText(hDC, m_cText.Str(), m_cText.GetLength(), (RECT*)&rc,
             DT_CALCRECT | DT_SINGLELINE | DT_NOCLIP);
    m_rcName.right = rc.right;
    pcSurface->ReleaseDC(hDC);
    int iWidth = m_rcName.GetRange();
    if (iWidth + 1 - m_iNameRoom > 0) UpdateMinSize();
  }
}

// Lays out the parts of the window and its close button, all cut from the
// picture of the squad list.
// FUNCTION: AOA_2_8_0 0x419010
// ?SetGfxEngine@CSquadPopupWin@@UAEXPAX@Z
void CSquadPopupWin::SetGfxEngine(void* pcGfxEngine) {
  CGfxWinBase::SetGfxEngine(pcGfxEngine);
  SetSize(POPUP_WIDTH, POPUP_HEIGHT, true);
  m_rcGround.SetOrigin(POPUP_GROUND_ORIGIN);
  m_rcGround.SetSize(POPUP_GROUND_SIZE);
  m_rcGround.Offset(TO_POPUP);
  m_rcName.SetOrigin(POPUP_NAME_ORIGIN);
  m_rcName.SetSize(POPUP_NAME_SIZE);
  m_rcName.Offset(TO_POPUP);
  m_iNameRoom = m_rcName.GetWidth();
  m_rcTable.SetOrigin(POPUP_TABLE_ORIGIN);
  m_rcTable.SetSize(POPUP_TABLE_SIZE);
  m_rcTable.Offset(TO_POPUP);
  m_rcClose.SetOrigin(POPUP_CLOSE_ORIGIN);
  m_rcClose.SetSize(POPUP_CLOSE_SIZE);
  m_cTable.SetRect(&m_rcTable);

  m_rcTopLeft.SetOrigin(POPUP_ORIGIN);
  m_rcTopLeft.SetSize(POPUP_TOP_LEFT_SIZE);
  m_rcTopRight.SetOrigin(m_rcTopLeft.right + 1, m_rcTopLeft.top);
  m_rcTopRight.SetSize(POPUP_WIDTH - m_rcTopLeft.GetWidth(), POPUP_TOP_HEIGHT);
  m_rcBottomLeft.SetOrigin(POPUP_BOTTOM_LEFT_ORIGIN);
  m_rcBottomLeft.SetSize(POPUP_BOTTOM_LEFT_SIZE);
  m_rcBottomRight.SetOrigin(m_rcBottomLeft.right + 1, m_rcBottomLeft.top);
  m_rcBottomRight.SetSize(POPUP_WIDTH - m_rcBottomLeft.GetWidth(),
                          POPUP_BOTTOM_HEIGHT);

  SRect rc = m_rcClose;
  rc.Offset(TO_POPUP);
  m_cCloseBtn.SetRect(&rc);
  m_cCloseBtn.SetUpImage((CGfxWinSurface*)m_pcImgFrame, &m_rcClose);
  rc = m_rcClose;
  rc.Offset(0, m_rcClose.GetHeight());
  m_cCloseBtn.SetHasHover(true);
  m_cCloseBtn.SetHoverImage((CGfxWinSurface*)m_pcImgFrame, &rc);
  rc.Offset(0, m_rcClose.GetHeight());
  m_cCloseBtn.SetDownImage((CGfxWinSurface*)m_pcImgFrame, &rc);
  m_cCloseBtn.Show();
  m_bReady = true;
  AdjustWindowSize();
  CreateSurface();
}

// FUNCTION: AOA_2_8_0 0x4193F0
// ?SetSurface@CSquadPopupWin@@UAEXK@Z
void CSquadPopupWin::SetSurface(unsigned long dwSurface) {
  CDxSurface* pcSurface = (CDxSurface*)dwSurface;
  CGfxWinBase::SetSurface(dwSurface);
  pcSurface->PackColor(&m_sGroundColor);
#if AOA_VERSION < AOA_2_9_2
  m_cNameFont.SetSurface(pcSurface);
#endif
  SetText(m_cText.Str());
}

// A double click on the squad's name opens a private chat with the squad.
// FUNCTION: AOA_2_8_0 0x4194D0
// ?MouseHit@CSquadPopupWin@@UAEPAVCGfxWinBase@@PAVCGameWndMgr@@@Z
CGfxWinBase* CSquadPopupWin::MouseHit(CGameWndMgr* pcMouse) {
  CGfxWinBase* pcHit = CGfxWinBase::MouseHit(pcMouse);
  if (pcHit == this && pcMouse->IsHeld(MOUSE_HELD_DOUBLE) &&
      pcMouse->m_sLeft.m_bPressed) {
    CPoint pt(pcMouse->GetX(), pcMouse->GetY());
    pt.Offset(-m_rcWin.left, -m_rcWin.top);
    if (m_rcName.Contains(pt)) {
      CGfxChatWin* pcChatWin = (CGfxChatWin*)m_pcWinMgr->Find("Chat Window");
      if (pcChatWin) {
        CPrivateChatWin* pcGroupWin =
            pcChatWin->OpenPrivate(m_cText.Str(), false, NULL);
#line 789
        AOA_ASSERT(pcGroupWin);
        pcGroupWin->m_cTarget.AddSquad(m_cText);
        pcGroupWin->Focus();
        if (pcGroupWin->m_rcWin.left == 0 && pcGroupWin->m_rcWin.top == 0)
          pcGroupWin->SetWinPos(pcMouse->GetX(), pcMouse->GetY(), true);
      }
    }
  }
  return pcHit;
}

// FUNCTION: AOA_2_8_0 0x4195F0
// ?SetSize@CSquadPopupWin@@UAE_NHH_N@Z
bool CSquadPopupWin::SetSize(int iWidth, int iHeight, bool bForce) {
  int iOldWidth = m_rcWin.GetWidth();
  int iOldHeight = m_rcWin.GetHeight();
  bool bSized = CGfxWinBase::SetSize(iWidth, iHeight, bForce);
  if (!bSized) return bSized;
  int iWider = m_rcWin.GetWidth() - iOldWidth;
  int iTaller = m_rcWin.GetHeight() - iOldHeight;
  if (m_bReady && (iWider != 0 || iTaller != 0)) {
    m_rcGround.right += iWider;
    m_rcGround.bottom += iTaller;
    m_rcTable.right += iWider;
    m_rcTable.bottom += iTaller;
    m_cCloseBtn.MoveBy(iWider, 0, true);
    m_cTable.SetSize(m_rcTable.GetWidth(), m_rcTable.GetHeight(), true);
    m_cTable.SetColumnWidth(0, m_cTable.m_rcClient.GetWidth() - m_iColsWidth);
  }
  return true;
}

inline void SetX(POINT& rpt, int iX) { rpt.x = iX; }

// Draws the frame as CSquadListWin does, and the squad's name.
// FUNCTION: AOA_2_8_0 0x419720
// ?DrawBackground@CSquadPopupWin@@UAE_NXZ
bool CSquadPopupWin::DrawBackground() {
  if (m_bAdjust) {
    AdjustWindowSize();
    m_bAdjust = false;
  }
  CDxSurface* pcSurface = m_pcSurface;
  pcSurface->FillArea(0);
  if (m_bFocused) {
    m_cTable.SetBackColor(m_sGroundColor.m_sColor);
    pcSurface->FillRGBA(&m_rcGround, m_sGroundColor.m_sColor.GetARGB());
  } else
    m_cTable.ClearBackColor();

  int iBottom = -m_rcBottomLeft.GetHeight() + GetHeight();
  DrawPart(m_pcImgFrame, pcSurface, 0, 0, m_rcTopLeft);
  DrawPart(m_pcImgFrame, pcSurface, 0, iBottom, m_rcBottomLeft);
  int iRight = GetWidth() - m_rcTopRight.GetWidth();
  DrawPart(m_pcImgFrame, pcSurface, iRight, 0, m_rcTopRight);
  DrawPart(m_pcImgFrame, pcSurface, iRight, iBottom, m_rcBottomRight);

  // the edges between the corners go on with the last pixels of the corners
  int i;
  int iPos, iLen;
  iLen = GetWidth() - m_rcTopRight.GetWidth() - m_rcTopLeft.GetWidth();
  iPos = m_rcTopLeft.GetWidth();
  for (i = 0; i < POPUP_TOP_ROWS; i++)
    pcSurface->DrawHLine(iPos, i, iLen, pcSurface->GetPixel(iPos - 1, i));
  int iExtra = m_rcName.GetWidth() - m_iNameRoom;
  if (iExtra > 0) {
    // a long name moves the end of its frame
    SRect rc;
    POINT pt;
    rc.top = m_rcTopLeft.top;
    rc.bottom = m_rcTopLeft.bottom;
    rc.left = m_rcName.left + m_rcTopLeft.left + POPUP_NAME_INDENT;
    rc.right = rc.left + m_iNameRoom;
    SetX(pt, m_rcName.left + iExtra + POPUP_NAME_INDENT);
    pt.y = 0;
    m_pcImgFrame->Blit(pcSurface, &pt, &rc);
    iExtra = pt.x - rc.left;
    for (i = pt.y; i < pt.y + rc.GetHeight(); i++)
      pcSurface->DrawHLine(pt.x, i, iExtra,
                           pcSurface->GetPixel(rc.left - 1, i));
  }
  {
    int iEnd = m_rcBottomLeft.GetHeight() + iBottom;
    for (i = iBottom; i < iEnd; i++) {
      DWORD dwColor = pcSurface->GetPixel(iPos - 1, i);
      if (dwColor) pcSurface->DrawHLine(iPos, i, iLen, dwColor);
    }
  }
  iPos = m_rcTopLeft.GetHeight();
  iLen = iBottom - iPos;
  for (i = 0; i < POPUP_LEFT_COLUMNS; i++) {
    DWORD dwColor = pcSurface->GetPixel(i, iPos - 1);
    if (dwColor) pcSurface->DrawVLine(i, iPos, iLen, dwColor);
  }
  {
    iPos = m_rcTopRight.GetHeight();
    int iEnd = m_rcFrame.right;
    iLen = iBottom - iPos;
    for (i = iEnd - POPUP_RIGHT_COLUMNS; i <= iEnd; i++)
      pcSurface->DrawVLine(i, iPos, iLen, pcSurface->GetPixel(i, iPos - 1));
  }

  CGdiText cText;
  HDC hDC = pcSurface->GetDC();
  cText.m_hDC = hDC;
  cText.SetFont(&m_cNameFont);
  SetBkMode(hDC, TRANSPARENT);
  TextOut(hDC, m_rcName.left, m_rcName.top - 1, m_cText.Str(),
          m_cText.GetLength());
  pcSurface->ReleaseDC(hDC);
  return true;
}

// FUNCTION: AOA_2_8_0 0x419D20
// ?ScrollUp@CSquadPopupWin@@UAEXXZ
void CSquadPopupWin::ScrollUp() {
  m_cTable.ScrollUp();
  if (m_cTable.m_bScrolled) m_bScrolled = true;
}

// FUNCTION: AOA_2_8_0 0x419D50
// ?ScrollDown@CSquadPopupWin@@UAEXXZ
void CSquadPopupWin::ScrollDown() {
  m_cTable.ScrollDown();
  if (m_cTable.m_bScrolled) m_bScrolled = true;
}

// FUNCTION: AOA_2_8_0 0x419D80
// ?ScrollToTop@CSquadPopupWin@@UAEXXZ
void CSquadPopupWin::ScrollToTop() {
  m_cTable.ScrollToTop();
  if (m_cTable.m_bScrolled) m_bScrolled = true;
}

// FUNCTION: AOA_2_8_0 0x419DB0
// ?ScrollToEnd@CSquadPopupWin@@UAEXXZ
void CSquadPopupWin::ScrollToEnd() {
  m_cTable.ScrollToEnd();
  if (m_cTable.m_bScrolled) m_bScrolled = true;
}

void CSquadPopupWin::OnClick(unsigned long dwTag, int iColumn, int iRow,
                             CGameWndMgr* pcMouse) {}

void CSquadPopupWin::OnDrawCell(unsigned long dwTag, int iColumn, int iRow,
                                SRect* prcCell, CGfxWinSurface* pcSurface) {}

void CSquadPopupWin::OnData(CSquadInfo* pcSquad, int iWhich) {}

void CSquadPopupWin::OnRemoved(CSquadInfo* pcSquad) {}

void CSquadPopupWin::OnChanged(CSquadInfo* pcSquad) {}

void CSquadPopupWin::OnUnusedEvent(CSquadInfo* pcSquad, int iUnused) {}

// FUNCTION: AOA_2_8_0 0x419DE0
// ?OnRelease@CSquadPopupWin@@UAEXK@Z
void CSquadPopupWin::OnRelease(unsigned long dwTag) { Hide(); }

// FUNCTION: AOA_2_8_0 0x419E00
// ?UpdateMinSize@CSquadPopupWin@@QAEXXZ
void CSquadPopupWin::UpdateMinSize() {
  if (!m_pcImgFrame || !m_pcImgFrame->m_cSurfaceList
                            .m_pacList[m_pcImgFrame->m_uActiveSurfaceIndex]
                            .piDxSurface)
    return;
  int iWidth = POPUP_WIDTH;
  int iExtra = GetExtraWidth();
  if (iExtra > 0) iWidth += iExtra;
  SetMinSize(iWidth, POPUP_LEAST_HEIGHT);
}

// TEMPLATE: AOA_2_8_0 0x419E60
// ??0?$CLinkedView@VCSquadInfo@@@@QAE@XZ
// TEMPLATE: AOA_2_8_0 0x419E90
// ?SetLinker@?$CLinkedView@VCSquadInfo@@@@UAEXPAV?$CClassLinker@VCSquadInfo@@@@K@Z
// SYNTHETIC: AOA_2_8_0 0x419F80
// ??_G?$CLinkedView@VCSquadInfo@@@@UAEPAXI@Z
// VTABLE: AOA_2_8_0 0x5941F0
// class CLinkedView<CSquadInfo>
// TEMPLATE: AOA_2_8_0 0x419FC0
// ?Add@?$CPtrDataList@V?$CLinkedView@VCSquadInfo@@@@@@QAEPAV?$CPtrDNode@V?$CLinkedView@VCSquadInfo@@@@@@PAV?$CLinkedView@VCSquadInfo@@@@ABK_N@Z
// SYNTHETIC: AOA_2_8_0 0x41A1A0
// ??_G?$CPtrDNode@V?$CLinkedView@VCSquadInfo@@@@@@UAEPAXI@Z
// VTABLE: AOA_2_8_0 0x5942E4
// class CPtrDNode<CLinkedView<CSquadInfo>>
// SYNTHETIC: AOA_2_8_0 0x41A2D0
// ??_ECSquadListWin@@WBDM@AEPAXI@Z
// SYNTHETIC: AOA_2_8_0 0x41A2E0
// ??_ECSquadPopupWin@@WBDE@AEPAXI@Z
