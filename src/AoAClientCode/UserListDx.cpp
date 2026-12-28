// The user list of the flight view (original: D:\dv\aoa\src\AoAClientCode\
// UserListDx.cpp, 0x47D6E0-0x483414).
// clang-format off: the order decides how VC6 compiles the file (docs/pch.md)
#if AOA_VERSION < AOA_2_8_2
#include <tchar.h>  // not used here, it only sets the number of declarations (docs/pch.md)
#endif
#if AOA_VERSION == AOA_2_8_2
#include <assert.h>  // not used here, it only sets the number of declarations (docs/pch.md)
#include <process.h>  // not used here, it only sets the number of declarations (docs/pch.md)
#endif
#include "Str.hpp"
#include "WinTypes.hpp"
#include "LogFile.hpp"
#include "WinMgr.hpp"
#include "AoA_DispMgr.hpp"
#include "DataStream.hpp"
#include "UserListDx.hpp"
#include "AoAGame.h"
#include "AoAGfxChatWin.hpp"
#include "GameWndMgr.hpp"
#include "Localization.hpp"
#include "PlayerLoginInfo.hpp"
#include "aoa_sound.hpp"
// clang-format on

#define BODY_TEX_SIZE 128, 16  // of the columns before the first is made
#define COLUMNS_INDENT 3
#define BODY_RIGHT_SPACE 6
#define FRAME_BEVEL 6.0f
// Where the parts lie in the texture of the window: the frame between these
// edges, then place and size of the others.
#define FRAME_TEX_LEFT 100
#define FRAME_TEX_TOP 19
#define FRAME_TEX_RIGHT 127
#define FRAME_TEX_BOTTOM 73
#define SIDE_TEX_TOP 27
#define SIDE_TEX_HEIGHT 38
#define EDGE_TEX_LEFT 108
#define EDGE_TEX_WIDTH 11
#define HEADER_HEIGHT 17
#define HEADER_TEX_STEP 18  // from one header to the next
#define NAME_HEADER_WIDTH 87
#define SCORE_HEADER_WIDTH 44
#define DISPOSITION_HEADER_WIDTH 21
#define TEAM_HEADER_WIDTH 28
#define PING_HEADER_WIDTH 27
#define FPS_HEADER_WIDTH 20
#define SHIELDS_HEADER_WIDTH 27
#define SQUAD_HEADER_WIDTH 64
#define KILLS_HEADER_TEX 0, 144, 51, 17
#define SCORE_HEADER_TOP 18
#define CLOSE_BTN_TEX 0, 179, 19, 15
#define CLOSE_BTN_START 0, 18
#define SIZEBAR_TEX 0, 163, 23, 15  // replaced by the next one
#define SIZEBAR_DRAWN_TEX 106, 19, 119, 22
#define SIZEBAR_START_SIZE 100, 8
#define SLIDER_TEX 34, 163, 5, 20
#define HOVER_CELL_TEX 0, 0, 10, 10
#define COLUMN_BTNS_LEFT 5
#define COLUMN_BTNS_TOP 195
#define COLUMN_BTNS_INDENT 5  // from the columns, in the window
#define COLUMN_BTN_HEIGHT 13
#define KILLS_BTN_WIDTH 16
#define DISPOSITION_BTN_WIDTH 14
#define TEAM_BTN_WIDTH 12
#define PING_BTN_WIDTH 16
#define FPS_BTN_WIDTH 14
#define SHIELDS_BTN_WIDTH 17
#define SQUAD_BTN_WIDTH 17
#define SCORE_BTN_WIDTH 13
#define ANY_BTN_WIDTH 16
#define BTN_OFF_TEX_STEP 17  // so far below lies the button of a hidden column
// of the cell under the cursor, until it is placed
#define HOVER_CELL_RECT 0, 0, 100, 100
#define HOVER_CELL_TEX_RECT 0, 0, 99, 99
#define CHAT_GAP_ABOVE 2  // between the list and a chat window it opens
#define CHAT_GAP_BELOW 20
#define SCREEN_PARTS 3  // a chat window doesn't open in the topmost third
#define PLAYERLIST_CELL_INDENT 5
#define SIZE_BAR_RISE 9  // the invisible bars that show the buttons
#define SIZE_BAR_HEIGHT 20
#define CLOSE_BAR_LEFT 14
#define CLOSE_BAR_TOP -15
#define CLOSE_BAR_SIZE 30, 30
#define COLUMNS_BAR_HEIGHT 35
#define CLOSE_BTN_OUTSIDE 10  // so far beyond the frame
#define PLAYERLIST_CLOSE_BTN_TOP -8
#line 73 "D:\\dv\\aoa\\src\\AoAClientCode\\UserListDx.cpp"
#if AOA_VERSION >= AOA_2_9_2
#line 73 "C:\\dv\\aoa\\src\\AoAClientCode\\UserListDx.cpp"
#endif

void ShowSceneMessage(const char* pcText);  // 0x449CD0 (AoA_Scene.cpp)
#if AOA_VERSION >= AOA_2_9_2
#define TOO_LARGE_TEXT g_pcLocale->GetText(LTEXT_USERLIST_TOO_LARGE)
#define AT_EDGE_TEXT g_pcLocale->GetText(LTEXT_USERLIST_AT_EDGE)
#else
#define TOO_LARGE_TEXT "Unable to reduce User List size (size restriction)."
#define AT_EDGE_TEXT "Unable to increase User List size (too close to edge)."
#endif

// the colors that the parts of the picture are drawn with
#define USERCOLOR_HOVER 0xFFFF00FFu
#define USERCOLOR_CELL_HOVER 0xFF7FC5EDu
#define USERCOLOR_SIZEBAR_HOVER 0xFF7DA0FFu
#define USERCOLOR_SIZEBAR 0xAA7DA0FFu
#define USERCOLOR_SIZEBAR_FIRST 0xFF7DA0E7u
#define USERCOLOR_PLAIN 0xFFFFFFFFu
#define USERCOLOR_HIDDEN 0u

#define USERLIST_VERSION 0x10002u  // of the saved window
#define USERLISTVER_HEIGHT 2u      // minor; the height is saved from it on
#define FRAME_CORNER 16
#define PLAYERLIST_FRAME_BORDER 4
#define FRAME_BACK_CORNERS 8               // two for each corner of the window
#define SLICED_CORNERS (3 * RECT_CORNERS)  // a picture in three parts
#define PLAYERLIST_LINE_HEIGHT 10
#define LINES_AT_FIRST 10
#define LINES_AT_LEAST 3
#define SLIDER_END 6
#define SLIDER_MIDDLE 8
#define SLIDER_HOVER_TEX 11  // so far beside the plain one in the texture
#define TRACK_TOP 17
#define TRACK_BOTTOM 5
#define WHEEL_PART 3  // of the slider's way for one step of the wheel
#define TEXTURE_BITS 32u
#define TEXTURE_ALPHA_BITS 8u
#define USERLIST_BACK_COLOR 0x94181B26u
#define USERNAME_COLOR 0xFF3C7ACEu
#define USERTEXT_COLOR 0xFF796C59u
#define HOVER_TINT 0xFF00FFu
#define USERLIST_FADE_TIME 200u  // how long parts take to come and go, in ms
#define USERLIST_LEAST_SLIDER 20

// FUNCTION: AOA_2_8_0 0x47D6E0
// ??0SUserEntry@@QAE@XZ
SUserEntry::SUserEntry() : m_cChanged(true), m_cRects(true), m_cSegments(true) {
  m_cTexts.SetSize(USERCOL_COUNT);
  m_cChanged.SetSize(USERCOL_COUNT);
  m_cChanged.Fill(1u);
  m_cRects.SetSize(USERCOL_COUNT);
  m_cRects.Fill(0u);
  m_cSegments.SetSize(USERCOL_COUNT);
  m_cSegments.Fill(0u);
  m_iLine = -1;
  m_iSegment = -1;
}

inline int SUserEntry::GetShields() const { return GetShip()->GetShields(); }

// Makes the texts of a line anew. Returns whether the one of uColumn has
// changed.
// FUNCTION: AOA_2_8_0 0x47D820
// ?Update@SUserEntry@@QAE_NI@Z
bool SUserEntry::Update(unsigned int uColumn) {
  if (!GetShip()) return false;
  bool bChanged = false;
  CStr cText;
  CGamePlayer* pPlayer;
  if (GetShip()->IsPlayer())
    pPlayer = ((CPlayer*)m_pcShip)->m_psPlayer;
  else
    pPlayer = NULL;
  for (unsigned int i = 0u; i <= USERCOL_SCORE; i++) {
    const char* pcText;
    switch (i) {
      case USERCOL_NAME:
        pcText = m_pcShip->m_szName;
        break;
      case USERCOL_KILLS:
        if (pPlayer) {
          cText.Format("%d/%d", pPlayer->m_iKills, pPlayer->m_iDeaths);
          pcText = cText;
        } else
          pcText = NULL;
        break;
      case USERCOL_SCORE:
        if (pPlayer) {
          cText.Format("%d", pPlayer->m_lScore);
          pcText = cText;
        } else
          pcText = NULL;
        break;
      case USERCOL_DISPOSITION:
        cText = g_cDispMgr.m_cInfos[m_pcShip->GetDisposition()].m_acKey;
        pcText = cText;
        break;
      case USERCOL_TEAM:
        if (m_pcShip->GetTeam()) {
          pcText = m_pcShip->GetTeam()->m_szName;
          break;
        }
        cText = "---";
        pcText = cText;
        break;
      case USERCOL_PING:
        cText.Format("%d", m_pcShip->GetPingTime());
        pcText = cText;
        break;
      case USERCOL_FPS:
        cText.Format("%d", m_pcShip->GetFps());
        pcText = cText;
        break;
      case USERCOL_SHIELDS:
        cText.Format("%d", GetShields());
        pcText = cText;
        break;
      case USERCOL_SQUAD:
        pcText = m_pcShip->m_cSquadName.Str();
        break;
      default:
        pcText = NULL;
        break;
    }
    if (pcText) {
      CStr& rcText = m_cTexts[i];
      if (strcmp(rcText.Str(), pcText) != 0) {
        rcText.Set(pcText);
        m_cChanged[i] = true;
        if (i == uColumn) bChanged = true;
      }
    }
  }
  return bChanged;
}

// FUNCTION: AOA_2_8_0 0x47DA90
// ??0CUserPanel@@QAE@XZ
CUserPanel::CUserPanel() : CWinBtn(NULL) {
  m_sQuad.m_iVertex = 0;
  m_sQuad.m_dwFadeStart = 0u;
  m_bFading = false;
  m_bFadeOut = TRUE;
}

// FUNCTION: AOA_2_8_0 0x47DAD0
// ??0CUserListDx@@QAE@XZ
CUserListDx::CUserListDx() : CGfxWin(NULL) {
  SetName("DxUserListWin");
  m_bDetails = false;
  m_pc3D = NULL;
  m_pcChatWin = NULL;
  m_uSourceSurfaceID = 0u;
  m_sCorner.Set(FRAME_CORNER, FRAME_CORNER);
  m_iBorder = PLAYERLIST_FRAME_BORDER;
  m_iMarginRight = 0;
  m_iMarginBottom = 0;
  m_cFrameParts.SetSimpleCopy(true);
  m_cBody.SetSimpleCopy(true);
  m_iTopLine = 0;
  m_uSortColumn = USERCOL_TEAM;
  m_iLineHeight = PLAYERLIST_LINE_HEIGHT;
  m_iSliderEnd = SLIDER_END;
  m_iSliderMiddle = SLIDER_MIDDLE;
  m_lBodyHeight = 0;
  m_iHeaderHeight = 0;
  m_iTrackTop = TRACK_TOP;
  m_iTrackBottom = TRACK_BOTTOM;
  m_iTrackLength = 0;
  m_iSliderLength = 0;
  m_cBackground.Setup(VERTEX_SCREEN_COLOR_PICTURE);
  m_cPanelList.Setup(VERTEX_SCREEN_COLOR_PICTURE);
  m_cBackFrame.Setup(VERTEX_SCREEN_COLOR);
  m_iBackFrame = -1;
  m_sColumns.Set(BODY_TEX_SIZE);
  m_iColumnsLeft = m_iBorder + COLUMNS_INDENT;
  m_iHoverSeg = -1;
  m_bShowFps = false;
  m_bShowShields = false;
}

// SYNTHETIC: AOA_2_8_0 0x47DE20
// ??_GCUserListDx@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x47DE40
// ??1CUserListDx@@UAE@XZ
CUserListDx::~CUserListDx() {}

// The members are read through a pointer of their own (the exe's operand order
// shows a second variable).
// FUNCTION: AOA_2_8_0 0x47E040
// ?Setup@CUserListDx@@QAEXXZ
void CUserListDx::Setup() {
  m_cBackground.Empty();
  m_cPanelList.Empty();
  m_iBackFrame = m_cBackFrame.AddFrame(true);
  m_cBackFrame.SetColor(m_iBackFrame, FRAME_BACK_CORNERS, USERLIST_BACK_COLOR);

  // the corners and sides of the frame, the same below it for the columns
  m_cFrameParts.SetSize(USERPART_COUNT);
  int iBorder;
  unsigned int i;
  SUserSize& rsCorner = m_sCorner;
  for (i = 0u; i < USERPART_COUNT; i++) {
    SUserFramePart* psPart = &m_cFrameParts[i];
    switch (i) {
      case USERPART_TOP_LEFT:
        psPart->m_sTex.SetPosSize(FRAME_TEX_LEFT, FRAME_TEX_TOP,
                                  rsCorner.GetWidth(), rsCorner.GetHeight());
        break;
      case USERPART_TOP_RIGHT:
        psPart->m_sTex.SetPosSize(FRAME_TEX_RIGHT - rsCorner.GetWidth(),
                                  FRAME_TEX_TOP, rsCorner.GetWidth(),
                                  m_sCorner.GetHeight());
        break;
      case USERPART_BOTTOM_RIGHT:
      case USERPART_COLUMNS_RIGHT:
        psPart->m_sTex.SetPosSize(FRAME_TEX_RIGHT - m_sCorner.GetWidth(),
                                  FRAME_TEX_BOTTOM - m_sCorner.GetHeight(),
                                  m_sCorner.GetWidth(), m_sCorner.GetHeight());
        break;
      case USERPART_BOTTOM_LEFT:
      case USERPART_COLUMNS_LEFT:
        psPart->m_sTex.SetPosSize(FRAME_TEX_LEFT,
                                  FRAME_TEX_BOTTOM - m_sCorner.GetHeight(),
                                  m_sCorner.GetWidth(), m_sCorner.GetHeight());
        break;
      case USERPART_LEFT:
        psPart->m_sTex.SetPosSize(FRAME_TEX_LEFT, SIDE_TEX_TOP, m_iBorder,
                                  SIDE_TEX_HEIGHT);
        break;
      case USERPART_RIGHT:
        psPart->m_sTex.SetPosSize(FRAME_TEX_RIGHT - m_iBorder, SIDE_TEX_TOP,
                                  m_iBorder, SIDE_TEX_HEIGHT);
        break;
      case USERPART_TOP:
        psPart->m_sTex.SetPosSize(EDGE_TEX_LEFT, FRAME_TEX_TOP, EDGE_TEX_WIDTH,
                                  m_iBorder);
        break;
      case USERPART_BOTTOM:
      case USERPART_COLUMNS_BOTTOM:
        iBorder = m_iBorder;
        psPart->m_sTex.SetPosSize(EDGE_TEX_LEFT, FRAME_TEX_BOTTOM - iBorder,
                                  EDGE_TEX_WIDTH, iBorder);
        break;
    }
    psPart->m_iVertex = m_cBackground.AddRect(true);
    m_cBackground.SetTexRect(psPart->m_iVertex, 0, &psPart->m_sTex,
                             USERLIST_TEX_SIZE, USERLIST_TEX_SIZE);
  }
  m_cBackground.SetAllColors(SGfxColor(COLOR_MAX, COLOR_MAX, COLOR_MAX));
  Attach(this);

  // the headers
  m_cPanels.SetSize(USERPANEL_COUNT);
  int iX = m_iBorder;
  int iTexY = 0;
  CUserPanel* pcPanel;
  for (i = 0u; i <= USERCOL_SCORE; i++) {
    pcPanel = &GetPanel(i);
    pcPanel->SetName("HdrBtn");
    pcPanel->SetTag(USERTAG_HEADER | i);
    AddChild(pcPanel, false);
    switch (i) {
      case USERCOL_NAME:
        pcPanel->GetTex().SetPosSize(0, iTexY, NAME_HEADER_WIDTH,
                                     HEADER_HEIGHT);
        break;
      case USERCOL_SCORE:
        pcPanel->GetTex().SetPosSize(0, SCORE_HEADER_TOP, SCORE_HEADER_WIDTH,
                                     HEADER_HEIGHT);
        break;
      case USERCOL_DISPOSITION:
        pcPanel->GetTex().SetPosSize(0, iTexY, DISPOSITION_HEADER_WIDTH,
                                     HEADER_HEIGHT);
        break;
      case USERCOL_TEAM:
        pcPanel->GetTex().SetPosSize(0, iTexY, TEAM_HEADER_WIDTH,
                                     HEADER_HEIGHT);
        break;
      case USERCOL_PING:
        pcPanel->GetTex().SetPosSize(0, iTexY, PING_HEADER_WIDTH,
                                     HEADER_HEIGHT);
        break;
      case USERCOL_FPS:
        pcPanel->GetTex().SetPosSize(0, iTexY, FPS_HEADER_WIDTH, HEADER_HEIGHT);
        break;
      case USERCOL_SHIELDS:
        pcPanel->GetTex().SetPosSize(0, iTexY, SHIELDS_HEADER_WIDTH,
                                     HEADER_HEIGHT);
        break;
      case USERCOL_SQUAD:
        pcPanel->GetTex().SetPosSize(0, iTexY, SQUAD_HEADER_WIDTH,
                                     HEADER_HEIGHT);
        break;
      case USERCOL_KILLS:
        pcPanel->GetTex().SetPosSize(KILLS_HEADER_TEX);
        break;
    }
    iTexY += HEADER_TEX_STEP;
    pcPanel->SetVertex(m_cPanelList.AddRect(true));
    m_cPanelList.SetColor(pcPanel->GetVertex(), RECT_CORNERS, USERCOLOR_PLAIN);
    SRect& rsTex = pcPanel->GetTex();
    m_cPanelList.SetTexRect(pcPanel->GetVertex(), 0, &rsTex, USERLIST_TEX_SIZE,
                            USERLIST_TEX_SIZE);
    pcPanel->Attach(this);
    pcPanel->AddListener(this, NULL);
    pcPanel->MoveTo(iX, 0);
    pcPanel->FitTex();
    pcPanel->Show(true);
    iX += rsTex.GetWidth();
    SUserColumn* psColumn = AddColumn(i);
    psColumn->m_iWidth = pcPanel->m_sWindow.GetWidth();
  }
#if AOA_VERSION >= AOA_2_9_2  // the same, worded otherwise
  m_iHeaderHeight = m_cPanels.m_pacList[USERCOL_NAME].m_sWindow.GetHeight();
#else
  m_iHeaderHeight = GetPanel(USERCOL_NAME).m_sWindow.GetHeight();
#endif
  int iWidth = iX + m_iMarginRight + m_iBorder;

  // the button that closes the window
  pcPanel = &GetPanel(USERPANEL_CLOSE);
  pcPanel->SetTag(USERTAG_CLOSE | USERPANEL_CLOSE);
  pcPanel->SetName("CLoseBtn");
  AddChild(pcPanel, false);
  pcPanel->BringToTop();
  {
    SRect& rsTex = pcPanel->GetTex();
    rsTex.SetPosSize(CLOSE_BTN_TEX);
    pcPanel->SetVertex(m_cPanelList.AddRect(true));
    m_cPanelList.SetTexRect(pcPanel->GetVertex(), 0, &rsTex, USERLIST_TEX_SIZE,
                            USERLIST_TEX_SIZE);
    m_cPanelList.SetColor(pcPanel->GetVertex(), RECT_CORNERS, USERCOLOR_PLAIN);
    pcPanel->Attach(this);
    pcPanel->AddListener(this, NULL);
    pcPanel->MoveTo(CLOSE_BTN_START);
    pcPanel->FitTex();
  }
  pcPanel->Show(true);
  pcPanel->m_bFadeOut = TRUE;
  pcPanel->m_sQuad.m_dwFadeStart = 0u;
  pcPanel->m_bFading = true;

  // the bar below that makes it higher or lower
  pcPanel = &GetPanel(USERPANEL_SIZEBAR);
  pcPanel->SetTag(USERTAG_SIZEBAR | USERPANEL_SIZEBAR);
  AddChild(pcPanel, false);
  pcPanel->GetTex().SetPosSize(SIZEBAR_TEX);
  pcPanel->SetVertex(m_cPanelList.AddRect(true));
  m_cPanelList.SetTexRect(pcPanel->GetVertex(), 0, &SRect(SIZEBAR_DRAWN_TEX),
                          USERLIST_TEX_SIZE, USERLIST_TEX_SIZE);
  m_cPanelList.SetColor(pcPanel->GetVertex(), RECT_CORNERS,
                        USERCOLOR_SIZEBAR_FIRST);
  pcPanel->SetDrag(false, true);
  pcPanel->Attach(this);
  pcPanel->AddListener(this, NULL);
  pcPanel->SetGrabCursor(true);
  pcPanel->MoveTo(0, 0);
  pcPanel->SetSize(SIZEBAR_START_SIZE);
  pcPanel->Show(true);

  // the slider, in three parts so that it can be of any height
  pcPanel = &GetPanel(USERPANEL_SLIDER);
  pcPanel->SetTag(USERTAG_SLIDER | USERPANEL_SLIDER);
  pcPanel->SetName("VSlider");
  AddChild(pcPanel, false);
  pcPanel->SetDrag(false, true);
  pcPanel->GetTex().SetPosSize(SLIDER_TEX);
  pcPanel->SetVertex(m_cPanelList.AddRect(true));
  m_cPanelList.AddRect(true);
  m_cPanelList.AddRect(true);
  m_cPanelList.SetColor(pcPanel->GetVertex(), SLICED_CORNERS, USERCOLOR_PLAIN);
  pcPanel->Attach(this);
  pcPanel->AddListener(this, NULL);
  pcPanel->SetGrabCursor(true);
  m_iSliderMiddle = pcPanel->GetTex().GetHeight() - (m_iSliderEnd << 1);
  pcPanel->MoveTo(0, 0);
  pcPanel->FitTex();
  pcPanel->Show(true);

  // the cell under the mouse
  pcPanel = &m_cHoverCell;
  pcPanel->SetTag(USERTAG_CELL);
  AddChild(pcPanel, false);
  pcPanel->SetDrag(false, false);
  pcPanel->GetTex().SetPosSize(HOVER_CELL_TEX);
  pcPanel->Attach(this);
  pcPanel->AddListener(this, NULL);
  pcPanel->SetCanFocus(false);
  pcPanel->MoveTo(0, 0);
  pcPanel->FitTex();
  pcPanel->Show(false);

  // the buttons that show and hide the columns
  iX = COLUMN_BTNS_LEFT;
  for (i = USERPANEL_FIRST_COLUMN; i <= USERPANEL_LAST_COLUMN; i++) {
    int iButton = ANY_BTN_WIDTH;
    switch (i) {
      case USERPANEL_COLUMN(USERCOL_KILLS):
        iButton = KILLS_BTN_WIDTH;
        break;
      case USERPANEL_COLUMN(USERCOL_DISPOSITION):
        iButton = DISPOSITION_BTN_WIDTH;
        break;
      case USERPANEL_COLUMN(USERCOL_TEAM):
        iButton = TEAM_BTN_WIDTH;
        break;
      case USERPANEL_COLUMN(USERCOL_PING):
        iButton = PING_BTN_WIDTH;
        break;
      case USERPANEL_COLUMN(USERCOL_FPS):
        iButton = FPS_BTN_WIDTH;
        break;
      case USERPANEL_COLUMN(USERCOL_SHIELDS):
        iButton = SHIELDS_BTN_WIDTH;
        break;
      case USERPANEL_COLUMN(USERCOL_SQUAD):
        iButton = SQUAD_BTN_WIDTH;
        break;
      case USERPANEL_COLUMN(USERCOL_SCORE):
        iButton = SCORE_BTN_WIDTH;
        break;
    }
    pcPanel = &m_cPanels.m_pacList[i];
    pcPanel->SetTag(USERTAG_COLUMN | i);
    AddChild(pcPanel, false);
    pcPanel->SetVertex(m_cPanelList.AddRect(true));
    SRect& rsTex = pcPanel->GetTex();
    rsTex.SetPosSize(iX, COLUMN_BTNS_TOP, iButton, COLUMN_BTN_HEIGHT);
    m_cPanelList.SetColor(pcPanel->GetVertex(), RECT_CORNERS, USERCOLOR_PLAIN);
    m_cPanelList.SetTexRect(pcPanel->GetVertex(), 0, &rsTex, USERLIST_TEX_SIZE,
                            USERLIST_TEX_SIZE);
    iX += iButton;
    pcPanel->Attach(this);
    pcPanel->AddListener(this, NULL);
    pcPanel->SetSize(iButton, COLUMN_BTN_HEIGHT);
    pcPanel->m_bFadeOut = TRUE;
    pcPanel->m_sQuad.m_dwFadeStart = 0u;
    pcPanel->m_bFading = true;
  }

  // places without a picture that notice the mouse
  m_cBars.SetSize(USERBAR_COUNT);
  for (i = 0u; i < m_cBars.GetCount(); i++) {
    CGfxWin* pcBar = &m_cBars.m_pacList[i];
    AddChild(pcBar, false);
    pcBar->SetDrag(false, false);
    pcBar->SetSizable(false, false);
    pcBar->SetCanFocus(false);
    pcBar->SetCanHover(true);
    pcBar->SetTag(USERTAG_HOVER | i);
    pcBar->Attach(this);
    pcBar->m_bHoverAlone = false;
    pcBar->Show(true);
  }

  // its size, in whole lines
  int iHeight = m_iMarginBottom + m_iHeaderHeight + m_iBorder;
  SetSize(iWidth, iHeight + m_iLineHeight * LINES_AT_FIRST);
  // without the columns that not everybody may see
  if (!m_bDetails) {
    ShowColumn(USERCOL_SHIELDS, false);
    ShowColumn(USERCOL_FPS, false);
    GetPanel(USERPANEL_COLUMN(USERCOL_SHIELDS)).Show(false);
    GetPanel(USERPANEL_COLUMN(USERCOL_FPS)).Show(false);
  }
  SetMinSize(0, iHeight + m_iLineHeight * LINES_AT_LEAST);
  SetMaxSize(m_sWindow.GetWidth(),
             USERLIST_TEX_SIZE / m_iLineHeight * m_iLineHeight + iHeight);
  SRect sLimits;
  sLimits.SetPosSize(0, m_sMinSize.cy, 1,
                     m_sMaxSize.cy - m_sMinSize.cy +
                         GetPanel(USERPANEL_SIZEBAR).m_sWindow.GetHeight());
  GetPanel(USERPANEL_SIZEBAR).SetLimits(false, true, &sLimits);
  GetPanel(USERPANEL_SIZEBAR).Show(false);
}

// FUNCTION: AOA_2_8_0 0x47ED10
// ?Write@CUserListDx@@UAEXPAVCDataStream@@@Z
void CUserListDx::Write(CDataStream* pcStream) {
  CGfxWin::Write(pcStream);
  pcStream->Write((uint32)USERLIST_VERSION);
  pcStream->Write((uint32)(USERCOL_COUNT - 1));
  for (unsigned int i = 1u; i < USERCOL_COUNT; i++) {
    pcStream->Write((uint32)i);
    pcStream->Write((uint32)m_cPanels[i].m_bVisible);
  }
  pcStream->Write((uint32)m_sWindow.GetHeight());
}

// Reads the place, the shown columns and the height from the settings.
// FUNCTION: AOA_2_8_0 0x47EFB0
// ?Read@CUserListDx@@UAE_NPAVCDataStream@@_N@Z
bool CUserListDx::Read(CDataStream* pcStream, bool bSize) {
  if (!CGfxWin::Read(pcStream, false)) return false;
  uint32 uVersion;
  pcStream->Read(uVersion);
  if (VERSION_MAJOR(uVersion) != VERSION_MAJOR(USERLIST_VERSION)) {
#line LINE_IN(556, 556, 559)
    AOA_ASSERT(false);
  }
  uint32 uCount;
  pcStream->Read(uCount);
  for (unsigned int i = 0u; i < uCount; i++) {
    uint32 uColumn, uShown;
    pcStream->Read(uColumn);
    pcStream->Read(uShown);
    if (uColumn == USERCOL_FPS)
      m_bShowFps = uShown != 0u;
    else if (uColumn == USERCOL_SHIELDS)
      m_bShowShields = uShown != 0u;
    ShowColumn(uColumn, uShown != 0u);
  }
  if (VERSION_MINOR(uVersion) >= USERLISTVER_HEIGHT) {
    uint32 uHeight;
    pcStream->Read(uHeight);
    SetSize(m_sWindow.GetWidth(), uHeight);
  }
  return true;
}

// The cell that is lit up.
// GLOBAL: AOA_2_8_0 0x5E3924
static CLinkIDNode<SUserEntry, unsigned int>* s_pcHoverNode = NULL;
DWORD g_dwUnused3 = 0u;  // 0x5E3928 nothing in the exe refers to these
DWORD g_dwUnused4 = 0u;
// GLOBAL: AOA_2_8_0 0x5CD0CC
static unsigned int s_uHoverColumn = USERCOL_COUNT;

// A double click on a name, disposition or team opens a chat with it, the wheel
// moves the list, and the cell under the cursor is shown brighter.
// FUNCTION: AOA_2_8_0 0x47F2C0
// ?OnMouse@CUserListDx@@UAEPAVCGfxWin@@PAVCGameWndMgr@@@Z
CGfxWin* CUserListDx::OnMouse(CGameWndMgr* pcMouse) {
  CGfxWin* pcWin = CGfxWin::OnMouse(pcMouse);
  if (pcWin == this && pcMouse->IsHeld(MOUSE_HELD_DOUBLE) &&
      pcMouse->m_sLeft.m_bPressed) {
    // opens a chat with the player, disposition or team
    CLinkIDNode<SUserEntry, unsigned int>* pcNode = NULL;
    unsigned int uColumn;
    if (GetCell(pcMouse->GetX(), pcMouse->GetY(), &pcNode, &uColumn, NULL) &&
        m_pcChatWin && pcNode) {
      SUserEntry* psEntry = pcNode->m_pcItem;
      CPrivateChatWin* pcChat = NULL;
      if (uColumn == USERCOL_NAME) {
        pcChat = m_pcChatWin->OpenPrivate(psEntry->m_cTexts[USERCOL_NAME], true,
                                          NULL);
        pcChat->m_cTarget.AddPlayerId(psEntry->m_pcShip->m_dwNetId);
      } else if (uColumn == USERCOL_DISPOSITION) {
        CStr cName;
        int iDisp = psEntry->m_pcShip->m_iDisposition;
        cName.Format("Disp-%c",
                     g_cDispMgr.m_cInfos.m_pacList[iDisp].m_acKey[0]);
        pcChat = m_pcChatWin->OpenPrivate(cName.m_pcStr, true, NULL);
        pcChat->m_cTarget.AddDisp((EDisposition)iDisp);
      } else if (uColumn == USERCOL_TEAM) {
        if (psEntry->m_pcShip->m_pcTeam) {
          CStr cName;
          cName.Format("Team %s", psEntry->m_cTexts[USERCOL_TEAM].Str());
          pcChat = m_pcChatWin->OpenPrivate(cName.m_pcStr, true, NULL);
          pcChat->m_cTarget.AddTeamTag(psEntry->m_pcShip->GetTeam()->m_dwTag);
        }
      }
      if (pcChat) {
        pcChat->Focus();
        if (pcChat->m_rcWin.left == 0 && pcChat->m_rcWin.top == 0) {
          int iX = m_sScreen.left;
          int iY = m_sScreen.top - pcChat->m_rcWin.GetHeight() - CHAT_GAP_ABOVE;
          int iMax = (int)m_pc3D->m_pcTarget->m_dwSurfHeight;
          if (iY < iMax / SCREEN_PARTS) {
            if (m_sScreen.bottom + CHAT_GAP_BELOW < iMax - iMax / SCREEN_PARTS)
              iY = m_sScreen.bottom + CHAT_GAP_BELOW;
          }
          pcChat->SetWinPos(iX, iY, true);
        }
      }
    }
  } else if (HitTest(pcMouse->GetX(), pcMouse->GetY())) {
    if (pcMouse->m_bWheelMoved)
      m_cPanels[USERPANEL_SLIDER].Drag(
          0, pcMouse->m_iWheel * (m_iSliderLength / -WHEEL_PART));
    CLinkIDNode<SUserEntry, unsigned int>* pcNode = NULL;
    unsigned int uColumn;
    SRect sCell;
    if (GetCell(pcMouse->GetX(), pcMouse->GetY(), &pcNode, &uColumn, &sCell) &&
        (uColumn == USERCOL_NAME || uColumn == USERCOL_DISPOSITION ||
         uColumn == USERCOL_TEAM)) {
      if (s_pcHoverNode != pcNode || s_uHoverColumn != uColumn) {
        CUserPanel* pcPanel = &m_cHoverCell;
        pcPanel->m_sTex = pcNode->m_pcItem->m_cRects[uColumn];
        m_iHoverSeg = pcNode->m_pcItem->m_cSegments[uColumn];
        pcPanel->SetRect(&sCell);
        pcPanel->Show(true);
        SBodySeg* psSeg = &m_cBody[m_iHoverSeg];
        int iVertices = psSeg->m_iVertices;
        psSeg->m_cList.SetTexRect(iVertices, 0, &pcPanel->m_sTex,
                                  USERLIST_TEX_SIZE, USERLIST_TEX_SIZE);
        psSeg->m_cList.SetColor(iVertices, RECT_CORNERS, USERCOLOR_CELL_HOVER);
        s_pcHoverNode = pcNode;
        s_uHoverColumn = uColumn;
      }
    } else {
      s_uHoverColumn = USERCOL_COUNT;
      m_cHoverCell.Show(false);
    }
  } else
    m_cHoverCell.Show(false);
  return pcWin;
}

// FUNCTION: AOA_2_8_0 0x47F6A0
// ?ShowDetails@CUserListDx@@QAEX_N@Z
void CUserListDx::ShowDetails(bool bOn) {
  if (m_bDetails != bOn) {
    CUserPanel* pacPanels = m_cPanels.GetList();
    if (bOn)
      SetMaxSize(m_sMaxSize.cx +
                     pacPanels[USERCOL_SHIELDS].m_sWindow.GetWidth() +
                     pacPanels[USERCOL_FPS].m_sWindow.GetWidth(),
                 m_sMaxSize.cy);
  }
  m_bDetails = bOn;
  if (bOn) {
    m_cPanels[USERPANEL_COLUMN(USERCOL_SHIELDS)].Show(true);
    m_cPanels[USERPANEL_COLUMN(USERCOL_FPS)].Show(true);
    ShowColumn(USERCOL_SHIELDS, m_bShowShields);
    ShowColumn(USERCOL_FPS, m_bShowFps);
  }
}

// FUNCTION: AOA_2_8_0 0x47F750
// ?Update@CUserListDx@@QAEXK@Z
void CUserListDx::Update(DWORD dwNow) {
  if (m_cPanels[USERPANEL_CLOSE].m_bFading) FadeClose(dwNow);
  if (m_cPanels[USERPANEL_FIRST_COLUMN].m_bFading) FadeColumns(dwNow);
}

// FUNCTION: AOA_2_8_0 0x47F790
// ?AddPlayer@CUserListDx@@QAEXPAVCGameShip@@_N@Z
void CUserListDx::AddPlayer(CGameShip* pShip, bool bIsSelf) {
  if (!pShip) return;
  if (m_cEntries.Find(pShip->m_dwNetId)) {
    g_cLog.Printf(
        "Warning (CUserListDx::AddPlayer) duplicate attempt on name(%s) "
        "tag(0x%.8x) bIsSelf(%d)",
        pShip->m_szName, pShip->m_dwNetId, bIsSelf);
    return;
  }
  g_cLog.Printf(
      "Debug (CUserListDx::AddPlayer) name(%s) tag(0x%.8x) bIsSelf(%d)",
      pShip->m_szName, pShip->m_dwNetId, bIsSelf);
  CLinkIDNode<SUserEntry, unsigned int>* pcNode = m_cEntries.AddNode();
  pcNode->SetNodeID(pShip->m_dwNetId);
  SUserEntry* psEntry = pcNode->m_pcItem;
  psEntry->m_pcShip = pShip;
  psEntry->m_bIsSelf = bIsSelf;
  psEntry->Update(0u);
  if (bIsSelf) {
    if (m_cEntries.m_pcFirstNode != pcNode)
      pcNode->MoveBefore(m_cEntries.m_pcFirstNode);
  }
  Sort(m_uSortColumn, GetColumn(m_uSortColumn)->m_bAscending);
  UpdateSlider();
  DrawTexts();
}

// Takes a player out of the list and clears the last line in the texture.
// FUNCTION: AOA_2_8_0 0x47FA00
// ?RemovePlayer@CUserListDx@@QAEXPAVCGameShip@@@Z
void CUserListDx::RemovePlayer(CGameShip* pShip) {
  if (!pShip) return;
  g_cLog.Printf("Debug (CUserListDx::RemovePlayer) name(%s) tag(0x%.8x)",
                pShip->m_szName, pShip->m_dwNetId);
  CLinkIDNode<SUserEntry, unsigned int>* pcNode =
      m_cEntries.Find(pShip->m_dwNetId);
  if (!pcNode) return;
  SUserEntry* psEntry = pcNode->m_pcItem;
  if (psEntry->m_iLine >= 0) {
    g_cLog.Printf(
        "Debug (RemovePlayer) player entry in texture should be cleared...");
    if (g_pcGfx && g_pcGfx->IsActive()) {
      CDxImageMgr* pcImageMgr = g_pcGfx->m_pcImageMgr;
      if (psEntry->m_iLine >= m_iTopLine) {
        int iLast = m_cEntries.m_uNodeCount - m_iTopLine - 1u;
        if (iLast >= 0) {
          long lSeg = iLast / (USERLIST_SEG_SIZE / m_iLineHeight);
          if (lSeg < m_cBody.GetCount()) {
            CDxSurface* pcTextTexture =
                pcImageMgr->GetTextureSurface(m_cBody[lSeg].m_dwTexture, NULL);
#line LINE_IN(830, 830, 833)
            AOA_ASSERT(pcTextTexture);
            SRect sLine;
            sLine.SetPosSize(0, m_iLineHeight * iLast, USERLIST_TEX_SIZE,
                             m_iLineHeight);
            g_pcGfx->m_pcTextMgr->ClearTextSurface(pcTextTexture, &sLine);
            sLine.Offset(0, USERLIST_SEG_SIZE);
            g_pcGfx->m_pcTextMgr->ClearTextSurface(pcTextTexture, &sLine);
          } else
            g_cLog.Printf(
                "WARNING CUserListDx::RemovePlayer %ld out of range %d", lSeg,
                m_cBody.GetCount());
        }
      }
    }
  }
  pcNode->DeleteNode();
  UpdateSlider();
  DrawTexts();
}

// FUNCTION: AOA_2_8_0 0x47FBE0
// ?Refresh@CUserListDx@@QAEXPAVCGameShip@@@Z
void CUserListDx::Refresh(CGameShip* pShip) {
  if (!pShip) return;
  CLinkIDNode<SUserEntry, unsigned int>* pcNode =
      m_cEntries.Find(pShip->m_dwNetId);
  if (!pcNode) return;
  SUserEntry* psEntry = pcNode->GetItem();
  if (psEntry->Update(m_uSortColumn))
    Sort(m_uSortColumn, GetColumn(m_uSortColumn)->m_bAscending);
  DrawTexts();
}

// compares two texts, upper and lower case being the same
static inline int CompareNoCase(const CStr& rcLeft, const CStr& rcRight) {
  return stricmp(rcLeft.Str(), rcRight.Str());
}

// The player's own line stays the first.
// FUNCTION: AOA_2_8_0 0x47FC70
// ?Sort@CUserListDx@@AAEXI_N@Z
void CUserListDx::Sort(unsigned int uColumn, bool bAscending) {
  CLinkIDNode<SUserEntry, unsigned int>* pcFirst = m_cEntries.m_pcFirstNode;
  m_uSortColumn = uColumn;
  if (!pcFirst) return;
  CLinkIDNode<SUserEntry, unsigned int>* pcStart;
  if (!pcFirst->m_pcNext) return;
  pcStart = pcFirst->m_pcNext;
  if (uColumn == USERCOL_TEAM || uColumn == USERCOL_DISPOSITION) {
    // those with the same team or disposition follow it
    CStr& rcText = pcFirst->m_pcItem->m_cTexts[uColumn];
    CLinkIDNode<SUserEntry, unsigned int>* pcLast = pcFirst;
    CLinkIDNode<SUserEntry, unsigned int>* pcScan = pcStart;
    while (pcScan) {
      CLinkIDNode<SUserEntry, unsigned int>* pcNode = pcScan;
      pcScan = pcScan->m_pcNext;
      if (pcNode->m_pcItem->m_cTexts[uColumn] == rcText) {
        pcNode->MoveAfter(pcLast);
        pcLast = pcNode;
      }
    }
    CLinkIDNode<SUserEntry, unsigned int>* pcAfter =
        pcLast ? pcLast->m_pcNext : NULL;
    pcStart = pcAfter;
  }
  if (!pcStart) return;
  CLinkIDNode<SUserEntry, unsigned int>* pcNext = pcStart->m_pcNext;
  if (bAscending) {
    while (pcNext) {
      CLinkIDNode<SUserEntry, unsigned int>* pcPos = pcNext;
      while (pcPos != pcStart) {
        if (CompareNoCase(pcNext->m_pcItem->m_cTexts[uColumn],
                          pcPos->m_pcPrev->m_pcItem->m_cTexts[uColumn]) >= 0)
          break;
        pcPos = pcPos->m_pcPrev;
      }
      CLinkIDNode<SUserEntry, unsigned int>* pcNode = pcNext;
      pcNext = pcNext->m_pcNext;
      if (pcPos != pcNode) pcNode->MoveBefore(pcPos);
    }
  } else {
    while (pcNext) {
      CLinkIDNode<SUserEntry, unsigned int>* pcPos = pcNext;
      while (pcPos != pcStart) {
        if (CompareNoCase(pcNext->m_pcItem->m_cTexts[uColumn],
                          pcPos->m_pcPrev->m_pcItem->m_cTexts[uColumn]) <= 0)
          break;
        pcPos = pcPos->m_pcPrev;
      }
      CLinkIDNode<SUserEntry, unsigned int>* pcNode = pcNext;
      pcNext = pcNext->m_pcNext;
      if (pcPos != pcNode) pcNode->MoveBefore(pcPos);
    }
  }
  DrawTexts();
}

// FUNCTION: AOA_2_8_0 0x480130
// ?AddColumn@CUserListDx@@AAEPAUSUserColumn@@I@Z
SUserColumn* CUserListDx::AddColumn(unsigned int uId) {
  CLinkIDNode<SUserColumn, unsigned int>* pcNode = m_cColumns.AddNode();
  pcNode->SetNodeID(uId);
  SUserColumn* psColumn = pcNode->m_pcItem;
  psColumn->m_uId = uId;
  if (uId == USERCOL_DISPOSITION)  // a line of its own color each
    psColumn->lFVFSegCount = USERLIST_TEX_SIZE / (m_iLineHeight * 2);
  else
    psColumn->lFVFSegCount = 1;
  psColumn->m_cVertices.SetSimpleCopy(true);
  psColumn->m_cVertices.SetSize(m_cBody.GetCount());
  for (unsigned int i = 0u; i < m_cBody.GetCount(); i++) {
    psColumn->m_cVertices[i] = m_cBody[i].m_cList.AddRect(true);
    for (int j = 0; j < psColumn->lFVFSegCount - 1; j++)
      m_cBody[i].m_cList.AddRect(true);
  }
  psColumn->m_bAscending = true;
  psColumn->m_bShown = true;
  return psColumn;
}

// Adds a part to the body of the table, a texture for its texts with rectangles
// for each column, or shows a hidden one again. Returns its index.
// FUNCTION: AOA_2_8_0 0x480220
// ?AddTableBodySeg@CUserListDx@@AAEHXZ
int CUserListDx::AddTableBodySeg() {
  const int iTexWidth = USERLIST_TEX_SIZE, iTexHeight = USERLIST_TEX_SIZE;
  if (!g_pcGfx || !g_pcGfx->IsActive()) return -1;
  for (unsigned int i = 0u; i < m_cBody.GetCount(); i++) {
    if (!m_cBody[i].m_bShown) {
      m_cBody[i].m_bShown = true;
      g_cLog.Printf(
          "Debug (CUserListDx::AddTableBodySeg) reusing hidden segment(%d)", i);
      return i;
    }
  }
  CDxImageMgr* pcImageMgr = g_pcGfx->m_pcImageMgr;
  CDxTextMgr* pcTextMgr = g_pcGfx->m_pcTextMgr;
  DWORD dwSurface = pcTextMgr->m_cFonts[DXFONT_SMALL].m_dwSurface;
  CDxSurface* pcCompatibleSurface = pcImageMgr->GetSurface(dwSurface, NULL);
#line LINE_IN(1043, 1043, 1046)
  AOA_ASSERT(pcCompatibleSurface);
  LPDIRECTDRAWSURFACE7 piSurface =
      pcCompatibleSurface->GetSurface(ACTIVE_SURFACE).piDxSurface;
  CDxTex* pcTex =
      pcImageMgr->AllocCompatibleTexture(iTexWidth, iTexHeight, piSurface);
#line LINE_IN(1046, 1046, 1049)
  AOA_ASSERT(pcTex);
  pcTex->Alloc(iTexWidth, iTexHeight, 0);
  CDxSurface* pcTextTexture = pcTex->m_pcSurface;
#line LINE_IN(1050, 1050, 1053)
  AOA_ASSERT(pcTextTexture);
  g_pcGfx->m_pcTextMgr->ClearTextSurface(pcTextTexture,
                                         &pcTextTexture->m_rcArea);
  g_cLog.Printf(
      "Debug (CUserListDx::AddTableBodySeg) compatible text surface ID(%d) "
      "uTextureID(%d)",
      dwSurface, pcTex->m_dwHandle);

  long lIndex = m_cBody.AddNew(1u);
  SBodySeg* psSeg = &m_cBody[lIndex];
  psSeg->m_dwTexture = pcTex->m_dwHandle;
  psSeg->m_cList.Setup(VERTEX_SCREEN_COLOR_PICTURE);
  psSeg->m_iVertices = 0;
  psSeg->m_bShown = true;
  CLinkIDNode<SUserColumn, unsigned int>* pcNode;
  for (pcNode = m_cColumns.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext) {
    SUserColumn* psColumn = pcNode->m_pcItem;
    long lListIndex = psColumn->m_cVertices.Add(1u, NULL);
#line LINE_IN(1067, 1067, 1070)
    AOA_ASSERT(lListIndex == lIndex);
    psSeg->m_cList.AddRect(true);
    int iCount = psColumn->lFVFSegCount;
    for (int j = 0; j < iCount - 1; j++) psSeg->m_cList.AddRect(true);
    if (psColumn->m_bShown) {
      psColumn->m_cVertices[lIndex] = psSeg->m_iVertices;
      psSeg->m_iVertices += iCount * RECT_CORNERS;
    }
  }
  // the hidden ones come behind them
  int iVertex = psSeg->m_iVertices;
  for (pcNode = m_cColumns.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext) {
    SUserColumn* psColumn = pcNode->m_pcItem;
    if (!psColumn->m_bShown) {
      int iCount = psColumn->lFVFSegCount * RECT_CORNERS;
      psColumn->m_cVertices[lIndex] = iVertex;
      iVertex += iCount;
    }
  }
  // and one for the cell under the cursor
  int iCell = psSeg->m_cList.AddRect(true);
  SRect sRect(HOVER_CELL_RECT);
  psSeg->m_cList.SetPosition(iCell, &sRect, 0, 1.0f);
  psSeg->m_cList.SetColor(iCell, RECT_CORNERS, USERCOLOR_PLAIN);
  sRect.Set(HOVER_CELL_TEX_RECT);
  psSeg->m_cList.SetTexRect(iCell, 0, &sRect, iTexWidth, iTexHeight);
  return lIndex;
}

// Shows or hides a column: the window's width, the columns behind it and the
// order of the vertices change, since hidden ones have to stand last.
// FUNCTION: AOA_2_8_0 0x480630
// ?ShowColumn@CUserListDx@@AAEXH_N@Z
void CUserListDx::ShowColumn(int iColumn, bool bOn) {
  if (iColumn <= 0 || iColumn > (int)USERCOL_COUNT - 1) return;
  CUserPanel* pcPanel = &m_cPanels[iColumn];
  if (pcPanel->m_bVisible == bOn) return;
  if (!bOn) {
    if (m_sWindow.GetWidth() - pcPanel->m_sWindow.GetWidth() <
        m_iColumnsLeft + m_sColumns.m_iWidth + m_iMarginRight + m_iBorder +
            BODY_RIGHT_SPACE) {
      ShowSceneMessage(TOO_LARGE_TEXT);
      return;
    }
    if (!SetSize(m_sWindow.GetWidth() - pcPanel->m_sWindow.GetWidth(),
                 m_sWindow.GetHeight())) {
      ShowSceneMessage(TOO_LARGE_TEXT);
      return;
    }
    pcPanel->Show(false);
    // the columns behind it move to the left
    int iX = pcPanel->m_sWindow.left;
    unsigned int i;
    for (i = iColumn + 1; i < USERCOL_COUNT; i++) {
      CUserPanel* pcNext = &m_cPanels[i];
      if (pcNext->m_bVisible) {
        pcNext->MoveTo(iX, pcNext->m_sWindow.top);
        iX += pcNext->m_sWindow.GetWidth();
      }
    }
    // its vertices go behind the others
    SUserColumn* psColumn = m_cColumns.Find(iColumn)->m_pcItem;
    for (i = 0u; i < m_cBody.GetCount(); i++) {
      SBodySeg* psSeg = &m_cBody[i];
      int iFrom = psColumn->m_cVertices[i];
      int iCount = psColumn->lFVFSegCount * RECT_CORNERS;
      psColumn->m_cVertices[i] = psSeg->m_cList.MoveVertices(
          iFrom, psSeg->m_cList.GetVertexCount() - iCount, iCount, false);
      for (CLinkIDNode<SUserColumn, unsigned int>* pcNode =
               m_cColumns.m_pcFirstNode;
           pcNode; pcNode = pcNode->m_pcNext) {
        SUserColumn* psOther = pcNode->m_pcItem;
        if (psOther->m_uId != iColumn) {
          int iOther = psOther->m_cVertices[i];
          if (iOther >= iFrom) psOther->m_cVertices[i] = iOther - iCount;
        }
      }
      m_cBody[i].m_iVertices += psColumn->lFVFSegCount * -RECT_CORNERS;
    }
    // its button gets the picture for off
    pcPanel = &m_cPanels[USERPANEL_COLUMN(iColumn)];
    SRect sTex;
    sTex = pcPanel->m_sTex;
    sTex.Offset(0, BTN_OFF_TEX_STEP);
    SetPanelTex(pcPanel, sTex);
    psColumn->m_bShown = false;
    Layout();
  } else {
    if (!m_bDetails && (iColumn == USERCOL_SHIELDS || iColumn == USERCOL_FPS))
      return;
    if (!SetSize(m_sWindow.GetWidth() + pcPanel->m_sWindow.GetWidth(),
                 m_sWindow.GetHeight())) {
      ShowSceneMessage(AT_EDGE_TEXT);
      return;
    }
    // it and the columns behind it move to the right
    int iX = 0;
    int i;
    for (i = 0; i < iColumn; i++)
      if (m_cPanels[i].m_bVisible) iX = m_cPanels[i].m_sWindow.right + 1;
    pcPanel->Show(bOn);
    for (i = iColumn; i < USERCOL_COUNT; i++) {
      CUserPanel* pcNext = &m_cPanels[i];
      if (pcNext->m_bVisible) {
        pcNext->MoveTo(iX, pcNext->m_sWindow.top);
        iX += pcNext->m_sWindow.GetWidth();
      }
    }
    // its vertices go in front of the others
    SUserColumn* psColumn = m_cColumns.Find(iColumn)->m_pcItem;
    for (i = 0; i < (int)m_cBody.GetCount(); i++) {
      SBodySeg* psSeg = &m_cBody[i];
      int iFrom = psColumn->m_cVertices[i];
      int iCount = psColumn->lFVFSegCount * RECT_CORNERS;
      psColumn->m_cVertices[i] =
          psSeg->m_cList.MoveVertices(iFrom, 0, iCount, false);
      for (CLinkIDNode<SUserColumn, unsigned int>* pcNode =
               m_cColumns.m_pcFirstNode;
           pcNode; pcNode = pcNode->m_pcNext) {
        SUserColumn* psOther = pcNode->m_pcItem;
        if (psOther->m_uId != iColumn) {
          int iOther = psOther->m_cVertices[i];
          if (iOther >= (int)psColumn->m_cVertices[i] && iOther < iFrom)
            psOther->m_cVertices[i] = iOther + iCount;
        }
      }
      m_cBody[i].m_iVertices += psColumn->lFVFSegCount * RECT_CORNERS;
    }
    // its button gets the picture for on
    pcPanel = &m_cPanels[USERPANEL_COLUMN(iColumn)];
    m_cPanelList.SetTexRect(pcPanel->m_sQuad.m_iVertex, 0, &pcPanel->m_sTex,
                            USERLIST_TEX_SIZE, USERLIST_TEX_SIZE);
    psColumn->m_bShown = true;
    Layout();
  }
}

// Loads the picture of the window and gives each column its place in the
// textures of the texts.
// FUNCTION: AOA_2_8_0 0x480B50
// ?SetSurface@CUserListDx@@QAEXPAVCDx3DSurface@@@Z
void CUserListDx::SetSurface(CDx3DSurface* pc3D) {
  m_pc3D = pc3D;
  CDxImageMgr* pcImageMgr = g_pcGfx->m_pcImageMgr;
  g_cLog.Printf("CUserListDx : creating frame texture.");
  m_cTexture.SetFormat(TEXTURE_BITS, TEXTURE_ALPHA_BITS);
  SDxFrameUse* psBlock = pcImageMgr->AddTex(
      &m_cTexture, USERLIST_TEX_SIZE, USERLIST_TEX_SIZE, TEXTURE_BITS, true);
#line LINE_IN(1271, 1271, 1274)
  AOA_ASSERT(psBlock);
  CDxSurface* pcTexture = m_cTexture.GetFrame(0u)->m_pcSurface;
  AOA_ASSERT(pcTexture);
  g_cLog.Printf("CUserListDx : loading source image.");
  LPDIRECTDRAWSURFACE7 piSurface =
      pcTexture->GetSurface(ACTIVE_SURFACE).piDxSurface;
  m_uSourceSurfaceID =
      pcImageMgr->LoadPlainImage("newuserlist.tga", false, piSurface);
#line LINE_IN(1276, 1276, 1279)
  AOA_ASSERT(m_uSourceSurfaceID);

  float fTexWidth = m_cTexture.GetTextureRect(0u)->GetWidth();
  float fTexHeight = m_cTexture.GetTextureRect(0u)->GetHeight();
  m_cTexture.GetFrameRect(0u);
  m_cTexture.GetFrameRect(0u);

  // the slider: two ends and a middle that is stretched
  CUserPanel* pcPanel = &m_cPanels[USERPANEL_SLIDER];
  SRect sTex;
  sTex.left = pcPanel->m_sTex.left;
  sTex.top = pcPanel->m_sTex.top;
  sTex.right = pcPanel->m_sTex.right;
  sTex.SetHeight(m_iSliderEnd);
  m_cPanelList.SetTexRect(pcPanel->m_sQuad.m_iVertex, 0, &sTex, fTexWidth,
                          fTexHeight);
  sTex.Offset(0, m_iSliderEnd);
  sTex.SetHeight(m_iSliderMiddle);
  m_cPanelList.SetTexRect(pcPanel->m_sQuad.m_iVertex + RECT_CORNERS, 0, &sTex,
                          fTexWidth, fTexHeight);
  sTex.Offset(0, m_iSliderMiddle);
  sTex.SetHeight(m_iSliderEnd);
  m_cPanelList.SetTexRect(pcPanel->m_sQuad.m_iVertex + 2 * RECT_CORNERS, 0,
                          &sTex, fTexWidth, fTexHeight);

  AdjustBodySize();

  // places for the columns, all lines of one column below each other
  DWORD dwTexture = m_cBody[0u].m_dwTexture;
  CDxSurface* pcTextTexture = pcImageMgr->GetTextureSurface(dwTexture, NULL);
#line LINE_IN(1307, 1307, 1310)
  AOA_ASSERT(pcTextTexture);
  float fWidth = (int)pcTextTexture->m_dwSurfWidth;
  float fHeight = (int)pcTextTexture->m_dwSurfHeight;
  int iX = 0;
  int iY = 0;
  for (unsigned int i = 0u; i <= USERCOL_SCORE; i++) {
    SUserColumn* psColumn = m_cColumns.GetItem(i);
    if (iX + psColumn->m_iWidth >= (int)fWidth) {
      iX = 0;
      iY += (int)fHeight / 2;
    }
    int iWidth = psColumn->m_iWidth;
    psColumn->m_sTex.SetPosSize(iX, iY, iWidth, (int)(fHeight / 2));
    iX += psColumn->m_iWidth;
  }
  Layout();
  Restore();
}

// Loads the picture into the texture again and writes all texts anew.
// FUNCTION: AOA_2_8_0 0x480EB0
// ?Restore@CUserListDx@@QAEXXZ
void CUserListDx::Restore() {
  CDxImageMgr* pcImageMgr = g_pcGfx->m_pcImageMgr;
  CDxSurface* pcTexture = m_cTexture.GetFrame(0u)->m_pcSurface;
#line LINE_IN(1341, 1341, 1344)
  AOA_ASSERT(pcTexture);
  CDxSurface* pcSource = pcImageMgr->GetSurface(m_uSourceSurfaceID, NULL);
#line LINE_IN(1344, 1344, 1347)
  AOA_ASSERT(pcSource);
  POINT ptDest = {0, 0};
  pcSource->Blit(pcTexture, &ptDest, NULL);
  for (unsigned int i = 0u; i < m_cBody.GetCount(); i++) {
    CDxSurface* pcTextTexture =
        pcImageMgr->GetTextureSurface(m_cBody[i].m_dwTexture, NULL);
#line LINE_IN(1351, 1351, 1354)
    AOA_ASSERT(pcTextTexture);
    g_pcGfx->m_pcTextMgr->ClearTextSurface(pcTextTexture,
                                           &pcTextTexture->m_rcArea);
  }
  for (CLinkIDNode<SUserEntry, unsigned int>* pcNode = m_cEntries.m_pcFirstNode;
       pcNode; pcNode = pcNode->m_pcNext)
    pcNode->m_pcItem->m_iLine = -1;
  DrawTexts();
}

// Places the columns' rectangles in the parts of the body.
// FUNCTION: AOA_2_8_0 0x481000
// ?Layout@CUserListDx@@AAEXXZ
void CUserListDx::Layout() {
  const int iTexWidth = USERLIST_TEX_SIZE, iTexHeight = USERLIST_TEX_SIZE;
  const int iSegHeight = USERLIST_SEG_SIZE;
  const int iCorners = RECT_CORNERS;
  const float fZ = 1.0f;
  const DWORD dwNameColor = USERNAME_COLOR;
  const DWORD dwTextColor = USERTEXT_COLOR;
  const DWORD dwHiddenColor = USERCOLOR_HIDDEN;
  if (m_cBody.GetCount() == 0u) return;
  int iTop = m_iHeaderHeight;
  int iLeft = m_lBodyHeight;
  int iHeight = 0;
  for (unsigned int i = 0u; i < m_cBody.GetCount(); i++) {
    SBodySeg* psSeg = &m_cBody[i];
    if (!psSeg->m_bShown) continue;
    int iX = m_iBorder + m_sScreen.left;
    for (CLinkIDNode<SUserColumn, unsigned int>* pcNode =
             m_cColumns.m_pcFirstNode;
         pcNode; pcNode = pcNode->m_pcNext) {
      SUserColumn* psColumn = pcNode->m_pcItem;
      if (!psColumn->m_bShown) continue;
#line LINE_IN(1397, 1397, 1400)
      AOA_ASSERT(psColumn->lFVFSegCount);
      iHeight = iLeft;
      if (iHeight > iSegHeight) iHeight = iSegHeight;
      iHeight = iHeight / m_iLineHeight * m_iLineHeight;
      int iUsed =
          (psColumn->lFVFSegCount * iHeight + iSegHeight - 1) / iSegHeight;
      if (iUsed <= 0) {
        psSeg->m_bShown = false;
        return;
      }
      int iPart = iHeight / iUsed;
      SRect sTex;
      sTex = psColumn->m_sTex;
      sTex.SetHeight(iPart);
      SRect sPos;
      sPos.SetPosSize(iX, m_sScreen.top + iTop, psColumn->m_iWidth, iPart);
      int iVertex = psColumn->m_cVertices[i];
      int j;
      for (j = 0; j < iUsed; j++) {
        psSeg->m_cList.SetPosition(iVertex, &sPos, 0, fZ);
        if (psColumn->m_uId == USERCOL_NAME)
          psSeg->m_cList.SetColor(iVertex, iCorners, dwNameColor);
        else if (psColumn->m_uId != USERCOL_DISPOSITION)
          psSeg->m_cList.SetColor(iVertex, iCorners, dwTextColor);
        psSeg->m_cList.SetTexRect(iVertex, 0, &sTex, iTexWidth, iTexHeight);
        iVertex += iCorners;
        sPos.Offset(0, iPart);
        sTex.Offset(0, iPart);
      }
      for (j = iUsed; j < psColumn->lFVFSegCount; j++) {
        psSeg->m_cList.SetPosition(iVertex, &sPos, 0, fZ);
        if (psColumn->m_uId == USERCOL_DISPOSITION)
          psSeg->m_cList.SetColor(iVertex, iCorners, dwHiddenColor);
        iVertex += iCorners;
        sPos.Offset(0, iPart);
      }
      iX += psColumn->m_iWidth;
    }
    iTop += iHeight;
    iLeft -= iHeight;
    if (iLeft <= 0) return;
  }
}

// Adds segments for more lines, or hides those that are not needed any more.
// FUNCTION: AOA_2_8_0 0x4812E0
// ?AdjustBodySize@CUserListDx@@AAEXXZ
void CUserListDx::AdjustBodySize() {
  int iTableHeight =
      (m_sWindow.GetHeight() - m_iHeaderHeight - m_iMarginBottom - m_iBorder) /
      m_iLineHeight * m_iLineHeight;
  int iShown = 0;
  for (unsigned int u = 0u; u < m_cBody.GetCount(); u++)
    if (m_cBody[u].m_bShown) iShown++;
  int iTextures = (iTableHeight + USERLIST_SEG_SIZE - 1) / USERLIST_SEG_SIZE;
  int iCreate = iTextures - iShown;
  if (iTableHeight == m_lBodyHeight && iCreate == 0) return;
  m_lBodyHeight = iTableHeight;
  g_cLog.Printf(
      "Debug (CUserlistDx::AdjustBodySize) TextureCount(%d) TableHeight(%d) "
      "CreateCount(%d)",
      iTextures, iTableHeight, iCreate);
  int i;
  if (iCreate > 0) {
    for (i = 0; i < iCreate; i++) AddTableBodySeg();
    Layout();
  }
  if (iCreate < 0) {
    iCreate = -iCreate;
    for (i = m_cBody.GetCount() - 1u; i >= 0 && iCreate; i--, iCreate--)
      m_cBody[i].m_bShown = false;
  }
}

// FUNCTION: AOA_2_8_0 0x4813D0
// ?DrawTexts@CUserListDx@@AAEXXZ
void CUserListDx::DrawTexts() {
  if (!m_pc3D) return;
  CDxImageMgr* pcImageMgr = g_pcGfx->m_pcImageMgr;
  CVarArray<SBodySeg>& rcBody = m_cBody;
  unsigned int uTopLine = m_iTopLine;
  if (uTopLine >= m_cEntries.m_uNodeCount) return;
  CLinkIDNode<SUserEntry, unsigned int>* pcNode =
      m_cEntries.GetNodeAt(uTopLine);
  int iSegLines = USERLIST_SEG_SIZE / m_iLineHeight;
  int iLeft = m_lBodyHeight / m_iLineHeight;
  for (unsigned int i = 0u; i < rcBody.GetCount(); i++) {
    SBodySeg& rsSeg = rcBody[i];
    if (!rsSeg.m_bShown) continue;
    CDxSurface* pcTextTexture =
        pcImageMgr->GetTextureSurface(rsSeg.m_dwTexture, NULL);
#line LINE_IN(1525, 1525, 1528)
    AOA_ASSERT(pcTextTexture);
    int iLines = iLeft;
    if (iLines > iSegLines) iLines = iSegLines;
    for (int j = 0; pcNode && j < iLines; pcNode = pcNode->m_pcNext)
      DrawEntry(i, pcTextTexture, pcNode->m_pcItem, j++);
    iLeft -= iLines;
  }
}

// Players outside of the shown lines have none in the textures, and the color
// fields of unused lines are hidden.
// FUNCTION: AOA_2_8_0 0x481550
// ?ClearHidden@CUserListDx@@AAEXXZ
void CUserListDx::ClearHidden() {
  int i = 0;
  CLinkIDNode<SUserEntry, unsigned int>* pcNode;
  for (pcNode = m_cEntries.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext) {
    if (i >= m_iTopLine) break;
    pcNode->m_pcItem->m_iLine = -1;
    i++;
  }
  int iVisible = m_lBodyHeight / m_iLineHeight;
  unsigned int uEnd = m_iTopLine + iVisible;
  if (uEnd < m_cEntries.m_uNodeCount) {
    pcNode = m_cEntries.GetNodeAt(uEnd);
    while (pcNode) {
      pcNode->m_pcItem->m_iLine = -1;
      pcNode = pcNode->m_pcNext;
    }
  }
  SUserColumn* psColumn = m_cColumns.GetItem(USERCOL_DISPOSITION);
#line LINE_IN(1564, 1564, 1567)
  AOA_ASSERT(psColumn);
  int iSegLines = USERLIST_SEG_SIZE / m_iLineHeight;
  unsigned int uSegment = iVisible / iSegLines;
  int iLine = iVisible - uSegment * iSegLines;
  if (uSegment < m_cBody.GetCount())
    m_cBody[uSegment].m_cList.SetColor(
        psColumn->m_cVertices[uSegment] + iLine * RECT_CORNERS,
        (psColumn->lFVFSegCount - iLine) * RECT_CORNERS, USERCOLOR_HIDDEN);
}

// Writes the texts of a player into the texture, only those that have changed
// unless the player has moved to another line.
// FUNCTION: AOA_2_8_0 0x4816A0
// ?DrawEntry@CUserListDx@@AAEXIPAVCDxSurface@@PAUSUserEntry@@H@Z
void CUserListDx::DrawEntry(unsigned int uSegment, CDxSurface* pcTexture,
                            SUserEntry* psEntry, int iLine) {
  CDxTextMgr* pcTextMgr = g_pcGfx->m_pcTextMgr;
  SRect sCell;
  bool bMoved = psEntry->m_iLine != iLine;
  for (CLinkIDNode<SUserColumn, unsigned int>* pcNode =
           m_cColumns.m_pcFirstNode;
       pcNode; pcNode = pcNode->m_pcNext) {
    SUserColumn* psColumn = pcNode->m_pcItem;
    if (bMoved || psEntry->m_cChanged[psColumn->m_uId]) {
      sCell = psColumn->m_sTex;
      if (iLine) sCell.Offset(0, m_iLineHeight * iLine);
      sCell.SetHeight(m_iLineHeight);
      psEntry->m_cRects[psColumn->m_uId] = sCell;
      psEntry->m_cSegments[psColumn->m_uId] = uSegment;
      sCell.left += PLAYERLIST_CELL_INDENT;
      if (psColumn->m_uId == USERCOL_DISPOSITION) {
        DWORD dwColor = g_cDispMgr.m_cInfos[psEntry->m_pcShip->m_iDisposition]
                            .m_asColors[DISPCOLOR_PLAIN]
                            .m_sColor.GetARGB();
        m_cBody[uSegment].m_cList.SetColor(
            psColumn->m_cVertices[uSegment] + iLine * RECT_CORNERS,
            RECT_CORNERS, dwColor);
      }
      if (psColumn->m_uId >= USERCOL_DISPOSITION &&
          psColumn->m_uId <= USERCOL_SHIELDS)
        pcTextMgr->ComposeTextTexture(&psEntry->m_cTexts[psColumn->m_uId],
                                      pcTexture, &sCell, DXFONT_SMALLEST, true);
      else
        pcTextMgr->ComposeTextTexture(&psEntry->m_cTexts[psColumn->m_uId],
                                      pcTexture, &sCell, DXFONT_SMALL, true);
    }
  }
  psEntry->m_iSegment = uSegment;
  psEntry->m_iLine = iLine;
  psEntry->m_cChanged.Fill(0u);
}

// Finds the player, the column and the rectangle of the cell at a point of the
// screen.
// FUNCTION: AOA_2_8_0 0x481860
// ?GetCell@CUserListDx@@AAE_NHHPAPAV?$CLinkIDNode@USUserEntry@@I@@PAIPAUSRect@@@Z
bool CUserListDx::GetCell(int iX, int iY,
                          CLinkIDNode<SUserEntry, unsigned int>** ppcNode,
                          unsigned int* puColumn, SRect* psCell) {
  int iTop = m_iHeaderHeight;
  SRect sBody = m_sScreen;
  sBody.left += m_iBorder;
  sBody.top += iTop;
  sBody.SetHeight(m_lBodyHeight / m_iLineHeight * m_iLineHeight);
  sBody.right -= m_iMarginRight + m_iBorder;
  if (iY < sBody.top || iY > sBody.bottom || iX < sBody.left ||
      iX > sBody.right)
    return false;
  bool bFound = false;
  int iLine = (iY - sBody.top) / m_iLineHeight;
  for (unsigned int i = 0u; i < USERCOL_COUNT; i++) {
    CUserPanel* pcPanel = &m_cPanels[i];
    if (pcPanel->m_bVisible && iX >= pcPanel->m_sScreen.left &&
        iX <= pcPanel->m_sScreen.right) {
      *puColumn = i;
      if (psCell) {
        psCell->left = pcPanel->m_sWindow.left;
        psCell->right = pcPanel->m_sWindow.right;
      }
      bFound = true;
      unsigned int uLine = m_iTopLine + iLine;
      if (uLine < m_cEntries.m_uNodeCount) {
        *ppcNode = m_cEntries.GetNodeAt(uLine);
        if (psCell) {
          psCell->top = iTop + m_iLineHeight * iLine;
          psCell->SetHeight(m_iLineHeight);
        }
      } else
        bFound = false;
      break;
    }
  }
  return bFound;
}

// FUNCTION: AOA_2_8_0 0x4819F0
// ?LayoutBars@CUserListDx@@AAEXPAUSRect@@@Z
void CUserListDx::LayoutBars(SRect* psWindow) {
  if (m_cBars.GetCount() == 0u) return;
  CGfxWin* pcBar = &m_cBars[USERBAR_SIZE];
  pcBar->MoveTo(m_iColumnsLeft + m_sColumns.m_iWidth,
                psWindow->bottom - psWindow->top - SIZE_BAR_RISE);
  pcBar->SetSize(psWindow->right - m_iColumnsLeft - psWindow->left -
                     m_sColumns.m_iWidth + 1,
                 SIZE_BAR_HEIGHT);
  pcBar = &m_cBars[USERBAR_CLOSE];
  pcBar->MoveTo(m_sWindow.right - m_sWindow.left - CLOSE_BAR_LEFT,
                CLOSE_BAR_TOP);
  pcBar->SetSize(CLOSE_BAR_SIZE);
  pcBar = &m_cBars[USERBAR_COLUMNS];
  pcBar->MoveTo(m_iColumnsLeft, m_sWindow.bottom - m_iMarginBottom -
                                    m_sWindow.top - SIZE_BAR_RISE);
  pcBar->SetSize(m_sColumns.m_iWidth, COLUMNS_BAR_HEIGHT);
}

// Places the parts of the frame around the window, then the texts.
// FUNCTION: AOA_2_8_0 0x481AD0
// ?LayoutFrame@CUserListDx@@AAEXPAUSRect@@@Z
void CUserListDx::LayoutFrame(SRect* psScreen) {
  m_cBackFrame.SetFramePosition(m_iBackFrame, psScreen, FRAME_BEVEL, 0, 1.0f);
  int iWidth = psScreen->GetWidth() - m_iMarginRight;
  int iHeight = psScreen->GetHeight() - m_iMarginBottom;
#line LINE_IN(1726, 1726, 1729)
  AOA_ASSERT(m_lBodyHeight);
  SRect sCorner;
  sCorner.SetPosSize(psScreen->left, psScreen->top, m_sCorner.m_iWidth,
                     m_sCorner.m_iHeight);
  int iRight = iWidth - sCorner.GetWidth();
  int iBottom = iHeight - sCorner.GetHeight();
  m_cBackground.SetPosition(m_cFrameParts[USERPART_TOP_LEFT].m_iVertex,
                            &sCorner, 0, 1.0f);
  {
    SRect sRect;
    sRect = sCorner;
    sRect.Offset(iRight, 0);
    SetPartPosition(m_cFrameParts[USERPART_TOP_RIGHT].m_iVertex, sRect);
  }
  {
    SRect sRect;
    sRect = sCorner;
    sRect.Offset(iRight, iBottom);
    SetPartPosition(m_cFrameParts[USERPART_BOTTOM_RIGHT].m_iVertex, sRect);
  }
  {
    SRect sRect;
    sRect = sCorner;
    sRect.Offset(0, iBottom);
    SetPartPosition(m_cFrameParts[USERPART_BOTTOM_LEFT].m_iVertex, sRect);
  }
  SRect sSide;
  sSide.SetPosSize(psScreen->left, psScreen->top + sCorner.GetHeight(),
                   m_iBorder, iBottom - sCorner.GetHeight());
  m_cBackground.SetPosition(m_cFrameParts[USERPART_LEFT].m_iVertex, &sSide, 0,
                            1.0f);
  int iMove = iWidth - m_iBorder;
  {
    SRect sRect;
    sRect = sSide;
    sRect.Offset(iMove, 0);
    SetPartPosition(m_cFrameParts[USERPART_RIGHT].m_iVertex, sRect);
  }
  sSide.SetPosSize(psScreen->left + sCorner.GetWidth(), psScreen->top,
                   iWidth - (sCorner.GetWidth() << 1), m_iBorder);
  m_cBackground.SetPosition(m_cFrameParts[USERPART_TOP].m_iVertex, &sSide, 0,
                            1.0f);
  iMove = iHeight - m_iBorder;
  {
    SRect sRect;
    sRect = sSide;
    sRect.Offset(0, iMove);
    SetPartPosition(m_cFrameParts[USERPART_BOTTOM].m_iVertex, sRect);
  }
  Layout();
}

// FUNCTION: AOA_2_8_0 0x481DF0
// ?LayoutSlider@CUserListDx@@AAEXPAUSRect@@@Z
void CUserListDx::LayoutSlider(SRect* psScreen) {
  SRect sPart = *psScreen;
  CUserPanel* pcPanel = &m_cPanels[USERPANEL_SLIDER];
  sPart.SetHeight(m_iSliderEnd);
  m_cPanelList.SetPosition(pcPanel->m_sQuad.m_iVertex, &sPart, 0, 1.0f);
  int iMiddle = psScreen->GetHeight() - (m_iSliderEnd << 1);
  sPart.Offset(0, m_iSliderEnd);
  sPart.SetHeight(iMiddle);
  m_cPanelList.SetPosition(pcPanel->m_sQuad.m_iVertex + RECT_CORNERS, &sPart, 0,
                           1.0f);
  sPart.Offset(0, iMiddle);
  sPart.SetHeight(m_iSliderEnd);
  m_cPanelList.SetPosition(pcPanel->m_sQuad.m_iVertex + 2 * RECT_CORNERS,
                           &sPart, 0, 1.0f);
}

// Lets the bar with the buttons of the columns slide out below the window, or
// back in.
// FUNCTION: AOA_2_8_0 0x481EE0
// ?FadeColumns@CUserListDx@@AAEXK@Z
void CUserListDx::FadeColumns(DWORD dwNow) {
  CUserPanel* pcFirst = &m_cPanels[USERPANEL_FIRST_COLUMN];
  unsigned int uElapsed = pcFirst->m_sQuad.m_dwFadeStart
                              ? dwNow - pcFirst->m_sQuad.m_dwFadeStart
                              : 0u;
  if (uElapsed > USERLIST_FADE_TIME) uElapsed = USERLIST_FADE_TIME;
  SRect* psScreen = &m_sScreen;
  int iX = m_iColumnsLeft + COLUMN_BTNS_INDENT;
  int iTop = m_sWindow.bottom - m_iMarginBottom - m_sWindow.top + 1;
  unsigned int uHeight = pcFirst->m_sWindow.GetHeight();
  int iButtonTop = iTop - uHeight;
  iTop -= m_sColumns.m_iHeight;
  unsigned int i;
  if (!pcFirst->m_bFadeOut) {
    unsigned int uDown = uHeight * uElapsed / USERLIST_FADE_TIME;
    iTop += m_sColumns.m_iHeight * uElapsed / USERLIST_FADE_TIME;
    unsigned int uAlpha = uElapsed * COLOR_MAX / USERLIST_FADE_TIME;
    for (i = USERPANEL_FIRST_COLUMN; i <= USERPANEL_LAST_COLUMN; i++) {
      if (!m_bDetails && (i == USERPANEL_COLUMN(USERCOL_SHIELDS) ||
                          i == USERPANEL_COLUMN(USERCOL_FPS)))
        continue;
      CUserPanel* pcPanel = &m_cPanels[i];
      if (pcFirst->m_bFading) {
        if (uElapsed == 0u) pcPanel->Show(true);
        m_cPanelList.SetColor(pcPanel->m_sQuad.m_iVertex, RECT_CORNERS,
                              uAlpha << ALPHA_SHIFT | COLOR_RGB_MASK);
      }
      pcPanel->MoveTo(iX, uDown + iButtonTop);
      iX += pcPanel->m_sWindow.GetWidth();
    }
    m_cBackground.SetColor(m_cFrameParts[USERPART_COLUMNS_LEFT].m_iVertex,
                           SLICED_CORNERS,
                           uAlpha << ALPHA_SHIFT | COLOR_RGB_MASK);
  } else {
    unsigned int uDown =
        uHeight * (USERLIST_FADE_TIME - uElapsed) / USERLIST_FADE_TIME;
    iTop += m_sColumns.m_iHeight * (USERLIST_FADE_TIME - uElapsed) /
            USERLIST_FADE_TIME;
    unsigned int uAlpha =
        (USERLIST_FADE_TIME * COLOR_MAX - uElapsed * COLOR_MAX) /
        USERLIST_FADE_TIME;
    for (i = USERPANEL_FIRST_COLUMN; i <= USERPANEL_LAST_COLUMN; i++) {
      if (!m_bDetails && (i == USERPANEL_COLUMN(USERCOL_SHIELDS) ||
                          i == USERPANEL_COLUMN(USERCOL_FPS)))
        continue;
      CUserPanel* pcPanel = &m_cPanels[i];
      if (pcFirst->m_bFading) {
        if (uElapsed == USERLIST_FADE_TIME) pcPanel->Show(false);
        m_cPanelList.SetColor(pcPanel->m_sQuad.m_iVertex, RECT_CORNERS,
                              uAlpha << ALPHA_SHIFT | COLOR_RGB_MASK);
      }
      // the original moves the first button here, not pcPanel
      pcFirst->MoveTo(iX, uDown + iButtonTop);
      iX += pcPanel->m_sWindow.GetWidth();
    }
    m_cBackground.SetColor(m_cFrameParts[USERPART_COLUMNS_LEFT].m_iVertex,
                           SLICED_CORNERS,
                           uAlpha << ALPHA_SHIFT | COLOR_RGB_MASK);
  }

  // the frame below the window
  SRect sCorner, sRect, sMiddle;
  sCorner.SetPosSize(psScreen->left + m_iColumnsLeft, psScreen->top + iTop,
                     m_sCorner.m_iWidth, m_sCorner.m_iHeight);
  sMiddle.SetPosSize(sCorner.left + m_sCorner.m_iWidth,
                     sCorner.bottom - m_iBorder + 1,
                     m_sColumns.m_iWidth - m_sCorner.m_iWidth * 2, m_iBorder);
  int iMove = m_sColumns.m_iWidth - sCorner.GetWidth();
  m_cBackground.SetPosition(m_cFrameParts[USERPART_COLUMNS_LEFT].m_iVertex,
                            &sCorner, 0, 1.0f);
  sRect = sCorner;
  sRect.Offset(iMove, 0);
  SetPartPosition(m_cFrameParts[USERPART_COLUMNS_RIGHT].m_iVertex, sRect);
  m_cBackground.SetPosition(m_cFrameParts[USERPART_COLUMNS_BOTTOM].m_iVertex,
                            &sMiddle, 0, 1.0f);
  if (pcFirst->m_sQuad.m_dwFadeStart == 0u)
    pcFirst->m_sQuad.m_dwFadeStart = dwNow;
  if (uElapsed == USERLIST_FADE_TIME) pcFirst->m_bFading = false;
}

// Fades the close button in or out, as its m_bFadeOut says.
// FUNCTION: AOA_2_8_0 0x482300
// ?FadeClose@CUserListDx@@AAEXK@Z
void CUserListDx::FadeClose(DWORD dwNow) {
  CUserPanel* pcPanel = &m_cPanels[USERPANEL_CLOSE];
  unsigned int uElapsed = pcPanel->m_sQuad.m_dwFadeStart
                              ? dwNow - pcPanel->m_sQuad.m_dwFadeStart
                              : 0u;
  if (uElapsed > USERLIST_FADE_TIME) uElapsed = USERLIST_FADE_TIME;
  DWORD dwColor = pcPanel->m_bHover ? HOVER_TINT : COLOR_RGB_MASK;
  if (!pcPanel->m_bFadeOut) {
    if (pcPanel->m_bFading) {
      if (uElapsed == 0u) pcPanel->Show(true);
      m_cPanelList.SetColor(
          pcPanel->m_sQuad.m_iVertex, RECT_CORNERS,
          (uElapsed * COLOR_MAX / USERLIST_FADE_TIME) << ALPHA_SHIFT | dwColor);
    }
  } else if (pcPanel->m_bFading) {
    if (uElapsed == USERLIST_FADE_TIME) pcPanel->Show(false);
    m_cPanelList.SetColor(
        pcPanel->m_sQuad.m_iVertex, RECT_CORNERS,
        ((USERLIST_FADE_TIME * COLOR_MAX - uElapsed * COLOR_MAX) /
         USERLIST_FADE_TIME)
                << ALPHA_SHIFT |
            dwColor);
  }
  if (pcPanel->m_sQuad.m_dwFadeStart == 0u)
    pcPanel->m_sQuad.m_dwFadeStart = dwNow;
  if (uElapsed == USERLIST_FADE_TIME) pcPanel->m_bFading = false;
}

// Fits the slider's length and place to the number of players and the first
// line that is shown.
// FUNCTION: AOA_2_8_0 0x4823F0
// ?UpdateSlider@CUserListDx@@AAEXXZ
void CUserListDx::UpdateSlider() {
  int iTotal = m_iLineHeight * m_cEntries.m_uNodeCount;
  int iView = m_lBodyHeight;
  if (iTotal < iView) iTotal = iView;
  if (iTotal == 0) return;
  CUserPanel* pcSlider = &m_cPanels[USERPANEL_SLIDER];
  m_iSliderLength = m_iTrackLength * iView / iTotal;
  if (m_iSliderLength < USERLIST_LEAST_SLIDER)
    m_iSliderLength = USERLIST_LEAST_SLIDER;
  int iFree = m_iTrackLength - m_iSliderLength;
  if (iFree < 0) iFree = 0;
  int iLines = m_cEntries.GetCount() - iView / m_iLineHeight - 1u;
  int iPos;
  if (iLines < 0 || iLines == 0)
    iPos = 0;
  else
    iPos = m_iTopLine * iFree / iLines;
  pcSlider->SetSize(pcSlider->m_sWindow.GetWidth(), m_iSliderLength);
  pcSlider->MoveTo(m_sWindow.right - m_iMarginRight -
                       pcSlider->m_sWindow.right - m_sWindow.left +
                       pcSlider->m_sWindow.left,
                   m_iTrackTop + iPos);
}

// The slider was moved to psSlider: shows the lines that belong to that place.
// FUNCTION: AOA_2_8_0 0x4824E0
// ?ScrollTo@CUserListDx@@AAEXPAUSRect@@@Z
void CUserListDx::ScrollTo(SRect* psSlider) {
  int iVisible = m_lBodyHeight / m_iLineHeight;
  int iRange = (m_cEntries.m_uNodeCount - iVisible) * m_iLineHeight;
  if (iRange < 0) iRange = 0;
  int iSpan = psSlider->top + (m_iTrackLength - psSlider->bottom) - 1;
  int iTop;
  if (iSpan > 0)
    iTop = (psSlider->top - m_iTrackTop) * iRange / (m_iLineHeight * iSpan);
  else
    iTop = 0;
  if (m_iTopLine != iTop) {
    m_iTopLine = iTop;
    int i = 0;
    for (CLinkIDNode<SUserEntry, unsigned int>* pcNode =
             m_cEntries.m_pcFirstNode;
         pcNode; pcNode = pcNode->m_pcNext, i++) {
      if (i < m_iTopLine || i >= m_iTopLine + iVisible)
        pcNode->m_pcItem->m_iLine = -1;
    }
    DrawTexts();
  }
  ClearHidden();
}

// The window or one of its parts has moved: its vertices follow.
// FUNCTION: AOA_2_8_0 0x482590
// ?OnWinScreenMoved@CUserListDx@@UAEXPAUSWinRef@@PAUSRect@@@Z
void CUserListDx::OnWinScreenMoved(SWinRef* pcRef, SRect* psScreen) {
  DWORD dwKind = pcRef->m_dwTag & USERTAG_KIND;
  unsigned int uIndex = pcRef->m_dwTag & USERTAG_INDEX;
  if (pcRef->m_iId == GetId()) {
    LayoutFrame(psScreen);
    FadeColumns(0u);
    FadeClose(0u);
  } else if (dwKind == USERTAG_HOVER) {
  } else if (dwKind == USERTAG_SLIDER)
    LayoutSlider(psScreen);
  else if (dwKind == USERTAG_COLUMN || dwKind == USERTAG_HEADER ||
           dwKind == USERTAG_CLOSE)
    m_cPanelList.SetPosition(m_cPanels[uIndex].m_sQuad.m_iVertex, psScreen, 0,
                             1.0f);
  else if (dwKind == USERTAG_SIZEBAR) {
    CUserPanel* pcPanel = &m_cPanels[uIndex];
    m_cPanelList.SetPosition(pcPanel->m_sQuad.m_iVertex, psScreen, 0, 1.0f);
    int iHeight = psScreen->GetHeight();
    m_cPanelList.SetVertexRHW(pcPanel->m_sQuad.m_iVertex + 2,
                              (float)(psScreen->right - iHeight),
                              (float)psScreen->bottom, 0, 1.0f);
    m_cPanelList.SetVertexRHW(pcPanel->m_sQuad.m_iVertex + 3,
                              (float)(psScreen->left + iHeight),
                              (float)psScreen->bottom, 0, 1.0f);
  } else if (dwKind == USERTAG_CELL) {
    if (m_iHoverSeg >= 0) {
      SBodySeg* psSeg = &m_cBody[m_iHoverSeg];
      psSeg->m_cList.SetPosition(psSeg->m_iVertices, psScreen, 0, 1.0f);
    }
  }
}

// FUNCTION: AOA_2_8_0 0x482760
// ?OnWinMoved@CUserListDx@@UAEXPAUSWinRef@@PAUSRect@@@Z
void CUserListDx::OnWinMoved(SWinRef* pcRef, SRect* psWindow) {
  if ((pcRef->m_dwTag & USERTAG_KIND) == USERTAG_SLIDER) ScrollTo(psWindow);
}

// The window or one of its parts has another size: all that hangs on it
// follows.
// FUNCTION: AOA_2_8_0 0x482790
// ?OnWinSized@CUserListDx@@UAEXPAUSWinRef@@PAUSRect@@1@Z
void CUserListDx::OnWinSized(SWinRef* pcRef, SRect* psWindow, SRect* psScreen) {
  DWORD dwKind = pcRef->m_dwTag & USERTAG_KIND;
  unsigned int uIndex = pcRef->m_dwTag & USERTAG_INDEX;
  if (pcRef->m_iId == GetId()) {
    AdjustBodySize();
    LayoutFrame(psScreen);
    m_cPanels[USERPANEL_CLOSE].MoveTo(
        m_sWindow.GetWidth() - m_cPanels[USERPANEL_CLOSE].m_sWindow.GetWidth() -
            m_iMarginRight + CLOSE_BTN_OUTSIDE,
        PLAYERLIST_CLOSE_BTN_TOP);
    FadeClose(0u);
    FadeColumns(0u);
    m_iTrackLength = m_sWindow.bottom - m_iTrackBottom - m_iMarginBottom -
                     m_sWindow.top - m_iTrackTop + 1;
    CUserPanel* pcPanel = &m_cPanels[USERPANEL_SLIDER];
    int iWidth = pcPanel->m_sWindow.GetWidth();
    SRect sLimits(0, 0, 0, 0);
    sLimits.SetPosSize(m_sWindow.GetWidth() - iWidth - m_iMarginRight,
                       m_iTrackTop, iWidth, m_iTrackLength);
    pcPanel->SetLimits(false, true, &sLimits);
    UpdateSlider();
    LayoutBars(psWindow);
    m_cPanels[USERPANEL_SIZEBAR].SetSize(
        m_sWindow.GetWidth(),
        m_cPanels[USERPANEL_SIZEBAR].m_sWindow.GetHeight());
    m_cPanels[USERPANEL_SIZEBAR].MoveTo(0, psWindow->GetHeight());
  } else if (dwKind == USERTAG_HOVER) {
  } else if (dwKind == USERTAG_SLIDER)
    LayoutSlider(psScreen);
  else if (dwKind == USERTAG_COLUMN)
    m_cPanelList.SetPosition(m_cPanels[uIndex].m_sQuad.m_iVertex, psScreen, 0,
                             1.0f);
  else if (dwKind == USERTAG_HEADER || dwKind == USERTAG_CLOSE)
    m_cPanelList.SetPosition(m_cPanels[uIndex].m_sQuad.m_iVertex, psScreen, 0,
                             1.0f);
  else if (dwKind == USERTAG_SIZEBAR) {
    CUserPanel* pcPanel = &m_cPanels[uIndex];
    m_cPanelList.SetPosition(pcPanel->m_sQuad.m_iVertex, psScreen, 0, 1.0f);
    int iHeight = psScreen->GetHeight();
    m_cPanelList.SetVertexRHW(pcPanel->m_sQuad.m_iVertex + 2,
                              (float)(psScreen->right - iHeight),
                              (float)psScreen->bottom, 0, 1.0f);
    m_cPanelList.SetVertexRHW(pcPanel->m_sQuad.m_iVertex + 3,
                              (float)(psScreen->left + iHeight),
                              (float)psScreen->bottom, 0, 1.0f);
  } else if (dwKind == USERTAG_CELL) {
    if (m_iHoverSeg >= 0) {
      SBodySeg* psSeg = &m_cBody[m_iHoverSeg];
      psSeg->m_cList.SetPosition(psSeg->m_iVertices, psScreen, 0, 1.0f);
    }
  }
}

// Brightens the part under the cursor; near the edges it also brings up the
// size bar, the close button or the buttons of the columns.
// FUNCTION: AOA_2_8_0 0x482AA0
// ?OnWinHover@CUserListDx@@UAEXPAUSWinRef@@_N@Z
void CUserListDx::OnWinHover(SWinRef* pcRef, bool bOn) {
  unsigned int uIndex = pcRef->m_dwTag & USERTAG_INDEX;
  DWORD dwKind = pcRef->m_dwTag & USERTAG_KIND;
  if (dwKind == USERTAG_HOVER) {
    if (uIndex == USERBAR_SIZE) {
      if (!m_cPanels[USERPANEL_SIZEBAR].m_bFocused)
        m_cPanels[USERPANEL_SIZEBAR].Show(bOn);
    } else if (uIndex == USERBAR_CLOSE) {
      CUserPanel* pcPanel = &m_cPanels[USERPANEL_CLOSE];
      pcPanel->m_bFadeOut = !bOn;
      pcPanel->m_sQuad.m_dwFadeStart = 0u;
      pcPanel->m_bFading = true;
    } else if (uIndex == USERBAR_COLUMNS) {
      CUserPanel* pcPanel = &m_cPanels[USERPANEL_FIRST_COLUMN];
      pcPanel->m_bFadeOut = !bOn;
      pcPanel->m_sQuad.m_dwFadeStart = 0u;
      pcPanel->m_bFading = true;
    }
  } else if (dwKind == USERTAG_SLIDER) {
    CUserPanel* pacPanels = m_cPanels.GetList();
    SRect sTex = pacPanels[USERPANEL_SLIDER].m_sTex;
    int iMove = pacPanels[USERPANEL_SLIDER].m_bHover ? SLIDER_HOVER_TEX : 0;
    if (iMove) {
      sTex.left += iMove;
      sTex.right += iMove;
    }
    sTex.SetHeight(m_iSliderEnd);
    m_cPanelList.SetTexRect(pacPanels[USERPANEL_SLIDER].m_sQuad.m_iVertex, 0,
                            &sTex, USERLIST_TEX_SIZE, USERLIST_TEX_SIZE);
    sTex.Offset(0, m_iSliderEnd);
    sTex.SetHeight(m_iSliderMiddle);
    m_cPanelList.SetTexRect(
        pacPanels[USERPANEL_SLIDER].m_sQuad.m_iVertex + RECT_CORNERS, 0, &sTex,
        USERLIST_TEX_SIZE, USERLIST_TEX_SIZE);
    sTex.Offset(0, m_iSliderMiddle);
    sTex.SetHeight(m_iSliderEnd);
    m_cPanelList.SetTexRect(
        pacPanels[USERPANEL_SLIDER].m_sQuad.m_iVertex + 2 * RECT_CORNERS, 0,
        &sTex, USERLIST_TEX_SIZE, USERLIST_TEX_SIZE);
  } else if (dwKind == USERTAG_COLUMN) {
    CUserPanel* pcPanel = &m_cPanels[uIndex];
    if (bOn)
      m_cPanelList.SetColor(pcPanel->m_sQuad.m_iVertex, RECT_CORNERS,
                            USERCOLOR_HOVER);
    else
      m_cPanelList.SetColor(pcPanel->m_sQuad.m_iVertex, RECT_CORNERS,
                            USERCOLOR_PLAIN);
  } else if (dwKind == USERTAG_HEADER || dwKind == USERTAG_CLOSE) {
    CUserPanel* pcPanel = &m_cPanels[uIndex];
    if (bOn)
      m_cPanelList.SetColor(pcPanel->m_sQuad.m_iVertex, RECT_CORNERS,
                            USERCOLOR_HOVER);
    else
      m_cPanelList.SetColor(pcPanel->m_sQuad.m_iVertex, RECT_CORNERS,
                            USERCOLOR_PLAIN);
  } else if (dwKind == USERTAG_SIZEBAR) {
    CUserPanel* pcPanel = &m_cPanels[uIndex];
    if (bOn)
      m_cPanelList.SetColor(pcPanel->m_sQuad.m_iVertex, RECT_CORNERS,
                            USERCOLOR_SIZEBAR_HOVER);
    else
      m_cPanelList.SetColor(pcPanel->m_sQuad.m_iVertex, RECT_CORNERS,
                            USERCOLOR_SIZEBAR);
  }
}

// Shown panels come first in the vertex list.
// FUNCTION: AOA_2_8_0 0x482D20
// ?WinChangedVisibile@CUserListDx@@UAEXPAUSWinRef@@_N@Z
void CUserListDx::WinChangedVisibile(SWinRef* pcRef, bool bOn) {
  unsigned int uIndex = pcRef->m_dwTag & USERTAG_INDEX;
  DWORD dwKind = pcRef->m_dwTag & USERTAG_KIND;
  if (dwKind == USERTAG_COLUMN || dwKind == USERTAG_CLOSE ||
      dwKind == USERTAG_HEADER || dwKind == USERTAG_SIZEBAR) {
    CUserPanel* pcPanel = &m_cPanels[uIndex];
    if (bOn) {
      int iTo = 0;
      unsigned int i;
      for (i = 0u; i < uIndex; i++) {
        if (m_cPanels[i].m_bVisible) {
          iTo += RECT_CORNERS;
          if (i == USERPANEL_SLIDER) iTo += 2 * RECT_CORNERS;
        }
      }
      int iFrom = pcPanel->m_sQuad.m_iVertex;
      pcPanel->m_sQuad.m_iVertex =
          m_cPanelList.MoveVertices(iFrom, iTo, RECT_CORNERS, false);
      for (i = 0u; i < USERPANEL_COUNT; i++) {
        if (i != uIndex) {
          int& riVertex = m_cPanels[i].m_sQuad.m_iVertex;
          if (riVertex >= pcPanel->m_sQuad.m_iVertex && riVertex < iFrom)
            riVertex += RECT_CORNERS;
        }
      }
      if (dwKind == USERTAG_COLUMN &&
          (uIndex == USERPANEL_COLUMN(USERCOL_SHIELDS) ||
           uIndex == USERPANEL_COLUMN(USERCOL_FPS)))
        m_sColumns.m_iWidth += pcPanel->m_sWindow.GetWidth();
    } else {
      int iFrom = pcPanel->m_sQuad.m_iVertex;
      pcPanel->m_sQuad.m_iVertex = m_cPanelList.MoveVertices(
          iFrom, m_cPanelList.GetVertexCount() - RECT_CORNERS, RECT_CORNERS,
          false);
      for (unsigned int i = 0u; i < USERPANEL_COUNT; i++) {
        if (i != uIndex) {
          int& riVertex = m_cPanels[i].m_sQuad.m_iVertex;
          if (riVertex >= iFrom) riVertex -= RECT_CORNERS;
        }
      }
      if (dwKind == USERTAG_COLUMN &&
          (uIndex == USERPANEL_COLUMN(USERCOL_SHIELDS) ||
           uIndex == USERPANEL_COLUMN(USERCOL_FPS)))
        m_sColumns.m_iWidth -= pcPanel->m_sWindow.GetWidth();
    }
    if (dwKind == USERTAG_COLUMN) LayoutBars(&m_sWindow);
  }
}

// A header sorts by its column, a button below shows or hides one, the size bar
// sets the height and the close button closes the window.
// FUNCTION: AOA_2_8_0 0x482F20
// ?OnPress@CUserListDx@@UAEXPAVCWinBtn@@_N1@Z
void CUserListDx::OnPress(CWinBtn* pcBtn, bool bDown, bool bInside) {
  if (bDown) {
    DWORD dwKind = pcBtn->GetTag() & USERTAG_KIND;
    if (dwKind == USERTAG_HEADER) {
      unsigned int uColumn = pcBtn->GetTag() & USERTAG_INDEX;
      SUserColumn* psColumn = FindColumn(uColumn);
      psColumn->m_bAscending = !psColumn->m_bAscending;
      Sort(uColumn, psColumn->m_bAscending);
    } else if (dwKind == USERTAG_COLUMN) {
      int iColumn = (pcBtn->GetTag() & USERTAG_INDEX) - USERPANEL_COLUMN(0);
      ShowColumn(iColumn, !m_cPanels[iColumn].m_bVisible);
    }
  } else {
    DWORD dwKind = pcBtn->GetTag() & USERTAG_KIND;
    if (dwKind == USERTAG_SIZEBAR) {
      g_cLog.Printf("SizeBarMoved (%d)", pcBtn->m_sWindow.top);
      int iHeight = pcBtn->m_sWindow.top;
      if (m_sWindow.GetHeight() != iHeight) {
        if (iHeight != m_sWindow.GetHeight()) {
          g_cLog.Printf("Resizing window (%d)", iHeight);
          SetSize(m_sWindow.GetWidth(), iHeight);
        }
        if (!m_cBars[USERBAR_SIZE].m_bHover)
          m_cPanels[USERPANEL_SIZEBAR].Show(false);
        ClearHidden();
        if (g_pcGfx && g_pcGfx->IsActive()) {
          // the lines that aren't used any more
          int lVisRowPerSeg = USERLIST_SEG_SIZE / m_iLineHeight;
          int lStartSeg = (int)m_cEntries.m_uNodeCount / lVisRowPerSeg;
          int lUsedRowCount = (int)m_cEntries.m_uNodeCount % lVisRowPerSeg;
          g_cLog.Printf(
              "Debug (ResizingDisplay) clearing offscreen texture space. "
              "lStartSeg(%d) lUsedRowCount(%d) lVisRowPerSeg(%d) SegCount(%d)",
              lStartSeg, lUsedRowCount, lVisRowPerSeg, m_cBody.GetCount());
          CDxImageMgr* pcImageMgr = g_pcGfx->m_pcImageMgr;
          if (lStartSeg < (int)m_cBody.GetCount()) {
            CDxSurface* pcTextTexture = pcImageMgr->GetTextureSurface(
                m_cBody[lStartSeg].m_dwTexture, NULL);
#line LINE_IN(2341, 2341, 2344)
            AOA_ASSERT(pcTextTexture);
            SRect sRect;
            sRect.SetPosSize(0, m_iLineHeight * lUsedRowCount,
                             USERLIST_TEX_SIZE,
                             (lVisRowPerSeg - lUsedRowCount) * m_iLineHeight);
            g_pcGfx->m_pcTextMgr->ClearTextSurface(pcTextTexture, &sRect);
            sRect.Offset(0, USERLIST_SEG_SIZE);
            g_pcGfx->m_pcTextMgr->ClearTextSurface(pcTextTexture, &sRect);
          }
          for (unsigned int i = lStartSeg + 1; i < m_cBody.GetCount(); i++) {
            CDxSurface* pcTextTexture =
                pcImageMgr->GetTextureSurface(m_cBody[i].m_dwTexture, NULL);
#line LINE_IN(2353, 2353, 2356)
            AOA_ASSERT(pcTextTexture);
            g_pcGfx->m_pcTextMgr->ClearTextSurface(pcTextTexture,
                                                   &pcTextTexture->m_rcArea);
          }
        }
        DrawTexts();
      }
    } else if (dwKind == USERTAG_CLOSE) {
      if (bInside) Show(false);
    }
  }
}

// Draws the ground, the texts, the frame and at last the buttons.
// FUNCTION: AOA_2_8_0 0x483280
// ?Draw@CUserListDx@@QAEXPAUIDirect3DDevice7@@@Z
void CUserListDx::Draw(IDirect3DDevice7* piDevice) {
  if (!m_bVisible) return;
  CDxRenderStates* pcStates = &g_pcGfx->m_c3DSurface.m_cRenderStates;
  CDxStageStates* pcStages = &m_pc3D->m_cStageStates;
  pcStates->Set(D3DRENDERSTATE_SRCBLEND, D3DBLEND_SRCALPHA);
  pcStates->Set(D3DRENDERSTATE_DESTBLEND, D3DBLEND_INVSRCALPHA);
  pcStates->Set(D3DRENDERSTATE_ZENABLE, FALSE);
  pcStates->Set(D3DRENDERSTATE_ALPHABLENDENABLE, TRUE);
  pcStages->Set(0u, D3DTSS_COLOROP, D3DTOP_SELECTARG2);
  pcStages->Set(0u, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
  pcStages->Set(0u, D3DTSS_ALPHAOP, D3DTOP_SELECTARG2);
  pcStages->Set(0u, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
  m_cBackFrame.Draw(piDevice, -1);
  pcStages->Set(0u, D3DTSS_COLOROP, D3DTOP_MODULATE);
  pcStages->Set(0u, D3DTSS_COLORARG1, D3DTA_TEXTURE);
  pcStages->Set(0u, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
  pcStages->Set(0u, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
  pcStages->Set(0u, D3DTSS_MINFILTER, D3DTFN_POINT);
  pcStages->Set(0u, D3DTSS_MAGFILTER, D3DTFG_POINT);
  for (unsigned int i = 0u; i < m_cBody.GetCount(); i++) {
    SBodySeg* psSeg = &m_cBody[i];
    if (psSeg->m_bShown) {
      g_pcGfx->m_pcImageMgr->SetCurrentTexture(psSeg->m_dwTexture, 0, 0);
      int iVertices = psSeg->m_iVertices;
      if (m_cHoverCell.m_bVisible && m_iHoverSeg == i)
        iVertices += RECT_CORNERS;
      psSeg->m_cList.DrawCount(piDevice, iVertices,
                               (iVertices >> 2) * INDICES_PER_RECT, 0u);
    }
  }
  m_cTexture.Select(0u);
  m_cBackground.Draw(piDevice, 0u);
  int iVertices = 0;
  for (unsigned int j = 0u; j < USERPANEL_COUNT; j++) {
    if (m_cPanels[j].m_bVisible) {
      iVertices += RECT_CORNERS;
      if (j == USERPANEL_SLIDER) iVertices += 2 * RECT_CORNERS;
    }
  }
  m_cPanelList.DrawCount(piDevice, iVertices,
                         (iVertices >> 2) * INDICES_PER_RECT, 0u);
  pcStates->Set(D3DRENDERSTATE_ALPHABLENDENABLE, FALSE);
  pcStates->Set(D3DRENDERSTATE_ZENABLE, TRUE);
}

// The list code for the types above.
// TEMPLATE: AOA_2_8_0 0x483470
// ??1?$CVarArray@USBodySeg@CUserListDx@@@@QAE@XZ
// TEMPLATE: AOA_2_8_0 0x4834B0
// ?AddNode@?$CLinkIDList@USUserEntry@@I@@QAEPAV?$CLinkIDNode@USUserEntry@@I@@XZ
// TEMPLATE: AOA_2_8_0 0x483610
// ??1?$CVarArray@USUserColumn@@@@QAE@XZ
// TEMPLATE: AOA_2_8_0 0x483650
// ?AddNode@?$CLinkIDList@USUserColumn@@I@@QAEPAV?$CLinkIDNode@USUserColumn@@I@@XZ
// TEMPLATE: AOA_2_8_0 0x4837E0
// ?MoveBefore@?$CLinkIDNode@USUserEntry@@I@@QAEXPAV1@@Z
// SYNTHETIC: AOA_2_8_0 0x483940
// ??_G?$CLinkIDNode@USUserEntry@@I@@UAEPAXI@Z
// VTABLE: AOA_2_8_0 0x595EA8
// class CLinkIDNode<SUserEntry, unsigned int>
// SYNTHETIC: AOA_2_8_0 0x483A70
// ??_G?$CLinkIDNode@USUserColumn@@I@@UAEPAXI@Z
// VTABLE: AOA_2_8_0 0x595EB0
// class CLinkIDNode<SUserColumn, unsigned int>
// FUNCTION: AOA_2_8_0 0x483BA0
// ??1SUserEntry@@QAE@XZ
// FUNCTION: AOA_2_8_0 0x483C50
// ??1SUserColumn@@QAE@XZ
// TEMPLATE: AOA_2_8_0 0x483C80
// ?Add@?$CVarArray@USBodySeg@CUserListDx@@@@QAEIIPBUSBodySeg@CUserListDx@@@Z
// TEMPLATE: AOA_2_8_0 0x483ED0
// ?Remove@?$CVarArray@VCUserPanel@@@@QAEXJJ@Z
// TEMPLATE: AOA_2_8_0 0x484160
// ?Add@?$CVarArray@VCUserPanel@@@@QAEIIPBVCUserPanel@@@Z
// TEMPLATE: AOA_2_8_0 0x484580
// ?Remove@?$CVarArray@VCGfxWin@@@@QAEXJJ@Z
// TEMPLATE: AOA_2_8_0 0x4849E0
// ?Add@?$CVarArray@VCGfxWin@@@@QAEIIPBVCGfxWin@@@Z
// TEMPLATE: AOA_2_8_0 0x484E80
// ?Remove@?$CVarArray@USUserFramePart@@@@QAEXJJ@Z
// TEMPLATE: AOA_2_8_0 0x484F80
// ?Add@?$CVarArray@USUserFramePart@@@@QAEIIPBUSUserFramePart@@@Z
// TEMPLATE: AOA_2_8_0 0x485120
// ?Remove@?$CVarArray@USUserColumn@@@@QAEXJJ@Z
// TEMPLATE: AOA_2_8_0 0x4852D0
// ?Remove@?$CVarArray@_N@@QAEXJJ@Z
// TEMPLATE: AOA_2_8_0 0x485390
// ?Remove@?$CVarArray@USRect@@@@QAEXJJ@Z
// TEMPLATE: AOA_2_8_0 0x485480
// ?Add@?$CVarArray@USRect@@@@QAEIIPBUSRect@@@Z
// SYNTHETIC: AOA_2_8_0 0x485600
// ??_ESBodySeg@CUserListDx@@QAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x485660
// ??0SBodySeg@CUserListDx@@QAE@XZ
// FUNCTION: AOA_2_8_0 0x485670
// ??1SBodySeg@CUserListDx@@QAE@XZ
// SYNTHETIC: AOA_2_8_0 0x485700
// ??_ECUserPanel@@UAEPAXI@Z
// SYNTHETIC: AOA_2_8_0 0x485760
// ??_ECGfxWin@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x47DDB0
// ??1CUserPanel@@UAE@XZ
// FUNCTION: AOA_2_8_0 0x4857C0
// ??_FCGfxWin@@QAEXXZ
// FUNCTION: AOA_2_9_2 0x46E020
// ??4CGfxWin@@QAEAAV0@ABV0@@Z

#if AOA_VERSION >= AOA_2_9_2
// here and not in the header, where one more name turns functions of other
// files
typedef char CheckUserPanel[sizeof(CUserPanel) == 0x164u ? 1 : -1];
typedef char CheckUserEntry[sizeof(SUserEntry) == 0x60u ? 1 : -1];
typedef char CheckUserListDx[sizeof(CUserListDx) == 0x530u ? 1 : -1];
#endif
