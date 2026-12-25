// AoAClientCode\UserListDx.cpp: the in-game roster window (CTimeWinDx,
// ctor 0x47dad0). Only the per-frame update is decompiled so far.
#include "StdAfx.h"
#define LINKLIST_DEFINE_FIND
#include "AoAScene.h"
#include "../DirectXCode/Dx7Api.hpp"

// FUNCTION: 0x47f750
void CTimeWinDx::Update(DWORD dwNow)
{
    if (m_cPanels.m_pacList[TIMEWIN_PANEL_FADING].m_bDirty)
        Unknown482300(dwNow);
    if (m_cPanels.m_pacList[TIMEWIN_PANEL_LIST].m_bDirty)
        Unknown481ee0(dwNow);
}

// FUNCTION: 0x483280
void CTimeWinDx::Draw(IDirect3DDevice7* piDevice)
{
    if (!m_bShown)
        return;
    CDxRenderStates* pcStates = &g_pDx7Api->m_c3DSurface.m_cRenderStates;
    CDxStageStates* pcStages = &m_pc3D->m_cStageStates;
    pcStates->Set(D3DRENDERSTATE_SRCBLEND, D3DBLEND_SRCALPHA);
    pcStates->Set(D3DRENDERSTATE_DESTBLEND, D3DBLEND_INVSRCALPHA);
    pcStates->Set(D3DRENDERSTATE_ZENABLE, FALSE);
    pcStates->Set(D3DRENDERSTATE_ALPHABLENDENABLE, TRUE);
    pcStages->Set(0, D3DTSS_COLOROP, D3DTOP_SELECTARG2);
    pcStages->Set(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
    pcStages->Set(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG2);
    pcStages->Set(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
    m_cFrame.Draw(piDevice, -1);
    pcStages->Set(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
    pcStages->Set(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
    pcStages->Set(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
    pcStages->Set(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
    pcStages->Set(0, D3DTSS_MINFILTER, D3DTFN_POINT);
    pcStages->Set(0, D3DTSS_MAGFILTER, D3DTFG_POINT);
    for (unsigned int i = 0; i < m_cItems.m_uCount; i++)
    {
        SItem* psItem = &m_cItems.m_pacList[i];
        if (psItem->m_bShown)
        {
            g_pDx7Api->m_pImageMgr->SetTexture(psItem->m_dwTexture, 0, 0);
            int iVertices = psItem->m_iVertices;
            if (m_cScrollBar.m_bShown && m_uHighlight == i)
                iVertices += 4;
            psItem->m_cList.DrawCount(piDevice, iVertices, (iVertices >> 2) * 6, 0);
        }
    }
    m_cTexture.Select(0);
    m_cBackground.Draw(piDevice, 0);
    int iVertices = 0;
    for (unsigned int j = 0; j < TIMEWIN_PANEL_COUNT; j++)
    {
        if (m_cPanels.m_pacList[j].m_bShown)
        {
            iVertices += 4;
            if (j == TIMEWIN_PANEL_THUMB)
                iVertices += 8;
        }
    }
    m_cRows.DrawCount(piDevice, iVertices, (iVertices >> 2) * 6, 0);
    pcStates->Set(D3DRENDERSTATE_ALPHABLENDENABLE, FALSE);
    pcStates->Set(D3DRENDERSTATE_ZENABLE, TRUE);
}

// FUNCTION: 0x4824e0
void CTimeWinDx::ScrollTo(SGfxScrollPos* psPos)
{
    int iVisible = m_iViewHeight / m_iLineHeight;
    int iRange = (m_cLines.m_uNodeCount - iVisible) * m_iLineHeight;
    if (iRange < 0)
        iRange = 0;
    int iSpan = psPos->m_iPos + (m_iTrackLength - psPos->m_iThumb) - 1;
    int iTop;
    if (iSpan > 0)
        iTop = (psPos->m_iPos - m_iTrackTop) * iRange / (m_iLineHeight * iSpan);
    else
        iTop = 0;
    if (m_iTopLine != iTop)
    {
        m_iTopLine = iTop;
        int i = 0;
        for (CLinkIDNode<STimeWinLine, unsigned int>* pcNode = m_cLines.m_pcFirstNode; pcNode != NULL; pcNode = pcNode->m_pcNext, i++)
        {
            if (i < m_iTopLine || i >= m_iTopLine + iVisible)
                pcNode->m_pcItem->m_iText = -1;
        }
        Unknown4813d0();
    }
    Unknown481550();
}

// FUNCTION: 0x482760 ?OnNotify@CTimeWinDx@@UAEXPAUSGfxNotifySender@@PAUSGfxScrollPos@@@Z
void CTimeWinDx::OnNotify(SGfxNotifySender* psSender, SGfxScrollPos* psPos)
{
    if ((psSender->m_dwTag & ~0xff) == TIMEWIN_SCROLL_TAG)
        ScrollTo(psPos);
}

// FUNCTION: 0x47fbe0
void CTimeWinDx::Refresh(STimeWinSource* psSource)
{
    if (psSource == NULL)
        return;
    CLinkIDNode<STimeWinLine, unsigned int>* pcNode = m_cLines.Find(psSource->m_dwId);
    if (pcNode == NULL)
        return;
    STimeWinLine* psLine = pcNode->m_pcItem;
    if (psLine->Unknown47d820(m_dwGroup))
    {
        CLinkIDNode<STimeWinGroup, unsigned int>* pcGroup = m_cGroups.Find(m_dwGroup);
        STimeWinGroup* psGroup = pcGroup != NULL ? pcGroup->m_pcItem : NULL;
        Unknown47fc70(m_dwGroup, psGroup->m_byKind);
    }
    Unknown4813d0();
}

// FUNCTION: 0x4819f0
void CTimeWinDx::LayoutButtons(RECT* prc)
{
    if (m_cButtons.m_uCount == 0)
        return;
    CGfxWinBody* pcButton = &m_cButtons.m_pacList[0];
    pcButton->SetPos(m_iUnk47c + m_iUnk474, prc->bottom - prc->top - 9);
    pcButton->SetSize(prc->right - m_iUnk47c - prc->left - m_iUnk474 + 1, 20);
    pcButton = &m_cButtons.m_pacList[1];
    pcButton->SetPos(m_rcWindow.right - m_rcWindow.left - 14, -15);
    pcButton->SetSize(30, 30);
    pcButton = &m_cButtons.m_pacList[2];
    pcButton->SetPos(m_iUnk47c, m_rcWindow.bottom - m_iUnk448 - m_rcWindow.top - 9);
    pcButton->SetSize(m_iUnk474, 35);
}

// FUNCTION: 0x4823f0 ?UpdateThumb@CTimeWinDx@@QAEXXZ
// Near-miss: our build keeps the line count in a register across the m_iThumbLength
// store; the original reloads it.
void CTimeWinDx::UpdateThumb()
{
    int iView = m_iViewHeight;
    int iTotal = (int)m_cLines.m_uNodeCount * m_iLineHeight;
    if (iTotal < iView)
        iTotal = iView;
    if (iTotal == 0)
        return;
    m_iThumbLength = m_iTrackLength * iView / iTotal;
    CGfxPanel* pcThumb = &m_cPanels.m_pacList[TIMEWIN_PANEL_THUMB];
    if (m_iThumbLength < 20)
        m_iThumbLength = 20;
    int iFree = m_iTrackLength - m_iThumbLength;
    if (iFree < 0)
        iFree = 0;
    int iLines = (int)m_cLines.m_uNodeCount - iView / m_iLineHeight - 1;
    int iPos;
    if (iLines < 0 || iLines == 0)
        iPos = 0;
    else
        iPos = m_iTopLine * iFree / iLines;
    pcThumb->SetSize(pcThumb->m_rcWindow.right - pcThumb->m_rcWindow.left + 1, m_iThumbLength);
    pcThumb->SetPos(m_rcWindow.right - m_iUnk444 - pcThumb->m_rcWindow.right - m_rcWindow.left + pcThumb->m_rcWindow.left,
                    m_iTrackTop + iPos);
}

// FUNCTION: 0x482300 ?Unknown482300@CTimeWinDx@@QAEXK@Z
// Near-miss: the original moves the "not started" (uElapsed = 0) block to the
// end of the function; neither if/else order nor an inline helper does that here.
void CTimeWinDx::Unknown482300(DWORD dwNow)
{
    CGfxPanel* pcPanel = &m_cPanels.m_pacList[TIMEWIN_PANEL_FADING];
    unsigned int uElapsed;
    if (pcPanel->m_dwFadeStart == 0)
        uElapsed = 0;
    else
    {
        uElapsed = dwNow - pcPanel->m_dwFadeStart;
        if (uElapsed > 200)
            uElapsed = 200;
    }
    DWORD dwColor = pcPanel->m_bHighlight ? 0xff00ff : 0xffffff;
    if (!pcPanel->m_bFadeOut)
    {
        if (pcPanel->m_bDirty)
        {
            if (uElapsed == 0)
                pcPanel->Show(true);
            m_cRows.SetColor(pcPanel->m_iFirstVertex, 4, (uElapsed * 255 / 200) << 24 | dwColor);
        }
    }
    else if (pcPanel->m_bDirty)
    {
        if (uElapsed == 200)
            pcPanel->Show(false);
        m_cRows.SetColor(pcPanel->m_iFirstVertex, 4, ((51000 - uElapsed * 255) / 200) << 24 | dwColor);
    }
    if (pcPanel->m_dwFadeStart == 0)
        pcPanel->m_dwFadeStart = dwNow;
    if (uElapsed == 200)
        pcPanel->m_bDirty = false;
}

// FUNCTION: 0x47f6a0 ?SetUnk434@CTimeWinDx@@QAEX_N@Z
// Near miss: the original adds the widths in source order starting from
// m_iMinWidth; VC6 reassociates ours (every form tried gives the same code).
void CTimeWinDx::SetUnk434(bool bOn)
{
    if (m_bUnk434 != bOn)
    {
        CGfxPanel* pacPanels = m_cPanels.m_pacList;
        if (bOn)
            SetMinSize(m_iMinWidth + (pacPanels[5].m_rcWindow.right - pacPanels[5].m_rcWindow.left + 1)
                       + (pacPanels[6].m_rcWindow.right - pacPanels[6].m_rcWindow.left + 1), m_iMinHeight);
    }
    m_bUnk434 = bOn;
    if (bOn)
    {
        m_cPanels[16].Show(true);
        m_cPanels[15].Show(true);
        Unknown480630(6, m_bUnk481);
        Unknown480630(5, m_bUnk480);
    }
}
