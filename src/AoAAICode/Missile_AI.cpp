#line 2 "D:\\dv\\aoa\\Src\\AoAAICode\\Missile_AI.cpp"
// What flies a missile after its target (0x4e4d40-0x4e5254, original file
// D:\dv\aoa\Src\AoAAICode\Missile_AI.cpp).
#include "Str.hpp"
#include "WinTypes.hpp"
#include "LogFile.hpp"
#include "GfxItemBase.hpp"
#include "ObjectAI.hpp"
#include "TunedSystemData.hpp"

extern CAoAGame* g_pcWorld;               // 0x5e34f4

// FUNCTION: AOA_2_8_0 0x4e4d40
// ??0CMissileAI@@QAE@XZ
// FUNCTION: AOA_2_8_0 0x4e4de0
// ?GetKind@CMissileAI@@UAEHXZ
// SYNTHETIC: AOA_2_8_0 0x4e4df0
// ??_GCMissileAI@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x4e4e10
// ??1CAutoPilot@@QAE@XZ
CMissileAI::CMissileAI()
{
    m_fThrottleRate = -1.0f;
    m_fTurnUnk = 0;
    m_fTurnRate = 0;
    m_dwSystemId = 0;
    m_iGfxItemId = 0;
    m_cPilot.SetUnk08(false);
    m_cPilot.SetUnk04(-5000.0f);
    m_cPilot.SetSpeed(60000.0f);
    m_cPilot.m_bUnk4c = true;
}

// FUNCTION: AOA_2_8_0 0x4e4e40
// ??1CMissileAI@@UAE@XZ
CMissileAI::~CMissileAI()
{
}

inline float GetMissileScale()
{
    return g_pcWorld->m_fMissileUnkddb2c;
}

// FUNCTION: AOA_2_8_0 0x4e4eb0
// ?DoTick@CMissileAI@@UAEXXZ
void CMissileAI::DoTick()
{
    CObjectAI::DoTick();
    if (m_bRemove)
        return;
    CGameShip* pcShip = m_pcShip;
    if (!pcShip || !pcShip->m_bUnk223)
        return;
    SShipState* psState = &pcShip->m_sState;
    SShipState* psTarget = &m_pcTarget->m_sState;
    if (m_fThrottleRate == -1.0f)
    {
        m_dwScanTime = 0;
        m_fThrottleRate = GetMissileScale() * pcShip->m_sState.m_wUnk10e;
        m_fTurnUnk = GetMissileScale() * pcShip->m_sState.m_usTurnUnkY;
        m_fTurnRate = GetMissileScale() * pcShip->m_sState.m_usTurnRateY;
    }
    if (!m_pcTarget)
    {
        g_cLog.Printf("PANIC ::DoTick() m_pcTarget NULL");
        return;
    }
    if (!m_pcTarget->m_bUnk223)
    {
        pcShip->m_bDead = true;
        return;
    }
    CTunedShipSystem* pcSystem = (CTunedShipSystem*)pcShip->m_pcSystems->Get(0xf);
    if (!pcSystem)
    {
        g_cLog.Printf("WARNING: CMissileAI::DoTick() missile system not attached to missile object.");
        return;
    }
    float fAccuracy = pcSystem->m_dwAccuracy / 100.0f;
    if (fAccuracy > m_fAccuracy)
        m_fAccuracy = fAccuracy;
    if (!(m_pcShip->m_sState.m_dwControls & 0x2000))
        m_fAccuracy = pcSystem->m_dwAccuracy / 100.0f;
    float fScale;
    if (psState->DistanceTo(psTarget) > 11000.0f)
        fScale = m_fAccuracy * m_fAccuracy;
    else
        fScale = m_fAccuracy * m_fAccuracy / 1.1f;
    pcShip->m_sState.m_wUnk10e = (WORD)(fScale * m_fThrottleRate);
    pcShip->m_sState.m_usTurnRateZ = (WORD)(fScale * m_fTurnRate);
    pcShip->m_sState.m_usTurnUnkZ = (WORD)(fScale * m_fTurnUnk);
    pcShip->m_sState.m_usTurnRateY = (WORD)(fScale * m_fTurnRate);
    pcShip->m_sState.m_usTurnUnkY = (WORD)(fScale * m_fTurnUnk);
    pcShip->m_sState.m_usTurnRateX = (WORD)(fScale * m_fTurnRate);
    pcShip->m_sState.m_usTurnUnkX = (WORD)(fScale * m_fTurnUnk);
    m_cPilot.SetTarget(m_pcTarget);
    m_cPilot.Update(pcShip);
}

// FUNCTION: AOA_2_8_0 0x4e5110
// ?Launch@CMissileAI@@QAEXK@Z
void CMissileAI::Launch(DWORD dwSystemId)
{
    CGameShip* pcTgtObj = m_pcTarget;
    if (!pcTgtObj)
        return;
    CShipSystem* pcSystem = pcTgtObj->GetSystems()->FindById(dwSystemId);
    if (pcSystem && GetGfxLink(pcSystem))
    {
        m_dwSystemId = dwSystemId;
        CGfxItemBase* pcGfx = (CGfxItemBase*)GetGfxLink(pcSystem);
        m_iGfxItemId = pcGfx->m_iItemId;
        D3DVECTOR vPos = *pcGfx->GetWorldPos();
        if (!pcTgtObj->m_pLabel)
            g_cLog.Printf("[DEBUG WARNING] Msg[%s] %s:%d", "pcTgtObj->GetGfxObj()",
                          "D:\\dv\\aoa\\Src\\AoAAICode\\Missile_AI.cpp", 0x151);
        ((CGfxItemBase*)pcTgtObj->m_pLabel)->ToLocalPos(&vPos.x, &vPos.y, &vPos.z);
        m_cPilot.SetOffset(vPos.x, vPos.y, vPos.z);
    }
    else
    {
        m_dwSystemId = 0;
        m_iGfxItemId = 0;
        m_cPilot.SetOffset(0, 0, 0);
    }
}
