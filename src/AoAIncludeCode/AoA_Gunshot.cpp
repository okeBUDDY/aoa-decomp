// Original: Z:\Src\AoAIncludeCode\AoA_Gunshot.cpp
// The gunshot manager (g_pcGunShotsMgr): shots in flight and the shot tunables.
#include "Str.hpp"
#include "WinTypes.hpp"
#include "AoAGame.h"
#include "GfxObj.hpp"
#include "Params.hpp"
#include "AoA_Gunshot.hpp"
#include "GunSystemData.hpp"
#include "AOAStationDlg.h"
#include "ClientComm.h"
#line 13 "Z:\\Src\\AoAIncludeCode\\AoA_Gunshot.cpp"

// Nothing in the exe reads these (placeholder name).
static char* s_apcShotNames[] =         // 0x5cec40
{
    "Shot 250", "Shot 280", "Shot 310", "Shot 360", "Shot 410", "Shot 460", "Shot 550",
    "Shot 650", "Shot 750", "Shot 850"
};

// FUNCTION: AOA_2_8_0 0x490a40
// ??0CGunshotMgr@@QAE@XZ
CGunshotMgr::CGunshotMgr()
{
    m_pcNotify = NULL;
}

// SYNTHETIC: AOA_2_8_0 0x490a80
// ??_GCGunshotMgr@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x490aa0
// ??1CGunshotMgr@@UAE@XZ
// FUNCTION: AOA_2_8_0 0x44ae40
// ??1CGameView@@UAE@XZ
CGunshotMgr::~CGunshotMgr()
{
}

// FUNCTION: AOA_2_8_0 0x490bb0
// ?LoadParams@CGunshotMgr@@QAEXXZ
void CGunshotMgr::LoadParams()
{
    if (g_pcWorld)
    {
        g_pcWorld->m_pParams->GetValue("DEFAULTGUNSHOTPROJPLANE", &m_fProjPlane);
        g_pcWorld->m_pParams->GetValue("MINTARGETBOUNTYBEFORESCOREACCUM", &m_fMinTargetBounty);
        g_pcWorld->m_pParams->GetValue("SCOREACCUMFACTOR", &m_fScoreAccumFactor);
        g_pcWorld->m_pParams->GetValue("SHOTPROCESSMINDELTATIME", &m_lMinDeltaTime);
        g_pcWorld->m_pParams->GetValue("MINRADIUSBEFORESCOREACCUM", &m_fMinRadius);
    }
    else
    {
        m_fProjPlane = 512.0f;
        m_fMinTargetBounty = 2.0f;
        m_fScoreAccumFactor = 0.05f;
        m_lMinDeltaTime = 125;
        m_fMinRadius = 1500.0f;
    }
    ApplyProjPlane(m_fProjPlane);
}

// FUNCTION: AOA_2_8_0 0x490c90
// ?SetNotify@CGunshotMgr@@QAEXPAVCGunshotNotify@@@Z
void CGunshotMgr::SetNotify(CGunshotNotify* pcNotify)
{
    if (m_pcNotify == pcNotify)
        return;
#line 108
    AOA_ASSERT(pcNotify);
    AOA_ASSERT(m_pcNotify == NULL);
    m_pcNotify = pcNotify;
}

#line 113
// FUNCTION: AOA_2_8_0 0x490d00
// ?ClearNotify@CGunshotMgr@@QAEXPAVCGunshotNotify@@@Z
void CGunshotMgr::ClearNotify(CGunshotNotify* pcNotify)
{
    if (pcNotify && m_pcNotify)
    {
#line 119
        AOA_ASSERT(m_pcNotify == pcNotify);
        m_pcNotify = NULL;
    }
}

// FUNCTION: AOA_2_8_0 0x490d50
// ?OnObjectGfxChanged@CGunshotMgr@@UAEXPAVCGameShip@@_N@Z
void CGunshotMgr::OnObjectGfxChanged(CGameShip* pcShip, bool bSelf)
{
    AddTarget(pcShip);
}

// FUNCTION: AOA_2_8_0 0x490d60
// ?OnObjectRemoved@CGunshotMgr@@UAEXPAVCGameShip@@@Z
void CGunshotMgr::OnObjectRemoved(CGameShip* pcShip)
{
    for (CLinkIDNode<CGunshot, unsigned int>* pcNode = m_cShots.m_pcFirstNode;
         pcNode != NULL; pcNode = pcNode->m_pcNext)
    {
        CGunshot* pcShot = pcNode->m_pcItem;
        int i = 0;
        for (unsigned int n = pcShot->m_cTargets.m_uCount; n > 0; n--)
        {
            if (pcShot->m_cTargets[i].m_pcShip == pcShip)
                pcShot->m_cTargets.Remove(i, i);
            else
                i++;
        }
    }
}

// FUNCTION: AOA_2_8_0 0x490ea0
// ?OnSelfRemoved@CGunshotMgr@@UAEXPAVCGameShip@@_N@Z
void CGunshotMgr::OnSelfRemoved(CGameShip* pcShip, bool bSelf)
{
    for (CLinkIDNode<CGunshot, unsigned int>* pcNode = m_cShots.m_pcFirstNode;
         pcNode != NULL; pcNode = pcNode->m_pcNext)
    {
        CGunshot* pcShot = pcNode->m_pcItem;
        int i = 0;
        for (unsigned int n = pcShot->m_cTargets.m_uCount; n > 0; n--)
        {
            if (pcShot->m_cTargets[i].m_pcShip == pcShip)
                pcShot->m_cTargets.Remove(i, i);
            else
                i++;
        }
    }
}

// FUNCTION: AOA_2_8_0 0x490fe0
// ?SetProjPlane@CGunshotMgr@@QAEXM@Z
void CGunshotMgr::SetProjPlane(float fProjPlane)
{
    ApplyProjPlane(fProjPlane);
}

// FUNCTION: AOA_2_8_0 0x491000
// ?TargetScore@CGunshotMgr@@QAEMPAVCGunshot@@PAVCGameShip@@@Z
float CGunshotMgr::TargetScore(CGunshot* pcShot, CGameShip* pcShip)
{
    float fScore = 25.0f;
    CGfxObj* pcLabel = pcShip->m_pLabel;
    float fDist;
    if (pcShot->m_bUnk60)
        fDist = pcLabel->m_fDist;
    else
    {
        float fX = pcLabel->m_cNode.m_cFrame.m_vPos.x - pcShot->m_vOrigin.x;
        float fY = pcLabel->m_cNode.m_cFrame.m_vPos.y - pcShot->m_vOrigin.y;
        float fZ = pcLabel->m_cNode.m_cFrame.m_vPos.z - pcShot->m_vOrigin.z;
        fDist = (float)sqrt(fX * fX + fY * fY + fZ * fZ);
    }
    float fUnk164 = pcLabel->m_fRadius;
    if (pcShip->m_bMissile)
    {
        fScore = 45.0f - fUnk164;
        if (fScore < 0.0f)
            fScore = 0.0f;
        float fDist2 = fDist + fDist;
        if (fDist2 > 3500.0f)
            fScore += (1.0f - 3500.0f / fDist2) * (fUnk164 * 2.5f);
    }
    else if (fDist > 3500.0f && fUnk164 < 500.0f)
        return (1.0f - 3500.0f / fDist) * (fUnk164 * 0.45f);
    return fScore;
}

// FUNCTION: AOA_2_8_0 0x491110
// ?InReach@CGunshotMgr@@QAE_NPAVCGunshot@@PAVCGameShip@@@Z
// CVector::Set stays a call here because six or more inline calls follow the subtraction.
bool CGunshotMgr::InReach(CGunshot* pcShot, CGameShip* pcShip)
{
    CGfxObj* pcLabel = pcShip->m_pLabel;
    if (pcLabel != NULL && pcShip->m_bActive && !pcShip->m_bChaseTarget && pcShip->m_bEnabled &&
        pcShip->m_dwNetId != pcShot->m_dwOwner)
    {
        float fLeft = (pcShot->m_dwLifetime - pcShot->m_dwAge) / 1000.0f;
        float fRange = fLeft * pcShot->m_fSpeed;
        CVector vDir;
        vDir = (const CVector&)pcLabel->m_cNode.m_cFrame.m_vPos - (const CVector&)pcShot->m_vPos;
        float fDist = vDir.Normalize();
        float fAlong = vDir.Dot((const CVector&)pcShot->m_vDir) * fDist;
        pcLabel = pcShip->GetLabel();
        if (pcLabel != NULL)
        {
            float fUnk164 = pcLabel->GetRadius();
            float fExtra;
            if (pcShip->m_bMissile || fUnk164 < 35.0f)
                fExtra = (45.0f - fUnk164) * 2.5f;
            else
                fExtra = fUnk164;
            if (fExtra > 500.0f)
                fExtra = 0.0f;
            float fRadius = pcLabel->GetVelocity().GetLength() * fLeft + (fUnk164 + fExtra);
            if ((fAlong > 0.0f || -fAlong <= fRadius) && (fRange >= fAlong || fAlong - fRadius <= fRange) &&
                Sqr(fDist) - Sqr(fAlong) <= Sqr(fRadius))
                return true;
        }
    }
    return false;
}

// FUNCTION: AOA_2_8_0 0x491340
// ?AddTarget@CGunshotMgr@@QAEXPAVCGameShip@@@Z
void CGunshotMgr::AddTarget(CGameShip* pcShip)
{
    if (pcShip->m_pLabel == NULL)
        return;
    for (CLinkIDNode<CGunshot, unsigned int>* pcNode = m_cShots.m_pcFirstNode;
         pcNode != NULL; pcNode = pcNode->m_pcNext)
    {
        CGunshot* pcShot = pcNode->m_pcItem;
        // the original tests entry uFound (always 0 here), not entry i
        unsigned int uFound = 0;
        for (unsigned int i = 0; i < pcShot->m_cTargets.m_uCount && !uFound; i++)
        {
            if (pcShot->m_cTargets[uFound].m_pcShip == pcShip)
                uFound = i;
        }
        if (!uFound && InReach(pcShot, pcShip))
        {
            SGunshotTarget* pcTarget = &pcShot->m_cTargets[pcShot->m_cTargets.Add(1, NULL)];
            pcTarget->m_pcShip = pcShip;
            pcTarget->m_fScore = TargetScore(pcShot, pcShip);
        }
    }
}

// Every ship in reach of a new shot becomes one of its targets.
inline void CGunshotMgr::AddTarget(CGunshot*& pcShot, CGameShip* pcShip)
{
    if (pcShip->m_pLabel != NULL && InReach(pcShot, pcShip))
    {
        SGunshotTarget& rsTarget = pcShot->m_cTargets[pcShot->m_cTargets.Add(1, NULL)];
        rsTarget.m_pcShip = pcShip;
        rsTarget.m_fScore = TargetScore(pcShot, pcShip);
    }
}

// GLOBAL: AOA_2_8_0 0x5e393c
static DWORD s_dwLastAdvance;
DWORD g_adwUnused3[4];                          // 0x5e3940 nothing in the exe refers to it (placeholder name)

// FUNCTION: AOA_2_8_0 0x4913f0
// ?Advance@CGunshotMgr@@QAEXK@Z
void CGunshotMgr::Advance(DWORD dwTime)
{
    DWORD dwDelta = dwTime - s_dwLastAdvance;
    float fSecs = dwDelta / 1000.0f;
    s_dwLastAdvance = dwTime;
    CLinkIDNode<CGunshot, unsigned int>* pcNode = m_cShots.m_pcFirstNode;
    while (pcNode != NULL)
    {
        CGunshot* pcShot = pcNode->m_pcItem;
        pcShot->m_dwAge += dwDelta;
        if (pcShot->m_dwAge > pcShot->m_dwLifetime)
        {
            CLinkIDNode<CGunshot, unsigned int>* pcExpired = pcNode;
            pcNode = pcNode->m_pcNext;
            if (pcExpired)
                delete pcExpired;
            continue;
        }
        if (pcShot->m_bProcess)
            pcShot->m_vLastPos = pcShot->m_vPos;
        pcShot->m_vPos += pcShot->m_vDir * (fSecs * pcShot->m_fSpeed);
        if (pcShot->m_dwLastProcess + m_lMinDeltaTime < dwTime)
        {
            float fX = pcShot->m_vPos.x - pcShot->m_vLastPos.x;
            float fY = pcShot->m_vPos.y - pcShot->m_vLastPos.y;
            float fZ = pcShot->m_vPos.z - pcShot->m_vLastPos.z;
            pcShot->m_dwLastProcess = dwTime;
            pcShot->m_bProcess = true;
            // this grouping is what reproduces the original's FPU order
            pcShot->m_fTravel = (float)sqrt(fY * fY + (fZ * fZ + fX * fX));
        }
        else
            pcShot->m_bProcess = false;
        pcNode = pcNode->m_pcNext;
    }
}

// FUNCTION: AOA_2_8_0 0x491520
// ?Add@CGunshotMgr@@QAEXPAVCGameShip@@PAVCGunSystemData@@@Z
void CGunshotMgr::Add(CGameShip* pcShooter, CGunSystemData* pcGun)
{
    if (pcShooter == NULL || pcGun == NULL)
    {
        g_cLog.Printf("PANIC[CGunshot::Add]:: NULL argument(s) owner(0x%x) Sys(0x%x)", pcShooter, pcGun);
        return;
    }
    CGfxItemBase* pcItem = (CGfxItemBase*)pcGun->LookUpLink(ceLinkSystemItem);
    if (pcItem == NULL)
    {
        g_cLog.Printf("PANIC[CGunshot::Add]:: Gun system is NOT linked to any gfx item. Owner(%s) Gun(%s)",
                      pcShooter->m_szName, pcGun->m_cName.Str());
        return;
    }
    CGunshot* pcShot = m_cShots.AddNode()->m_pcItem;
    pcShot->m_pcShooter = pcShooter;
    pcShot->m_dwOwner = pcShooter->m_dwNetId;
    pcShot->m_bUnk60 = pcShot->m_dwOwner == g_pcWorld->GetSelf()->m_dwNetId;
    pcShot->m_dwCaliber = pcGun->GetCaliber();
    pcShot->m_dwMuzzleSpeed = pcGun->m_usMuzzleSpeed;
    pcShot->m_dwSystemId = pcGun->m_dwId;
    pcShot->m_usDamage = pcGun->m_usDamage;
    pcShot->m_fDamageScale = pcGun->GetDamageScale();
    pcShot->m_dwLifetime = pcGun->m_usShotLife;
    pcShot->m_iGrade = (char)pcGun->m_iGrade;
    pcShot->m_dwAge = 0;
    pcShot->m_dwLastProcess = g_cFrameStats.m_dwTime;
    pcShot->m_bProcess = true;
    CVector vAim;
    vAim = pcItem->GetWorldDirRef();
    if (pcGun->m_dwGunType != ceSystemTurret)
    {
        CVector vOff;
        vOff.x = -pcItem->m_cNode.m_cFrame.m_vPos.x;
        vOff.y = -(float)(pcItem->m_cNode.m_cFrame.m_vPos.y);
        vOff.z = 5000.0f - pcItem->m_cNode.m_cFrame.m_vPos.z;
        pcItem->GetWorldMatrix()->Transform(&vOff);
        vAim += vOff;
    }
    else
        g_cBeams.Fire(pcGun, pcItem);
    ((CVector&)pcShot->m_vRight).Set(0.0f, 1.0f, 0.0f);
    vAim.Normalize();
    ((CVector&)pcShot->m_vRight).CrossWith(vAim);
    ((CVector&)pcShot->m_vRight).Normalize();
    pcShot->m_vUp = vAim;
    ((CVector&)pcShot->m_vUp).CrossWith((CVector&)pcShot->m_vRight);
    ((CVector&)pcShot->m_vUp).Normalize();
    pcShot->m_vAim = vAim;
    pcShot->m_vDir = vAim * (float)pcGun->m_usMuzzleSpeed;
    CVector vShip(pcShooter->m_sState.m_vVelocity.x, pcShooter->m_sState.m_vVelocity.y, pcShooter->m_sState.m_vVelocity.z);
    ((CVector&)pcShot->m_vDir) += vShip;
    pcShot->m_fSpeed = ((CVector&)pcShot->m_vDir).GetLenRoot();
    ((CVector&)pcShot->m_vDir).Normalize();
    const D3DVECTOR& rvPos = *pcItem->GetWorldPos();
    pcShot->SetPos(rvPos);
    pcShot->SetTravel(0.0f);
    pcShot->m_vOrigin = pcShot->m_vPos;

    unsigned int i;
    for (i = 0; i < g_pcWorld->m_usMaxObjects; i++)
        AddTarget(pcShot, g_pcWorld->GetShip(i));
    for (CGameShip* pcShip = g_pcWorld->m_pShips->m_pFirst; pcShip != NULL; pcShip = pcShip->m_pNext)
        AddTarget(pcShot, pcShip);
    for (i = 0; i < g_pcWorld->m_ucMaxPlayers; i++)
    {
        CPlayer* pcSelf = &g_pcWorld->m_acSelf[i];
        AddTarget(pcShot, pcSelf);
    }
    if (g_pcWorld->m_pcWatchShip == NULL)
        return;
    if (pcShot->m_bUnk60)
        g_pcWorld->m_lSelfShots++;
    if (pcShooter == g_pcWorld->m_pcWatchShip)
        g_pcWorld->m_lWatchShots++;
    g_cLog.Printf("Me[%ld] %s[%ld]", g_pcWorld->m_lSelfShots, g_pcWorld->m_pcWatchShip->m_szName,
                  g_pcWorld->m_lWatchShots);
}

#line 395
// Template instantiations emitted in this obj (code in UtilCode\LinkList.hpp):
// TEMPLATE: AOA_2_8_0 0x492650
// ?AddNode@?$CLinkIDList@VCGunshot@@I@@QAEPAV?$CLinkIDNode@VCGunshot@@I@@XZ
// SYNTHETIC: AOA_2_8_0 0x492800
// ??_G?$CLinkIDNode@VCGunshot@@I@@UAEPAXI@Z
// VTABLE: AOA_2_8_0 0x59d268
// class CLinkIDNode<CGunshot, unsigned int>
// FUNCTION: AOA_2_8_0 0x492930
// ??1CGunshot@@QAE@XZ

// FUNCTION: AOA_2_8_0 0x491b70
// ?Update@CGunshotMgr@@QAEXXZ
void CGunshotMgr::Update()
{
    CGfxHitTest sHit;
    sHit.m_bMeshes = true;
    sHit.m_fRadius = 0.0f;
    sHit.m_fMaxDist = 500.0f;
    sHit.m_bSpheres = true;
    sHit.m_bFirstOnly = true;
    CPlayer* pcSelf = g_pcWorld->GetSelf();
    if (pcSelf != NULL && pcSelf->m_pLabel != NULL)
    {
        for (CLinkIDNode<CGfxMesh, unsigned int>* pcLink = pcSelf->m_pLabel->m_cMeshes.m_pcFirstNode;
             pcLink != NULL; pcLink = pcLink->m_pcNext)
            pcLink->m_pcItem->SetItemVisible(true);
    }
    CLinkIDNode<CGunshot, unsigned int>* pcNode = m_cShots.m_pcFirstNode;
    while (pcNode != NULL)
    {
        CGunshot* pcShot = pcNode->m_pcItem;
        if (!pcShot->m_bProcess)
        {
            pcNode = pcNode->m_pcNext;
            continue;
        }
        CLinkIDNode<CGunshot, unsigned int>* pcSpent = NULL;
        for (unsigned int i = 0; i < pcShot->m_cTargets.m_uCount; i++)
        {
            SGunshotTarget& rsTarget = pcShot->m_cTargets[i];
            CGameShip* pcObj = rsTarget.m_pcShip;
#line 602
            AOA_ASSERT(pcObj);
            CGfxObj* pcLabel = pcObj->m_pLabel;
            if (pcLabel == NULL)
                continue;
            if (pcObj->GetNetId() == pcShot->m_dwOwner && !pcObj->m_bHitBySelf)
                continue;
            if (pcObj != pcSelf && !pcLabel->m_bEnabled)
                continue;
            if (pcObj->m_bMissile)
            {
                sHit.m_bList = true;
                sHit.m_fRadius = TargetScore(pcShot, rsTarget.m_pcShip);
            }
            else
            {
                sHit.m_bList = false;
                sHit.m_fRadius = rsTarget.m_fScore;
            }
            if (pcObj->m_iTerrainType >= 8 && pcObj->m_iTerrainType <= 10)
                continue;
            if (!HitTest(pcShot, pcObj, pcLabel, &sHit))
                continue;
            pcObj->m_dwLastHitTime = g_cFrameStats.m_dwTime;
            if (g_pcSound->IsAudible(6, &g_pcWorld->GetSelf()->m_sState, &pcObj->m_sState))
                g_pcSound->Play(6, 0, 1);
            pcObj->SetAttacker(pcShot->m_dwOwner);
            pcObj->m_dwLastAttacker = pcShot->m_dwOwner;
            if (!pcObj->m_bTerrain && pcObj->m_pLabel != NULL && pcObj->m_pLabel->m_fRadius < 1000.0f)
                g_pcFlightEngine->Start(&pcObj->m_sState.m_sShake, 0.025f, 1.0f, 0.8f);
            CGameShip* pcShooter = pcShot->m_pcShooter;
            float fScale = pcShot->m_fDamageScale;
            float fDamage = pcShot->m_usDamage;
            if (pcShooter == g_pcWorld->GetSelf())
                DoFromSelfTrivia((CPlayer*)pcShooter, pcObj, fDamage, fScale);
            float fMul = 1.0f;
            if (pcObj == g_pcWorld->GetSelf() && !pcShooter->m_bTerrain)
            {
                char cMod = (char)pcShooter->m_fDamageMod;
                if (cMod < 0)
                    fMul = 1.0f - cMod * -0.01f;
            }
            fScale = fMul * fScale;
            pcObj->TakeDamage(fDamage, fScale);
            pcObj->SetAttacker(pcShooter->GetNetId());
            if (pcObj == g_pcWorld->GetSelf())
                g_pcWorld->m_pcHitTakenLog->AddEntry(pcShot->m_dwOwner, (char)pcShot->m_dwSystemId);
            else if (pcShot->m_bUnk60)
            {
                g_pcWorld->IncShotsHit();
                if (pcObj->m_bLogHits)
                    g_pcWorld->GetHitLog()->AddEntry(pcObj->GetNetId(), (char)pcShot->m_dwSystemId);
            }
            g_pcComm->SetNextEvent(6);
            if (pcLabel->m_fRadius < sHit.m_fMaxDist)
            {
                pcShot->m_usDamage = 0;
                pcShot->m_fDamageScale = 0;
            }
            if (pcShot->m_usDamage == 0)
            {
                pcSpent = pcNode;
                break;
            }
        }
        pcNode = pcNode->m_pcNext;
        if (pcSpent != NULL)
            delete pcSpent;
    }
    if (pcSelf != NULL && pcSelf->m_pLabel != NULL)
    {
        for (CLinkIDNode<CGfxMesh, unsigned int>* pcLink = pcSelf->m_pLabel->m_cMeshes.m_pcFirstNode;
             pcLink != NULL; pcLink = pcLink->m_pcNext)
            pcLink->m_pcItem->SetItemVisible(false);
    }
}

// The system an item belongs to, if any.
static inline CShipSystem* GetItemSystem(CGfxItemBase* pcItem)
{
    return (CShipSystem*)(CLifeLinkItem*)pcItem->FindLink(ceLinkItemSystem);
}

inline void CGunshotMgr::Notify(CGfxItemBase* pcItem, CGunshot* pcShot, SGfxHit* psHit)
{
    if (m_pcNotify)
        m_pcNotify->OnHit(g_cFrameStats.m_dwTime, pcItem, pcShot, psHit);
}

#line 690
// Whether a shot hits the ship on its way since the last test. Far off the
// ship's sphere is enough; near by the shot goes through the systems it meets,
// losing some of its strength to each, until one stops it or it meets the hull.
// FUNCTION: AOA_2_8_0 0x491fb0
// ?HitTest@CGunshotMgr@@QAE_NPAVCGunshot@@PAVCGameShip@@PAVCGfxItemBase@@PAVCGfxHitTest@@@Z
// NEAR MISS: 51 bytes: pcShot is in ebp from the second test on in the exe, in esi here.
// It weighs less there: a block ends between the copy of the list and the test (a probe with a
// test at that place gives the right registers), but no wording found leaves no code.
// The braces around single statements count: they give the room to expand Remove in the last return.
bool CGunshotMgr::HitTest(CGunshot* pcShot, CGameShip* pcShip, CGfxItemBase* pcItem, CGfxHitTest* pcHit)
{
    if (pcItem->m_fRadius < pcHit->m_fMaxDist)
    {
        bool bHit = pcItem->HitTest((CVector&)pcShot->m_vLastPos, (CVector&)pcShot->m_vAim, pcShot->m_fTravel, pcHit);
        if (bHit)
        {
            Notify(pcItem, pcShot, pcHit->m_cHitItemList.GetList());
        }
        return bHit;
    }
    if (pcShot->m_fTravel >= 0.01f)
    {
        CGfxHitTest cHit;
        cHit.SetDummies(true);
        cHit.SetMeshes(true);
        cHit.m_fMaxDist = 500.0f;
        cHit.m_bSpheres = true;
        cHit.m_bFirstOnly = false;
        cHit.m_cSkipIds = pcShot->m_cSkipIds;
        bool bTouch;
        {
            CVector& rvPos = (CVector&)pcShot->m_vLastPos;
            float fTravel = pcShot->m_fTravel;
            CVector vAim;
            vAim.x = pcShot->m_vAim.x;
            vAim.y = pcShot->m_vAim.y;
            vAim.z = pcShot->m_vAim.z;
            bTouch = pcItem->HitTest(rvPos, vAim, fTravel, &cHit);
        }
        if (bTouch == false)
        {
            return false;
        }
        float fPercent = 0;
        float fDamage = pcShot->m_usDamage;
        float fScale = pcShot->m_fDamageScale;
        if (fDamage != 0.0f)
        {
            SGfxHit* psHull = NULL;
            for (unsigned int i = 0; i < cHit.m_cHitItemList.GetCount(); i++)
            {
                SGfxHit* psHit = &cHit.m_cHitItemList[i];
                CGfxItemBase* pcGfxItem = cHit.m_cHitItemList[i].pcGfxItem;
#line 865
                AOA_ASSERT(pcGfxItem);
                pcShot->m_cSkipIds.Add((DWORD&)pcGfxItem);
                if (pcGfxItem->m_eType == CGfxItemBase::ceTypeMesh)
                {
                    psHull = psHit;
                }
                else
                {
                    CShipSystem* pcSystem = (CShipSystem*)(CLifeLinkItem*)pcGfxItem->FindLink(ceLinkItemSystem);
                    if (pcSystem != NULL && pcSystem->m_fLevel > 0.0f)
                    {
                        if (pcSystem->m_iType == ceSystemShield && psHull != NULL)
                        {
                            break;
                        }
                        if (pcSystem->TakeDamage(&fPercent, &fDamage, &fScale))
                        {
                            if (fDamage < 0.0f)
                            {
                                fDamage = 0;
                            }
                            if (fScale < 0.0f)
                            {
                                fScale = 0;
                            }
                            pcShot->m_usDamage = (unsigned short)fDamage;
                            pcShot->m_fDamageScale = fScale;
                            Notify(pcItem, pcShot, psHit);
                            SSystemDamage sEntry;
                            sEntry.m_usSystemId = (unsigned short)pcSystem->GetId();
                            sEntry.m_fCracking = fDamage;
                            sEntry.m_fDeharm = fScale;
                            sEntry.m_pcObj = pcShip;
                            g_pcWorld->AddSystemDamage(sEntry);
                            if (fPercent >= 100.0f)
                            {
                                g_cBeams.OnSystemDestroyed(pcSystem, pcGfxItem);
                            }
                            return true;
                        }
                    }
                }
            }
            if (psHull != NULL)
            {
                Notify(pcItem, pcShot, psHull);
                pcShot->m_usDamage = 0;
                pcShot->m_fDamageScale = 0;
                return true;
            }
            return false;
        }
    }
    return false;
}

// FUNCTION: AOA_2_8_0 0x492470
// ?ShakeShip@CGunshotMgr@@QAEXPAVCGameShip@@@Z
void CGunshotMgr::ShakeShip(CGameShip* pcShip)
{
    if (!pcShip->m_bTerrain && pcShip->m_pLabel != NULL && pcShip->m_pLabel->m_fRadius < 1000.0f)
        g_pcFlightEngine->Start(&pcShip->m_sState.m_sShake, 0.025f, 1.0f, 0.8f);
}

// FUNCTION: AOA_2_8_0 0x4924c0
// ?DoHit@CGunshotMgr@@QAEXPAVCGameShip@@0MM@Z
void CGunshotMgr::DoHit(CGameShip* pcShooter, CGameShip* pcTarget, float fDamage, float fScale)
{
    if (pcShooter == g_pcWorld->GetSelf())
    {
        // the body of DoFromSelfTrivia, repeated here
        CPlayer* pcSelf = (CPlayer*)pcShooter;
        CGamePlayer* pPlayer = pcSelf->m_pPlayer;
        if (pPlayer == NULL)
            g_cLog.Printf("WARNING CGunshot::DoFromSelfTrivia null player info");
        else if (pcTarget->m_fBounty > m_fMinTargetBounty && !pcTarget->m_bInSafeZone &&
                 pcTarget->m_pLabel != NULL && pcTarget->m_pLabel->m_fRadius < m_fMinRadius &&
                 !pcTarget->m_bPrivMode)
        {
            float fScore = pcSelf->m_fBounty;
            fScore += fDamage;
            pPlayer->m_lScore += (long)(fScore * m_fScoreAccumFactor);
        }
    }
    float fMul = 1.0f;
    if (pcTarget == g_pcWorld->GetSelf() && !pcShooter->m_bTerrain)
    {
        char cMod = (char)pcShooter->m_fDamageMod;
        if (cMod < 0)
            fMul = 1.0f - cMod * -0.01f;
    }
    pcTarget->TakeDamage(fDamage, fMul * fScale);
    pcTarget->SetAttacker(pcShooter->GetNetId());
}

// FUNCTION: AOA_2_8_0 0x4925c0
// ?DoFromSelfTrivia@CGunshotMgr@@QAEXPAVCPlayer@@PAVCGameShip@@MM@Z
#pragma auto_inline(off)    // the original calls it
void CGunshotMgr::DoFromSelfTrivia(CPlayer* pcSelf, CGameShip* pcTarget, float fDamage, float fArg)
{
    CGamePlayer* pPlayer = pcSelf->m_pPlayer;
    if (pPlayer == NULL)
    {
        g_cLog.Printf("WARNING CGunshot::DoFromSelfTrivia null player info");
        return;
    }
    if (pcTarget->m_fBounty > m_fMinTargetBounty && !pcTarget->m_bInSafeZone &&
        pcTarget->m_pLabel != NULL && pcTarget->m_pLabel->m_fRadius < m_fMinRadius &&
        !pcTarget->m_bPrivMode)
    {
        float fScore = pcSelf->m_fBounty;
        fScore += fDamage;
        pPlayer->m_lScore += (long)(fScore * m_fScoreAccumFactor);
    }
}
#pragma auto_inline(on)

// Out-of-line copies of inline and template code that the linker kept
// from this obj (or from an earlier obj with the same code):
// FUNCTION: AOA_2_8_0 0x466590
// ??1CGfxHitTest@@QAE@XZ
