#line 2 "D:\\dv\\aoa\\src\\GfxCode\\WinDropList.cpp"
#if AOA_VERSION >= AOA_2_9_2
#line 2 "C:\\dv\\aoa\\src\\GfxCode\\WinDropList.cpp"
#endif
// 2D drop-down list (original: D:\dv\aoa\src\GfxCode\WinDropList.cpp).

// the headers below need these first
#include "Str.hpp"
#include "WinTypes.hpp"

#include "AoAAssert.hpp"
#include "GameWndMgr.hpp"
#include "KeyMgr.hpp"
#include "WinDropList.hpp"

#define DEFAULT_DROP_HEIGHT 10

// FUNCTION: AOA_2_8_0 0x513010
// ??0CWinDropList@@QAE@XZ
// SYNTHETIC: AOA_2_8_0 0x513150
// ??_GCWinDropList@@UAEPAXI@Z
CWinDropList::CWinDropList() : CGfxWin(NULL), m_cDropNotify(true) {
  m_bDragX = false;
  m_bDragY = false;
  m_bSizeX = false;
  m_bSizeY = false;
  m_bUnusedF = true;
  m_sUnused.SetAll(0, 0, 0, 0);
  m_iDropHeight = DEFAULT_DROP_HEIGHT;
  m_sTextMargins.SetAll(0, 0, 0, 0);
  m_bShowEdit = true;
  m_bShowBack = false;
  m_bShowPicture = false;
  m_pcDropTable = NULL;
  m_pcEditBox = NULL;
  Attach(this);
}

// FUNCTION: AOA_2_8_0 0x513170
// ?OnMouse@CWinDropList@@UAEPAVCGfxWin@@PAVCGameWndMgr@@@Z
CGfxWin* CWinDropList::OnMouse(CGameWndMgr* pcMouse) {
  CGfxWin* pcHit = CGfxWin::OnMouse(pcMouse);
  if (!pcHit && (pcMouse->m_sLeft.m_bPressed || pcMouse->m_sRight.m_bPressed)) {
    if (m_pcDropTable && m_pcDropTable->m_bVisible) m_pcDropTable->Show(false);
  }
  return pcHit;
}

// FUNCTION: AOA_2_8_0 0x5131C0
// ?SetParts@CWinDropList@@QAEXPAVCWinTable@@PAVCWinTextBox@@@Z
void CWinDropList::SetParts(CWinTable* pcDropTable, CWinTextBox* pcEditBox) {
#line 39
  AOA_ASSERT(pcDropTable);
  AOA_ASSERT(pcEditBox);
  m_pcDropTable = pcDropTable;
  m_pcEditBox = pcEditBox;
  m_pcEditBox->SetMargins(m_sTextMargins.left, m_sTextMargins.top,
                          m_sTextMargins.right, m_sTextMargins.bottom);
  if (!m_pcDropTable->m_cCols.m_uNodeCount)
    m_pcDropTable->AddColumn("Drop Item", m_sInner.GetWidth(), 0);
  m_pcDropTable->SetCanFocus(true);
  m_pcDropTable->AddListener(this, this);
  m_pcEditBox->AddListener(this, NULL);
}

// FUNCTION: AOA_2_8_0 0x5132E0
// ?SetShowPicture@CWinDropList@@QAEX_N@Z
void CWinDropList::SetShowPicture(bool bOn) {
  m_bShowPicture = bOn;
  Layout();
}

#if AOA_VERSION >= AOA_2_9_2
// FUNCTION: AOA_2_9_2 0x51EC30
// ?SetShowEdit@CWinDropList@@QAEX_N@Z
void CWinDropList::SetShowEdit(bool bOn) {
  m_bShowEdit = bOn;
  Layout();
}
#endif

// FUNCTION: AOA_2_8_0 0x513300
// ?SetTextMargins@CWinDropList@@QAEXHHHH@Z
void CWinDropList::SetTextMargins(int iLeft, int iTop, int iRight,
                                  int iBottom) {
  m_sTextMargins.Set(iLeft, iTop, iRight, iBottom);
  if (m_pcEditBox) m_pcEditBox->SetMargins(iLeft, iTop, iRight, iBottom);
}

// FUNCTION: AOA_2_8_0 0x513350
// ?Select@CWinDropList@@QAEXHPAUSWinTableCell@@@Z
void CWinDropList::Select(int iRow, SWinTableCell* pcCell) {
  if (!pcCell) {
    pcCell = m_pcDropTable->GetCell(iRow, 0u, false);
    if (!pcCell) return;
  }
  if (m_pcDropTable) m_pcDropTable->Show(false);
  if (m_pcEditBox) {
    m_pcEditBox->m_sRef.m_dwTag = pcCell->m_dwData;
    m_pcEditBox->SetText(pcCell->m_cText.Str());
  }
  SWinDropItem* pcItem = m_cItems.GetItem(pcCell->m_pcRow->m_iIndex);
  if (pcItem) {
    for (unsigned int i = 0u; i < m_cDropNotify.GetCount(); i++)
      m_cDropNotify[i]->OnSelect(m_sRef.m_iId, pcItem);
  }
}

// FUNCTION: AOA_2_8_0 0x513410
// ?SetColor@CWinDropList@@UAEXPAUSWinColor@@@Z
void CWinDropList::SetColor(SWinColor* psColor) {
  m_pcDropTable->SetColumnColor(0u, psColor);
}

// FUNCTION: AOA_2_8_0 0x513430
// ?Update@CWinDropList@@UAEXXZ
void CWinDropList::Update() {
  if (m_pcDropTable) m_pcDropTable->Update();
}

// FUNCTION: AOA_2_8_0 0x513440
// ?SetRowHeight@CWinDropList@@QAEXH@Z
void CWinDropList::SetRowHeight(int iHeight) {
#line 123
  AOA_ASSERT(m_pcDropTable);
  m_pcDropTable->SetRowHeight(iHeight);
}

// FUNCTION: AOA_2_8_0 0x513480
// ?AddItem@CWinDropList@@QAEPAUSWinDropItem@@KHPBD@Z
SWinDropItem* CWinDropList::AddItem(unsigned long dwData, int iHeight,
                                    const char* pcText) {
#line 130
  AOA_ASSERT(m_pcDropTable);
  int iRow = m_pcDropTable->AddRow(pcText, dwData, NULL);
  if (iHeight) m_pcDropTable->SetRowHeight(iRow, iHeight);
  CLinkIDNode<SWinDropItem, unsigned int>* pcNode = m_cItems.AddNode(iRow);
  SWinDropItem* pcItem = pcNode->m_pcItem;
  pcItem->Init(dwData);
  return pcItem;
}

// FUNCTION: AOA_2_8_0 0x513520
// ?SetItem@CWinDropList@@QAEXIKPBDPAUSWinColor@@@Z
void CWinDropList::SetItem(unsigned int uRow, unsigned long dwData,
                           const char* pcText, SWinColor* psColor) {
#line 149
  AOA_ASSERT(m_pcDropTable);
  if (m_pcDropTable->GetCellData(uRow, 0))
    m_pcDropTable->SetCell(uRow, 0u, pcText, dwData, psColor);
  else
    m_pcDropTable->AddRow(pcText, dwData, NULL);
  m_cItems.AddNode(uRow)->m_pcItem->Init(dwData);
}

// FUNCTION: AOA_2_8_0 0x5135E0
// ?SetText@CWinDropList@@QAEXPBD@Z
void CWinDropList::SetText(const char* pcText) {
#line 168
  AOA_ASSERT(m_pcEditBox);
  m_pcEditBox->SetText(pcText);
}

// FUNCTION: AOA_2_8_0 0x513620
// ?ShowDrop@CWinDropList@@QAEX_N@Z
void CWinDropList::ShowDrop(bool bShow) {
  if (m_pcDropTable) {
    m_pcDropTable->Show(bShow);
    if (bShow) {
      m_pcDropTable->BringToTop();
      if (m_pcDropTable->m_pcParent) m_pcDropTable->m_pcParent->BringToTop();
    }
  }
}

// FUNCTION: AOA_2_8_0 0x513670
// ?SetDropHeight@CWinDropList@@QAEXH@Z
void CWinDropList::SetDropHeight(int iHeight) {
  m_iDropHeight = iHeight;
  Layout();
}

// FUNCTION: AOA_2_8_0 0x513690
// ?AddListener@CWinDropList@@QAEXPAVIWinDropNotify@@@Z
void CWinDropList::AddListener(IWinDropNotify* pcDropNotify) {
  for (unsigned int i = 0u; i < m_cDropNotify.GetCount(); i++)
    if (m_cDropNotify[i] == pcDropNotify) return;
  m_cDropNotify.Add(1u, &pcDropNotify);
}

// FUNCTION: AOA_2_8_0 0x5137C0
// ?OnWinSized@CWinDropList@@UAEXPAUSWinRef@@PAUSRect@@1@Z
void CWinDropList::OnWinSized(SWinRef* pcRef, SRect* psWindow,
                              SRect* psScreen) {
  if (pcRef->m_iId == m_sRef.m_iId) Layout();
}

// FUNCTION: AOA_2_8_0 0x5137E0
// ?OnWinScreenMoved@CWinDropList@@UAEXPAUSWinRef@@PAUSRect@@@Z
void CWinDropList::OnWinScreenMoved(SWinRef* pcRef, SRect* psScreen) {
  if (pcRef->m_iId == m_sRef.m_iId) Layout();
}

// FUNCTION: AOA_2_8_0 0x513800
// ?OnClick@CWinDropList@@UAEXHHPAUSWinTableCell@@PAVCGameWndMgr@@@Z
void CWinDropList::OnClick(int iId, int iRow, SWinTableCell* pcCell,
                           CGameWndMgr* pcMouse) {
  if (m_pcDropTable && iId == m_pcDropTable->m_sRef.m_iId &&
      pcMouse->m_sLeft.m_bPressed)
    Select(pcCell->m_pcRow->m_iIndex, pcCell);
}

// FUNCTION: AOA_2_8_0 0x513840
// ?OnMouse@CWinDropList@@UAEXPAUSWinRef@@PAVCGameWndMgr@@@Z
void CWinDropList::OnMouse(SWinRef* pcRef, CGameWndMgr* pcMouse) {
  if (pcMouse->m_sRight.m_bPressed)
    ShowDrop(false);
  else if (pcMouse->m_sLeft.m_bPressed)
    ShowDrop(true);
}

// FUNCTION: AOA_2_8_0 0x5138A0
// ?Layout@CWinDropList@@QAEXXZ
void CWinDropList::Layout() {
  if (m_pcDropTable && m_pcEditBox) {
    SRect sRect;
    sRect.SetPosSize(0, 0, m_sWindow.GetWidth(), m_sWindow.GetHeight());
    m_pcEditBox->SetRect(&sRect);
    if (m_bShowEdit || m_bShowPicture) sRect.top = sRect.bottom + 1;
    sRect.bottom = sRect.top + m_iDropHeight - 1;
    m_pcDropTable->SetRect(&sRect);
    m_pcDropTable->SetColumnWidth(0u, sRect.GetWidth());
  }
}

// TEMPLATE: AOA_2_8_0 0x513960
// ?AddNode@?$CLinkIDList@USWinDropItem@@I@@QAEPAV?$CLinkIDNode@USWinDropItem@@I@@ABI@Z
// SYNTHETIC: AOA_2_8_0 0x513AF0
// ??_G?$CLinkIDNode@USWinDropItem@@I@@UAEPAXI@Z
// VTABLE: AOA_2_8_0 0x59EF30
// class CLinkIDNode<SWinDropItem, unsigned int>

// Compiled from headers in this file:
// FUNCTION: AOA_2_8_0 0x44E7E0
// ?OnWinHover@IWinNotify@@UAEXPAUSWinRef@@_N@Z
