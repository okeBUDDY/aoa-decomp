// AoAClientCode\AoA_UsrLstWin.cpp: the in-game list of the players.
#if AOA_VERSION >= AOA_2_8_2
#include <new>  // 2.8.2 has a header of the C++ library here
#endif
// clang-format off: the headers need each other in this order
#include "LogFile.hpp"
#include "AoAGame.h"
// clang-format on
#include "AoAGfxChatWin.hpp"
#include "AoA_DispMgr.hpp"
#include "AoA_UsrLstWin.hpp"
#include "Str.hpp"
#pragma hdrstop
#include "Dx7Api.hpp"
#include "GameWndMgr.hpp"
#include "PlayerLoginInfo.hpp"
#include "WinTypes.hpp"

// Widths of the columns in characters
#define PLAYER_NAME_CHARS 15
#define PLAYER_RATING_CHARS 9
#define PLAYER_WINLOSS_CHARS 11
#define PLAYER_DISP_CHARS 6
#define PLAYER_TEAM_CHARS 8
#define PLAYER_SHIELD_CHARS 8
#define PLAYER_PING_CHARS 7
#define PLAYER_FPS_CHARS 5
#define PLAYER_SHIP_CHARS 14
#define PING_INDENT 4
#define SLIDER_STEP 5       // rows
#define RATING_SHOWN 10.0f  // a rating of 1 is shown as this
#define USERLIST_TOP_END 5  // its frame is thinner at the top
#define USERLIST_SIDE_WIDTH 16
#define USERLIST_SIDE_HEIGHT 60
#define USERLIST_FONT_NAME "Verdana"
#define USERLIST_FONT_SIZE 8, 5  // height and width
#define USERLIST_START_WIDTH 50  // of all columns, until they are measured
// Where the parts lie in UserList.tga, most of them also in the window.
#define USERLIST_GROUND_ORIGIN 13, 6
#define USERLIST_GROUND_SIZE 99, 87
#define USERLIST_TABLE_ORIGIN 16, 12
#define USERLIST_TABLE_SIZE 94, 79
#define USERLIST_SCROLL_ORIGIN 112, 18
#define USERLIST_SCROLL_SIZE 5, 74
#define USERLIST_SIDE_ORIGIN 0, 12
#define USERLIST_TOP_LEFT_HEIGHT 12
#define USERLIST_TOP_RIGHT_HEIGHT 21
#define USERLIST_BTNS_ORIGIN 0, 18
#define USERLIST_TITLE_ORIGIN 17, 72
#define USERLIST_TITLE_HEIGHT 12
#define USERLIST_TITLE_WIDTH 85
#define USERLIST_TITLE_PLACE 17, 0
#define USERLIST_LINE_INDENT 3  // two lines close the ground's top edge
#define USERLIST_LINE_TOP 4
#define USERLIST_LINE_BOTTOM 5
#define USERLIST_LINE_CUT 2
#line 66 "D:\\dv\\aoa\\src\\AoAClientCode\\AoA_UsrLstWin.cpp"

// FUNCTION: AOA_2_8_0 0x41EB10
// ??0CUserListWin@@QAE@XZ
CUserListWin::CUserListWin() {
  m_pcImgFrame = NULL;
  m_uRow = 0u;
  m_dwUnusedB = 0u;
  m_bDetails = false;
  m_bReady = false;
  m_sMinSize.Set(0u, 0u);
  m_iColsWidth = USERLIST_START_WIDTH;
  ClearBackColor();
  SetFont(CStr(USERLIST_FONT_NAME), USERLIST_FONT_SIZE);
  m_sGroundColor.m_sColor.SetRGB(GROUND_RED, GROUND_GREEN, GROUND_BLUE);
  AddChild(&m_cTable, false);
  m_cTable.SetText("UserListTable");
  m_cTable.ClearBackColor();
  m_cTable.SetHeaderShown(true);
  m_cTable.SetPadding(2, 0);
  m_cTable.Show();
  m_cTable.SetNotify(this);
  AddChild(&m_cTable.m_cSlider, false);
  m_cTable.m_cSlider.SetUpSize(SLIDER_STEP);
  m_cTable.m_cSlider.SetDownSize(SLIDER_STEP);
  m_cTable.m_cSlider.SetVisibleParts(true, true, true);
  m_cTable.m_cSlider.SetHasHover(true, true, true);

  m_cBtns.SetSize(ceNumBtns);
  for (unsigned int i = 0u; i < m_cBtns.GetCount(); i++) {
    AddChild(&m_cBtns[i], false);
    m_cBtns[i].AddListener(this, NULL);
    m_cBtns[i].SetMode(false, true);
    m_cBtns[i].Press();
  }

  SGfxTableCol* psColumn = AddCol(CStr("Name"), PLAYER_NAME_CHARS);
  psColumn->m_bHover = true;
  psColumn = AddCol(CStr("Rating"), PLAYER_RATING_CHARS);
  psColumn->m_iAlign = TABLE_ALIGN_CENTER;
  m_cBtns[ceBtnScore].SetTag(psColumn->lColumn);
  // This tag takes the place of the one above, so the score button shows and
  // hides only the "Win/Loss" column.
  psColumn = AddCol(CStr("Win/Loss"), PLAYER_WINLOSS_CHARS);
  psColumn->m_iAlign = TABLE_ALIGN_CENTER;
  m_cBtns[ceBtnScore].SetTag(psColumn->lColumn);
  psColumn = AddCol(CStr("Disp"), PLAYER_DISP_CHARS);
  psColumn->m_iAlign = TABLE_ALIGN_CENTER;
  psColumn->m_bHover = true;
  psColumn = AddCol(CStr("Team"), PLAYER_TEAM_CHARS);
  psColumn->m_iAlign = TABLE_ALIGN_RIGHT;
  psColumn->m_bHover = true;
  psColumn = AddCol(CStr("Shield"), PLAYER_SHIELD_CHARS);
  psColumn->m_iAlign = TABLE_ALIGN_RIGHT;
  psColumn->m_bHidden = true;
  psColumn = AddCol(CStr("Ping"), PLAYER_PING_CHARS);
  psColumn->m_iAlign = TABLE_ALIGN_RIGHT;
  psColumn->m_iIndent = PING_INDENT;
  m_cBtns[ceBtnPing].SetTag(psColumn->lColumn);
  psColumn = AddCol(CStr("FPS"), PLAYER_FPS_CHARS);
  psColumn->m_iAlign = TABLE_ALIGN_RIGHT;
  psColumn->m_iIndent = 1;
  psColumn->m_bHidden = true;
  psColumn = AddCol(CStr("Ship"), PLAYER_SHIP_CHARS);
  m_cBtns[ceBtnShip].SetTag(psColumn->lColumn);
}

// SYNTHETIC: AOA_2_8_0 0x41F140
// ??_GCUserListWin@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x41F160
// ??1CUserListWin@@UAE@XZ
CUserListWin::~CUserListWin() {}

// FUNCTION: AOA_2_8_0 0x41F2B0
// ?SetSurface@CUserListWin@@UAEXK@Z
void CUserListWin::SetSurface(unsigned long dwSurface) {
  CDxSurface* pcSurface = (CDxSurface*)dwSurface;
  CGfxWinBase::SetSurface(dwSurface);
  pcSurface->PackColor(&m_sGroundColor);
}

inline void CopyColor(SGfxColor& rsTo, const SGfxColor& rsFrom) {
  rsTo = rsFrom;
}

// Adds a line for a player; the own player also gets the details shown.
// FUNCTION: AOA_2_8_0 0x41F370
// ?AddPlayer@CUserListWin@@QAEXPAVCPlayer@@@Z
void CUserListWin::AddPlayer(CPlayer* pcPlayer) {
  AOA_ASSERT(pcPlayer);
  if (pcPlayer->m_dwNetId == g_pcWorld->GetSelf()->m_dwNetId)
    ShowDetails(pcPlayer);
  m_cPlayers.AddItem(pcPlayer, pcPlayer->GetNetId(), false);
  m_cTable.SetCell(ceName, m_uRow, pcPlayer->m_szName, pcPlayer->GetNetId());
  m_cTable.SetRowData(m_uRow, pcPlayer->GetNetId());

  CStr cText((unsigned int)NAME_LEN);
  if (pcPlayer->m_psPlayer)
    cText.Format("%.3f", pcPlayer->m_psPlayer->m_fRating * RATING_SHOWN);
  else
    cText.Format("n/a");
  m_cTable.SetCell(ceRating, m_uRow, cText, 0u);
  if (pcPlayer->m_psPlayer)
    cText.Format("%d/%d", pcPlayer->m_psPlayer->m_iKills,
                 pcPlayer->m_psPlayer->m_iDeaths);
  else
    cText.Format("n/a");
  m_cTable.SetCell(ceWinLoss, m_uRow, cText, 0u);

  int iDisposition = pcPlayer->m_iDisposition;
  CopyColor(
      m_cTable
          .SetCell(ceDisposition, m_uRow,
                   g_cDispMgr.m_cInfos[pcPlayer->m_iDisposition].m_acKey,
                   iDisposition)
          ->m_sColor,
      g_cDispMgr.m_cInfos[iDisposition].m_asColors[DISPCOLOR_PLAIN].m_sColor);
  m_cTable.SetCell(ceShip, m_uRow, pcPlayer->m_cVesselName.Str(), 0u);
  if (pcPlayer->m_pcTeam) {
    cText.Format("%s", pcPlayer->m_pcTeam->m_szName);
    m_cTable.SetCell(ceTeam, m_uRow, cText, pcPlayer->GetTeam()->m_dwTag);
  } else {
    cText.Format(" ");
    m_cTable.SetCell(ceTeam, m_uRow, cText, 0u);
  }
  cText.Format("%d", pcPlayer->GetPingTime());
  m_cTable.SetCell(cePing, m_uRow, cText, 0u);
  if (m_bDetails) {
    cText.Format("%d", pcPlayer->GetShields());
    m_cTable.SetCell(ceShield, m_uRow, cText, 0u);
    cText.Format("%d", pcPlayer->GetFps());
    m_cTable.SetCell(ceFps, m_uRow, cText, 0u);
  }
  m_uRow++;
}

// FUNCTION: AOA_2_8_0 0x41F670
// ?ShowDetails@CUserListWin@@QAEXPAVCPlayer@@@Z
void CUserListWin::ShowDetails(CPlayer* pcSelf) {
  if (!pcSelf->m_psPlayer) return;
  if (pcSelf->m_psPlayer->m_dwAccess == ACCESS_MOD ||
      pcSelf->m_psPlayer->m_dwAccess == ACCESS_SUPERMOD) {
    if (!m_bDetails) {
      m_cTable.ShowColumn(CStr("Shield"));
      m_cTable.ShowColumn(CStr("FPS"));
      m_bDetails = true;
      AdjustWindowSize();
    }
  } else if (m_bDetails) {
    m_cTable.HideColumn(CStr("Shield"));
    m_cTable.HideColumn(CStr("FPS"));
    m_bDetails = false;
    AdjustWindowSize();
  }
}

// Nothing calls it, and the linker dropped it from 2.8.0 on, but the text of
// its assert still stands here in .data. Build 2.7.1 has it (0x43FAD0), and
// there it holds this line only, so it was never written. The name is ours.
#line 219
void UserListUnfinished() { AOA_ASSERT(false); }

// FUNCTION: AOA_2_8_0 0x41F860
// ?UpdateMinSize@CUserListWin@@QAEXXZ
void CUserListWin::UpdateMinSize() {
  if (!m_pcImgFrame) return;
  const int iMargins = USERLIST_MARGINS;
  m_iColsWidth = 0;
  for (unsigned int i = 0u; i < m_cTable.m_cCols.GetCount(); i++) {
    SGfxTableCol* psColumn = m_cTable.GetColumn(i);
    if (!psColumn->m_bHidden && i != ceName) m_iColsWidth += psColumn->m_iWidth;
  }
  int iWidth = m_rcWin.GetRange() + m_iColsWidth -
               m_cTable.m_rcClient.GetRange() + iMargins;
  if (iWidth < (int)m_pcImgFrame->m_dwSurfWidth)
    iWidth = m_pcImgFrame->m_dwSurfWidth;
  m_sMinSize.uWidth = iWidth;
  m_sMinSize.uHeight = m_pcImgFrame->m_dwSurfHeight;
}

// FUNCTION: AOA_2_8_0 0x41F910
// ?SetSize@CUserListWin@@UAE_NHH_N@Z
bool CUserListWin::SetSize(int iWidth, int iHeight, bool bForce) {
  int iOldWidth = m_rcWin.GetWidth();
  int iOldHeight = m_rcWin.GetHeight();
  if (iWidth < m_sMinSize.uWidth) iWidth = m_sMinSize.uWidth;
  if (iHeight < m_sMinSize.uHeight) iHeight = m_sMinSize.uHeight;
  if (!CGfxWinBase::SetSize(iWidth, iHeight, bForce)) return false;
  if (m_bReady) {
    int iWider = m_rcWin.GetWidth() - iOldWidth;
    int iTaller = m_rcWin.GetHeight() - iOldHeight;
    m_rcGround.right += iWider;
    m_rcGround.bottom += iTaller;
    m_rcTable.right += iWider;
    m_rcTable.bottom += iTaller;
    m_rcScroll.Offset(iWider, 0);
    m_rcScroll.bottom += iTaller;
    m_cTable.SetSize(m_rcTable.GetWidth(), m_rcTable.GetHeight(), true);
    m_cTable.m_cSlider.SetRect(&m_rcScroll);
    m_cTable.SetColumnWidth(ceName,
                            m_cTable.m_rcClient.GetWidth() - m_iColsWidth);
  }
  return true;
}

// FUNCTION: AOA_2_8_0 0x41FA60
// ?ScrollUp@CUserListWin@@UAEXXZ
void CUserListWin::ScrollUp() {
  m_cTable.ScrollUp();
  if (m_cTable.m_bScrolled) m_bScrolled = true;
}

// FUNCTION: AOA_2_8_0 0x41FA90
// ?ScrollDown@CUserListWin@@UAEXXZ
void CUserListWin::ScrollDown() {
  m_cTable.ScrollDown();
  if (!m_cTable.m_bScrolled) m_bScrolled = false;
}

// FUNCTION: AOA_2_8_0 0x41FAC0
// ?ScrollToTop@CUserListWin@@UAEXXZ
void CUserListWin::ScrollToTop() {
  m_cTable.ScrollToTop();
  if (m_cTable.m_bScrolled) m_bScrolled = true;
}

// FUNCTION: AOA_2_8_0 0x41FAF0
// ?ScrollToEnd@CUserListWin@@UAEXXZ
void CUserListWin::ScrollToEnd() {
  m_cTable.ScrollToEnd();
  if (!m_cTable.m_bScrolled) m_bScrolled = false;
}

// Loads the picture of the frame and places the parts of the window and its
// buttons, one for each column that can be switched on and off.
// FUNCTION: AOA_2_8_0 0x41FB20
// ?SetGfxEngine@CUserListWin@@UAEXPAX@Z
void CUserListWin::SetGfxEngine(void* pcGfxEngine) {
  const int iLeftWidth = 105;
  const int iBottomHeight = 7;
  const int iBtnSize = 16;
  CGfxWinBase::SetGfxEngine(pcGfxEngine);
  CDxImageMgr* pcImageMgr = ((CDx7Api*)pcGfxEngine)->GetImageMgr();
  m_pcImgFrame = pcImageMgr->GetSurface(
      pcImageMgr->LoadPicture("UserList.tga", false, true, false), NULL);
#line 371
  AOA_ASSERT(m_pcImgFrame);
  m_pcImgFrame->SetTransparencyColor(0u, 0u, -1);
  SetSize(m_pcImgFrame->m_dwSurfWidth, m_pcImgFrame->m_dwSurfHeight, true);
  UpdateMinSize();

  m_rcGround.SetPos(USERLIST_GROUND_ORIGIN);
  m_rcGround.SetSize(USERLIST_GROUND_SIZE);
  m_rcTable.SetPos(USERLIST_TABLE_ORIGIN);
  m_rcTable.SetSize(USERLIST_TABLE_SIZE);
  m_rcScroll.SetPos(USERLIST_SCROLL_ORIGIN);
  m_rcScroll.SetSize(USERLIST_SCROLL_SIZE);
  m_rcSide.SetPos(USERLIST_SIDE_ORIGIN);
  m_rcSide.SetSize(USERLIST_SIDE_WIDTH, USERLIST_SIDE_HEIGHT);
  m_cTable.SetRect(&m_rcTable);

  m_rcTopLeft.SetPos(0, 0);
  m_rcTopLeft.SetSize(iLeftWidth, USERLIST_TOP_LEFT_HEIGHT);
  m_rcTopRight.SetPos(m_rcTopLeft.right + 1, 0);
  m_rcTopRight.SetSize(m_pcImgFrame->GetSurfWidth() - m_rcTopLeft.GetWidth(),
                       USERLIST_TOP_RIGHT_HEIGHT);
  m_rcBottomLeft.SetPos(0, m_pcImgFrame->GetSurfHeight() - iBottomHeight);
  m_rcBottomLeft.SetSize(iLeftWidth, iBottomHeight);
  m_rcBottomRight.SetPos(m_rcBottomLeft.right + 1, m_rcBottomLeft.top);
  m_rcBottomRight.SetSize(
      m_pcImgFrame->GetSurfWidth() - m_rcBottomLeft.GetWidth(), iBottomHeight);

  SRect rc;
  rc.SetOrigin(USERLIST_BTNS_ORIGIN);
  rc.SetSize(iBtnSize, iBtnSize);
  SRect rcDown;
  for (unsigned int i = 0u; i < m_cBtns.GetCount(); i++) {
    m_cBtns[i].SetRect(&rc);
    rcDown = rc;
    m_cBtns[i].SetUpImage((CGfxWinSurface*)m_pcImgFrame, &rc);
    rcDown.Offset(rc.GetWidth(), 0);
    m_cBtns[i].SetDownImage((CGfxWinSurface*)m_pcImgFrame, &rcDown);
    m_cBtns[i].Show();
    rc.Offset(0, rc.GetHeight());
    SetColumnVisible(m_cBtns[i].m_dwTag, m_cBtns[i].m_bDown);
  }
  m_bReady = true;
  AdjustWindowSize();
}

// Draws the frame in any size: the four corners from the picture, the edges in
// between from the corners' last pixels.
// FUNCTION: AOA_2_8_0 0x41FF40
// ?DrawBackground@CUserListWin@@UAE_NXZ
bool CUserListWin::DrawBackground() {
  CDxSurface* pcSurface = m_pcSurface;
  pcSurface->FillArea(0);
  if (m_bFocused) {
    m_cTable.SetBackColor(m_sGroundColor.m_sColor);
    pcSurface->FillRGBA(&m_rcGround, m_sGroundColor.m_sColor.GetARGB());
    pcSurface->DrawHLine(
        m_rcGround.left + USERLIST_LINE_INDENT, USERLIST_LINE_TOP,
        m_rcGround.GetRange() - USERLIST_LINE_CUT, m_sGroundColor.m_dwPacked);
    pcSurface->DrawHLine(
        m_rcGround.left + USERLIST_LINE_INDENT, USERLIST_LINE_BOTTOM,
        m_rcGround.GetRange() - USERLIST_LINE_CUT, m_sGroundColor.m_dwPacked);
  } else
    m_cTable.ClearBackColor();

  int iBottom = -m_rcBottomLeft.GetHeight() + m_rcWin.GetHeight();
  DrawPart(m_pcImgFrame, pcSurface, 0, 0, m_rcTopLeft);
  DrawPart(m_pcImgFrame, pcSurface, 0, iBottom, m_rcBottomLeft);
  int iRight = m_rcWin.GetWidth() - m_rcTopRight.GetWidth();
  DrawPart(m_pcImgFrame, pcSurface, iRight, 0, m_rcTopRight);
  DrawPart(m_pcImgFrame, pcSurface, iRight, iBottom, m_rcBottomRight);
  if (m_bFocused) {
    SRect rcTitle;
    rcTitle.SetOrigin(USERLIST_TITLE_ORIGIN);
    rcTitle.SetHeight(USERLIST_TITLE_HEIGHT);
    rcTitle.SetWidth(USERLIST_TITLE_WIDTH);
    DrawPart(m_pcImgFrame, pcSurface, USERLIST_TITLE_PLACE, rcTitle);
  }

  // the edges between the corners go on with the last pixels of the corners
  int i;
  int iPos, iLen;
  iLen = iRight - m_rcTopLeft.right - 1;
  iPos = m_rcTopLeft.right + 1;
  for (i = FRAME_TOP_FIRST; i < USERLIST_TOP_END; i++)
    pcSurface->DrawHLine(iPos, i, iLen, pcSurface->GetPixel(iPos - 1, i));
  {
    int iEnd = m_rcBottomLeft.GetHeight() + iBottom;
    for (i = iBottom; i < iEnd; i++)
      pcSurface->DrawHLine(iPos, i, iLen, pcSurface->GetPixel(iPos - 1, i));
  }
  iLen = iBottom - m_rcTopLeft.bottom - 1;
  iPos = m_rcTopLeft.bottom + 1;
  for (i = FRAME_LEFT_FIRST; i < FRAME_LEFT_END; i++)
    pcSurface->DrawVLine(i, iPos, iLen, pcSurface->GetPixel(i, iPos - 1));
  {
    iPos = m_rcTopRight.bottom + 1;
    iLen = iBottom - iPos;
    int iEnd = m_rcWin.GetWidth();
    for (i = iEnd - FRAME_RIGHT_WIDTH; i < iEnd; i++)
      pcSurface->DrawVLine(i, iPos, iLen, pcSurface->GetPixel(i, iPos - 1));
  }
  DrawPart(m_pcImgFrame, pcSurface, m_rcSide.left, m_rcSide.top, m_rcSide);
  return true;
}

// FUNCTION: AOA_2_8_0 0x420260
// ?OnPress@CUserListWin@@UAEXK@Z
void CUserListWin::OnPress(unsigned long dwTag) { ShowColumn(dwTag); }

// FUNCTION: AOA_2_8_0 0x4202C0
// ?OnRelease@CUserListWin@@UAEXK@Z
void CUserListWin::OnRelease(unsigned long dwTag) { HideColumn(dwTag); }

// A double click on a player, a disposition or a team opens a private chat with
// them.
// FUNCTION: AOA_2_8_0 0x420320
// ?OnClick@CUserListWin@@UAEXKHHPAVCGameWndMgr@@@Z
void CUserListWin::OnClick(unsigned long dwTag, int iColumn, int iRow,
                           CGameWndMgr* pcMouse) {
  if (dwTag == m_cTable.GetTag() && pcMouse->IsHeld(MOUSE_HELD_DOUBLE) &&
      pcMouse->m_sLeft.m_bPressed) {
    CGfxChatWin* pcChatWin = (CGfxChatWin*)m_pcWinMgr->Find("Chat Window");
#line 502
    AOA_ASSERT(pcChatWin);
    SGfxTableCell* psCell = m_cTable.CellAt(iColumn, iRow);
    CPrivateChatWin* pcWin;
    if (iColumn == ceName) {
      pcWin = pcChatWin->OpenPrivate(psCell->m_cText.Str(), false, NULL);
      pcWin->m_cTarget.AddPlayerId(psCell->m_dwData);
    } else if (iColumn == ceDisposition) {
      CStr cName;
      DWORD dwDisp = psCell->m_dwData;
      cName.Format("Disp-%c", g_cDispMgr.m_cInfos[dwDisp].m_acKey[0]);
      pcWin = pcChatWin->OpenPrivate(cName.m_pcStr, false, NULL);
      pcWin->m_cTarget.AddDisp((EDisposition)dwDisp);
    } else if (iColumn == ceTeam) {
      CStr cName;
      cName.Format("Team %s", psCell->m_cText.Str());
      pcWin = pcChatWin->OpenPrivate(cName.m_pcStr, false, NULL);
      pcWin->m_cTarget.AddTeamTag(psCell->m_dwData);
    } else
      return;
    if (pcWin) {
      pcWin->Focus();
      if (pcWin->m_rcWin.left == 0 && pcWin->m_rcWin.top == 0)
        pcWin->SetWinPos(pcMouse->GetX(), pcMouse->GetY(), true);
    }
  }
}

// TEMPLATE: AOA_2_8_0 0x420520
// ?Add@?$CPtrDataList@VCPlayer@@@@QAEPAV?$CPtrDNode@VCPlayer@@@@PAVCPlayer@@ABK_N@Z
// SYNTHETIC: AOA_2_8_0 0x420700
// ??_G?$CPtrDNode@VCPlayer@@@@UAEPAXI@Z
// VTABLE: AOA_2_8_0 0x594550
// class CPtrDNode<CPlayer>
// FUNCTION: AOA_2_8_0 0x420830
// ?FindCellNode@CGfxWinTable@@QAEPAV?$CLinkIDNode@USGfxTableCell@@I@@II@Z
