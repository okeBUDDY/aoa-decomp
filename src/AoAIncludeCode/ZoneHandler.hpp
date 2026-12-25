// The zones of the terrain (CAOAZoneHandler in its log texts, 0x494e70-0x4956e5).
// The original file name is not known.
#ifndef ZONEHANDLER_HPP
#define ZONEHANDLER_HPP

#include "../GfxCode/GfxBox.hpp"
#include "../AoAClientCode/AoAGame.h"

// A zone of the terrain: a box and the object that it belongs to.
struct SGameIdNode
{
    SGameIdNode()
    {
        m_pNext = NULL;
        m_pcBox = NULL;
        m_pcBox = new CGfxBox;
    }
    ~SGameIdNode()
    {
        if (m_pcBox)
        {
            delete m_pcBox;
            m_pcBox = NULL;
        }
    }
    void SetBox(float fX, float fY, float fZ, float fSize)
    {
        D3DVECTOR vMax;
        D3DVECTOR vMin;
        vMin.x = fX - fSize;
        vMin.y = fY - fSize;
        vMin.z = fZ - fSize;
        vMax.x = fX + fSize;
        vMax.y = fY + fSize;
        vMax.z = fZ + fSize;
        m_pcBox->Set(&vMax, &vMin);      // the box puts them in order
    }

    CGfxBox*         m_pcBox;           // +0x00
    class CGameShip* m_pcObj;           // +0x04
    SGameIdNode*     m_pNext;           // +0x08
};

// The terrain's zones (+0xddc80). Its log texts call it CAOAZoneHandler.
struct SGameIdList
{
    SGameIdList();                                  // 0x494e70
    ~SGameIdList();                                 // 0x494e80
    // log text: "::ProcessZones"; which zones pcObj is in
    void ProcessZones(class CGameShip* pcObj);      // 0x494f60
    void AddSafeZone(class CGameShip* pcObj, float fX, float fY, float fZ, float fSize);        // 0x495080
    void AddHeatZone(class CGameShip* pcObj, float fX, float fY, float fZ, float fSize);        // 0x495190
    void AddRadiationZone(class CGameShip* pcObj, float fX, float fY, float fZ, float fSize);   // 0x4952a0
    // log text: "::AddPowerupZone"; fDensity is in percent
    void AddPowerupZone(class CGameShip* pcObj, float fX, float fY, float fZ, float fSize, char cType,
                        float fDensity);            // 0x4953b0
    // log text: "GetNearestSafeZone"
    void GetPathPos(struct SShipState* psState, float* pfX, float* pfY, float* pfZ);  // 0x4955b0

    static void FreeZones(SGameIdNode*& rpsFirst)
    {
        while (rpsFirst)
        {
            SGameIdNode* psNext = rpsFirst->m_pNext;
            if (rpsFirst)
            {
                delete rpsFirst;
                rpsFirst = NULL;
            }
            rpsFirst = psNext;
        }
    }
    static bool IsInZone(SGameIdNode* psZone, class CGameShip* pcObj)
    {
        for (; psZone; psZone = psZone->m_pNext)
            if (psZone->m_pcBox->Contains(pcObj->m_sState.m_vPos.x, pcObj->m_sState.m_vPos.y, pcObj->m_sState.m_vPos.z))
                return true;
        return false;
    }

    SGameIdNode* m_pFirst;              // +0x00 the safe zones
    SGameIdNode* m_pcRadiation;         // +0x04
    SGameIdNode* m_pcHeat;              // +0x08
    SGameIdNode* m_pcPowerUps;          // +0x0c
};

#endif
