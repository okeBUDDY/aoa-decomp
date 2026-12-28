// AoAClientCode\ShipSysBar.cpp: a bar for one ship system, with the markers
// that the player drags.
// clang-format off: the headers need each other in this order
#include "Str.hpp"
#include "WinTypes.hpp"
#include "AoA_ShipSystem.hpp"
// clang-format on
#include "AoAGame.h"
#include "GameView.hpp"
#include "GfxWinBase.hpp"
#include "GunSystemData.hpp"
#include "ShipSysView.hpp"
#pragma hdrstop
#include "ShipSysBar.hpp"
#line 162 "D:\\dv\\aoa\\src\\AoAClientCode\\ShipSysBar.cpp"
#if AOA_VERSION >= AOA_2_9_2
#line 162 "C:\\dv\\aoa\\src\\AoAClientCode\\ShipSysBar.cpp"
#endif

#define SYSBAR_START_RANGE 100.0f
#define SYSBAR_SIDE_BORDER 4
#define SYSBAR_TOP_BORDER 1
#define MARK_NAME_LEN 32u
#define MARK_BACK_COLOR 0, 0x5A, 0x5A

// rows inside the bar
#define GROOVE_TOP 2  // the lines above and below the bar
#define GROOVE_BOTTOM 3
#define WANTED_SPACE 6  // around the parts for the wanted and the spare power
#define LEVEL_SPACE 10  // around the level
#define POWER_MARK_TOP 3
#define POWER_MARK_BOTTOM 5
#define LEVEL_MARK_TOP 4
#define LEVEL_MARK_SPACE 9
#define LIMIT_MARK_TOP 2
#define SYSBAR_MARK_HEIGHT 7
#define MARK_ENDS_WIDTH 3
#define SYSBAR_GROUND_COLOR 0x0Au, 0x0Au, 0x0Au
#define SYSBAR_FRAME_COLOR 0x38u, 0x35u, 0x29u
// where the level meets the power
#define LEVEL_BRIGHT_COLOR 0x8Eu, 0x72u, 0x12u
#define OVER_DARK_COLOR 0x46u, 0x32u, 0x27u
#define GROOVE_COLOR 0x48u, 0x3Au, 0x09u
#define WANTED_COLOR 0x47u, 0x38u, 0x2Au
#define SPARE_COLOR 0x35u, 0x2Au, 0x1Fu
#define POWER_COLOR 0x38u, 0x38u, 0x38u
#define SIDES_UNUSED_COLOR 0x43u, 0x4Du, 0x5Cu
#define SAND_UNUSED_COLOR 0x98u, 0x90u, 0x6Fu
#define YELLOW_UNUSED_COLOR 0xFFu, 0xCFu, 0x22u
#define TEAL_UNUSED_COLOR 0x00u, 0x5Au, 0x5Au
#define POWER_PART_TALLER 4  // than the ground of the part below the least
#define POWER_GROOVE_TOP 3   // the lines that close the part for the power
#define POWER_GROOVE_BOTTOM 5
#define SPARE_PART_WIDER 3  // it goes on below the mark for the most
#define LEVEL_EDGE_BOTTOM 6
#define LOWER_NOTCH 6  // of the marks for the least and the most

// FUNCTION: AOA_2_8_0 0x4284E0
// ??0CShipSysBar@@QAE@XZ
CShipSysBar::CShipSysBar() : m_cPos(true) { Setup(); }

// FUNCTION: AOA_2_8_0 0x4285F0
// ??0CShipSysBar@@QAE@ABVCStr@@PAVCShipSystem@@@Z
CShipSysBar::CShipSysBar(const CStr& rcName, CShipSystem* pcSystem)
    : m_cPos(true) {
  Setup();
  m_cText.Set(rcName.Str());
  CShipSysView::SetLinker(pcSystem, 0u);
}

// FUNCTION: AOA_2_8_0 0x4287C0
// ?Setup@CShipSysBar@@QAEXXZ
void CShipSysBar::Setup() {
  m_fMin = 0;
  m_fMax = SYSBAR_START_RANGE;
  memset(&m_sState, 0, sizeof(m_sState));
  SetSizable(true, false);
  m_uDivWidth = BAR_MARK_WIDTH;
  SetOffset(BAR_MARK_WIDTH / 2u, 0);
  SetBorder(SYSBAR_SIDE_BORDER, SYSBAR_TOP_BORDER, NULL);
  m_cColors.Set(SYSBAR_COLORS, NULL);
  m_cColors[SYSBAR_GROUND].SetRGB(SYSBAR_GROUND_COLOR);
  m_cColors[SYSBAR_FRAME].SetRGB(SYSBAR_FRAME_COLOR);
  m_cColors[SYSBAR_SIDES_UNUSED].SetRGB(SIDES_UNUSED_COLOR);
  m_cColors[SYSBAR_SAND_UNUSED].SetRGB(SAND_UNUSED_COLOR);
  m_cColors[SYSBAR_LEVEL_LEFT].SetRGB(SYSBAR_GROUND_COLOR);
  m_cColors[SYSBAR_LEVEL_RIGHT].SetRGB(LEVEL_BRIGHT_COLOR);
  m_cColors[SYSBAR_OVER_LEFT].SetRGB(LEVEL_BRIGHT_COLOR);
  m_cColors[SYSBAR_OVER_RIGHT].SetRGB(OVER_DARK_COLOR);
  m_cColors[SYSBAR_GROOVE].SetRGB(GROOVE_COLOR);
  m_cColors[SYSBAR_LEVEL_LINE_UNUSED].SetRGB(LEVEL_LINE_COLOR);
  m_cColors[SYSBAR_LEVEL_EDGE].SetRGB(LEVEL_EDGE_COLOR);
  m_cColors[SYSBAR_WANTED].SetRGB(WANTED_COLOR);
  m_cColors[SYSBAR_SPARE].SetRGB(SPARE_COLOR);
  m_cColors[SYSBAR_POWER].SetRGB(POWER_COLOR);
  m_cColors[SYSBAR_YELLOW_UNUSED].SetRGB(YELLOW_UNUSED_COLOR);
  m_cColors[SYSBAR_WANT_LINE_UNUSED].SetRGB(WANT_LINE_COLOR);
  m_cColors[SYSBAR_TEAL_UNUSED].SetRGB(TEAL_UNUSED_COLOR);
}

// Compiled from the headers in this file.
// SYNTHETIC: AOA_2_8_0 0x4285D0
// ??_GCShipSysBar@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x428980
// ??1CShipSysBar@@UAE@XZ
CShipSysBar::~CShipSysBar() {}

// Makes the five markers. The player can drag those for the power it gets and
// for the power that is wanted.
// FUNCTION: AOA_2_8_0 0x428B10
// ?InitDividers@CShipSysBar@@UAEXXZ
void CShipSysBar::InitDividers() {
  m_cDividerList.Set(ceNumDivs, NULL);
  m_cPos.Set(ceNumDivs, NULL);
  m_cPos.SetBytes();
  CStr cName(MARK_NAME_LEN);
  for (int i = 0; i < ceNumDivs; i++) {
    CBarDivider* pcDivider;
    switch (i) {
      case ceDivLevel:
        pcDivider = new CBarDividerLevel;
        AddDivider(pcDivider);
        break;
      case ceDivPower:
        pcDivider = new CBarDividerPower;
        AddDivider(pcDivider);
        break;
      case ceDivWant:
        pcDivider = new CBarDividerWant;
        AddDivider(pcDivider);
        break;
      case ceDivMin:
        pcDivider = new CBarDividerMin;
        AddDivider(pcDivider);
        break;
      case ceDivMax:
        pcDivider = new CBarDividerMax;
        AddDivider(pcDivider);
        break;
      default:
        pcDivider = AddDivider();
        break;
    }
    m_cDividerList[i] = pcDivider;
    pcDivider->SetSizable(true, false);
    AddChild(pcDivider, false);
    cName.Format("Div %d", i);
    pcDivider->SetText(cName);
    pcDivider->ClearBackColor();
    pcDivider->SetDrag(false, false);
    pcDivider->m_bCanFocus = false;
    pcDivider->SetLimitsX(0, BAR_MARK_MAX_X);
  }
  m_cDividerList[ceDivPower]->SetDrag(true, false);
  SetDivFocus(ceDivPower, true);
  m_cDividerList[ceDivWant]->SetDrag(true, false);
  SetDivFocus(ceDivWant, true);
  m_cDividerList[ceDivLevel]->SetMinX(0);
}

// FUNCTION: AOA_2_8_0 0x429260
// ?OnUpdate@CShipSysBar@@UAEXH@Z
void CShipSysBar::OnUpdate(int iWhat) {
#line 305
  AOA_ASSERT(GetLinkToBase());
  switch (iWhat) {
    case SYSVIEW_ALL:
      OnUpdate(SYSVIEW_STATE);
      break;
    case SYSVIEW_STATE: {
      SShipSystemState sState;
      GetLinkToBase()->GetState(&sState);
      OnState(&sState);
    } break;
  }
}

// Moves the markers to a system's new values. The power it gets can only grow
// by what the power bar has to spare.
// FUNCTION: AOA_2_8_0 0x4292E0
// ?OnState@CShipSysBar@@UAEXPAUSShipSystemState@@@Z
void CShipSysBar::OnState(SShipSystemState* psState) {
  if (!m_bVisible) return;
  int iPos = ToPos(psState->m_fMaxCharge);
  if (m_cPos[ceDivMax] != iPos) {
    m_cDividerList[ceDivMax]->SetWinPos(iPos, 0, true);
    m_cPos[ceDivMax] = iPos;
    m_cDividerList[ceDivWant]->SetMaxX(iPos);
    m_cDividerList[ceDivLevel]->SetMaxX(iPos);
  }
  // what the power bar still has to give limits the power for this one
  float fSpare = m_pcPowerBar->m_sState.m_fMaxChargePerSec -
                 m_pcPowerBar->m_sState.m_fBaseCharge;
  if (fSpare < 0) fSpare = 0;
  float fMore = psState->m_fBaseCharge - m_sState.m_fBaseCharge;
  if (fMore > fSpare) fMore = fSpare;
  psState->m_fBaseCharge = fMore + m_sState.m_fBaseCharge;
  float fLimit = psState->m_fBaseCharge + fSpare;
  if (fLimit > psState->m_fMaxCharge) fLimit = psState->m_fMaxCharge;
  m_cDividerList[ceDivPower]->SetMaxX(ToPos(fLimit));

  iPos = ToPos(psState->m_fMinChargeRequired);
  if (m_cPos[ceDivMin] != iPos) {
    m_cDividerList[ceDivMin]->SetWinPos(iPos, 0, true);
    m_cPos[ceDivMin] = iPos;
    m_cDividerList[ceDivPower]->SetMinX(iPos);
    m_cDividerList[ceDivWant]->SetMinX(iPos);
  }

  int iWant = -1;
  bool bForceWant = true;
  iPos = ToPos(psState->m_fDesiredCharge);
  if (m_cPos[ceDivWant] != iPos) {
    iWant = iPos;
    m_cPos[ceDivWant] = iPos;
  }
  bool bForce = true;
  iPos = ToPos(psState->m_fBaseCharge);
  if (iWant >= 0 && m_cPos[ceDivWant] < iPos) {
    iPos = m_cPos[ceDivWant];
    bForce = false;
  }
  if (m_cPos[ceDivPower] != iPos) {
    m_cDividerList[ceDivPower]->SetWinPos(iPos, 0, bForce);
    m_cPos[ceDivPower] = iPos;
  }
  if (iWant < 0 && m_cPos[ceDivWant] < iPos) {
    iWant = iPos;
    bForceWant = false;
  }
  if (iWant >= 0) m_cDividerList[ceDivWant]->SetWinPos(iWant, 0, bForceWant);

  iPos = ToPos(psState->m_fCurrentCharge);
  if (m_cPos[ceDivLevel] != iPos) {
    m_cPos[ceDivLevel] = iPos;
    m_cDividerList[ceDivLevel]->SetWinPos(iPos, 0, true);
    m_bDirty = true;
  }
  m_sState = *psState;
}

// FUNCTION: AOA_2_8_0 0x4295B0
// ?DrawBackground@CShipSysBar@@UAE_NXZ
bool CShipSysBar::DrawBackground() {
  if (m_sBorder.m_bOn) {
    // a border with its corners cut off
    int iX = m_rcFrame.left;
    int iY = m_rcFrame.top;
    int iHeight = m_rcFrame.GetHeight();
    m_pcSurface->DrawVLineRGBA(iX, iY + 1, iHeight - 2,
                               m_cColors[SYSBAR_FRAME].GetARGB());
    m_pcSurface->DrawVLineRGBA(iX + 1, iY, iHeight,
                               m_cColors[SYSBAR_FRAME].GetARGB());
    m_pcSurface->DrawPixelRGBA(iX + 2, iY + 1,
                               m_cColors[SYSBAR_FRAME].GetARGB());
    m_pcSurface->DrawPixelRGBA(iX + 2, m_rcFrame.bottom - 1,
                               m_cColors[SYSBAR_FRAME].GetARGB());
    int iRight = m_rcFrame.right;
    m_pcSurface->DrawVLineRGBA(iRight, iY + 1, iHeight - 2,
                               m_cColors[SYSBAR_FRAME].GetARGB());
    m_pcSurface->DrawVLineRGBA(iRight - 1, iY, iHeight,
                               m_cColors[SYSBAR_FRAME].GetARGB());
    m_pcSurface->DrawPixelRGBA(iRight - 2, iY + 1,
                               m_cColors[SYSBAR_FRAME].GetARGB());
    m_pcSurface->DrawPixelRGBA(iRight - 2, m_rcFrame.bottom - 1,
                               m_cColors[SYSBAR_FRAME].GetARGB());
    iX = m_rcFrame.left;
    int iWidth = m_rcFrame.GetWidth();
    m_pcSurface->DrawHLineRGBA(iX + 2, iY, iWidth - 4,
                               m_cColors[SYSBAR_FRAME].GetARGB());
    m_pcSurface->DrawHLineRGBA(iX + 2, m_rcFrame.bottom, iWidth - 4,
                               m_cColors[SYSBAR_FRAME].GetARGB());
  }
  m_pcSurface->FillRGBA(&m_rcClient, m_cColors[SYSBAR_GROUND].GetARGB());
  return true;
}

// Draws the parts of the bar between the markers from left to right and the
// level over them.
// FUNCTION: AOA_2_8_0 0x4298F0
// ?DrawContent@CShipSysBar@@UAE_NXZ
bool CShipSysBar::DrawContent() {
  if (m_bDirty) {
    SRect sRect(0, 0, 0, 0);
    // the dark part below the least value
    int iX = m_rcClient.left;
    int iY = m_rcClient.top + GROOVE_TOP;
    int iLen = m_cPos[ceDivMin];
    if (ClipLine(iX, iLen)) {
      m_pcSurface->DrawHLineRGBA(iX, iY, iLen,
                                 m_cColors.m_pacList[SYSBAR_GROOVE].GetARGB());
      m_pcSurface->DrawHLineRGBA(iX, iY + 1, iLen,
                                 m_cColors[SYSBAR_GROOVE].GetARGB());
      iY = m_rcClient.bottom - GROOVE_BOTTOM;
      m_pcSurface->DrawHLineRGBA(iX, iY, iLen,
                                 m_cColors[SYSBAR_GROOVE].GetARGB());
      m_pcSurface->DrawHLineRGBA(iX, iY - 1, iLen,
                                 m_cColors[SYSBAR_GROOVE].GetARGB());
      m_pcSurface->DrawHLineRGBA(iX, iY - 2, iLen,
                                 m_cColors[SYSBAR_GROOVE].GetARGB());
    }
    iY = m_rcClient.top + GROOVE_TOP;
    int iHeight = InnerHeight() - LEVEL_SPACE;
    if (IsInside(iX)) {
      m_pcSurface->DrawVLineRGBA(iX, iY + 2, iHeight,
                                 m_cColors[SYSBAR_GROOVE].GetARGB());
      iX++;
      m_pcSurface->DrawVLineRGBA(iX, iY + 2, iHeight,
                                 m_cColors[SYSBAR_GROOVE].GetARGB());
    }

    // from the least value to the power it gets
    iX = m_cPos[ceDivMin] + m_rcClient.left;
    sRect.SetPos(iX, m_rcClient.top + GROOVE_TOP);
    sRect.SetSize(m_cPos[ceDivPower] - m_cPos[ceDivMin],
                  iHeight + POWER_PART_TALLER);
    if (ClipRect(&sRect))
      m_pcSurface->FillRGBA(&sRect, m_cColors[SYSBAR_POWER].GetARGB());
    iY = m_rcClient.top + POWER_GROOVE_TOP;
    iLen = m_cPos[ceDivPower] - m_cPos[ceDivMin];
    if (ClipLine(iX, iLen)) {
      m_pcSurface->DrawHLineRGBA(iX, iY, iLen,
                                 m_cColors[SYSBAR_GROOVE].GetARGB());
      m_pcSurface->DrawHLineRGBA(iX, m_rcClient.bottom - POWER_GROOVE_BOTTOM,
                                 iLen, m_cColors[SYSBAR_GROOVE].GetARGB());
    }

    // from there to the power that is wanted, to the most and to the end
    iHeight = InnerHeight() - WANTED_SPACE;
    iY = m_rcClient.top + GROOVE_TOP;
    sRect.SetPos(m_cPos[ceDivPower] + m_rcClient.left, iY);
    sRect.SetSize(m_cPos[ceDivWant] - m_cPos[ceDivPower], iHeight);
    if (ClipRect(&sRect))
      m_pcSurface->FillRGBA(&sRect, m_cColors[SYSBAR_WANTED].GetARGB());
    sRect.SetPos(m_cPos[ceDivWant] + m_rcClient.left, iY);
    sRect.SetSize(m_cPos[ceDivMax] - m_cPos[ceDivWant] + SPARE_PART_WIDER,
                  iHeight);
    if (ClipRect(&sRect))
      m_pcSurface->FillRGBA(&sRect, m_cColors[SYSBAR_SPARE].GetARGB());
    sRect.SetPos(m_cPos[ceDivMax] + m_rcClient.left + 2, m_rcClient.top);
    sRect.SetSize(m_rcClient.right - m_cPos[ceDivMax] - 1, InnerHeight());
    if (ClipRect(&sRect))
      m_pcSurface->FillRGBA(&sRect, m_cColors[SYSBAR_GROUND].GetARGB());

    // the level
    iY++;
    iX = m_cPos[ceDivPower] + m_rcClient.left;
    iLen = m_cPos[ceDivLevel] - m_cPos[ceDivPower];
    if (ClipLine(iX, iLen) && iLen > 0) {
      m_pcSurface->DrawHLineRGBA(iX, iY, iLen,
                                 m_cColors[SYSBAR_LEVEL_EDGE].GetARGB());
      m_pcSurface->DrawHLineRGBA(iX, m_rcFrame.bottom - LEVEL_EDGE_BOTTOM, iLen,
                                 m_cColors[SYSBAR_LEVEL_EDGE].GetARGB());
    }
    iY++;
    iHeight = InnerHeight() - LEVEL_SPACE;
    SRect sAll;
    sAll.Set(m_rcClient.left + 2, iY, m_cPos[ceDivPower] + m_rcClient.left,
             iHeight + iY - 1);
    sRect = sAll;
    if (m_cPos[ceDivLevel] <= m_cPos[ceDivPower])
      sRect.right = m_cPos[ceDivLevel] + m_rcClient.left;
    if (ClipRect(&sRect))
      m_pcSurface->DrawGradient(&sRect, m_cColors[SYSBAR_LEVEL_LEFT],
                                m_cColors[SYSBAR_LEVEL_RIGHT], &sAll);
    if (m_cPos[ceDivLevel] > m_cPos[ceDivPower]) {
      sAll.Set(m_cPos[ceDivPower] + m_rcClient.left, iY,
               m_cPos[ceDivMax] + m_rcClient.left, iHeight + iY - 1);
      sRect = sAll;
      sRect.right = m_rcClient.left + m_cPos[ceDivLevel];
      if (ClipRect(&sRect))
        m_pcSurface->DrawGradient(&sRect, m_cColors[SYSBAR_OVER_LEFT],
                                  m_cColors[SYSBAR_OVER_RIGHT], &sAll);
    }
    iX = m_cPos[ceDivLevel] + m_rcClient.left;
    if (IsInside(iX))
      m_pcSurface->DrawVLineRGBA(iX, iY, iHeight,
                                 m_cColors[SYSBAR_LEVEL_EDGE].GetARGB());
    m_bChildDirty = true;
  }
  m_bDirty = false;
  return true;
}

// FUNCTION: AOA_2_8_0 0x42A1A0
// ?SetSize@CShipSysBar@@UAE_NHH_N@Z
bool CShipSysBar::SetSize(int iWidth, int iHeight, bool bForce) {
  if (!CGfxWinBase::SetSize(iWidth, iHeight, bForce)) return false;
  SetOffset(m_uDivWidth >> 1, 0);
  for (int i = 0; i < ceNumDivs; i++) {
    CGfxWinBase* pcDivider = m_cDividerList[i];
    pcDivider->SetSize(m_uDivWidth, m_rcClient.bottom - m_rcClient.top + 1,
                       true);
    switch (i) {
      case ceDivMax:
        pcDivider->SetOffset(
            pcDivider->m_rcWin.right - pcDivider->m_rcWin.left - 2, 0);
        break;
      case ceDivWant:
      case ceDivPower:
        pcDivider->SetOffset(
            (pcDivider->m_rcWin.right - pcDivider->m_rcWin.left) / 2, 0);
        break;
    }
  }
  SShipSystemState sState;
  if (GetLinkToBase()) GetLinkToBase()->GetState(&sState);
  OnState(&sState);
  return true;
}

// FUNCTION: AOA_2_8_0 0x42A2A0
// ?OnChildMoved@CShipSysBar@@UAEXPAVCGfxWinBase@@HH@Z
void CShipSysBar::OnChildMoved(CGfxWinBase* pcChild, int iX, int iY) {
  if (!iX) return;
  if (pcChild == m_cDividerList[ceDivWant]) {
    float fValue = ToValue(m_cDividerList[ceDivWant]->GetX());
    if (fValue < m_sState.m_fMinChargeRequired)
      fValue = m_sState.m_fMinChargeRequired;
    GetLinkToBase()->m_fDesiredCharge = fValue;
  } else if (pcChild == m_cDividerList[ceDivPower]) {
    float fValue = ToValue(m_cDividerList[ceDivPower]->GetX());
    if (fValue < m_sState.m_fMinChargeRequired)
      fValue = m_sState.m_fMinChargeRequired;
    GetLinkToBase()->m_fBaseCharge = fValue;
  } else {
    g_cLog.Printf("[%s] Unknown moved [%s] (%d, %d)", m_cText.Str(),
                  pcChild->m_cText.Str(), iX, iY);
#line 653
    AOA_ASSERT(0);
  }
}

// FUNCTION: AOA_2_8_0 0x42A4B0
// ??0CBarDivider@@QAE@XZ
CBarDivider::CBarDivider() {
  SetBackColor(SGfxColor(MARK_BACK_COLOR));
  m_bRedrawOnFocus = false;
  m_bUnusedFlag = false;
  Show();
  SetKeepIn(false, true);
  m_bCanFocus = true;
}

CBarDivider::~CBarDivider() {}

bool CBarDivider::DrawContent() { return CGfxWinBase::DrawContent(); }

// SYNTHETIC: AOA_2_8_0 0x428F90
// ??_GCBarDividerPower@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x428FB0
// ??1CBarDividerPower@@UAE@XZ
// SYNTHETIC: AOA_2_8_0 0x429020
// ??_GCBarDividerWant@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x429040
// ??1CBarDividerWant@@UAE@XZ
// SYNTHETIC: AOA_2_8_0 0x4290B0
// ??_GCBarDividerLevel@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x4290D0
// ??1CBarDividerLevel@@UAE@XZ
// SYNTHETIC: AOA_2_8_0 0x429140
// ??_GCBarDividerMin@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x429160
// ??1CBarDividerMin@@UAE@XZ
// SYNTHETIC: AOA_2_8_0 0x4291D0
// ??_GCBarDividerMax@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x4291F0
// ??1CBarDividerMax@@UAE@XZ
// SYNTHETIC: AOA_2_8_0 0x42A560
// ??_GCBarDivider@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x42A580
// ??1CBarDivider@@UAE@XZ
// FUNCTION: AOA_2_8_0 0x42ABE0
// ?SetRGB@SGfxColor@@QAEXEEE@Z
// FUNCTION: AOA_2_8_0 0x42AC00
// ?GetARGB@SGfxColor@@QBEKXZ
// TEMPLATE: AOA_2_8_0 0x42AC20
// ?SetLinker@?$CLinkedView@VCShipSystem@@@@UAEXPAV?$CClassLinker@VCShipSystem@@@@K@Z
// TEMPLATE: AOA_2_8_0 0x42AD10
// ?Set@?$CVarArray@USGfxColor@@@@QAEXIPBUSGfxColor@@@Z
// SYNTHETIC: AOA_2_8_0 0x42AD50
// ??_G?$CLinkedView@VCShipSystem@@@@UAEPAXI@Z
// VTABLE: AOA_2_8_0 0x594894
// class CLinkedView<CShipSystem>
// TEMPLATE: AOA_2_8_0 0x42AD90
// ?Add@?$CPtrDataList@VCBarDivider@@@@QAEPAV?$CPtrDNode@VCBarDivider@@@@PAVCBarDivider@@_N@Z
// TEMPLATE: AOA_2_8_0 0x42AF30
// ?AddNew@?$CPtrDataList@VCBarDivider@@@@QAEPAV?$CPtrDNode@VCBarDivider@@@@XZ
// SYNTHETIC: AOA_2_8_0 0x42B150
// ??_G?$CPtrDNode@VCBarDivider@@@@UAEPAXI@Z
// VTABLE: AOA_2_8_0 0x594BE8
// class CPtrDNode<CBarDivider>
// SYNTHETIC: AOA_2_8_0 0x42B460
// ??_G?$CPtrDNode@V?$CLinkedView@VCShipSystem@@@@@@UAEPAXI@Z
// VTABLE: AOA_2_8_0 0x594BF0
// class CPtrDNode<CLinkedView<CShipSystem>>
// SYNTHETIC: AOA_2_8_0 0x42B7F0
// ??_GCShipSysView@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x42B810
// ??1CShipSysView@@UAE@XZ
// TEMPLATE: AOA_2_8_0 0x42B6B0
// ?Add@?$CVarArray@USGfxColor@@@@QAEIIPBUSGfxColor@@@Z
// TEMPLATE: AOA_2_8_0 0x42B280
// ?Add@?$CPtrDataList@V?$CLinkedView@VCShipSystem@@@@@@QAEPAV?$CPtrDNode@V?$CLinkedView@VCShipSystem@@@@@@PAV?$CLinkedView@VCShipSystem@@@@ABK_N@Z

// emitted here from headers
// SYNTHETIC: AOA_2_8_0 0x42B7E0
// ??_ECShipSysBar@@WBCM@AEPAXI@Z

// FUNCTION: AOA_2_8_0 0x42A5F0
// ?DrawContent@CBarDividerPower@@UAE_NXZ
bool CBarDividerPower::DrawContent() {
  if (!m_bDirty) return false;
  int iY = m_rcFrame.top + POWER_MARK_TOP;
  int iX = m_rcFrame.left + m_iOffX;
  if (m_rcWin.left + m_iOffX < 1) iX++;
  if (iX + 1 < m_pcParent->m_rcClient.right &&
      iX > m_pcParent->m_rcClient.left) {
    m_pcSurface->DrawHLineRGBA(iX - 1, iY, MARK_ENDS_WIDTH,
                               m_cColors[BARMARK_ENDS].GetARGB());
    m_pcSurface->DrawHLineRGBA(iX - 1, iY + 1, MARK_ENDS_WIDTH,
                               m_cColors[BARMARK_ENDS].GetARGB());
    int iBottom = m_rcFrame.bottom - POWER_MARK_BOTTOM;
    m_pcSurface->DrawHLineRGBA(iX - 1, iBottom - 1, MARK_ENDS_WIDTH,
                               m_cColors[BARMARK_ENDS].GetARGB());
    m_pcSurface->DrawHLineRGBA(iX - 1, iBottom, MARK_ENDS_WIDTH,
                               m_cColors[BARMARK_ENDS].GetARGB());
    m_pcSurface->DrawVLineRGBA(iX, iY, SYSBAR_MARK_HEIGHT,
                               m_cColors[BARMARK_LINE].GetARGB());
  }
  m_bDirty = false;
  return false;
}

// FUNCTION: AOA_2_8_0 0x42A790
// ?DrawContent@CBarDividerWant@@UAE_NXZ
bool CBarDividerWant::DrawContent() {
  if (!m_bDirty) return false;
  int iY = m_rcFrame.top + POWER_MARK_TOP;
  int iX = m_rcFrame.left + m_iOffX;
  if (iX + 1 < m_pcParent->m_rcClient.right &&
      iX > m_pcParent->m_rcClient.left) {
    m_pcSurface->DrawHLineRGBA(iX - 1, iY, MARK_ENDS_WIDTH,
                               m_cColors[BARMARK_DIM_ENDS].GetARGB());
    m_pcSurface->DrawHLineRGBA(iX - 1, iY + 1, MARK_ENDS_WIDTH,
                               m_cColors[BARMARK_DIM_ENDS].GetARGB());
    int iBottom = m_rcFrame.bottom - POWER_MARK_BOTTOM;
    m_pcSurface->DrawHLineRGBA(iX - 1, iBottom - 1, MARK_ENDS_WIDTH,
                               m_cColors[BARMARK_DIM_ENDS].GetARGB());
    m_pcSurface->DrawHLineRGBA(iX - 1, iBottom, MARK_ENDS_WIDTH,
                               m_cColors[BARMARK_DIM_ENDS].GetARGB());
    m_pcSurface->DrawVLineRGBA(iX, iY, SYSBAR_MARK_HEIGHT,
                               m_cColors[BARMARK_DIM_LINE].GetARGB());
  }
  m_bDirty = false;
  return false;
}

// FUNCTION: AOA_2_8_0 0x42A930
// ?DrawContent@CBarDividerLevel@@UAE_NXZ
bool CBarDividerLevel::DrawContent() {
  if (!m_bDirty) return false;
  int iX = m_rcFrame.left + m_iOffX;
  if (iX <= m_pcParent->m_rcClient.right && iX >= m_pcParent->m_rcClient.left)
    m_pcSurface->DrawVLineRGBA(
        iX, m_rcFrame.top + LEVEL_MARK_TOP,
        m_rcClient.bottom - m_rcClient.top - LEVEL_MARK_SPACE,
        m_cColors[LEVELMARK_LINE].GetARGB());
  m_bDirty = false;
  return false;
}

// FUNCTION: AOA_2_8_0 0x42A9C0
// ?DrawContent@CBarDividerMin@@UAE_NXZ
bool CBarDividerMin::DrawContent() {
  if (!m_bDirty) return false;
  int iX = m_rcFrame.left + m_iOffX;
  int iY = m_rcFrame.top + LIMIT_MARK_TOP;
  if (m_rcWin.left + m_iOffX < 1) iX++;
  iX--;
  if (iX <= m_pcParent->m_rcClient.right && iX >= m_pcParent->m_rcClient.left)
    m_pcSurface->DrawVLineRGBA(iX, iY + 1, SYSBAR_MARK_HEIGHT,
                               m_cColors[LIMITMARK_NEAR].GetARGB());
  iX--;
  if (iX <= m_pcParent->m_rcClient.right && iX >= m_pcParent->m_rcClient.left)
    m_pcSurface->DrawVLineRGBA(iX, iY + 1, SYSBAR_MARK_HEIGHT,
                               m_cColors[LIMITMARK_FAR].GetARGB());
  if (iX <= m_pcParent->m_rcClient.right && iX >= m_pcParent->m_rcClient.left) {
    m_pcSurface->DrawPixelRGBA(iX, iY + 2,
                               m_cColors[LIMITMARK_NOTCHES].GetARGB());
    m_pcSurface->DrawPixelRGBA(iX, iY + LOWER_NOTCH,
                               m_cColors[LIMITMARK_NOTCHES].GetARGB());
  }
  m_bDirty = false;
  return false;
}

// FUNCTION: AOA_2_8_0 0x42AB20
// ?DrawContent@CBarDividerMax@@UAE_NXZ
bool CBarDividerMax::DrawContent() {
  if (!m_bDirty) return false;
  int iX = m_rcFrame.left + m_iOffX + 1;
  int iY = m_rcFrame.top + LIMIT_MARK_TOP;
  if (iX < m_pcParent->m_rcClient.right && iX >= m_pcParent->m_rcClient.left) {
    m_pcSurface->DrawVLineRGBA(iX, iY + 1, SYSBAR_MARK_HEIGHT,
                               m_cColors[LIMITMARK_NEAR].GetARGB());
    iX++;
    m_pcSurface->DrawVLineRGBA(iX, iY + 1, SYSBAR_MARK_HEIGHT,
                               m_cColors[LIMITMARK_FAR].GetARGB());
  }
  m_bDirty = false;
  return false;
}
