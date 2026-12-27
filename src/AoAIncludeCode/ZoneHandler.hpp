// The zones of the terrain (0x494E70-0x4956E5).
// The original file name is not known.
#ifndef ZONEHANDLER_HPP
#define ZONEHANDLER_HPP

#include "AoAGame.h"
#include "GfxBox.hpp"

// A zone of the terrain: a box and the object that it belongs to.
struct SGameIdNode {
  SGameIdNode() {
    m_pNext = NULL;
    m_pcBox = NULL;
    m_pcBox = new CGfxBox;
  }
  ~SGameIdNode() { SAFE_DELETE(m_pcBox); }
  void SetBox(float fX, float fY, float fZ, float fSize) {
    CVector vMax;
    CVector vMin;
    vMin.x = fX - fSize;
    vMin.y = fY - fSize;
    vMin.z = fZ - fSize;
    vMax.x = fX + fSize;
    vMax.y = fY + fSize;
    vMax.z = fZ + fSize;
    m_pcBox->Set(&vMax, &vMin);  // the box puts them in order
  }

  CGfxBox* m_pcBox;          // +0x00
  class CGameShip* m_pcObj;  // +0x04
  SGameIdNode* m_pNext;      // +0x08
};

// The terrain's zones (+0xDDC80).
struct CAOAZoneHandler {
  CAOAZoneHandler();   // 0x494E70
  ~CAOAZoneHandler();  // 0x494E80
  // log text: "::ProcessZones"; which zones pcObj is in
  void ProcessZones(class CGameShip* pcObj);  // 0x494F60
  void AddSafeZone(class CGameShip* pcObj, float fX, float fY, float fZ,
                   float fSize);  // 0x495080
  void AddHeatZone(class CGameShip* pcObj, float fX, float fY, float fZ,
                   float fSize);  // 0x495190
  void AddRadiationZone(class CGameShip* pcObj, float fX, float fY, float fZ,
                        float fSize);  // 0x4952A0
  // log text: "::AddPowerupZone"; fDensity is in percent
  void AddPowerupZone(class CGameShip* pcObj, float fX, float fY, float fZ,
                      float fSize, char cType,
                      float fDensity);  // 0x4953B0
  void GetNearestSafeZone(struct SShipState* psState, float* pfX, float* pfY,
                          float* pfZ);  // 0x4955B0

  static void FreeZones(SGameIdNode*& rpsFirst) {
    while (rpsFirst) {
      SGameIdNode* psNext = rpsFirst->m_pNext;
      SAFE_DELETE(rpsFirst);
      rpsFirst = psNext;
    }
  }
  static bool IsInZone(SGameIdNode* psZone, class CGameShip* pcObj) {
    for (; psZone; psZone = psZone->m_pNext)
      if (psZone->m_pcBox->Contains(pcObj->m_sState.m_vPos.x,
                                    pcObj->m_sState.m_vPos.y,
                                    pcObj->m_sState.m_vPos.z))
        return true;
    return false;
  }

  SGameIdNode* m_pFirst;       // +0x00 the safe zones
  SGameIdNode* m_pcRadiation;  // +0x04
  SGameIdNode* m_pcHeat;       // +0x08
  SGameIdNode* m_pcPowerUps;   // +0x0C
};

#endif
