#line 2 "D:\\dv\\aoa\\src\\DirectXCode\\DxTgtWin.cpp"
#if AOA_VERSION >= AOA_2_9_2
#line 2 "C:\\dv\\aoa\\src\\DirectXCode\\DxTgtWin.cpp"
#endif
// See DxTgtWin.hpp.

// the headers below need these first
#include <math.h>
#if AOA_VERSION >= AOA_2_8_2
#include <memory>
#endif
#include "LogFile.hpp"
#include "Str.hpp"
#include "WinTypes.hpp"

#include "AoAAssert.hpp"
#include "AoAGame.h"
#include "AoA_DispMgr.hpp"
#include "AoA_SceneObj.hpp"
#include "AoA_ShipSystem.hpp"
#include "DataFile.hpp"
#include "DataHandler.hpp"
#include "DataStream.hpp"
#include "Dx3DSurface.hpp"
#include "DxErrorString.hpp"
#include "DxTgtWin.hpp"
#include "GfxObj.hpp"
#include "Point.hpp"
#include "StrParser.hpp"
#include "TargetBase.hpp"
#include "TerrainNames.hpp"
#include "Timer.hpp"

#define TARGET_TEXT_COLOR 0x796C59
#define GRAPH_GRID_COLOR 0x34330A
#define GRAPH_LINE_COLOR 0x00FF00
#define DAMAGE_COLOR 0xA2FABB
#define SELECTED_BACK_COLOR 0x68u, 0x74u, 0x94u, 0xFFu
#define TITLE_TEXT_COLOR 0x054259
// of the window, until the player moves it
#define FIRST_TARGET_WIN_POS 100, 100
// left, top, width and height of the window's parts
#define TGTPANEL_TITLE_RECT 26, 4, 113, 12
#define NAME_RECT 30, 4, 105, 12
#define SYSTEM_RECT 50, 21, 78, 12
#define TIME_RECT 145, 28, 28, 11
#define CLOSING_RECT 145, 47, 31, 11
#define SPEED_RECT 145, 66, 30, 11
#define DISTANCE_RECT 130, 85, 52, 9
#define LOCK_RECT 48, 35, 24, 10
#define HUD_ARCHIVE "hud.aoa"
#define TARGET_LOCK_TEXT_COLOR 255u, 0u, 0u  // until the skin is loaded
#define SKIN_LOCK_TEXT_COLOR 0x5Cu, 0xA2u, 0xD7u
#define DAMAGE_RECT 9, 58, 27, 11
#define BOUNTY_RECT 6, 84, 36, 11
#define KEY_RECT 163, 5, 8, 11
#define OTHER_TEXT_RECT 0, 0, 5, 5
#define GRAPH_SLANT 5.0f  // what the graph's lower edge rises at its corners
#define BLANK_SIZE 16
#define TGTPANEL_GRAPH_COLOR 0xFFFFFF00u
#define TIME_INSET 12u
#define TIME_INSIDE_INSET 3u  // less when the ships are inside each other
#define CLOSING_INSET 9u
#define SHORT_TIME_LEN 2u  // longer texts start at the left
#define SHORT_CLOSING_LEN 3u
#define LONGEST_SHOWN_DIST 9999999.0f
#define MAX_SHOWN_BOUNTY 99999
#define UNITS_PER_KILO 1000.0f  // for "k"
#define TGTPANEL_VALUE_TEXT_LEN 64
#define SKIN_WORD_LEN 128
#define HEIGHT_WORD 3  // the last of four numbers: left, top, width, height
#define ALPHA_WORD 3u  // red, green, blue, alpha

#define KM_DIST 1200  // meters, from there on kilometers are shown
#define TARGET_TEXTURE_SIZE 256
#define ICON_TEXTURE "TgtIcons.tga"
#define ICON_COUNT 10
#define ICON_SIZE 10
#define SELECTED_WIDTH 32  // the title of the current target
#define SELECTED_HEIGHT 16
#define TGTPANEL_TITLE_COLOR 0, 0, 0, 0xB1
#define SELECTED_COLOR 0x52, 0x5B, 0x75
// the font that the texture is made like
#define TARGET_FONT_SURFACE DXFONT_SMALLEST

// GLOBAL: AOA_2_8_0 0x607C38
SDxFrameUse* CDxTgtWin::ms_psSkinTextureBlock = NULL;
// GLOBAL: AOA_2_8_0 0x607C3C
SDxFrameUse* CDxTgtWin::ms_psIconBlock = NULL;
// GLOBAL: AOA_2_8_0 0x607C40
SDxFrameUse* CDxTgtWin::ms_psBlankBlock = NULL;
// GLOBAL: AOA_2_8_0 0x607C44
SDxFrameUse* CDxTgtWin::ms_psSelectedBlock = NULL;
// GLOBAL: AOA_2_8_0 0x607C48
CDxTex* CDxTgtWin::ms_pcTexture = NULL;

// FUNCTION: AOA_2_8_0 0x559240
// ??1CDxTgtWinSet@@UAE@XZ
CDxTgtWinSet::~CDxTgtWinSet() {
  CDxTgtWin::ms_psSkinTextureBlock = NULL;
  CDxTgtWin::ms_psIconBlock = NULL;
  CDxTgtWin::ms_psBlankBlock = NULL;
  CDxTgtWin::ms_psSelectedBlock = NULL;
  CDxTgtWin::ms_pcTexture = NULL;
}

// FUNCTION: AOA_2_8_0 0x5592C0
// ?Setup@CDxTgtWinSet@@UAEXXZ
void CDxTgtWinSet::Setup() {
#line LINE_IN(64, 68, 68)
  AOA_ASSERT(g_pcGfx && g_pcGfx->IsActive());
  CStr cName;
  for (unsigned int i = 0u; i < WIN_COUNT; i++) {
    m_acWins[i].m_iWindow = i;
    cName.Format("DxTgtWin_%d", i + 1u);
    m_acWins[i].SetName(cName);
    m_acWins[i].Setup(g_pcGfx);
    Add(&m_acWins[i], false);
  }
}

// FUNCTION: AOA_2_8_0 0x5593B0
// ?Update@CDxTgtWinSet@@UAEXXZ
void CDxTgtWinSet::Update() {
  CAOATarget* pcTargets = g_pcWorld->m_pcTargets;
  for (BYTE i = 0u; i < WIN_COUNT; i++) {
    CGameShip* pcShip = pcTargets->GetEntry(i);
    m_acWins[i].SetTarget(pcShip, (BYTE)pcTargets->m_cWindow == i);
    m_acWins[i].Update();
    m_acWins[i].SetLockPercent((int)pcTargets->GetPercentLock(i));
  }
}

// FUNCTION: AOA_2_8_0 0x559420
// ?Draw@CDxTgtWinSet@@UAEXXZ
void CDxTgtWinSet::Draw() {
  CDxRenderStates& rcRenderStates = g_pcGfx->m_c3DSurface.m_cRenderStates;
  rcRenderStates.Set(D3DRENDERSTATE_ALPHABLENDENABLE, TRUE);
  rcRenderStates.Set(D3DRENDERSTATE_LIGHTING, FALSE);
  rcRenderStates.Set(D3DRENDERSTATE_CLIPPING, FALSE);
  rcRenderStates.Set(D3DRENDERSTATE_ZENABLE, FALSE);
  CDxStageStates& rcStageStates = g_pcGfx->m_c3DSurface.m_cStageStates;
  rcStageStates.Set(0u, D3DTSS_MINFILTER, D3DTFN_LINEAR);
  rcStageStates.Set(0u, D3DTSS_MAGFILTER, D3DTFG_LINEAR);
  rcStageStates.Set(0u, D3DTSS_COLOROP, D3DTOP_MODULATE);
  rcStageStates.Set(0u, D3DTSS_COLORARG1, D3DTA_TEXTURE);
  rcStageStates.Set(0u, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
  rcStageStates.Set(0u, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
  CWinMgr::Draw();
  rcRenderStates.Set(D3DRENDERSTATE_ZENABLE, TRUE);
  rcRenderStates.Set(D3DRENDERSTATE_CLIPPING, TRUE);
  rcRenderStates.Set(D3DRENDERSTATE_LIGHTING, TRUE);
  rcRenderStates.Set(D3DRENDERSTATE_ALPHABLENDENABLE, FALSE);
}

// FUNCTION: AOA_2_8_0 0x559500
// ?RemoveShip@CDxTgtWinSet@@QAEXPAVCGameShip@@@Z
void CDxTgtWinSet::RemoveShip(CGameShip* pcShip) {
  for (int i = 0; i < WIN_COUNT; i++)
    if (m_acWins[i].m_pcTarget == pcShip) m_acWins[i].SetTarget(NULL, false);
}

// FUNCTION: AOA_2_8_0 0x559540
// ?UpdateShip@CDxTgtWinSet@@QAEXPAVCGameShip@@@Z
void CDxTgtWinSet::UpdateShip(CGameShip* pcShip) {
  for (int i = 0; i < WIN_COUNT; i++)
    if (m_acWins[i].m_pcTarget == pcShip) m_acWins[i].Update();
}

#if AOA_VERSION >= AOA_2_9_2
// FUNCTION: AOA_2_9_2 0x5016D0
// ?GetIndexedWin@CDxTgtWinSet@@QAEPAVCDxTgtWin@@I@Z
CDxTgtWin* CDxTgtWinSet::GetIndexedWin(unsigned int uIndex) {
  if (uIndex >= WIN_COUNT) {
    g_cLog.Printf(
        "(Error Check) CAoATgtWinMgr::GetIndexedWin: lIndex(%d) is out of "
        "range",
        uIndex);
    return NULL;
  }
  return &m_acWins[uIndex];
}
#endif

// sets a color from one number, red on top and blue in the low byte
static inline void SetRGB(SGfxColor& rsColor, int iColor) {
  rsColor.m_ucRed = (BYTE)(iColor >> RED_SHIFT);
  rsColor.m_ucGreen = (BYTE)(iColor >> GREEN_SHIFT);
  rsColor.m_ucBlue = (BYTE)iColor;
}

// FUNCTION: AOA_2_8_0 0x559570
// ??0CDxTgtWin@@QAE@XZ
// SYNTHETIC: AOA_2_8_0 0x559870
// ??_GCDxTgtWin@@UAEPAXI@Z
CDxTgtWin::CDxTgtWin() : CGfxWin(NULL) {
  SetName("DxTgtWin");
  SetSizable(false, false);
  SetCanActivate(true);
  m_bDirty = true;
  m_pcTarget = NULL;
  m_bLoadSize = false;
  m_bCurrent = false;
  m_iWindow = 0;
  m_bShapeDirty = false;
  m_bView = true;
  m_bViewDirty = false;
  m_dwViewCount = 0u;
  m_iSkinBlock = 0;
  m_iTitleBlock = 0;
  m_pcGraphBlock = NULL;
  m_iLockPercent = 0;
  m_iShape = 0;
  m_iDisposition = 0;
  SetRGB(m_sTextColor.m_sColor, TARGET_TEXT_COLOR);
  SetRGB(m_sGridColor.m_sColor, GRAPH_GRID_COLOR);
  SetRGB(m_sLineColor.m_sColor, GRAPH_LINE_COLOR);
  SetRGB(m_sDamageColor.m_sColor, DAMAGE_COLOR);
  m_sSelBackColor.m_sColor.Set(SELECTED_BACK_COLOR);
  SetRGB(m_sTitleColor.m_sColor, TITLE_TEXT_COLOR);
  m_cBlock.Setup(VERTEX_SCREEN_COLOR_PICTURE);
  m_cTexts.SetSize(ceTextCount);
  m_iGraphPos = 0;
  m_dwGraphTime = 0u;
  Show(true);
  MoveTo(FIRST_TARGET_WIN_POS);
  Attach(this);
  AddChild(&m_cShapeList, false);
  m_cShapeList.AddListener(this);
}

// FUNCTION: AOA_2_8_0 0x559890
// ??1CDxTgtWin@@UAE@XZ
CDxTgtWin::~CDxTgtWin() {}

// FUNCTION: AOA_2_8_0 0x559B00
// ?SetView@CDxTgtWin@@QAEX_N@Z
void CDxTgtWin::SetView(bool bView) {
  if (m_bView != bView) {
    m_bView = bView;
    m_bViewDirty = true;
  }
}

// FUNCTION: AOA_2_8_0 0x559B20
// ?Write@CDxTgtWin@@UAEXPAVCDataStream@@@Z
void CDxTgtWin::Write(CDataStream* pcStream) {
  CGfxWin::Write(pcStream);
  pcStream->Write((uint32)TGTWIN_MAGIC);
  pcStream->Write((uint32)TGTWIN_VERSION);
  pcStream->Write((uint32)m_bView);
}

// FUNCTION: AOA_2_8_0 0x559CA0
// ?Read@CDxTgtWin@@UAE_NPAVCDataStream@@_N@Z
bool CDxTgtWin::Read(CDataStream* pcStream, bool bSize) {
  bool bRet = CGfxWin::Read(pcStream, bSize);
  if (pcStream->GetReadLeft() >= sizeof(uint32) &&
      *(uint32*)pcStream->GetReadPtr(0) == TGTWIN_MAGIC) {
    pcStream->Skip(sizeof(uint32));
    uint32 uVer;
    pcStream->Read(uVer);
    if (uVer == TGTWIN_VERSION) {
      uint32 uView;
      pcStream->Read(uView);
      m_bView = uView != 0u;
    }
  }
  return bRet;
}

// FUNCTION: AOA_2_8_0 0x559E30
// ?Update@CDxTgtWin@@UAEXXZ
void CDxTgtWin::Update() {
  UpdateGraph();
  m_cShapeList.Update();
  CDxTextMgr* pcTextMgr = g_pcGfx->m_pcTextMgr;
  for (unsigned int i = 0u; i < m_cTexts.GetCount(); i++) {
    STgtText& rsText = m_cTexts[i];
    if (rsText.m_bDirty) {
      if (!rsText.m_cText.IsEmpty())
        pcTextMgr->DrawAligned(&rsText.m_cText, ms_pcTexture->m_pcSurface,
                               rsText.psTexBlock->rcArea, rsText.m_iFont, true,
                               rsText.m_iAlign);
      else
        pcTextMgr->ClearTextSurface(ms_pcTexture->m_pcSurface,
                                    &rsText.psTexBlock->rcArea);
      rsText.m_bDirty = false;
    }
  }
}

// FUNCTION: AOA_2_8_0 0x559F10
// ?Draw@CDxTgtWin@@UAEXXZ
void CDxTgtWin::Draw() {
  IDirect3DDevice7* piDevice = g_pcGfx->GetDev();
  g_pcGfx->m_c3DSurface.m_cRenderStates.Set(D3DRENDERSTATE_DESTBLEND,
                                            D3DBLEND_INVSRCALPHA);
  ms_pcTexture->Select(0u);
  m_cBlock.Draw(piDevice);
  m_cShapeList.Draw(piDevice);
}

// FUNCTION: AOA_2_8_0 0x559F60
// ?OnWinScreenMoved@CDxTgtWin@@UAEXPAUSWinRef@@PAUSRect@@@Z
void CDxTgtWin::OnWinScreenMoved(SWinRef* pcRef, SRect* psScreen) {
  if (pcRef->m_iId == GetId()) Place(psScreen);
}

// FUNCTION: AOA_2_8_0 0x559F90
// ?OnWinSized@CDxTgtWin@@UAEXPAUSWinRef@@PAUSRect@@1@Z
void CDxTgtWin::OnWinSized(SWinRef* pcRef, SRect* psWindow, SRect* psScreen) {
  if (pcRef->m_iId == GetId()) Place(psScreen);
}

// FUNCTION: AOA_2_8_0 0x559FC0
// ?OnWinActivate@CDxTgtWin@@UAEXPAUSWinRef@@_N@Z
void CDxTgtWin::OnWinActivate(SWinRef* pcRef, bool bOn) {
  if (pcRef->m_iId == GetId() && g_pcWorld) {
    if (bOn) g_pcWorld->m_pcTargets->m_cWindow = m_iWindow;
    if (g_pcWorld && m_bCurrent != bOn) SetCurrent(bOn);
  }
}

// FUNCTION: AOA_2_8_0 0x55A020
// ?OnSelect@CDxTgtWin@@UAEXHPAUSWinDropItem@@@Z
void CDxTgtWin::OnSelect(int iId, SWinDropItem* pcItem) {
  if (iId == m_cShapeList.GetId() && m_pcTarget)
    m_pcTarget->m_iBlipType = pcItem->m_dwData;
}

// puts rc where rcAt lies on the window's rect psScreen
static inline void PlaceIn(SRect& rc, const SRect* psScreen,
                           const SRect& rcAt) {
  rc.SetPosSize(psScreen->left + rcAt.left, psScreen->top + rcAt.top,
                rcAt.GetWidth(), rcAt.GetHeight());
}

// FUNCTION: AOA_2_8_0 0x55A050
// ?Place@CDxTgtWin@@QAEXPAUSRect@@@Z
void CDxTgtWin::Place(SRect* psScreen) {
  SRect rc;
  rc.SetPosSize(psScreen->left + m_rcTitle.left, psScreen->top + m_rcTitle.top,
                m_rcTitle.GetWidth(), m_rcTitle.GetHeight());
  m_cBlock.SetRect(m_iTitleBlock, &rc);
  m_cBlock.SetRect(m_iSkinBlock, psScreen);
  rc.SetPosSize(psScreen->left + m_rcGraph.left, psScreen->top + m_rcGraph.top,
                m_rcGraph.GetWidth(), m_rcGraph.GetHeight());
  m_cBlock.SetRect(m_iGraphBlock, &rc);
  // the lower edge is slanted
  int iStride;
  float* pfVertices = m_cBlock.GetVertices(m_iGraphBlock, &iStride);
  pfVertices[iStride * 2] -= GRAPH_SLANT;
  pfVertices[iStride * 3] -= GRAPH_SLANT;
  for (unsigned int i = 0u; i < m_cTexts.GetCount(); i++) {
    STgtText& rsText = m_cTexts[i];
    PlaceIn(rc, psScreen, rsText.m_sRect);
    m_cBlock.SetRect(rsText.m_iBlock, &rc);
  }
}

// Makes the texture and the rectangles that the window is drawn with, reads the
// file of its look and makes the list of signs to choose from.
// FUNCTION: AOA_2_8_0 0x55A1F0
// ?Setup@CDxTgtWin@@QAEXPAVCDx7Api@@@Z
void CDxTgtWin::Setup(CDx7Api* pcGfx) {
  SRect rcIcon;
  CDxImageMgr* pcImageMgr = g_pcGfx->m_pcImageMgr;
  CDxSurface* pcFontSurface = pcImageMgr->GetSurface(
      g_pcGfx->m_pcTextMgr->m_cFonts[TARGET_FONT_SURFACE].m_dwSurface, NULL);
#line LINE_IN(359, 363, 401)
  AOA_ASSERT(pcFontSurface);
  IDirectDrawSurface7* piLike = pcFontSurface->m_cSurfaceList[0u].piDxSurface;
  // one texture for all three windows
  if (!ms_pcTexture)
    ms_pcTexture = pcImageMgr->AllocCompatibleTexture(
        TARGET_TEXTURE_SIZE, TARGET_TEXTURE_SIZE, piLike);
  // the rectangles that it is drawn with
  m_iTitleBlock = m_cBlock.AddRects(1, 0);
  m_rcTitle.SetPosSize(TGTPANEL_TITLE_RECT);
  m_iSkinBlock = m_cBlock.AddRects(2, 0);
  m_iGraphBlock = m_iSkinBlock + 1;
  for (unsigned int i = 0u; i < m_cTexts.GetCount(); i++) {
    STgtText& rsText = m_cTexts[i];
    rsText.m_iBlock = m_cBlock.AddRects(1, 0);
    m_cBlock.SetColor(rsText.m_iBlock, (SWinColor*)&m_sTextColor.m_sColor);
    rsText.m_iFont = DXFONT_SMALLEST;
    switch (i) {
      case ceTextName:
        rsText.m_sRect.SetPosSize(NAME_RECT);
        rsText.m_iFont = DXFONT_SMALL;
        rsText.m_iAlign = DXTEXT_CENTER;
        break;
      case ceTextSystem:
        rsText.m_sRect.SetPosSize(SYSTEM_RECT);
        rsText.m_iFont = DXFONT_SMALL;
        break;
      case ceTextTime:
        rsText.m_sRect.SetPosSize(TIME_RECT);
        break;
      case ceTextClosing:
        rsText.m_sRect.SetPosSize(CLOSING_RECT);
        break;
      case ceTextSpeed:
        rsText.m_sRect.SetPosSize(SPEED_RECT);
        break;
      case ceTextDistance:
        rsText.m_sRect.SetPosSize(DISTANCE_RECT);
        break;
      case ceTextLock:
        rsText.m_sRect.SetPosSize(LOCK_RECT);
#if AOA_VERSION >= AOA_2_8_2
        m_cBlock.SetColor(rsText.m_iBlock, &SWinColor(TARGET_LOCK_TEXT_COLOR));
#endif
        break;
      case ceTextDamage:
        rsText.m_sRect.SetPosSize(DAMAGE_RECT);
        rsText.m_iAlign = DXTEXT_CENTER;
        break;
      case ceTextBounty:
        rsText.m_sRect.SetPosSize(BOUNTY_RECT);
        rsText.m_iAlign = DXTEXT_CENTER;
        break;
      case ceTextKey:
        rsText.m_sRect.SetPosSize(KEY_RECT);
        rsText.m_iFont = DXFONT_SMALL;
        rsText.m_iAlign = DXTEXT_CENTER;
        break;
      default:
        rsText.m_sRect.SetPosSize(OTHER_TEXT_RECT);
        break;
    }
  }
  // a white place in the texture, to draw areas in one color
  if (!ms_psBlankBlock) {
    ms_psBlankBlock = ms_pcTexture->Alloc(BLANK_SIZE, BLANK_SIZE, 0);
    ms_pcTexture->m_pcSurface->FillRGBA(&ms_psBlankBlock->rcArea, COLOR_WHITE);
  }
  m_rcBlank = ms_psBlankBlock->rcArea;
#if AOA_VERSION >= AOA_2_9_2
  m_cShapeList.Setup(ms_pcTexture->m_dwHandle, &m_rcBlank,
                     &SWinPoint(TARGET_TEXTURE_SIZE, TARGET_TEXTURE_SIZE));
#else
  m_cShapeList.Setup(g_pcGfx, ms_pcTexture->m_dwHandle, &m_rcBlank,
                     &SWinPoint(TARGET_TEXTURE_SIZE, TARGET_TEXTURE_SIZE));
#endif
  // places and colors from the file of the skin
  LoadConfig("tgtwin2.cfg");
  // the signs, and the mark of the selected one
  if (!ms_psIconBlock) {
    ms_psIconBlock = ms_pcTexture->Alloc(ICON_COUNT * ICON_SIZE, ICON_SIZE, 0);
    g_pcGfx->m_pcImageMgr->LoadPlainImage(ICON_TEXTURE, false, piLike);
    CDxSurface* pcIconSrc = g_pcGfx->m_pcImageMgr->GetSurface(0u, ICON_TEXTURE);
#line LINE_IN(450, 455, 493)
    AOA_ASSERT(pcIconSrc);
    SRect rcSrc(0, 0, ICON_COUNT * ICON_SIZE - 1, ICON_SIZE - 1);
    POINT pt;
    SetPoint(pt, ms_psIconBlock->rcArea.left, ms_psIconBlock->rcArea.top);
    pcIconSrc->Blit(ms_pcTexture->m_pcSurface, &pt, &rcSrc);
    if (!ms_psSelectedBlock) {
      ms_psSelectedBlock =
          ms_pcTexture->Alloc(SELECTED_WIDTH, SELECTED_HEIGHT, 0);
      rcIcon.SetPosSize(TARGET_TEXTURE_SIZE - SELECTED_WIDTH, 0, SELECTED_WIDTH,
                        SELECTED_HEIGHT);
      SetPoint(pt, ms_psSelectedBlock->rcArea.left,
               ms_psSelectedBlock->rcArea.top);
      pcIconSrc->Blit(ms_pcTexture->m_pcSurface, &pt, &rcIcon);
    }
  }
  // the list of the signs to choose from
  m_cShapeList.SetDropHeight(
      (m_cShapeList.m_pcDropTable->m_iRowGap + ICON_SIZE) * ICON_COUNT);
  m_cShapeList.m_pcDropTable->SetColumnIndent(0u, 0);
  m_cShapeList.SetShowPicture(true);
  rcIcon = ms_psIconBlock->rcArea;
  rcIcon.SetWidth(ICON_SIZE);
  for (unsigned int uIcon = 0u; uIcon < ICON_COUNT; uIcon++) {
    SWinDropItem* pcItem = m_cShapeList.AddItem(uIcon + 1u, ICON_SIZE, NULL);
    m_cShapeList.m_pcDropTable->SetCellImage(
        pcItem->m_uRow, 0u, ms_pcTexture->m_dwHandle, &rcIcon,
        &SWinPoint(TARGET_TEXTURE_SIZE, TARGET_TEXTURE_SIZE));
    rcIcon.Offset(ICON_SIZE, 0);
  }
  m_cShapeList.Select(0, NULL);
  m_rcSelected = ms_psSelectedBlock->rcArea;
  m_cBlock.SetTex(m_iTitleBlock, &m_rcBlank, TARGET_TEXTURE_SIZE,
                  TARGET_TEXTURE_SIZE);
  m_cBlock.SetColor(m_iTitleBlock, &SWinColor(TGTPANEL_TITLE_COLOR));
}

// A text as atoi takes it.
static inline const char* GetText(const CStr& rcText) { return rcText.Str(); }

// A rectangle as left, top, width and height, and a color, from the words from
// iWord on. The operand order of all 14 rectangles depends
// on how many variables ReadRect takes, the calls behind them on its length.
static inline void ReadRect(CStrParser& rcParser, int iWord, SRect* psRect) {
  CStr cText((unsigned int)TGTPANEL_VALUE_TEXT_LEN);
  {
    rcParser.GetWord(cText, iWord);
    psRect->left = (long)atoi(cText.Str());
  }
  {
    rcParser.GetWord(cText, iWord + 1);
    psRect->top = (long)atoi(cText.Str());
  }
  {
    rcParser.GetWord(cText, iWord + 2);
    psRect->SetWidth((long)atoi(cText.Str()));
  }
  {
    rcParser.GetWord(cText, iWord + HEIGHT_WORD);
    psRect->SetHeight((long)atoi(cText.Str()));
  }
}

// a color from a line of the file, a word for each part
static inline void ReadColor(CStrParser& rcParser, unsigned int uWord,
                             SGfxColor* psColor) {
  CStr cText((unsigned int)TGTPANEL_VALUE_TEXT_LEN);
  rcParser.GetWord(cText, uWord);
  psColor->m_ucRed = atoi(GetText(cText));
  rcParser.GetWord(cText, uWord + 1u);
  psColor->m_ucGreen = atoi(GetText(cText));
  rcParser.GetWord(cText, uWord + 2u);
  psColor->m_ucBlue = atoi(GetText(cText));
  rcParser.GetWord(cText, uWord + ALPHA_WORD);
  psColor->m_ucAlpha = atoi(GetText(cText));
}

// Reads from a text file where each part of the window is and how it looks.
// FUNCTION: AOA_2_8_0 0x55A800
// ?LoadConfig@CDxTgtWin@@QAEXPBD@Z
void CDxTgtWin::LoadConfig(const char* pcFile) {
#if AOA_VERSION >= AOA_2_8_2
  CStrParser cParser;
  cParser.SetSeparators(" :,\t\n\r");
  CDataFile cFile(pcFile, FILE_READ | FILE_LOAD);
  if (cFile.m_bLoaded == false) {
    // no file of its own: the one in the archive
    CDataHandler cArchive(HUD_ARCHIVE, false);
    std::auto_ptr<char> pcText(cArchive.GetEntry(pcFile, NULL));
    char* pcEntry = pcText.get();
    if (!pcEntry) return;
    cParser.SetText(pcEntry);
  } else {
    cParser.SetText(cFile.GetText());
  }
#else
  CDataFile cFile(pcFile, FILE_READ | FILE_LOAD);
  if (cFile.m_bLoaded == false) return;
  CStrParser cParser;
  cParser.SetSeparators(" :,\t\n");
  cParser.SetText(cFile.GetText());
#endif
  unsigned int uCount = cParser.GetWordCount();
  CStr cWord((unsigned int)SKIN_WORD_LEN);
  SRect rcTex;
  unsigned int i;
  // a line is *name followed by its values
  for (i = 0u; i < uCount; i++) {
    if (*cParser.GetWordStart(i) != '*') continue;
    if (cParser.CompareWord(i, 1, "Texture")) {
      cParser.GetWord(cWord, i + 1u);
      LoadSkin(cWord);
    } else if (cParser.CompareWord(i, 1, "IconRect"))
      ReadRect(cParser, i + 1u, &m_rcIcon);
    else if (cParser.CompareWord(i, 1, "GraphRect"))
      ReadRect(cParser, i + 1u, &m_rcGraph);
    else if (cParser.CompareWord(i, 1, "ShipRect"))
      ReadRect(cParser, i + 1u, &m_rcView);
    else if (cParser.CompareWord(i, 1, "NameRect"))
      ReadRect(cParser, i + 1u, &m_cTexts[ceTextName].m_sRect);
    else if (cParser.CompareWord(i, 1, "NameBkRect"))
      ReadRect(cParser, i + 1u, &m_rcTitle);
    else if (cParser.CompareWord(i, 1, "ShipNameRect"))
      ReadRect(cParser, i + 1u, &m_cTexts[ceTextSystem].m_sRect);
    else if (cParser.CompareWord(i, 1, "EtiRect"))
      ReadRect(cParser, i + 1u, &m_cTexts[ceTextTime].m_sRect);
    else if (cParser.CompareWord(i, 1, "CSRect"))
      ReadRect(cParser, i + 1u, &m_cTexts[ceTextClosing].m_sRect);
    else if (cParser.CompareWord(i, 1, "SpeedRect"))
      ReadRect(cParser, i + 1u, &m_cTexts[ceTextSpeed].m_sRect);
    else if (cParser.CompareWord(i, 1, "DistRect"))
      ReadRect(cParser, i + 1u, &m_cTexts[ceTextDistance].m_sRect);
    else if (cParser.CompareWord(i, 1, "LockRect"))
      ReadRect(cParser, i + 1u, &m_cTexts[ceTextLock].m_sRect);
    else if (cParser.CompareWord(i, 1, "ShiftRect"))
      ReadRect(cParser, i + 1u, &m_cTexts[ceTextDamage].m_sRect);
    else if (cParser.CompareWord(i, 1, "BountyRect"))
      ReadRect(cParser, i + 1u, &m_cTexts[ceTextBounty].m_sRect);
    else if (cParser.CompareWord(i, 1, "DispRect"))
      ReadRect(cParser, i + 1u, &m_cTexts[ceTextKey].m_sRect);
    else if (cParser.CompareWord(i, 1, "TxtClr"))
      ReadColor(cParser, i + 1u, &m_sTextColor.m_sColor);
    else if (cParser.CompareWord(i, 1, "GridClr"))
      ReadColor(cParser, i + 1u, &m_sGridColor.m_sColor);
    else if (cParser.CompareWord(i, 1, "GraphLineClr"))
      ReadColor(cParser, i + 1u, &m_sLineColor.m_sColor);
    else if (cParser.CompareWord(i, 1, "DamageClr"))
      ReadColor(cParser, i + 1u, &m_sDamageColor.m_sColor);
    else if (cParser.CompareWord(i, 1, "PrimSelBkClr"))
      ReadColor(cParser, i + 1u, &m_sSelBackColor.m_sColor);
    else if (cParser.CompareWord(i, 1, "PrimTitleClr"))
      ReadColor(cParser, i + 1u, &m_sTitleColor.m_sColor);
  }

  // the curves of the shields and the damage
#if AOA_VERSION >= AOA_2_9_2
  uCount = m_rcGraph.GetWidth();
  uCount = uCount * 2;
  m_aiShields.SetSize(uCount);
  uCount = m_rcGraph.GetWidth();
  uCount = uCount * 2;
  m_aiDamage.SetSize(uCount);
#else
  uCount = m_rcGraph.GetWidth() * 2;
  m_aiShields.Remove(-1, -1);
  m_aiShields.Add(uCount, NULL);
  uCount = m_rcGraph.GetWidth() * 2;
  m_aiDamage.Remove(-1, -1);
  m_aiDamage.Add(uCount, NULL);
#endif
  // give back the places in the texture that an earlier file took
  if (ms_pcTexture) {
    if (m_pcGraphBlock != NULL) {
      ms_pcTexture->FreeUse(m_pcGraphBlock->uId);
    }
    for (i = 0u; i < m_cTexts.GetCount(); i++)
      if (m_cTexts[i].psTexBlock != NULL) {
        ms_pcTexture->FreeUse(m_cTexts[i].psTexBlock->uId);
      }
  }
  // new ones in the sizes of this file
  CDxImageMgr* pcImageMgr = g_pcGfx->m_pcImageMgr;
  CDxSurface* pcFontSurface = pcImageMgr->GetSurface(
      g_pcGfx->GetTextMgr()->m_cFonts[TARGET_FONT_SURFACE].m_dwSurface, NULL);
#line LINE_IN(611, 627, 665)
  AOA_ASSERT(pcFontSurface);
  IDirectDrawSurface7* piLike;
  piLike = pcFontSurface->m_cSurfaceList[0u].piDxSurface;
  if (ms_pcTexture == NULL)
    ms_pcTexture = pcImageMgr->AllocCompatibleTexture(
        TARGET_TEXTURE_SIZE, TARGET_TEXTURE_SIZE, piLike);
  m_cGraph.Free();
  m_cGraph.CreateLike(piLike, m_rcGraph.GetWidth(), m_rcGraph.GetHeight(),
                      false, true);
  m_pcGraphBlock =
      ms_pcTexture->Alloc(m_rcGraph.GetWidth(), m_rcGraph.GetHeight(), 0);
#line LINE_IN(621, 637, 675)
  AOA_ASSERT(m_pcGraphBlock);
  ms_pcTexture->m_pcSurface->FillRGBA(&m_pcGraphBlock->rcArea,
                                      TGTPANEL_GRAPH_COLOR);
  rcTex.SetPosSize(m_pcGraphBlock->rcArea.left, m_pcGraphBlock->rcArea.top,
                   m_rcGraph.GetWidth(), m_rcGraph.GetHeight());
  m_cBlock.SetTex(m_iGraphBlock, &rcTex, TARGET_TEXTURE_SIZE,
                  TARGET_TEXTURE_SIZE);
  m_cGraph.PackColor(&m_sGridColor);
  m_cGraph.PackColor(&m_sLineColor);
  m_cGraph.PackColor(&m_sDamageColor);
  // a place and a color for each text
  for (i = 0u; i < m_cTexts.GetCount(); i++) {
    STgtText* psUpdateInfo = &m_cTexts[i];
#if AOA_VERSION >= AOA_2_8_2
    if (i == ceTextLock)
      m_cBlock.SetColor(psUpdateInfo->m_iBlock,
                        &SWinColor(SKIN_LOCK_TEXT_COLOR));
    else
#endif
      m_cBlock.SetColor(psUpdateInfo->m_iBlock,
                        (SWinColor*)&m_sTextColor.m_sColor);
    psUpdateInfo->psTexBlock = ms_pcTexture->Alloc(
        psUpdateInfo->m_sRect.GetWidth(), psUpdateInfo->m_sRect.GetHeight(), 0);
#line LINE_IN(639, 659, 697)
    AOA_ASSERT(psUpdateInfo->psTexBlock);
    rcTex.SetPosSize(psUpdateInfo->psTexBlock->rcArea.left,
                     psUpdateInfo->psTexBlock->rcArea.top,
                     psUpdateInfo->m_sRect.GetWidth(),
                     psUpdateInfo->m_sRect.GetHeight());
    m_cBlock.SetTex(psUpdateInfo->m_iBlock, &rcTex, TARGET_TEXTURE_SIZE,
                    TARGET_TEXTURE_SIZE);
    CStr cText("100");
    CDxSurface* pcSurface = ms_pcTexture->m_pcSurface;
    g_pcGfx->GetTextMgr()->ComposeTextTexture(&cText, pcSurface,
                                              &psUpdateInfo->psTexBlock->rcArea,
                                              psUpdateInfo->m_iFont, true);
  }
  m_cShapeList.SetRect(&m_rcIcon);
  SetSize(ms_psSkinTextureBlock->cPixelSize.cx,
          ms_psSkinTextureBlock->cPixelSize.cy);
}

// FUNCTION: AOA_2_8_0 0x55C350
// ?SetPosSize@SRect@@QAEXHHHH@Z

// Copies the background from a picture file into the texture.
// FUNCTION: AOA_2_8_0 0x55C380
// ?LoadSkin@CDxTgtWin@@QAEXPBD@Z
void CDxTgtWin::LoadSkin(const char* pcFile) {
  CDxSurface* pcTgtSurface = ms_pcTexture->m_pcSurface;
#line LINE_IN(654, 674, 712)
  AOA_ASSERT(pcTgtSurface);
  CDxImageMgr* pcImageMgr = g_pcGfx->m_pcImageMgr;
  IDirectDrawSurface7* piLike = pcTgtSurface->m_cSurfaceList[0u].piDxSurface;
  DWORD uSkinImageID = pcImageMgr->LoadPlainImage(pcFile, false, piLike);
  AOA_ASSERT(uSkinImageID);
  CDxSurface* pcSkinSurface = pcImageMgr->GetSurface(uSkinImageID, NULL);
#line LINE_IN(661, 681, 719)
  AOA_ASSERT(pcSkinSurface);
  int iWidth = pcSkinSurface->GetSurfWidth();
  int iHeight = pcSkinSurface->GetSurfHeight();
  if (!ms_psSkinTextureBlock) {
    ms_psSkinTextureBlock = ms_pcTexture->Alloc(iWidth, iHeight, 0);
#line LINE_IN(669, 689, 727)
    AOA_ASSERT(ms_psSkinTextureBlock);
  }
  SRect rcTex;
  rcTex.SetPosSize(ms_psSkinTextureBlock->rcArea.left,
                   ms_psSkinTextureBlock->rcArea.top, iWidth, iHeight);
  if (m_iSkinBlock)
    m_cBlock.SetTex(m_iSkinBlock, &rcTex, pcTgtSurface->GetSurfWidth(),
                    pcTgtSurface->GetSurfHeight());
  {
    POINT pt;
    SetPoint(pt, ms_psSkinTextureBlock->rcArea.left,
             ms_psSkinTextureBlock->rcArea.top);
    HRESULT hr = pcSkinSurface->Blit(pcTgtSurface, &pt, NULL);
    if (hr < 0)
      g_cLog.Printf("ERROR: Unable to load DxTgtWin skin image (%s)",
                    DxErrorString(hr));
  }
}

// a frame's axes, copied out
static inline void GetRightAxis(const CFrame* pcFrame, CVector& rvVec) {
  rvVec.Set(pcFrame->m_vRight.x, pcFrame->m_vRight.y, pcFrame->m_vRight.z);
}
// the way up of a frame
static inline void GetUpAxis(const CFrame* pcFrame, CVector& rvVec) {
  rvVec.Set(pcFrame->m_vUp.x, pcFrame->m_vUp.y, pcFrame->m_vUp.z);
}
// the way ahead of a frame
static inline void GetDirAxis(const CFrame* pcFrame, CVector& rvVec) {
  rvVec.Set(pcFrame->m_vDir.x, pcFrame->m_vDir.y, pcFrame->m_vDir.z);
}
// whether a number is 0
static inline bool IsZero(float f) { return f == 0; }

// Turns the picture of the target to the side that the player sees of it.
// FUNCTION: AOA_2_8_0 0x55C540
// ?UpdateView@CDxTgtWin@@QAEXXZ
// Looks along the way to the target, turned so that the own ship's up is up.
void CDxTgtWin::UpdateView() {
  m_dwViewCount++;
  if (!m_bView || !m_pcTarget) return;
  CGfxObj* pcGfxObj = m_pcTarget ? m_pcTarget->GetGfxObj() : NULL;
  if (!pcGfxObj) return;
  CGfxObj* pcSelf = g_pcWorld->m_acSelf[0].GetGfxObj();
  // it looks the way the player looks at the target, with up as in the own ship
  CVector vDir = pcGfxObj->m_vToItem;
  CVector vUp(0, 1.0f, 0);
  CVector vRight;
  if (ABS(vUp.Dot(vDir)) > STEEP_DOT) {
    CMatrix* pcFrame = pcSelf->m_cNode.GetMatrix();
    GetRightAxis(pcFrame, vRight);
    vUp = vDir;
    vUp.CrossWith(vRight);
    if (IsZero(vUp.x) && IsZero(vUp.y) && IsZero(vUp.z)) {
      CVector vAxis;
      GetDirAxis(pcSelf->m_cNode.GetMatrix(), vAxis);
      vUp = vDir;
      vUp.CrossWith(vAxis);
    }
    vUp.NormalizeLen();
    vRight = vUp;
    vRight.CrossWith(vDir);
    vRight.NormalizeLen();
  } else {
    CMatrix* pcFrame = pcSelf->m_cNode.GetMatrix();
    GetUpAxis(pcFrame, vUp);
    vRight = vUp;
    vRight.CrossWith(vDir);
    if (IsZero(vRight.x) && IsZero(vRight.y) && IsZero(vRight.z)) {
      CVector vAxis;
      GetDirAxis(pcSelf->m_cNode.GetMatrix(), vAxis);
      vRight = vDir;
      vRight.CrossWith(vAxis);
    }
    vRight.NormalizeLen();
    vUp = vDir;
    vUp.CrossWith(vRight);
    vUp.NormalizeLen();
  }
  // as far away as it takes to fill the picture
  float fTan = (float)tan(TGTVIEW_HALF_ANGLE);
  float fHalf = (float)(m_rcView.GetWidth() >> 1);
  float fDist = (m_rcView.GetWidth() >> 1) / fTan * pcGfxObj->m_fRadius *
                TGTVIEW_FILL / fHalf;
  CVector vPos = (CVector&)pcGfxObj->m_cNode.m_cFrame.m_vPos;
  vPos -= fDist * vDir;
  m_bViewDirty = true;
  m_cView.SetAxes(vDir, vRight, vUp, &vPos);
}

// Adds the present shields and damage to the two curves and draws them.
// FUNCTION: AOA_2_8_0 0x55CA70
// ?UpdateGraph@CDxTgtWin@@QAEXXZ
// Three times a second another point of the target's shields and damage.
void CDxTgtWin::UpdateGraph() {
  DWORD dwNow = g_pcTime->GetNow();
  if (dwNow < m_dwGraphTime) return;
  m_dwGraphTime = dwNow + TGTWIN_GRAPH_STEP;
  m_cGraph.FillArea(0);
  if (m_pcTarget && m_pcTarget->GetSceneObj()->FindByName("Shield")) {
    DWORD dwColor =
        m_cGraph.PackColor(g_cDispMgr.m_cInfos[m_pcTarget->m_iDisposition]
                               .m_asColors[DISPCOLOR_PLAIN]
                               .m_sColor.GetARGB());
    int iMax = (int)m_pcTarget->GetSceneObj()->FindByName("Shield")->GetMax();
    int iHeight = m_rcGraph.GetHeight() - 1;
    int iShields = m_pcTarget->GetShields();
    int iDamage = m_pcTarget->GetDamageLevel();
    if (iShields > iMax) iShields = iMax;
    if (iDamage > FULL_PERCENT) iDamage = FULL_PERCENT;
    m_aiShields[m_iGraphPos] =
        iHeight - (iShields * iHeight + (iMax >> 1)) / iMax;
    m_aiDamage[m_iGraphPos] =
        iHeight - (iDamage * iHeight + FULL_PERCENT / 2) / FULL_PERCENT;
    int iWidth = m_rcGraph.GetWidth();
    int iX = 0;
    for (int i = m_iGraphPos - iWidth + 1; i <= m_iGraphPos; iX++, i++) {
      m_cGraph.DrawPixel(iX, m_aiDamage[i], m_sDamageColor.m_dwPacked);
      m_cGraph.DrawVLine(iX, m_aiDamage[i - 1],
                         m_aiDamage[i] - m_aiDamage[i - 1],
                         m_sDamageColor.m_dwPacked);
      m_cGraph.DrawPixel(iX, m_aiShields[i], dwColor);
      m_cGraph.DrawVLine(iX, m_aiShields[i - 1],
                         m_aiShields[i] - m_aiShields[i - 1], dwColor);
    }
    m_iGraphPos++;
    if (m_iGraphPos >= (int)m_aiShields.GetCount()) {
      // go on with the second half as the first
      m_iGraphPos = iWidth;
      memcpy(&m_aiShields[0u], &m_aiShields[iWidth], iWidth * sizeof(int));
      memcpy(&m_aiDamage[0u], &m_aiDamage[iWidth], iWidth * sizeof(int));
    }
  }
  POINT pt;
  SetPoint(pt, m_pcGraphBlock->rcArea.left, m_pcGraphBlock->rcArea.top);
  CDxSurface* pcSurface = ms_pcTexture->m_pcSurface;
  HRESULT hr = m_cGraph.Blit(pcSurface, &pt, NULL);
  if (hr < 0)
    g_cLog.Printf(
        "ERROR: Unable to copy shield composition image to DxTgtWin (%s)",
        DxErrorString(hr));
}

// FUNCTION: AOA_2_8_0 0x55CDA0
// ?SetLockPercent@CDxTgtWin@@QAEXH@Z
void CDxTgtWin::SetLockPercent(int iPercent) {
  if (m_iLockPercent != iPercent) {
    CStr cText;
    cText.Format("%d", iPercent);
    m_cTexts[ceTextLock].SetText(cText);
  }
}

// FUNCTION: AOA_2_8_0 0x55CE90
// ?SetCurrent@CDxTgtWin@@QAEX_N@Z
void CDxTgtWin::SetCurrent(bool bCurrent) {
  if (m_bCurrent == bCurrent || m_cTexts.GetCount() == 0u) return;
  m_bCurrent = bCurrent;
  m_cTexts[ceTextName].m_bDirty = true;
  if (bCurrent) {
    SDispInfo* psInfo = &g_cDispMgr.m_cInfos[m_iDisposition];
    m_cBlock.SetTex(m_iTitleBlock, &m_rcSelected, TARGET_TEXTURE_SIZE,
                    TARGET_TEXTURE_SIZE);
    m_cBlock.SetColor(m_iTitleBlock, &SWinColor(SELECTED_COLOR));
    m_cBlock.SetColor(
        m_cTexts[ceTextName].m_iBlock,
        (SWinColor*)&psInfo->m_asColors[DISPCOLOR_PLAIN].m_sColor);
  } else {
    m_cBlock.SetTex(m_iTitleBlock, &m_rcBlank, TARGET_TEXTURE_SIZE,
                    TARGET_TEXTURE_SIZE);
    m_cBlock.SetColor(m_iTitleBlock, &SWinColor(TGTPANEL_TITLE_COLOR));
    m_cBlock.SetColor(m_cTexts[ceTextName].m_iBlock,
                      (SWinColor*)&m_sTextColor.m_sColor);
  }
}

// Shows a ship, or nothing with NULL. Called again and again for the same ship,
// too, to update the texts.
// FUNCTION: AOA_2_8_0 0x55CFB0
// ?SetTarget@CDxTgtWin@@QAEXPAVCGameShip@@_N@Z
void CDxTgtWin::SetTarget(CGameShip* pcTarget, bool bCurrent) {
  m_bViewDirty = false;
  // no target any more: empty
  if (m_pcTarget && !pcTarget) {
    m_cTexts[ceTextSystem].m_cText.Empty();
    for (unsigned int i = 0u; i < m_cTexts.GetCount(); i++) m_cTexts[i].Empty();
    m_bShapeDirty = true;
    m_iShape = 0;
    m_bDirty = true;
  }
  if (!m_pcTarget && pcTarget) m_bDirty = true;
  // another one: its curves start anew
  if (m_pcTarget != pcTarget) {
    m_pcTarget = pcTarget;
    int i;
    int iHeight = m_rcGraph.GetHeight() - 1;
    int iCount = m_aiShields.GetCount();
    for (i = 0; i < iCount; i++) m_aiShields[i] = iHeight;
    iCount = m_aiDamage.GetCount();
    for (i = 0; i < iCount; i++) m_aiDamage[i] = iHeight;
    m_iGraphPos = m_rcGraph.GetWidth();
    m_cTexts[ceTextName].m_bDirty = true;
  }
  if (m_pcTarget == NULL) return;

  int iDisposition = m_pcTarget->m_iDisposition;
  int iColor = 0;  // the full color, not the darker one
  UpdateView();
  // the system aimed at, or the type of the ship
  CShipSystem* pcSystem =
      g_pcWorld->GetTargets()->GetWindow(m_iWindow)->GetSystem();
  if (pcSystem) {
    if (!(m_cTexts[ceTextSystem].m_cText == pcSystem->m_cName)) {
      m_cTexts[ceTextSystem].m_cText = pcSystem->m_cName;
      m_cTexts[ceTextSystem].m_bDirty = true;
    }
  } else {
    if (!(m_cTexts[ceTextSystem].m_cText ==
          m_pcTarget->GetSceneObj()->m_cTypeName)) {
      m_cTexts[ceTextSystem].m_cText = m_pcTarget->GetSceneObj()->m_cTypeName;
      m_cTexts[ceTextSystem].m_bDirty = true;
    }
  }
  // the sign of its kind, in the color of friend or foe
  int iShape = m_pcTarget->m_iBlipType;
  if (m_iShape != iShape) {
    m_iShape = iShape;
    m_bShapeDirty = true;
  }
  if (iDisposition != m_iDisposition) {
    m_iDisposition = iDisposition;
    m_cTexts[ceTextName].m_bDirty = true;
    m_bShapeDirty = true;
    m_cTexts[ceTextKey].m_bDirty = true;
    SDispInfo* psNew = &g_cDispMgr.m_cInfos[iDisposition];
    SWinColor* psColor = (SWinColor*)&psNew->m_asColors[iColor].m_sColor;
    m_cShapeList.SetColor(psColor);
    m_cBlock.SetColor(m_cTexts[ceTextKey].m_iBlock, psColor);
    if (bCurrent) {
      m_cBlock.SetColor(m_iTitleBlock, &SWinColor(SELECTED_COLOR));
      m_cBlock.SetColor(m_cTexts[ceTextName].m_iBlock, psColor);
    }
  }
  if (m_bCurrent != bCurrent) SetCurrent(bCurrent);
  CGfxObj* pcGfxObj = m_pcTarget->GetGfxObj();
  if (!pcGfxObj) return;

  CStr cText((unsigned int)TGTPANEL_VALUE_TEXT_LEN);
  // the texts
  m_cTexts[ceTextName].SetText(CStr(m_pcTarget->GetName()));
  m_cTexts[ceTextKey].SetText(CStr(g_cDispMgr.m_cInfos[iDisposition].m_acKey));
  if (m_cTexts[ceTextKey].m_bDirty)
    m_cBlock.SetColor(m_cTexts[ceTextKey].m_iBlock,
                      (SWinColor*)&g_cDispMgr.m_cInfos[iDisposition]
                          .m_asColors[iColor]
                          .m_sColor);
  // the seconds until they meet
  STgtText* psText = &m_cTexts[ceTextTime];
  float f = pcGfxObj->m_fTimeToMeet;
  psText->m_dwInset = TIME_INSET;
  if (f < TGTWIN_MAX_SHOWN && f >= 0) {
    if (pcGfxObj->GetDist() < pcGfxObj->GetRadius()) {
      cText = "ins";
      psText->m_dwInset -= TIME_INSIDE_INSET;
    } else {
      if (f <= TGTWIN_EXACT_TIME)
        cText.Format("%.1f", f);
      else
        cText.Format("%d", (int)f);
      if (cText.m_uLength > SHORT_TIME_LEN && f > TGTWIN_EXACT_TIME)
        psText->m_dwInset -= TIME_INSET;
    }
  } else
    cText = "---";
  psText->SetText(cText);

  // how fast it comes nearer
  psText = &m_cTexts[ceTextClosing];
  f = pcGfxObj->m_fClosing / UNITS_PER_METER_F;
  psText->m_dwInset = CLOSING_INSET;
  if (f < TGTWIN_MAX_SHOWN && f > -TGTWIN_MAX_SHOWN) {
    cText.Format("%d", (int)f);
    if (cText.m_uLength > SHORT_CLOSING_LEN) psText->m_dwInset -= CLOSING_INSET;
  } else {
    if (f > 0)
      cText = ">";
    else
      cText = "<";
  }
  psText->SetText(cText);

  psText = &m_cTexts[ceTextSpeed];
  f = pcGfxObj->m_fSpeed / UNITS_PER_METER_F;
  if (f < TGTWIN_MAX_SHOWN)
    cText.Format("%d", (int)f);
  else
    cText = "na";
  psText->SetText(cText);

  psText = &m_cTexts[ceTextDistance];
  f = pcGfxObj->m_fEdgeDist / UNITS_PER_METER_F;
  if (f <= KM_DIST)
    cText.Format("%d", (int)f);
  else if (f <= LONGEST_SHOWN_DIST)
    cText.Format("%.1fk", f / UNITS_PER_KILO);
  else
    cText = ">10000k";
  psText->SetText(cText);

  psText = &m_cTexts[ceTextDamage];
  cText.Format("%d", (signed char)m_pcTarget->m_fECMShift);
  psText->SetText(cText);

  psText = &m_cTexts[ceTextBounty];
  int iBounty = (int)m_pcTarget->m_fBounty;
  if (iBounty <= MAX_SHOWN_BOUNTY)
    cText.Format("%d", iBounty);
  else
    cText = ">";
  psText->SetText(cText);
}

// FUNCTION: AOA_2_8_0 0x55D980
// ?GetViewRect@CDxTgtWin@@QAEPAUSRect@@XZ
SRect* CDxTgtWin::GetViewRect() { return &m_rcView; }

// TEMPLATE: AOA_2_8_0 0x55D990
// ??1?$CVarArray@USTgtText@@@@QAE@XZ
// TEMPLATE: AOA_2_8_2 0x55F0C0
// ??1?$auto_ptr@D@std@@QAE@XZ
// TEMPLATE: AOA_2_8_0 0x55D9D0
// ?Remove@?$CVarArray@USTgtText@@@@QAEXJJ@Z
// TEMPLATE: AOA_2_8_0 0x55DB60
// ?Add@?$CVarArray@USTgtText@@@@QAEIIPBUSTgtText@@@Z
// FUNCTION: AOA_2_8_0 0x55DDF0
// ??0STgtText@@QAE@XZ

// only in 2.9.2 at a place of their own
// TEMPLATE: AOA_2_9_2 0x505F70
// ??1?$auto_ptr@D@std@@QAE@XZ
// SYNTHETIC: AOA_2_9_2 0x506110
// ??_ESTgtText@@QAEPAXI@Z

#if AOA_VERSION >= AOA_2_9_2
// here and not in the header, where one more name turns functions of other
// files
typedef char CDxTgtWinSizeCheck[sizeof(CDxTgtWin) == 0xBE8u ? 1 : -1];
#endif
