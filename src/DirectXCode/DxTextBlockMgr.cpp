#line 2 "D:\\dv\\aoa\\src\\DirectXCode\\DxTextBlockMgr.cpp"
// The texts of a window, each word a picture (original:
// D:\dv\aoa\src\DirectXCode\DxTextBlockMgr.cpp, 0x551a20-0x5529d7).
#include "Str.hpp"
#include "WinTypes.hpp"
#include "AoAAssert.hpp"
#include "StrParser.hpp"
#include "Dx7Api.hpp"
#include "DxWin.hpp"

#define WORD_GAP        5
#define LINE_WIDTH      256         // of a text without a place
#define LINE_HEIGHT     16

// GLOBAL: AOA_2_8_0 0x5df124
int CDxTextBlock::s_iNextLine = 1;

// FUNCTION: AOA_2_8_0 0x551a20
// ??0CDxTextBlock@@QAE@XZ
CDxTextBlock::CDxTextBlock()
{
    m_pcApi = NULL;
    m_pcTextMgr = NULL;
    m_pcImageMgr = NULL;
    m_sColor.Set(255, 255, 255, 255);
    m_iGap = WORD_GAP;
}

// FUNCTION: AOA_2_8_0 0x551a70
// ?Setup@CDxTextBlock@@QAEXPAVCDx7Api@@@Z
void CDxTextBlock::Setup(CDx7Api* pcApi)
{
    m_pcApi = pcApi;
    m_pcTextMgr = pcApi->m_pTextMgr;
    m_pcImageMgr = pcApi->m_pcImageMgr;
}

inline unsigned int CDxTextBlock::GetBlock(unsigned long dwFrame)
{
    for (unsigned int i = 0; i < m_cBlocks.GetCount(); i++)
        if (m_cBlocks[i].GetImage() == dwFrame)
            return i;
    unsigned int uBlock = m_cBlocks.AddNew(1);
    m_cBlocks[uBlock].SetImage(dwFrame);
    m_cBlocks[uBlock].Setup(true, true, false, 1);
    return uBlock;
}

// FUNCTION: AOA_2_8_0 0x551a90
// ?Add@CDxTextBlock@@QAEHPBDKHPBUSRect@@PBUSWinColor@@@Z
int CDxTextBlock::Add(const char* pcText, unsigned long dwId, int iFont, const SRect* psRect,
    const SWinColor* psColor)
{
    if (!pcText)
        return 0;
    CStrParser cParser(pcText);
    unsigned int uWords = cParser.GetWordCount();
    if (uWords == 0)
        return 0;

#line 67
    AOA_ASSERT(IsInit());
    SLine* psLine = AddLine();
    psLine->m_dwUnk24 = 0;
    psLine->m_iFont = iFont;
    psLine->m_dwId = dwId;
    psLine->m_iLine = s_iNextLine++;
    if (psColor)
        psLine->m_sColor = *psColor;
    else
        psLine->m_sColor = m_sColor;
    if (psRect)
        psLine->m_sRect = *psRect;
    else
        psLine->m_sRect.SetPosSize(0, 0, LINE_WIDTH, LINE_HEIGHT);
    m_pcTextMgr->Measure(pcText, iFont, (SIZE*)&psLine->m_sSize);
    psLine->m_cWords.SetSize(uWords);
    for (unsigned int i = 0; i < uWords; i++)
    {
        SWord* psWord = &psLine->m_cWords[i];
        cParser.GetWord(psWord->m_cText, i);
        psWord->m_dwTextId = m_pcTextMgr->FindText(psWord->m_cText, iFont);
        bool bMatch = m_pcTextMgr->GetTextInfo(psWord->m_dwTextId, &psWord->m_sInfo);
#line 94
        AOA_ASSERT(bMatch);
        psWord->m_uBlock = GetBlock(psWord->m_sInfo.m_dwFrame);
        CDxFVFBlock* pcBlock = &m_cBlocks[psWord->m_uBlock];
        psWord->m_iRect = pcBlock->AddRects(1, 0);
        pcBlock->SetColor(psWord->m_iRect, &psLine->m_sColor);
        pcBlock->SetTex(psWord->m_iRect, &psWord->m_sInfo.m_sMinUV.u, &psWord->m_sInfo.m_sMaxUV.u);
    }
    PlaceWords(psLine);
    return psLine->m_iLine;
}

// FUNCTION: AOA_2_8_0 0x551dc0
// ?RemoveId@CDxTextBlock@@QAEXK@Z
void CDxTextBlock::RemoveId(unsigned long dwId)
{
    Remove(FindId(dwId));
}

// FUNCTION: AOA_2_8_0 0x551e00
// ?Remove@CDxTextBlock@@QAEXH@Z
void CDxTextBlock::Remove(int iLine)
{
    for (CLinkIDNode<SLine, unsigned int>* pcNode = m_cLines.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
    {
        if (pcNode->m_pcItem->m_iLine == iLine)
        {
            SLine* psLine = pcNode->m_pcItem;
            unsigned int uWords = psLine->m_cWords.GetCount();
            for (unsigned int i = 0; i < uWords; i++)
            {
                SWord* psWord = &psLine->m_cWords[i];
                m_pcTextMgr->RemoveText(psWord->m_dwTextId);
                m_cBlocks[psWord->m_uBlock].Remove(psWord->m_iRect);
            }
            delete pcNode;
            return;
        }
    }
}

// FUNCTION: AOA_2_8_0 0x551ea0
// ?PlaceWords@CDxTextBlock@@QAEXPAUSLine@1@@Z
void CDxTextBlock::PlaceWords(SLine* psLine)
{
    SRect sRect = psLine->m_sRect;
    unsigned int uWords = psLine->m_cWords.GetCount();
    for (unsigned int i = 0; i < uWords; i++)
    {
        SWord* psWord = &psLine->m_cWords[i];
        CDxFVFBlock* pcBlock = &m_cBlocks[psWord->m_uBlock];
        sRect.right = psWord->m_sInfo.m_size.cx + sRect.left - 1;
        sRect.bottom = psWord->m_sInfo.m_size.cy + sRect.top - 1;
        pcBlock->SetRect(psWord->m_iRect, &sRect);
        sRect.left = sRect.right + 1 + m_iGap;
    }
}

// FUNCTION: AOA_2_8_0 0x551f50
// ?SetRect@CDxTextBlock@@QAEXHPBUSRect@@@Z
void CDxTextBlock::SetRect(int iLine, const SRect* psRect)
{
    SLine* psLine = FindLine(iLine);
    if (psLine)
    {
        psLine->m_sRect = *psRect;
        PlaceWords(psLine);
    }
}

// FUNCTION: AOA_2_8_0 0x551fa0
// ?SetColor@CDxTextBlock@@QAEXHPBUSWinColor@@@Z
void CDxTextBlock::SetColor(int iLine, const SWinColor* psColor)
{
    SLine* psLine = FindLine(iLine);
    if (psLine)
    {
        psLine->m_sColor = *psColor;
        unsigned int uWords = psLine->m_cWords.GetCount();
        for (unsigned int i = 0; i < uWords; i++)
        {
            SWord* psWord = &psLine->m_cWords[i];
            m_cBlocks[psWord->m_uBlock].SetColor(psWord->m_iRect, psColor);
        }
    }
}

// FUNCTION: AOA_2_8_0 0x552020
// ?Draw@CDxTextBlock@@QAEXPAUIDirect3DDevice7@@@Z
void CDxTextBlock::Draw(IDirect3DDevice7* piDevice)
{
    for (unsigned int i = 0; i < m_cBlocks.GetCount(); i++)
    {
        m_pcImageMgr->SetCurrentTexture(m_cBlocks[i].GetImage(), 0, 0);
        m_cBlocks[i].DrawAll(piDevice);
    }
}

// FUNCTION: AOA_2_8_0 0x552070
// ?GetSize@CDxTextBlock@@QAEPAUSWinPoint@@H@Z
SWinPoint* CDxTextBlock::GetSize(int iLine)
{
    SLine* psLine = FindLine(iLine);
    return psLine ? &psLine->m_sSize : NULL;
}

// Compiled from headers in this file:
// TEMPLATE: AOA_2_8_0 0x5520a0
// ?AddNode@?$CLinkIDList@USLine@CDxTextBlock@@I@@QAEPAV?$CLinkIDNode@USLine@CDxTextBlock@@I@@XZ
// SYNTHETIC: AOA_2_8_0 0x552200
// ??_G?$CLinkIDNode@USLine@CDxTextBlock@@I@@UAEPAXI@Z
// VTABLE: AOA_2_8_0 0x59f5a0
// class CLinkIDNode<CDxTextBlock::SLine, unsigned int>
// FUNCTION: AOA_2_8_0 0x552330
// ??1SLine@CDxTextBlock@@QAE@XZ
// TEMPLATE: AOA_2_8_0 0x552370
// ?Remove@?$CVarArray@USWord@CDxTextBlock@@@@QAEXJJ@Z
// TEMPLATE: AOA_2_8_0 0x5524d0
// ?Add@?$CVarArray@USWord@CDxTextBlock@@@@QAEIIPBUSWord@CDxTextBlock@@@Z
// TEMPLATE: AOA_2_8_0 0x552740
// ?Add@?$CVarArray@VCDxFVFBlock@@@@QAEIIPBVCDxFVFBlock@@@Z
// (0x456930 is CIndexList<CDxFVFBlock::SBlock>::operator=)
// FUNCTION: AOA_2_8_0 0x5529d0
// ??_FCDxFVFBlock@@QAEXXZ
