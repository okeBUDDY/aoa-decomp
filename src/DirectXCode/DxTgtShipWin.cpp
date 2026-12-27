#line 2 "D:\\dv\\aoa\\src\\DirectXCode\\DxTgtShipWin.cpp"
// See DxTgtShipWin.hpp.
#define VARARRAY_DEFINE_COPY_AS
#include "Str.hpp"
#include "WinTypes.hpp"
#include "LogFile.hpp"
#include "AoAAssert.hpp"
#include "AoAGame.h"
#include "AoA_ShipSystem.hpp"
#include "TargetWindow.hpp"
#include "ResMgr.hpp"
#include "GfxObj.hpp"
#include "GfxDummy.hpp"
#include "Dx3DSurface.hpp"
#include "DxTgtShipWin.hpp"

extern CResMgr g_cResMgr;               // 0x5e4200

#define ICON_TEXTURE    "shiptgticons.tga"
#define FAR_RADIUS      800.0f      // ships that big are not shown as a model
#define PICK_DIST       400.0f      // squared, in pixels

// FUNCTION: AOA_2_8_0 0x557db0
// ??0CDxTgtShipWin@@QAE@XZ
// SYNTHETIC: AOA_2_8_0 0x557f10
// ??_GCDxTgtShipWin@@UAEPAXI@Z
CDxTgtShipWin::CDxTgtShipWin() : CGfxWin(NULL)
{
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

// FUNCTION: AOA_2_8_0 0x557f30
// ??1CDxTgtShipWin@@UAE@XZ
CDxTgtShipWin::~CDxTgtShipWin()
{
}

// FUNCTION: AOA_2_8_0 0x558030
// ?OnRestore@CDxTgtShipWin@@UAEXXZ
void CDxTgtShipWin::OnRestore()
{
    if (m_pcSystems)
        SetShip(m_pcSystems, m_pcLabel, true);
}

// Turn vectors into the frame, and back into its own axes. CFrame has the same
// helpers with other orders of the sums (placeholder names).
// Turns vectors the other way round, and moves them to the frame's position if wanted.
static inline void TurnBackAll(CFrame* pcFrame, CVector* pvVecs, unsigned int uNum, bool bMove)
{
    for (unsigned int i = 0; i < uNum; i++)
    {
        float fZ = ((pcFrame->m_vDir.z * pvVecs[i].z) + (pcFrame->m_vDir.y * pvVecs[i].y)) + (pcFrame->m_vDir.x * pvVecs[i].x);
        float fY = pcFrame->m_vUp.x * pvVecs[i].x;
        fY += pcFrame->m_vUp.y * pvVecs[i].y;
        fY += pcFrame->m_vUp.z * pvVecs[i].z;
        pvVecs[i].x = (pcFrame->m_vRight.z * pvVecs[i].z + (pcFrame->m_vRight.y * pvVecs[i].y)) + (pcFrame->m_vRight.x * pvVecs[i].x);
        pvVecs[i].y = fY;
        pvVecs[i].z = fZ;
        if (bMove)
            pvVecs[i] += *(CVector*)&pcFrame->m_vPos;
    }
}

// FUNCTION: AOA_2_8_0 0x558050
// ?Update@CDxTgtShipWin@@UAEXXZ
void CDxTgtShipWin::Update()
{
    if (!m_bVisible)
        return;
    CDx7Api::SView* psView = &g_pcGfx->m_cView;
    CMatrix* pcPlace;
    CVector vPos;
    if (m_bInPlace)
    {
        pcPlace = &m_cPlace;
        *pcPlace = *m_pcLabel->GetWorldMatrix();
        vPos = (CVector&)m_cPlace.m_vPos - (CVector&)psView->m_vPos;
    }
    else
    {
        vPos = m_fDist * m_vDir;
        m_cPlace.PutPos(vPos + (CVector&)psView->m_vPos);
        pcPlace = &m_cPlace;
    }
    m_cMeshes.Update(psView, pcPlace);
    m_cMarks.Update(psView, pcPlace);
    CAOATarget* pcArena = g_pcWorld->m_pcArena;
    BYTE ucWindow = pcArena->m_cWindow;
    CTargetWindow* pcWindow = pcArena->GetWindow(ucWindow);
    if (!m_cPoints.GetCount())
        return;

    float fViewDist = g_pcGfx->GetViewDist();
    CVarArray<CVector> cPoints(m_cPoints, true);
    pcPlace->TransformAll(cPoints.GetList(), cPoints.GetCount());
    CFrame* pcView = (CFrame*)&psView->m_cFrame.m_vRight;
    TurnBackAll(pcView, cPoints.GetList(), cPoints.GetCount(), false);
    pcView->TransformBack(&vPos, false);
    int iBest = -1;
    float fBest = fViewDist * fViewDist;
    unsigned int i = 0;
    while (i < cPoints.GetCount())
    {
        float fZoom = fViewDist / (vPos.z + cPoints[i].z);
        float fX = (vPos.x + cPoints[i].x) * fZoom;
        float fY = (vPos.y + cPoints[i].y) * fZoom;
        float fDist = (fX * fX) + (fY * fY);
        if (fDist < fBest && fDist < PICK_DIST)
        {
            iBest = i;
            fBest = fDist;
        }
        i++;
    }
    if (iBest >= 0)
    {
        pcWindow->Select(m_cPicks[iBest].m_pcSystem);
        if (m_iPick >= 0 && m_cPicks[m_iPick].m_pcQuad)
            m_cPicks[m_iPick].m_pcQuad->SetColor(SGfxColor(255, 0, 0));
        if (m_cPicks[iBest].m_pcQuad)
            m_cPicks[iBest].m_pcQuad->SetColor(SGfxColor(255, 255, 255));
        m_iPick = iBest;
    }
}

// (placeholder names; the calls that the exe keeps show that small functions like these stood here)
static inline unsigned int GetMeshId(CDxDynamicMesh* pcMesh)
{
    return pcMesh->m_uId;
}

static inline void SetNearFirst(CDxDynamicMesh* pcMesh, bool bNearFirst)
{
    pcMesh->m_bNearFirst = bNearFirst;
}

static inline void SetVector(CVector* pvVec, float fX, float fY, float fZ)
{
    pvVec->Set(fX, fY, fZ);
}

static inline void SetScaled(CVector* pvVec, const CVector& rvFrom, float fScale)
{
    SetVector(pvVec, rvFrom.x * fScale, rvFrom.y * fScale, rvFrom.z * fScale);
}

static inline CVector GetScaledPos(CDxTgtShipWin* pcWin, CGfxItemBase* pcItem)
{
    CVector vPos;
    SetScaled(&vPos, pcItem->m_cNode.GetPos(), pcWin->m_fScale);
    return vPos;
}

static inline float GetVectorLen(const CVector& rvVec)
{
    return (float)sqrt(rvVec.x * rvVec.x + (rvVec.y * rvVec.y + (rvVec.z * rvVec.z)));
}

static inline void SetPick(CDxTgtShipWin::SPick* psPick, CShipSystem* pcSystem, CGfxItemBase* pcItem)
{
    psPick->m_pcSystem = pcSystem;
    psPick->m_pcItem = pcItem;
}

static inline void SetPickQuad(CDxTgtShipWin::SPick* psPick, CDxQuad* pcQuad)
{
    psPick->m_pcQuad = pcQuad;
}

static inline void SetDummyColor(CGfxDummy* pcDummy, const SGfxColor& rsColor)
{
    pcDummy->m_sColor = rsColor;
}

// FUNCTION: AOA_2_8_0 0x558480
// ?SetShip@CDxTgtShipWin@@QAEXPAVCShipSystemManager@@PAVCGfxObj@@_N@Z
void CDxTgtShipWin::SetShip(CShipSystemManager* pcSystems, CGfxObj* pcGfxObj, bool bAgain)
{
    if (m_pcSystems && !m_bVisible)
        return;
    if (!pcGfxObj)
        return;
    g_cResMgr.Load(pcGfxObj->m_cName);
    if (m_pcLabel == pcGfxObj && !bAgain)
        return;
    if (!pcSystems)
        return;
    m_iPick = -1;
    for (unsigned int i = 0; i < m_cModels.GetCount(); i++)
        m_cMeshes.Remove(GetMeshId(m_cModels[i]));
    m_cModels.Empty();
    m_pcSystems = pcSystems;
    m_pcLabel = pcGfxObj;
    m_bInPlace = false;
    m_cPlace.SetIdentity();
    CDx7Api::SView* psView = &g_pcGfx->m_cView;
    CMatrix* pcWorld = pcGfxObj->GetWorldMatrix();
    CVector vPos;
    vPos.SetDiff(((CVector&)pcWorld->m_vPos), (CVector&)psView->m_vPos);
    float fRadius = m_pcLabel->m_fRadius;
    float fViewDist = g_pcGfx->m_c3DSurface.m_fViewDist;
    int iHeight = g_pcGfx->m_uHeight;
    float fSize = fViewDist * fRadius / GetVectorLen(vPos);
    if (fRadius > FAR_RADIUS && fSize >= iHeight * 0.5f)
    {
        m_fScale = 1.0f;
        m_bInPlace = true;
        m_cPlace = *pcWorld;
    }
    else
        m_fScale = 10000.0f / (fRadius + fRadius);
    m_vDir = (CVector&)psView->m_cFrame.m_vDir;
    float fPart = fRadius > FAR_RADIUS ? 0.65f : 0.5f;
    int iNewHeight = g_pcGfx->m_uHeight;
    float fHeight = fPart * iNewHeight;
    float fScaled = fRadius * m_fScale;
    m_fDist = fScaled * fViewDist / (fHeight * 0.75f);

    CGfxDummy cDummy;
    CDxStageStates::MakePlainList((CVarArray<SMeshState>*)&cDummy.m_cStageStates[0], true);
    cDummy.SetState(D3DRENDERSTATE_ALPHABLENDENABLE, TRUE);
    cDummy.SetState(D3DRENDERSTATE_SRCBLEND, D3DBLEND_SRCALPHA);
    cDummy.SetState(D3DRENDERSTATE_DESTBLEND, D3DBLEND_ONE);
    cDummy.SetState(D3DRENDERSTATE_LIGHTING, TRUE);
    SGfxColor sColor;
    sColor.Set(0, 50, 255, 128);
    cDummy.m_sColor = sColor;
    cDummy.SetState(D3DRENDERSTATE_ZENABLE, TRUE);
    CGfxMeshNode* pcNode = pcGfxObj->m_cMeshes.m_pcFirstNode;
    CDxDynamicMesh* pcMesh = NULL;
    if (pcNode && !m_bInPlace)
    {
        pcMesh = m_cMeshes.Add(pcGfxObj, &cDummy);
        m_cModels.Add(pcMesh);
        SetNearFirst(pcMesh, true);
        pcMesh->SetScaling(CDxDynamicMesh::ceScaleFull);
        pcMesh->SetScale(m_fScale, m_fScale, m_fScale);
    }
    m_cPicks.Empty();
    m_cPoints.Empty();
    m_cQuads.Empty();
    m_cMarks.Clear();
    for (CShipSystem* pcSystem = pcSystems->Get(ceSystemGun); pcSystem; pcSystem = pcSystems->GetNext())
    {
        CGfxItemBase* pcItem = (CGfxItemBase*)pcSystem->LookUpLink(CGfxItemBase::ceLinkGfxItemBase);
        if (pcItem && pcItem->m_eType == CGfxItemBase::ceTypeDummy)
        {
            CDxQuad* pcQuad = m_cMarks.Add("turret", ICON_TEXTURE, 0);
            pcQuad->m_bTurns = true;
            pcQuad->m_bUpright = true;
            pcQuad->SetSize(32.0f, 32.0f);
            pcQuad->SetUV(SFVFUV(0.0f, 0.0f), SFVFUV(0.25f, 0.25f));
            pcQuad->SetColor(SGfxColor(255, 0, 0));
            pcQuad->m_vPos = GetScaledPos(this, pcItem);
            pcQuad->SetSizeRange(16.0f, 16.0f);
            m_cQuads.Add(pcQuad);
            SPick sPick;
            SetPick(&sPick, pcSystem, pcItem);
            SetPickQuad(&sPick, pcQuad);
            m_cPicks.Add(sPick);
            m_cPoints.Add(pcQuad->m_vPos);
        }
    }
    pcGfxObj = (CGfxObj*)g_cResMgr.Load("BoxCorners");
#line 350
    AOA_ASSERT(pcGfxObj);
    for (pcSystem = pcSystems->Get(ceSystemGravDrive); pcSystem; pcSystem = pcSystems->GetNext())
    {
        CGfxItemBase* pcItem = (CGfxItemBase*)pcSystem->LookUpLink(CGfxItemBase::ceLinkGfxItemBase);
        if (pcItem && pcItem->m_eType == CGfxItemBase::ceTypeDummy)
        {
            CDxQuad* pcQuad = m_cMarks.Add("turret", ICON_TEXTURE, 0);
            pcQuad->m_bTurns = true;
            pcQuad->m_bUpright = true;
            pcQuad->SetSize(32.0f, 32.0f);
            pcQuad->SetUV(SFVFUV(0.5f, 0.0f), SFVFUV(0.75f, 0.25f));
            pcQuad->SetColor(SGfxColor(255, 0, 0));
            pcQuad->m_vPos = GetScaledPos(this, pcItem);
            pcQuad->SetSizeRange(16.0f, 16.0f);
            m_cQuads.Add(pcQuad);
            SPick sPick;
            SetPick(&sPick, pcSystem, pcItem);
            SetPickQuad(&sPick, pcQuad);
            m_cPicks.Add(sPick);
            m_cPoints.Add(pcQuad->m_vPos);
            SGfxColor sBoxColor;
            sBoxColor.Set(255, 50, 180, 50);
            SetDummyColor(&cDummy, sBoxColor);
            cDummy.SetState(D3DRENDERSTATE_ZENABLE, FALSE);
            cDummy.SetState(D3DRENDERSTATE_CULLMODE, D3DCULL_NONE);
            pcNode = pcGfxObj->m_cMeshes.m_pcFirstNode;
#line 374
            AOA_ASSERT(pcNode);
            pcMesh = m_cMeshes.Add(pcGfxObj, &cDummy);
            m_cModels.Add(pcMesh);
            SetNearFirst(pcMesh, true);
            CMatrix cPlace = *pcItem->m_cNode.GetMatrix();
            (CVector&)cPlace.m_vPos *= m_fScale;
            CGfxBox cBox(pcItem->m_cBox);
            cBox.Scale(m_fScale, m_fScale, m_fScale);
            pcMesh->SetFrame(&cPlace, false);
            pcMesh->SetScaling(CDxDynamicMesh::ceScaleFull);
            pcMesh->SetSize(&cBox, false);
        }
    }
    pcGfxObj = m_pcLabel;
    if (g_pcGfx && m_bVisible)
        m_cPlace = *(CMatrix*)pcGfxObj->GetWorldMatrix();
}

// TEMPLATE: AOA_2_8_0 0x5590a0
// ?Add@?$CVarArray@USPick@CDxTgtShipWin@@@@QAEIIPBUSPick@CDxTgtShipWin@@@Z

// FUNCTION: AOA_2_8_0 0x559020
// ?WinChangedVisibile@CDxTgtShipWin@@UAEXPAUSWinRef@@_N@Z
void CDxTgtShipWin::WinChangedVisibile(SWinRef* pcRef, bool bOn)
{
    if (bOn)
        SetShip(m_pcSystems, m_pcLabel, true);
    for (unsigned int i = 0; i < m_cModels.GetCount(); i++)
        m_cModels[i]->m_bOn = bOn;
    for (i = 0; i < m_cQuads.GetCount(); i++)
        m_cQuads[i]->m_bShown = bOn;
}
