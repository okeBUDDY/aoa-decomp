// The window with the gamma slider (0x4E9FA0-0x4EA269).
#include "GammaWin.hpp"
#include "Dx7Api.hpp"
#include "DxGamma.hpp"
#include "Str.hpp"
#include "WinTypes.hpp"

#define START_GAMMA 50  // percent
#define GAMMA_BORDER_COLOR 255u, 0u, 0u, 0u
#define SLIDER_MARGIN 10
#define SLIDER_HEIGHT 15

// SYNTHETIC: AOA_2_8_0 0x4EA090
// ??_GCGammaWin@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x4E9FA0
// ??0CGammaWin@@QAE@XZ
CGammaWin::CGammaWin() {
  m_pcGamma = NULL;
  AddChild(&m_cSlider, false);
  m_cSlider.SetVertical(false);
  m_cSlider.SetNotify(this, NULL);
  m_cSlider.SetVisibleParts(false, true, false);
  m_cSlider.SetHasHover(false, true, false);
  m_cSlider.SetRange(0, FULL_PERCENT);
  m_cSlider.SetPos(START_GAMMA, true);
  m_cSlider.SetVisible(true);
  SGfxColor sColor(GAMMA_BORDER_COLOR);
  SetBorder(2, 2, &sColor);
}

// FUNCTION: AOA_2_8_0 0x4EA0B0
// ??1CGammaWin@@UAE@XZ
CGammaWin::~CGammaWin() {}

// FUNCTION: AOA_2_8_0 0x4EA110
// ?ClearDirty@CGammaWin@@UAE_NXZ
bool CGammaWin::ClearDirty() { return CGfxWinBase::ClearDirty(); }

// FUNCTION: AOA_2_8_0 0x4EA120
// ?SetGfxEngine@CGammaWin@@UAEXPAX@Z
void CGammaWin::SetGfxEngine(void* pcGfxEngine) {
  CGfxWinBase::SetGfxEngine(pcGfxEngine);
  m_pcGamma = ((CDx7Api*)pcGfxEngine)->m_pcGamma;
}

// FUNCTION: AOA_2_8_0 0x4EA140
// ?SetSize@CGammaWin@@UAE_NHH_N@Z
bool CGammaWin::SetSize(int iWidth, int iHeight, bool bRedraw) {
  bool bChanged = CGfxWinBase::SetSize(iWidth, iHeight, bRedraw);
  m_cSlider.SetSize(m_rcClient.GetWidth() - SLIDER_MARGIN, SLIDER_HEIGHT, true);
  m_cSlider.SetScreenPos((m_rcClient.GetWidth() - m_cSlider.GetWidth()) >> 1,
                         (m_rcClient.GetHeight() - m_cSlider.GetHeight()) >> 1,
                         true);
  m_cSlider.SetRange(0, m_cSlider.m_rcClient.GetWidth());
  return bChanged;
}

// FUNCTION: AOA_2_8_0 0x4EA1F0
// ?OnChange@CGammaWin@@UAEXKH@Z
void CGammaWin::OnChange(unsigned long dwTag, int iPos) {
  if (m_pcGamma) m_pcGamma->SetBrightness((float)iPos / m_cSlider.m_iMax);
}

// FUNCTION: AOA_2_8_0 0x4EA220
// ?Set@CGammaWin@@QAEXM@Z
void CGammaWin::Set(float fValue) {
  float fPos = (m_cSlider.m_iMax - 1) * fValue;
  m_cSlider.SetPos(ROUND(fPos), true);
}
