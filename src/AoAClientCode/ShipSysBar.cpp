// AoAClientCode\ShipSysBar.cpp: a bar for one ship system, with the markers
// that the player drags. Placeholder names.
// clang-format off: the order decides how VC6 compiles the file (docs/pch.md)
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
#line 200 "D:\\dv\\aoa\\src\\AoAClientCode\\ShipSysBar.cpp"

// FUNCTION: AOA_2_8_0 0x4284E0
// ??0CShipSysBar@@QAE@XZ
CShipSysBar::CShipSysBar() : m_cPos(true) { Setup(); }

// FUNCTION: AOA_2_8_0 0x4285F0
// ??0CShipSysBar@@QAE@ABVCStr@@PAVCShipSystem@@@Z
CShipSysBar::CShipSysBar(const CStr& rcName, CShipSystem* pcSystem)
    : m_cPos(true) {
  Setup();
  m_cText.Set(rcName.Str());
  CShipSysView::SetLinker(pcSystem, 0);
}

// FUNCTION: AOA_2_8_0 0x4287C0
// ?Setup@CShipSysBar@@QAEXXZ
void CShipSysBar::Setup() {
  m_fMin = 0;
  m_fMax = 100.0f;
  memset(&m_sState, 0, sizeof(m_sState));
  SetSizable(true, false);
  m_uDivWidth = 5;
  SetOffset(2, 0);
  SetBorder(4, 1, NULL);
  m_cColors.Set(17, NULL);
  m_cColors[SYSBAR_GROUND].SetRGB(0x0A, 0x0A, 0x0A);
  m_cColors[SYSBAR_FRAME].SetRGB(0x38, 0x35, 0x29);
  m_cColors[2].SetRGB(0x43, 0x4D, 0x5C);
  m_cColors[3].SetRGB(0x98, 0x90, 0x6F);
  m_cColors[SYSBAR_LEVEL_LEFT].SetRGB(0x0A, 0x0A, 0x0A);
  m_cColors[SYSBAR_LEVEL_RIGHT].SetRGB(0x8E, 0x72, 0x12);
  m_cColors[SYSBAR_OVER_LEFT].SetRGB(0x8E, 0x72, 0x12);
  m_cColors[SYSBAR_OVER_RIGHT].SetRGB(0x46, 0x32, 0x27);
  m_cColors[SYSBAR_GROOVE].SetRGB(0x48, 0x3A, 0x09);
  m_cColors[9].SetRGB(0xA0, 0x17, 0x0D);
  m_cColors[SYSBAR_LEVEL_EDGE].SetRGB(0x34, 0x36, 0x4A);
  m_cColors[SYSBAR_WANTED].SetRGB(0x47, 0x38, 0x2A);
  m_cColors[SYSBAR_SPARE].SetRGB(0x35, 0x2A, 0x1F);
  m_cColors[SYSBAR_POWER].SetRGB(0x38, 0x38, 0x38);
  m_cColors[14].SetRGB(0xFF, 0xCF, 0x22);
  m_cColors[15].SetRGB(0x41, 0xE7, 0x0D);
  m_cColors[16].SetRGB(0x00, 0x5A, 0x5A);
}

// Compiled from the headers in this file.
// SYNTHETIC: AOA_2_8_0 0x4285D0
// ??_GCShipSysBar@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x428980
// ??1CShipSysBar@@UAE@XZ
CShipSysBar::~CShipSysBar() {}

// FUNCTION: AOA_2_8_0 0x428B10
// ?InitDividers@CShipSysBar@@UAEXXZ
void CShipSysBar::InitDividers() {
  m_cDividerList.Set(ceNumDivs, NULL);
  m_cPos.Set(ceNumDivs, NULL);
  m_cPos.SetBytes();
  CStr cName(32);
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
    pcDivider->SetLimitsX(0, 1000);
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

// FUNCTION: AOA_2_8_0 0x4292E0
// ?OnState@CShipSysBar@@UAEXPAUSShipSystemState@@@Z
void CShipSysBar::OnState(SShipSystemState* psState) {
  if (!m_bVisible) return;
  int iPos = ToPos(psState->m_fCapacity);
  if (m_cPos[ceDivMax] != iPos) {
    m_cDividerList[ceDivMax]->SetScreenPos(iPos, 0, true);
    m_cPos[ceDivMax] = iPos;
    m_cDividerList[ceDivWant]->SetMaxX(iPos);
    m_cDividerList[ceDivLevel]->SetMaxX(iPos);
  }
  // what the power bar still has to give limits the power for this one
  float fSpare =
      m_pcPowerBar->m_sState.m_fMaxRate - m_pcPowerBar->m_sState.m_fDrawnPower;
  if (fSpare < 0) fSpare = 0;
  float fMore = psState->m_fDrawnPower - m_sState.m_fDrawnPower;
  if (fMore > fSpare) fMore = fSpare;
  psState->m_fDrawnPower = fMore + m_sState.m_fDrawnPower;
  float fLimit = psState->m_fDrawnPower + fSpare;
  if (fLimit > psState->m_fCapacity) fLimit = psState->m_fCapacity;
  m_cDividerList[ceDivPower]->SetMaxX(ToPos(fLimit));

  iPos = ToPos(psState->m_fMinPower);
  if (m_cPos[ceDivMin] != iPos) {
    m_cDividerList[ceDivMin]->SetScreenPos(iPos, 0, true);
    m_cPos[ceDivMin] = iPos;
    m_cDividerList[ceDivPower]->SetMinX(iPos);
    m_cDividerList[ceDivWant]->SetMinX(iPos);
  }

  int iWant = -1;
  bool bRedrawWant = true;
  iPos = ToPos(psState->m_fWantedPower);
  if (m_cPos[ceDivWant] != iPos) {
    iWant = iPos;
    m_cPos[ceDivWant] = iPos;
  }
  bool bRedraw = true;
  iPos = ToPos(psState->m_fDrawnPower);
  if (iWant >= 0 && m_cPos[ceDivWant] < iPos) {
    iPos = m_cPos[ceDivWant];
    bRedraw = false;
  }
  if (m_cPos[ceDivPower] != iPos) {
    m_cDividerList[ceDivPower]->SetScreenPos(iPos, 0, bRedraw);
    m_cPos[ceDivPower] = iPos;
  }
  if (iWant < 0 && m_cPos[ceDivWant] < iPos) {
    iWant = iPos;
    bRedrawWant = false;
  }
  if (iWant >= 0)
    m_cDividerList[ceDivWant]->SetScreenPos(iWant, 0, bRedrawWant);

  iPos = ToPos(psState->m_fEnergy);
  if (m_cPos[ceDivLevel] != iPos) {
    m_cPos[ceDivLevel] = iPos;
    m_cDividerList[ceDivLevel]->SetScreenPos(iPos, 0, true);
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
  m_pcSurface->BlendRect(&m_rcClient, m_cColors[SYSBAR_GROUND].GetARGB());
  return true;
}

// FUNCTION: AOA_2_8_0 0x4298F0
// ?ClearDirty@CShipSysBar@@UAE_NXZ
bool CShipSysBar::ClearDirty() {
  if (m_bDirty) {
    SRect sRect(0, 0, 0, 0);
    // the dark part below the least value
    int iX = m_rcClient.left;
    int iY = m_rcClient.top + 2;
    int iLen = m_cPos[ceDivMin];
    if (ClipLine(iX, iLen)) {
      m_pcSurface->DrawHLineRGBA(iX, iY, iLen,
                                 m_cColors.m_pacList[SYSBAR_GROOVE].GetARGB());
      m_pcSurface->DrawHLineRGBA(iX, iY + 1, iLen,
                                 m_cColors[SYSBAR_GROOVE].GetARGB());
      iY = m_rcClient.bottom - 3;
      m_pcSurface->DrawHLineRGBA(iX, iY, iLen,
                                 m_cColors[SYSBAR_GROOVE].GetARGB());
      m_pcSurface->DrawHLineRGBA(iX, iY - 1, iLen,
                                 m_cColors[SYSBAR_GROOVE].GetARGB());
      m_pcSurface->DrawHLineRGBA(iX, iY - 2, iLen,
                                 m_cColors[SYSBAR_GROOVE].GetARGB());
    }
    iY = m_rcClient.top + 2;
    int iHeight = InnerHeight() - 10;
    if (IsInside(iX)) {
      m_pcSurface->DrawVLineRGBA(iX, iY + 2, iHeight,
                                 m_cColors[SYSBAR_GROOVE].GetARGB());
      iX++;
      m_pcSurface->DrawVLineRGBA(iX, iY + 2, iHeight,
                                 m_cColors[SYSBAR_GROOVE].GetARGB());
    }

    // from the least value to the power it gets
    iX = m_cPos[ceDivMin] + m_rcClient.left;
    sRect.SetPos(iX, m_rcClient.top + 2);
    sRect.SetSize(m_cPos[ceDivPower] - m_cPos[ceDivMin], iHeight + 4);
    if (ClipRect(&sRect))
      m_pcSurface->BlendRect(&sRect, m_cColors[SYSBAR_POWER].GetARGB());
    iY = m_rcClient.top + 3;
    iLen = m_cPos[ceDivPower] - m_cPos[ceDivMin];
    if (ClipLine(iX, iLen)) {
      m_pcSurface->DrawHLineRGBA(iX, iY, iLen,
                                 m_cColors[SYSBAR_GROOVE].GetARGB());
      m_pcSurface->DrawHLineRGBA(iX, m_rcClient.bottom - 5, iLen,
                                 m_cColors[SYSBAR_GROOVE].GetARGB());
    }

    // from there to the power that is wanted, to the most and to the end
    iHeight = InnerHeight() - 6;
    iY = m_rcClient.top + 2;
    sRect.SetPos(m_cPos[ceDivPower] + m_rcClient.left, iY);
    sRect.SetSize(m_cPos[ceDivWant] - m_cPos[ceDivPower], iHeight);
    if (ClipRect(&sRect))
      m_pcSurface->BlendRect(&sRect, m_cColors[SYSBAR_WANTED].GetARGB());
    sRect.SetPos(m_cPos[ceDivWant] + m_rcClient.left, iY);
    sRect.SetSize(m_cPos[ceDivMax] - m_cPos[ceDivWant] + 3, iHeight);
    if (ClipRect(&sRect))
      m_pcSurface->BlendRect(&sRect, m_cColors[SYSBAR_SPARE].GetARGB());
    sRect.SetPos(m_cPos[ceDivMax] + m_rcClient.left + 2, m_rcClient.top);
    sRect.SetSize(m_rcClient.right - m_cPos[ceDivMax] - 1, InnerHeight());
    if (ClipRect(&sRect))
      m_pcSurface->BlendRect(&sRect, m_cColors[SYSBAR_GROUND].GetARGB());

    // the level
    iY++;
    iX = m_cPos[ceDivPower] + m_rcClient.left;
    iLen = m_cPos[ceDivLevel] - m_cPos[ceDivPower];
    if (ClipLine(iX, iLen) && iLen > 0) {
      m_pcSurface->DrawHLineRGBA(iX, iY, iLen,
                                 m_cColors[SYSBAR_LEVEL_EDGE].GetARGB());
      m_pcSurface->DrawHLineRGBA(iX, m_rcFrame.bottom - 6, iLen,
                                 m_cColors[SYSBAR_LEVEL_EDGE].GetARGB());
    }
    iY++;
    iHeight = InnerHeight() - 10;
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
bool CShipSysBar::SetSize(int iWidth, int iHeight, bool bRedraw) {
  if (!CGfxWinBase::SetSize(iWidth, iHeight, bRedraw)) return false;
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
    if (fValue < m_sState.m_fMinPower) fValue = m_sState.m_fMinPower;
    GetLinkToBase()->m_fWantedPower = fValue;
  } else if (pcChild == m_cDividerList[ceDivPower]) {
    float fValue = ToValue(m_cDividerList[ceDivPower]->GetX());
    if (fValue < m_sState.m_fMinPower) fValue = m_sState.m_fMinPower;
    GetLinkToBase()->m_fDrawnPower = fValue;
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
  SetBackColor(SGfxColor(0, 0x5A, 0x5A));
  m_bRedrawOnFocus = false;
  m_bUnk4b6 = false;
  Show();
  SetKeepIn(false, true);
  m_bCanFocus = true;
}

CBarDivider::~CBarDivider() {}

bool CBarDivider::ClearDirty() { return CGfxWinBase::ClearDirty(); }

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
// ?ClearDirty@CBarDividerPower@@UAE_NXZ
bool CBarDividerPower::ClearDirty() {
  if (!m_bDirty) return false;
  int iY = m_rcFrame.top + 3;
  int iX = m_rcFrame.left + m_iOffX;
  if (m_rcWin.left + m_iOffX < 1) iX++;
  if (iX + 1 < m_pcParent->m_rcClient.right &&
      iX > m_pcParent->m_rcClient.left) {
    m_pcSurface->DrawHLineRGBA(iX - 1, iY, 3, m_cColors[1].GetARGB());
    m_pcSurface->DrawHLineRGBA(iX - 1, iY + 1, 3, m_cColors[1].GetARGB());
    int iBottom = m_rcFrame.bottom - 5;
    m_pcSurface->DrawHLineRGBA(iX - 1, iBottom - 1, 3, m_cColors[1].GetARGB());
    m_pcSurface->DrawHLineRGBA(iX - 1, iBottom, 3, m_cColors[1].GetARGB());
    m_pcSurface->DrawVLineRGBA(iX, iY, 7, m_cColors[0].GetARGB());
  }
  m_bDirty = false;
  return false;
}

// FUNCTION: AOA_2_8_0 0x42A790
// ?ClearDirty@CBarDividerWant@@UAE_NXZ
bool CBarDividerWant::ClearDirty() {
  if (!m_bDirty) return false;
  int iY = m_rcFrame.top + 3;
  int iX = m_rcFrame.left + m_iOffX;
  if (iX + 1 < m_pcParent->m_rcClient.right &&
      iX > m_pcParent->m_rcClient.left) {
    m_pcSurface->DrawHLineRGBA(iX - 1, iY, 3, m_cColors[3].GetARGB());
    m_pcSurface->DrawHLineRGBA(iX - 1, iY + 1, 3, m_cColors[3].GetARGB());
    int iBottom = m_rcFrame.bottom - 5;
    m_pcSurface->DrawHLineRGBA(iX - 1, iBottom - 1, 3, m_cColors[3].GetARGB());
    m_pcSurface->DrawHLineRGBA(iX - 1, iBottom, 3, m_cColors[3].GetARGB());
    m_pcSurface->DrawVLineRGBA(iX, iY, 7, m_cColors[2].GetARGB());
  }
  m_bDirty = false;
  return false;
}

// FUNCTION: AOA_2_8_0 0x42A930
// ?ClearDirty@CBarDividerLevel@@UAE_NXZ
bool CBarDividerLevel::ClearDirty() {
  if (!m_bDirty) return false;
  int iX = m_rcFrame.left + m_iOffX;
  if (iX <= m_pcParent->m_rcClient.right && iX >= m_pcParent->m_rcClient.left)
    m_pcSurface->DrawVLineRGBA(iX, m_rcFrame.top + 4,
                               m_rcClient.bottom - m_rcClient.top - 9,
                               m_cColors[0].GetARGB());
  m_bDirty = false;
  return false;
}

// FUNCTION: AOA_2_8_0 0x42A9C0
// ?ClearDirty@CBarDividerMin@@UAE_NXZ
bool CBarDividerMin::ClearDirty() {
  if (!m_bDirty) return false;
  int iX = m_rcFrame.left + m_iOffX;
  int iY = m_rcFrame.top + 2;
  if (m_rcWin.left + m_iOffX < 1) iX++;
  iX--;
  if (iX <= m_pcParent->m_rcClient.right && iX >= m_pcParent->m_rcClient.left)
    m_pcSurface->DrawVLineRGBA(iX, iY + 1, 7, m_cColors[0].GetARGB());
  iX--;
  if (iX <= m_pcParent->m_rcClient.right && iX >= m_pcParent->m_rcClient.left)
    m_pcSurface->DrawVLineRGBA(iX, iY + 1, 7, m_cColors[1].GetARGB());
  if (iX <= m_pcParent->m_rcClient.right && iX >= m_pcParent->m_rcClient.left) {
    m_pcSurface->DrawPixelRGBA(iX, iY + 2, m_cColors[2].GetARGB());
    m_pcSurface->DrawPixelRGBA(iX, iY + 6, m_cColors[2].GetARGB());
  }
  m_bDirty = false;
  return false;
}

// FUNCTION: AOA_2_8_0 0x42AB20
// ?ClearDirty@CBarDividerMax@@UAE_NXZ
bool CBarDividerMax::ClearDirty() {
  if (!m_bDirty) return false;
  int iX = m_rcFrame.left + m_iOffX + 1;
  int iY = m_rcFrame.top + 2;
  if (iX < m_pcParent->m_rcClient.right && iX >= m_pcParent->m_rcClient.left) {
    m_pcSurface->DrawVLineRGBA(iX, iY + 1, 7, m_cColors[0].GetARGB());
    iX++;
    m_pcSurface->DrawVLineRGBA(iX, iY + 1, 7, m_cColors[1].GetARGB());
  }
  m_bDirty = false;
  return false;
}
