#line 2 "D:\\dv\\aoa\\src\\AoAClientCode\\AoA_Gfx.cpp"
// D:\dv\aoa\src\AoAClientCode\AoA_Gfx.cpp (0x43a0e0-0x443cbf): the
// 3D view of the game, its marks, texts and head-up display.
#include "Str.hpp"
#include "WinTypes.hpp"
#include "Timer.hpp"
#include "AoAScene.h"
#include "AoAAssert.hpp"
#include "AoAGame.h"
#include "DxGunHeatDisplay.hpp"
#include "DxGunshot.hpp"
#include "DxShotHit.hpp"
#include "DxStarBkg.hpp"
#include "DxTgtIcon.hpp"
#include "DxBillboard.hpp"
#include "DxTrails.hpp"
#include "DxObj.hpp"
#include "DxMesh.hpp"
#include "DxLight.hpp"
#include "DxCenterAim.hpp"
#include "DxCapShipMesh.hpp"
#include "DxSmokeEmitter.hpp"
#include "DxSurface.hpp"
#include "AoA_ShipSystem.hpp"
#include "AoA_SceneObj.hpp"
#include "ResMgr.hpp"
#include "AIScript.hpp"
#include "TargetWindow.hpp"
#include "AoA_DispMgr.hpp"
#include "DataFile.hpp"
#include "DxErrorString.hpp"
#include "PlayerLoginInfo.hpp"
#include "Random.hpp"
#include <math.h>
#include <vector>

// The field of view that is moved to.
// SYNTHETIC: AOA_2_8_0 0x43a0e0
// $E
// GLOBAL: AOA_2_8_0 0x5c5030
float g_fGfxFov = 1.3089969f;               // 75 degrees
// GLOBAL: AOA_2_8_0 0x5e2f58
static float s_fTargetFOV = g_fGfxFov;
// GLOBAL: AOA_2_8_0 0x5e2f5c
static CGameShip* s_pcPicked;        // what GetPickedShip found last
// GLOBAL: AOA_2_8_0 0x5e2f60
static DWORD s_dwDrawnTex;              // the texture of the last billboard drawn
// GLOBAL: AOA_2_8_0 0x5e2f64
static bool s_bLockDrawnTex;        // s_dwDrawnTex stays as it is
// GLOBAL: AOA_2_8_0 0x5e2f6c
static bool s_bCenterDot = false;           // a dot shows the middle of the picture
// GLOBAL: AOA_2_8_0 0x5e2f6d
static bool s_bOutside = false;             // the camera is behind the ship
// SYNTHETIC: AOA_2_8_0 0x43a0f0
// $E
// SYNTHETIC: AOA_2_8_0 0x43a110
// $E
// GLOBAL: AOA_2_8_0 0x5e2eb0
static CDxFVFBlock s_cSpaceDust(0);         // the grid marks

// FUNCTION: AOA_2_8_0 0x43a1f0
// ??0SPlacedImage@@QAE@XZ
SPlacedImage::SPlacedImage()
{
    memset(this, 0, sizeof(*this));
    for (int i = 0; i < 4; i++)
        m_sMatrix.m[i][i] = 1.0f;
}

// FUNCTION: AOA_2_8_0 0x43a220
// ??1SPlacedImage@@QAE@XZ
SPlacedImage::~SPlacedImage()
{
    if (m_dwUseId && g_pcGfx)
    {
        CDxImageMgr* pcImageMgr = g_pcGfx->m_pcImageMgr;
        CDxTex* psFrame = pcImageMgr->GetTexture(uTextureID, 0);
        if (psFrame)
            psFrame->FreeUse(m_dwUseId);
    }
    uTextureID = 0;
    m_dwUseId = 0;
}

// FUNCTION: AOA_2_8_0 0x43a260
// ?MoveTo@SPlacedImage@@QAEXHH@Z
void SPlacedImage::MoveTo(int iLeft, int iTop)
{
    m_rcPlace.SetPos(iLeft, iTop);
}

// FUNCTION: AOA_2_8_0 0x43a2a0
// ??0CAOAGfx@@QAE@XZ
CAOAGfx::CAOAGfx()
    : m_cPreRenderItems(true), m_cMarkBlock(0)
{
    m_bShowTexts = true;
    m_bShowTgtIcon = true;
    m_bUnk26f1 = true;
    m_bShowReticle = true;
    m_bShowHud = true;
    m_vCamRight = CVector(1.0f, 0.0f, 0.0f);
    m_dwUnk2ccc = 0;
    m_dwUnk2cd0 = 0;
    m_dwUnk2cd4 = 0;
    m_pcProjector = new CPointProjection;
    m_pcAppFont = new CGdiFont;
    m_bAllowNebulae = true;
    m_bNebulae = true;
    m_bShowStars = true;
    m_bShowGrid = true;
    m_bShowCenterSight = true;
    m_byBillboarding = true;
    m_afDepthRange[0] = 1.0f;
    m_afDepthRange[1] = 100.0f;
    m_dwPreRenderTexture = 0;
    m_dwCursorTexture = 0;
    m_dwNextItemId = 1;
    m_dwStarTexture = 0;
    m_dwReticle = 0;
    m_cArcs.SetSize(2);
    m_cArcLines.SetSize(2);
    m_pcGunHeatDisplay = new CDxGunHeatDisplay;
    m_cShipTags.SetGrowBy(32);
    m_cPreRenderItems.SetGrowBy(3);
    m_pWarning = new CDxCenterAim;
    m_pcBillboardMgr = new CDxBillboardMgr;
    m_pcBillboardMgr->Init(this);
    m_pcTgtIcon = new CDxTgtIcon;
    m_pcGunshots = new CDxGunshot;
    m_pcShotHits = new CDxShotHit;
    m_bZones = false;
    m_bShowZones = true;
    SelectImage("hud.aoa");
    SelectImage("textures.aoa");
    SelectImage("terrain.aoa");
    SelectImage("data.aoa");
    m_pcStarMap = new CStarMap;
#line 217
    AOA_ASSERT(m_pcStarMap);
    m_pcDxStarmap = new CDxStarmap;
#line 220
    AOA_ASSERT(m_pcDxStarmap);
    m_pcTrails = new CDxTrails;
    for (int i = 0; i < 3; i++)
    {
        m_acLists[i].Setup(1, 1, 0, 1);
        m_acLists[i].Enable(1);
        m_acLists[i].SetColor(0, 4, 0xd2ffffff);
    }
    m_cShieldBar.Setup(1, 1, 0, 0);
    m_cShieldBar.Enable(1);
    m_cTagTexts.SetGrowBy(5);
    m_cTimeTexts.SetGrowBy(5);
}

extern bool g_bHideMeshes;              // 0x60784c
extern CLogFile g_cReportLog;           // 0x5e41c8
extern CResMgr g_cResMgr;               // 0x5e4200
extern const float g_fPi;               // 0x59f0b8
#define SIGHT_ANGLE 0.5934119f          // 34 degrees; the exe has the value rounded to float

#define SAFE_DELETE(p) { if (p) { delete (p); (p) = NULL; } }

// FUNCTION: AOA_2_8_0 0x43aa10
// ??1CAOAGfx@@UAE@XZ
CAOAGfx::~CAOAGfx()
{
    m_cPreRenderZBuffer.Free();
    SAFE_DELETE(m_pcTrails);
    SAFE_DELETE(m_pcAppFont);
    SAFE_DELETE(m_pcProjector);
    SAFE_DELETE(m_pcDxStarmap);
    SAFE_DELETE(m_pcStarMap);
    SAFE_DELETE(m_pcShotHits);
    SAFE_DELETE(m_pcGunshots);
    SAFE_DELETE(m_pcTgtIcon);
    SAFE_DELETE(m_pcBillboardMgr);
    SAFE_DELETE(m_pWarning);
    SAFE_DELETE(m_pcGunHeatDisplay);
}

// FUNCTION: AOA_2_8_0 0x43ae80
// ?ResetSurfaces@CAOAGfx@@UAEXXZ
void CAOAGfx::ResetSurfaces()
{
    CDx7Api::ResetSurfaces();
    if (m_bActive)
    {
        m_cPreRenderZBuffer.Reset(0, 0);
        m_pcBillboardMgr->Restore();
    }
}

#line 1795
// Out-of-line copies of inline and template code that the linker kept
// from this obj (or from an earlier obj with the same code):
// TEMPLATE: AOA_2_8_0 0x441fb0
// ?Add@?$CVarArray@VCGfxZone@@@@QAEIIPBVCGfxZone@@@Z
// FUNCTION: AOA_2_8_0 0x442490
// ??4CGfxBox@@QAEAAV0@ABV0@@Z
// FUNCTION: AOA_2_8_0 0x443950
// ??4CDxRoundBox@@QAEAAV0@ABV0@@Z
// FUNCTION: AOA_2_8_0 0x4433c0
// ??0CGfxZone@@QAE@XZ
// FUNCTION: AOA_2_8_0 0x443420
// ??1CGfxZone@@QAE@XZ
// SYNTHETIC: AOA_2_8_0 0x443360
// ??_ECGfxZone@@QAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x443830
// ??1CGfxSpline@@QAE@XZ
// SYNTHETIC: AOA_2_8_0 0x443860
// ??_ECGfxList@@QAEPAXI@Z
// SYNTHETIC: AOA_2_8_0 0x4435c0
// ??_GCLifeLinker@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x4435e0
// ??1CLifeLinker@@UAE@XZ
// FUNCTION: AOA_2_8_0 0x4438c0
// ??1CDxWaveCube@@QAE@XZ
// TEMPLATE: AOA_2_8_0 0x441ab0
// ??1?$vector@GV?$allocator@G@std@@@std@@QAE@XZ
// TEMPLATE: AOA_2_8_0 0x442a90
// ?Remove@?$CVarArray@VCGfxSpline@@@@QAEXJJ@Z
// TEMPLATE: AOA_2_8_0 0x442c50
// ?Add@?$CVarArray@VCGfxSpline@@@@QAEIIPBVCGfxSpline@@@Z
// TEMPLATE: AOA_2_8_0 0x4439b0
// ?Add@?$CVarArray@USSystemHit@@@@QAEIIPBUSSystemHit@@@Z
// TEMPLATE: AOA_2_8_0 0x441900
// ?AddNode@?$CLinkIDList@VCGfxLinkItem@@I@@QAEPAV?$CLinkIDNode@VCGfxLinkItem@@I@@XZ
// SYNTHETIC: AOA_2_8_0 0x441ae0
// ??_G?$CLinkIDNode@VCGfxLinkItem@@I@@UAEPAXI@Z
// VTABLE: AOA_2_8_0 0x5953e4
// class CLinkIDNode<CGfxLinkItem, unsigned int>
// TEMPLATE: AOA_2_8_0 0x442660
// ?Add@?$CVarArray@USPlacedImage@@@@QAEIIPBUSPlacedImage@@@Z
// TEMPLATE: AOA_2_8_0 0x4428f0
// ?Add@?$CVarArray@USShipNameTag@@@@QAEIIPBUSShipNameTag@@@Z

// FUNCTION: AOA_2_8_0 0x43aeb0
// ?AddShip@CAOAGfx@@QAEXPAVCGameShip@@@Z
void CAOAGfx::AddShip(CGameShip* pcShip)
{
    if (pcShip == NULL)
        return;
    CLinkIDNode<CGfxLinkItem, unsigned int>* pcNode;
    for (pcNode = m_cShipMarks.m_pcFirstNode; pcNode != NULL; pcNode = pcNode->m_pcNext)
    {
        if (pcNode->m_pcItem->m_pcShip == pcShip)
            return;
    }
    pcNode = m_cShipMarks.AddNode();
#line 314
    AOA_ASSERT(pcNode);
    pcNode->SetNodeID(pcShip->m_dwNetId);
    CGfxLinkItem* pcItem = pcNode->m_pcItem;
    pcItem->m_pcShip = pcShip;

    if (FindShipTag(pcShip->m_dwNetId) >= 0)
        return;
    SShipNameTag* pcTag = &m_cShipTags.m_pacList[m_cShipTags.AddNew(1)];
    pcTag->SetItem(pcItem);
    pcTag->SetShipId(pcShip->m_dwNetId);
    if (m_bActive)
    {
        if (pcShip->IsPlayer())
        {
            CDxTextMgr* pcTextMgr = m_pTextMgr;
            pcTag->SetText(pcTextMgr->FindText(pcShip->m_szName, 2));
        }
        else
            pcTag->SetText(0);
        pcTag->ClearOtherTexts();
    }
}

// FUNCTION: AOA_2_8_0 0x43afe0
// ?SetupShip@CAOAGfx@@QAEXPAVCGameShip@@_N@Z
void CAOAGfx::SetupShip(CGameShip* pcShip, bool bSelf)
{
    if (bSelf)
    {
        m_pcGunHeatDisplay->SetSystems(pcShip->m_pcSceneObj);
        return;
    }
    bool bScripted = g_pcWorld->m_pcAllies->FindParams(pcShip) && !pcShip->m_bMissile;
    bool bSelfShip = pcShip->m_bPlayer;
    if (!pcShip->m_bMissile && pcShip->m_pLabel && (pcShip->IsPlayer() || bScripted || bSelfShip))
    {
        m_pcTrails->Release(pcShip);
        int iTrails = 0;
        for (CLinkIDNode<CGfxDummy, unsigned int>* pcNode = pcShip->m_pLabel->m_cDummies.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
        {
            CGfxDummy* pcAttachment = pcNode->GetItem();
            if (pcAttachment->m_cName.CompareWild("trail", false))
            {
                m_pcTrails->Add(pcShip, false, (const CVector&)pcNode->m_pcItem->m_cNode.m_cFrame.m_vPos);
                iTrails++;
            }
        }
        if (iTrails <= 0)
            m_pcTrails->Add(pcShip, false, CVector(0.0f, 0.0f, 0.0f));
    }
    else if (pcShip->m_bMissile && !pcShip->m_bHidden)
        m_pcTrails->Add(pcShip, false, CVector(0.0f, 0.0f, pcShip->m_pLabel->m_cBox.m_vMin.z));
}

// FUNCTION: AOA_2_8_0 0x43b140
// ?UpdateShipName@CAOAGfx@@QAEXPAVCGameShip@@@Z
void CAOAGfx::UpdateShipName(CGameShip* pcShip)
{
    if (!m_bActive || pcShip == NULL)
        return;
    for (int i = 0; i < (int)m_cShipTags.m_uCount; i++)
    {
        SShipNameTag* pcTag = &m_cShipTags.m_pacList[i];
        if (pcTag->m_dwShipId == pcShip->m_dwNetId)
        {
            if (pcShip->IsPlayer())
                pcTag->m_dwTextId = m_pTextMgr->FindText(pcShip->m_szName, 2);
            return;
        }
    }
}

// FUNCTION: AOA_2_8_0 0x43b1b0
// ?RemoveShip@CAOAGfx@@QAEXPAVCGameShip@@@Z
void CAOAGfx::RemoveShip(CGameShip* pcShip)
{
    if (pcShip == NULL)
        return;
    CDxTextMgr* pcTextMgr = m_pTextMgr;
    for (int i = 0; i < (int)m_cShipTags.m_uCount; i++)
    {
        if (m_cShipTags.GetList()[i].m_dwShipId == pcShip->m_dwNetId)
        {
            SShipNameTag* pcTag = &m_cShipTags[i];
            if (pcTag->m_dwTextId)
                pcTextMgr->RemoveText(pcTag->m_dwTextId);
            if (pcTag->m_dwTextId3)
                pcTextMgr->RemoveText(pcTag->m_dwTextId3);
            if (pcTag->m_dwTextId2)
                pcTextMgr->RemoveText(pcTag->m_dwTextId2);
            m_cShipTags.Remove(i, i);
            break;
        }
    }

    unsigned int uId = pcShip->m_dwNetId;
    CLinkIDNode<CGfxLinkItem, unsigned int>* pcNode;
    for (pcNode = m_cShipMarks.m_pcFirstNode; pcNode != NULL; pcNode = pcNode->m_pcNext)
    {
        if (pcNode->m_cID == uId)
            break;
    }
    if (pcNode)
    {
        delete pcNode;
        if (pcShip->m_bMissile)
            m_pcTrails->Release(pcShip);
    }
}

// FUNCTION: AOA_2_8_0 0x43b350
// ?SetAlwaysShown@CAOAGfx@@QAEXPAVCGameShip@@_N@Z
void CAOAGfx::SetAlwaysShown(CGameShip* pcShip, bool bOn)
{
    unsigned int uId = pcShip->m_dwNetId;
    CLinkIDNode<CGfxLinkItem, unsigned int>* pcNode;
    for (pcNode = m_cShipMarks.m_pcFirstNode; pcNode != NULL; pcNode = pcNode->m_pcNext)
    {
        if (pcNode->m_cID == uId)
            break;
    }
    if (pcNode && pcNode->m_pcItem)
        pcNode->m_pcItem->m_bAlwaysShown = bOn;
}

extern class CTimer* g_pcTime;           // 0x5e350c

// a mix of two colours; the amounts add up to 255
inline BYTE BlendByte(unsigned int uColor, unsigned int uAmount, unsigned int uOther, unsigned int uOtherAmount)
{
    return (BYTE)((uColor * uAmount + uOther * uOtherAmount + 128) / 255);
}

// the way a frame faces, one long
inline void GetAhead(const CFrame* pcFrame, CVector* pvAhead)
{
    pvAhead->Set(pcFrame->m_vDir.x, pcFrame->m_vDir.y, pcFrame->m_vDir.z);
    pvAhead->NormalizeLen();
}

inline CTerrainObjectHandler* GetShips(CAOAWorld* pcGame) { return pcGame->m_pShips; }
inline bool IsInView(CGfxObj* pcGfxObj) { return pcGfxObj->m_bInView; }

inline CVector GetDiff(const CVector& rvA, const CVector& rvB)
{
    CVector vDiff;
    vDiff.x = rvA.x - rvB.x;
    vDiff.y = rvA.y - rvB.y;
    vDiff.z = rvA.z - rvB.z;
    return vDiff;
}

#line 1692
// FUNCTION: AOA_2_8_0 0x43b390
// ?DrawArena@CAOAGfx@@QAEXPAVCAOATarget@@PAUSView@CDx7Api@@@Z
void CAOAGfx::DrawArena(CAOATarget* pcArena, CDx7Api::SView* pView)
{
    if (!IsActive())
        return;
    m_cMarkPoints.Remove(-1, -1);
    m_afDepthRange[0] = 100000000.0f;
    m_afDepthRange[1] = 0.0f;
    CPlayer* pcSelf = g_pcWorld->GetSelf();
    if (!g_pcWorld->GetSelf()->m_pLabel)
        return;
    CFrame* pcFrame = g_pcWorld->GetSelf()->m_pLabel->m_cNode.GetMatrix();
    CVector vAhead;
    GetAhead(pcFrame, &vAhead);
    int iHeight = m_uHeight;
    int iWidth = m_uWidth;
    POINT ptMid;
    ptMid.x = iWidth >> 1;
    ptMid.y = iHeight >> 1;
    s_bCenterDot = false;
    bool bInRange;
    CLinkIDNode<CGfxLinkItem, unsigned int>* pcNode;
    for (pcNode = m_cShipMarks.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
    {
        CGfxLinkItem* pcItem = pcNode->GetItem();
        pcItem->m_sLead.Clear();
        CGameShip* pcObject = pcItem->m_pcShip;
#line 538
        AOA_ASSERT(pcObject);
        CGfxObj* pcGfxObj = pcObject->m_pLabel;
        if (!pcGfxObj)
        {
            pcItem->m_bMarked = false;
            pcItem->m_bInView = false;
            continue;
        }
        pcItem->m_pcItem = pcGfxObj;
        if (!pcObject->m_bEnabled || pcObject->m_bHidden == true)
        {
            pcItem->m_bMarked = false;
            pcItem->m_bInView = false;
            continue;
        }

        // which window it is in
        if (pcArena->HasShip(pcObject->GetNetId()))
        {
            pcItem->m_iWindow = (char)pcArena->FindWindow(pcObject->GetNetId());
            pcItem->m_bFocus = pcArena->GetFocusShip() == pcObject;
        }
        else
        {
            pcItem->m_bFocus = false;
            if (pcItem->m_iTimeLeft > 0)
                pcItem->m_iTimeLeft -= pView->m_dwElapsed;
            if (pcItem->m_pcShip->m_bInWarningRange)
                pcItem->m_bWarned = true;
            else if (pcItem->m_bWarned)
            {
                pcItem->m_iTimeLeft = 2500;
                pcItem->m_bWarned = false;
            }
            if (pcObject->m_bMissile && pcObject->m_pcTargetShip == pcSelf)
                pcItem->m_iWindow = 3;
            else if ((pcItem->m_bWarned || pcItem->m_iTimeLeft > 0) && !pcItem->m_pcShip->m_bTerrain)
                pcItem->m_iWindow = 4;
            else
                pcItem->m_iWindow = -1;
        }

        pcItem->m_iDist = (int)pcGfxObj->m_fDist;
        int iMode = pcItem->m_pcShip->m_iWindowMode;
        bool bShown = g_cDispMgr.m_cInfos[iMode].m_bShown;
        bInRange = (unsigned int)pcItem->m_iDist >= (unsigned int)pcArena->GetSizeX() && (unsigned int)pcItem->m_iDist <= (unsigned int)pcArena->GetSizeY();
        bool bNear = (unsigned int)pcItem->m_iDist < ((unsigned int)pcArena->GetSizeY() - (unsigned int)pcArena->GetSizeX()) >> 3;
        if (!pcItem->m_bAlwaysShown && !(bInRange && (bShown || bNear)) && pcItem->m_iWindow < 0)
        {
            pcItem->m_bMarked = false;
            pcItem->m_bInView = false;
            continue;
        }

        if (pcGfxObj->m_bInView)
        {
            if (pcItem->m_iWindow >= 0)
            {
                CGfxObj* pcSelfGfx = pcSelf->m_pLabel;
                unsigned int uSpeed = pcSelf->m_pcSceneObj->Update();
                m_cPredictor.Predict(&pcItem->m_sLead, pcSelfGfx, pcItem->m_pcItem, (float)uSpeed);
            }
            if (pcGfxObj->m_bInRange)
            {
                float fRadius = pcGfxObj->m_fRadius;
                CGfxSfx* pcSfx = (CGfxSfx*)pcGfxObj->GetLinkByData(CGfxSfx::ceLinkGfxSfx);
                if (pcSfx)
                    fRadius += pcSfx->m_fLoad;
                float fTop = pcGfxObj->m_fDepth;
                fTop += fRadius;
                if (m_afDepthRange[1] < fTop)
                    m_afDepthRange[1] = fTop;
                if (pcGfxObj->m_fDepth - fRadius < m_afDepthRange[0])
                    m_afDepthRange[0] = pcGfxObj->m_fDepth - fRadius;
            }
        }

        // what to show of it
        if (pcGfxObj->m_bInView)
        {
            if (pcObject->m_iTerrainType != 1)
            {
                if (pcItem->m_iWindow < 0 && !pcObject->m_pcFlag)
                {
                    pcItem->m_bNamed = pcGfxObj->m_fEdgeDist <= 45000.0f ? 1 : pcItem->m_bAlwaysShown;
                }
                else
                {
                    pcItem->m_bNamed = true;
                }
                pcItem->m_bShowDist = pcItem->m_bNamed | pcItem->m_bAlwaysShown;
            }
            else
            {
                bool bSoon = pcGfxObj->m_fTimeToMeet >= 0.0f && pcGfxObj->m_fTimeToMeet < 30.0f;
                bInRange = pcGfxObj->m_fEdgeDist < 41000.0f || bSoon;
                pcItem->m_bNamed = pcItem->m_iWindow >= 0;
            }
            pcItem->m_bShowDist = pcItem->m_bNamed | pcItem->m_bAlwaysShown;
            if (pcGfxObj->IsDrawn())
            {
                pcItem->m_bDot = pcGfxObj->m_fEdgeDist <= 15000.0f ? false : true;
                if (pcObject->m_iTerrainType == 1)
                    pcItem->m_bNamed = true;
            }
            else if (pcObject->m_iDormant == -1)
                pcItem->m_bDot = (bInRange || pcItem->m_bAlwaysShown) ? true : false;
            else
                pcItem->m_bDot = false;
            pcItem->m_bMarked = pcItem->m_bDot | pcItem->m_bShowDist | pcItem->m_bNamed;
        }
        else
            pcItem->m_bMarked = false;
        pcItem->m_bInView = pcItem->m_bMarked || pcGfxObj->IsDrawn();
        if (pcSelf->m_bChaseTarget)
        {
            pcItem->m_bShowDist = false;
            pcItem->m_bDot = false;
        }
        if (pcItem->m_bInView)
            pcItem->m_iPoint = m_cMarkPoints.Add((CVector&)pcGfxObj->m_cNode.m_cFrame.m_vPos);

        // the sight glows when it is over the place to aim at
        if (!pcSelf->m_bChaseTarget && pcItem->m_iWindow >= 0
            && pcItem->m_sLead.m_iResult != SShotPrediction::SHOT_NONE && pcItem->m_sLead.m_iResult != SShotPrediction::SHOT_FAR)
        {
            int iX = (int)pcItem->m_sLead.m_vScreen.x - ptMid.x;
            int iY = (int)pcItem->m_sLead.m_vScreen.y - ptMid.y;
            int iDistSq = iX * iX + iY * iY;
            if (iDistSq < 255)
            {
                int iNear = 255 - iDistSq;
                s_bCenterDot = true;
                SGfxColor sColor;
                sColor.m_ucRed = BlendByte(255, iDistSq, 246, iNear);
                sColor.m_ucGreen = BlendByte(255, iDistSq, 68, iNear);
                sColor.m_ucBlue = BlendByte(0, iDistSq, 60, iNear);
                sColor.m_ucAlpha = BlendByte(0, iDistSq, 255, iNear);
                DWORD dwColor = sColor.GetARGB();
                DWORD dwFaded = (dwColor & 0xffffff) | 0x44000000;
                m_cSight.SetColor(0, 1, dwFaded);
                m_cSight.SetColor(4, 1, dwFaded);
                m_cSight.SetColor(8, 1, dwFaded);
                m_cSight.SetColor(1, 3, dwColor);
                m_cSight.SetColor(5, 3, dwColor);
                m_cSight.SetColor(9, 3, dwColor);
            }
        }

        // keeps the list in order, the nearest first
        bool bMove = false;
        CLinkIDNode<CGfxLinkItem, unsigned int>* pcPrev;
        for (pcPrev = pcNode->m_pcPrev; pcPrev; pcPrev = pcPrev->m_pcPrev)
        {
            if ((unsigned int)pcPrev->GetItem()->m_iDist <= (unsigned int)pcItem->m_iDist)
                break;
            bMove = true;
        }
        if (bMove)
        {
            if (pcPrev)
                pcNode->MoveAfter(pcPrev);
            else
                pcNode->MoveBefore(m_cShipMarks.GetFirstNode());
        }
    }

    if (m_cMarkPoints.GetCount())
    {
        m_pcProjector->m_psK = &g_pcWorld->GetSelf()->m_sState;
        m_pcProjector->Project(m_cMarkPoints.GetList(), m_cMarkPoints.GetCount(), true);
    }

    CGameShip* pcFirst = GetShips(g_pcWorld)->m_pFirst;
    CGameShip* pcShip = pcFirst;
    while (pcShip)
    {
        CGfxObj* pcGfxObj = pcShip->m_pLabel;
        if (pcGfxObj && IsInView(pcGfxObj) && pcGfxObj->m_bInRange)
        {
            float fRadius = pcGfxObj->m_fRadius;
            float fTop = pcGfxObj->m_fDepth;
            fTop += fRadius;
            if (m_afDepthRange[1] < fTop)
                m_afDepthRange[1] = fTop;
            if (pcGfxObj->m_fDepth - fRadius < m_afDepthRange[0])
                m_afDepthRange[0] = pcGfxObj->m_fDepth - fRadius;
        }
        if (pcShip->m_pNext == pcFirst)
            break;
        pcShip = pcShip->m_pNext;
    }

    for (unsigned int i = 0; i < m_aZones.GetCount(); i++)
    {
        CGfxObj* pcSelfGfx = pcSelf->m_pLabel;
        CVector vTo = GetDiff(m_aZones[i].m_cBox.m_vCenter, (const CVector&)pcSelfGfx->m_cNode.m_cFrame.m_vPos);
        float fAhead = vTo.x * vAhead.x + vTo.y * vAhead.y + vTo.z * vAhead.z;
        float fDistSq = vTo.x * vTo.x;
        fDistSq += vTo.z * vTo.z;
        fDistSq += vTo.y * vTo.y;
        float fDist = sqrtf(fDistSq);
        float fRadius = m_aZones[i].m_cBox.m_fRadius * 1.1f;
        m_aZones[i].m_bInUse = false;
        if (fDist < 70000.0f)
        {
            float fAngle = (float)acos(fAhead / fDist);
            fAngle -= (float)asin(fRadius / fDist);
            if (fAngle <= 0.89605206f)
            {
                m_aZones[i].m_bInUse = true;
                if (fAhead - fRadius < m_afDepthRange[0])
                    m_afDepthRange[0] = fAhead - fRadius;
                if (fRadius + fAhead > m_afDepthRange[1])
                    m_afDepthRange[1] = fRadius + fAhead;
                m_aZones[i].m_bInUse = true;
            }
        }
    }

    m_afDepthRange[0] = 10.0f;
    if (m_afDepthRange[1] < 10010.0f)
        m_afDepthRange[1] = 10010.0f;
    m_pcTgtIcon->Update(&m_cShipMarks, &m_cMarkPoints);
    m_pcGunshots->Update(g_pcWorld->GetSelf(), g_pcGunShotsMgr->m_cShots.GetFirstNode(), pView);
    m_pcShotHits->Update(g_pcTime->GetNow(), &m_cShipMarks);
    DrawShipTexts(pcArena);

    CAOAWorld* pcGame = g_pcWorld;
    CPlayer* pcShown = pcGame->GetSelf();
    CStr cText;
    CSceneObj* pcSystems = pcGame->GetSelf()->m_pcSceneObj;
    if (!pcSystems)
        return;
    if (pcSelf->m_bChaseTarget)
    {
        CStr cSpectating(64, CStr::CLEAR_BUFFER);
        cSpectating.Format("Spectating %s", pcSelf->m_pTarget ? pcSelf->m_pTarget->m_szName : "none");
        GetTextMgr()->SetText(m_cHudTexts[2], cSpectating.m_pcStr);
    }
    else
        m_pTextMgr->SetText(m_cHudTexts[2], pcSystems->GetTypeName());

    // the shields, from green to red
    m_cColor.m_ucBlue = 0;
    CShipSystem* pcShield = pcShown->m_pcSceneObj->FindByName("Shield");
    float fHalf = pcShield ? pcShield->m_fMax : 100.0f;
    float fShields = (float)pcShown->GetShields();
    m_cColor.m_ucAlpha = 255;
    fHalf *= 0.5f;
    if (fShields >= fHalf)
    {
        fShields -= fHalf;
        m_cColor.m_ucGreen = (BYTE)(255 - (int)(fShields * 55.0f / fHalf));
        m_cColor.m_ucRed = (BYTE)(255 - (int)(fShields * 255.0f / fHalf));
    }
    else
    {
        m_cColor.m_ucRed = 255;
        m_cColor.m_ucGreen = (BYTE)(int)(fShields * 255.0f / fHalf);
    }
    pcShown->GetShields();
    cText.Format("%d", pcShown->GetShields());
    {
    POINT ptText;
    ptText.x = m_uWidth >> 1;
    ptText.y = m_uHeight - 18;
    m_pTextMgr->PlaceText(0, m_cHudTexts[3], cText.m_pcStr, m_cColor.GetARGB(), 0x10, &ptText, false, 2);
    }

    if (!g_pcWorld->GetSelf()->m_bChaseTarget && g_pcWorld->GetSelf()->m_bEnabled)
        m_pWarning->Update();
    m_pcGunHeatDisplay->UpdateGauges();
}

// the next text item for this frame, made if there is none left
inline DWORD CAOAGfx::NextText(int& riNext, CDxTextMgr* pcTextMgr)
{
    if (riNext >= (int)m_cTagTexts.GetCount())
    {
        DWORD sText;
        sText = pcTextMgr->CreateText(NULL, 2, false, 64);
        riNext = m_cTagTexts.Add(1, &sText);
        return m_cTagTexts[riNext++];
    }
    return m_cTagTexts[riNext++];
}

// the same with a text
inline DWORD CAOAGfx::NextText(int& riNext, CDxTextMgr* pcTextMgr, const char* pcText)
{
    DWORD dwText;
    if (riNext >= (int)m_cTagTexts.GetCount())
    {
        DWORD sText;
        sText = pcTextMgr->CreateText(pcText, 2, false, 64);
        riNext = m_cTagTexts.Add(1, &sText);
        dwText = m_cTagTexts[riNext++];
    }
    else
    {
        dwText = m_cTagTexts[riNext++];
        pcTextMgr->SetText(dwText, pcText);
    }
    return dwText;
}

// the window mode of a window slot, as CGameShip::SetWindowSlot does it
inline int SlotToMode(int iSlot)
{
    switch (iSlot)
    {
    case 0: return 1;
    case 1: return 2;
    case 2: return 3;
    case 3: return 4;
    case 4: return 5;
    default: return 0;
    }
}

inline int DistToAlpha(int iDist)
{
    if (iDist < 3000)
    {
        if (iDist > 500)
            return 255 + (500 - iDist) * 165 / 2500;
        return 255;
    }
    return 90;
}

// (as methods in AoA_Gfx.hpp these two turn 0x4813d0, 0x4b0860 and 0x4ed550)
inline CGameShip* GetShip(CGfxLinkItem* pcItem) { return pcItem->m_pcShip; }
inline int GetWindow(CGfxLinkItem* pcItem) { return pcItem->m_iWindow; }

#line 874
// FUNCTION: AOA_2_8_0 0x43c260
// ?DrawShipTexts@CAOAGfx@@QAEXPAVCAOATarget@@@Z
void CAOAGfx::DrawShipTexts(CAOATarget* pcArena)
{
    CTeam* pcTeam = g_pcWorld->GetSelf()->GetTeam();
    DWORD dwSelfTeam = pcTeam ? pcTeam->m_dwTag : 0;
    CStr cUnused(32);
    CLinkIDNode<CGfxLinkItem, unsigned int>* pcNode;
    for (pcNode = m_cShipMarks.m_pcLastNode; pcNode; pcNode = pcNode->m_pcPrev)
    {
        CGfxLinkItem* pcItem = pcNode->GetItem();
        if (pcItem->m_bMarked)
        {
            if (m_cMarkPoints[pcItem->m_iPoint].z <= 0.0f)
                pcItem->m_bMarked = false;
            else if (GetShip(pcItem)->m_pLabel == NULL)
                return;
        }
    }

    m_cMarkBlock.HideAll();
    unsigned int uFlags = 0;
    CStr cText(32);
    int iText = 0;
    int iTimeText = 0;
    CDxTextMgr* pcTextMgr = m_pTextMgr;
    for (pcNode = m_cShipMarks.m_pcLastNode; pcNode; pcNode = pcNode->m_pcPrev)
    {
        CGfxLinkItem* pcItem = pcNode->GetItem();
        if (!pcItem->m_bMarked)
            continue;
        CGameShip* pcObject = pcItem->m_pcShip;
#line 979
        AOA_ASSERT(pcObject);
        CGfxObj* pcGfxObj = pcObject->m_pLabel;
#line 982
        AOA_ASSERT(pcGfxObj);
        int iHalf = (int)((pcGfxObj->m_sScreen.bottom - pcGfxObj->m_sScreen.top + 1) * 0.45454545f);
        CVector* pvPoint = &m_cMarkPoints[pcItem->m_iPoint];
        int iX = (int)pvPoint->x;
        int iY = (int)pvPoint->y;
        if (GetWindow(pcItem) >= 0)
        {
            int iWindow = pcItem->m_iWindow;
            if (iHalf < m_pcTgtIcon->m_arcMarks[iWindow].bottom - iY)
                iHalf = m_pcTgtIcon->m_arcMarks[iWindow].bottom - iY;
        }
        else if (iHalf < 7)
            iHalf = 7;
        int iDist = (int)(pcGfxObj->m_fEdgeDist / 10.0f);
        int iMode = SlotToMode(pcObject->m_iWindowSlot);
        SShipNameTag* pcTag = GetShipTag(pcObject->GetNetId());
        if (!pcTag)
            continue;
        DWORD dwRGB = g_cDispMgr.m_cInfos[iMode].m_asColors[0].m_sColor.GetARGB() & 0xffffff;
        DWORD dwColor = dwRGB;
        int iAlpha = DistToAlpha(iDist);
        dwColor |= iAlpha << 24;

        if (pcItem->m_bNamed)
        {
            DWORD dwText = pcTag->m_dwTextId;
            if (!dwText)
                dwText = NextText(iText, pcTextMgr);
            CPoint pt(iX, iY + iHalf);
            int iTextY = iY + iHalf;
            pcTextMgr->PlaceText(0, dwText, pcItem->m_pcShip->m_szName, dwColor, 0x10, &pt, false, 2);
            if (pcObject->m_pcFlag && uFlags < 5)
            {
                DWORD dwTeam = pcObject->GetTeam() ? pcObject->GetTeam()->m_dwTag : 1;
                int iSpace = ((char)(int)pcObject->m_fECMShift <= -2 && dwTeam != dwSelfTeam) ? 0 : 12;
                pcTextMgr->GetInfo(dwText);
                int iBlock = m_dwMarkRects + uFlags;
                m_cMarkBlock.Show(iBlock);
                DWORD dwFlagColor = (iAlpha << 24) | 0xeeeeee;
                m_cMarkBlock.SetColor(iBlock, dwFlagColor);
                SRect rc;
                rc.SetPosSize(iX - iSpace - 5, iTextY + 12, 10, 10);
                m_cMarkBlock.SetRect(iBlock, &rc);
                uFlags++;
                if (iSpace > 0)
                {
                    dwText = NextText(iText, pcTextMgr);
                    int iTime = pcObject->m_iCarryTime > 0 ? pcObject->m_iCarryTime : -pcObject->m_iCarryTime;
                    cText.Format("- %.1fs", iTime / 1000.0f);
                    CPoint ptTime(rc.right + 4, rc.top);
                    pcTextMgr->PlaceText(0, dwText, cText, dwFlagColor, 0x10, &ptTime, false, 0);
                }
            }
        }

        if (pcItem->m_bShowDist && iDist > 500)
        {
            if (iDist < 1200)
                cText.Format("%d", iDist);
            else
                cText.Format("%.1fk", pcGfxObj->m_fEdgeDist * 0.0001f);
            DWORD dwText = pcTag->m_dwTextId3;
            if (!dwText)
                dwText = NextText(iText, pcTextMgr, cText);
            CPoint pt(iX, iY - iHalf - 12);
            pcTextMgr->PlaceText(0, dwText, NULL, dwColor, 0x10, &pt, false, 2);
        }

        if (GetWindow(pcItem) >= 0 && pcItem->m_bShowDist)
        {
            float fTime = pcGfxObj->m_fTimeToMeet;
            if (fTime < 9999.0f && fTime >= 0.0f && (unsigned int)pcItem->m_iDist > (unsigned int)(int)pcGfxObj->m_fRadius)
            {
                if (fTime <= 9.0f)
                    cText.Format("%.1f", fTime);
                else
                    cText.Format("%d", (int)fTime);
                DWORD dwText = pcTag->m_dwTextId2;
                if (!dwText)
                {
                    if (iTimeText >= (int)m_cTimeTexts.GetCount())
                    {
                        DWORD sText;
                        sText = pcTextMgr->CreateText(cText, 3, false, 64);
                        iTimeText = m_cTimeTexts.Add(1, &sText);
                        dwText = m_cTimeTexts[iTimeText++];
                    }
                    else
                    {
                        dwText = m_cTimeTexts[iTimeText++];
                        pcTextMgr->SetText(dwText, cText);
                    }
                }
                CPoint pt(m_pcTgtIcon->m_arcMarks[pcItem->m_iWindow].right, iY - 4);
                pcTextMgr->PlaceText(0, dwText, NULL, dwColor, 0x10, &pt, true, 0);
            }
        }
    }
}

// FUNCTION: AOA_2_8_0 0x43cbe0
// ?ExtendRange@CAOAGfx@@QAEXMM@Z
void CAOAGfx::ExtendRange(float fNear, float fFar)
{
    if (fNear == 0.0f && fFar == 0.0f)
        return;
    if (m_afDepthRange[0] > fNear)
        m_afDepthRange[0] = fNear;
    if (m_afDepthRange[1] < fFar)
        m_afDepthRange[1] = fFar;
    if (m_afDepthRange[0] <= 0.0f || m_afDepthRange[0] >= 100000000.0f)
        m_afDepthRange[0] = 10.0f;
    if (m_afDepthRange[1] < 10010.0f)
        m_afDepthRange[1] = 10010.0f;
}

// FUNCTION: AOA_2_8_0 0x43cc90
// ?Shutdown@CAOAGfx@@UAEXXZ
void CAOAGfx::Shutdown()
{
    if (g_pcGunShotsMgr)
        g_pcGunShotsMgr->ClearNotify(m_pcShotHits);
}

// Template instantiations emitted in this obj:
// TEMPLATE: AOA_2_8_0 0x443080
// ?Add@?$CVarArray@VCGfxList@@@@QAEIIPBVCGfxList@@@Z
// CVarArray<4-byte POD>::Remove. The linker folds every such instance into this one.
// TEMPLATE: AOA_2_8_0 0x41ea50
// ?Remove@?$CVarArray@K@@QAEXJJ@Z
// CLinkIDList::RemoveAll (the same code for every item type, so the linker folds them all here).
// TEMPLATE: AOA_2_8_0 0x5293c0
// ?RemoveAll@?$CLinkIDList@VCGfxLinkItem@@I@@QAEXXZ

static inline void SetLightColor(CRGB_f& rsColor, float fGrey)
{
    rsColor.r = fGrey;
    rsColor.g = fGrey;
    rsColor.b = fGrey;
}

// a text item that is drawn with its layer (placeholder name)
static inline DWORD CreateLayeredText(CDxTextMgr* pcTextMgr, const char* pcText, int iFont, int iWidth)
{
    return pcTextMgr->CreateText(pcText, iFont, true, iWidth);
}
// The whole of a surface area as the view, and an area made smaller on all sides (placeholder names).
inline void SetView(D3DVIEWPORT7& rsView, int iX, int iY, int iHeight, int iWidth)
{
    rsView.dwX = iX;
    rsView.dwY = iY;
    rsView.dwWidth = iWidth;
    rsView.dwHeight = iHeight;
    rsView.dvMinZ = 0.0f;
    rsView.dvMaxZ = 1.0f;
}

#line 279
// Makes everything that needs the 3D device (original log name: On3dGfxInitialized).
// FUNCTION: AOA_2_8_0 0x43ccc0
// ?On3dGfxInitialized@CAOAGfx@@UAEXXZ
void CAOAGfx::On3dGfxInitialized()
{
    g_cReportLog.Printf("Entering On3dGfxInitialized()");
    g_cLog.Printf("D3d Init");
    CDx7Api::On3dGfxInitialized();
    g_bHideMeshes = true;
    CDx3DSurface* pc3DSurface = &m_c3DSurface;
    pc3DSurface->SetProjection(g_fGfxFov, 10.0f, 65000.0f, false);
    CDxRenderStates& rcRenderStates = m_c3DSurface.m_cRenderStates;
    m_pcTgtIcon->SetTarget(pc3DSurface);
    m_pcGunshots->SetTarget(pc3DSurface);
    m_pcShotHits->SetTarget(pc3DSurface);
    g_pcGunShotsMgr->SetNotify(m_pcShotHits);
    m_cPredictor.SetView((float)(int)GetWidth(), (float)(int)GetHeight(), pc3DSurface->GetViewDist());
    m_cDustView.SetViewDist(pc3DSurface->GetViewDist());
    m_pcProjector->SetViewDist(pc3DSurface->GetViewDist());
    m_pcStarMap->SetViewDist(pc3DSurface->GetViewDist());
    m_pcTrails->LoadTexture();
    rcRenderStates.SetDefault(D3DRENDERSTATE_AMBIENT, 0xff4f4f4f);

    CDxLight* pcLight = m_pcLightMgr->Add("SceneLight 1");
    pcLight->m_dwLightType = 2;
    pcLight->SetPos(0.0f, 0.0f, 0.0f);
    pcLight->m_sData.m_vTarget = CVector(-45.0f, 45.0f, -45.0f);
    SetLightColor(pcLight->m_cColor, 0.9f);
    pcLight->Apply();

    pcLight = m_pcLightMgr->Add("SceneLight 2");
    pcLight->m_dwLightType = 2;
    pcLight->SetPos(0.0f, 0.0f, 0.0f);
    pcLight->m_sData.m_vTarget = CVector(45.0f, -45.0f, 45.0f);
    SetLightColor(pcLight->m_cColor, 0.9f);
    pcLight->Apply();

    pcLight = m_pcLightMgr->Add("Self Spotlight");
    m_dwLight = pcLight->GetIndex();
    pcLight->m_dwLightType = 1;
    pcLight->SetPos(0.0f, 0.0f, 0.0f);
    pcLight->m_sData.m_vTarget = CVector(0.0f, 0.0f, 1.0f);
    SetLightColor(pcLight->m_cColor, 0.34f);
    pcLight->m_sData.m_fInner = g_fPi / 7.0f;
    float fOuter = g_fPi / 5.0f;
    pcLight->m_sData.m_fRange = 1200.0f;
    pcLight->m_sFade.m_fFalloff = 0.2f;
    pcLight->m_sFade.m_fConstant = 0.3f;
    pcLight->m_sFade.m_fLinear = 0.3f;
    pcLight->m_sFade.m_fSquare = 0.3f;
    pcLight->m_sData.m_fOuter = fOuter;
    pcLight->Apply();

    float fCenterX = (float)(int)(m_uWidth >> 1);
    float fCenterY = (float)(int)(m_uHeight >> 1);
    CGfxSpline* pcCurve = &m_cArcs.m_pacList[0];
    pcCurve->SetArc(fCenterX, fCenterY, 150.0f, 450.0f, 11);
    CVarArray<CVector>* pcPoints = pcCurve->Build();
    unsigned int uPoints = pcPoints->GetCount();
    CGfxList& rcLine = m_cArcLines.m_pacList[0];
    rcLine.SetupLines(false, true);
    rcLine.AddVertices(uPoints, false);
    rcLine.SetVertices(0, uPoints, pcPoints->m_pacList);
    unsigned int uIndices = uPoints * 2 - 2;
    WORD* pwIndex = rcLine.AddIndices(uIndices, false);
    for (WORD w = 0; w < uIndices; w++)
        *pwIndex++ = (w >> 1) + w % 2;
    rcLine.SetAllColors(SGfxColor(50, 50, 50, 120));

    g_cLog.Printf("Initializing Test FVF RHW object with 3d redner texture.");
    m_cPreRenderZBuffer.SetZBuffer(g_cDxSettings.m_sMaxTexSize.lx, g_cDxSettings.m_sMaxTexSize.ly, 16);
    if (!m_cPreRenderZBuffer.Allocate(1, false, false) || !m_cPreRenderZBuffer.IsVideoMemory(-1))
    {
        g_cReportLog.Printf("Unable to create texture z-buffer");
        m_cPreRenderZBuffer.Free();
    }
    ClearPicture(false);
    m_fUnk2ae8 = (float)((800 - (int)m_uWidth) * 100) / (int)m_uWidth;

    m_cMarkColors.SetGrowBy(1);
    m_cMarkColors.SetSize(256);
    for (unsigned int uShade = 0; uShade < 256; uShade++)
    {
        SGfxColor sColor;
        sColor.m_ucRed = (BYTE)(uShade * 189 / 255);
        sColor.m_ucGreen = (BYTE)(uShade * 213 / 255);
        sColor.m_ucBlue = (BYTE)(uShade * 173 / 255);
        if (uShade < 40)
            sColor.m_ucAlpha = (BYTE)(uShade * 180 / 40);
        else if (uShade > 225)
            sColor.m_ucAlpha = (BYTE)(180 - (uShade - 225) * 180 / 30);
        else
            sColor.m_ucAlpha = 180;
        m_cMarkColors.m_pacList[uShade] = sColor.GetARGB();
    }

    m_pcAppFont->SetSurface(&m_cPrimary);
    m_pcAppFont->Create("Verdana", 9, 0);
    m_pWarning->Setup(pc3DSurface);
#line 1336
    AOA_ASSERT(m_pcAppFont);
    m_cDustView.SetWidth(m_rcClip.GetWidth());
    m_cDustView.SetHeight(m_rcClip.GetHeight());
    m_cDustView.SetInterval(1600);
    m_cDustView.SetGranularity(10);
    m_cDustView.SetView(g_pcWorld->GetSelf()->GetState());
    s_cSpaceDust.Setup(false, true, false, 1);
    int iBlock = s_cSpaceDust.Add3DRects(m_cDustView.GetMaxPoints());
    unsigned int n;
    for (n = 0; n < m_cDustView.GetMaxPoints(); n++)
        s_cSpaceDust.SetTex(iBlock + n, (const float*)&SFVFUV(0.0f, 0.0f), (const float*)&SFVFUV(1.0f, 1.0f));
    for (n = 0; n < 256; n++)
    {
        float fSize = n * 6.0f;
        fSize /= 256.0f;
        fSize += 2.0f;
        m_sMarkSides.m_avRight[n].Set(fSize, 0.0f, 0.0f);
        m_sMarkSides.m_avUp[n].Set(0.0f, fSize, 0.0f);
    }
    m_dwStarTexture = m_pcImageMgr->Load("spikestar.tga", false, 0, 0);

    m_pcProjector->SetSize(pc3DSurface->m_pTarget->GetSurfWidth(), pc3DSurface->m_pTarget->GetSurfHeight());
    m_pcProjector->SetViewer(g_pcWorld->GetSelf()->GetState());
    m_pcStarMap->SetSize(m_rcClip.GetWidth(), m_rcClip.GetHeight());
    m_pcStarMap->SetViewer(g_pcWorld->GetSelf()->GetState());
    m_pcStarMap->MakeStars();
    m_pcDxStarmap->SetTarget(pc3DSurface);
    m_pcDxStarmap->SetStars(m_pcStarMap->m_cStars);

    CGfxObj* pcGfxObj = (CGfxObj*)g_cResMgr.Load(g_pcWorld->m_cBackground.Str());
    g_cLog.Printf("CAOAGfx::On3dGfxInitialized Loading [%s]", g_pcWorld->m_cBackground.Str());
#line 1380
    AOA_ASSERT(pcGfxObj);
    CDxObj* pcDxObj = m_pcObjMgr->Add("DxSpaceBkgd");
#line 1382
    AOA_ASSERT(pcDxObj);
    pcDxObj->SetGfxObj(pcGfxObj);
    pcDxObj->Show(false);
    pcDxObj->m_bCheckDrawn = false;

    m_dwCursorTexture = m_pcImageMgr->Load("Cursor1.tga", false, 0, 0);
    CDxTex* pcTexture = m_pcImageMgr->GetTexture(m_dwCursorTexture, NULL);
#line 1389
    AOA_ASSERT(pcTexture);
    CDxSurface* pcCursorSurface = pcTexture->m_pcSurface;
#line 1391
    AOA_ASSERT(pcCursorSurface);
    pcCursorSurface->SetTransparencyColor(0, 0, -1);
    m_cCursorQuad.Setup(true, false, false, 1);
    m_cCursorQuad.Enable(true);
    m_rcCursor.SetPosSize(0, 0, 8, 11);
    m_cCursorQuad.SetTexRect(0, 0, &m_rcCursor, (float)(int)pcCursorSurface->m_dwSurfWidth, (float)(int)pcCursorSurface->m_dwSurfHeight);

    DxLog(this, "Min Tex Size [%d %d] Max [%d %d]", pc3DSurface->m_sCaps.dwMinTextureWidth, pc3DSurface->m_sCaps.dwMinTextureHeight,
        pc3DSurface->m_sCaps.dwMaxTextureWidth, pc3DSurface->m_sCaps.dwMaxTextureHeight);
    g_cLog.Printf("Setting Texture Params.");
    m_c3DSurface.m_cStageStates.Set(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
    m_c3DSurface.m_cRenderStates.Set(D3DRENDERSTATE_DITHERENABLE, TRUE);
    m_c3DSurface.m_cRenderStates.Set(D3DRENDERSTATE_SPECULARENABLE, FALSE);
    if (!m_bAllowNebulae)
        m_bNebulae = false;

    m_cHudTexts.SetSize(4);
    m_cHudTexts[0] = CreateLayeredText(m_pTextMgr, "199", 1, 0);
    m_cHudTexts[1] = CreateLayeredText(m_pTextMgr, "Fps", 1, 0);
    {
        CPoint ptFps(22, m_uHeight - 12);
        m_pTextMgr->PlaceText(0, m_cHudTexts[1], NULL, 0xffffff00, 12, &ptFps, true, 2);
    }
    m_cHudTexts[2] = CreateLayeredText(m_pTextMgr, "Ship Name", 0, 128);
    {
        CPoint ptName(m_uWidth - 10, m_uHeight - 16);
        m_pTextMgr->PlaceText(0, m_cHudTexts[2], NULL, 0xffffff00, 18, &ptName, true, 1);
    }
    m_cHudTexts[3] = CreateLayeredText(m_pTextMgr, "Shield", 0, 0);

    CDxTextMgr* pcTextMgr = m_pTextMgr;
    for (n = 0; n < m_cShipTags.GetCount(); n++)
    {
        SShipNameTag* pcTag = &m_cShipTags[n];
        if (pcTag->m_pcItem)
        {
            if (pcTag->m_pcItem->m_pcShip->IsPlayer())
                pcTag->SetText(pcTextMgr->FindText(pcTag->m_pcItem->m_pcShip->m_szName, 2));
            else
                pcTag->SetText(0);
            pcTag->ClearOtherTexts();
        }
    }

    m_cMarkBlock.Setup(true, true, false, 1);
    m_uIconsTextureID = m_pcImageMgr->Load("iconsh1.tga", false, 0, 0);
#line 1474
    AOA_ASSERT(m_uIconsTextureID);
    CDxTex* pcIconImg = m_pcImageMgr->GetTexture(m_uIconsTextureID, NULL);
#line 1477
    AOA_ASSERT(pcIconImg);
    CSize sTex(pcIconImg->m_pcSurface->m_dwSurfWidth, pcIconImg->m_pcSurface->m_dwSurfHeight);
    SRect rcIcon;
    rcIcon.SetPosSize(0, 0, 16, 16);
    m_dwMarkRects = m_cMarkBlock.AddRects(5, 0);
    for (n = 0; n < 5; n++)
        m_cMarkBlock.SetTex(m_dwMarkRects + n, &rcIcon, sTex.cx, sTex.cy);
    m_cMarkBlock.HideAll();

    // the sight: an arrow above the middle, and one at each side turned towards it
    {
        int iX = m_uWidth >> 1;
        int iY = m_uHeight >> 1;
        SRect rc(iX - 19, iY - 45, iX + 19, iY - 34);
        m_cSight.Setup(true, true, false, 0);
        m_cSight.AddVertices(4, false);
        WORD* pw = m_cSight.AddIndices(6, false);
        *pw++ = 0;
        *pw++ = 1;
        *pw++ = 2;
        *pw++ = 0;
        *pw++ = 2;
        *pw++ = 3;
        float fX = (float)iX;
        m_cSight.SetVertexRHW(0, fX, (float)rc.bottom, 0.0f, 1.0f);
        float fTop = (float)rc.top;
        m_cSight.SetVertexRHW(1, (float)rc.left, fTop, 0.0f, 1.0f);
        m_cSight.SetVertexRHW(2, fX, fTop - 2.0f, 0.0f, 1.0f);
        m_cSight.SetVertexRHW(3, (float)rc.right, fTop, 0.0f, 1.0f);
        m_cSight.SetColor(0, 1, SGfxColor(246, 68, 60, 51).GetARGB());
        m_cSight.SetColor(1, 3, SGfxColor(246, 68, 60, 180).GetARGB());

        float fSideX = fX + 63.0f;
        float fSideY = iY + 13.0f;
        float fHalf = (float)rc.GetWidth();
        fHalf *= 0.5f;
        fHalf *= 0.8f;
        float fLength = rc.GetHeight() * 0.9f;
        float fSin = (float)sin(SIGHT_ANGLE);
        float fHalfSin = fSin * fHalf;
        float fCos = (float)cos(SIGHT_ANGLE);
        float fHalfCos = fCos * fHalf;
        float fLenX = fCos * fLength;
        float fLenY = fSin * fLength;
        WORD wFirst = m_cSight.AddVertices(4, true);
        pw = m_cSight.AddIndices(6, true);
        *pw++ = wFirst;
        *pw++ = wFirst + 1;
        *pw++ = wFirst + 2;
        *pw++ = wFirst;
        *pw++ = wFirst + 2;
        *pw++ = wFirst + 3;
        m_cSight.SetVertexRHW(wFirst, fSideX, fSideY, 0.0f, 1.0f);
        float fY = fLenY + fSideY;
        float fY1 = fY - fHalfCos;
        m_cSight.SetVertexRHW(wFirst + 1, fLenX + fHalfSin + fSideX, fY1, 0.0f, 1.0f);
        float fY2 = fY + 1.0f;
        float fEndX = fLenX + fSideX;
        m_cSight.SetVertexRHW(wFirst + 2, fEndX + 1.0f, fY2, 0.0f, 1.0f);
        float fY3 = fLenY + fHalfCos + fSideY;
        m_cSight.SetVertexRHW(wFirst + 3, fEndX - fHalfSin, fY3, 0.0f, 1.0f);
        m_cSight.SetColor(wFirst, 1, SGfxColor(246, 68, 60, 51).GetARGB());
        m_cSight.SetColor(wFirst + 1, 3, SGfxColor(246, 68, 60, 180).GetARGB());

        wFirst = m_cSight.AddVertices(4, true);
        pw = m_cSight.AddIndices(6, true);
        fSideX = fX - 63.0f;
        *pw++ = wFirst;
        *pw++ = wFirst + 3;
        *pw++ = wFirst + 2;
        *pw++ = wFirst;
        *pw++ = wFirst + 2;
        *pw++ = wFirst + 1;
        m_cSight.SetVertexRHW(wFirst, fSideX, fSideY, 0.0f, 1.0f);
        float fEndW = fSideX - fLenX;
        m_cSight.SetVertexRHW(wFirst + 1, fEndW - fHalfSin, fY1, 0.0f, 1.0f);
        m_cSight.SetVertexRHW(wFirst + 2, fEndW - 1.0f, fY2, 0.0f, 1.0f);
        m_cSight.SetVertexRHW(wFirst + 3, fEndW + fHalfSin, fY3, 0.0f, 1.0f);
        m_cSight.SetColor(wFirst, 1, SGfxColor(246, 68, 60, 51).GetARGB());
        m_cSight.SetColor(wFirst + 1, 3, SGfxColor(246, 68, 60, 180).GetARGB());
    }

    m_cPicture.Setup(true, true, false, 3);
    m_cPicture.Enable(false);
    SRect rcPicture;
    rcPicture.SetPosSize(m_uWidth - 266, 100, 256, 256);
    m_cPicture.SetPosition(0, &rcPicture, 0.0f, 1.0f);
    m_cPicture.SetTexCoords(0, 0, (const float*)&SFVFUV(0.0f, 0.0f), (const float*)&SFVFUV(1.0f, 1.0f));
    m_cPicture.SetAllColors(SGfxColor(255, 255, 255, 255));

    m_cCrossHair.Setup(true, true, false, 0);
    CGfxObj* pcCrossHair = (CGfxObj*)g_cResMgr.Load("crosshair1");
    if (pcCrossHair)
    {
        unsigned int u;
        CGfxMesh* pcMesh = pcCrossHair->FindMesh("Center");
        if (pcMesh)
        {
            unsigned int uVertices = pcMesh->m_cVertices.GetCount();
            WORD wFirst = m_cCrossHair.AddVertices(uVertices, true);
            WORD* pw = m_cCrossHair.AddIndices(pcMesh->m_cFaces.GetCount() * 3, true);
            float* pf = m_cCrossHair.GetVertex(wFirst);
            int iSkip = m_cCrossHair.GetStride() - 4;
            float fX = (float)(int)(m_uWidth >> 1);
            float fY = (float)(int)(m_uHeight >> 1);
            for (u = 0; u < uVertices; u++, pf += iSkip)
            {
                *pf++ = pcMesh->m_cVertices.m_pacList[u].m_vPos.x * 2.5f + fX;
                *pf++ = fY - pcMesh->m_cVertices.m_pacList[u].m_vPos.z * 2.5f;
                *pf++ = 0.0f;
                *pf++ = 1.0f;
            }
            for (u = 0; u < pcMesh->m_cFaces.GetCount(); u++)
            {
                *pw++ = pcMesh->m_cFaces.m_pacList[u].m_awVertex[0] + wFirst;
                *pw++ = pcMesh->m_cFaces.m_pacList[u].m_awVertex[1] + wFirst;
                *pw++ = pcMesh->m_cFaces.m_pacList[u].m_awVertex[2] + wFirst;
            }
            m_cCrossHair.SetColor(wFirst, uVertices >> 1, SGfxColor(47, 63, 95, 90).GetARGB());
            m_cCrossHair.SetColor(wFirst + (uVertices >> 1), uVertices >> 1, SGfxColor(124, 155, 218, 255).GetARGB());
        }
        pcMesh = pcCrossHair->FindMesh("Frame");
        if (pcMesh)
        {
            WORD wFirst = m_cCrossHair.AddVertices(pcMesh->m_cVertices.GetCount(), true);
            WORD* pw = m_cCrossHair.AddIndices(pcMesh->m_cFaces.GetCount() * 3, true);
            float* pf = m_cCrossHair.GetVertex(wFirst);
            int iSkip = m_cCrossHair.GetStride() - 4;
            float fX = (float)(int)(m_uWidth >> 1);
            float fY = (float)(int)(m_uHeight >> 1);
            for (u = 0; u < pcMesh->m_cVertices.GetCount(); u++, pf += iSkip)
            {
                *pf++ = pcMesh->m_cVertices.m_pacList[u].m_vPos.x * 2.5f + fX;
                *pf++ = fY - pcMesh->m_cVertices.m_pacList[u].m_vPos.z * 2.5f;
                *pf++ = 0.0f;
                *pf++ = 1.0f;
            }
            for (u = 0; u < pcMesh->m_cFaces.GetCount(); u++)
            {
                *pw++ = pcMesh->m_cFaces.m_pacList[u].m_awVertex[0] + wFirst;
                *pw++ = pcMesh->m_cFaces.m_pacList[u].m_awVertex[1] + wFirst;
                *pw++ = pcMesh->m_cFaces.m_pacList[u].m_awVertex[2] + wFirst;
            }
            m_cCrossHair.SetColor(wFirst, pcMesh->m_cVertices.GetCount(), SGfxColor(47, 63, 95, 180).GetARGB());
        }
    }
    m_cWinMgr.Restore();
    g_cReportLog.Printf("Exiting On3dGfxInitialized()");
}

// FUNCTION: AOA_2_8_0 0x43e240
// ?ShowCenterSight@CAOAGfx@@QAEX_N@Z
void CAOAGfx::ShowCenterSight(bool bOn)
{
    m_bShowCenterSight = bOn;
}

// FUNCTION: AOA_2_8_0 0x43e250
// ?SetBillboarding@CAOAGfx@@QAEX_N@Z
void CAOAGfx::SetBillboarding(bool bOn)
{
    if (m_byBillboarding != bOn)
        m_byBillboarding = (BYTE)(g_cDxSettings.m_dwFlags >> 1) & bOn & 1;
}

#line 1153
// FUNCTION: AOA_2_8_0 0x43e280
// ?ResetProjection@CAOAGfx@@QAEXXZ
void CAOAGfx::ResetProjection()
{
#line 1697
    AOA_ASSERT(IsActive());
    CDx3DSurface* pcSurface = &m_c3DSurface;
    pcSurface->SetProjection(g_fGfxFov, 10.0f, 65000.0f, false);
    m_cDustView.SetViewDist(pcSurface->GetViewDist());
    m_pcProjector->SetViewDist(pcSurface->GetViewDist());
    m_pcStarMap->SetViewDist(pcSurface->GetViewDist());
}

inline CVector ScaleVector(const D3DVECTOR& rv, float f) { return (const CVector&)rv * f; }
inline HRESULT SetViewTransform(IDirect3DDevice7*& rpDevice, D3DMATRIX* psMatrix)
{
    return rpDevice->SetTransform(D3DTRANSFORMSTATE_VIEW, psMatrix);
}

#line 410
// FUNCTION: AOA_2_8_0 0x43e310
// ?UpdateView@CAOAGfx@@QAEXPAUSView@CDx7Api@@@Z
void CAOAGfx::UpdateView(CDx7Api::SView* pView)
{
    CPlayer* pcSelf = g_pcWorld->GetSelf();
#line 1749
    AOA_ASSERT(IsActive());
    if (g_fGfxFov > s_fTargetFOV)
    {
        g_fGfxFov -= pView->m_dwElapsed * GFX_FOV_SPEED;
        if (g_fGfxFov < s_fTargetFOV)
            g_fGfxFov = s_fTargetFOV;
    }
    else
    {
        g_fGfxFov += pView->m_dwElapsed * GFX_FOV_SPEED;
        if (g_fGfxFov > s_fTargetFOV)
            g_fGfxFov = s_fTargetFOV;
    }
    m_c3DSurface.SetProjection(g_fGfxFov, 10.0f, 65000.0f, false);

    CVector vPos;
    CVector vAxis;
    CVector vRight;
    vPos.x = pView->m_vPos.x;
    vPos.y = pView->m_vPos.y;
    vPos.z = pView->m_vPos.z;
    m_vCamPos = vPos;
    vAxis.x = pView->m_cFrame.m_vDir.x;
    vAxis.y = pView->m_cFrame.m_vDir.y;
    vAxis.z = pView->m_cFrame.m_vDir.z;
    m_vCamDir = vAxis;
    if (s_bOutside)
    {
        CVector vUp = ScaleVector(pView->m_cFrame.m_vUp, 100.0f);
        CVector vBack = vPos - m_vCamDir * 420.0f;
        CVector vCam;
        vCam.x = vUp.x + vBack.x;
        vCam.y = vUp.y + vBack.y;
        vCam.z = vUp.z + vBack.z;
        m_vCamPos = vCam;
        pcSelf->m_pLabel->SetEnabled(true);
    }
    else
        pcSelf->m_pLabel->SetEnabled(false);
    vRight.x = pView->m_cFrame.m_vRight.x;
    vRight.y = pView->m_cFrame.m_vRight.y;
    vRight.z = pView->m_cFrame.m_vRight.z;
    m_vCamRight = vRight;
    m_sViewMatrix = ViewMatrix(m_vCamPos, m_vCamDir, m_vCamRight, 0.0f);
    HRESULT hr = SetViewTransform(m_c3DSurface.m_pDevice, &m_sViewMatrix);
    if (hr)
        DxReportError(hr, "WARNING: set View Transform failed!", NULL, -1);
    m_pcSfxMgr->SetMatrix(0, NULL);
    m_pcSfxMgr->Update(pView, true);
    GetMeshMgr()->ProjectBumpTextures((CVector*)&pView->m_vPos, pView->m_cFrame.m_vDir, (CVector*)&pView->m_cFrame.m_vRight);
    m_pcObjMgr->OnFrame((DWORD)pView);
    for (unsigned int i = 0; i < m_aZones.GetCount(); i++)
    {
        if (m_aZones[i].m_bInUse)
            m_aZones[i].m_cCube.Update(pView);
    }
    m_pcTrails->Update(pView);
}

// FUNCTION: AOA_2_8_0 0x43e680
// ?AddPreRenderItem@CAOAGfx@@QAEPAUSPlacedImage@@HH@Z
SPlacedImage* CAOAGfx::AddPreRenderItem(int cx, int cy)
{
    if (!m_cPreRenderZBuffer.m_bLocked)
        return NULL;
    if (!m_dwPreRenderTexture)
    {
        IDirectDrawSurface7* piLike = m_c3DSurface.m_pTarget->GetSurface(-1).piDxSurface;
        CDxTex* psFrame = GetImageMgr()->AllocCompatibleTexture(g_cDxSettings.m_sMaxTexSize.lx, g_cDxSettings.m_sMaxTexSize.ly, piLike);
        if (psFrame && psFrame->m_pcSurface->IsVideoMemory(-1))
        {
            DxLog(this, "Pre Render texture (%s : %d)", psFrame->GetName(), psFrame->GetTextureID());
            m_dwPreRenderTexture = psFrame->m_dwHandle;
        }
        else
        {
            psFrame->Free();
            DxLog(this, "Status (AddPreRenderItem) Unable to allocate render surface in video memory.");
            return NULL;
        }
    }
    CDxTex* psFrame = m_pcImageMgr->GetTexture(m_dwPreRenderTexture, NULL);
    if (!psFrame)
        return NULL;
    SDxFrameUse* psUse = psFrame->Alloc(cx, cy, 0);
    if (!psUse)
    {
        g_cLog.Printf("Error (AddPreRenderItem) Unable to alocate item block (%d %d)", cx, cy);
        return NULL;
    }
    long lIndex = m_cPreRenderItems.AddNew(1);
    g_cLog.Printf("Status (CAOAGfx::AddPreRenderItem) lIndex(%d) size(%d %d)", lIndex, cx, cy);
    SPlacedImage* psItem = &m_cPreRenderItems.m_pacList[lIndex];
    psItem->m_dwItemId = m_dwNextItemId++;
    psItem->uTextureID = m_dwPreRenderTexture;
    psItem->m_dwUseId = psUse->GetId();
    psItem->m_sSize.Set(cx, cy);
    psItem->m_rcPlace.SetSize(cx, cy);
    return psItem;
}

// FUNCTION: AOA_2_8_0 0x43e820
// ?GetPreRenderItem@CAOAGfx@@QAEPAUSPlacedImage@@H@Z
SPlacedImage* CAOAGfx::GetPreRenderItem(int iIndex)
{
    if (iIndex >= (int)m_cPreRenderItems.m_uCount)
        return NULL;
    return &m_cPreRenderItems.m_pacList[iIndex];
}

#define ABS(x) ((x) > 0 ? (x) : -(x))

// Small steps of the function below, each expanded inline there (placeholder names).
inline CMatrix* GetItemFrame(CGfxItemBase* pcGfxObj) { return &pcGfxObj->m_cNode.m_cFrame; }
inline void GetBillboardItem(CDxBillboard* pcBillboard, CGfxItemBase*& rpcGfxObj)
{
    rpcGfxObj = (CGfxItemBase*)pcBillboard->FindLink(CDxBillboard::ceLinkItem);
}
// like CMatrix::TransformBackAll, with each product in brackets
inline void TransformBack(CMatrix* pcMatrix, CVector* pvVecs, unsigned char ucNum)
{
    for (unsigned int i = 0; i < ucNum; i++)
    {
        CVector& rvVec = pvVecs[i];
        float fZ = (pcMatrix->m_vDir.x * rvVec.x) + (pcMatrix->m_vDir.y * rvVec.y) + (pcMatrix->m_vDir.z * rvVec.z);
        float fY = (pcMatrix->m_vUp.x * rvVec.x) + (pcMatrix->m_vUp.y * rvVec.y) + (pcMatrix->m_vUp.z * rvVec.z);
        rvVec.x = (pcMatrix->m_vRight.x * rvVec.x) + (pcMatrix->m_vRight.y * rvVec.y) + (pcMatrix->m_vRight.z * rvVec.z);
        rvVec.y = fY;
        rvVec.z = fZ;
    }
}
inline bool IsCheckDrawn(CDxObj* pcDxObj) { return pcDxObj->m_bCheckDrawn; }
inline bool IsHideMeshes(CDxObj* pcDxObj) { return pcDxObj->m_bHideMeshes; }
inline void SetHideMeshes(CDxObj* pcDxObj, bool bHide) { pcDxObj->m_bHideMeshes = bHide; }
inline void SetDrawnTex(DWORD dwHandle) { s_dwDrawnTex = dwHandle; }
inline void Shrink(SRect& rrc, int iX, int iY)
{
    rrc.left += iX;
    rrc.right -= iX;
    rrc.top += iY;
    rrc.bottom -= iY;
}

#line 1895
// Draws the next pre-rendered item on its texture, and then the far-away items
// that need a new picture on the textures of their billboards, until that has
// taken long enough.
// FUNCTION: AOA_2_8_0 0x43e850
// ?UpdateRenderElements@CAOAGfx@@QAEX_N@Z
void CAOAGfx::UpdateRenderElements(bool bScene)
{
    CGfxItemBase* pcCamera = g_pcWorld->GetSelf()->m_pLabel;
    if (!pcCamera || !g_cDxSettings.m_bBillboarding || !m_cPreRenderZBuffer.m_bLocked)
        return;
    bool bItems = m_cPreRenderItems.GetCount() > 0;
    if (m_byBillboarding)
        m_pcBillboardMgr->Update(pcCamera);
    if (!bItems)
    {
        if (!m_byBillboarding)
            return;
        bool bRedraw = m_pcBillboardMgr->GetFirst(CDxBillboardMgr::ceFindRedraw, 0) != NULL;
        if (!bRedraw)
            return;
    }

    CDx3DSurface& rc3DSurface = m_c3DSurface;
    IDirect3DDevice7* piDevice = rc3DSurface.m_pDevice;
    CDxRenderStates& rcRenderStates = m_c3DSurface.m_cRenderStates;
    rcRenderStates.Set(D3DRENDERSTATE_ZENABLE, TRUE);
    rcRenderStates.Set(D3DRENDERSTATE_ZWRITEENABLE, TRUE);
    float fViewDist = rc3DSurface.m_fViewDist;
    IDirectDrawSurface7* piZBuffer = m_cPreRenderZBuffer.GetSurface(-1).piDxSurface;
    IDirectDrawSurface7* piOldTarget;
    piDevice->GetRenderTarget(&piOldTarget);
    float fNear = rc3DSurface.m_fNear;
    float fFar = rc3DSurface.m_fFar;
    D3DVIEWPORT7 sOldView;
    memset(&sOldView, 0, sizeof(sOldView));
    piDevice->GetViewport(&sOldView);
    CDxStageStates& rcStageStates = m_c3DSurface.m_cStageStates;
    rcRenderStates.Set(D3DRENDERSTATE_ALPHABLENDENABLE, FALSE);
    rcRenderStates.Set(D3DRENDERSTATE_ZENABLE, TRUE);
    rcRenderStates.Set(D3DRENDERSTATE_ZWRITEENABLE, TRUE);
    rcRenderStates.Set(D3DRENDERSTATE_LIGHTING, TRUE);
    rcStageStates.Set(0, D3DTSS_MINFILTER, D3DTFN_LINEAR);
    rcStageStates.Set(0, D3DTSS_MAGFILTER, D3DTFG_LINEAR);
    rcStageStates.Set(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
    rcStageStates.Set(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
    rcStageStates.Set(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
    D3DMATRIX sMatrix;
    IDirectDrawSurface7* piTarget = NULL;
    CDxTex* pcTex = m_pcImageMgr->GetTexture(m_dwPreRenderTexture, 0);
    if (!pcTex)
        return;
    int iTexWidth = pcTex->m_pcSurface->m_dwSurfWidth;
    int iTexHeight = pcTex->m_pcSurface->m_dwSurfHeight;
    D3DVIEWPORT7 sView = { 0, 0, iTexWidth, iTexHeight, 0.0f, 1.0f };
    CGfxList cQuad;
    cQuad.Setup(true, true, false, 0);
    cQuad.Enable(false);
    cQuad.SetAllColors(SGfxColor(0, 0, 0, 0));

    if (m_cPreRenderItems.GetCount())
    {
        piTarget = pcTex->m_pcSurface->GetSurface(-1).piDxSurface;
        if (!piTarget)
        {
            g_cLog.Printf("Error (UpdateRenderElements) render target is NULL.");
            return;
        }
        HRESULT hr = piTarget->AddAttachedSurface(piZBuffer);
        if (FAILED(hr))
        {
#line 2021
            DxReportError(hr, "Error (AoAGfx) Unable to attach Z-Buffer to render texture", __FILE__, __LINE__);
            return;
        }
        rc3DSurface.SetProjection(MATRIX_PI / 6, 10.0f, 30000.0f, false);
        rcRenderStates.Set(D3DRENDERSTATE_CLIPPING, FALSE);
        hr = piDevice->SetRenderTarget(piTarget, 0);
        if (FAILED(hr))
#line 2033
            DxReportError(hr, "Error (UpdateRenderElements) Unable set texture surface as device render target", __FILE__, __LINE__);
        if (bScene)
            piDevice->BeginScene();
        static unsigned int s_uNextItem = 0;            // 0x5e2f70
        unsigned int uItem = s_uNextItem++ % m_cPreRenderItems.GetCount();
        SPlacedImage* psItem = &m_cPreRenderItems[uItem];
        CGfxItemBase* pcItem = psItem->m_pcItem;
        if (pcItem)
        {
#line 2048
            AOA_ASSERT(pcTex->GetTextureID() == psItem->uTextureID);
            const SRect& rcArea = pcTex->GetUse(psItem->m_dwUseId)->GetArea();
            int iWidth = rcArea.GetWidth();
            int iHeight = rcArea.GetHeight();
            CGfxList& rcList = m_acLists[uItem];
            rcList.SetPosition(0, &psItem->m_rcPlace, 0.0f, 1.0f);
            rcList.SetTexRect(0, 0, &rcArea, (float)iTexWidth, (float)iTexHeight);
            sView.dwX = rcArea.left;
            sView.dwY = rcArea.top;
            sView.dwWidth = iWidth;
            sView.dwHeight = iHeight;
            piDevice->SetViewport(&sView);
            rc3DSurface.SetSize(iWidth, iHeight, true);
            SRect rcClear = rcArea;
            cQuad.SetPosition(0, &rcClear, 0.999f, 1.0f);
            m_c3DSurface.m_cRenderStates.Set(D3DRENDERSTATE_ZFUNC, D3DCMP_ALWAYS);
            m_c3DSurface.m_cStageStates.Set(0, D3DTSS_COLOROP, D3DTOP_DISABLE);
            cQuad.Draw(piDevice, 0);
            m_c3DSurface.m_cRenderStates.Set(D3DRENDERSTATE_ZFUNC, D3DCMP_LESSEQUAL);
            piDevice->SetTransform(D3DTRANSFORMSTATE_VIEW, &psItem->m_sMatrix);
            CDxObj* pcDxObj = (CDxObj*)pcItem->FindLink(CGfxItemBase::ceLinkDxMesh);
            if (pcDxObj)
            {
                bool bCheckDrawn = IsCheckDrawn(pcDxObj);
                bool bHideMeshes = IsHideMeshes(pcDxObj);
                SetHideMeshes(pcDxObj, false);
                pcDxObj->SetCheckDrawn(false);
                pcDxObj->Draw(piDevice, (CGfxObj*)pcItem, 0);
                pcDxObj->SetCheckDrawn(bCheckDrawn);
                SetHideMeshes(pcDxObj, bHideMeshes);
            }
            else
                g_cLog.Printf("Error (Texture Render) Unable to find DxObj for (%s:%d).", pcItem->m_cName.Str(), pcItem->m_cLinks.GetCount());
        }
        m_c3DSurface.m_cRenderStates.Set(D3DRENDERSTATE_CLIPPING, TRUE);
    }

    if (m_byBillboarding)
    {
        CDxBillboard* pcBillboard = m_pcBillboardMgr->GetFirst(CDxBillboardMgr::ceFindRedraw, 0);
        if (pcBillboard)
        {
            cQuad.SetAllColors(SGfxColor(0, 0, 0, 255));
            CSimpleVarArray<CVector> cCorners;
            cCorners.SetSize(8);
            CSimpleVarArray<CVector> cScreen;
            cScreen.SetSize(8);
            CSimpleVarArray<CVector> cUnused;
            cUnused.SetSize(8);
            unsigned int uDrawn = 0;
            DWORD dwStart = g_pcTime->Now();
            for (; pcBillboard; pcBillboard = m_pcBillboardMgr->GetNext())
            {
                CGfxItemBase* pcGfxObj;
                GetBillboardItem(pcBillboard, pcGfxObj);
#line 2138
                AOA_ASSERT(pcGfxObj);
                float fDist = pcGfxObj->m_fDist;
                float fRadius = pcGfxObj->m_fRadius;
                pcGfxObj->m_cBox.GetCorners(cCorners);
                GetItemFrame(pcGfxObj)->TransformAll(cCorners.GetList(), 8);
                CMatrix* pcMatrix = &pcBillboard->m_cMatrix;
                TransformBack(pcMatrix, cCorners.m_pacList, 8);
                for (int i = 0; i < 8; i++)
                {
                    const CVector& rvCorner = cCorners.m_pacList[i];
                    float fScale = fViewDist / (rvCorner.z + fDist);
                    cScreen.m_pacList[i].x = rvCorner.x * fScale;
                    cScreen.m_pacList[i].y = -(rvCorner.y * fScale);
                }
                float fMinX, fMaxX, fMinY, fMaxY;
                fMaxX = fMinX = cScreen.m_pacList[0].x;
                fMaxY = fMinY = cScreen.m_pacList[0].y;
                float fMax = max(fMinX, fMinY);
                for (int j = 0; j < 8; j++)
                {
                    float fX = cScreen.m_pacList[j].x;
                    if (fMinX > fX)
                        fMinX = fX;
                    if (fMaxX < fX)
                        fMaxX = fX;
                    float fY = cScreen.m_pacList[j].y;
                    if (fMinY > fY)
                        fMinY = fY;
                    if (fMaxY < fY)
                        fMaxY = fY;
                    if (fMaxX > fMax)
                        fMax = fMaxX;
                    if (ABS(fMinX) > fMax)
                        fMax = ABS(fMinX);
                    if (fMaxY > fMax)
                        fMax = fMaxY;
                    if (ABS(fMinY) > fMax)
                        fMax = ABS(fMinY);
                }
                SRect rcItem;
                rcItem.SetPosSize((int)(fMinX - 0.5f), (int)(fMinY - 0.5f), (int)(fMaxX - fMinX + 0.5f), (int)(fMaxY - fMinY + 0.5f));
                int iHalfWidth = max(ABS(rcItem.right), ABS(rcItem.left));
                int iHalfHeight = max(ABS(rcItem.top), ABS(rcItem.bottom));
                int iWidth = iHalfWidth * 2 + 2;
                int iHeight = iHalfHeight * 2 + 2;
                if (iWidth && iHeight)
                {
                    pcBillboard->Resize(iWidth, iHeight, 0);
                    CDxTex* pcTex = pcBillboard->GetFrame(0);
#line 2202
                    AOA_ASSERT(pcTex);
                    if (piTarget != pcTex->m_pcSurface->GetSurface(-1).piDxSurface)
                    {
                        HRESULT hr;
                        if (piTarget)
                        {
                            if (bScene)
                                piDevice->EndScene();
                            hr = piTarget->DeleteAttachedSurface(0, piZBuffer);
                            if (FAILED(hr))
                            {
#line 2214
                                DxReportError(hr, "Error (AoAGfx) Unable to delete attached Z-Buffer from render texture", __FILE__, __LINE__);
                                goto Done;
                            }
                        }
                        piTarget = pcTex->m_pcSurface->GetSurface(-1).piDxSurface;
                        hr = piTarget->AddAttachedSurface(piZBuffer);
                        if (FAILED(hr))
                        {
#line 2225
                            DxReportError(hr, "Error (AoAGfx) Unable to attach Z-Buffer to render texture", __FILE__, __LINE__);
                            goto Done;
                        }
                        hr = piDevice->SetRenderTarget(piTarget, 0);
                        if (FAILED(hr))
#line 2235
                            DxReportError(hr, "Error (UpdateRenderElements) Unable set texture surface as device render target", __FILE__, __LINE__);
                        if (bScene)
                            piDevice->BeginScene();
                    }
                    const SRect& rcFrame = *pcBillboard->GetFrameRect(0);
                    pcBillboard->GetTextureRect(0);
                    SRect rcArea = rcFrame;
                    sView.dwX = rcArea.left;
                    sView.dwY = rcArea.top;
                    sView.dwWidth = rcArea.GetWidth();
                    sView.dwHeight = rcArea.GetHeight();
                    sView.dvMinZ = 0.0f;
                    sView.dvMaxZ = 1.0f;
                    HRESULT hr = piDevice->SetViewport(&sView);
                    if (FAILED(hr))
#line 2266
                        DxReportError(hr, "Error (UpdateRenderElements) Unable set viewport texture", __FILE__, __LINE__);
                    SRect rcClear = rcFrame;
                    m_c3DSurface.m_cRenderStates.Set(D3DRENDERSTATE_ZFUNC, D3DCMP_ALWAYS);
                    m_c3DSurface.m_cStageStates.Set(0, D3DTSS_COLOROP, D3DTOP_DISABLE);
                    cQuad.SetPosition(0, &rcClear, 0.999f, 1.0f);
                    cQuad.Draw(piDevice, 0);
                    m_c3DSurface.m_cRenderStates.Set(D3DRENDERSTATE_ZFUNC, D3DCMP_LESSEQUAL);
                    int iY = (rcArea.GetHeight() - iHeight + 2) >> 1;
                    int iX = (rcArea.GetWidth() - iWidth + 2) >> 1;
                    Shrink(rcArea, iX, iY);
                    SetView(sView, rcArea.left, rcArea.top, rcArea.GetHeight(), rcArea.GetWidth());
                    piDevice->SetViewport(&sView);
                    float fFov = (float)(atan((float)(sView.dwWidth >> 1) / fViewDist) * 2.0);
                    rc3DSurface.SetSize(rcArea.GetWidth(), rcArea.GetHeight(), false);
                    float fEdge = pcGfxObj->m_fEdgeDist;
                    rc3DSurface.SetProjection(fFov, fEdge - fRadius, fRadius + fDist, false);
                    SRect rcTex = rcItem;
                    rcTex.Offset(rcArea.left + (rcArea.GetWidth() >> 1), rcArea.top + (rcArea.GetHeight() >> 1));
                    sMatrix = ViewMatrix(CVector(pcCamera->GetPos().x, pcCamera->GetPos().y, pcCamera->GetPos().z),
                        CVector(-pcBillboard->m_vDir.x, -pcBillboard->m_vDir.y, -pcBillboard->m_vDir.z),
                        CVector(pcBillboard->m_vRight.x, pcBillboard->m_vRight.y, pcBillboard->m_vRight.z), 0.0f);
                    SetViewTransform(piDevice, &sMatrix);
                    CDxObj* pcDxObj = (CDxObj*)pcGfxObj->FindLink(CGfxItemBase::ceLinkDxMesh);
#line 2321
                    AOA_ASSERT(pcDxObj);
                    pcDxObj->SetCheckDrawn(false);
                    SetHideMeshes(pcDxObj, false);
                    pcDxObj->Draw(piDevice, (CGfxObj*)pcGfxObj, NULL);
                    pcDxObj->m_bCheckDrawn = true;
                    pcDxObj->m_bHideMeshes = true;
                    if (!s_bLockDrawnTex)
                        SetDrawnTex(pcTex->m_dwHandle);
                    pcBillboard->m_bRedraw = false;
                    uDrawn++;
                    pcBillboard->SetArea(&rcItem, fViewDist, &rcTex);
                    DWORD dwElapsed = g_pcTime->Now() - dwStart;
                    bool bEnd = uDrawn > 2 && dwElapsed > 12;
                    if (bEnd)
                        break;
                }
            }
        }
    }
Done:
    HRESULT hr;
    if (piTarget)
    {
        if (bScene)
            piDevice->EndScene();
        hr = piTarget->DeleteAttachedSurface(0, piZBuffer);
        if (hr)
#line 2366
            DxReportError(hr, "Error (AoAGfx) Unable to delete attached Z-Buffer from render texture", __FILE__, __LINE__);
    }
    hr = piDevice->SetRenderTarget(piOldTarget, 0);
    if (FAILED(hr))
        g_cLog.Printf("ERROR: failed to re-attach backbuffer to render device. (%s)", DxErrorString(hr));
    piDevice->SetViewport(&sOldView);
    rc3DSurface.SetSize(rc3DSurface.m_pTarget->m_dwSurfWidth, rc3DSurface.m_pTarget->m_dwSurfHeight, false);
    rc3DSurface.SetProjection(g_fGfxFov, fNear, fFar, false);
}

// Compiler-generated members emitted in this obj:
// SYNTHETIC: AOA_2_8_0 0x43a9c0
// ??_GCAOAGfx@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x43a9e0
// ??1CAoAGfxBase@@UAE@XZ
// SYNTHETIC: AOA_2_8_0 0x43a9f0
// ??_GCAoAGfxBase@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x43a120
// ??1CDxFVFBlock@@QAE@XZ
// FUNCTION: AOA_2_8_0 0x43a960
// ??1CGfxList@@QAE@XZ
// TEMPLATE: AOA_2_8_0 0x4417c0
// ??1?$CVarArray@VCGfxElem26d4@@@@QAE@XZ
// TEMPLATE: AOA_2_8_0 0x4417f0
// ??1?$CVarArray@VCGfxZone@@@@QAE@XZ
// TEMPLATE: AOA_2_8_0 0x441840
// ??1?$CVarArray@USPlacedImage@@@@QAE@XZ
// TEMPLATE: AOA_2_8_0 0x441880
// ??1?$CVarArray@VCGfxSpline@@@@QAE@XZ
// TEMPLATE: AOA_2_8_0 0x4418c0
// ??1?$CVarArray@VCGfxList@@@@QAE@XZ
// TEMPLATE: AOA_2_8_0 0x441c10
// ?Remove@?$CVarArray@G@@QAEXJJ@Z
// TEMPLATE: AOA_2_8_0 0x441ce0
// ?Remove@?$CVarArray@VCVector@@@@QAEXJJ@Z
// TEMPLATE: AOA_2_8_0 0x4424e0
// ?Remove@?$CVarArray@USPlacedImage@@@@QAEXJJ@Z
// TEMPLATE: AOA_2_8_0 0x442f70
// ?Remove@?$CVarArray@VCGfxList@@@@QAEXJJ@Z

// FUNCTION: AOA_2_8_0 0x43faa0
// ??0CVector@@QAE@ABU_D3DVECTOR@@@Z
CVector::CVector(const D3DVECTOR& rvVec)
    : D3DVECTOR(rvVec)
{
}

#line 2376
// FUNCTION: AOA_2_8_0 0x43fac0
// ?ClearPicture@CAOAGfx@@QAEX_N@Z
void CAOAGfx::ClearPicture(bool bZOnly)
{
    D3DRECT sRect;
    sRect.x1 = 0;
    sRect.y1 = 0;
    sRect.x2 = m_uWidth;
    sRect.y2 = m_uHeight;
    if (bZOnly)
    {
        HRESULT hr = m_c3DSurface.m_pDevice->Clear(1, &sRect, D3DCLEAR_ZBUFFER, 0, 1.0f, 0);
        if (hr)
            DxReportError(hr, "Z-Clear", NULL, -1);
        return;
    }
    HRESULT hr = m_c3DSurface.m_pDevice->Clear(1, &sRect, D3DCLEAR_TARGET | D3DCLEAR_ZBUFFER, 0, 1.0f, 0);
    if (hr == E_NOTIMPL)
    {
        m_cPrimary.FillArea(1);
        CDxSurface* pcZBuffer = m_c3DSurface.m_pBackBuffer;
        DDBLTFX sBltFx;
        memset(&sBltFx, 0, sizeof(sBltFx));
        sBltFx.dwSize = sizeof(sBltFx);
        sBltFx.dwFillDepth = 0xffff;
        hr = pcZBuffer->GetSurface(-1).piDxSurface->Blt(NULL, NULL, NULL, DDBLT_DEPTHFILL, &sBltFx);
        if (hr)
#line 2418
            DxReportError(hr, "(Background) Unable to clear texture Z-buffer", __FILE__, __LINE__);
    }
    else if (hr)
        DxReportError(hr, "No Bk Clear", NULL, -1);
}

#line 2424
// FUNCTION: AOA_2_8_0 0x43fc00
// ?DrawBackground@CAOAGfx@@QAEX_N@Z
void CAOAGfx::DrawBackground(bool bScene)
{
    if (!m_bActive)
        return;
    IDirect3DDevice7* piDev = m_c3DSurface.m_pDevice;
    CDxRenderStates& rcRenderStates = m_c3DSurface.m_cRenderStates;
#line 2443
    AOA_ASSERT(piDev);
    rcRenderStates.Set(D3DRENDERSTATE_SHADEMODE, D3DSHADE_FLAT);
    rcRenderStates.Set(D3DRENDERSTATE_ZENABLE, D3DZB_FALSE);
    piDev->SetTransform(D3DTRANSFORMSTATE_VIEW, &m_sViewMatrix);
    D3DMATRIX sWorld;
    sWorld = TranslateMatrix(m_vCamPos.x, m_vCamPos.y, m_vCamPos.z);
    piDev->SetTransform(D3DTRANSFORMSTATE_WORLD, &sWorld);
    CDxObj* pcDxObj = GetObjMgr()->Find("DxSpaceBkgd");
#line 2454
    AOA_ASSERT(pcDxObj);
    pcDxObj->m_bCheckDrawn = false;
    pcDxObj->m_bUseMatrix = false;
    pcDxObj->m_bHideMeshes = false;
    if (bScene)
        piDev->BeginScene();
    pcDxObj->Draw(piDev, NULL, 0);
    if (bScene)
        piDev->EndScene();
    rcRenderStates.Set(D3DRENDERSTATE_SHADEMODE, D3DSHADE_GOURAUD);
}


D3DMATRIX IdentityMatrix();                                             // 0x518260

#line 2466
// FUNCTION: AOA_2_8_0 0x43fdb0
// ?DrawStars@CAOAGfx@@QAEX_N@Z
void CAOAGfx::DrawStars(bool bScene)
{
    CVector vCenter;
    unsigned int uPoints = 0;
    m_cList2ba8.Empty();
    float fViewDist = m_c3DSurface.GetViewDist();
    m_cDustView.SetViewDist(fViewDist);
    s_cSpaceDust.HideAll();
    if (m_bShowGrid && m_cDustView.m_cPoints.m_uCount > 0)
    {
        CVector* pacPoint = m_cDustView.FindPoints();
#line 2493
        AOA_ASSERT(pacPoint);
        uPoints = m_cDustView.m_uPoints;
        int iHalf = (int)(sqrt((double)(DWORD)(m_cDustView.m_lSize * m_cDustView.m_lSize * 2)) + 0.5) >> 1;
        int iFar = (int)(iHalf * 0.75f);
        for (unsigned int i = 0; i < uPoints; i++)
        {
            int iDist = (int)pacPoint[i].z;
            if (iDist > iFar)
                iDist = iFar;
            int iColor = 255 - iDist * 255 / iFar;
            vCenter.Set(pacPoint[i].x, pacPoint[i].y, fViewDist);
            s_cSpaceDust.Show(i + 1);
            s_cSpaceDust.Set3DRect(i + 1, &vCenter, &m_sMarkSides.m_avRight[iColor], &m_sMarkSides.m_avUp[iColor]);
            s_cSpaceDust.SetColor(i + 1, m_cMarkColors[iColor]);
        }
    }

    m_pcImageMgr->UnbindAll();
    D3DMATRIX sIdentity = IdentityMatrix();
    IDirect3DDevice7* piDevice = m_c3DSurface.m_pDevice;
    CDxRenderStates& rcRenderStates = m_c3DSurface.m_cRenderStates;
    CMatrix cWorld;
    cWorld.PutPos(m_vCamPos);
    piDevice->SetTransform(D3DTRANSFORMSTATE_VIEW, &m_sViewMatrix);
    piDevice->SetTransform(D3DTRANSFORMSTATE_WORLD, (D3DMATRIX*)&cWorld);
    rcRenderStates.Set(D3DRENDERSTATE_ZENABLE, D3DZB_FALSE);
    rcRenderStates.Set(D3DRENDERSTATE_LIGHTING, FALSE);
    rcRenderStates.Set(D3DRENDERSTATE_CLIPPING, TRUE);
    if (bScene)
        piDevice->BeginScene();
    CDxStageStates& rcStageStates = m_c3DSurface.m_cStageStates;
    rcStageStates.Set(0, D3DTSS_COLOROP, D3DTOP_SELECTARG2);
    rcStageStates.Set(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
#line 2546
    AOA_ASSERT(m_pcDxStarmap);
    if (m_bShowStars)
        m_pcDxStarmap->Draw(piDevice);
    rcRenderStates.Set(D3DRENDERSTATE_CLIPPING, FALSE);
    piDevice->SetTransform(D3DTRANSFORMSTATE_VIEW, &sIdentity);
    piDevice->SetTransform(D3DTRANSFORMSTATE_WORLD, &sIdentity);
    m_pcImageMgr->SetCurrentTexture(m_dwStarTexture, NULL, 0);
    rcRenderStates.Set(D3DRENDERSTATE_ALPHABLENDENABLE, TRUE);
    rcRenderStates.Set(D3DRENDERSTATE_SRCBLEND, D3DBLEND_SRCALPHA);
    rcRenderStates.Set(D3DRENDERSTATE_DESTBLEND, D3DBLEND_ONE);
    rcStageStates.SetModulate(0);
    if (uPoints > 0)
        s_cSpaceDust.Draw(piDevice);
    if (bScene)
        piDevice->EndScene();
    rcRenderStates.Set(D3DRENDERSTATE_LIGHTING, TRUE);
    rcRenderStates.Set(D3DRENDERSTATE_CLIPPING, TRUE);
}

#line 2565
// FUNCTION: AOA_2_8_0 0x440110
// ?DrawWorld@CAOAGfx@@QAEX_N@Z
void CAOAGfx::DrawWorld(bool bScene)
{
    if (!m_bActive)
        return;
    m_pcObjMgr->RemoveUnused();
    D3DMATRIX sIdentity = IdentityMatrix();
    CGfxObj* pcLabel = g_pcWorld->GetSelf()->m_pLabel;
    if (!pcLabel)
        return;

    // the light that the own ship carries
    CDxLight* pcLight = m_pcLightMgr->Find(m_dwLight);
#line 2596
    AOA_ASSERT(pcLight);
    CFrame* pcFrame = pcLabel->m_cNode.GetMatrix();
    CVector vDir(pcFrame->m_vDir.x, pcFrame->m_vDir.y, pcFrame->m_vDir.z);
    CVector vPos;
    vPos.SetDiff((const CVector&)pcLabel->m_cNode.m_cFrame.m_vPos, vDir * 150.0f);
    pcLight->SetPos(&vPos);
    pcLight->m_sData.m_vTarget = vDir;
    pcLight->Apply();

    IDirect3DDevice7* piDevice = m_c3DSurface.m_pDevice;
    CDxStageStates& rcStageStates = m_c3DSurface.m_cStageStates;
    CDxRenderStates& rcRenderStates = m_c3DSurface.m_cRenderStates;
    if (bScene)
        piDevice->BeginScene();
    piDevice->SetTransform(D3DTRANSFORMSTATE_VIEW, &m_sViewMatrix);
    rcRenderStates.Set(D3DRENDERSTATE_CLIPPING, TRUE);
    if (m_byBillboarding)
    {
        rcRenderStates.Set(D3DRENDERSTATE_ZENABLE, D3DZB_FALSE);
        piDevice->SetTransform(D3DTRANSFORMSTATE_WORLD, &sIdentity);
        m_pcBillboardMgr->Draw(piDevice);
    }
    rcRenderStates.Set(D3DRENDERSTATE_ZENABLE, D3DZB_TRUE);
    rcRenderStates.Set(D3DRENDERSTATE_ZWRITEENABLE, TRUE);
    m_c3DSurface.SetClip(m_afDepthRange[0], m_afDepthRange[1]);
    m_pcMeshMgr->Draw(piDevice);
    m_cQuadBlocks.UpdateAndRender(piDevice);
    piDevice->SetTransform(D3DTRANSFORMSTATE_WORLD, &sIdentity);
    piDevice->SetTransform(D3DTRANSFORMSTATE_VIEW, &m_sViewMatrix);
    rcStageStates.Reset(0);
    rcStageStates.Reset(1);
    rcRenderStates.Set(D3DRENDERSTATE_LIGHTING, FALSE);
    DrawZones();
    rcRenderStates.Set(D3DRENDERSTATE_CULLMODE, D3DCULL_NONE);
    m_pcSfxMgr->Draw(piDevice, false);
    m_c3DSurface.SetClip(10.0f, 1000000.0f);
    m_pcTrails->Draw(piDevice);
    piDevice->SetTransform(D3DTRANSFORMSTATE_VIEW, &sIdentity);
    rcRenderStates.Set(D3DRENDERSTATE_ALPHABLENDENABLE, TRUE);
    rcRenderStates.Set(D3DRENDERSTATE_ZENABLE, D3DZB_FALSE);
    rcRenderStates.Set(D3DRENDERSTATE_ZWRITEENABLE, FALSE);
    rcStageStates.Set(0, D3DTSS_ADDRESS, D3DTADDRESS_CLAMP);
    if (m_bShowTgtIcon)
        m_pcTgtIcon->Draw(piDevice);
    piDevice->SetTransform(D3DTRANSFORMSTATE_VIEW, &m_sViewMatrix);
    if (m_bShowTexts)
        m_pTextMgr->Draw(piDevice);
    rcRenderStates.Set(D3DRENDERSTATE_ALPHABLENDENABLE, TRUE);
    m_pcImageMgr->SetCurrentTexture(m_uIconsTextureID, NULL, 0);
    m_cMarkBlock.Draw(piDevice);
    m_pcShotHits->Draw(piDevice);
    m_pcGunshots->Draw(piDevice);
    rcStageStates.Set(0, D3DTSS_ADDRESS, D3DTADDRESS_WRAP);
    rcRenderStates.Set(D3DRENDERSTATE_ALPHABLENDENABLE, FALSE);
    rcRenderStates.Set(D3DRENDERSTATE_LIGHTING, TRUE);
    rcRenderStates.Set(D3DRENDERSTATE_CULLMODE, D3DCULL_CCW);
    if (bScene)
        piDevice->EndScene();
}

// The z of a mark, which FindShipAt and GetPickedShip subtract from itself.
static inline float MarkDepth(const CVector& rv) { return rv.z; }

// FUNCTION: AOA_2_8_0 0x440470
// ?FindShipAt@CAOAGfx@@QAEPAVCGameShip@@HH@Z
CGameShip* CAOAGfx::FindShipAt(int iX, int iY)
{
    CGameShip* pcBest = NULL;
    float fBest = 1e10f;
    float fPenalty = 0.0f;
    for (CLinkIDNode<CGfxLinkItem, unsigned int>* pcNode = m_cShipMarks.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
    {
        CGfxLinkItem* pcItem = pcNode->m_pcItem;
        if (pcItem->m_bInView)
        {
            CGameShip* pcShip = pcItem->m_pcShip;
            float fRadius = m_c3DSurface.GetViewDist() * pcShip->m_pLabel->m_fRadius / (pcShip->m_pLabel->m_fDist + 0.1f);
            if (fRadius < 10.0f)
                fRadius = 10.0f;
            const CVector& rvPoint = m_cMarkPoints.m_pacList[pcItem->m_iPoint];
            CVector vDiff;
            vDiff.x = rvPoint.x - iX;
            vDiff.y = rvPoint.y - iY;
            vDiff.z = rvPoint.z - MarkDepth(m_cMarkPoints[pcItem->m_iPoint]);
            float fDist = vDiff.GetLength();
            if (fDist + fPenalty < fBest && fDist < fRadius)
            {
                pcBest = pcShip;
                fBest = fDist;
                fPenalty += 1.0f;
            }
        }
    }
    return pcBest;
}

// A ship's system that is near the middle of the picture.
struct SSystemHit
{
    CGameShip*   m_pcShip;       // +0x00
    CShipSystem* m_pcSystem;     // +0x04
    float        m_fDist;        // +0x08 in pixels
};

// FUNCTION: AOA_2_8_0 0x440570
// ?GetPickedShip@CAOAGfx@@QAEPAVCGameShip@@XZ
CGameShip* CAOAGfx::GetPickedShip()
{
    CGameShip* pcBest = NULL;
    s_pcPicked = g_pcWorld->m_pcArena->GetFocusShip();
    unsigned int uX = m_uWidth / 2;
    float fCenterX = (float)uX;
    unsigned int uY = m_uHeight / 2;
    float fCenterY = (float)uY;
    float fBest = 1e10f;
    CSimpleVarArray<SSystemHit> cHits;
    cHits.m_uGrowBy = 100;
    float fPenalty = 0.0f;
    for (CLinkIDNode<CGfxLinkItem, unsigned int>* pcNode = m_cShipMarks.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
    {
        CGfxLinkItem* pcItem = pcNode->m_pcItem;
        CGameShip* pcShip = pcItem->m_pcShip;
        if (!pcItem->m_bInView)
            continue;
        CSceneObj* pcSystems = pcShip->m_pcSceneObj;
        float fRadius = pcShip->m_pLabel->m_fSize;
        if (pcSystems && pcSystems->m_iObjClass == OBJCLASS_UNK5002)
        {
            float fViewDist = m_c3DSurface.GetViewDist();
            for (CShipSystem* pcSystem = pcSystems->Get(ceSystemGun); pcSystem; pcSystem = pcSystems->GetNext())
            {
                CGfxItemBase* pcGfx = (CGfxItemBase*)pcSystem->FindLink(0x51870005);
                if (pcGfx)
                {
                    const CVector& rvWorld = *(CVector*)pcGfx->GetWorldPos();
                    CVector vPos;
                    vPos.x = rvWorld.x - m_cView.m_vPos.x;
                    vPos.y = rvWorld.y - m_cView.m_vPos.y;
                    vPos.z = rvWorld.z - m_cView.m_vPos.z;
                    m_cView.m_cFrame.TransformBack(&vPos, false);
                    float fX = vPos.x;
                    float fY = vPos.y;
                    if (vPos.z > 0.0f)
                    {
                        float fScale = fViewDist / vPos.z;
                        vPos.x = fX * fScale;
                        vPos.y = fY * fScale;
                        float fDist = (float)sqrt(vPos.x * vPos.x + vPos.y * vPos.y);
                        if (fDist < 300.0f)
                        {
                            SSystemHit& rsHit = cHits.AddNewItem(NULL);
                            rsHit.m_fDist = fDist;
                            rsHit.m_pcShip = pcShip;
                            rsHit.m_pcSystem = pcSystem;
                        }
                    }
                }
            }
        }
        else
        {
            if (fRadius < 20.0f)
                fRadius = 20.0f;
            const CVector& rvPoint = m_cMarkPoints.m_pacList[pcItem->m_iPoint];
            CVector vDiff;
            vDiff.x = rvPoint.x - fCenterX;
            vDiff.y = rvPoint.y - fCenterY;
            vDiff.z = rvPoint.z - MarkDepth(m_cMarkPoints[pcItem->m_iPoint]);
            float fLen = vDiff.GetLength();
            float fDist = fLen - fRadius;
            if (fDist + fPenalty < fBest && fLen < 128.0f)
            {
                pcBest = pcShip;
                fBest = fDist;
                fPenalty += 1.0f;
            }
        }
    }

    CShipSystem* pcBestSystem = NULL;
    for (unsigned int i = 0; i < cHits.GetCount(); i++)
    {
        float fLen = cHits[i].m_fDist;
        float fDist = fLen - 20.0f;
        if (fDist + fPenalty < fBest && fLen < 128.0f)
        {
            fBest = fDist;
            pcBest = cHits[i].m_pcShip;
            pcBestSystem = cHits[i].m_pcSystem;
            fPenalty += 1.0f;
        }
    }
    if (pcBestSystem)
        g_pcWorld->m_pcArena->GetWindow(g_pcWorld->m_pcArena->GetCurWindow())->Select(pcBestSystem);
    s_pcPicked = pcBest;
    return pcBest;
}

// FUNCTION: AOA_2_8_0 0x440930
// ?DrawHud@CAOAGfx@@QAEX_N@Z
void CAOAGfx::DrawHud(bool bScene)
{
    if (!m_bShowHud)
        return;

    // the bar of the shields
    CPlayer* pcSelf = g_pcWorld->GetSelf();
    CShipSystem* pcShield = pcSelf->m_pcSceneObj->FindByName("Shield");
    float fMax = pcShield ? pcShield->m_fMax : 100.0f;
    SRect rc;
    rc.SetArea(m_uWidth / 2, m_uHeight - 7, 156, 7);
    rc.Offset(-(rc.GetWidth() / 2), 0);
    rc.Inflate(-1, -2);
    int iRight = rc.right;
    int iWidth = pcSelf->GetShields() * (iRight - rc.left + 1) / (int)fMax;
    rc.right += iWidth - (iRight - rc.left + 1);
    m_cShieldBar.SetPosition(0, &rc, 0.0f, 1.0f);
    m_cShieldBar.SetAllColors(m_cColor);

    IDirect3DDevice7* piDevice = m_c3DSurface.m_pDevice;
    D3DMATRIX sIdentity = IdentityMatrix();
    piDevice->SetTransform(D3DTRANSFORMSTATE_WORLD, &sIdentity);
    piDevice->SetTransform(D3DTRANSFORMSTATE_VIEW, &sIdentity);
    CDxRenderStates& rcRenderStates = m_c3DSurface.m_cRenderStates;
    rcRenderStates.Set(D3DRENDERSTATE_ZENABLE, D3DZB_FALSE);
    rcRenderStates.Set(D3DRENDERSTATE_ZWRITEENABLE, FALSE);
    CDxStageStates& rcStageStates = m_c3DSurface.m_cStageStates;
    if (bScene)
        piDevice->BeginScene();
    rcRenderStates.Set(D3DRENDERSTATE_LIGHTING, FALSE);
    rcStageStates.Set(0, D3DTSS_COLOROP, D3DTOP_SELECTARG2);
    rcStageStates.Set(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
    rcStageStates.Set(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG2);
    rcStageStates.Set(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
    m_cShieldBar.Draw(piDevice, 0);

    if (m_bShowReticle)
    {
        if (m_dwReticle == 0)
        {
            if (s_bCenterDot)
            {
                rcRenderStates.Set(D3DRENDERSTATE_SRCBLEND, D3DBLEND_SRCALPHA);
                rcRenderStates.Set(D3DRENDERSTATE_DESTBLEND, D3DBLEND_INVSRCALPHA);
                rcRenderStates.Set(D3DRENDERSTATE_ALPHABLENDENABLE, TRUE);
                rcStageStates.Set(0, D3DTSS_COLOROP, D3DTOP_MODULATE2X);
                rcStageStates.Set(0, D3DTSS_COLORARG1, D3DTA_DIFFUSE);
                rcStageStates.Set(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
                m_pcImageMgr->UnbindAll();
                m_cSight.Draw(piDevice, 0);
            }
            if (!g_pcWorld->GetSelf()->m_bChaseTarget && g_pcWorld->GetSelf()->m_bEnabled)
                m_pWarning->Draw(piDevice);
        }
        else if (m_dwReticle == 1)
        {
            rcRenderStates.Set(D3DRENDERSTATE_CULLMODE, D3DCULL_NONE);
            rcRenderStates.Set(D3DRENDERSTATE_SRCBLEND, D3DBLEND_SRCALPHA);
            rcRenderStates.Set(D3DRENDERSTATE_DESTBLEND, D3DBLEND_ONE);
            rcRenderStates.Set(D3DRENDERSTATE_ALPHABLENDENABLE, TRUE);
            rcStageStates.Set(0, D3DTSS_COLOROP, D3DTOP_MODULATE2X);
            rcStageStates.Set(0, D3DTSS_COLORARG1, D3DTA_DIFFUSE);
            rcStageStates.Set(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
            rcStageStates.Set(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG2);
            rcStageStates.Set(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
            m_pcImageMgr->UnbindAll();
            m_cCrossHair.Draw(piDevice, (DWORD)-1);
            rcRenderStates.Set(D3DRENDERSTATE_CULLMODE, D3DCULL_CCW);
        }
    }
    if (m_bShowHud)
        m_pcGunHeatDisplay->DrawGauges(piDevice);
    m_cWinMgr.Draw();
    m_cWinMgr.DrawOverlays();
    if (bScene)
        piDevice->EndScene();
}

// FUNCTION: AOA_2_8_0 0x440c60
// ?DrawPreRendered@CAOAGfx@@QAEX_N@Z
void CAOAGfx::DrawPreRendered(bool bScene)
{
    if (m_cPreRenderItems.GetCount() == 0)
        return;
    IDirect3DDevice7* piDevice = m_c3DSurface.m_pDevice;
    if (bScene)
        piDevice->BeginScene();
    CDxRenderStates& rcRenderStates = m_c3DSurface.m_cRenderStates;
    rcRenderStates.Set(D3DRENDERSTATE_ALPHABLENDENABLE, TRUE);
    rcRenderStates.Set(D3DRENDERSTATE_SRCBLEND, D3DBLEND_SRCALPHA);
    if (m_c3DSurface.m_sCaps.dpcTriCaps.dwDestBlendCaps & D3DPBLENDCAPS_INVSRCCOLOR)
        rcRenderStates.Set(D3DRENDERSTATE_DESTBLEND, D3DBLEND_INVSRCCOLOR);
    else
        rcRenderStates.Set(D3DRENDERSTATE_DESTBLEND, D3DBLEND_INVSRCALPHA);
    CDxStageStates& rcStageStates = m_c3DSurface.m_cStageStates;
    rcStageStates.Set(0, D3DTSS_COLOROP, D3DTOP_SELECTARG1);
    rcStageStates.Set(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
    rcStageStates.Set(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG2);
    rcStageStates.Set(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
    m_pcImageMgr->SetCurrentTexture(m_dwPreRenderTexture, NULL, 0);
    for (unsigned int i = 0; i < m_cPreRenderItems.GetCount(); i++)
    {
        if (m_cPreRenderItems[i].m_pcItem)
            m_acLists[i].Draw(piDevice, 0);
    }
    rcRenderStates.Set(D3DRENDERSTATE_ALPHABLENDENABLE, FALSE);
    rcRenderStates.Set(D3DRENDERSTATE_COLORKEYENABLE, FALSE);
    if (bScene)
        piDevice->EndScene();
}

// FUNCTION: AOA_2_8_0 0x440d90
// ?DrawCursor@CAOAGfx@@QAEXHH_N@Z
void CAOAGfx::DrawCursor(int x, int y, bool bScene)
{
    x--;
    y--;
    SRect rc = m_rcCursor;
    rc.Offset(x, y);
    if ((int)m_uWidth > 800)
    {
        int iGrow = (rc.GetWidth() * (int)m_uWidth + 400) / 800 - rc.GetWidth();
        rc.right += iGrow;
        rc.bottom += iGrow;
    }
    if (rc.right > m_rcClip.right || rc.bottom > m_rcClip.bottom)
        return;
    CDxTex* psFrame = GetImageMgr()->GetTexture(m_dwCursorTexture, NULL);
    if (!psFrame)
        return;
    CDxStageStates& rcStageStates = m_c3DSurface.m_cStageStates;
    CDxRenderStates& rcRenderStates = m_c3DSurface.m_cRenderStates;
    IDirect3DDevice7* piDevice = m_c3DSurface.m_pDevice;
    rcRenderStates.Set(D3DRENDERSTATE_COLORKEYENABLE, TRUE);
    rcRenderStates.Set(D3DRENDERSTATE_ALPHABLENDENABLE, FALSE);
    rcRenderStates.Set(D3DRENDERSTATE_ZENABLE, D3DZB_FALSE);
    rcRenderStates.Set(D3DRENDERSTATE_CLIPPING, FALSE);
    rcStageStates.Set(0, D3DTSS_MINFILTER, D3DTFN_LINEAR);
    rcStageStates.Set(0, D3DTSS_MAGFILTER, D3DTFG_LINEAR);
    rcStageStates.Set(0, D3DTSS_COLOROP, D3DTOP_SELECTARG1);
    rcStageStates.Set(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
    rcStageStates.Set(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);
    rcStageStates.Set(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
    if (bScene)
        piDevice->BeginScene();
    psFrame->Select(0);
    m_cCursorQuad.SetPosition(0, &rc, 0.0f, 1.0f);
    m_cCursorQuad.Draw(piDevice, 0);
    if (bScene)
        piDevice->EndScene();
    rcRenderStates.Set(D3DRENDERSTATE_ALPHABLENDENABLE, FALSE);
    rcRenderStates.Set(D3DRENDERSTATE_COLORKEYENABLE, FALSE);
    rcRenderStates.Set(D3DRENDERSTATE_ZENABLE, D3DZB_TRUE);
    rcRenderStates.Set(D3DRENDERSTATE_CLIPPING, TRUE);
}

// FUNCTION: AOA_2_8_0 0x440f60
// ?ShowCounter@CAOAGfx@@QAEXKKH@Z
void CAOAGfx::ShowCounter(DWORD dwUnused1, DWORD dwUnused2, int iValue)
{
    static int s_iLast = 0;     // 0x5e2f74
    if (!m_bActive || s_iLast == iValue)
        return;
    s_iLast = iValue;
    POINT pt;
    pt.y = m_uHeight - 0x1c;
    pt.x = 0x16;
    m_pTextMgr->PlaceNumber(0, m_cHudTexts[0], iValue, 0xff637de7, 0x10, &pt, false, 2);
}

// FUNCTION: AOA_2_8_0 0x440fd0
// ?AddShipLabel@CAOAGfx@@QAEXPAVCSceneObj@@PAVCGfxObj@@@Z
void CAOAGfx::AddShipLabel(CSceneObj* pcSystems, CGfxObj* pcLabel)
{
    if (pcLabel->m_fRadius > 400.0f)
        m_pcBillboardMgr->Add(pcLabel);
    if (pcSystems->m_iObjClass == OBJCLASS_UNK5002)
    {
        CDxCapShipMesh* pcMesh = new CDxCapShipMesh;
        m_pcObjMgr->Add(pcMesh);
        pcMesh->SetShip(pcSystems, pcLabel);
    }
    else
        m_pcObjMgr->AddRef(pcLabel, false);
    m_pcMeshMgr->SortByTexture();
}

// FUNCTION: AOA_2_8_0 0x441090
// ?AddZone@CAOAGfx@@QAEXPBVCGfxBox@@@Z
void CAOAGfx::AddZone(const CGfxBox* pcBox)
{
    if (!m_bActive)
        return;
    for (unsigned int i = 0; i < m_aZones.GetCount(); i++)
    {
        const CVector& rvMin = m_aZones[i].m_cBox.m_vMin;
        const CVector& rvMax = m_aZones[i].m_cBox.m_vMax;
        if (rvMin.x == pcBox->m_vMin.x && rvMin.y == pcBox->m_vMin.y && rvMin.z == pcBox->m_vMin.z
            && rvMax.x == pcBox->m_vMax.x && rvMax.y == pcBox->m_vMax.y && rvMax.z == pcBox->m_vMax.z)
            return;
    }

    CGfxZone& rcZone = m_aZones[m_aZones.AddNew(1)];
    rcZone.m_cBox = *pcBox;
    rcZone.m_bInUse = true;
    if ((BYTE)g_cLoginInfo.m_sFlags.m_bSimpleSafeZone)
    {
        rcZone.m_bFrame = true;
        rcZone.m_cFrame.SetBox(&rcZone.m_cBox, 0xff0000ff);
        rcZone.m_cCube.InitSimple(&rcZone.m_cBox);
        rcZone.m_cCube.LoadTexture();
    }
    else
    {
        rcZone.m_bFrame = false;
        rcZone.m_cCube.InitWavy(&rcZone.m_cBox);
        rcZone.m_cCube.LoadTexture();
    }
    m_bZones = true;
}

// FUNCTION: AOA_2_8_0 0x4411f0
// ?DrawZones@CAOAGfx@@QAEXXZ
void CAOAGfx::DrawZones()
{
    if (!m_bZones || !m_bShowZones)
        return;

    m_pcImageMgr->UnbindAll();
    IDirect3DDevice7* piDevice = m_c3DSurface.m_pDevice;
    piDevice->SetTransform(D3DTRANSFORMSTATE_WORLD, &IdentityMatrix());
    CDxStageStates& rcStageStates = m_c3DSurface.m_cStageStates;
    if ((BYTE)g_cLoginInfo.m_sFlags.m_bSimpleSafeZone)
    {
        rcStageStates.Set(0, D3DTSS_COLOROP, D3DTOP_SELECTARG2);
        rcStageStates.Set(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
    }
    else
    {
        rcStageStates.Set(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
        rcStageStates.Set(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
        rcStageStates.Set(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
    }
    rcStageStates.Set(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);
    rcStageStates.Set(0, D3DTSS_ALPHAARG1, D3DTA_DIFFUSE);
    for (unsigned int i = 0; i < m_aZones.GetCount(); i++)
    {
        m_pcImageMgr->UnbindAll();
        CGfxZone& rcZone = m_aZones[i];
        if (rcZone.m_bInUse)
        {
            if (rcZone.m_bFrame)
                rcZone.m_cFrame.Draw(piDevice, false);
            else
                rcZone.m_cCube.Draw(piDevice);
        }
    }
}

// FUNCTION: AOA_2_8_0 0x441a90
// ?GetMeshMgr@CAOAGfx@@QAEPAVCDxMeshMgr@@XZ
CDxMeshMgr* CAOAGfx::GetMeshMgr()
{
    return m_pcMeshMgr;
}

// The start of the TGA file that a screenshot becomes. Not TgaReader.hpp's STgaHeader: the map fields are cut
// differently, and the function stores its own size in one of them.
struct SShotTgaHeader                                       // 0x12 bytes
{
    BYTE m_byIdLength;           // +0x00
    BYTE m_byColorMap;           // +0x01
    BYTE m_byImageType;          // +0x02 2: true color
    WORD m_wMapStart;            // +0x04
    BYTE m_byMapLength;          // +0x06
    BYTE m_byMapBits;            // +0x07
    WORD m_wX;                   // +0x08
    WORD m_wY;                   // +0x0a
    WORD m_wWidth;               // +0x0c
    WORD m_wHeight;              // +0x0e
    BYTE m_byBits;               // +0x10
    BYTE m_byFlags;              // +0x11 0x20: from the top
};

// a 5-6-5 pixel as 5-5-5
inline WORD To555(WORD wPixel) { return ((wPixel >> 1) & 0x7fe0) | (wPixel & 0x1f); }

// FUNCTION: AOA_2_8_0 0x441300
// ?CaptureScreenImage@CAOAGfx@@QAEXPBD@Z
void CAOAGfx::CaptureScreenImage(const char* pcFile)
{
    CDxSurface* pcScreen = &m_cPrimary;
    CDxSurface cImage;
    DWORD dwHeight = pcScreen->m_dwSurfHeight;
    DWORD dwWidth = pcScreen->m_dwSurfWidth;
    IDirectDrawSurface7* piLike = pcScreen->GetSurface(-1).piDxSurface;
    if (!cImage.CreateLike(piLike, dwWidth, dwHeight, false, true))
    {
        g_cLog.Printf("(Error::CaptureScreenImage) unable to create screen compatible surface.");
        return;
    }
    DDBLTFX sBltFx;
    memset(&sBltFx, 0, sizeof(sBltFx));
    sBltFx.dwSize = sizeof(sBltFx);
    IDirectDrawSurface7* piImage = cImage.m_cSurfaceList[0].piDxSurface;
    IDirectDrawSurface7* piScreen = pcScreen->m_cSurfaceList[0].piDxSurface;
    HRESULT hr = piScreen->Blt(NULL, piImage, NULL, 0, &sBltFx);
    if (FAILED(hr))
    {
        g_cLog.Printf("(Error::CaptureScreenImage) unable to blt screen contents HRESULT(%s)", DxErrorString(hr));
        return;
    }

    SShotTgaHeader sHeader;
    sHeader.m_byIdLength = 0;
    sHeader.m_byColorMap = 0;
    sHeader.m_byImageType = 2;
    sHeader.m_wMapStart = sizeof(sHeader);
    sHeader.m_byMapLength = 0;
    sHeader.m_byMapBits = 0;
    sHeader.m_wX = 0;
    sHeader.m_wY = 0;
    sHeader.m_wWidth = (WORD)pcScreen->GetSurfWidth();
    sHeader.m_wHeight = (WORD)pcScreen->GetSurfHeight();
    unsigned int uBits = m_uBitCount;
    sHeader.m_byBits = (BYTE)uBits;
    sHeader.m_byFlags = 0x20;
    CDataFile cFile(pcFile, FILE_BINARY | FILE_WRITE);
    if (!cFile.m_bLoaded)
    {
        g_cLog.Printf("(Error::CaptureScreenImage) unable to create output file(%s).", pcFile);
        return;
    }
    char* pcPixels = (char*)pcScreen->Lock(true, -1, NULL);
    if (!pcPixels)
    {
        g_cLog.Printf("(Error::CaptureScreenImage) unable to lock surface.");
        return;
    }
    long lPitch = pcScreen->GetSurface(-1).sDDSD.lPitch;
    if (lPitch != sHeader.m_wWidth * (sHeader.m_byBits >> 3))
    {
        // row by row
        cFile.Write((const char*)&sHeader, sizeof(sHeader));
        if (pcScreen->GetSurface(-1).m_dwBitCounts == 0x565)
        {
            int iRow = sHeader.m_wWidth * (sHeader.m_byBits >> 3);
            int iSkip = (pcScreen->GetSurface(-1).sDDSD.lPitch - iRow) / sizeof(WORD);
            std::vector<WORD> cRow(sHeader.m_wWidth);
            WORD* pwPixels = (WORD*)pcPixels;
            for (unsigned int y = 0; y < sHeader.m_wHeight; y++)
            {
                for (unsigned int x = 0; x < sHeader.m_wWidth; x++)
                    cRow[x] = To555(*pwPixels++);
                pwPixels += iSkip;
                cFile.Write((const char*)&cRow[0], iRow);
            }
        }
        else
        {
            int iRow = sHeader.m_wWidth * (sHeader.m_byBits >> 3);
            const char* pcRow = pcPixels;
            for (unsigned int y = 0; y < sHeader.m_wHeight; y++)
            {
                cFile.Write(pcRow, iRow);
                pcRow += pcScreen->GetSurface(-1).sDDSD.lPitch;
            }
        }
    }
    else
    {
        cFile.Write((const char*)&sHeader, sizeof(sHeader));
        unsigned int uFormat = pcScreen->GetBitCounts();
        unsigned int uBytes = pcScreen->m_uBytesPerPixel;
        if (uFormat == 0x565)
        {
            WORD* pwPixels = (WORD*)pcPixels;
            unsigned int uPixels = sHeader.m_wHeight * sHeader.m_wWidth * uBytes / sizeof(WORD);
            std::vector<WORD> cPixels(uPixels);
            // (every pixel gets the first one's color)
            for (unsigned int i = 0; i < uPixels; i++)
                cPixels[i] = To555(*pwPixels);
            cFile.Write((const char*)&cPixels[0], uPixels * sizeof(WORD));
        }
        else
            cFile.Write(pcPixels, sHeader.m_wHeight * sHeader.m_wWidth * uBytes);
    }
    cFile.Close();
    pcScreen->Unlock(-1, NULL);
}
// SYNTHETIC: AOA_2_8_0 0x4170b0
// ??_ECMeshStageStates@@QAEPAXI@Z
