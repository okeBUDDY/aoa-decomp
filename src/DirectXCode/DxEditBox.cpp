// FLAGS: /MD /W3 /GX /O2 /Ob2 /DWIN32 /DNDEBUG /D_WINDOWS /D_AFXDLL /D_MBCS
// The Direct3D edit box (DirectXCode, 0x526f80-0x52733a; no assert names the
// file).
#include "Str.hpp"
#include "WinTypes.hpp"
#include "AoAAssert.hpp"
#include "DxWin.hpp"
#include "Dx7Api.hpp"

// FUNCTION: AOA_2_8_0 0x526f80
// ??0CDxEditBox@@QAE@XZ
CDxEditBox::CDxEditBox() : m_cBlock(0)
{
    SetName("DxEditBox");
    m_cBlock.Setup(1, 1, 0, 1);
    m_iBlock = m_cBlock.AddRects(1, 0);
    m_iLine = 0;
    m_dwTexture = 0;
    m_bBack = true;
    m_iFont = 5;
    Attach(this);
    Show(true);
}

// SYNTHETIC: AOA_2_8_0 0x527070
// ??_GCDxEditBox@@UAEPAXI@Z

// FUNCTION: AOA_2_8_0 0x527090
// ?Setup@CDxEditBox@@QAEXPAVCDx7Api@@KPBUSRect@@PBUSWinPoint@@@Z
void CDxEditBox::Setup(CDx7Api* pcApi, unsigned long dwTexture, const SRect* psTex, const SWinPoint* psTexSize)
{
    m_dwTexture = dwTexture;
    m_cTextBlock.Setup(pcApi);
    m_cTextBlock.SetRect(m_iLine, &m_sScreen);
    m_cBlock.SetTex(m_iBlock, psTex, psTexSize->x, psTexSize->y);
    OnText(&m_cText);
}

// FUNCTION: AOA_2_8_0 0x527100
// ?SetColors@CDxEditBox@@QAEXPBUSWinColor@@0@Z
void CDxEditBox::SetColors(const SWinColor* psTextColor, const SWinColor* psColor)
{
    m_cTextBlock.SetColor(psTextColor);
    m_cBlock.SetColor(m_iBlock, psColor);
}

// FUNCTION: AOA_2_8_0 0x527130
// ?SetFont@CDxEditBox@@QAEXH@Z
void CDxEditBox::SetFont(int iFont)
{
    m_iFont = iFont;
}

// FUNCTION: AOA_2_8_0 0x527140
// ?ShowBack@CDxEditBox@@QAEX_N@Z
void CDxEditBox::ShowBack(bool bShow)
{
    m_bBack = bShow;
    if (bShow)
        m_cBlock.Show(m_iBlock);
    else
        m_cBlock.Hide(m_iBlock);
}

// FUNCTION: AOA_2_8_0 0x527180
// ?OnWinSized@CDxEditBox@@UAEXPAUSWinRef@@PAUSRect@@1@Z
void CDxEditBox::OnWinSized(SWinRef* pcRef, SRect* psWindow, SRect* psScreen)
{
    if (pcRef->m_iId == GetId())
    {
        m_cBlock.SetRect(m_iBlock, psScreen);
        SRect sRect;
        GetInnerScreenRect(&sRect);
        m_cTextBlock.SetRect(m_iLine, &sRect);
    }
}

// FUNCTION: AOA_2_8_0 0x5271e0
// ?OnWinScreenMoved@CDxEditBox@@UAEXPAUSWinRef@@PAUSRect@@@Z
void CDxEditBox::OnWinScreenMoved(SWinRef* pcRef, SRect* psScreen)
{
    if (pcRef->m_iId == GetId())
    {
        m_cBlock.SetRect(m_iBlock, psScreen);
        SRect sRect;
        GetInnerScreenRect(&sRect);
        m_cTextBlock.SetRect(m_iLine, &sRect);
    }
}

// FUNCTION: AOA_2_8_0 0x527240
// ?OnWinActivate@CDxEditBox@@UAEXPAUSWinRef@@_N@Z
void CDxEditBox::OnWinActivate(SWinRef* pcRef, bool bOn)
{
    if (pcRef->m_iId == GetId() && m_bHidesUnfocused && !bOn)
        Show(false);
}

void CDxEditBox::OnCursor(int iPos)
{
}

// FUNCTION: AOA_2_8_0 0x527280
// ?OnText@CDxEditBox@@UAEXPAVCStr@@@Z
void CDxEditBox::OnText(CStr* pcText)
{
    if (m_cTextBlock.IsInit())
    {
        m_cTextBlock.Remove(m_iLine);
        SRect sRect;
        GetInnerScreenRect(&sRect);
        m_iLine = m_cTextBlock.Add(pcText->Str(), 0, m_iFont, &sRect, NULL);
    }
}

void CDxEditBox::OnEnter()
{
}

// FUNCTION: AOA_2_8_0 0x5272f0
// ?Draw@CDxEditBox@@QAEXPAUIDirect3DDevice7@@@Z
void CDxEditBox::Draw(IDirect3DDevice7* piDevice)
{
    if (m_bVisible)
    {
        if (m_dwTexture)
            g_pcGfx->m_pcImageMgr->SetCurrentTexture(m_dwTexture, 0, 0);
        m_cBlock.Draw(piDevice);
        m_cTextBlock.Draw(piDevice);
    }
}

// Compiled from headers in this file:
// FUNCTION: AOA_2_8_0 0x4622c0
// ??1CDxEditBox@@UAE@XZ
