#line 2 "D:\\dv\\aoa\\src\\GfxCode\\WinMgr.cpp"
// Window manager for 2D windows. Original: D:\dv\aoa\src\GfxCode\WinMgr.cpp.
#include "Str.hpp"
#include "WinTypes.hpp"
#include "WinMgr.hpp"
#include "GameWndMgr.hpp"
#include "DataStream.hpp"
#include "AoAAssert.hpp"

// what the saved windows begin with
#define WINMGR_MAGIC    0x8e331600
#define WINMGR_VERSION  0x00010001

// GLOBAL: AOA_2_8_0 0x5dc4ec
int CWinMgr::s_iNextId = 1;

// FUNCTION: AOA_2_8_0 0x5141e0
// ??0CWinMgr@@QAE@XZ
CWinMgr::CWinMgr()
{
    m_pcActive = 0;
    m_pcFocus = 0;
    m_pcOwner = 0;
}

// SYNTHETIC: AOA_2_8_0 0x514200
// ??_GCWinMgr@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x514220
// ??1CWinMgr@@UAE@XZ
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

// FUNCTION: AOA_2_8_0 0x5143e0
// ?SetOwner@CWinMgr@@QAEXPAVCGfxWin@@@Z
void CWinMgr::SetOwner(CGfxWin* pcOwner)
{
    m_pcOwner = pcOwner;
}

// FUNCTION: AOA_2_8_0 0x5143f0
// ?GetActiveWin@CWinMgr@@QAEPAVCGfxWin@@XZ
CGfxWin* CWinMgr::GetActiveWin()
{
    if (m_pcActive)
        return m_pcActive->m_pcItem;
    return 0;
}

// FUNCTION: AOA_2_8_0 0x514400
// ?Add@CWinMgr@@QAEHPAVCGfxWin@@_N@Z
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

// FUNCTION: AOA_2_8_0 0x5144a0
// ?Remove@CWinMgr@@QAEXPAVCGfxWin@@@Z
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

// FUNCTION: AOA_2_8_0 0x514520
// ?UpdateScreenRects@CWinMgr@@QAEXXZ
void CWinMgr::UpdateScreenRects()
{
    if (m_pcOwner)
        for (CNode* pcNode = m_cWins.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
            pcNode->m_pcItem->UpdateScreenRect();
}

// FUNCTION: AOA_2_8_0 0x514540
// ?OnWinShown@CWinMgr@@UAEXPAUSWinRef@@_N@Z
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

// FUNCTION: AOA_2_8_0 0x514590
// ?OnWinFocus@CWinMgr@@UAEXPAUSWinRef@@_N@Z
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

// FUNCTION: AOA_2_8_0 0x5145f0
// ?OnWinActivate@CWinMgr@@UAEXPAUSWinRef@@_N@Z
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

// FUNCTION: AOA_2_8_0 0x514650
// ?Update@CWinMgr@@QAEXK@Z
void CWinMgr::Update(unsigned long dwNow)
{
    for (CNode* pcNode = m_cWins.m_pcLastNode; pcNode; pcNode = pcNode->m_pcPrev)
        pcNode->m_pcItem->Tick(dwNow);
}

// FUNCTION: AOA_2_8_0 0x514680
// ?OnKey@CWinMgr@@QAE_NPAVCKeyMgr@@@Z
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

// FUNCTION: AOA_2_8_0 0x514700
// ?OnMouse@CWinMgr@@QAEPAVCGfxWin@@PAVCGameWndMgr@@@Z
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

// FUNCTION: AOA_2_8_0 0x514780
// ?BringToTop@CWinMgr@@QAEXPAVCGfxWin@@@Z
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

// FUNCTION: AOA_2_8_0 0x514940
// ?SaveState@CWinMgr@@QAEXXZ
void CWinMgr::SaveState()
{
    for (CNode* pcNode = m_cWins.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
        pcNode->m_pcItem->SaveState();
}

// FUNCTION: AOA_2_8_0 0x514960
// ?HideAll@CWinMgr@@QAEXXZ
void CWinMgr::HideAll()
{
    for (CNode* pcNode = m_cWins.m_pcLastNode; pcNode; pcNode = pcNode->m_pcPrev)
        pcNode->m_pcItem->Show(false);
}

// FUNCTION: AOA_2_8_0 0x514980
// ?Unknown514980@CWinMgr@@QAEXXZ
void CWinMgr::Unknown514980()
{
    for (CNode* pcNode = m_cWins.m_pcLastNode; pcNode; pcNode = pcNode->m_pcPrev)
        pcNode->m_pcItem->Unknown3();
}

// FUNCTION: AOA_2_8_0 0x5149a0
// ?Draw@CWinMgr@@QAEXXZ
void CWinMgr::Draw()
{
    for (CNode* pcNode = m_cWins.m_pcLastNode; pcNode; pcNode = pcNode->m_pcPrev)
        pcNode->m_pcItem->Update();
}

// FUNCTION: AOA_2_8_0 0x5149c0
// ?DrawOverlays@CWinMgr@@QAEXXZ
void CWinMgr::DrawOverlays()
{
    for (CNode* pcNode = m_cWins.m_pcLastNode; pcNode; pcNode = pcNode->m_pcPrev)
        if (pcNode->m_pcItem->m_bVisible)
            pcNode->m_pcItem->Draw();
}

// FUNCTION: AOA_2_8_0 0x5149e0
// ?RestoreState@CWinMgr@@QAEXXZ
void CWinMgr::RestoreState()
{
    for (CNode* pcNode = m_cWins.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
        pcNode->m_pcItem->RestoreState(true);
}

// FUNCTION: AOA_2_8_0 0x514a00
// ?Write@CWinMgr@@QAEXPAVCDataStream@@@Z
void CWinMgr::Write(CDataStream* pcStream)
{
    pcStream->Write((uint32)WINMGR_MAGIC);
    pcStream->Write((uint32)WINMGR_VERSION);
    pcStream->Write((uint32)m_cWins.m_uNodeCount);
    for (CNode* pcNode = m_cWins.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
    {
        CGfxWin* pcWin = pcNode->m_pcItem;
#define IsEmpty IsBlank
#line 376
        AOA_ASSERT(pcWin->GetName().IsEmpty() == false);
#undef IsEmpty
        pcWin->m_sRef.m_cName.Write(*pcStream);
        pcWin->Write(pcStream);
    }
}

// FUNCTION: AOA_2_8_0 0x514bd0
// ?Read@CWinMgr@@QAE_NPAVCDataStream@@@Z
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
#line 397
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

// FUNCTION: AOA_2_8_0 0x514ec0
// ?Unknown514ec0@CWinMgr@@QAEX_N@Z
void CWinMgr::Unknown514ec0(bool bOn)
{
    for (CNode* pcNode = m_cWins.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
        pcNode->m_pcItem->Unknown8(bOn);
}

// Template instances emitted with this obj (PtrDList.hpp).
// TEMPLATE: AOA_2_8_0 0x514ef0
// ?Add@?$CPtrDataList@VCGfxWin@@@@QAEPAV?$CPtrDNode@VCGfxWin@@@@PAVCGfxWin@@_N@Z
// SYNTHETIC: AOA_2_8_0 0x515090
// ??_G?$CPtrDNode@VCGfxWin@@@@UAEPAXI@Z
// VTABLE: AOA_2_8_0 0x59efb4
// class CPtrDNode<CGfxWin>
