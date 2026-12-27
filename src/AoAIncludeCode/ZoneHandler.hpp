// The zones of the terrain (0x494E70-0x4956E5).
// The original file name is not known.
#ifndef ZONEHANDLER_HPP
#define ZONEHANDLER_HPP

#include "AoAGame.h"
#include "GfxBox.hpp"

// One zone: a box and the object that it belongs to.
struct SZone {
  SZone() {
    m_psNext = NULL;
    m_pcBox = NULL;
    m_pcBox = new CGfxBox;
  }
  ~SZone() { SAFE_DELETE(m_pcBox); }
  // a cube around the point, fSize to each side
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
  SZone* m_psNext;           // +0x08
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

  static void FreeZones(SZone*& rpsFirst) {
    while (rpsFirst) {
      SZone* psNext = rpsFirst->m_psNext;
      SAFE_DELETE(rpsFirst);
      rpsFirst = psNext;
    }
  }
  static bool IsInZone(SZone* psZone, class CGameShip* pcObj) {
    for (; psZone; psZone = psZone->m_psNext)
      if (psZone->m_pcBox->Contains(pcObj->m_sState.m_vPos.x,
                                    pcObj->m_sState.m_vPos.y,
                                    pcObj->m_sState.m_vPos.z))
        return true;
    return false;
  }

  SZone* m_psSafe;       // +0x00 the safe zones
  SZone* m_psRadiation;  // +0x04
  SZone* m_psHeat;       // +0x08
  SZone* m_psPowerUps;   // +0x0C
};

#endif
