// See DxTgtShipWin.hpp.
#include "../AoAClientCode/StdAfx.h"
#include "../UtilCode/NoThrowDelete.hpp"
#include "../UtilCode/LogFile.hpp"
#include "../UtilCode/AoAAssert.hpp"
#include "../AoAClientCode/AoAGame.h"
#include "../AoADBaseCode/AoA_ShipSystem.hpp"
#include "../AoAIncludeCode/TargetWindow.hpp"
#include "../AoAIncludeCode/ResMgr.hpp"
#include "../GfxCode/GfxObj.hpp"
#include "../GfxCode/GfxDummy.hpp"
#include "Dx3DSurface.hpp"
#include "DxTgtShipWin.hpp"

extern CResMgr g_cResMgr;               // 0x5e4200

#define ICON_TEXTURE    "shiptgticons.tga"
#define FAR_RADIUS      800.0f      // ships that big are not shown as a model
#define PICK_DIST       400.0f      // squared, in pixels

// FUNCTION: 0x557db0 ??0CDxTgtShipWin@@QAE@XZ
// FUNCTION: 0x557f10 ??_GCDxTgtShipWin@@UAEPAXI@Z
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

// FUNCTION: 0x557f30 ??1CDxTgtShipWin@@UAE@XZ
CDxTgtShipWin::~CDxTgtShipWin()
{
}

// FUNCTION: 0x558030 ?Unknown3@CDxTgtShipWin@@UAEXXZ
void CDxTgtShipWin::Unknown3()
{
    if (m_pcSystems)
        SetShip(m_pcSystems, m_pcLabel, true);
}

// Turn vectors into the frame, and back into its own axes. CFrame has the same
// helpers with other orders of the sums (placeholder names).
static inline void TurnAll(CFrame* pcFrame, CVector* pvVecs, unsigned int uNum)
{
    for (unsigned int i = 0; i < uNum; i++)
    {
        CVector& rvVec = pvVecs[i];
        float fZ = pcFrame->m_vRight.z * rvVec.x + pcFrame->m_vUp.z * rvVec.y + pcFrame->m_vDir.z * rvVec.z;
        float fY = pcFrame->m_vRight.y * rvVec.x + pcFrame->m_vUp.y * rvVec.y + pcFrame->m_vDir.y * rvVec.z;
        float fX = pcFrame->m_vRight.x * rvVec.x + pcFrame->m_vUp.x * rvVec.y + pcFrame->m_vDir.x * rvVec.z;
        rvVec.x = fX;
        rvVec.y = fY;
        rvVec.z = fZ;
    }
}

static inline void TurnBack(CFrame* pcFrame, CVector* pvVec)
{
    float fZ = pcFrame->m_vDir.x * pvVec->x + pcFrame->m_vDir.y * pvVec->y + pcFrame->m_vDir.z * pvVec->z;
    float fY = pcFrame->m_vUp.x * pvVec->x + pcFrame->m_vUp.y * pvVec->y + pcFrame->m_vUp.z * pvVec->z;
    float fX = pcFrame->m_vRight.x * pvVec->x + pcFrame->m_vRight.y * pvVec->y + pcFrame->m_vRight.z * pvVec->z;
    pvVec->x = fX;
    pvVec->y = fY;
    pvVec->z = fZ;
}

static inline void TurnBackAll(CFrame* pcFrame, CVector* pvVecs, unsigned int uNum)
{
    for (unsigned int i = 0; i < uNum; i++)
    {
        CVector& rvVec = pvVecs[i];
        float fZ = pcFrame->m_vDir.x * rvVec.x + pcFrame->m_vDir.y * rvVec.y + pcFrame->m_vDir.z * rvVec.z;
        float fY = pcFrame->m_vUp.x * rvVec.x + pcFrame->m_vUp.y * rvVec.y + pcFrame->m_vUp.z * rvVec.z;
        float fX = pcFrame->m_vRight.x * rvVec.x + pcFrame->m_vRight.y * rvVec.y + pcFrame->m_vRight.z * rvVec.z;
        rvVec.x = fX;
        rvVec.y = fY;
        rvVec.z = fZ;
    }
}

// FUNCTION: 0x558050 ?Update@CDxTgtShipWin@@UAEXXZ
// Near miss: the exe calls Remove at the end and builds cPoints with a constructor that takes the list and the simple copy flag and calls
// operator=. With that constructor in VarArray.hpp and one more inline call behind the block 94 bytes are left, but the constructor
// makes ten other functions flip.
void CDxTgtShipWin::Update()
{
    if (!m_bVisible)
        return;
    CDx7Api::SView* psView = &g_pDx7Api->m_cView;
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
        vPos = m_vDir * m_fDist;
        m_cPlace.PutPos(vPos + (CVector&)psView->m_vPos);
        pcPlace = &m_cPlace;
    }
    m_cMeshes.Update(psView, pcPlace);
    m_cMarks.Update(psView, pcPlace);
    CArenaInfo* pcArena = g_pGame->m_pcArena;
    BYTE ucWindow = pcArena->m_cWindow;
    CTargetWindow* pcWindow = pcArena->m_cWindows[ucWindow];
    if (m_cPoints.GetCount())
    {
        float fViewDist = g_pDx7Api->m_c3DSurface.m_fViewDist;
        CVarArray<CVector> cPoints(true);
        cPoints = m_cPoints;
        CFrame* pcView = (CFrame*)&psView->m_cFrame.m_vRight;
        TurnAll(pcPlace, cPoints.GetList(), cPoints.GetCount());
        TurnBackAll(pcView, cPoints.GetList(), cPoints.GetCount());
        TurnBack(pcView, &vPos);
        int iBest = -1;
        float fBest = fViewDist * fViewDist;
        for (unsigned int i = 0; i < cPoints.GetCount(); i++)
        {
            float fZoom = fViewDist / (vPos.z + cPoints[i].z);
            float fX = (vPos.x + cPoints[i].x) * fZoom;
            float fY = (vPos.y + cPoints[i].y) * fZoom;
            float fDist = fX * fX + fY * fY;
            if (fDist < fBest && fDist < PICK_DIST)
            {
                fBest = fDist;
                iBest = i;
            }
        }
        if (iBest >= 0)
        {
            pcWindow->Select(m_cPicks[iBest].m_pcSystem);
            if (m_iPick >= 0 && m_cPicks[m_iPick].m_pcQuad)
                m_cPicks[m_iPick].m_pcQuad->m_sColor = SGfxColor(255, 0, 0);
            if (m_cPicks[iBest].m_pcQuad)
                m_cPicks[iBest].m_pcQuad->m_sColor = SGfxColor(255, 255, 255);
            m_iPick = iBest;
        }
    }
}

// FUNCTION: 0x558480 ?SetShip@CDxTgtShipWin@@QAEXPAVCShipSystems@@PAVCGfxObj@@_N@Z
// Near miss: six more inline calls at the end (a probe), fPart * iHeight in a local of its own and
// m_pcLabel in a local before the last test leave 10 instructions: the exe keeps the first iHeight
// in the stack slot of the second one, we read it from g_pDx7Api again.
void CDxTgtShipWin::SetShip(CShipSystems* pcSystems, CGfxObj* pcLabel, bool bAgain)
{
    if (m_pcSystems && !m_bVisible)
        return;
    if (!pcLabel)
        return;
    g_cResMgr.Load(pcLabel->m_cName);
    if (m_pcLabel == pcLabel && !bAgain)
        return;
    if (!pcSystems)
        return;
    m_iPick = -1;
    for (unsigned int i = 0; i < m_cModels.GetCount(); i++)
        m_cMeshes.Remove(m_cModels[i]->m_uId);
    m_cModels.Empty();
    m_pcSystems = pcSystems;
    m_pcLabel = pcLabel;
    m_bInPlace = false;
    m_cPlace.SetIdentity();
    CDx7Api::SView* psView = &g_pDx7Api->m_cView;
    CMatrix* pcWorld = pcLabel->GetWorldMatrix();
    CVector vPos;
    vPos.SetDiff(((CVector&)pcWorld->m_vPos), (CVector&)psView->m_vPos);
    float fRadius = m_pcLabel->m_fRadius;
    float fViewDist = g_pDx7Api->m_c3DSurface.m_fViewDist;
    int iHeight = g_pDx7Api->m_uHeight;
    float fSize = fViewDist * fRadius / vPos.GetLen();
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
    iHeight = g_pDx7Api->m_uHeight;
    m_fDist = fRadius * m_fScale * fViewDist / (fPart * iHeight * 0.75f);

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
    CDxDynamicMesh* pcMesh = NULL;
    if (pcLabel->m_cMeshes.m_pcFirstNode && !m_bInPlace)
    {
        pcMesh = m_cMeshes.Add(pcLabel, &cDummy);
        m_cModels.Add(pcMesh);
        pcMesh->m_bNearFirst = true;
        pcMesh->SetScaling(CDxDynamicMesh::ceScaleFull);
        pcMesh->SetScale(m_fScale, m_fScale, m_fScale);
    }
    m_cPicks.Empty();
    m_cPoints.Empty();
    m_cQuads.Empty();
    m_cMarks.Clear();
    for (CShipSystem* pcSystem = pcSystems->Get(12); pcSystem; pcSystem = pcSystems->GetNext())
    {
        CGfxItemBase* pcItem = (CGfxItemBase*)pcSystem->LookUpLink(CGfxItemBase::ceLinkGfxItemBase);
        if (pcItem && pcItem->m_eType == CGfxItemBase::ceTypeDummy)
        {
            CDxQuad* pcQuad = m_cMarks.Add("turret", ICON_TEXTURE, 0);
            pcQuad->m_bTurns = true;
            pcQuad->m_bUpright = true;
            pcQuad->SetSize(32.0f, 32.0f);
            pcQuad->SetUV(SFVFUV(0.0f, 0.0f), SFVFUV(0.25f, 0.25f));
            pcQuad->m_sColor = SGfxColor(255, 0, 0);
            pcQuad->m_vPos = pcItem->m_cNode.GetPos() * m_fScale;
            pcQuad->SetSizeRange(16.0f, 16.0f);
            m_cQuads.Add(pcQuad);
            SPick sPick;
            sPick.m_pcSystem = pcSystem;
            sPick.m_pcItem = pcItem;
            sPick.m_pcQuad = pcQuad;
            m_cPicks.Add(sPick);
            m_cPoints.Add(pcQuad->m_vPos);
        }
    }
    CGfxObj* pcGfxObj = (CGfxObj*)g_cResMgr.Load("BoxCorners");
#line 350 "D:\\dv\\aoa\\src\\DirectXCode\\DxTgtShipWin.cpp"
    AOA_ASSERT(pcGfxObj);
    for (pcSystem = pcSystems->Get(23); pcSystem; pcSystem = pcSystems->GetNext())
    {
        CGfxItemBase* pcItem = (CGfxItemBase*)pcSystem->LookUpLink(CGfxItemBase::ceLinkGfxItemBase);
        if (pcItem && pcItem->m_eType == CGfxItemBase::ceTypeDummy)
        {
            CDxQuad* pcQuad = m_cMarks.Add("turret", ICON_TEXTURE, 0);
            pcQuad->m_bTurns = true;
            pcQuad->m_bUpright = true;
            pcQuad->SetSize(32.0f, 32.0f);
            pcQuad->SetUV(SFVFUV(0.5f, 0.0f), SFVFUV(0.75f, 0.25f));
            pcQuad->m_sColor = SGfxColor(255, 0, 0);
            pcQuad->m_vPos = pcItem->m_cNode.GetPos() * m_fScale;
            pcQuad->SetSizeRange(16.0f, 16.0f);
            m_cQuads.Add(pcQuad);
            SPick sPick;
            sPick.m_pcSystem = pcSystem;
            sPick.m_pcItem = pcItem;
            sPick.m_pcQuad = pcQuad;
            m_cPicks.Add(sPick);
            m_cPoints.Add(pcQuad->m_vPos);
            SGfxColor sBoxColor;
            sBoxColor.Set(255, 50, 180, 50);
            cDummy.m_sColor = sBoxColor;
            cDummy.SetState(D3DRENDERSTATE_ZENABLE, FALSE);
            cDummy.SetState(D3DRENDERSTATE_CULLMODE, D3DCULL_NONE);
            CGfxMeshNode* pcNode = pcGfxObj->m_cMeshes.m_pcFirstNode;
#line 374
            AOA_ASSERT(pcNode);
            pcMesh = m_cMeshes.Add(pcGfxObj, &cDummy);
            m_cModels.Add(pcMesh);
            pcMesh->m_bNearFirst = true;
            CMatrix cPlace = *pcItem->m_cNode.GetMatrix();
            (CVector&)cPlace.m_vPos *= m_fScale;
            CGfxBox cBox(pcItem->m_cBox);
            cBox.Scale(m_fScale, m_fScale, m_fScale);
            pcMesh->SetFrame(&cPlace, false);
            pcMesh->SetScaling(CDxDynamicMesh::ceScaleFull);
            pcMesh->SetSize(&cBox, false);
        }
    }
    if (g_pDx7Api && m_bVisible)
        m_cPlace = *(CMatrix*)m_pcLabel->GetWorldMatrix();
}

// FUNCTION: 0x5590a0 ?Add@?$CVarArray@USPick@CDxTgtShipWin@@@@QAEIIPBUSPick@CDxTgtShipWin@@@Z

// FUNCTION: 0x559020 ?OnWinShown@CDxTgtShipWin@@UAEXPAUSWinRef@@_N@Z
void CDxTgtShipWin::OnWinShown(SWinRef* pcRef, bool bOn)
{
    if (bOn)
        SetShip(m_pcSystems, m_pcLabel, true);
    for (unsigned int i = 0; i < m_cModels.GetCount(); i++)
        m_cModels[i]->m_bOn = bOn;
    for (i = 0; i < m_cQuads.GetCount(); i++)
        m_cQuads[i]->m_bShown = bOn;
}
