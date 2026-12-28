#line 2 "D:\\dv\\aoa\\src\\AoAClientCode\\CtrlCfgWin.cpp"
#if AOA_VERSION >= AOA_2_9_2
#line 2 "C:\\dv\\aoa\\src\\AoAClientCode\\CtrlCfgWin.cpp"
#endif
// AoAClientCode\CtrlCfgWin.cpp: the window that shows and changes what the keys
// and the joystick do.
#if AOA_VERSION >= AOA_2_8_2
#include <new>  // 2.8.2 has a header of the C++ library here
#endif
#include "AoAAssert.hpp"
#include "AoAScene.h"
#include "CtrlCfgWin.hpp"
#include "DxSurface.hpp"
#include "GameWndMgr.hpp"
#include "KeyActions.hpp"
#include "PlayerLoginInfo.hpp"
#include "Str.hpp"
#include "WinTypes.hpp"

#define CTRLCFG_TEX_SIZE 128  // CtrlCfg1.tga
// the screen width that the places are given for
#define KEYS_LAYOUT_WIDTH 1024
#define LAYOUT_SHIFT 10        // the same as a shift
#define KEYS_BOTTOM_SPACE 250  // below the table, of KEYS_LAYOUT_WIDTH
#define ACTION_COL_WIDTH 535   // the rest too
#define STATUS_BOTTOM_SPACE 55
#define STATUS_WIDTH 630
#define HEADING_LEFT 38
#define HEADING_TOP 27
#define TRIGGER_HEADING_LEFT 19   // from the end of the first column
#define TRIGGER_HEADING_SPACE 13  // and this many pixels
#define CTRLCFG_CELL_INDENT 12
#define ROW_HEIGHT 30  // of the list of keys
#define CTRLCFG_ROW_GAP 6
#define ROW_BACK_HEIGHT 25
#define ROW_BACKS 3      // rectangles behind a row: action, trigger, buttons
#define ROW_BACK_GAP 10  // between the first two
#define ROW_BACK_CUT 12  // the first one ends in front of the column's end
#define ROW_BUTTONS_WIDTH 68  // the third one and the border
#define KEYS_LEFT 2
#define KEYS_TOP 94
#define KEYS_RIGHT_SPACE 21     // for the slider
#define KEYS_BORDERS 104        // the table's height without its rows
#define KEYS_TOP_SPACE 86       // above the rows, when their number is counted
#define KEYS_END_SPACE 13       // and below them
#define TRIGGER_RIGHT_SPACE 69  // right of the second column's text
#define KEYS_BORDER 8
#define KEYS_TEXT_TOP 5
#define SLIDER_WIDTH 17
#define SLIDER_SHORTER 15  // than the table
#define THUMB_CORNER_WIDTH 3
#define THUMB_CORNER_HEIGHT 4
#define KEYS_START_POS 100, 100  // until Setup
// the rows of m_cStatus: what happened, then more about it
#define STATUSROW_MESSAGE 0
#define STATUSROW_DETAILS 1
#define SAME_FIRST_ROW 2   // the actions with the same trigger
#define STATUSCOL_TEXT 0u  // its only column
#define ICON_PARTS 2       // rectangles of a button in a row
#define STATUS_TOP_GAP 5
#define STATUS_MARGIN 5
#define STATUS_ROW_GAP 3
#define STATUS_RIGHT_GAP 10
#define HEADING_WIDTH 100
#define HEADING_HEIGHT 24
#define HEADING_NOTE_WIDTH 256
#define HEADING_NOTE_HEIGHT 16
#define EDIT_LEFT_MARGIN 6
#define EDIT_TOP_MARGIN 3
#define EDIT_TOP_GAP 2  // from the top of the cell

#define GROUP_HEIGHT 24
#define GROUP_OVERLAP 5      // with the button in front of it
#define GROUP_TEXT_SPACE 16  // the button's width without its text
#define GROUP_DEFAULT_WIDTH 80
#define GROUP_CORNER 6  // both ways
#define GROUP_TEXT_LEFT 9
#define GROUP_TEXT_HEIGHT 17

#define ACTION_HEIGHT 31
#define ACTION_TEXT_SPACE 28  // the button's width without its text
#define ACTION_TEXT_LEFT 14
#define ACTION_TEXT_TOP 8
#define ACTION_CORNER 9
#define ACTION_RIGHT_GAP 15
#define ACTIONS_TOP_GAP 10
#define ACTIONS_GAP 5  // between the two

// the buttons in a row, from the right end of their cell
#define UNMAP_RIGHT 25
#define DEFAULT_RIGHT 50
#define DELETE_RIGHT 35
#define DUPLICATE_RIGHT 60
#define ROW_BTN_TOP 4
#define ROW_BTN_WIDTH 21
#define ROW_BTN_HEIGHT 14
#define ROW_ICON_LEFT 5
#define ROW_ICON_WIDTH 10

// how many rectangles the frames have

#define CTRLCFG_TEXT_COLOR 0x7E, 0xA8, 0xF5
#define LIST_COLOR 0x80, 0x80, 0x80
#define ON_COLOR 0x5D, 0x88, 0xCE
#define CTRLCFG_HINT_COLOR 0x40, 0x5E, 0x8F
#define OFF_COLOR 0x46, 0x46, 0x46
#define WARN_COLOR 0xFF, 0, 0
#define DIM_SCALE 0.7f  // of CTRLCFG_TEXT_COLOR
#define NOTE_COLOR 0x40, 0x40, 0x53
#define ACTION_COL_COLOR 0xBE, 0xC8, 0xB2
#define TRIGGER_COL_COLOR 0xBC, 0x9F, 0x81
#define GROUP_ON_COLOR 0xD2, 0xB1, 0x8F
#define EDIT_TEXT_COLOR 0xFF, 0xFF, 0xFF
#define CTRLCFG_EDIT_BACK_COLOR 0x80, 0x80, 0x80
#define STATUS_BACK_COLOR 0x80, 0x80, 0x80
#define ACTIONS_BACK_COLOR 0x5A, 0x5A, 0x5A
// a button under the mouse, pressed (the ones in a row) and else
#define BTN_ON_COLOR 0, 0xFF, 0
#define BTN_DOWN_COLOR 0xFF, 0, 0
#define BTN_OFF_COLOR 0xFF, 0xFF, 0xFF

// Places in CtrlCfg1.tga: x, y, width and height; a negative size mirrors the
// part. A group's button on show has other left and right parts.
#define TEX_GROUP_TOP_X 9
#define TEX_GROUP_TOP_SIZE 76, 6
#define TEX_GROUP_BOTTOM 9, 0, 64, 6
#define TEX_GROUP_SIDE_Y 10
#define TEX_GROUP_SIDE_WIDTH 6
#define TEX_GROUP_SIDE_HEIGHT 24
#define TEX_GROUP_OFF_Y 0x55
#define TEX_GROUP_ON_Y 0x4E
#define TEX_GROUP_OFF_X 0x3C
#define TEX_GROUP_ON_X 0x35
#define TEX_KEYS_TOPLEFT 0, 0, 8, 8
#define TEX_KEYS_BOTTOMLEFT 0, 0x4A, 8, 8
#define TEX_KEYS_TOPRIGHT 8, 0, -8, 8
#define TEX_KEYS_BOTTOMRIGHT 8, 0x4A, -8, 8
#define TEX_KEYS_TOP 9, 0, 64, 8
#define TEX_KEYS_BOTTOM 9, 8, 64, -8
#define TEX_KEYS_LEFT 0, 9, 8, 64
#define TEX_KEYS_RIGHT 8, 9, -8, 64
#define TEX_THUMB_TOPLEFT 0x5C, 0, 3, 4
#define TEX_THUMB_BOTTOMLEFT 0x5C, 0x1B, 3, 4
#define TEX_THUMB_TOPRIGHT 0x67, 0, 3, 4
#define TEX_THUMB_BOTTOMRIGHT 0x67, 0x1B, 3, 4
#define TEX_THUMB_TOP 0x5F, 0, 8, 4
#define TEX_THUMB_BOTTOM 0x5F, 0x1B, 8, 4
#define TEX_THUMB_LEFT 0x5C, 4, 3, 23
#define TEX_THUMB_RIGHT 0x67, 4, 3, 23
#define TEX_TRACK 0x25, 0x29, 16, 16
#define TEX_PLAIN_BACK 13, 0x29, 17, 15
#define TEX_ACTION_MIDDLE 0x5C, 0x26, 31, 31
#define TEX_ACTION_LEFT 0x3C, 0x26, 9, 31
#define TEX_ACTION_RIGHT 0x47, 0x26, 9, 31
#define TEX_ROW_ACTION 10, 10, 31, 24
#define TEX_ROW_TRIGGER 0x28, 10, -29, 24
#define TEX_ROW_BUTTONS 0x2A, 10, 10, 24
#define TEX_ROW_BTN 0x12, 0x70, 22, 15
#define TEX_ROW_ICONS_X 0x29u  // the first one; one per CTRLROW_
#define TEX_ROW_ICONS_STEP 12u
#define TEX_ROW_ICON_Y 0x70u
#define TEX_ROW_ICON_SIZE 11, 15
#define TEX_CARET 0x70, 0x70, 0x7F, 0x7F  // corners

// the columns of m_cKeys
#define KEYCOL_ACTION 0
#define KEYCOL_TRIGGER 1
#define CTRLBTN_INDEX 0x0000FFFFu  // of a tag; the rest is CTRLBTN_KIND

// FUNCTION: AOA_2_8_0 0x461CD0
// ??0CCtrlCfgWin@@QAE@XZ
CCtrlCfgWin::CCtrlCfgWin()
    : CGfxWin(NULL),
      m_cKeys(NULL),
      m_cStatus(NULL),
      m_cBlock(0),
      m_cRowBtns(true),
      m_cBtnBlock(0),
      m_cActions(true) {
  m_pc3D = NULL;
  m_pcKeyMgr = NULL;
  m_uTextureID = 0u;
  m_iTrack = 0;
  m_iThumb = m_iTrack;  // GUESS: see docs/guesses.md
  m_bShowHint = true;
  m_iGroup = 0;
  m_sTextColor.Set(CTRLCFG_TEXT_COLOR);
  m_sListColor.Set(LIST_COLOR);
  m_sDimColor = m_sTextColor;
  m_sDimColor.Scale(DIM_SCALE);
  m_sOnColor.Set(ON_COLOR);
  m_sHintColor.Set(CTRLCFG_HINT_COLOR);
  m_sOffColor.Set(OFF_COLOR);
  m_sWarnColor.Set(WARN_COLOR);
  m_uRows = 0u;
  m_iFrame = 0;
  m_iRowBacks = m_iFrame;  // GUESS: as above
  m_cBlock.Setup(VERTEX_SCREEN_COLOR_PICTURE);
  m_cBtnBlock.Setup(VERTEX_SCREEN_COLOR_PICTURE);
  SetCanActivate(true);
  Attach(this);
  m_cKeys.SetName("Key Table");
  AddChild(&m_cKeys, false);
  m_cKeys.MoveTo(KEYS_START_POS);
  m_cKeys.SetDrawNotify(this);
  m_cKeys.AddListener(this, this);
  m_cStatus.SetName("Status Table");
  AddChild(&m_cStatus, false);
  m_cStatus.SetDrawNotify(this);
  m_cStatus.AddListener(this, this);
  AddChild(&m_cSlider, false);
  m_cSlider.AddListener(this, this);
  m_cKeys.SetSlider(&m_cSlider);
  AddChild(&m_cEdit, false);
  m_cEdit.Show(false);
  m_cEdit.m_bReadOnly = true;
  m_cEdit.AddListener(this, this);
  m_cEdit.m_bHidesUnfocused = true;
  m_cEdit.SetMargins(EDIT_LEFT_MARGIN, EDIT_TOP_MARGIN, 0, 0);
  m_cActions.SetSize(CTRLACTION_COUNT);
  CVarArray<SCtrlActionBtn>& rcActions = m_cActions;
  for (unsigned int i = 0u; i < rcActions.GetCount(); i++) {
#if AOA_VERSION >= AOA_2_9_2  // the same, worded otherwise
    SCtrlActionBtn* psBtn = &rcActions[i];
#else
    SCtrlActionBtn* psBtn = &m_cActions[i];
#endif
    psBtn->m_pcBtn = new CWinBtn(NULL);
    psBtn->m_pcBtn->SetTag(CTRLBTN_ACTION | i);
    AddChild(psBtn->m_pcBtn, true);
    psBtn->m_pcBtn->AddListener(this, this);
  }
  m_iHintRow = 0;
}

// SYNTHETIC: AOA_2_8_0 0x4622A0
// ??_GCCtrlCfgWin@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x462490
// ??1CCtrlCfgWin@@UAE@XZ
CCtrlCfgWin::~CCtrlCfgWin() {}

// Lights the button under the mouse and shows in the last row what the small
// buttons in the list do.
// FUNCTION: AOA_2_8_0 0x462810
// ?OnWinHover@CCtrlCfgWin@@UAEXPAUSWinRef@@_N@Z
void CCtrlCfgWin::OnWinHover(SWinRef* pcRef, bool bOn) {
  if ((pcRef->m_dwTag & CTRLBTN_KIND) == CTRLBTN_GROUP) {
    int iBtn = pcRef->m_dwTag & CTRLBTN_INDEX;
    SCtrlGroupBtn* psBtn = &m_cGroups[iBtn];
    SWinColor sColor;
    if (bOn) {
      if (iBtn == m_iGroup) return;
      sColor = m_sOnColor;
    } else if (iBtn == m_iGroup)
      sColor = m_sHintColor;
    else
      sColor = m_sOffColor;
    m_cText.SetColor(psBtn->m_iLine, &sColor);
  } else if ((pcRef->m_dwTag & CTRLBTN_KIND) == CTRLBTN_ACTION) {
    SCtrlActionBtn* psBtn = &m_cActions[pcRef->m_dwTag & CTRLBTN_INDEX];
    if (bOn) {
      m_cBlock.SetColor(psBtn->m_iBlock, &SWinColor(BTN_ON_COLOR));
      m_cText.SetColor(psBtn->m_iLine, &m_sOnColor);
    } else {
      m_cBlock.SetColor(psBtn->m_iBlock, &SWinColor(BTN_OFF_COLOR));
      m_cText.SetColor(psBtn->m_iLine, &m_sOffColor);
    }
  } else {
    SWinColor sColor;
    if (bOn)
      sColor.Set(BTN_ON_COLOR);
    else
      sColor.Set(BTN_OFF_COLOR);
    if (pcRef->m_iId == m_cRowBtns[CTRLROW_DUPLICATE].m_pcBtn->GetId()) {
      m_cBtnBlock.SetColor(m_cRowBtns[CTRLROW_DUPLICATE].m_iIcon, &sColor);
      m_cBtnBlock.SetColor(m_cRowBtns[CTRLROW_DUPLICATE].m_iBack, &sColor);
      if (bOn) {
        m_cStatus.SetCell(
            m_iHintRow, STATUSCOL_TEXT,
            "Duplicate Action (allowing multiple triggers for same action)", 0u,
            NULL);
        return;
      }
    } else if (pcRef->m_iId == m_cRowBtns[CTRLROW_DELETE].m_pcBtn->GetId()) {
      m_cBtnBlock.SetColor(m_cRowBtns[CTRLROW_DELETE].m_iIcon, &sColor);
      m_cBtnBlock.SetColor(m_cRowBtns[CTRLROW_DELETE].m_iBack, &sColor);
      if (bOn) {
        m_cStatus.SetCell(m_iHintRow, STATUSCOL_TEXT,
                          "Delete Action (removes the action entry)", 0u, NULL);
        return;
      }
    } else if (pcRef->m_iId == m_cRowBtns[CTRLROW_UNMAP].m_pcBtn->GetId()) {
      m_cBtnBlock.SetColor(m_cRowBtns[CTRLROW_UNMAP].m_iIcon, &sColor);
      m_cBtnBlock.SetColor(m_cRowBtns[CTRLROW_UNMAP].m_iBack, &sColor);
      if (bOn) {
        m_cStatus.SetCell(m_iHintRow, STATUSCOL_TEXT,
                          "Unmap Trigger (removes associated key combination)",
                          0u, NULL);
        return;
      }
      m_cStatus.SetCell(m_iHintRow, STATUSCOL_TEXT, "", 0u, NULL);
    } else if (pcRef->m_iId == m_cRowBtns[CTRLROW_DEFAULT].m_pcBtn->GetId()) {
      m_cBtnBlock.SetColor(m_cRowBtns[CTRLROW_DEFAULT].m_iIcon, &sColor);
      m_cBtnBlock.SetColor(m_cRowBtns[CTRLROW_DEFAULT].m_iBack, &sColor);
      if (bOn) {
        m_cStatus.SetCell(m_iHintRow, STATUSCOL_TEXT,
                          "Retore default mapping (game default)", 0u, NULL);
        return;
      }
    } else
      return;
    m_cStatus.SetCell(m_iHintRow, STATUSCOL_TEXT, "", 0u, NULL);
  }
}

// FUNCTION: AOA_2_8_0 0x462B20
// ?WinChangedVisibile@CCtrlCfgWin@@UAEXPAUSWinRef@@_N@Z
void CCtrlCfgWin::WinChangedVisibile(SWinRef* pcRef, bool bOn) {
  if (pcRef->m_iId == GetId()) {
    if (bOn && m_pcKeyMgr) m_pcKeyMgr->ShowGroup(KEYGROUP_MOVEMENT);
    m_cEdit.Show(false);
  } else if (pcRef->m_iId == m_cEdit.GetId() && !bOn)
    m_pcKeyMgr->SetHelpBox(NULL);
}

// A button of a group shows its keys, one of the two actions saves the keys or
// restores the defaults, and the ones in a row change the key of that row.
// FUNCTION: AOA_2_8_0 0x462B80
// ?OnPress@CCtrlCfgWin@@UAEXPAVCWinBtn@@_N1@Z
void CCtrlCfgWin::OnPress(CWinBtn* pcBtn, bool bDown, bool bInside) {
  if ((pcBtn->GetTag() & CTRLBTN_KIND) == CTRLBTN_GROUP) {
    if (!bDown) return;
    int iBtn = pcBtn->GetTag() & CTRLBTN_INDEX;
    SCtrlGroupBtn* psBtn = &m_cGroups[iBtn];
    if (iBtn == m_iGroup) return;
    SRect sTop, sBottom, sLeft, sRight;
    sTop.SetPosSize(TEX_GROUP_TOP_X, TEX_GROUP_OFF_Y, TEX_GROUP_TOP_SIZE);
    sBottom.SetPosSize(TEX_GROUP_BOTTOM);
    sLeft.SetPosSize(TEX_GROUP_OFF_X, TEX_GROUP_SIDE_Y, TEX_GROUP_SIDE_WIDTH,
                     TEX_GROUP_SIDE_HEIGHT);
    sRight.SetPosSize(TEX_GROUP_OFF_X + TEX_GROUP_SIDE_WIDTH, TEX_GROUP_SIDE_Y,
                      -TEX_GROUP_SIDE_WIDTH, TEX_GROUP_SIDE_HEIGHT);
    m_cBlock.SetFrameTex(m_cGroups[m_iGroup].m_iBlock, &sTop, &sBottom, &sLeft,
                         &sRight, CTRLCFG_TEX_SIZE, CTRLCFG_TEX_SIZE);
    sTop.SetPosSize(TEX_GROUP_TOP_X, TEX_GROUP_ON_Y, TEX_GROUP_TOP_SIZE);
    sBottom.SetPosSize(TEX_GROUP_BOTTOM);
    sLeft.SetPosSize(TEX_GROUP_ON_X, TEX_GROUP_SIDE_Y, TEX_GROUP_SIDE_WIDTH,
                     TEX_GROUP_SIDE_HEIGHT);
    sRight.SetPosSize(TEX_GROUP_ON_X + TEX_GROUP_SIDE_WIDTH, TEX_GROUP_SIDE_Y,
                      -TEX_GROUP_SIDE_WIDTH, TEX_GROUP_SIDE_HEIGHT);
    m_cBlock.SetFrameTex(psBtn->m_iBlock, &sTop, &sBottom, &sLeft, &sRight,
                         CTRLCFG_TEX_SIZE, CTRLCFG_TEX_SIZE);
    CWinBtn* pcOld = m_cGroups[m_iGroup].m_pcBtn;
    SRect sRect = pcOld->m_sWindow;
    sRect.top++;
    pcOld->SetRect(&sRect);
    pcOld = psBtn->m_pcBtn;
    sRect = pcOld->m_sWindow;
    sRect.top--;
    pcOld->SetRect(&sRect);
    m_cBlock.BringToFront(psBtn->m_iBlock);
    SWinColor sColor(OFF_COLOR);
    for (int i = 0; i < (int)m_cGroups.GetCount(); i++) {
      if (i != iBtn) m_cText.SetColor(m_cGroups[i].m_iLine, &sColor);
    }
    sColor.Set(ON_COLOR);
    m_cText.SetColor(psBtn->m_iLine, &sColor);
    m_pcKeyMgr->ShowGroup(psBtn->m_iGroup);
  } else if ((pcBtn->GetTag() & CTRLBTN_KIND) == CTRLBTN_ACTION) {
    int iBtn = pcBtn->GetTag() & CTRLBTN_INDEX;
    SCtrlActionBtn* psBtn = &m_cActions[iBtn];
    if (iBtn == CTRLACTION_SAVE) {
      if (bDown) {
        m_cStatus.RemoveRows(0);
        g_pcScene->SaveKeymap(0);
        m_cText.SetColor(psBtn->m_iLine, &SWinColor(BTN_ON_COLOR));
        CStr cText;
        cText.Format("Keymap saved (.\\%s\\%s.kmp)...", g_cLoginInfo.GetName(),
                     g_cLoginInfo.GetName());
        m_cStatus.SetCell(STATUSROW_MESSAGE, STATUSCOL_TEXT, cText, 0u,
                          &m_sTextColor);
      } else
        m_cText.SetColor(psBtn->m_iLine,
                         bInside ? &m_sHintColor : &m_sOffColor);
    } else if (iBtn == CTRLACTION_DEFAULTS) {
      if (bDown) {
        m_cStatus.RemoveRows(0);
        m_pcKeyMgr->RestoreDefaults();
        m_cStatus.SetCell(STATUSROW_MESSAGE, STATUSCOL_TEXT,
                          "Default mappings restored", 0u, &m_sTextColor);
        m_pcKeyMgr->ShowGroup(m_cGroups[m_iGroup].m_iGroup);
      } else
        m_cText.SetColor(psBtn->m_iLine,
                         bInside ? &m_sHintColor : &m_sOffColor);
    }
  } else if (bDown) {
    if (pcBtn->m_sRef.m_iId == m_cRowBtns[CTRLROW_DUPLICATE].m_pcBtn->GetId()) {
      DuplicateKey(pcBtn->GetTag());
      m_cBtnBlock.SetColor(m_cRowBtns[CTRLROW_DUPLICATE].m_iIcon,
                           &SWinColor(BTN_DOWN_COLOR));
      m_cBtnBlock.SetColor(m_cRowBtns[CTRLROW_DUPLICATE].m_iBack,
                           &SWinColor(BTN_DOWN_COLOR));
    } else if (pcBtn->m_sRef.m_iId ==
               m_cRowBtns[CTRLROW_DELETE].m_pcBtn->GetId()) {
      DeleteKey(pcBtn->GetTag());
      m_cBtnBlock.SetColor(m_cRowBtns[CTRLROW_DELETE].m_iIcon,
                           &SWinColor(BTN_DOWN_COLOR));
      m_cBtnBlock.SetColor(m_cRowBtns[CTRLROW_DELETE].m_iBack,
                           &SWinColor(BTN_DOWN_COLOR));
    } else if (pcBtn->m_sRef.m_iId ==
               m_cRowBtns[CTRLROW_UNMAP].m_pcBtn->GetId()) {
      UnmapKey(pcBtn->GetTag());
      m_cBtnBlock.SetColor(m_cRowBtns[CTRLROW_UNMAP].m_iIcon,
                           &SWinColor(BTN_DOWN_COLOR));
      m_cBtnBlock.SetColor(m_cRowBtns[CTRLROW_UNMAP].m_iBack,
                           &SWinColor(BTN_DOWN_COLOR));
    } else if (pcBtn->m_sRef.m_iId ==
               m_cRowBtns[CTRLROW_DEFAULT].m_pcBtn->GetId()) {
      RestoreKey(pcBtn->GetTag());
      m_cBtnBlock.SetColor(m_cRowBtns[CTRLROW_DEFAULT].m_iIcon,
                           &SWinColor(BTN_DOWN_COLOR));
      m_cBtnBlock.SetColor(m_cRowBtns[CTRLROW_DEFAULT].m_iBack,
                           &SWinColor(BTN_DOWN_COLOR));
    }
  }
}

// FUNCTION: AOA_2_8_0 0x4631B0
// ?OnWinSized@CCtrlCfgWin@@UAEXPAUSWinRef@@PAUSRect@@1@Z
void CCtrlCfgWin::OnWinSized(SWinRef* pcRef, SRect* psWindow, SRect* psScreen) {
  if (pcRef->m_iId == m_cKeys.GetId())
    Layout();
  else if ((pcRef->m_dwTag & CTRLBTN_KIND) == CTRLBTN_GROUP) {
    SCtrlGroupBtn* psBtn = &m_cGroups[pcRef->m_dwTag & CTRLBTN_INDEX];
    m_cBlock.SetFrame(psBtn->m_iBlock, psScreen,
                      &SWinPoint(GROUP_CORNER, GROUP_CORNER));
    SRect sText;
    sText.SetPosSize(psScreen->left, psScreen->top + GROUP_CORNER,
                     psScreen->GetWidth() - GROUP_CORNER, GROUP_TEXT_HEIGHT);
    sText.left += GROUP_TEXT_LEFT;
    sText.top++;
    m_cText.SetRect(psBtn->m_iLine, &sText);
  } else if (pcRef->m_iId != m_cEdit.GetId() &&
             pcRef->m_iId == m_cSlider.GetId())
    m_cBlock.SetRect(m_iTrack, psScreen);
}

// FUNCTION: AOA_2_8_0 0x4632A0
// ?OnWinScreenMoved@CCtrlCfgWin@@UAEXPAUSWinRef@@PAUSRect@@@Z
void CCtrlCfgWin::OnWinScreenMoved(SWinRef* pcRef, SRect* psScreen) {
  if (pcRef->m_iId == m_cKeys.GetId())
    Layout();
  else if (pcRef->m_iId == m_cSlider.GetId())
    m_cBlock.SetRect(m_iTrack, psScreen);
}

// FUNCTION: AOA_2_8_0 0x4632E0
// ?OnSlide@CCtrlCfgWin@@UAEXHHPAUSRect@@@Z
void CCtrlCfgWin::OnSlide(int iId, int iPos, SRect* psThumb) {
  m_cEdit.Show(false);
  m_cBlock.SetFrame(m_iThumb, psThumb,
                    &SWinPoint(THUMB_CORNER_WIDTH, THUMB_CORNER_HEIGHT));
  HideRowButtons();
}

// FUNCTION: AOA_2_8_0 0x463370
// ?OnKey@CCtrlCfgWin@@UAE_NPAVCKeyMgr@@@Z
bool CCtrlCfgWin::OnKey(CKeyMgr* pcKeyMgr) {
  if (!m_bVisible) return false;
  if (CGfxWin::OnKey(pcKeyMgr)) return true;
  bool bUsed = false;
  if (pcKeyMgr->m_bKeyDown) {
    if (m_cEdit.m_bVisible) {
      bUsed = true;
      switch (pcKeyMgr->m_byLastChar) {
        case '\r':
          OnEnter(m_cEdit.GetId(), &m_cEdit.m_cText);
          break;
        case VK_ESCAPE:
          m_cEdit.Show(false);
          break;
      }
    } else if (pcKeyMgr->m_byLastChar == VK_ESCAPE)
      g_pcScene->SaveKeymap(0);
  }
  return bUsed;
}

// A new key was typed for an action. If other actions have the same key, they
// are listed below; the key is taken in any case.
// FUNCTION: AOA_2_8_0 0x463420
// ?OnEnter@CCtrlCfgWin@@UAEXHPAVCStr@@@Z
void CCtrlCfgWin::OnEnter(int iId, CStr* pcText) {
  CKeyInfo cKey(0);
  if (m_pcKeyMgr->TextToKey(pcText, &cKey)) {
    m_pcKeyMgr->BindKey(m_cEdit.GetTag(), &cKey);
    CVarArray<CKeyInfo*> cSame(true);
    int iSame = m_pcKeyMgr->FindSame(&cKey, KEYCMP_BINDING, &cSame);
    if (iSame > 1) {
      m_cStatus.SetCell(STATUSROW_MESSAGE, STATUSCOL_TEXT, "...", 0u,
                        &m_sTextColor);
      m_cStatus.RemoveRows(STATUSROW_DETAILS);
      CStr cText;
      cText.Format("Multiple Trigger Asignments (%s):", pcText->Str());
      m_cStatus.SetCell(STATUSROW_DETAILS, STATUSCOL_TEXT, cText, 0u,
                        &m_sTextColor);
      for (int i = 0; i < iSame; i++)
        m_cStatus.SetCell(i + SAME_FIRST_ROW, STATUSCOL_TEXT,
                          cSame[i]->m_sData.acDesc, 0u, &m_sListColor);
    } else {
      int iRow = m_cKeys.FindRow(KEYCOL_TRIGGER, m_cEdit.GetTag());
      SWinTableCell* pcCell = m_cKeys.FindCell(iRow, KEYCOL_ACTION);
      if (pcCell) {
        CStr cText;
        cText.Format("Trigger changed (%s) : %s", pcCell->m_cText.Str(),
                     pcText->Str());
        m_cStatus.SetCell(STATUSROW_MESSAGE, STATUSCOL_TEXT, cText, 0u,
                          &m_sTextColor);
        m_cStatus.SetCell(STATUSROW_DETAILS, STATUSCOL_TEXT, NULL, 0u,
                          &m_sDimColor);
      }
    }
    m_cEdit.Show(false);
  }
}

// Shows the small buttons in the row under the mouse: duplicate and delete at
// the action, unmap and default at its key.
// FUNCTION: AOA_2_8_0 0x4636A0
// ?OnHover@CCtrlCfgWin@@UAEXHHPAUSWinTableCell@@_N@Z
void CCtrlCfgWin::OnHover(int iId, int iRow, SWinTableCell* pcCell, bool bOn) {
  if (iRow >= 0 && !m_cEdit.m_bVisible) {
    int iIndex = pcCell->m_pcRow->m_iIndex;
    if (iId == m_cKeys.GetId()) {
      PlaceRowButtons(iIndex);
      bool bShow = false;
      for (unsigned int i = 0u; i < m_cRowBtns.GetCount(); i++) {
        switch (i) {
          case CTRLROW_UNMAP:
          case CTRLROW_DEFAULT:
            bShow = pcCell->m_iCol == KEYCOL_TRIGGER && bOn;
            break;
          case CTRLROW_DELETE:
            bShow = pcCell->m_iCol == KEYCOL_ACTION && bOn;
            break;
          case CTRLROW_DUPLICATE:
            bShow = pcCell->m_iCol == KEYCOL_ACTION && bOn;
            break;
        }
        m_cRowBtns[i].m_pcBtn->Show(bShow);
        if (bShow) {
          m_cRowBtns[i].m_pcBtn->SetTag(iIndex);
          m_cBtnBlock.Show(m_cRowBtns[i].m_iBack);
          m_cBtnBlock.Show(m_cRowBtns[i].m_iIcon);
        } else {
          m_cBtnBlock.Hide(m_cRowBtns[i].m_iBack);
          m_cBtnBlock.Hide(m_cRowBtns[i].m_iIcon);
        }
      }
    }
  } else if (iRow == TABLEROW_LEFT_TABLE)
    HideRowButtons();
}

// FUNCTION: AOA_2_8_0 0x463840
// ?OnClick@CCtrlCfgWin@@UAEXHHPAUSWinTableCell@@PAVCGameWndMgr@@@Z
void CCtrlCfgWin::OnClick(int iId, int iRow, SWinTableCell* pcCell,
                          CGameWndMgr* pcMouse) {
  if (iId == m_cKeys.GetId() && pcCell->m_iCol == KEYCOL_TRIGGER) {
    if (pcMouse->m_sLeft.m_bPressed) {
      if (m_cEdit.m_bVisible) m_cEdit.OnChar('\r');
      HideRowButtons();
      m_cEdit.Show(true);
      m_cEdit.Clear();
      SRect* psScreenRect = &pcCell->m_sScreen;
#line 613
      AOA_ASSERT(psScreenRect);
      SRect sRect = *psScreenRect;
      sRect.top += EDIT_TOP_GAP;
      m_cEdit.SetRect(&sRect);
      m_cEdit.SetTag(pcCell->m_dwData);
      m_pcKeyMgr->SetHelpBox(&m_cEdit);
      if (m_bShowHint) {
        m_cStatus.SetCell(STATUSROW_MESSAGE, STATUSCOL_TEXT,
                          "Hint: You must hit the <Enter> key to apply a "
                          "change or <Esc> to discard a change.",
                          0u, &m_sWarnColor);
        m_bShowHint = false;
      }
    } else if (pcMouse->m_sRight.m_bPressed)
      m_cEdit.Show(false);
  }
}

// Sets up the key table, the status table below it, the two action buttons and
// the buttons of a row, sized after the screen.
// FUNCTION: AOA_2_8_0 0x4639A0
// ?Setup@CCtrlCfgWin@@QAEXPAVCDx3DSurface@@@Z
void CCtrlCfgWin::Setup(CDx3DSurface* pc3D) {
  m_pc3D = pc3D;
  m_uTextureID =
      g_pcGfx->GetImageMgr()->Load("ctrlcfg1.tga", false, false, false);
#line 642
  AOA_ASSERT(m_uTextureID);
  m_cText.Setup(g_pcGfx);
  m_cEdit.Setup(g_pcGfx, m_uTextureID, &SRect(TEX_CARET),
                &SWinPoint(CTRLCFG_TEX_SIZE, CTRLCFG_TEX_SIZE));
  m_cEdit.SetColors(&SWinColor(EDIT_TEXT_COLOR),
                    &SWinColor(CTRLCFG_EDIT_BACK_COLOR));

  int iWidth = pc3D->m_pcTarget->m_dwSurfWidth;
  int iHeight = pc3D->m_pcTarget->m_dwSurfHeight;
  SRect sKeys;
  sKeys.bottom = iWidth * KEYS_BOTTOM_SPACE / KEYS_LAYOUT_WIDTH;
  int iActionWidth = iWidth * ACTION_COL_WIDTH / KEYS_LAYOUT_WIDTH;

  SRect sTopLeft, sBottomLeft, sTopRight, sBottomRight, sTop, sBottom, sLeft,
      sRight;
  sTopLeft.SetPosSize(TEX_KEYS_TOPLEFT);
  sBottomLeft.SetPosSize(TEX_KEYS_BOTTOMLEFT);
  sTopRight.SetPosSize(TEX_KEYS_TOPRIGHT);
  sBottomRight.SetPosSize(TEX_KEYS_BOTTOMRIGHT);
  sTop.SetPosSize(TEX_KEYS_TOP);
  sBottom.SetPosSize(TEX_KEYS_BOTTOM);
  sLeft.SetPosSize(TEX_KEYS_LEFT);
  sRight.SetPosSize(TEX_KEYS_RIGHT);
  m_iFrame = m_cBlock.AddFrame(FRAME_PARTS_ALL, 0);
  m_cBlock.SetFrameTex(m_iFrame, &sTopLeft, &sBottomLeft, &sTopRight,
                       &sBottomRight, &sTop, &sBottom, &sLeft, &sRight,
                       CTRLCFG_TEX_SIZE, CTRLCFG_TEX_SIZE);

  SRect sRect;
  sKeys.Set(KEYS_LEFT, KEYS_TOP, iWidth - KEYS_RIGHT_SPACE,
            iHeight - sKeys.bottom - KEYS_TOP_SPACE);
  sRect = sKeys;
  m_uRows = (sRect.bottom - KEYS_END_SPACE) / ROW_HEIGHT;
  sRect.bottom = m_uRows * ROW_HEIGHT + KEYS_BORDERS;
  m_cKeys.SetMargins(KEYS_BORDER, KEYS_BORDER, KEYS_BORDER, KEYS_BORDER);
  m_cKeys.SetRect(&sRect);

  sRect.top = sRect.bottom + STATUS_TOP_GAP;
  sRect.bottom = iHeight - (iWidth * STATUS_BOTTOM_SPACE >> LAYOUT_SHIFT);
  sRect.left += KEYS_BORDER;
  sRect.right = sRect.left + (iWidth * STATUS_WIDTH >> LAYOUT_SHIFT);
  m_cStatus.SetRect(&sRect);
  int iBlock = m_cBlock.AddRects(1, 0);
  m_cBlock.SetRect(iBlock, &sRect);
  m_cBlock.SetColor(iBlock, &SWinColor(STATUS_BACK_COLOR));
  SRect sTex;
  sTex.SetPosSize(TEX_PLAIN_BACK);
  m_cBlock.SetTex(iBlock, &sTex, CTRLCFG_TEX_SIZE, CTRLCFG_TEX_SIZE);
  m_cStatus.SetMargins(STATUS_MARGIN, STATUS_MARGIN, STATUS_MARGIN,
                       STATUS_MARGIN);
  m_cStatus.SetRowGap(STATUS_ROW_GAP);
  m_cStatus.AddColumn("Messages", sRect.GetWidth(), 0);
  m_cStatus.SetCell(STATUSROW_MESSAGE, STATUSCOL_TEXT,
                    "Hint: Left click over 'Trigger' item to change mapping.",
                    0u, &m_sWarnColor);
  m_iHintRow = m_cStatus.GetLinesInView() - 1;
  m_cStatus.SetCell(m_iHintRow, STATUSCOL_TEXT, NULL, 0u, &m_sHintColor);

  iBlock = m_cBlock.AddRects(1, 0);
  sRect.left = sRect.right + STATUS_RIGHT_GAP;
  sRect.right = m_cKeys.m_sScreen.right - KEYS_BORDER;
  m_cBlock.SetRect(iBlock, &sRect);
  m_cBlock.SetTex(iBlock, &sTex, CTRLCFG_TEX_SIZE, CTRLCFG_TEX_SIZE);
  m_cBlock.SetColor(iBlock, &SWinColor(ACTIONS_BACK_COLOR));

  SRect sMiddle;
  SCtrlActionBtn* psBtn = &m_cActions[CTRLACTION_DEFAULTS];
  psBtn->m_iBlock = m_cBlock.AddFrame(FRAME_PARTS_BAR, 0);
  sMiddle.SetPosSize(TEX_ACTION_MIDDLE);
  sLeft.SetPosSize(TEX_ACTION_LEFT);
  sRight.SetPosSize(TEX_ACTION_RIGHT);
  m_cBlock.SetFrameTex(psBtn->m_iBlock, &sMiddle, &sLeft, &sRight,
                       CTRLCFG_TEX_SIZE, CTRLCFG_TEX_SIZE);
  psBtn->m_iLine = m_cText.Add("Restore Defaults", 0u, DXFONT_MEDIUM_SANS, NULL,
                               &m_sOffColor);
  SWinPoint sSize;
  sSize.Set(m_cText.GetSize(psBtn->m_iLine)->x,
            m_cText.GetSize(psBtn->m_iLine)->y);
  int iBtnWidth = sSize.x + ACTION_TEXT_SPACE;
  psBtn->m_iWidth = iBtnWidth;
  // an old variable takes the left edge: a new one would swap the operands of
  // the width sum
  iBlock = m_cKeys.m_sWindow.right - iBtnWidth - ACTION_RIGHT_GAP;
  sRect.SetPosSize(iBlock, m_cKeys.m_sWindow.bottom + ACTIONS_TOP_GAP,
                   iBtnWidth, ACTION_HEIGHT);
  psBtn->m_pcBtn->SetRect(&sRect);
  m_cBlock.SetFrame(psBtn->m_iBlock, &sRect,
                    &SWinPoint(ACTION_CORNER, ACTION_CORNER));
  sRect.left += ACTION_TEXT_LEFT;
  sRect.top += ACTION_TEXT_TOP;
  m_cText.SetRect(psBtn->m_iLine, &sRect);

  psBtn = &m_cActions[CTRLACTION_SAVE];
  psBtn->m_iBlock = m_cBlock.AddFrame(FRAME_PARTS_BAR, 0);
  m_cBlock.SetFrameTex(psBtn->m_iBlock, &sMiddle, &sLeft, &sRight,
                       CTRLCFG_TEX_SIZE, CTRLCFG_TEX_SIZE);
  psBtn->m_iLine =
      m_cText.Add("Save Changes", 0u, DXFONT_MEDIUM_SANS, NULL, &m_sOffColor);
  sSize.Set(m_cText.GetSize(psBtn->m_iLine)->x,
            m_cText.GetSize(psBtn->m_iLine)->y);
  iBtnWidth = sSize.x + ACTION_TEXT_SPACE;
  psBtn->m_iWidth = iBtnWidth;
  sRect.SetPosSize(m_cKeys.m_sWindow.right - iBtnWidth - ACTION_RIGHT_GAP,
                   sRect.bottom + ACTIONS_GAP, iBtnWidth, ACTION_HEIGHT);
  psBtn->m_pcBtn->SetRect(&sRect);
  m_cBlock.SetFrame(psBtn->m_iBlock, &sRect,
                    &SWinPoint(ACTION_CORNER, ACTION_CORNER));
  sRect.left += ACTION_TEXT_LEFT;
  sRect.top += ACTION_TEXT_TOP;
  m_cText.SetRect(psBtn->m_iLine, &sRect);

  m_iRowBacks = m_cBlock.AddRects(m_uRows * ROW_BACKS, 0);
  m_cSlider.SetPage(m_uRows);
  SRect sTex1, sTex2, sTex3;
  sTex1.SetPosSize(TEX_ROW_ACTION);
  sTex2.SetPosSize(TEX_ROW_TRIGGER);
  sTex3.SetPosSize(TEX_ROW_BUTTONS);
  int iLeftBack = m_iRowBacks;
  int iMidBack = m_iRowBacks + m_uRows;
  int iRightBack = m_iRowBacks + m_uRows * 2u;
  unsigned int i;
  for (i = 0u; i < m_uRows; i++) {
    m_cBlock.SetTex(iLeftBack + i, &sTex1, CTRLCFG_TEX_SIZE, CTRLCFG_TEX_SIZE);
    m_cBlock.SetTex(iMidBack + i, &sTex2, CTRLCFG_TEX_SIZE, CTRLCFG_TEX_SIZE);
    m_cBlock.SetTex(iRightBack + i, &sTex3, CTRLCFG_TEX_SIZE, CTRLCFG_TEX_SIZE);
  }

  sRect.SetPosSize(iWidth * HEADING_LEFT >> LAYOUT_SHIFT,
                   iWidth * HEADING_TOP >> LAYOUT_SHIFT, HEADING_WIDTH,
                   HEADING_HEIGHT);
  m_cText.Add("Actions", 0u, DXFONT_LARGE_SANS, &sRect, &m_sTextColor);
  sRect.top = sRect.bottom;
  sRect.bottom += HEADING_NOTE_HEIGHT;
  sRect.right = sRect.left + HEADING_NOTE_WIDTH;
  m_cText.Add("(description of event triggered by input)", 0u, DXFONT_SMALL,
              &sRect, &SWinColor(NOTE_COLOR));
  sRect.SetPosSize(
      (iWidth * TRIGGER_HEADING_LEFT >> LAYOUT_SHIFT) + m_cKeys.m_sScreen.left +
          iActionWidth + TRIGGER_HEADING_SPACE,
      iWidth * HEADING_TOP >> LAYOUT_SHIFT, HEADING_WIDTH, HEADING_HEIGHT);
  m_cText.Add("Triggers", 0u, DXFONT_LARGE_SANS, &sRect, &m_sTextColor);
  sRect.top = sRect.bottom;
  sRect.bottom += HEADING_NOTE_HEIGHT;
  sRect.right = sRect.left + HEADING_NOTE_WIDTH;
  m_cText.Add("(input combination keys/joystick)", 0u, DXFONT_SMALL, &sRect,
              &SWinColor(NOTE_COLOR));

  int iIndent = iWidth * CTRLCFG_CELL_INDENT >> LAYOUT_SHIFT;
  m_cKeys.AddColumn("Action", iActionWidth, 0);
  m_cKeys.SetColumnIndent(KEYCOL_ACTION, iIndent);
  m_cKeys.SetColumnColor(KEYCOL_ACTION, &SWinColor(ACTION_COL_COLOR));
  m_cKeys.AddColumn("Trigger",
                    m_cKeys.m_sInner.right - m_cKeys.m_sInner.left -
                        iActionWidth - TRIGGER_RIGHT_SPACE,
                    1);
  m_cKeys.SetColumnHover(KEYCOL_TRIGGER, true);
  m_cKeys.SetColumnIndent(KEYCOL_TRIGGER, iIndent);
  m_cKeys.SetColumnColor(KEYCOL_TRIGGER, &SWinColor(TRIGGER_COL_COLOR));
  m_cKeys.SetRowHeight(ROW_HEIGHT - CTRLCFG_ROW_GAP);
  m_cKeys.SetRowGap(CTRLCFG_ROW_GAP);
  m_cKeys.m_iTextY = KEYS_TEXT_TOP;

  m_iTrack = m_cBlock.AddRects(1, 0);
  sTex1.SetPosSize(TEX_TRACK);
  m_cBlock.SetTex(m_iTrack, &sTex1, CTRLCFG_TEX_SIZE, CTRLCFG_TEX_SIZE);
  m_iThumb = m_cBlock.AddFrame(FRAME_PARTS_ALL, 0);
  sTopLeft.SetPosSize(TEX_THUMB_TOPLEFT);
  sBottomLeft.SetPosSize(TEX_THUMB_BOTTOMLEFT);
  sTopRight.SetPosSize(TEX_THUMB_TOPRIGHT);
  sBottomRight.SetPosSize(TEX_THUMB_BOTTOMRIGHT);
  sTop.SetPosSize(TEX_THUMB_TOP);
  sBottom.SetPosSize(TEX_THUMB_BOTTOM);
  sLeft.SetPosSize(TEX_THUMB_LEFT);
  sRight.SetPosSize(TEX_THUMB_RIGHT);
  m_cBlock.SetFrameTex(m_iThumb, &sTopLeft, &sBottomLeft, &sTopRight,
                       &sBottomRight, &sTop, &sBottom, &sLeft, &sRight,
                       CTRLCFG_TEX_SIZE, CTRLCFG_TEX_SIZE);
  Layout();

  AddGroup("Movement", KEYGROUP_MOVEMENT);
  AddGroup("Weapons", KEYGROUP_WEAPONS);
  AddGroup("Targetting", KEYGROUP_TARGETING);
  AddGroup("Communication", KEYGROUP_COMM);
  AddGroup("Other", KEYGROUP_DISPLAY | KEYGROUP_OTHER);
  m_cBlock.BringToFront(m_cGroups[0u].m_iBlock);

  CKeyMgr* pcKeyMgr = g_pcScene->m_pcKeyMgr;
#line 1227
  AOA_ASSERT(pcKeyMgr);
  m_pcKeyMgr = pcKeyMgr;
#if AOA_VERSION >= AOA_2_9_2  // the same, worded otherwise
  m_pcKeyMgr->AddView(this);
#else
  pcKeyMgr->AddView(this);
#endif
  pcKeyMgr->ShowGroup(KEYGROUP_MOVEMENT);

  m_cRowBtns.SetSize(CTRLROW_COUNT);
  for (i = 0u; i < m_cRowBtns.GetCount(); i++) {
    SCtrlRowBtn* psRowBtn = &m_cRowBtns[i];
    psRowBtn->SetRects(m_cBtnBlock.AddRects(ICON_PARTS, 0));
    psRowBtn->m_iIndex = i;
    psRowBtn->m_pcBtn = new CWinBtn(NULL);
    AddChild(psRowBtn->m_pcBtn, true);
    psRowBtn->m_pcBtn->AddListener(this, this);
    psRowBtn->m_pcBtn->Show(false);
    sTex.SetPosSize(TEX_ROW_BTN);
    m_cBtnBlock.SetTex(psRowBtn->m_iBack, &sTex, CTRLCFG_TEX_SIZE,
                       CTRLCFG_TEX_SIZE);
    sTex.SetPosSize(i * TEX_ROW_ICONS_STEP + TEX_ROW_ICONS_X, TEX_ROW_ICON_Y,
                    TEX_ROW_ICON_SIZE);
    m_cBtnBlock.SetTex(psRowBtn->m_iIcon, &sTex, CTRLCFG_TEX_SIZE,
                       CTRLCFG_TEX_SIZE);
  }
}

// Adds a tab for a group of actions to the right of the others. The first one
// is open.
// FUNCTION: AOA_2_8_0 0x4648E0
// ?AddGroup@CCtrlCfgWin@@QAEXPBDH@Z
void CCtrlCfgWin::AddGroup(const char* pcText, int iGroup) {
  int iX = KEYS_LEFT;
  for (unsigned int i = 0u; i < m_cGroups.GetCount(); i++)
    iX += m_cGroups[i].m_iWidth - GROUP_OVERLAP;
  int iBtn = m_cGroups.Add(1u, NULL);
  SCtrlGroupBtn* psBtn = &m_cGroups[iBtn];
  psBtn->m_iGroup = iGroup;
  psBtn->m_iBlock = m_cBlock.AddFrame(FRAME_PARTS_SIDES, 0);
  SWinColor sColor(GROUP_ON_COLOR);
  int iOn = 1;
  int iTexX = TEX_GROUP_ON_X;
  int iTexY = TEX_GROUP_ON_Y;
  if (iBtn > 0) {
    iTexX = TEX_GROUP_OFF_X;
    iTexY = TEX_GROUP_OFF_Y;
    sColor.Set(OFF_COLOR);
    iOn = 0;
  }
  SRect sTop, sBottom, sLeft, sRight;
  sTop.SetPosSize(TEX_GROUP_TOP_X, iTexY, TEX_GROUP_TOP_SIZE);
  sBottom.SetPosSize(TEX_GROUP_BOTTOM);
  sLeft.SetPosSize(iTexX, TEX_GROUP_SIDE_Y, TEX_GROUP_SIDE_WIDTH,
                   TEX_GROUP_SIDE_HEIGHT);
  sRight.SetPosSize(iTexX + TEX_GROUP_SIDE_WIDTH, TEX_GROUP_SIDE_Y,
                    -TEX_GROUP_SIDE_WIDTH, TEX_GROUP_SIDE_HEIGHT);
  m_cBlock.SetFrameTex(psBtn->m_iBlock, &sTop, &sBottom, &sLeft, &sRight,
                       CTRLCFG_TEX_SIZE, CTRLCFG_TEX_SIZE);
  int iLine = m_cText.Add(pcText, 0u, DXFONT_BANK_GOTHIC, NULL, &sColor);
  psBtn->m_iLine = iLine;
  SWinPoint* psSize = m_cText.GetSize(iLine);
  psBtn->m_iWidth = GROUP_DEFAULT_WIDTH;
  if (psSize) psBtn->m_iWidth = psSize->x + GROUP_TEXT_SPACE;
  SRect sRect;
  m_cKeys.GetInnerScreenRect(&sRect);
  sRect.left += iX;
  sRect.right = sRect.left + psBtn->m_iWidth;
  sRect.bottom = sRect.top - 1;
  sRect.top = sRect.bottom - iOn - GROUP_HEIGHT;
  CWinBtn* pcBtn = new CWinBtn(NULL);
  psBtn->m_pcBtn = pcBtn;
  AddChild(pcBtn, true);
  pcBtn->SetTag(CTRLBTN_GROUP | iBtn);
  pcBtn->AddListener(this, this);
  pcBtn->Show(true);
  pcBtn->SetRect(&sRect);
}

// FUNCTION: AOA_2_8_0 0x464C40
// ?PlaceRowButtons@CCtrlCfgWin@@QAEXH@Z
void CCtrlCfgWin::PlaceRowButtons(int iRow) {
  SRect* psAction = m_cKeys.GetCellRect(iRow, KEYCOL_ACTION);
  if (!psAction) return;
  SRect* psTrigger = m_cKeys.GetCellRect(iRow, KEYCOL_TRIGGER);
  if (!psTrigger) return;
  for (unsigned int i = 0u; i < m_cRowBtns.GetCount(); i++) {
    SCtrlRowBtn* psBtn = &m_cRowBtns[i];
    int iX;
    switch (i) {
      case CTRLROW_UNMAP:
        iX = psTrigger->right - UNMAP_RIGHT;
        break;
      case CTRLROW_DEFAULT:
        iX = psTrigger->right - DEFAULT_RIGHT;
        break;
      case CTRLROW_DELETE:
        iX = psAction->right - DELETE_RIGHT;
        break;
      case CTRLROW_DUPLICATE:
        iX = psAction->right - DUPLICATE_RIGHT;
        break;
    }
    SRect sRect;
    sRect.left = iX;
    sRect.top = psAction->top + ROW_BTN_TOP;
    sRect.right = sRect.left + ROW_BTN_WIDTH;
    sRect.bottom = sRect.top + ROW_BTN_HEIGHT;
    psBtn->m_pcBtn->SetRect(&sRect);
    m_cBtnBlock.SetRect(psBtn->m_iBack, &sRect);
    sRect.left += ROW_ICON_LEFT;
    sRect.right = sRect.left + ROW_ICON_WIDTH;
    sRect.bottom = sRect.top + ROW_BTN_HEIGHT;
    m_cBtnBlock.SetRect(psBtn->m_iIcon, &sRect);
  }
}

// Adds a second line without a key for the same action.
// FUNCTION: AOA_2_8_0 0x464D80
// ?DuplicateKey@CCtrlCfgWin@@QAEXH@Z
void CCtrlCfgWin::DuplicateKey(int iRow) {
  unsigned long uAction = m_cKeys.GetCellData(iRow, KEYCOL_ACTION);
#line 967
  AOA_ASSERT(uAction);
  CKeyInfo cKey(0);
  cKey.m_sData.sAction = uAction;
  CStr* pcDesc = &m_cKeys.FindCell(iRow, KEYCOL_ACTION)->m_cText;
#line 972
  AOA_ASSERT(pcDesc);
  cKey.SetDescription(*pcDesc);
  if (!m_pcKeyMgr->AddKey(cKey)) {
    if (m_pcKeyMgr->Find(cKey, KEYCMP_ALL))
      m_cStatus.SetCell(STATUSROW_MESSAGE, STATUSCOL_TEXT,
                        "Unmapped Action already exists.", 0u, &m_sTextColor);
    else
      m_cStatus.SetCell(STATUSROW_MESSAGE, STATUSCOL_TEXT,
                        "Unable to duplicate action.", 0u, &m_sTextColor);
    return;
  }
  m_cStatus.SetCell(STATUSROW_MESSAGE, STATUSCOL_TEXT, "Action duplicated.", 0u,
                    &m_sTextColor);
  m_cStatus.SetCell(STATUSROW_DETAILS, STATUSCOL_TEXT, NULL, 0u, &m_sDimColor);
}

// Deletes a line, unless it is the only one of its action.
// FUNCTION: AOA_2_8_0 0x464F20
// ?DeleteKey@CCtrlCfgWin@@QAEXH@Z
void CCtrlCfgWin::DeleteKey(int iRow) {
  unsigned long uAction = m_cKeys.GetCellData(iRow, KEYCOL_ACTION);
#line 998
  AOA_ASSERT(uAction);
  int iKeyId = m_cKeys.GetCellData(iRow, KEYCOL_TRIGGER);
  CKeyInfo* pcKey = m_pcKeyMgr->FindById(iKeyId);
  if (pcKey) {
    if (m_pcKeyMgr->FindSame(pcKey, KEYCMP_ACTION, NULL) > 1) {
      CStr* pcDesc = &m_cKeys.FindCell(iRow, KEYCOL_ACTION)->m_cText;
#line 1009
      AOA_ASSERT(pcDesc);
      CStr cText;
      cText.Format("Key Deleted (%s)", pcDesc->Str());
      m_pcKeyMgr->RemoveKey(pcKey);
      m_cStatus.SetCell(STATUSROW_MESSAGE, STATUSCOL_TEXT, cText, 0u,
                        &m_sTextColor);
    } else
      m_cStatus.SetCell(STATUSROW_MESSAGE, STATUSCOL_TEXT,
                        "Cannot remove only key (at least one Action must "
                        "exist for each item)",
                        0u, &m_sTextColor);
    m_cStatus.SetCell(STATUSROW_DETAILS, STATUSCOL_TEXT, NULL, 0u,
                      &m_sDimColor);
  }
}

// FUNCTION: AOA_2_8_0 0x4650B0
// ?UnmapKey@CCtrlCfgWin@@QAEXH@Z
void CCtrlCfgWin::UnmapKey(int iRow) {
  unsigned long uAction = m_cKeys.GetCellData(iRow, KEYCOL_ACTION);
#line 1027
  AOA_ASSERT(uAction);
  int iKeyId = m_cKeys.GetCellData(iRow, KEYCOL_TRIGGER);
  CKeyInfo* pcKey = m_pcKeyMgr->FindById(iKeyId);
  if (pcKey) {
    m_pcKeyMgr->UnmapKey(pcKey);
    CStr* pcDesc = &m_cKeys.FindCell(iRow, KEYCOL_ACTION)->m_cText;
#line 1037
    AOA_ASSERT(pcDesc);
    CStr cText;
    cText.Format("Action mapping removed (%s)", pcDesc->Str());
    m_cStatus.SetCell(STATUSROW_MESSAGE, STATUSCOL_TEXT, cText, 0u,
                      &m_sTextColor);
    m_cStatus.SetCell(STATUSROW_DETAILS, STATUSCOL_TEXT, NULL, 0u,
                      &m_sDimColor);
  }
}

// FUNCTION: AOA_2_8_0 0x465200
// ?RestoreKey@CCtrlCfgWin@@QAEXH@Z
void CCtrlCfgWin::RestoreKey(int iRow) {
  unsigned long uAction = m_cKeys.GetCellData(iRow, KEYCOL_ACTION);
#line 1048
  AOA_ASSERT(uAction);
  int iKeyId = m_cKeys.GetCellData(iRow, KEYCOL_TRIGGER);
  CStr* pcDesc = &m_cKeys.FindCell(iRow, KEYCOL_ACTION)->m_cText;
#line 1052
  AOA_ASSERT(pcDesc);
  if (m_pcKeyMgr->BindKey(uAction, iKeyId)) {
    CStr cText;
    cText.Format("Default keymap restored (%s)", pcDesc->Str());
    m_cStatus.SetCell(STATUSROW_MESSAGE, STATUSCOL_TEXT, cText, 0u,
                      &m_sTextColor);
  } else {
    CStr cText;
    cText.Format("Unable to restore keymap (%s)", pcDesc->Str());
    m_cStatus.SetCell(STATUSROW_MESSAGE, STATUSCOL_TEXT, cText, 0u,
                      &m_sTextColor);
  }
}

// Puts the frame, the backgrounds of the rows and the slider where the list is.
// FUNCTION: AOA_2_8_0 0x4653A0
// ?Layout@CCtrlCfgWin@@QAEXXZ
void CCtrlCfgWin::Layout() {
  SRect sRow, sTrigger, sButtons;
  SRect sScreen = m_cKeys.m_sScreen;
  m_cBlock.SetFrame(m_iFrame, &sScreen, &SWinPoint(KEYS_BORDER, KEYS_BORDER));
  SWinTableCol* pcCol = m_cKeys.GetColumn(KEYCOL_ACTION, false);
  if (pcCol) {
    (RECT&)sRow =
        (RECT&)sScreen;  // copied as a plain RECT, not by SRect's operator=
    sRow.left += KEYS_BORDER;
    sRow.SetWidth(pcCol->m_iWidth - ROW_BACK_CUT);
    sRow.top += KEYS_BORDER;
    sRow.SetHeight(ROW_BACK_HEIGHT);
    int iBack1 = m_iRowBacks;
    int iBack2 = m_iRowBacks + m_uRows;
    int iBack3 = m_iRowBacks + m_uRows * 2u;
    for (unsigned int i = 0u; i < m_uRows; i++) {
      sTrigger = sRow;
      sButtons = sRow;
      sTrigger.left = sRow.right + ROW_BACK_GAP;
      sTrigger.right = sScreen.right - ROW_BUTTONS_WIDTH;
      sButtons.left = sTrigger.right + 1;
      sButtons.right = sScreen.right - KEYS_BORDER;
      m_cBlock.SetRect(iBack1 + i, &sRow);
      m_cBlock.SetRect(iBack2 + i, &sTrigger);
      m_cBlock.SetRect(iBack3 + i, &sButtons);
      sRow.top += ROW_HEIGHT;
      sRow.bottom += ROW_HEIGHT;
    }
    m_cSlider.MoveTo(sScreen.right + 1, sScreen.top + KEYS_BORDER);
    m_cSlider.SetSize(SLIDER_WIDTH,
                      sScreen.bottom - sScreen.top - SLIDER_SHORTER);
  }
}

// FUNCTION: AOA_2_8_0 0x465560
// ?UpdateTables@CCtrlCfgWin@@QAEXPAUSView@CDx7Api@@@Z
void CCtrlCfgWin::UpdateTables(CDx7Api::SView* pView) {
  m_cKeys.Update();
  m_cStatus.Update();
}

// One of the two tables has changed a cell: its text is made anew, moved or
// recolored.
// FUNCTION: AOA_2_8_0 0x465590
// ?OnDrawCell@CCtrlCfgWin@@UAEXHPAUSWinTableDraw@@@Z
void CCtrlCfgWin::OnDrawCell(int iId, SWinTableDraw* psDraw) {
  if (iId == m_cKeys.GetId()) {
    unsigned long dwId =
        (psDraw->m_iLine << CTRLTEXT_ROW_SHIFT) | psDraw->m_iCol | CTRLTEXT_KEY;
    int iLine = m_cText.FindId(dwId);
    if (psDraw->m_uDirty & TABLE_DIRTY_TEXT) {
      m_cEdit.Show(false);
      m_cText.Remove(iLine);
      m_cText.Add(psDraw->m_pcCell->m_cText.Str(), dwId, DXFONT_MEDIUM_SANS,
                  &psDraw->m_sScreen, psDraw->m_psColor);
    } else {
      if (psDraw->m_uDirty & TABLE_DIRTY_MOVED)
        m_cText.SetRect(iLine, &psDraw->m_sScreen);
      if ((psDraw->m_uDirty & TABLE_DIRTY_COLOR) && psDraw->m_psColor)
        m_cText.SetColor(iLine, psDraw->m_psColor);
    }
  } else if (iId == m_cStatus.GetId()) {
    unsigned long dwId = psDraw->m_iLine | CTRLTEXT_STATUS;
    int iLine = m_cText.FindId(dwId);
    if (psDraw->m_uDirty & TABLE_DIRTY_TEXT) {
      m_cText.Remove(iLine);
      m_cText.Add(psDraw->m_pcCell->m_cText.Str(), dwId, DXFONT_MEDIUM_SANS,
                  &psDraw->m_sScreen, psDraw->m_psColor);
    } else {
      if (psDraw->m_uDirty & TABLE_DIRTY_MOVED)
        m_cText.SetRect(iLine, &psDraw->m_sScreen);
      if ((psDraw->m_uDirty & TABLE_DIRTY_COLOR) && psDraw->m_psColor)
        m_cText.SetColor(iLine, psDraw->m_psColor);
    }
  }
}

void CCtrlCfgWin::OnDrawn(int iId, int iLines) {}

// FUNCTION: AOA_2_8_0 0x465710
// ?OnLinesChanged@CCtrlCfgWin@@UAEXHHH@Z
void CCtrlCfgWin::OnLinesChanged(int iId, int iLines, int iOldLines) {
  if (iLines >= iOldLines) return;
  if (iId == m_cKeys.GetId()) {
    for (int i = iLines; i < iOldLines; i++) {
      unsigned long dwId = (i << CTRLTEXT_ROW_SHIFT) | CTRLTEXT_KEY;
      m_cText.RemoveId(dwId);
      m_cText.RemoveId(dwId | KEYCOL_TRIGGER);
    }
  } else if (iId == m_cStatus.GetId()) {
    for (int i = iLines; i < iOldLines; i++)
      m_cText.RemoveId(i | CTRLTEXT_STATUS);
  }
}

// FUNCTION: AOA_2_8_0 0x465790
// ?OnKeyAdded@CCtrlCfgWin@@UAEXPAVCKeyInfo@@H@Z
void CCtrlCfgWin::OnKeyAdded(CKeyInfo* pcKey, int iGroups) {
  int iRow = m_cKeys.FindRow(KEYCOL_ACTION, pcKey->GetAction());
  if (iRow >= 0)
    iRow = m_cKeys.InsertRow(iRow + 1, pcKey->m_sData.acDesc,
                             pcKey->GetAction(), NULL);
  else
    iRow = m_cKeys.AddRow(pcKey->m_sData.acDesc, pcKey->GetAction(), NULL);
  CStr cText;
  m_pcKeyMgr->KeyToText(&cText, pcKey);
  m_cKeys.SetCell(iRow, KEYCOL_TRIGGER, cText, pcKey->GetId(), NULL);
  m_cSlider.Grow(1);
}

// FUNCTION: AOA_2_8_0 0x465880
// ?OnKeyRemoved@CCtrlCfgWin@@UAEXPAVCKeyInfo@@@Z
void CCtrlCfgWin::OnKeyRemoved(CKeyInfo* pcKey) {
  int iRow = m_cKeys.FindRow(KEYCOL_TRIGGER, pcKey->GetId());
  if (iRow >= 0) {
    m_cKeys.RemoveRow(iRow);
    m_cSlider.Grow(-1);
    HideRowButtons();
  }
}

// FUNCTION: AOA_2_8_0 0x465900
// ?OnKeyChanged@CCtrlCfgWin@@UAEXPAVCKeyInfo@@H@Z
void CCtrlCfgWin::OnKeyChanged(CKeyInfo* pcKey, int iGroups) {
  int iRow = m_cKeys.FindRow(KEYCOL_TRIGGER, pcKey->GetId());
  if (iRow >= 0) {
    CStr cText;
    m_pcKeyMgr->KeyToText(&cText, pcKey);
    m_cKeys.SetCell(iRow, KEYCOL_TRIGGER, cText.Str(), pcKey->GetId(), NULL);
    m_cStatus.RemoveRows(STATUSROW_DETAILS);
  }
}

// FUNCTION: AOA_2_8_0 0x4659C0
// ?OnGroup@CCtrlCfgWin@@UAEXH@Z
void CCtrlCfgWin::OnGroup(int iGroup) {
  for (unsigned int i = 0u; i < m_cGroups.GetCount(); i++) {
    if (m_cGroups[i].m_iGroup == iGroup) {
      m_iGroup = i;
      break;
    }
  }
  m_cSlider.SetRange(0, 0);
  m_cKeys.RemoveRows(0);
}

// FUNCTION: AOA_2_8_0 0x465A10
// ?Draw@CCtrlCfgWin@@QAEXPAUIDirect3DDevice7@@_N@Z
void CCtrlCfgWin::Draw(IDirect3DDevice7* piDevice, bool bScene) {
  if (!m_bVisible) return;
  CDxStageStates* pcStages = &m_pc3D->m_cStageStates;
  CDxRenderStates* pcStates = &g_pcGfx->m_c3DSurface.m_cRenderStates;
  g_pcGfx->GetImageMgr()->UnbindAll();
  pcStages->Set(0u, D3DTSS_COLOROP, D3DTOP_MODULATE);
  pcStages->Set(0u, D3DTSS_COLORARG1, D3DTA_TEXTURE);
  pcStages->Set(0u, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
  pcStages->Set(0u, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
  pcStages->Set(0u, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
  pcStages->Set(0u, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
  pcStages->Set(0u, D3DTSS_MINFILTER, D3DTFN_POINT);
  pcStages->Set(0u, D3DTSS_MAGFILTER, D3DTFG_POINT);
  pcStates->Set(D3DRENDERSTATE_ALPHABLENDENABLE, TRUE);
  pcStates->Set(D3DRENDERSTATE_SRCBLEND, D3DBLEND_SRCALPHA);
  pcStates->Set(D3DRENDERSTATE_DESTBLEND, D3DBLEND_INVSRCALPHA);
  pcStates->Set(D3DRENDERSTATE_ZENABLE, FALSE);
  g_pcGfx->GetImageMgr()->SetCurrentTexture(m_uTextureID, 0, 0);
  if (bScene) piDevice->BeginScene();
  m_cBlock.Draw(piDevice);
  m_cText.Draw(piDevice);
  g_pcGfx->GetImageMgr()->SetCurrentTexture(m_uTextureID, 0, 0);
  m_cEdit.Draw(piDevice);
  g_pcGfx->GetImageMgr()->SetCurrentTexture(m_uTextureID, 0, 0);
  m_cBtnBlock.Draw(piDevice);
  if (bScene) piDevice->EndScene();
}

// TEMPLATE: AOA_2_8_0 0x465B90
// ?Add@?$CVarArray@USCtrlRowBtn@@@@QAEIIPBUSCtrlRowBtn@@@Z
// TEMPLATE: AOA_2_8_0 0x465D00
// ?Remove@?$CVarArray@USCtrlActionBtn@@@@QAEXJJ@Z
// TEMPLATE: AOA_2_8_0 0x465DF0
// ?Add@?$CVarArray@USCtrlActionBtn@@@@QAEIIPBUSCtrlActionBtn@@@Z

// emitted here from headers
// TEMPLATE: AOA_2_8_0 0x443260
// ?Remove@?$CVarArray@USCtrlRowBtn@@@@QAEXJJ@Z
// SYNTHETIC: AOA_2_8_0 0x465F60
// ??_ECCtrlCfgWin@@WBBI@AEPAXI@Z
