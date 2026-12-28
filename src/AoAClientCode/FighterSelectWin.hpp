// The window that shows the fighters and their configurations and changes the
// player's (FighterSelectWin.cpp). The original's names here: the file's,
// m_pcShowGfxObj and m_uTextureID.
#ifndef FIGHTERSELECTWIN_HPP
#define FIGHTERSELECTWIN_HPP

#ifndef D3D_OVERLOADS
#define D3D_OVERLOADS  // the matrices are set by row and column
#endif
#include "AoAGame.h"
#include "ChaseView.hpp"
#include "DxLight.hpp"
#include "DxMesh.hpp"
#include "DxObj.hpp"
#include "DxWin.hpp"
#include "GfxObj.hpp"
#include "GfxWinTable.hpp"
#include "WinDropList.hpp"
#include "WinMgr.hpp"

class CFighterSelectWin;

#define RIGHT_ANGLE_RADIANS 1.5707963705f

// Turns a vector into the frame's own axes.
inline void ToFrame(CFrame* pcFrame, CVector* pvVec) {
  float fZ =
      (pcFrame->m_vDir.x * pvVec->x + (float)(pcFrame->m_vDir.y * pvVec->y)) +
      pcFrame->m_vDir.z * pvVec->z;
  float fY = (pcFrame->m_vUp.x * pvVec->x + pcFrame->m_vUp.y * pvVec->y) +
             pcFrame->m_vUp.z * pvVec->z;
  pvVec->x = pcFrame->m_vRight.y * pvVec->y + pcFrame->m_vRight.z * pvVec->z +
             pcFrame->m_vRight.x * pvVec->x;
  pvVec->y = fY;
  pvVec->z = fZ;
}

// One of the camera's axes; its dot product is summed without brackets, unlike
// CVector's.
class CViewAxis : public CVector {
 public:
  float Dot(const CVector& rvVec) const {
    return z * rvVec.z + y * rvVec.y + x * rvVec.x;
  }
};

// A chase camera that keeps its view matrix.
// VTABLE: AOA_2_8_0 0x59581C
class CFighterView : public CChaseView  // 0xF8 bytes
{
 public:
  const CViewAxis& GetViewRight() { return *(CViewAxis*)m_pvRight; }
  const CViewAxis& GetViewUp() { return *(CViewAxis*)m_pvUp; }
  const CViewAxis& GetViewDir() { return *(CViewAxis*)m_pvDir; }
  const CVector& GetViewPos() { return *(CVector*)m_pvPos; }
  virtual void Update(DWORD dwNow)  // 0x469DB0
  {
    CChaseView::Update(dwNow);
    m_sView(0, 3) = 0;
    m_sView(1, 3) = 0;
    m_sView(2, 3) = 0;
    m_sView(3, 3) = 1.0f;
    m_sView(0, 0) = m_pvRight->x;
    m_sView(1, 0) = m_pvRight->y;
    m_sView(2, 0) = m_pvRight->z;
    m_sView(0, 1) = m_pvUp->x;
    m_sView(1, 1) = m_pvUp->y;
    m_sView(2, 1) = m_pvUp->z;
    m_sView(0, 2) = m_pvDir->x;
    m_sView(1, 2) = m_pvDir->y;
    m_sView(2, 2) = m_pvDir->z;
  }

  // the view's position part, and the whole
  D3DMATRIX* GetView() {
    m_sView(3, 0) = -GetViewRight().Dot(GetViewPos());
    m_sView(3, 1) = -GetViewUp().Dot(GetViewPos());
    m_sView(3, 2) = -GetViewDir().Dot(GetViewPos());
    return &m_sView;
  }

  D3DMATRIX m_sView;  // +0xB8
};

// The tags of the parts: the high word says which kind, the low word which one.
enum {
  FIGHTERTAG_KIND = 0xFFFF0000u,
  FIGHTERTAG_BUTTON = 0xB7810000u,
  FIGHTERTAG_MESH = 0xB7920000u,

  FIGHTERBTN_CLOSE = 0,
  FIGHTERBTN_SELECT
};

// A part of the window's 3D object, or a button.
class CFighterItem  // 0x2A4 bytes
{
 public:
  enum EKind { ceKindMesh, ceKindWindow, ceKindButton, ceKindLines };

  CFighterItem() {
    m_iKind = ceKindMesh;
    m_pcWin = NULL;
    m_uTextureID = 0u;
    m_dwTag = 0u;
    m_bHover = false;
    m_bShown = true;
    m_cMesh.m_bUseTextures = false;
  }
  ~CFighterItem();  // 0x466090
  // the window that takes the part's clicks
  void CreateWin(int iKind, DWORD dwTag,
                 CFighterSelectWin* pcParent);  // 0x466110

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

  CModelFrame m_cFrame;        // +0x000
  CDxMesh m_cMesh;             // +0x084
  int m_iKind;                 // +0x290
  DWORD m_dwTag;               // +0x294
  unsigned long m_uTextureID;  // +0x298
  bool m_bHover;               // +0x29C
  bool m_bShown;               // +0x29D
  CGfxWin* m_pcWin;            // +0x2A0
};

typedef CLinkIDNode<CFighterItem, unsigned int> CFighterItemNode;

// The texts of the window.
enum {
  FIGHTERTEXT_NAME,
  FIGHTERTEXT_TITLE,
  FIGHTERTEXT_MODEL,
  FIGHTERTEXT_TYPE,
  FIGHTERTEXT_MAKER,
  FIGHTERTEXT_CONFIG,
  FIGHTERTEXT_NATION,
  FIGHTERTEXT_TAGNATION,
  FIGHTERTEXT_TAGMAKER,
  FIGHTERTEXT_TAGCONFIG,
  FIGHTERTEXT_COUNT
};

// VTABLE: AOA_2_8_0 0x59578C ISliderNotify
// VTABLE: AOA_2_8_0 0x595790 IGfxTableNotify
// VTABLE: AOA_2_8_0 0x5957AC IWinBtnNotify
// VTABLE: AOA_2_8_0 0x5957B0 IWinNotify
// VTABLE: AOA_2_8_0 0x5957F4 CGfxWin
class CFighterSelectWin : public CGfxWin,
                          public IWinNotify,
                          public IWinBtnNotify,
                          public IGfxTableNotify,
                          public ISliderNotify  // 0x1F80 bytes
{
 public:
  CFighterSelectWin();                             // 0x466280
  virtual ~CFighterSelectWin();                    // 0x466630
  virtual CGfxWin* OnMouse(CGameWndMgr* pcMouse);  // 0x467F00

  // IWinNotify
  virtual void OnWinSized(SWinRef* pcRef, SRect* psWindow,
                          SRect* psScreen);                        // 0x469760
  virtual void OnWinScreenMoved(SWinRef* pcRef, SRect* psScreen);  // 0x4697F0
  virtual void WinChangedVisibile(SWinRef* pcRef,
                                  bool bOn);          // 0x565840 (folded)
  virtual void OnWinHover(SWinRef* pcRef, bool bOn);  // 0x469880
  // IWinBtnNotify
  virtual void OnPress(CWinBtn* pcBtn, bool bDown, bool bInside);  // 0x469970
  // IGfxTableNotify
  virtual void OnSelect(unsigned long dwTag, int iRow,
                        unsigned long dwData);  // 0x467DF0
  // ISliderNotify
  virtual void OnSlide(int iId, int iPos, SRect* psThumb);  // 0x469A60

  void Setup(CDx3DSurface* pc3D);                       // 0x466B50
  void Update(CDx7Api::SView* pView);                   // 0x467F50
  void Draw(IDirect3DDevice7* piDevice, bool bScene);   // 0x4681B0
  void SelectFighter(const char* pcName, int iUnused);  // 0x468C50
  // the rectangle on the screen that covers an item's box as seen from pvEye
  void Project(SRect* psRect, CGfxItemBase* pcItem, const D3DVECTOR* pvEye,
               float fScale);  // 0x4668C0

  // the items and the text block on top of them
  void DrawItems(IDirect3DDevice7* piDevice, CDxRenderStates* pcStates,
                 CDxStageStates* pcStages) {
    pcStates->Set(D3DRENDERSTATE_ZFUNC, D3DCMP_LESSEQUAL);
    pcStates->Set(D3DRENDERSTATE_ALPHABLENDENABLE, FALSE);
    pcStages->Set(0u, D3DTSS_COLOROP, D3DTOP_MODULATE);
    pcStages->Set(0u, D3DTSS_COLORARG1, D3DTA_TEXTURE);
    g_pcGfx->GetImageMgr()->SetCurrentTexture(m_uTextureID, 0, 0);
    for (CFighterItemNode* pcNode = m_cItems.m_pcFirstNode; pcNode;
         pcNode = pcNode->m_pcNext) {
      CFighterItem* pcItem = pcNode->GetItem();
      if (pcItem->m_bShown) {
        if (pcItem->m_iKind == CFighterItem::ceKindLines)
          pcStates->Set(D3DRENDERSTATE_ZWRITEENABLE, FALSE);
        if (pcItem->m_uTextureID) {
          pcStages->Set(0u, D3DTSS_COLOROP, D3DTOP_MODULATE);
          pcStages->Set(0u, D3DTSS_COLORARG1, D3DTA_TEXTURE);
        } else
          pcStages->Set(0u, D3DTSS_COLOROP, D3DTOP_SELECTARG2);
        pcItem->m_cMesh.DrawPrimitive(NULL, piDevice, 0u);
        if (pcItem->m_iKind == CFighterItem::ceKindLines)
          pcStates->Set(D3DRENDERSTATE_ZWRITEENABLE, TRUE);
      }
    }
    pcStages->Set(0u, D3DTSS_COLOROP, D3DTOP_MODULATE);
    m_cBlock.Draw(piDevice);
  }
  CFighterItem* AddItem() { return m_cItems.AddNode()->GetItem(); }
  // the item with a tag, or NULL
  CFighterItem* FindItem(DWORD dwTag) {
    for (CFighterItemNode* pcNode = m_cItems.m_pcFirstNode; pcNode;
         pcNode = pcNode->m_pcNext)
      if (pcNode->m_pcItem->m_dwTag == dwTag) return pcNode->m_pcItem;
    return NULL;
  }

  CDx3DSurface* m_pc3D;                // +0x11C
  DWORD m_dwUnused;                    // +0x120
  CGfxWinTable m_cFighters;            // +0x124 "FighterList"
  CGfxWinTable m_cConfigs;             // +0x93C "ConfigList"
  unsigned long m_uTextureID;          // +0x1154 odtextur.tga
  CVarArray<CDxMesh> m_cMeshes;        // +0x1158 two outlines of the model
  CGfxObj m_cGfxObj;                   // +0x116C
  CGfxHitTest m_cHitTest;              // +0x14A8
  CStr m_cName;                        // +0x14E4 the fighter on show
  DWORD m_dwConfig;                    // +0x14F0 -1 when it can't be had
  CGfxObj* m_pcShowGfxObj;             // +0x14F4 its model
  CDxObj* m_pcDxObj;                   // +0x14F8
  CModelFrame m_cFrontFrame;           // +0x14FC the model is shown twice
  CModelFrame m_cBackFrame;            // +0x1580
  CVector m_vFrontPos;                 // +0x1604
  CVector m_vBackPos;                  // +0x1610
  int m_iTextLayer;                    // +0x161C
  float m_fScale;                      // +0x1620
  CLinkIDList<CFighterItem> m_cItems;  // +0x1624
  CPoint m_sNamePos;                   // +0x1634
  CPoint m_sModelPos;                  // +0x163C
  CPoint m_sTypePos;                   // +0x1644
  CPoint m_sNationPos;                 // +0x164C
  CPoint m_sTitlePos;                  // +0x1654
  CPoint m_sMakerPos;                  // +0x165C
  CPoint m_sConfigPos;                 // +0x1664
  SWinPoint m_sListSize;               // +0x166C of the two tables
  SWinPoint m_sConfigSize;             // +0x1674
  CPoint m_sTagNationPos;              // +0x167C
  CPoint m_sTagMakerPos;               // +0x1684
  CPoint m_sTagConfigPos;              // +0x168C
  CVarArray<unsigned long> m_cTexts;   // +0x1694 by FIGHTERTEXT_*
  CDxLight m_cLight;                   // +0x16A8
  CFighterView m_cView;                // +0x195C of the window
  CFighterView m_cEdgeView;            // +0x1A54 of the outlines
  CFighterView m_cSideView;            // +0x1B4C
  CDxFVFBlock m_cBlock;                // +0x1C44
  CWinSlider m_cSlider;                // +0x1CEC
  int m_iThumb;                        // +0x1F74 blocks in m_cBlock: a frame
  int m_iTrack;                        // +0x1F78
  int m_iPage;                         // +0x1F7C
};

#if AOA_VERSION < AOA_2_9_2  // the sizes there are not all known yet
typedef char CFighterSelectWinSizeCheck[sizeof(CFighterSelectWin) == 0x1F80u &&
                                                sizeof(CFighterItem) == 0x2A4u
                                            ? 1
                                            : -1];
#endif

#endif
