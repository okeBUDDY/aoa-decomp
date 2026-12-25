// D:\dv\aoa\src\DirectXCode\DxImageMgr.cpp (0x533080-0x535354): the textures
// and the surfaces with pictures.
#include "../AoAClientCode/StdAfx.h"
#include <stdio.h>
#include "Dx7Api.hpp"
#include "DxImageInfo.hpp"
#include "../GfxCode/GfxMesh.hpp"
#include "../AoAIncludeCode/AoA_Notify.hpp"

unsigned int CDxImageMgr::s_uNextTexture;

// Its out-of-line copy is 0x410a90, from an earlier obj.
// FUNCTION: 0x410a90 ?FindSurface@CDxImageMgr@@QAEPAV?$CLinkIDNode@VCDxSurface@@I@@KPBD@Z
// Near miss: 6 bytes, the exe loads the item in eax and adds 4 with lea.
inline CLinkIDNode<CDxSurface, unsigned int>* CDxImageMgr::FindSurface(DWORD dwId, const char* pcName)
{
    if (m_pcCurSurface)
    {
        if (dwId && m_pcCurSurface->m_pcItem->m_dwId == dwId)
            return m_pcCurSurface;
        if (pcName && m_pcCurSurface->m_pcItem->m_cName.Compare(pcName, false))
            return m_pcCurSurface;
    }
    for (CLinkIDNode<CDxSurface, unsigned int>* pcNode = m_cSurfaces.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
    {
        if ((dwId && pcNode->m_pcItem->m_dwId == dwId) || (pcName && pcNode->m_pcItem->m_cName.Compare(pcName, false)))
        {
            m_pcCurSurface = pcNode;
            return pcNode;
        }
    }
    return NULL;
}

inline bool CDxStageStates::Get(DWORD dwStage, DWORD dwType, DWORD* pdwValue)
{
    int iPlace = FindMeshState(m_cChanged[dwStage], dwType);
    if (iPlace >= 0)
    {
        *pdwValue = m_cChanged[dwStage][iPlace].m_dwValue;
        return true;
    }
    iPlace = FindMeshState(m_cDefaults[dwStage], dwType);
    if (iPlace >= 0)
    {
        *pdwValue = m_cDefaults[dwStage][iPlace].m_dwValue;
        return true;
    }
    return false;
}

// the node with the name rcName, or NULL
inline CLinkIDNode<SDxImageInfo, CStr>* FindImageNode(CLinkIDList<SDxImageInfo, CStr>& rcImages, const char* pcName)
{
    if (pcName)
    {
        for (CLinkIDNode<SDxImageInfo, CStr>* pcNode = rcImages.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
            if (pcNode->m_cID.Compare(pcName, false))
                return pcNode;
    }
    return NULL;
}

// the picture pcName if it was read before
inline SDxImageInfo* FindImage(CLinkIDList<SDxImageInfo, CStr>& rcImages, const char* pcName)
{
    CLinkIDNode<SDxImageInfo, CStr>* pcNode = FindImageNode(rcImages, pcName);
    return pcNode ? pcNode->GetItem() : NULL;
}

// FUNCTION: 0x533080 ??0CDxImageMgr@@QAE@XZ
CDxImageMgr::CDxImageMgr() : m_cTexList(true), m_cFreeTextures(true), m_cStages(true)
{
    m_pcCurSurface = NULL;
    s_uNextTexture = 0;
    m_bBound = false;
    m_cStages.SetSize(8);
    m_cStages.Fill(0);
    m_dwColorOp = 0;
    m_dwColorArg1 = 0;
    m_dwColorArg2 = 0;
    m_cTexList.SetGrowBy(16);
    m_cTexList.Add((SDxTexFrame*)NULL);
    m_cFreeTextures.SetGrowBy(16);
    m_dwTextSurface = 0;
}

inline void CDxImageMgr::RemoveTextures()
{
    for (unsigned int i = 1; i < m_cTexList.GetCount(); i++)
        if (m_cTexList[i])
            delete m_cTexList[i];
    m_cTexList.Remove(1, -1);
    m_cFreeTextures.RemoveAll();
}

// FUNCTION: 0x533190 ??_GCDxImageMgr@@UAEPAXI@Z
// FUNCTION: 0x5331b0 ??1CDxImageMgr@@UAE@XZ
CDxImageMgr::~CDxImageMgr()
{
    m_cStages.SetBytes();
    RemoveTextures();
}

// FUNCTION: 0x5333f0 ?AddTex@CDxImageMgr@@QAEPAUSDxFrameUse@@PAVCDxTex@@HHH_N@Z
// Near miss: 511 bytes, i and pcTexView swap registers (edi, ebx), the last size block is laid out the other way round.
SDxFrameUse* CDxImageMgr::AddTex(CDxTex* pcTexView, int cx, int cy, int iBits, bool bNew)
{
#line 73
    AOA_ASSERT(pcTexView);
    SDxBlockReq sBlock;
    SDxTexSize cMaxSize = g_sMaxTexSize;
#line 80
    AOA_ASSERT(cMaxSize.lx && cMaxSize.ly);
    if (!bNew)
    {
        if (cx > cMaxSize.lx)
            cx = cMaxSize.lx;
        if (cy > cMaxSize.ly)
            cy = cMaxSize.ly;
    }

    unsigned int i;
    CStr& rcName = pcTexView->m_cName;
    if (!rcName.IsEmpty())
    {
        for (i = 1; i < m_cTexList.GetCount(); i++)
        {
#line 97
            AOA_ASSERT(m_cTexList[i]);
            SDxFrameUse* psUse = m_cTexList[i]->FindUse(rcName);
            if (psUse)
            {
                m_cTexList[i]->AddUse(pcTexView, psUse->uId);
                return psUse;
            }
        }
    }

    unsigned int uTex = 0;
    if (!bNew)
    {
        for (i = 1; i < m_cTexList.GetCount(); i++)
        {
            SDxTexFrame* pcOld = m_cTexList[i];
#line 112
            AOA_ASSERT(m_cTexList[i]);
            if (pcTexView->IsCompatible(pcOld->m_pcSurface))
            {
                SDxBlockReq sTry;
                if (pcOld->FindBlock(cx, cy, &sTry))
                {
                    sBlock = sTry;
                    uTex = i;
                    break;
                }
            }
        }
    }

    SDxTexFrame* pcTex = NULL;
    if (uTex)
        pcTex = m_cTexList[uTex];
    if (!pcTex)
    {
        pcTex = AddTexture();
        SDxTexSize cSize;
        cSize.lx = cx;
        cSize.ly = cy;
        if (pcTexView->m_dwWidth || pcTexView->m_dwHeight)
        {
            cSize = *(SDxTexSize*)&pcTexView->m_dwWidth;
        }
        else if (!bNew)
        {
            cSize.lx = cMaxSize.lx < 512 ? cMaxSize.lx : 512;
            cSize.ly = cMaxSize.ly < 512 ? cMaxSize.ly : 512;
        }
        bool bOK;
        if (pcTexView->m_pcSurface)
            bOK = pcTex->CreateLike(cSize.lx, cSize.ly, pcTexView->m_pcSurface->m_cSurfaceList[0].piDxSurface, 0);
        else
            bOK = pcTex->Create(cSize.lx, cSize.ly, iBits, pcTexView->m_uAlphaBits, 0, pcTexView->m_b3DDevice, 0);
        pcTex->m_pcSurface->m_dwUnk14 = pcTexView->m_dwUnk28;
        pcTexView->Unknown2((DWORD)pcTex);
        sBlock.Reset();
        bOK = pcTex->FindBlock(cx, cy, &sBlock);
        if (!bOK)
            bOK = pcTex->FindBlock(pcTex->m_pcSurface->m_dwSurfWidth, pcTex->m_pcSurface->m_dwSurfHeight, &sBlock);
#line 171
        AOA_ASSERT(bOK == true);
    }
    return pcTex->AllocBlock(pcTexView, sBlock);
}

// FUNCTION: 0x533740 ?AllocCompatibleTexture@CDxImageMgr@@QAEPAUSDxTexFrame@@HHPAUIDirectDrawSurface7@@@Z
SDxTexFrame* CDxImageMgr::AllocCompatibleTexture(int cx, int cy, IDirectDrawSurface7* piLike)
{
    SDxTexFrame* pcTex = AddTexture();
    if (!pcTex->CreateLike(cx, cy, piLike, 0))
    {
        g_cLog.Printf("(Warning) CDxImageMgr::AllocCompatibleTexture: Unable to create compatible texture(%s)", pcTex->m_cName.Str());
        return NULL;
    }
    return pcTex;
}

// FUNCTION: 0x533790 ?NewFrame@CDxImageMgr@@QAEPAUSDxTexFrame@@HH@Z
SDxTexFrame* CDxImageMgr::NewFrame(int cx, int cy)
{
    if (!m_dwTextSurface)
    {
        g_cLog.Printf("(Warning) CDxImageMgr::AllocTextCompatibleTexture: text compatible texture not defined.");
        return NULL;
    }
    CDxSurface* pcFontSurface = GetSurface(m_dwTextSurface, NULL);
#line 204
    AOA_ASSERT(pcFontSurface);
    IDirectDrawSurface7* piLike = pcFontSurface->m_cSurfaceList[0].piDxSurface;
    SDxTexFrame* pcTex = AddTexture();
    if (!pcTex->CreateLike(cx, cy, piLike, 0))
    {
        g_cLog.Printf("(Warning) CDxImageMgr::AllocTextCompatibleTexture: Unable to create compatible texture(%s)", pcTex->m_cName.Str());
        return NULL;
    }
    return pcTex;
}

// FUNCTION: 0x533880 ?LoadTexture@CDxImageMgr@@QAEPAUSDxTexFrame@@PBD0HH@Z
SDxTexFrame* CDxImageMgr::LoadTexture(const char* pcName, const char* pcData, int iArg3, int iArg4)
{
    SDxImageInfo* psInfo = FindImage(m_cImages, pcName);
    if (!psInfo && pcData)
    {
        CLinkIDNode<SDxImageInfo, CStr>* pcNode = m_cImages.AddNode();
        pcNode->SetNodeID(CStr(pcName));
        psInfo = pcNode->m_pcItem;
    }
    if (psInfo && pcData)
    {
        psInfo->Free();
        psInfo->cTgaInfo.Load(psInfo->m_pcPixels, pcData);
#line 236
        AOA_ASSERT(psInfo->cTgaInfo.IsValidHeader());
    }
    SDxTexFrame* pcTex = Find(0, pcName);
    if (!pcTex)
        pcTex = AddTexture(pcName);
    if (psInfo && psInfo->m_pcPixels)
        pcTex->SetImage(psInfo->m_pcPixels, psInfo->cTgaInfo.m_iWidth, psInfo->cTgaInfo.m_iHeight, psInfo->cTgaInfo.m_iBits, iArg3, iArg4, NULL);
    return pcTex;
}

// FUNCTION: 0x533a60 ?AddTexture@CDxImageMgr@@QAEPAUSDxTexFrame@@XZ
SDxTexFrame* CDxImageMgr::AddTexture()
{
    CStr cName;
    cName.Format("Tex%d", s_uNextTexture++);
    return AddTexture(cName.m_pcStr);
}

// FUNCTION: 0x533af0 ?AddTexture@CDxImageMgr@@QAEPAUSDxTexFrame@@PBD@Z
// Near miss: 200 bytes, the new texture is kept on the stack as well and rows are shifted by it.
SDxTexFrame* CDxImageMgr::AddTexture(const char* szName)
{
#define GetTexture Find
#line 281
    AOA_ASSERT(GetTexture( 0, szName ) == NULL);
#undef GetTexture
    unsigned int uSlot;
    if (m_cFreeTextures.GetCount())
    {
        unsigned int uLast = m_cFreeTextures.GetCount() - 1;
        uSlot = m_cFreeTextures[uLast];
        m_cFreeTextures.Remove(uLast, uLast);
    }
    else
        uSlot = m_cTexList.Add((SDxTexFrame*)NULL);
    SDxTexFrame* pcTex = new SDxTexFrame;
    m_cTexList[uSlot] = pcTex;
    pcTex->m_dwHandle = uSlot;
    pcTex->SetName(szName);
    pcTex->SetMgr(this);
    if (pcTex->m_cName.CompareWild("space*", false) && uSlot != 1)
        m_cTexList.Move(uSlot, 1);
    return pcTex;
}

// FUNCTION: 0x533cf0 ?Alloc@CDxImageMgr@@QAEPAUSDxFrameUse@@PAVCDxTex@@HHH@Z
SDxFrameUse* CDxImageMgr::Alloc(CDxTex* pcView, int cx, int cy, int iArg)
{
    DWORD dwFrame = pcView->m_dwCurFrame;
    bool bNew = (BYTE)iArg & 1;
    if (!bNew && dwFrame)
    {
        SDxTexFrame* pcTex = pcView->GetFrame(dwFrame);
#line 320
        AOA_ASSERT(pcTex);
        if (pcTex->Fits(dwFrame, cx, cy, 1))
            return pcTex->GetUse(dwFrame);
    }
    if (dwFrame)
        pcView->RemoveFrames(dwFrame, true);
    unsigned int uBits = pcView->m_uBitCount;
    if (!uBits)
        uBits = g_pDx7Api->m_uBitCount;
    return AddTex(pcView, cx, cy, uBits, bNew);
}

// FUNCTION: 0x533db0 ?RemoveTexture@CDxImageMgr@@QAEXPAUSDxTexFrame@@@Z
// Near miss: 2 bytes, operand order of an add in CVarArray::Add.
void CDxImageMgr::RemoveTexture(SDxTexFrame* pcTex)
{
    if (!pcTex)
        return;
    Unbind(pcTex);
    unsigned int uSlot = pcTex->m_dwHandle;
    if (uSlot < m_cTexList.GetCount())
    {
        Unbind(pcTex);
        delete pcTex;
        m_cTexList[uSlot] = NULL;
        m_cFreeTextures.Add(uSlot);
    }
}

// FUNCTION: 0x533f00 ?Select@CDxImageMgr@@QAEXPBD@Z
void CDxImageMgr::Select(const char* szFilename)
{
#line 421
    AOA_ASSERT(szFilename);
    CStr cName(szFilename);
    cName.MakeLower();
    if (m_cArchives.FindNode(cName))
        return;
    FILE* pFile = fopen(szFilename, "rb");
    if (!pFile)
        return;
    fclose(pFile);
    CLinkIDNode<CDataHdlr, CStr>* pcNode = m_cArchives.AddNode();
    pcNode->SetNodeID(cName);
    CDataHdlr* pcArchive = pcNode->m_pcItem;
    pcArchive->SetUnk174(false);
    pcArchive->Create(szFilename, 0);
}

// FUNCTION: 0x5340d0 ?FindSize@CDxImageMgr@@QAEPAUSDxImageInfo@@PBD@Z
SDxImageInfo* CDxImageMgr::FindSize(const char* pcName)
{
    SDxImageInfo* psInfo = FindImage(m_cImages, pcName);
    if (!psInfo)
    {
        for (CLinkIDNode<CDataHdlr, CStr>* pcArchive = m_cArchives.m_pcFirstNode; pcArchive; pcArchive = pcArchive->m_pcNext)
        {
            char* pcData = pcArchive->m_pcItem->GetEntry(pcName, NULL);
            if (pcData)
            {
                CLinkIDNode<SDxImageInfo, CStr>* pcNode = m_cImages.AddNode();
                pcNode->SetNodeID(CStr(pcName));
                psInfo = pcNode->m_pcItem;
                psInfo->cTgaInfo.Load(psInfo->m_pcPixels, pcData);
                delete [] pcData;
                break;
            }
        }
    }
    return psInfo;
}

// FUNCTION: 0x534230 ?Bind@CDxImageMgr@@QAEXPAUSDxTexFrame@@K@Z
void CDxImageMgr::Bind(SDxTexFrame* pcFrame, DWORD dwStage)
{
    if (pcFrame == m_cStages[dwStage] || !g_pDx7Api)
        return;
    IDirect3DDevice7* piDev = g_pDx7Api->m_c3DSurface.m_pDevice;
#line 476
    AOA_ASSERT(piDev);
    piDev->SetTexture(dwStage, pcFrame->m_pcSurface ? pcFrame->m_pcSurface->m_cSurfaceList[0].piDxSurface : NULL);
    m_cStages[dwStage] = pcFrame;
    if (!m_bBound)
    {
        CDxStageStates& rcStates = g_pDx7Api->m_c3DSurface.m_cStageStates;
        DWORD dwOp;
        if (rcStates.Get(dwStage, D3DTSS_COLOROP, &dwOp) && dwOp == D3DTOP_DISABLE)
        {
            if (m_dwColorArg1)
                rcStates.Set(dwStage, D3DTSS_COLORARG1, m_dwColorArg1);
            if (m_dwColorArg2)
                rcStates.Set(dwStage, D3DTSS_COLORARG2, m_dwColorArg2);
            if (m_dwColorOp)
                rcStates.Set(dwStage, D3DTSS_COLOROP, m_dwColorOp);
        }
        m_bBound = true;
    }
}

// FUNCTION: 0x534390 ?Unknown534390@CDxImageMgr@@QAEXXZ
void CDxImageMgr::Unknown534390()
{
    if (m_bBound && g_pDx7Api)
    {
        CDxStageStates& rcStates = g_pDx7Api->m_c3DSurface.m_cStageStates;
        rcStates.Get(0, D3DTSS_COLOROP, &m_dwColorOp);
        rcStates.Get(0, D3DTSS_COLORARG1, &m_dwColorArg1);
        rcStates.Get(0, D3DTSS_COLORARG2, &m_dwColorArg2);
        rcStates.Set(0, D3DTSS_COLOROP, D3DTOP_DISABLE);
        g_pDx7Api->m_c3DSurface.GetDevice()->SetTexture(0, NULL);
        ClearStages();
        m_bBound = false;
    }
}

// FUNCTION: 0x534520 ?Restore@CDxImageMgr@@QAEXXZ
void CDxImageMgr::Restore()
{
    for (unsigned int i = 1; i < m_cTexList.GetCount(); i++)
    {
#line 524
        AOA_ASSERT(m_cTexList[i]);
        m_cTexList[i]->Restore();
    }
}

// FUNCTION: 0x534580 ?Unbind@CDxImageMgr@@QAEXPAUSDxTexFrame@@@Z
void CDxImageMgr::Unbind(SDxTexFrame* pcTex)
{
    for (unsigned int i = 0; i < m_cStages.GetCount(); i++)
        if (m_cStages[i] == pcTex)
            m_cStages[i] = NULL;
}

// FUNCTION: 0x5345b0 ?Load@CDxImageMgr@@UAEKPBD_NHH@Z
DWORD CDxImageMgr::Load(const char* pcFile, bool bReload, int iArg3, int iArg4)
{
    CStr cName(pcFile);
    if (cName.Compare("Space4.tga", false) && g_sMaxTexSize.IsSmaller(512))
        cName = "Space4-2.tga";
    const char* pcName = cName.m_pcStr;
    SDxTexFrame* pcTex = Find(0, pcName);
    if (!bReload && pcTex)
        return pcTex->m_dwHandle;
    if (!FindSize(pcName))
    {
        g_cLog.Printf("Error (Load Texture) file not found(%s)", pcName);
        return 0;
    }
    pcTex = LoadTexture(pcName, NULL, iArg3, iArg4);
    return pcTex ? pcTex->m_dwHandle : 0;
}

// FUNCTION: 0x534700 ?LoadPicture@CDxImageMgr@@UAEKPBD_N11@Z
DWORD CDxImageMgr::LoadPicture(const char* pcFile, bool bReload, bool bSystem, bool b3DDevice)
{
    SDxImageInfo* psImageData = FindSize(pcFile);
#line 574
    AOA_ASSERT(psImageData);
    CDxSurface* pcSurface = GetSurface(0, pcFile);
    if (!bReload && pcSurface)
        return pcSurface->m_dwId;
    CLinkIDNode<CDxSurface, unsigned int>* pcNode = m_cSurfaces.AddNode();
    m_pcCurSurface = pcNode;
    pcSurface = pcNode->m_pcItem;
    pcNode->SetNodeID(pcSurface->m_dwId);
    pcSurface->SetName(pcFile);
    pcSurface->Load(psImageData->cTgaInfo.GetWidth(), psImageData->cTgaInfo.GetHeight(), psImageData->cTgaInfo.GetBits(), psImageData->GetPixels(), bSystem, b3DDevice);
    return pcSurface ? pcSurface->m_dwId : 0;
}

// FUNCTION: 0x5347d0 ?LoadSurface@CDxImageMgr@@UAEKPBD_NPAUIDirectDrawSurface7@@@Z
DWORD CDxImageMgr::LoadSurface(const char* pcFile, bool bReload, IDirectDrawSurface7* piCompatibleSurface)
{
#line 595
    AOA_ASSERT(piCompatibleSurface);
    g_cLog.Printf("CDxImageMgr::LoadPlainImage Trying to load[%s]", pcFile);
    SDxImageInfo* psImageData = FindSize(pcFile);
#line 601
    AOA_ASSERT(psImageData);
    CDxSurface* pcSurface = GetSurface(0, pcFile);
    if (!bReload && pcSurface)
        return pcSurface->m_dwId;
    CLinkIDNode<CDxSurface, unsigned int>* pcNode = m_cSurfaces.AddNode();
    m_pcCurSurface = pcNode;
    pcSurface = pcNode->m_pcItem;
    pcNode->SetNodeID(pcSurface->m_dwId);
    pcSurface->SetName(pcFile);
    if (!pcSurface->CreateLike(piCompatibleSurface, psImageData->cTgaInfo.GetWidth(), psImageData->cTgaInfo.GetHeight(), 0, 1))
        g_cLog.Printf("(Warning) CDxImageMgr::LoadPlainImage: Unable to create compatible surface (%s)", pcFile);
    else
    {
        SRect rcAll;
        rcAll.left = 0;
        rcAll.top = 0;
        rcAll.right = psImageData->cTgaInfo.GetWidth() - 1;
        rcAll.bottom = psImageData->cTgaInfo.GetHeight() - 1;
        POINT pt = { 0, 0 };
        pcSurface->CopyFromBuffer(psImageData->GetPixels(), psImageData->cTgaInfo.GetBits(), &rcAll, rcAll.GetWidth(), &pt);
    }
    return pcSurface ? pcSurface->m_dwId : 0;
}

// FUNCTION: 0x534940 ?SetTexture@CDxImageMgr@@UAE_NKPBDH@Z
bool CDxImageMgr::SetTexture(DWORD dwHandle, const char* pcName, int iUnused)
{
    SDxTexFrame* pcTex = Find(dwHandle, pcName);
    if (pcTex)
        pcTex->Select(0);
    else
        g_cLog.Printf("[CDxImageMgr::SetCurrentTexture] Texture(%d:%s) not found!", dwHandle, pcName ? pcName : "noname");
    return pcTex ? true : false;
}

// FUNCTION: 0x5349a0 ?GetTextureSurface@CDxImageMgr@@UAEPAVCDxSurface@@KPBD@Z
CDxSurface* CDxImageMgr::GetTextureSurface(DWORD dwHandle, const char* pcName)
{
    SDxTexFrame* pcTex = Find(dwHandle, pcName);
    if (pcTex)
        return pcTex->m_pcSurface;
    return NULL;
}

// FUNCTION: 0x5349c0 ?Unknown6@CDxImageMgr@@UAEHXZ
int CDxImageMgr::Unknown6()
{
#line 681
    AOA_ASSERT(false);
    return 0;
}

// FUNCTION: 0x5349f0 ?ForgetCurrent@CDxImageMgr@@UAEXXZ
void CDxImageMgr::ForgetCurrent()
{
    ClearStages();
}

// FUNCTION: 0x534a10 ?Find@CDxImageMgr@@QAEPAUSDxTexFrame@@KPBD@Z
SDxTexFrame* CDxImageMgr::Find(DWORD dwHandle, const char* pcName)
{
    if (dwHandle)
    {
        if (dwHandle < m_cTexList.GetCount())
            return m_cTexList[dwHandle];
    }
    else if (pcName)
    {
        for (unsigned int i = 1; i < m_cTexList.GetCount(); i++)
        {
            if (m_cTexList[i])
            {
                if (m_cTexList[i]->HasName(pcName))
                    return m_cTexList[i];
            }
        }
    }
    return NULL;
}

// Out-of-line copies of inline and template code:
// FUNCTION: 0x5344f0 ?FindMeshState@@YAHAAV?$CVarArray@USMeshState@@@@K@Z
// FUNCTION: 0x534a80 ?AddNode@?$CLinkIDList@VCDxSurface@@I@@QAEPAV?$CLinkIDNode@VCDxSurface@@I@@XZ
// FUNCTION: 0x534be0 ??_G?$CLinkIDNode@VCDxSurface@@I@@UAEPAXI@Z
// FUNCTION: 0x534d10 ??0?$CLinkIDNode@USDxImageInfo@@VCStr@@@@QAE@PAV?$CLinkIDList@USDxImageInfo@@VCStr@@@@@Z
// FUNCTION: 0x534e40 ??_G?$CLinkIDNode@USDxImageInfo@@VCStr@@@@UAEPAXI@Z
// FUNCTION: 0x534e60 ??1?$CLinkIDNode@USDxImageInfo@@VCStr@@@@UAE@XZ
// FUNCTION: 0x534ff0 ??0?$CLinkIDNode@VCDataHdlr@@VCStr@@@@QAE@PAV?$CLinkIDList@VCDataHdlr@@VCStr@@@@@Z
// FUNCTION: 0x535120 ??_G?$CLinkIDNode@VCDataHdlr@@VCStr@@@@UAEPAXI@Z
// FUNCTION: 0x535140 ??1?$CLinkIDNode@VCDataHdlr@@VCStr@@@@UAE@XZ
