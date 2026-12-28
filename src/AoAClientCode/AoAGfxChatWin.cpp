// AoAClientCode\AoAGfxChatWin.cpp: the in-game chat window.
#if AOA_VERSION >= AOA_2_8_2
#include <new>  // 2.8.2 has a header of the C++ library here
#endif
// clang-format off: the headers need each other in this order
#include "LogFile.hpp"
#include "GameWndMgr.hpp"
#include "WinMgr.hpp"
#include "AoA_DispMgr.hpp"
#include "AoAGfxChatWin.hpp"
#include <stdarg.h>
#include "AoAAssert.hpp"
#include "WinTypes.hpp"
#include "AoAGame.h"
#include "TerrainNames.hpp"
#include "KeyMgr.hpp"
// clang-format on
#include "ChatMsg.h"
#include "KeyActions.hpp"
#include "PlayerLoginInfo.hpp"
#pragma hdrstop
#include "AoA_Notify.hpp"
#include "Dx7Api.hpp"
#include "Str.hpp"
#include "Timer.hpp"
#line 12 "D:\\dv\\aoa\\src\\AoAClientCode\\AoAGfxChatWin.cpp"
#if AOA_VERSION >= AOA_2_9_2
#line 12 "C:\\dv\\aoa\\src\\AoAClientCode\\AoAGfxChatWin.cpp"
#endif

inline void CPrivateChatWin::Place(CGameWndMgr* pcMouse) {
  if (m_rcWin.left == 0 && m_rcWin.top == 0)
    SetWinPos(pcMouse->GetX(), pcMouse->GetY(), true);
}

void ShowSceneMessage(const char* pcText);  // 0x449CD0
#if AOA_VERSION >= AOA_2_9_2
#include "Localization.hpp"
#define SYSTEM_MESSAGE_TEXT g_pcLocale->GetText(LTEXT_NOTIFY_SYSTEM_MESSAGE)
#else
#define SYSTEM_MESSAGE_TEXT "NOTIFY: System Message (Comm Win)"
#endif

// comm0000.tga, the picture of the window, cut into its corners
#define PIC_LEFT_PART 170  // right end of the parts on the left
#define MAINCHAT_PIC_TOP_HEIGHT 13
#define PIC_BOTTOM_TOP 103
#define MAINCHAT_PIC_BOTTOM_HEIGHT 27
#define EDGE_LEFT_WIDTH 3
#define MAINCHAT_EDGE_RIGHT_WIDTH 13

// the places in it
#define SLIDER_POS 193, 10
#define SLIDER_SIZE 5, 95
#define TABLE_POS 4, 10
#define MAINCHAT_TABLE_SIZE 186, 95
#define EDIT_POS 14, 113
#define EDIT_SIZE 174, 11
#define MAINCHAT_GROUND_POS 3, 7
#define MAINCHAT_GROUND_SIZE 188, 101
#define NEXT_WIN_GAP 5  // to a private window that has no place yet

#define CHAT_FONT CStr("Verdana"), 9, 6
#define NAME_COL_CHARS 15
#define DISPOSITION_COL_MARGIN 6  // beside its one letter
#define TEAM_COL_MARGIN 4
#define EDIT_ROWS 3u
#define FOCUS_STEPS 10       // of the picture, when the focus comes or goes
#define FOCUS_STEP_TIME 24u  // ms
#define LOG_FILES 10
#define PRINT_MAX 0x400u
#define FILTER_ANYTHING 0xFFu  // compares all parts, FILTER_TEAMS and so on
// has no effect: a text of equal characters is not sent, however long
#define SHORT_TEXT 4u
// a message with so many kinds of targets goes to a group
#define GROUP_CONDITIONS 2
#define EDIT_COMMANDS 0u  // the only one of m_cEdits
// the pictures (m_cImages): the second has the lower edge in every step of
// opening, below each other
#define CHATPIC_FRAME 0u
#define CHATPIC_BOTTOM_STEPS 1u

// the slider's buttons and arrows
#define SLIDER_BTN_HEIGHT 5
#define ARROW_MIDDLE 2     // from the left edge
#define ARROW_ROW_WIDTH 3  // the thumb too
#define ARROW_BASE_WIDTH 5

#define MAINCHAT_GROUND_COLOR 0x18, 0x1B, 0x26
#define MAINCHAT_EDIT_BACK_COLOR 0, 10, 10
#define MAINCHAT_BAR_COLOR 0x31, 0x42, 0x67
#define BAR_DARK_COLOR 0x1F, 0x2A, 0x42
#define BAR_LIGHT_COLOR 0x85, 0x85, 0x85
#define BAR_EDGE_COLOR 0x31, 0x2F, 0x26

// the color of a message by the ones it went to; SENT: our own
#define ERROR_COLOR 0xC3, 0xB9, 0x14
#define DEFAULT_COLOR 0x63, 0x7D, 0xE7
#define COMMAND_COLOR 0x8E, 0xE9, 0x96
#define STATION_COLOR 0xF5, 0x85, 0, 0xFF
#define SENT_COLOR 0x6C, 0x62, 0x88
#define PRIVATE_COLOR 0xBF, 0x77, 0xE1
#define SQUAD_SENT_COLOR 0x3A, 0x9E, 0x88
#define SQUAD_COLOR 0x5B, 0xBF, 0xE1
#define SYSTEM_COLOR 0x8E, 0xE9, 0x96

// which cells of a row open a window of their own when double-clicked
enum { CHATROW_DISPOSITION = 4, CHATROW_NAME = 8 };

// the numbers of the table's columns
// GLOBAL: AOA_2_8_0 0x5E2E70
static int s_iSenderField;
// GLOBAL: AOA_2_8_0 0x5E2E74
static int s_iMsgField;
// GLOBAL: AOA_2_8_0 0x5E2E78
static int s_iDispositionField;
// GLOBAL: AOA_2_8_0 0x5E2E7C
static int s_iTeamField;

// SYNTHETIC: AOA_2_8_0 0x422500
// $E
// SYNTHETIC: AOA_2_8_0 0x422550
// $E
// GLOBAL: AOA_2_8_0 0x5E2E80
static CStr s_acImageNames[2] = {"comm0000.tga", "commanm1.tga"};

// FUNCTION: AOA_2_8_0 0x422570
// ??0CGfxChatWin@@QAE@XZ
CGfxChatWin::CGfxChatWin() {
  m_iUnused = 0;
  m_bUnusedA = false;
  m_bUnusedB = true;
  m_bUnusedC = true;
  m_cPrivates.SetSimpleCopy(true);
  m_cListeners.SetSimpleCopy(true);
  m_bUnusedOption = true;
  m_bKeepFocus = false;
  m_bUnusedState = false;
  m_bUnusedState2 = false;
  m_iFirstStep = 0;
  m_iLastStep = 0;
  m_dwStepTime = 0u;
  m_bScrollLock = false;
  ClearBackColor();
  SetFont(CHAT_FONT);
  m_sGroundColor.m_sColor.SetRGB(MAINCHAT_GROUND_COLOR);
  m_cPrivates.SetSimpleCopy(true);
  m_cEdits.SetSize(1u);

  m_cTable.SetText("Incoming Message Table");
  AddChild(&m_cTable, true);
  m_cTable.ClearBackColor();
  m_cTable.HideHeader();
  m_cTable.SetDrag(false, false);
  m_cTable.SetSizable(false, false);
  m_cTable.SetCanFocus(false);
  m_cTable.SetFollowLast(true);
  m_cTable.Show();
  m_cTable.SetNotify(this);

  m_iFixedWidth = 0;
  SGfxTableCol* psColumn = m_cTable.AddColumn(CStr("Name"), -1);
  s_iSenderField = psColumn->lColumn;
  psColumn->m_iWidth = GetFont()->m_iWidth * NAME_COL_CHARS;
  m_iFixedWidth += psColumn->m_iWidth;
  psColumn->m_bHover = true;
  psColumn = m_cTable.AddColumn(CStr("Disposition"), -1);
  s_iDispositionField = psColumn->lColumn;
  psColumn->m_iWidth = GetFont()->m_iWidth + DISPOSITION_COL_MARGIN;
  m_iFixedWidth += psColumn->m_iWidth;
  psColumn->m_bHidden = true;
  psColumn = m_cTable.AddColumn(CStr("GroupID"), -1);
  psColumn->m_bHover = true;
  s_iTeamField = psColumn->lColumn;
  psColumn->m_iWidth = GetFont()->m_iWidth + TEAM_COL_MARGIN;
  m_iFixedWidth += psColumn->m_iWidth;
  psColumn = m_cTable.AddColumn(CStr("Messages"), -1);
  s_iMsgField = psColumn->lColumn;

  m_bEditable = true;
  CGfxTxtWin* pcEdit;
  m_cEdits[EDIT_COMMANDS] = pcEdit = new CGfxTxtWin(CStr("Commands"));
  AddChild(m_cEdits[EDIT_COMMANDS], true);
  pcEdit->m_bDragX = false;
  pcEdit->m_bDragY = false;
  pcEdit->m_bSizeX = false;
  pcEdit->m_bSizeY = false;
  pcEdit->SetPadding(1, 0);
  pcEdit->SetBackColor(SGfxColor(MAINCHAT_EDIT_BACK_COLOR));
  pcEdit->m_bShowCursor = true;
  pcEdit->m_bUnusedFlag = false;
  pcEdit->m_bShowTail = true;
  pcEdit->m_bFollowLast = true;
  pcEdit->m_uMaxRows = EDIT_ROWS;
  pcEdit->m_bRedrawOnFocus = false;
  pcEdit->m_bEditable = true;
  pcEdit->SetNotify(this);
  m_iLines = 0;

  m_cImages.SetSize(sizeof(s_acImageNames) / sizeof(s_acImageNames[0]));
  int iImages = m_cImages.GetCount();
  for (int i = 0; i < iImages; i++) m_cImages[i] = new CDxSurface;

  AddChild(&m_cTable.m_cSlider, false);
  m_cTable.m_cSlider.SetUpSize(SLIDER_BTN_HEIGHT);
  m_cTable.m_cSlider.SetDownSize(SLIDER_BTN_HEIGHT);
  m_cTable.m_cSlider.SetVisibleParts(true, true, true);
  m_cTable.m_cSlider.SetHasHover(true);
  m_sBarColor.m_sColor.SetRGB(MAINCHAT_BAR_COLOR);
  m_sBarDark.m_sColor.SetRGB(BAR_DARK_COLOR);
  m_sBarLight.m_sColor.SetRGB(BAR_LIGHT_COLOR);
  m_sBarEdge.m_sColor.SetRGB(BAR_EDGE_COLOR);
  m_cLog.SetFlags(LOG_OVERWRITE | LOG_NEWHEADER);
}

// SYNTHETIC: AOA_2_8_0 0x422C00
// ??_GCGfxChatWin@@UAEPAXI@Z

// FUNCTION: AOA_2_8_0 0x422C20
// ??1CGfxChatWin@@UAE@XZ
CGfxChatWin::~CGfxChatWin() {
  int iImages = m_cImages.GetCount();
  for (int i = 0; i < iImages; i++) {
    SAFE_DELETE(m_cImages[i]);
  }
}

// FUNCTION: AOA_2_8_0 0x422DA0
// ?AddListener@CGfxChatWin@@QAEXPAVIChatLineNotify@@@Z
void CGfxChatWin::AddListener(IChatLineNotify* pcListener) {
  for (unsigned int i = 0u; i < m_cListeners.GetCount(); i++)
    if (m_cListeners[i] == pcListener) return;
  m_cListeners.Add(pcListener);
}

// FUNCTION: AOA_2_8_0 0x422ED0
// ?ToggleFocus@CGfxChatWin@@UAEXXZ
void CGfxChatWin::ToggleFocus() {
  for (unsigned int i = 0u; i < m_cPrivates.GetCount(); i++) {
    if (m_cPrivates[i]->m_bFocused) {
      m_cPrivates[i]->Unfocus(true);
      return;
    }
  }
  CGfxWinBase::ToggleFocus();
}

// Shows the window of a private chat: the one with the same partners, else one
// with the same name, else one not in use, else a new one. pcTarget may be
// NULL.
// FUNCTION: AOA_2_8_0 0x422F10
// ?OpenPrivate@CGfxChatWin@@QAEPAVCPrivateChatWin@@PBD_NPAVCTargetFilter@@@Z
CPrivateChatWin* CGfxChatWin::OpenPrivate(const char* pcName, bool bShowList,
                                          CTargetFilter* pcTarget) {
  CPrivateChatWin* pcWin = NULL;
  if (pcTarget) {
    for (unsigned int i = 0u; i < m_cPrivates.GetCount(); i++)
      if (m_cPrivates[i]->m_cTarget.IsSame(pcTarget, FILTER_ANYTHING)) {
        pcWin = m_cPrivates[i];
        break;
      }
    if (!pcWin) pcWin = FindBest(pcTarget, false);
  }
  if (!pcWin) {
    // one called so, or one that is not in use
    for (unsigned int i = 0u; i < m_cPrivates.GetCount(); i++) {
      CPrivateChatWin* pcTest = m_cPrivates[i];
      bool bSame = pcTest->m_cText == pcName;
      if ((!pcTest->IsListShown() && !pcTest->m_bVisible) || bSame) {
        pcWin = pcTest;
        if (!bSame) pcWin->Clear();
        break;
      }
    }
    if (!pcWin) {
      pcWin = new CPrivateChatWin;
      m_pcWinMgr->Add(pcWin, true);
      m_cPrivates.Add(pcWin);
      pcWin->SetSending(true);
#line LINE_IN(254, 254, 256)
      AOA_ASSERT(pcWin);
    }
  }
  pcWin->SetText(pcName);
  pcWin->SetNotify(this);
  if (pcTarget) pcWin->m_cTarget = *pcTarget;
  if (bShowList) pcWin->ShowList(true);
  pcWin->Show();
  pcWin->BringToFront();
  pcWin->SetKeepFocus(m_bScrollLock);
  return pcWin;
}

// The private chat window that shares most kinds of partners (players, teams,
// dispositions, squads) with pcTarget; at least one partner has to be the same.
// NULL if there is none.
// FUNCTION: AOA_2_8_0 0x423240
// ?FindBest@CGfxChatWin@@QAEPAVCPrivateChatWin@@PAVCTargetFilter@@_N@Z
CPrivateChatWin* CGfxChatWin::FindBest(CTargetFilter* pcTarget, bool bVisible) {
  CPrivateChatWin* pcBest = NULL;
  int iBest = 0;
  for (unsigned int i = 0u; i < m_cPrivates.GetCount(); i++) {
    int iSame = 0;
    int iNeither = 0;
    CPrivateChatWin* pcWin = m_cPrivates[i];
    if (pcWin->m_bVisible != bVisible) continue;
    if (pcTarget->IsPlayersOn()) {
      if (pcWin->m_cTarget.HasPlayerId(pcTarget->m_cPlayerIds[0u])) iSame++;
    } else if (!pcWin->m_cTarget.IsPlayersOn())
      iNeither++;
    if (pcTarget->IsTeamsOn()) {
      if (pcWin->m_cTarget.HasTeamTag(pcTarget->m_cTeamTags[0u])) iSame++;
    } else if (!pcWin->m_cTarget.IsTeamsOn())
      iNeither++;
    if (pcTarget->IsDispsOn()) {
      if (pcWin->m_cTarget.HasDisp(pcTarget->m_cDisps[0u])) iSame++;
    } else if (!pcWin->m_cTarget.IsDispsOn())
      iNeither++;
    if (pcTarget->IsSquadsOn()) {
      if (pcWin->m_cTarget.HasSquad(pcTarget->m_cSquads[0u].Str())) iSame++;
    } else if (!pcWin->m_cTarget.IsSquadsOn())
      iNeither++;
    if (iSame) {
      int iTotal = iNeither + iSame;
      if (!pcBest || iTotal > iBest) {
        pcBest = pcWin;
        iBest = iTotal;
      }
    }
  }
  return pcBest;
}

// Sends a typed text or runs it as a command, and adds it or the error to the
// list.
// FUNCTION: AOA_2_8_0 0x423390
// ?SendText@CGfxChatWin@@QAEXPAUSChatMsg@@PBD@Z
void CGfxChatWin::SendText(SChatMsg* psMsg, const char* pcText) {
  SChatLine sLine;
  if (g_pcWorld->ProcessUserCommand(pcText, psMsg)) {
    FillLine(&sLine, psMsg, pcText, true);
    if (psMsg->m_cTarget.IsCommandOn())
      AddLine(&sLine, pcText);
    else
      AddLine(&sLine, pcText + psMsg->m_iTextStart);
  } else {
    sLine.m_cName.Set("-(Error)");
    sLine.m_sColor.SetRGB(ERROR_COLOR);
    if (psMsg->m_cTarget.IsAllOn())
      AddLine(&sLine, "-Invalid message-");
    else if (psMsg->m_cTarget.IsPlayersOn())
      AddLine(&sLine, "-Unrecognized player name-");
    else if (psMsg->m_cTarget.IsCommandOn())
      AddLine(&sLine, "-Invalid command-");
    else if (psMsg->m_cTarget.IsDispsOn())
      AddLine(&sLine, "-No players of matching disposition(s)-");
    else if (psMsg->m_cTarget.IsSquadsOn())
      AddLine(&sLine, "-Unrecognized squad name-");
    else {
      CStr cError;
      cError.Format("-%s-", psMsg->m_cError.Str());
      AddLine(&sLine, cError.m_pcStr);
    }
  }
  for (unsigned int i = 0u; i < m_cListeners.GetCount(); i++)
    m_cListeners[i]->OnChatLine(&sLine, pcText);
}

// FUNCTION: AOA_2_8_0 0x4235C0
// ??1SChatLine@@QAE@XZ

// FUNCTION: AOA_2_8_0 0x423620
// ?Receive@CGfxChatWin@@QAEXKPAUSChatMsg@@PBD@Z
void CGfxChatWin::Receive(DWORD dwFrom, SChatMsg* psMsg, const char* pcText) {
  SChatLine sLine;
  sLine.m_dwFrom = dwFrom;
  FillLine(&sLine, psMsg, pcText, false);
  AddLine(&sLine, pcText);
  for (unsigned int i = 0u; i < m_cListeners.GetCount(); i++)
    m_cListeners[i]->OnChatLine(&sLine, pcText);

  CPrivateChatWin* pcWin = FindBest(&psMsg->m_cTarget, true);
  if (psMsg->m_cTarget.IsSystemOn()) {
    if (!IsVisible()) ShowSceneMessage(SYSTEM_MESSAGE_TEXT);
  } else {
    // the sender of a line in no window, or in another than the last, is
    // the one that ReplyToLast answers
    bool bElsewhere = true;
    if (pcWin) {
      if (pcWin->GetText() == m_cLastWin && pcWin->IsVisible())
        bElsewhere = false;
      pcWin->AddLine(&sLine, pcText);
    }
    if (bElsewhere && !psMsg->m_cTarget.IsAllOn()) {
      CPlayer* pcSender = g_pcWorld->FindSelfByNetId(dwFrom);
      if (pcSender) m_cLastSender = pcSender->m_szName;
    }
  }
}

// Finds the name, color and letter of a line from whom it was sent to; without
// a sender it is one of our own, and the name says to whom.
// FUNCTION: AOA_2_8_0 0x423820
// ?FillLine@CGfxChatWin@@QAEXPAUSChatLine@@PAUSChatMsg@@PBD_N@Z
void CGfxChatWin::FillLine(SChatLine* psRet, SChatMsg* psMsg,
                           const char* pcText, bool bSent) {
#line LINE_IN(470, 470, 472)
  AOA_ASSERT(psRet);
  psRet->m_dwDisposition = 0u;
  CPlayer* pcSender = g_pcWorld->FindSelfByNetId(psRet->m_dwFrom);
  DWORD dwFrom = psRet->m_dwFrom;
  if (pcSender) psRet->m_dwDisposition = pcSender->m_iDisposition;
  psRet->m_sColor.SetRGB(DEFAULT_COLOR);
  if (psMsg->m_cTarget.IsAllOn()) {
    if (dwFrom && psRet->m_dwDisposition)
      psRet->m_sColor = g_cDispMgr.m_cInfos[psRet->m_dwDisposition]
                            .m_asColors[DISPCOLOR_PLAIN]
                            .m_sColor;
    else
      psRet->m_cName.Set("-");
  } else if (psMsg->m_cTarget.IsCommandOn()) {
    psRet->m_sColor.SetRGB(COMMAND_COLOR);
    if (!dwFrom) psRet->m_cName.Set("-(Command)");
  } else if (psMsg->m_cTarget.HasConditions(GROUP_CONDITIONS)) {
    if (!dwFrom) psRet->m_cName.Set("-(Group)");
    psRet->m_cDisp.Set("G");
  } else if (psMsg->m_cTarget.IsStationOn()) {
    psRet->m_sColor.Set(STATION_COLOR);
    psRet->m_cName.Format("-S(%s)", psMsg->m_cTarget.m_cStationFrom.Str());
  } else if (psMsg->m_cTarget.IsDispsOn()) {
    if (!dwFrom) {
      psRet->m_sColor.SetRGB(SENT_COLOR);
      if (psMsg->m_iTargets > 1) {
        psRet->m_cName.Set("-(");
        for (unsigned int i = 0u; i < psMsg->m_cTarget.m_cDisps.GetCount(); i++)
          psRet->m_cName +=
              g_cDispMgr.m_cInfos[psMsg->m_cTarget.m_cDisps[i]].m_acKey[0];
        psRet->m_cName += ')';
      } else
        psRet->m_cName.Format(
            "-(%s)",
            g_cDispMgr.m_cInfos[psMsg->m_cTarget.m_cDisps[0u]].m_cName.Str());
    }
    psRet->m_cDisp.Set(
        g_cDispMgr.m_cInfos[psMsg->m_cTarget.m_cDisps[0u]].m_acKey);
  } else if (psMsg->m_cTarget.IsPlayersOn()) {
    if (!dwFrom) {
      psRet->m_sColor.SetRGB(SENT_COLOR);
      if (psMsg->m_iTargets <= 1) {
        CPlayer* pcTo =
            g_pcWorld->FindSelfByNetId(psMsg->m_cTarget.m_cPlayerIds[0u]);
        if (pcTo) psRet->m_cName.Format("-(%s)", pcTo->m_szName);
      } else
        psRet->m_cName.Format("-(Group)", psMsg->m_cToName.Str());
    } else
      psRet->m_sColor.SetRGB(PRIVATE_COLOR);
    if (psRet->m_dwDisposition)
      psRet->m_cDisp.Set(g_cDispMgr.m_cInfos[psRet->m_dwDisposition].m_acKey);
    else
      psRet->m_cDisp.Set("P");
  } else if (psMsg->m_cTarget.IsTeamsOn()) {
    if (!dwFrom) {
      psRet->m_sColor.SetRGB(SENT_COLOR);
      psRet->m_cName.Format(
          "-(Team %s)",
          g_pcWorld->GetTeamByTeamTag(psMsg->m_cTarget.m_cTeamTags[0u])
              ->m_szName);
    } else
      psRet->m_sColor.SetRGB(PRIVATE_COLOR);
    psRet->m_cDisp.Set("T");
  } else if (psMsg->m_cTarget.IsSquadsOn()) {
    if (!dwFrom) {
      psRet->m_sColor.SetRGB(SQUAD_SENT_COLOR);
      psRet->m_cName.Format("-(%s)", psMsg->m_cToName.Str());
    } else
      psRet->m_sColor.SetRGB(SQUAD_COLOR);
    psRet->m_cDisp.Set("Q");
  }
  if (psMsg->m_cTarget.IsSystemOn()) {
    psRet->m_sColor.SetRGB(SYSTEM_COLOR);
    psRet->m_cName.Set("System");
    psRet->m_cDisp.Set("S");
  } else if (psRet->m_cName.IsEmpty() && pcSender)
    psRet->m_cName.Set(pcSender->m_szName);
}

// FUNCTION: AOA_2_8_0 0x423CC0
// ?OnSend@CGfxChatWin@@UAEXPAVCTargetFilter@@PAVCStr@@@Z
void CGfxChatWin::OnSend(CTargetFilter* pcTarget, CStr* pcText) {
  SChatMsg sMsg;
  sMsg.m_cTarget = *pcTarget;
  SendText(&sMsg, pcText->Str());
}

// FUNCTION: AOA_2_8_0 0x423E20
// ??1SChatMsg@@QAE@XZ

// FUNCTION: AOA_2_8_0 0x423EF0
// ?OnFocus@CGfxChatWin@@UAEXPAVCPrivateChatWin@@_N@Z
void CGfxChatWin::OnFocus(CPrivateChatWin* pcWin, bool bFocused) {
  if (pcWin && bFocused && pcWin->m_iOpenedBy != CHATOPEN_REPLY)
    m_cLastWin = pcWin->m_cText;
}

// FUNCTION: AOA_2_8_0 0x423F30
// ?AddLine@CGfxChatWin@@QAEXPAUSChatLine@@PBD@Z
void CGfxChatWin::AddLine(SChatLine* psLine, const char* pcText) {
  m_cLog.Printf("(%s)[%s] %s", psLine->m_cName.Str(), psLine->m_cDisp.Str(),
                pcText);
  SGfxTableCell* psCell =
      m_cTable.AddRow(0, psLine->m_cName.Str(), psLine->m_dwFrom);
  psCell->m_sColor = psLine->m_sColor;
  int iRow = psCell->lRow;
  DWORD dwFlags = 0u;
  if (psLine->m_dwFrom) dwFlags = CHATROW_NAME;
  if (!psLine->m_cDisp.IsEmpty()) {
    psCell = m_cTable.SetCell(CPrivateChatWin::ceType, iRow,
                              psLine->m_cDisp.Str(), psLine->m_dwDisposition);
    if (psLine->m_dwDisposition) {
      dwFlags |= CHATROW_DISPOSITION;
      psCell->m_sColor = g_cDispMgr.m_cInfos[psLine->m_dwDisposition]
                             .m_asColors[DISPCOLOR_PLAIN]
                             .m_sColor;
    } else
      psCell->m_sColor = psLine->m_sColor;
  }
  psCell = m_cTable.SetCell(CPrivateChatWin::ceMessage, iRow, pcText, 0u);
  psCell->m_sColor = psLine->m_sColor;
  if (dwFlags) m_cTable.SetRowData(iRow, dwFlags);
  m_iLines++;
}

// FUNCTION: AOA_2_8_0 0x424040
// ?OnLine@CGfxChatWin@@UAEXKPAVCStr@@@Z
void CGfxChatWin::OnLine(unsigned long dwTag, CStr* pcText) {
  // a line of nothing but the same letter is not sent
  const char* pc = pcText->Str();
  char cFirst = *pc;
  bool bSend = false;
  while (*pc) {
    if (*pc != cFirst) {
      bSend = true;
      break;
    }
    pc++;
  }
  if (!bSend && pcText->m_uLength < SHORT_TEXT && cFirst != ' ') bSend = false;
  if (dwTag == m_cEdits[EDIT_COMMANDS]->GetTag()) {
    if (bSend) {
      SChatMsg sMsg;
      SendText(&sMsg, pcText->Str());
    }
    if (!m_bScrollLock) Unfocus(true);
  }
}

// A double click on a sender's name or disposition opens a private chat with
// them.
// FUNCTION: AOA_2_8_0 0x424220
// ?OnClick@CGfxChatWin@@UAEXKHHPAVCGameWndMgr@@@Z
void CGfxChatWin::OnClick(unsigned long dwTag, int iColumn, int iRow,
                          CGameWndMgr* pcMouse) {
  if (dwTag == m_cTable.GetTag() && pcMouse->IsHeld(MOUSE_HELD_DOUBLE) &&
      pcMouse->m_sLeft.m_bPressed) {
    DWORD dwFlags = m_cTable.GetRowData(iRow);
    CTargetFilter cTarget;
    CStr cName;
    if (iColumn == CPrivateChatWin::ceName) {
      if (dwFlags & CHATROW_NAME) {
        SGfxTableCell* psItem = m_cTable.CellAt(CPrivateChatWin::ceName, iRow);
#line LINE_IN(712, 712, 714)
        AOA_ASSERT(psItem);
        cTarget.AddPlayerId(psItem->m_dwData);
        cName = psItem->m_cText;
      }
    } else if (iColumn == CPrivateChatWin::ceType) {
      if (dwFlags & CHATROW_DISPOSITION) {
        SGfxTableCell* psItem = m_cTable.CellAt(CPrivateChatWin::ceType, iRow);
        DWORD dwDisp = psItem->m_dwData;
        if (dwDisp) {
          cTarget.AddDisp((EDisposition)dwDisp);
          cName.Format("Disp-%c", g_cDispMgr.m_cInfos[dwDisp].m_acKey[0]);
        }
      }
    }
    if (cTarget.m_dwFlags) {
      CPrivateChatWin* pcWin = OpenPrivate(cName.GetBuffer(), false, &cTarget);
      pcWin->m_iOpenedBy = CHATOPEN_CLICK;
      if (m_cLastSender == cName) m_cLastSender.Empty();
      pcWin->Focus();
      pcWin->Place(pcMouse);
    }
  }
}

// Draws the frame; after a change of the focus its lower edge opens or closes
// in steps, one part of the picture for each.
// FUNCTION: AOA_2_8_0 0x4244E0
// ?DrawBackground@CGfxChatWin@@UAE_NXZ
bool CGfxChatWin::DrawBackground() {
  CDxSurface* pcTop = m_cImages.GetList()[CHATPIC_FRAME];
  CDxSurface* pcBottom = m_cImages.GetList()[CHATPIC_BOTTOM_STEPS];
  int iStep;
  if (m_bFocused) {
    DWORD dwTime = g_pcTime->m_dwNow - m_dwFocusAt;
    iStep = dwTime / m_dwStepTime;
  } else {
    DWORD dwTime = g_pcTime->m_dwNow - m_dwBlurAt;
    iStep = m_iLastStep - dwTime / m_dwStepTime;
  }
  if (iStep > m_iLastStep) iStep = m_iLastStep;
  if (iStep < m_iFirstStep) iStep = m_iFirstStep;

  m_pcSurface->FillArea(0);
  if (m_bFocused) {
    m_cTable.m_cSlider.Show();
    m_cTable.SetBackColor(m_sGroundColor.m_sColor);
    m_pcSurface->Fill(&m_rcGround, m_sGroundColor.m_dwPacked);
  } else {
    m_cTable.m_cSlider.Hide();
    m_cTable.ClearBackColor();
    m_pcSurface->FillArea(0);
  }

  if (pcTop->m_bAllocated && iStep >= m_iFirstStep && iStep <= m_iLastStep) {
    POINT pt;
    pt.x = 0;
    pt.y = 0;
    pcTop->Blit(m_pcSurface, &pt, &m_rcTopLeft);
    pt.x = m_rcFrame.right - m_rcTopRight.GetRange();
    pt.y = 0;
    pcTop->Blit(m_pcSurface, &pt, &m_rcTopRight);
    m_rcBottomLeft.SetPos(m_rcBottomLeft.left,
                          m_rcBottomLeft.GetHeight() * iStep);
    m_rcBottomRight.SetPos(m_rcBottomRight.left,
                           m_rcBottomRight.GetHeight() * iStep);
    int iHeight = m_rcBottomLeft.GetHeight();
    int iY = m_rcFrame.bottom - iHeight;
    pt.x = 0;
    pt.y = iY;
    pcBottom->Blit(m_pcSurface, &pt, &m_rcBottomLeft);
    pt.x = m_rcFrame.right - m_rcBottomRight.GetRange();
    pt.y = iY;
    pcBottom->Blit(m_pcSurface, &pt, &m_rcBottomRight);

    // the edges between the corners go on with the last pixels of the corners
    int i;
    int iLen = m_rcBottom.top - m_rcTop.bottom - 1;
    int iPos = m_rcTop.bottom + 1;
    for (i = 0; i < EDGE_LEFT_WIDTH; i++)
      m_pcSurface->DrawVLine(i, iPos, iLen, m_pcSurface->GetPixel(i, iPos - 1));
    i = m_rcFrame.right - MAINCHAT_EDGE_RIGHT_WIDTH;
    int iEnd = i + MAINCHAT_EDGE_RIGHT_WIDTH;
    for (; i < iEnd; i++)
      m_pcSurface->DrawVLine(i, iPos, iLen, m_pcSurface->GetPixel(i, iPos - 1));
    iLen = m_rcWin.GetWidth() - pcTop->GetSurfWidth();
    if (iLen > 0) {
      for (i = m_rcTop.top + 1; i <= m_rcTop.bottom; i++) {
        iPos = m_rcTopLeft.right + 1;
        m_pcSurface->DrawHLine(iPos, i, iLen,
                               m_pcSurface->GetPixel(iPos - 1, i));
      }
      for (i = m_rcBottom.top + 1; i <= m_rcBottom.bottom; i++) {
        iPos = m_rcBottomLeft.right + 1;
        m_pcSurface->DrawHLine(iPos, i, iLen,
                               m_pcSurface->GetPixel(iPos - 1, i));
      }
    }
  }

  if (m_bFocused) {
    if (iStep >= m_iLastStep) {
      m_cEdits[EDIT_COMMANDS]->Focus();
      return true;
    }
  } else if (iStep <= m_iFirstStep)
    return true;
  return false;
}

bool CGfxChatWin::DrawContent() {
  m_bDirty = false;
  return true;
}

// Starts the chat log and loads the pictures of the frame from hud.aoa; the
// parts of the window lie where they are in the picture.
// FUNCTION: AOA_2_8_0 0x424890
// ?SetGfxEngine@CGfxChatWin@@UAEXPAX@Z
void CGfxChatWin::SetGfxEngine(void* pcGfxEngine) {
  if (m_pcGfxEngine) return;
  CGfxWinBase::SetGfxEngine(pcGfxEngine);
  if (!g_cLoginInfo.m_cName.IsEmpty())
    m_cLog.RotateLogs("chatlog", g_cLoginInfo.GetName(), LOG_FILES);
  m_iFirstStep = 0;
  m_iLastStep = FOCUS_STEPS;
  m_dwStepTime = FOCUS_STEP_TIME;

  CStr cFile("hud.aoa");
  CDataHandler cData(cFile.m_pcStr, 0);
  if (!cData.IsValid()) {
    g_cLog.Printf("ERROR[%s]: unable to locate <%s>", __FILE__, cFile.Str());
    return;
  }
  char* pcData = cData.GetEntry(s_acImageNames[CHATPIC_FRAME].Str(), NULL);
  if (!pcData) {
    g_cLog.Printf("ERROR[%s]: unable to locate [%s] from [%s]", __FILE__,
                  s_acImageNames[CHATPIC_FRAME].Str(), cFile.Str());
    return;
  }
  CDxSurface* pcSurface = m_cImages[CHATPIC_FRAME];
  pcSurface->SetName(cFile.m_pcStr);
  bool bLoaded = pcSurface->LoadFile(pcData, true, false);
  delete pcData;
  if (!bLoaded) {
    g_cLog.Printf("ERROR[%s]: unable to create comm win frame", __FILE__);
    pcSurface->Free();
    return;
  }
  SetSize(pcSurface->GetSurfWidth(), pcSurface->GetSurfHeight(), true);
  pcSurface->SetTransparencyColor(0u, 0u, 0);
  m_rcTop.SetPos(0, 0);
  m_rcTop.SetSize(pcSurface->m_dwSurfWidth, MAINCHAT_PIC_TOP_HEIGHT);
  m_rcTopLeft = m_rcTop;
  m_rcTopLeft.right = PIC_LEFT_PART;
  m_rcTopRight = m_rcTop;
  m_rcTopRight.left = m_rcTopLeft.right + 1;
  m_rcBottom.SetPos(0, PIC_BOTTOM_TOP);
  m_rcBottom.SetSize(pcSurface->GetSurfWidth(), MAINCHAT_PIC_BOTTOM_HEIGHT);
  m_rcBottomLeft.SetPos(0, 0);
  m_rcBottomLeft.right = m_rcBottomLeft.left + pcSurface->GetSurfWidth() - 1u;
  m_rcBottomLeft.bottom = m_rcBottomLeft.top + MAINCHAT_PIC_BOTTOM_HEIGHT - 1;
  m_rcBottomRight = m_rcBottomLeft;
  m_rcBottomLeft.right = PIC_LEFT_PART;
  m_rcBottomRight.left = m_rcBottomLeft.right + 1;
  m_rcSlider.SetPos(SLIDER_POS);
  m_rcSlider.SetSize(SLIDER_SIZE);
  m_rcTable.SetPos(TABLE_POS);
  m_rcTable.SetSize(MAINCHAT_TABLE_SIZE);
  m_rcEdit.SetPos(EDIT_POS);
  m_rcEdit.SetSize(EDIT_SIZE);
  m_rcGround.SetPos(MAINCHAT_GROUND_POS);
  m_rcGround.SetSize(MAINCHAT_GROUND_SIZE);

  pcData = cData.GetEntry(s_acImageNames[CHATPIC_BOTTOM_STEPS].Str(), NULL);
  if (!pcData) {
    g_cLog.Printf("ERROR[%s]: unable to locate [%s] from [%s]", __FILE__,
                  s_acImageNames[CHATPIC_BOTTOM_STEPS].Str(), cFile.Str());
    return;
  }
  pcSurface = m_cImages.m_pacList[CHATPIC_BOTTOM_STEPS];
  pcSurface->SetName(s_acImageNames[CHATPIC_BOTTOM_STEPS].Str());
  bLoaded = pcSurface->LoadFile(pcData, true, false);
  delete pcData;
  pcSurface->SetTransparencyColor(0u, 0u, 0);
  if (!bLoaded) {
    g_cLog.Printf("ERROR[%s]: unable to create comm win frame", __FILE__);
    pcSurface->Free();
    return;
  }
}

// FUNCTION: AOA_2_8_0 0x424F20
// ?SetSurface@CGfxChatWin@@UAEXK@Z
void CGfxChatWin::SetSurface(unsigned long dwSurface) {
  CDxSurface* pcSurface = (CDxSurface*)dwSurface;
  CGfxWinBase::SetSurface(dwSurface);
  pcSurface->PackColor(&m_sBarColor);
  pcSurface->PackColor(&m_sBarDark);
  pcSurface->PackColor(&m_sBarLight);
  pcSurface->PackColor(&m_sBarEdge);
  pcSurface->PackColor(&m_sGroundColor);
}

// Moves and stretches the parts of the window by the change of its size. It
// never gets smaller than the picture of its frame.
// FUNCTION: AOA_2_8_0 0x425260
// ?SetSize@CGfxChatWin@@UAE_NHH_N@Z
bool CGfxChatWin::SetSize(int iWidth, int iHeight, bool bForce) {
  if (m_cImages[CHATPIC_FRAME] && m_cImages[CHATPIC_FRAME]->m_bAllocated) {
    if (iWidth < (int)m_cImages[CHATPIC_FRAME]->m_dwSurfWidth)
      iWidth = m_cImages[CHATPIC_FRAME]->m_dwSurfWidth;
    if (iHeight < (int)m_cImages[CHATPIC_FRAME]->m_dwSurfHeight)
      iHeight = m_cImages[CHATPIC_FRAME]->m_dwSurfHeight;
  }
  int iOldWidth = m_rcWin.GetWidth();
  int iOldHeight = m_rcWin.GetHeight();
  if (!CGfxWinBase::SetSize(iWidth, iHeight, bForce)) return false;
  if (m_cImages[CHATPIC_FRAME]->m_bAllocated) {
    int iWider = m_rcWin.GetWidth() - iOldWidth;
    int iTaller = m_rcWin.GetHeight() - iOldHeight;
    m_rcTop.right += iWider;
    m_rcBottom.right += iWider;
    m_rcBottom.Offset(0, iTaller);
    m_rcSlider.Offset(iWider, 0);
    m_rcSlider.bottom += iTaller;
    m_rcRight.Offset(iWider, 0);
    m_rcRight.bottom += iTaller;
    m_rcTable.right += iWider;
    m_rcTable.bottom += iTaller;
    m_rcEdit.right += iWider;
    m_rcEdit.Offset(0, iTaller);
    m_rcGround.right += iWider;
    m_rcGround.bottom += iTaller;
    CGfxSlider& rcSlider = m_cTable.m_cSlider;
    rcSlider.SetRect(&m_rcSlider);
  }
  m_cTable.SetRect(&m_rcTable);
  SGfxTableCol* psColumn = m_cTable.GetColumn("Messages");
  int iTextWidth = m_cTable.m_rcClient.GetWidth() - m_iFixedWidth;
  m_cTable.SetColumnWidth(psColumn->lColumn, iTextWidth);
  CGfxTxtWin* pcEdit = m_cEdits[EDIT_COMMANDS];
  pcEdit->SetWinPos(m_rcEdit.left - m_sBorder.left,
                    m_rcEdit.top - m_sBorder.top, true);
  pcEdit->SetSize(m_rcEdit.GetWidth(), m_rcEdit.GetHeight(), true);
  pcEdit->SetCursorStyle(TXTCURSOR_ARROW);
  return true;
}

// FUNCTION: AOA_2_8_0 0x425520
// ?AddChar@CGfxChatWin@@UAEXD@Z
void CGfxChatWin::AddChar(char c) { m_cEdits[EDIT_COMMANDS]->AddChar(c); }

// Takes the keys of a frame: typed characters go to the command line if it
// doesn't have the focus itself. Returns true if the key was for the window.
// FUNCTION: AOA_2_8_0 0x425540
// ?SetKeyMgr@CGfxChatWin@@UAE_NPAVCKeyMgr@@@Z
bool CGfxChatWin::SetKeyMgr(CKeyMgr* pcKeyMgr) {
#line LINE_IN(1039, 1039, 1041)
  AOA_ASSERT(pcKeyMgr);
  bool bRet = false;
  if (pcKeyMgr->m_cTypedChar && m_bFocused &&
      !m_cEdits[EDIT_COMMANDS]->m_bFocused) {
    m_cEdits[EDIT_COMMANDS]->AddChar(pcKeyMgr->m_cTypedChar);
    bRet = true;
  }
  if (pcKeyMgr->m_bKeyDown) {
    if ((pcKeyMgr->m_byModifiers & KEYMOD_ALT) &&
        g_pcWorld->GetSelf()->IsOnline()) {
      // short cuts for the commands of a super moderator
      if (g_pcWorld->GetSelf()->m_psPlayer->m_dwAccess == ACCESS_SUPERMOD) {
        const char* pcLast =
            m_cEdits[EDIT_COMMANDS]->GetLastRowText()->GetBuffer();
        bool bEmpty = pcLast ? *pcLast == 0 : true;
        bRet = true;
        switch (pcKeyMgr->m_byLastChar) {
          case 'B':
            Printf("@remotepassword ");
            break;
          case 'G':
            Printf("@setgfx ");
            break;
          case 'R':
            if (bEmpty)
              Printf("@resetship ");
            else
              Printf("resetship ");
            break;
          case 'S':
            if (bEmpty)
              Printf("@setship ");
            else
              Printf("setship ");
            break;
          case 'P':
            if (bEmpty)
              Printf("@setpos ");
            else
              Printf("setpos ");
            break;
          case 'T':
            Printf("@team");
            break;
          default:
            bRet = false;
            break;
        }
      }
    } else if (!pcKeyMgr->m_byModifiers ||
               (pcKeyMgr->m_byModifiers & ~KEYMOD_EXTENDED) == KEYMOD_SHIFT) {
      bRet = true;
      switch (pcKeyMgr->m_byLastChar) {
        case VK_BACK:
        case VK_RETURN:
        case VK_SPACE:
          break;
        case VK_ESCAPE:
        case VK_SCROLL:
          bRet = false;
          break;
        default:
          bRet = !m_cEdits[EDIT_COMMANDS]->m_bFocused;
          break;
      }
    }
  }
  bRet |= !pcKeyMgr->m_bKeyDown;
  return CGfxWinBase::SetKeyMgr(pcKeyMgr) | bRet;
}

// FUNCTION: AOA_2_8_0 0x425830
// ?Printf@CGfxChatWin@@UAAXPBDZZ
void CGfxChatWin::Printf(const char* pcFormat, ...) {
  if (strlen(pcFormat) == 1u) {
    AddChar(*pcFormat);
    return;
  }
  CStr cText(PRINT_MAX, CStr::RAW_BUFFER);
  va_list pArgs;
  va_start(pArgs, pcFormat);
  vsprintf(cText.m_pcStr, pcFormat, pArgs);
  va_end(pArgs);
  cText.UpdateLength();
  m_cEdits[EDIT_COMMANDS]->Printf(cText.m_pcStr);
}

// FUNCTION: AOA_2_8_0 0x425910
// ?Focus@CGfxChatWin@@UAEXXZ
void CGfxChatWin::Focus() {
  BringToFront();
  CGfxWinBase::Focus();
}

// FUNCTION: AOA_2_8_0 0x425930
// ?Unfocus@CGfxChatWin@@UAEX_N@Z
void CGfxChatWin::Unfocus(bool bChildOnly) {
  m_cEdits[EDIT_COMMANDS]->Hide();
  CGfxWinBase::Unfocus(bChildOnly);
}

// FUNCTION: AOA_2_8_0 0x425950
// ?ToggleLast@CGfxChatWin@@QAEXXZ
void CGfxChatWin::ToggleLast() {
  for (unsigned int i = 0u; i < m_cPrivates.GetCount(); i++) {
    CPrivateChatWin* pcWin = m_cPrivates[i];
    if (pcWin->m_cText == m_cLastWin) pcWin->ToggleFocus();
  }
}

// Opens the private chat with the last sender, or takes the focus away from it
// if it has it.
// FUNCTION: AOA_2_8_0 0x4259D0
// ?ReplyToLast@CGfxChatWin@@QAEXXZ
void CGfxChatWin::ReplyToLast() {
  if (!m_cLastSender.IsEmpty() && !(m_cLastSender == "---")) {
    CPlayer* pcSender = g_pcWorld->FindSelfByName(m_cLastSender, false);
    if (pcSender) {
      CTargetFilter cTarget;
      cTarget.AddPlayerId(pcSender->m_dwNetId);
      CPrivateChatWin* pcWin =
          OpenPrivate(m_cLastSender.GetBuffer(), false, &cTarget);
      if (pcWin->m_iOpenedBy == CHATOPEN_OTHER)
        pcWin->m_iOpenedBy = CHATOPEN_REPLY;
      if (pcWin->m_bFocused)
        pcWin->Unfocus(true);
      else {
        pcWin->Focus();
        if (pcWin->m_rcWin.left == 0 && pcWin->m_rcWin.top == 0)
          pcWin->SetWinPos(m_rcWin.right + NEXT_WIN_GAP, m_rcWin.top, true);
      }
    }
  }
}

// FUNCTION: AOA_2_8_0 0x425BA0
// ??0CStr@@QAE@ABV0@@Z

// FUNCTION: AOA_2_8_0 0x425BD0
// ?ScrollUp@CGfxChatWin@@UAEXXZ
void CGfxChatWin::ScrollUp() {
  m_cTable.ScrollUp();
  if (m_cTable.m_bScrolled) m_bScrolled = true;
}

// FUNCTION: AOA_2_8_0 0x425C00
// ?ScrollDown@CGfxChatWin@@UAEXXZ
void CGfxChatWin::ScrollDown() {
  m_cTable.ScrollDown();
  if (!m_cTable.m_bScrolled) m_bScrolled = false;
}

// FUNCTION: AOA_2_8_0 0x425C30
// ?ScrollToTop@CGfxChatWin@@UAEXXZ
void CGfxChatWin::ScrollToTop() {
  m_cTable.ScrollToTop();
  if (m_cTable.m_bScrolled) m_bScrolled = true;
}

// FUNCTION: AOA_2_8_0 0x425C60
// ?ScrollToEnd@CGfxChatWin@@UAEXXZ
void CGfxChatWin::ScrollToEnd() {
  m_cTable.ScrollToEnd();
  if (!m_cTable.m_bScrolled) m_bScrolled = false;
}

// FUNCTION: AOA_2_8_0 0x425C90
// ?SetScrollLock@CGfxChatWin@@QAEX_N@Z
void CGfxChatWin::SetScrollLock(bool bOn) {
  m_bScrollLock = bOn;
  int iFocused = -1;
  for (unsigned int i = 0u; i < m_cPrivates.GetCount(); i++) {
    if (iFocused < 0 && m_cPrivates[i]->m_bFocused) iFocused = i;
    m_cPrivates[i]->SetKeepFocus(bOn);
  }
  if (iFocused < 0) KeepFocus(m_bScrollLock);
}

// FUNCTION: AOA_2_8_0 0x425D20
// ?ToggleScrollLock@CGfxChatWin@@QAEXXZ
void CGfxChatWin::ToggleScrollLock() { SetScrollLock(!m_bScrollLock); }

// FUNCTION: AOA_2_8_0 0x425DC0
// ?OnDrawBtnDown@CGfxChatWin@@UAEXKPAVCGfxWinSurface@@PAUSRect@@@Z
void CGfxChatWin::OnDrawBtnDown(unsigned long dwTag, CGfxWinSurface* pcSurface,
                                SRect* prcClient) {
  int iX = prcClient->left + ARROW_MIDDLE;
  if (dwTag == m_cTable.m_cSlider.m_cThumb.GetTag()) return;
  if (dwTag == m_cTable.m_cSlider.m_cUp.GetTag()) {
    int iMid = prcClient->left + ARROW_MIDDLE;
    pcSurface->DrawPixel(iX - 1, prcClient->top + 1, m_sBarDark.m_dwPacked);
    pcSurface->DrawPixel(iX + 1, prcClient->top + 1, m_sBarDark.m_dwPacked);
    pcSurface->DrawPixel(iX, prcClient->top + 1, m_sBarDark.m_dwPacked);
    pcSurface->DrawHLine(iMid - 1, prcClient->top + 2, ARROW_ROW_WIDTH,
                         m_sBarDark.m_dwPacked);
  } else if (dwTag == m_cTable.m_cSlider.m_cDown.GetTag()) {
    int iMid = prcClient->left + ARROW_MIDDLE;
    pcSurface->DrawPixel(iX - 1, prcClient->bottom - 1, m_sBarDark.m_dwPacked);
    pcSurface->DrawPixel(iX + 1, prcClient->bottom - 1, m_sBarDark.m_dwPacked);
    pcSurface->DrawPixel(iX, prcClient->bottom - 1, m_sBarDark.m_dwPacked);
    pcSurface->DrawHLine(iMid - 1, prcClient->bottom - 2, ARROW_ROW_WIDTH,
                         m_sBarDark.m_dwPacked);
  }
}

// Draws the slider's thumb and arrows while the mouse is over them; OnDrawBtnUp
// draws them otherwise.
// FUNCTION: AOA_2_8_0 0x425ED0
// ?OnDrawBtnHover@CGfxChatWin@@UAEXKPAVCGfxWinSurface@@PAUSRect@@@Z
void CGfxChatWin::OnDrawBtnHover(unsigned long dwTag, CGfxWinSurface* pcSurface,
                                 SRect* prcClient) {
  int iX = prcClient->left + ARROW_MIDDLE;
  if (dwTag == m_cTable.m_cSlider.m_cThumb.GetTag()) {
    int iLen = prcClient->bottom - prcClient->top + 1;
    pcSurface->DrawHLine(iX - 1, prcClient->top, ARROW_ROW_WIDTH,
                         m_sBarEdge.m_dwPacked);
    pcSurface->DrawHLine(iX - 1, prcClient->bottom, ARROW_ROW_WIDTH,
                         m_sBarEdge.m_dwPacked);
    iLen -= 2;
    pcSurface->DrawVLine(iX - 1, prcClient->top + 1, iLen,
                         m_sBarLight.m_dwPacked);
    pcSurface->DrawVLine(iX + 1, prcClient->top + 1, iLen,
                         m_sBarLight.m_dwPacked);
    pcSurface->DrawVLine(iX, prcClient->top + 1, iLen, m_sBarLight.m_dwPacked);
  } else if (dwTag == m_cTable.m_cSlider.m_cUp.GetTag()) {
    int iMid = prcClient->left + ARROW_MIDDLE;
    pcSurface->DrawPixel(iX - 1, prcClient->top + 1, m_sBarColor.m_dwPacked);
    pcSurface->DrawPixel(iX + 1, prcClient->top + 1, m_sBarColor.m_dwPacked);
    pcSurface->DrawPixel(iX, prcClient->top + 1, m_sBarLight.m_dwPacked);
    pcSurface->DrawHLine(iMid - 1, prcClient->top + 2, ARROW_ROW_WIDTH,
                         m_sBarLight.m_dwPacked);
  } else if (dwTag == m_cTable.m_cSlider.m_cDown.GetTag()) {
    int iMid = prcClient->left + ARROW_MIDDLE;
    pcSurface->DrawPixel(iX - 1, prcClient->bottom - 1, m_sBarColor.m_dwPacked);
    pcSurface->DrawPixel(iX + 1, prcClient->bottom - 1, m_sBarColor.m_dwPacked);
    pcSurface->DrawPixel(iX, prcClient->bottom - 1, m_sBarLight.m_dwPacked);
    pcSurface->DrawHLine(iMid - 1, prcClient->bottom - 2, ARROW_ROW_WIDTH,
                         m_sBarLight.m_dwPacked);
  }
}

// FUNCTION: AOA_2_8_0 0x426080
// ?OnDrawBtnUp@CGfxChatWin@@UAEXKPAVCGfxWinSurface@@PAUSRect@@@Z
void CGfxChatWin::OnDrawBtnUp(unsigned long dwTag, CGfxWinSurface* pcSurface,
                              SRect* prcClient) {
  int iX = prcClient->left + ARROW_MIDDLE;
  if (dwTag == m_cTable.m_cSlider.m_cThumb.GetTag()) {
    int iLen = prcClient->bottom - prcClient->top + 1;
    pcSurface->DrawHLine(iX - 1, prcClient->top, ARROW_ROW_WIDTH,
                         m_sBarEdge.m_dwPacked);
    pcSurface->DrawHLine(iX - 1, prcClient->bottom, ARROW_ROW_WIDTH,
                         m_sBarEdge.m_dwPacked);
    iLen -= 2;
    pcSurface->DrawVLine(iX - 1, prcClient->top + 1, iLen,
                         m_sBarColor.m_dwPacked);
    pcSurface->DrawVLine(iX + 1, prcClient->top + 1, iLen,
                         m_sBarColor.m_dwPacked);
    pcSurface->DrawVLine(iX, prcClient->top + 1, iLen, m_sBarColor.m_dwPacked);
  } else if (dwTag == m_cTable.m_cSlider.m_cUp.GetTag()) {
    int iMid = prcClient->left + ARROW_MIDDLE;
    pcSurface->DrawPixel(iX - 1, prcClient->top + 1, m_sBarDark.m_dwPacked);
    pcSurface->DrawPixel(iX + 1, prcClient->top + 1, m_sBarDark.m_dwPacked);
    pcSurface->DrawPixel(iX, prcClient->top + 1, m_sBarColor.m_dwPacked);
    pcSurface->DrawHLine(iMid - 1, prcClient->top + 2, ARROW_ROW_WIDTH,
                         m_sBarColor.m_dwPacked);
    pcSurface->DrawHLine(iMid - ARROW_BASE_WIDTH / 2, prcClient->bottom,
                         ARROW_BASE_WIDTH, m_sBarColor.m_dwPacked);
  } else if (dwTag == m_cTable.m_cSlider.m_cDown.GetTag()) {
    int iMid = prcClient->left + ARROW_MIDDLE;
    pcSurface->DrawPixel(iX - 1, prcClient->bottom - 1, m_sBarDark.m_dwPacked);
    pcSurface->DrawPixel(iX + 1, prcClient->bottom - 1, m_sBarDark.m_dwPacked);
    pcSurface->DrawPixel(iX, prcClient->bottom - 1, m_sBarColor.m_dwPacked);
    pcSurface->DrawHLine(iMid - 1, prcClient->bottom - 2, ARROW_ROW_WIDTH,
                         m_sBarColor.m_dwPacked);
    pcSurface->DrawHLine(iMid - ARROW_BASE_WIDTH / 2, prcClient->top,
                         ARROW_BASE_WIDTH, m_sBarColor.m_dwPacked);
  }
}

// TEMPLATE: AOA_2_8_0 0x426270
// ?Remove@?$CVarArray@VCStr@@@@QAEXJJ@Z
// FUNCTION: AOA_2_8_0 0x426380
// ??1CTargetFilter@@QAE@XZ

// emitted here from headers
// FUNCTION: AOA_2_8_0 0x465B80
// ?OnClick@IGfxTableNotify@@UAEXKHHPAVCGameWndMgr@@@Z

// only in 2.9.2 at a place of their own
// FUNCTION: AOA_2_9_2 0x420A90
// ?DrawContent@CGfxChatWin@@UAE_NXZ
