// Original: Z:\Src\AoAIncludeCode\AoA_Gunshot.cpp
// The gunshot manager (g_pcGunshots): shots in flight and the shot tunables.
#include "../AoAClientCode/StdAfx.h"
#include "../AoAClientCode/AoAGame.h"
#include "../AoAIncludeCode/Params.hpp"
#include "AoA_Gunshot.hpp"
#include "../AoAClientCode/AOAStationDlg.h"
#include "../AoAClientCode/ClientComm.h"

// FUNCTION: 0x490a40
CGunshotMgr::CGunshotMgr()
{
    m_pcNotify = NULL;
}

// FUNCTION: 0x490a80 ??_GCGunshotMgr@@UAEPAXI@Z
// FUNCTION: 0x490aa0
// FUNCTION: 0x44ae40 ??1CSceneLink@@UAE@XZ
CGunshotMgr::~CGunshotMgr()
{
}

// FUNCTION: 0x490bb0
void CGunshotMgr::LoadParams()
{
    if (g_pGame)
    {
        g_pGame->m_pParams->GetValue("DEFAULTGUNSHOTPROJPLANE", &m_fProjPlane);
        g_pGame->m_pParams->GetValue("MINTARGETBOUNTYBEFORESCOREACCUM", &m_fMinTargetBounty);
        g_pGame->m_pParams->GetValue("SCOREACCUMFACTOR", &m_fScoreAccumFactor);
        g_pGame->m_pParams->GetValue("SHOTPROCESSMINDELTATIME", &m_lMinDeltaTime);
        g_pGame->m_pParams->GetValue("MINRADIUSBEFORESCOREACCUM", &m_fMinRadius);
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

// FUNCTION: 0x490c90
void CGunshotMgr::SetNotify(CGunshotNotify* pcNotify)
{
    if (m_pcNotify == pcNotify)
        return;
#line 108
    AOA_ASSERT(pcNotify);
    AOA_ASSERT(m_pcNotify == NULL);
    m_pcNotify = pcNotify;
}

// FUNCTION: 0x490d00
void CGunshotMgr::ClearNotify(CGunshotNotify* pcNotify)
{
    if (pcNotify && m_pcNotify)
    {
#line 119
        AOA_ASSERT(m_pcNotify == pcNotify);
        m_pcNotify = NULL;
    }
}

// FUNCTION: 0x490d50
void CGunshotMgr::OnShipAdded(CGameShip* pcShip, DWORD dwArg)
{
    AddTarget(pcShip);
}

// FUNCTION: 0x490d60
void CGunshotMgr::OnShipRemoved(CGameShip* pcShip)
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

// FUNCTION: 0x490ea0 ?OnShipKilled@CGunshotMgr@@QAEXPAVCGameShip@@K@Z
void CGunshotMgr::OnShipKilled(CGameShip* pcShip, DWORD dwArg)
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

// FUNCTION: 0x491000
float CGunshotMgr::TargetScore(CGunshot* pcShot, CGameShip* pcShip)
{
    float fScore = 25.0f;
    CGameShipLabel* pcLabel = pcShip->m_pLabel;
    float fDist;
    if (pcShot->m_bUnk60)
        fDist = pcLabel->m_fUnk168;
    else
    {
        float fX = pcLabel->m_cModel.m_cFrame.m_vPos.x - pcShot->m_vOrigin.x;
        float fY = pcLabel->m_cModel.m_cFrame.m_vPos.y - pcShot->m_vOrigin.y;
        float fZ = pcLabel->m_cModel.m_cFrame.m_vPos.z - pcShot->m_vOrigin.z;
        fDist = (float)sqrt(fX * fX + fY * fY + fZ * fZ);
    }
    float fUnk164 = pcLabel->m_fUnk164;
    if (pcShip->m_bUnk1ed)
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

// FUNCTION: 0x491110 ?InReach@CGunshotMgr@@QAE_NPAVCGunshot@@PAVCGameShip@@@Z
bool CGunshotMgr::InReach(CGunshot* pcShot, CGameShip* pcShip)
{
    CGameShipLabel* pcLabel = pcShip->m_pLabel;
    if (pcLabel == NULL || !pcShip->m_bUnk223 || pcShip->m_bChaseTarget || !pcShip->m_bUnk2d5 ||
        pcShip->m_dwNetId == pcShot->m_dwOwner)
        return false;
    float fLeft = (pcShot->m_dwLifetime - pcShot->m_dwAge) * 0.001f;
    float fRange = fLeft * pcShot->m_fSpeed;
    // the original fills a temp with CVector::Set (0x43e660, out of line) and
    // then copies it into a second local; ours drops that copy
    const D3DVECTOR& vPos = pcLabel->m_cModel.m_cFrame.m_vPos;
    CVector vDiff;
    vDiff.Set(vPos.x - pcShot->m_vPos.x, vPos.y - pcShot->m_vPos.y, vPos.z - pcShot->m_vPos.z);
    D3DVECTOR vTo = vDiff;
    float fDist = Magnitude(vTo);
    float fAlong = DotProduct(vTo / fDist, pcShot->m_vDir) * fDist;
    pcLabel = pcShip->m_pLabel;
    if (pcLabel == NULL)
        return false;
    float fUnk164 = pcLabel->m_fUnk164;
    float fExtra = fUnk164;
    if (pcShip->m_bUnk1ed || fUnk164 < 35.0f)
        fExtra = (45.0f - fUnk164) * 2.5f;
    if (fExtra > 500.0f)
        fExtra = 0.0f;
    float fRadius = Magnitude(pcLabel->m_vVelocity) * fLeft + fUnk164 + fExtra;
    if (fAlong <= 0.0f && -fAlong > fRadius)
        return false;
    if (fRange < fAlong && fAlong - fRadius > fRange)
        return false;
    if (fRadius * fRadius < fDist * fDist - fAlong * fAlong)
        return false;
    return true;
}

static DWORD s_dwLastAdvance;                   // 0x5e393c

// FUNCTION: 0x4913f0
void CGunshotMgr::Advance(DWORD dwTime)
{
    DWORD dwDelta = dwTime - s_dwLastAdvance;
    float fSecs = dwDelta * 0.001f;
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

// FUNCTION: 0x490fe0
void CGunshotMgr::SetProjPlane(float fProjPlane)
{
    ApplyProjPlane(fProjPlane);
}

// FUNCTION: 0x491340 ?AddTarget@CGunshotMgr@@QAEXPAVCGameShip@@@Z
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

// FUNCTION: 0x491520
void CGunshotMgr::Add(CGameShip* pcShooter, CGunSystem* pcGun)
{
    if (pcShooter == NULL || pcGun == NULL)
    {
        g_cLog.Printf("PANIC[CGunshot::Add]:: NULL argument(s) owner(0x%x) Sys(0x%x)", pcShooter, pcGun);
        return;
    }
    CGameShipLabel* pcItem = pcGun->m_cGfx.Find(0x51870005);
    if (pcItem == NULL)
    {
        const char* pcName = pcGun->m_pcName;
        if (pcName == NULL)
            pcName = "";
        g_cLog.Printf("PANIC[CGunshot::Add]:: Gun system is NOT linked to any gfx item. Owner(%s) Gun(%s)",
                      pcShooter->m_szName, pcName);
        return;
    }
    CGunshot* pcShot = m_cShots.AddNode()->m_pcItem;
    pcShot->m_pcShooter = pcShooter;
    pcShot->m_dwOwner = pcShooter->m_dwNetId;
    pcShot->m_bUnk60 = pcShot->m_dwOwner == g_pcWorld->GetSelf()->m_dwNetId;
    pcShot->m_dwUnk6c = pcGun->Fn4dbc10();
    pcShot->m_dwMuzzleSpeed = pcGun->m_usSpeed;
    pcShot->m_bUnk68 = pcGun->m_bUnkA4;
    pcShot->m_usDamage = pcGun->m_usDamage;
    pcShot->m_fDamageScale = pcGun->m_fDamageScale;
    pcShot->m_dwLifetime = pcGun->m_usLifetime;
    pcShot->m_iUnk88 = (char)pcGun->m_iUnk15c;
    pcShot->m_dwAge = 0;
    pcShot->m_dwLastProcess = g_cFrameStats.m_dwTime;
    pcShot->m_bProcess = true;
    D3DVECTOR vAim = *pcItem->GetWorldDir();
    D3DVECTOR vOff;
    if (pcGun->m_iType == 0x11)
        g_cBeams.Fire(pcGun, pcItem);
    else
    {
        vOff.x = -pcItem->m_cModel.m_cFrame.m_vPos.x;
        vOff.y = -pcItem->m_cModel.m_cFrame.m_vPos.y;
        vOff.z = 5000.0f - pcItem->m_cModel.m_cFrame.m_vPos.z;
        CFrame* pcFrame = pcItem->GetWorldFrame();
        vAim += D3DVECTOR(vOff.x * pcFrame->m_vRight.x + vOff.y * pcFrame->m_vUp.x + vOff.z * pcFrame->m_vDir.x,
                          vOff.x * pcFrame->m_vRight.y + vOff.y * pcFrame->m_vUp.y + vOff.z * pcFrame->m_vDir.y,
                          vOff.x * pcFrame->m_vRight.z + vOff.y * pcFrame->m_vUp.z + vOff.z * pcFrame->m_vDir.z);
    }
    pcShot->m_vRight = D3DVECTOR(0.0f, 1.0f, 0.0f);
    vAim /= Magnitude(vAim);
    pcShot->m_vRight = CrossProduct(pcShot->m_vRight, vAim);
    pcShot->m_vRight /= Magnitude(pcShot->m_vRight);
    pcShot->m_vUp = vAim;
    pcShot->m_vUp = CrossProduct(pcShot->m_vUp, pcShot->m_vRight);
    pcShot->m_vUp /= Magnitude(pcShot->m_vUp);
    pcShot->m_vAim = vAim;
    float fSpeed = (float)pcGun->m_usSpeed;
    CVector vVel;
    vVel.Set(vAim.x * fSpeed, vAim.y * fSpeed, vAim.z * fSpeed);
    pcShot->m_vDir = vVel;
    pcShot->m_vDir += pcShooter->m_pLabel->m_vVelocity;
    pcShot->m_fSpeed = Magnitude(pcShot->m_vDir);
    pcShot->m_vDir /= Magnitude(pcShot->m_vDir);
    pcShot->m_vPos = *pcItem->GetWorldPos();
    pcShot->m_vLastPos = *pcItem->GetWorldPos();
    pcShot->m_fTravel = 0.0f;
    pcShot->m_vOrigin = pcShot->m_vPos;

    unsigned int i;
    for (i = 0; i < g_pcWorld->m_usLimit; i++)
    {
        CGameShip* pcShip = g_pcWorld->GetShip(i);
        if (pcShip->m_pLabel != NULL && InReach(pcShot, pcShip))
        {
            unsigned int uIndex = pcShot->m_cTargets.Add(1, NULL);
            pcShot->m_cTargets[uIndex].m_pcShip = pcShip;
            pcShot->m_cTargets[uIndex].m_fScore = TargetScore(pcShot, pcShip);
        }
    }
    for (CGameShip* pcShip = g_pcWorld->m_pShips->m_pFirst; pcShip != NULL; pcShip = pcShip->m_pNext)
    {
        if (pcShip->m_pLabel != NULL && InReach(pcShot, pcShip))
        {
            unsigned int uIndex = pcShot->m_cTargets.Add(1, NULL);
            pcShot->m_cTargets[uIndex].m_pcShip = pcShip;
            pcShot->m_cTargets[uIndex].m_fScore = TargetScore(pcShot, pcShip);
        }
    }
    for (i = 0; i < g_pcWorld->m_ucGameType; i++)
    {
        CGameSelf* pcSelf = &g_pcWorld->m_acSelf[i];
        if (pcSelf->m_pLabel != NULL && InReach(pcShot, pcSelf))
        {
            unsigned int uIndex = pcShot->m_cTargets.Add(1, NULL);
            pcShot->m_cTargets[uIndex].m_pcShip = pcSelf;
            pcShot->m_cTargets[uIndex].m_fScore = TargetScore(pcShot, pcSelf);
        }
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

// Template instantiations emitted in this obj (code in UtilCode\LinkList.hpp):
// FUNCTION: 0x492650 ?AddNode@?$CLinkIDList@VCGunshot@@I@@QAEPAV?$CLinkIDNode@VCGunshot@@I@@XZ
// FUNCTION: 0x492800 ??_G?$CLinkIDNode@VCGunshot@@I@@UAEPAXI@Z
// FUNCTION: 0x492930 ??1CGunshot@@QAE@XZ

// FUNCTION: 0x491b70
void CGunshotMgr::Update()
{
    SHitTest sHit;
    CGameSelf* pcSelf = g_pcWorld->GetSelf();
    sHit.m_dwFlags |= 1;
    sHit.m_fScore = 0.0f;
    sHit.m_fMaxRadius = 500.0f;
    sHit.m_bActive = true;
    sHit.m_bUnk10 = true;
    if (pcSelf != NULL && pcSelf->m_pLabel != NULL)
    {
        for (CLinkIDNode<CGameShipLabel, unsigned int>* pcLink = pcSelf->m_pLabel->m_pcLinkedFirst;
             pcLink != NULL; pcLink = pcLink->m_pcNext)
            pcLink->m_pcItem->m_bLinked = true;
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
            CGameShipLabel* pcLabel = pcObj->m_pLabel;
            if (pcLabel == NULL)
                continue;
            if (pcObj->m_dwNetId == pcShot->m_dwOwner && !pcObj->m_bUnk1f8)
                continue;
            if (pcObj != pcSelf && !pcLabel->m_bHittable)
                continue;
            if (pcObj->m_bUnk1ed)
            {
                sHit.m_bLabelled = true;
                sHit.m_fScore = TargetScore(pcShot, rsTarget.m_pcShip);
            }
            else
            {
                sHit.m_bLabelled = false;
                sHit.m_fScore = rsTarget.m_fScore;
            }
            if (pcObj->m_iUnk1d8 >= 8 && pcObj->m_iUnk1d8 <= 10)
                continue;
            if (!HitTest(pcShot, pcObj, pcLabel, &sHit))
                continue;
            pcObj->m_sState.m_dwLastHitTime = g_cFrameStats.m_dwTime;
            if (g_pSound->IsAudible(6, &g_pcWorld->GetSelf()->m_sState, &pcObj->m_sState))
                g_pSound->Play(6, 0, 1);
            pcObj->SetAttacker(pcShot->m_dwOwner);
            pcObj->m_sState.m_dwLastAttacker = pcShot->m_dwOwner;
            if (!pcObj->m_bUnk1ec && pcObj->m_pLabel != NULL && pcObj->m_pLabel->m_fUnk164 < 1000.0f)
                g_pcShakeMgr->Start(&pcObj->m_sState.m_sShake, 0.025f, 1.0f, 0.8f);
            float fDamage = pcShot->m_usDamage;
            CGameShip* pcShooter = pcShot->m_pcShooter;
            float fScale = pcShot->m_fDamageScale;
            if (pcShooter == g_pcWorld->GetSelf())
                DoFromSelfTrivia((CGameSelf*)pcShooter, pcObj, fDamage, fScale);
            float fMul = 1.0f;
            if (pcObj == g_pcWorld->GetSelf() && !pcShooter->m_bUnk1ec)
            {
                char cMod = (char)pcShooter->m_fUnk218;
                if (cMod < 0)
                    fMul = 1.0f - cMod * -0.01f;
            }
            fScale = fMul * fScale;
            pcObj->TakeDamage(fDamage, fScale);
            pcObj->SetAttacker(pcShooter->m_dwNetId);
            if (pcObj == g_pcWorld->GetSelf())
                g_pcWorld->m_pcHitTakenLog->Add(pcShot->m_dwOwner, pcShot->m_bUnk68);
            else if (pcShot->m_bUnk60)
            {
                g_pcWorld->IncPlayerUnk40();
                if (pcObj->m_bUnk1b8)
                    g_pcWorld->m_pcHitLog->Add(pcObj->m_dwNetId, pcShot->m_bUnk68);
            }
            g_pClientComm->Unknown48b5f0(6);
            if (pcLabel->m_fUnk164 < sHit.m_fMaxRadius)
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
        for (CLinkIDNode<CGameShipLabel, unsigned int>* pcLink = pcSelf->m_pLabel->m_pcLinkedFirst;
             pcLink != NULL; pcLink = pcLink->m_pcNext)
            pcLink->m_pcItem->m_bLinked = false;
    }
}

// FUNCTION: 0x492470
void CGunshotMgr::ShakeShip(CGameShip* pcShip)
{
    if (!pcShip->m_bUnk1ec && pcShip->m_pLabel != NULL && pcShip->m_pLabel->m_fUnk164 < 1000.0f)
        g_pcShakeMgr->Start(&pcShip->m_sState.m_sShake, 0.025f, 1.0f, 0.8f);
}

// FUNCTION: 0x4924c0
void CGunshotMgr::DoHit(CGameShip* pcShooter, CGameShip* pcTarget, float fDamage, float fScale)
{
    if (pcShooter == g_pcWorld->GetSelf())
    {
        // the body of DoFromSelfTrivia, repeated here
        CGameSelf* pcSelf = (CGameSelf*)pcShooter;
        CGamePlayer* pPlayer = pcSelf->m_pPlayer;
        if (pPlayer == NULL)
            g_cLog.Printf("WARNING CGunshot::DoFromSelfTrivia null player info");
        else if (pcTarget->m_fBounty > m_fMinTargetBounty && !pcTarget->m_bInSafeZone &&
                 pcTarget->m_pLabel != NULL && pcTarget->m_pLabel->m_fUnk164 < m_fMinRadius &&
                 !pcTarget->m_bPrivMode)
        {
            float fScore = pcSelf->m_fBounty;
            fScore += fDamage;
            pPlayer->m_lScore += (long)(fScore * m_fScoreAccumFactor);
        }
    }
    float fMul = 1.0f;
    if (pcTarget == g_pcWorld->GetSelf() && !pcShooter->m_bUnk1ec)
    {
        char cMod = (char)pcShooter->m_fUnk218;
        if (cMod < 0)
            fMul = 1.0f - cMod * -0.01f;
    }
    pcTarget->TakeDamage(fDamage, fMul * fScale);
    pcTarget->SetAttacker(pcShooter->m_dwNetId);
}

// FUNCTION: 0x4925c0
void CGunshotMgr::DoFromSelfTrivia(CGameSelf* pcSelf, CGameShip* pcTarget, float fDamage, float fArg)
{
    CGamePlayer* pPlayer = pcSelf->m_pPlayer;
    if (pPlayer == NULL)
    {
        g_cLog.Printf("WARNING CGunshot::DoFromSelfTrivia null player info");
        return;
    }
    if (pcTarget->m_fBounty > m_fMinTargetBounty && !pcTarget->m_bInSafeZone &&
        pcTarget->m_pLabel != NULL && pcTarget->m_pLabel->m_fUnk164 < m_fMinRadius &&
        !pcTarget->m_bPrivMode)
    {
        float fScore = pcSelf->m_fBounty;
        fScore += fDamage;
        pPlayer->m_lScore += (long)(fScore * m_fScoreAccumFactor);
    }
}

// Out-of-line copies of inline and template code that the linker kept
// from this obj (or from an earlier obj with the same code):
// FUNCTION: 0x466590 ??1SHitTest@@QAE@XZ
