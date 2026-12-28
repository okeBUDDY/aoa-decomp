#line 2 "D:\\dv\\aoa\\src\\DirectXCode\\DxTgtShipWin.cpp"
#if AOA_VERSION >= AOA_2_9_2
#line 2 "C:\\dv\\aoa\\src\\DirectXCode\\DxTgtShipWin.cpp"
#endif
// See DxTgtShipWin.hpp.
#define VARARRAY_DEFINE_COPY_AS
// the headers below need these first
#include "LogFile.hpp"
#include "Str.hpp"
#include "WinTypes.hpp"

#include "AoAAssert.hpp"
#include "AoAGame.h"
#include "AoA_ShipSystem.hpp"
#include "Dx3DSurface.hpp"
#include "DxTgtShipWin.hpp"
#include "GfxDummy.hpp"
#include "GfxObj.hpp"
#include "ResMgr.hpp"
#include "TargetBase.hpp"
#include "TerrainNames.hpp"

#define SHOWN_SIZE 10000.0f  // the diameter that near ships are shown at
#define FAR_VIEW_PART 0.65f  // of the screen's height
#define NEAR_VIEW_PART 0.5f
#define VIEW_DIST_PART 0.75f
#define SHIP_COLOR 0u, 50u, 255u, 128u
#define SYSTEM_BOX_COLOR 255u, 50u, 180u, 50u
#define TURRET_PICTURE_1 SFVFUV(0.0f, 0.0f), SFVFUV(0.25f, 0.25f)
#define TURRET_PICTURE_2 SFVFUV(0.5f, 0.0f), SFVFUV(0.75f, 0.25f)

// the window's own meshes and marks
#if AOA_VERSION >= AOA_2_9_2
#define SHIP_MESHES m_pcMeshes
#define SHIP_MARKS m_pcMarks
#else
#define SHIP_MESHES (&m_cMeshes)
#define SHIP_MARKS (&m_cMarks)
#endif

#define SHIP_ICON_TEXTURE "shiptgticons.tga"
#define SUBTARGET_MARK_SIZE 32.0f  // of a system's mark
#define MARK_SHOWN 16.0f           // the same on the screen, near and far
#define SUBTARGET_MARK_COLOR 255, 0, 0
#define TGTSHIP_PICKED_COLOR 255, 255, 255
#define FAR_RADIUS 800.0f  // ships that big are not shown as a model
#define PICK_DIST 400.0f   // squared, in pixels

// FUNCTION: AOA_2_8_0 0x557DB0
// ??0CDxTgtShipWin@@QAE@XZ
// SYNTHETIC: AOA_2_8_0 0x557F10
// ??_GCDxTgtShipWin@@UAEPAXI@Z
CDxTgtShipWin::CDxTgtShipWin() : CGfxWin(NULL) {
#if AOA_VERSION >= AOA_2_9_2
#line 14
  AOA_ASSERT(g_pcGfx);
  m_pcMarks = new CDxPoster(g_pcGfx->GetVertexLists());
  m_pcMeshes = new CDxDynamicMeshMgr(g_pcGfx->GetVertexLists());
#endif
  SetName("DxTgtShipWin");
  m_pcSystems = NULL;
  m_pcLabel = NULL;
  m_fDist = 0.0f;
  m_cPlace.SetIdentity();
  m_fScale = 1.0f;
  m_iPick = -1;
  m_bInPlace = false;
  Show(false);
  Attach(this);
}

// FUNCTION: AOA_2_8_0 0x557F30
// ??1CDxTgtShipWin@@UAE@XZ
CDxTgtShipWin::~CDxTgtShipWin() {
#if AOA_VERSION >= AOA_2_9_2
  delete m_pcMarks;
  delete m_pcMeshes;
#endif
}

// FUNCTION: AOA_2_8_0 0x558030
// ?OnRestore@CDxTgtShipWin@@UAEXXZ
void CDxTgtShipWin::OnRestore() {
  if (m_pcSystems) SetShip(m_pcSystems, m_pcLabel, true);
}

// Turns vectors into the axes of the frame, and adds its position if wanted.
// CFrame has the same with other orders of the sums.
static inline void TurnBackAll(CFrame* pcFrame, CVector* pvVecs,
                               unsigned int uNum, bool bMove) {
  for (unsigned int i = 0u; i < uNum; i++) {
    float fZ = ((pcFrame->m_vDir.z * pvVecs[i].z) +
                (pcFrame->m_vDir.y * pvVecs[i].y)) +
               (pcFrame->m_vDir.x * pvVecs[i].x);
    float fY = pcFrame->m_vUp.x * pvVecs[i].x;
    fY += pcFrame->m_vUp.y * pvVecs[i].y;
    fY += pcFrame->m_vUp.z * pvVecs[i].z;
    pvVecs[i].x = (pcFrame->m_vRight.z * pvVecs[i].z +
                   (pcFrame->m_vRight.y * pvVecs[i].y)) +
                  (pcFrame->m_vRight.x * pvVecs[i].x);
    pvVecs[i].y = fY;
    pvVecs[i].z = fZ;
    if (bMove) pvVecs[i] += pcFrame->m_vPos;
  }
}

// Moves the model along, and picks the system whose mark is nearest to the
// middle of the screen.
// FUNCTION: AOA_2_8_0 0x558050
// ?Update@CDxTgtShipWin@@UAEXXZ
void CDxTgtShipWin::Update() {
  if (!m_bVisible) return;
  CDx7Api::SView* psView = &g_pcGfx->m_cView;
  // at the place of the ship itself, or in front of the camera
  CMatrix* pcPlace;
  CVector vPos;
  if (m_bInPlace) {
    pcPlace = &m_cPlace;
    *pcPlace = *m_pcLabel->GetWorldMatrix();
    vPos = (CVector&)m_cPlace.m_vPos - psView->GetPos();
  } else {
    vPos = m_fDist * m_vDir;
    m_cPlace.PutPos(vPos + psView->GetPos());
    pcPlace = &m_cPlace;
  }
  SHIP_MESHES->Update(psView, pcPlace);
  SHIP_MARKS->Update(psView, pcPlace);
  CAOATarget* pcTargets = g_pcWorld->m_pcTargets;
  BYTE ucWindow = pcTargets->m_cWindow;
  CTargetWindow* pcWindow = pcTargets->GetWindow(ucWindow);
  if (!m_cPoints.GetCount()) return;

  float fViewDist = g_pcGfx->GetViewDist();
  // the marks as the camera sees them
  CVarArray<CVector> cPoints(m_cPoints, true);
  pcPlace->TransformAll(cPoints.GetList(), cPoints.GetCount());
  CFrame* pcView = (CFrame*)&psView->m_cFrame.m_vRight;
  TurnBackAll(pcView, cPoints.GetList(), cPoints.GetCount(), false);
  pcView->TransformBack(&vPos, false);
  // the mark nearest to the middle of the screen
  int iBest = -1;
  float fBest = fViewDist * fViewDist;
  unsigned int i = 0u;
  while (i < cPoints.GetCount()) {
    float fZoom = fViewDist / (vPos.z + cPoints[i].z);
    float fX = (vPos.x + cPoints[i].x) * fZoom;
    float fY = (vPos.y + cPoints[i].y) * fZoom;
    float fDist = (fX * fX) + (fY * fY);
    if (fDist < fBest && fDist < PICK_DIST) {
      iBest = i;
      fBest = fDist;
    }
    i++;
  }
  // aim at its system and color it
  if (iBest >= 0) {
    pcWindow->Select(m_cPicks[iBest].m_pcSystem);
    if (m_iPick >= 0 && m_cPicks[m_iPick].m_pcQuad)
      m_cPicks[m_iPick].m_pcQuad->SetColor(SGfxColor(SUBTARGET_MARK_COLOR));
    if (m_cPicks[iBest].m_pcQuad)
      m_cPicks[iBest].m_pcQuad->SetColor(SGfxColor(TGTSHIP_PICKED_COLOR));
    m_iPick = iBest;
  }
}

#if AOA_VERSION >= AOA_2_9_2
// Folded with ~CTgaInfo (0x448020 in 2.8.0), so it was written here and not in
// the class: the linker joined only functions of the same kind.
void CDxTgtShipWin::Draw() {}
#endif

// (the calls that the exe keeps show that small functions
// like these stood here)
static inline unsigned int GetMeshId(CDxDynamicMesh* pcMesh) {
  return pcMesh->m_uId;
}

// sets the three parts of a vector
static inline void SetVector(CVector* pvVec, float fX, float fY, float fZ) {
  pvVec->Set(fX, fY, fZ);
}

// a vector times a number
static inline void SetScaled(CVector* pvVec, const CVector& rvFrom,
                             float fScale) {
  SetVector(pvVec, rvFrom.x * fScale, rvFrom.y * fScale, rvFrom.z * fScale);
}

// where an item is in the window's small picture of the ship
static inline CVector GetScaledPos(CDxTgtShipWin* pcWin, CGfxItemBase* pcItem) {
  CVector vPos;
  SetScaled(&vPos, pcItem->m_cNode.GetPos(), pcWin->m_fScale);
  return vPos;
}

// the length of a vector
static inline float GetVectorLen(const CVector& rvVec) {
  return (float)sqrt(rvVec.x * rvVec.x +
                     (rvVec.y * rvVec.y + (rvVec.z * rvVec.z)));
}

// which system a click on an item chooses
static inline void SetPick(CDxTgtShipWin::SPick* psPick, CShipSystem* pcSystem,
                           CGfxItemBase* pcItem) {
  psPick->m_pcSystem = pcSystem;
  psPick->m_pcItem = pcItem;
}

// the picture that marks it
static inline void SetPickQuad(CDxTgtShipWin::SPick* psPick, CDxQuad* pcQuad) {
  psPick->m_pcQuad = pcQuad;
}

// the color of a dummy
static inline void SetDummyColor(CGfxDummy* pcDummy, const SGfxColor& rsColor) {
  pcDummy->m_sColor = rsColor;
}

// Shows another ship, with marks for the systems that can be aimed at.
// FUNCTION: AOA_2_8_0 0x558480
// ?SetShip@CDxTgtShipWin@@QAEXPAVCShipSystemManager@@PAVCGfxObj@@_N@Z
void CDxTgtShipWin::SetShip(CShipSystemManager* pcSystems, CGfxObj* pcGfxObj,
                            bool bAgain) {
  if (m_pcSystems && !m_bVisible) return;
  if (!pcGfxObj) return;
  g_cResMgr.FindGfxObj(pcGfxObj->m_cName);
  if (m_pcLabel == pcGfxObj && !bAgain) return;
  if (!pcSystems) return;
  // drop what it showed before
  m_iPick = -1;
  for (unsigned int i = 0u; i < m_cModels.GetCount(); i++)
    SHIP_MESHES->Remove(GetMeshId(m_cModels[i]));
  m_cModels.Empty();
  m_pcSystems = pcSystems;
  m_pcLabel = pcGfxObj;
  m_bInPlace = false;
  m_cPlace.SetIdentity();
  // a large ship that is near is shown where it is, any other at one size in
  // the middle
  CDx7Api::SView* psView = &g_pcGfx->m_cView;
  CMatrix* pcWorld = pcGfxObj->GetWorldMatrix();
  CVector vPos;
  vPos.SetDiff(((CVector&)pcWorld->m_vPos), psView->GetPos());
  float fRadius = m_pcLabel->m_fRadius;
  float fViewDist = g_pcGfx->m_c3DSurface.m_fViewDist;
  int iHeight = g_pcGfx->m_uHeight;
  float fSize = fViewDist * fRadius / GetVectorLen(vPos);
  if (fRadius > FAR_RADIUS && fSize >= iHeight * 0.5f) {
    m_fScale = 1.0f;
    m_bInPlace = true;
    m_cPlace = *pcWorld;
  } else
    m_fScale = SHOWN_SIZE / (fRadius + fRadius);
  // 2.9.2 asks the view for its axes, since it knows which one is up
#if AOA_VERSION >= AOA_2_9_2
  const CVector& rvDir = psView->GetDirAxis();
  m_vDir = rvDir;
#else
  m_vDir = (CVector&)psView->m_cFrame.m_vDir;
#endif
  float fPart = fRadius > FAR_RADIUS ? FAR_VIEW_PART : NEAR_VIEW_PART;
  int iNewHeight = g_pcGfx->m_uHeight;
  float fHeight = fPart * iNewHeight;
  float fScaled = fRadius * m_fScale;
  m_fDist = fScaled * fViewDist / (fHeight * VIEW_DIST_PART);

  // the ship, so that one can see through it
  CGfxDummy cDummy;
  CDxStageStates::MakePlainList(
      (CVarArray<SMeshState>*)&cDummy.m_cStageStates[0u], true);
  cDummy.SetState(D3DRENDERSTATE_ALPHABLENDENABLE, TRUE);
  cDummy.SetState(D3DRENDERSTATE_SRCBLEND, D3DBLEND_SRCALPHA);
  cDummy.SetState(D3DRENDERSTATE_DESTBLEND, D3DBLEND_ONE);
  cDummy.SetState(D3DRENDERSTATE_LIGHTING, TRUE);
  SGfxColor sColor;
  sColor.Set(SHIP_COLOR);
  cDummy.m_sColor = sColor;
  cDummy.SetState(D3DRENDERSTATE_ZENABLE, TRUE);
  CGfxMeshNode* pcNode = pcGfxObj->m_cMeshes.m_pcFirstNode;
  CDxDynamicMesh* pcMesh = NULL;
  if (pcNode && !m_bInPlace) {
    pcMesh = SHIP_MESHES->Add(pcGfxObj, &cDummy);
    m_cModels.Add(pcMesh);
    pcMesh->m_bNearFirst = true;
    pcMesh->SetScaling(CDxDynamicMesh::ceScaleFull);
    pcMesh->SetScale(m_fScale, m_fScale, m_fScale);
  }
  m_cPicks.Empty();
  m_cPoints.Empty();
  m_cQuads.Empty();
  SHIP_MARKS->Clear();
  // a mark that can be picked at each gun
  for (CShipSystem* pcSystem = pcSystems->Get(ceSystemGun); pcSystem;
       pcSystem = pcSystems->GetNext()) {
    CGfxItemBase* pcItem = (CGfxItemBase*)GetGfxLink(pcSystem);
    if (pcItem && pcItem->m_eType == CGfxItemBase::ceTypeDummy) {
      CDxQuad* pcQuad = SHIP_MARKS->Add("turret", SHIP_ICON_TEXTURE, 0u);
      pcQuad->m_bTurns = true;
      pcQuad->m_bUpright = true;
      pcQuad->SetSize(SUBTARGET_MARK_SIZE, SUBTARGET_MARK_SIZE);
      pcQuad->SetUV(TURRET_PICTURE_1);
      pcQuad->SetColor(SGfxColor(SUBTARGET_MARK_COLOR));
      pcQuad->m_vPos = GetScaledPos(this, pcItem);
      pcQuad->SetSizeRange(MARK_SHOWN, MARK_SHOWN);
      m_cQuads.Add(pcQuad);
      SPick sPick;
      SetPick(&sPick, pcSystem, pcItem);
      SetPickQuad(&sPick, pcQuad);
      m_cPicks.Add(sPick);
      m_cPoints.Add(pcQuad->m_vPos);
    }
  }
  // the same for each GravDrive, with the corners of a box around it
  pcGfxObj = (CGfxObj*)g_cResMgr.FindGfxObj("BoxCorners");
#line LINE_IN(350, 350, 361)
  AOA_ASSERT(pcGfxObj);
  for (pcSystem = pcSystems->Get(ceSystemGravDrive); pcSystem;
       pcSystem = pcSystems->GetNext()) {
    CGfxItemBase* pcItem = (CGfxItemBase*)GetGfxLink(pcSystem);
    if (pcItem && pcItem->m_eType == CGfxItemBase::ceTypeDummy) {
      CDxQuad* pcQuad = SHIP_MARKS->Add("turret", SHIP_ICON_TEXTURE, 0u);
      pcQuad->m_bTurns = true;
      pcQuad->m_bUpright = true;
      pcQuad->SetSize(SUBTARGET_MARK_SIZE, SUBTARGET_MARK_SIZE);
      pcQuad->SetUV(TURRET_PICTURE_2);
      pcQuad->SetColor(SGfxColor(SUBTARGET_MARK_COLOR));
      pcQuad->m_vPos = GetScaledPos(this, pcItem);
      pcQuad->SetSizeRange(MARK_SHOWN, MARK_SHOWN);
      m_cQuads.Add(pcQuad);
      SPick sPick;
      SetPick(&sPick, pcSystem, pcItem);
      SetPickQuad(&sPick, pcQuad);
      m_cPicks.Add(sPick);
      m_cPoints.Add(pcQuad->m_vPos);
      SGfxColor sBoxColor;
      sBoxColor.Set(SYSTEM_BOX_COLOR);
      SetDummyColor(&cDummy, sBoxColor);
      cDummy.SetState(D3DRENDERSTATE_ZENABLE, FALSE);
      cDummy.SetState(D3DRENDERSTATE_CULLMODE, D3DCULL_NONE);
      pcNode = pcGfxObj->m_cMeshes.m_pcFirstNode;
#line LINE_IN(374, 374, 385)
      AOA_ASSERT(pcNode);
      pcMesh = SHIP_MESHES->Add(pcGfxObj, &cDummy);
      m_cModels.Add(pcMesh);
      pcMesh->m_bNearFirst = true;
      CMatrix cPlace = *pcItem->m_cNode.GetMatrix();
      cPlace.m_vPos *= m_fScale;
      CGfxBox cBox(pcItem->m_cBox);
      cBox.Scale(m_fScale, m_fScale, m_fScale);
      pcMesh->SetFrame(&cPlace, false);
      pcMesh->SetScaling(CDxDynamicMesh::ceScaleFull);
      pcMesh->SetSize(&cBox, false);
    }
  }
  pcGfxObj = m_pcLabel;
  if (g_pcGfx && IsVisible()) m_cPlace = *pcGfxObj->GetWorldMatrix();
}

// TEMPLATE: AOA_2_8_0 0x5590A0
// ?Add@?$CVarArray@USPick@CDxTgtShipWin@@@@QAEIIPBUSPick@CDxTgtShipWin@@@Z

// FUNCTION: AOA_2_8_0 0x559020
// ?WinChangedVisibile@CDxTgtShipWin@@UAEXPAUSWinRef@@_N@Z
void CDxTgtShipWin::WinChangedVisibile(SWinRef* pcRef, bool bOn) {
  if (bOn) SetShip(m_pcSystems, m_pcLabel, true);
  for (unsigned int i = 0u; i < m_cModels.GetCount(); i++)
    m_cModels[i]->m_bOn = bOn;
  for (i = 0u; i < m_cQuads.GetCount(); i++) m_cQuads[i]->m_bShown = bOn;
}

#if AOA_VERSION >= AOA_2_9_2
// here and not in the header, where one more name turns functions of other
// files
typedef char CDxTgtShipWinSizeCheck[sizeof(CDxTgtShipWin) == 0x1CCu ? 1 : -1];
#endif
