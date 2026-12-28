// The range display beside the radar (a file of its own in the original, whose
// name is a guess: in 2.9.2 it has its own copy of g_apcTerrainNames).
#include "AoAScene.h"
#include "AoA_DispMgr.hpp"
#include "AoA_Notify.hpp"
#include "AoA_RadarDisp.hpp"
#include "Dx7Api.hpp"
#include "GameWndMgr.hpp"
#include "GfxObj.hpp"
#include "PlayerLoginInfo.hpp"
#include "Point.hpp"
#include "Str.hpp"
#include "TerrainNames.hpp"
#include "WinTypes.hpp"

#define BTN_NAME_LEN 32u

// The places in its picture.
#define RANGE_BAR_POS 3, 5
#define RANGE_BAR_SIZE 14, 68
#define RANGE_BTNS_POS 4, 5
#define RANGE_BTNS_SIZE 28, 68
#define RANGE_OVERLAP 13
#define RANGE_BTN_HEIGHT 7
#define RANGE_FAR_BTN_TIP 4   // the mark, from the button's bottom
#define RANGE_NEAR_BTN_TIP 3  // from its top
#define RANGE_BTNS_GAP 3      // between the two marks
#define RANGE_GROUND_POINT 2  // where the picture gives the bar's color
#define RANGE_TEXT_GAP 2      // left of the window
#define RANGE_FAR_TEXT_UP 2
#define RANGE_NEAR_TEXT_UP 6
#define RANGE_START_FAR 60000
#define RANGE_MAX 200000
#define RANGE_WIDEST_TEXT "200000"

#define RANGE_FAR_FILL_COLOR 0xA0, 0xFF, 0xBF, 0xFF
#define RANGE_FAR_EDGE_COLOR 0x69, 0xA7, 0x7D
#define RANGE_FAR_LINE_COLOR 0x25, 0x3C, 0x2C
#define RANGE_NEAR_FILL_COLOR 0xA0, 0xAB, 0xFF, 0xFF
#define RANGE_NEAR_EDGE_COLOR 0x74, 0x7C, 0xB9
#define RANGE_NEAR_LINE_COLOR 0x29, 0x2C, 0x42
#define RANGE_UNUSED_GREEN_COLOR 0xA2, 0xFA, 0xBB
#define RESERVED_CHARS 11u
#define RANGE_FAR_SIGN_UP 5  // the sign in the button, likewise

bool CRangeDisplay::SetSize(int iWidth, int iHeight, bool bForce) {
  if (m_pcImgFrame && m_pcImgFrame->m_bAllocated) {
    iWidth = m_pcImgFrame->m_dwSurfWidth;
    iHeight = m_pcImgFrame->m_dwSurfHeight;
  }
  return CGfxWinBase::SetSize(iWidth, iHeight, bForce);
}

// FUNCTION: AOA_2_8_0 0x415830
// ??0CRangeDisplay@@QAE@XZ
// SYNTHETIC: AOA_2_8_0 0x415AE0
// ??_GCRangeDisplay@@UAEPAXI@Z
CRangeDisplay::CRangeDisplay() {
  m_pcImgFrame = NULL;
  m_dwText = 0u;
  m_bHeld = false;
  m_iNear = 0;
  m_iFar = RANGE_START_FAR;
  SetSizable(false, false);
  m_adwCounts.SetGrowBy(1u);
  m_pcImgFrame = new CDxSurface;
  m_apcBtns.SetGrowBy(1u);
  m_apcBtns.SetSize(ceNumBtns);
  CStr cName(BTN_NAME_LEN);
  for (int i = 0; i < ceNumBtns; i++) {
    cName.Format("RangeDispBtn%d", i);
    m_apcBtns[i] = new CGfxWinBtn(cName);
    AddChild(m_apcBtns[i], true);
  }
  m_cColors.SetGrowBy(1u);
  m_cColors.SetSize(ceNumColors);
  m_cColors[ceFarFill].m_sColor.Set(RANGE_FAR_FILL_COLOR);
  m_cColors[ceFarEdge].m_sColor.SetRGB(RANGE_FAR_EDGE_COLOR);
  m_cColors[ceFarLine].m_sColor.SetRGB(RANGE_FAR_LINE_COLOR);
  m_cColors[ceNearFill].m_sColor.Set(RANGE_NEAR_FILL_COLOR);
  m_cColors[ceNearEdge].m_sColor.SetRGB(RANGE_NEAR_EDGE_COLOR);
  m_cColors[ceNearLine].m_sColor.SetRGB(RANGE_NEAR_LINE_COLOR);
  m_sUnusedGreen.m_sColor.SetRGB(RANGE_UNUSED_GREEN_COLOR);
  m_iFarPos = 0;
  m_iNearPos = 0;
  m_iMaxRange = RANGE_MAX;
}

// FUNCTION: AOA_2_8_0 0x415B00
// ??1CRangeDisplay@@UAE@XZ
CRangeDisplay::~CRangeDisplay() { SAFE_DELETE(m_pcImgFrame); }

// FUNCTION: AOA_2_8_0 0x415C00
// ?DrawBackground@CRangeDisplay@@UAE_NXZ
bool CRangeDisplay::DrawBackground() {
  CDxSurface* pcImage = m_pcImgFrame;
  if (pcImage) {
    pcImage->m_bTransparent = false;
    POINT pt = {0, 0};
    pcImage->Blit(m_pcSurface, &pt, NULL);
    pcImage->m_bTransparent = true;
  } else
    m_pcSurface->FillArea(0);
  m_dwGround = m_pcImgFrame->GetPixel(m_rcBar.left + RANGE_GROUND_POINT,
                                      m_rcBar.top + RANGE_GROUND_POINT);
  return true;
}

// Draws the two limits of the range, the ships in between, and beside a limit
// that is being dragged its number.
// FUNCTION: AOA_2_8_0 0x415C80
// ?DrawContent@CRangeDisplay@@UAE_NXZ
bool CRangeDisplay::DrawContent() {
  if (!m_bDirty) return true;
  m_pcSurface->Fill(&m_rcBar, m_dwGround);
  m_pcSurface->DrawHLine(m_rcBar.left, m_iFarPos, m_rcBar.GetWidth(),
                         m_apcBtns[ceFar]->m_bHover
                             ? m_cColors[ceFarFill].m_dwPacked
                             : m_cColors[ceFarLine].m_dwPacked);
  m_pcSurface->DrawHLine(m_rcBar.left, m_iNearPos, m_rcBar.GetWidth(),
                         m_apcBtns[ceNear]->m_bHover
                             ? m_cColors[ceNearFill].m_dwPacked
                             : m_cColors[ceNearLine].m_dwPacked);
  DrawShips();
  if (m_bHeld && m_dwText) {
    if (m_apcBtns[ceFar]->m_bDown) {
      POINT pt;
      pt.x = m_rcWin.left - RANGE_TEXT_GAP;
      pt.y = m_rcWin.top + m_iFarPos - RANGE_FAR_TEXT_UP;
      g_pcGfx->m_pcTextMgr->PlaceNumber(
          0, m_dwText, m_iFar, m_cColors[ceFarFill].m_sColor.GetARGB(),
          TEXT_SIZE_UNUSED, &pt, false, DXTEXT_RIGHT);
    } else if (m_apcBtns[ceNear]->m_bDown) {
      POINT pt;
      pt.x = m_rcWin.left - RANGE_TEXT_GAP;
      pt.y = m_rcWin.top + m_iNearPos - RANGE_NEAR_TEXT_UP;
      g_pcGfx->m_pcTextMgr->PlaceNumber(
          0, m_dwText, m_iNear, m_cColors[ceNearFill].m_sColor.GetARGB(),
          TEXT_SIZE_UNUSED, &pt, false, DXTEXT_RIGHT);
    }
  }
  m_bDirty = true;  // the ships move, so it is drawn anew each time
  return true;
}

// FUNCTION: AOA_2_8_0 0x415E50
// ?MouseHit@CRangeDisplay@@UAEPAVCGfxWinBase@@PAVCGameWndMgr@@@Z
CGfxWinBase* CRangeDisplay::MouseHit(CGameWndMgr* pcMouse) {
  m_bHeld = pcMouse->m_sButtons.m_bLeft == 1u;
  return CGfxWinBase::MouseHit(pcMouse);
}

// Loads the picture of the frame and sets up the two buttons that are dragged
// up and down for the far and the near limit.
// FUNCTION: AOA_2_8_0 0x415E70
// ?SetGfxEngine@CRangeDisplay@@UAEXPAX@Z
void CRangeDisplay::SetGfxEngine(void* pcGfxEngine) {
  if (m_pcGfxEngine) return;
  CGfxWinBase::SetGfxEngine(pcGfxEngine);
  CStr cFile("hud.aoa");
  CDataHandler cData(cFile.m_pcStr, 0);
  if (!cData.IsValid()) {
    g_cLog.Printf("ERROR[CRangeDisplay]: unable to locate <%s>", cFile.Str());
    return;
  }
  CStr cName("dist2_24.tga");
  char* pcData = cData.GetEntry(cName.Str(), NULL);
  if (!pcData) {
    g_cLog.Printf("ERROR[CRangeDisplay]: unable to locate [%s] from [%s]",
                  cName.Str(), cFile.Str());
    return;
  }
  CDxSurface* pcImage = m_pcImgFrame;
  pcImage->SetName(cName.m_pcStr);
  bool bLoaded = pcImage->LoadFile(pcData, true, false);
  delete pcData;
  if (!bLoaded) {
    g_cLog.Printf("ERROR[CRangeDisplay]: unable to create Range win frame");
    pcImage->Free();
    return;
  }
  SetSize(pcImage->GetSurfWidth(), pcImage->GetSurfHeight(), true);
  pcImage->SetTransparencyColor(0u, 0u, 0);
  m_rcBar.SetPos(RANGE_BAR_POS);
  m_rcBar.SetSize(RANGE_BAR_SIZE);
  m_rcBtns.SetPos(RANGE_BTNS_POS);
  m_rcBtns.SetSize(RANGE_BTNS_SIZE);
  m_iOverlap = RANGE_OVERLAP;
  m_adwCounts.SetSize(m_rcBar.GetHeight());

  CGfxWinBtn* pcBtn = m_apcBtns[ceFar];
  pcBtn->SetSize(m_rcBtns.GetWidth(), RANGE_BTN_HEIGHT, true);
  pcBtn->SetLimitsY(m_rcBtns.top, m_rcBtns.bottom - RANGE_BTN_HEIGHT);
  pcBtn->SetOffset(0,
                   m_apcBtns[ceFar]->m_rcWin.GetHeight() - RANGE_FAR_BTN_TIP);
  pcBtn->SetWinPos(m_rcBtns.left,
                   m_rcBtns.top + GetRangePos(m_iFar, m_rcBtns.GetHeight()),
                   true);
  pcBtn->AddListener(this, this);
  pcBtn->SetListener(this);
  pcBtn->SetTakesMouse(true);
  pcBtn->SetDrag(false, true);
  pcBtn->SetHasHover(true);
  pcBtn->Show();
  m_iFarPos = pcBtn->m_rcWin.GetTop() + pcBtn->m_iOffY;

  pcBtn = m_apcBtns[ceNear];
  pcBtn->SetLimitsY(m_rcBtns.top + RANGE_BTN_HEIGHT, m_rcBtns.bottom);
  pcBtn->SetOffset(0, RANGE_NEAR_BTN_TIP);
  pcBtn->SetWinPos(m_rcBtns.left,
                   m_rcBtns.top + GetRangePos(m_iNear, m_rcBtns.GetHeight()),
                   true);
  pcBtn->AddListener(this, this);
  pcBtn->SetListener(this);
  pcBtn->SetDrag(false, true);
  pcBtn->SetTakesMouse(true);
  pcBtn->SetHasHover(true);
  pcBtn->SetSize(m_rcBtns.GetWidth(), RANGE_BTN_HEIGHT, true);
  pcBtn->Show();
  m_iNearPos = pcBtn->m_rcWin.GetTop() + pcBtn->m_iOffY;

  CDxTextMgr* pcTextMgr = ((CDx7Api*)pcGfxEngine)->m_pcTextMgr;
  m_dwText =
      pcTextMgr->CreateText(RANGE_WIDEST_TEXT, DXFONT_SMALLEST, false, 0);
  OnChildMoved(NULL, 0, 0);
}

// FUNCTION: AOA_2_8_0 0x416450
// ?SetRange@CRangeDisplay@@QAEXHH@Z
void CRangeDisplay::SetRange(int iNear, int iFar) {
  m_iNear = iNear;
  m_iFar = iFar;
  CGfxWinBtn* pcBtn = m_apcBtns[ceFar];
  pcBtn->SetWinPos(m_rcBtns.left,
                   m_rcBtns.top + GetRangePos(iFar, m_rcBtns.GetHeight()),
                   false);
  pcBtn = m_apcBtns[ceNear];
  pcBtn->SetWinPos(m_rcBtns.left,
                   m_rcBtns.top + GetRangePos(iNear, m_rcBtns.GetHeight()),
                   false);
}

// FUNCTION: AOA_2_8_0 0x416550
// ?SetSurface@CRangeDisplay@@UAEXK@Z
void CRangeDisplay::SetSurface(unsigned long dwSurface) {
  CDxSurface* pcSurface = (CDxSurface*)dwSurface;
  CGfxWinBase::SetSurface(dwSurface);
  pcSurface->PackColor(&m_sUnusedGreen);
  for (int i = 0; i < ceNumColors; i++) pcSurface->PackColor(&m_cColors[i]);
}

// Draws a dot for each ship at the height of its distance; dots at the same
// height spread left and right of the middle.
// FUNCTION: AOA_2_8_0 0x4166C0
// ?DrawShips@CRangeDisplay@@QAEXXZ
void CRangeDisplay::DrawShips() {
  m_adwCounts.Fill(0u);
  int iHalf = (m_rcBar.GetWidth() | 2) >> 1;
  int iHeight = m_rcBar.bottom - m_rcBar.top;
  int iPlayers = g_pcWorld->m_ucMaxPlayers;
  int iMid = (m_rcBar.GetWidth() >> 1) + m_rcBar.left;
  int i;
  int iRange;
  for (i = 1; i < iPlayers; i++) {
    CGameShip* pcShip = &g_pcWorld->m_acSelf[i];
    if (!pcShip->m_bActive) continue;
    int iDisposition = pcShip->m_iDisposition;
    if (!iDisposition) continue;
    CGfxObj* pcGfxObj = pcShip->m_pcGfxObj;
    if (!pcGfxObj || !g_cDispMgr.m_cInfos.m_pacList[iDisposition].m_bShown)
      continue;
    iRange = (int)pcGfxObj->m_fDist / UNITS_PER_METER;
    if (iRange > m_iMaxRange) iRange = m_iMaxRange;
    double dDiff = sqrt((double)iRange) - sqrt((double)m_iMaxRange);
    int iPos = (int)((dDiff * dDiff) * iHeight / m_iMaxRange);
    m_adwCounts[iPos]++;
    int iCount = m_adwCounts[iPos];
    int iX = iCount & ~1;
    if (iCount & 1) iX = -iX;
    if (iCount < iHalf)
      m_pcSurface->DrawPixel(iMid + iX, m_rcBar.top + iPos,
                             g_cDispMgr.m_cInfos.m_pacList[iDisposition]
                                 .m_asColors[DISPCOLOR_PLAIN]
                                 .m_dwPacked);
  }
  int iShips = g_pcWorld->m_usMaxObjects;
  for (i = 0; i < iShips; i++) {
    CGameShip* pcShip = g_pcWorld->GetShip(i);
    if (!pcShip->m_bActive) continue;
    int iDisposition = pcShip->m_iDisposition;
    CGfxObj* pcGfxObj = pcShip->m_pcGfxObj;
    if (!pcGfxObj || !g_cDispMgr.m_cInfos.m_pacList[iDisposition].m_bShown)
      continue;
    iRange = (int)pcGfxObj->m_fDist / UNITS_PER_METER;
    if (iRange > m_iMaxRange) iRange = m_iMaxRange;
    double dDiff = sqrt((double)iRange) - sqrt((double)m_iMaxRange);
    int iPos = (int)((dDiff * dDiff) * iHeight / m_iMaxRange);
    m_adwCounts[iPos]++;
    int iCount = m_adwCounts[iPos];
    int iX = iCount & ~1;
    if (iCount & 1) iX = -iX;
    if (iCount < iHalf)
      m_pcSurface->DrawPixel(iMid + iX, m_rcBar.top + iPos,
                             g_cDispMgr.m_cInfos.m_pacList[iDisposition]
                                 .m_asColors[DISPCOLOR_PLAIN]
                                 .m_dwPacked);
  }
}

// Draws a limit's button while it is held.
// FUNCTION: AOA_2_8_0 0x4169A0
// ?OnDrawBtnDown@CRangeDisplay@@UAEXKPAVCGfxWinSurface@@PAUSRect@@@Z
void CRangeDisplay::OnDrawBtnDown(unsigned long dwTag,
                                  CGfxWinSurface* pcSurface, SRect* prcClient) {
  if (dwTag == m_apcBtns[ceFar]->GetTag()) {
    int iX = prcClient->left + m_rcBar.GetWidth();
    int iY = prcClient->bottom - RANGE_FAR_SIGN_UP;
    if (m_iFarPos < (m_rcBtns.GetHeight() >> 2) + m_rcBtns.top) iX++;
    pcSurface->DrawPixel(iX + 2, iY, m_cColors[ceFarEdge].m_dwPacked);
    pcSurface->DrawPixel(iX + 1, iY + 1, m_cColors[ceFarEdge].m_dwPacked);
    pcSurface->DrawPixel(iX, iY + 2, m_cColors[ceFarEdge].m_dwPacked);
    pcSurface->DrawPixel(iX + 1, iY + 3, m_cColors[ceFarEdge].m_dwPacked);
    pcSurface->DrawPixel(iX + 2, iY + 3, m_cColors[ceFarEdge].m_dwPacked);
    pcSurface->DrawPixel(iX + 3, iY + 2, m_cColors[ceFarEdge].m_dwPacked);
    pcSurface->DrawPixel(iX + 3, iY + 1, m_cColors[ceFarEdge].m_dwPacked);
    pcSurface->DrawPixel(iX + 2, iY + 1, m_cColors[ceFarFill].m_dwPacked);
    pcSurface->DrawPixel(iX + 2, iY + 2, m_cColors[ceFarFill].m_dwPacked);
    pcSurface->DrawPixel(iX + 1, iY + 2, m_cColors[ceFarFill].m_dwPacked);
  } else if (dwTag == m_apcBtns[ceNear]->GetTag()) {
    int iX = prcClient->left + m_rcBar.GetWidth();
    int iY = prcClient->top + 2;
    if (m_iNearPos > m_rcBtns.bottom - (m_rcBtns.GetHeight() >> 2)) iX++;
    pcSurface->DrawPixel(iX + 1, iY, m_cColors[ceNearEdge].m_dwPacked);
    pcSurface->DrawPixel(iX + 2, iY, m_cColors[ceNearEdge].m_dwPacked);
    pcSurface->DrawPixel(iX, iY + 1, m_cColors[ceNearEdge].m_dwPacked);
    pcSurface->DrawPixel(iX + 1, iY + 2, m_cColors[ceNearEdge].m_dwPacked);
    pcSurface->DrawPixel(iX + 2, iY + 3, m_cColors[ceNearEdge].m_dwPacked);
    pcSurface->DrawPixel(iX + 3, iY + 1, m_cColors[ceNearEdge].m_dwPacked);
    pcSurface->DrawPixel(iX + 3, iY + 2, m_cColors[ceNearEdge].m_dwPacked);
    pcSurface->DrawPixel(iX + 2, iY + 1, m_cColors[ceNearFill].m_dwPacked);
    pcSurface->DrawPixel(iX + 2, iY + 2, m_cColors[ceNearFill].m_dwPacked);
    pcSurface->DrawPixel(iX + 1, iY + 1, m_cColors[ceNearFill].m_dwPacked);
  }
}

// FUNCTION: AOA_2_8_0 0x416C40
// ?OnDrawBtnHover@CRangeDisplay@@UAEXKPAVCGfxWinSurface@@PAUSRect@@@Z
void CRangeDisplay::OnDrawBtnHover(unsigned long dwTag,
                                   CGfxWinSurface* pcSurface,
                                   SRect* prcClient) {
  OnDrawBtnDown(dwTag, pcSurface, prcClient);
}

// FUNCTION: AOA_2_8_0 0x416C60
// ?OnDrawBtnUp@CRangeDisplay@@UAEXKPAVCGfxWinSurface@@PAUSRect@@@Z
void CRangeDisplay::OnDrawBtnUp(unsigned long dwTag, CGfxWinSurface* pcSurface,
                                SRect* prcClient) {
  if (dwTag == m_apcBtns[ceFar]->GetTag()) {
    int iX = prcClient->left + m_rcBar.GetWidth();
    int iY = prcClient->bottom - RANGE_FAR_SIGN_UP;
    if (m_iFarPos < (m_rcBtns.GetHeight() >> 2) + m_rcBtns.top) iX++;
    pcSurface->DrawPixel(iX + 2, iY, m_cColors[ceFarLine].m_dwPacked);
    pcSurface->DrawPixel(iX + 1, iY + 1, m_cColors[ceFarLine].m_dwPacked);
    pcSurface->DrawPixel(iX, iY + 2, m_cColors[ceFarLine].m_dwPacked);
    pcSurface->DrawPixel(iX + 1, iY + 3, m_cColors[ceFarLine].m_dwPacked);
    pcSurface->DrawPixel(iX + 2, iY + 3, m_cColors[ceFarLine].m_dwPacked);
    pcSurface->DrawPixel(iX + 3, iY + 2, m_cColors[ceFarLine].m_dwPacked);
    pcSurface->DrawPixel(iX + 3, iY + 1, m_cColors[ceFarLine].m_dwPacked);
    pcSurface->DrawPixel(iX + 2, iY + 1, m_cColors[ceFarEdge].m_dwPacked);
    pcSurface->DrawPixel(iX + 2, iY + 2, m_cColors[ceFarEdge].m_dwPacked);
    pcSurface->DrawPixel(iX + 1, iY + 2, m_cColors[ceFarEdge].m_dwPacked);
  } else if (dwTag == m_apcBtns[ceNear]->GetTag()) {
    int iX = prcClient->left + m_rcBar.GetWidth();
    int iY = prcClient->top + 2;
    if (m_iNearPos > m_rcBtns.bottom - (m_rcBtns.GetHeight() >> 2)) iX++;
    pcSurface->DrawPixel(iX + 1, iY, m_cColors[ceNearLine].m_dwPacked);
    pcSurface->DrawPixel(iX + 2, iY, m_cColors[ceNearLine].m_dwPacked);
    pcSurface->DrawPixel(iX, iY + 1, m_cColors[ceNearLine].m_dwPacked);
    pcSurface->DrawPixel(iX + 1, iY + 2, m_cColors[ceNearLine].m_dwPacked);
    pcSurface->DrawPixel(iX + 2, iY + 3, m_cColors[ceNearLine].m_dwPacked);
    pcSurface->DrawPixel(iX + 3, iY + 1, m_cColors[ceNearLine].m_dwPacked);
    pcSurface->DrawPixel(iX + 3, iY + 2, m_cColors[ceNearLine].m_dwPacked);
    pcSurface->DrawPixel(iX + 2, iY + 1, m_cColors[ceNearEdge].m_dwPacked);
    pcSurface->DrawPixel(iX + 2, iY + 2, m_cColors[ceNearEdge].m_dwPacked);
    pcSurface->DrawPixel(iX + 1, iY + 1, m_cColors[ceNearEdge].m_dwPacked);
  }
}

// FUNCTION: AOA_2_8_0 0x416F00
// ?OnChildMoved@CRangeDisplay@@UAEXPAVCGfxWinBase@@HH@Z
void CRangeDisplay::OnChildMoved(CGfxWinBase* pcChild, int, int) {
  DWORD dwTag = pcChild ? pcChild->GetTag() : 0u;
  // the thumbs push each other along
  if (dwTag == m_apcBtns[ceFar]->GetTag()) {
    m_iFarPos = m_apcBtns[ceFar]->m_rcWin.top + m_apcBtns[ceFar]->m_iOffY;
    if (m_iFarPos + RANGE_BTNS_GAP > m_iNearPos) {
      m_apcBtns[ceNear]->MoveBy(0, m_iFarPos - m_iNearPos + RANGE_BTNS_GAP,
                                true);
      m_iNearPos = m_apcBtns[ceNear]->m_rcWin.top + m_apcBtns[ceNear]->m_iOffY;
    }
  } else if (dwTag == m_apcBtns[ceNear]->GetTag()) {
    m_iNearPos = m_apcBtns[ceNear]->m_rcWin.top + m_apcBtns[ceNear]->m_iOffY;
    if (m_iNearPos - RANGE_BTNS_GAP < m_iFarPos) {
      m_apcBtns[ceFar]->MoveBy(0, m_iNearPos - m_iFarPos - RANGE_BTNS_GAP,
                               true);
      m_iFarPos = m_apcBtns[ceFar]->m_rcWin.top + m_apcBtns[ceFar]->m_iOffY;
    }
  }
  int iHeight = m_rcBtns.GetHeight();
  m_iNear = m_apcBtns[ceNear]->m_rcLimits.bottom - m_iNearPos;
  m_iFar = m_apcBtns[ceFar]->m_rcLimits.top - m_iFarPos + iHeight;
  m_iNear = GetPosRange(m_iNear, m_rcBtns.GetHeight());
  m_iFar = GetPosRange(m_iFar, m_rcBtns.GetHeight());
}
