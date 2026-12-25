// Picks targets for a ship's turrets (0x4e6db0-0x4e9410, original file
// D:\dv\aoa\src\AoAAICode\TargetingAI.cpp).
#include "../AoAClientCode/StdAfx.h"
// Not used here: the number of declarations before AoAGame.h decides the order of two reloads in 0x4e7860.
#include "../UtilCode/Random.hpp"      // unused
#include <math.h>
#include "../AoAClientCode/AoAGame.h"
#include "../GfxCode/GfxItemBase.hpp"
#include "AIScript.hpp"
#include "ObjectAI.hpp"

extern CAoAGame* g_pGame;               // 0x5e34f4

// m_cRules' values
enum
{
    RULE_FRIENDS = 3,
    RULE_UNK4 = 4
};

// FUNCTION: 0x4e6db0
// FUNCTION: 0x4e6dd0 ??0?$CUpdateCounter@VCUpdateUser@@@@QAE@I@Z
// FUNCTION: 0x4e6e20
// FUNCTION: 0x4e6e40 ??1?$CUpdateCounter@VCUpdateUser@@@@QAE@XZ
CUpdateCounter<CUpdateUser> CTargetingAI::s_cCounter(10);

inline int Round(float f)
{
    return (int)(f >= 0.0f ? f + 0.5 : f - 0.5);
}

#define ABS(x) ((x) > 0 ? (x) : -(x))

// FUNCTION: 0x4e6ee0 ?OnObstacleRemoved@@YAXPAVCGameShip@@PAX@Z
void OnObstacleRemoved(CGameShip* pcShip, void* uData)
{
#line 21
    AOA_ASSERT(uData);
    CTargetingAI* pcAI = (CTargetingAI*)uData;
    for (unsigned int i = 0; i < pcAI->m_cObstacles.GetCount(); i++)
    {
        if (pcAI->m_cObstacles[i].m_pcShip == pcShip)
        {
            pcAI->m_cObstacles.Remove(i, i);
            return;
        }
    }
}

// FUNCTION: 0x4e7020 ?OnTargetRemoved@@YAXPAVCGameShip@@PAX@Z
void OnTargetRemoved(CGameShip* pcShip, void* uData)
{
#line 37
    AOA_ASSERT(uData);
    CTargetingAI* pcAI = (CTargetingAI*)uData;
    for (unsigned int i = 0; i < pcAI->m_cTargets.GetCount(); i++)
    {
        if (pcAI->m_cTargets[i].m_pcShip == pcShip)
        {
            pcAI->RemoveTargetAt(i);
            return;
        }
    }
}

// FUNCTION: 0x4e7210 ??0CTargetingAI@@QAE@XZ
// FUNCTION: 0x4e7450 ??1CUpdateUser@@QAE@XZ
// FUNCTION: 0x4e7580 ?Add@?$CUpdateCounter@VCUpdateUser@@@@QAEIPAVCUpdateUser@@@Z
// FUNCTION: 0x4e7680 ??_GCTargetingAI@@UAEPAXI@Z
CTargetingAI::CTargetingAI()
    : m_cObstacleList(false), m_cTargetList(false), m_cObstacles(true), m_cTargets(true), m_cSeekers(true),
      m_cRules(true), m_cTeams(true), m_cUpdate(&s_cCounter)
{
    m_dwNow = 0;
    m_dwUnk154 = 0;
    m_bUnk138 = true;
    m_bUnk139 = false;
    m_bUnk13a = true;
    m_bUnk13b = false;
    m_dwRange = 15000;
    m_dwMinRadius = 100;
    m_dwUnk14c = 0;
    m_cObstacles.SetGrowBy(100);
    m_cTargets.SetGrowBy(100);
    AddRule(RULE_UNK4);
    m_uMaxSeekers = 6;
    m_cTargetList.SetMost(4);
    m_cTargetList.SetOthers(true);
    m_cTargetList.SetRemovalCallback(OnTargetRemoved, this);
    m_cObstacleList.SetMost(2);
    m_cObstacleList.SetOthers(true);
    m_cObstacleList.SetSelfs(true);
    m_cObstacleList.SetType1(true);
    m_cObstacleList.SetRemovalCallback(OnObstacleRemoved, this);
    m_cTargetList.Fill();
    m_cObstacleList.Fill();
}

// NEAR MISS: the exe keeps the last Remove(-1, -1) a call.
// FUNCTION: 0x4e76a0 ??1CTargetingAI@@UAE@XZ
CTargetingAI::~CTargetingAI()
{
    for (unsigned int i = 0; i < m_cSeekers.GetCount(); i++)
        m_cSeekers[i]->m_pcTargeting = NULL;
}

// FUNCTION: 0x4e7860 ?SetGfxObj@CTargetingAI@@QAEXPAVCGameShipLabel@@@Z
void CTargetingAI::SetGfxObj(CGameShipLabel* pcGfx)
{
    if (GetLinkByData(0x51870005) != (CLifeLinker*)pcGfx)
    {
        UnlinkAll();
        if (pcGfx)
            Link((CLifeLinker*)pcGfx, 0x51870005, true);
    }
}

// FUNCTION: 0x4e7a00 ?SetOffset@CTargetingAI@@QAEXPBVCVector@@@Z
void CTargetingAI::SetOffset(const CVector* pvOffset)
{
    DWORD dwDist = Round(pvOffset->GetLength());
    if (m_dwMinRadius < dwDist)
        m_dwMinRadius = dwDist;
}

// FUNCTION: 0x4e7a60 ?SetRange@CTargetingAI@@QAEXK@Z
void CTargetingAI::SetRange(DWORD dwRange)
{
    m_dwRange = dwRange;
}

// FUNCTION: 0x4e7a70 ?AddTeam@CTargetingAI@@QAEXK@Z
void CTargetingAI::AddTeam(DWORD dwTeam)
{
    for (unsigned int i = 0; i < m_cTeams.GetCount(); i++)
        if (m_cTeams[i] == dwTeam)
            return;
    m_cTeams.Add(dwTeam);
}

// FUNCTION: 0x4e7ba0 ?RemoveTeam@CTargetingAI@@QAEXK@Z
void CTargetingAI::RemoveTeam(DWORD dwTeam)
{
    for (unsigned int i = 0; i < m_cTeams.GetCount(); i++)
    {
        if (m_cTeams[i] == dwTeam)
        {
            m_cTeams.Remove(i, i);
            return;
        }
    }
}

// FUNCTION: 0x4e7c90 ?AddSeeker@CTargetingAI@@QAEXPAVCTargetSeeker@@@Z
void CTargetingAI::AddSeeker(CTargetSeeker* pcSeeker)
{
    for (unsigned int i = 0; i < m_cSeekers.GetCount(); i++)
        if (m_cSeekers[i] == pcSeeker)
            return;
    AddItem(m_cSeekers, NULL) = pcSeeker;
}

// FUNCTION: 0x4e7db0 ?RemoveSeeker@CTargetingAI@@QAEXPAVCTargetSeeker@@@Z
void CTargetingAI::RemoveSeeker(CTargetSeeker* pcSeeker)
{
    for (unsigned int i = 0; i < m_cSeekers.GetCount(); i++)
    {
        if (m_cSeekers[i] == pcSeeker)
        {
            m_cSeekers[i]->m_pcTargeting = NULL;
            m_cSeekers.Remove(i, i);
        }
    }
}

// NEAR MISS: the exe keeps the counter's Add a call.
// FUNCTION: 0x4e7ea0 ?Update@CTargetingAI@@QAEXK@Z
// FUNCTION: 0x4e8120 ?Remove@?$CUpdateCounter@VCUpdateUser@@@@QAEXPAVCUpdateUser@@@Z
// FUNCTION: 0x4e8240 ?IsTurn@?$CUpdateCounter@VCUpdateUser@@@@QAE_NPAVCUpdateUser@@K@Z
void CTargetingAI::Update(DWORD dwNow)
{
    if (m_dwNow == dwNow)
        return;
    CGfxItemBase* pcGfx = GetGfx();
    if (!pcGfx)
        return;
    if (g_pGame)
        m_cUpdate.SetOn(g_pGame->IsNearSelf(pcGfx->GetWorldPos()));
    if (!m_cUpdate.IsTurn(dwNow))
        return;
    m_iRadius = (int)pcGfx->GetRadius();
    if ((DWORD)m_iRadius < m_dwMinRadius)
        m_iRadius = m_dwMinRadius;
    m_dwMaxGap = m_dwRange - (int)(pcGfx->GetVelocity().GetLength() * -3.0f) + m_iRadius;
    SetPos(*(CVector*)pcGfx->GetWorldPos());
    CGameShip* pcShip;
    while ((pcShip = m_cTargetList.GetNext(dwNow)) != NULL)
        UpdateTarget(pcShip);
    while ((pcShip = m_cObstacleList.GetNext(dwNow)) != NULL)
        UpdateObstacle(pcShip);
    m_cByDist.Sort();
    AssignTargets();
    SetNow(dwNow);
}

// FUNCTION: 0x4e82f0 ?UpdateTarget@CTargetingAI@@QAEXPAVCGameShip@@@Z
// FUNCTION: 0x4e9280 ?Add@?$CVarArray@USTargetShip@@@@QAEIIPBUSTargetShip@@@Z
void CTargetingAI::UpdateTarget(CGameShip* pcShip)
{
    CTeam* pcTeam = pcShip->m_pTeam;
    CGfxItemBase* pcGfx = (CGfxItemBase*)pcShip->m_pLabel;
    if (pcShip->m_bUnk2d5 && pcShip->m_bUnk223 && pcGfx)
    {
        DWORD dwTeam = pcTeam ? pcTeam->m_dwTag : 0;
        bool bFriend = false;
        unsigned int i;
        for (i = 0; i < m_cTeams.GetCount(); i++)
        {
            if (m_cTeams[i] == dwTeam)
            {
                bFriend = true;
                break;
            }
        }
        bool bFriendsToo = false;
        for (i = 0; i < m_cRules.GetCount(); i++)
        {
            if (m_cRules[i] == RULE_FRIENDS)
            {
                bFriendsToo = true;
                break;
            }
        }
        if ((!bFriend || bFriendsToo) &&
            (pcShip->Unknown3() || (m_bUnk13a && pcShip->m_bUnk1ed) ||
             (m_bUnk13b && g_pGame->m_pcAllies->FindParams(pcShip)) || (m_bUnk139 && pcShip->m_iUnk1d8 == 1)))
        {
            int iRadius = (int)pcGfx->m_fRadius;
            CVector vDiff;
            vDiff.SetDiff(pcGfx->m_cNode.GetPos(), m_vPos);
            int iDist = (int)vDiff.GetLenDot();
            int iGap = ABS(iDist - m_iRadius - iRadius);
            float fSpeed = ((CVector&)pcGfx->m_cNode.m_vVelocity).Dot(vDiff);
            float fTime = fSpeed != 0.0f ? -(iDist / fSpeed) : 1e7f;
            if ((DWORD)iGap < m_dwMaxGap || fTime < 3.0f)
            {
                for (i = 0; i < m_cTargets.GetCount(); i++)
                {
                    if (m_cTargets[i].m_pcShip == pcShip)
                    {
                        CVector vToShip;
                        vToShip.SetDiff(m_vPos, pcGfx->GetWorldPosRef());
                        m_cByDist[i].m_dwKey = m_cTargets[i].m_iDistSq = (int)vToShip.GetLengthSq();
                        return;
                    }
                }
                STargetShip& rsTarget = AddItem(m_cTargets, NULL);
                rsTarget.m_pcShip = pcShip;
                rsTarget.m_uSeekers = 0;
                rsTarget.m_bHidden = false;
                rsTarget.m_dwTime = 0;
                SSortItem& rsItem = AddItem(m_cByDist, NULL);
                CVector vToShip;
                vToShip.SetDiff(m_vPos, pcGfx->GetWorldPosRef());
                rsItem.m_dwKey = m_cTargets[i].m_iDistSq = (int)vToShip.GetLengthSq();
                return;
            }
        }
    }
    for (unsigned int i = 0; i < m_cTargets.GetCount(); i++)
    {
        if (m_cTargets[i].m_pcShip == pcShip)
        {
            RemoveTargetAt(i);
            return;
        }
    }
}

// FUNCTION: 0x4e8790 ?UpdateObstacle@CTargetingAI@@QAEXPAVCGameShip@@@Z
void CTargetingAI::UpdateObstacle(CGameShip* pcShip)
{
    CGfxItemBase* pcGfx = (CGfxItemBase*)pcShip->m_pLabel;
    CGfxItemBase* pcSelf = GetGfx();
    if (pcShip->m_bUnk2d5 && pcShip->m_bUnk223 && pcGfx && pcSelf != pcGfx && pcGfx->m_fRadius > 3000.0f)
    {
        CVector vDiff;
        vDiff.SetDiff(pcGfx->m_cNode.GetPos(), m_vPos);
        int iDist = (int)vDiff.GetLenDot() - m_iRadius;
        if (iDist - (int)pcGfx->m_fRadius < (int)m_dwMaxGap)
        {
            for (unsigned int i = 0; i < m_cObstacles.GetCount(); i++)
                if (m_cObstacles[i].m_pcShip == pcShip)
                    return;
            AddItem(m_cObstacles, NULL).m_pcShip = pcShip;
            return;
        }
    }
    for (unsigned int i = 0; i < m_cObstacles.GetCount(); i++)
    {
        if (m_cObstacles[i].m_pcShip == pcShip)
        {
            m_cObstacles.Remove(i, i);
            return;
        }
    }
}

// FUNCTION: 0x4e89e0 ?AssignTargets@CTargetingAI@@QAEXXZ
void CTargetingAI::AssignTargets()
{
    DWORD* pdwOrder = m_cByDist.m_pdwOrder;
    DWORD* pdwEnd = &pdwOrder[m_cByDist.GetCount()];
    for (; pdwOrder < pdwEnd; pdwOrder++)
    {
        STargetShip& rsTarget = m_cTargets[*pdwOrder];
        CGameShip* pcShip = rsTarget.m_pcShip;
        CGfxItemBase* pcGfx = (CGfxItemBase*)pcShip->m_pLabel;
        if (pcGfx && (!rsTarget.m_bHidden || rsTarget.m_dwTime <= m_dwNow) && rsTarget.m_uSeekers < m_uMaxSeekers)
        {
            CTargetSeeker* pcSeeker = FindSeeker(pcGfx);
            if (pcSeeker)
            {
                rsTarget.m_bHidden = false;
                pcSeeker->ChangeTarget(pcShip);
            }
        }
    }
}

inline float LengthSq(float fX, float fY, float fZ)
{
    return fX * fX + fY * fY + fZ * fZ;
}

// makes a vector one long and returns its old length
inline float Normalize(float& rfX, float& rfY, float& rfZ)
{
    double dSq = LengthSq(rfX, rfY, rfZ);
    float fLen = (float)sqrt(dSq);
    if (fLen > 0.0f)
    {
        rfX /= fLen;
        rfY /= fLen;
        rfZ /= fLen;
    }
    return fLen;
}

// NEAR MISS: registers, from the start on.
// FUNCTION: 0x4e8a70 ?FindSeeker@CTargetingAI@@QAEPAVCTargetSeeker@@PAVCGfxItemBase@@@Z
CTargetSeeker* CTargetingAI::FindSeeker(CGfxItemBase* pcTarget)
{
    CGfxItemBase* pcSelf = (CGfxItemBase*)GetLinkByData(0x51870005);
    if (pcSelf && pcSelf->m_fRadius < 200.0f)
        pcSelf = NULL;
    const CVector& rvTarget = pcTarget->GetWorldPosRef();
    CRadixSort cByDist;
    CVarArray<CVector> cDirs(true);
    cDirs.SetSize(m_cSeekers.GetCount());
    cByDist.SetGrowBy(m_cSeekers.GetCount());
    for (unsigned int i = 0; i < m_cSeekers.GetCount(); i++)
    {
        CTargetSeeker* pcSeeker = m_cSeekers[i];
        if (pcSeeker->m_bFree)
        {
            CVector& rvDir = cDirs[i];
            rvDir.SetDiff(rvTarget, pcSeeker->GetGfx()->GetWorldPosRef());
            SSortItem& rsItem = AddItem(cByDist, NULL);
            rsItem.m_dwData = i;
            rsItem.m_dwKey = (int)Normalize(cDirs[i].x, cDirs[i].y, cDirs[i].z);
        }
    }
    cByDist.Sort();
    const DWORD* pdwOrder = cByDist.m_pdwOrder;
    for (i = 0; i < cByDist.GetCount(); i++, pdwOrder++)
    {
        SSortItem& rsItem = cByDist[*pdwOrder];
        unsigned int uSeeker = rsItem.m_dwData;
        CTargetSeeker* pcSeeker = m_cSeekers[uSeeker];
        CVector vStart = pcSeeker->GetGfx()->GetWorldPosRef();
        vStart -= cDirs[uSeeker] * 10.0f;
        if (!IsBlocked(pcTarget, vStart, cDirs[uSeeker], (float)rsItem.m_dwKey, pcSelf))
            return pcSeeker;
    }
    return NULL;
}

// NEAR MISS: the start's copy is finished before the subtraction begins.
// FUNCTION: 0x4e8d90 ?CanHit@CTargetingAI@@QAE_NPAVCGfxItemBase@@PAVCGameShip@@_N@Z
bool CTargetingAI::CanHit(CGfxItemBase* pcFrom, CGameShip* pcShip, bool bLeave)
{
    CGfxItemBase* pcSelf = (CGfxItemBase*)GetLinkByData(0x51870005);
    bool bOther = pcFrom != pcSelf;
    STargetShip* psTarget = NULL;
    bool bResult = false;
    for (unsigned int i = 0; i < m_cTargets.GetCount(); i++)
    {
        if (m_cTargets[i].m_pcShip == pcShip)
        {
            psTarget = &m_cTargets[i];
            CGfxItemBase* pcGfx = (CGfxItemBase*)psTarget->m_pcShip->m_pLabel;
            if (pcGfx)
            {
                if (psTarget->m_bHidden && psTarget->m_dwTime > m_dwNow)
                    bResult = false;
                else
                {
                    int iRadius = (int)pcGfx->m_fRadius;
                    CVector vStart = pcFrom->GetWorldPosRef();
                    CVector vDir;
                    vDir.SetDiff(pcGfx->m_cNode.GetPos(), vStart);
                    float fDist = vDir.NormalizeNonZero();
                    vStart -= vDir * 10.0f;
                    psTarget->m_bHidden = IsBlocked(pcGfx, vStart, vDir, fDist + iRadius, bOther ? pcSelf : NULL);
                    psTarget->m_dwTime = 0;
                    if (!psTarget->m_bHidden)
                        bResult = true;
                }
            }
            break;
        }
    }
    if (bLeave && !bResult && psTarget && psTarget->m_uSeekers > 0)
        psTarget->m_uSeekers--;
    return bResult;
}

// FUNCTION: 0x4e8f90 ?ChangeTarget@CTargetingAI@@QAEXPAVCGameShip@@0@Z
void CTargetingAI::ChangeTarget(CGameShip* pcNew, CGameShip* pcOld)
{
    if (pcOld && pcOld != pcNew)
    {
        for (unsigned int i = 0; i < m_cTargets.GetCount(); i++)
        {
            if (m_cTargets[i].m_pcShip == pcOld)
            {
                STargetShip& rsTarget = m_cTargets[i];
                if (rsTarget.m_uSeekers > 0)
                    rsTarget.m_uSeekers--;
                break;
            }
        }
    }
    for (unsigned int i = 0; i < m_cTargets.GetCount(); i++)
    {
        if (m_cTargets[i].m_pcShip == pcNew)
        {
            STargetShip& rsTarget = m_cTargets[i];
            rsTarget.m_uSeekers++;
            break;
        }
    }
}

// NEAR MISS: one byte, the operands of an address the other way round.
// FUNCTION: 0x4e9020 ?IsBlocked@CTargetingAI@@QAE_NPAVCGfxItemBase@@ABVCVector@@1M0@Z
// FUNCTION: 0x4e9180 ?FreeToken@?$CUpdateCounter@VCUpdateUser@@@@AAEXI@Z
bool CTargetingAI::IsBlocked(CGfxItemBase* pcTarget, const CVector& rvStart, const CVector& rvDir, float fDist,
                             CGfxItemBase* pcSelf)
{
    CGfxHitTest cTest;
    cTest.m_fMaxDist = 500.0f;
    cTest.m_dwUnk0c |= 1;
    cTest.m_bSpheres = false;
    if (pcSelf && pcSelf->HitTest(rvStart, rvDir, fDist, &cTest))
        return true;
    for (unsigned int i = 0; i < m_cObstacles.GetCount(); i++)
    {
        CGameShip* pcShip = m_cObstacles.m_pacList[i].m_pcShip;
        CGfxItemBase* pcGfx = (CGfxItemBase*)pcShip->m_pLabel;
        if (pcGfx && pcGfx != pcTarget && pcGfx->HitTest(rvStart, rvDir, fDist, &cTest))
            return true;
    }
    return false;
}
