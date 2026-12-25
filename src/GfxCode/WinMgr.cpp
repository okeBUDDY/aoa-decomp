// Window manager for 2D windows. Original: D:\dv\aoa\src\GfxCode\WinMgr.cpp.
#include "../AoAClientCode/StdAfx.h"
#include "WinMgr.hpp"
#include "GameWndMgr.hpp"
#include "../UtilCode/DataStream.hpp"
#include "../UtilCode/AoAAssert.hpp"

// what the saved windows begin with
#define WINMGR_MAGIC    0x8e331600
#define WINMGR_VERSION  0x00010001

int CWinMgr::s_iNextId = 1;

// FUNCTION: 0x5141e0
CWinMgr::CWinMgr()
{
    m_pcActive = 0;
    m_pcFocus = 0;
    m_pcOwner = 0;
}

// FUNCTION: 0x514200 ??_GCWinMgr@@UAEPAXI@Z
// FUNCTION: 0x514220
CWinMgr::~CWinMgr()
{
    m_pcFocus = 0;
    for (CNode* pcNode = m_cWins.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
    {
        pcNode->GetItem()->Detach(this);
        pcNode->GetItem()->SetMgr(0);
        pcNode->GetItem()->SetParent(0);
    }
    m_pcActive = 0;
    m_pcFocus = 0;
    m_cWins.RemoveAll();
}

// FUNCTION: 0x5143e0
void CWinMgr::SetOwner(CGfxWin* pcOwner)
{
    m_pcOwner = pcOwner;
}

// FUNCTION: 0x5143f0
CGfxWin* CWinMgr::GetActiveWin()
{
    if (m_pcActive)
        return m_pcActive->m_pcItem;
    return 0;
}

// FUNCTION: 0x514400
int CWinMgr::Add(CGfxWin* pcWin, bool bOwnsWin)
{
    CNode* pcNode = m_cWins.FindNode(pcWin);
    if (pcNode)
    {
        g_cLog.Printf("(Wanring) CWinMgr: Attempting to attach window(%s) multiple times.", pcWin->GetName().Str());
        return 0;
    }
    pcWin->SetId(s_iNextId++);
    pcWin->Focus(false);
    pcWin->SetParent(m_pcOwner);
    m_cWins.Add(pcWin, bOwnsWin);
    pcWin->SetMgr(this);
    pcWin->Attach(this);
    return pcWin->GetId();
}

// FUNCTION: 0x5144a0
void CWinMgr::Remove(CGfxWin* pcWin)
{
    CNode* pcNode = m_cWins.FindNode(pcWin);
    if (!pcNode)
    {
        g_cLog.Printf("(Wanring) CWinMgr: Attempting to detach window(%s) that is not managed.", pcWin->GetName().Str());
        return;
    }
    pcNode->m_pcItem->Focus(false);
    pcNode->m_pcItem->Detach(this);
    pcNode->m_pcItem->SetMgr(0);
    pcNode->m_pcItem->SetParent(0);
    pcNode->m_bOwnsItem = false;
    delete pcNode;
}

// FUNCTION: 0x514520
void CWinMgr::UpdateScreenRects()
{
    if (m_pcOwner)
        for (CNode* pcNode = m_cWins.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
            pcNode->m_pcItem->UpdateScreenRect();
}

// FUNCTION: 0x514540
void CWinMgr::OnWinShown(SWinRef* pcRef, bool bOn)
{
    if (pcRef->m_iId == 0)
        return;
    CNode* pcNode = FindNode(pcRef->m_iId);
    if (pcNode)
    {
        if (m_pcActive == pcNode)
            m_pcActive = 0;
        if (m_pcFocus == pcNode)
            m_pcFocus = 0;
    }
}

// FUNCTION: 0x514590
void CWinMgr::OnWinFocus(SWinRef* pcRef, bool bOn)
{
    if (pcRef->m_iId == 0)
        return;
    CNode* pcNode = FindNode(pcRef->m_iId);
    if (pcNode)
    {
        if (bOn && m_pcFocus && m_pcFocus != pcNode)
            m_pcFocus->m_pcItem->Focus(false);
        if (m_pcFocus == pcNode)
            m_pcFocus = 0;
    }
}

// FUNCTION: 0x5145f0
void CWinMgr::OnWinActivate(SWinRef* pcRef, bool bOn)
{
    if (pcRef->m_iId == 0)
        return;
    CNode* pcNode = FindNode(pcRef->m_iId);
    if (pcNode)
    {
        if (bOn && m_pcActive && m_pcActive != pcNode)
            m_pcActive->m_pcItem->Activate(false);
        m_pcActive = bOn ? pcNode : 0;
    }
}

// FUNCTION: 0x514650
void CWinMgr::Update(unsigned long dwNow)
{
    for (CNode* pcNode = m_cWins.m_pcLastNode; pcNode; pcNode = pcNode->m_pcPrev)
        pcNode->m_pcItem->Tick(dwNow);
}

// FUNCTION: 0x514680
bool CWinMgr::OnKey(CKeyMgr* pcKeyMgr)
{
#line 213
    AOA_ASSERT(pcKeyMgr);
    bool bUsed = false;
    if (m_pcActive)
        bUsed = m_pcActive->m_pcItem->OnKey(pcKeyMgr);
    CNode* pcNode = m_cWins.m_pcFirstNode;
    while (pcNode && !bUsed)
    {
        if (pcNode != m_pcActive && pcNode->m_pcItem->m_bCanActivate)
            bUsed = pcNode->m_pcItem->OnKey(pcKeyMgr);
        pcNode = pcNode->m_pcNext;
    }
    return bUsed;
}

// FUNCTION: 0x514700
CGfxWin* CWinMgr::OnMouse(CGameWndMgr* pcMouseHdlr)
{
#line 242
    AOA_ASSERT(pcMouseHdlr);
    for (CNode* pcNode = m_cWins.m_pcLastNode; pcNode; pcNode = pcNode->m_pcPrev)
    {
        CGfxWin* pcHit = pcNode->m_pcItem->OnMouse(pcMouseHdlr);
        if (pcHit)
            return pcHit;
    }
    if (m_pcActive && pcMouseHdlr->m_bChanged)
    {
        m_pcActive->m_pcItem->Activate(false);
        m_pcActive = 0;
    }
    return 0;
}

// FUNCTION: 0x514780
void CWinMgr::BringToTop(CGfxWin* pcWin)
{
#line 264
    AOA_ASSERT(pcWin);
    if (pcWin->GetId() == 0)
        return;
    CNode* pcNode = FindNode(pcWin->GetId());
    if (pcNode)
        pcNode->MoveAfter(m_cWins.m_pcLastNode);
}

// FUNCTION: 0x514940
void CWinMgr::SaveState()
{
    for (CNode* pcNode = m_cWins.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
        pcNode->m_pcItem->SaveState();
}

// FUNCTION: 0x514960
void CWinMgr::HideAll()
{
    for (CNode* pcNode = m_cWins.m_pcLastNode; pcNode; pcNode = pcNode->m_pcPrev)
        pcNode->m_pcItem->Show(false);
}

// FUNCTION: 0x514980
void CWinMgr::Unknown514980()
{
    for (CNode* pcNode = m_cWins.m_pcLastNode; pcNode; pcNode = pcNode->m_pcPrev)
        pcNode->m_pcItem->Unknown3();
}

// FUNCTION: 0x5149a0
void CWinMgr::Draw()
{
    for (CNode* pcNode = m_cWins.m_pcLastNode; pcNode; pcNode = pcNode->m_pcPrev)
        pcNode->m_pcItem->Update();
}

// FUNCTION: 0x5149c0
void CWinMgr::DrawOverlays()
{
    for (CNode* pcNode = m_cWins.m_pcLastNode; pcNode; pcNode = pcNode->m_pcPrev)
        if (pcNode->m_pcItem->m_bVisible)
            pcNode->m_pcItem->Draw();
}

// FUNCTION: 0x5149e0
void CWinMgr::RestoreState()
{
    for (CNode* pcNode = m_cWins.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
        pcNode->m_pcItem->RestoreState(true);
}

// FUNCTION: 0x514a00 ?Write@CWinMgr@@QAEXPAVCDataStream@@@Z
void CWinMgr::Write(CDataStream* pcStream)
{
    pcStream->Write((uint32)WINMGR_MAGIC);
    pcStream->Write((uint32)WINMGR_VERSION);
    pcStream->Write((uint32)m_cWins.m_uNodeCount);
    for (CNode* pcNode = m_cWins.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
    {
        CGfxWin* pcWin = pcNode->m_pcItem;
#define IsEmpty IsBlank
#line 376 "D:\\dv\\aoa\\src\\GfxCode\\WinMgr.cpp"
        AOA_ASSERT(pcWin->GetName().IsEmpty() == false);
#undef IsEmpty
        pcWin->m_sRef.m_cName.Write(*pcStream);
        pcWin->Write(pcStream);
    }
}

// FUNCTION: 0x514bd0 ?Read@CWinMgr@@QAE_NPAVCDataStream@@@Z
bool CWinMgr::Read(CDataStream* pcStream)
{
    uint32 uMagic;
    pcStream->Read(uMagic);
    if (uMagic != WINMGR_MAGIC)
    {
        pcStream->Rewind(sizeof(uMagic));
        return false;
    }
    uint32 uVersion;
    pcStream->Read(uVersion);
    if ((uVersion & 0xffff0000) != (WINMGR_VERSION & 0xffff0000))
#line 397 "D:\\dv\\aoa\\src\\GfxCode\\WinMgr.cpp"
        AOA_ASSERT(false);
    uint32 uCount;
    pcStream->Read(uCount);
    CStr cName;
    CGfxWin cWin(NULL);
    for (uint32 i = 0; i < uCount; i++)
    {
        cName.Read(*pcStream);
        CNode* pcNode = FindName(cName.m_pcStr);
        if (!pcNode)
            return false;
        pcNode->m_pcItem->Read(pcStream, true);
    }
    return true;
}

// FUNCTION: 0x514ec0
void CWinMgr::Unknown514ec0(bool bOn)
{
    for (CNode* pcNode = m_cWins.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
        pcNode->m_pcItem->Unknown8(bOn);
}

// Template instances emitted with this obj (PtrDList.hpp).
// FUNCTION: 0x514ef0 ?Add@?$CPtrDataList@VCGfxWin@@@@QAEPAV?$CPtrDNode@VCGfxWin@@@@PAVCGfxWin@@_N@Z
// FUNCTION: 0x515090 ??_G?$CPtrDNode@VCGfxWin@@@@UAEPAXI@Z
