// A table on the 3D screen (DirectXCode, 0x562320-0x562b1f; no assert names
// the file).
#include "Str.hpp"
#include "WinTypes.hpp"
#include "AoAAssert.hpp"
#include "Dx7Api.hpp"
#include "DxWin.hpp"

#define CELL_FONT       7

// FUNCTION: AOA_2_8_0 0x562320
// ??0CDxWinTable@@QAE@XZ
CDxWinTable::CDxWinTable() : CWinTable(NULL), m_cBlock(0)
{
    m_cBlock.Setup(true, true, false, 1);
    Attach(this);
    SetDrawNotify(this);
    m_iBack = 0;
    m_iBackKind = BACK_NONE;
    m_dwTexture = 0;
}

// SYNTHETIC: AOA_2_8_0 0x562410
// ??_GCDxWinTable@@UAEPAXI@Z

// FUNCTION: AOA_2_8_0 0x562430
// ?Setup@CDxWinTable@@QAEXPAVCDx3DSurface@@@Z
void CDxWinTable::Setup(CDx3DSurface* pc3D)
{
    m_cText.Setup(g_pcGfx);
}

// FUNCTION: AOA_2_8_0 0x562450
// ?SetBack@CDxWinTable@@QAEXKPBUSRect@@PBUSWinPoint@@PBUSWinColor@@@Z
void CDxWinTable::SetBack(unsigned long dwTexture, const SRect* psTex, const SWinPoint* psTexSize,
    const SWinColor* psColor)
{
    m_dwTexture = dwTexture;
    if (m_iBack && m_iBackKind != BACK_RECT)
    {
        m_cBlock.Remove(m_iBack);
        m_iBack = 0;
    }
    if (!m_iBack)
        m_iBack = m_cBlock.AddRects(1, 0);
    else
        m_cBlock.Show(m_iBack);
    m_iBackKind = BACK_RECT;
    m_cBlock.SetTex(m_iBack, psTex, psTexSize->x, psTexSize->y);
    if (psColor)
        m_cBlock.SetColor(m_iBack, psColor);
}

// FUNCTION: AOA_2_8_0 0x562500
// ?OnWinSized@CDxWinTable@@UAEXPAUSWinRef@@PAUSRect@@1@Z
void CDxWinTable::OnWinSized(SWinRef* pcRef, SRect* psWindow, SRect* psScreen)
{
    if (m_iBack && m_iBackKind == BACK_RECT)
        m_cBlock.SetRect(m_iBack, psScreen);
}

// FUNCTION: AOA_2_8_0 0x562530
// ?OnWinScreenMoved@CDxWinTable@@UAEXPAUSWinRef@@PAUSRect@@@Z
void CDxWinTable::OnWinScreenMoved(SWinRef* pcRef, SRect* psScreen)
{
    CWinTable::OnWinScreenMoved(pcRef, psScreen);
    if (m_iBack && m_iBackKind == BACK_RECT)
        m_cBlock.SetRect(m_iBack, psScreen);
}

// FUNCTION: AOA_2_8_0 0x562570
// ?OnDrawCell@CDxWinTable@@UAEXHPAUSWinTableDraw@@@Z
void CDxWinTable::OnDrawCell(int iId, SWinTableDraw* psDraw)
{
    unsigned long dwCell = ((psDraw->m_iLine + 1) << 16) | (psDraw->m_iCol + 1);
    int iLine = m_cText.FindId(dwCell);
    if (psDraw->m_uDirty & TABLE_DIRTY_TEXT)
    {
        SRect sRect = psDraw->m_sScreen;
        if (psDraw->m_psImage)
            sRect.left += psDraw->m_psImage->m_sDrawn.GetWidth() + 2;
        m_cText.Remove(iLine);
        iLine = m_cText.Add(psDraw->m_pcCell->m_cText.Str(), dwCell, CELL_FONT, &sRect, psDraw->m_psColor);
    }
    if (psDraw->m_uDirty & TABLE_DIRTY_MOVED)
    {
        SRect sRect = psDraw->m_sScreen;
        if (psDraw->m_psImage)
            sRect.left += psDraw->m_psImage->m_sDrawn.GetWidth();
        m_cText.SetRect(iLine, &sRect);
    }
    if ((psDraw->m_uDirty & TABLE_DIRTY_COLOR) && psDraw->m_psColor)
    {
        m_cText.SetColor(iLine, psDraw->m_psColor);
        if (psDraw->m_psImage && dwCell)
        {
            CDxFVFBlock* pcBlock = GetImageBlock(psDraw->m_psImage->m_dwImage);
            int iBlock = pcBlock->FindId(dwCell);
            pcBlock->SetColor(iBlock, psDraw->m_psColor);
        }
    }
    if ((psDraw->m_uDirty & TABLE_DIRTY_IMAGE) && psDraw->m_psImage && dwCell)
    {
        CDxFVFBlock* pcBlock = GetImageBlock(psDraw->m_psImage->m_dwImage);
        int iBlock = pcBlock->FindId(dwCell);
        if (!iBlock)
        {
            iBlock = pcBlock->AddRects(1, dwCell);
            pcBlock->SetTex(iBlock, &psDraw->m_psImage->m_sSource, psDraw->m_psImage->m_sTexSize.x,
                psDraw->m_psImage->m_sTexSize.y);
        }
        pcBlock->SetRect(iBlock, &psDraw->m_psImage->m_sDrawn);
    }
}

// FUNCTION: AOA_2_8_0 0x5627c0
// ?Draw@CDxWinTable@@QAEXPAUIDirect3DDevice7@@@Z
void CDxWinTable::Draw(IDirect3DDevice7* piDevice)
{
    if (m_bVisible)
    {
        if (m_dwTexture)
            g_pcGfx->m_pcImageMgr->SetCurrentTexture(m_dwTexture, 0, 0);
        m_cBlock.Draw(piDevice);
        m_cText.Draw(piDevice);
        unsigned int uImage = 0;
        for (CLinkIDNode<CDxFVFBlock, unsigned int>* pcNode = m_cImages.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
        {
            if (pcNode->m_cID != uImage)
            {
                uImage = pcNode->m_cID;
                g_pcGfx->m_pcImageMgr->SetCurrentTexture(uImage, 0, 0);
            }
            pcNode->m_pcItem->Draw(piDevice);
        }
    }
}

// Compiled from headers in this file:
// TEMPLATE: AOA_2_8_0 0x562850
// ?AddNode@?$CLinkIDList@VCDxFVFBlock@@I@@QAEPAV?$CLinkIDNode@VCDxFVFBlock@@I@@ABI@Z
// SYNTHETIC: AOA_2_8_0 0x5629f0
// ??_G?$CLinkIDNode@VCDxFVFBlock@@I@@UAEPAXI@Z
// VTABLE: AOA_2_8_0 0x59f850
// class CLinkIDNode<CDxFVFBlock, unsigned int>

// FUNCTION: AOA_2_8_0 0x565840
// ?OnDrawn@CDxWinTable@@UAEXHH@Z
void CDxWinTable::OnDrawn(int iId, int iLines)
{
}
