#line 2 "D:\\dv\\aoa\\src\\DirectXCode\\DxCapShipMesh.cpp"
#if AOA_VERSION >= AOA_2_9_2
#line 2 "C:\\dv\\aoa\\src\\DirectXCode\\DxCapShipMesh.cpp"
#endif
// The Direct3D object of a capital ship (original:
// D:\dv\aoa\src\DirectXCode\DxCapShipMesh.cpp).
#include "DxCapShipMesh.hpp"
#include <d3d.h>
#include <math.h>
#include "AoAGame.h"
#include "ExplosionHdlr.hpp"
#include "ResMgr.hpp"
#include "Str.hpp"
#include "TerrainNames.hpp"
#include "WinTypes.hpp"

#define SHIELD_ALPHA 120u  // of a shield at the moment of the hit
#define NEAR_WARNING_DIST 1000.0f
#define WARNING_TIME 5.0f  // seconds ahead that a collision is looked for
#define MIN_SPEED 0.4f
#define STANDING_NEAR 0.6f  // the warning for a ship that stands still
#define NEAR_WARNING_PART 0.4f
#define WARNING_RANGE_PART 0.25f  // of the shield's radius
#define SHIELD_RANGE_PART (1.0f / 6.0f)
#define SHIELD_COLOR 0x2Du, 0x55u, 0x9Fu, 0x32u
#define SHIELD_HIT_ALPHA 0x5A
#if AOA_VERSION >= AOA_2_9_2
#define WARNING_COLOR COLOR_MAX, COLOR_MAX, 0u  // yellow
#define FADING_COLOR COLOR_MAX, 180u, 0u        // orange
#else
#define WARNING_COLOR COLOR_MAX, 0u, 0u  // red
#define FADING_COLOR COLOR_MAX, 0u, 0u
#endif
#define ERROR_BEEP 100u, 100u  // Hz, ms

void ShowSceneMessage(const char* pcText);  // 0x449CD0

#define RGBA_OF(r, g, b, a) \
  (((DWORD)(BYTE)(a) << 24) | ((r) << 16) | ((g) << 8) | (b))

// gives the object back as it is; SetShip matches only with an inline call here
inline CGfxObj* PassObj(CGfxObj* pcObj) { return pcObj; }
// the smoke files that are loaded
inline CGfxSfxMgr* GetSfxMgr() { return g_pcGfx->m_pcSfxMgr; }
// where a shot hit
inline const CVector* GetHitPos(const SGfxHit* psHit) { return &psHit->m_vPos; }
// starts the smoke of a file at a place
inline CGfxSfx* AddSfx(CGfxSfxMgr* pcMgr, const char* pcFile,
                       const CVector* pvPos, int iItemId, const CVector* pvDir,
                       const CVector* pvUp) {
  return pcMgr->Add(pcFile, pvPos, iItemId, pvDir, pvUp);
}

// whether an item is a dummy, a mark without a mesh
inline bool IsDummy(const CGfxItemBase* pcItem) {
  return pcItem->m_eType == CGfxItemBase::ceTypeDummy;
}

// a color from its four parts
inline SGfxColor MakeColor(BYTE ucRed, BYTE ucGreen, BYTE ucBlue,
                           BYTE ucAlpha) {
  SGfxColor sColor;
  sColor.m_ucRed = ucRed;
  sColor.m_ucGreen = ucGreen;
  sColor.m_ucBlue = ucBlue;
  sColor.m_ucAlpha = ucAlpha;
  return sColor;
}

// the color of the collision warning, as solid as ucAlpha says
inline SGfxColor MakeWarningColor(BYTE ucAlpha) {
  return MakeColor(WARNING_COLOR, ucAlpha);
}
// the one while it fades away
inline SGfxColor MakeFadingColor(BYTE ucAlpha) {
  return MakeColor(FADING_COLOR, ucAlpha);
}

// a dummy's states as those of a mesh; both are the same list
inline CMeshStates& ToMeshStates(CDummyStates& rcStates) {
  return (CMeshStates&)rcStates;
}

// Not in the exe, the linker dropped it: nothing makes such a part. Written
// after build 2.7.1, which has it at the same place (0x5B13F0, with two lists
// of numbers more, whose use nothing shows). The clean-up states of the
// destructor 0x521240 show that 2.8.0 still had it: a function above it needed
// ~CGfxList, as this one does if its second list can't be made.
CDxCapShipMesh::SPart::SPart() : m_vUnused(0.0f, 0.0f, 0.0f) {}

// FUNCTION: AOA_2_8_0 0x5210F0
// ??0CDxCapShipMesh@@QAE@XZ
CDxCapShipMesh::CDxCapShipMesh() : m_cBlock(0) {
#if AOA_VERSION >= AOA_2_9_2
#line 36
  AOA_ASSERT(g_pcGfx);
  m_cPoster =
      std::auto_ptr<CDxPoster>(new CDxPoster(g_pcGfx->GetVertexLists()));
  m_cMeshMgr = std::auto_ptr<CDxDynamicMeshMgr>(
      new CDxDynamicMeshMgr(g_pcGfx->GetVertexLists()));
#endif
  m_dwUnused = 0u;
  m_pcSystems = NULL;
  m_pcObj = NULL;
  m_cBlock.Setup(VERTEX_WORLD_COLOR);
  m_uWarningId = 0u;
  m_iWarningItem = 0;
}

// FUNCTION: AOA_2_8_0 0x521210
// ?GetKind@CDxCapShipMesh@@UAEHXZ

// SYNTHETIC: AOA_2_8_0 0x521220
// ??_GCDxCapShipMesh@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x521240
// ??1CDxCapShipMesh@@UAE@XZ
CDxCapShipMesh::~CDxCapShipMesh() {}

// Lets the shields that were hit fade, moves the pictures and objects fixed to
// the ship, and warns when the own ship is about to fly into it.
// FUNCTION: AOA_2_8_0 0x5214C0
// ?OnFrame@CDxCapShipMesh@@UAEXK@Z
void CDxCapShipMesh::OnFrame(DWORD dwView) {
  CDx7Api::SView* psView = (CDx7Api::SView*)dwView;
  if (!psView || !m_pcObj) return;
  DWORD dwTime = psView->m_dwTime;
  // shields that were hit fade away
  for (unsigned int i = 0u; i < m_cShields.GetCount(); i++) {
    SShield& rsShield = m_cShields[i];
    CDxDynamicMesh* pcMesh = rsShield.m_pcMesh;
    if (pcMesh->IsDrawn()) {
      if (dwTime - rsShield.m_dwTime > ceShieldTime)
        pcMesh->m_bOn = false;
      else {
        BYTE ucAlpha =
            (BYTE)(SHIELD_ALPHA -
                   (dwTime * SHIELD_ALPHA - rsShield.m_dwTime * SHIELD_ALPHA) /
                       ceShieldTime);
        pcMesh->SetFading(RGBA_OF(0u, 0u, COLOR_MAX, ucAlpha), &rsShield.m_vHit,
                          rsShield.m_fRange);
      }
    }
  }
  GetPoster()->Update(psView, m_pcObj->GetWorldMatrix());
  GetDynamicMeshes()->Update(psView, m_pcObj->GetWorldMatrix());
  if (m_pcSystems) {
    // would the own ship fly into it?
    CGfxItemBase*& rpcOwn = (CGfxItemBase*&)g_pcWorld->m_acSelf[0].m_pcGfxObj;
    const CVector& rvOwnPos = rpcOwn->GetWorldPosRef();
    CGfxItemBase* pcOwn = rpcOwn;
    CVector vDir;
    vDir = pcOwn->m_cNode.m_vVelocity;
    float fSpeed = vDir.NormalizeNonZero();
    CGfxHitTest sSel;
    sSel.m_bFirstOnly = false;
    sSel.m_bDetails = true;
    float fRange = fSpeed * WARNING_TIME;
    if (m_pcSystems->HitTest(rvOwnPos, vDir, fRange, &sSel, false) &&
        sSel.m_cHitItemList.GetCount()) {
#line LINE_IN(112, 112, 116)
      AOA_ASSERT(sSel.m_cHitItemList[0].pcGfxItem);
      const CVector& rvHitPos = sSel.m_cHitItemList[0u].m_vPos;
      CVector vHit = m_pcObj->GetPos() + rvHitPos;
      float fDist = rvOwnPos.GetDistance(vHit);
      // the nearer, the brighter the warning
      float fNear;
      if (fDist >= NEAR_WARNING_DIST) {
        if (fSpeed + MIN_SPEED != 0.0f)
          fNear = (fDist - NEAR_WARNING_DIST) / fRange;
        else
          fNear = STANDING_NEAR;
        if (fNear > 1.0f) fNear = 1.0f;
      } else {
        fNear = fDist / NEAR_WARNING_DIST;
        fNear *= NEAR_WARNING_PART;
      }
      WarnCollision(sSel.m_cHitItemList[0u].pcGfxItem,
                    &sSel.m_cHitItemList[0u].m_vPos, fNear);
    }
  }
  // the warning fades away too
  if (m_sWarning.m_pcMesh && m_sWarning.m_pcMesh->IsDrawn()) {
    if (m_sWarning.GetAge(dwTime) > ceWarningTime)
      m_sWarning.m_pcMesh->m_bOn = false;
    else {
      BYTE ucAlpha =
          (BYTE)(SHIELD_ALPHA -
                 (dwTime * SHIELD_ALPHA - m_sWarning.m_dwTime * SHIELD_ALPHA) /
                     ceWarningTime);
      SGfxColor sColor = MakeFadingColor((BYTE)(ucAlpha * m_sWarning.m_fLight));
      m_sWarning.m_pcMesh->SetFading(sColor.GetARGB(), &m_sWarning.m_vHit,
                                     m_sWarning.m_fRange);
    }
  }
}

// Lights up the shield pcItem around pvPos, the brighter the nearer it is
// (fNear 0), and shows the warning when it is another shield than before.
// FUNCTION: AOA_2_8_0 0x5218B0
// ?WarnCollision@CDxCapShipMesh@@QAEXPAVCGfxItemBase@@PBVCVector@@M@Z
void CDxCapShipMesh::WarnCollision(CGfxItemBase* pcItem, const CVector* pvPos,
                                   float fNear) {
  if (!pcItem || pcItem->m_eType != CGfxItemBase::ceTypeDummy) return;
  CDxDynamicMesh* pcMesh = GetDynamicMeshes()->Get(m_uWarningId);
  if (!pcMesh) {
    CGfxDummy cDummy;
    CDxStageStates::MakePlainList(&ToMeshStates(cDummy.m_cStageStates[0u]),
                                  true);
    CMeshStates& rcStates = (CMeshStates&)cDummy.m_cStates;
    CDxRenderStates::MakeList(&rcStates, true, true, NO_ALPHA_TEST);
    SetMeshState(rcStates, D3DRENDERSTATE_LIGHTING, FALSE);
    SetMeshState(rcStates, D3DRENDERSTATE_ZENABLE, TRUE);
    SetMeshState(rcStates, D3DRENDERSTATE_ZWRITEENABLE, FALSE);
    cDummy.m_sColor = MakeWarningColor(COLOR_MAX);
    cDummy.m_dwScale = CDxDynamicMesh::ceScaleFull;
    CGfxObj* pcShieldG = (CGfxObj*)g_cResMgr.FindGfxObj("shieldsphere");
#line LINE_IN(182, 182, 186)
    AOA_ASSERT(pcShieldG);
    CGfxMesh* pcShieldM = pcShieldG->m_cMeshes.GetItemAt(0u);
    AOA_ASSERT(pcShieldM);
    pcMesh = GetDynamicMeshes()->Add(pcShieldM, &cDummy);
    unsigned int uId = pcMesh->m_uId;
    m_uWarningId = uId;
    m_sWarning.m_pcMesh = pcMesh;
  }
  if (GetWarningItem() != pcItem->m_iItemId) {
    pcMesh->SetSize(&pcItem->m_cBox, false);
    pcMesh->SetFrame(pcItem->m_cNode.GetMatrix(), true);
    ShowSceneMessage("Shield collision warning");
  }
  m_sWarning.m_vHit = *pvPos;
  m_sWarning.m_dwTime = g_cFrameStats.m_dwTime;
  m_sWarning.m_fRadius = pcItem->m_fRadius;
  m_sWarning.m_fRange = m_sWarning.m_fRadius * WARNING_RANGE_PART;
  m_sWarning.m_fLight = 1.0f - fNear;
  m_iWarningItem = pcItem->m_iItemId;
  SGfxColor sColor =
      MakeWarningColor((BYTE)(m_sWarning.m_fLight * (float)SHIELD_ALPHA));
  pcMesh->SetFading(sColor.GetARGB(), pvPos,
                    pcItem->GetRadius() * WARNING_RANGE_PART);
  pcMesh->m_bOn = true;
}

// Copies a mesh to a list for drawing, with those parts of a vertex that are
// asked for. Not in the exe, the linker dropped it: nothing calls it. Written
// after build 2.7.1, which has it at the same place (0x5B1CC0).
void CopyMeshToList(CGfxList* pcList, CGfxMesh* pcMesh, bool bDiffuse,
                    bool bNormal, unsigned int uTexCount) {
  pcList->Setup(false, bDiffuse, bNormal, uTexCount);
  unsigned int uVertices = pcMesh->m_cVertices.GetCount();
  pcList->AddVertices(uVertices, false);
  DWORD* pdwVertex = pcList->m_cDataArray.GetList();
  unsigned int uStride = pcList->m_uStride;
  unsigned int uDiffuse = pcList->m_uDiffuseIndex;
  unsigned int uNormal = pcList->m_uNormalIndex;
  unsigned int uUV = pcList->m_uTex1Index;
  for (WORD wVertex = 0u; wVertex < uVertices; wVertex++) {
    const SMeshVertex& rsVertex = pcMesh->m_cVertices[wVertex];
    *(CVector*)pdwVertex = rsVertex.m_vPos;
    if (bDiffuse) pdwVertex[uDiffuse] = COLOR_WHITE;
    if (bNormal) *(CVector*)&pdwVertex[uNormal] = rsVertex.m_vNormal;
    if (uTexCount > 0u) *(SMeshUV*)&pdwVertex[uUV] = rsVertex.m_asUV[0];
    pdwVertex += uStride;
  }
  pcList->AddIndices(pcMesh->m_cFaces.GetCount() * MESH_FACE_CORNERS, false);
  WORD* pwIndex = pcList->m_cIndices.GetList();
  for (WORD wFace = 0u; wFace < pcMesh->m_cFaces.GetCount(); wFace++) {
    const SMeshFace& rsFace = pcMesh->m_cFaces[wFace];
    for (unsigned int uCorner = 0u; uCorner < MESH_FACE_CORNERS; uCorner++)
      *pwIndex++ = rsFace.GetVertex(uCorner);
  }
}

// FUNCTION: AOA_2_8_0 0x521CA0
// ?SetShip@CDxCapShipMesh@@QAEXPAVCSceneObj@@PAVCGfxObj@@@Z
void CDxCapShipMesh::SetShip(CSceneObj* pcSystems, CGfxObj* pcObj) {
#line LINE_IN(266, 266, 270)
  AOA_ASSERT(GetMatMgr());
  if (m_pcObj) Unlink(m_pcObj, true);
  ClearShip();
  if (pcObj && pcSystems) {
    m_pcSystems = pcSystems;
    m_pcObj = pcObj;
    pcSystems->SetGfxObj(PassObj(pcObj));
    if (m_pcObj->GetLinkByData(CGfxItemBase::ceLinkDxMesh)) Beep(ERROR_BEEP);
    Link(pcObj, ceLinkGfxObj, true);
    pcObj->SetLinkData(this, CGfxItemBase::ceLinkDxMesh);
    Build(pcObj, true, 0u);
    BuildDummies();
  }
}

// Shows a hit: sparks at the place, other ones for a turret, a shield and the
// hull; a shield also lights up there.
// FUNCTION: AOA_2_8_0 0x521EF0
// ?OnHit@CDxCapShipMesh@@QAEXKKPAUSGfxHit@@@Z
void CDxCapShipMesh::OnHit(DWORD dwTime, DWORD dwUnused, SGfxHit* psHit) {
  CGfxObj* pcObj = (CGfxObj*)GetLinkByData(ceLinkGfxObj);
  pcObj->GetWorldMatrix();
  pcObj->GetWorldPos();
  CVector vNormal = psHit->m_vLocalNormal;
  // 2.9.2 asks the view for its axes, since it knows which one is up
#if AOA_VERSION >= AOA_2_9_2
  CVector vRight = g_pcGfx->m_cView.GetRightAxis();
#else
  CVector vRight = (const CVector&)g_pcGfx->m_cView.m_cFrame.m_vRight;
#endif
  CVector vUp;
  vUp.Cross(vRight, vNormal);
  vUp.NormalizeLen();
  vRight.Cross(vNormal, vUp);
  vRight.NormalizeLen();
  CGfxDummy* pcItem = (CGfxDummy*)psHit->pcGfxItem;
  CGfxSfxMgr* pcSfxMgr = GetSfxMgr();
  int iItemId = pcObj->m_iItemId;
  CGfxSfx* pcSfx;
  if (IsDummy(pcItem)) {
    if (pcItem->m_uPart != ceDummyShield)
      pcSfx = AddSfx(pcSfxMgr, "TurretHit01.sfx", GetHitPos(psHit), iItemId,
                     &vNormal, &vUp);
    else {
      if (!m_cShields.GetCount()) return;
      SShield& rsShield = m_cShields[pcItem->m_dwShield];
      CDxDynamicMesh* pcDyMesh = rsShield.m_pcMesh;
#line LINE_IN(421, 421, 425)
      AOA_ASSERT(pcDyMesh);
      pcSfx = AddSfx(pcSfxMgr, "ShieldHit1.sfx", GetHitPos(psHit), iItemId,
                     &vNormal, &vUp);
      rsShield.SetTime(dwTime);
      pcDyMesh->m_bOn = true;
      rsShield.m_vHit = *GetHitPos(psHit);
      pcDyMesh->SetFading(RGBA_OF(0u, 0u, COLOR_MAX, SHIELD_HIT_ALPHA),
                          &rsShield.m_vHit, rsShield.m_fRange);
    }
  } else
    pcSfx = AddSfx(pcSfxMgr, "HullHit1.sfx", GetHitPos(psHit), iItemId,
                   &vNormal, &vUp);
  if (pcSfx) pcSfx->Attach(pcObj);
}

// Helpers of BuildDummies. Their number decides which calls VC6 expands there.
inline CGfxMesh* GetMeshAt(CGfxObj* pcObj, unsigned int u) {
  return pcObj->m_cMeshes.GetItemAt(u);
}
// how a mesh is made to fit its box (EScale)
inline void SetMeshScale(CDxDynamicMesh* pcMesh, int iScale) {
  pcMesh->m_iScale = iScale;
  pcMesh->m_bMoved = true;
}
// moves a picture
inline void SetQuadPos(CDxQuad* pcQuad, const CVector& rvPos) {
  pcQuad->m_vPos = rvPos;
}
// where a dummy is and how it is turned
inline CMatrix* GetDummyFrame(CGfxDummy* pcDummy) {
  return &pcDummy->m_cNode.m_cFrame;
}
// the box around a dummy
inline const CGfxBox* GetDummyBox(const CGfxDummy* pcDummy) {
  return &pcDummy->m_cBox;
}
// the name of the object that belongs at a dummy's place
inline CStr& GetDummyFile(CGfxDummy* pcDummy) { return pcDummy->m_cObjName; }

// Makes what is drawn for the dummies of the ship's model: the balls of the
// shields, other objects fixed to it and flat pictures.
// FUNCTION: AOA_2_8_0 0x522180
// ?BuildDummies@CDxCapShipMesh@@QAEXXZ
void CDxCapShipMesh::BuildDummies() {
  if (!m_pcSystems) return;
  for (CLinkIDNode<CGfxDummy, unsigned int>* pcNode =
           m_pcObj->m_cDummies.m_pcFirstNode;
       pcNode; pcNode = pcNode->m_pcNext) {
    CGfxDummy* pcDummy = pcNode->m_pcItem;
    if (pcDummy) {
      // a ball that lights up where the shield is hit
      if (pcDummy->m_uPart == ceDummyShield) {
        CGfxDummy cDummy;
        CDxStageStates::MakePlainList(&ToMeshStates(cDummy.m_cStageStates[0u]),
                                      true);
        CMeshStates& rcStates = (CMeshStates&)cDummy.m_cStates;
        SetMeshState(rcStates, D3DRENDERSTATE_ALPHABLENDENABLE, TRUE);
        SetMeshState(rcStates, D3DRENDERSTATE_SRCBLEND, D3DBLEND_SRCALPHA);
        SetMeshState(rcStates, D3DRENDERSTATE_DESTBLEND, D3DBLEND_ONE);
        SetMeshState(rcStates, D3DRENDERSTATE_LIGHTING, FALSE);
        cDummy.m_sColor = MakeColor(SHIELD_COLOR);
        SetMeshState(rcStates, D3DRENDERSTATE_ZENABLE, TRUE);
        SetMeshState(rcStates, D3DRENDERSTATE_ZWRITEENABLE, FALSE);
        cDummy.m_dwScale = CDxDynamicMesh::ceScaleFull;
        CGfxObj* pcGfxObj = (CGfxObj*)g_cResMgr.FindGfxObj("shieldsphere");
#line LINE_IN(492, 492, 496)
        AOA_ASSERT(pcGfxObj);
        CDxDynamicMesh* pcMesh =
            GetDynamicMeshes()->Add(GetMeshAt(pcGfxObj, 0u), &cDummy);
        unsigned int uShield = 0u;
        SShield& rsShield = m_cShields.AddNewItem(&uShield);
        rsShield.m_pcMesh = pcMesh;
        rsShield.m_fRadius = pcDummy->m_fRadius;
        rsShield.m_fRange = rsShield.m_fRadius * SHIELD_RANGE_PART;
        pcDummy->m_dwShield = uShield;
        pcMesh->m_bOn = true;
        pcMesh->SetSize(GetDummyBox(pcDummy), false);
        pcMesh->SetFrame(GetDummyFrame(pcDummy), true);
      }
      // another object fixed to the ship
#if AOA_VERSION >= AOA_2_9_2
      if (pcDummy->GetValue(DUMMY_CATEGORY) == ceDummyObj) {
#else
      if (pcDummy->GetCategory() == ceDummyObj) {
#endif
        if (!GetDummyFile(pcDummy).IsEmpty()) {
          CGfxObj* pcObj =
              (CGfxObj*)g_cResMgr.FindGfxObj(GetDummyFile(pcDummy).Str());
          if (!pcObj) continue;
          SetMeshState(ToMeshStates(pcDummy->m_cStageStates[0u]),
                       D3DTSS_COLOROP, D3DTOP_MODULATE);
          SetMeshState((CMeshStates&)pcDummy->m_cStates,
                       D3DRENDERSTATE_LIGHTING, TRUE);
          pcDummy->m_sColor =
              MakeColor(COLOR_MAX, COLOR_MAX, COLOR_MAX, COLOR_MAX);
          // it is drawn from a model of its own, made only once
          if (!g_pcGfx->m_pcObjMgr->Find(pcObj->m_cName)) {
            CDxObj* pcDxObj = g_pcGfx->m_pcObjMgr->Add(pcObj->m_cName);
            pcDxObj->Build(pcObj, false,
                           CGfxList::MakeFVF(false, true, true, false, 1));
            pcObj->Link(pcDxObj, CGfxItemBase::ceLinkDxMesh, true);
            pcDxObj->Link(pcObj, ceLinkGfxObj, true);
            pcDxObj->Show(false);
          }
          CDxDynamicMesh* pcMesh = GetDynamicMeshes()->Add(pcObj, pcDummy);
          SetMeshScale(pcMesh, pcDummy->m_dwScale);
          pcMesh->SetColor(COLOR_WHITE);
          pcMesh->SetFrame(GetDummyFrame(pcDummy), false);
          pcMesh->SetSize(GetDummyBox(pcDummy), true);
        } else {
          // without a file: a flat picture
          CDxQuad* pcQuad = GetPoster()->AddDummy(pcDummy);
          SetQuadPos(pcQuad, pcDummy->GetPos());
          float fWidth =
              pcDummy->m_cBox.m_vMax.x - pcDummy->m_cBox.m_vMin.x + 1.0f;
          float fHeight =
              pcDummy->m_cBox.m_vMax.y - pcDummy->m_cBox.m_vMin.y + 1.0f;
          pcQuad->SetSize(fWidth, fHeight);
          // both versions do the same, worded differently
#if AOA_VERSION >= AOA_2_9_2
          const CVector& rvRight =
              (const CVector&)pcDummy->m_cNode.m_cFrame.m_vRight;
          const CVector& rvUp = (const CVector&)pcDummy->m_cNode.m_cFrame.m_vUp;
          CVector vLeft;
          vLeft = -rvRight;
          pcQuad->SetAxes(vLeft, rvUp);
#else
          CVector vRight;
          vRight = -(const CVector&)pcDummy->m_cNode.m_cFrame.m_vRight;
          pcQuad->SetAxes(vRight,
                          (const CVector&)pcDummy->m_cNode.m_cFrame.m_vUp);
#endif
        }
      }
    }
  }
}

// FUNCTION: AOA_2_8_0 0x522920
// ?Draw@CDxCapShipMesh@@UAEXPAUIDirect3DDevice7@@PAVCGfxObj@@K@Z
void CDxCapShipMesh::Draw(IDirect3DDevice7* piDevice, CGfxObj* pcObj,
                          DWORD dwFlags) {
  CDxObj::Draw(piDevice, pcObj, dwFlags);
  for (CLinkIDNode<SPart, unsigned int>* pcNode = m_cParts.m_pcFirstNode;
       pcNode; pcNode = pcNode->m_pcNext)
    pcNode->m_pcItem->m_cList.Draw(piDevice, 0u);
  D3DMATRIX sWorld;
  CDxMesh::ToD3DMatrix(&sWorld, m_pcObj->GetWorldMatrix());
  piDevice->SetTransform(D3DTRANSFORMSTATE_WORLD, &sWorld);
  GetPoster()->Draw(piDevice, 0u);
}

// TEMPLATE: AOA_2_8_0 0x5229A0
// ?GetItemAt@?$CLinkIDList@VCGfxMesh@@I@@QAEPAVCGfxMesh@@I@Z
// TEMPLATE: AOA_2_8_0 0x522A00
// ?Add@?$CVarArray@USShield@CDxCapShipMesh@@@@QAEIIPBUSShield@CDxCapShipMesh@@@Z

// emitted here from headers
// TEMPLATE: AOA_2_8_0 0x441F50
// ??1?$CIndexList@USBlock@CDxFVFBlock@@@@QAE@XZ
// TEMPLATE: AOA_2_9_2 0x4E8630
// ?Add@?$CVarArray@USMeshState@@@@QAEIIPBUSMeshState@@@Z
// FUNCTION: AOA_2_9_2 0x4F19A0
// ??1CGfxDummy@@UAE@XZ

// only in 2.9.2 at a place of their own
// FUNCTION: AOA_2_9_2 0x4F28D0
// ??1?$CNamedValues@K@@UAE@XZ
// TEMPLATE: AOA_2_9_2 0x4F29D0
// ??1?$auto_ptr@VCDxPoster@@@std@@QAE@XZ
// TEMPLATE: AOA_2_9_2 0x4F29F0
// ??1?$auto_ptr@VCDxDynamicMeshMgr@@@std@@QAE@XZ
// SYNTHETIC: AOA_2_9_2 0x4F30A0
// ??_G?$pair@$$CBVCStr@@K@std@@QAEPAXI@Z
// SYNTHETIC: AOA_2_9_2 0x4F2A70
// ??_G?$CNamedValues@K@@UAEPAXI@Z
// TEMPLATE: AOA_2_9_2 0x4F2AF0
// ?begin@?$_Tree@VCStr@@U?$pair@$$CBVCStr@@K@std@@U_Kfn@?$map@VCStr@@KU?$less@VCStr@@@std@@V?$allocator@K@3@@3@U?$less@VCStr@@@3@V?$allocator@K@3@@std@@QAE?AViterator@12@XZ
// TEMPLATE: AOA_2_9_2 0x4F2B00
// ?erase@?$_Tree@VCStr@@U?$pair@$$CBVCStr@@K@std@@U_Kfn@?$map@VCStr@@KU?$less@VCStr@@@std@@V?$allocator@K@3@@3@U?$less@VCStr@@@3@V?$allocator@K@3@@std@@QAE?AViterator@12@V312@@Z
// TEMPLATE: AOA_2_9_2 0x4F2F10
// ?_Erase@?$_Tree@VCStr@@U?$pair@$$CBVCStr@@K@std@@U_Kfn@?$map@VCStr@@KU?$less@VCStr@@@std@@V?$allocator@K@3@@3@U?$less@VCStr@@@3@V?$allocator@K@3@@std@@IAEXPAU_Node@12@@Z
// TEMPLATE: AOA_2_9_2 0x4F2F60
// ?_Inc@const_iterator@?$_Tree@VCStr@@U?$pair@$$CBVCStr@@K@std@@U_Kfn@?$map@VCStr@@KU?$less@VCStr@@@std@@V?$allocator@K@3@@3@U?$less@VCStr@@@3@V?$allocator@K@3@@std@@QAEXXZ

// here and not in the header, where one more name turns functions of other
// files
#if AOA_VERSION >= AOA_2_9_2
typedef char
    CDxCapShipMeshSizeCheck[sizeof(CDxCapShipMesh) == 0x200u &&
                                    sizeof(CDxCapShipMesh::SShield) == 0x20u
                                ? 1
                                : -1];
#else
typedef char
    CDxCapShipMeshSizeCheck[sizeof(CDxCapShipMesh) == 0x2CCu &&
                                    sizeof(CDxCapShipMesh::SShield) == 0x20u
                                ? 1
                                : -1];
#endif
