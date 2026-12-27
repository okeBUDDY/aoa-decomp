#line 2 "D:\\dv\\aoa\\src\\DirectXCode\\DxTextMgr.cpp"
// DirectXCode\DxTextMgr.cpp: text strings drawn from bitmap fonts.
#include "Str.hpp"
#include "WinTypes.hpp"
#include "Dx7Api.hpp"
#include "DxImageMgr.hpp"
#include "DxErrorString.hpp"

// GLOBAL: AOA_2_8_0 0x5df19c
DWORD CDxTextMgr::s_dwNextId = 1;

// The surface the strings are rendered onto, with its static init and atexit
// destructor.
// SYNTHETIC: AOA_2_8_0 0x553080
// $E
// SYNTHETIC: AOA_2_8_0 0x5530a0
// $E
// GLOBAL: AOA_2_8_0 0x607a68
CDxSurface g_cTextSurface;

// FUNCTION: AOA_2_8_0 0x5530b0
// ??0CDxTextItem@@QAE@XZ
CDxTextItem::CDxTextItem()
{
    m_dwId = 0;
    m_iFont = 0;
    m_bLayered = true;
    m_bUnk88 = 1;
    m_iRefs = 1;
    m_cSize.Set(0x100, 0x100);
    SetFormat(32, 8);
    m_dwUnk28 = 1;
    m_iNumber = 0x7fffffff;
}

// SYNTHETIC: AOA_2_8_0 0x553150
// ??_GCDxTextItem@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x553170
// ??1CDxTextItem@@UAE@XZ

// FUNCTION: AOA_2_8_0 0x5531d0
// ?Unknown2@CDxTextItem@@UAEXPAUSDxTexFrame@@@Z
void CDxTextItem::Unknown2(SDxTexFrame* pcFrame)
{
    pcFrame->m_pcSurface->FillArea(0);
}

// FUNCTION: AOA_2_8_0 0x5531f0
// ??0CDxTextMgr@@QAE@XZ
CDxTextMgr::CDxTextMgr()
{
    m_pTarget = NULL;
    m_pImageMgr = NULL;
    m_cFonts.SetSize(8);
    for (unsigned int i = 0; i <= 3; i++)
        m_cFonts[i].m_cFile.Format("aoatext%d.tga", i / 2 + 1);
    m_cFonts[0].m_cName = "Bank Gothic";
    m_cFonts[1].m_cName = "LCD";
    m_cFonts[2].m_cName = "Small Aliased";
    m_cFonts[3].m_cName = "Smallest";
    m_cFonts[4].m_cName = "LargeSans";
    m_cFonts[4].m_cFile = "largetext.tga";
    m_cFonts[5].m_cName = "MediumSans";
    m_cFonts[5].m_cFile = "newtext.tga";
    m_cFonts[6].m_cName = "RussellSquare";
    m_cFonts[6].m_cFile = "newtext.tga";
    m_cFonts[7].m_cName = "Lucinda Medium";
    m_cFonts[7].m_cFile = "aoatext3.tga";
    m_dwUnk20 = 0;
    m_dwUnk24 = 0;
    m_dwUnk28 = 0xffffff00;
    m_dwUnk2c = 0xffff6400;
    m_cLayers.SetSize(1);
    m_iLayer = 0;
}

// FUNCTION: AOA_2_8_0 0x5533f0
// ??1CDxTextMgr@@QAE@XZ
CDxTextMgr::~CDxTextMgr()
{
}

// FUNCTION: AOA_2_8_0 0x5534a0
// ?SetLayer@CDxTextMgr@@QAEXH@Z
void CDxTextMgr::SetLayer(int iLayer)
{
    if (iLayer < (int)m_cLayers.m_uCount)
        m_iLayer = iLayer;
}

// FUNCTION: AOA_2_8_0 0x5534c0
// ?AddLayer@CDxTextMgr@@QAEHXZ
int CDxTextMgr::AddLayer()
{
    return m_cLayers.Add(1, NULL);
}

// FUNCTION: AOA_2_8_0 0x5534d0
// ?GetInfo@CDxTextMgr@@QAEPAKK@Z
DWORD* CDxTextMgr::GetInfo(DWORD dwId)
{
    CDxTextNode* pcNode = Find(dwId);
    if (pcNode == NULL)
        return NULL;
    return (DWORD*)&pcNode->m_pcItem->m_size;
}

#line 372
// FUNCTION: AOA_2_8_0 0x553530
// ?GetTextInfo@CDxTextMgr@@QAE_NKPAUSDxTextInfo@@@Z
bool CDxTextMgr::GetTextInfo(DWORD dwId, SDxTextInfo* psRetInfo)
{
#line 120
    AOA_ASSERT(psRetInfo);
    CDxTextNode* pcNode = Find(dwId);
    if (pcNode == NULL)
        return false;
    CDxTextItem* pcItem = pcNode->m_pcItem;
    psRetInfo->m_adwInfo[0] = pcItem->m_size.cx;
    psRetInfo->m_adwInfo[1] = pcItem->m_size.cy;
    psRetInfo->m_sMinUV = pcItem->m_sMinUV;
    psRetInfo->m_sMaxUV = pcItem->m_sMaxUV;
    psRetInfo->m_dwFrame = pcItem->GetFrame(0)->m_dwHandle;
    return true;
}

// the DirectDraw surface that is in use of pcSurface's
inline IDirectDrawSurface7* GetDxSurface(CDxSurface* pcSurface)
{
    return pcSurface->m_cSurfaceList[pcSurface->m_uCurrent].piDxSurface;
}

inline DWORD GetSurfaceNumber(SDxFont& rsFont)
{
    return rsFont.m_dwSurface;
}

inline void SetSpacing(SDxFont* psFont, int iSpacing, DWORD dwUnk20)
{
    psFont->m_iSpacing = iSpacing;
    psFont->m_dwUnk20 = dwUnk20;
}

// the space between the letters of font number uFont
inline void SetFontSpacing(SDxFont& rsFont, unsigned int uFont)
{
    switch ((int)uFont)
    {
    case 2:
        SetSpacing(&rsFont, 0, 0);
        return;
    case 3:
        rsFont.m_iSpacing = 2;
        rsFont.m_dwUnk20 = 0;
        return;
    }
    rsFont.m_iSpacing = 1;
    rsFont.m_dwUnk20 = 0;
}

// width and height of a glyph as one pair
inline SDxCells& GetGlyphSize(SDxGlyph& rsGlyph)
{
    return *(SDxCells*)&rsGlyph.m_iWidth;
}

#line 111
// FUNCTION: AOA_2_8_0 0x5535f0
// ?SetTargets@CDxTextMgr@@QAEXPAUSDxTextTarget@@PAVCDxImageMgr@@@Z
void CDxTextMgr::SetTargets(SDxTextTarget* pTarget, CDxImageMgr* pImageMgr)
{
    m_pTarget = pTarget;
    m_pImageMgr = pImageMgr;
    if (m_pTarget == NULL || m_pImageMgr == NULL)
        return;
    int iLeft = 16;
    CDxTextItem cItem;
    cItem.Resize(256, 256, 0);
    CDxSurface* pcCompatibleSurface = cItem.GetFrame(0)->m_pcSurface;
#line 152
    AOA_ASSERT(pcCompatibleSurface);
    CStr cDesc(1024);
    DxLog(g_pcGfx, "(Text Status) Compatible Surface (%s) (0x%x)",
          DxSurfaceString(&cDesc, &pcCompatibleSurface->m_cSurfaceList[0].sDDSD),
          GetDxSurface(pcCompatibleSurface));
    g_cTextSurface.SetName("TextBlank");
    int iWidth = ((SRect*)cItem.GetTextureRect(0))->GetWidth();
    int iHeight = ((SRect*)cItem.GetTextureRect(0))->GetHeight();
    g_cTextSurface.CreateLike(
        GetDxSurface(pcCompatibleSurface), iWidth, iHeight, false, true);
    g_cTextSurface.FillArea(0);

    int iCellWidth = 0;
    int iCellHeight = 0;
    unsigned int i;
    for (i = 0; i < m_cFonts.GetCount(); i++)
    {
        if (i <= 3)
        {
            iCellHeight = 16;
            iCellWidth = 16;
            iLeft = (i & 1) * 96 + 16;
        }
        else if (i == 4)
        {
            iCellWidth = 32;
            iCellHeight = 21;
            iLeft = 0;
        }
        else if (i >= 5)
        {
            iCellHeight = 16;
            iCellWidth = 16;
            iLeft = ((i - 1) & 1) * 96;
        }
        SDxFont& rsFont = m_cFonts[i];
        m_cFonts[i].m_dwSurface = m_pImageMgr->LoadSurface(rsFont.m_cFile, false,
            GetDxSurface(pcCompatibleSurface));
        SetFontSpacing(rsFont, i);
        CDxSurface* pcTextSurface = m_pImageMgr->GetSurface(GetSurfaceNumber(rsFont), NULL);
#line 206
        AOA_ASSERT(pcTextSurface);
        if (!pcTextSurface->Lock(false, -1, NULL))
            continue;
        SRect rcCell;
        rcCell.SetPosSize(iLeft, 0, iCellWidth, iCellHeight);
        BYTE ucRows = 256 / iCellHeight;
        int iColumns = 96 / ucRows;
        BYTE ucFirst, ucLast;
        BYTE ucColumn = 0;
        if (iColumns > 0)
        {
            BYTE ucNext = '!';
            for (; ucColumn < iColumns; ucColumn++, ucNext += ucRows)
            {
                rcCell.SetPos(iLeft, 0);
                if (i <= 3)
                {
                    switch (ucColumn)
                    {
                    case 0: ucFirst = 0x21; ucLast = 0x30; break;
                    case 1: ucFirst = 0x31; ucLast = 0x3f; break;
                    case 2: ucFirst = 0x40; ucLast = 0x4f; break;
                    case 3: ucFirst = 0x50; ucLast = 0x5f; break;
                    case 4: ucFirst = 0x60; ucLast = 0x6f; break;
                    case 5: ucFirst = 0x70; ucLast = 0x7e; break;
                    }
                }
                else
                {
                    ucFirst = ucNext;
                    ucLast = ucNext + ucRows - 1;
                }
                for (BYTE c = ucFirst; c <= ucLast; c++)
                {
                    SDxGlyph& rsGlyph = rsFont.m_cGlyphs[c];
                    TrimGlyph(pcTextSurface, (RECT*)&rcCell, (RECT*)&rsGlyph.m_rc);
                    GetGlyphSize(rsGlyph).Set(rsGlyph.m_rc.GetWidth(), rsGlyph.m_rc.GetHeight());
                    rcCell.top += iCellHeight;
                    rcCell.bottom += iCellHeight;
                }
                iLeft += iCellWidth;
            }
        }
        SDxGlyph& rsSpace = rsFont.m_cGlyphs[' '];
        GetGlyphSize(rsSpace).Set(3, iCellHeight);
        rsSpace.m_rc.SetOrigin(255 - iCellWidth, 255 - iCellHeight);
        rsSpace.m_rc.SetSize(rsSpace.m_iWidth, rsSpace.m_iHeight);
        pcTextSurface->Unlock(-1, NULL);
    }
    for (i = 0; i < m_cFonts.m_uCount; i++)
    {
        CDxTextNode* pcNode = m_cFonts[i].m_cItems.m_pcFirstNode;
        SDxFont& rsFont = m_cFonts[i];
        CDxSurface* pcCompatibleSurface = m_pImageMgr->GetSurface(GetSurfaceNumber(rsFont), NULL);
#line 272
        AOA_ASSERT(pcCompatibleSurface);
        for (; pcNode != NULL; pcNode = pcNode->m_pcNext)
            pcNode->m_pcItem->SetSurface(pcCompatibleSurface);
    }
}

// FUNCTION: AOA_2_8_0 0x553c10
// ?Restore@CDxTextMgr@@QAEXXZ
void CDxTextMgr::Restore()
{
    g_cLog.Printf("Debug (CDxTextMgr::RestoreSurfaces)...");
    if (g_cTextSurface.Reset(0, 0))
        g_cTextSurface.FillArea(0);
    for (unsigned int i = 0; i < m_cFonts.m_uCount; i++)
    {
        for (CDxTextNode* pcNode = m_cFonts[i].m_cItems.m_pcFirstNode;
             pcNode != NULL; pcNode = pcNode->m_pcNext)
            RenderText(pcNode->m_pcItem, false);
    }
}

// FUNCTION: AOA_2_8_0 0x553c90
// ?FindTextA@CDxTextMgr@@QAEKPBDH@Z
DWORD CDxTextMgr::FindText(const char* pcText, int iFont)
{
    for (CDxTextNode* pcNode = m_cFonts[iFont].m_cItems.m_pcFirstNode; pcNode != NULL;
         pcNode = pcNode->m_pcNext)
    {
        if (!pcNode->m_pcItem->m_bUnk88 && pcText && pcNode->m_pcItem->m_cText == pcText)
            break;
    }
    if (pcNode)
    {
        pcNode->m_pcItem->m_iRefs++;
        return pcNode->m_pcItem->m_dwId;
    }
    CDxTextItem* pcItem = NewItem(iFont);
    pcItem->m_iFont = iFont;
    pcItem->m_bUnk88 = false;
    pcItem->m_bLayered = false;
    pcItem->m_iRefs = 1;
    if (m_pTarget)
        pcItem->SetSurface(m_pImageMgr->GetSurface(m_cFonts[iFont].m_dwSurface, NULL));
    pcItem->m_cText = pcText;
    RenderText(pcItem, true);
    pcItem->GetFrameRect(0);
    return pcItem->m_dwId;
}

// FUNCTION: AOA_2_8_0 0x553e20
// ?CreateText@CDxTextMgr@@QAEKPBDH_NH@Z
DWORD CDxTextMgr::CreateText(const char* pcText, int iFont, bool bLayered, int iWidth)
{
    CDxTextItem* pcItem = NewItem(iFont);
    pcItem->m_iFont = iFont;
    pcItem->m_bLayered = bLayered;
    pcItem->m_bUnk88 = true;
    pcItem->m_iRefs = 1;
    SIZE* pSize = &pcItem->m_size;
    if (pcText)
    {
        pcItem->m_cText = pcText;
        Measure(pcText, &m_cFonts[iFont], pSize);
        if (iWidth > pSize->cx)
            pSize->cx = iWidth;
    }
    else
    {
        Measure("Q", &m_cFonts[iFont], pSize);
        pSize->cx = iWidth;
    }
    if (m_pTarget)
    {
        pcItem->SetSurface(m_pImageMgr->GetSurface(m_cFonts[iFont].m_dwSurface, NULL));
        pcItem->Resize(pSize->cx, pSize->cy, 0);
    }
    if (pcText)
        RenderText(pcItem, false);
    return pcItem->m_dwId;
}

// FUNCTION: AOA_2_8_0 0x553f60
// ?SetText@CDxTextMgr@@QAEXKPBD@Z
void CDxTextMgr::SetText(DWORD dwId, const char* pcText)
{
    CDxTextNode* pcNode = Find(dwId);
    if (pcNode == NULL)
        return;
    CDxTextItem* pcItem = pcNode->m_pcItem;
    if (!(pcItem->m_cText == pcText))
    {
        pcItem->m_cText = pcText ? pcText : " ";
        RenderText(pcItem, false);
    }
}

// FUNCTION: AOA_2_8_0 0x554030
// ?PlaceNumber@CDxTextMgr@@QAEXHKHKKPAUtagPOINT@@_NH@Z
void CDxTextMgr::PlaceNumber(int iLayer, DWORD dwId, int iValue, DWORD dwColor, DWORD dwUnused,
                             POINT* ppt, bool bLinear, int iAlign)
{
    CDxTextNode* pcNode = Find(dwId);
    if (pcNode == NULL)
        return;
    CDxTextItem* pcItem = pcNode->m_pcItem;
    if (pcItem->m_iNumber != iValue)
    {
        pcItem->m_cText.Format("%d", iValue);
        RenderText(pcItem, false);
        pcItem->m_iNumber = iValue;
    }
    PlaceText(iLayer, pcItem, dwColor, dwUnused, ppt, bLinear, iAlign);
}

// FUNCTION: AOA_2_8_0 0x5540e0
// ?PlaceText@CDxTextMgr@@QAEXHKPBDKKPAUtagPOINT@@_NH@Z
void CDxTextMgr::PlaceText(int iLayer, DWORD dwId, const char* pcText, DWORD dwColor,
                           DWORD dwUnused, POINT* ppt, bool bLinear, int iAlign)
{
    CDxTextNode* pcNode = Find(dwId);
    if (pcNode == NULL)
        return;
    if (pcText != NULL)
    {
        CDxTextItem* pcItem = pcNode->m_pcItem;
        if (!(pcItem->m_cText == pcText))
        {
            pcItem->m_cText = pcText;
            RenderText(pcItem, !pcItem->m_bUnk88);
        }
    }
    PlaceText(iLayer, pcNode->m_pcItem, dwColor, dwUnused, ppt, bLinear, iAlign);
}

// the batch of the texture dwTexture, made if there is none
static inline CGfxList* GetBatch(CLinkIDList<CGfxList>* pcBatches, int iFilter, CDxTextItem* pcItem)
{
    unsigned int dwTexture = pcItem->GetFrame(0)->m_dwHandle;
    CLinkIDNode<CGfxList, unsigned int>* pcBatch = pcBatches[iFilter].FindNode(dwTexture);
    CGfxList* pcFVF;
    if (pcBatch == NULL || (pcFVF = pcBatch->m_pcItem) == NULL)
    {
        pcBatch = pcBatches[iFilter].AddNode();
        pcBatch->SetNodeID(dwTexture);
        pcFVF = pcBatch->m_pcItem;
        pcFVF->m_ePrimType = D3DPT_TRIANGLELIST;
        pcFVF->SetFVF(D3DFVF_XYZRHW | D3DFVF_DIFFUSE);
        pcFVF->SetTexCount(1);
        pcFVF->Rebuild();
    }
    return pcFVF;
}

#line 238
// FUNCTION: AOA_2_8_0 0x5541e0
// ?PlaceText@CDxTextMgr@@QAEXHPAVCDxTextItem@@KKPAUtagPOINT@@_NH@Z
void CDxTextMgr::PlaceText(int iLayer, CDxTextItem* pcItem, DWORD dwColor, DWORD dwUnused,
                           POINT* ppt, bool bLinear, int iAlign)
{
    RECT* prcFrame = pcItem->GetFrameRect(0);
    int iWidth = prcFrame->right - prcFrame->left + 1;
    if (pcItem->m_size.cx < iWidth)
        iWidth = pcItem->m_size.cx;
    SRect rc;
    rc.SetOrigin(ppt->x, ppt->y);
    int iHeight = pcItem->m_size.cy;
    switch (iAlign)
    {
    case 1:
        rc.left -= iWidth;
        break;
    case 2:
        rc.left -= iWidth >> 1;
        break;
    }
    rc.right = rc.left + iWidth - 1;
    rc.bottom = rc.top + iHeight - 1;
    if (pcItem->m_bLayered)
    {
        CLinkIDNode<SDxTextDraw, unsigned int>* pcNode = m_cLayers[iLayer].m_cDraws.FindNode(pcItem->m_dwId);
        if (pcNode == NULL)
        {
            pcNode = m_cLayers[iLayer].m_cDraws.AddNode();
            pcNode->SetNodeID(pcItem->m_dwId);
        }
        SDxTextDraw* psDraw = pcNode->m_pcItem;
        psDraw->m_dwTextId = pcItem->m_dwId;
        psDraw->m_dwColor = dwColor;
        psDraw->m_rc.left = rc.left;
        psDraw->m_rc.top = rc.top;
        psDraw->m_rc.right = rc.right;
        psDraw->m_rc.bottom = rc.bottom;
        psDraw->m_iFilter = bLinear ? 1 : 0;
        return;
    }
    CGfxList* pcFVF = GetBatch(m_acBatches, bLinear ? 1 : 0, pcItem);
#line 607
    AOA_ASSERT(pcFVF);
    int wVertex = pcFVF->Enable(1);
    pcFVF->SetColor(wVertex, 4, dwColor);
    pcFVF->SetPosition(wVertex, &rc, 0, 1.0f);
    pcFVF->SetTexCoords(wVertex, 0, &pcItem->m_sMinUV.u, &pcItem->m_sMaxUV.u);
}

// FUNCTION: AOA_2_8_0 0x5543e0
// ?RemoveText@CDxTextMgr@@QAEXK@Z
void CDxTextMgr::RemoveText(DWORD dwId)
{
    CDxTextNode* pcNode = Find(dwId);
    CDxTextItem* pcItem = pcNode->m_pcItem;
    if (pcItem->m_iRefs > 0)
        pcItem->m_iRefs--;
    CLinkIDNode<SDxTextDraw, unsigned int>* pcDraw;
    for (pcDraw = m_cLayers[m_iLayer].m_cDraws.m_pcFirstNode; pcDraw != NULL; pcDraw = pcDraw->m_pcNext)
    {
        if (pcDraw->m_cID == dwId)
        {
            if (pcDraw)
                delete pcDraw;
            break;
        }
    }
    if (pcNode->m_pcItem->m_iRefs <= 0 && pcNode)
        delete pcNode;
}

// FUNCTION: AOA_2_8_0 0x554480
// ?Measure@CDxTextMgr@@QAEXPBDHPAUtagSIZE@@@Z
void CDxTextMgr::Measure(const char* pcText, int iFont, SIZE* pSize)
{
    Measure(pcText, &m_cFonts[iFont], pSize);
}

// FUNCTION: AOA_2_8_0 0x5544a0
// ?Measure@CDxTextMgr@@QAEXPBDPAUSDxFont@@PAUtagSIZE@@@Z
void CDxTextMgr::Measure(const char* pcText, SDxFont* psFont, SIZE* pSize)
{
    unsigned int uLen = pcText ? strlen(pcText) : 0;
    int iHeight = 0, iWidth = 0;
    pSize->cx = 0;
    pSize->cy = 0;
    for (unsigned int i = 0; i < uLen; i++)
    {
        unsigned char c = pcText[i];
        SDxGlyph* psGlyph = &psFont->m_cGlyphs.m_pacList[c >= 0x80 ? '*' : c];
        if (iHeight < psGlyph->m_iHeight)
            iHeight = psGlyph->m_iHeight;
        iWidth += psGlyph->m_iWidth + psFont->m_iSpacing;
    }
    if (uLen != 0)
        iWidth -= psFont->m_iSpacing;
    pSize->cy = iHeight;
    pSize->cx = iWidth;
}

// FUNCTION: AOA_2_8_0 0x554540
// ?RenderText@CDxTextMgr@@QAEXPAVCDxTextItem@@_N@Z
void CDxTextMgr::RenderText(CDxTextItem* pcItem, bool bResize)
{
    if (m_pTarget == NULL || m_pImageMgr == NULL || !g_pcGfx->m_bActive)
        return;
    Measure(pcItem->m_cText, &m_cFonts[pcItem->m_iFont], &pcItem->m_size);
    if (bResize)
        pcItem->Resize(pcItem->m_size.cx, pcItem->m_size.cy, 0);
    SDxTexFrame* psFrame = pcItem->GetFrame(0);
    CDxSurface* pcSurface = psFrame->m_pcSurface;
    RECT* prc = pcItem->GetFrameRect(0);
    int iWidth = prc->right - prc->left + 1;
    HRESULT hr = pcSurface->Fill(prc, 0);
    if (hr != DD_OK)
        g_cLog.Printf("Warning (CDxTextMgr::ClearTextSurface) clear failed HRESULT(%s).",
                      DxErrorString(hr));
    DrawString(&pcItem->m_cText, pcSurface, prc, pcItem->m_iFont, 0);
    int iUsed = iWidth;
    if (iWidth >= pcItem->m_size.cx)
        iUsed = pcItem->m_size.cx;
    RECT* prcTex = pcItem->GetTextureRect(0);
    float fTexW = (float)(prcTex->right - prcTex->left + 1);
    float fTexH = (float)(prcTex->bottom - prcTex->top + 1);
    pcItem->m_sMaxUV.u = pcItem->m_sMinUV.u = prc->left / fTexW;
    pcItem->m_sMaxUV.v = pcItem->m_sMinUV.v = prc->top / fTexH;
    pcItem->m_sMaxUV.u += iUsed / fTexW;
    pcItem->m_sMaxUV.v += pcItem->m_size.cy / fTexH;
}

// FUNCTION: AOA_2_8_0 0x554680
// ?ClearTextSurface@CDxTextMgr@@QAEXPAVCDxSurface@@PAUtagRECT@@@Z
void CDxTextMgr::ClearTextSurface(CDxSurface* pcSurface, RECT* prc)
{
    HRESULT hr = pcSurface->Fill(prc, 0);
    if (hr != DD_OK)
        g_cLog.Printf("Warning (CDxTextMgr::ClearTextSurface) clear failed HRESULT(%s).",
                      DxErrorString(hr));
}

// FUNCTION: AOA_2_8_0 0x5546c0
// ?DrawAligned@CDxTextMgr@@QAEXPAVCStr@@PAVCDxSurface@@UtagRECT@@H_NH@Z
void CDxTextMgr::DrawAligned(CStr* pcText, CDxSurface* pcSurface, RECT rc, int iFont,
                             bool bClear, int iAlign)
{
    SIZE size;
    Measure(pcText->Str(), &m_cFonts[iFont], &size);
    if (bClear)
        pcSurface->Fill(&rc, 0);
    if (iAlign == 2)
    {
        if (size.cx < rc.right - rc.left + 1)
            rc.left += (rc.right - rc.left - size.cx + 1) >> 1;
    }
    else if (iAlign == 1)
    {
        if (size.cx < rc.right - rc.left + 1)
            rc.left = rc.right - size.cx + 1;
    }
    DrawString(pcText, pcSurface, &rc, iFont, 0);
}

// FUNCTION: AOA_2_8_0 0x554780
// ?DrawString@CDxTextMgr@@QAEXPAVCStr@@PAVCDxSurface@@PAUtagRECT@@H_N@Z
void CDxTextMgr::DrawString(CStr* pcText, CDxSurface* pcSurface, RECT* prc, int iFont, bool bClear)
{
    if (pcSurface == NULL || m_pImageMgr == NULL)
        return;
    SDxFont* psFont = &m_cFonts[iFont];
    CDxSurface* pcFontSurface = m_pImageMgr->GetSurface(psFont->m_dwSurface, NULL);
    if (pcFontSurface == NULL)
        return;
    if (bClear)
    {
        CSize cSize(prc->right - prc->left + 1, prc->bottom - prc->top + 1);
        if (cSize.cx == 0 || cSize.cy == 0)
        {
            g_cLog.Printf("Error (ComposeTextTexture) String(%s) invalid tgtrect(%d %d %d %d)",
                          pcText->Str(), prc->left, prc->top, prc->right, prc->bottom);
            return;
        }
        HRESULT hr = pcSurface->Fill(prc, 0);
        if (hr != DD_OK)
            g_cLog.Printf("(Warning) Text texture background erase blt failed HRESULT(%s). TgtPos(%d %d)",
                          DxErrorString(hr), prc->left, prc->right);
    }
    int iWidth = prc->right - prc->left + 1;
    const char* pcChars = pcText->Str();
    POINT pt;
    pt.x = prc->left;
    pt.y = prc->top;
    int iHeight = prc->bottom - prc->top + 1;
    bool bCut = false;
    int iDotWidth = psFont->m_cGlyphs['.'].m_iWidth;
    int iLast = pcText->GetLength() - 1;
    int i = 0;
    while (!bCut)
    {
        if (i > iLast)
            break;
        unsigned char c = pcChars[i];
        SDxGlyph* psGlyph = &psFont->m_cGlyphs[c >= 0x80 ? '*' : c];
        int iGlyphWidth = psGlyph->m_iWidth;
        int iX = pt.x - prc->left;
        if (iX + iGlyphWidth > iWidth)
        {
            if (iX + iDotWidth > iWidth)
                return;
            bCut = true;
            psGlyph = &psFont->m_cGlyphs['.'];
        }
        SRect rcSource;
        rcSource = psGlyph->m_rc;
        if (psGlyph->m_iHeight > iHeight)
            rcSource.bottom = rcSource.top + iHeight - 1;
        rcSource.bottom &= ~1;
        HRESULT hr = pcFontSurface->Blit(pcSurface, &pt, &rcSource);
        if (hr != DD_OK)
            g_cLog.Printf("(Warning) BltFastToSurface for Text construction failed HRESULT(%s) lFillHeight(%d) (%c) Rect(%d %d %d %d) btm(%d)",
                          DxErrorString(hr), iHeight, pcChars[i], rcSource.left, rcSource.top,
                          rcSource.right, rcSource.bottom, psGlyph->m_rc.bottom);
        pt.x += iGlyphWidth + psFont->m_iSpacing;
        i++;
    }
}

// FUNCTION: AOA_2_8_0 0x5549f0
// ?TrimGlyph@CDxTextMgr@@QAEXPAVCDxSurface@@PAUtagRECT@@1@Z
void CDxTextMgr::TrimGlyph(CDxSurface* pcSurface, RECT* prcCell, RECT* prcGlyph)
{
    int iMinX = prcCell->right;
    int iMinY = prcCell->bottom;
    int iMaxX = prcCell->left;
    int iMaxY = prcCell->top;
    DWORD dwMask = ~pcSurface->GetSurface(-1).m_sAlpha.m_dwMask;
    if (pcSurface->GetSurface(-1).m_sAlpha.m_dwMask == 0)
    {
        if (pcSurface->m_uBitCount == 32)
            dwMask = 0xffffff;
        else
        {
            DWORD dwBitCounts = pcSurface->GetSurface(-1).m_dwUnkc0;
            if (dwBitCounts == 0x4444)
                dwMask = 0xfff;
            else if (dwBitCounts == 0x1555)
                dwMask = 0xefff;
        }
    }
    else if (pcSurface->m_uBitCount <= 16)
        dwMask &= 0xffff;
    for (int y = prcCell->top; y <= prcCell->bottom; y++)
    {
        for (int x = prcCell->left; x <= prcCell->right; x++)
        {
            if (pcSurface->GetPixel(x, y) & dwMask)
            {
                if (x < iMinX)
                    iMinX = x;
                if (x > iMaxX)
                    iMaxX = x;
                if (y < iMinY)
                    iMinY = y;
                if (y > iMaxY)
                    iMaxY = y;
            }
        }
    }
    if (iMinX > iMaxX)
    {
        int iSwap = iMinX;
        iMinX = iMaxX;
        iMaxX = iSwap;
    }
    if (iMaxY < prcCell->bottom)
        iMaxY = prcCell->bottom;
    ((SRect*)prcGlyph)->Set(iMinX, prcCell->top, iMaxX, iMaxY);
}

// the same for Draw, where the list's Find stays a call
static inline CGfxList* GetDrawBatch(CLinkIDList<CGfxList>* pcBatches, int iFilter, unsigned int dwTex)
{
    unsigned int dwTexture = dwTex;
    CLinkIDNode<CGfxList, unsigned int>* pcBatch = pcBatches[iFilter].Find(dwTexture);
    CGfxList* pcFVF;
    if (pcBatch == NULL || (pcFVF = pcBatch->m_pcItem) == NULL)
    {
        pcBatch = pcBatches[iFilter].AddNode();
        pcBatch->SetNodeID(dwTexture);
        pcFVF = pcBatch->m_pcItem;
        pcFVF->m_ePrimType = D3DPT_TRIANGLELIST;
        pcFVF->SetFVF(D3DFVF_XYZRHW | D3DFVF_DIFFUSE);
        pcFVF->SetTexCount(1);
        pcFVF->Rebuild();
    }
    return pcFVF;
}

// the batch that a string on a layer goes to
static inline CGfxList* GetDrawBatch(CLinkIDList<CGfxList>* pcBatches, const SDxTextDraw* psDraw, CDxTextItem* pcItem)
{
    return GetDrawBatch(pcBatches, psDraw->m_iFilter, pcItem->GetTexID());
}

#line 747
// FUNCTION: AOA_2_8_0 0x554b50
// ?Draw@CDxTextMgr@@QAEXPAUIDirect3DDevice7@@@Z
void CDxTextMgr::Draw(IDirect3DDevice7* piDevice)
{
    if (m_pImageMgr == NULL)
        return;

    // queue a quad for every string on the current layer, batched by texture
    for (CLinkIDNode<SDxTextDraw, unsigned int>* pcDrawNode = m_cLayers[m_iLayer].m_cDraws.m_pcFirstNode;
         pcDrawNode != NULL; pcDrawNode = pcDrawNode->GetNext())
    {
        SDxTextDraw* psDraw = pcDrawNode->GetItem();
        CDxTextNode* pcNode = Find(psDraw->m_dwTextId);
        if (pcNode != NULL)
        {
            CDxTextItem* pcItem = pcNode->m_pcItem;
            if (pcItem->m_bLayered)
            {
                CGfxList* pcFVF = GetDrawBatch(m_acBatches, psDraw, pcItem);
#line 999
                AOA_ASSERT(pcFVF);
                int wVertex = pcFVF->Enable(1);
                pcFVF->SetColor(wVertex, 4, psDraw->m_dwColor);
                pcFVF->SetPosition(wVertex, &psDraw->m_rc, 0, 1.0f);
                pcFVF->SetTexCoords(wVertex, 0, &pcItem->m_sMinUV.u, &pcItem->m_sMaxUV.u);
            }
        }
    }

    CDxRenderStates* pcStates = &g_pcGfx->m_c3DSurface.m_cRenderStates;
    pcStates->Set(D3DRENDERSTATE_SRCBLEND, D3DBLEND_SRCALPHA);
    pcStates->Set(D3DRENDERSTATE_DESTBLEND, D3DBLEND_ONE);
    CDxStageStates* pcStage = &m_pTarget->m_cStageStates;
    pcStage->Set(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
    pcStage->Set(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
    pcStage->Set(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
    pcStage->Set(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
    pcStage->Set(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
    pcStage->Set(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);

    for (unsigned int i = 0; i < 2; i++)
    {
        if (m_acBatches[i].m_uNodeCount == 0)
            continue;
        switch (i)
        {
        case 0:
            pcStage->Set(0, D3DTSS_MINFILTER, D3DTFN_POINT);
            pcStage->Set(0, D3DTSS_MAGFILTER, D3DTFG_POINT);
            break;
        case 1:
            pcStage->Set(0, D3DTSS_MINFILTER, D3DTFN_LINEAR);
            pcStage->Set(0, D3DTSS_MAGFILTER, D3DTFG_LINEAR);
            break;
        }
        for (CLinkIDNode<CGfxList, unsigned int>* pcBatch = m_acBatches[i].m_pcFirstNode;
             pcBatch != NULL; pcBatch = pcBatch->GetNext())
        {
            if (pcBatch->GetItem()->GetVertexCount() != 0)
            {
                m_pImageMgr->SetTexture(pcBatch->GetNodeID(), 0, 0);
                pcBatch->GetItem()->Draw(piDevice, 0);
            }
            pcBatch->GetItem()->Empty();
        }
    }
}

// Template instantiations emitted in this obj (code in UtilCode\LinkList.hpp):
// TEMPLATE: AOA_2_8_0 0x5553b0
// ?AddNode@?$CLinkIDList@VCDxTextItem@@I@@QAEPAV?$CLinkIDNode@VCDxTextItem@@I@@XZ
// TEMPLATE: AOA_2_8_0 0x5559f0
// ?Add@?$CVarArray@USDxGlyph@@@@QAEIIPBUSDxGlyph@@@Z
// TEMPLATE: AOA_2_8_0 0x555820
// ?Remove@?$CVarArray@USDxFont@@@@QAEXJJ@Z
// TEMPLATE: AOA_2_8_0 0x555ba0
// ?Add@?$CVarArray@USDxFont@@@@QAEIIPBUSDxFont@@@Z
// FUNCTION: AOA_2_8_0 0x555ec0
// ??0SDxFont@@QAE@XZ
// TEMPLATE: AOA_2_8_0 0x555110
// ??1?$CVarArray@USDxFont@@@@QAE@XZ
// SYNTHETIC: AOA_2_8_0 0x555510
// ??_G?$CLinkIDNode@VCDxTextItem@@I@@UAEPAXI@Z
// VTABLE: AOA_2_8_0 0x59f638
// class CLinkIDNode<CDxTextItem, unsigned int>
// TEMPLATE: AOA_2_8_0 0x554e20
// ?AddNode@?$CLinkIDList@VCGfxList@@I@@QAEPAV?$CLinkIDNode@VCGfxList@@I@@XZ
// SYNTHETIC: AOA_2_8_0 0x555150
// ??_G?$CLinkIDNode@VCGfxList@@I@@UAEPAXI@Z
// VTABLE: AOA_2_8_0 0x59f628
// class CLinkIDNode<CGfxList, unsigned int>
// TEMPLATE: AOA_2_8_0 0x554f80
// ?AddNode@?$CLinkIDList@USDxTextDraw@@I@@QAEPAV?$CLinkIDNode@USDxTextDraw@@I@@XZ
// SYNTHETIC: AOA_2_8_0 0x555280
// ??_G?$CLinkIDNode@USDxTextDraw@@I@@UAEPAXI@Z
// VTABLE: AOA_2_8_0 0x59f630
// class CLinkIDNode<SDxTextDraw, unsigned int>

// Out-of-line copies of inline and template code that the linker kept
// from this obj (or from an earlier obj with the same code):
// TEMPLATE: AOA_2_8_0 0x555640
// ?Add@?$CVarArray@USLayer@CDxTextMgr@@@@QAEIIPBUSLayer@CDxTextMgr@@@Z

// FUNCTION: AOA_2_8_0 0x556090
// ??1SDxFont@@QAE@XZ

// The layer array's destructor, kept out of line from this obj.
// TEMPLATE: AOA_2_8_0 0x5550d0
// ??1?$CVarArray@USLayer@CDxTextMgr@@@@QAE@XZ

// The glyph array's Remove, kept out of line from this obj.
// TEMPLATE: AOA_2_8_0 0x555f70
// ?Remove@?$CVarArray@USDxGlyph@@@@QAEXJJ@Z

// Compiled from headers in this file:
// TEMPLATE: AOA_2_8_0 0x441aa0
// ?SetNodeID@?$CLinkIDNode@USDxTextDraw@@I@@UAEXABI@Z
// FUNCTION: AOA_2_8_0 0x556080
// ??0SLayer@CDxTextMgr@@QAE@XZ

// The list searches stay calls here.
