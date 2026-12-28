// The options window with its pages (OptionsDisplay.cpp): the fighters and the
// controls, a 3D menu bar and two message boxes. The original's names here: the
// file's, COptionsDisplay and m_uTextTextureID.
#ifndef OPTIONSDISPLAY_HPP
#define OPTIONSDISPLAY_HPP

#define MSG_TEXT_HEIGHT 15

#include "CtrlCfgWin.hpp"
#include "FighterSelectWin.hpp"

class COptionsDisplay;

// A framed box with a line of text.
// VTABLE: AOA_2_8_0 0x595B6C IWinNotify
// VTABLE: AOA_2_8_0 0x595BB0 CGfxWin
class COptionsMsgWin : public CGfxWin,
                       public IWinNotify  // 0x188 bytes
{
 public:
  COptionsMsgWin();  // 0x477DE0
  // IWinNotify
  virtual void OnWinSized(SWinRef* pcRef, SRect* psWindow,
                          SRect* psScreen);                        // 0x477FE0
  virtual void OnWinScreenMoved(SWinRef* pcRef, SRect* psScreen);  // 0x477F70

  void CreateText(CDxTextMgr* pcTextMgr, int iLayer);
  void SetText(const char* pcText) {
    if (m_dwText && m_pcTextMgr) m_pcTextMgr->SetText(m_dwText, pcText);
  }
  void SetTextColor(int iRed, int iGreen, int iBlue, int iAlpha) {
    m_sTextColor.Set(iRed, iGreen, iBlue, iAlpha);
  }
  void Draw(CDxStageStates* pcStages, IDirect3DDevice7* piDevice) {
    if (m_bVisible) {
      pcStages->Set(0u, D3DTSS_COLOROP, D3DTOP_DISABLE);
      POINT sPos;
      sPos.x = ((m_sScreen.right - m_sScreen.left + 1) >> 1) + m_sScreen.left;
      sPos.y = ((m_sScreen.bottom - m_sScreen.top - MSG_TEXT_HEIGHT) >> 1) +
               m_sScreen.top;
      m_pcTextMgr->PlaceText(m_iLayer, m_dwText, NULL, m_sTextColor.GetARGB(),
                             TEXT_SIZE_UNUSED, &sPos, false, DXTEXT_CENTER);
      m_cFrame.Draw(piDevice, 0u);
    }
  }

  CDxTextMgr* m_pcTextMgr;  // +0x110
  DWORD m_dwText;           // +0x114
  int m_iLayer;             // +0x118
  CGfxList m_cFrame;        // +0x11C
  SGfxColor m_sTextColor;   // +0x184
};

// The tags of the menu's buttons: the high word says which kind.
enum {
  OPTIONSTAG_KIND = 0xFFFF0000u,
  OPTIONSTAG_BUTTON = 0xB70D0000u,
  OPTIONSTAG_MESH = 0xB7920000u,

  OPTIONSBTN_QUIT = 1,
  OPTIONSBTN_CONTROLS,
  OPTIONSBTN_FIGHTER,
  OPTIONSBTN_INFO
};

// A part of the menu's 3D object, or a button.
class COptionsItem  // 0x2A4 bytes
{
 public:
  enum EKind { ceKindMesh, ceKindWindow, ceKindButton };

  COptionsItem() {
    m_iKind = ceKindMesh;
    m_pcWin = NULL;
    m_uTextureID = 0u;
    m_dwTag = 0u;
    m_bHover = false;
    m_bShown = true;
  }
  bool IsShown() const { return m_bShown; }
  unsigned int GetTextureID() const { return m_uTextureID; }
  CDxMesh& GetMesh() { return m_cMesh; }
  ~COptionsItem();  // 0x478050
  // the window that takes the part's clicks
  void CreateWin(int iKind, DWORD dwTag,
                 COptionsDisplay* pcParent);  // 0x4780D0

  void DeleteWin() {
    if (m_pcWin) {
      switch (m_iKind) {
        case ceKindButton:
          delete m_pcWin;
          m_pcWin = NULL;
          break;
      }
    }
  }
  const CStr& GetName() { return m_cMesh.GetName(); }

  CModelFrame m_cFrame;        // +0x000
  CDxMesh m_cMesh;             // +0x084
  int m_iKind;                 // +0x290
  DWORD m_dwTag;               // +0x294
  unsigned long m_uTextureID;  // +0x298
  bool m_bHover;               // +0x29C
  bool m_bShown;               // +0x29D
  CGfxWin* m_pcWin;            // +0x2A0
};

typedef CLinkIDNode<COptionsItem, unsigned int> COptionsItemNode;

// COptionsDisplay::m_iState
#define OPTIONS_SHOWN 1
#define OPTIONS_HIDDEN 3

// VTABLE: AOA_2_8_0 0x595BD8 IWinBtnNotify
// VTABLE: AOA_2_8_0 0x595BDC IWinNotify
// VTABLE: AOA_2_8_0 0x595C20 CGfxWin
class COptionsDisplay : public CGfxWin,
                        public IWinNotify,
                        public IWinBtnNotify  // 0x3F00 bytes
{
 public:
  COptionsDisplay();                                     // 0x478240
  virtual bool Read(CDataStream* pcStream, bool bSize);  // 0x478710
  virtual bool OnKey(CKeyMgr* pcKeyMgr);                 // 0x478730

  // IWinNotify
  virtual void OnWinSized(SWinRef* pcRef, SRect* psWindow,
                          SRect* psScreen);                        // 0x479B90
  virtual void OnWinScreenMoved(SWinRef* pcRef, SRect* psScreen);  // 0x479B10
  virtual void WinChangedVisibile(SWinRef* pcRef, bool bOn);       // 0x479630
  virtual void OnWinHover(SWinRef* pcRef, bool bOn);               // 0x4799E0
  // IWinBtnNotify
  virtual void OnPress(CWinBtn* pcBtn, bool bDown, bool bInside);  // 0x479720

  void Setup(CDx3DSurface* pc3D);                        // 0x478AD0
  void SelectFighter(const char* pcName, int iUnused);   // 0x479530
  void ShowMessage(const char* pcText);                  // 0x479550
  void ShowControls();                                   // 0x4795A0
  void Update(CDx7Api::SView* pView);                    // 0x4795D0
  void Render(IDirect3DDevice7* piDevice, bool bScene);  // 0x479C10
  // the rectangle on the screen that covers a box
  void Project(const CGfxBox* pcBox, SRect* psRect);  // 0x4788C0
  // the item with a tag or, if there is none, a name; NULL if there is neither
  COptionsItemNode* FindNode(DWORD dwTag, const char* pcName)  // 0x47A370
  {
    COptionsItemNode* pcFound = NULL;
    if (dwTag)
      for (COptionsItemNode* pcNode = m_cItems.m_pcFirstNode;
           pcNode && !pcFound; pcNode = pcNode->m_pcNext)
        if (pcNode->GetItem()->m_dwTag == dwTag) pcFound = pcNode;
    if (!pcFound && pcName)
      for (COptionsItemNode* pcNode = m_cItems.m_pcFirstNode;
           pcNode && !pcFound; pcNode = pcNode->m_pcNext)
        if (((CStr&)pcNode->GetItem()->GetName()).Compare(pcName, false))
          pcFound = pcNode;
    return pcFound;
  }
  COptionsItem* AddItem() { return m_cItems.AddNode()->GetItem(); }
  void OpenBtn(COptionsItem* pcItem, DWORD dwTag, const char* pcName,
               CGfxMesh* pcMesh) {
    pcItem->CreateWin(COptionsItem::ceKindButton, dwTag, this);
    SRect sRect;
    Project(&pcMesh->m_cBox, &sRect);
    CGfxWin* pcWin = pcItem->m_pcWin;
    pcWin->SetName(pcName);
    pcWin->SetRect(&sRect);
    pcWin->Show(true);
  }
  COptionsItem* FindItem(DWORD dwTag) {
    COptionsItemNode* pcNode = FindNode(dwTag, NULL);
    return pcNode ? pcNode->GetItem() : NULL;
  }
  // the pages
  void OpenControls() {
    if (!m_bVisible) Show(true);
    m_cFighterWin.Show(false);
    m_cCtrlWin.Show(true);
  }
  void OpenFighters() {
    if (!m_bVisible) Show(true);
    m_cCtrlWin.Show(false);
    m_cFighterWin.Show(true);
  }
  void OpenInfo() {
    if (!m_bVisible) Show(true);
    m_cCtrlWin.Show(false);
    m_cFighterWin.Show(false);
  }
  void SetState(int iState, DWORD dwNow) {
    m_dwChanged = dwNow;
    m_iState = iState;
  }
  void SetMessage(const char* pcText) {
    if (m_bVisible) {
      m_pcMsgWin->SetText(pcText);
      m_pcMsgWin->Show(true);
    }
  }

  void SetInfo(const char* pcText) {
    if (m_pcInfoWin) {
      m_pcInfoWin->SetText(pcText);
      m_pcInfoWin->Show(true);
    }
  }

  CDx3DSurface* m_pc3D;                // +0x114
  CFighterSelectWin m_cFighterWin;     // +0x118
  CCtrlCfgWin m_cCtrlWin;              // +0x2098
  CGfxList m_cBack;                    // +0x2B8C the background
  DWORD m_dwChanged;                   // +0x2BF4 when it was shown or hidden
  DWORD m_dwNow;                       // +0x2BF8
  int m_iState;                        // +0x2BFC OPTIONS_..
  DWORD m_dwUnused;                    // +0x2C00
  CGfxWinTable m_cTable;               // +0x2C04
  COptionsMsgWin* m_pcMsgWin;          // +0x341C
  COptionsMsgWin* m_pcInfoWin;         // +0x3420
  CVarArray<CDxMesh> m_cMeshes;        // +0x3424
  unsigned long m_uTextTextureID;      // +0x3438 odtextur.tga
  CGfxObj m_cGfxObj;                   // +0x343C copies of the buttons' meshes
  CGfxHitTest m_cHitTest;              // +0x3778
  CStr m_cUnused;                      // +0x37B4
  DWORD m_adwUnusedA[2];               // +0x37C0
  CModelFrame m_cFrontFrame;           // +0x37C8
  CModelFrame m_cBackFrame;            // +0x384C
  CVector m_vFrontPos;                 // +0x38D0
  CVector m_vBackPos;                  // +0x38DC
  int m_iTextLayer;                    // +0x38E8
  float m_fScale;                      // +0x38EC
  DWORD m_adwUnusedB[2];               // +0x38F0
  CLinkIDList<COptionsItem> m_cItems;  // +0x38F8
  SWinPoint m_asUnused[9];             // +0x3908
  CVarArray<unsigned long> m_cTexts;   // +0x3950
  CDxLight m_cLight;                   // +0x3964
  CFighterView m_cView;                // +0x3C18
  CFighterView m_cEdgeView;            // +0x3D10
  CFighterView m_cSideView;            // +0x3E08
};

#if AOA_VERSION < AOA_2_9_2  // the sizes there are not all known yet
typedef char COptionsDisplaySizeCheck[sizeof(COptionsDisplay) == 0x3F00u &&
                                              sizeof(COptionsMsgWin) == 0x188u
                                          ? 1
                                          : -1];
#endif

#endif
