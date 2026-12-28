#line 2 "D:\\dv\\aoa\\src\\AoAClientCode\\JoyCfgWinDx.cpp"
#if AOA_VERSION >= AOA_2_9_2
#line 2 "C:\\dv\\aoa\\src\\AoAClientCode\\JoyCfgWinDx.cpp"
#endif
// AoAClientCode\JoyCfgWinDx.cpp: the window that sets the curve of the
// joystick.
#include "JoyCfgWinDx.hpp"
#include "AoAAssert.hpp"
#include "AoAScene.h"
#include "GameWndMgr.hpp"
#include "PlayerLoginInfo.hpp"
#include "Str.hpp"
#include "WinTypes.hpp"
#if AOA_VERSION >= AOA_2_9_2
#include "Localization.hpp"
#define RECALL_TEXT g_pcLocale->GetText(LTEXT_JOYSTICK_CURVE_KEY)
#else
#define RECALL_TEXT "Joystick Curve display can be recalled using <F3>"
#endif

#define CURVE_SLIDER_STEPS 99.0f    // from 0.5, a straight line, down
#define CURVE_SLIDER_SCALE 4.0f     // the slider's own steps for each of them
#define CURVE_SLIDER_UNSCALE 0.25f  // and back
#define CURVE_STRAIGHT 0.5f
#define CURVE_SQUARE 0.25f     // here it is a plain square
#define CURVE_TO_LINEAR -4.0f  // makes the difference to that the linear part
#define CURVE_END_POINTS 2     // the first two and the last have another color
#define JOYCURVE_TEX_SIZE 128  // CtrlCfg1.tga
#define TEX_FRAME_X 0x5B
#define TEX_FRAME_Y 0x4B
#define TEX_FRAME_EDGE 16
#define TEX_THUMB_X 0x5C
#define CURVE_SLIDER_RANGE 100
#define JOYCURVE_THUMB_SMALLEST 10
#define WIN_MARGIN 10
#define WIN_POS 400, 200
#define JOYCURVE_WIN_SIZE 150, 100
#define JOYCURVE_FRAME_WIDTH 5
#define THUMB_CORNER_WIDTH 3
#define THUMB_CORNER_HEIGHT 4
#define THUMB_MIDDLE_WIDTH 8  // in the picture
#define THUMB_MIDDLE_HEIGHT 23
#define CLOSE_SIZE 13
#define CLOSE_TOP -3
#define SLIDER_HEIGHT 15
#define JOYCURVE_TITLE_RECT 0, -5, 100, 10
#define GRAPH_TOP_SPACE 12                // for the title
#define GRAPH_BOTTOM_SPACE 18             // for the slider
#define TEX_PLAIN 0x70, 0x70, 0x7F, 0x7F  // corners, in CtrlCfg1.tga
#define TEX_CLOSE 0x3E, 0x72, CLOSE_SIZE, CLOSE_SIZE
#define PIXEL_MIDDLE 0.5f  // Direct3D counts from the middle of a pixel

// the window is half transparent until it is active
#define IDLE_ALPHA 0x78
#define FRAME_IDLE_COLOR 0x2E, 0x43, 0x65, IDLE_ALPHA
#define FRAME_ACTIVE_COLOR 0x0F, 0x77, 0xF7
#define JOYCURVE_BACK_COLOR 0x11, 0x20, 0x31
#define TRACK_START_COLOR 0x37, 0x37, 0x37, 0x32
#define TRACK_COLOR 0, 0, 0
#define GRAPH_BACK_COLOR 0, 0, 0, IDLE_ALPHA
#define CLOSE_UP_COLOR 0xC8, 0xC8, 0xC8, IDLE_ALPHA
#define CLOSE_DOWN_COLOR 0xFF, 0xFF, 0xFF, 0xFF
#define CLOSE_HOVER_COLOR 0xFF, 0, 0xFF, 0xFF
#define JOYCURVE_TITLE_COLOR 0xF7, 0xBB, 0x31
#define TITLE_BACK_COLOR 0, 0, 0, 0
#define CURVE_END_COLOR 0xFF0F77F7u
#define CURVE_COLOR 0xFFB477F7u

// FUNCTION: AOA_2_8_0 0x46A340
// ??0CJoyCfgWin@@QAE@XZ
CJoyCfgWin::CJoyCfgWin() : CGfxWin(NULL), m_cBlock(0) {
  SetName("JoyCfg Win");
  m_dwTexture = 0u;
  m_iFrame = 0;
  m_iBack = 0;
  m_iTrack = 0;
  m_iThumb = 0;
  m_iGraphBack = 0;
  SetCanActivate(true);
  SetMargins(WIN_MARGIN, WIN_MARGIN, WIN_MARGIN, WIN_MARGIN);
  m_bLoadSize = false;
  m_sGraph.SetAll(0, 0, 0, 0);
  m_cBlock.Setup(VERTEX_SCREEN_COLOR_PICTURE);
  m_cCurve.SetupLines(true, true);
  m_cSlider.SetHorizontal(true);
  m_cSlider.SetMinThumb(JOYCURVE_THUMB_SMALLEST);
  m_cSlider.SetPage(1);
  m_cSlider.SetRange(0, CURVE_SLIDER_RANGE);
  m_cSlider.AddListener(this, this);
  Attach(this);
  Show(false);
  AddChild(&m_cSlider, false);
  AddChild(&m_cTitle, false);
  AddChild(&m_cClose, false);
  m_cClose.AddListener(this, NULL);
  m_cTitle.SetCanActivate(false);
  m_cTitle.SetCanFocus(false);
  MoveTo(WIN_POS);
  SetSize(JOYCURVE_WIN_SIZE);
  m_fCurve = CURVE_STRAIGHT;
  m_cSlider.SetPos(0);
}

// SYNTHETIC: AOA_2_8_0 0x46A580
// ??_GCJoyCfgWin@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x46A5A0
// ??1CJoyCfgWin@@UAE@XZ

// Builds the window from the parts of the picture CtrlCfg1.tga and puts the
// slider where the curve of the settings is.
// FUNCTION: AOA_2_8_0 0x46A7A0
// ?Setup@CJoyCfgWin@@QAEXXZ
void CJoyCfgWin::Setup() {
  const int iTexWidth = JOYCURVE_TEX_SIZE,
            iTexHeight = JOYCURVE_TEX_SIZE;  // CtrlCfg1.tga
  const int iFrameX = TEX_FRAME_X, iFrameY = TEX_FRAME_Y,
            iSide = JOYCURVE_FRAME_WIDTH,
            iEdge = TEX_FRAME_EDGE;  // the frame's parts in it
  const int iThumbX = TEX_THUMB_X, iThumbSide = THUMB_CORNER_WIDTH,
            iThumbCap = THUMB_CORNER_HEIGHT;  // and the thumb's
#line LINE_IN(57, 57, 60)
  AOA_ASSERT(g_pcGfx);
  AOA_ASSERT(g_pcGfx->IsActive());
  m_dwTexture =
      g_pcGfx->GetImageMgr()->Load("CtrlCfg1.tga", false, false, false);

  m_iFrame = m_cBlock.AddFrame(FRAME_PARTS_ALL, 0);
  m_cBlock.SetColor(m_iFrame, &SWinColor(FRAME_IDLE_COLOR));
  m_iBack = m_cBlock.AddRects(1, 0);
  m_cBlock.SetColor(m_iBack, &SWinColor(JOYCURVE_BACK_COLOR, IDLE_ALPHA));
  m_cBlock.SetTex(m_iBack, &SRect(TEX_PLAIN), iTexWidth, iTexHeight);
  m_iTrack = m_cBlock.AddRects(1, 0);
  m_cBlock.SetColor(m_iTrack, &SWinColor(TRACK_START_COLOR));
  m_cBlock.SetTex(m_iTrack, &SRect(TEX_PLAIN), iTexWidth, iTexHeight);
  m_iThumb = m_cBlock.AddFrame(FRAME_PARTS_ALL, 0);
  m_iGraphBack = m_cBlock.AddRects(1, 0);
  m_cBlock.SetColor(m_iGraphBack, &SWinColor(GRAPH_BACK_COLOR));
  m_cBlock.SetTex(m_iGraphBack, &SRect(TEX_PLAIN), iTexWidth, iTexHeight);

  SRect sTex;
  sTex.SetPosSize(TEX_CLOSE);
  m_cClose.SetBlock(&m_cBlock, NULL, &SWinPoint(iTexWidth, iTexHeight));
  m_cClose.SetState(DXBTN_UP, &SWinColor(CLOSE_UP_COLOR), &sTex, 0);
  m_cClose.SetState(DXBTN_DOWN, &SWinColor(CLOSE_DOWN_COLOR), &sTex, 0);
  m_cClose.SetState(DXBTN_HOVER, &SWinColor(CLOSE_HOVER_COLOR), &sTex, 0);

  SRect sTopLeft, sBottomLeft, sTopRight, sBottomRight, sTop, sBottom, sLeft,
      sRight;
  sTopLeft.SetPosSize(iFrameX, iFrameY, iSide, iSide);
  sBottomLeft.SetPosSize(iFrameX, iFrameY + iSide, iSide, -iSide);
  sTopRight.SetPosSize(iFrameX + iSide, iFrameY, -iSide, iSide);
  sBottomRight.SetPosSize(iFrameX + iSide, iFrameY + iSide, -iSide, -iSide);
  sTop.SetPosSize(iFrameX + iSide, iFrameY, iEdge, iSide);
  sBottom.SetPosSize(iFrameX + iSide, iFrameY + iSide, iEdge, -iSide);
  sLeft.SetPosSize(iFrameX, iFrameY + iSide, iSide, iEdge);
  sRight.SetPosSize(iFrameX + iSide, iFrameY + iSide, -iSide, iEdge);
  m_cBlock.SetFrameTex(m_iFrame, &sTopLeft, &sBottomLeft, &sTopRight,
                       &sBottomRight, &sTop, &sBottom, &sLeft, &sRight,
                       iTexWidth, iTexHeight);
  sTopLeft.SetPosSize(iThumbX, 0, iThumbSide, iThumbCap);
  sBottomLeft.SetPosSize(iThumbX, iThumbCap + THUMB_MIDDLE_HEIGHT, iThumbSide,
                         iThumbCap);
  sTopRight.SetPosSize(iThumbX + iThumbSide + THUMB_MIDDLE_WIDTH, 0, iThumbSide,
                       iThumbCap);
  sBottomRight.SetPosSize(iThumbX + iThumbSide + THUMB_MIDDLE_WIDTH,
                          iThumbCap + THUMB_MIDDLE_HEIGHT, iThumbSide,
                          iThumbCap);
  sTop.SetPosSize(iThumbX + iThumbSide, 0, THUMB_MIDDLE_WIDTH, iThumbCap);
  sBottom.SetPosSize(iThumbX + iThumbSide, iThumbCap + THUMB_MIDDLE_HEIGHT,
                     THUMB_MIDDLE_WIDTH, iThumbCap);
  sLeft.SetPosSize(iThumbX, iThumbCap, iThumbSide, THUMB_MIDDLE_HEIGHT);
  sRight.SetPosSize(iThumbX + iThumbSide + THUMB_MIDDLE_WIDTH, iThumbCap,
                    iThumbSide, THUMB_MIDDLE_HEIGHT);
  m_cBlock.SetFrameTex(m_iThumb, &sTopLeft, &sBottomLeft, &sTopRight,
                       &sBottomRight, &sTop, &sBottom, &sLeft, &sRight,
                       iTexWidth, iTexHeight);

  m_cTitle.Setup(g_pcGfx, m_dwTexture, &SRect(TEX_PLAIN),
                 &SWinPoint(iTexWidth, iTexHeight));
  m_cTitle.SetColors(&SWinColor(JOYCURVE_TITLE_COLOR),
                     &SWinColor(TITLE_BACK_COLOR));
  m_cTitle.SetText("Joystick Curve:");
  float fPos =
      (CURVE_STRAIGHT - g_cLoginInfo.GetJoyCurve()) * CURVE_SLIDER_STEPS;
  m_cSlider.SetPos((int)(fPos * CURVE_SLIDER_SCALE));
  Layout();
}

// FUNCTION: AOA_2_8_0 0x46ADA0
// ?OnKey@CJoyCfgWin@@UAE_NPAVCKeyMgr@@@Z
bool CJoyCfgWin::OnKey(CKeyMgr* pcKeyMgr) {
  if (!m_bActive) return false;
  bool bUsed = CGfxWin::OnKey(pcKeyMgr);
  if (!bUsed) {
    bUsed = true;
    switch (pcKeyMgr->m_byLastChar) {
      case VK_LEFT:
        m_cSlider.Step(-1);
        break;
      case VK_RIGHT:
        m_cSlider.Step(1);
        break;
      default:
        bUsed = false;
    }
  }
  return bUsed;
}

// FUNCTION: AOA_2_8_0 0x46AE20
// ?OnSlide@CJoyCfgWin@@UAEXHHPAUSRect@@@Z
void CJoyCfgWin::OnSlide(int iId, int iPos, SRect* psThumb) {
  m_cBlock.SetFrame(m_iThumb, psThumb,
                    &SWinPoint(THUMB_CORNER_WIDTH, THUMB_CORNER_HEIGHT));
  float fPos = iPos * CURVE_SLIDER_UNSCALE;
  g_cLoginInfo.m_fJoyCurve = m_fCurve =
      CURVE_STRAIGHT - fPos / CURVE_SLIDER_STEPS;
  UpdateCurve();
}

// FUNCTION: AOA_2_8_0 0x46AE90
// ?OnPress@CJoyCfgWin@@UAEXPAVCWinBtn@@_N1@Z
void CJoyCfgWin::OnPress(CWinBtn* pcBtn, bool bDown, bool bInside) {
  if (pcBtn == &m_cClose && bDown) {
    ShowSceneMessage(RECALL_TEXT);
    Show(false);
  }
}

// FUNCTION: AOA_2_8_0 0x46AED0
// ?OnWinScreenMoved@CJoyCfgWin@@UAEXPAUSWinRef@@PAUSRect@@@Z
void CJoyCfgWin::OnWinScreenMoved(SWinRef* pcRef, SRect* psScreen) {
  if (pcRef->m_iId == GetId())
    Layout();
  else if (pcRef->m_iId == m_cSlider.GetId())
    m_cBlock.SetRect(m_iTrack, psScreen);
}

// FUNCTION: AOA_2_8_0 0x46AF10
// ?OnWinSized@CJoyCfgWin@@UAEXPAUSWinRef@@PAUSRect@@1@Z
void CJoyCfgWin::OnWinSized(SWinRef* pcRef, SRect* psWindow, SRect* psScreen) {
  if (pcRef->m_iId == GetId()) {
    Layout();
    SRect sRect;
    sRect.SetPosSize(m_sInner.GetWidth() - CLOSE_SIZE, CLOSE_TOP, CLOSE_SIZE,
                     CLOSE_SIZE);
    m_cClose.SetRect(&sRect);
    sRect.left = 0;
    sRect.right = m_sInner.GetWidth() - 1;
    sRect.bottom = m_sInner.GetHeight() - 1;
    sRect.top = sRect.bottom - SLIDER_HEIGHT;
    m_cSlider.SetRect(&sRect);
  } else if (pcRef->m_iId == m_cSlider.GetId())
    m_cBlock.SetRect(m_iTrack, psScreen);
}

// FUNCTION: AOA_2_8_0 0x46AFD0
// ?Layout@CJoyCfgWin@@QAEXXZ
void CJoyCfgWin::Layout() {
  m_cBlock.SetFrame(m_iFrame, &m_sScreen,
                    &SWinPoint(JOYCURVE_FRAME_WIDTH, JOYCURVE_FRAME_WIDTH));
  SRect sBack = m_sScreen;
  sBack.Inflate(-JOYCURVE_FRAME_WIDTH, -JOYCURVE_FRAME_WIDTH);
  m_cBlock.SetRect(m_iBack, &sBack);
  m_cTitle.SetRect(&SRect(JOYCURVE_TITLE_RECT));
  m_sGraph = m_sScreen;
  m_sGraph.Inflate(-WIN_MARGIN, -WIN_MARGIN);
  m_sGraph.top += GRAPH_TOP_SPACE;
  m_sGraph.bottom -= GRAPH_BOTTOM_SPACE;
  m_cBlock.SetRect(m_iGraphBack, &m_sGraph);
}

// FUNCTION: AOA_2_8_0 0x46B0F0
// ?UpdateCurve@CJoyCfgWin@@QAEXXZ
void CJoyCfgWin::UpdateCurve() {
  if (m_cCurve.GetVertexCount() == 0u) {
    m_cCurve.AddVertices(CURVE_POINTS, false);
    m_cCurve.SetColor(0, CURVE_END_POINTS, CURVE_END_COLOR);
    m_cCurve.SetColor(CURVE_POINTS - 1, 1, CURVE_END_COLOR);
    m_cCurve.SetColor(CURVE_END_POINTS, CURVE_POINTS - CURVE_END_POINTS - 1,
                      CURVE_COLOR);
  }
  float fStep = m_sGraph.GetWidth() / (float)CURVE_STEPS;
  m_cCurve.SetVertexRHW(0, m_sGraph.right - PIXEL_MIDDLE,
                        m_sGraph.top - PIXEL_MIDDLE, 0.0f, 1.0f);
  float fX = m_sGraph.left;
  float fLinear = (CURVE_SQUARE - GetCurve()) * CURVE_TO_LINEAR;
  float fSquare = 1.0f - fLinear;
  for (int i = 1; i < CURVE_POINTS; i++) {
    float fShare = (fX - m_sGraph.left) / m_sGraph.GetWidth();
    float fAbs = ABS(fShare);
    float fY = m_sGraph.bottom - (fShare * fShare * fSquare + fAbs * fLinear) *
                                     m_sGraph.GetHeight();
    m_cCurve.SetVertexRHW(i, fX - PIXEL_MIDDLE, fY - PIXEL_MIDDLE, 0.0f, 1.0f);
    fX += fStep;
  }
}

// FUNCTION: AOA_2_8_0 0x46B280
// ?OnWinActivate@CJoyCfgWin@@UAEXPAUSWinRef@@_N@Z
void CJoyCfgWin::OnWinActivate(SWinRef* pcRef, bool bOn) {
  if (pcRef->m_iId == GetId()) {
    if (bOn) {
      m_cBlock.SetColor(m_iFrame, &SWinColor(FRAME_ACTIVE_COLOR));
      m_cBlock.SetColor(m_iBack, &SWinColor(JOYCURVE_BACK_COLOR));
      m_cBlock.SetColor(m_iTrack, &SWinColor(TRACK_COLOR));
    } else {
      m_cBlock.SetColor(m_iFrame, &SWinColor(FRAME_IDLE_COLOR));
      m_cBlock.SetColor(m_iBack, &SWinColor(JOYCURVE_BACK_COLOR, IDLE_ALPHA));
      m_cBlock.SetColor(m_iTrack, &SWinColor(TRACK_COLOR, IDLE_ALPHA));
    }
  }
}

// FUNCTION: AOA_2_8_0 0x46B390
// ?Draw@CJoyCfgWin@@UAEXXZ
void CJoyCfgWin::Draw() {
  if (!m_bVisible) return;
  IDirect3DDevice7* piDev = g_pcGfx->m_c3DSurface.m_piDevice;
#line LINE_IN(295, 295, 298)
  AOA_ASSERT(piDev);
  g_pcGfx->GetImageMgr()->SetCurrentTexture(m_dwTexture, 0, 0);
  CDxStageStates* pcStages = &g_pcGfx->m_c3DSurface.m_cStageStates;
  pcStages->Set(0u, D3DTSS_COLOROP, D3DTOP_MODULATE);
  pcStages->Set(0u, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
  pcStages->Set(0u, D3DTSS_MINFILTER, D3DTFN_POINT);
  pcStages->Set(0u, D3DTSS_MAGFILTER, D3DTFG_POINT);
  CDxRenderStates* pcStates = &g_pcGfx->m_c3DSurface.m_cRenderStates;
  pcStates->Set(D3DRENDERSTATE_ALPHABLENDENABLE, TRUE);
  pcStates->Set(D3DRENDERSTATE_SRCBLEND, D3DBLEND_SRCALPHA);
  pcStates->Set(D3DRENDERSTATE_DESTBLEND, D3DBLEND_INVSRCALPHA);
  pcStates->Set(D3DRENDERSTATE_ZENABLE, FALSE);
  pcStates->Set(D3DRENDERSTATE_CLIPPING, FALSE);
  m_cBlock.Draw(piDev);
  m_cTitle.Draw(piDev);
  g_pcGfx->GetImageMgr()->UnbindAll();
  pcStages->Set(0u, D3DTSS_COLOROP, D3DTOP_SELECTARG2);
  m_cCurve.Draw(piDev, 0u);
  pcStates->Set(D3DRENDERSTATE_CLIPPING, TRUE);
  pcStates->Set(D3DRENDERSTATE_ZENABLE, TRUE);
}

// emitted here from headers
// TEMPLATE: AOA_2_8_0 0x456740
// ?Remove@?$CVarArray@VCDxFVFBlock@@@@QAEXJJ@Z
// TEMPLATE: AOA_2_8_0 0x456930
// ??4?$CIndexList@USBlock@CDxFVFBlock@@@@QAEXABV0@@Z
