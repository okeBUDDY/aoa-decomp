// The navigation map (2.9.2 only, 0x523DC0-0x52629D; the file's name is a guess
// from the names of the window's pictures).
#include "NavDisplay.hpp"
#include "AoAAssert.hpp"
#include "AoAGame.h"
#include "Dx3DSurface.hpp"
#include "Dx7Api.hpp"
#include "DxSurface.hpp"
#include "Str.hpp"
#include "TerrainNames.hpp"

#define NAVMAP_FOV 0.52359879f  // 30 degrees
#define NAVMAP_CAMERA_DIST 200.0f
#define NAVMAP_NEAREST 10.0f
#define NAVMAP_FARTHEST 1000.0f

#define NAVMAP_FRAME_COLOR 0x0E, 0x12, 0x1B, 0xF0
#define NAVMAP_INSIDE_COLOR 0, 0, 0, 0xDC
#define NAVMAP_DUMMY_COLOR 0xFF, 0, 0, 0x50
#define NAVMAP_GRID_COLOR 0x2D, 0x55, 0x9F, 0x50

#define NAVWIN_MARGIN_X 33  // around the window
#define NAVWIN_MARGIN_Y 25
#define NAVWIN_FRAME_X 10
#define NAVWIN_FRAME_Y 30

#define NAVTEX_SIZE 256
#define NAVTEX_BACK_COLOR 0xFF00FF00
#define NAVTEX_WHITE_SIZE 32

// the lines of the grid
#define GRID_EDGE 50.0f
#define GRID_STEP 5.0f
#define GRID_LINE_WIDTH 0.5f
#define GRID_LINE_LENGTH 100.0f
#define GRID_LINES_ACROSS 20
#define GRID_LINES_ALONG 21
// of the unused list
#define LINE_GRID_STEP 10.0f
#define LINE_GRID_LINES 9u

// CNavItem::m_cQuads
#define NAVQUAD_LINE 0u
#define NAVQUAD_SPOT 1u
#define NAVITEM_SPOT_SIZE 14.0f  // pixels
#define NAVITEM_LINE_WIDTH 3.0f
#define NAVITEM_MAX_HEIGHT (1.0f / 3.0f)  // of the map's half

// GLOBAL: AOA_2_9_2 0x5E7DB0
static CGfxList s_cLineGrid;  // nothing draws it

// GUESS: not in the exe, the linker dropped it. Known from: "VBar",
// "Base" and "NI_Fighter" stand here in .data, in front of LoadImages.
// Made up: the rest.
const char* GetNavImageName(int iImage) {
  if (iImage == 0) return "VBar";
  if (iImage == 1) return "Base";
  return "NI_Fighter";
}

// GUESS: not in the exe, the linker dropped it. Known from: the class's vtable
// (0x59E7B8) stands in front of CNavDisplay's, so the constructor was written
// here. Made up: what it sets.
CNavItem::CNavItem() {
  m_pcShip = NULL;
  m_pcMesh = NULL;
}

// SYNTHETIC: AOA_2_9_2 0x523DF0
// ??_GCNavItem@@UAEPAXI@Z
// FUNCTION: AOA_2_9_2 0x523E10
// ??1CNavItem@@UAE@XZ

static inline CGfxKtx* GetNode(CGfxObj* pcObj) { return &pcObj->m_cNode; }
static inline CFrame* GetFrame(CGfxKtx* pcNode) { return &pcNode->m_cFrame; }

// Puts a ship on the map: a spot on the ground, a line up to its height and its
// model there. Ships outside of the map are hidden.
// FUNCTION: AOA_2_9_2 0x523E90
// ?Update@CNavItem@@QAEXPAUSView@CDx7Api@@PAVCFrame@@@Z
void CNavItem::Update(CDx7Api::SView* psView, CFrame* pcFrame) {
  if (!m_pcShip || !m_cScale.Get()) return;
  bool bShown = m_pcShip->IsEnabled();
  Show(bShown);
  if (!bShown) return;
  const CVector& rvShip = m_pcShip->GetGfxObj()->GetPos();
  CVector vBase = rvShip;
  CVector vPos = rvShip;
  vPos -= (const CVector&)pcFrame->m_vPos;
  ToFrame(pcFrame, &vPos);
  m_cScale->ToMap(vPos);
  float fPixels = psView->m_iCenterX / m_cScale->GetRadius();
  float fSpot = NAVITEM_SPOT_SIZE / fPixels;
  vBase.Set(vPos.x, 0, vPos.z);
  float fHalf = m_cScale->GetRadius() * 0.5f;
  if (vBase.GetLenRoot() > fHalf) {
    Show(false);
    return;
  }
  float fMaxHeight = fHalf * NAVITEM_MAX_HEIGHT;
  if (vPos.y > fMaxHeight) vPos.y = fMaxHeight;
  if (vPos.y < -fMaxHeight) vPos.y = -fMaxHeight;
  m_cQuads[NAVQUAD_SPOT]->m_vPos = vBase;
  m_cQuads[NAVQUAD_SPOT]->SetSize(fSpot, fSpot);
  // the spot points to the middle of the map
  CVector vUp(-vPos.x, 0, -vPos.z);
  if (vUp.NormalizeNonZero() != 0.0f) {
    CVector vRight;
    vRight.Cross(CVector(0, 1.0f, 0), vUp);
    m_cQuads[NAVQUAD_SPOT]->SetAxes(vRight, vUp);
  }
  m_cQuads[NAVQUAD_LINE]->m_vPos = vBase;
  m_cQuads[NAVQUAD_LINE]->SetSize(NAVITEM_LINE_WIDTH / fPixels, vPos.y);
  CMatrix cPlace(true);
  cPlace.SetPos(&vPos);
  m_pcMesh->SetFrame(&cPlace, false);
}

// for m_cEntities
// FUNCTION: AOA_2_9_2 0x5241B0
// ?OnValidateEntity@@YA_NPAVCGameShip@@PAX@Z
bool OnValidateEntity(CGameShip* pcShip, void* pvArg) { return false; }

// FUNCTION: AOA_2_9_2 0x5241C0
// ?OnRemoved@CNavDisplay@@SAXPAVCGameShip@@PAX@Z
void CNavDisplay::OnRemoved(CGameShip* pcShip, void* pvArg) {
  CNavDisplay* pcSelf = (CNavDisplay*)pvArg;
  g_cLog.Printf(
      "Navmap: removing object(%s) flying(%s) Tag(0x%.8x)", pcShip->GetName(),
      pcShip->GetSceneObj()->GetTypeNamePtr()->Str(), pcShip->GetNetId());
  DWORD dwTag = pcShip->m_dwNetId;
  pcSelf->m_cItems.erase(pcSelf->m_cItems.find(dwTag));
}

// FUNCTION: AOA_2_9_2 0x524260
// ??0CNavDisplay@@QAE@XZ
CNavDisplay::CNavDisplay()
    : CGfxWin(NULL),
      m_cBlock(0),
      m_cStates(true),
      m_cEntities(true),
      m_cScale(new CNavScale) {
  m_cVertexLists = CDxFVFGroupMgrPtr(new CDxFVFGroupMgr);
  m_cPosters = std::auto_ptr<CDxPoster>(new CDxPoster(m_cVertexLists));
  m_cMeshes =
      std::auto_ptr<CDxDynamicMeshMgr>(new CDxDynamicMeshMgr(m_cVertexLists));
  SetName("Navmap");
  m_sBlocks.Clear();
  m_pcTex = NULL;
  m_sImages.Clear();
  m_cScale->SetRange(NAVMAP_RANGE, NAVMAP_RADIUS);
  m_cBlock.m_cVertices.Setup(VERTEX_SCREEN_COLOR_PICTURE);
  m_cCamera.Reset();
  m_cCamera.SetTarget(CVector(0, 0, 0));
  m_cCamera.SetDist(NAVMAP_CAMERA_DIST, true);
  m_cCamera.m_sRange.Set(NAVMAP_NEAREST, NAVMAP_FARTHEST);
  m_cCamera.RotateRight(NAVMAP_FOV);
  m_fFov = NAVMAP_FOV;
  s_cLineGrid.SetupLines(false, false);
  s_cLineGrid.AddLineGrid(LINE_GRID_STEP, LINE_GRID_LINES);
  SetDrag(true, true);
  SetCanActivate(true);
  SetCanFocus(true);
  m_cEntities.SetSolids(true);
  m_cEntities.SetTurrets(true);
  m_cEntities.SetShips(true);
}

// FUNCTION: AOA_2_9_2 0x5246E0
// ?SetAxisMode@SView@CDx7Api@@QAEXH@Z
// FUNCTION: AOA_2_9_2 0x5247A0
// ?GetRight@SView@CDx7Api@@QAEABVCVector@@XZ
// FUNCTION: AOA_2_9_2 0x5247B0
// ?GetUp@SView@CDx7Api@@QAEABVCVector@@XZ
// FUNCTION: AOA_2_9_2 0x5247C0
// ?GetDir@SView@CDx7Api@@QAEABVCVector@@XZ
// FUNCTION: AOA_2_9_2 0x5247D0
// ?SetRight@SView@CDx7Api@@QAEXABVCVector@@@Z
// FUNCTION: AOA_2_9_2 0x5247F0
// ?SetUp@SView@CDx7Api@@QAEXABVCVector@@@Z
// FUNCTION: AOA_2_9_2 0x524810
// ?SetDir@SView@CDx7Api@@QAEXABVCVector@@@Z
// SYNTHETIC: AOA_2_9_2 0x524830
// ??_GCNavScale@@UAEPAXI@Z
// SYNTHETIC: AOA_2_9_2 0x524850
// ??_GCNavDisplay@@UAEPAXI@Z
// FUNCTION: AOA_2_9_2 0x524970
// ??1CNavDisplay@@UAE@XZ
CNavDisplay::~CNavDisplay() {}

// FUNCTION: AOA_2_9_2 0x524BF0
// ?OnRestore@CNavDisplay@@UAEXXZ
void CNavDisplay::OnRestore() {
  m_sFrameColor.Set(NAVMAP_FRAME_COLOR);
  m_sInsideColor.Set(NAVMAP_INSIDE_COLOR);
  CreateBlocks();
  LoadImages();
  CreateGrid();
  if (g_pcGfx) {
    CDxRenderStates::MakeList(&m_cStates, true, false, NO_ALPHA_TEST);
    SMeshState sState;
    sState.m_dwType = D3DRENDERSTATE_ZENABLE;
    sState.m_dwValue = FALSE;
    m_cStates.Add(1u, &sState);
  }
}

// Takes the camera of the map to this frame's time and updates all that is on
// it.
// FUNCTION: AOA_2_9_2 0x524C80
// ?Update@CNavDisplay@@UAEXXZ
void CNavDisplay::Update() {
  if (!g_pcGfx) return;
  DWORD dwNow = g_pcGfx->GetView()->m_dwTime;
  m_sView.m_dwTime = dwNow;
  m_cCamera.Update(dwNow);
  int iMiddleY = m_sArea.GetHeight() / 2;
  int iMiddleX = m_sArea.GetWidth() / 2;
  m_sView.m_iCenterX = iMiddleX;
  m_sView.m_iCenterY = iMiddleY;
  CMatrix* pcCamera = &m_cCamera;
  *m_sView.GetMatrix() = *pcCamera;
  CVector vCamera = m_cCamera.GetViewPos();
  m_sView.m_cFrame.SetPos(&vCamera);
  m_sView.m_fMinCos = cosf(m_fFov);
  m_sView.m_dwElapsed = g_pcGfx->GetView()->m_dwElapsed;
  m_sView.m_fViewDist = m_sView.m_iCenterX / tanf(m_fFov * 0.5f);
  m_sView.m_fNearZ = NAVMAP_NEAREST;
  m_sView.m_fFarZ = NAVMAP_FARTHEST;
  m_sView.m_bUnusedA = true;
  m_sView.m_bUnusedB = true;
  m_cPosters->Update(&m_sView, NULL);
  m_cMeshes->Update(&m_sView, NULL);
  for (CNavItemMap::iterator cItem = m_cItems.begin(); cItem != m_cItems.end();
       ++cItem)
    cItem->second.Update(&m_sView,
                         GetFrame(GetNode(g_pcWorld->GetSelf()->GetGfxObj())));
}

// Draws the map into its part of the screen, with a view of its own.
// FUNCTION: AOA_2_9_2 0x524E20
// ?Draw@CNavDisplay@@UAEXXZ
void CNavDisplay::Draw() {
  if (!g_pcGfx) return;
  CDxStageStates* pcStages = &g_pcGfx->m_c3DSurface.m_cStageStates;
  g_pcGfx->m_c3DSurface.m_cRenderStates.SetAll(&m_cStates, true);
  if (m_pcTex) {
    m_pcTex->Select(0u);
    pcStages->SetModulate(0u);
  } else {
    g_pcGfx->GetImageMgr()->UnbindAll();
    pcStages->SetPlain(0u);
  }
  IDirect3DDevice7* piDevice = g_pcGfx->GetDev();
  m_cBlock.Draw(piDevice);
  D3DVIEWPORT7 sOld;
  piDevice->GetViewport(&sOld);
  D3DVIEWPORT7 sViewport = sOld;
  sViewport.dwX = m_sArea.left;
  sViewport.dwY = m_sArea.top;
  sViewport.dwWidth = m_sArea.GetWidth();
  sViewport.dwHeight = m_sArea.GetHeight();
  sViewport.dvMinZ = 0;
  sViewport.dvMaxZ = 1.0f;
  piDevice->SetViewport(&sViewport);
  g_pcGfx->m_c3DSurface.SetSize(sViewport.dwWidth, sViewport.dwHeight, false);
  g_pcGfx->m_c3DSurface.SetFov(m_fFov);
  CMatrix cWorld(true);
  piDevice->SetTransform(D3DTRANSFORMSTATE_WORLD, (D3DMATRIX*)&cWorld);
  D3DMATRIX* psView = m_cCamera.GetView();
  piDevice->SetTransform(D3DTRANSFORMSTATE_VIEW, psView);
  m_cPosters->Draw(piDevice, 0u);
  m_cVertexLists->UpdateAndRender(piDevice);
  piDevice->SetViewport(&sOld);
}

// FUNCTION: AOA_2_9_2 0x525010
// ?CreateBlocks@CNavDisplay@@QAEXXZ
void CNavDisplay::CreateBlocks() {
  if (!g_pcGfx || !g_pcGfx->m_bActive) return;
  int iWidth = g_pcGfx->GetTarget()->GetSurfWidth();
  int iHeight = g_pcGfx->GetTarget()->GetSurfHeight();
  m_sBlocks.m_iFrame = m_cBlock.AddFrame(FRAME_PARTS_SIDES, 0);
  m_sBlocks.m_iInside = m_cBlock.AddRects(1, 0);
  m_cBlock.SetColor(m_sBlocks.m_iFrame, &m_sFrameColor);
  m_cBlock.SetColor(m_sBlocks.m_iInside, &m_sInsideColor);
  SRect sRect;
  sRect.SetPosSize(0, 0, iWidth, iHeight);
  sRect.Inflate(-NAVWIN_MARGIN_X, -NAVWIN_MARGIN_Y);
  SetRect(&sRect);
}

// FUNCTION: AOA_2_9_2 0x5250D0
// ?OnChanged@CNavDisplay@@UAEX_N0@Z
void CNavDisplay::OnChanged(bool bMoved, bool bSized) {
  SWinPoint sFrame(NAVWIN_FRAME_X, NAVWIN_FRAME_Y);
  SRect sRect;
  sRect = m_sInner;
  sRect.Inflate(-NAVWIN_MARGIN_X, -NAVWIN_MARGIN_Y);
  SRect sInside;
  sInside = sRect;
  sInside.Inflate(-sFrame.x, -sFrame.y);
  m_sArea = sInside;
  if (m_sBlocks.m_iFrame)
    m_cBlock.SetFrame(m_sBlocks.m_iFrame, &sRect, &sFrame);
  if (m_sBlocks.m_iInside) m_cBlock.SetRect(m_sBlocks.m_iInside, &sInside);
}

// Puts all pictures of the map into one texture, then fills the map with the
// ships that are there.
// FUNCTION: AOA_2_9_2 0x5251A0
// ?LoadImages@CNavDisplay@@QAEXXZ
void CNavDisplay::LoadImages() {
  if (!g_pcGfx || !g_pcGfx->IsInit()) return;
  m_pcTex = g_pcGfx->GetImageMgr()->AllocTextCompatibleTexture(NAVTEX_SIZE,
                                                               NAVTEX_SIZE);
  CDxSurface* pcSurface = m_pcTex->m_pcSurface;
  pcSurface->Fill(&pcSurface->m_rcArea, NAVTEX_BACK_COLOR);
  m_sImages.m_psWhite = m_pcTex->Alloc(NAVTEX_WHITE_SIZE, NAVTEX_WHITE_SIZE, 0);
  m_pcTex->m_pcSurface->FillRGBA(&m_sImages.m_psWhite->rcArea, COLOR_WHITE);
  m_sImages.m_psLine = m_pcTex->LoadSubImage("NavDisplay1.tga", "VBar");
  m_sImages.m_psBase = m_pcTex->LoadSubImage("navmap_ring.tga", "Base");
  m_sImages.m_psFighter = m_pcTex->LoadSubImage("NI_fighter.tga", "NI_Fighter");
  m_sImages.m_psAsteroid =
      m_pcTex->LoadSubImage("NI_terrain.tga", "NI_Asteroid");
  m_sImages.m_psRailhead =
      m_pcTex->LoadSubImage("NI_railhead.tga", "NI_Railhead");
  if (m_sBlocks.m_iFrame)
    m_cBlock.SetFrameTex(m_sBlocks.m_iFrame, &m_sImages.m_psWhite->rcArea,
                         &m_sImages.m_psWhite->rcArea,
                         &m_sImages.m_psWhite->rcArea,
                         &m_sImages.m_psWhite->rcArea,
                         m_pcTex->GetSurfSize().cx, m_pcTex->GetSurfSize().cy);
  if (m_sBlocks.m_iInside)
    m_cBlock.SetTex(m_sBlocks.m_iInside, &m_sImages.m_psWhite->rcArea,
                    m_pcTex->GetSurfSize().cx, m_pcTex->GetSurfSize().cy);

  CDxStageStates::MakeList((CMeshStates*)&m_cDummy.m_cStageStates[0u], true,
                           true, true, true);
  CMeshStates& rcStates = (CMeshStates&)m_cDummy.m_cStates;
  SetMeshState(rcStates, D3DRENDERSTATE_ALPHABLENDENABLE, TRUE);
  SetMeshState(rcStates, D3DRENDERSTATE_SRCBLEND, D3DBLEND_SRCALPHA);
  SetMeshState(rcStates, D3DRENDERSTATE_DESTBLEND, D3DBLEND_INVSRCCOLOR);
  SetMeshState(rcStates, D3DRENDERSTATE_LIGHTING, FALSE);
  SetMeshState(rcStates, D3DRENDERSTATE_ZENABLE, FALSE);
  SGfxColor sColor;
  sColor.Set(NAVMAP_DUMMY_COLOR);
  m_cDummy.SetColor(sColor);
  SRect sWhite = m_sImages.m_psWhite->rcArea;
  m_cDummy.SetSource(sWhite);
  m_cDummy.SetTurns(true);
  m_cDummy.SetPos(0, 0, 0);
  m_cDummy.SetImage(m_pcTex->m_cName);

  m_cEntities.SetRemovalCallback(OnRemoved, this);
  m_cEntities.SetValidateCallback(OnValidateEntity, this);
  m_cEntities.Fill();
}

// Lays the grid of the map: thin quads along and across.
// FUNCTION: AOA_2_9_2 0x5255F0
// ?CreateGrid@CNavDisplay@@QAEXXZ
void CNavDisplay::CreateGrid() {
  CGfxDummy cDummy;
  CDxStageStates::MakeList((CMeshStates*)&cDummy.m_cStageStates[0u], true, true,
                           true, true);
  CMeshStates& rcStates = (CMeshStates&)cDummy.m_cStates;
  SetMeshState(rcStates, D3DRENDERSTATE_ALPHABLENDENABLE, TRUE);
  SetMeshState(rcStates, D3DRENDERSTATE_SRCBLEND, D3DBLEND_SRCALPHA);
  SetMeshState(rcStates, D3DRENDERSTATE_DESTBLEND, D3DBLEND_INVSRCCOLOR);
  SetMeshState(rcStates, D3DRENDERSTATE_LIGHTING, FALSE);
  SetMeshState(rcStates, D3DRENDERSTATE_ZENABLE, FALSE);
  SGfxColor sColor;
  sColor.Set(NAVMAP_GRID_COLOR);
  cDummy.SetColor(sColor);
  SRect sWhite = m_sImages.m_psWhite->rcArea;
  sWhite.SetPosSize(0, 0, NAVTEX_WHITE_SIZE, NAVTEX_WHITE_SIZE);
  cDummy.SetSource(sWhite);
  cDummy.SetTurns(true);
  cDummy.SetPos(0, 0, 0);
  cDummy.SetImage(CStr("NavDisplay1.tga"));
  float fPos = GRID_EDGE;
  for (int i = 0; i < GRID_LINES_ACROSS; i++) {
    CDxQuad* pcQuad = m_cPosters->AddDummy(&cDummy);
    pcQuad->SetAxes(CVector(0, -1.0f, 0), CVector(0, 0, -1.0f));
    pcQuad->SetPos(fPos, 0, 0);
    pcQuad->SetSize(GRID_LINE_WIDTH, GRID_LINE_LENGTH);
    fPos -= GRID_STEP;
  }
  fPos = GRID_EDGE;
  for (i = 0; i < GRID_LINES_ALONG; i++) {
    CDxQuad* pcQuad = m_cPosters->AddDummy(&cDummy);
    pcQuad->SetAxes(CVector(0, -1.0f, 0), CVector(1.0f, 0, 0));
    pcQuad->SetPos(0, 0, fPos);
    pcQuad->SetSize(GRID_LINE_WIDTH, GRID_LINE_LENGTH);
    fPos -= GRID_STEP;
  }
}

// TEMPLATE: AOA_2_9_2 0x526240
// ??_G?$CRefPtr@VCNavScale@@@@UAEPAXI@Z
// VTABLE: AOA_2_9_2 0x59E7BC
// class CRefPtr<CNavScale>
// TEMPLATE: AOA_2_9_2 0x5261D0
// ??1?$CRefPtr@VCNavScale@@@@UAE@XZ
// TEMPLATE: AOA_2_9_2 0x526200
// ??_G?$CRefPtr@VCDxFVFGroupMgr@@@@UAEPAXI@Z
// VTABLE: AOA_2_9_2 0x59E7E8
// class CRefPtr<CDxFVFGroupMgr>
// TEMPLATE: AOA_2_9_2 0x5261A0
// ??1?$CRefPtr@VCDxFVFGroupMgr@@@@UAE@XZ
// SYNTHETIC: AOA_2_9_2 0x525B50
// ??_GCDxDynamicMeshMgr@@QAEPAXI@Z

// SYNTHETIC: AOA_2_9_2 0x523DC0
// $E

// SYNTHETIC: AOA_2_9_2 0x523DE0
// $E

// FUNCTION: AOA_2_9_2 0x523E70
// ?Release@CRefCounted@@QAEXXZ

// TEMPLATE: AOA_2_9_2 0x524870
// ??1?$map@KVCNavItem@@U?$less@K@std@@V?$allocator@VCNavItem@@@3@@std@@QAE@XZ

// TEMPLATE: AOA_2_9_2 0x525A00
// ??1?$_Tree@KU?$pair@$$CBKVCNavItem@@@std@@U_Kfn@?$map@KVCNavItem@@U?$less@K@std@@V?$allocator@VCNavItem@@@3@@2@U?$less@K@2@V?$allocator@VCNavItem@@@2@@std@@QAE@XZ

// TEMPLATE: AOA_2_9_2 0x525AF0
// ??1?$pair@$$CBKVCNavItem@@@std@@QAE@XZ

// TEMPLATE: AOA_2_9_2 0x525B70
// ??0?$_Tree@KU?$pair@$$CBKVCNavItem@@@std@@U_Kfn@?$map@KVCNavItem@@U?$less@K@std@@V?$allocator@VCNavItem@@@3@@2@U?$less@K@2@V?$allocator@VCNavItem@@@2@@std@@QAE@ABU?$less@K@1@_NABV?$allocator@VCNavItem@@@1@@Z

// TEMPLATE: AOA_2_9_2 0x525BA0
// ?erase@?$_Tree@KU?$pair@$$CBKVCNavItem@@@std@@U_Kfn@?$map@KVCNavItem@@U?$less@K@std@@V?$allocator@VCNavItem@@@3@@2@U?$less@K@2@V?$allocator@VCNavItem@@@2@@std@@QAE?AViterator@12@V312@@Z

// TEMPLATE: AOA_2_9_2 0x526030
// ?_Inc@const_iterator@?$_Tree@KU?$pair@$$CBKVCNavItem@@@std@@U_Kfn@?$map@KVCNavItem@@U?$less@K@std@@V?$allocator@VCNavItem@@@3@@2@U?$less@K@2@V?$allocator@VCNavItem@@@2@@std@@QAEXXZ

// TEMPLATE: AOA_2_9_2 0x526080
// ?_Erase@?$_Tree@KU?$pair@$$CBKVCNavItem@@@std@@U_Kfn@?$map@KVCNavItem@@U?$less@K@std@@V?$allocator@VCNavItem@@@3@@2@U?$less@K@2@V?$allocator@VCNavItem@@@2@@std@@IAEXPAU_Node@12@@Z

// TEMPLATE: AOA_2_9_2 0x5260D0
// ?_Init@?$_Tree@KU?$pair@$$CBKVCNavItem@@@std@@U_Kfn@?$map@KVCNavItem@@U?$less@K@std@@V?$allocator@VCNavItem@@@3@@2@U?$less@K@2@V?$allocator@VCNavItem@@@2@@std@@IAEXXZ

// TEMPLATE: AOA_2_9_2 0x526170
// ?_Lbound@?$_Tree@KU?$pair@$$CBKVCNavItem@@@std@@U_Kfn@?$map@KVCNavItem@@U?$less@K@std@@V?$allocator@VCNavItem@@@3@@2@U?$less@K@2@V?$allocator@VCNavItem@@@2@@std@@IBEPAU_Node@12@ABK@Z

// SYNTHETIC: AOA_2_9_2 0x526280
// ??_G?$pair@$$CBKVCNavItem@@@std@@QAEPAXI@Z
