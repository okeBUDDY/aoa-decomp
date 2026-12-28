// AoAClientCode\OptionsDisplay.cpp: the options window that Esc opens in
// flight, with the pages for the controls and the fighters.
#include "OptionsDisplay.hpp"
#include <math.h>
#include "Dx3DSurface.hpp"
#include "Str.hpp"
#include "WinTypes.hpp"
#pragma hdrstop
#include "AoAAssert.hpp"
#include "AoAScene.h"
#include "Dx7Api.hpp"
#include "DxSurface.hpp"
#include "PlayerLoginInfo.hpp"
#include "ResMgr.hpp"
#include "TerrainNames.hpp"
#include "Timer.hpp"
#line 127 "D:\\dv\\aoa\\src\\AoAClientCode\\OptionsDisplay.cpp"
#if AOA_VERSION >= AOA_2_9_2
#line 127 "C:\\dv\\aoa\\src\\AoAClientCode\\OptionsDisplay.cpp"
#endif

#define MSG_SHOW_TIME 3000  // ms
#define MSG_TEXT_WIDTH 0x80
#define MSG_WIDTH 200
#define MSG_HEIGHT 25
#define MSG_TOP_F 5.0f  // to be scaled by m_fScale
#define MSG_TEXT_COLOR 0x87, 0x99, 0x72, 0xFF
#define INFO_WIDTH 300
#define INFO_HEIGHT 30
#define INFO_BOTTOM_SPACE 100
#define INFO_TEXT_COLOR 0xFF, 0, 0, 0xFF

// the two frames of a message window, one in the other
#define FRAME_VERTICES 8u
#define OPTIONS_FRAME_COLOR 0xFF202020u
#define FRAME_INNER_COLOR 0x94181B26u
#define OPTIONS_FRAME_WIDTH 4.0f
#define FRAME_INNER_WIDTH 3.0f
#define FRAME_INNER_GAP 2  // from the outer one

#define BACK_DEPTH 0.99999f  // behind all else
#define BACK_FAR_W 65535.0f
#define VIEW_START_TIME 100u
#define OPTIONSVIEW_NEAREST 10.0f
#define OPTIONSVIEW_FARTHEST 2000.0f
#define OPTIONSBTN_NUMBER 0xFFu  // of a button's tag
#define BTN_COLOR 0xFF, 0xFF, 0xFF
#define BTN_DOWN_COLOR 0xFF, 0, 0
#define OPTIONS_BTN_HOVER_COLOR 0x32, 0x80, 0xFF
#define BTN_UNUSED_COLOR 0x80, 0x80, 0x80, 0x80

// FUNCTION: AOA_2_8_0 0x477DE0
// ??0COptionsMsgWin@@QAE@XZ
COptionsMsgWin::COptionsMsgWin() : CGfxWin(NULL) {
  m_pcTextMgr = NULL;
  m_dwText = 0u;
  m_iLayer = 0;
  m_cFrame.Setup(VERTEX_SCREEN_COLOR);
  m_cFrame.AddFrame(true);
  m_cFrame.AddFrame(true);
  m_cFrame.SetColor(0, FRAME_VERTICES, OPTIONS_FRAME_COLOR);
  m_cFrame.SetColor(FRAME_VERTICES, FRAME_VERTICES, FRAME_INNER_COLOR);
}

// FUNCTION: AOA_2_8_0 0x477F70
// ?OnWinScreenMoved@COptionsMsgWin@@UAEXPAUSWinRef@@PAUSRect@@@Z
void COptionsMsgWin::OnWinScreenMoved(SWinRef* pcRef, SRect* psScreen) {
  m_cFrame.SetFramePosition(0, psScreen, OPTIONS_FRAME_WIDTH, 0, 1.0f);
  SRect sInner = *psScreen;
  sInner.left += FRAME_INNER_GAP;
  sInner.right -= FRAME_INNER_GAP;
  sInner.top += FRAME_INNER_GAP;
  sInner.bottom -= FRAME_INNER_GAP;
  m_cFrame.SetFramePosition(FRAME_VERTICES, &sInner, FRAME_INNER_WIDTH, 0,
                            1.0f);
}

// FUNCTION: AOA_2_8_0 0x477FE0
// ?OnWinSized@COptionsMsgWin@@UAEXPAUSWinRef@@PAUSRect@@1@Z
void COptionsMsgWin::OnWinSized(SWinRef* pcRef, SRect* psWindow,
                                SRect* psScreen) {
  m_cFrame.SetFramePosition(0, psScreen, OPTIONS_FRAME_WIDTH, 0, 1.0f);
  SRect sInner = *psScreen;
  sInner.left += FRAME_INNER_GAP;
  sInner.right -= FRAME_INNER_GAP;
  sInner.top += FRAME_INNER_GAP;
  sInner.bottom -= FRAME_INNER_GAP;
  m_cFrame.SetFramePosition(FRAME_VERTICES, &sInner, FRAME_INNER_WIDTH, 0,
                            1.0f);
}

// Compiled from the headers in this file.
// SYNTHETIC: AOA_2_8_0 0x477EB0
// ??_GCOptionsMsgWin@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x477ED0
// ??1COptionsMsgWin@@UAE@XZ
// FUNCTION: AOA_2_8_0 0x478050
// ??1COptionsItem@@QAE@XZ
COptionsItem::~COptionsItem() { DeleteWin(); }

void COptionsMsgWin::CreateText(CDxTextMgr* pcTextMgr, int iLayer) {
  m_pcTextMgr = pcTextMgr;
  m_iLayer = iLayer;
  m_dwText = m_pcTextMgr->CreateText("Msg win text", DXFONT_MEDIUM_SANS, false,
                                     MSG_TEXT_WIDTH);
  Attach(this);
}

// FUNCTION: AOA_2_8_0 0x4780D0
// ?CreateWin@COptionsItem@@QAEXHKPAVCOptionsDisplay@@@Z
void COptionsItem::CreateWin(int iKind, DWORD dwTag,
                             COptionsDisplay* pcParent) {
  DeleteWin();
  m_iKind = iKind;
  switch (iKind) {
    case ceKindWindow:
      m_pcWin = new CGfxWin(NULL);
      break;
    case ceKindButton:
      m_pcWin = new CWinBtn(NULL);
      ((CWinBtn*)m_pcWin)->AddListener(pcParent, NULL);
      break;
    default:
      m_pcWin = NULL;
      break;
  }
  if (m_pcWin) {
    m_pcWin->SetTag(dwTag);
    m_dwTag = dwTag;
    pcParent->AddChild(m_pcWin, false);
    m_pcWin->Attach(pcParent);
    m_pcWin->SetCanHover(true);
    m_pcWin->Show(true);
  }
}

// FUNCTION: AOA_2_8_0 0x478240
// ??0COptionsDisplay@@QAE@XZ
COptionsDisplay::COptionsDisplay() : CGfxWin(NULL), m_cTexts(true) {
  SetName("OptionsWin_Root");
  m_dwUnused = 0u;
  m_pc3D = NULL;
  m_dwChanged = 0u;
  m_dwNow = 0u;
  m_iTextLayer = 0;
  m_fScale = 1.0f;
  m_adwUnusedB[0] = 0u;
  SetCanActivate(true);
  m_cBack.Setup(VERTEX_SCREEN_COLOR);
  m_iState = OPTIONS_HIDDEN;
  SetCanHover(false);
  SetDrag(false, false);
  SetSizable(false, false);
  Show(false);
  Attach(this);
  AddChild(&m_cFighterWin, false);
  m_cFighterWin.Show(false);
  AddChild(&m_cCtrlWin, false);
  m_cCtrlWin.Show(false);
}

// FUNCTION: AOA_2_8_0 0x478710
// ?Read@COptionsDisplay@@UAE_NPAVCDataStream@@_N@Z
bool COptionsDisplay::Read(CDataStream* pcStream, bool bSize) {
  CGfxWin::Read(pcStream, false);
  return false;
}

// The keys of the page: Esc and Q close it, C opens the controls, F the
// fighters and G goes back to the page itself.
// FUNCTION: AOA_2_8_0 0x478730
// ?OnKey@COptionsDisplay@@UAE_NPAVCKeyMgr@@@Z
bool COptionsDisplay::OnKey(CKeyMgr* pcKeyMgr) {
  if (!m_bVisible) return false;
  if (CGfxWin::OnKey(pcKeyMgr)) return true;
  bool bUsed = false;
  if (pcKeyMgr->m_bKeyDown) {
    switch (pcKeyMgr->m_byLastChar) {
      case VK_ESCAPE:
        Show(false);
        bUsed = true;
        break;
      case 'C':
      case 'c':
        OpenControls();
        bUsed = true;
        break;
      case 'F':
      case 'f':
        OpenFighters();
        bUsed = true;
        break;
      case 'G':
      case 'g':
        OpenInfo();
        bUsed = true;
        break;
      case 'Q':
      case 'q':
        Show(false);
        break;
    }
  }
  return bUsed;
}

// The rectangle on the screen that an object's box covers.
// FUNCTION: AOA_2_8_0 0x4788C0
// ?Project@COptionsDisplay@@QAEXPBVCGfxBox@@PAUSRect@@@Z
void COptionsDisplay::Project(const CGfxBox* pcBox, SRect* psRect) {
  if (!m_pc3D || !psRect) return;
  CDxSurface* pcTarget = m_pc3D->m_pcTarget;
  double fMiddleX = (float)((int)pcTarget->m_dwSurfWidth >> 1);
  float fDist = fMiddleX / (float)tan(RIGHT_ANGLE_RADIANS / 2);
  CVector vMin = pcBox->m_vMin - m_cView.GetViewPos();
  CVector vMax = pcBox->m_vMax - m_cView.GetViewPos();
  CFighterView* pcView = &m_cView;
  ToFrame(pcView, &vMin);
  ToFrame(pcView, &vMax);
  float fMinScale = fDist / vMin.z;
  vMin.x *= fMinScale;
  vMin.y *= fMinScale;
  float fMaxScale = fDist / vMax.z;
  vMax.x *= fMaxScale;
  vMax.y *= fMaxScale;
  float fMiddleY = (float)((int)pcTarget->m_dwSurfHeight >> 1);
  vMax.x = (float)fMiddleX + vMax.x;
  vMin.x = fMiddleX + vMin.x;
  vMax.y = fMiddleY - vMax.y;
  vMin.y = fMiddleY - vMin.y;
  if (vMax.x < vMin.x) {
    psRect->left = (int)vMax.x;
    psRect->right = (int)vMin.x;
  } else {
    psRect->left = (int)vMin.x;
    psRect->right = (int)vMax.x;
  }
  if (vMax.y < vMin.y) {
    psRect->top = (int)vMax.y;
    psRect->bottom = (int)vMin.y;
  } else {
    psRect->top = (int)vMin.y;
    psRect->bottom = (int)vMax.y;
  }
}

CGfxCam* GetCam(CGfxObj* pcObj, unsigned int uIndex) {
  CLinkIDNode<CGfxCam, unsigned int>* pcNode = pcObj->m_cCams.GetNode(uIndex);
  if (pcNode) return pcNode->GetItem();
  return NULL;
}

// Sets up the two windows, the camera of the 3D object "optionsdisplay", an
// item for each of its meshes (those called B_ are the buttons) and the message
// windows.
// FUNCTION: AOA_2_8_0 0x478AD0
// ?Setup@COptionsDisplay@@QAEXPAVCDx3DSurface@@@Z
void COptionsDisplay::Setup(CDx3DSurface* pc3D) {
  m_pc3D = pc3D;
  m_cFighterWin.Setup(pc3D);
  m_cCtrlWin.Setup(pc3D);
  CGfxObj* pcGfxObj = (CGfxObj*)g_cResMgr.FindGfxObj("optionsdisplay");
#line 369
  AOA_ASSERT(pcGfxObj);
  float fDist = ((int)m_pc3D->m_pcTarget->GetSurfWidth() >> 1) /
                (float)tan(RIGHT_ANGLE_RADIANS / 2);
  SRect sBack;
  sBack.SetPosSize(0, 0, pc3D->m_pcTarget->m_dwSurfWidth,
                   pc3D->m_pcTarget->m_dwSurfHeight);
  m_cBack.AddRect(true);
  m_cBack.SetPosition(0, &sBack, BACK_DEPTH, BACK_FAR_W);
  m_cBack.SetAllColors(SGfxColor(0u, 0u, 0u));
  m_uTextTextureID =
      g_pcGfx->GetImageMgr()->Load("odtextur.tga", false, false, false);
#line 384
  AOA_ASSERT(m_uTextTextureID);
  // the camera that the 3D object was made for
  CGfxCam* pcCamera = GetCam(pcGfxObj, 0u);
  AOA_ASSERT(pcCamera);
  CVector vDir;
  vDir = pcCamera->m_sData.m_vTarget - pcCamera->GetPos();
  vDir.NormalizeLen();
  CVector vRight;
  vRight.Cross(CVector(0, 1.0f, 0), vDir);
  vRight.NormalizeLen();
  CVector vUp;
  vUp.Cross(vDir, vRight);
  vUp.NormalizeLen();
  m_cView.SetView(&vDir, &vUp, &vRight);
  m_cView.SetEye(pcCamera->GetPos().x, pcCamera->GetPos().y,
                 pcCamera->GetPos().z);
  m_cView.SetTarget(pcCamera->m_sData.m_vTarget);
  m_cView.Update(VIEW_START_TIME);
  m_fScale = fDist / pcCamera->GetPos().z;

  int iItem = 0;
  for (CGfxMeshNode* pcNode = pcGfxObj->m_cMeshes.m_pcFirstNode; pcNode;
       pcNode = pcNode->m_pcNext, iItem++) {
    CGfxMesh* pcMesh = pcNode->GetItem();
    COptionsItem* pcItem = AddItem();
    CDxMesh* pcDxMesh = &pcItem->GetMesh();
    pcMesh->m_bVisible = true;
    bool bBtn = pcMesh->m_cName.CompareWild("B_", false);
    if (bBtn) {
      pcMesh = m_cGfxObj.AddMesh(*pcMesh);
      pcMesh->RemoveStageState(0, ALL_STATE_TYPES);
      pcMesh->SetStageState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
      pcMesh->SetStageState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
      pcMesh->SetStageState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
      pcDxMesh->Setup(VERTEX_WORLD_COLOR_PICTURE);
      pcDxMesh->SetName(pcMesh->m_cName);
      pcDxMesh->Build(pcMesh, false);
      CGfxList* pcList = pcDxMesh;
      pcList->SetAllColors(SGfxColor(BTN_COLOR));
      pcItem->m_cFrame = pcMesh->m_cNode.m_cFrame;
      if (pcMesh->m_cName.Compare("B_Quit", false))
        OpenBtn(pcItem, OPTIONSTAG_BUTTON | OPTIONSBTN_QUIT, "OD_Quit", pcMesh);
      else if (pcMesh->m_cName.CompareWild("B_Contr", false))
        OpenBtn(pcItem, OPTIONSTAG_BUTTON | OPTIONSBTN_CONTROLS, "OD_Controls",
                pcMesh);
      else if (pcMesh->m_cName.CompareWild("B_Fighter", false))
        OpenBtn(pcItem, OPTIONSTAG_BUTTON | OPTIONSBTN_FIGHTER, "OD_Controls",
                pcMesh);  // the original names this one so too
      else if (pcMesh->m_cName.CompareWild("B_Info", false))
        OpenBtn(pcItem, OPTIONSTAG_BUTTON | OPTIONSBTN_INFO, "OD_GloveCfg",
                pcMesh);
      else {
        SGfxColor sGrey;
        sGrey.Set(BTN_UNUSED_COLOR);
        pcDxMesh->SetAllColors(sGrey);
      }
    } else if (pcMesh->m_cName.Compare("NavBar", false)) {
      pcItem->m_iKind = COptionsItem::ceKindMesh;
      pcDxMesh->Setup(VERTEX_WORLD_COLOR_PICTURE);
      pcDxMesh->Build(pcMesh, false);
      CGfxList* pcList = pcDxMesh;
      pcList->SetAllColors(SGfxColor(BTN_COLOR));
      pcItem->m_cFrame = pcMesh->m_cNode.m_cFrame;
      pcItem->m_dwTag = OPTIONSTAG_MESH | iItem;
    }
    if (pcDxMesh->GetVertexCount()) pcDxMesh->SetGfxItem(pcMesh);
  }

  CDxTextMgr* pcTextMgr = g_pcGfx->m_pcTextMgr;
  m_iTextLayer = pcTextMgr->AddLayer();
  m_pcMsgWin = new COptionsMsgWin;
  m_pcMsgWin->SetName("MsgBox");
  AddChild(m_pcMsgWin, true);
  m_pcMsgWin->CreateText(pcTextMgr, m_iTextLayer);
  SRect sRect;
  int iTop = (int)(m_fScale * MSG_TOP_F);
  sRect.SetPosSize((m_sWindow.GetWidth() - MSG_WIDTH) >> 1, iTop, MSG_WIDTH,
                   MSG_HEIGHT);
  m_pcMsgWin->SetRect(&sRect);
  m_pcMsgWin->SetAutoHide(true, MSG_SHOW_TIME);
  m_pcMsgWin->SetTextColor(MSG_TEXT_COLOR);

  m_pcInfoWin = new COptionsMsgWin;
  AddChild(m_pcInfoWin, true);
  m_pcInfoWin->CreateText(pcTextMgr, m_iTextLayer);
  sRect.SetPosSize((m_sWindow.GetWidth() - INFO_WIDTH) >> 1,
                   m_sWindow.GetHeight() - INFO_BOTTOM_SPACE, INFO_WIDTH,
                   INFO_HEIGHT);
  m_pcInfoWin->SetRect(&sRect);
  m_pcInfoWin->SetTextColor(INFO_TEXT_COLOR);
  m_pcInfoWin->SetAutoHide(true, MSG_SHOW_TIME);
  m_pcInfoWin->Show(false);
  m_cFighterWin.Show(true);
  m_cCtrlWin.Show(false);
}

// FUNCTION: AOA_2_8_0 0x479530
// ?SelectFighter@COptionsDisplay@@QAEXPBDH@Z
void COptionsDisplay::SelectFighter(const char* pcName, int iUnused) {
  m_cFighterWin.SelectFighter(pcName, iUnused);
}

// FUNCTION: AOA_2_8_0 0x479550
// ?ShowMessage@COptionsDisplay@@QAEXPBD@Z
void COptionsDisplay::ShowMessage(const char* pcText) { SetMessage(pcText); }

// FUNCTION: AOA_2_8_0 0x4795A0
// ?ShowControls@COptionsDisplay@@QAEXXZ
void COptionsDisplay::ShowControls() { OpenControls(); }

// FUNCTION: AOA_2_8_0 0x4795D0
// ?Update@COptionsDisplay@@QAEXPAUSView@CDx7Api@@@Z
void COptionsDisplay::Update(CDx7Api::SView* pView) {
  if (!m_bVisible) return;
  if (m_cFighterWin.m_bVisible)
    m_cFighterWin.Update(pView);
  else if (m_cCtrlWin.m_bVisible)
    m_cCtrlWin.UpdateTables(pView);
  g_pcGfx->m_pcTextMgr->SetLayer(m_iTextLayer);
  m_dwNow = pView->m_dwTime;
}

// FUNCTION: AOA_2_8_0 0x479630
// ?WinChangedVisibile@COptionsDisplay@@UAEXPAUSWinRef@@_N@Z
void COptionsDisplay::WinChangedVisibile(SWinRef* pcRef, bool bOn) {
  if (pcRef->m_iId == GetId()) {
    g_cLog.Printf("Debug (COptionsDisplay::WinChangedVisibile) IsVisible(%d)",
                  bOn);
    if (bOn) {
      if (g_pcTime) {
        SetState(OPTIONS_SHOWN, g_pcTime->m_dwNow);
        g_pcScene->SetCursorMode(true);
      }
    } else if (g_pcTime) {
      SetState(OPTIONS_HIDDEN, g_pcTime->m_dwNow);
      g_pcScene->SetCursorMode(!g_cLoginInfo.m_sFlags.m_bMouseFlight);
    }
  } else {
    COptionsItem* pcItem = FindItem(pcRef->m_dwTag);
    if (pcItem) pcItem->m_bShown = bOn;
  }
}

// A button is held or let go: colors its mesh, and when let go opens its page.
// FUNCTION: AOA_2_8_0 0x479720
// ?OnPress@COptionsDisplay@@UAEXPAVCWinBtn@@_N1@Z
void COptionsDisplay::OnPress(CWinBtn* pcBtn, bool bDown, bool bInside) {
  DWORD dwTag = pcBtn->GetTag();
  int iBtn = dwTag & OPTIONSBTN_NUMBER;
  if ((dwTag & OPTIONSTAG_KIND) != OPTIONSTAG_BUTTON) return;
  COptionsItem* pcItem = FindItem(dwTag);
  if (pcItem) {
    if (bDown) {
      CGfxMesh* pcMesh = (CGfxMesh*)pcItem->m_cMesh.GetLinkByData(
          CGfxItemBase::ceLinkGfxItemBase);
#line 716
      AOA_ASSERT(pcMesh);
      pcMesh->SetStageState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
      pcItem->m_cMesh.SetAllColors(SGfxColor(BTN_DOWN_COLOR));
    } else {
      CGfxMesh* pcMesh = (CGfxMesh*)pcItem->m_cMesh.GetLinkByData(
          CGfxItemBase::ceLinkGfxItemBase);
#line 726
      AOA_ASSERT(pcMesh);
      pcMesh->SetStageState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
      pcItem->m_cMesh.SetAllColors(SGfxColor(BTN_COLOR));
    }
  }
  if (bDown) return;
  switch (iBtn) {
    case OPTIONSBTN_QUIT:
      if (bInside) {
        SetMessage("'Esc' for cockpit.");
        SetInfo("Alt-Q to quit game.");
      }
      break;
    case OPTIONSBTN_CONTROLS:
      OpenControls();
      break;
    case OPTIONSBTN_FIGHTER:
      OpenFighters();
      break;
    case OPTIONSBTN_INFO:
      OpenInfo();
      break;
  }
}

// FUNCTION: AOA_2_8_0 0x4799E0
// ?OnWinHover@COptionsDisplay@@UAEXPAUSWinRef@@_N@Z
void COptionsDisplay::OnWinHover(SWinRef* pcRef, bool bOn) {
  if ((pcRef->m_dwTag & OPTIONSTAG_KIND) != OPTIONSTAG_BUTTON) return;
  COptionsItem* pcItem = FindItem(pcRef->m_dwTag);
  if (pcItem) {
    CGfxMesh* pcMesh = (CGfxMesh*)pcItem->m_cMesh.GetLinkByData(
        CGfxItemBase::ceLinkGfxItemBase);
#line 789
    AOA_ASSERT(pcMesh);
    if (bOn) {
      pcMesh->SetStageState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
      pcItem->m_cMesh.SetAllColors(SGfxColor(OPTIONS_BTN_HOVER_COLOR));
      pcItem->m_bHover = true;
    } else {
      pcMesh->SetStageState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
      pcItem->m_cMesh.SetAllColors(SGfxColor(BTN_COLOR));
      pcItem->m_bHover = false;
    }
  }
}

// FUNCTION: AOA_2_8_0 0x479B10
// ?OnWinScreenMoved@COptionsDisplay@@UAEXPAUSWinRef@@PAUSRect@@@Z
void COptionsDisplay::OnWinScreenMoved(SWinRef* pcRef, SRect* psScreen) {
  g_cLog.Printf("OD sp 1 ");
  DWORD dwTag = pcRef->m_dwTag;
  DWORD dwKind = pcRef->m_dwTag;
  dwKind &= OPTIONSTAG_KIND;
  int iId = pcRef->m_iId;
  if (iId == GetId())
    m_cFighterWin.MoveTo(m_sInner.left, m_sInner.top);
  else if (dwKind == OPTIONSTAG_BUTTON)
    FindItem(dwTag);
}

// FUNCTION: AOA_2_8_0 0x479B90
// ?OnWinSized@COptionsDisplay@@UAEXPAUSWinRef@@PAUSRect@@1@Z
void COptionsDisplay::OnWinSized(SWinRef* pcRef, SRect* psWindow,
                                 SRect* psScreen) {
  DWORD dwTag = pcRef->m_dwTag;
  DWORD dwKind = pcRef->m_dwTag;
  dwKind &= OPTIONSTAG_KIND;
  int iId = pcRef->m_iId;
  if (iId == GetId())
    m_cFighterWin.SetSize(m_sInner.GetWidth(), m_sInner.GetHeight());
  else if (dwKind == OPTIONSTAG_BUTTON)
    FindItem(dwTag);
}

// Draws the ground, the window on show, the meshes of the bar with its buttons
// and the message windows on top.
// FUNCTION: AOA_2_8_0 0x479C10
// ?Render@COptionsDisplay@@QAEXPAUIDirect3DDevice7@@_N@Z
void COptionsDisplay::Render(IDirect3DDevice7* piDevice, bool bScene) {
  if (!m_bVisible || m_iState == OPTIONS_HIDDEN) return;
  CDxStageStates* pcStages = &m_pc3D->m_cStageStates;
  CDxRenderStates* pcStates = &g_pcGfx->m_c3DSurface.m_cRenderStates;
  g_pcGfx->GetImageMgr()->UnbindAll();
  pcStates->Set(D3DRENDERSTATE_LIGHTING, FALSE);
  pcStages->Set(0u, D3DTSS_COLOROP, D3DTOP_SELECTARG2);
  pcStages->Set(0u, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
  pcStages->Set(0u, D3DTSS_ALPHAOP, D3DTOP_SELECTARG2);
  pcStages->Set(0u, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
  pcStates->Set(D3DRENDERSTATE_ALPHABLENDENABLE, TRUE);
  pcStates->Set(D3DRENDERSTATE_SRCBLEND, D3DBLEND_SRCALPHA);
  pcStates->Set(D3DRENDERSTATE_DESTBLEND, D3DBLEND_INVSRCALPHA);
  pcStates->Set(D3DRENDERSTATE_ZENABLE, TRUE);
  pcStates->Set(D3DRENDERSTATE_ZWRITEENABLE, TRUE);
  pcStates->Set(D3DRENDERSTATE_CLIPPING, FALSE);
  g_pcGfx->m_c3DSurface.SetProjection(RIGHT_ANGLE_RADIANS, OPTIONSVIEW_NEAREST,
                                      OPTIONSVIEW_FARTHEST, false);
  if (bScene) piDevice->BeginScene();
  pcStates->Set(D3DRENDERSTATE_ZFUNC, D3DCMP_ALWAYS);
  m_cBack.Draw(piDevice, 0u);
  pcStates->Set(D3DRENDERSTATE_ZFUNC, D3DCMP_LESSEQUAL);
  pcStates->Set(D3DRENDERSTATE_ALPHABLENDENABLE, FALSE);
  pcStages->Set(0u, D3DTSS_COLOROP, D3DTOP_MODULATE);
  pcStages->Set(0u, D3DTSS_COLORARG1, D3DTA_TEXTURE);
  if (m_cFighterWin.m_bVisible)
    m_cFighterWin.Draw(piDevice, false);
  else if (m_cCtrlWin.m_bVisible)
    m_cCtrlWin.Draw(piDevice, false);
  D3DMATRIX* psView = m_cView.GetView();
  piDevice->SetTransform(D3DTRANSFORMSTATE_VIEW, psView);
  piDevice->SetTransform(D3DTRANSFORMSTATE_WORLD, &IdentityMatrix());
  g_pcGfx->GetImageMgr()->SetCurrentTexture(m_uTextTextureID, 0, 0);
  for (COptionsItemNode* pcNode = m_cItems.m_pcFirstNode; pcNode;
       pcNode = pcNode->m_pcNext) {
    COptionsItem* pcItem = pcNode->GetItem();
    if (pcItem->IsShown()) {
      if (pcItem->GetTextureID()) {
        pcStages->Set(0u, D3DTSS_COLOROP, D3DTOP_MODULATE);
        pcStages->Set(0u, D3DTSS_COLORARG1, D3DTA_TEXTURE);
      } else
        pcStages->Set(0u, D3DTSS_COLOROP, D3DTOP_SELECTARG2);
      pcItem->GetMesh().DrawPrimitive(NULL, piDevice, 0u);
    }
  }
  m_pcInfoWin->Draw(pcStages, piDevice);
  m_pcMsgWin->Draw(pcStages, piDevice);
  if (bScene) piDevice->EndScene();
  pcStates->Set(D3DRENDERSTATE_ALPHABLENDENABLE, FALSE);
  pcStates->Set(D3DRENDERSTATE_LIGHTING, TRUE);
  pcStates->Set(D3DRENDERSTATE_CLIPPING, TRUE);
}

// FUNCTION: AOA_2_8_0 0x4784D0
// ??1COptionsDisplay@@UAE@XZ
// SYNTHETIC: AOA_2_8_0 0x4784B0
// ??_GCOptionsDisplay@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x466600
// ??1CFighterView@@QAE@XZ
// TEMPLATE: AOA_2_8_0 0x469AB0
// ??1?$CVarArray@VCDxMesh@@@@QAE@XZ
// TEMPLATE: AOA_2_8_0 0x47A040
// ?GetNode@?$CLinkIDList@VCGfxCam@@I@@QAEPAV?$CLinkIDNode@VCGfxCam@@I@@I@Z
// TEMPLATE: AOA_2_8_0 0x47A0A0
// ?AddNode@?$CLinkIDList@VCOptionsItem@@I@@QAEPAV?$CLinkIDNode@VCOptionsItem@@I@@XZ
// SYNTHETIC: AOA_2_8_0 0x47A240
// ??_G?$CLinkIDNode@VCOptionsItem@@I@@UAEPAXI@Z
// VTABLE: AOA_2_8_0 0x595C48
// class CLinkIDNode<COptionsItem, unsigned int>
// FUNCTION: AOA_2_8_0 0x47A370
// ?FindNode@COptionsDisplay@@QAEPAV?$CLinkIDNode@VCOptionsItem@@I@@KPBD@Z
// TEMPLATE: AOA_2_8_0 0x456650
// ?Remove@?$CVarArray@USChaseMove@@@@QAEXJJ@Z

#if AOA_VERSION >= AOA_2_9_2
typedef char CheckOptionsDisplay[sizeof(COptionsDisplay) == 0x3F64u ? 1 : -1];
typedef char CheckOptionsMsgWin[sizeof(COptionsMsgWin) == 0x19Cu ? 1 : -1];
#else
typedef char CheckOptionsDisplay[sizeof(COptionsDisplay) == 0x3F00u ? 1 : -1];
typedef char CheckOptionsMsgWin[sizeof(COptionsMsgWin) == 0x188u ? 1 : -1];
#endif
