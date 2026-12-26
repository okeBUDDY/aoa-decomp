// Collisions between the game's ships, missiles, powerups and flags
// (0x4b5b60-0x4b8d40, original file Z:\Src\AoAIncludeCode\Collisions.cpp).
#include "../AoAClientCode/StdAfx.h"
#include "../UtilCode/PtrDList.hpp"
#include "../UtilCode/Random.hpp"
#include "../UtilCode/Timer.hpp"
#include "../GfxCode/GfxItemBase.hpp"
#include "../GfxCode/GfxObj.hpp"
#include "../AoADBaseCode/AoA_SceneObj.hpp"
#include "../AoAAICode/ObjectAI.hpp"
#include "../AoAClientCode/AoAGame.h"
#include "../AoAClientCode/AoAScene.h"
#include "../AoAClientCode/AOAStationDlg.h"
#include "../AoAClientCode/ClientComm.h"
#include "AoA_Gunshot.hpp"
#include "Collisions.hpp"
#include "FlagPlace.hpp"
#include "Params.hpp"
#include "ResMgr.hpp"

extern CTimer* g_pTimer;           // 0x5e350c
extern CRandom* g_pRandom;         // 0x5e34ec


// FUNCTION: 0x4b5b60 ??0CCollisions@@QAE@XZ
CCollisions::CCollisions()
{
    m_lFlagTime = 0;
}

// FUNCTION: 0x4b5b80 ??1CCollisions@@QAE@XZ
CCollisions::~CCollisions()
{
    Reset();
}

// FUNCTION: 0x4b5dc0 ?OnObjectCreated@CCollisions@@QAEXPAVCGameObj@@@Z
void CCollisions::OnObjectCreated(CGameObj* pcObject)
{
    if (m_lFlagTime == 0)
        g_pGame->GetParams()->GetValue("FLAGDISABLEDFOR", &m_lFlagTime);
    CGameShip* pcShip = (CGameShip*)pcObject;
    if (Find(m_cObjects, pcShip))
        return;
    if (Find(m_cMissiles, pcShip))
        return;
    CPtrDNode<SCollisionObj>* pcNode;
    if (pcShip->m_bUnk1ed)
        pcNode = m_cMissiles.Add(new SCollisionObj(pcShip), true);
    else
        pcNode = m_cObjects.Add(new SCollisionObj(pcShip), true);
    pcNode->SetNodeID(pcShip->GetNetId());
}

// FUNCTION: 0x4b6030 ?OnObjectGone@CCollisions@@QAEXPAVCGameShip@@@Z
void CCollisions::OnObjectGone(CGameShip* pcShip)
{
    CPtrDNode<SCollisionObj>* pcNode = Find(m_cObjects, pcShip);
    if (pcNode)
    {
        delete pcNode;
        return;
    }
    pcNode = Find(m_cMissiles, pcShip);
    if (pcNode)
        delete pcNode;
}

#define MAX_COLLISION_DIST  40000.0f    // other ships farther away are left out
#define SHIPSYS_SHIELD      4
#define SHIPSYS_WARHEAD     0xf         // CShipSystemType15
#define LINK_ITEM_SYSTEM    0x51870004  // from a model item to its system
#define LINK_SYSTEM_ITEM    0x51870005  // and back

// a direction; its squares are added up in another order than in CVector::Normalize
struct CDirVector : public CVector
{
    float MakeUnit()
    {
        float fLen = (float)sqrt((float)(y * y) + x * x + z * z);
        x /= fLen;
        y /= fLen;
        z /= fLen;
        return fLen;
    }
};

static inline void MoveBack(CVector& rvPos, const CVector& rvWay)
{
    rvPos.x -= rvWay.x;
    rvPos.y -= rvWay.y;
    rvPos.z -= rvWay.z;
}

// NEAR MISS: the same instructions, five of them elsewhere: the frame time is loaded later in the exe, because it goes to eax
// (ecx here): it, or fRadius, was a variable for the compiler there and not a temporary. The address of cTest is loaded one
// place later, too. The accessor g_cFrameStats.GetDelta() gives eax, but then pcGfx and pcOther change registers.
// FUNCTION: 0x4b6080 ?Update@CCollisions@@QAEXXZ
void CCollisions::Update()
{
    if (m_cObjects.GetCount() == 0)
        return;
    UpdateMissiles();
    if (g_pGame->m_bUnkddb00)
        return;
    CGameSelf* pcSelf = g_pGame->GetSelf();
    for (CPtrDNode<SCollisionObj>* pcNode = m_cObjects.GetFirstNode(); pcNode; pcNode = pcNode->GetNext())
    {
        CGameShip* pcObj = pcNode->GetItem()->m_pcObj;
        bool bSelf = pcObj == pcSelf;
        if (!pcObj->Unknown3())
            continue;
        if (bSelf && pcObj->m_bUnk222)
            continue;
        CGfxObj* pcGfx = (CGfxObj*)pcObj->m_pLabel;
        if (!pcGfx)
            continue;
        if (!bSelf)
        {
            if (pcGfx->m_fDist > MAX_COLLISION_DIST)
                continue;
            g_pGame->Update4a5bc0((CGameSelf*)pcObj);
        }
        if (pcObj->m_bChaseTarget || pcObj->m_bInSafeZone)
            continue;
        for (CPtrDNode<SCollisionObj>* pcNode2 = m_cObjects.GetFirstNode(); pcNode2; pcNode2 = pcNode2->GetNext())
        {
            CGameShip* pcOther = pcNode2->GetItem()->m_pcObj;
            CGfxObj* pcOtherGfx = (CGfxObj*)pcOther->m_pLabel;
            if (!pcOtherGfx || !pcOtherGfx->m_bViewed || !pcOtherGfx->IsDrawn())
                continue;
            if (pcOther == pcObj || pcOther == pcSelf || !pcOther->m_bUnk2d9 || !pcOther->m_bUnk2d5)
                continue;
            float fDist = pcOtherGfx->GetPos().GetDistance(pcGfx->GetPos());
            float fBoth = pcGfx->GetRadius() + pcOtherGfx->GetRadius();
            if (fDist >= fBoth)
                continue;
            switch (pcOther->m_iUnk1d8)
            {
            case 6:
                if (bSelf)
                    CollideWithPowerup(pcObj, pcOther);
                break;
            case 7:
                if (bSelf)
                    CollideWithWarp(pcObj, pcOther);
                break;
            case 8:
                if (bSelf)
                    CollideWithFlag(pcObj, pcOther);
                break;
            case 9:
            case 10:
                if (bSelf)
                    CollideWithCaptureFlag(pcObj, pcOther);
                break;
            default:
                if (pcOther->m_pcOwner == pcObj)
                    break;
                CObjectSystems* pcSystems = pcOther->m_pcSystems;
                if (pcSystems->m_iObjClass == OBJCLASS_UNK5002)
                {
                    CVector vPos;
                    vPos = pcGfx->GetWorldPosRef();
                    float fRadius = pcGfx->m_fRadius;
                    CGfxHitTest cTest;
                    cTest.SetUnk0c1(true);
                    cTest.SetUnk0c0(false);
                    cTest.m_bSpheres = true;
                    for (CShipSystem* pcSystem = pcSystems->Get(SHIPSYS_SHIELD); pcSystem; pcSystem = pcSystems->GetNext())
                    {
                        CGfxItemBase* pcItem = (CGfxItemBase*)pcSystem->FindLink(LINK_SYSTEM_ITEM);
                        if (pcItem && pcSystem->m_fLevel > 0.0f)
                        {
                            const CVector& rvShield = pcItem->GetWorldPosRef();
                            CDirVector vDir;
                            vDir.SetDiff(rvShield, vPos);
                            vDir.MakeUnit();
                            float fBack = 10.0f + sqrtf(pcGfx->GetVelocity().GetLengthSq()) * (g_cFrameStats.m_dwDelta * 0.001f);
                            MoveBack(vPos, vDir * fBack);
                            if (pcItem->HitTest(vPos, vDir, fBack + fRadius, &cTest))
                            {
                                if (cTest.m_cHits[0].m_bUnk04)
                                    DoShieldReflection(pcObj, pcOther, (CVector*)&cTest.m_cHits[0].m_vNormal);
                                return;
                            }
                        }
                    }
                    SGfxTouch sTouch;
                    if (pcGfx->Touches(pcOtherGfx, &sTouch))
                        DoCollisionReflections(pcObj, pcOther, &sTouch);
                }
                else
                {
                    SGfxTouch sTouch;
                    if (pcGfx->Touches(pcOtherGfx, &sTouch))
                        DoCollisionReflections(pcObj, pcOther, &sTouch);
                }
                break;
            }
        }
    }
}

// NEAR MISS: the exe calls GetLengthSq for vDir, and has pcObj in ebp and its model in ebx (here
// the other way round).
// Makes a vector one long, unless it has no length, and returns the old length.
static inline float NormalizeVec(CVector& rvVec)
{
    float fLen = rvVec.GetLen();
    if (fLen > 0.0f)
        rvVec.DivideBy(fLen);
    return fLen;
}

// FUNCTION: 0x4b6610 ?UpdateMissiles@CCollisions@@QAEXXZ
void CCollisions::UpdateMissiles()
{
    if (g_pGame->IsUnkddb00())
        return;
    for (CPtrDNode<SCollisionObj>* pcNode = m_cMissiles.GetFirstNode(); pcNode; pcNode = pcNode->GetNext())
    {
        SCollisionObj* psMissile = pcNode->GetItem();
        CGameShip* pcMissile = psMissile->m_pcObj;
        if (!pcMissile || pcMissile->m_bDead)
            continue;
        CGfxObj* pcGfx = (CGfxObj*)pcMissile->m_pLabel;
        if (!pcGfx)
            continue;
        CMissileAI* pcAI = (CMissileAI*)pcMissile->m_pcAI;
        if (!pcAI || pcAI->GetKind() != 2)
            continue;
        if (psMissile->m_dwLastTime)
        {
            const CVector& rvPos = pcGfx->GetPos();
            CVector vDir;
            vDir.SetDiff(pcGfx->GetPos(), psMissile->m_vLastPos);
            float fMoved = NormalizeVec(vDir);
            for (CPtrDNode<SCollisionObj>* pcNode2 = m_cObjects.GetFirstNode(); pcNode2; pcNode2 = pcNode2->GetNext())
            {
                CGameShip* pcObj = pcNode2->GetItem()->m_pcObj;
                if (!pcObj || pcObj->IsUnk222() || pcObj->IsChaseTarget() || pcObj->m_bDead || !pcObj->IsUnk2d9() || !pcObj->m_bUnk2d5)
                    continue;
                if (pcObj->m_bUnk1ed && pcObj->GetOwner() == pcMissile->m_pcOwner)
                    continue;
                CGfxObj* pcObjGfx = (CGfxObj*)pcObj->m_pLabel;
                if (!pcObjGfx || pcMissile->GetOwner() == pcObj)
                    continue;
                CShipSystemType15* pcWarhead = (CShipSystemType15*)pcMissile->GetSystems()->Get(SHIPSYS_WARHEAD);
                if (!pcWarhead)
                {
                    pcMissile->m_bDead = true;
                    continue;
                }
                float fRange = (float)pcWarhead->GetRange();
                float fAside = fRange * 0.3f;
                if (!pcMissile->m_pcUnk2bc)
                {
                    pcMissile->m_bDead = true;
                    continue;
                }
                if (pcMissile->m_pcUnk2bc != pcObj)
                {
                    fRange = 400.0f;
                    fAside = 80.0f;
                }
                bool bHit = false;
                bool bTarget = false;
                float fDist = rvPos.GetDistance(pcObjGfx->GetPos());
                float fObjRadius = pcObjGfx->m_fRadius;
                if (fDist - fObjRadius - fRange > 0.0f)
                    continue;
                if (pcObj->GetSystems()->m_iObjClass == OBJCLASS_UNK5002)
                {
                    CGfxHitTest cTest;
                    if (pcObj->GetSystems()->HitTest(psMissile->m_vLastPos, vDir, fMoved, &cTest, true))
                    {
                        bHit = true;
                        for (unsigned int i = 0; i < cTest.m_cHits.GetCount(); i++)
                        {
                            CGfxItemBase* pcItem = cTest.m_cHits[i].m_pcItem;
                            CShipSystem* pcSystem = (CShipSystem*)(CLifeLinkItem*)pcItem->FindLink(LINK_ITEM_SYSTEM);
                            float fCracking = pcWarhead->m_fCracking;
                            float fDeharm = pcWarhead->m_fDeharm;
                            float fPercent = 0.0f;
                            if (pcSystem && pcSystem->TakeDamage(&fPercent, &fCracking, &fDeharm))
                            {
                                g_cLog.Printf("Status: Missile shield(%s) hit percent effective(%.2f) Cracking(%.1f) Deharm(%.1f)",
                                    pcSystem->m_cName.Str(), fPercent, fCracking, fDeharm);
                                pcWarhead->SetCracking(fCracking);
                                pcWarhead->SetDeharm(fDeharm);
                                g_cBeams.OnMissileHit(pcWarhead, pcGfx, pcObjGfx, pcItem);
                                SShipListEntry sEntry;
                                sEntry.m_usSystemId = (unsigned short)pcSystem->GetId();
                                sEntry.m_fCracking = fCracking;
                                sEntry.m_fDeharm = fDeharm;
                                sEntry.m_pcObj = pcObj;
                                g_pGame->AddSelfEntry(sEntry);
                            }
                        }
                    }
                    if (pcObj == pcMissile->m_pcUnk2bc)
                    {
                        CGfxItemBase* pcItem = pcObjGfx->FindItem(pcAI->GetGfxItemId());
                        if (pcItem)
                        {
                            if (pcItem->GetWorldPosRef().GetDistance(rvPos) - pcItem->GetRadius() <= fRange)
                            {
                                bHit = true;
                                float fCracking = pcWarhead->m_fCracking;
                                float fDeharm = pcWarhead->m_fDeharm;
                                CShipSystem* pcSystem = (CShipSystem*)(CLifeLinkItem*)pcItem->FindLink(LINK_ITEM_SYSTEM);
                                float fPercent = 0.0f;
                                if (pcSystem && pcSystem->TakeDamage(&fPercent, &fCracking, &fDeharm))
                                {
                                    g_cLog.Printf("Status: Missile proximity fuse on system (%s) percent effective(%.2f) Cracking(%.1f) Deharm(%.1f)",
                                        pcSystem->m_cName.Str(), fPercent, fCracking, fDeharm);
                                    pcWarhead->SetCracking(fCracking);
                                    pcWarhead->SetDeharm(fDeharm);
                                    g_cBeams.OnMissileHit(pcWarhead, pcGfx, pcObjGfx, pcItem);
                                    SShipListEntry sEntry;
                                    sEntry.m_usSystemId = (unsigned short)pcSystem->GetId();
                                    sEntry.m_fCracking = fCracking;
                                    sEntry.m_fDeharm = fDeharm;
                                    sEntry.m_pcObj = pcObj;
                                    g_pGame->AddSelfEntry(sEntry);
                                }
                            }
                        }
                    }
                }
                if (!bHit)
                {
                    if (pcObjGfx->m_fRadius > fRange)
                    {
                        SGfxTouch sTouch;
                        if (!pcGfx->Touches(pcObjGfx, &sTouch))
                            continue;
                        g_cLog.Printf("Status: Missile hit big object(%s) and was destroyed", pcObj->GetName());
                    }
                    else
                    {
                        if (!pcGfx->IsAhead(pcObjGfx, fRange, fAside))
                            continue;
                        bTarget = pcObj == pcMissile->m_pcUnk2bc;
                        g_cLog.Printf("Status: Missile hit small object(%s) and detonated. Was it the Target: (%d)", pcObj->GetName(), bTarget);
                    }
                }
                if (!g_pGame->m_bUnkddb5d)
                {
                    if (pcMissile->m_pcUnk2bc == g_pGame->GetSelf())
                        g_pClientComm->SendImpactMissile(0, pcMissile, pcObj, bTarget);
                    continue;
                }
                if (bTarget)
                {
                    pcObj->SetAttacker(pcMissile->GetNetId());
                    if (pcObj->m_bUnk1d4)
                    {
                        pcObj->DoSimpleDamage(pcWarhead->GetCracking());
                        g_cLog.Printf("::CollideMissile Offline collision");
                    }
                    else
                        g_cLog.Printf("::CollideMissile Offline collision");
                    pcMissile->DoMissileImpact(pcObj);
                    pcMissile->m_bDead = true;
                }
                else
                    pcMissile->m_bDead = true;
            }
            psMissile->m_vLastPos = rvPos;
            psMissile->m_dwLastTime = g_cFrameStats.m_dwTime;
        }
        else
        {
            psMissile->m_vLastPos = pcGfx->GetPos();
            psMissile->m_dwLastTime = g_cFrameStats.m_dwTime;
        }
    }
}

#define COLLISION_TIME      1000    // ms until the ship steers again
#define REFLECT_TIME        3000    // the same after a known normal
#define MAX_SPEED_CHANGE    8000.0f

// from fMin up to fMax as fX goes from 0 to fMaxX
inline float Ramp(float fX, float fMaxX, float fMin, float fMax)
{
    if (fX > fMaxX)
        return fMax;
    float fPart = fX * (fMax - fMin);
    return fPart / fMaxX + fMin;
}

static CGameShip* s_pcLastShield;   // 0x5e3d9c the last shield that was hit
static DWORD s_dwLastShieldTime;    // 0x5e3da0

// FUNCTION: 0x4b6de0 ?Track@CCollisions@@QAEXPAVCGameShip@@0PBVCVector@@@Z
void CCollisions::Track(CGameShip* pcShip, CGameShip* pcSelf, const CVector* pvVelocity)
{
    SShipState* psState = &pcSelf->m_sState;
    CVector vVelocity(psState->m_vUnk054.x, psState->m_vUnk054.y, psState->m_vUnk054.z);
    float fCos = vVelocity.Dot(pvVelocity->x, pvVelocity->y, pvVelocity->z) / (pvVelocity->GetLength() * vVelocity.GetLength());
    if (fCos > 1.0)
    {
        g_cLog.Printf("WARNING: Angle [%.2f]", fCos);
        return;
    }
    if (fCos < 0.0f)
        fCos = 1.0f;
    vVelocity *= fCos;
    CVector vAdd = *pvVelocity * (1.0f - fCos);
    vVelocity += vAdd;
    psState->SetVelocity(vVelocity.x, vVelocity.y, vVelocity.z);
}

// FUNCTION: 0x4b6f50 ?Notify@CCollisions@@QAEXPAVCGameShip@@0M@Z
void CCollisions::Notify(CGameShip* pcObj, CGameShip* pcOther, float fHit)
{
    if (pcObj->m_bUnk1ec)
        return;
    SShipState* psState = &pcObj->m_sState;
    if (fHit != 0.0f)
    {
        g_pcFlightEngine->Start(&psState->m_sShake, fHit, fHit, 0.5f);
        float fMax = ((float)psState->m_usTurnUnkX + psState->m_usTurnUnkY + psState->m_usTurnUnkZ) * fHit * 0.5f;
        psState->m_vUnk03c.x = (float)g_pRandom->RandRange(-(int)fMax, (int)fMax);
        psState->m_vUnk03c.y = (float)g_pRandom->RandRange(-(int)fMax, (int)fMax);
        psState->m_vUnk03c.z = (float)g_pRandom->RandRange(-(int)fMax, (int)fMax);
    }
    if (g_pSound->IsAudible(5, &g_pGame->GetSelf()->m_sState, psState))
        g_pSound->Play(5, 0, 1);
}

// How fast something with this velocity is.
static inline float GetSpeedSq(const CVector& rvVel) { return rvVel.GetLengthSq(); }
static inline float GetSpeed(const CVector& rvVel) { return sqrtf(GetSpeedSq(rvVel)); }

// FUNCTION: 0x4b7280 ?DoCollisionReflections@CCollisions@@QAEXPAVCGameShip@@0PAUSGfxTouch@@@Z
void CCollisions::DoCollisionReflections(CGameShip* pcObjS, CGameShip* pcObjT, SGfxTouch* psTouch)
{
    SShipState* psStateS = &pcObjS->m_sState;
    SShipState* psStateT = &pcObjT->m_sState;
    CVector vVelS(psStateS->m_vUnk054.x, psStateS->m_vUnk054.y, psStateS->m_vUnk054.z);
    CVector vVelT(psStateT->m_vUnk054.x, psStateT->m_vUnk054.y, psStateT->m_vUnk054.z);
#define GetSceneObj GetSystems
#line 639
    AOA_ASSERT(pcObjS->GetSceneObj());
    AOA_ASSERT(pcObjT->GetSceneObj());
#undef GetSceneObj
    if (pcObjS->m_bInSafeZone || pcObjT->m_bInSafeZone)
        return;
    float fMassS = (float)pcObjS->GetSystems()->m_uUnk178;
    float fMassT = (float)pcObjT->GetSystems()->m_uUnk178;
    if (fMassS <= 0.0f && fMassT <= 0.0f)
    {
        g_cLog.Printf("ERROR (CCollisions::DoCollisionReflections) m1, m2 = 0");
        return;
    }
    const float fBounce = 0.8f;     // the speed that is left
    CVector vNewS;
    CVector vNewT;
    vNewT = (2 * fMassS) * vVelS - (fMassS - fMassT) * vVelT;
    vNewT /= fMassS + fMassT;
    vNewS = vVelT + vNewT - vVelS;
    vNewS *= fBounce;
    vNewT *= fBounce;
    int iTime = COLLISION_TIME;
    float fSpeed = GetSpeed(vVelS);
    float fHit = 0.0f;
    bool bAgain = psStateS->m_dwUnk104 > g_pTimer->GetNow();
    if (psTouch->m_bHasNormal)
    {
        iTime = REFLECT_TIME;
        const CVector* pvNormal = (CVector*)&psTouch->m_vNormal;
        CVector vNormal = *pvNormal;
        float fDot = vNewS.Dot(pvNormal->x, pvNormal->y, pvNormal->z);
        if (fDot < 0.0f)
        {
            vNewS = -vNewS;
            fDot = -fDot;
        }
        vNormal *= fDot + fDot;
        vNewS = vNormal - vNewS;
        // out of the other object
        vNormal = *pvNormal;
        vNormal *= Ramp(fSpeed, 150.0f, 1.0f, 10.0f);
        psStateS->SetPos(vNormal.x + psStateS->m_vPos.x, vNormal.y + psStateS->m_vPos.y, vNormal.z + psStateS->m_vPos.z);
    }
    else
    {
        CVector vApart(psStateS->m_vPos.x - psStateT->m_vPos.x, psStateS->m_vPos.y - psStateT->m_vPos.y,
            psStateS->m_vPos.z - psStateT->m_vPos.z);
        float fDist = vApart.GetLenDot();
        vApart /= fDist;
        float fRadiusS = ((CGfxItemBase*)pcObjS->m_pLabel)->m_fRadius;
        float fRadiusT = ((CGfxItemBase*)pcObjT->m_pLabel)->m_fRadius;
        vApart *= fRadiusS - (fDist - fRadiusT);
        psStateS->SetPos(vApart.x + psStateS->m_vPos.x, vApart.y + psStateS->m_vPos.y, vApart.z + psStateS->m_vPos.z);
    }
    if (fSpeed != 0.0f)
    {
        float fAlong = vVelS.Dot(vNewS) / fSpeed;
        float fChange = vVelS.GetLenDot() - fAlong;
        float fNewSpeed = vNewS.GetLenDot();
        if (fNewSpeed != 0.0f)
            fAlong /= fNewSpeed;
        if (fChange > MAX_SPEED_CHANGE)
            fChange = MAX_SPEED_CHANGE;
        float fSq = fChange * fChange;
        fHit = 0.0034f + 6e-5f * fChange + (fSq * 3e-8f - fSq * fChange * 3e-12f);
        if (fHit > 1.0f)
            fHit = 1.0f;
        else if (fHit < 0.1f)
            fHit = 0.0f;
        vNewS *= fAlong > 0.0f ? fAlong : -fAlong;
    }
    int iWait = (int)(iTime * fHit + 0.5f);
    if (bAgain)
        iWait += psStateS->m_dwUnk104 - g_pTimer->GetNow();
    psStateS->m_dwUnk104 = g_pTimer->GetNow() + iWait;
    if (!pcObjS->m_bUnk1ec)
        psStateS->SetVelocity(vNewS.x, vNewS.y, vNewS.z);
    if (!pcObjT->m_bUnk1ec)
        psStateT->SetVelocity(vNewT.x, vNewT.y, vNewT.z);
    if (g_pGame->GetSelf()->IsChatEnabled() && pcObjT->Unknown3())
        g_pClientComm->SendCollisionKtx(0, pcObjS->GetNetId(), pcObjT->GetNetId(), &vNewT);
    Notify(pcObjS, pcObjT, fHit);
}

// A ship's velocity.
static inline CVector GetVel(const SShipState& rs)
{
    return CVector(rs.m_vUnk054.x, rs.m_vUnk054.y, rs.m_vUnk054.z);
}

// The difference of two vectors, its x rounded to a float (placeholder name).
static inline CVector Subtract(const CVector& rvA, const CVector& rvB)
{
    return CVector((float)(rvA.x - rvB.x), rvA.y - rvB.y, rvA.z - rvB.z);
}

// FUNCTION: 0x4b79a0 ?DoShieldReflection@CCollisions@@QAEXPAVCGameShip@@0PBVCVector@@@Z
void CCollisions::DoShieldReflection(CGameShip* pcObjS, CGameShip* pcObjT, const CVector* pvNormal)
{
    SShipState* psStateS = &pcObjS->m_sState;
    CVector vVelS;
    vVelS.Set(psStateS->m_vUnk054.x, psStateS->m_vUnk054.y, psStateS->m_vUnk054.z);
    CVector vVelT = GetVel(pcObjT->m_sState);
#define GetSceneObj GetSystems
#line 796
    AOA_ASSERT(pcObjS->GetSceneObj());
    AOA_ASSERT(pcObjT->GetSceneObj());
#undef GetSceneObj
    if (pcObjS->m_bInSafeZone || pcObjT->m_bInSafeZone)
        return;
    float fMassS = (float)pcObjS->GetSystems()->m_uUnk178;
    float fMassT = (float)pcObjT->GetSystems()->m_uUnk178;
    if (fMassS <= 0.0f && fMassT <= 0.0f)
    {
        g_cLog.Printf("ERROR (CCollisions::DoCollisionReflections) m1, m2 = 0");
        return;
    }
    if (g_pTimer->m_dwNow - s_dwLastShieldTime < 100 && s_pcLastShield == pcObjT)
        return;
    float fSpeed = vVelS.GetLenRoot();
    g_cLog.Printf("(Time(%d) Shield Collision V(%.2f) pos(%.1f %.1f %.1f) Normal(%.1f %.1f %.1f)", g_pTimer->m_dwNow,
        vVelS.GetLenRoot(), psStateS->m_vPos.x, psStateS->m_vPos.y, psStateS->m_vPos.z, pvNormal->x, pvNormal->y, pvNormal->z);
    s_pcLastShield = pcObjT;
    s_dwLastShieldTime = g_pTimer->m_dwNow;
    CVector vNewS;
    CVector vNewT;
    vNewT = (2 * fMassS) * vVelS - (fMassS - fMassT) * vVelT;
    vNewT /= fMassS + fMassT;
    vNewS = Subtract(vVelT + vNewT, vVelS);
    vNewS *= 0.6f;
    float fOldSpeed = fSpeed;
    fSpeed = vNewS.GetLenRoot();
    if (fSpeed < 580.0f)
        vNewS = *pvNormal * 580.0f;
    else if (fSpeed < 1200.0f)
        vNewS *= 1200.0f / fSpeed;
    CVector vNormal = *pvNormal;
    float fDot = vNewS.Dot(pvNormal->x, pvNormal->y, pvNormal->z);
    if (fDot < 0.0f)
    {
        vNewS = -vNewS;
        fDot = -fDot;
    }
    vNormal *= fDot + fDot;
    vNewS = vNormal - vNewS;
    vNormal = *pvNormal;
    vNormal *= Ramp(fOldSpeed, 150.0f, 1.0f, 10.0f);
    psStateS->SetPos(vNormal.x + psStateS->m_vPos.x, vNormal.y + psStateS->m_vPos.y, vNormal.z + psStateS->m_vPos.z);
    psStateS->m_dwUnk104 = g_pTimer->m_dwNow + COLLISION_TIME;
    psStateS->SetVelocity(vNewS.x, vNewS.y, vNewS.z);
    Notify(pcObjS, pcObjT, 0.05f);
}

// FUNCTION: 0x4b7f30 ?CollideWithPowerup@CCollisions@@QAEXPAVCGameShip@@0@Z
void CCollisions::CollideWithPowerup(CGameShip* pcObj, CGameShip* pcPowerup)
{
    int iMissiles = 0;
    if (!pcObj)
    {
        g_cLog.Printf("WARNING ::CollideWithPowerup pcObj NULL");
        return;
    }
    if (!pcPowerup)
    {
        g_cLog.Printf("WARNING ::CollideWithPowerup pcPowerup NULL");
        return;
    }
    if (pcPowerup->m_cPowerUp >= 5)
        g_cLog.Printf("WARNING ::CollideWithPowerup bad powerup type %d", pcPowerup->m_cPowerUp);
    pcPowerup->Fn49f1a0(false);
    g_pSound->Play(0, 0, 1);
    g_pClientComm->SendHitPowerup(pcPowerup->GetNetId());
    switch (pcPowerup->m_cPowerUp)
    {
    case 0:
    {
        CObjectSystems* pcSystems = pcObj->GetSystems();
        for (CShipSystem* pcSystem = pcSystems->GetFirstMount(OBJCLASS_MISSILE); pcSystem; pcSystem = pcSystems->GetNextMount())
        {
            CMountShipSystem* pcMount = (CMountShipSystem*)pcSystem;
            for (CMountSlot* pcSlot = pcMount->FindSlot(OBJCLASS_MISSILE); pcSlot; pcSlot = pcMount->GetNextSlot())
            {
                if (pcSlot->m_iLoaded < pcSlot->m_iCount)
                {
                    pcSlot->AddCount(1);
                    if (iMissiles <= 0)
                    {
                        pcSlot->m_iUnk4c = 1;
                        pcSlot->SetChanged();
                    }
                    ShowSceneMessage("Missile Added");
                    break;
                }
                iMissiles += pcSlot->GetCount();
            }
        }
        break;
    }
    case 1:
        if (pcObj->GetSystems())
        {
            CShipSystem* pcShield = pcObj->GetSystems()->FindByName("Shield");
            if (pcShield)
            {
                pcShield->m_fLevel += 5.0f;
                if (pcShield->m_fLevel > pcShield->GetMax())
                    pcShield->m_fLevel = pcShield->GetMax();
                ShowSceneMessage("Shield +5");
            }
        }
        break;
    case 2:
        if (pcObj->GetSystems())
        {
            CShipSystem* pcShield = pcObj->GetSystems()->FindByName("Shield");
            if (pcShield)
            {
                pcShield->m_fLevel += 10.0f;
                if (pcShield->m_fLevel > pcShield->GetMax())
                    pcShield->m_fLevel = pcShield->GetMax();
                ShowSceneMessage("Shield +10");
            }
        }
        break;
    case 3:
        if (pcObj->GetSystems())
        {
            CShipSystem* pcShield = pcObj->GetSystems()->FindByName("Shield");
            if (pcShield)
            {
                pcShield->m_fLevel += 20.0f;
                if (pcShield->m_fLevel > pcShield->GetMax())
                    pcShield->m_fLevel = pcShield->GetMax();
                ShowSceneMessage("Shield +20");
            }
        }
        break;
    case 4:
        if (pcObj->GetSystems())
        {
            CObjectSystems* pcSystems = pcObj->GetSystems();
            pcSystems->m_f88 = 0.1f;
            pcSystems->m_f84 = 50.0f;
            pcSystems->m_f80 = 50.0f;
            pcSystems->m_f8c = 0.0f;
            int iRepairs = 2;
            for (CPtrDNode<CShipSystem>* pcNode = pcSystems->m_cSystems.GetFirstNode(); pcNode; pcNode = pcNode->GetNext())
            {
                CShipSystem* pcSystem = pcNode->GetItem();
                if (pcSystem->GetLevel() < pcSystem->GetMax() && pcSystem->m_iType != 4)
                {
                    pcSystem->m_fLevel = pcSystem->GetMax();
                    ShowSceneMessage("Systems Repaired");
                    if (--iRepairs == 0)
                        break;
                }
            }
        }
        break;
    default:
        g_cLog.Printf("WARNING ::CollideWithPowerup default case reached [%d]", pcPowerup->m_cPowerUp);
        break;
    }
    pcPowerup->m_sState.m_dwUnk104 = g_pTimer->GetNow() + 750;
}

// FUNCTION: 0x4b8230 ?CollideWithWarp@CCollisions@@QAEXPAVCGameShip@@0@Z
void CCollisions::CollideWithWarp(CGameShip* pcObj, CGameShip* pcWarp)
{
    if (!pcObj)
    {
        g_cLog.Printf("WARNING ::CollideWithWarp pcObj NULL");
        return;
    }
    if (!pcWarp)
    {
        g_cLog.Printf("WARNING ::CollideWithWarp pcWarp NULL");
        return;
    }
    const CVector& rvVelocity = *(CVector*)&pcObj->m_sState.m_vUnk054;
    float fSpeed = rvVelocity.GetLength();
    if (fSpeed < 100.0f)
        fSpeed = 100.0f;
    pcObj->m_sState.SetPos(rvVelocity.x / fSpeed * 1000.0f + pcWarp->m_sState.m_vUnk070.x,
        rvVelocity.y / fSpeed * 1000.0f + pcWarp->m_sState.m_vUnk070.y,
        rvVelocity.z / fSpeed * 1000.0f + pcWarp->m_sState.m_vUnk070.z);
    g_pSound->Play(0x29, 0, 1);
    g_pClientComm->SendEmitSound(0, g_pGame->GetSelf()->GetNetId(), 0x29);
}

// FUNCTION: 0x4b8310 ?CollideWithFlag@CCollisions@@QAEXPAVCGameShip@@0@Z
void CCollisions::CollideWithFlag(CGameShip* pcObj, CGameShip* pcFlag)
{
    if (!pcObj)
    {
        g_cLog.Printf("WARNING ::CollideWithFlag pcObj NULL");
        return;
    }
    if (!pcFlag)
    {
        g_cLog.Printf("WARNING ::CollideWithFlag pcFlag NULL");
        return;
    }
    if (pcObj->m_pcLastFlag == pcFlag && pcObj->m_dwFlagTime > g_pTimer->GetNow())
    {
        pcObj->m_dwFlagTime = g_pTimer->GetNow() + m_lFlagTime;
        return;
    }
    g_cLog.Printf("CCollisions::CollideWithFlag [%s]->[%s]", pcObj->GetName(), pcFlag->GetName());
    pcObj->m_pcLastFlag = pcFlag;
    pcObj->m_dwFlagTime = g_pTimer->GetNow() + m_lFlagTime;
    if (g_pGame->m_bUnkddb5d)
    {
        g_pGame->OnEnterSafeZone(g_pGame->GetSelf());
        CGameShip* pcShip;
        for (int i = 0; g_asFlags[i].m_szName[0] != '~'; i++)
        {
            if (strcmp(pcFlag->GetName(), g_asFlags[i].m_szName) == 0)
            {
                switch (i)
                {
                case 0:
                    pcShip = g_pGame->AddAI("Ym Khtat", g_asFlags[0].m_vPos.x,
                        g_asFlags[0].m_vPos.y, g_asFlags[0].m_vPos.z + 5000.0f, NULL);
                    pcShip->m_pcOwner = g_pGame->GetSelf();
                    pcShip->SetName("Ym Khtat", 1);
                    g_pGame->SetObjectToBotTeam(pcShip);
                    break;
                case 1:
                    pcShip = g_pGame->AddAI("Zkole", g_asFlags[1].m_vPos.x,
                        g_asFlags[1].m_vPos.y, g_asFlags[1].m_vPos.z + 5000.0f, NULL);
                    pcShip->SetName("Zkole", 1);
                    pcShip->m_pcOwner = g_pGame->GetSelf();
                    g_pGame->SetObjectToBotTeam(pcShip);
                    break;
                case 2:
                    pcShip = g_pGame->AddAI("Vermok", g_asFlags[2].m_vPos.x,
                        g_asFlags[2].m_vPos.y, g_asFlags[2].m_vPos.z + 5000.0f, NULL);
                    pcShip->SetName("Vermok 1", 1);
                    pcShip->m_pcOwner = g_pGame->GetSelf();
                    g_pGame->SetObjectToBotTeam(pcShip);
                    pcShip = g_pGame->AddAI("Vermok", g_asFlags[2].m_vPos.x,
                        g_asFlags[2].m_vPos.y + 5000.0f, g_asFlags[2].m_vPos.z, NULL);
                    pcShip->SetName("Vermok 2", 1);
                    pcShip->m_pcOwner = g_pGame->GetSelf();
                    g_pGame->SetObjectToBotTeam(pcShip);
                    pcShip = g_pGame->AddAI("Vermok", g_asFlags[2].m_vPos.x + 5000.0f,
                        g_asFlags[2].m_vPos.y, g_asFlags[2].m_vPos.z, NULL);
                    pcShip->SetName("Vermok 3", 1);
                    pcShip->m_pcOwner = g_pGame->GetSelf();
                    g_pGame->SetObjectToBotTeam(pcShip);
                    break;
                case 3:
                    pcShip = g_pGame->AddAI("Mkulat", g_asFlags[3].m_vPos.x,
                        g_asFlags[3].m_vPos.y, g_asFlags[3].m_vPos.z + 5000.0f, NULL);
                    pcShip->SetName("Mkulat 1", 1);
                    pcShip->m_pcOwner = g_pGame->GetSelf();
                    g_pGame->SetObjectToBotTeam(pcShip);
                    pcShip = g_pGame->AddAI("Mkulat", g_asFlags[3].m_vPos.x,
                        g_asFlags[3].m_vPos.y + 5000.0f, g_asFlags[3].m_vPos.z, NULL);
                    pcShip->SetName("Mkulat 2", 1);
                    pcShip->m_pcOwner = g_pGame->GetSelf();
                    g_pGame->SetObjectToBotTeam(pcShip);
                    pcShip = g_pGame->AddAI("Mkulat", g_asFlags[3].m_vPos.x + 5000.0f,
                        g_asFlags[3].m_vPos.y, g_asFlags[3].m_vPos.z, NULL);
                    pcShip->SetName("Mkulat 3", 1);
                    pcShip->m_pcOwner = g_pGame->GetSelf();
                    g_pGame->SetObjectToBotTeam(pcShip);
                    pcShip = g_pGame->AddAI("Mkulat", g_asFlags[3].m_vPos.x + 5000.0f,
                        g_asFlags[3].m_vPos.y, g_asFlags[3].m_vPos.z + 5000.0f, NULL);
                    pcShip->SetName("Mkulat 4", 1);
                    pcShip->m_pcOwner = g_pGame->GetSelf();
                    g_pGame->SetObjectToBotTeam(pcShip);
                    break;
                case 4:
                    pcShip = g_pGame->AddAI("Zkole", g_asFlags[4].m_vPos.x,
                        g_asFlags[4].m_vPos.y, g_asFlags[4].m_vPos.z + 5000.0f, NULL);
                    pcShip->SetName("II Zkole 1", 1);
                    pcShip->m_pcOwner = g_pGame->GetSelf();
                    g_pGame->SetObjectToBotTeam(pcShip);
                    pcShip = g_pGame->AddAI("Zkole", g_asFlags[4].m_vPos.x,
                        g_asFlags[4].m_vPos.y + 5000.0f, g_asFlags[4].m_vPos.z, NULL);
                    pcShip->SetName("II Zkole 2", 1);
                    pcShip->m_pcOwner = g_pGame->GetSelf();
                    g_pGame->SetObjectToBotTeam(pcShip);
                    break;
                case 5:
                    pcShip = g_pGame->AddAI("Kafic", g_asFlags[5].m_vPos.x,
                        g_asFlags[5].m_vPos.y, g_asFlags[5].m_vPos.z + 5000.0f, NULL);
                    pcShip->SetName("Kafic 1", 1);
                    pcShip->m_pcOwner = g_pGame->GetSelf();
                    g_pGame->SetObjectToBotTeam(pcShip);
                    pcShip = g_pGame->AddAI("Kafic", g_asFlags[5].m_vPos.x,
                        g_asFlags[5].m_vPos.y + 5000.0f, g_asFlags[5].m_vPos.z, NULL);
                    pcShip->SetName("Kafic 2", 1);
                    pcShip->m_pcOwner = g_pGame->GetSelf();
                    g_pGame->SetObjectToBotTeam(pcShip);
                    break;
                case 6:
                    pcShip = g_pGame->AddAI("Ym Khtat", g_asFlags[6].m_vPos.x,
                        g_asFlags[6].m_vPos.y, g_asFlags[6].m_vPos.z + 5000.0f, NULL);
                    pcShip->SetName("III Ym Khtat 1", 1);
                    pcShip->m_pcOwner = g_pGame->GetSelf();
                    g_pGame->SetObjectToBotTeam(pcShip);
                    pcShip = g_pGame->AddAI("Ym Khtat", g_asFlags[6].m_vPos.x,
                        g_asFlags[6].m_vPos.y, g_asFlags[6].m_vPos.z - 5000.0f, NULL);
                    pcShip->SetName("III Ym Khtat 2", 1);
                    pcShip->m_pcOwner = g_pGame->GetSelf();
                    g_pGame->SetObjectToBotTeam(pcShip);
                    pcShip = g_pGame->AddAI("Ym Khtat", g_asFlags[6].m_vPos.x,
                        g_asFlags[6].m_vPos.y + 5000.0f, g_asFlags[6].m_vPos.z, NULL);
                    pcShip->SetName("III Ym Khtat 3", 1);
                    pcShip->m_pcOwner = g_pGame->GetSelf();
                    g_pGame->SetObjectToBotTeam(pcShip);
                    return;
                case 7:
                    pcShip = g_pGame->AddAI("Vasa Chovo", g_asFlags[7].m_vPos.x,
                        g_asFlags[7].m_vPos.y, g_asFlags[7].m_vPos.z + 5000.0f, NULL);
                    pcShip->SetName("III Vasa Chovo 1", 1);
                    pcShip->m_pcOwner = g_pGame->GetSelf();
                    g_pGame->SetObjectToBotTeam(pcShip);
                    pcShip = g_pGame->AddAI("Vasa Chovo", g_asFlags[7].m_vPos.x,
                        g_asFlags[7].m_vPos.y, g_asFlags[7].m_vPos.z - 5000.0f, NULL);
                    pcShip->SetName("III Vasa Chovo 2", 1);
                    pcShip->m_pcOwner = g_pGame->GetSelf();
                    g_pGame->SetObjectToBotTeam(pcShip);
                    pcShip = g_pGame->AddAI("Vasa Chovo", g_asFlags[7].m_vPos.x,
                        g_asFlags[7].m_vPos.y + 5000.0f, g_asFlags[7].m_vPos.z, NULL);
                    pcShip->SetName("III Vasa Chovo 3", 1);
                    pcShip->m_pcOwner = g_pGame->GetSelf();
                    g_pGame->SetObjectToBotTeam(pcShip);
                    break;
                case 8:
                    pcShip = g_pGame->AddAI("Naroch", g_asFlags[8].m_vPos.x,
                        g_asFlags[8].m_vPos.y, g_asFlags[8].m_vPos.z + 5000.0f, NULL);
                    pcShip->SetName("II Naroch 1", 1);
                    pcShip->m_pcOwner = g_pGame->GetSelf();
                    g_pGame->SetObjectToBotTeam(pcShip);
                    pcShip = g_pGame->AddAI("Naroch", g_asFlags[8].m_vPos.x,
                        g_asFlags[8].m_vPos.y, g_asFlags[8].m_vPos.z - 5000.0f, NULL);
                    pcShip->SetName("II Naroch 2", 1);
                    pcShip->m_pcOwner = g_pGame->GetSelf();
                    g_pGame->SetObjectToBotTeam(pcShip);
                    break;
                }
                return;
            }
        }
    }
    else
        g_pClientComm->SendHitFlag(0, pcFlag->GetNetId(), true, g_pGame->GetSelf()->GetNetId());
}

// FUNCTION: 0x4b8b90 ?CollideWithCaptureFlag@CCollisions@@QAEXPAVCGameShip@@0@Z
void CCollisions::CollideWithCaptureFlag(CGameShip* pcObj, CGameShip* pcFlag)
{
    if (!pcObj)
    {
        g_cLog.Printf("WARNING ::CollideWithCaptureFlag pcObj NULL");
        return;
    }
    if (!pcFlag)
    {
        g_cLog.Printf("WARNING ::CollideWithCaptureFlag pcFlag NULL");
        return;
    }
    if (pcObj->Unknown3() && !pcObj->m_pcFlag)
    {
        if (pcObj->m_pcLastFlag == pcFlag && pcObj->m_dwFlagTime > g_pTimer->GetNow())
        {
            pcObj->m_dwFlagTime = g_pTimer->GetNow() + m_lFlagTime;
            return;
        }
        g_cLog.Printf("CCollisions::CollideWithCaptureFlag [%s]->[%s]", pcObj->GetName(), pcFlag->GetName());
        pcObj->m_pcLastFlag = pcFlag;
        pcObj->m_dwFlagTime = g_pTimer->GetNow() + m_lFlagTime;
        g_pClientComm->SendHitFlag(0, pcFlag->GetNetId(), true, g_pGame->GetSelf()->GetNetId());
    }
}

// FUNCTION: 0x4b8c90 ??0?$CPtrDNode@USCollisionObj@@@@QAE@PAV?$CPtrDataList@USCollisionObj@@@@PAUSCollisionObj@@PBK@Z
// FUNCTION: 0x4b8d40 ??_G?$CPtrDNode@USCollisionObj@@@@UAEPAXI@Z
