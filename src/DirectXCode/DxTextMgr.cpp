// DirectXCode\DxTextMgr.cpp: text strings drawn from bitmap fonts. Only the
// small functions are here so far.
#include "../AoAClientCode/StdAfx.h"
#include "Dx7Api.hpp"

// The surface the strings are rendered onto, with its static init and atexit
// destructor.
// FUNCTION: 0x553080
// FUNCTION: 0x5530a0
CDxSurface g_cTextSurface;               // 0x607a68

// Near miss: only scheduling differs (the original stores the vtable and the
// three flags before it records the m_cText EH state).
// FUNCTION: 0x5530b0
CDxTextItem::CDxTextItem()
{
    m_dwId = 0;
    m_iFont = 0;
    m_bLayered = true;
    m_bUnk88 = 1;
    m_iRefs = 1;
    m_dwWidth = 0x100;
    m_dwHeight = 0x100;
    SetFormat(32, 8);
    m_dwUnk28 = 1;
    m_iNumber = 0x7fffffff;
}

// FUNCTION: 0x5533f0 ??1CDxTextMgr@@QAE@XZ
CDxTextMgr::~CDxTextMgr()
{
}

// FUNCTION: 0x553c10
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

// FUNCTION: 0x5534a0
void CDxTextMgr::SetLayer(int iLayer)
{
    if (iLayer < (int)m_cLayers.m_uCount)
        m_iLayer = iLayer;
}

// FUNCTION: 0x5534c0
int CDxTextMgr::AddLayer()
{
    return m_cLayers.Add(1, NULL);
}

// FUNCTION: 0x5534d0
DWORD* CDxTextMgr::GetInfo(DWORD dwId)
{
    CDxTextNode* pcNode = Find(dwId);
    if (pcNode == NULL)
        return NULL;
    return pcNode->m_pcItem->m_adwInfo;
}

// FUNCTION: 0x553530
bool CDxTextMgr::GetTextInfo(DWORD dwId, SDxTextInfo* psRetInfo)
{
#line 120
    AOA_ASSERT(psRetInfo);
    CDxTextNode* pcNode = Find(dwId);
    if (pcNode == NULL)
        return false;
    CDxTextItem* pcItem = pcNode->m_pcItem;
    psRetInfo->m_adwInfo[0] = pcItem->m_adwInfo[0];
    psRetInfo->m_adwInfo[1] = pcItem->m_adwInfo[1];
    psRetInfo->m_adwUnk08[0] = pcItem->m_adwUnk70[0];
    psRetInfo->m_adwUnk08[1] = pcItem->m_adwUnk70[1];
    psRetInfo->m_adwUnk08[2] = pcItem->m_adwUnk70[2];
    psRetInfo->m_adwUnk08[3] = pcItem->m_adwUnk70[3];
    psRetInfo->m_dwFrame = pcItem->GetFrame(0)->m_dwHandle;
    return true;
}

// FUNCTION: 0x5543e0
void CDxTextMgr::RemoveText(DWORD dwId)
{
    CDxTextNode* pcNode = Find(dwId);
    CDxTextItem* pcItem = pcNode->m_pcItem;
    if (pcItem->m_iRefs > 0)
        pcItem->m_iRefs--;
    CLinkIDNode<SDxTextDraw, unsigned int>* pcDraw;
    for (pcDraw = m_cLayers[m_iLayer].m_pcFirstNode; pcDraw != NULL; pcDraw = pcDraw->m_pcNext)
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

// FUNCTION: 0x554480
void CDxTextMgr::Measure(const char* pcText, int iFont, SIZE* pSize)
{
    Measure(pcText, &m_cFonts[iFont], pSize);
}

// FUNCTION: 0x5544a0 ?Measure@CDxTextMgr@@QAEXPBDPAUSDxFont@@PAUtagSIZE@@@Z
void CDxTextMgr::Measure(const char* pcText, SDxFont* psFont, SIZE* pSize)
{
    unsigned int i = 0;
    unsigned int uLen = pcText ? strlen(pcText) : 0;
    int iWidth = 0;
    int iHeight = 0;
    pSize->cx = 0;
    pSize->cy = 0;
    for (; i < uLen; i++)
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

// FUNCTION: 0x554540 ?RenderText@CDxTextMgr@@QAEXPAVCDxTextItem@@_N@Z
void CDxTextMgr::RenderText(CDxTextItem* pcItem, bool bResize)
{
    if (m_pTarget == NULL || m_pImageMgr == NULL || !g_pDx7Api->m_bActive)
        return;
    Measure(pcItem->m_cText, &m_cFonts[pcItem->m_iFont], &pcItem->m_size);
    if (bResize)
        pcItem->Resize(pcItem->m_size.cx, pcItem->m_size.cy, 0);
    CDxSurface* pcSurface = pcItem->GetFrame(0)->m_pcSurface;
    RECT* prc = pcItem->GetFrameRect(0);
    int iWidth = prc->right - prc->left + 1;
    HRESULT hr = pcSurface->Fill(prc, 0);
    if (hr != DD_OK)
        g_cLog.Printf("Warning (CDxTextMgr::ClearTextSurface) clear failed HRESULT(%s).",
                      DxErrorString(hr));
    DrawString(&pcItem->m_cText, pcSurface, prc, pcItem->m_iFont, 0);
    if (pcItem->m_size.cx <= iWidth)
        iWidth = pcItem->m_size.cx;
    RECT* prcTex = pcItem->GetTextureRect(0);
    float fTexW = (float)(prcTex->right - prcTex->left + 1);
    float fTexH = (float)(prcTex->bottom - prcTex->top + 1);
    pcItem->m_afUV[0] = pcItem->m_afUV[2] = prc->left / fTexW;
    pcItem->m_afUV[1] = pcItem->m_afUV[3] = prc->top / fTexH;
    pcItem->m_afUV[2] += iWidth / fTexW;
    pcItem->m_afUV[3] += pcItem->m_size.cy / fTexH;
}

// FUNCTION: 0x554680
void CDxTextMgr::ClearTextSurface(CDxSurface* pcSurface, RECT* prc)
{
    HRESULT hr = pcSurface->Fill(prc, 0);
    if (hr != DD_OK)
        g_cLog.Printf("Warning (CDxTextMgr::ClearTextSurface) clear failed HRESULT(%s).",
                      DxErrorString(hr));
}

// The node with ID uId, or NULL (the list's Find, open-coded).
template <class T>
inline CLinkIDNode<T, unsigned int>* FindNode(CLinkIDList<T>* pcList, unsigned int uId)
{
    for (CLinkIDNode<T, unsigned int>* pcNode = pcList->m_pcFirstNode; pcNode != NULL;
         pcNode = pcNode->m_pcNext)
    {
        if (pcNode->m_cID == uId)
            return pcNode;
    }
    return NULL;
}

// FUNCTION: 0x5541e0 ?PlaceText@CDxTextMgr@@QAEXHPAVCDxTextItem@@KKPAUtagPOINT@@_NH@Z
void CDxTextMgr::PlaceText(int iLayer, CDxTextItem* pcItem, DWORD dwColor, DWORD dwUnused,
                           POINT* ppt, bool bLinear, int iAlign)
{
    RECT* prcFrame = pcItem->GetFrameRect(0);
    int iWidth = prcFrame->right - prcFrame->left + 1;
    if ((int)pcItem->m_adwInfo[0] < iWidth)
        iWidth = pcItem->m_adwInfo[0];
    int iHeight = pcItem->m_adwInfo[1];
    SRect rc;
    rc.left = ppt->x;
    rc.top = ppt->y;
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
        CLinkIDList<SDxTextDraw>* pcLayer = &m_cLayers[iLayer];
        CLinkIDNode<SDxTextDraw, unsigned int>* pcNode = FindNode(pcLayer, pcItem->m_dwId);
        if (pcNode == NULL)
        {
            pcNode = pcLayer->AddNode();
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
    int iFilter = bLinear ? 1 : 0;
    DWORD dwTexture = pcItem->GetFrame(0)->m_dwHandle;
    CLinkIDList<CGfxList>* pcBatches = &m_acBatches[iFilter];
    CLinkIDNode<CGfxList, unsigned int>* pcBatch = FindNode(pcBatches, dwTexture);
    CGfxList* pcFVF;
    if (pcBatch == NULL || (pcFVF = pcBatch->m_pcItem) == NULL)
    {
        pcBatch = pcBatches->AddNode();
        pcBatch->SetNodeID(dwTexture);
        pcFVF = pcBatch->m_pcItem;
        pcFVF->m_ePrimType = D3DPT_TRIANGLELIST;
        pcFVF->SetFVF(D3DFVF_XYZRHW | D3DFVF_DIFFUSE);
        pcFVF->SetTexCount(1);
        pcFVF->Rebuild();
#line 607
        AOA_ASSERT(pcFVF);
    }
    WORD wVertex = pcFVF->Enable(1);
    pcFVF->SetColor(wVertex, 4, dwColor);
    pcFVF->SetPosition(wVertex, &rc, 0, 1.0f);
    pcFVF->SetTexCoords(wVertex, 0, &pcItem->m_afUV[0], &pcItem->m_afUV[2]);
}

// FUNCTION: 0x554b50
void CDxTextMgr::Draw(IDirect3DDevice7* piDevice)
{
    if (m_pImageMgr == NULL)
        return;

    // queue a quad for every string on the current layer, batched by texture
    for (CLinkIDNode<SDxTextDraw, unsigned int>* pcDrawNode = m_cLayers[m_iLayer].m_pcFirstNode;
         pcDrawNode != NULL; pcDrawNode = pcDrawNode->m_pcNext)
    {
        SDxTextDraw* psDraw = pcDrawNode->m_pcItem;
        CDxTextNode* pcNode = Find(psDraw->m_dwTextId);
        if (pcNode != NULL)
        {
            CDxTextItem* pcItem = pcNode->m_pcItem;
            if (pcItem->m_bLayered)
            {
                DWORD dwTexture = pcItem->GetFrame(0)->m_dwHandle;
                CLinkIDList<CGfxList>* pcBatches = &m_acBatches[psDraw->m_iFilter];
                CLinkIDNode<CGfxList, unsigned int>* pcBatch = pcBatches->Find(dwTexture);
                CGfxList* pcFVF;
                if (pcBatch == NULL || (pcFVF = pcBatch->m_pcItem) == NULL)
                {
                    pcBatch = pcBatches->AddNode();
                    pcBatch->SetNodeID(dwTexture);
                    pcFVF = pcBatch->m_pcItem;
                    pcFVF->m_ePrimType = D3DPT_TRIANGLELIST;
                    pcFVF->SetFVF(D3DFVF_XYZRHW | D3DFVF_DIFFUSE);
                    pcFVF->SetTexCount(1);
                    pcFVF->Rebuild();
#line 999
                    AOA_ASSERT(pcFVF);
                }
                WORD wVertex = pcFVF->Enable(1);
                pcFVF->SetColor(wVertex, 4, psDraw->m_dwColor);
                pcFVF->SetPosition(wVertex, &psDraw->m_rc, 0, 1.0f);
                pcFVF->SetTexCoords(wVertex, 0, &pcItem->m_afUV[0], &pcItem->m_afUV[2]);
            }
        }
    }

    CDxRenderStates* pcStates = &g_pDx7Api->m_c3DSurface.m_cRenderStates;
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
        CLinkIDList<CGfxList>* pcBatches = &m_acBatches[i];
        if (pcBatches->m_uNodeCount == 0)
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
        for (CLinkIDNode<CGfxList, unsigned int>* pcBatch = pcBatches->m_pcFirstNode;
             pcBatch != NULL; pcBatch = pcBatch->m_pcNext)
        {
            if (pcBatch->m_pcItem->GetVertexCount() != 0)
            {
                m_pImageMgr->SetTexture(pcBatch->m_cID, 0, 0);
                pcBatch->m_pcItem->Draw(piDevice, 0);
            }
            pcBatch->m_pcItem->Empty();
        }
    }
}

// FUNCTION: 0x553f60
void CDxTextMgr::SetText(DWORD dwId, const char* pcText)
{
    CDxTextNode* pcNode = Find(dwId);
    if (pcNode == NULL)
        return;
    CDxTextItem* pcItem = pcNode->m_pcItem;
    if (!(pcItem->m_cText == pcText))
    {
        pcItem->m_cText = pcText ? pcText : "";
        RenderText(pcItem, false);
    }
}

// FUNCTION: 0x554030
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

// FUNCTION: 0x5540e0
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

// FUNCTION: 0x5546c0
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

// Template instantiations emitted in this obj (code in UtilCode\LinkList.hpp):
// FUNCTION: 0x554e20 ?AddNode@?$CLinkIDList@VCGfxList@@I@@QAEPAV?$CLinkIDNode@VCGfxList@@I@@XZ
// FUNCTION: 0x555150 ??_G?$CLinkIDNode@VCGfxList@@I@@UAEPAXI@Z
// FUNCTION: 0x554f80 ?AddNode@?$CLinkIDList@USDxTextDraw@@I@@QAEPAV?$CLinkIDNode@USDxTextDraw@@I@@XZ
// FUNCTION: 0x555280 ??_G?$CLinkIDNode@USDxTextDraw@@I@@UAEPAXI@Z

// Out-of-line copies of inline and template code that the linker kept
// from this obj (or from an earlier obj with the same code):
// FUNCTION: 0x555640 ?Add@?$CVarArray@V?$CLinkIDList@USDxTextDraw@@I@@@@QAEIIPBV?$CLinkIDList@USDxTextDraw@@I@@@Z

// FUNCTION: 0x556090 ??1SDxFont@@QAE@XZ
SDxFont::~SDxFont()
{
}

// The layer array's destructor, kept out of line from this obj.
// FUNCTION: 0x5550d0 ??1?$CVarArray@V?$CLinkIDList@USDxTextDraw@@I@@@@QAE@XZ

// The glyph array's Remove, kept out of line from this obj. Near miss: the
// original copies each 0x18-byte glyph with six movs, ours with rep movsd.
// FUNCTION: 0x555f70 ?Remove@?$CVarArray@USDxGlyph@@@@QAEXJJ@Z

// Compiled from headers in this file:
// FUNCTION: 0x441aa0 ?SetNodeID@?$CLinkIDNode@USDxTextDraw@@I@@UAEXABI@Z
// FUNCTION: 0x556080 ??0?$CLinkIDList@USDxTextDraw@@I@@QAE@XZ
