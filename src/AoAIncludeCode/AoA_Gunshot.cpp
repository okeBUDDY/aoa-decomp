// Original: Z:\Src\AoAIncludeCode\AoA_Gunshot.cpp
// The gunshot manager (g_pcGunshots): shots in flight and the shot tunables.
#include "../AoAClientCode/StdAfx.h"
#include "../AoAClientCode/AoAGame.h"
#include "../AoAIncludeCode/Params.hpp"
#include "AoA_Gunshot.hpp"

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
    // the original inlines operator- but calls the _D3DVECTOR(x, y, z) ctor
    // (0x43e660) out of line and copies the result; ours inlines both
    D3DVECTOR vTo = pcLabel->m_cModel.m_cFrame.m_vPos - pcShot->m_vPos;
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
            // the original calls Add out of line here; ours inlines it
            unsigned int uIndex = pcShot->m_cTargets.Add(1, NULL);
            pcShot->m_cTargets[uIndex].m_pcShip = pcShip;
            pcShot->m_cTargets[uIndex].m_fScore = TargetScore(pcShot, pcShip);
        }
    }
}
