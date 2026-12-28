#line 2 "D:\\dv\\aoa\\src\\AoAClientCode\\AoA_RadarDisp.cpp"
// AoAClientCode\AoA_RadarDisp.cpp: the radar and the range bar beside it.
#if AOA_VERSION >= AOA_2_8_2
#include <new>  // 2.8.2 has a header of the C++ library here
#endif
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
#include "WinTypes.hpp"

#define BTN_NAME_LEN 32u

// The radar: the places in rdr1_24.tga.
#define RADAR_FONT CStr("Tahoma"), 9, 5
#define RADAR_UNUSED_POS 78, 82
#define RADAR_UNUSED_SIZE 11, 7
#define RADAR_BTNS_POS 94, 80
#define RADAR_BTNS_SIZE 45, 10
#define RADAR_FRONT_POS 3, 3
#define RADAR_FRONT_SIZE 87, 86
#define RADAR_SIDE_POS 96, 18
#define RADAR_SIDE_SIZE 57, 56
#define RADAR_BTN_SIZE 7, 10
#define RADAR_BTN_STEP 9
#define RADAR_FRONT_RADIUS 32
#define RADAR_FRONT_RING_START 34
#define RADAR_SIDE_MARGIN 2  // around the circle

#define RADAR_BTN_EDGE_COLOR 0x65, 0x62, 0x5D
#define RADAR_BTN_CORNER_COLOR 0x56, 0x53, 0x4F
#define RADAR_BTN_LIGHT_COLOR 0x65, 0x62, 0x5D
#define RADAR_UNUSED_DARK_COLOR 0x53, 0x50, 0x4C
#define RADAR_UNUSED_GRAY_COLOR 0x96, 0x96, 0x96
#define RADAR_FRAME_SHADOW 1u  // the darkest color, around the target's frame

// The range display beside it: the places in its picture.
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
#define BTN_LAMP_UP 6        // the lamp in a button, from its bottom
#define RANGE_FAR_SIGN_UP 5  // the sign in the button, likewise

bool CRangeDisplay::SetSize(int iWidth, int iHeight, bool bForce) {
  if (m_pcImgFrame && m_pcImgFrame->m_bAllocated) {
    iWidth = m_pcImgFrame->m_dwSurfWidth;
    iHeight = m_pcImgFrame->m_dwSurfHeight;
  }
  return CGfxWinBase::SetSize(iWidth, iHeight, bForce);
}

// FUNCTION: AOA_2_8_0 0x4145C0
// ??0CRadarDisplay@@QAE@XZ
CRadarDisplay::CRadarDisplay() {
  m_pcImgFrame = NULL;
  m_pcTargets = NULL;
  SetFont(RADAR_FONT);
  GetFont()->SetBold(true);
  SetSizable(false, false);
  m_acReserved.SetGrowBy(1u);
  m_acReserved.SetSize(RESERVED_CHARS);
  m_acReserved.Fill(1u);
  m_apcBtns.SetGrowBy(1u);
  m_apcBtns.SetSize(ceNumBtns);
  CStr cName(BTN_NAME_LEN);
  for (unsigned int i = 0u; i < m_apcBtns.GetCount(); i++) {
    cName.Format("RdrDispBtn%d", i);
    m_apcBtns[i] = new CGfxWinBtn(cName);
    AddChild(m_apcBtns[i], true);
    m_apcBtns[i]->SetMode(false, true);
    m_apcBtns[i]->AddListener(this, this);
    m_apcBtns[i]->SetSize(RADAR_BTN_SIZE, true);
    m_apcBtns[i]->SetHasHover(true);
    m_apcBtns[i]->Press();
    // the disposition it stands for
    switch (i) {
      case 0u:
        m_apcBtns[i]->SetTag(DISP_ALLIED);
        break;
      case 1u:
        m_apcBtns[i]->SetTag(DISP_FRIENDLY);
        break;
      case 2u:
        m_apcBtns[i]->SetTag(DISP_UNFRIENDLY);
        break;
      case 3u:
        m_apcBtns[i]->SetTag(DISP_NEUTRAL);
        break;
      case 4u:
        m_apcBtns[i]->SetTag(DISP_HOSTILE);
        break;
      default:
        m_apcBtns[i]->SetTag(DISP_NONE);
        break;
    }
  }
  m_sBtnEdge.m_sColor.SetRGB(RADAR_BTN_EDGE_COLOR);
  m_sBtnCorner.m_sColor.SetRGB(RADAR_BTN_CORNER_COLOR);
  m_sBtnLight.m_sColor.SetRGB(RADAR_BTN_LIGHT_COLOR);
  m_sUnusedDarkColor.m_sColor.SetRGB(RADAR_UNUSED_DARK_COLOR);
  m_sUnusedGray.m_sColor.SetRGB(RADAR_UNUSED_GRAY_COLOR);
}

// SYNTHETIC: AOA_2_8_0 0x414990
// ??_GCRadarDisplay@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x4149B0
// ??1CRadarDisplay@@UAE@XZ
CRadarDisplay::~CRadarDisplay() {}

// FUNCTION: AOA_2_8_0 0x414A60
// ?UpdateBtns@CRadarDisplay@@QAEXXZ
void CRadarDisplay::UpdateBtns() {
  for (unsigned int i = 0u; i < m_apcBtns.GetCount(); i++) {
    if (g_cDispMgr.m_cInfos.m_pacList[m_apcBtns[i]->GetTag()].m_bShown)
      m_apcBtns[i]->Press();
    else
      m_apcBtns[i]->Release();
  }
}

// FUNCTION: AOA_2_8_0 0x414AB0
// ?DrawBackground@CRadarDisplay@@UAE_NXZ
bool CRadarDisplay::DrawBackground() {
  CDxSurface* pcImage = m_pcImgFrame;
  if (pcImage) {
    pcImage->m_bTransparent = false;
    POINT pt = {0, 0};
    pcImage->Blit(m_pcSurface, &pt, NULL);
    pcImage->m_bTransparent = true;
  } else
    m_pcSurface->FillArea(0);
  m_pcSurface->Fill(&m_rcBtns, 0);
  return true;
}

// FUNCTION: AOA_2_8_0 0x414B30
// ?DrawContent@CRadarDisplay@@UAE_NXZ
bool CRadarDisplay::DrawContent() {
  if (!m_bDirty) return true;
  DrawShips();
  m_bDirty = true;
  return true;
}

// FUNCTION: AOA_2_8_0 0x414B50
// ?SetSize@CRadarDisplay@@UAE_NHH_N@Z
bool CRadarDisplay::SetSize(int iWidth, int iHeight, bool bForce) {
  if (m_pcImgFrame && m_pcImgFrame->m_bAllocated) {
    iWidth = m_pcImgFrame->m_dwSurfWidth;
    iHeight = m_pcImgFrame->m_dwSurfHeight;
  }
  return CGfxWinBase::SetSize(iWidth, iHeight, bForce);
}

// FUNCTION: AOA_2_8_0 0x414BA0
// ?SetGfxEngine@CRadarDisplay@@UAEXPAX@Z
void CRadarDisplay::SetGfxEngine(void* pcGfxEngine) {
  if (m_pcGfxEngine) return;
  CGfxWinBase::SetGfxEngine(pcGfxEngine);
  CStr cFile("hud.aoa");
  CDataHandler cData(cFile.m_pcStr, 0);
  if (!cData.IsValid()) {
    g_cLog.Printf("ERROR[CRadarDisplay]: unable to locate <%s>", cFile.Str());
    return;
  }
  CStr cName("rdr1_24.tga");
  CDx7Api* pcEngine = (CDx7Api*)pcGfxEngine;
  DWORD dwId =
      pcEngine->GetImageMgr()->LoadPicture(cName.m_pcStr, false, true, false);
  CDxSurface* pcImage = pcEngine->GetImageMgr()->GetSurface(dwId, NULL);
  m_pcImgFrame = pcImage;
  SetSize(pcImage->GetSurfWidth(), pcImage->GetSurfHeight(), true);
  pcImage->SetTransparencyColor(0u, 0u, 0);
  m_rcUnusedPart.SetPos(RADAR_UNUSED_POS);
  m_rcUnusedPart.SetSize(RADAR_UNUSED_SIZE);
  m_rcBtns.SetPos(RADAR_BTNS_POS);
  m_rcBtns.SetSize(RADAR_BTNS_SIZE);
  m_rcFront.SetPos(RADAR_FRONT_POS);
  m_rcFront.SetSize(RADAR_FRONT_SIZE);
  m_rcSide.SetPos(RADAR_SIDE_POS);
  m_rcSide.SetSize(RADAR_SIDE_SIZE);
  SetPoint(m_ptFront, (m_rcFront.GetWidth() >> 1) + m_rcFront.left,
           (m_rcFront.GetHeight() >> 1) + m_rcFront.top);
  SetPoint(m_ptSide, (m_rcSide.GetWidth() >> 1) + m_rcSide.left,
           (m_rcSide.GetHeight() >> 1) + m_rcSide.top);
  m_iFrontRadius = RADAR_FRONT_RADIUS;
  m_iSideRadius = (m_rcSide.GetWidth() >> 1) - RADAR_SIDE_MARGIN;
  m_iRingWidth = (m_rcFront.GetWidth() >> 1) - RADAR_FRONT_RING_START;
  for (unsigned int i = 0u; i < m_apcBtns.GetCount(); i++) {
    m_apcBtns[i]->SetWinPos(i * RADAR_BTN_STEP + m_rcBtns.left, m_rcBtns.top,
                            true);
    m_apcBtns[i]->Show();
  }
}

// FUNCTION: AOA_2_8_0 0x414EE0
// ?SetSurface@CRadarDisplay@@UAEXK@Z
void CRadarDisplay::SetSurface(unsigned long dwSurface) {
  CDxSurface* pcSurface = (CDxSurface*)dwSurface;
  CGfxWinBase::SetSurface(dwSurface);
  pcSurface->PackColor(&m_sBtnLight);
  pcSurface->PackColor(&m_sUnusedDarkColor);
  pcSurface->PackColor(&m_sUnusedGray);
  pcSurface->PackColor(&m_sBtnEdge);
  pcSurface->PackColor(&m_sBtnCorner);
}

// FUNCTION: AOA_2_8_0 0x415220
// ?DrawShips@CRadarDisplay@@QAEXXZ
void CRadarDisplay::DrawShips() {
  CDxSurface* pcImage = m_pcImgFrame;
  {
    POINT pt;
    SetPoint(pt, m_rcFront.left, m_rcFront.top);
    pcImage->Blit(m_pcSurface, &pt, &m_rcFront);
    SetPoint(pt, m_rcSide.left, m_rcSide.top);
    pcImage->Blit(m_pcSurface, &pt, &m_rcSide);
  }

  DWORD dwCount = g_pcScene->m_dwSlotCount;
  SSceneSlot* pasSlots = g_pcScene->m_pacSlots;
  if (!m_pcTargets) return;
  CGameShip* pcTarget = NULL;
  int iTarget = -1;
  for (WORD i = 0u; i < (WORD)dwCount; i++) {
    CGameShip* pcObject = pasSlots[i].m_pcShip;
#if AOA_VERSION >= AOA_2_9_2
    if (!pcObject) continue;
    int iDisposition = pcObject->m_iDisposition;
    if (!iDisposition) iDisposition = DISP_NEUTRAL;
#else
#line 232
    AOA_ASSERT(pcObject);
    int iDisposition = pcObject->m_iDisposition;
#endif
    DWORD dwNetId = pcObject->m_dwNetId;
    if (m_pcTargets->m_pdwWindowTarget[(BYTE)m_pcTargets->m_cWindow] ==
        dwNetId) {
      pcTarget = pcObject;
      iTarget = i;
    } else {
      m_pcTargets->HasShip(dwNetId);
      g_cDispMgr.DrawMark(pcObject->m_iBlipType, iDisposition, m_pcSurface,
                          pasSlots[i].m_wX, pasSlots[i].m_wY);
    }
  }
  if (pcTarget) {
    // a frame around the mark of the target
    int iX = pasSlots[iTarget].m_wX;
    int iY = pasSlots[iTarget].m_wY;
    DWORD dwColor = g_cDispMgr.m_cInfos.m_pacList[pcTarget->m_iDisposition]
                        .m_asColors[DISPCOLOR_PLAIN]
                        .m_dwPacked;
    int iShort = 3;  // lengths of the lines, centered on the mark
    int iMiddle = 5;
    int iLong = 7;
    m_pcSurface->DrawVLine(iX + 4 - iLong, iY - 3, iLong, RADAR_FRAME_SHADOW);
    m_pcSurface->DrawVLine(iX + 3, iY - 3, iLong, RADAR_FRAME_SHADOW);
    m_pcSurface->DrawHLine(iX - 2, iY - 3, iMiddle, RADAR_FRAME_SHADOW);
    m_pcSurface->DrawHLine(iX - 2, iY + 3, iMiddle, RADAR_FRAME_SHADOW);
    m_pcSurface->DrawVLine(iX + 2 - iShort, iY - 1, iShort, RADAR_FRAME_SHADOW);
    m_pcSurface->DrawVLine(iX + 1, iY - 1, iShort, RADAR_FRAME_SHADOW);
    m_pcSurface->DrawVLine(iX, iY + 3 - iMiddle, iMiddle, RADAR_FRAME_SHADOW);
    m_pcSurface->DrawVLine(iX - 2, iY + 3 - iMiddle, iMiddle, dwColor);
    m_pcSurface->DrawVLine(iX + 2, iY + 3 - iMiddle, iMiddle, dwColor);
    m_pcSurface->DrawPixel(iX - 1, iY - 2, dwColor);
    m_pcSurface->DrawPixel(iX + 1, iY - 2, dwColor);
    m_pcSurface->DrawPixel(iX - 1, iY + 2, dwColor);
    m_pcSurface->DrawPixel(iX + 1, iY + 2, dwColor);
    m_pcSurface->DrawPixel(iX, iY, dwColor);
  }
}

// FUNCTION: AOA_2_8_0 0x415530
// ?OnPress@CRadarDisplay@@UAEXK@Z
void CRadarDisplay::OnPress(unsigned long dwTag) {
  if (dwTag <= ceMaxDisposition)
    g_cDispMgr.m_cInfos.m_pacList[dwTag].m_bShown = true;
}

// FUNCTION: AOA_2_8_0 0x415550
// ?OnRelease@CRadarDisplay@@UAEXK@Z
void CRadarDisplay::OnRelease(unsigned long dwTag) {
  if (dwTag <= ceMaxDisposition)
    g_cDispMgr.m_cInfos.m_pacList[dwTag].m_bShown = false;
}

// FUNCTION: AOA_2_8_0 0x415570
// ?OnDrawBtnDown@CRadarDisplay@@UAEXKPAVCGfxWinSurface@@PAUSRect@@@Z
void CRadarDisplay::OnDrawBtnDown(unsigned long dwTag,
                                  CGfxWinSurface* pcSurface, SRect* prcClient) {
  if (dwTag > ceMaxDisposition) return;
  OnDrawBtnUp(dwTag, pcSurface, prcClient);
  int iX = prcClient->left + 2;
  int iY = prcClient->bottom - BTN_LAMP_UP;
  DWORD dwColor = g_cDispMgr.m_cInfos.m_pacList[dwTag]
                      .m_asColors[DISPCOLOR_PLAIN]
                      .m_dwPacked;
  pcSurface->DrawPixel(iX + 1, iY, m_sBtnEdge.m_dwPacked);
  pcSurface->DrawHLine(iX, iY - 1, 3, dwColor);
  pcSurface->DrawHLine(iX, iY - 2, 3, m_sBtnLight.m_dwPacked);
}

// FUNCTION: AOA_2_8_0 0x4155F0
// ?OnDrawBtnHover@CRadarDisplay@@UAEXKPAVCGfxWinSurface@@PAUSRect@@@Z
void CRadarDisplay::OnDrawBtnHover(unsigned long dwTag,
                                   CGfxWinSurface* pcSurface,
                                   SRect* prcClient) {
  if (dwTag > ceMaxDisposition) return;
  int iX = prcClient->left + 1;
  int iY = prcClient->bottom - 1;
  DWORD dwColor = g_cDispMgr.m_cInfos.m_pacList[dwTag]
                      .m_asColors[DISPCOLOR_PLAIN]
                      .m_dwPacked;
  pcSurface->DrawHLine(iX, iY - 1, prcClient->right - prcClient->left - 1,
                       dwColor);
  pcSurface->DrawPixel(iX, iY - 2, dwColor);
  pcSurface->DrawPixel(iX + 4, iY - 2, dwColor);
  pcSurface->DrawPixel(iX + 1, iY - 3, dwColor);
  pcSurface->DrawPixel(iX + 3, iY - 3, dwColor);
  pcSurface->DrawPixel(iX + 2, iY - 4, dwColor);
}

// FUNCTION: AOA_2_8_0 0x4156A0
// ?OnDrawBtnUp@CRadarDisplay@@UAEXKPAVCGfxWinSurface@@PAUSRect@@@Z
void CRadarDisplay::OnDrawBtnUp(unsigned long dwTag, CGfxWinSurface* pcSurface,
                                SRect* prcClient) {
  if (dwTag > ceMaxDisposition) return;
  int iX = prcClient->left + 1;
  int iWidth = prcClient->right - prcClient->left - 1;
  int iY = prcClient->bottom - 1;
  int iSize = 5;
  pcSurface->DrawHLine(iX + 1, iY, iWidth - 2, m_sBtnEdge.m_dwPacked);
  pcSurface->DrawPixel(iX, iY, m_sBtnCorner.m_dwPacked);
  pcSurface->DrawPixel(iX + iSize - 1, iY, m_sBtnCorner.m_dwPacked);
  pcSurface->DrawHLine(iX, iY - 1, iWidth, m_sBtnEdge.m_dwPacked);
  pcSurface->DrawHLine(iX + 1, iY + 3 - iSize, iWidth - 2,
                       g_cDispMgr.m_cInfos.m_pacList[dwTag]
                           .m_asColors[DISPCOLOR_PLAIN]
                           .m_dwPacked);
  pcSurface->DrawPixel(iX, iY - 2, m_sBtnEdge.m_dwPacked);
  pcSurface->DrawPixel(iX + iSize - 1, iY - 2, m_sBtnEdge.m_dwPacked);
  pcSurface->DrawPixel(iX + 1, iY - 3, m_sBtnEdge.m_dwPacked);
  pcSurface->DrawPixel(iX + 2, iY - 3,
                       g_cDispMgr.m_cInfos.m_pacList[dwTag]
                           .m_asColors[DISPCOLOR_PLAIN]
                           .m_dwPacked);
  pcSurface->DrawPixel(iX + 3, iY - 3, m_sBtnEdge.m_dwPacked);
  pcSurface->DrawPixel(iX + 2, iY - 4, m_sBtnEdge.m_dwPacked);
  iX = prcClient->left + 2;
  iY = prcClient->bottom - BTN_LAMP_UP;
  pcSurface->DrawPixel(iX + 1, iY, 0u);
  pcSurface->DrawHLine(iX, iY - 1, 3, 0u);
  pcSurface->DrawHLine(iX, iY - 2, 3, 0u);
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
  m_bDirty = true;
  return true;
}

// FUNCTION: AOA_2_8_0 0x415E50
// ?MouseHit@CRangeDisplay@@UAEPAVCGfxWinBase@@PAVCGameWndMgr@@@Z
CGfxWinBase* CRangeDisplay::MouseHit(CGameWndMgr* pcMouse) {
  m_bHeld = pcMouse->m_sButtons.m_bLeft == 1u;
  return CGfxWinBase::MouseHit(pcMouse);
}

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
