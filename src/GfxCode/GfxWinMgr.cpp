#line 2 "D:\\dv\\aoa\\src\\GfxCode\\GfxWinMgr.cpp"
#if AOA_VERSION >= AOA_2_9_2
#line 2 "C:\\dv\\aoa\\src\\GfxCode\\GfxWinMgr.cpp"
#endif
// The list of windows a window (or the scene) owns
// (original: D:\dv\aoa\src\GfxCode\GfxWinMgr.cpp).

// the headers below need these first
#include "LogFile.hpp"
#include "Str.hpp"
#include "WinTypes.hpp"

#include "AoAAssert.hpp"
#include "DataStream.hpp"
#include "GfxWinBase.hpp"

typedef CPtrDNode<CGfxWinBase> CGfxWinNode;

// FUNCTION: AOA_2_8_0 0x4F1610
// ??0CGfxWinMgr@@QAE@XZ
CGfxWinMgr::CGfxWinMgr() {
  m_pcGfxEngine = NULL;
  m_dwUnusedA = 0u;
  m_dwUnusedB = 0u;
  m_pcFocus = NULL;
}

// SYNTHETIC: AOA_2_8_0 0x4F1640
// ??_GCGfxWinMgr@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x4F1660
// ??1CGfxWinMgr@@UAE@XZ
CGfxWinMgr::~CGfxWinMgr() {
  for (CGfxWinNode* pcNode = m_cWins.m_pcFirstNode; pcNode;
       pcNode = pcNode->m_pcNext)
    pcNode->GetItem()->m_pcWinMgr = NULL;
  m_cWins.RemoveAll();
}

// FUNCTION: AOA_2_8_0 0x4F1810
// ?SetKeyMgr@CGfxWinMgr@@UAE_NPAVCKeyMgr@@@Z
bool CGfxWinMgr::SetKeyMgr(CKeyMgr* pcKeyMgr) {
#line 32
  AOA_ASSERT(pcKeyMgr);
  if (!m_pcFocus) return false;
  return m_pcFocus->SetKeyMgr(pcKeyMgr);
}

// FUNCTION: AOA_2_8_0 0x4F1860
// ?SetGfxEngine@CGfxWinMgr@@UAEXPAX@Z
void CGfxWinMgr::SetGfxEngine(void* pcGfxEngine) {
#line 42
  AOA_ASSERT(pcGfxEngine);
  m_pcGfxEngine = pcGfxEngine;
  for (CGfxWinNode* pcNode = m_cWins.m_pcFirstNode; pcNode;
       pcNode = pcNode->m_pcNext)
    if (pcNode->m_pcItem) pcNode->m_pcItem->SetGfxEngine(m_pcGfxEngine);
}

// FUNCTION: AOA_2_8_0 0x4F18C0
// ?Add@CGfxWinMgr@@QAEXPAVCGfxWinBase@@_N@Z
void CGfxWinMgr::Add(CGfxWinBase* pcGfxWin, bool bOwnsWin) {
#line 88
  AOA_ASSERT(pcGfxWin);
  if (!m_cWins.FindNode(pcGfxWin)) {
    if (pcGfxWin->m_pcWinMgr) {
#line 94
      AOA_ASSERT(pcGfxWin->m_pcWinMgr != this);
      pcGfxWin->m_pcWinMgr->Remove(pcGfxWin);
    }
    CGfxWinBase* pcWin = m_cWins.Add(pcGfxWin, bOwnsWin)->m_pcItem;
    if (m_pcGfxEngine) pcWin->SetGfxEngine(m_pcGfxEngine);
    pcWin->m_pcWinMgr = this;
  } else {
#line 106
    AOA_ASSERT(false);
  }
}

// FUNCTION: AOA_2_8_0 0x4F19A0
// ?Remove@CGfxWinMgr@@QAEXPAVCGfxWinBase@@@Z
void CGfxWinMgr::Remove(CGfxWinBase* pcGfxWin) {
#line 116
  AOA_ASSERT(pcGfxWin);
  CGfxWinNode* pcNode = m_cWins.FindNode(pcGfxWin);
  if (pcNode) {
    if (pcGfxWin->m_pcWinMgr) {
#line 122
      AOA_ASSERT(pcGfxWin->m_pcWinMgr == this);
    }
    pcNode->m_bOwnsItem = false;
    delete pcNode;
    pcGfxWin->m_pcGfxEngine = 0;
    pcGfxWin->m_pcSurface = NULL;
    pcGfxWin->m_dwUnusedInherited = 0u;
  }
}

// FUNCTION: AOA_2_8_0 0x4F1A50
// ?SetSurface@CGfxWinMgr@@QAEXK@Z
void CGfxWinMgr::SetSurface(unsigned long pcSurface) {
  AOA_ASSERT(pcSurface);
  for (CGfxWinNode* pcNode = m_cWins.m_pcFirstNode; pcNode;
       pcNode = pcNode->m_pcNext)
    pcNode->m_pcItem->CreateSurface();
}

// FUNCTION: AOA_2_8_0 0x4F1AA0
// ?Draw@CGfxWinMgr@@UAEXK@Z
void CGfxWinMgr::Draw(unsigned long dwDest) {
  for (CGfxWinNode* pcNode = m_cWins.m_pcFirstNode; pcNode;
       pcNode = pcNode->m_pcNext) {
    CGfxWinBase* pcWin = pcNode->m_pcItem;
    if (pcWin) {
      pcWin->Update(true);
      if (pcWin->m_bVisible) {
        POINT pt;
        pt.x = pcWin->m_rcHit.left + pcWin->m_rcSrc.left;
        pt.y = pcWin->m_rcSrc.top + pcWin->m_rcHit.top;
        pcWin->m_pcSurface->Blit((CDxSurface*)dwDest, &pt, &pcWin->m_rcSrc);
      }
    }
  }
}

// FUNCTION: AOA_2_8_0 0x4F1B20
// ?Update@CGfxWinMgr@@QAEX_N@Z
void CGfxWinMgr::Update(bool bChildDirty) {
  for (CGfxWinNode* pcNode = m_cWins.m_pcFirstNode; pcNode;
       pcNode = pcNode->m_pcNext) {
    CGfxWinBase* pcWin = pcNode->m_pcItem;
    if (pcWin) {
      if (bChildDirty) pcWin->Invalidate();
      pcWin->Update(true);
    }
  }
}

// inside Read
inline CGfxWinBase* CGfxWinMgr::Find(const CStr& rcName) {
  for (CGfxWinNode* pcNode = m_cWins.m_pcFirstNode; pcNode;
       pcNode = pcNode->m_pcNext) {
    CGfxWinBase* pcWin = pcNode->m_pcItem;
    if (pcWin && pcWin->m_cText == rcName) return pcWin;
  }
  return NULL;
}

// FUNCTION: AOA_2_8_0 0x4F1B60
// ?Find@CGfxWinMgr@@QAEPAVCGfxWinBase@@PBD@Z
CGfxWinBase* CGfxWinMgr::Find(const char* pcText) {
  for (CGfxWinNode* pcNode = m_cWins.m_pcFirstNode; pcNode;
       pcNode = pcNode->m_pcNext) {
    CGfxWinBase* pcWin = pcNode->m_pcItem;
    if (pcWin && pcWin->m_cText == pcText) return pcWin;
  }
  return NULL;
}

// FUNCTION: AOA_2_8_0 0x4F1BE0
// ?MouseHit@CGfxWinMgr@@QAEPAVCGfxWinBase@@PAVCGameWndMgr@@@Z
CGfxWinBase* CGfxWinMgr::MouseHit(CGameWndMgr* pcMouseHdlr) {
#line 209
  AOA_ASSERT(pcMouseHdlr);
  for (CGfxWinNode* pcNode = m_cWins.m_pcLastNode; pcNode;
       pcNode = pcNode->m_pcPrev) {
    if (pcNode->m_pcItem) {
      CGfxWinBase* pcHit = pcNode->m_pcItem->MouseHit(pcMouseHdlr);
      if (pcHit) return pcHit;
    }
  }
  return NULL;
}

// FUNCTION: AOA_2_8_0 0x4F1C40
// ?BringToFront@CGfxWinMgr@@QAEXPAVCGfxWinBase@@@Z
void CGfxWinMgr::BringToFront(CGfxWinBase* pcWin) {
  CGfxWinNode* pcNode = m_cWins.FindNode(pcWin);
  if (pcNode) pcNode->MoveAfter(m_cWins.m_pcLastNode);
}

// FUNCTION: AOA_2_8_0 0x4F1DC0
// ?SendToBack@CGfxWinMgr@@QAEXPAVCGfxWinBase@@@Z
void CGfxWinMgr::SendToBack(CGfxWinBase* pcWin) {
  CGfxWinNode* pcNode = m_cWins.FindNode(pcWin);
  if (pcNode) pcNode->MoveBefore(m_cWins.m_pcFirstNode);
}

// FUNCTION: AOA_2_8_0 0x4F1F40
// ?SaveState@CGfxWinMgr@@QAEXXZ
void CGfxWinMgr::SaveState() {
  for (CGfxWinNode* pcNode = m_cWins.m_pcFirstNode; pcNode;
       pcNode = pcNode->m_pcNext)
    pcNode->m_pcItem->SaveState();
}

// FUNCTION: AOA_2_8_0 0x4F1F60
// ?HideAll@CGfxWinMgr@@QAEXXZ
void CGfxWinMgr::HideAll() {
  for (CGfxWinNode* pcNode = m_cWins.m_pcFirstNode; pcNode;
       pcNode = pcNode->m_pcNext)
    pcNode->m_pcItem->Hide();
}

// FUNCTION: AOA_2_8_0 0x4F1F80
// ?RestoreState@CGfxWinMgr@@QAEXXZ
void CGfxWinMgr::RestoreState() {
  for (CGfxWinNode* pcNode = m_cWins.m_pcFirstNode; pcNode;
       pcNode = pcNode->m_pcNext) {
    CGfxWinBase* pcWin = pcNode->m_pcItem;
    if (pcWin->m_sSaved.m_bVisible)
      pcWin->Show();
    else
      pcWin->Hide();
  }
}

// FUNCTION: AOA_2_8_0 0x4F1FB0
// ?RemoveAll@CGfxWinMgr@@QAEXXZ
void CGfxWinMgr::RemoveAll() {
  m_cWins.RemoveAll();
  m_pcFocus = NULL;
}

// What Write puts in front of the windows' data.
#define WINMGRSETTINGSID 0x4188561Du
#define WINMGRSETTINGSVER 1u

// FUNCTION: AOA_2_8_0 0x4F2060
// ?Write@CGfxWinMgr@@QAEXAAVCDataStream@@@Z
void CGfxWinMgr::Write(CDataStream& rcStream) {
  rcStream.Write((uint32)WINMGRSETTINGSID);
  rcStream.Write((uint32)WINMGRSETTINGSVER);
  uint32 uBlock = rcStream.BeginBlock();
  rcStream.Write((uint32)m_cWins.GetCount());
  for (CGfxWinNode* pcNode = m_cWins.m_pcFirstNode; pcNode;
       pcNode = pcNode->m_pcNext) {
    CGfxWinBase* pcWin = pcNode->m_pcItem;
    // AOA_ASSERT(pcWin->GetName().IsEmpty() == false), but with the test as a
    // single expression
    if (!(pcWin->GetName().IsBlank() == false)) {
#line 316
      g_cLog.Printf("[ASSERT ERROR] Msg[%s] %s:%d - SHUTTING DOWN",
                    "pcWin->GetName().IsEmpty() == false", __FILE__, __LINE__);
      _exit(2);
    }
    pcWin->GetName().Write(rcStream);
    pcWin->Write(rcStream);
  }
  rcStream.EndBlock(uBlock);
}

// FUNCTION: AOA_2_8_0 0x4F2320
// ?Read@CGfxWinMgr@@QAE_NAAVCDataStream@@@Z
bool CGfxWinMgr::Read(CDataStream& rcStream) {
  uint32 uId, uVer, uSize, uCount;
  rcStream.Read(uId);
  if (uId != WINMGRSETTINGSID) {
    rcStream.Rewind(sizeof(uId));
    return false;
  }
  rcStream.Read(uVer);
#line 338
  AOA_ASSERT(uVer == WINMGRSETTINGSVER);
  rcStream.Read(uSize);
  rcStream.Read(uCount);
  CStr cName;
  CGfxWinBase cSkipped;  // takes the data of windows that are gone
  for (uint32 i = 0u; i < uCount; i++) {
    cName.Read(rcStream);
    CGfxWinBase* pcWin = Find(cName);
    if (!pcWin) pcWin = &cSkipped;
    pcWin->Read(rcStream);
  }
  return true;
}

// Compiled from headers in this file:
// TEMPLATE: AOA_2_8_0 0x4F2690
// ?Add@?$CPtrDataList@VCGfxWinBase@@@@QAEPAV?$CPtrDNode@VCGfxWinBase@@@@PAVCGfxWinBase@@_N@Z
// SYNTHETIC: AOA_2_8_0 0x4F2830
// ??_G?$CPtrDNode@VCGfxWinBase@@@@UAEPAXI@Z
// VTABLE: AOA_2_8_0 0x59EBE0
// class CPtrDNode<CGfxWinBase>
