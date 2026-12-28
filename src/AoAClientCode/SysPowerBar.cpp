#line 2 "D:\\dv\\aoa\\src\\AoAClientCode\\SysPowerBar.cpp"
#if AOA_VERSION >= AOA_2_9_2
#line 2 "C:\\dv\\aoa\\src\\AoAClientCode\\SysPowerBar.cpp"
#endif
// AoAClientCode\SysPowerBar.cpp: the power bar of the systems window.
#include "SysPowerBar.hpp"
#include "ShipSysMgrWin.hpp"
#include "Str.hpp"
#include "WinTypes.hpp"

#define POWERBAR_START_RANGE 50.0f
#define POWERBAR_SIDE_BORDER 11
#define POWERBAR_TOP_BORDER 2
#define GROUND_SIDES 7  // the ground reaches that far into the border
#define INNER_FRAME_SIDES 9
#define INNER_FRAME_TOP 3
#define MARK_NAME_LEN 32u
#define POWERBAR_ARROW_WIDTH 5
#define POWERBAR_ARROW_HEIGHT 4
#define END_MARK_WIDTH 3
#define POWERBAR_GROUND_COLOR 0x0Au, 0x0Au, 0x0Au
#define POWERBAR_FRAME_COLOR 0x3Fu, 0x37u, 0x2Fu
#define SIDES_COLOR 0x43u, 0x4Du, 0x5Cu
#define POWERBAR_UNUSED_COLOR 0x00u, 0x5Au, 0x5Au
#define NO_PLACE_BYTE 0xFFu  // every place is -1

// FUNCTION: AOA_2_8_0 0x430CF0
// ??0CSysPowerBar@@QAE@XZ
CSysPowerBar::CSysPowerBar() {
  m_fVisMin = 0;
  m_fVisMax = 0;
  SetDrag(false, false);
  m_uDivWidth = BAR_MARK_WIDTH;
  SetBorder(POWERBAR_SIDE_BORDER, POWERBAR_TOP_BORDER, &SGfxColor(0u, 0u, 0u));
  m_cColors.Set(POWERBAR_COLORS, NULL);
  m_cColors[POWERBAR_GROUND].SetRGB(POWERBAR_GROUND_COLOR);
  m_cColors[POWERBAR_FRAME].SetRGB(POWERBAR_FRAME_COLOR);
  m_cColors[POWERBAR_FRAME_INNER].SetRGB(POWERBAR_INNER_COLOR);
  m_cColors[POWERBAR_SIDES].SetRGB(SIDES_COLOR);
  m_cColors[POWERBAR_UNUSED].SetRGB(POWERBAR_UNUSED_COLOR);
}

// Creates the marks of the bar; the shown range and its two ends can be
// dragged.
// FUNCTION: AOA_2_8_0 0x430E30
// ?InitDividers@CSysPowerBar@@UAEXXZ
void CSysPowerBar::InitDividers() {
  m_cDividerList.Set(ceNumVis, NULL);
  m_cDividerList.SetBytes();
  m_cPos.Set(ceNumVis, NULL);
  m_cPos.SetBytes(NO_PLACE_BYTE);
  CStr cName(MARK_NAME_LEN);
  for (int i = 0; i < ceNumVis; i++) {
    CBarDivider* pcDivider;
    switch (i) {
      case ceVisMost:
        pcDivider = new CPowerDividerMost;
        AddDivider(pcDivider);
        break;
      case ceVisUsed:
        pcDivider = new CPowerDividerUsed;
        AddDivider(pcDivider);
        break;
      case ceVisWant:
        pcDivider = new CPowerDividerWant;
        AddDivider(pcDivider);
        break;
      case ceVisMin:
        pcDivider = new CPowerDividerVisMin;
        AddDivider(pcDivider);
        break;
      case ceVisMax:
        pcDivider = new CPowerDividerVisMax;
        AddDivider(pcDivider);
        break;
      case ceVisRange:
        pcDivider = new CPowerDividerRange;
        AddDivider(pcDivider);
        break;
      default:
        pcDivider = AddDivider();
        break;
    }
    m_cDividerList[i] = pcDivider;
    pcDivider->SetSizable(true, false);
    AddChild(pcDivider, false);
    cName.Format("Power Div %d", i);
    pcDivider->SetText(cName);
    pcDivider->ClearBackColor();
    pcDivider->SetDrag(false, false);
    pcDivider->m_bCanFocus = false;
    pcDivider->SetLimitsX(0, BAR_MARK_MAX_X);
  }
  m_cDividerList[ceVisUsed]->SetOffset(BAR_MARK_WIDTH / 2u, 0);
  m_cDividerList[ceVisWant]->SetOffset(BAR_MARK_WIDTH / 2u, 0);
  m_cDividerList[ceVisMin]->SetOffset(BAR_MARK_WIDTH / 2u, 0);
  m_cDividerList[ceVisMin]->SetDrag(true, false);
  m_cDividerList[ceVisMin]->m_bCanFocus = true;
  m_cDividerList[ceVisRange]->SetOffset(0, 0);
  m_cDividerList[ceVisRange]->SetDrag(true, false);
  m_cDividerList[ceVisRange]->SetKeepIn(true, true);
  m_cDividerList[ceVisRange]->m_bCanFocus = true;
  m_cDividerList[ceVisMax]->SetOffset(BAR_MARK_WIDTH / 2u, 0);
  m_cDividerList[ceVisMax]->SetDrag(true, false);
  m_cDividerList[ceVisMax]->m_bCanFocus = true;
  SetPowerRange(0.0f, POWERBAR_START_RANGE);
  ((CShipSysMgrWin*)m_pcParent)->SetRange(m_fVisMin, m_fVisMax);
}

// FUNCTION: AOA_2_8_0 0x431440
// ?SetPowerRange@CSysPowerBar@@QAEXMM@Z
void CSysPowerBar::SetPowerRange(float fMin, float fMax) {
  bool bMoved = false;
  m_fVisMin = fMin;
  m_fVisMax = fMax;
  int iPos = ToPos(m_fVisMax);
  if (m_cPos[ceVisMax] != iPos) {
    m_cDividerList[ceVisMax]->SetWinPos(iPos, 0, true);
    m_cDividerList[ceVisMin]->SetMaxX(iPos - (int)BAR_MARK_WIDTH);
    bMoved = true;
  }
  iPos = ToPos(m_fVisMin);
  if (m_cPos[ceVisMin] != iPos) {
    m_cDividerList[ceVisMin]->SetWinPos(iPos, 0, true);
    m_cDividerList[ceVisMax]->SetMinX(iPos + (int)BAR_MARK_WIDTH);
    bMoved = true;
  }
  if (bMoved) {
    m_cDividerList[ceVisRange]->SetWinPos(m_cPos[ceVisMin], 0, true);
    m_cDividerList[ceVisRange]->SetSize(
        m_cPos[ceVisMax] - m_cPos[ceVisMin] + 1,
        m_cDividerList[ceVisRange]->m_rcWin.GetHeight(), true);
  }
  ((CShipSysMgrWin*)m_pcParent)->SetRange(m_fVisMin, m_fVisMax);
}

// Moves the marks to the new values and to the range that is shown.
// FUNCTION: AOA_2_8_0 0x4315C0
// ?OnState@CSysPowerBar@@UAEXPAUSShipSystemState@@@Z
void CSysPowerBar::OnState(SShipSystemState* psState) {
  if (!m_pcSurface) return;
  int iPos = ToPos(psState->m_fMaxChargePerSec);
  if (m_cPos[ceVisMost] != iPos) {
    SetRange(0, psState->m_fMaxChargePerSec);
    m_cDividerList[ceVisMax]->SetLimitsX(0, iPos);
    m_cDividerList[ceVisRange]->SetLimitsX(0, iPos);
    m_cDividerList[ceVisMost]->SetWinPos(iPos, 0, true);
    m_cPos[ceVisMost] = iPos;
  }
  iPos = ToPos(psState->m_fDesiredCharge);
  if (m_cPos[ceVisWant] != iPos) {
    m_cDividerList[ceVisWant]->SetWinPos(iPos, 0, true);
    m_cPos[ceVisWant] = iPos;
  }
  iPos = ToPos(psState->m_fBaseCharge);
  if (m_cPos[ceVisUsed] != iPos) {
    m_cDividerList[ceVisUsed]->SetWinPos(iPos, 0, true);
    m_cPos[ceVisUsed] = iPos;
  }
  bool bMoved = false;
  iPos = ToPos(m_fVisMax);
  if (m_cPos[ceVisMax] != iPos) {
    m_cDividerList[ceVisMax]->SetWinPos(iPos, 0, true);
    m_cPos[ceVisMax] = iPos;
    m_cDividerList[ceVisMin]->SetMaxX(iPos - (int)BAR_MARK_WIDTH);
    bMoved = true;
  }
  iPos = ToPos(m_fVisMin);
  if (m_cPos[ceVisMin] != iPos) {
    m_cDividerList[ceVisMin]->SetWinPos(iPos, 0, true);
    m_cPos[ceVisMin] = iPos;
    bMoved = true;
    m_cDividerList[ceVisMax]->SetMinX(iPos + (int)BAR_MARK_WIDTH);
  }
  if (bMoved) {
    m_cDividerList[ceVisRange]->SetWinPos(m_cPos[ceVisMin], 0, true);
    m_cDividerList[ceVisRange]->SetSize(
        m_cPos[ceVisMax] - m_cPos[ceVisMin] + 1,
        m_cDividerList[ceVisRange]->m_rcWin.GetHeight(), true);
  }
  m_sState = *psState;
}

// FUNCTION: AOA_2_8_0 0x431820
// ?OnChildMoved@CSysPowerBar@@UAEXPAVCGfxWinBase@@HH@Z
void CSysPowerBar::OnChildMoved(CGfxWinBase* pcChild, int iX, int iY) {
  if (!iX || !pcChild) return;
  if (pcChild == m_cDividerList[ceVisRange]) {
#line 442
    AOA_ASSERT(m_cDividerList[ceVisMin] && m_cDividerList[ceVisMax]);
    m_cDividerList[ceVisMin]->MoveBy(iX, 0, false);
    m_cDividerList[ceVisMax]->MoveBy(iX, 0, false);
  } else if (pcChild == m_cDividerList[ceVisMin]) {
    m_fVisMin = ToValue(m_cDividerList[ceVisMin]->GetX());
    ((CShipSysMgrWin*)m_pcParent)->SetRange(m_fVisMin, m_fVisMax);
  } else if (pcChild == m_cDividerList[ceVisMax]) {
    m_fVisMax = ToValue(m_cDividerList[ceVisMax]->GetX());
    ((CShipSysMgrWin*)m_pcParent)->SetRange(m_fVisMin, m_fVisMax);
  } else {
    g_cLog.Printf("[%s] Unregistered moved [0x%x] [%s]  (%d, %d)",
                  m_cText.Str(), pcChild, pcChild->m_cText.Str(), iX, iY);
#line 464
    AOA_ASSERT(0);
  }
}

// FUNCTION: AOA_2_8_0 0x431A80
// ?SetSize@CSysPowerBar@@UAE_NHH_N@Z
bool CSysPowerBar::SetSize(int iWidth, int iHeight, bool bForce) {
  if (!CGfxWinBase::SetSize(iWidth, iHeight, bForce)) return false;
  for (unsigned int i = 0u; i < m_cDividerList.GetCount(); i++) {
    CGfxWinBase* pcDivider = m_cDividerList[i];
    if (i == ceVisRange)
      pcDivider->SetSize(pcDivider->m_rcWin.GetWidth(), InnerHeight(), true);
    else
      pcDivider->SetSize(m_uDivWidth, InnerHeight(), true);
  }
  SShipSystemState sState;
  if (GetLinkToBase()) GetLinkToBase()->GetState(&sState);
  OnState(&sState);
  return true;
}

// FUNCTION: AOA_2_8_0 0x431B50
// ?DrawBackground@CSysPowerBar@@UAE_NXZ
bool CSysPowerBar::DrawBackground() {
  SRect sBack = m_rcClient;
  sBack.left -= GROUND_SIDES;
  sBack.right += GROUND_SIDES;
  m_pcSurface->FillRGBA(&sBack, m_cColors[POWERBAR_GROUND].GetARGB());
  if (m_sBorder.m_bOn) {
    // two frames with their corners cut off
    SRect sFrame = m_rcFrame;
    sFrame.left++;
    sFrame.right--;
    int iHeight = sFrame.GetHeight();
    int iWidth;
    m_pcSurface->DrawVLineRGBA(sFrame.left, sFrame.top + 1, iHeight - 2,
                               m_cColors[POWERBAR_FRAME].GetARGB());
    m_pcSurface->DrawVLineRGBA(sFrame.left + 1, sFrame.top, iHeight,
                               m_cColors[POWERBAR_FRAME].GetARGB());
    m_pcSurface->DrawPixelRGBA(sFrame.left + 2, sFrame.top + 1,
                               m_cColors[POWERBAR_FRAME].GetARGB());
    m_pcSurface->DrawPixelRGBA(sFrame.left + 2, sFrame.bottom - 1,
                               m_cColors[POWERBAR_FRAME].GetARGB());
    m_pcSurface->DrawVLineRGBA(sFrame.right, sFrame.top + 1, iHeight - 2,
                               m_cColors[POWERBAR_FRAME].GetARGB());
    m_pcSurface->DrawVLineRGBA(sFrame.right - 1, sFrame.top, iHeight,
                               m_cColors[POWERBAR_FRAME].GetARGB());
    m_pcSurface->DrawPixelRGBA(sFrame.right - 2, sFrame.top + 1,
                               m_cColors[POWERBAR_FRAME].GetARGB());
    m_pcSurface->DrawPixelRGBA(sFrame.right - 2, sFrame.bottom - 1,
                               m_cColors[POWERBAR_FRAME].GetARGB());
    iWidth = sFrame.GetWidth();
    m_pcSurface->DrawHLineRGBA(sFrame.left + 2, sFrame.top, iWidth - 4,
                               m_cColors[POWERBAR_FRAME].GetARGB());
    m_pcSurface->DrawHLineRGBA(sFrame.left + 2, sFrame.bottom, iWidth - 4,
                               m_cColors[POWERBAR_FRAME].GetARGB());
    sFrame = m_rcFrame;
    sFrame.left += INNER_FRAME_SIDES;
    sFrame.top += INNER_FRAME_TOP;
    sFrame.right -= INNER_FRAME_SIDES;
    sFrame.bottom -= INNER_FRAME_TOP;
    iHeight = sFrame.GetHeight();
    m_pcSurface->DrawVLineRGBA(sFrame.left, sFrame.top + 1, iHeight - 2,
                               m_cColors[POWERBAR_FRAME_INNER].GetARGB());
    m_pcSurface->DrawVLineRGBA(sFrame.left + 1, sFrame.top, iHeight,
                               m_cColors[POWERBAR_FRAME_INNER].GetARGB());
    m_pcSurface->DrawPixelRGBA(sFrame.left + 2, sFrame.top + 1,
                               m_cColors[POWERBAR_FRAME_INNER].GetARGB());
    m_pcSurface->DrawPixelRGBA(sFrame.left + 2, sFrame.bottom - 1,
                               m_cColors[POWERBAR_FRAME_INNER].GetARGB());
    m_pcSurface->DrawVLineRGBA(sFrame.right, sFrame.top + 1, iHeight - 2,
                               m_cColors[POWERBAR_FRAME_INNER].GetARGB());
    m_pcSurface->DrawVLineRGBA(sFrame.right - 1, sFrame.top, iHeight,
                               m_cColors[POWERBAR_FRAME_INNER].GetARGB());
    m_pcSurface->DrawPixelRGBA(sFrame.right - 2, sFrame.top + 1,
                               m_cColors[POWERBAR_FRAME_INNER].GetARGB());
    m_pcSurface->DrawPixelRGBA(sFrame.right - 2, sFrame.bottom - 1,
                               m_cColors[POWERBAR_FRAME_INNER].GetARGB());
    iWidth = sFrame.GetWidth();
    m_pcSurface->DrawHLineRGBA(sFrame.left + 2, sFrame.top, iWidth - 4,
                               m_cColors[POWERBAR_FRAME_INNER].GetARGB());
    m_pcSurface->DrawHLineRGBA(sFrame.left + 2, sFrame.bottom, iWidth - 4,
                               m_cColors[POWERBAR_FRAME_INNER].GetARGB());
    iHeight = sFrame.bottom - sFrame.top - 3;
    m_pcSurface->DrawVLineRGBA(sFrame.left - 2, sFrame.top + 2, iHeight,
                               m_cColors[POWERBAR_SIDES].GetARGB());
    m_pcSurface->DrawVLineRGBA(sFrame.right + 2, sFrame.top + 2, iHeight,
                               m_cColors[POWERBAR_SIDES].GetARGB());
  }
  return true;
}

// FUNCTION: AOA_2_8_0 0x432230
// ?DrawContent@CSysPowerBar@@UAE_NXZ
bool CSysPowerBar::DrawContent() {
  if (m_bDirty) m_bDirty = false;
  return true;
}

// FUNCTION: AOA_2_8_0 0x432240
// ?DrawContent@CPowerDividerMost@@UAE_NXZ
bool CPowerDividerMost::DrawContent() {
  if (m_bDirty) m_bDirty = false;
  return false;
}

// FUNCTION: AOA_2_8_0 0x432250
// ?DrawContent@CPowerDividerUsed@@UAE_NXZ
bool CPowerDividerUsed::DrawContent() {
  if (!m_bDirty) return false;
  SRect rc;
  rc = SRect(m_rcFrame.left + m_iOffX - POWERBAR_ARROW_WIDTH / 2,
             m_rcFrame.bottom - POWERBAR_ARROW_HEIGHT + 1,
             m_rcFrame.left + m_iOffX - POWERBAR_ARROW_WIDTH / 2,
             m_rcFrame.bottom - POWERBAR_ARROW_HEIGHT + 1);
  rc.SetHeight(POWERBAR_ARROW_HEIGHT);
  if (rc.right + 1 <= m_pcParent->m_rcClient.right &&
      rc.left >= m_pcParent->m_rcClient.left) {
    m_pcSurface->DrawHLineRGBA(rc.left, rc.bottom, POWERBAR_ARROW_WIDTH,
                               m_cColors[ARROWMARK_BASE].GetARGB());
    m_pcSurface->DrawHLineRGBA(rc.left + 1, rc.bottom - 1,
                               POWERBAR_ARROW_WIDTH - 2,
                               m_cColors[ARROWMARK_LOWER].GetARGB());
    m_pcSurface->DrawHLineRGBA(rc.left + 1, rc.bottom - 2,
                               POWERBAR_ARROW_WIDTH - 2,
                               m_cColors[ARROWMARK_MIDDLE].GetARGB());
    m_pcSurface->DrawVLineRGBA(rc.left + 2, rc.top, 2,
                               m_cColors[ARROWMARK_TIP].GetARGB());
  }
  m_bDirty = false;
  return false;
}

// FUNCTION: AOA_2_8_0 0x4323A0
// ?DrawContent@CPowerDividerWant@@UAE_NXZ
bool CPowerDividerWant::DrawContent() {
  if (!m_bDirty) return false;
  int iX = m_rcFrame.left + m_iOffX - POWERBAR_ARROW_WIDTH / 2;
  int iY = m_rcFrame.top;
  m_pcSurface->DrawHLineRGBA(iX, iY, POWERBAR_ARROW_WIDTH,
                             m_cColors[ARROWMARK_BASE].GetARGB());
  m_pcSurface->DrawHLineRGBA(iX + 1, iY + 1, POWERBAR_ARROW_WIDTH - 2,
                             m_cColors[ARROWMARK_LOWER].GetARGB());
  m_pcSurface->DrawHLineRGBA(iX + 1, iY + 2, POWERBAR_ARROW_WIDTH - 2,
                             m_cColors[ARROWMARK_MIDDLE].GetARGB());
  m_pcSurface->DrawVLineRGBA(iX + 2, iY + 2, 2,
                             m_cColors[ARROWMARK_TIP].GetARGB());
  m_bDirty = false;
  return false;
}

// FUNCTION: AOA_2_8_0 0x4324C0
// ?DrawContent@CPowerDividerVisMin@@UAE_NXZ
bool CPowerDividerVisMin::DrawContent() {
  if (!m_bDirty) return false;
  int iX = m_rcFrame.left + m_iOffX;
  m_pcSurface->DrawHLineRGBA(iX - 1, m_rcFrame.top, END_MARK_WIDTH,
                             m_cColors[ENDMARK_EDGE].GetARGB());
  m_pcSurface->DrawHLineRGBA(iX - 1, m_rcFrame.bottom, END_MARK_WIDTH,
                             m_cColors[ENDMARK_EDGE].GetARGB());
  m_pcSurface->DrawPixelRGBA(iX, m_rcFrame.top + 1,
                             m_cColors[ENDMARK_LIGHT].GetARGB());
  m_pcSurface->DrawPixelRGBA(iX + 1, m_rcFrame.top + 2,
                             m_cColors[ENDMARK_LIGHT].GetARGB());
  m_pcSurface->DrawPixelRGBA(iX, m_rcFrame.top + 2,
                             m_cColors[ENDMARK_CORE].GetARGB());
  m_pcSurface->DrawPixelRGBA(iX + 1, m_rcFrame.top + 1,
                             m_cColors[ENDMARK_DARK].GetARGB());
  m_pcSurface->DrawPixelRGBA(iX, m_rcFrame.bottom - 1,
                             m_cColors[ENDMARK_LIGHT].GetARGB());
  m_pcSurface->DrawPixelRGBA(iX + 1, m_rcFrame.bottom - 2,
                             m_cColors[ENDMARK_LIGHT].GetARGB());
  m_pcSurface->DrawPixelRGBA(iX, m_rcFrame.bottom - 2,
                             m_cColors[ENDMARK_CORE].GetARGB());
  m_pcSurface->DrawPixelRGBA(iX + 1, m_rcFrame.bottom - 1,
                             m_cColors[ENDMARK_DARK].GetARGB());
  m_bDirty = false;
  return false;
}

// FUNCTION: AOA_2_8_0 0x432740
// ?DrawContent@CPowerDividerVisMax@@UAE_NXZ
bool CPowerDividerVisMax::DrawContent() {
  if (!m_bDirty) return false;
  int iX = m_rcFrame.left + m_iOffX;
  int iLen = END_MARK_WIDTH;
  m_pcSurface->DrawHLineRGBA(iX + 2 - iLen, m_rcFrame.top, iLen,
                             m_cColors[ENDMARK_EDGE].GetARGB());
  m_pcSurface->DrawHLineRGBA(iX + 2 - iLen, m_rcFrame.bottom, iLen,
                             m_cColors[ENDMARK_EDGE].GetARGB());
  m_pcSurface->DrawPixelRGBA(iX, m_rcFrame.top + 1,
                             m_cColors[ENDMARK_DARK].GetARGB());
  m_pcSurface->DrawPixelRGBA(iX - 1, m_rcFrame.top + 2,
                             m_cColors[ENDMARK_LIGHT].GetARGB());
  m_pcSurface->DrawPixelRGBA(iX, m_rcFrame.top + 2,
                             m_cColors[ENDMARK_CORE].GetARGB());
  m_pcSurface->DrawPixelRGBA(iX - 1, m_rcFrame.top + 1,
                             m_cColors[ENDMARK_DARK].GetARGB());
  m_pcSurface->DrawPixelRGBA(iX, m_rcFrame.bottom - 1,
                             m_cColors[ENDMARK_DARK].GetARGB());
  m_pcSurface->DrawPixelRGBA(iX - 1, m_rcFrame.bottom - 2,
                             m_cColors[ENDMARK_LIGHT].GetARGB());
  m_pcSurface->DrawPixelRGBA(iX, m_rcFrame.bottom - 2,
                             m_cColors[ENDMARK_CORE].GetARGB());
  m_pcSurface->DrawPixelRGBA(iX - 1, m_rcFrame.bottom - 1,
                             m_cColors[ENDMARK_DARK].GetARGB());
  m_bDirty = false;
  return false;
}

// FUNCTION: AOA_2_8_0 0x4329C0
// ?DrawContent@CPowerDividerRange@@UAE_NXZ
bool CPowerDividerRange::DrawContent() {
  if (!m_bDirty) return false;
  int iX = m_rcFrame.left + m_iOffX;
  int iWidth = m_rcFrame.GetWidth() - 4;
  m_pcSurface->DrawHLineRGBA(iX + 2, m_rcFrame.top, iWidth,
                             m_cColors[RANGEMARK_EDGE].GetARGB());
  m_pcSurface->DrawHLineRGBA(iX + 2, m_rcFrame.top + 1, iWidth,
                             m_cColors[RANGEMARK_LINE].GetARGB());
  m_pcSurface->DrawHLineRGBA(iX + 2, m_rcFrame.bottom - 1, iWidth,
                             m_cColors[RANGEMARK_LINE].GetARGB());
  m_pcSurface->DrawHLineRGBA(iX + 2, m_rcFrame.bottom, iWidth,
                             m_cColors[RANGEMARK_EDGE].GetARGB());
  m_bDirty = false;
  return false;
}

// Compiled from the headers in this file.
// SYNTHETIC: AOA_2_8_0 0x430E00
// ??_GCSysPowerBar@@UAEPAXI@Z
// SYNTHETIC: AOA_2_8_0 0x431410
// ??_GCPowerDividerMost@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x431430
// ??1CPowerDividerMost@@UAE@XZ

// emitted here from headers
// SYNTHETIC: AOA_2_8_0 0x432AE0
// ??_ECSysPowerBar@@WBCM@AEPAXI@Z
// FUNCTION: AOA_2_8_0 0x430E20
// ??1CSysPowerBar@@UAE@XZ
