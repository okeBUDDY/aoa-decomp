// The missile and torpedo system (0x4DD720 to 0x4DE0E0).
#ifndef MISSILESYSTEMDATA_HPP
#define MISSILESYSTEMDATA_HPP

#include "AoA_ShipSystem.hpp"
#include "DataStream.hpp"

// CMissileSystemData::m_iKind, 1 to 4
#define MISSILEKIND_START 1    // until its type is read
#define MISSILEKIND_TORPEDO 4  // flown by a CTorpedoAI

// VTABLE: AOA_2_8_0 0x59E57C CLifeLinkItem
// VTABLE: AOA_2_8_0 0x59E590 CClassLinker<CShipSystem>
class CMissileSystemData : public CShipSystem {
 public:
  CMissileSystemData();
  virtual ~CMissileSystemData();
  virtual void Reset();                                  // slot 12
  virtual void CopyFrom(CShipSystem* pcSrc, bool bAll);  // slot 17
  virtual void Write(CDataStream* pcStream);             // slot 15
  virtual void Read(CDataStream* pcStream);              // slot 16
  void SetKind(int iKind);

  // read through accessors: callers copy them with fld/fstp
  float GetCracking() const { return m_fCracking; }
  float GetDeharm() const { return m_fDeharm; }
  DWORD GetFuseRange() const { return m_dwFuseRange; }
  void SetCracking(float f) { m_fCracking = f; }
  void SetDeharm(float f) { m_fDeharm = f; }
  DWORD GetLifeTime() const { return m_dwLifeTime; }
  DWORD GetFuse() const { return m_dwFuse; }
  float GetECCM() const { return m_fECCM; }
  int GetKind() const { return m_iKind; }

  float m_fCracking;   // +0xD4 its damage (names from a log text)
  float m_fDeharm;     // +0xD8
  DWORD m_dwLifeTime;  // +0xDC ms
  // +0xE0 percent, how well the missile flies
  DWORD m_dwAccuracy;
  float m_fUnused;        // +0xE4
  DWORD m_dwMinRange;     // +0xE8 not fired at anything nearer
  DWORD m_dwFuseRange;    // +0xEC how near it has to be to go off
  DWORD m_dwUnusedTimeA;  // +0xF0
  float m_fECCM;          // +0xF4
  DWORD m_dwUnusedTimeB;  // +0xF8
  DWORD m_dwFuse;         // +0xFC what sets a torpedo off, CTorpedoAI::EFuse
  int m_iKind;            // +0x100 1 to 4, 4 is MISSILEKIND_TORPEDO
};

#endif
