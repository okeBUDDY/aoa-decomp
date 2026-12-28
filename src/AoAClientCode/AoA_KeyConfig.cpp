// The window between AoA_InfoWin and AoA_RadarDisp in the exe
// (0x414090-0x4145BF).
// Nothing makes one, so the linker dropped its own code: only the names of its
// pictures and the parts of its view on the key manager are left. Build 2.7.1
// still has the whole window (0x42B1E0 to 0x42EA60 there), in which the keys
// were set, one table for each group of actions.

// the headers below need these first
#include "Str.hpp"
#include "WinTypes.hpp"

#include "AoAAssert.hpp"
#include "ClassLinker.hpp"
#include "DataHandler.hpp"
#include "DxSurface.hpp"
#include "GfxDropList.hpp"
#include "GfxWinBase.hpp"
#include "GfxWinTable.hpp"
#include "KeyMgr.hpp"
#include "WinMgr.hpp"

// SYNTHETIC: AOA_2_8_0 0x414090
// $E
// SYNTHETIC: AOA_2_8_0 0x4140E0
// $E
// GLOBAL: AOA_2_8_0 0x5E2E58
static CStr s_acImageNames[2] = {"kwinhilt.tga", "kwinanm1.tga"};

// s_acImageNames
#define KEYPIC_FRAME 0
#define KEYPIC_BUTTONS 1
#define KEYPICS 2
// columns of a table of keys
#define KEYCOL_DESC 0
#define KEYCOL_KEY 1
#define DESC_WIDTH 100
#define KEY_WIDTH 150
#define DESC_INDENT 3
#define TABLE_ROW_GAP 1
#define SLIDER_BUTTON_SIZE 5
#define CATEGORY_HEIGHT 10
#define GROUP_GENERAL 0u  // the keys of no other group
#define CATEGORY_FONT "Small Fonts", 8, 0
#define TABLE_COLOR 24, 27, 38
#define KEY_HOVER_COLOR 200, 200, 0

// GUESS: not in the exe, the linker dropped the window. Known from: its texts,
// in this file's place in .data ("pcKeyMgr" of an assert, the error text,
// "Description", "General"), ~CKeyInfo (0x414150), which stands here too, and
// ~CKeyView (0x414100) in front of its deleting destructor, so an unfinished
// CKeyWin had to clean up its view. The text is that of build 2.7.1. Left out:
// the four buttons, the field for conflicts between keys and the window's
// layout, of which nothing is left in 2.8.0. Made up: the names, except
// pcKeyMgr.
class CKeyWin : public CGfxWinBase,
                public IGfxTableNotify,
                public IDropListNotify,
                public CKeyView {
 public:
  typedef CLinkIDNode<CGfxWinTable, unsigned int> CTableNode;

  CKeyWin();
  virtual void SetGfxEngine(void* pcGfxEngine);
  void AddCategory(unsigned int uGroup, const char* pcName);
  void ShowCategory(unsigned int uGroup);
  void AttachKeyMgr(CKeyMgr* pcKeyMgr);
  void ClearKey();

  CVarArray<CDxSurface*> m_cImages;
  CLinkIDList<CGfxWinTable, unsigned int> m_cTables;  // one for each group
  CTableNode* m_pcShown;
  CGfxDropList m_cCategories;
  CKeyMgr* m_pcKeyMgr;
  SRect m_rcTable;
  SGfxColor m_sTableColor;
};

CKeyWin::CKeyWin() {
  m_pcShown = NULL;
  m_pcKeyMgr = NULL;
  m_sTableColor = SGfxColor(TABLE_COLOR);
  ClearBackColor();
  m_cImages.SetSize(KEYPICS);
  for (unsigned int i = 0u; i < m_cImages.GetCount(); i++)
    m_cImages[i] = new CDxSurface;
  m_cCategories.SetText("Category_DropList");
  AddChild(&m_cCategories, false);
  m_cCategories.SetFont(CATEGORY_FONT);
  m_cCategories.SetNotify(this);
  m_cCategories.SetHoverItems(true);
  m_cCategories.SetCloseOnLeave(true);
  m_cCategories.SetCloseOnPick(true);
  AddCategory(GROUP_GENERAL, "General");
  ShowCategory(GROUP_GENERAL);
}

// A table for the keys of uGroup, or a new name for the one that is there.
void CKeyWin::AddCategory(unsigned int uGroup, const char* pcName) {
  CTableNode* pcNode = m_cTables.Find(uGroup);
  if (pcNode) {
    pcNode->GetItem()->SetText(pcName);
    SDropItem* psItem = m_cCategories.FindItem(uGroup);
    if (psItem) {
      psItem->m_cText = pcName;
      m_cCategories.m_bDirty = true;
    }
    return;
  }
  pcNode = m_cTables.AddNode();
  pcNode->SetNodeID(uGroup);
  CGfxWinTable* pcTable = pcNode->GetItem();
  AddChild(pcTable, false);
  pcTable->SetText(pcName);
  pcTable->SetNotify(this);
  pcTable->SetRowGap(TABLE_ROW_GAP);
  pcTable->SetRect(&m_rcTable);
  pcTable->SetBackColor(m_sTableColor);
  CGfxSlider& rcSlider = pcTable->GetSlider();
  AddChild(&rcSlider, false);
  rcSlider.SetUpSize(SLIDER_BUTTON_SIZE);
  rcSlider.SetDownSize(SLIDER_BUTTON_SIZE);
  rcSlider.SetVisibleParts(true, true, true);
  rcSlider.SetHasHover(true);
  rcSlider.Hide();
  SGfxTableCol* psCol = pcTable->AddColumn("Description", DESC_WIDTH);
  psCol->m_iHeaderAlign = TABLE_ALIGN_CENTER;
  psCol->m_bEditable = true;
  psCol->m_iIndent = DESC_INDENT;
  psCol = pcTable->AddColumn("Key", KEY_WIDTH);
  psCol->m_iHeaderAlign = TABLE_ALIGN_CENTER;
  psCol->m_bEditable = true;
  psCol->m_sHoverColor = SGfxColor(KEY_HOVER_COLOR);
  psCol->m_bFocusEdit = false;
  pcTable->HideHeader();
  pcTable->SetRedrawOnFocus(true);
  pcTable->Hide();
  m_cCategories.AddItem(uGroup, CATEGORY_HEIGHT, pcName);
}

void CKeyWin::ShowCategory(unsigned int uGroup) {
  if (m_pcShown) m_pcShown->GetItem()->Hide();
  m_pcShown = m_cTables.Find(uGroup);
  if (m_pcShown) m_pcShown->GetItem()->Show();
}

void CKeyWin::SetGfxEngine(void* pcGfxEngine) {
  if (m_pcGfxEngine) return;
  CGfxWinBase::SetGfxEngine(pcGfxEngine);
  CStr cFile("hud.aoa");
  CDataHandler cData(cFile.m_pcStr, 0);
  if (!cData.IsValid()) {
    g_cLog.Printf("ERROR[%s]: unable to locate <%s>", __FILE__, cFile.Str());
    return;
  }
  for (int i = 0; i < KEYPICS; i++) {
    char* pcData = cData.GetEntry(s_acImageNames[i].Str(), NULL);
    if (!pcData) {
      g_cLog.Printf("ERROR[%s]: unable to locate [%s] from [%s]", __FILE__,
                    s_acImageNames[i].Str(), cFile.Str());
      return;
    }
    CDxSurface* pcSurface = m_cImages[i];
    pcSurface->SetName(s_acImageNames[i].Str());
    bool bLoaded = pcSurface->LoadFile(pcData, true, false);
    delete pcData;
    pcSurface->SetTransparencyColor(0u, 0u, 0);
    if (!bLoaded) {
      g_cLog.Printf("ERROR[%s]: unable to create comm win frame", __FILE__);
      pcSurface->Free();
      return;
    }
    if (i == KEYPIC_FRAME)
      SetSize(pcSurface->GetSurfWidth(), pcSurface->GetSurfHeight(), true);
  }
}

// Shows the keys of pcKeyMgr from now on.
void CKeyWin::AttachKeyMgr(CKeyMgr* pcKeyMgr) {
#line 499
  AOA_ASSERT(pcKeyMgr);
  m_pcKeyMgr = pcKeyMgr;
  pcKeyMgr->AddView(this);
  for (CTableNode* pcNode = m_cTables.m_pcFirstNode; pcNode;
       pcNode = pcNode->GetNext())
    pcNode->GetItem()->RemoveRows();
}

// The action of the selected row has no key any more.
void CKeyWin::ClearKey() {
  if (!m_pcShown) return;
  CGfxWinTable* pcTable = m_pcShown->GetItem();
  int iRow = pcTable->GetSelectedRow();
  if (iRow < 0) return;
  CKeyInfo cKey;
  unsigned long dwKeyId = pcTable->GetRowData(iRow);
  SGfxTableCell* psCell = pcTable->GetItemCell(KEYCOL_DESC, iRow);
  cKey.m_sData.sAction = (short)psCell->m_dwData;
  m_pcKeyMgr->BindKey(dwKeyId, &cKey);
  pcTable->SetCell(KEYCOL_KEY, iRow, "", dwKeyId);
}

// FUNCTION: AOA_2_8_0 0x414100
// ??1CKeyView@@UAE@XZ
// SYNTHETIC: AOA_2_8_0 0x414130
// ??_GCKeyView@@UAEPAXI@Z
// TEMPLATE: AOA_2_8_0 0x414180
// ?SetLinker@?$CLinkedView@VCKeyMgr@@@@UAEXPAV?$CClassLinker@VCKeyMgr@@@@K@Z
// SYNTHETIC: AOA_2_8_0 0x414270
// ??_G?$CLinkedView@VCKeyMgr@@@@UAEPAXI@Z
// VTABLE: AOA_2_8_0 0x593F0C
// class CLinkedView<CKeyMgr>
// TEMPLATE: AOA_2_8_0 0x4142B0
// ?Add@?$CPtrDataList@V?$CLinkedView@VCKeyMgr@@@@@@QAEPAV?$CPtrDNode@V?$CLinkedView@VCKeyMgr@@@@@@PAV?$CLinkedView@VCKeyMgr@@@@ABK_N@Z
// SYNTHETIC: AOA_2_8_0 0x414490
// ??_G?$CPtrDNode@V?$CLinkedView@VCKeyMgr@@@@@@UAEPAXI@Z
// VTABLE: AOA_2_8_0 0x593F24
// class CPtrDNode<CLinkedView<CKeyMgr>>
