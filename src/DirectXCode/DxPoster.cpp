// The camera-facing pictures of an object (original:
// D:\dv\aoa\src\DirectXCode\DxPoster.cpp).
#include "../AoAClientCode/StdAfx.h"
#include <math.h>
#include <d3d.h>
#include "../UtilCode/AoAAssert.hpp"
#include "DxPoster.hpp"
#include "../GfxCode/GfxDummy.hpp"

unsigned int CDxPoster::s_uNextGroup = 1;
bool CDxPoster::s_bFrozen = false;

// FUNCTION: 0x53dcc0 ??0CDxPoster@@QAE@XZ
CDxPoster::CDxPoster()
{
    m_dwFrame = 0;
    m_bChanged = false;
    m_dwUnk30 = 0;
}

// FUNCTION: 0x53dd50 ??1CDxPoster@@QAE@XZ
CDxPoster::~CDxPoster()
{
}

// FUNCTION: 0x53de30 ?FindGroup@CDxPoster@@QAEPAUSDxPosterGroup@@IPBD_N@Z
SDxPosterGroup* CDxPoster::FindGroup(unsigned int uId, const char* pcName, bool bAdd)
{
    if (uId != 0)
    {
        for (unsigned int i = 0; i < m_cGroups.m_uCount; i++)
            if (m_cGroups[i].m_uId == uId)
                return &m_cGroups[i];
    }
    if (pcName != NULL)
    {
        for (unsigned int i = 0; i < m_cGroups.m_uCount; i++)
            if (m_cGroups[i].m_cName.Compare(pcName, false))
                return &m_cGroups[i];
    }
    if (bAdd)
    {
        SDxPosterGroup* psGroup = &m_cGroups[m_cGroups.Add(1, NULL)];
        psGroup->m_uId = s_uNextGroup++;
        psGroup->m_cName.Set(pcName);
        if (g_pDx7Api->m_bActive)
            psGroup->m_dwTexture = g_pDx7Api->m_pImageMgr->Load(pcName, 0, 0, 0);
        return psGroup;
    }
    return NULL;
}

// FUNCTION: 0x53df20 ?Add@CDxPoster@@QAEPAVCDxQuad@@PBD0K@Z
// Near miss: 8 bytes, three registers rotated from the push of pcName on.
CDxQuad* CDxPoster::Add(const char* pcName, const char* pcTexture, DWORD dwUnused)
{
    unsigned int uSlot;
    CDxQuad* pcQuad = m_cQuads.AddNew(&uSlot);
    uSlot++;
    pcQuad->m_uId = uSlot;
    pcQuad->m_cName.Set(pcName);
    m_cOrder.Add(SSortItem(0, uSlot));
    SDxPosterGroup* psGroup = FindGroup(0, pcTexture, true);
#line 429 "D:\\dv\\aoa\\src\\DirectXCode\\DxPoster.cpp"
    AOA_ASSERT(psGroup);
    pcQuad->m_dwTexture = psGroup->m_dwTexture;

    SDxFVFLook sLook;
    sLook.m_bUnk10 = true;
    sLook.m_dwFVF = CGfxList::MakeFVF(false, true, false, false, 1);
    sLook.m_dwTexture = psGroup->m_dwTexture;
    CDxStageStates::MakeList(&sLook.m_acStageStates[0], true, true, false, true);
    CDxRenderStates::MakeList(&sLook.m_cStates, true, false, -1.0f);
    sLook.m_cStates.Add(SMeshState(D3DRENDERSTATE_LIGHTING, FALSE));
    sLook.m_cStates.Add(SMeshState(D3DRENDERSTATE_ZENABLE, FALSE));
    pcQuad->m_uBlock = g_pDx7Api->m_cQuadBlocks.Add(sLook, 0, pcQuad);
    return pcQuad;
}

// FUNCTION: 0x53e190 ?AddDummy@CDxPoster@@QAEPAVCDxQuad@@PAVCGfxDummy@@@Z
// Near miss: the exe expands the destructor of sLook.m_cStates too, and so
// keeps 0 in ebx and this on the stack.
CDxQuad* CDxPoster::AddDummy(CGfxDummy* pcDummy)
{
    unsigned int uSlot;
    CDxQuad* pcQuad = m_cQuads.AddNew(&uSlot);
    uSlot++;
    pcQuad->m_uId = uSlot;
    pcQuad->m_cName.Set(pcDummy->m_cName.Str());
    m_cOrder.Add(SSortItem(0, uSlot));
    SDxPosterGroup* psGroup = FindGroup(0, pcDummy->m_cUnk224.Str(), true);
#line 457 "D:\\dv\\aoa\\src\\DirectXCode\\DxPoster.cpp"
    AOA_ASSERT(psGroup);
    pcQuad->m_dwTexture = psGroup->m_dwTexture;
    SDxTexFrame* pcFrame = GetFrame(psGroup->m_dwTexture);
    if (pcFrame != NULL)
    {
        SIZE sSize = pcFrame->GetSize();
        pcQuad->SetPart(SFVFUV(pcDummy->m_sSrc.left / (float)sSize.cx, pcDummy->m_sSrc.top / (float)sSize.cy),
            SFVFUV((pcDummy->m_sSrc.right + 1) / (float)sSize.cx, (pcDummy->m_sSrc.bottom + 1) / (float)sSize.cy));
    }
    pcQuad->m_bTurns = (pcDummy->m_dwUnk210 >> 2) & 1;
    pcQuad->m_bUpright = (pcDummy->m_dwUnk210 >> 1) & 1;
    pcQuad->m_sColor = pcDummy->m_sColor;

    SDxFVFLook sLook;
    sLook.m_bUnk10 = true;
    sLook.m_dwFVF = CGfxList::MakeFVF(false, true, false, false, 1);
    sLook.m_dwTexture = psGroup->m_dwTexture;
    for (unsigned int i = 0; i < SDxFVFLook::ceTSSCount; i++)
        sLook.m_acStageStates[i] = (CSimpleVarArray<SMeshState>&)pcDummy->m_cStageStates[i];
    sLook.m_cStates = (CSimpleVarArray<SMeshState>&)pcDummy->m_cStates;
    pcQuad->m_uBlock = g_pDx7Api->m_cQuadBlocks.Add(sLook, 0, pcQuad);
    return pcQuad;
}

// FUNCTION: 0x53e580 ?GetSize@CDxSurface@@QAE?AVCSize@@XZ

// FUNCTION: 0x53e5a0 ?Clear@CDxPoster@@QAEXXZ
void CDxPoster::Clear()
{
    m_cOrder.RemoveAll();
    m_cQuads.DeleteAll();
}

// FUNCTION: 0x53e630 ?Show@CDxPoster@@QAEXI_N@Z
void CDxPoster::Show(unsigned int uQuad, bool bShown)
{
    if (uQuad == 0)
        return;
    CDxQuad* pcQuad = GetQuad(uQuad);
    if (pcQuad != NULL)
    {
        pcQuad->m_bShown = bShown;
        m_bChanged = true;
    }
}

// FUNCTION: 0x53e670 ?Update@CDxPoster@@QAEXPAUSView@CDx7Api@@PAVCFrame@@@Z
void CDxPoster::Update(CDx7Api::SView* psView, CFrame* pcFrame)
{
    if (s_bFrozen)
        return;
    m_dwFrame = psView->m_dwTime;
    for (CDxQuad* pcQuad = m_cQuads.GetFirst(); pcQuad != NULL; pcQuad = m_cQuads.GetNext())
        pcQuad->Update(psView, pcFrame);
    m_bChanged = false;
}

// FUNCTION: 0x53e700 ??1?$CVarArray@USDxPosterGroup@@@@QAE@XZ
// FUNCTION: 0x53e740 ?Add@?$CVarArray@USDxPosterGroup@@@@QAEIIPBUSDxPosterGroup@@@Z
// FUNCTION: 0x53e950 ??1?$CIndexList@VCDxQuad@@@@QAE@XZ
