// CGameShip, a ship in the game's tables, and CPlayer, a ship of the local
// player. The obj sits between AoA_DispMgr.cpp and AoA_Notify.cpp; no __FILE__
// survives, so the file name is a placeholder. The log strings call the
// classes CObject and CPlayer.
#include "Str.hpp"
#include "WinTypes.hpp"
#include <math.h>
#include "AoAScene.h"
#include "AoAGame.h"
#include "GfxObj.hpp"
#include "AOAStationDlg.h"
#include "ResMgr.hpp"
#include "Timer.hpp"
#include "Random.hpp"
#include "GunSystemData.hpp"
#include "MissileSystemData.hpp"
#include "AoA_Gunshot.hpp"
#include "ClientComm.h"
#include "AutoPilot.hpp"
#include "ZoneHandler.hpp"
#include "GfxItemBase.hpp"

extern CTimer* g_pcTime;                // 0x5e350c
extern CResMgr g_cResMgr;               // 0x5e4200
extern CRandom* g_pcRandom;              // 0x5e34ec
extern int g_iVersionMajor;             // 0x5d16dc
extern int g_iVersionMinor;             // 0x5d16e0
extern int g_iVersionBuild;             // 0x5e3b40

// FUNCTION: AOA_2_8_0 0x49c920
// ??0CGameShip@@QAE@XZ
CGameShip::CGameShip()
{
    m_bPrivMode = false;
    m_bKeepInSafeZone = false;
    m_bSelfNear = false;
    m_bReportKill = false;
    m_fBounty = 0.0f;
    m_bFollowsTeam = true;
    m_iUnk1c8 = -1;
    m_iCarryTime = -1;
    m_pNext = NULL;
    m_pUnk180 = NULL;
    m_pcAI = 0;
    m_pcOwner = NULL;
    m_bInWarningRange = false;
    m_dwNetId = 0;
    m_psTerrainExtra = NULL;
    m_pTeam = NULL;
    m_pcParent = NULL;
    m_bChaseTarget = false;
    m_bHeldInZone = false;
    m_bUnk2e4 = true;
    m_bEnabled = false;
    m_bInSafeZone = false;
    m_bInRadiationZone = false;
    m_bInHeatZone = false;
    m_bSolid = true;
    m_bTerrain = false;
    m_bZone = false;
    m_bMissile = false;
    m_bHidden = false;
    m_bHitBySelf = false;
    m_bPowerup = false;
    m_cDamageLevel = 100;
    m_iBlipType = 1;
    m_dwFps = 0;
    m_dwPing = 0;
    m_iShields = 0;
    m_pcLastFlag = 0;
    m_dwFlagTime = 0;
    m_dwLastAttacker = 0;
    m_dwLastHitTime = 0;
    m_pcTargetShip = NULL;
    m_bDead = false;
    m_fDamageMod = 0.0f;
    m_fECMShift = 0.0f;
    m_fECM = 0.0f;
    m_fECCM = 0.0f;
    m_bHasECCM = false;
    m_bHasECM = false;
    m_dwLifeEnd = 0;
    m_iWindowMode = 3;
    m_iWindowSlot = 2;
    m_pcSceneObj = new CSceneObj(0);
    m_pLabel = new CGfxObj;
    m_psUnk194 = NULL;
    m_bActive = false;
    m_bInvulnerable = false;
    m_bImmobile = false;
    m_bClipping = false;
    SetName("---", 1);
    m_sState.m_fEnginePower = 1.0f;
    m_iTerrainType = 0xe;
    m_bSequentialFire = true;
    m_pdwLoadTimes = NULL;
    m_bSimpleDamage = true;
    m_bSnapToServer = false;
    m_pcFlag = NULL;
    m_iReturnTime = 0;
    m_pcAutoPilot = NULL;
    m_dwGroup = 0;
    m_dwUnk324 = 0;
    m_psMission = NULL;
    m_bPlayer = false;
    m_bUnk311 = false;
    m_dwNextRepair = 0;
    m_bNearNotified = false;
    m_bUnk32d = false;
}

// SYNTHETIC: AOA_2_8_0 0x49cc80
// ??_GCGameShip@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x49cca0
// ??1CGameShip@@UAE@XZ
CGameShip::~CGameShip()
{
    if (m_pcSceneObj)
    {
        delete m_pcSceneObj;
        m_pcSceneObj = NULL;
    }
    if (m_pLabel)
    {
        delete m_pLabel;
        m_pLabel = NULL;
    }
    if (m_psUnk194)
    {
        delete m_psUnk194;
        m_psUnk194 = NULL;
    }
    if (m_psTerrainExtra)
    {
        delete m_psTerrainExtra;
        m_psTerrainExtra = NULL;
    }
    if (m_pdwLoadTimes)
    {
        delete [] m_pdwLoadTimes;
        m_pdwLoadTimes = NULL;
    }
    if (m_pcAutoPilot)
    {
        delete m_pcAutoPilot;
        m_pcAutoPilot = NULL;
    }
    if (m_psMission)
    {
        delete m_psMission;
        m_psMission = NULL;
    }
}

// FUNCTION: AOA_2_8_0 0x49ce10
// ?SetChaseTarget@CGameShip@@QAEX_N@Z
void CGameShip::SetChaseTarget(bool bOn)
{
    m_bChaseTarget = bOn;
    m_bSolid = !bOn;
}

// FUNCTION: AOA_2_8_0 0x49ce30
// ?SetTerrainType@CGameShip@@QAEXH@Z
void CGameShip::SetTerrainType(int iType)
{
    m_iTerrainType = iType;
    switch (iType)
    {
    case 0:
    case 1:
    case 3:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 14:
        m_bSolid = true;
        break;
    case 2:
    case 4:
    case 5:
    case 11:
    case 12:
        m_bSolid = false;
        break;
    default:
        g_cLog.Printf("CObject::SetTerrainType Unhandeled type[%d]", iType);
        m_bSolid = false;
        break;
    }
}

// FUNCTION: AOA_2_8_0 0x49cea0
// ?Update@CGameShip@@QAEXK@Z
void CGameShip::Update(DWORD dwFrameTime)
{
    if (m_bInSafeZone)
        g_pcScene->SetMusicMood(6);
    m_dwFrameTime = dwFrameTime;
    if (m_dwLifeEnd && m_dwLifeEnd < g_pcTime->m_dwNow)
    {
        m_bDead = true;
        m_dwLifeEnd = 0;
        return;
    }
    if (m_dwLastAttacker && g_pcTime->m_dwNow - m_dwLastHitTime > 100)
    {
        m_dwLastHitTime = 0;
        m_dwLastAttacker = 0;
    }
    if (m_pcAutoPilot && m_pcAutoPilot->m_bOn && m_bActive && m_bEnabled)
        m_pcAutoPilot->Update(this);
    if (m_bInSafeZone)
        CShieldSystemData::s_fScale = 6.0f;
    else
        CShieldSystemData::s_fScale = 1.0f;

    int iCount = 0;
    for (CMountSystemData* pcMount = (CMountSystemData*)m_pcSceneObj->GetFirstMount(OBJCLASS_MISSILE); pcMount;
         pcMount = (CMountSystemData*)m_pcSceneObj->GetNextMount())
    {
        for (CMountSlot* pcSlot = pcMount->FindSlot(OBJCLASS_MISSILE); pcSlot; pcSlot = pcMount->GetNextSlot())
        {
            if (pcSlot->m_iLoaded > 0)
            {
                CSceneObj* pcType = g_cResMgr.FindObjType(pcSlot->m_cName.Str());
                if (pcType)
                {
                    CMissileSystemData* pcWarhead = (CMissileSystemData*)pcType->Get(ceSystemMissile);
                    if (pcWarhead && pcWarhead->m_iKind == 4)
                        iCount += pcSlot->m_iLoaded;
                }
            }
        }
    }
    SFlightScale* psScale = &m_sState.m_sFlightScale;
    psScale->Add(iCount, 3, 0.1f);
    psScale->Set(psScale->Get());

    if (this != g_pcWorld->GetSelf())
    {
        PredictState();
        TriggerGunshots();
    }
    else if (!m_bChaseTarget)
    {
        UpdateSelf();
        TriggerPCGunshots();
    }
    else
        UpdateWatching();
    Update2(g_pcTime->m_dwNow);
}

// FUNCTION: AOA_2_8_0 0x49d070
// ?UpdateTimers@CGameShip@@QAEXK@Z
void CGameShip::UpdateTimers(DWORD dwArg)
{
    m_dwFrameTime = dwArg;
    if (m_dwUnk2f0)
    {
        m_dwUnk2f0 -= dwArg;
        if ((int)m_dwUnk2f0 < 0)
            m_dwUnk2f0 = 0;
    }
    if (m_iDormant > 0)
    {
        m_iDormant -= dwArg;
        if (m_iDormant <= 0)
        {
            g_cLog.Printf("TRACE: ReActivate Dormant object (%s) (%.1f %.1f %.1f)", m_szName,
                          m_sState.m_vPos.x, m_sState.m_vPos.y, m_sState.m_vPos.z);
            if (m_pLabel)
                m_pLabel->SetEnabled(true);
            m_iDormant = -1;
        }
    }
    if (m_iUnk1c8 > 0)
    {
        m_iUnk1c8 -= m_dwFrameTime;
        if (m_iUnk1c8 <= 0)
            m_iUnk1c8 = -1;
    }
    if (m_iCarryTime > 0)
    {
        m_iCarryTime -= m_dwFrameTime;
        if (m_iCarryTime <= 0)
            m_iCarryTime = -1;
    }
    if (m_iReturnTime)
    {
        m_iReturnTime -= m_dwFrameTime;
        if (m_iReturnTime <= 0)
        {
            m_bEnabled = true;
            m_iReturnTime = 0;
        }
    }
}

// FUNCTION: AOA_2_8_0 0x49d180
// ?TriggerPCGunshots@CGameShip@@QAEXXZ
void CGameShip::TriggerPCGunshots()
{
    CGunSystemData* pcBest = NULL;
    CGunSystemData* pcGun;
    if (g_pcWorld->DoesObjectHaveTurrets(this) && !m_bInSafeZone)
    {
        for (pcGun = (CGunSystemData*)m_pcSceneObj->Get(ceSystemGun); pcGun; pcGun = (CGunSystemData*)m_pcSceneObj->GetNext())
        {
            if (pcGun->m_dwGunType == ceSystemTurret && pcGun->m_bTurretFire && pcGun->CheckCharged())
            {
                pcGun->OnShot();
                g_pcWorld->IncShotsFired();
                g_pcGunShotsMgr->Add(this, pcGun);
                if (pcGun->m_cFireSound.GetLength() == 0)
                    pcGun->SetGrade((char)pcGun->m_iGrade);
                int iSound = g_pcSound->GetNames()->Find(&pcGun->m_cFireSound);
                g_pcSound->SetVolume(iSound, 0xe7);
                g_pcSound->SetPan(iSound, 0);
                g_pcSound->Play(iSound, 0, 1);
                if (m_bInvulnerable)
                    pcGun->Cool(1000.0f);
            }
        }
    }
    if (!(m_sState.m_dwControls & 0x40) && !(m_sState.m_dwControls & 0x20000))
    {
        m_bFiring = false;
        return;
    }
    if (m_bSequentialFire)
    {
        int iHeat = -1;
        for (pcGun = (CGunSystemData*)m_pcSceneObj->Get(ceSystemGun); pcGun; pcGun = (CGunSystemData*)m_pcSceneObj->GetNext())
        {
            if (pcGun->CheckCharged() && pcGun->IsTriggered() && (char)pcGun->m_iGrade &&
                pcGun->m_dwGunType != ceSystemTurret)
            {
                if (pcGun->m_sHeat < iHeat || iHeat == -1)
                {
                    pcBest = pcGun;
                    iHeat = pcGun->m_sHeat;
                }
            }
        }
        if (!pcBest)
            return;
        if (!m_bFiring)
        {
            m_bFiring = true;
            unsigned int uGuns = m_pcSceneObj->GetGroupSize(ceSystemGun);
            int iStep;
            if (uGuns && pcBest->GetRate() != 0.0f)
                iStep = (int)(1000.0f / pcBest->GetRate() / uGuns);
            else
                iStep = 200;
            int iGun = 1;
            for (pcGun = (CGunSystemData*)m_pcSceneObj->Get(ceSystemGun); pcGun; pcGun = (CGunSystemData*)m_pcSceneObj->GetNext())
            {
                if ((char)pcGun->m_iGrade && pcGun->CheckCharged() && pcGun->m_dwGunType != ceSystemTurret)
                {
                    pcGun->SetLastShot(g_pcTime->m_dwNow + iStep * iGun++);
                }
            }
        }
        if (pcBest->IsTriggered())
        {
            pcBest->OnShot();
            g_pcWorld->IncShotsFired();
            g_pcGunShotsMgr->Add(this, pcBest);
            if (pcBest->m_cFireSound.GetLength() == 0)
                pcBest->SetGrade((char)pcBest->m_iGrade);
            int iSound = g_pcSound->GetNames()->Find(&pcBest->m_cFireSound);
            g_pcSound->SetVolume(iSound, 0xe7);
            g_pcSound->SetPan(iSound, 0);
            g_pcSound->Play(iSound, 0, 1);
            if (m_bInvulnerable)
                pcBest->Cool(1000.0f);
        }
        else
            g_cLog.Printf("WARNING ::TriggerPCGunshots Bit set but gun not active (1)");
    }
    else
    {
        for (pcGun = (CGunSystemData*)m_pcSceneObj->Get(ceSystemGun); pcGun; pcGun = (CGunSystemData*)m_pcSceneObj->GetNext())
        {
            if (pcGun->CheckCharged() && pcGun->IsTriggered() && (char)pcGun->m_iGrade &&
                pcGun->m_dwGunType != ceSystemTurret)
            {
                pcGun->OnShot();
                g_pcWorld->IncShotsFired();
                g_pcGunShotsMgr->Add(this, pcGun);
                if (pcGun->m_cFireSound.GetLength() == 0)
                    pcGun->SetGrade((char)pcGun->m_iGrade);
                int iSound = g_pcSound->GetNames()->Find(&pcGun->m_cFireSound);
                g_pcSound->SetVolume(iSound, 0xe7);
                g_pcSound->SetPan(iSound, 0);
                g_pcSound->Play(iSound, 0, 1);
                if (m_bInvulnerable)
                    pcGun->Cool(1000.0f);
            }
        }
    }
}

// FUNCTION: AOA_2_8_0 0x49d5e0
// ?TriggerGunshots@CGameShip@@QAEXXZ
void CGameShip::TriggerGunshots()
{
    CGunSystemData* pcGun;
    if (m_bInSafeZone)
        return;
    if (g_pcWorld->DoesObjectHaveTurrets(this))
    {
        for (pcGun = (CGunSystemData*)m_pcSceneObj->Get(ceSystemGun); pcGun; pcGun = (CGunSystemData*)m_pcSceneObj->GetNext())
        {
            if (pcGun->m_dwGunType == ceSystemTurret && pcGun->m_bTurretFire && pcGun->IsReloaded())
            {
                pcGun->ResetReload();
                int iGrade = (signed char)pcGun->m_iGrade;
                g_pcGunShotsMgr->Add(this, pcGun);
                if (g_pcSound->IsAudible(g_asGunGrades[iGrade].cName, &g_pcWorld->GetSelf()->m_sState, &m_sState))
                    g_pcSound->Play(g_asGunGrades[iGrade].cName, 0, 1);
            }
        }
    }
    if (!(m_sState.m_dwControls & 0x40))
    {
        m_bFiring = false;
        return;
    }
    if (m_bSequentialFire)
    {
        for (pcGun = (CGunSystemData*)m_pcSceneObj->Get(ceSystemGun); pcGun; pcGun = (CGunSystemData*)m_pcSceneObj->GetNext())
        {
            if (pcGun->IsReloaded() && (char)pcGun->m_iGrade)
                break;
        }
        if (pcGun && !m_bFiring)
        {
            m_bFiring = true;
            unsigned int uGuns = m_pcSceneObj->GetGroupSize(ceSystemGun);
            int iStep;
            if (uGuns && pcGun->GetRate() != 0.0f)
                iStep = (int)(1000.0f / pcGun->GetRate() / uGuns);
            else
                iStep = 200;
            int iGun = 1;
            for (pcGun = (CGunSystemData*)m_pcSceneObj->Get(ceSystemGun); pcGun; pcGun = (CGunSystemData*)m_pcSceneObj->GetNext())
            {
                if ((char)pcGun->m_iGrade && pcGun->IsReloaded())
                {
                    pcGun->ResetReload();
                    int iGrade = (signed char)pcGun->m_iGrade;
                    g_pcGunShotsMgr->Add(this, pcGun);
                    if (g_pcSound->IsAudible(g_asGunGrades[iGrade].cName, &g_pcWorld->GetSelf()->m_sState, &m_sState))
                        g_pcSound->Play(g_asGunGrades[iGrade].cName, 0, 1);
                    pcGun->SetLastShot(g_pcTime->m_dwNow + iStep * iGun++);
                }
            }
        }
    }
    else
    {
        for (pcGun = (CGunSystemData*)m_pcSceneObj->Get(ceSystemGun); pcGun; pcGun = (CGunSystemData*)m_pcSceneObj->GetNext())
        {
            if (pcGun->IsReloaded())
            {
                pcGun->ResetReload();
                int iGrade = (signed char)pcGun->m_iGrade;
                g_pcGunShotsMgr->Add(this, pcGun);
                if (g_pcSound->IsAudible(g_asGunGrades[iGrade].cName, &g_pcWorld->GetSelf()->m_sState, &m_sState))
                    g_pcSound->Play(g_asGunGrades[iGrade].cName, 0, 1);
            }
        }
    }
}

// Takes the ship's place from its graphics when the camera follows its target,
// else hands it over, and moves the graphics on to dwTime.
// FUNCTION: AOA_2_8_0 0x49d910
// ?Update2@CGameShip@@QAEXK@Z
void CGameShip::Update2(DWORD dwTime)
{
    if (m_bChaseTarget)
    {
        CFrame* pcFrame = m_pLabel->m_cNode.GetMatrix();
        m_sState.m_aafAxis[0][0] = pcFrame->m_vRight.x;
        m_sState.m_aafAxis[1][0] = pcFrame->m_vRight.y;
        m_sState.m_aafAxis[2][0] = pcFrame->m_vRight.z;
        m_sState.m_vRight.x = m_sState.m_aafAxis[0][0];
        m_sState.m_vRight.y = m_sState.m_aafAxis[1][0];
        m_sState.m_vRight.z = m_sState.m_aafAxis[2][0];
        m_sState.m_aafAxis[0][1] = pcFrame->m_vUp.x;
        m_sState.m_aafAxis[1][1] = pcFrame->m_vUp.y;
        m_sState.m_aafAxis[2][1] = pcFrame->m_vUp.z;
        m_sState.m_vUp.x = m_sState.m_aafAxis[0][1];
        m_sState.m_vUp.y = m_sState.m_aafAxis[1][1];
        m_sState.m_vUp.z = m_sState.m_aafAxis[2][1];
        m_sState.m_aafAxis[0][2] = pcFrame->m_vDir.x;
        m_sState.m_aafAxis[1][2] = pcFrame->m_vDir.y;
        m_sState.m_aafAxis[2][2] = pcFrame->m_vDir.z;
        m_sState.m_vDir.x = m_sState.m_aafAxis[0][2];
        m_sState.m_vDir.y = m_sState.m_aafAxis[1][2];
        m_sState.m_vDir.z = m_sState.m_aafAxis[2][2];
        D3DVECTOR vPos;
        pcFrame->GetPos(&vPos);
        m_sState.m_vPos.x = vPos.x;
        m_sState.m_vPos.y = vPos.y;
        m_sState.m_vPos.z = vPos.z;
    }
    else
    {
        CMatrix cMatrix;
        cMatrix.m_vRight.x = m_sState.m_aafAxis[0][0];
        cMatrix.m_vRight.y = m_sState.m_aafAxis[1][0];
        cMatrix.m_vRight.z = m_sState.m_aafAxis[2][0];
        cMatrix.m_fPad0c = 0.0f;
        cMatrix.m_vUp.x = m_sState.m_aafAxis[0][1];
        cMatrix.m_vUp.y = m_sState.m_aafAxis[1][1];
        cMatrix.m_vUp.z = m_sState.m_aafAxis[2][1];
        cMatrix.m_fPad1c = 0.0f;
        cMatrix.m_vDir.x = m_sState.m_aafAxis[0][2];
        cMatrix.m_vDir.y = m_sState.m_aafAxis[1][2];
        cMatrix.m_vDir.z = m_sState.m_aafAxis[2][2];
        cMatrix.m_fPad2c = 0.0f;
        ((CVector&)cMatrix.m_vPos).Set(m_sState.m_vPos.x, m_sState.m_vPos.y, m_sState.m_vPos.z);
        cMatrix.m_fPad3c = 1.0f;
        m_pLabel->m_cNode.SetMatrix(&cMatrix, true);
        m_pLabel->m_cNode.m_vVelocity.Set(m_sState.m_vVelocity.x, m_sState.m_vVelocity.y, m_sState.m_vVelocity.z);
    }
    m_pLabel->SetTime(dwTime);
}

// FUNCTION: AOA_2_8_0 0x49daf0
// ?Reset@CGameShip@@UAEXXZ
void CGameShip::Reset()
{
    m_sState.Reset();
    m_bPrivMode = false;
    m_bKeepInSafeZone = false;
    m_bSelfNear = false;
    m_bReportKill = false;
    m_dwLifeEnd = 0;
    m_fBounty = 0.0f;
    m_bFollowsTeam = true;
    m_pcLastFlag = 0;
    m_dwFlagTime = 0;
    m_iCarryTime = -1;
    m_iUnk1c8 = -1;
    if (m_psTerrainExtra)
    {
        delete m_psTerrainExtra;
        m_psTerrainExtra = NULL;
    }
    m_dwNetId = 0;
    m_pcParent = NULL;
    m_pTeam = NULL;
    m_bChaseTarget = false;
    m_bHeldInZone = false;
    m_bInSafeZone = false;
    m_bInRadiationZone = false;
    m_bInHeatZone = false;
    m_bSolid = true;
    m_bLogHits = true;
    m_bEnabled = false;
    m_bTerrain = false;
    m_bMissile = false;
    m_bHidden = false;
    m_pcTargetShip = NULL;
    m_pcOwner = NULL;
    m_bUnk32d = false;
    m_bHitBySelf = false;
    m_bPowerup = false;
    m_dwDeathType = 0;
    m_cDamageLevel = 100;
    m_dwFps = 0;
    m_dwPing = 0;
    m_iShields = 0;
    m_bHasECM = false;
    m_bHasECCM = false;
    m_bDead = false;
    m_sState.Reset();
    m_pLabel->Clear();
    m_bActive = false;
    m_bInvulnerable = false;
    m_bClipping = false;
    m_iWindowMode = 3;
    m_iWindowSlot = 2;
    m_iBlipType = 1;
    m_pcSceneObj->Reset();
    m_fDamageMod = 0.0f;
    m_fECMShift = 0.0f;
    m_fECM = 0.0f;
    m_fECCM = 0.0f;
    m_bSequentialFire = true;
    m_bFiring = false;
    m_pcAI = 0;
    m_dwUnk2f0 = 0;
    m_bAITarget = false;
    m_fMaxShield = 1.0f;
    m_fShield = 1.0f;
    m_iDormant = -1;
    m_iOwnTeamSlot = 0;
    m_iOtherTeamSlot = 1;
    m_bSnapToServer = false;
    m_pcFlag = NULL;
    m_iReturnTime = 0;
    m_cSquadName.Empty();
    m_bUnk311 = false;
    m_bDocked = false;
    m_dwNextRepair = 0;
    m_bNearNotified = false;
    m_fSpacing = 0.0f;
    m_iFormation = 0;
    m_iFormationSlot = 0;
    if (m_pcAutoPilot)
        m_pcAutoPilot->SetActive(false, NULL);
}

// FUNCTION: AOA_2_8_0 0x49dd20
// ?Activate@CGameShip@@UAEXXZ
void CGameShip::Activate()
{
    if (!m_bActive)
    {
        m_bEnabled = true;
        m_sState.m_bUnk108 = false;
        m_bActive = true;
        g_pcWorld->UpdateWarnings(1);
        g_pcWorld->m_pParams->GetValue("DAMAGEALARMPERCENTLEVEL", &m_fDamageAlarm);
        m_fDamageAlarm /= 100.0f;
    }
}

// FUNCTION: AOA_2_8_0 0x49dd80
// ?ChangeGfxObj@CGameShip@@QAE_NPBD@Z
bool CGameShip::ChangeGfxObj(const char* pcName)
{
    if (!m_pcSceneObj)
    {
        g_cLog.Printf("WARNING CObject::ChangeGfxObj SceneObj null for [%s]", pcName);
        return false;
    }
    if (!pcName)
        pcName = m_pcSceneObj->m_cGfxName.Str();
    void* pvGfx = g_cResMgr.Load(pcName);
    if (!pvGfx)
    {
        g_cLog.Printf("WARNING: ChangeGfxObj: [%s] not found in database", pcName);
        return false;
    }
    CGfxObj* pcGfx = m_pLabel;
    if (pcGfx->m_cName == pcName)
        return false;
    pcGfx->Clear();
    m_pLabel->Copy(*(CGfxObj*)pvGfx);
    m_pcSceneObj->m_cGfxName = m_pLabel->m_cName;
    for (CLinkIDNode<CGfxDummy, unsigned int>* pcNode = m_pLabel->m_cDummies.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
    {
        CGfxDummy* pcItem = pcNode->m_pcItem;
        if (m_pcSceneObj->m_iObjClass == OBJCLASS_UNK5002)
        {
            switch (pcItem->m_dwPart)
            {
            case 17:
                pcItem->SetShape(CGfxDummy::ceShapeMaxSphere);
                break;
            case 4:
                pcItem->SetShape(CGfxDummy::ceShapeEllipsoid);
                break;
            }
        }
        pcNode->m_pcItem->SetEnabled(false);
    }
    return true;
}

// FUNCTION: AOA_2_8_0 0x49dee0
// ?DoMissileImpact@CGameShip@@QAEXPAV1@@Z
void CGameShip::DoMissileImpact(CGameShip* pcObj)
{
    if (!pcObj)
    {
        g_cLog.Printf("WARNING ::DoMissileImpact NULL pcObj");
        return;
    }
    if (!m_bMissile)
    {
        g_cLog.Printf("WARNING: CObject::DoMissileImpact was told to destroy a non-missile[%s]", pcObj->m_szName);
        return;
    }
    m_bDead = true;
    if (!pcObj->m_bActive)
        return;
    if (pcObj->m_pLabel->m_fRadius < 1000.0f)
        g_pcFlightEngine->Start(&pcObj->m_sState.m_sShake, 0.3f, 1.0f, 0.5f);
    if (m_pcOwner)
        pcObj->SetAttacker(m_pcOwner->m_dwNetId);
    else
        pcObj->SetAttacker(0);
    if (g_pcWorld->m_bServer)
        return;
    if (pcObj == g_pcWorld->GetSelf())
    {
        CMissileSystemData* pcWarhead = (CMissileSystemData*)m_pcSceneObj->Get(ceSystemMissile);
        pcObj->TakeDamage(pcWarhead->GetCracking(), pcWarhead->GetDeharm());
        g_pcSound->SetVolume(10, 0xff);
        g_pcSound->SetPan(10, 0);
        g_pcSound->Play(10, 0, 1);
    }
    else if (g_pcSound->IsAudible(10, &g_pcWorld->GetSelf()->m_sState, &m_sState))
        g_pcSound->Play(10, 0, 1);
}

// FUNCTION: AOA_2_8_0 0x49e060
// ?Refill@CGameShip@@QAEXXZ
void CGameShip::Refill()
{
    if (this == g_pcWorld->GetSelf())
        g_pcScene->SetupDamageWindow(this);
    CShipSystem* pcShield = m_pcSceneObj->FindByName("Shield");
    if (pcShield)
        pcShield->m_fLevel = pcShield->GetMax();
    CSceneObj* pcType = g_cResMgr.FindObjType(m_pcSceneObj->GetTypeName());
    if (pcType)
    {
        for (CShipSystem* pcMount = pcType->GetFirstMount(OBJCLASS_MISSILE); pcMount; pcMount = pcType->GetNextMount())
        {
            CMountSystemData* pcOurs = (CMountSystemData*)m_pcSceneObj->FindByName(pcMount->m_cName.Str());
            if (pcOurs)
            {
                for (CMountSlot* pcSlot = pcOurs->FindSlot(OBJCLASS_MISSILE); pcSlot; pcSlot = pcOurs->GetNextSlot())
                {
                    pcSlot->SetCount(pcSlot->m_iCount);
                    pcSlot->m_iSelected = 0;
                    pcSlot->m_bChanged = true;
                }
            }
        }
    }
    m_pcSceneObj->m_fRepairPoints = m_pcSceneObj->GetMaxRepair();
    for (CPtrDNode<CShipSystem>* pcNode = m_pcSceneObj->m_cSystems.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
    {
        CShipSystem* pcSystem = pcNode->m_pcItem;
        pcSystem->m_fLevel = pcSystem->GetMax();
        if (pcSystem->IsGunSystem())
            ((CGunSystemData*)pcSystem)->m_sHeat = 0;
    }
}

// FUNCTION: AOA_2_8_0 0x49e180
// ?Project@CGameShip@@QAEXPAVCPlayer@@PAUSView@CDx7Api@@_N@Z
void CGameShip::Project(CPlayer* pcViewer, CDx7Api::SView* pView, bool bSelf)
{
    if (m_bActive && m_bEnabled)
        m_pLabel->UpdateView(&pcViewer->m_pLabel->m_cNode, pView, bSelf);
    else
        m_pLabel->SetVisible(false);
}

// FUNCTION: AOA_2_8_0 0x49e1d0
// ?TakeDamage@CGameShip@@QAEXMM@Z
void CGameShip::TakeDamage(float fDamage, float fScale)
{
    fDamage *= 0.8f;
    fScale *= 0.8f;
    if (m_bSimpleDamage && IsPlayer() && g_pcWorld->GetSelf()->IsChatEnabled())
    {
        g_cLog.Printf("WARNING -- CObject::DoDamage simple damage enabled on %s", m_szName);
        m_bSimpleDamage = false;
    }
    if (m_bInvulnerable || m_bInSafeZone)
        return;
    if (m_bSimpleDamage)
    {
        if (DoSimpleDamage(fDamage))
            g_pcWorld->DoHaveDiedTrivia(this, g_pcWorld->FindShipByNetId(m_dwKiller));
    }
    else if (m_pcSceneObj && this == g_pcWorld->GetSelf())
    {
        m_pcSceneObj->DoDamage(fDamage, fScale);
        CShipSystem* pcShield = m_pcSceneObj->FindByName("Shield");
        if (pcShield && pcShield->m_fLevel / pcShield->m_fMax < m_fDamageAlarm)
        {
            if (!m_bDamageAlarm)
                g_pcSound->Play(1, 0, 1);
            m_bDamageAlarm = true;
        }
        else
            m_bDamageAlarm = false;
        g_pcScene->UpdateDamageDisp();
    }
}

// FUNCTION: AOA_2_8_0 0x49e490
// ?DoSimpleDamage@CGameShip@@QAE_NM@Z
bool CGameShip::DoSimpleDamage(float fDamage)
{
    float fLoss = fDamage * 0.5f;
    if (GetTerrainType() == 1)
        fLoss *= 10.0f;
    m_fShield -= fLoss;
    if (m_bReportKill && !g_pcWorld->m_bServer && m_iDormant == -1)
        g_pcComm->SendShipKilled(0, this);
    if (m_fShield <= 0.0f)
    {

    m_fShield = m_fMaxShield;
    CStr cText;
    int i;
    switch (m_dwDeathType)
    {
    case 0:
        cText.Format("%s destroyed", GetName());
        m_bDead = true;
        if (g_pcWorld->m_bServer)
        {
            for (i = 1; i < 50; i++)
                if (g_pcWorld->m_acSelf[i].m_bActive)
                    g_pcComm->SendRemoveObject(i, (unsigned short)m_dwNetId);
        }
        break;
    case 1:
    {
        cText.Format("%s respawned", GetName());
        GetState()->SetPos((float)g_pcRandom->RandRange((int)m_sState.m_vPos.x - 2000, (int)m_sState.m_vPos.x + 2000),
                           (float)g_pcRandom->RandRange((int)m_sState.m_vPos.y - 2000, (int)m_sState.m_vPos.y + 2000),
                           (float)g_pcRandom->RandRange((int)m_sState.m_vPos.z - 2000, (int)m_sState.m_vPos.z + 2000));
        break;
    }
    case 2:
        cText.Format("%s disabled", GetName());
        g_pcWorld->SetObjectDormant(this, 0);
        break;
    case 3:
        cText.Format("%s disabled timed", GetName());
        if (g_pcWorld->m_bServer || !g_pcWorld->GetSelf()->IsChatEnabled())
        {
            m_iDormant = 60000;
            for (i = 1; i < 50; i++)
                if (g_pcWorld->m_acSelf[i].m_bActive)
                    g_pcComm->SendDisableObject(i, (unsigned short)m_dwNetId, 60000);
        }
        break;
    case 4:
        return false;
    default:
        g_cLog.Printf("WARNING: CObject::DoSimpleDamage default case reached [%d]", m_dwDeathType);
        break;
    }
    g_cLog.Printf((const char*)cText);
    return true;
    }
    return false;
}

// FUNCTION: AOA_2_8_0 0x49e850
// ?ToggleSequentialFire@CGameShip@@QAEXXZ
void CGameShip::ToggleSequentialFire()
{
    m_bSequentialFire = !m_bSequentialFire;
}

// FUNCTION: AOA_2_8_0 0x49e870
// ?FreeMission@CGameShip@@QAEXXZ
void CGameShip::FreeMission()
{
    if (m_psMission)
    {
        delete m_psMission;
        m_psMission = NULL;
    }
}

// FUNCTION: AOA_2_8_0 0x49e8d0
// ?GetAutoPilot@CGameShip@@QAEPAVCAutoPilot@@XZ
CAutoPilot* CGameShip::GetAutoPilot()
{
    if (!m_pcAutoPilot)
        m_pcAutoPilot = new CAutoPilot;
    return m_pcAutoPilot;
}

// FUNCTION: AOA_2_8_0 0x49e940
// ?GetLifeLeft@CGameShip@@QAEKXZ
DWORD CGameShip::GetLifeLeft()
{
    if (m_dwLifeEnd == 0)
        return 0;
    return m_dwLifeEnd - g_pcTime->m_dwNow;
}

// FUNCTION: AOA_2_8_0 0x49e960
// ?GetShields@CGameShip@@QAEHXZ
int CGameShip::GetShields()
{
    return m_iShields;
}

// FUNCTION: AOA_2_8_0 0x49e970
// ?GetDamageLevel@CGameShip@@QAECXZ
signed char CGameShip::GetDamageLevel()
{
    if (this == g_pcWorld->GetSelf())
    {
        if (g_pcWorld->m_bServer)
        {
            g_cLog.Printf("WARNING: CObject::GetDamageLevel() thinks its a PC!");
            return m_cDamageLevel;
        }
        return m_pcSceneObj->GetLevelPercent();
    }
    if (g_pcWorld->m_bOffline && m_pcSceneObj)
        return m_pcSceneObj->GetLevelPercent();
    if (m_pcSceneObj && m_pcSceneObj->m_iObjClass == OBJCLASS_UNK5002)
        return m_pcSceneObj->GetLevelPercent();
    if (m_bSimpleDamage)
        return (signed char)(m_fShield / m_fMaxShield * 100.0f);
    return m_cDamageLevel;
}

// FUNCTION: AOA_2_8_0 0x49ea10
// ?GetECM@CGameShip@@QAEMXZ
float CGameShip::GetECM()
{
    if (m_bHasECM)
        return m_fECM;
    CShipSystem* pcSystem = m_pcSceneObj->Get(ceSystemECM);
    if (pcSystem)
        return (float)sqrt(pcSystem->m_fEnergy) / 5.0f;
    return 0.0f;
}

// FUNCTION: AOA_2_8_0 0x49ea50
// ?GetECCM@CGameShip@@QAEMXZ
float CGameShip::GetECCM()
{
    if (m_bHasECCM)
        return m_fECCM;
    CShipSystem* pcSystem = m_pcSceneObj->Get(ceSystemScanner);
    if (pcSystem)
        return (float)sqrt(pcSystem->m_fEnergy) / 5.0f;
    return 0.0f;
}

// FUNCTION: AOA_2_8_0 0x49ea90
// ?SetAttacker@CGameShip@@QAEXK@Z
void CGameShip::SetAttacker(DWORD dwNetId)
{
    m_dwKiller = dwNetId;
    m_dwKillerTime = g_pcTime->m_dwNow;
}

// FUNCTION: AOA_2_8_0 0x49eab0
// ?SetLifeTime@CGameShip@@QAEXK@Z
void CGameShip::SetLifeTime(DWORD dwTime)
{
    if (dwTime == 0)
        m_dwLifeEnd = 0;
    else
        m_dwLifeEnd = g_pcTime->m_dwNow + dwTime;
}

// FUNCTION: AOA_2_8_0 0x49eae0
// ?SetVesselNames@CGameShip@@QAEXPBD0@Z
void CGameShip::SetVesselNames(const char* pcVessel, const char* pcDatabase)
{
    m_cDatabaseName = pcDatabase;
    m_cVesselName = pcVessel;
}

// FUNCTION: AOA_2_8_0 0x49eb10
// ?SetName@CGameShip@@QAEXPBDH@Z
void CGameShip::SetName(const char* pcName, int iNotify)
{
    if (g_pcWorld && iNotify == 1)
    {
        g_pcWorld->SetObjectName(this, pcName);
        return;
    }
    memset(m_szName, 0, sizeof(m_szName));
    memset(m_szUpperName, 0, sizeof(m_szUpperName));
    int iLen = strlen(pcName);
    for (int i = 0; i < iLen; i++)
    {
        m_szName[i] = pcName[i];
        m_szUpperName[i] = toupper(pcName[i]);
    }
}

inline double Distance(const D3DVECTOR& vA, const D3DVECTOR& vB)
{
    return sqrt((float)((vA.x - vB.x) * (vA.x - vB.x)) + (float)((vA.y - vB.y) * (vA.y - vB.y)) +
                (float)((vA.z - vB.z) * (vA.z - vB.z)));
}

// FUNCTION: AOA_2_8_0 0x49eba0
// ?ComputeEW@CGameShip@@QAEXXZ
void CGameShip::ComputeEW()
{
    if (g_pcWorld->m_bServer || !m_pcSceneObj)
        return;
    CScannerSystemData* pcSystem = (CScannerSystemData*)m_pcSceneObj->Get(ceSystemScanner);
    if (!pcSystem)
        return;
    CGameShip* pcShip = g_pcWorld->m_pcArena->GetFocusShip();
    if (!pcShip)
    {
        pcSystem->m_fCap = 0;
        return;
    }
    float fECM = pcShip->GetECM();
    float fRange = g_pcWorld->GetECCMRange(Distance(g_pcWorld->GetSelf()->m_sState.m_vPos, pcShip->m_sState.m_vPos),
                                        fECM, pcShip->m_sState.m_fSpeed, -1.0f);
    pcSystem->m_fCap = fRange * fRange * 25.0f;
}

// FUNCTION: AOA_2_8_0 0x49eca0
// ?SetGroup@CGameShip@@QAEXKK@Z
void CGameShip::SetGroup(DWORD dwArg1, DWORD dwArg2)
{
    m_dwGroup = dwArg1;
    m_dwUnk324 = dwArg2;
}

// FUNCTION: AOA_2_8_0 0x49ecc0
// ?SetMission@CGameShip@@QAEXPBUSShipMission@@@Z
void CGameShip::SetMission(const SShipMission* psData)
{
    FreeMission();
    m_psMission = new SShipMission;
    *m_psMission = *psData;
}

// FUNCTION: AOA_2_8_0 0x49eda0
// ?SetWindowMode@CGameShip@@QAEXH@Z
void CGameShip::SetWindowMode(int iMode)
{
    m_iWindowMode = iMode;
    int iSlot;
    switch (iMode)
    {
    case 1: iSlot = 0; break;
    case 2: iSlot = 1; break;
    case 3: iSlot = 2; break;
    case 4: iSlot = 3; break;
    case 5: iSlot = 4; break;
    default: iSlot = 5; break;
    }
    m_iWindowSlot = iSlot;
}

// FUNCTION: AOA_2_8_0 0x49ee20
// ?SetWindowSlot@CGameShip@@QAEXH@Z
void CGameShip::SetWindowSlot(int iSlot)
{
    m_iWindowSlot = iSlot;
    int iMode;
    switch (iSlot)
    {
    case 0: iMode = 1; break;
    case 1: iMode = 2; break;
    case 2: iMode = 3; break;
    case 3: iMode = 4; break;
    case 4: iMode = 5; break;
    default: iMode = 0; break;
    }
    m_iWindowMode = iMode;
}

// FUNCTION: AOA_2_8_0 0x49eea0
// ?SetModeByTeam@CGameShip@@QAEXPAVCTeam@@@Z
void CGameShip::SetModeByTeam(CTeam* pcSelfTeam)
{
    if (pcSelfTeam == m_pTeam)
        SetWindowSlot(m_iOwnTeamSlot);
    else
        SetWindowSlot(m_iOtherTeamSlot);
}

// FUNCTION: AOA_2_8_0 0x49ef60
// ?AllocLoadTimes@CGameShip@@QAEXI@Z
void CGameShip::AllocLoadTimes(unsigned int uCount)
{
    if (m_pdwLoadTimes)
    {
        delete [] m_pdwLoadTimes;
        m_pdwLoadTimes = NULL;
    }
    m_pdwLoadTimes = new DWORD[uCount];
    for (unsigned int i = 0; i < uCount; i++)
        m_pdwLoadTimes[i] = 0;
}

// FUNCTION: AOA_2_8_0 0x49efc0
// ?SetTerrainExtraInfo@CGameShip@@QAEXPBUSTerrainExtraInfo@@@Z
void CGameShip::SetTerrainExtraInfo(const STerrainExtraInfo* psT)
{
    if (!psT)
    {
        g_cLog.Printf("WARNING ::SetTerrainExtraInfo psT NULL");
        return;
    }
    if (m_psTerrainExtra)
    {
        delete m_psTerrainExtra;
        m_psTerrainExtra = NULL;
    }
    m_psTerrainExtra = new STerrainExtraInfo;
    *m_psTerrainExtra = *psT;
}

// FUNCTION: AOA_2_8_0 0x49f030
// ?PredictState@CGameShip@@UAEXXZ
void CGameShip::PredictState()
{
    if (m_pcSceneObj && m_pcSceneObj->m_iObjClass == OBJCLASS_UNK5002)
        m_pcSceneObj->TickSystems();
    UpdateTimers(m_dwFrameTime);
    if (m_bChaseTarget)
        return;
    m_sState.m_fEnginePower = 1.0f;
    if (m_bTerrain)
    {
        switch (m_iTerrainType)
        {
        case 0:
        case 1:
        case 3:
        case 8:
        {
            DWORD dwPing = m_dwPing;
            if (!dwPing)
                dwPing = g_pcWorld->GetSelf()->m_dwPing;
            g_pcFlightEngine->ProcessKinetics(&m_sState, (float)dwPing, 0, -1.0f);
            break;
        }
        case 2:
        case 4:
        case 5:
        case 6:
        case 7:
            break;
        default:
            return;
        }
    }
    else if (m_bMissile)
    {
        if (g_pcWorld->m_bServer)
            g_pcFlightEngine->ProcessKinetics(&m_sState, (float)g_pcWorld->GetSelf()->m_dwPing, 0, -1.0f);
        else
            g_pcFlightEngine->ProcessKinetics(&m_sState, (float)g_pcWorld->GetSelf()->m_dwPing, 1, -1.0f);
    }
    else if (m_pLabel)
    {
        DWORD dwPing = m_dwPing;
        if (!dwPing)
            dwPing = g_pcWorld->GetSelf()->m_dwPing;
        g_pcFlightEngine->ProcessKinetics(&m_sState, (float)dwPing, 0, m_pLabel->GetDist());
    }
    else
    {
        DWORD dwPing = m_dwPing;
        if (!dwPing)
            dwPing = g_pcWorld->GetSelf()->m_dwPing;
        g_pcFlightEngine->ProcessKinetics(&m_sState, (float)dwPing, 0, -1.0f);
    }
}

// FUNCTION: AOA_2_8_0 0x49f1a0
// ?SetEnabled@CGameShip@@QAEX_N@Z
void CGameShip::SetEnabled(bool bArg)
{
    m_bEnabled = bArg;
    m_pLabel->SetEnabled(bArg);
}

// FUNCTION: AOA_2_8_0 0x49f1c0
// ?SetShieldPercent@CGameShip@@QAEXM@Z
void CGameShip::SetShieldPercent(float fPercent)
{
    m_fShield = fPercent;
    if (fPercent > m_fMaxShield)
        m_fMaxShield = fPercent;
}

// FUNCTION: AOA_2_8_0 0x49f1f0
// ?UpdateSelf@CGameShip@@QAEXXZ
void CGameShip::UpdateSelf()
{
    int iTime = m_dwFrameTime;
    UpdateTimers(iTime);
    if (m_bSelfNear)
    {
        if (m_bInSafeZone)
        {
            m_fBounty -= g_pcWorld->m_fBountyPerSecond * (iTime / 1000.0f);
            if (m_fBounty < 0.0f)
                m_fBounty = 0.0f;
        }
        else if (m_bPrivMode)
            m_fBounty = 0.0f;
        else
            m_fBounty += g_pcWorld->m_fBountyPerSecond * (iTime / 1000.0f);
    }
    if (m_bChaseTarget)
        return;
    if (m_bHeldInZone && !m_bInSafeZone)
    {
        float fX, fY, fZ;
        g_pcWorld->m_pIdList->GetNearestSafeZone(&m_sState, &fX, &fY, &fZ);
        m_sState.SetPos(fX, fY, fZ);
        m_sState.SetVelocity(0, 0, 0);
    }
    if (m_bImmobile)
        m_sState.SetVelocity(0, 0, 0);
    g_pcFlightEngine->ProcessKinetics(&m_sState, (float)m_dwPing, 0, -1.0f);
    CShipSystem* pcEngine = m_pcSceneObj->Get(ceSystemEngine);
    if (pcEngine)
    {
        m_sState.m_fEnginePower = pcEngine->m_fLevel / pcEngine->m_fMax;
        if (m_sState.m_fEnginePower < 0.1f)
            m_sState.m_fEnginePower = 0.1f;
    }
    if (this == g_pcWorld->GetSelf())
        m_pcTargetShip = (CPlayer*)g_pcWorld->m_pcArena->GetEntry(0xff);
    for (int i = 0; i < g_pcWorld->m_pcArena->m_ucEntries; i++)
    {
        CGameShip* pcShip = g_pcWorld->FindShipByNetId(g_pcWorld->m_pcArena->m_pdwWindowTarget[(BYTE)i]);
        if (pcShip)
        {
            float fA = pcShip->GetECM();
            float fB = g_pcWorld->GetSelf()->GetECCM();
            pcShip->m_fECMShift = g_pcWorld->GetECMShift(
                Distance(g_pcWorld->GetSelf()->m_sState.m_vPos, pcShip->m_sState.m_vPos),
                fB, fA, pcShip->m_sState.m_fSpeed, -1.0f);
        }
    }
    if ((m_sState.m_dwControls & 0x40000) && g_pcWorld->m_pcArena->GetFocusShip())
    {
        g_pcFlightEngine->Aim(&m_sState, &m_sState);
        CAOATarget* pcArena = g_pcWorld->m_pcArena;
        g_pcFlightEngine->Aim(&pcArena->GetFocusShip()->m_sState, &pcArena->GetFocusShip()->m_sState);
        g_pcFlightEngine->Aim(&m_sState, &g_pcWorld->m_pcArena->GetFocusShip()->m_sState);
        m_sState.m_vWantVelocity.x = g_pcWorld->m_pcArena->GetFocusShip()->m_sState.m_vWantVelocity.x;
        m_sState.m_vWantVelocity.y = g_pcWorld->m_pcArena->GetFocusShip()->m_sState.m_vWantVelocity.y;
        m_sState.m_vWantVelocity.z = g_pcWorld->m_pcArena->GetFocusShip()->m_sState.m_vWantVelocity.z;
    }
    if (m_pcSceneObj)
        m_pcSceneObj->TickPower(m_bInSafeZone);
    if (m_bDocked && g_pcTime->m_dwNow > m_dwNextRepair)
    {
        bool bRepaired = false;
        m_dwNextRepair = g_pcTime->m_dwNow + 1000;
        SSelfShipData* psData = (SSelfShipData*)g_pcWorld->GetSelf()->m_pvCustomVessel;
        if (psData)
        {
            if (!g_pcWorld->GetSelf()->m_bRefitted)
            {
                g_pcWorld->GetSelf()->m_bRefitted = true;
                g_pcWorld->ChangeObjectVesselCustom(g_pcWorld->GetSelf(), psData);
            }
        }
        else
        {
            CSceneObj* pcSystems = m_pcSceneObj;
            CMountSystemData* pcMount = (CMountSystemData*)pcSystems->GetFirstMount(OBJCLASS_MISSILE);
            bool bLoaded = false;
            for (; pcMount; pcMount = (CMountSystemData*)pcSystems->GetNextMount())
            {
                for (CMountSlot* pcSlot = pcMount->FindSlot(OBJCLASS_MISSILE); pcSlot; pcSlot = pcMount->GetNextSlot())
                {
                    if (pcSlot->m_iLoaded < pcSlot->m_iCount)
                    {
                        pcSlot->AddCount(pcSlot->m_iLoaded + 1);
                        bLoaded = true;
                        bRepaired = true;
                    }
                }
                if (bLoaded)
                    break;
            }
        }
        CShipSystem* pcShield = m_pcSceneObj->FindByName("Shield");
        if (pcShield && pcShield->GetLevel() < pcShield->GetMax())
        {
            pcShield->m_fLevel += 5.0f;
            if (pcShield->m_fLevel > pcShield->GetMax())
                pcShield->m_fLevel = pcShield->GetMax();
            bRepaired = true;
        }
        CSceneObj* pcSystems = m_pcSceneObj;
        if (pcSystems)
        {
            pcSystems->m_fRepairRate = 0.1f;
            pcSystems->m_fMaxRepair = 50.0f;
            pcSystems->m_fRepairPoints = 50.0f;
            pcSystems->m_fAutoRepairPoint = 0.0f;
            int iLeft = 1;
            for (CPtrDNode<CShipSystem>* pcNode = pcSystems->m_cSystems.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
            {
                CShipSystem* pcSystem = pcNode->m_pcItem;
                if (pcSystem->GetLevel() < pcSystem->GetMax() && pcSystem->m_iType != ceSystemShield)
                {
                    pcSystem->m_fLevel = pcSystem->GetMax();
                    ShowSceneMessage("Systems Repaired");
                    bRepaired = true;
                    if (--iLeft == 0)
                        break;
                }
            }
        }
        if (bRepaired)
            g_pcSound->Play(0x37, 0, 1);
    }
}

// FUNCTION: AOA_2_8_0 0x49f8b0
// ??0CPlayer@@QAE@XZ
CPlayer::CPlayer()
{
    m_pvUnk34c = NULL;
    m_ucLastSender = 0;
    m_pPlayer = NULL;
    m_pNet = NULL;
    m_fUnk358 = 10000.0f;
    m_pTarget = NULL;
    m_bPlayerInfoSet = false;
    m_bUnk366 = false;
    m_bLostServer = false;
    m_bUnk367 = false;
    m_iWindowMode = 4;
    m_iWindowSlot = 3;
    m_iOwnTeamSlot = 4;
    m_iOtherTeamSlot = 3;
    m_pcRetryIds = new CRecentIds(30);
    m_cVersion.Format("%03d%03d%03d", g_iVersionMajor, g_iVersionMinor, g_iVersionBuild);
    m_dwActiveSquad = 0;
    m_pdwSquads = NULL;
    m_uSquads = 0;
    m_dwUnk388 = 0;
    m_bPlayer = true;
    m_bSimpleDamage = false;
    m_bRetries = true;
    m_pvCustomVessel = NULL;
    m_bRefitted = false;
}

// SYNTHETIC: AOA_2_8_0 0x49fa00
// ??_GCPlayer@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x49fa20
// ??1CPlayer@@UAE@XZ
CPlayer::~CPlayer()
{
    if (m_pNet)
    {
        delete m_pNet;
        m_pNet = NULL;
    }
    if (m_pPlayer)
    {
        delete m_pPlayer;
        m_pPlayer = NULL;
    }
    if (m_pvUnk34c)
    {
        delete m_pvUnk34c;
        m_pvUnk34c = NULL;
    }
    if (m_pcRetryIds)
    {
        delete m_pcRetryIds;
        m_pcRetryIds = NULL;
    }
    if (m_pdwSquads)
    {
        delete [] m_pdwSquads;
        m_pdwSquads = NULL;
    }
    if (m_pvCustomVessel)
    {
        delete m_pvCustomVessel;
        m_pvCustomVessel = NULL;
    }
}

// FUNCTION: AOA_2_8_0 0x49fb30
// ?Activate@CPlayer@@UAEXXZ
void CPlayer::Activate()
{
    CGameShip::Activate();
    if (g_pcWorld->m_bServer && !m_pNet)
        m_pNet = new CGameNet;
    m_pcRetryIds->Reset();
}

// FUNCTION: AOA_2_8_0 0x49fc10
// ?Reset@CPlayer@@UAEXXZ
void CPlayer::Reset()
{
    CGameShip::Reset();
    m_bPlayerInfoSet = false;
    m_pTarget = NULL;
    m_fUnk358 = 10000.0f;
    m_iWindowMode = 4;
    m_iWindowSlot = 3;
    m_bUnk366 = false;
    m_bUnk367 = false;
    m_bLostServer = false;
    if (m_pvUnk34c)
    {
        delete m_pvUnk34c;
        m_pvUnk34c = NULL;
    }
    CGamePlayer cPlayer;
    memset(&cPlayer, 0, sizeof(cPlayer));
    sprintf((char*)&cPlayer, "!cleared!");
    SetPlayerInfo(&cPlayer);
    if (m_pNet)
        m_pNet->Reset();
    if (m_psUnk194)
        m_psUnk194->Reset();
    m_iOwnTeamSlot = 4;
    m_iOtherTeamSlot = 3;
    m_pcRetryIds->Reset();
    m_dwActiveSquad = 0;
    if (m_pdwSquads)
    {
        delete [] m_pdwSquads;
        m_pdwSquads = NULL;
    }
    m_uSquads = 0;
    m_dwNextRepair = 0;
    m_dwUnk388 = 0;
    m_bRetries = true;
    m_bRefitted = false;
}

// FUNCTION: AOA_2_8_0 0x49fd40
// ?SetSquadList@CPlayer@@QAEXPAKH@Z
void CPlayer::SetSquadList(DWORD* padwSquads, int iCount)
{
    if (m_pdwSquads)
    {
        delete [] m_pdwSquads;
        m_pdwSquads = NULL;
    }
    g_cLog.Printf("CPlayer::SetSquadList [%ld] entries", iCount);
    if (m_pdwSquads)
    {
        delete [] m_pdwSquads;
        m_pdwSquads = NULL;
    }
    m_uSquads = 0;
    m_dwActiveSquad = 0;
    if (iCount)
    {
        m_pdwSquads = new DWORD[iCount];
        m_uSquads = iCount;
        for (unsigned int i = 0; i < m_uSquads; i++)
        {
            g_cLog.Printf("[%ud]", padwSquads[i]);
            if (padwSquads[i] & 0x80000000)
                m_dwActiveSquad = padwSquads[i] & 0x7fffffff;
            m_pdwSquads[i] = padwSquads[i] & 0x7fffffff;
        }
    }
    else if (m_pPlayer)
    {
        m_pPlayer->m_dwSquad = 0;
        m_pPlayer->m_dwFlags &= ~PLAYER_SQUAD_LEADER;
    }
}

// FUNCTION: AOA_2_8_0 0x49fe40
// ?IsPlayer@CGameShip@@UAE_NXZ
bool CGameShip::IsPlayer()
{
    return false;
}

bool CGameShip::IsChatEnabled()     // folded into 0x49fe40
{
    return false;
}

// FUNCTION: AOA_2_8_0 0x49fe50
// ?GetEligibleSquadList@CPlayer@@QAEPAKPAI@Z
DWORD* CPlayer::GetEligibleSquadList(unsigned int* puEntries)
{
    if (!puEntries)
    {
        g_cLog.Printf("PANIC CPlayer::GetEligibleSquadList puEntries NULL");
        return NULL;
    }
    *puEntries = m_uSquads;
    return m_pdwSquads;
}

// FUNCTION: AOA_2_8_0 0x49fe80
// ?SetPlayerInfo@CPlayer@@QAEXPAVCGamePlayer@@@Z
void CPlayer::SetPlayerInfo(CGamePlayer* pPlayer)
{
    if (m_bPlayerInfoSet)
        return;
    g_cLog.Printf("CPlayer::SetPlayerInfo squad[%ld]", pPlayer->m_dwSquad);
    if (m_pPlayer)
    {
        delete m_pPlayer;
        m_pPlayer = NULL;
    }
    m_pPlayer = new CGamePlayer;
    *m_pPlayer = *pPlayer;
    SetName((const char*)m_pPlayer, 1);
    if (pPlayer->m_dwSquad)
    {
        SSquadData* psSquad = g_pcWorld->GetSquadMgr()->FindSquadById(pPlayer->m_dwSquad);
        if (psSquad)
            m_cSquadName = psSquad->m_cName;
    }
}

// FUNCTION: AOA_2_8_0 0x49ffb0
// ?IsChatEnabled@CPlayer@@UAE_NXZ
bool CPlayer::IsChatEnabled()
{
    return m_bLostServer;
}

// Compiled from the headers (inlines, template members and deleting destructors).
// FUNCTION: AOA_2_8_0 0x49e8a0
// ??1SShipMission@@QAE@XZ
// FUNCTION: AOA_2_8_0 0x49ffa0
// ??1SSystemDamageList@@QAE@XZ

void CPlayer::UpdateWatching()          // folded into 0x448020
{
}
