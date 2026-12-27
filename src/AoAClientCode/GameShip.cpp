// CGameShip, a ship in the game's tables, and CGameSelf, a ship of the local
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
#include "TunedSystemData.hpp"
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
    m_bUnk30e = false;
    m_bSelfNear = false;
    m_bUnk30c = false;
    m_fBounty = 0.0f;
    m_bUnk304 = true;
    m_iUnk1c8 = -1;
    m_iUnk1c4 = -1;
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
    m_bUnk185 = false;
    m_bUnk2e4 = true;
    m_bUnk2d5 = false;
    m_bInSafeZone = false;
    m_bInRadiationZone = false;
    m_bInHeatZone = false;
    m_bUnk2d9 = true;
    m_bUnk1ec = false;
    m_bUnk1dc = false;
    m_bUnk1ed = false;
    m_bUnk1ee = false;
    m_bUnk1f8 = false;
    m_bUnk1f0 = false;
    m_cDamageLevel = 100;
    m_iUnk1b4 = 1;
    m_dwFps = 0;
    m_dwPing = 0;
    m_iShields = 0;
    m_pcLastFlag = 0;
    m_dwFlagTime = 0;
    m_dwLastAttacker = 0;
    m_dwLastHitTime = 0;
    m_pcUnk2bc = NULL;
    m_bDead = false;
    m_fUnk218 = 0.0f;
    m_fUnk21c = 0.0f;
    m_fUnk20c = 0.0f;
    m_fUnk210 = 0.0f;
    m_bUnk215 = false;
    m_bUnk214 = false;
    m_dwUnk2c4 = 0;
    m_iWindowMode = 3;
    m_iWindowSlot = 2;
    m_pcSystems = new CObjectSystems(0);
    m_pLabel = new CGfxObj;
    m_psUnk194 = NULL;
    m_bUnk223 = false;
    m_bInvulnerable = false;
    m_bUnk221 = false;
    m_bUnk222 = false;
    SetName("---", 1);
    m_sState.m_fUnk06c = 1.0f;
    m_iUnk1d8 = 0xe;
    m_bUnk198 = true;
    m_pdwUnk178 = NULL;
    m_bUnk1d4 = true;
    m_bUnk310 = false;
    m_pcFlag = NULL;
    m_iUnk318 = 0;
    m_pcUnk31c = NULL;
    m_dwUnk320 = 0;
    m_dwUnk324 = 0;
    m_psUnk328 = NULL;
    m_bUnk1d5 = false;
    m_bUnk311 = false;
    m_dwUnk1a8 = 0;
    m_bNearNotified = false;
    m_bUnk32d = false;
}

// SYNTHETIC: AOA_2_8_0 0x49cc80
// ??_GCGameShip@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x49cca0
// ??1CGameShip@@UAE@XZ
CGameShip::~CGameShip()
{
    if (m_pcSystems)
    {
        delete m_pcSystems;
        m_pcSystems = NULL;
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
    if (m_pdwUnk178)
    {
        delete [] m_pdwUnk178;
        m_pdwUnk178 = NULL;
    }
    if (m_pcUnk31c)
    {
        delete m_pcUnk31c;
        m_pcUnk31c = NULL;
    }
    if (m_psUnk328)
    {
        delete m_psUnk328;
        m_psUnk328 = NULL;
    }
}

// FUNCTION: AOA_2_8_0 0x49ce10
// ?SetChaseTarget@CGameShip@@QAEX_N@Z
void CGameShip::SetChaseTarget(bool bOn)
{
    m_bChaseTarget = bOn;
    m_bUnk2d9 = !bOn;
}

// FUNCTION: AOA_2_8_0 0x49ce30
// ?SetTerrainType@CGameShip@@QAEXH@Z
void CGameShip::SetTerrainType(int iType)
{
    m_iUnk1d8 = iType;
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
        m_bUnk2d9 = true;
        break;
    case 2:
    case 4:
    case 5:
    case 11:
    case 12:
        m_bUnk2d9 = false;
        break;
    default:
        g_cLog.Printf("CObject::SetTerrainType Unhandeled type[%d]", iType);
        m_bUnk2d9 = false;
        break;
    }
}

// FUNCTION: AOA_2_8_0 0x49cea0
// ?Update@CGameShip@@QAEXK@Z
void CGameShip::Update(DWORD dwFrameTime)
{
    if (m_bInSafeZone)
        g_pcScene->SetMusicMood(6);
    m_dwUnk1bc = dwFrameTime;
    if (m_dwUnk2c4 && m_dwUnk2c4 < g_pcTime->m_dwNow)
    {
        m_bDead = true;
        m_dwUnk2c4 = 0;
        return;
    }
    if (m_dwLastAttacker && g_pcTime->m_dwNow - m_dwLastHitTime > 100)
    {
        m_dwLastHitTime = 0;
        m_dwLastAttacker = 0;
    }
    if (m_pcUnk31c && m_pcUnk31c->m_bUnk60 && m_bUnk223 && m_bUnk2d5)
        m_pcUnk31c->Update(this);
    if (m_bInSafeZone)
        CDamageScaleShipSystem::s_fScale = 6.0f;
    else
        CDamageScaleShipSystem::s_fScale = 1.0f;

    int iCount = 0;
    for (CMountShipSystem* pcMount = (CMountShipSystem*)m_pcSystems->GetFirstMount(OBJCLASS_MISSILE); pcMount;
         pcMount = (CMountShipSystem*)m_pcSystems->GetNextMount())
    {
        for (CMountSlot* pcSlot = pcMount->FindSlot(OBJCLASS_MISSILE); pcSlot; pcSlot = pcMount->GetNextSlot())
        {
            if (pcSlot->m_iLoaded > 0)
            {
                CObjectSystems* pcType = (CObjectSystems*)g_cResMgr.FindObjType(pcSlot->m_cName.Str());
                if (pcType)
                {
                    CTunedShipSystem* pcWarhead = (CTunedShipSystem*)pcType->Get(0xf);
                    if (pcWarhead && pcWarhead->m_iKind == 4)
                        iCount += pcSlot->m_iLoaded;
                }
            }
        }
    }
    SShipUnk144* psUnk144 = &m_sState.m_sUnk144;
    psUnk144->Add(iCount, 3, 0.1f);
    psUnk144->Set(psUnk144->Get());

    if (this != g_pcWorld->GetSelf())
    {
        Unknown5();
        TriggerGunshots();
    }
    else if (!m_bChaseTarget)
    {
        Fn49f1f0();
        TriggerPCGunshots();
    }
    else
        Unknown6();
    Update2(g_pcTime->m_dwNow);
}

// FUNCTION: AOA_2_8_0 0x49d070
// ?Fn49d070@CGameShip@@QAEXK@Z
void CGameShip::Fn49d070(DWORD dwArg)
{
    m_dwUnk1bc = dwArg;
    if (m_dwUnk2f0)
    {
        m_dwUnk2f0 -= dwArg;
        if ((int)m_dwUnk2f0 < 0)
            m_dwUnk2f0 = 0;
    }
    if (m_iUnk1c0 > 0)
    {
        m_iUnk1c0 -= dwArg;
        if (m_iUnk1c0 <= 0)
        {
            g_cLog.Printf("TRACE: ReActivate Dormant object (%s) (%.1f %.1f %.1f)", m_szName,
                          m_sState.m_vPos.x, m_sState.m_vPos.y, m_sState.m_vPos.z);
            if (m_pLabel)
                m_pLabel->SetEnabled(true);
            m_iUnk1c0 = -1;
        }
    }
    if (m_iUnk1c8 > 0)
    {
        m_iUnk1c8 -= m_dwUnk1bc;
        if (m_iUnk1c8 <= 0)
            m_iUnk1c8 = -1;
    }
    if (m_iUnk1c4 > 0)
    {
        m_iUnk1c4 -= m_dwUnk1bc;
        if (m_iUnk1c4 <= 0)
            m_iUnk1c4 = -1;
    }
    if (m_iUnk318)
    {
        m_iUnk318 -= m_dwUnk1bc;
        if (m_iUnk318 <= 0)
        {
            m_bUnk2d5 = true;
            m_iUnk318 = 0;
        }
    }
}

// FUNCTION: AOA_2_8_0 0x49d180
// ?TriggerPCGunshots@CGameShip@@QAEXXZ
void CGameShip::TriggerPCGunshots()
{
    CGunShipSystem* pcBest = NULL;
    CGunShipSystem* pcGun;
    if (g_pcWorld->DoesObjectHaveTurrets(this) && !m_bInSafeZone)
    {
        for (pcGun = (CGunShipSystem*)m_pcSystems->Get(0xc); pcGun; pcGun = (CGunShipSystem*)m_pcSystems->GetNext())
        {
            if (pcGun->m_dw160 == 0x11 && pcGun->m_b124 && pcGun->CheckCharged())
            {
                pcGun->OnShot();
                g_pcWorld->IncPlayerUnk3c();
                g_pcGunShotsMgr->Add(this, (CGunShipSystem*)pcGun);
                if (pcGun->m_cStr128.GetLength() == 0)
                    pcGun->SetGrade((char)pcGun->m_iGrade);
                int iSound = g_pcSound->GetNames()->Find(&pcGun->m_cStr128);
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
        m_bUnk199 = false;
        return;
    }
    if (m_bUnk198)
    {
        int iHeat = -1;
        for (pcGun = (CGunShipSystem*)m_pcSystems->Get(0xc); pcGun; pcGun = (CGunShipSystem*)m_pcSystems->GetNext())
        {
            if (pcGun->CheckCharged() && pcGun->GetFlagD4() && (char)pcGun->m_iGrade && pcGun->m_dw160 != 0x11)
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
        if (!m_bUnk199)
        {
            m_bUnk199 = true;
            unsigned int uGuns = m_pcSystems->GetGroupSize(0xc);
            int iStep;
            if (uGuns && pcBest->GetRate() != 0.0f)
                iStep = (int)(1000.0f / pcBest->GetRate() / uGuns);
            else
                iStep = 200;
            int iGun = 1;
            for (pcGun = (CGunShipSystem*)m_pcSystems->Get(0xc); pcGun; pcGun = (CGunShipSystem*)m_pcSystems->GetNext())
            {
                if ((char)pcGun->m_iGrade && pcGun->CheckCharged() && pcGun->m_dw160 != 0x11)
                {
                    pcGun->SetLastShot(g_pcTime->m_dwNow + iStep * iGun++);
                }
            }
        }
        if (pcBest->GetFlagD4())
        {
            pcBest->OnShot();
            g_pcWorld->IncPlayerUnk3c();
            g_pcGunShotsMgr->Add(this, (CGunShipSystem*)pcBest);
            if (pcBest->m_cStr128.GetLength() == 0)
                pcBest->SetGrade((char)pcBest->m_iGrade);
            int iSound = g_pcSound->GetNames()->Find(&pcBest->m_cStr128);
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
        for (pcGun = (CGunShipSystem*)m_pcSystems->Get(0xc); pcGun; pcGun = (CGunShipSystem*)m_pcSystems->GetNext())
        {
            if (pcGun->CheckCharged() && pcGun->GetFlagD4() && (char)pcGun->m_iGrade && pcGun->m_dw160 != 0x11)
            {
                pcGun->OnShot();
                g_pcWorld->IncPlayerUnk3c();
                g_pcGunShotsMgr->Add(this, (CGunShipSystem*)pcGun);
                if (pcGun->m_cStr128.GetLength() == 0)
                    pcGun->SetGrade((char)pcGun->m_iGrade);
                int iSound = g_pcSound->GetNames()->Find(&pcGun->m_cStr128);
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
    CGunShipSystem* pcGun;
    if (m_bInSafeZone)
        return;
    if (g_pcWorld->DoesObjectHaveTurrets(this))
    {
        for (pcGun = (CGunShipSystem*)m_pcSystems->Get(0xc); pcGun; pcGun = (CGunShipSystem*)m_pcSystems->GetNext())
        {
            if (pcGun->m_dw160 == 0x11 && pcGun->m_b124 && pcGun->IsReloaded())
            {
                pcGun->ResetReload();
                int iGrade = (signed char)pcGun->m_iGrade;
                g_pcGunShotsMgr->Add(this, (CGunShipSystem*)pcGun);
                if (g_pcSound->IsAudible(g_asGunGrades[iGrade].cName, &g_pcWorld->GetSelf()->m_sState, &m_sState))
                    g_pcSound->Play(g_asGunGrades[iGrade].cName, 0, 1);
            }
        }
    }
    if (!(m_sState.m_dwControls & 0x40))
    {
        m_bUnk199 = false;
        return;
    }
    if (m_bUnk198)
    {
        for (pcGun = (CGunShipSystem*)m_pcSystems->Get(0xc); pcGun; pcGun = (CGunShipSystem*)m_pcSystems->GetNext())
        {
            if (pcGun->IsReloaded() && (char)pcGun->m_iGrade)
                break;
        }
        if (pcGun && !m_bUnk199)
        {
            m_bUnk199 = true;
            unsigned int uGuns = m_pcSystems->GetGroupSize(0xc);
            int iStep;
            if (uGuns && pcGun->GetRate() != 0.0f)
                iStep = (int)(1000.0f / pcGun->GetRate() / uGuns);
            else
                iStep = 200;
            int iGun = 1;
            for (pcGun = (CGunShipSystem*)m_pcSystems->Get(0xc); pcGun; pcGun = (CGunShipSystem*)m_pcSystems->GetNext())
            {
                if ((char)pcGun->m_iGrade && pcGun->IsReloaded())
                {
                    pcGun->ResetReload();
                    int iGrade = (signed char)pcGun->m_iGrade;
                    g_pcGunShotsMgr->Add(this, (CGunShipSystem*)pcGun);
                    if (g_pcSound->IsAudible(g_asGunGrades[iGrade].cName, &g_pcWorld->GetSelf()->m_sState, &m_sState))
                        g_pcSound->Play(g_asGunGrades[iGrade].cName, 0, 1);
                    pcGun->SetLastShot(g_pcTime->m_dwNow + iStep * iGun++);
                }
            }
        }
    }
    else
    {
        for (pcGun = (CGunShipSystem*)m_pcSystems->Get(0xc); pcGun; pcGun = (CGunShipSystem*)m_pcSystems->GetNext())
        {
            if (pcGun->IsReloaded())
            {
                pcGun->ResetReload();
                int iGrade = (signed char)pcGun->m_iGrade;
                g_pcGunShotsMgr->Add(this, (CGunShipSystem*)pcGun);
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
        m_pLabel->m_cNode.m_vVelocity.Set(m_sState.m_vUnk054.x, m_sState.m_vUnk054.y, m_sState.m_vUnk054.z);
    }
    ((CGfxItemBase*)m_pLabel)->SetTime(dwTime);
}

// FUNCTION: AOA_2_8_0 0x49daf0
// ?Unknown1@CGameShip@@UAEXXZ
void CGameShip::Unknown1()
{
    m_sState.Reset();
    m_bPrivMode = false;
    m_bUnk30e = false;
    m_bSelfNear = false;
    m_bUnk30c = false;
    m_dwUnk2c4 = 0;
    m_fBounty = 0.0f;
    m_bUnk304 = true;
    m_pcLastFlag = 0;
    m_dwFlagTime = 0;
    m_iUnk1c4 = -1;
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
    m_bUnk185 = false;
    m_bInSafeZone = false;
    m_bInRadiationZone = false;
    m_bInHeatZone = false;
    m_bUnk2d9 = true;
    m_bUnk1b8 = true;
    m_bUnk2d5 = false;
    m_bUnk1ec = false;
    m_bUnk1ed = false;
    m_bUnk1ee = false;
    m_pcUnk2bc = NULL;
    m_pcOwner = NULL;
    m_bUnk32d = false;
    m_bUnk1f8 = false;
    m_bUnk1f0 = false;
    m_dwUnk1e0 = 0;
    m_cDamageLevel = 100;
    m_dwFps = 0;
    m_dwPing = 0;
    m_iShields = 0;
    m_bUnk214 = false;
    m_bUnk215 = false;
    m_bDead = false;
    m_sState.Reset();
    m_pLabel->Clear();
    m_bUnk223 = false;
    m_bInvulnerable = false;
    m_bUnk222 = false;
    m_iWindowMode = 3;
    m_iWindowSlot = 2;
    m_iUnk1b4 = 1;
    ((CObjectSystems*)m_pcSystems)->Reset();
    m_fUnk218 = 0.0f;
    m_fUnk21c = 0.0f;
    m_fUnk20c = 0.0f;
    m_fUnk210 = 0.0f;
    m_bUnk198 = true;
    m_bUnk199 = false;
    m_pcAI = 0;
    m_dwUnk2f0 = 0;
    m_bUnk2f4 = false;
    m_fMaxShield = 1.0f;
    m_fShield = 1.0f;
    m_iUnk1c0 = -1;
    m_iOwnTeamSlot = 0;
    m_iOtherTeamSlot = 1;
    m_bUnk310 = false;
    m_pcFlag = NULL;
    m_iUnk318 = 0;
    m_cSquadName.Empty();
    m_bUnk311 = false;
    m_bDocked = false;
    m_dwUnk1a8 = 0;
    m_bNearNotified = false;
    m_fSpacing = 0.0f;
    m_iFormation = 0;
    m_iFormationSlot = 0;
    if (m_pcUnk31c)
        m_pcUnk31c->SetActive(false, NULL);
}

// FUNCTION: AOA_2_8_0 0x49dd20
// ?Unknown2@CGameShip@@UAEXXZ
void CGameShip::Unknown2()
{
    if (!m_bUnk223)
    {
        m_bUnk2d5 = true;
        m_sState.m_bUnk108 = false;
        m_bUnk223 = true;
        g_pcWorld->Update4a7b40(1);
        g_pcWorld->m_pParams->GetValue("DAMAGEALARMPERCENTLEVEL", &m_fDamageAlarm);
        m_fDamageAlarm /= 100.0f;
    }
}

// FUNCTION: AOA_2_8_0 0x49dd80
// ?ChangeGfxObj@CGameShip@@QAE_NPBD@Z
bool CGameShip::ChangeGfxObj(const char* pcName)
{
    if (!m_pcSystems)
    {
        g_cLog.Printf("WARNING CObject::ChangeGfxObj SceneObj null for [%s]", pcName);
        return false;
    }
    if (!pcName)
        pcName = m_pcSystems->m_cGfxName.Str();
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
    m_pcSystems->m_cGfxName = m_pLabel->m_cName;
    for (CLinkIDNode<CGfxDummy, unsigned int>* pcNode = m_pLabel->m_cDummies.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
    {
        CGfxDummy* pcItem = pcNode->m_pcItem;
        if (m_pcSystems->m_iObjClass == OBJCLASS_UNK5002)
        {
            switch (pcItem->m_dwUnk248)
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
    if (!m_bUnk1ed)
    {
        g_cLog.Printf("WARNING: CObject::DoMissileImpact was told to destroy a non-missile[%s]", pcObj->m_szName);
        return;
    }
    m_bDead = true;
    if (!pcObj->m_bUnk223)
        return;
    if (pcObj->m_pLabel->m_fRadius < 1000.0f)
        g_pcFlightEngine->Start(&pcObj->m_sState.m_sShake, 0.3f, 1.0f, 0.5f);
    if (m_pcOwner)
        pcObj->SetAttacker(m_pcOwner->m_dwNetId);
    else
        pcObj->SetAttacker(0);
    if (g_pcWorld->m_bUnkddb00)
        return;
    if (pcObj == g_pcWorld->GetSelf())
    {
        CTunedShipSystem* pcWarhead = (CTunedShipSystem*)m_pcSystems->Get(0xf);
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
    CShipSystem* pcShield = m_pcSystems->FindByName("Shield");
    if (pcShield)
        pcShield->m_fLevel = pcShield->GetMax();
    CObjectSystems* pcType = (CObjectSystems*)g_cResMgr.FindObjType(m_pcSystems->GetTypeName());
    if (pcType)
    {
        for (CShipSystem* pcMount = pcType->GetFirstMount(OBJCLASS_MISSILE); pcMount; pcMount = pcType->GetNextMount())
        {
            CMountShipSystem* pcOurs = (CMountShipSystem*)m_pcSystems->FindByName(pcMount->m_cName.Str());
            if (pcOurs)
            {
                for (CMountSlot* pcSlot = pcOurs->FindSlot(OBJCLASS_MISSILE); pcSlot; pcSlot = pcOurs->GetNextSlot())
                {
                    pcSlot->SetCount(pcSlot->m_iCount);
                    pcSlot->m_iUnk4c = 0;
                    pcSlot->m_bChanged = true;
                }
            }
        }
    }
    m_pcSystems->m_f80 = m_pcSystems->GetF84();
    for (CPtrDNode<CShipSystem>* pcNode = m_pcSystems->m_cSystems.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
    {
        CShipSystem* pcSystem = pcNode->m_pcItem;
        pcSystem->m_fLevel = pcSystem->GetMax();
        if (pcSystem->IsGunSystem())
            ((CGunShipSystem*)pcSystem)->m_sHeat = 0;
    }
}

// FUNCTION: AOA_2_8_0 0x49e180
// ?Project@CGameShip@@QAEXPAVCGameSelf@@PAUSView@CDx7Api@@_N@Z
void CGameShip::Project(CGameSelf* pcViewer, CDx7Api::SView* pView, bool bSelf)
{
    if (m_bUnk223 && m_bUnk2d5)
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
    if (m_bUnk1d4 && Unknown3() && g_pcWorld->GetSelf()->IsChatEnabled())
    {
        g_cLog.Printf("WARNING -- CObject::DoDamage simple damage enabled on %s", m_szName);
        m_bUnk1d4 = false;
    }
    if (m_bInvulnerable || m_bInSafeZone)
        return;
    if (m_bUnk1d4)
    {
        if (DoSimpleDamage(fDamage))
            g_pcWorld->DoHaveDiedTrivia(this, g_pcWorld->FindShipByNetId(m_dwUnk2c8));
    }
    else if (m_pcSystems && this == g_pcWorld->GetSelf())
    {
        m_pcSystems->DoDamage(fDamage, fScale);
        CShipSystem* pcShield = m_pcSystems->FindByName("Shield");
        if (pcShield && pcShield->m_fLevel / pcShield->m_fMax < m_fDamageAlarm)
        {
            if (!m_bDamageAlarm)
                g_pcSound->Play(1, 0, 1);
            m_bDamageAlarm = true;
        }
        else
            m_bDamageAlarm = false;
        g_pcScene->Fn44f5e0();
    }
}

// FUNCTION: AOA_2_8_0 0x49e490
// ?DoSimpleDamage@CGameShip@@QAE_NM@Z
bool CGameShip::DoSimpleDamage(float fDamage)
{
    float fLoss = fDamage * 0.5f;
    if (GetUnk1d8() == 1)
        fLoss *= 10.0f;
    m_fShield -= fLoss;
    if (m_bUnk30c && !g_pcWorld->m_bUnkddb00 && m_iUnk1c0 == -1)
        g_pcComm->SendShipKilled(0, this);
    if (m_fShield <= 0.0f)
    {

    m_fShield = m_fMaxShield;
    CStr cText;
    int i;
    switch (m_dwUnk1e0)
    {
    case 0:
        cText.Format("%s destroyed", GetName());
        m_bDead = true;
        if (g_pcWorld->m_bUnkddb00)
        {
            for (i = 1; i < 50; i++)
                if (g_pcWorld->m_acSelf[i].m_bUnk223)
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
        if (g_pcWorld->m_bUnkddb00 || !g_pcWorld->GetSelf()->IsChatEnabled())
        {
            m_iUnk1c0 = 60000;
            for (i = 1; i < 50; i++)
                if (g_pcWorld->m_acSelf[i].m_bUnk223)
                    g_pcComm->SendDisableObject(i, (unsigned short)m_dwNetId, 60000);
        }
        break;
    case 4:
        return false;
    default:
        g_cLog.Printf("WARNING: CObject::DoSimpleDamage default case reached [%d]", m_dwUnk1e0);
        break;
    }
    g_cLog.Printf((const char*)cText);
    return true;
    }
    return false;
}

// FUNCTION: AOA_2_8_0 0x49e850
// ?ToggleUnk198@CGameShip@@QAEXXZ
void CGameShip::ToggleUnk198()
{
    m_bUnk198 = !m_bUnk198;
}

// FUNCTION: AOA_2_8_0 0x49e870
// ?FreeUnk328@CGameShip@@QAEXXZ
void CGameShip::FreeUnk328()
{
    if (m_psUnk328)
    {
        delete m_psUnk328;
        m_psUnk328 = NULL;
    }
}

// FUNCTION: AOA_2_8_0 0x49e8d0
// ?GetUnk31c@CGameShip@@QAEPAVCAutoPilot@@XZ
CAutoPilot* CGameShip::GetUnk31c()
{
    if (!m_pcUnk31c)
        m_pcUnk31c = new CAutoPilot;
    return m_pcUnk31c;
}

// FUNCTION: AOA_2_8_0 0x49e940
// ?GetUnk2c4Left@CGameShip@@QAEKXZ
DWORD CGameShip::GetUnk2c4Left()
{
    if (m_dwUnk2c4 == 0)
        return 0;
    return m_dwUnk2c4 - g_pcTime->m_dwNow;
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
        if (g_pcWorld->m_bUnkddb00)
        {
            g_cLog.Printf("WARNING: CObject::GetDamageLevel() thinks its a PC!");
            return m_cDamageLevel;
        }
        return m_pcSystems->GetLevelPercent();
    }
    if (g_pcWorld->m_bUnkddb5d && m_pcSystems)
        return m_pcSystems->GetLevelPercent();
    if (m_pcSystems && m_pcSystems->m_iObjClass == OBJCLASS_UNK5002)
        return m_pcSystems->GetLevelPercent();
    if (m_bUnk1d4)
        return (signed char)(m_fShield / m_fMaxShield * 100.0f);
    return m_cDamageLevel;
}

// FUNCTION: AOA_2_8_0 0x49ea10
// ?GetUnk20c@CGameShip@@QAEMXZ
float CGameShip::GetUnk20c()
{
    if (m_bUnk214)
        return m_fUnk20c;
    CShipSystem* pcSystem = m_pcSystems->Get(8);
    if (pcSystem)
        return (float)sqrt(pcSystem->m_f84) / 5.0f;
    return 0.0f;
}

// FUNCTION: AOA_2_8_0 0x49ea50
// ?GetUnk210@CGameShip@@QAEMXZ
float CGameShip::GetUnk210()
{
    if (m_bUnk215)
        return m_fUnk210;
    CShipSystem* pcSystem = m_pcSystems->Get(7);
    if (pcSystem)
        return (float)sqrt(pcSystem->m_f84) / 5.0f;
    return 0.0f;
}

// FUNCTION: AOA_2_8_0 0x49ea90
// ?SetAttacker@CGameShip@@QAEXK@Z
void CGameShip::SetAttacker(DWORD dwNetId)
{
    m_dwUnk2c8 = dwNetId;
    m_dwUnk2cc = g_pcTime->m_dwNow;
}

// FUNCTION: AOA_2_8_0 0x49eab0
// ?SetUnk2c4@CGameShip@@QAEXK@Z
void CGameShip::SetUnk2c4(DWORD dwTime)
{
    if (dwTime == 0)
        m_dwUnk2c4 = 0;
    else
        m_dwUnk2c4 = g_pcTime->m_dwNow + dwTime;
}

// FUNCTION: AOA_2_8_0 0x49eae0
// ?SetUnk2a4@CGameShip@@QAEXPBD0@Z
void CGameShip::SetUnk2a4(const char* pcStr2b0, const char* pcStr2a4)
{
    m_cUnk2a4 = pcStr2a4;
    m_cUnk2b0 = pcStr2b0;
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
// ?Fn49eba0@CGameShip@@QAEXXZ
void CGameShip::Fn49eba0()
{
    if (g_pcWorld->m_bUnkddb00 || !m_pcSystems)
        return;
    CShipSystemType7* pcSystem = (CShipSystemType7*)m_pcSystems->Get(7);
    if (!pcSystem)
        return;
    CGameShip* pcShip = g_pcWorld->m_pcArena->GetFocusShip();
    if (!pcShip)
    {
        pcSystem->m_fCap = 0;
        return;
    }
    float fUnk20c = pcShip->GetUnk20c();
    float fRange = g_pcWorld->Blend4a9290(Distance(g_pcWorld->GetSelf()->m_sState.m_vPos, pcShip->m_sState.m_vPos),
                                        fUnk20c, pcShip->m_sState.m_fSpeed, -1.0f);
    pcSystem->m_fCap = fRange * fRange * 25.0f;
}

// FUNCTION: AOA_2_8_0 0x49eca0
// ?SetUnk320@CGameShip@@QAEXKK@Z
void CGameShip::SetUnk320(DWORD dwArg1, DWORD dwArg2)
{
    m_dwUnk320 = dwArg1;
    m_dwUnk324 = dwArg2;
}

// FUNCTION: AOA_2_8_0 0x49ecc0
// ?SetUnk328@CGameShip@@QAEXPBUSShipUnk328@@@Z
void CGameShip::SetUnk328(const SShipUnk328* psData)
{
    FreeUnk328();
    m_psUnk328 = new SShipUnk328;
    *m_psUnk328 = *psData;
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
// ?Fn49eea0@CGameShip@@QAEXPAVCTeam@@@Z
void CGameShip::Fn49eea0(CTeam* pcSelfTeam)
{
    if (pcSelfTeam == m_pTeam)
        SetWindowSlot(m_iOwnTeamSlot);
    else
        SetWindowSlot(m_iOtherTeamSlot);
}

// FUNCTION: AOA_2_8_0 0x49ef60
// ?AllocUnk178@CGameShip@@QAEXI@Z
void CGameShip::AllocUnk178(unsigned int uCount)
{
    if (m_pdwUnk178)
    {
        delete [] m_pdwUnk178;
        m_pdwUnk178 = NULL;
    }
    m_pdwUnk178 = new DWORD[uCount];
    for (unsigned int i = 0; i < uCount; i++)
        m_pdwUnk178[i] = 0;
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
// ?Unknown5@CGameShip@@UAEXXZ
void CGameShip::Unknown5()
{
    if (m_pcSystems && m_pcSystems->m_iObjClass == OBJCLASS_UNK5002)
        m_pcSystems->TickSystems();
    Fn49d070(m_dwUnk1bc);
    if (m_bChaseTarget)
        return;
    m_sState.m_fUnk06c = 1.0f;
    if (m_bUnk1ec)
    {
        switch (m_iUnk1d8)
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
    else if (m_bUnk1ed)
    {
        if (g_pcWorld->m_bUnkddb00)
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
// ?Fn49f1a0@CGameShip@@QAEX_N@Z
void CGameShip::Fn49f1a0(bool bArg)
{
    m_bUnk2d5 = bArg;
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
// ?Fn49f1f0@CGameShip@@QAEXXZ
void CGameShip::Fn49f1f0()
{
    int iTime = m_dwUnk1bc;
    Fn49d070(iTime);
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
    if (m_bUnk185 && !m_bInSafeZone)
    {
        float fX, fY, fZ;
        g_pcWorld->m_pIdList->GetPathPos(&m_sState, &fX, &fY, &fZ);
        m_sState.SetPos(fX, fY, fZ);
        m_sState.SetVelocity(0, 0, 0);
    }
    if (m_bUnk221)
        m_sState.SetVelocity(0, 0, 0);
    g_pcFlightEngine->ProcessKinetics(&m_sState, (float)m_dwPing, 0, -1.0f);
    CShipSystem* pcEngine = m_pcSystems->Get(1);
    if (pcEngine)
    {
        m_sState.m_fUnk06c = pcEngine->m_fLevel / pcEngine->m_fMax;
        if (m_sState.m_fUnk06c < 0.1f)
            m_sState.m_fUnk06c = 0.1f;
    }
    if (this == g_pcWorld->GetSelf())
        m_pcUnk2bc = (CGameSelf*)g_pcWorld->m_pcArena->GetEntry(0xff);
    for (int i = 0; i < g_pcWorld->m_pcArena->m_ucEntries; i++)
    {
        CGameShip* pcShip = g_pcWorld->FindShipByNetId(g_pcWorld->m_pcArena->m_pdwWindowTarget[(BYTE)i]);
        if (pcShip)
        {
            float fA = pcShip->GetUnk20c();
            float fB = g_pcWorld->GetSelf()->GetUnk210();
            pcShip->m_fUnk21c = g_pcWorld->Blend4a9240(
                Distance(g_pcWorld->GetSelf()->m_sState.m_vPos, pcShip->m_sState.m_vPos),
                fB, fA, pcShip->m_sState.m_fSpeed, -1.0f);
        }
    }
    if ((m_sState.m_dwControls & 0x40000) && g_pcWorld->m_pcArena->GetFocusShip())
    {
        g_pcFlightEngine->Aim(&m_sState, &m_sState);
        CArenaInfo* pcArena = g_pcWorld->m_pcArena;
        g_pcFlightEngine->Aim(&pcArena->GetFocusShip()->m_sState, &pcArena->GetFocusShip()->m_sState);
        g_pcFlightEngine->Aim(&m_sState, &g_pcWorld->m_pcArena->GetFocusShip()->m_sState);
        m_sState.m_vUnk0e8.x = g_pcWorld->m_pcArena->GetFocusShip()->m_sState.m_vUnk0e8.x;
        m_sState.m_vUnk0e8.y = g_pcWorld->m_pcArena->GetFocusShip()->m_sState.m_vUnk0e8.y;
        m_sState.m_vUnk0e8.z = g_pcWorld->m_pcArena->GetFocusShip()->m_sState.m_vUnk0e8.z;
    }
    if (m_pcSystems)
        m_pcSystems->TickPower(m_bInSafeZone);
    if (m_bDocked && g_pcTime->m_dwNow > m_dwUnk1a8)
    {
        bool bRepaired = false;
        m_dwUnk1a8 = g_pcTime->m_dwNow + 1000;
        SSelfShipData* psData = (SSelfShipData*)g_pcWorld->GetSelf()->m_pvUnk390;
        if (psData)
        {
            if (!g_pcWorld->GetSelf()->m_bUnk394)
            {
                g_pcWorld->GetSelf()->m_bUnk394 = true;
                g_pcWorld->ChangeObjectVesselCustom(g_pcWorld->GetSelf(), psData);
            }
        }
        else
        {
            CObjectSystems* pcSystems = m_pcSystems;
            CMountShipSystem* pcMount = (CMountShipSystem*)pcSystems->GetFirstMount(OBJCLASS_MISSILE);
            bool bLoaded = false;
            for (; pcMount; pcMount = (CMountShipSystem*)pcSystems->GetNextMount())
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
        CShipSystem* pcShield = m_pcSystems->FindByName("Shield");
        if (pcShield && pcShield->GetLevel() < pcShield->GetMax())
        {
            pcShield->m_fLevel += 5.0f;
            if (pcShield->m_fLevel > pcShield->GetMax())
                pcShield->m_fLevel = pcShield->GetMax();
            bRepaired = true;
        }
        CObjectSystems* pcSystems = m_pcSystems;
        if (pcSystems)
        {
            pcSystems->m_f88 = 0.1f;
            pcSystems->m_f84 = 50.0f;
            pcSystems->m_f80 = 50.0f;
            pcSystems->m_f8c = 0.0f;
            int iLeft = 1;
            for (CPtrDNode<CShipSystem>* pcNode = pcSystems->m_cSystems.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
            {
                CShipSystem* pcSystem = pcNode->m_pcItem;
                if (pcSystem->GetLevel() < pcSystem->GetMax() && pcSystem->m_iType != 4)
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
// ??0CGameSelf@@QAE@XZ
CGameSelf::CGameSelf()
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
    m_pcUnk36c = new CSelfUnk36c(30);
    m_cVersion.Format("%03d%03d%03d", g_iVersionMajor, g_iVersionMinor, g_iVersionBuild);
    m_dwActiveSquad = 0;
    m_pdwSquads = NULL;
    m_uSquads = 0;
    m_dwUnk388 = 0;
    m_bUnk1d5 = true;
    m_bUnk1d4 = false;
    m_bUnk38c = true;
    m_pvUnk390 = NULL;
    m_bUnk394 = false;
}

// SYNTHETIC: AOA_2_8_0 0x49fa00
// ??_GCGameSelf@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x49fa20
// ??1CGameSelf@@UAE@XZ
CGameSelf::~CGameSelf()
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
    if (m_pcUnk36c)
    {
        delete m_pcUnk36c;
        m_pcUnk36c = NULL;
    }
    if (m_pdwSquads)
    {
        delete [] m_pdwSquads;
        m_pdwSquads = NULL;
    }
    if (m_pvUnk390)
    {
        delete m_pvUnk390;
        m_pvUnk390 = NULL;
    }
}

// FUNCTION: AOA_2_8_0 0x49fb30
// ?Unknown2@CGameSelf@@UAEXXZ
void CGameSelf::Unknown2()
{
    CGameShip::Unknown2();
    if (g_pcWorld->m_bUnkddb00 && !m_pNet)
        m_pNet = new CGameNet;
    m_pcUnk36c->Reset();
}

// FUNCTION: AOA_2_8_0 0x49fc10
// ?Unknown1@CGameSelf@@UAEXXZ
void CGameSelf::Unknown1()
{
    CGameShip::Unknown1();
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
    m_pcUnk36c->Reset();
    m_dwActiveSquad = 0;
    if (m_pdwSquads)
    {
        delete [] m_pdwSquads;
        m_pdwSquads = NULL;
    }
    m_uSquads = 0;
    m_dwUnk1a8 = 0;
    m_dwUnk388 = 0;
    m_bUnk38c = true;
    m_bUnk394 = false;
}

// FUNCTION: AOA_2_8_0 0x49fd40
// ?SetSquadList@CGameSelf@@QAEXPAKH@Z
void CGameSelf::SetSquadList(DWORD* padwSquads, int iCount)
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
        m_pPlayer->m_dwUnk38 = 0;
        m_pPlayer->m_dwFlags &= ~4;
    }
}

// FUNCTION: AOA_2_8_0 0x49fe40
// ?Unknown3@CGameShip@@UAE_NXZ
bool CGameShip::Unknown3()
{
    return false;
}

bool CGameShip::IsChatEnabled()     // folded into 0x49fe40
{
    return false;
}

// FUNCTION: AOA_2_8_0 0x49fe50
// ?GetEligibleSquadList@CGameSelf@@QAEPAKPAI@Z
DWORD* CGameSelf::GetEligibleSquadList(unsigned int* puEntries)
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
// ?SetPlayerInfo@CGameSelf@@QAEXPAVCGamePlayer@@@Z
void CGameSelf::SetPlayerInfo(CGamePlayer* pPlayer)
{
    if (m_bPlayerInfoSet)
        return;
    g_cLog.Printf("CPlayer::SetPlayerInfo squad[%ld]", pPlayer->m_dwUnk38);
    if (m_pPlayer)
    {
        delete m_pPlayer;
        m_pPlayer = NULL;
    }
    m_pPlayer = new CGamePlayer;
    *m_pPlayer = *pPlayer;
    SetName((const char*)m_pPlayer, 1);
    if (pPlayer->m_dwUnk38)
    {
        SSquadData* psSquad = g_pcWorld->GetListenerList()->FindSquadById(pPlayer->m_dwUnk38);
        if (psSquad)
            m_cSquadName = psSquad->m_cName;
    }
}

// FUNCTION: AOA_2_8_0 0x49ffb0
// ?IsChatEnabled@CGameSelf@@UAE_NXZ
bool CGameSelf::IsChatEnabled()
{
    return m_bLostServer;
}

// Compiled from the headers (inlines, template members and deleting destructors).
// FUNCTION: AOA_2_8_0 0x49e8a0
// ??1SShipUnk328@@QAE@XZ
// FUNCTION: AOA_2_8_0 0x49ffa0
// ??1SShipEntryList@@QAE@XZ

bool CGameSelf::Unknown3()          // folded into 0x4dbbc0
{
    return true;
}

void CGameSelf::Unknown6()          // folded into 0x448020
{
}
