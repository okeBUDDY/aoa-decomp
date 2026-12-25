// The list of windows a window (or the scene) owns
// (original: D:\dv\aoa\src\GfxCode\GfxWinMgr.cpp).
#include "../AoAClientCode/StdAfx.h"
#include "../UtilCode/LogFile.hpp"
#include "../UtilCode/AoAAssert.hpp"
#include "../UtilCode/DataStream.hpp"
#include "GfxWinBase.hpp"

typedef CPtrDNode<CGfxWinBase> CGfxWinNode;

// FUNCTION: 0x4f1610
CGfxWinMgr::CGfxWinMgr()
{
    m_pcGfxEngine = NULL;
    m_dwUnk18 = 0;
    m_dwUnk1c = 0;
    m_pcFocus = NULL;
}

// FUNCTION: 0x4f1640 ??_GCGfxWinMgr@@UAEPAXI@Z
// FUNCTION: 0x4f1660
CGfxWinMgr::~CGfxWinMgr()
{
    for (CGfxWinNode* pcNode = m_cWins.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
        pcNode->GetItem()->m_pcMgr = NULL;
    m_cWins.RemoveAll();
}

// FUNCTION: 0x4f1810
bool CGfxWinMgr::SetKeyMgr(CKeyMgr* pcKeyMgr)
{
#line 32
    AOA_ASSERT(pcKeyMgr);
    if (!m_pcFocus)
        return false;
    return m_pcFocus->SetKeyMgr(pcKeyMgr);
}

// FUNCTION: 0x4f1860
void CGfxWinMgr::SetGfxEngine(void* pcGfxEngine)
{
#line 42
    AOA_ASSERT(pcGfxEngine);
    m_pcGfxEngine = pcGfxEngine;
    for (CGfxWinNode* pcNode = m_cWins.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
        if (pcNode->m_pcItem)
            pcNode->m_pcItem->SetGfxEngine(m_pcGfxEngine);
}

// FUNCTION: 0x4f18c0
void CGfxWinMgr::Add(CGfxWinBase* pcGfxWin, bool bOwnsWin)
{
#line 88
    AOA_ASSERT(pcGfxWin);
    if (!m_cWins.FindNode(pcGfxWin))
    {
        if (pcGfxWin->m_pcMgr)
        {
#line 94
            AOA_ASSERT(pcGfxWin->m_pcMgr != this);
            pcGfxWin->m_pcMgr->Remove(pcGfxWin);
        }
        CGfxWinBase* pcWin = m_cWins.Add(pcGfxWin, bOwnsWin)->m_pcItem;
        if (m_pcGfxEngine)
            pcWin->SetGfxEngine(m_pcGfxEngine);
        pcWin->m_pcMgr = this;
    }
    else
    {
#line 106
        AOA_ASSERT(false);
    }
}

// FUNCTION: 0x4f19a0
void CGfxWinMgr::Remove(CGfxWinBase* pcGfxWin)
{
#line 116
    AOA_ASSERT(pcGfxWin);
    CGfxWinNode* pcNode = m_cWins.FindNode(pcGfxWin);
    if (pcNode)
    {
        if (pcGfxWin->m_pcMgr)
        {
#line 122
            AOA_ASSERT(pcGfxWin->m_pcMgr == this);
        }
        pcNode->m_bOwnsItem = false;
        delete pcNode;
        pcGfxWin->m_pcGfxEngine = 0;
        pcGfxWin->m_pcSurface = NULL;
        pcGfxWin->m_dwUnke4 = 0;
    }
}

// FUNCTION: 0x4f1a50
void CGfxWinMgr::Unknown4f1a50(unsigned long dwSurface)
{
#line 135
    AOA_ASSERT(dwSurface);
    for (CGfxWinNode* pcNode = m_cWins.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
        pcNode->m_pcItem->Unknown4efb50();
}

// FUNCTION: 0x4f1aa0
void CGfxWinMgr::Draw(unsigned long dwDest)
{
    for (CGfxWinNode* pcNode = m_cWins.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
    {
        CGfxWinBase* pcWin = pcNode->m_pcItem;
        if (pcWin)
        {
            pcWin->Update(true);
            if (pcWin->m_bVisible)
            {
                POINT pt;
                pt.x = pcWin->m_rcHit.left + pcWin->m_rcSrc.left;
                pt.y = pcWin->m_rcSrc.top + pcWin->m_rcHit.top;
                pcWin->m_pcSurface->Blit((CDxSurface*)dwDest, &pt, &pcWin->m_rcSrc);
            }
        }
    }
}

// FUNCTION: 0x4f1b20
void CGfxWinMgr::Update(bool bChildDirty)
{
    for (CGfxWinNode* pcNode = m_cWins.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
    {
        CGfxWinBase* pcWin = pcNode->m_pcItem;
        if (pcWin)
        {
            if (bChildDirty)
                pcWin->Invalidate();
            pcWin->Update(true);
        }
    }
}

// FUNCTION: 0x4f1b60
CGfxWinBase* CGfxWinMgr::Find(const char* pcText)
{
    for (CGfxWinNode* pcNode = m_cWins.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
    {
        CGfxWinBase* pcWin = pcNode->m_pcItem;
        if (pcWin && pcWin->m_cText == pcText)
            return pcWin;
    }
    return NULL;
}

// inside Read
inline CGfxWinBase* CGfxWinMgr::Find(const CStr& rcName)
{
    for (CGfxWinNode* pcNode = m_cWins.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
    {
        CGfxWinBase* pcWin = pcNode->m_pcItem;
        if (pcWin && pcWin->m_cText == rcName)
            return pcWin;
    }
    return NULL;
}

// FUNCTION: 0x4f1be0
CGfxWinBase* CGfxWinMgr::MouseHit(CGameWndMgr* pcMouseHdlr)
{
#line 209
    AOA_ASSERT(pcMouseHdlr);
    for (CGfxWinNode* pcNode = m_cWins.m_pcLastNode; pcNode; pcNode = pcNode->m_pcPrev)
    {
        if (pcNode->m_pcItem)
        {
            CGfxWinBase* pcHit = pcNode->m_pcItem->Unknown6(pcMouseHdlr);
            if (pcHit)
                return pcHit;
        }
    }
    return NULL;
}

// FUNCTION: 0x4f1f40
void CGfxWinMgr::SaveState()
{
    for (CGfxWinNode* pcNode = m_cWins.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
        pcNode->m_pcItem->SaveState();
}

// FUNCTION: 0x4f1f60
void CGfxWinMgr::HideAll()
{
    for (CGfxWinNode* pcNode = m_cWins.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
        pcNode->m_pcItem->Hide();
}

// FUNCTION: 0x4f1f80
void CGfxWinMgr::RestoreState()
{
    for (CGfxWinNode* pcNode = m_cWins.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
    {
        CGfxWinBase* pcWin = pcNode->m_pcItem;
        if (pcWin->m_sSaved.m_bVisible)
            pcWin->Show();
        else
            pcWin->Hide();
    }
}

// FUNCTION: 0x4f1fb0
void CGfxWinMgr::RemoveAll()
{
    m_cWins.RemoveAll();
    m_pcFocus = NULL;
}

// FUNCTION: 0x4f1c40
void CGfxWinMgr::BringToFront(CGfxWinBase* pcWin)
{
    CGfxWinNode* pcNode = m_cWins.FindNode(pcWin);
    if (pcNode)
        pcNode->MoveAfter(m_cWins.m_pcLastNode);
}

// FUNCTION: 0x4f1dc0
void CGfxWinMgr::SendToBack(CGfxWinBase* pcWin)
{
    CGfxWinNode* pcNode = m_cWins.FindNode(pcWin);
    if (pcNode)
        pcNode->MoveBefore(m_cWins.m_pcFirstNode);
}

// What Write puts in front of the windows' data.
#define WINMGRSETTINGSID  0x4188561d
#define WINMGRSETTINGSVER 1

// FUNCTION: 0x4f2060 ?Write@CGfxWinMgr@@QAEXAAVCDataStream@@@Z
void CGfxWinMgr::Write(CDataStream& rcStream)
{
    rcStream.Write((uint32)WINMGRSETTINGSID);
    rcStream.Write((uint32)WINMGRSETTINGSVER);
    uint32 uBlock = rcStream.BeginBlock();
    rcStream.Write((uint32)m_cWins.GetCount());
    for (CGfxWinNode* pcNode = m_cWins.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
    {
        CGfxWinBase* pcWin = pcNode->m_pcItem;
#line 316 "D:\\dv\\aoa\\src\\GfxCode\\GfxWinMgr.cpp"
        // AOA_ASSERT(pcWin->GetName().IsEmpty() == false), but IsEmpty is a single expression here
        if (!((pcWin->GetName().m_pcStr == NULL || *pcWin->GetName().m_pcStr == '\0') == false))
        {
            g_cLog.Printf("[ASSERT ERROR] Msg[%s] %s:%d - SHUTTING DOWN", "pcWin->GetName().IsEmpty() == false", __FILE__, 317);
            _exit(2);
        }
        pcWin->GetName().Write(rcStream);
        pcWin->Write(rcStream);
    }
    rcStream.EndBlock(uBlock);
}

// FUNCTION: 0x4f2320 ?Read@CGfxWinMgr@@QAE_NAAVCDataStream@@@Z
bool CGfxWinMgr::Read(CDataStream& rcStream)
{
    uint32 uId, uVer, uSize, uCount;
    rcStream.Read(uId);
    if (uId != WINMGRSETTINGSID)
    {
        rcStream.Rewind(sizeof(uId));
        return false;
    }
    rcStream.Read(uVer);
#line 338 "D:\\dv\\aoa\\src\\GfxCode\\GfxWinMgr.cpp"
    AOA_ASSERT(uVer == WINMGRSETTINGSVER);
    rcStream.Read(uSize);
    rcStream.Read(uCount);
    CStr cName;
    CGfxWinBase cSkipped;            // takes the data of windows that are gone
    for (uint32 i = 0; i < uCount; i++)
    {
        cName.Read(rcStream);
        CGfxWinBase* pcWin = Find(cName);
        if (!pcWin)
            pcWin = &cSkipped;
        pcWin->Read(rcStream);
    }
    return true;
}

// Compiled from headers in this file:
// FUNCTION: 0x4f2690 ?Add@?$CPtrDataList@VCGfxWinBase@@@@QAEPAV?$CPtrDNode@VCGfxWinBase@@@@PAVCGfxWinBase@@_N@Z
// FUNCTION: 0x4f2830 ??_G?$CPtrDNode@VCGfxWinBase@@@@UAEPAXI@Z
