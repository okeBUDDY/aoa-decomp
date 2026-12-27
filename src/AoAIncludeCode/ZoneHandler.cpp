// CAOAZoneHandler: the safe, radiation, heat and powerup zones of the terrain
// (0x494e70-0x4956e5). The class name is from its log texts; the original file
// name is not known. Our name for the
// class is CAOAZoneHandler.
#include "Str.hpp"
#include "WinTypes.hpp"
#include "LogFile.hpp"
#include "AoA_ShipSystem.hpp"
#include "AoAGame.h"
#include "Params.hpp"
#include "ZoneHandler.hpp"

// FUNCTION: AOA_2_8_0 0x494e70
// ??0CAOAZoneHandler@@QAE@XZ
CAOAZoneHandler::CAOAZoneHandler()
{
    m_pFirst = NULL;
    m_pcRadiation = NULL;
    m_pcHeat = NULL;
    m_pcPowerUps = NULL;
}

// FUNCTION: AOA_2_8_0 0x494e80
// ??1CAOAZoneHandler@@QAE@XZ
CAOAZoneHandler::~CAOAZoneHandler()
{
    FreeZones(m_pFirst);
    FreeZones(m_pcHeat);
    FreeZones(m_pcRadiation);
    FreeZones(m_pcPowerUps);
}

// FUNCTION: AOA_2_8_0 0x494f60
// ?ProcessZones@CAOAZoneHandler@@QAEXPAVCGameShip@@@Z
void CAOAZoneHandler::ProcessZones(CGameShip* pcObj)
{
    if (!pcObj)
    {
        g_cLog.Printf("WARNING ::ProcessZones pcObj was NULL");
        return;
    }
    bool bSafe = IsInZone(m_pFirst, pcObj);
    bool bRadiation = IsInZone(m_pcRadiation, pcObj);
    bool bHeat = IsInZone(m_pcHeat, pcObj);
    bool bChanged = false;
    if (pcObj->m_bInRadiationZone != bRadiation)
    {
        pcObj->m_bInRadiationZone = bRadiation;
        bChanged = true;
    }
    if (pcObj->m_bInHeatZone != bHeat)
    {
        pcObj->m_bInHeatZone = bHeat;
        bChanged = true;
    }
    if (pcObj->m_bInSafeZone != bSafe)
        pcObj->m_bInSafeZone = bSafe;
    if (bChanged && pcObj->m_pcSceneObj)
    {
        for (CPtrDNode<CShipSystem>* pcNode = pcObj->m_pcSceneObj->m_cSystems.m_pcFirstNode; pcNode;
             pcNode = pcNode->m_pcNext)
        {
            CShipSystem* pcSystem = pcNode->m_pcItem;
            pcSystem->m_bInRadiationZone = bRadiation;
            pcSystem->m_bInHeatZone = bHeat;
        }
    }
}

// FUNCTION: AOA_2_8_0 0x495080
// ?AddSafeZone@CAOAZoneHandler@@QAEXPAVCGameShip@@MMMM@Z
void CAOAZoneHandler::AddSafeZone(CGameShip* pcObj, float fX, float fY, float fZ, float fSize)
{
    pcObj->m_bZone = true;
    SGameIdNode* psZone = new SGameIdNode;
    psZone->m_pNext = m_pFirst;
    m_pFirst = psZone;
    psZone->SetBox(fX, fY, fZ, fSize);
    psZone->m_pcObj = pcObj;
}

// FUNCTION: AOA_2_8_0 0x495190
// ?AddHeatZone@CAOAZoneHandler@@QAEXPAVCGameShip@@MMMM@Z
void CAOAZoneHandler::AddHeatZone(CGameShip* pcObj, float fX, float fY, float fZ, float fSize)
{
    pcObj->m_bZone = true;
    SGameIdNode* psZone = new SGameIdNode;
    psZone->m_pNext = m_pcHeat;
    m_pcHeat = psZone;
    psZone->SetBox(fX, fY, fZ, fSize);
    psZone->m_pcObj = pcObj;
}

// FUNCTION: AOA_2_8_0 0x4952a0
// ?AddRadiationZone@CAOAZoneHandler@@QAEXPAVCGameShip@@MMMM@Z
void CAOAZoneHandler::AddRadiationZone(CGameShip* pcObj, float fX, float fY, float fZ, float fSize)
{
    pcObj->m_bZone = true;
    SGameIdNode* psZone = new SGameIdNode;
    psZone->m_pNext = m_pcRadiation;
    m_pcRadiation = psZone;
    psZone->SetBox(fX, fY, fZ, fSize);
    psZone->m_pcObj = pcObj;
}

// FUNCTION: AOA_2_8_0 0x4953b0
// ?AddPowerupZone@CAOAZoneHandler@@QAEXPAVCGameShip@@MMMMDM@Z
void CAOAZoneHandler::AddPowerupZone(CGameShip* pcObj, float fX, float fY, float fZ, float fSize, char cType,
                                 float fDensity)
{
    pcObj->m_bZone = true;
    SGameIdNode* psZone = new SGameIdNode;
    psZone->m_pNext = m_pcPowerUps;
    m_pcPowerUps = psZone;
    psZone->SetBox(fX, fY, fZ, fSize);
    psZone->m_pcObj = pcObj;
    if (pcObj)
    {
        pcObj->m_cPowerUp = cType;
        float fUnit = 0.0f;
        float fMax = 0.0f;
        g_pcWorld->m_pParams->GetValue("MAXPOWERUPSPERUNITDENSITY", &fMax);
        g_pcWorld->m_pParams->GetValue("POWERUPUNITDENSITY", &fUnit);
        if (fUnit != 0.0f && fMax != 0.0f)
        {
            float fShare = fDensity / 100.0f;
            pcObj->m_lMaxPowerUps = (long)(fSize / fUnit * (fShare * fMax)) + 1;
        }
        else
            g_cLog.Printf("PANIC: CAOAZoneHandler::AddPowerupZone [%f] [%f]", fUnit, fMax);
    }
    else
        g_cLog.Printf("WARNING ::AddPowerupZone NULL object");
}

// The middle of the safe zone that is nearest to psState; all 0 without one.
// FUNCTION: AOA_2_8_0 0x4955b0
// ?GetNearestSafeZone@CAOAZoneHandler@@QAEXPAUSShipState@@PAM11@Z
void CAOAZoneHandler::GetNearestSafeZone(SShipState* psState, float* pfX, float* pfY, float* pfZ)
{
    if (!pfX)
    {
        g_cLog.Printf("CAOAZoneHandler::GetNearestSafeZone null fX");
        return;
    }
    if (!pfY)
    {
        g_cLog.Printf("CAOAZoneHandler::GetNearestSafeZone null fY");
        return;
    }
    if (!pfZ)
    {
        g_cLog.Printf("CAOAZoneHandler::GetNearestSafeZone null fZ");
        return;
    }
    *pfX = 0.0f;
    *pfY = 0.0f;
    *pfZ = 0.0f;
    float fNearest = -1.0f;
    for (SGameIdNode* psZone = m_pFirst; psZone; psZone = psZone->m_pNext)
    {
        CVector vCenter = psZone->m_pcBox->m_vCenter;
        float fDZ = psState->m_vPos.z - vCenter.z;
        float fDY = psState->m_vPos.y - vCenter.y;
        float fDX = psState->m_vPos.x - vCenter.x;
        float fDist = fDX * fDX + fDY * fDY + fDZ * fDZ;
        if (fDist != 0.0f)
            fDist = (float)sqrt(fDist);
        if (fNearest == -1.0f || fDist < fNearest)
        {
            fNearest = fDist;
            *pfX = vCenter.x;
            *pfY = vCenter.y;
            *pfZ = vCenter.z;
        }
    }
}
