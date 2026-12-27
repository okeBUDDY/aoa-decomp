#line 2 "D:\\dv\\aoa\\src\\AoAClientCode\\SysPowerBar.cpp"
// AoAClientCode\SysPowerBar.cpp: the power bar of the systems window.
// Placeholder names.
#include "SysPowerBar.hpp"
#include "ShipSysMgrWin.hpp"
#include "Str.hpp"
#include "WinTypes.hpp"

// FUNCTION: AOA_2_8_0 0x430CF0
// ??0CSysPowerBar@@QAE@XZ
CSysPowerBar::CSysPowerBar() {
  m_fVisMin = 0;
  m_fVisMax = 0;
  SetDrag(false, false);
  m_uDivWidth = 5;
  SetBorder(11, 2, &SGfxColor(0, 0, 0));
  m_cColors.Set(5, NULL);
  m_cColors[POWERBAR_GROUND].SetRGB(0x0A, 0x0A, 0x0A);
  m_cColors[POWERBAR_FRAME].SetRGB(0x3F, 0x37, 0x2F);
  m_cColors[POWERBAR_FRAME_INNER].SetRGB(0x35, 0x2F, 0x28);
  m_cColors[POWERBAR_SIDES].SetRGB(0x43, 0x4D, 0x5C);
  m_cColors[4].SetRGB(0x00, 0x5A, 0x5A);
}

// FUNCTION: AOA_2_8_0 0x430E30
// ?InitDividers@CSysPowerBar@@UAEXXZ
void CSysPowerBar::InitDividers() {
  m_cDividerList.Set(ceNumVis, NULL);
  m_cDividerList.SetBytes();
  m_cPos.Set(ceNumVis, NULL);
  m_cPos.SetBytes(0xFF);
  CStr cName(32);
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
    pcDivider->SetLimitsX(0, 1000);
  }
  m_cDividerList[ceVisUsed]->SetOffset(2, 0);
  m_cDividerList[ceVisWant]->SetOffset(2, 0);
  m_cDividerList[ceVisMin]->SetOffset(2, 0);
  m_cDividerList[ceVisMin]->SetDrag(true, false);
  m_cDividerList[ceVisMin]->m_bCanFocus = true;
  m_cDividerList[ceVisRange]->SetOffset(0, 0);
  m_cDividerList[ceVisRange]->SetDrag(true, false);
  m_cDividerList[ceVisRange]->SetKeepIn(true, true);
  m_cDividerList[ceVisRange]->m_bCanFocus = true;
  m_cDividerList[ceVisMax]->SetOffset(2, 0);
  m_cDividerList[ceVisMax]->SetDrag(true, false);
  m_cDividerList[ceVisMax]->m_bCanFocus = true;
  SetPowerRange(0.0f, 50.0f);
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
    m_cDividerList[ceVisMax]->SetScreenPos(iPos, 0, true);
    m_cDividerList[ceVisMin]->SetMaxX(iPos - 5);
    bMoved = true;
  }
  iPos = ToPos(m_fVisMin);
  if (m_cPos[ceVisMin] != iPos) {
    m_cDividerList[ceVisMin]->SetScreenPos(iPos, 0, true);
    m_cDividerList[ceVisMax]->SetMinX(iPos + 5);
    bMoved = true;
  }
  if (bMoved) {
    m_cDividerList[ceVisRange]->SetScreenPos(m_cPos[ceVisMin], 0, true);
    m_cDividerList[ceVisRange]->SetSize(
        m_cPos[ceVisMax] - m_cPos[ceVisMin] + 1,
        m_cDividerList[ceVisRange]->m_rcWin.GetHeight(), true);
  }
  ((CShipSysMgrWin*)m_pcParent)->SetRange(m_fVisMin, m_fVisMax);
}

// FUNCTION: AOA_2_8_0 0x4315C0
// ?OnState@CSysPowerBar@@UAEXPAUSShipSystemState@@@Z
void CSysPowerBar::OnState(SShipSystemState* psState) {
  if (!m_pcSurface) return;
  int iPos = ToPos(psState->m_fMaxRate);
  if (m_cPos[ceVisMost] != iPos) {
    SetLimits(0, psState->m_fMaxRate);
    m_cDividerList[ceVisMax]->SetLimitsX(0, iPos);
    m_cDividerList[ceVisRange]->SetLimitsX(0, iPos);
    m_cDividerList[ceVisMost]->SetScreenPos(iPos, 0, true);
    m_cPos[ceVisMost] = iPos;
  }
  iPos = ToPos(psState->m_fWantedPower);
  if (m_cPos[ceVisWant] != iPos) {
    m_cDividerList[ceVisWant]->SetScreenPos(iPos, 0, true);
    m_cPos[ceVisWant] = iPos;
  }
  iPos = ToPos(psState->m_fDrawnPower);
  if (m_cPos[ceVisUsed] != iPos) {
    m_cDividerList[ceVisUsed]->SetScreenPos(iPos, 0, true);
    m_cPos[ceVisUsed] = iPos;
  }
  bool bMoved = false;
  iPos = ToPos(m_fVisMax);
  if (m_cPos[ceVisMax] != iPos) {
    m_cDividerList[ceVisMax]->SetScreenPos(iPos, 0, true);
    m_cPos[ceVisMax] = iPos;
    m_cDividerList[ceVisMin]->SetMaxX(iPos - 5);
    bMoved = true;
  }
  iPos = ToPos(m_fVisMin);
  if (m_cPos[ceVisMin] != iPos) {
    m_cDividerList[ceVisMin]->SetScreenPos(iPos, 0, true);
    m_cPos[ceVisMin] = iPos;
    bMoved = true;
    m_cDividerList[ceVisMax]->SetMinX(iPos + 5);
  }
  if (bMoved) {
    m_cDividerList[ceVisRange]->SetScreenPos(m_cPos[ceVisMin], 0, true);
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
    m_cDividerList[ceVisMin]->MoveTo(iX, 0, false);
    m_cDividerList[ceVisMax]->MoveTo(iX, 0, false);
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
bool CSysPowerBar::SetSize(int iWidth, int iHeight, bool bRedraw) {
  if (!CGfxWinBase::SetSize(iWidth, iHeight, bRedraw)) return false;
  for (unsigned int i = 0; i < m_cDividerList.GetCount(); i++) {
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
  sBack.left -= 7;
  sBack.right += 7;
  m_pcSurface->BlendRect(&sBack, m_cColors[POWERBAR_GROUND].GetARGB());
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
    sFrame.left += 9;
    sFrame.top += 3;
    sFrame.right -= 9;
    sFrame.bottom -= 3;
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
// ?ClearDirty@CSysPowerBar@@UAE_NXZ
bool CSysPowerBar::ClearDirty() {
  if (m_bDirty) m_bDirty = false;
  return true;
}

// FUNCTION: AOA_2_8_0 0x432240
// ?ClearDirty@CPowerDividerMost@@UAE_NXZ
bool CPowerDividerMost::ClearDirty() {
  if (m_bDirty) m_bDirty = false;
  return false;
}

// FUNCTION: AOA_2_8_0 0x432250
// ?ClearDirty@CPowerDividerUsed@@UAE_NXZ
bool CPowerDividerUsed::ClearDirty() {
  if (!m_bDirty) return false;
  SRect rc;
  rc = SRect(m_rcFrame.left + m_iOffX - 2, m_rcFrame.bottom - 3,
             m_rcFrame.left + m_iOffX - 2, m_rcFrame.bottom - 3);
  rc.SetHeight(4);
  if (rc.right + 1 <= m_pcParent->m_rcClient.right &&
      rc.left >= m_pcParent->m_rcClient.left) {
    m_pcSurface->DrawHLineRGBA(rc.left, rc.bottom, 5, m_cColors[3].GetARGB());
    m_pcSurface->DrawHLineRGBA(rc.left + 1, rc.bottom - 1, 3,
                               m_cColors[2].GetARGB());
    m_pcSurface->DrawHLineRGBA(rc.left + 1, rc.bottom - 2, 3,
                               m_cColors[1].GetARGB());
    m_pcSurface->DrawVLineRGBA(rc.left + 2, rc.top, 2, m_cColors[0].GetARGB());
  }
  m_bDirty = false;
  return false;
}

// FUNCTION: AOA_2_8_0 0x4323A0
// ?ClearDirty@CPowerDividerWant@@UAE_NXZ
bool CPowerDividerWant::ClearDirty() {
  if (!m_bDirty) return false;
  int iX = m_rcFrame.left + m_iOffX - 2;
  int iY = m_rcFrame.top;
  m_pcSurface->DrawHLineRGBA(iX, iY, 5, m_cColors[3].GetARGB());
  m_pcSurface->DrawHLineRGBA(iX + 1, iY + 1, 3, m_cColors[2].GetARGB());
  m_pcSurface->DrawHLineRGBA(iX + 1, iY + 2, 3, m_cColors[1].GetARGB());
  m_pcSurface->DrawVLineRGBA(iX + 2, iY + 2, 2, m_cColors[0].GetARGB());
  m_bDirty = false;
  return false;
}

// FUNCTION: AOA_2_8_0 0x4324C0
// ?ClearDirty@CPowerDividerVisMin@@UAE_NXZ
bool CPowerDividerVisMin::ClearDirty() {
  if (!m_bDirty) return false;
  int iX = m_rcFrame.left + m_iOffX;
  m_pcSurface->DrawHLineRGBA(iX - 1, m_rcFrame.top, 3, m_cColors[1].GetARGB());
  m_pcSurface->DrawHLineRGBA(iX - 1, m_rcFrame.bottom, 3,
                             m_cColors[1].GetARGB());
  m_pcSurface->DrawPixelRGBA(iX, m_rcFrame.top + 1, m_cColors[3].GetARGB());
  m_pcSurface->DrawPixelRGBA(iX + 1, m_rcFrame.top + 2, m_cColors[3].GetARGB());
  m_pcSurface->DrawPixelRGBA(iX, m_rcFrame.top + 2, m_cColors[0].GetARGB());
  m_pcSurface->DrawPixelRGBA(iX + 1, m_rcFrame.top + 1, m_cColors[2].GetARGB());
  m_pcSurface->DrawPixelRGBA(iX, m_rcFrame.bottom - 1, m_cColors[3].GetARGB());
  m_pcSurface->DrawPixelRGBA(iX + 1, m_rcFrame.bottom - 2,
                             m_cColors[3].GetARGB());
  m_pcSurface->DrawPixelRGBA(iX, m_rcFrame.bottom - 2, m_cColors[0].GetARGB());
  m_pcSurface->DrawPixelRGBA(iX + 1, m_rcFrame.bottom - 1,
                             m_cColors[2].GetARGB());
  m_bDirty = false;
  return false;
}

// FUNCTION: AOA_2_8_0 0x432740
// ?ClearDirty@CPowerDividerVisMax@@UAE_NXZ
bool CPowerDividerVisMax::ClearDirty() {
  if (!m_bDirty) return false;
  int iX = m_rcFrame.left + m_iOffX;
  int iLen = 3;
  m_pcSurface->DrawHLineRGBA(iX + 2 - iLen, m_rcFrame.top, iLen,
                             m_cColors[1].GetARGB());
  m_pcSurface->DrawHLineRGBA(iX + 2 - iLen, m_rcFrame.bottom, iLen,
                             m_cColors[1].GetARGB());
  m_pcSurface->DrawPixelRGBA(iX, m_rcFrame.top + 1, m_cColors[2].GetARGB());
  m_pcSurface->DrawPixelRGBA(iX - 1, m_rcFrame.top + 2, m_cColors[3].GetARGB());
  m_pcSurface->DrawPixelRGBA(iX, m_rcFrame.top + 2, m_cColors[0].GetARGB());
  m_pcSurface->DrawPixelRGBA(iX - 1, m_rcFrame.top + 1, m_cColors[2].GetARGB());
  m_pcSurface->DrawPixelRGBA(iX, m_rcFrame.bottom - 1, m_cColors[2].GetARGB());
  m_pcSurface->DrawPixelRGBA(iX - 1, m_rcFrame.bottom - 2,
                             m_cColors[3].GetARGB());
  m_pcSurface->DrawPixelRGBA(iX, m_rcFrame.bottom - 2, m_cColors[0].GetARGB());
  m_pcSurface->DrawPixelRGBA(iX - 1, m_rcFrame.bottom - 1,
                             m_cColors[2].GetARGB());
  m_bDirty = false;
  return false;
}

// FUNCTION: AOA_2_8_0 0x4329C0
// ?ClearDirty@CPowerDividerRange@@UAE_NXZ
bool CPowerDividerRange::ClearDirty() {
  if (!m_bDirty) return false;
  int iX = m_rcFrame.left + m_iOffX;
  int iWidth = m_rcFrame.GetWidth() - 4;
  m_pcSurface->DrawHLineRGBA(iX + 2, m_rcFrame.top, iWidth,
                             m_cColors[1].GetARGB());
  m_pcSurface->DrawHLineRGBA(iX + 2, m_rcFrame.top + 1, iWidth,
                             m_cColors[0].GetARGB());
  m_pcSurface->DrawHLineRGBA(iX + 2, m_rcFrame.bottom - 1, iWidth,
                             m_cColors[0].GetARGB());
  m_pcSurface->DrawHLineRGBA(iX + 2, m_rcFrame.bottom, iWidth,
                             m_cColors[1].GetARGB());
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
