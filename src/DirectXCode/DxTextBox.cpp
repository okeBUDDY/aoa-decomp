#line 2 "D:\\dv\\aoa\\src\\DirectXCode\\DxTextBox.cpp"
// A window with one text on the 3D screen (original:
// D:\dv\aoa\src\DirectXCode\DxTextBox.cpp, 0x5529e0-0x553075).
#include "Str.hpp"
#include "WinTypes.hpp"
#include "AoAAssert.hpp"
#include "Dx7Api.hpp"
#include "DxWin.hpp"

// FUNCTION: AOA_2_8_0 0x5529e0
// ??0CDxWinText@@QAE@XZ
CDxWinText::CDxWinText() : CGfxWin(NULL)
{
    m_sTextColor.Set(255, 0, 0, 255);
    m_iFont = 2;
    m_iAlign = 0;
    m_sTextSize.Set(0, 0);
    m_pcBlock = NULL;
    m_pcFrame = NULL;
    m_psTexBlock = NULL;
    m_iBlock = 0;
    m_bRedraw = false;
    SetDrag(false, false);
    SetCanFocus(false);
    Show(true);
    Attach(this);
}

// SYNTHETIC: AOA_2_8_0 0x552ae0
// ??_GCDxWinText@@UAEPAXI@Z

// FUNCTION: AOA_2_8_0 0x552b00
// ??1CDxWinText@@UAE@XZ
CDxWinText::~CDxWinText()
{
    if (m_iBlock)
        m_pcBlock->Remove(m_iBlock);
    if (m_pcFrame && m_psTexBlock)
        m_pcFrame->FreeUse(m_psTexBlock->uId);
}

// FUNCTION: AOA_2_8_0 0x552ba0
// ?SetBlock@CDxWinText@@QAEXPAVCDxFVFBlock@@PAUSDxTexFrame@@@Z
void CDxWinText::SetBlock(CDxFVFBlock* pcBlock, SDxTexFrame* pcFrame)
{
    m_pcBlock = pcBlock;
    if (m_bVisible && !m_cText.IsEmpty())
        AddBlock();
    m_pcFrame = pcFrame;
    m_bRedraw = !IsNoText(m_cText);
}

// FUNCTION: AOA_2_8_0 0x552c30
// ?SetText@CDxWinText@@QAEXPBD@Z
void CDxWinText::SetText(const char* pcText)
{
    if (m_cText != pcText)
    {
        m_cText = pcText;
        m_bRedraw = true;
        if (!m_iBlock && m_bVisible && m_pcBlock)
        {
            AddBlock();
            PlaceBlock();
        }
    }
}

// FUNCTION: AOA_2_8_0 0x552ce0
// ?SetColor@CDxWinText@@QAEXPBUSWinColor@@@Z
void CDxWinText::SetColor(const SWinColor* psColor)
{
    m_sTextColor = *psColor;
    if (m_iBlock)
        m_pcBlock->SetColor(m_iBlock, &m_sTextColor);
}

// FUNCTION: AOA_2_8_0 0x552d10
// ?SetFont@CDxWinText@@QAEXH@Z
void CDxWinText::SetFont(int iFont)
{
    if (m_iFont != iFont)
    {
        m_iFont = iFont;
        m_bRedraw = true;
    }
}

// FUNCTION: AOA_2_8_0 0x552d30
// ?SetAlign@CDxWinText@@QAEXH@Z
void CDxWinText::SetAlign(int iAlign)
{
    if (m_iAlign != iAlign)
    {
        m_iAlign = iAlign;
        m_bRedraw = true;
    }
}

inline bool CDxWinText::CheckTexBlock()
{
    if (!m_psTexBlock)
        return false;
    if (m_pcFrame->Fits(m_psTexBlock->uId, m_sTextSize.x, m_sTextSize.y, 1))
        return true;
    m_pcFrame->FreeUse(m_psTexBlock->uId);
    return false;
}

// FUNCTION: AOA_2_8_0 0x552d50
// ?Update@CDxWinText@@UAEXXZ
void CDxWinText::Update()
{
    if (!m_bRedraw || !m_pcFrame || !m_iBlock)
        return;
    CDxTextMgr* pcTextMgr = g_pcGfx->m_pTextMgr;
    CDxSurface* pcSurface = m_pcFrame->m_pcSurface;
    m_sTextSize.Set(1, 1);
    pcTextMgr->Measure(m_cText, m_iFont, (SIZE*)&m_sTextSize);
    if (!CheckTexBlock())
        m_psTexBlock = m_pcFrame->Alloc(m_sTextSize.x, m_sTextSize.y, 0);
#line 131
    AOA_ASSERT(m_psTexBlock);
    RECT rcText = *(RECT*)&m_psTexBlock->rcArea;
    rcText.right = rcText.left + m_sTextSize.x - 1;
    rcText.bottom = rcText.top + m_sTextSize.y - 1;
    if (!m_cText.IsEmpty())
        pcTextMgr->DrawString(&m_cText, pcSurface, &rcText, m_iFont, 1);
    else
        pcTextMgr->ClearTextSurface(pcSurface, &rcText);
    m_pcBlock->SetTex(m_iBlock, (SRect*)&rcText, pcSurface->m_dwSurfWidth, pcSurface->m_dwSurfHeight);
    PlaceBlock();
    m_bRedraw = false;
}

// FUNCTION: AOA_2_8_0 0x552f00
// ?PlaceBlock@CDxWinText@@QAEXXZ
void CDxWinText::PlaceBlock()
{
    if (m_iBlock && m_psTexBlock)
    {
        SRect sRect;
        GetInnerScreenRect(&sRect);
        sRect.SetSize(m_psTexBlock->rcArea.right - m_psTexBlock->rcArea.left + 1,
            m_psTexBlock->rcArea.bottom - m_psTexBlock->rcArea.top + 1);
        if (m_iAlign == DXTEXT_CENTER)
            sRect.Offset((m_sInner.GetWidth() - m_sTextSize.x) >> 1, (m_sInner.GetHeight() - m_sTextSize.y) >> 1);
        m_pcBlock->SetRect(m_iBlock, &sRect);
    }
}

// FUNCTION: AOA_2_8_0 0x552fe0
// ?OnWinScreenMoved@CDxWinText@@UAEXPAUSWinRef@@PAUSRect@@@Z
void CDxWinText::OnWinScreenMoved(SWinRef* pcRef, SRect* psScreen)
{
    PlaceBlock();
}

// FUNCTION: AOA_2_8_0 0x552ff0
// ?OnWinSized@CDxWinText@@UAEXPAUSWinRef@@PAUSRect@@1@Z
void CDxWinText::OnWinSized(SWinRef* pcRef, SRect* psWindow, SRect* psScreen)
{
    PlaceBlock();
}

// FUNCTION: AOA_2_8_0 0x553000
// ?OnWinShown@CDxWinText@@UAEXPAUSWinRef@@_N@Z
void CDxWinText::OnWinShown(SWinRef* pcRef, bool bOn)
{
    if (bOn)
    {
        if (!m_iBlock && m_pcBlock && !m_cText.IsEmpty())
        {
            m_iBlock = m_pcBlock->AddRects(1, 0);
            m_pcBlock->SetColor(m_iBlock, &m_sTextColor);
            PlaceBlock();
        }
        else
            m_pcBlock->Show(m_iBlock);
    }
    else if (m_iBlock)
        m_pcBlock->Hide(m_iBlock);
}
