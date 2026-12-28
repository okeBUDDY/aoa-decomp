// AoAClientCode\AoA_GameInfoDisp.cpp: the window with the text pages about the
// game.
// clang-format off: the order decides how VC6 compiles the file (docs/pch.md)
#include <afxwin.h>
#include "GfxColor.hpp"
#include "LifeLinker.hpp"
#include "Rect.hpp"
#pragma hdrstop
#include "Point.hpp"
#include <ctype.h>
#include "WinTypes.hpp"
#include "Dx7Api.hpp"
#include "Timer.hpp"
#include "DataFile.hpp"
#include "AoA_GameInfoDisp.hpp"
#include "Str.hpp"
#include "StrParser.hpp"
// clang-format on

// GInfoWin.tga, the picture of the window, cut into its corners
#define GAMEINFO_PIC_LEFT_WIDTH 100
#define GAMEINFO_PIC_TOP_HEIGHT 22
#define GAMEINFO_PIC_BOTTOM_HEIGHT 6
#define GAMEINFO_EDGE_TOP_START 3  // the rows above are empty
#define EDGE_LEFT_WIDTH 3
#define GAMEINFO_EDGE_RIGHT_WIDTH 9

// the places in it
#define GAMEINFO_GROUND_POS 3, 7
#define GAMEINFO_GROUND_SIZE 188, 48
#define PAGE_POS 5, 22
#define GAMEINFO_PAGE_SIZE 184, 31
#define GAMEINFO_SCROLL_POS 193, 19
#define GAMEINFO_SCROLL_SIZE 5, 35
#define LIST_POS 117, 6
#define LIST_SIZE 69, 10
#define START_SIZE 310, 400

#define PAGE_FONT CStr("Verdana"), 9, 6
#define GAMEINFO_LIST_FONT CStr("Small Fonts"), 8, 0
#define TEXT_COL_WIDTH 100
#define PAGE_PADDING 2, 0
#define SCROLL_BTN_HEIGHT 5
#define PAGE_LINE_CHARS 30  // a longer line goes on up to the end of its word
#define PAGE_WORD_CHARS 20  // that is at most so long
#define PAGE_LINE_MAX 256
#define FILE_LINE_CHARS 128u

#define PAGE_TEXT_COLOR 0x70, 0x84, 0xC7
#define PAGE_BACK_COLOR 10, 10, 10
#define GAMEINFO_LIST_BACK_COLOR 0x20, 0x29, 0x3D
#define GAMEINFO_GROUND_COLOR 0x101010u
// the names of the pages in the list; GDI's order: blue, green, red
#define GAMEINFO_PICKED_COLOR 0xFFFF6D28u
#define ITEM_HOVER_COLOR 0xFFB99357u
#define ITEM_DOWN_COLOR 0xFF0000FFu
#define ITEM_COLOR 0xFF566D72u
#line 12 "D:\\dv\\aoa\\src\\AoAClientCode\\AoA_GameInfoDisp.cpp"
#if AOA_VERSION >= AOA_2_9_2
#line 12 "C:\\dv\\aoa\\src\\AoAClientCode\\AoA_GameInfoDisp.cpp"
#endif

// FUNCTION: AOA_2_8_0 0x410B20
// ??0CGameInfoDisp@@QAE@XZ
CGameInfoDisp::CGameInfoDisp() {
  m_pcImgFrame = NULL;
  m_bReady = false;
  SetExtent(m_sPicSize, 0, 0);
  m_iPage = -1;
  ClearBackColor();
  m_cPages.SetSize(ceNumPages);
  for (unsigned int i = 0u; i < m_cPages.GetCount(); i++) {
    AddChild(&m_cPages[i], false);
    CGfxWinTable& rcPage = m_cPages[i];
    rcPage.HideHeader();
    SGfxTableCol* psColumn = rcPage.AddColumn(CStr("Text"), TEXT_COL_WIDTH);
    psColumn->m_cFont.SetColor(PAGE_TEXT_COLOR);
    psColumn->m_cFont.Create(PAGE_FONT);
    psColumn->m_bEditable = false;
    rcPage.ClearBackColor();
    rcPage.SetBackColor(SGfxColor(PAGE_BACK_COLOR));
    rcPage.SetPadding(PAGE_PADDING);
    rcPage.SetRowGap(1);
    rcPage.SetCanFocus(false);
    rcPage.Hide();
    AddChild(&rcPage.GetSlider(), false);
    rcPage.GetSlider().SetUpSize(SCROLL_BTN_HEIGHT);
    rcPage.GetSlider().SetDownSize(SCROLL_BTN_HEIGHT);
    rcPage.GetSlider().SetVisibleParts(true, true, true);
    rcPage.GetSlider().SetHasHover(true, true, true);
    rcPage.GetSlider().Hide();
  }
  m_cPageList.SetText("Category DropList");
  AddChild(&m_cPageList, false);
  m_cPageList.SetBackColor(SGfxColor(GAMEINFO_LIST_BACK_COLOR));
  m_cPageList.SetFont(GAMEINFO_LIST_FONT);
  m_cPageList.SetNotify(this);
  m_cPageList.SetHoverItems(true);
  m_cPageList.SetCloseOnLeave(true);
  m_cPageList.SetCloseOnPick(true);
  SetPage(cePageNotes);
}

// Compiler-generated and template functions of this file

// SYNTHETIC: AOA_2_8_0 0x410F20
// ??_GCGameInfoDisp@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x410F40
// ??1CGfxDropList@@UAE@XZ
// FUNCTION: AOA_2_8_0 0x411040
// ??1CGameInfoDisp@@UAE@XZ
CGameInfoDisp::~CGameInfoDisp() {}

// both sides of the picture at once
static inline void GetSurfSize(CDxSurface* pcSurface, SIZE& rsSize) {
  int iHeight = pcSurface->m_dwSurfHeight;
  int iWidth = pcSurface->m_dwSurfWidth;
  rsSize.cx = iWidth;
  rsSize.cy = iHeight;
}

// Loads the picture of the frame, places the parts of the window and lists its
// pages.
// FUNCTION: AOA_2_8_0 0x411190
// ?SetGfxEngine@CGameInfoDisp@@UAEXPAX@Z
void CGameInfoDisp::SetGfxEngine(void* pcGfxEngine) {
  CGfxWinBase::SetGfxEngine(pcGfxEngine);
  CDxImageMgr* pcImageMgr = ((CDx7Api*)pcGfxEngine)->GetImageMgr();
  m_pcImgFrame = pcImageMgr->GetSurface(
      pcImageMgr->LoadPicture("GInfoWin.tga", false, true, false), NULL);
#line 79
  AOA_ASSERT(m_pcImgFrame);
  m_pcImgFrame->SetTransparencyColor(0u, 0u, -1);
  GetSurfSize(m_pcImgFrame, m_sPicSize);
  SetSize(m_pcImgFrame->m_dwSurfWidth, m_pcImgFrame->m_dwSurfHeight, true);

  m_rcGround.SetPos(GAMEINFO_GROUND_POS);
  m_rcGround.SetSize(GAMEINFO_GROUND_SIZE);
  m_rcPage.SetPos(PAGE_POS);
  m_rcPage.SetSize(GAMEINFO_PAGE_SIZE);
  m_rcScroll.SetPos(GAMEINFO_SCROLL_POS);
  m_rcScroll.SetSize(GAMEINFO_SCROLL_SIZE);
  m_rcList.SetPos(LIST_POS);
  m_rcList.SetSize(LIST_SIZE);
  m_rcListStart = m_rcList;
  for (unsigned int i = 0u; i < m_cPages.GetCount(); i++)
    m_cPages[i].SetRect(&m_rcPage);

  m_rcTopLeft.SetPos(0, 0);
  m_rcTopLeft.SetSize(GAMEINFO_PIC_LEFT_WIDTH, GAMEINFO_PIC_TOP_HEIGHT);
  m_rcTopRight.SetPos(m_rcTopLeft.right + 1, 0);
  m_rcTopRight.SetSize(m_pcImgFrame->GetSurfWidth() - m_rcTopLeft.GetWidth(),
                       GAMEINFO_PIC_TOP_HEIGHT);
  m_rcBottomLeft.SetPos(
      0, m_pcImgFrame->GetSurfHeight() - GAMEINFO_PIC_BOTTOM_HEIGHT);
  m_rcBottomLeft.SetSize(GAMEINFO_PIC_LEFT_WIDTH, GAMEINFO_PIC_BOTTOM_HEIGHT);
  m_rcBottomRight.SetPos(m_rcBottomLeft.right + 1, m_rcBottomLeft.top);
  SRect& rrcCorner = m_rcBottomRight;
  rrcCorner.SetSize(m_pcImgFrame->GetSurfWidth() - m_rcBottomLeft.GetWidth(),
                    GAMEINFO_PIC_BOTTOM_HEIGHT);

  m_cPageList.SetRect(&m_rcList);
  m_cPageList.AddItem(cePageNotes, m_rcList.GetHeight(), "Notes");
  m_cPageList.AddItem(cePageTutorial, m_rcList.GetHeight(), "Tutorial");
  m_cPageList.AddItem(cePageContact, m_rcList.GetHeight(), "Contact Info");
  m_cPageList.AddItem(cePageBriefing, m_rcList.GetHeight(), "Briefing");
  m_bReady = true;
  SetSize(START_SIZE, true);
}

// FUNCTION: AOA_2_8_0 0x411550
// ?SetSize@CGameInfoDisp@@UAE_NHH_N@Z
bool CGameInfoDisp::SetSize(int iWidth, int iHeight, bool bForce) {
  int iOldWidth = m_rcWin.GetWidth();
  int iOldHeight = m_rcWin.GetHeight();
  if ((DWORD)iWidth < (DWORD)m_sPicSize.cx) iWidth = m_sPicSize.cx;
  if ((DWORD)iHeight < (DWORD)m_sPicSize.cy) iHeight = m_sPicSize.cy;
  if (!CGfxWinBase::SetSize(iWidth, iHeight, bForce)) return false;
  if (m_bReady) {
    int iWider = m_rcWin.GetWidth() - iOldWidth;
    int iTaller = m_rcWin.GetHeight() - iOldHeight;
    m_rcGround.right += iWider;
    m_rcGround.bottom += iTaller;
    m_rcPage.right += iWider;
    m_rcPage.bottom += iTaller;
    m_rcScroll.Offset(iWider, 0);
    m_rcScroll.bottom += iTaller;
    m_rcList.Offset(iWider, 0);
    m_cPageList.MoveBy(iWider, 0, true);
    m_cPageList.m_rcOpen.SetAll(0, 0, m_rcList.right - m_rcList.left,
                                m_rcList.bottom - m_rcList.top);
    for (unsigned int i = 0u; i < m_cPages.GetCount(); i++) {
      CGfxWinTable& rcPage = m_cPages.GetList()[i];
      rcPage.SetSize(m_rcPage.GetWidth(), m_rcPage.GetHeight(), true);
      rcPage.SetColumnWidth(0, rcPage.m_rcClient.GetWidth());
      rcPage.m_cSlider.SetRect(&m_rcScroll);
    }
  }
  return true;
}

// Draws the frame in any size: the four corners from the picture, the edges in
// between from the corners' last pixels.
// FUNCTION: AOA_2_8_0 0x411730
// ?DrawBackground@CGameInfoDisp@@UAE_NXZ
bool CGameInfoDisp::DrawBackground() {
  CDxSurface* pcSurface = m_pcSurface;
  pcSurface->FillArea(0);
  pcSurface->FillRGBA(&m_rcGround, GAMEINFO_GROUND_COLOR);

  int iBottom = -m_rcBottomLeft.GetHeight() + m_rcWin.GetHeight();
  DrawPart(m_pcImgFrame, pcSurface, 0, 0, m_rcTopLeft);
  DrawPart(m_pcImgFrame, pcSurface, 0, iBottom, m_rcBottomLeft);
  int iRight = m_rcWin.GetWidth() - m_rcTopRight.GetWidth();
  DrawPart(m_pcImgFrame, pcSurface, iRight, 0, m_rcTopRight);
  DrawPart(m_pcImgFrame, pcSurface, iRight, iBottom, m_rcBottomRight);

  // the edges between the corners go on with the last pixels of the corners
  int i;
  int iPos, iLen;
  iLen = iRight - m_rcTopLeft.right - 1;
  iPos = m_rcTopLeft.right + 1;
  for (i = GAMEINFO_EDGE_TOP_START; i < GAMEINFO_PIC_TOP_HEIGHT; i++)
    pcSurface->DrawHLine(iPos, i, iLen, pcSurface->GetPixel(iPos - 1, i));
  {
    int iEnd = m_rcBottomLeft.GetHeight() + iBottom;
    for (i = iBottom; i < iEnd; i++)
      pcSurface->DrawHLine(iPos, i, iLen, pcSurface->GetPixel(iPos - 1, i));
  }
  iLen = iBottom - m_rcTopLeft.bottom - 1;
  iPos = m_rcTopLeft.bottom + 1;
  for (i = 0; i < EDGE_LEFT_WIDTH; i++)
    pcSurface->DrawVLine(i, iPos, iLen, pcSurface->GetPixel(i, iPos - 1));
  {
    iPos = m_rcTopLeft.bottom + 1;
    int iEnd = m_rcWin.GetWidth();
    for (i = iEnd - GAMEINFO_EDGE_RIGHT_WIDTH; i < iEnd; i++)
      pcSurface->DrawVLine(i, iPos, iLen, pcSurface->GetPixel(i, iPos - 1));
  }
  return true;
}

static inline void DrawTextAt(HDC hDC, int iX, int iY, const char* pcText,
                              int iLen) {
  TextOut(hDC, iX, iY, pcText, iLen);
}

// FUNCTION: AOA_2_8_0 0x411940
// ?DrawContent@CGameInfoDisp@@UAE_NXZ
bool CGameInfoDisp::DrawContent() {
  if (m_bDirty) {
    CDxSurface* pcSurface = m_pcSurface;
    if (!m_cPageList.m_bVisible) {
      HDC hDC = pcSurface->GetDC();
      SetBkMode(hDC, TRANSPARENT);
      CGdiText cText;
      cText.m_hDC = hDC;
      CGdiFont* pcFont = GetFont();
      cText.m_pcDefFont = pcFont;
      cText.SetFont(GetFont());
      cText.SetColor(GAMEINFO_PICKED_COLOR);
      SDropItem* pcItem = m_cPageList.FindItem(m_iPage);
      DrawTextAt(hDC, m_cPageList.m_rcWin.left, m_cPageList.m_rcWin.top,
                 pcItem->GetText().Str(), pcItem->GetText().GetLength());
      pcSurface->ReleaseDC(hDC);
    }
    m_bDirty = false;
  }
  return true;
}

void CGameInfoDisp::ScrollUp() {}

// FUNCTION: AOA_2_8_0 0x411BC0
// ?OnDown@CGameInfoDisp@@UAEXKPAUSDropItem@@@Z
void CGameInfoDisp::OnDown(unsigned long dwTag, SDropItem* pcItem) {
  SetPage(pcItem->m_dwData);
}

// FUNCTION: AOA_2_8_0 0x411C50
// ?OnDrawHover@CGameInfoDisp@@UAEXKPAUSDropItem@@PAVCGfxWinSurface@@@Z
void CGameInfoDisp::OnDrawHover(unsigned long dwTag, SDropItem* pcItem,
                                CGfxWinSurface* pcSurface) {
  if (dwTag == m_cPageList.GetTag()) {
    HDC hDC = pcSurface->GetDC();
    SetBkMode(hDC, TRANSPARENT);
    CGdiText cText;
    cText.m_hDC = hDC;
    cText.m_pcDefFont = GetFont();
    cText.SetFont(GetFont());
    cText.SetColor(ITEM_HOVER_COLOR);
    TextOut(hDC, pcItem->m_rc.left, pcItem->m_rc.top, pcItem->GetText().Str(),
            pcItem->GetText().GetLength());
    pcSurface->ReleaseDC(hDC);
  }
}

// FUNCTION: AOA_2_8_0 0x411EA0
// ?OnDrawDown@CGameInfoDisp@@UAEXKPAUSDropItem@@PAVCGfxWinSurface@@@Z
void CGameInfoDisp::OnDrawDown(unsigned long dwTag, SDropItem* pcItem,
                               CGfxWinSurface* pcSurface) {
  if (dwTag == m_cPageList.GetTag()) {
    HDC hDC = pcSurface->GetDC();
    SetBkMode(hDC, TRANSPARENT);
    CGdiText cText;
    cText.m_hDC = hDC;
    cText.m_pcDefFont = GetFont();
    cText.SetFont(GetFont());
    cText.SetColor(ITEM_DOWN_COLOR);
    TextOut(hDC, pcItem->m_rc.left, pcItem->m_rc.top, pcItem->GetText().Str(),
            pcItem->GetText().GetLength());
    pcSurface->ReleaseDC(hDC);
  }
}

// FUNCTION: AOA_2_8_0 0x4120F0
// ?OnDrawUp@CGameInfoDisp@@UAEXKPAUSDropItem@@PAVCGfxWinSurface@@@Z
void CGameInfoDisp::OnDrawUp(unsigned long dwTag, SDropItem* pcItem,
                             CGfxWinSurface* pcSurface) {
  if (dwTag == m_cPageList.GetTag()) {
    HDC hDC = pcSurface->GetDC();
    SetBkMode(hDC, TRANSPARENT);
    CGdiText cText;
    cText.m_hDC = hDC;
    cText.m_pcDefFont = GetFont();
    cText.SetFont(GetFont());
    cText.SetColor(ITEM_COLOR);
    TextOut(hDC, pcItem->m_rc.left, pcItem->m_rc.top, pcItem->GetText().Str(),
            pcItem->GetText().GetLength());
    pcSurface->ReleaseDC(hDC);
  }
}

// These three are folded with 0x53B940.
void CGameInfoDisp::OnDrawBtnDown(unsigned long dwTag,
                                  CGfxWinSurface* pcSurface, SRect* prcClient) {
}

void CGameInfoDisp::OnDrawBtnHover(unsigned long dwTag,
                                   CGfxWinSurface* pcSurface,
                                   SRect* prcClient) {}

void CGameInfoDisp::OnDrawBtnUp(unsigned long dwTag, CGfxWinSurface* pcSurface,
                                SRect* prcClient) {}

// FUNCTION: AOA_2_8_0 0x412340
// ?ShowTutorial@CGameInfoDisp@@QAEXXZ
void CGameInfoDisp::ShowTutorial() { SetPage(cePageTutorial); }

// FUNCTION: AOA_2_8_0 0x4123E0
// ?ShowPage@CGameInfoDisp@@QAEXH@Z
void CGameInfoDisp::ShowPage(int iPage) { SetPage(iPage); }

// FUNCTION: AOA_2_8_0 0x412480
// ?LoadContact@CGameInfoDisp@@QAEXPBD@Z
void CGameInfoDisp::LoadContact(const char* pcFile) {
  LoadPage(pcFile, cePageContact);
}

// FUNCTION: AOA_2_8_0 0x412490
// ?LoadNotes@CGameInfoDisp@@QAEXPBD@Z
void CGameInfoDisp::LoadNotes(const char* pcFile) {
  LoadPage(pcFile, cePageNotes);
}

// FUNCTION: AOA_2_8_0 0x4124A0
// ?LoadTutorial@CGameInfoDisp@@QAEXPBD@Z
void CGameInfoDisp::LoadTutorial(const char* pcFile) {
  LoadPage(pcFile, cePageTutorial);
}

// FUNCTION: AOA_2_8_0 0x4124B0
// ?LoadPage@CGameInfoDisp@@QAEXPBDH@Z
void CGameInfoDisp::LoadPage(const char* pcFile, int iPage) {
  m_cPages[iPage].RemoveRows();
  CStr cText(FILE_LINE_CHARS);
  CDataFile cFile(pcFile, FILE_READ | FILE_LOAD);
  if (!cFile.m_bLoaded) {
    cText.Format("File not found [%s]", pcFile);
    m_cPages[iPage].SetCell(0, 0u, cText, 0u);
    return;
  }
  CStrParser cParser;
  cParser.SetSeparators("\n");
  cParser.SetText(cFile.m_cData.GetBuffer());
  for (unsigned int i = 0u; i < cParser.GetWordCount(); i++)
    m_cPages[iPage].SetCell(0, i, cParser.GetWord(cText, i).Str(), 0u);
}

// FUNCTION: AOA_2_8_0 0x412760
// ?SetPageText@CGameInfoDisp@@QAEXPBDH@Z
void CGameInfoDisp::SetPageText(const char* pcText, int iPage) {
  m_cPages[iPage].RemoveRows();
  unsigned int uLen = strlen(pcText);
  unsigned int uStart = 0u;
  unsigned int uPos = 0u;
  int iRow = 0;
  do {
    // the original looks for the line end from the start of the text
    int i;
    for (i = 0; uPos < uLen && i < PAGE_LINE_CHARS && pcText[i] != '\n';
         i++, uPos++);
    // on to the end of the word
    if (pcText[i] != '\n')
      for (int j = 0; !isspace(pcText[uPos]) && j < PAGE_WORD_CHARS;
           j++, uPos++);
    char acLine[PAGE_LINE_MAX];
    memset(acLine, 0, sizeof(acLine));
    strncpy(acLine, pcText + uStart, uPos - uStart);
    m_cPages[iPage].SetCell(0, iRow++, acLine, 0u);
    uStart = uPos;
  } while (uPos < uLen);
}

// FUNCTION: AOA_2_8_0 0x412870
// ?ScrollDown@CGameInfoDisp@@UAEXXZ
void CGameInfoDisp::ScrollDown() {
  if (m_iPage >= 0) m_cPages[m_iPage].ScrollDown();
}

// FUNCTION: AOA_2_8_0 0x4128A0
// ?ScrollToTop@CGameInfoDisp@@UAEXXZ
void CGameInfoDisp::ScrollToTop() {
  if (m_iPage >= 0) m_cPages[m_iPage].ScrollToTop();
}

// FUNCTION: AOA_2_8_0 0x4128D0
// ?ScrollToEnd@CGameInfoDisp@@UAEXXZ
void CGameInfoDisp::ScrollToEnd() {
  if (m_iPage >= 0) m_cPages[m_iPage].ScrollToEnd();
}

// FUNCTION: AOA_2_8_0 0x4126D0
// ??1CStrParser@@QAE@XZ
// FUNCTION: AOA_2_8_0 0x412900
// ?GetRef@SGfxColor@@QBEKXZ
// TEMPLATE: AOA_2_8_0 0x412940
// ?Remove@?$CVarArray@VCGfxWinTable@@@@QAEXJJ@Z
// TEMPLATE: AOA_2_8_0 0x412DA0
// ?Add@?$CVarArray@VCGfxWinTable@@@@QAEIIPBVCGfxWinTable@@@Z
// FUNCTION: AOA_2_8_0 0x4131D0
// ?Offset@SRect@@QAEAAU1@HH@Z
// FUNCTION: AOA_2_8_0 0x413200
// ??4CGfxWinTable@@QAEAAV0@ABV0@@Z
// SYNTHETIC: AOA_2_8_0 0x4136A0
// ??_ECGfxWinTable@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x413700
// ??4CGfxSlider@@QAEAAV0@ABV0@@Z
// FUNCTION: AOA_2_8_0 0x413B30
// ??4SGfxTableCell@@QAEAAU0@ABU0@@Z
