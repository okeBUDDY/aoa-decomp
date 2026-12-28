#line 2 "D:\\dv\\aoa\\src\\AoAClientCode\\GroupCommWin.cpp"
#if AOA_VERSION >= AOA_2_9_2
#line 2 "C:\\dv\\aoa\\src\\AoAClientCode\\GroupCommWin.cpp"
#endif
// AoAClientCode\GroupCommWin.cpp: the in-game chat windows with one player or a
// group.

// the headers below need these first
#include "LogFile.hpp"
#include "Str.hpp"
#include "WinTypes.hpp"

#include "AoAAssert.hpp"
#include "AoAGfxChatWin.hpp"
#include "AoA_DispMgr.hpp"
#include "Dx7Api.hpp"
#include "GameWndMgr.hpp"
#include "GroupCommWin.hpp"
#include "KeyActions.hpp"
#include "KeyMgr.hpp"
#include "Point.hpp"
#include "WinMgr.hpp"

// GroupComm.tga, the picture of the window, cut into its corners
#define CHATWIN_PIC_LEFT_WIDTH 82
#define CHATWIN_PIC_TOP_HEIGHT 12
#define CHATWIN_PIC_BOTTOM_HEIGHT 18
// the rows and columns of the corners that the edges between them repeat
#define CHATWIN_EDGE_TOP_START 2
#define CHATWIN_EDGE_TOP_END 7
#define CHATWIN_EDGE_LEFT_WIDTH 3
#define CHATWIN_EDGE_RIGHT_WIDTH 3

// the places in it
#define CHATWIN_GROUND_ORIGIN 2, 7
#define CHATWIN_GROUND_SIZE 131, 60
#define CHATWIN_TABLE_ORIGIN 4, 12
#define CHATWIN_TABLE_SIZE 127, 54
#define CHATWIN_TITLE_ORIGIN 14, 2
#define CHATWIN_TITLE_SIZE 58, 8
#define CHATWIN_TITLE_STRETCH_LEFT 5   // the title's frame repeats this column
#define CHATWIN_BAR_PIC_ORIGIN 75, 12  // the scroll bar's frame in the picture
#define CHATWIN_BAR_ORIGIN 133, 15     // and in the window
#define CHATWIN_BAR_SIZE 8, 51
#define CHATWIN_BAR_SPACE 7  // the window is wider than the picture for it
#define CHATWIN_BAR_END_HEIGHT 5
#define CHATWIN_BAR_EDGE_WIDTH 9
#define CHATWIN_SLIDER_MARGIN_X 2
#define CHATWIN_SLIDER_MARGIN_Y 3
#define CHATWIN_SLIDER_BTN_HEIGHT 5
#define CHATWIN_EDIT_ORIGIN 8, 70
#define CHATWIN_EDIT_SIZE 118, 10
#define CHATWIN_BTNS_ORIGIN 86, 5
#define CHATWIN_BTN_SIZE 14, 11
#define CHATWIN_BTN_STEP 16
// two rows of the ground that are visible above it
#define CHATWIN_GROUND_TOP_ROW 5
#define CHATWIN_GROUND_TOP_INDENT 3
#define CHATWIN_GROUND_TOP_SHORTER 2

#define CHATWIN_START_WIDER 111      // than the picture
#define CHATWIN_CLOSED_HEIGHT 31     // without the list
#define CHATWIN_LIST_MIN_HEIGHT 20u  // and with it, over the picture's height
#define GROUP_FONT CStr("Verdana"), 9, 6
#define CHATWIN_TABLE_PADDING 2, 0
#define CHATWIN_EDIT_ROWS 3u
#define CHATWIN_NAME_COL_CHARS 11
#define CHATWIN_LETTER_COL_CHARS 2
#define CHATWIN_MESSAGE_COL_CHARS 30

#define CHATWIN_GROUND_COLOR 0x18, 0x1B, 0x26
#define CHATWIN_TABLE_BACK_COLOR 10, 10, 10
#define CHATWIN_EDIT_START_COLOR 0, 10, 10  // until the picture is loaded
#define CHATWIN_EDIT_BACK_COLOR 0x1A, 0x23, 0x38
#define CHATWIN_TITLE_COLOR 0x98, 0x8C, 0x61
#define CHATWIN_TITLE_FOCUS_COLOR 0xFF, 0, 0

inline void CPrivateChatWin::Place(CGameWndMgr* pcMouse) {
  if (m_rcWin.left == 0 && m_rcWin.top == 0)
    SetWinPos(pcMouse->GetX(), pcMouse->GetY(), true);
}

// Stands in this file: in the exe it comes behind the last copies of
// AoAGfxChatWin.cpp.
// FUNCTION: AOA_2_8_0 0x426420
// ?SetUnusedOption@CGfxChatWin@@UAEX_N@Z
void CGfxChatWin::SetUnusedOption(bool b) { m_bUnusedOption = b; }

// FUNCTION: AOA_2_8_0 0x426430
// ??0CPrivateChatWin@@QAE@XZ
CPrivateChatWin::CPrivateChatWin() {
  m_pcImgFrame = NULL;
  m_bReady = false;
  m_iColsWidth = 0;
  m_iTitleWidth = 0;
  m_iOpenedBy = CHATOPEN_OTHER;
  m_pcNotify = NULL;
  SetFont(GROUP_FONT);
  AddChild(&m_cTable, false);
  ClearBackColor();
  m_sGroundColor.m_sColor.SetRGB(CHATWIN_GROUND_COLOR);

  m_cTable.SetText("Squad Table");
  m_cTable.SetBackColor(SGfxColor(CHATWIN_TABLE_BACK_COLOR));
  m_cTable.HideHeader();
  m_cTable.SetPadding(CHATWIN_TABLE_PADDING);
  m_cTable.m_bWordWrap = true;
  m_cTable.SetNotify(this);
  m_cTable.SetCanFocus(false);
  m_cTable.SetFollowLast(true);
  m_cTable.Hide();
  AddChild(&m_cTable.m_cSlider, false);
  m_cTable.m_cSlider.SetUpSize(CHATWIN_SLIDER_BTN_HEIGHT);
  m_cTable.m_cSlider.SetDownSize(CHATWIN_SLIDER_BTN_HEIGHT);
  m_cTable.m_cSlider.SetVisibleParts(true, true, true);
  m_cTable.m_cSlider.SetHasHover(true, true, true);
  m_cTable.m_cSlider.Hide();

  m_cEdit.SetText("GroupCommEditWin");
  AddChild(&m_cEdit, false);
  m_cEdit.SetFollowLast(true);
  m_cEdit.SetRedrawOnFocus(false);
  m_cEdit.SetDrag(false, false);
  m_cEdit.SetSizable(false, false);
  m_cEdit.Focus();
  m_cEdit.SetPadding(1, 0);
  m_cEdit.SetBackColor(SGfxColor(CHATWIN_EDIT_START_COLOR));
  m_cEdit.SetShowCursor(true);
  m_cEdit.SetUnusedFlag(false);
  m_cEdit.SetShowTail(true);
  m_cEdit.m_uMaxRows = CHATWIN_EDIT_ROWS;
  m_cEdit.SetEditable(true);
  m_cEdit.SetCursorStyle(TXTCURSOR_ARROW);
  m_cEdit.SetNotify(this);

  m_cBtns.SetSize(ceNumBtns);
  for (unsigned int i = 0u; i < m_cBtns.GetCount(); i++) {
    AddChild(&m_cBtns.m_pacList[i], false);
    m_cBtns.GetList()[i].AddListener(this, NULL);
    m_cBtns[i].SetMode(false, true);
    m_cBtns[i].SetHasHover(true);
  }
  m_cBtns[ceBtnClose].SetMode(false, false);

  SGfxTableCol* psColumn = AddCol(CStr("Name"), CHATWIN_NAME_COL_CHARS);
  psColumn->m_bHover = true;
  psColumn = AddCol(CStr("Disp"), CHATWIN_LETTER_COL_CHARS);
  psColumn->m_iAlign = TABLE_ALIGN_CENTER;
  psColumn->m_bHover = true;
  psColumn->m_bHidden = true;
  psColumn = AddCol(CStr("Type"), CHATWIN_LETTER_COL_CHARS);
  psColumn->m_iAlign = TABLE_ALIGN_CENTER;
  psColumn->m_bHover = true;
  psColumn = AddCol(CStr("Msg"), CHATWIN_MESSAGE_COL_CHARS);
  psColumn->m_iIndent = 1;

  m_cTitleFont.Create(GROUP_FONT);
  m_cTitleFont.SetItalic(true);
  m_cTitleFont.m_iSpacing = 1;
  m_cTitleFont.UseColor();
  m_bKeepFocus = false;
}

// SYNTHETIC: AOA_2_8_0 0x4269F0
// ??_GCPrivateChatWin@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x426A10
// ??1CPrivateChatWin@@UAE@XZ
CPrivateChatWin::~CPrivateChatWin() {}

// FUNCTION: AOA_2_8_0 0x426B40
// ?SetText@CPrivateChatWin@@UAEXPBD@Z
void CPrivateChatWin::SetText(const char* pcText) {
  m_cText.Set(pcText);
  CDxSurface* pcSurface = m_pcSurface;
  if (pcSurface && pcSurface->m_bAllocated) {
    // measure the title
    HDC hDC = pcSurface->GetDC();
    SetBkMode(hDC, TRANSPARENT);
    CGdiText cText;
    cText.m_hDC = hDC;
    cText.SetFont(&m_cTitleFont);
    SRect rc;
    rc.left = m_rcTitle.left;
    rc.top = m_rcTitle.top;
    rc.right = m_rcTitle.left;
    rc.bottom = m_rcTitle.bottom;
    DrawText(hDC, m_cText.Str(), m_cText.GetLength(), (RECT*)&rc,
             DT_SINGLELINE | DT_NOCLIP | DT_CALCRECT);
    m_rcTitle.right = rc.right;
    pcSurface->ReleaseDC(hDC);
    if (GetTitleExtra() > 0) UpdateMinSize();
  }
}

// FUNCTION: AOA_2_8_0 0x426DD0
// ?IsListShown@CPrivateChatWin@@QAE_NXZ
bool CPrivateChatWin::IsListShown() { return m_cBtns[ceBtnList].m_bDown; }

// FUNCTION: AOA_2_8_0 0x426DE0
// ?ShowList@CPrivateChatWin@@QAEX_N@Z
void CPrivateChatWin::ShowList(bool bShow) {
  if (m_cBtns[ceBtnList].m_bDown && bShow) return;
  if (bShow)
    m_cBtns[ceBtnList].Press();
  else
    m_cBtns[ceBtnList].Release();
}

// FUNCTION: AOA_2_8_0 0x426E20
// ?SetSending@CPrivateChatWin@@QAEX_N@Z
void CPrivateChatWin::SetSending(bool bSend) {
  if (m_cBtns[ceBtnSend].m_bDown && bSend) return;
  if (bSend)
    m_cBtns[ceBtnSend].Press();
  else
    m_cBtns[ceBtnSend].Release();
}

// FUNCTION: AOA_2_8_0 0x426E50
// ?SetNotify@CPrivateChatWin@@QAEXPAVIGroupCommNotify@@@Z
void CPrivateChatWin::SetNotify(IGroupCommNotify* pcNotify) {
  m_pcNotify = pcNotify;
}

// FUNCTION: AOA_2_8_0 0x426E60
// ?Clear@CPrivateChatWin@@QAEXXZ
void CPrivateChatWin::Clear() {
  SetText("");
  m_cTable.RemoveRows();
  m_cEdit.Clear();
  m_cTarget.Clear();
  m_iOpenedBy = CHATOPEN_OTHER;
}

// FUNCTION: AOA_2_8_0 0x426EB0
// ?SetKeyMgr@CPrivateChatWin@@UAE_NPAVCKeyMgr@@@Z
bool CPrivateChatWin::SetKeyMgr(CKeyMgr* pcKeyMgr) {
  bool bRet = false;
  if (pcKeyMgr->m_bKeyDown && pcKeyMgr->m_byLastChar == 'k' &&
      (pcKeyMgr->m_byModifiers & KEYMOD_CTRL)) {
    m_cBtns[ceBtnList].Toggle();
    bRet = true;
  }
  return bRet || CGfxWinBase::SetKeyMgr(pcKeyMgr);
}

// FUNCTION: AOA_2_8_0 0x426F10
// ?AddLine@CPrivateChatWin@@QAEXPAUSChatLine@@PBD@Z
void CPrivateChatWin::AddLine(SChatLine* psLine, const char* pcText) {
  SGfxTableCell* psCell =
      m_cTable.AddRow(ceName, psLine->m_cName.Str(), psLine->m_dwFrom);
  psCell->m_cText = psLine->m_cName;
  psCell->m_sColor = psLine->m_sColor;
  int iRow = psCell->lRow;
  DWORD dwFlags = 0u;
  if (psLine->m_dwFrom) dwFlags = ceRowName;
  if (!psLine->m_cDisp.IsEmpty()) {
    psCell = m_cTable.SetCell(ceType, iRow, psLine->m_cDisp.Str(),
                              psLine->m_dwDisposition);
    if (psLine->m_dwDisposition) {
      dwFlags |= ceRowType;
      psCell->m_sColor = g_cDispMgr.m_cInfos[psLine->m_dwDisposition]
                             .m_asColors[DISPCOLOR_PLAIN]
                             .m_sColor;
    } else
      psCell->m_sColor = psLine->m_sColor;
  }
  psCell = m_cTable.SetCell(ceMessage, iRow, pcText, 0u);
  psCell->m_sColor = psLine->m_sColor;
  if (dwFlags) m_cTable.SetRowData(iRow, dwFlags);
}

// FUNCTION: AOA_2_8_0 0x426FE0
// ?OnLine@CPrivateChatWin@@UAEXKPAVCStr@@@Z
void CPrivateChatWin::OnLine(unsigned long dwTag, CStr* pcText) {
  if (dwTag == m_cEdit.GetTag()) {
    SGfxTableCell* psCell = m_cTable.AddRow(ceMessage, pcText->Str(), 0u);
    m_cTable.SetCell(ceName, psCell->lRow, "-", 0u);
    if (m_pcNotify && m_cBtns[ceBtnSend].m_bDown)
      m_pcNotify->OnSend(&m_cTarget, pcText);
    if (!m_bKeepFocus) Unfocus(false);
  }
}

// FUNCTION: AOA_2_8_0 0x427070
// ?SetKeepFocus@CPrivateChatWin@@QAEX_N@Z
void CPrivateChatWin::SetKeepFocus(bool bKeep) {
  m_bKeepFocus = bKeep;
  if (m_bFocused && !bKeep) Unfocus(true);
}

// FUNCTION: AOA_2_8_0 0x427090
// ?Unfocus@CPrivateChatWin@@UAEX_N@Z
void CPrivateChatWin::Unfocus(bool bChildOnly) {
  CGfxWinBase::Unfocus(false);
  if (!m_cBtns[ceBtnList].m_bDown) Hide();
  if (m_pcNotify) m_pcNotify->OnFocus(this, false);
}

// FUNCTION: AOA_2_8_0 0x4270D0
// ?SetSurface@CPrivateChatWin@@UAEXK@Z
void CPrivateChatWin::SetSurface(unsigned long dwSurface) {
  CDxSurface* pcSurface = (CDxSurface*)dwSurface;
  CGfxWinBase::SetSurface(dwSurface);
  pcSurface->PackColor(&m_sGroundColor);
#if AOA_VERSION < AOA_2_9_2
  m_cTitleFont.SetSurface(pcSurface);
#endif
  SetText(m_cText.Str());
}

// Loads the picture of the frame and places the parts of the window and its
// buttons.
// FUNCTION: AOA_2_8_0 0x4271B0
// ?SetGfxEngine@CPrivateChatWin@@UAEXPAX@Z
void CPrivateChatWin::SetGfxEngine(void* pcGfxEngine) {
  CGfxWinBase::SetGfxEngine(pcGfxEngine);
  CDxImageMgr* pcImageMgr = ((CDx7Api*)pcGfxEngine)->GetImageMgr();
  m_pcImgFrame = pcImageMgr->GetSurface(
      pcImageMgr->LoadPicture("GroupComm.tga", false, true, false), NULL);
#line 331
  AOA_ASSERT(m_pcImgFrame);
  m_pcImgFrame->SetTransparencyColor(0u, 0u, -1);
  SetSize(m_pcImgFrame->m_dwSurfWidth + CHATWIN_BAR_SPACE,
          m_pcImgFrame->m_dwSurfHeight, true);

  m_rcGround.SetOrigin(CHATWIN_GROUND_ORIGIN);
  m_rcGround.SetSize(CHATWIN_GROUND_SIZE);
  m_rcTable.SetOrigin(CHATWIN_TABLE_ORIGIN);
  m_rcTable.SetSize(CHATWIN_TABLE_SIZE);
  m_rcTitle.SetOrigin(CHATWIN_TITLE_ORIGIN);
  m_rcTitle.SetSize(CHATWIN_TITLE_SIZE);
  m_iTitleWidth = m_rcTitle.GetWidth();
  m_rcBar.SetOrigin(CHATWIN_BAR_PIC_ORIGIN);
  m_rcBar.SetSize(CHATWIN_BAR_SIZE);
  m_rcBarPlace.SetOrigin(CHATWIN_BAR_ORIGIN);
  m_rcBarPlace.SetSize(CHATWIN_BAR_SIZE);
  m_rcSlider = m_rcBarPlace;
  m_rcSlider.Inflate(-CHATWIN_SLIDER_MARGIN_X, -CHATWIN_SLIDER_MARGIN_Y);
  m_rcSlider.Offset(-1, 0);
  m_cTable.SetRect(&m_rcTable);

  SRect rc;
  rc.SetOrigin(CHATWIN_EDIT_ORIGIN);
  rc.SetSize(CHATWIN_EDIT_SIZE);
  m_cEdit.SetRect(&rc);
  m_cEdit.Show();
  m_cEdit.SetBackColor(SGfxColor(CHATWIN_EDIT_BACK_COLOR));

  m_rcTopLeft.SetOrigin(0, 0);
  m_rcTopLeft.SetSize(CHATWIN_PIC_LEFT_WIDTH, CHATWIN_PIC_TOP_HEIGHT);
  m_rcTopRight.SetOrigin(m_rcTopLeft.right + 1, 0);
  m_rcTopRight.SetSize(m_pcImgFrame->GetSurfWidth() - m_rcTopLeft.GetWidth(),
                       CHATWIN_PIC_TOP_HEIGHT);
  m_rcBottomLeft.SetOrigin(
      0, m_pcImgFrame->GetSurfHeight() - CHATWIN_PIC_BOTTOM_HEIGHT);
  m_rcBottomLeft.SetSize(CHATWIN_PIC_LEFT_WIDTH, CHATWIN_PIC_BOTTOM_HEIGHT);
  m_rcBottomRight.SetOrigin(m_rcBottomLeft.right + 1, m_rcBottomLeft.top);
  m_rcBottomRight.SetSize(
      m_pcImgFrame->GetSurfWidth() - m_rcBottomLeft.GetWidth(),
      CHATWIN_PIC_BOTTOM_HEIGHT);

  SRect rcUp;
  rcUp.SetOrigin(CHATWIN_BTNS_ORIGIN);
  rcUp.SetSize(CHATWIN_BTN_SIZE);
  for (unsigned int i = 0u; i < m_cBtns.GetCount(); i++) {
    m_cBtns[i].SetRect(&rcUp);
    SRect rcImage = rcUp;
    m_cBtns[i].SetUpImage((CGfxWinSurface*)m_pcImgFrame, &rcUp);
    rcImage.Offset(0, rcUp.GetHeight());
    m_cBtns[i].SetHoverImage((CGfxWinSurface*)m_pcImgFrame, &rcImage);
    rcImage.Offset(0, rcUp.GetHeight());
    m_cBtns[i].SetDownImage((CGfxWinSurface*)m_pcImgFrame, &rcImage);
    m_cBtns[i].Show();
    rcUp.Offset(CHATWIN_BTN_STEP, 0);
  }
  if (m_cBtns[ceBtnList].m_bDown) m_cTable.Show();
  m_bReady = true;
  UpdateMinSize();
  CreateSurface();
  SetSize(m_rcWin.GetRange() + CHATWIN_START_WIDER, 0, true);
}

// FUNCTION: AOA_2_8_0 0x4276A0
// ?UpdateMinSize@CPrivateChatWin@@QAEXXZ
void CPrivateChatWin::UpdateMinSize() {
  if (!m_pcImgFrame) return;
  m_iColsWidth = 0;
  for (unsigned int i = 0u; i < m_cTable.m_cCols.GetCount(); i++) {
    SGfxTableCol* psColumn = m_cTable.GetColumn(i);
    if (!psColumn->m_bHidden && i != ceMessage)
      m_iColsWidth += psColumn->m_iWidth;
  }
  int iWidth =
      m_rcWin.GetRange() - m_cTable.m_rcClient.GetRange() + m_iColsWidth;
  if (iWidth < (int)m_pcImgFrame->m_dwSurfWidth)
    iWidth = m_pcImgFrame->m_dwSurfWidth;
  int iExtra = GetTitleExtra();
  if (iExtra > 0 && iWidth < (int)m_pcImgFrame->m_dwSurfWidth + iExtra)
    iWidth += iExtra;
  int iHeight = CHATWIN_CLOSED_HEIGHT;
  if (m_cBtns[ceBtnList].m_bDown && m_pcImgFrame)
    iHeight = m_pcImgFrame->m_dwSurfHeight + CHATWIN_LIST_MIN_HEIGHT;
  SetMinSize(iWidth, iHeight);
}

// FUNCTION: AOA_2_8_0 0x427780
// ?SetSize@CPrivateChatWin@@UAE_NHH_N@Z
bool CPrivateChatWin::SetSize(int iWidth, int iHeight, bool bForce) {
  int iOldWidth = m_rcWin.GetWidth();
  int iOldHeight = m_rcWin.GetHeight();
  if (!CGfxWinBase::SetSize(iWidth, iHeight, bForce)) return false;
  int iWider = m_rcWin.GetWidth() - iOldWidth;
  int iTaller = m_rcWin.GetHeight() - iOldHeight;
  if (m_bReady && (iWider || iTaller)) {
    m_rcGround.right += iWider;
    m_rcGround.bottom += iTaller;
    m_rcTable.right += iWider;
    m_rcTable.bottom += iTaller;
    m_rcBarPlace.Offset(iWider, 0);
    m_rcBarPlace.bottom += iTaller;
    m_rcSlider.Offset(iWider, 0);
    m_rcSlider.bottom += iTaller;
    m_cEdit.MoveBy(0, iTaller, true);
    m_cEdit.SetSize(m_cEdit.m_rcWin.GetWidth() + iWider,
                    m_cEdit.m_rcWin.GetHeight(), true);
    m_cTable.SetSize(m_rcTable.GetWidth(), m_rcTable.GetHeight(), true);
    m_cTable.m_cSlider.SetRect(&m_rcSlider);
    m_cTable.SetColumnWidth(ceMessage,
                            m_cTable.m_rcClient.GetWidth() - m_iColsWidth);
    for (unsigned int i = 0u; i < m_cBtns.GetCount(); i++)
      m_cBtns[i].MoveBy(iWider, 0, true);
  }
  return true;
}

// FUNCTION: AOA_2_8_0 0x427970
// ?ScrollUp@CPrivateChatWin@@UAEXXZ
void CPrivateChatWin::ScrollUp() {
  m_cTable.ScrollUp();
  if (m_cTable.m_bScrolled) m_bScrolled = true;
}

// FUNCTION: AOA_2_8_0 0x4279A0
// ?ScrollDown@CPrivateChatWin@@UAEXXZ
void CPrivateChatWin::ScrollDown() {
  m_cTable.ScrollDown();
  if (!m_cTable.m_bScrolled) m_bScrolled = false;
}

// FUNCTION: AOA_2_8_0 0x4279D0
// ?ScrollToTop@CPrivateChatWin@@UAEXXZ
void CPrivateChatWin::ScrollToTop() {
  m_cTable.ScrollToTop();
  if (m_cTable.m_bScrolled) m_bScrolled = true;
}

// FUNCTION: AOA_2_8_0 0x427A00
// ?ScrollToEnd@CPrivateChatWin@@UAEXXZ
void CPrivateChatWin::ScrollToEnd() {
  m_cTable.ScrollToEnd();
  if (!m_cTable.m_bScrolled) m_bScrolled = false;
}

// FUNCTION: AOA_2_8_0 0x427A30
// ?Focus@CPrivateChatWin@@UAEXXZ
void CPrivateChatWin::Focus() {
  CGfxWinBase::Focus();
  m_cEdit.Focus();
  if (m_pcNotify) m_pcNotify->OnFocus(this, true);
}

// Draws the frame in any size: the four corners from the picture, the edges in
// between from the corners' last pixels.
// FUNCTION: AOA_2_8_0 0x427A60
// ?DrawBackground@CPrivateChatWin@@UAE_NXZ
bool CPrivateChatWin::DrawBackground() {
  CDxSurface* pcSurface = m_pcSurface;
  pcSurface->FillArea(0);
  if (m_bFocused) {
    m_cTitleFont.SetColor(CHATWIN_TITLE_FOCUS_COLOR);
    m_cTable.SetBackColor(m_sGroundColor.m_sColor);
    pcSurface->FillRGBA(&m_rcGround, m_sGroundColor.m_sColor.GetARGB());
    pcSurface->DrawHLine(m_rcGround.left + CHATWIN_GROUND_TOP_INDENT,
                         CHATWIN_GROUND_TOP_ROW,
                         m_rcGround.GetRange() - CHATWIN_GROUND_TOP_SHORTER,
                         m_sGroundColor.m_dwPacked);
    pcSurface->DrawHLine(m_rcGround.left + CHATWIN_GROUND_TOP_INDENT,
                         CHATWIN_GROUND_TOP_ROW + 1,
                         m_rcGround.GetRange() - CHATWIN_GROUND_TOP_SHORTER,
                         m_sGroundColor.m_dwPacked);
  } else {
    m_cTable.ClearBackColor();
    m_cTitleFont.SetColor(CHATWIN_TITLE_COLOR);
  }

  int iBottom = -m_rcBottomLeft.GetHeight() + m_rcWin.GetHeight();
  DrawPart(m_pcImgFrame, pcSurface, 0, 0, m_rcTopLeft);
  DrawPart(m_pcImgFrame, pcSurface, 0, iBottom, m_rcBottomLeft);
  int iRight = m_rcWin.GetWidth() - m_rcTopRight.GetWidth() - CHATWIN_BAR_SPACE;
  DrawPart(m_pcImgFrame, pcSurface, iRight, 0, m_rcTopRight);
  DrawPart(m_pcImgFrame, pcSurface, iRight, iBottom, m_rcBottomRight);

  // the edges between the corners go on with the last pixels of the corners
  int i;
  int iLen = iRight - m_rcTopLeft.right - 1;
  int iPos = m_rcTopLeft.right + 1;
  for (i = CHATWIN_EDGE_TOP_START; i < CHATWIN_EDGE_TOP_END; i++)
    pcSurface->DrawHLine(iPos, i, iLen, pcSurface->GetPixel(iPos - 1, i));

  // a long title moves the end of its frame
  int iExtra = m_rcTitle.GetWidth() - m_iTitleWidth;
  if (iExtra > 0) {
    SRect rc;
    rc.top = m_rcTopLeft.top;
    rc.bottom = m_rcTopLeft.bottom;
    rc.left = m_rcTitle.left + CHATWIN_TITLE_STRETCH_LEFT;
    rc.right = rc.left + m_iTitleWidth;
    POINT pt;
    SetPoint(pt, rc.left + iExtra, rc.top);
    m_pcImgFrame->Blit(pcSurface, &pt, &rc);
    int iTitleLen = pt.x - rc.left;
    for (i = rc.top; i <= rc.bottom; i++)
      pcSurface->DrawHLine(rc.left, i, iTitleLen,
                           pcSurface->GetPixel(rc.left - 1, i));
  }

  DWORD dwColor;
  {
    int iEnd = m_rcBottomLeft.GetHeight() + iBottom;
    for (i = iBottom; i < iEnd; i++) {
      dwColor = pcSurface->GetPixel(iPos - 1, i);
      if (dwColor) pcSurface->DrawHLine(iPos, i, iLen, dwColor);
    }
  }
  iLen = iBottom - m_rcTopLeft.bottom - 1;
  iPos = m_rcTopLeft.bottom + 1;
  for (i = 0; i < CHATWIN_EDGE_LEFT_WIDTH; i++) {
    dwColor = pcSurface->GetPixel(i, iPos - 1);
    if (dwColor) pcSurface->DrawVLine(i, iPos, iLen, dwColor);
  }
  {
    iPos = m_rcTopRight.bottom + 1;
    iLen = iBottom - iPos;
    int iEnd = m_rcFrame.right - CHATWIN_BAR_SPACE;
    for (i = iEnd - CHATWIN_EDGE_RIGHT_WIDTH; i <= iEnd; i++)
      pcSurface->DrawVLine(i, iPos, iLen, pcSurface->GetPixel(i, iPos - 1));
  }

  if (m_cBtns[ceBtnList].m_bDown) {
    // the frame of the scroll bar: its two ends, and the last pixels of the
    // upper one between them
    SRect& rcPlace = m_rcBarPlace;
    POINT pt;
    SetPoint(pt, m_rcBarPlace.left, m_rcBarPlace.top);
    SRect rc = m_rcBar;
    rc.bottom = rc.top + CHATWIN_BAR_END_HEIGHT;
    m_pcImgFrame->Blit(pcSurface, &pt, &rc);
    rc.Offset(0, m_rcBar.GetHeight() - rc.GetHeight());
    pt.y = m_rcBarPlace.bottom - rc.GetHeight();
    m_pcImgFrame->Blit(pcSurface, &pt, &rc);
    iPos = m_rcBarPlace.top;
    iPos += rc.GetHeight();
    iLen = rcPlace.GetHeight() - (rc.GetHeight() << 1);
    int iEnd = m_rcFrame.right;
    for (i = iEnd - CHATWIN_BAR_EDGE_WIDTH; i <= iEnd; i++)
      pcSurface->DrawVLine(i, iPos, iLen, pcSurface->GetPixel(i, iPos - 1));
  }

  HDC hDC = m_pcSurface->GetDC();
  SetBkMode(hDC, TRANSPARENT);
  CGdiText cText;
  cText.m_hDC = hDC;
  cText.SetFont(&m_cTitleFont);
  TextOut(hDC, m_rcTitle.left, m_rcTitle.top - 1, m_cText.Str(),
          m_cText.GetLength());
  m_pcSurface->ReleaseDC(hDC);
  return true;
}

// FUNCTION: AOA_2_8_0 0x428120
// ?OnPress@CPrivateChatWin@@UAEXK@Z
void CPrivateChatWin::OnPress(unsigned long dwTag) {
  if (dwTag == m_cBtns[ceBtnList].GetTag()) {
    UpdateMinSize();
    m_cTable.Show();
    m_cTable.m_cSlider.Show();
    Invalidate();
  } else if (dwTag == m_cBtns[ceBtnClose].GetTag())
    Hide();
}

// FUNCTION: AOA_2_8_0 0x428190
// ?OnRelease@CPrivateChatWin@@UAEXK@Z
void CPrivateChatWin::OnRelease(unsigned long dwTag) {
  if (dwTag == m_cBtns[ceBtnList].GetTag()) {
    UpdateMinSize();
    m_cTable.Hide();
    SetSize(m_rcWin.GetWidth(), 0, true);
    m_cTable.m_cSlider.Hide();
    Invalidate();
  }
}

// FUNCTION: AOA_2_8_0 0x4281F0
// ?OnClick@CPrivateChatWin@@UAEXKHHPAVCGameWndMgr@@@Z
void CPrivateChatWin::OnClick(unsigned long dwTag, int iColumn, int iRow,
                              CGameWndMgr* pcMouse) {
  if (dwTag == m_cTable.GetTag() && pcMouse->IsHeld(MOUSE_HELD_DOUBLE) &&
      pcMouse->m_sLeft.m_bPressed) {
    DWORD dwFlags = m_cTable.GetRowData(iRow);
    CTargetFilter cTarget;
    CStr cName;
    if (iColumn == ceName) {
      if ((dwFlags & ceRowName) != 0u) {
        SGfxTableCell* psItem = m_cTable.CellAt(ceName, iRow);
#line 687
        AOA_ASSERT(psItem);
        DWORD dwId = psItem->m_dwData;
        cTarget.AddPlayerId(dwId);
        CStr& rcText = psItem->m_cText;
        cName = rcText;
      }
    } else if (iColumn == ceType) {
      if ((dwFlags & ceRowType) != 0u) {
        SGfxTableCell* psItem = m_cTable.CellAt(ceType, iRow);
        DWORD dwDisp = psItem->m_dwData;
        if (dwDisp != 0u) {
          cTarget.AddDisp((EDisposition)dwDisp);
          cName.Format("Disp-%c", g_cDispMgr.m_cInfos[dwDisp].m_acKey[0]);
        }
      }
    }
    if (cTarget.m_dwFlags != 0u)
      if (strcmp(cName.Str(), m_cText.Str()) != 0) {
        CGfxChatWin* pcGenChatWin =
            (CGfxChatWin*)m_pcWinMgr->Find("Chat Window");
#line 708
        AOA_ASSERT(pcGenChatWin);
        const char* pcName = cName.GetBuffer();
        CPrivateChatWin* pcWin =
            pcGenChatWin->OpenPrivate(pcName, false, &cTarget);
        pcWin->Focus();
        pcWin->Place(pcMouse);
      }
  }
}
