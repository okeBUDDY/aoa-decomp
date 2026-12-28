#line 2 "D:\\dv\\aoa\\src\\AoAClientCode\\MentorDisplay.cpp"
#if AOA_VERSION >= AOA_2_9_2
#line 2 "C:\\dv\\aoa\\src\\AoAClientCode\\MentorDisplay.cpp"
#endif
// AoAClientCode\MentorDisplay.cpp: the window of the tutorial (CMentorDisplay).
// clang-format off: the order decides how VC6 compiles the file (docs/pch.md)
#if AOA_VERSION < AOA_2_9_2
#include <setjmp.h>  // not used here, it only sets the number of declarations (docs/pch.md)
#endif
#include "DataStream.hpp"
#include "AoAScene.h"
#include "MentorDisplay.hpp"
#include "AoAAssert.hpp"
#include "DxSurface.hpp"
#include "KeyMgr.hpp"
#include "PlayerLoginInfo.hpp"
#include "Str.hpp"
#include "WinTypes.hpp"
// clang-format on

#define HINT_MARGINS 3, 0, 3, 0
#define TOPICS_ROW_HEIGHT 15
#define TOPICS_DROP_HEIGHT 140
#define TOPICS_MARGINS 3, 3, 3, 0
#define TEXT_MARGINS 10, 10, 10, 7
// Where the parts lie in mentor.tga.
#define MENTOR_TEX_SIZE 256, 256
#define BOX_TEX 240, 0, 255, 15  // the ground of the hint and the topics
#define TOP_PARTS 3              // left end, middle, right end; the same below
#define BOTTOM_PARTS 3
#define TOP_TEX_POS 5, 0
#define TOP_LEFT_END_SIZE 93, 17
#define TOP_MIDDLE_WIDTH 57
#define TOP_RIGHT_END_WIDTH 20
#define BOTTOM_TEX_POS 0, 18
#define BOTTOM_END_SIZE 20, 40
#define BOTTOM_MIDDLE_WIDTH 139
// the right and lower border are drawn turned round
#define LEFT_BORDER_TEX 0, 60, 2, 28
#define RIGHT_BORDER_TEX 2, 60, -2, 28
#define TOP_BORDER_TEX 0, 60, 25, 3
#define BOTTOM_BORDER_TEX 0, 63, 25, -3
#define GROUND_TEX 26, 60, 24, 24
#define FIRST_BTN_TEX_POS 1, 91
#define MENTOR_BTN_WIDTH 20
#define BTN_HEIGHT 14
#define BTN_DOWN_TEX_STEP 17
#define BTN_HOVER_TEX_STEP 34
// Where they lie in the window.
#define MENTOR_SIDE_BORDER 2
#define EDGE_BORDER 3
#define BOTTOM_OVERHANG 5  // the lower ends reach beyond the window's sides
#define BOTTOM_WIDENING 9
#define BTNS_LEFT 20
#define BTNS_UP 17  // from the bottom
#define HINT_GAP 5
#define HINT_RIGHT 17  // from the right side, the next ones too
#define TOPICS_BTN_RIGHT 16
#define TOPICS_BTN_UP 36
#define CLOSE_BTN_RIGHT 20
#define MENTOR_CLOSE_BTN_TOP 3
#define TOPICS_LEFT 9
#define TOPICS_UP 38
#define TOPICS_RIGHT 19
#define TOPICS_HEIGHT 17

static const uint32 MENTORDATAID = 0x3E470531u;
static const uint32 MENTORDATAVER = 0x10001u;

#define MENTOR_HINT_COLOR SWinColor(0xD6u, 0x56u, 0x16u)
#define MENTOR_FONT_HEIGHT 7u
#define MENTOR_ALPHA 180u
#define MENTOR_TAG_NUMBER 0xFFFFu  // the number in a button's tag

// FUNCTION: AOA_2_8_0 0x46EB00
// ??0CMentorDisplay@@QAE@XZ
CMentorDisplay::CMentorDisplay() : CGfxWin(NULL), m_cBlock(0) {
  SetName("Mentor Display");
  m_pc3D = NULL;
  m_cBlock.Setup(VERTEX_SCREEN_COLOR_PICTURE);
  m_sTexSize.Set(0, 0);
  m_dwTexture = 0u;
  m_iBorder = 0;
  m_iBack = 0;
  m_iBottom = 0;
  Attach(this);
  m_cTable.SetName("Mentor Main Table");
  m_cTable.SetCanFocus(false);
  AddChild(&m_cTable, false);
  m_cButtons.SetSize(MENTORBTN_COUNT);
  for (unsigned int i = 0u; i < m_cButtons.GetCount(); i++) {
    AddChild(&m_cButtons[i], false);
    m_cButtons[i].SetTag(MENTORBTN_TAG | i);
    m_cButtons[i].AddListener(this, this);
  }
  m_cHint.SetName("HintBox");
  AddChild(&m_cHint, false);
  m_cHint.Show(false);
  m_cHint.m_bReadOnly = true;
  m_cHint.SetFont(MENTOR_FONT_HEIGHT);
  m_cHint.SetMargins(HINT_MARGINS);
  AddChild(&m_cTopics, false);
  m_cTopics.SetFont(MENTOR_FONT_HEIGHT);
  m_cTopics.SetRowHeight(TOPICS_ROW_HEIGHT);
  m_cTopics.SetDropHeight(TOPICS_DROP_HEIGHT);
  m_cTopics.SetTextMargins(TOPICS_MARGINS);
  m_pcText = new CMentorText;
  m_pcText->m_pcTable = &m_cTable;
  m_pcText->m_pcTitle = &m_cTopics;
}

// SYNTHETIC: AOA_2_8_0 0x46EDA0
// ??_GCMentorDisplay@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x46EDC0
// ??1CMentorDisplay@@UAE@XZ
CMentorDisplay::~CMentorDisplay() { SAFE_DELETE(m_pcText); }

// Loads the mentor's picture and sets up its parts: head, border, foot,
// buttons, the text and the list of topics.
// FUNCTION: AOA_2_8_0 0x46F050
// ?Setup@CMentorDisplay@@QAEXPAVCDx3DSurface@@@Z
void CMentorDisplay::Setup(CDx3DSurface* pc3D) {
  m_pc3D = pc3D;
  m_dwTexture = g_pcGfx->GetImageMgr()->Load("mentor.tga", false, false, false);
  CDxTex* pcTex = g_pcGfx->GetImageMgr()->GetTexture(m_dwTexture, 0);
#line 77
  AOA_ASSERT(pcTex);
  CDxSurface* pcSurface = pcTex->m_pcSurface;
  AOA_ASSERT(pcSurface);
  m_sTexSize.x = pcSurface->m_dwSurfWidth;
  m_sTexSize.y = pcSurface->m_dwSurfHeight;

  SRect sTex;
  sTex.Set(BOX_TEX);
  m_cHint.Setup(g_pcGfx, m_dwTexture, &sTex, &SWinPoint(MENTOR_TEX_SIZE));
  m_cHint.SetColors(&MENTOR_HINT_COLOR, &SWinColor(0u, 0u, 0u));
  sTex.Set(BOX_TEX);
#if AOA_VERSION >= AOA_2_9_2
  m_cTopics.Setup(m_dwTexture, &sTex, &SWinPoint(MENTOR_TEX_SIZE));
#else
  m_cTopics.Setup(g_pcGfx, m_dwTexture, &sTex, &SWinPoint(MENTOR_TEX_SIZE));
#endif

  SRect sPart;
  m_sTopLeft.Set(TOP_LEFT_END_SIZE);
  sPart.SetPosSize(TOP_TEX_POS, m_sTopLeft.x, m_sTopLeft.y);
  m_iTop = m_cBlock.AddRects(TOP_PARTS, 0);
  m_cBlock.SetTex(m_iTop, &sPart, m_sTexSize.x, m_sTexSize.y);
  sPart.left = sPart.right + 1;
  sPart.right = sPart.left + TOP_MIDDLE_WIDTH - 1;
  sPart.bottom = sPart.top + m_sTopLeft.y - 1;
  m_cBlock.SetTex(m_iTop + 1, &sPart, m_sTexSize.x, m_sTexSize.y);
  m_sTopRight.Set(TOP_RIGHT_END_WIDTH, m_sTopLeft.y);
  sPart.left = sPart.right + 1;
  sPart.SetWidth(m_sTopRight.x);
  sPart.SetHeight(m_sTopRight.y);
  m_cBlock.SetTex(m_iTop + 2, &sPart, m_sTexSize.x, m_sTexSize.y);

  m_iBorder = m_cBlock.AddFrame(FRAME_PARTS_SIDES, 0);
  m_cBlock.SetColor(m_iBorder,
                    &SWinColor(COLOR_MAX, COLOR_MAX, COLOR_MAX, MENTOR_ALPHA));
  SRect sTop, sLeft, sRight, sBottom;
  sLeft.SetPosSize(LEFT_BORDER_TEX);
  sRight.SetPosSize(RIGHT_BORDER_TEX);
  sTop.SetPosSize(TOP_BORDER_TEX);
  sBottom.SetPosSize(BOTTOM_BORDER_TEX);
  m_cBlock.SetFrameTex(m_iBorder, &sTop, &sBottom, &sLeft, &sRight,
                       m_sTexSize.x, m_sTexSize.y);
  m_iBack = m_cBlock.AddRects(1, 0);
  m_cBlock.SetColor(m_iBack, &SWinColor(0u, 0u, 0u, MENTOR_ALPHA));
  sPart.SetPosSize(GROUND_TEX);
  m_cBlock.SetTex(m_iBack, &sPart, m_sTexSize.x, m_sTexSize.y);

  m_sBottomEnd.Set(BOTTOM_END_SIZE);
  m_iBottom = m_cBlock.AddRects(BOTTOM_PARTS, 0);
  sPart.SetPosSize(BOTTOM_TEX_POS, m_sBottomEnd.x, m_sBottomEnd.y);
  m_cBlock.SetTex(m_iBottom, &sPart, m_sTexSize.x, m_sTexSize.y);
  sPart.left = sPart.right + 1;
  sPart.SetWidth(BOTTOM_MIDDLE_WIDTH);
  sPart.SetHeight(m_sBottomEnd.y);
  m_cBlock.SetTex(m_iBottom + 1, &sPart, m_sTexSize.x, m_sTexSize.y);
  sPart.left = sPart.right + 1;
  sPart.SetWidth(m_sBottomEnd.x);
  sPart.SetHeight(m_sBottomEnd.y);
  m_cBlock.SetTex(m_iBottom + 2, &sPart, m_sTexSize.x, m_sTexSize.y);

  SWinColor sWhite(COLOR_MAX, COLOR_MAX, COLOR_MAX);
  sPart.SetPosSize(FIRST_BTN_TEX_POS, MENTOR_BTN_WIDTH, BTN_HEIGHT);
  SRect sHover = sPart;
  SRect sDown = sPart;
  SRect sUp = sPart;
  sDown.Offset(0, BTN_DOWN_TEX_STEP);
  sHover.Offset(0, BTN_HOVER_TEX_STEP);
  for (unsigned int i = 0u; i < m_cButtons.GetCount(); i++) {
    m_cButtons.GetList()[i].SetBlock(&m_cBlock, NULL, &m_sTexSize);
    m_cButtons.GetList()[i].SetState(DXBTN_UP, &sWhite, &sUp, 0);
    m_cButtons.GetList()[i].SetState(DXBTN_HOVER, &sWhite, &sHover, 0);
    m_cButtons.GetList()[i].SetState(DXBTN_DOWN, &sWhite, &sDown, 0);
    sUp.Offset(MENTOR_BTN_WIDTH, 0);
    sHover.Offset(MENTOR_BTN_WIDTH, 0);
    sDown.Offset(MENTOR_BTN_WIDTH, 0);
  }
  m_cTable.Setup(pc3D);
  m_cTable.AddColumn("Text", FULL_PERCENT, 0);
  m_cTable.SetColumnColor(0u, &MENTOR_TEXT_COLOR);
  m_cTable.SetRowGap(-1);
  m_pcText->Setup();
  if (m_bVisible) m_pcText->Show(m_bVisible);
}

// FUNCTION: AOA_2_8_0 0x46F750
// ?Write@CMentorDisplay@@UAEXPAVCDataStream@@@Z
void CMentorDisplay::Write(CDataStream* pcStream) {
  CGfxWin::Write(pcStream);
  pcStream->Write(MENTORDATAID);
  pcStream->Write(MENTORDATAVER);
  m_pcText->Write(pcStream);
}

// FUNCTION: AOA_2_8_0 0x46F860
// ?Read@CMentorDisplay@@UAE_NPAVCDataStream@@_N@Z
bool CMentorDisplay::Read(CDataStream* pcStream, bool bSize) {
  bool bRead = CGfxWin::Read(pcStream, false);
  if (pcStream->GetReadLeft() >= sizeof(uint32) &&
      *(uint32*)pcStream->GetReadPtr(0) == MENTORDATAID) {
    pcStream->Skip(sizeof(uint32));
    uint32 uVer;
    pcStream->Read(uVer);
    if (VERSION_MAJOR(uVer) != VERSION_MAJOR(MENTORDATAVER)) return false;
    Show(false);
    bRead = m_pcText->Read(pcStream);
  }
  return bRead;
}

// FUNCTION: AOA_2_8_0 0x46F990
// ?OnWinHover@CMentorDisplay@@UAEXPAUSWinRef@@_N@Z
void CMentorDisplay::OnWinHover(SWinRef* pcRef, bool bOn) {
  if ((pcRef->m_dwTag & MENTORBTN_TAG) != MENTORBTN_TAG) return;
  unsigned long dwBtn = pcRef->m_dwTag & MENTOR_TAG_NUMBER;
  if (bOn) {
    m_cHint.Show(true);
    switch (dwBtn) {
      case MENTORBTN_RESTART:
        m_cHint.SetText("Restart selected topic");
        break;
      case MENTORBTN_STOP:
        m_cHint.SetText("Stop topic");
        break;
      case MENTORBTN_PREV:
        m_cHint.SetText("Previous topic");
        break;
      case MENTORBTN_NEXT:
        m_cHint.SetText("Next topic");
        break;
      case MENTORBTN_TOPICS:
        m_cHint.SetText("Show topic list");
        break;
    }
  } else
    m_cHint.Show(false);
}

// FUNCTION: AOA_2_8_0 0x46FA60
// ?OnWinSized@CMentorDisplay@@UAEXPAUSWinRef@@PAUSRect@@1@Z
void CMentorDisplay::OnWinSized(SWinRef* pcRef, SRect* psWindow,
                                SRect* psScreen) {
  if (pcRef->m_iId == m_sRef.m_iId) {
    Layout();
    m_cTable.SetColumnWidth(0u, m_cTable.m_sInner.GetWidth());
  }
}

// FUNCTION: AOA_2_8_0 0x46FAA0
// ?OnWinScreenMoved@CMentorDisplay@@UAEXPAUSWinRef@@PAUSRect@@@Z
void CMentorDisplay::OnWinScreenMoved(SWinRef* pcRef, SRect* psScreen) {
  if (pcRef->m_iId == m_sRef.m_iId) Layout();
}

// FUNCTION: AOA_2_8_0 0x46FAC0
// ?WinChangedVisibile@CMentorDisplay@@UAEXPAUSWinRef@@_N@Z
void CMentorDisplay::WinChangedVisibile(SWinRef* pcRef, bool bOn) {
  if (pcRef->m_iId == m_sRef.m_iId) m_pcText->Show(bOn);
}

// FUNCTION: AOA_2_8_0 0x46FAF0
// ?OnPress@CMentorDisplay@@UAEXPAVCWinBtn@@_N1@Z
void CMentorDisplay::OnPress(CWinBtn* pcBtn, bool bDown, bool bInside) {
  if ((pcBtn->m_sRef.m_dwTag & MENTORBTN_TAG) != MENTORBTN_TAG || !bDown)
    return;
  switch (pcBtn->m_sRef.m_dwTag & MENTOR_TAG_NUMBER) {
    case MENTORBTN_RESTART:
      m_pcText->ShowLesson();
      break;
    case MENTORBTN_STOP:
      m_pcText->Stop();
      break;
    case MENTORBTN_PREV:
      m_pcText->PrevLesson();
      break;
    case MENTORBTN_NEXT:
      m_pcText->NextLesson();
      break;
    case MENTORBTN_TOPICS:
      m_cTopics.ShowDrop(!m_cTopics.IsOpen());
      break;
    case MENTORBTN_CLOSE:
      Show(false);
      m_pcText->m_pcShip->SetEnabled(false);
      break;
  }
}

// Places the parts of the frame, the text and the buttons for the size of the
// window.
// FUNCTION: AOA_2_8_0 0x46FBE0
// ?Layout@CMentorDisplay@@QAEXXZ
void CMentorDisplay::Layout() {
  SRect sWin = m_sScreen;
  SRect sPlace;
  sPlace.SetPosSize(sWin.left, sWin.top, m_sTopLeft.x, m_sTopLeft.y);
  m_cBlock.SetRect(m_iTop, &sPlace);
  sPlace.left = sPlace.right + 1;
  sPlace.SetWidth(sWin.right - sWin.left + 1 - m_sTopLeft.x - m_sTopRight.x);
  sPlace.SetHeight(m_sTopLeft.y);
  m_cBlock.SetRect(m_iTop + 1, &sPlace);
  sPlace.left = sPlace.right + 1;
  sPlace.SetWidth(m_sTopRight.x);
  sPlace.SetHeight(m_sTopRight.y);
  m_cBlock.SetRect(m_iTop + 2, &sPlace);

  sPlace.SetPosSize(sWin.left - BOTTOM_OVERHANG, sWin.bottom - m_sBottomEnd.y,
                    m_sBottomEnd.x, m_sBottomEnd.y);
  m_cBlock.SetRect(m_iBottom, &sPlace);
  sPlace.left = sPlace.right + 1;
  sPlace.SetWidth(sWin.GetWidth() - m_sBottomEnd.x * 2 + BOTTOM_WIDENING);
  sPlace.SetHeight(m_sBottomEnd.y);
  m_cBlock.SetRect(m_iBottom + 1, &sPlace);
  sPlace.left = sPlace.right + 1;
  sPlace.SetWidth(m_sBottomEnd.x);
  sPlace.SetHeight(m_sBottomEnd.y);
  m_cBlock.SetRect(m_iBottom + 2, &sPlace);

  sPlace = sWin;
  sPlace.top += m_sTopLeft.y;
  sPlace.bottom -= m_sBottomEnd.y;
  m_cBlock.SetFrame(m_iBorder, &sPlace,
                    &SWinPoint(MENTOR_SIDE_BORDER, EDGE_BORDER));
  sPlace.left += MENTOR_SIDE_BORDER;
  sPlace.right -= MENTOR_SIDE_BORDER;
  sPlace.top += EDGE_BORDER;
  sPlace.bottom -= EDGE_BORDER;
  m_cBlock.SetRect(m_iBack, &sPlace);

  sPlace.SetPosSize(0, m_sTopLeft.y, m_sInner.GetWidth(),
                    m_sInner.GetHeight() - m_sBottomEnd.y - m_sTopLeft.y);
  m_cTable.SetMargins(TEXT_MARGINS);
  m_cTable.SetRect(&sPlace);

  sPlace.SetPosSize(BTNS_LEFT, m_sWindow.GetHeight() - BTNS_UP,
                    MENTOR_BTN_WIDTH, BTN_HEIGHT);
  for (unsigned int i = 0u; i <= MENTORBTN_NEXT; i++) {
    m_cButtons[i].SetRect(&sPlace);
    sPlace.left += MENTOR_BTN_WIDTH;
    sPlace.right += MENTOR_BTN_WIDTH;
  }
  sPlace.left += HINT_GAP;
  sPlace.right = m_sWindow.GetWidth() - HINT_RIGHT;
  m_cHint.SetRect(&sPlace);
  sPlace.SetPosSize(m_sWindow.GetWidth() - TOPICS_BTN_RIGHT,
                    m_sWindow.GetHeight() - TOPICS_BTN_UP, MENTOR_BTN_WIDTH,
                    BTN_HEIGHT);
  m_cButtons[MENTORBTN_TOPICS].SetRect(&sPlace);
  sPlace.SetPosSize(m_sWindow.GetWidth() - CLOSE_BTN_RIGHT,
                    MENTOR_CLOSE_BTN_TOP, MENTOR_BTN_WIDTH, BTN_HEIGHT);
  m_cButtons[MENTORBTN_CLOSE].SetRect(&sPlace);
  sPlace.left = TOPICS_LEFT;
  sPlace.top = m_sWindow.GetHeight() - TOPICS_UP;
  sPlace.right = m_sWindow.GetWidth() - TOPICS_RIGHT;
  sPlace.SetHeight(TOPICS_HEIGHT);
  m_cTopics.SetRect(&sPlace);
}

// FUNCTION: AOA_2_8_0 0x470000
// ?Draw@CMentorDisplay@@QAEXPAUIDirect3DDevice7@@_N@Z
void CMentorDisplay::Draw(IDirect3DDevice7* piDevice, bool bScene) {
  if (!m_bVisible) return;
  CDxStageStates* pcStages = &m_pc3D->m_cStageStates;
  pcStages->Set(0u, D3DTSS_COLOROP, D3DTOP_MODULATE);
  pcStages->Set(0u, D3DTSS_COLORARG1, D3DTA_TEXTURE);
  pcStages->Set(0u, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
  pcStages->Set(0u, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
  pcStages->Set(0u, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
  pcStages->Set(0u, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
  CDxRenderStates* pcStates = &g_pcGfx->m_c3DSurface.m_cRenderStates;
  pcStates->Set(D3DRENDERSTATE_ALPHABLENDENABLE, TRUE);
  pcStates->Set(D3DRENDERSTATE_SRCBLEND, D3DBLEND_SRCALPHA);
  pcStates->Set(D3DRENDERSTATE_DESTBLEND, D3DBLEND_INVSRCALPHA);
  pcStates->Set(D3DRENDERSTATE_ZENABLE, FALSE);
  g_pcGfx->m_pcImageMgr->SetCurrentTexture(m_dwTexture, 0, 0);
  if (bScene) piDevice->BeginScene();
  m_cBlock.Draw(piDevice);
  m_cTable.Draw(piDevice);
  m_cHint.Draw(piDevice);
  m_cTopics.Draw(piDevice);
  if (bScene) piDevice->EndScene();
  pcStates->Set(D3DRENDERSTATE_ALPHABLENDENABLE, FALSE);
  pcStates->Set(D3DRENDERSTATE_ZENABLE, TRUE);
}

// Enter goes to the next lesson.
// FUNCTION: AOA_2_8_0 0x470130
// ?OnKey@CMentorDisplay@@UAE_NPAVCKeyMgr@@@Z
bool CMentorDisplay::OnKey(CKeyMgr* pcKeyMgr) {
  bool bUsed = false;
  if (g_cLoginInfo.IsNewAccount() && g_cLoginInfo.IsOffline()) {
    bUsed = CGfxWin::OnKey(pcKeyMgr);
    if (!bUsed) {
      bUsed = true;
      switch (pcKeyMgr->m_byLastChar) {
        case VK_RETURN:
          m_pcText->NextLesson();
          break;
        default:
          bUsed = false;
          break;
      }
    }
  }
  return bUsed;
}

// Compiled from the headers in this file.
// TEMPLATE: AOA_2_8_0 0x470190
// ?Remove@?$CVarArray@VCDxWinBtn@@@@QAEXJJ@Z
// TEMPLATE: AOA_2_8_0 0x4704F0
// ?Add@?$CVarArray@VCDxWinBtn@@@@QAEIIPBVCDxWinBtn@@@Z
// SYNTHETIC: AOA_2_8_0 0x4709B0
// ??_ECDxWinBtn@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x470A10
// ??4CDxWinText@@QAEAAV0@ABV0@@Z
// FUNCTION: AOA_2_8_0 0x470D50
// ??4CGfxWin@@QAEAAV0@ABV0@@Z
// FUNCTION: AOA_2_8_0 0x471160
// ??4SWinRef@@QAEAAU0@ABU0@@Z
// FUNCTION: AOA_2_8_0 0x471190
// ??4SWinSaved@@QAEAAU0@ABU0@@Z
