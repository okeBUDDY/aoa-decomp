// DirectXCode\DxTex.cpp: textures made of frames. Only the small functions
// are here so far.
#define LINKLIST_DEFINE_FIND
#include "../AoAClientCode/StdAfx.h"
#include "Dx7Api.hpp"

// A surface this file keeps; what it is for is not known yet (name placeholder).
// at 0x607900; its static init and atexit destructor:
// FUNCTION: 0x54e3c0
// FUNCTION: 0x54e3e0
CDxSurface g_cDxTexSurface;

// FUNCTION: 0x54e3f0
CDxTex::CDxTex()
    : m_cUnk2c(true)
{
    m_pcMgr = NULL;
    m_dwCurFrame = 0;
    m_uBitCount = 0;
    m_b3DDevice = false;
    m_uAlphaBits = 0;
    m_dwWidth = 0;
    m_dwHeight = 0;
    m_pcSurface = NULL;
    m_dwUnk28 = 0;
    m_cUnk2c.SetSize(4);
    m_cUnk2c.Zero();
}

// FUNCTION: 0x54e4c0 ??_GCDxTex@@UAEPAXI@Z
// FUNCTION: 0x54e4e0
CDxTex::~CDxTex()
{
    CLinkIDNode<SDxTexFrameRef, unsigned int>* pcNode = m_cFrames.m_pcFirstNode;
    while (pcNode != NULL)
    {
        CLinkIDNode<SDxTexFrameRef, unsigned int>* pcNext = pcNode->m_pcNext;
        SDxTexFrame* pcFrame = pcNode->m_pcItem->m_pFrame;
        DWORD dwId = pcNode->m_pcItem->m_dwUnk04;
        CVarArray<DWORD> cIds(true);
        for (CLinkIDNode<SDxTexFrameRef, unsigned int>* pcOther = m_cFrames.m_pcFirstNode;
             pcOther != NULL; pcOther = pcOther->m_pcNext)
            cIds.Add(1, &pcOther->m_pcItem->m_dwUnk04);
        if (dwId == 0)
        {
            for (unsigned int i = 0; i < cIds.GetCount(); i++)
                if (pcFrame->m_cUses.Find(cIds[i]) != NULL)
                    pcFrame->Release(cIds[i], 0);
        }
        else
            pcFrame->Release(dwId, 0);
        delete pcNode;
        pcNode = pcNext;
    }
}

// FUNCTION: 0x54e6d0
void CDxTex::SetSlot(unsigned int idx, DWORD val)
{
    if (idx < m_cUnk2c.m_uCount)
        m_cUnk2c.m_pacList[idx] = val;
}

// Defined further down in the original file (its assert is at line 1133).
inline void SDxTexFrame::Select(DWORD dwStage)
{
#line 1133
    AOA_ASSERT(m_pcMgr);
    m_pcMgr->Bind(this, dwStage);
}

// FUNCTION: 0x54e6f0
bool CDxTex::Select(DWORD dwId)
{
    if (dwId == 0)
        dwId = m_dwCurFrame;
    CDxStageStates* pcStages = &g_pDx7Api->m_c3DSurface.m_cStageStates;
    CLinkIDNode<SDxTexFrameRef, unsigned int>* pcNode = m_cFrames.Find(dwId);
    if (pcNode)
    {
        SDxTexFrame* pcTex = pcNode->m_pcItem->m_pFrame;
#line 89
        AOA_ASSERT(pcTex);
        pcTex->Select(0);
    }
    else
        pcStages->Set(0, D3DTSS_COLOROP, D3DTOP_DISABLE);
    if (m_pcMgr)
    {
        for (unsigned int i = 1; i < m_cUnk2c.m_uCount; i++)
        {
            SDxTexFrame* pcTex = m_pcMgr->Find(m_cUnk2c[i], 0);
            if (!pcTex)
            {
                pcStages->Set(i, D3DTSS_COLOROP, D3DTOP_DISABLE);
                break;
            }
            m_pcMgr->Bind(pcTex, i);
        }
    }
    return true;
}

// FUNCTION: 0x54e840
void CDxTex::SetFormat(unsigned int uBitCount, unsigned int uAlphaBits)
{
    if (uBitCount == 0 && g_pDx7Api->m_bActive)
        uBitCount = g_pDx7Api->m_cPrimary.m_uBitCount;
    m_uBitCount = uBitCount;
    m_uAlphaBits = (uBitCount == 32) ? 8 : uAlphaBits;
}

// FUNCTION: 0x54e880
void CDxTex::SetSurface(CDxSurface* pcSurface)
{
    m_pcSurface = pcSurface;
    if (pcSurface)
    {
        m_uBitCount = pcSurface->m_uBitCount;
        m_uAlphaBits = pcSurface->GetAlphaBits();
    }
}

// FUNCTION: 0x54e8d0 ?IsCompatible@CDxTex@@QAE_NPAVCDxSurface@@@Z
bool CDxTex::IsCompatible(CDxSurface* pcSurface)
{
    if (m_b3DDevice != (bool)((pcSurface->m_cSurfaceList[pcSurface->m_uCurrent].m_ddsd.ddsCaps.dwCaps
                         >> 13) & 1))
        return false;
    unsigned int uAlphaBits = m_uAlphaBits;
    unsigned int uBitCount = m_uBitCount;
    if (uBitCount == 0)
        uBitCount = g_pDx7Api->m_cPrimary.m_uBitCount;
    if (uBitCount == 32)
    {
        if (uAlphaBits == 0)
            uAlphaBits = 8;
    }
    else if (uAlphaBits == 0)
        goto check;
    if (uAlphaBits > g_cDxSettings.m_uMaxAlphaBits)
    {
        uAlphaBits = g_cDxSettings.m_uMaxAlphaBits;
        if (uAlphaBits < 8)
            uBitCount = 16;
    }
check:
    unsigned int uSurfAlpha = pcSurface->GetAlphaBits();
    bool bSize = !m_dwWidth || !m_dwHeight ||
        (m_dwWidth == pcSurface->m_dwSurfWidth && m_dwHeight == pcSurface->m_dwSurfHeight);
    if (uBitCount == pcSurface->m_uBitCount && uAlphaBits == uSurfAlpha && bSize &&
        pcSurface->m_dwUnk14 == m_dwUnk28)
        return true;
    return false;
}

// FUNCTION: 0x54e800
SDxTexFrame* CDxTex::GetFrame(DWORD dwId)
{
    if (dwId == 0)
        dwId = m_dwCurFrame;
    CLinkIDNode<SDxTexFrameRef, unsigned int>* pcNode = m_cFrames.Find(dwId);
    if (pcNode && pcNode->m_pcItem)
        return pcNode->m_pcItem->m_pFrame;
    return 0;
}

// FUNCTION: 0x54ece0
RECT* CDxTex::GetFrameRect(DWORD dwId)
{
    if (dwId == 0)
        dwId = m_dwCurFrame;
    CLinkIDNode<SDxTexFrameRef, unsigned int>* pcNode = m_cFrames.Find(dwId);
#line 364
    AOA_ASSERT(pcNode);
    return &pcNode->m_pcItem->m_rc;
}

// FUNCTION: 0x54ed40
RECT* CDxTex::GetTextureRect(DWORD dwId)
{
    if (dwId == 0)
        dwId = m_dwCurFrame;
    CLinkIDNode<SDxTexFrameRef, unsigned int>* pcNode = m_cFrames.Find(dwId);
#line 374
    AOA_ASSERT(pcNode);
    return &pcNode->m_pcItem->m_pFrame->m_pcSurface->m_rcArea;
}
