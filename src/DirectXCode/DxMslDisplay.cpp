#line 2 "D:\\dv\\aoa\\src\\DirectXCode\\DxMslDisplay.cpp"
// The missile display (original: D:\dv\aoa\src\DirectXCode\DxMslDisplay.cpp,
// 0x539340-0x53B490).
#include "DxMslDisplay.hpp"
#include "AoAAssert.hpp"
#include "AoAGame.h"
#include "AoA_SceneObj.hpp"
#include "AoA_ShipSystem.hpp"
#include "Point.hpp"
#include "ResMgr.hpp"
#include "Str.hpp"
#include "WinTypes.hpp"

#define MSL_TEXTURE "msldisp1.tga"
#define TEXTURE_SIZE 256
#define FONT_SURFACE 2
#define TEXT_FONT 3
#define LINE_HEIGHT 15  // of a missile
#define SLOT_WIDTH 88   // of a missile's button
#define SLOT_HEIGHT 17
#define MOUNT_WIDTH \
  15  // of a mount's button, below them in the picture the line between two
#define MOUNT_HEIGHT 14
#define MOUNT_PICTURE 109  // the height of all that
#define LINE_TOP 60
#define LINE_END_TOP 104
#define HOOK_WIDTH 8  // from a mount to its missiles
#define HOOK_HEIGHT 11
#define BOX_SIZE 13  // of a mount's button

// Launches from this slot of its mount only.
void SelectSlot(CMountSlot* pcAttachment) {
  pcAttachment->m_iSelected = 1;
  pcAttachment->SetChanged();
  CMountSystemData* pcParentMount = pcAttachment->GetMount();
#line 19
  AOA_ASSERT(pcParentMount);
  for (CMountSlot* pcSlot = pcParentMount->FindSlot(OBJCLASS_MISSILE); pcSlot;
       pcSlot = pcParentMount->GetNextSlot()) {
    if (pcSlot != pcAttachment) {
      pcSlot->m_iSelected = 0;
      pcSlot->SetChanged();
    }
  }
}

static inline void FormatCount(CStr& rcText, int iCount) {
  rcText.Format("%d", iCount);
}

static inline void DeselectSlot(CMountSlot* pcAttachment) {
  pcAttachment->m_iSelected = 0;
  pcAttachment->SetChanged();
}

// FUNCTION: AOA_2_8_0 0x539340
// ?OnPress@CMslSlotNotify@@UAEXPAVCWinBtn@@_N1@Z
void CMslSlotNotify::OnPress(CWinBtn* pcBtn, bool bDown, bool bInside) {
  CMountSlot* pcAttachment = (CMountSlot*)pcBtn->GetTag();
#line 48
  AOA_ASSERT(pcAttachment);
  if (pcAttachment->m_iLoaded != 0) {
    if (bDown)
      SelectSlot(pcAttachment);
    else
      DeselectSlot(pcAttachment);
  }
}

// FUNCTION: AOA_2_8_0 0x539410
// ?OnPress@CMslMountNotify@@UAEXPAVCWinBtn@@_N1@Z
void CMslMountNotify::OnPress(CWinBtn* pcBtn, bool bDown, bool bInside) {
  CMountSystemData* pcMount = (CMountSystemData*)pcBtn->GetTag();
#line 78
  AOA_ASSERT(pcMount);
  pcMount->m_bArmed = bDown;
  if (bDown) m_pcSystems->ReloadMissiles();
}

// FUNCTION: AOA_2_8_0 0x539460
// ??0CDxMslDisplay@@QAE@XZ
CDxMslDisplay::CDxMslDisplay() : CGfxWin(NULL) {
  SetName("Missile Display");
  m_pcTexture = NULL;
  m_pcShownSystems = NULL;
  m_pcSystems = NULL;
  m_iLineBlocks = 0;
  m_iHookBlocks = 0;
  m_uMounts = 0;
  m_cBlock.Setup(true, true, false, 1);
  m_sNameColor.Set(127, 111, 95);
  m_sEmptyColor.Set(255, 0, 0);
  m_sCountColor = m_sNameColor;
  m_sCountColor.Scale(1.0f);
  m_pcSlotNotify = new CMslSlotNotify;
  m_pcMountNotify = new CMslMountNotify;
  m_cTexBlocks.SetSize(NUM_BLOCKS);
  m_cTexBlocks.Fill(0);
  m_bLoadSize = false;
  Show(true);
  MoveTo(30, 300);
  SetSize(100, 100);
  Attach(this);
}

// SYNTHETIC: AOA_2_8_0 0x5396F0
// ??_GCDxMslDisplay@@UAEPAXI@Z

// (placeholder)
static inline void RemoveTexture(CDxTex* pcTexture) {
  if (pcTexture) {
    CDxImageMgr* pcImageMgr = g_pcGfx->m_pcImageMgr;
    pcImageMgr->RemoveTexture(pcTexture);
  }
}

// FUNCTION: AOA_2_8_0 0x539710
// ??1CDxMslDisplay@@UAE@XZ
CDxMslDisplay::~CDxMslDisplay() {
  m_cMounts.RemoveAll();
  RemoveTexture(m_pcTexture);
  SAFE_DELETE(m_pcSlotNotify);
  SAFE_DELETE(m_pcMountNotify);
}

// FUNCTION: AOA_2_8_0 0x539A00
// ?Setup@CDxMslDisplay@@QAEXXZ
void CDxMslDisplay::Setup() {
  CDxImageMgr* pcImageMgr = g_pcGfx->m_pcImageMgr;
  if (m_pcTexture) pcImageMgr->RemoveTexture(m_pcTexture);
  CDxSurface* pcFontSurface = pcImageMgr->GetSurface(
      g_pcGfx->m_pTextMgr->m_cFonts[FONT_SURFACE].m_dwSurface, NULL);
#line 144
  AOA_ASSERT(pcFontSurface);
  IDirectDrawSurface7* piLike = pcFontSurface->m_cSurfaceList[0].piDxSurface;
  m_pcTexture =
      pcImageMgr->AllocCompatibleTexture(TEXTURE_SIZE, TEXTURE_SIZE, piLike);
  CDxSurface* pcSrcSurface = pcImageMgr->GetSurface(
      pcImageMgr->LoadPlainImage(MSL_TEXTURE, false, piLike), NULL);
#line 151
  AOA_ASSERT(pcSrcSurface);
  SRect rcSrc;
  SDxFrameUse* psBlock = m_pcTexture->Alloc(SLOT_WIDTH, 2 * SLOT_HEIGHT, 0);
  m_cTexBlocks[BLOCK_SLOT] = psBlock;
  rcSrc.SetPosSize(18, 1, SLOT_WIDTH, 2 * SLOT_HEIGHT);
  pcSrcSurface->Blit(m_pcTexture->m_pcSurface,
                     &CPoint(psBlock->rcArea.left, psBlock->rcArea.top),
                     &rcSrc);
  psBlock = m_pcTexture->Alloc(MOUNT_WIDTH, MOUNT_PICTURE, 0);
  m_cTexBlocks[BLOCK_MOUNT] = psBlock;
  rcSrc.SetPosSize(1, 1, MOUNT_WIDTH, MOUNT_PICTURE);
  pcSrcSurface->Blit(m_pcTexture->m_pcSurface,
                     &CPoint(psBlock->rcArea.left, psBlock->rcArea.top),
                     &rcSrc);
  psBlock = m_pcTexture->Alloc(HOOK_WIDTH, HOOK_HEIGHT, 0);
  m_cTexBlocks[BLOCK_HOOK] = psBlock;
  rcSrc.SetPosSize(115, 2, 13, HOOK_HEIGHT);
  pcSrcSurface->Blit(m_pcTexture->m_pcSurface,
                     &CPoint(psBlock->rcArea.left, psBlock->rcArea.top),
                     &rcSrc);
}

// FUNCTION: AOA_2_8_0 0x539C20
// ?SetSystems@CDxMslDisplay@@QAEXPAVCSceneObj@@@Z
void CDxMslDisplay::SetSystems(CSceneObj* pcSystems) {
#line 178
  AOA_ASSERT(m_pcTexture);
  m_cMounts.RemoveAll();
  m_pcSystems = pcSystems;
  m_pcSlotNotify->m_pcSystems = pcSystems;
  m_pcMountNotify->m_pcSystems = pcSystems;
  if (!pcSystems) {
    m_pcShownSystems = NULL;
    m_cShipName.Free();
    return;
  }
  m_cShipName = pcSystems->m_cTypeName;
  m_pcShownSystems = pcSystems;
  CStr cText;
  SWinPoint sTexSize(m_pcTexture->m_pcSurface->GetSurfWidth(),
                     m_pcTexture->m_pcSurface->GetSurfHeight());
  SRect rcTex;
  for (CMountSystemData* pcMount =
           (CMountSystemData*)pcSystems->GetFirstMount(OBJCLASS_MISSILE);
       pcMount; pcMount = (CMountSystemData*)m_pcShownSystems->GetNextMount()) {
    SMount* psMount = m_cMounts.AddItem();
    CDxWinBtn* pcBtn = psMount->m_cBtns.AddItem();
    pcBtn->SetMode(BTNMODE_TOGGLE);
    pcBtn->SetTag((DWORD)pcMount);
    AddChild(pcBtn, false);
    pcBtn->AddListener(m_pcMountNotify, NULL);
    pcBtn->SetBlock(&m_cBlock, NULL, &sTexSize);
    rcTex = m_cTexBlocks[BLOCK_MOUNT]->rcArea;
    rcTex.SetHeight(MOUNT_HEIGHT);
    if (m_cMounts.GetCount() == 1) {
      pcBtn->SetState(DXBTN_UP, &SWinColor(255, 255, 255, 255), &rcTex, NULL);
      rcTex.Offset(0, MOUNT_HEIGHT);
      pcBtn->SetState(DXBTN_DOWN, &SWinColor(255, 255, 255, 255), &rcTex, NULL);
    } else {
      rcTex.Offset(0, 2 * MOUNT_HEIGHT);
      pcBtn->SetState(DXBTN_UP, &SWinColor(255, 255, 255, 255), &rcTex, NULL);
      rcTex.Offset(0, MOUNT_HEIGHT);
      pcBtn->SetState(DXBTN_DOWN, &SWinColor(255, 255, 255, 255), &rcTex, NULL);
    }
    psMount->m_iSlots = 0;
    for (CMountSlot* pcSlot = pcMount->FindSlot(OBJCLASS_MISSILE); pcSlot;
         pcSlot = pcMount->GetNextSlot(), psMount->m_iSlots++) {
      pcBtn = psMount->m_cBtns.AddItem();
      pcBtn->SetTag((DWORD)pcSlot);
      pcBtn->SetMode(BTNMODE_TOGGLE);
      AddChild(pcBtn, false);
      pcBtn->AddListener(m_pcSlotNotify, NULL);
      pcBtn->SetBlock(&m_cBlock, NULL, &sTexSize);
      rcTex = m_cTexBlocks[BLOCK_SLOT]->rcArea;
      rcTex.SetHeight(SLOT_HEIGHT);
      pcBtn->SetState(DXBTN_UP, &SWinColor(255, 255, 255, 255), &rcTex, NULL);
      rcTex.Offset(0, SLOT_HEIGHT);
      pcBtn->SetState(DXBTN_DOWN, &SWinColor(255, 255, 255, 255), &rcTex, NULL);
      CDxWinText* pcText = psMount->m_cNames.AddItem();
      AddChild(pcText, false);
      pcText->SetBlock(&m_cBlock, m_pcTexture);
      pcText->SetColor(&m_sNameColor);
      pcText->SetFont(TEXT_FONT);
      pcText->SetText(pcSlot->m_cName.Str());
      pcText = psMount->m_cCounts.AddItem();
      AddChild(pcText, false);
      pcText->SetBlock(&m_cBlock, m_pcTexture);
      pcText->SetColor(&m_sCountColor);
      pcText->SetFont(TEXT_FONT);
      FormatCount(cText, pcSlot->m_iLoaded);
      pcText->SetText(cText);
    }
  }

  unsigned int i;
  if (m_iHookBlocks) {
    for (i = 0; i < m_uMounts; i++) m_cBlock.Remove(m_iHookBlocks + i);
    m_iHookBlocks = 0;
  }
  if (m_iLineBlocks) {
    for (i = 0; i < m_uMounts; i++) m_cBlock.Remove(m_iLineBlocks + i);
    m_iLineBlocks = 0;
    m_uMounts = 0;
  }
  m_uMounts = m_cMounts.GetCount();
  if (!m_uMounts) return;
  m_iLineBlocks = m_cBlock.AddRects(m_uMounts, 0);
  m_iHookBlocks = m_cBlock.AddRects(m_uMounts, 0);
  rcTex = m_cTexBlocks[BLOCK_MOUNT]->rcArea;
  rcTex.top += LINE_TOP;
  rcTex.SetHeight(MOUNT_HEIGHT);
  SRect* psHook = &m_cTexBlocks[BLOCK_HOOK]->rcArea;
  int iTexWidth = m_pcTexture->m_pcSurface->GetSurfWidth();
  int iTexHeight = m_pcTexture->m_pcSurface->GetSurfHeight();
  for (i = 0; i < m_uMounts; i++) {
    if (i == m_uMounts - 1) {
      rcTex.top = m_cTexBlocks[BLOCK_MOUNT]->rcArea.top + LINE_END_TOP;
      rcTex.SetHeight(5);
    }
    m_cBlock.SetTex(m_iLineBlocks + i, &rcTex, iTexWidth, iTexHeight);
    m_cBlock.SetTex(m_iHookBlocks + i, psHook, iTexWidth, iTexHeight);
  }
  Place();
}

// FUNCTION: AOA_2_8_0 0x53A340
// ?Place@CDxMslDisplay@@QAEXXZ
void CDxMslDisplay::Place() {
  if (!m_pcSystems || !m_iLineBlocks) return;
  SRect rcMount;
  rcMount.SetPosSize(0, 1, MOUNT_WIDTH, MOUNT_HEIGHT);
  SRect rcLine;
  rcLine = rcMount;
  rcLine.Offset(m_sScreen.left, m_sScreen.top);
  const SRect& rcHookTex = m_cTexBlocks[BLOCK_HOOK]->rcArea;
  int iHookWidth = rcHookTex.GetWidth();
  int iHookHeight = rcHookTex.GetHeight();
  int iHookY = (MOUNT_WIDTH - iHookHeight) >> 1;
  SRect rcSlot;
  rcSlot.SetPosSize(iHookWidth + 13, 0, SLOT_WIDTH, SLOT_HEIGHT);
  int i = 0;
  for (CMountNode* pcNode = m_cMounts.m_pcFirstNode; pcNode;
       pcNode = pcNode->m_pcNext) {
    CBtnNode* pcBtnNode = pcNode->GetItem()->m_cBtns.m_pcFirstNode;
    CDxWinBtn* pcMountBtn = pcBtnNode->GetItem();
    SRect rcName;
    rcName = rcSlot;
    rcName.left += 6;
    rcName.top += 3;
    SRect rcCount;
    rcCount = rcSlot;
    rcCount.left += 77;
    rcCount.top += 3;
    int iHeight = 0;
    for (pcBtnNode = pcBtnNode->m_pcNext; pcBtnNode;
         pcBtnNode = pcBtnNode->m_pcNext) {
      pcBtnNode->GetItem()->SetRect(&rcSlot);
      rcSlot.Offset(0, LINE_HEIGHT);
      iHeight += LINE_HEIGHT;
    }
    CTextNode* pcTextNode;
    for (pcTextNode = pcNode->GetItem()->m_cNames.m_pcFirstNode; pcTextNode;
         pcTextNode = pcTextNode->m_pcNext) {
      pcTextNode->GetItem()->SetRect(&rcName);
      rcName.Offset(0, LINE_HEIGHT);
    }
    for (pcTextNode = pcNode->GetItem()->m_cCounts.m_pcFirstNode; pcTextNode;
         pcTextNode = pcTextNode->m_pcNext) {
      pcTextNode->GetItem()->SetRect(&rcCount);
      rcCount.Offset(0, LINE_HEIGHT);
    }
    if (iHeight < LINE_HEIGHT) iHeight = LINE_HEIGHT;
    int iMiddle = (iHeight - BOX_SIZE) >> 1;
    if (i > 0) {
      rcLine.bottom += iMiddle;
      m_cBlock.SetRect(m_iLineBlocks + i - 1, &rcLine);
    }
    rcMount.Offset(0, iMiddle);
    pcMountBtn->SetRect(&rcMount);
    rcLine.top = m_sScreen.top + rcMount.bottom + 1;
    SRect rcHook;
    rcHook.SetOrigin(m_sScreen.left + MOUNT_WIDTH,
                     rcMount.top + m_sScreen.top + iHookY);
    rcHook.SetSize(iHookWidth, iHookHeight);
    rcMount.Offset(0, iHeight - iMiddle + 5);
    rcLine.bottom = m_sScreen.top + rcMount.top - 1;
    rcSlot.Offset(0, 5);
    m_cBlock.SetRect(m_iHookBlocks + i, &rcHook);
    i++;
  }
  rcLine.SetHeight(5);
  m_cBlock.SetRect(m_iLineBlocks + i - 1, &rcLine);
}

// FUNCTION: AOA_2_8_0 0x53A640
// ?ToggleMount@CDxMslDisplay@@QAEXI@Z
void CDxMslDisplay::ToggleMount(unsigned int uMount) {
  SMount* psMount = m_cMounts.GetItemAt(uMount);
  if (!psMount) return;
  CBtnNode* pcBtnNode = psMount->m_cBtns.m_pcFirstNode;
#line 427
  AOA_ASSERT(pcBtnNode);
  CDxWinBtn* pcBtn = pcBtnNode->GetItem();
  CMountSystemData* pcMount = (CMountSystemData*)pcBtn->GetTag();
#line 431
  AOA_ASSERT(pcMount);
  bool bOn = !pcMount->m_bArmed;
  pcMount->SetArmed(bOn);
  pcBtn->Press(bOn, true, false);
  for (pcBtnNode = pcBtnNode->m_pcNext; pcBtnNode;
       pcBtnNode = pcBtnNode->m_pcNext) {
    pcBtn = pcBtnNode->GetItem();
    CMountSlot* pcAttachment = (CMountSlot*)pcBtn->GetTag();
#line 444
    AOA_ASSERT(pcAttachment);
    if (pcAttachment->m_iLoaded != 0) {
      if (bOn) {
        SelectSlot(pcAttachment);
        pcBtn->Press(true, true, false);
      } else {
        DeselectSlot(pcAttachment);
        pcBtn->Press(false, true, false);
      }
      break;
    }
  }
}

// FUNCTION: AOA_2_8_0 0x53A7E0
// ?OnWinSized@CDxMslDisplay@@UAEXPAUSWinRef@@PAUSRect@@1@Z
void CDxMslDisplay::OnWinSized(SWinRef* pcRef, SRect* psWindow,
                               SRect* psScreen) {
  if (pcRef->m_iId == m_sRef.m_iId) Place();
}

// FUNCTION: AOA_2_8_0 0x53A800
// ?OnWinScreenMoved@CDxMslDisplay@@UAEXPAUSWinRef@@PAUSRect@@@Z
void CDxMslDisplay::OnWinScreenMoved(SWinRef* pcRef, SRect* psScreen) {
  if (pcRef->m_iId == m_sRef.m_iId) Place();
}

void CDxMslDisplay::WinChangedVisibile(SWinRef* pcRef, bool bOn) {}

// Folded with 0x53B940.
void CDxMslDisplay::OnPress(CWinBtn* pcBtn, bool bDown, bool bInside) {}

// FUNCTION: AOA_2_8_0 0x53A820
// ?Update@CDxMslDisplay@@UAEXXZ
void CDxMslDisplay::Update() {
  CGfxWin::Update();
  CStr cText;
  for (CMountNode* pcNode = m_cMounts.m_pcFirstNode; pcNode;
       pcNode = pcNode->m_pcNext) {
    SMount* psMount = pcNode->GetItem();
    CBtnNode* pcBtnNode = psMount->m_cBtns.m_pcFirstNode;
#line 506
    AOA_ASSERT(pcBtnNode);
    CDxWinBtn* pcBtn = pcBtnNode->GetItem();
    CMountSystemData* pcMount = (CMountSystemData*)pcBtn->GetTag();
#line 510
    AOA_ASSERT(pcMount);
    if (pcMount->IsChanged()) {
      if (pcMount->m_bArmed != pcBtn->m_bPressed) {
        bool bOn = pcMount->m_bArmed;
        pcBtn->Press(bOn, true, false);
      }
      CTextNode* pcTextNode = psMount->m_cCounts.m_pcFirstNode;
      for (pcBtnNode = pcBtnNode->m_pcNext; pcBtnNode;
           pcBtnNode = pcBtnNode->m_pcNext) {
        CDxWinBtn* pcSlotBtn = pcBtnNode->GetItem();
        CMountSlot* pcAttachment = (CMountSlot*)pcSlotBtn->GetTag();
#line 527
        AOA_ASSERT(pcAttachment);
        FormatCount(cText, pcAttachment->m_iLoaded);
        pcTextNode->GetItem()->SetText(cText);
        if (pcAttachment->m_iLoaded == 0)
          pcTextNode->GetItem()->SetColor(&m_sEmptyColor);
        else
          pcTextNode->GetItem()->SetColor(&m_sCountColor);
        if ((unsigned int)pcAttachment->GetCount() > 0)
          pcSlotBtn->Press(true, true, false);
        else
          pcSlotBtn->Press(false, true, false);
        pcTextNode = pcTextNode->m_pcNext;
      }
      pcMount->ClearChanged();
    }
  }
}

// FUNCTION: AOA_2_8_0 0x53AA20
// ?Draw@CDxMslDisplay@@UAEXXZ
void CDxMslDisplay::Draw() {
  IDirect3DDevice7* piDevice = g_pcGfx->m_c3DSurface.m_pDevice;
  CDxStageStates* pcStages = &g_pcGfx->m_c3DSurface.m_cStageStates;
  pcStages->Set(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
  pcStages->Set(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
  CDxRenderStates* pcStates = &g_pcGfx->m_c3DSurface.m_cRenderStates;
  pcStates->Set(D3DRENDERSTATE_ALPHABLENDENABLE, TRUE);
  pcStates->Set(D3DRENDERSTATE_SRCBLEND, D3DBLEND_SRCALPHA);
  pcStates->Set(D3DRENDERSTATE_DESTBLEND, D3DBLEND_INVSRCALPHA);
  m_pcTexture->Select(0);
  m_cBlock.Draw(piDevice);
}

// TEMPLATE: AOA_2_8_0 0x53AAA0
// ?AddNode@?$CLinkIDList@VCDxWinBtn@@I@@QAEPAV?$CLinkIDNode@VCDxWinBtn@@I@@XZ
// SYNTHETIC: AOA_2_8_0 0x53AC00
// ??_G?$CLinkIDNode@VCDxWinBtn@@I@@UAEPAXI@Z
// VTABLE: AOA_2_8_0 0x59F4CC
// class CLinkIDNode<CDxWinBtn, unsigned int>
// TEMPLATE: AOA_2_8_0 0x53AD30
// ?AddNode@?$CLinkIDList@VCDxWinText@@I@@QAEPAV?$CLinkIDNode@VCDxWinText@@I@@XZ
// SYNTHETIC: AOA_2_8_0 0x53AE90
// ??_G?$CLinkIDNode@VCDxWinText@@I@@UAEPAXI@Z
// VTABLE: AOA_2_8_0 0x59F4D4
// class CLinkIDNode<CDxWinText, unsigned int>
// TEMPLATE: AOA_2_8_0 0x53AFC0
// ?AddNode@?$CLinkIDList@USMount@CDxMslDisplay@@I@@QAEPAV?$CLinkIDNode@USMount@CDxMslDisplay@@I@@XZ
// SYNTHETIC: AOA_2_8_0 0x53B130
// ??_G?$CLinkIDNode@USMount@CDxMslDisplay@@I@@UAEPAXI@Z
// VTABLE: AOA_2_8_0 0x59F4DC
// class CLinkIDNode<CDxMslDisplay::SMount, unsigned int>
// FUNCTION: AOA_2_8_0 0x53B260
// ??1SMount@CDxMslDisplay@@QAE@XZ
// TEMPLATE: AOA_2_8_0 0x53B490
// ??0?$CLinkIDNode@VCDxWinText@@I@@QAE@PAV?$CLinkIDList@VCDxWinText@@I@@@Z
