// The window with the gamma slider (0x4e9fa0-0x4ea269).
#include "../AoAClientCode/StdAfx.h"
#include "GammaWin.hpp"
#include "../DirectXCode/Dx7Api.hpp"
#include "../DirectXCode/DxGamma.hpp"

#define ROUND(val) ((int)((val) >= 0.0f ? (val) + 0.5 : (val) - 0.5))

// FUNCTION: 0x4ea090 ??_GCGammaWin@@UAEPAXI@Z
// FUNCTION: 0x4e9fa0 ??0CGammaWin@@QAE@XZ
CGammaWin::CGammaWin()
{
    m_pcGamma = NULL;
    AddChild(&m_cSlider, false);
    m_cSlider.SetVertical(false);
    m_cSlider.SetNotify(this, NULL);
    m_cSlider.SetVisibleParts(false, true, false);
    m_cSlider.SetHasHover(false, true, false);
    m_cSlider.SetRange(0, 100);
    m_cSlider.SetPos(50, true);
    m_cSlider.SetVisible(true);
    SGfxColor sColor(255, 0, 0, 0);
    SetBorder(2, 2, &sColor);
}

// FUNCTION: 0x4ea0b0 ??1CGammaWin@@UAE@XZ
CGammaWin::~CGammaWin()
{
}

// the original calls the base here instead of expanding it
#pragma inline_depth(0)
// FUNCTION: 0x4ea110 ?ClearDirty@CGammaWin@@UAE_NXZ
bool CGammaWin::ClearDirty()
{
    return CGfxWinBase::ClearDirty();
}
#pragma inline_depth()

// FUNCTION: 0x4ea120 ?SetGfxEngine@CGammaWin@@UAEXPAX@Z
void CGammaWin::SetGfxEngine(void* pcGfxEngine)
{
    CGfxWinBase::SetGfxEngine(pcGfxEngine);
    m_pcGamma = ((CDx7Api*)pcGfxEngine)->m_pcGamma;
}

// FUNCTION: 0x4ea140 ?SetSize@CGammaWin@@UAE_NHH_N@Z
bool CGammaWin::SetSize(int iWidth, int iHeight, bool bRedraw)
{
    bool bChanged = CGfxWinBase::SetSize(iWidth, iHeight, bRedraw);
    m_cSlider.SetSize(m_rcClient.GetWidth() - 10, 15, true);
    m_cSlider.SetScreenPos((m_rcClient.GetWidth() - m_cSlider.GetWidth()) >> 1,
                           (m_rcClient.GetHeight() - m_cSlider.GetHeight()) >> 1, true);
    m_cSlider.SetRange(0, m_cSlider.m_rcClient.GetWidth());
    return bChanged;
}

// FUNCTION: 0x4ea1f0 ?OnChange@CGammaWin@@UAEXKH@Z
void CGammaWin::OnChange(unsigned long dwTag, int iPos)
{
    if (m_pcGamma)
        m_pcGamma->SetBrightness((float)iPos / m_cSlider.m_iMax);
}

// FUNCTION: 0x4ea220 ?Set@CGammaWin@@QAEXM@Z
void CGammaWin::Set(float fValue)
{
    float fPos = (m_cSlider.m_iMax - 1) * fValue;
    m_cSlider.SetPos(ROUND(fPos), true);
}
