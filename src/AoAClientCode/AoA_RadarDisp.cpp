#line 2 "D:\\dv\\aoa\\src\\AoAClientCode\\AoA_RadarDisp.cpp"
// AoAClientCode\AoA_RadarDisp.cpp: the radar.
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
#include "TerrainNames.hpp"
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
#define RESERVED_CHARS 11u
#define BTN_LAMP_UP 6  // the lamp in a button, from its bottom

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
  m_bDirty = true;  // the ships move, so it is drawn anew each time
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

// Loads the picture of the radar and places its two discs, front and side.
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

// Draws a mark for each ship that the scene has placed on the radar; the target
// of the current window is drawn last, with a frame of its own.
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

  DWORD dwCount = g_pcScene->m_dwRadarMarks;
  SRadarMark* pasMarks = g_pcScene->m_pasRadarMarks;
  if (!m_pcTargets) return;
  CGameShip* pcTarget = NULL;
  int iTarget = -1;
  for (WORD i = 0u; i < (WORD)dwCount; i++) {
    CGameShip* pcObject = pasMarks[i].m_pcShip;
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
                          pasMarks[i].m_wX, pasMarks[i].m_wY);
    }
  }
  if (pcTarget) {
    // a frame around the mark of the target
    int iX = pasMarks[iTarget].m_wX;
    int iY = pasMarks[iTarget].m_wY;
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

#if AOA_VERSION >= AOA_2_9_2
// GUESS: not in the exe, the linker dropped it. Known from: DxReportError.cpp
// was taken from the library in front of DxTextMgr.cpp, so a file between
// AoA_DamageDisp.cpp and AoA_RangeDisp.cpp refers to it. Made up: that it is
// this one, and the rest.
void ReportRadarError(HRESULT hr) {
  if (hr) DxReportError(hr, "(Warning) Radar", __FILE__, __LINE__);
}
#endif
