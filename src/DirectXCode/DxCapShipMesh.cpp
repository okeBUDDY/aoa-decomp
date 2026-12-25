// The Direct3D object of a capital ship (original:
// D:\dv\aoa\src\DirectXCode\DxCapShipMesh.cpp).
#include "../AoAClientCode/StdAfx.h"
#include "../UtilCode/NoThrowDelete.hpp"
#include <math.h>
#include <d3d.h>
#include "../AoAClientCode/AoAGame.h"
#include "../AoAIncludeCode/ResMgr.hpp"
#include "../GfxCode/ExplosionHdlr.hpp"
#include "DxCapShipMesh.hpp"

extern CAoAGame* g_pGame;               // 0x5e34f4
extern CResMgr g_cResMgr;               // 0x5e4200
void ShowSceneMessage(const char* pcText);  // 0x449cd0

#define RGBA_OF(r, g, b, a) (((DWORD)(BYTE)(a) << 24) | ((r) << 16) | ((g) << 8) | (b))

// Follows a ship's model once it is drawn; the rest is a placeholder.
class CDxShipSfx : public CGfxSfx
{
public:
    void Follow(CGfxItemBase* pcItem);      // 0x545840 (placeholder name)
};

#define CAPSHIP_ASSERT(exp, msg) \
    if (!(exp)) { g_cLog.Printf("[ASSERT ERROR] Msg[%s] %s:%d - SHUTTING DOWN", msg, __FILE__, __LINE__); _exit(2); }

inline CGameShipLabel* ToLabel(CGfxObj* pcObj) { return (CGameShipLabel*)pcObj; }
inline CGfxSfxMgr* GetSfxMgr() { return g_pDx7Api->m_pcSfxMgr; }
inline const CVector* GetHitPos(const SGfxHit* psHit) { return (const CVector*)&psHit->m_vPos; }
inline CDxShipSfx* AddSfx(CGfxSfxMgr* pcMgr, const char* pcFile, const CVector* pvPos, int iItemId, const CVector* pvDir, const CVector* pvUp)
{
    return (CDxShipSfx*)pcMgr->Add(pcFile, pvPos, iItemId, pvDir, pvUp);
}

inline bool IsDummy(const CGfxItemBase* pcItem) { return pcItem->m_eType == CGfxItemBase::ceTypeDummy; }

inline SGfxColor MakeColor(BYTE ucRed, BYTE ucGreen, BYTE ucBlue, BYTE ucAlpha)
{
    SGfxColor sColor;
    sColor.m_ucRed = ucRed;
    sColor.m_ucGreen = ucGreen;
    sColor.m_ucBlue = ucBlue;
    sColor.m_ucAlpha = ucAlpha;
    return sColor;
}

inline SGfxColor MakeRed(BYTE ucAlpha) { return MakeColor(0xff, 0, 0, ucAlpha); }

inline CMeshStates& ToMeshStates(CDummyStates& rcStates) { return (CMeshStates&)rcStates; }

// FUNCTION: 0x5210f0 ??0CDxCapShipMesh@@QAE@XZ
CDxCapShipMesh::CDxCapShipMesh()
    : m_cBlock(0)
{
    m_dwUnk2bc = 0;
    m_pcSystems = NULL;
    m_pcObj = NULL;
    m_cBlock.Setup(false, true, false, 0);
    m_uWarningId = 0;
    m_iWarningItem = 0;
}

// FUNCTION: 0x521210 ?Unknown5@CDxCapShipMesh@@UAEHXZ
int CDxCapShipMesh::Unknown5()
{
    return 1;
}

// FUNCTION: 0x521220 ??_GCDxCapShipMesh@@UAEPAXI@Z
// FUNCTION: 0x521240 ??1CDxCapShipMesh@@UAE@XZ
// Near miss: the list in m_cBlock is taken apart one level less deep in the exe.
CDxCapShipMesh::~CDxCapShipMesh()
{
}

// FUNCTION: 0x5214c0 ?Unknown7@CDxCapShipMesh@@UAEXK@Z
// Near miss: 9 bytes, the order of one addition and the compare of fNear with 1.
void CDxCapShipMesh::Unknown7(DWORD dwView)
{
    CDx7Api::SView* psView = (CDx7Api::SView*)dwView;
    if (!psView || !m_pcObj)
        return;
    DWORD dwTime = psView->m_dwTime;
    for (unsigned int i = 0; i < m_cShields.GetCount(); i++)
    {
        SShield& rsShield = m_cShields[i];
        CDxDynamicMesh* pcMesh = rsShield.m_pcMesh;
        if (pcMesh->IsDrawn())
        {
            if (dwTime - rsShield.m_dwTime > ceShieldTime)
                pcMesh->m_bOn = false;
            else
            {
                BYTE ucAlpha = (BYTE)(120 - (dwTime * 120 - rsShield.m_dwTime * 120) / ceShieldTime);
                pcMesh->SetFading(RGBA_OF(0, 0, 0xff, ucAlpha), &rsShield.m_vHit, rsShield.m_fRange);
            }
        }
    }
    m_cPoster.Update(psView, m_pcObj->GetWorldMatrix());
    m_cMeshMgr.Update(psView, m_pcObj->GetWorldMatrix());
    if (m_pcSystems)
    {
        CGfxItemBase*& rpcOwn = (CGfxItemBase*&)g_pGame->m_acSelf[0].m_pLabel;
        const CVector& rvOwnPos = rpcOwn->GetWorldPosRef();
        CGfxItemBase* pcOwn = rpcOwn;
        CVector vDir = pcOwn->m_cNode.m_vVelocity;
        float fSpeed = vDir.NormalizeNonZero();
        CGfxHitTest sSel;
        sSel.m_bUnk10 = false;
        sSel.m_bSpheres = true;
        float fRange = fSpeed * 5.0f;
        if (m_pcSystems->HitTest(rvOwnPos, vDir, fRange, &sSel, false) && sSel.m_cHits.GetCount())
        {
            SGfxHit& rsHit = sSel.m_cHits[0];
#line 112 "D:\\dv\\aoa\\src\\DirectXCode\\DxCapShipMesh.cpp"
            CAPSHIP_ASSERT(rsHit.m_pcItem, "sSel.m_cHitItemList[0].pcGfxItem");
            const CVector& rvHit = (const CVector&)rsHit.m_vPos;
            CVector vHit = m_pcObj->GetPos() + rvHit;
            float fDist = rvOwnPos.GetDistance(vHit);
            float fNear;
            if (fDist >= 1000.0f)
            {
                if (fSpeed + 0.4f != 0.0f)
                {
                    fNear = (fDist - 1000.0f) / fRange;
                    if (1.0f < fNear)
                        fNear = 1.0f;
                }
                else
                    fNear = 0.6f;
            }
            else
                {
                fNear = fDist * 0.001f;
                fNear *= 0.4f;
            }
            WarnCollision(rsHit.m_pcItem, (const CVector*)&rsHit.m_vPos, fNear);
        }
    }
    if (m_sWarning.m_pcMesh && m_sWarning.m_pcMesh->IsDrawn())
    {
        if (m_sWarning.GetAge(dwTime) > ceWarningTime)
            m_sWarning.m_pcMesh->m_bOn = false;
        else
        {
            BYTE ucAlpha = (BYTE)(120 - (dwTime * 120 - m_sWarning.m_dwTime * 120) / ceWarningTime);
            SGfxColor sColor = MakeRed((BYTE)(ucAlpha * m_sWarning.m_fLight));
            m_sWarning.m_pcMesh->SetFading(sColor.GetARGB(), &m_sWarning.m_vHit, m_sWarning.m_fRange);
        }
    }
}

static inline void PlaceMesh(CDxDynamicMesh* pcMesh, CModelFrame* pcFrame, bool bNow)
{
    pcMesh->SetFrame(pcFrame, bNow);
}

// FUNCTION: 0x5218b0 ?WarnCollision@CDxCapShipMesh@@QAEXPAVCGfxItemBase@@PBVCVector@@M@Z
// Near miss: 10 bytes, the two scratch registers around SetSize and PlaceMesh.
void CDxCapShipMesh::WarnCollision(CGfxItemBase* pcItem, const CVector* pvPos, float fNear)
{
    if (!pcItem || pcItem->m_eType != CGfxItemBase::ceTypeDummy)
        return;
    CDxDynamicMesh* pcMesh = m_cMeshMgr.Get(m_uWarningId);
    if (!pcMesh)
    {
        CGfxDummy cDummy;
        CDxStageStates::MakePlainList(&ToMeshStates(cDummy.m_cStageStates[0]), true);
        CMeshStates& rcStates = (CMeshStates&)cDummy.m_cStates;
        CDxRenderStates::MakeList(&rcStates, true, true, -1.0f);
        SetMeshState(rcStates, D3DRENDERSTATE_LIGHTING, FALSE);
        SetMeshState(rcStates, D3DRENDERSTATE_ZENABLE, TRUE);
        SetMeshState(rcStates, D3DRENDERSTATE_ZWRITEENABLE, FALSE);
        cDummy.m_sColor = MakeRed(0xff);
        cDummy.m_dwUnk214 = CDxDynamicMesh::ceScaleFull;
        CGfxObj* pcShieldG = (CGfxObj*)g_cResMgr.Load("shieldsphere");
#line 182
        AOA_ASSERT(pcShieldG);
        CGfxMesh* pcShieldM = pcShieldG->m_cMeshes.GetItemAt(0);
#line 184
        AOA_ASSERT(pcShieldM);
        pcMesh = m_cMeshMgr.Add(pcShieldM, &cDummy);
        m_uWarningId = pcMesh->m_uId;
        m_sWarning.m_pcMesh = pcMesh;
    }
    if (GetWarningItem() != pcItem->m_iItemId)
    {
        pcMesh->SetSize(&pcItem->m_cBox, false);
        PlaceMesh(pcMesh, &pcItem->m_cNode.m_cFrame, true);
        ShowSceneMessage("Shield collision warning");
    }
    m_sWarning.m_vHit = *pvPos;
    m_sWarning.m_dwTime = g_cFrameStats.m_dwTime;
    m_sWarning.m_fRadius = pcItem->m_fRadius;
    m_sWarning.m_fRange = m_sWarning.m_fRadius * 0.25f;
    m_sWarning.m_fLight = 1.0f - fNear;
    m_iWarningItem = pcItem->m_iItemId;
    SGfxColor sColor = MakeRed((BYTE)(m_sWarning.m_fLight * 120.0f));
    pcMesh->SetFading(sColor.GetARGB(), pvPos, pcItem->GetRadius() * 0.25f);
    pcMesh->m_bOn = true;
}

// FUNCTION: 0x521ca0 ?SetShip@CDxCapShipMesh@@QAEXPAVCObjectSystems@@PAVCGfxObj@@@Z
void CDxCapShipMesh::SetShip(CObjectSystems* pcSystems, CGfxObj* pcObj)
{
#line 266
    AOA_ASSERT(GetMatMgr());
    if (m_pcObj)
        Unlink(m_pcObj, true);
    ClearShip();
    if (pcObj && pcSystems)
    {
        m_pcSystems = pcSystems;
        m_pcObj = pcObj;
        pcSystems->SetGfxObj(ToLabel(pcObj));
        if (m_pcObj->FindLink(CGfxItemBase::ceLinkDxMesh))
            Beep(100, 100);
        Link(pcObj, ceLinkGfxObj, true);
        pcObj->SetLinkData(this, CGfxItemBase::ceLinkDxMesh);
        Build(pcObj, true, 0);
        BuildDummies();
    }
}

// FUNCTION: 0x521ef0 ?OnHit@CDxCapShipMesh@@QAEXKKPAUSGfxHit@@@Z
void CDxCapShipMesh::OnHit(DWORD dwTime, DWORD dwUnused, SGfxHit* psHit)
{
    CGfxObj* pcObj = (CGfxObj*)FindLink(ceLinkGfxObj);
    pcObj->GetWorldMatrix();
    pcObj->GetWorldPos();
    CVector vNormal = (const CVector&)psHit->m_vLocalNormal;
    CVector vRight = (const CVector&)g_pDx7Api->m_cView.m_cFrame.m_vRight;
    CVector vUp;
    vUp.Cross(vRight, vNormal);
    vUp.NormalizeLen();
    vRight.Cross(vNormal, vUp);
    vRight.NormalizeLen();
    CGfxDummy* pcItem = (CGfxDummy*)psHit->m_pcItem;
    CGfxSfxMgr* pcSfxMgr = GetSfxMgr();
    int iItemId = pcObj->m_iItemId;
    CDxShipSfx* pcSfx;
    if (IsDummy(pcItem))
    {
        if (pcItem->m_dwUnk248 != ceDummyShield)
            pcSfx = AddSfx(pcSfxMgr, "TurretHit01.sfx", GetHitPos(psHit), iItemId, &vNormal, &vUp);
        else
        {
            if (!m_cShields.GetCount())
                return;
            SShield& rsShield = m_cShields[pcItem->m_dwUnk14c];
            CDxDynamicMesh* pcDyMesh = rsShield.m_pcMesh;
#line 421
            AOA_ASSERT(pcDyMesh);
            pcSfx = AddSfx(pcSfxMgr, "ShieldHit1.sfx", GetHitPos(psHit), iItemId, &vNormal, &vUp);
            rsShield.SetTime(dwTime);
            pcDyMesh->m_bOn = true;
            rsShield.m_vHit = *GetHitPos(psHit);
            pcDyMesh->SetFading(RGBA_OF(0, 0, 0xff, 0x5a), &rsShield.m_vHit, rsShield.m_fRange);
        }
    }
    else
        pcSfx = AddSfx(pcSfxMgr, "HullHit1.sfx", GetHitPos(psHit), iItemId, &vNormal, &vUp);
    if (pcSfx)
        pcSfx->Follow(pcObj);
}

// FUNCTION: 0x522180 ?BuildDummies@CDxCapShipMesh@@QAEXXZ
// Near miss: the exe keeps GetItemAt (0x5229a0) a call and holds 0 in ebp.
void CDxCapShipMesh::BuildDummies()
{
    if (!m_pcSystems)
        return;
    for (CLinkIDNode<CGfxDummy, unsigned int>* pcNode = m_pcObj->m_cDummies.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
    {
        CGfxDummy* pcDummy = pcNode->m_pcItem;
        if (!pcDummy)
            continue;
        if (pcDummy->m_dwUnk248 == ceDummyShield)
        {
            CGfxDummy cDummy;
            CDxStageStates::MakePlainList(&ToMeshStates(cDummy.m_cStageStates[0]), true);
            CMeshStates& rcStates = (CMeshStates&)cDummy.m_cStates;
            SetMeshState(rcStates, D3DRENDERSTATE_ALPHABLENDENABLE, TRUE);
            SetMeshState(rcStates, D3DRENDERSTATE_SRCBLEND, D3DBLEND_SRCALPHA);
            SetMeshState(rcStates, D3DRENDERSTATE_DESTBLEND, D3DBLEND_ONE);
            SetMeshState(rcStates, D3DRENDERSTATE_LIGHTING, FALSE);
            cDummy.m_sColor = MakeColor(0x2d, 0x55, 0x9f, 0x32);
            SetMeshState(rcStates, D3DRENDERSTATE_ZENABLE, TRUE);
            SetMeshState(rcStates, D3DRENDERSTATE_ZWRITEENABLE, FALSE);
            cDummy.m_dwUnk214 = CDxDynamicMesh::ceScaleFull;
            CGfxObj* pcGfxObj = (CGfxObj*)g_cResMgr.Load("shieldsphere");
#line 492
            AOA_ASSERT(pcGfxObj);
            CDxDynamicMesh* pcMesh = m_cMeshMgr.Add(pcGfxObj->m_cMeshes.GetItemAt(0), &cDummy);
            unsigned int uShield = 0;
            SShield& rsShield = m_cShields.AddNewItem(&uShield);
            rsShield.m_pcMesh = pcMesh;
            rsShield.m_fRadius = pcDummy->m_fRadius;
            rsShield.m_fRange = rsShield.m_fRadius * (1.0f / 6.0f);
            pcDummy->m_dwUnk14c = uShield;
            pcMesh->m_bOn = true;
            pcMesh->SetSize(&pcDummy->m_cBox, false);
            pcMesh->SetFrame(&pcDummy->m_cNode.m_cFrame, true);
        }
        if (pcDummy->m_dwUnk208 == ceDummyObj)
        {
            if (!pcDummy->m_cUnk218.IsEmpty())
            {
                CGfxObj* pcObj = (CGfxObj*)g_cResMgr.Load(pcDummy->m_cUnk218.Str());
                if (pcObj)
                {
                    SetMeshState(ToMeshStates(pcDummy->m_cStageStates[0]), D3DTSS_COLOROP, D3DTOP_MODULATE);
                    SetMeshState((CMeshStates&)pcDummy->m_cStates, D3DRENDERSTATE_LIGHTING, TRUE);
                    pcDummy->m_sColor = MakeColor(0xff, 0xff, 0xff, 0xff);
                    if (!g_pDx7Api->m_pcObjMgr->Find(pcObj->m_cName))
                    {
                        CDxObj* pcDxObj = g_pDx7Api->m_pcObjMgr->Add(pcObj->m_cName);
                        pcDxObj->Build(pcObj, false, CGfxList::MakeFVF(false, true, true, false, 1));
                        pcObj->Link(pcDxObj, CGfxItemBase::ceLinkDxMesh, true);
                        pcDxObj->Link(pcObj, ceLinkGfxObj, true);
                        pcDxObj->Show(false);
                    }
                    CDxDynamicMesh* pcMesh = m_cMeshMgr.Add(pcObj, pcDummy);
                    pcMesh->m_iScale = pcDummy->m_dwUnk214;
                    pcMesh->m_bMoved = true;
                    pcMesh->SetColor(0xffffffff);
                    pcMesh->SetFrame(&pcDummy->m_cNode.m_cFrame, false);
                    pcMesh->SetSize(&pcDummy->m_cBox, true);
                }
            }
            else
            {
                CDxQuad* pcQuad = m_cPoster.AddDummy(pcDummy);
                pcQuad->m_vPos = pcDummy->GetPos();
                pcQuad->SetSize(pcDummy->m_cBox.m_vMax.x - pcDummy->m_cBox.m_vMin.x + 1.0f,
                    pcDummy->m_cBox.m_vMax.y - pcDummy->m_cBox.m_vMin.y + 1.0f);
                pcQuad->SetAxes(-(const CVector&)pcDummy->m_cNode.m_cFrame.m_vRight, (const CVector&)pcDummy->m_cNode.m_cFrame.m_vUp);
            }
        }
    }
}

// FUNCTION: 0x522920 ?Draw@CDxCapShipMesh@@UAEXPAUIDirect3DDevice7@@PAVCGfxObj@@K@Z
void CDxCapShipMesh::Draw(IDirect3DDevice7* piDevice, CGfxObj* pcObj, DWORD dwFlags)
{
    CDxObj::Draw(piDevice, pcObj, dwFlags);
    for (CLinkIDNode<SPart, unsigned int>* pcNode = m_cParts.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
        pcNode->m_pcItem->m_cList.Draw(piDevice, 0);
    D3DMATRIX sWorld;
    CDxMesh::ToD3DMatrix(&sWorld, m_pcObj->GetWorldMatrix());
    piDevice->SetTransform(D3DTRANSFORMSTATE_WORLD, &sWorld);
    m_cPoster.Draw(piDevice, 0);
}

// FUNCTION: 0x5229a0 ?GetItemAt@?$CLinkIDList@VCGfxMesh@@I@@QAEPAVCGfxMesh@@I@Z
// FUNCTION: 0x522a00 ?Add@?$CVarArray@USShield@CDxCapShipMesh@@@@QAEIIPBUSShield@CDxCapShipMesh@@@Z

// emitted here from headers
// FUNCTION: 0x43a120 ??1CDxFVFBlock@@QAE@XZ
// FUNCTION: 0x441f50 ??1?$CIndexList@USBlock@CDxFVFBlock@@@@QAE@XZ
