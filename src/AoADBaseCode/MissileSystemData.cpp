// The missile and torpedo system; its values are set by a kind (vtable
// 0x59E590, linked right after GunSystemData.cpp). A torpedo gets its own table
// of values.

// the headers below need these first
#include "LogFile.hpp"
#include "Str.hpp"
#include "WinTypes.hpp"

#include "AoA_ShipSystem.hpp"
#include "DataStream.hpp"
#include "MissileSystemData.hpp"

#define MISSILEDATA_VER_KIND 2u
// What a missile starts with, until the server or its type says otherwise.
#define MISSILE_CRACKING 25.0f
#define MISSILE_UNUSED 3.0f  // nothing in the exe shows what it is for
#define MISSILE_ECCM 3.0f
#define MISSILE_DEHARM 10.0f
#define MISSILE_LIFE_TIME 30000u  // ms
#define MISSILE_ACCURACY 20u
#define MISSILE_MIN_RANGE 5000u
#define MISSILE_FUSE_RANGE 1500u
#define MISSILE_UNUSED_TIME 3000u
// The same for a torpedo.
#define TORPEDO_CRACKING 1000.0f
#define TORPEDO_DEHARM 1000.0f
#define TORPEDO_LIFE_TIME 30000u  // ms
#define TORPEDO_FUSE_RANGE 500u
#define TORPEDO_UNUSED_TIME_A 1500u
#define TORPEDO_UNUSED_TIME_B 10000u

// Save block tag and version (version 1.2: the kind and the last flag
// pair arrived in minor version 2).
enum { MISSILEDATA_ID = 0x8137DA7Au, MISSILEDATA_VERSION = 0x00010002 };

// FUNCTION: AOA_2_8_0 0x4DD720
// ??0CMissileSystemData@@QAE@XZ
// SYNTHETIC: AOA_2_8_0 0x4DD790
// ??_GCMissileSystemData@@UAEPAXI@Z
CMissileSystemData::CMissileSystemData() {
  m_iKind = MISSILEKIND_START;
  Reset();
}

// FUNCTION: AOA_2_8_0 0x4DD7B0
// ??1CMissileSystemData@@UAE@XZ
CMissileSystemData::~CMissileSystemData() {}

// FUNCTION: AOA_2_8_0 0x4DD7D0
// ?Reset@CMissileSystemData@@UAEXXZ
void CMissileSystemData::Reset() {
  CShipSystem::Reset();
  SetKind(m_iKind);
}

// FUNCTION: AOA_2_8_0 0x4DD7F0
// ?SetKind@CMissileSystemData@@QAEXH@Z
void CMissileSystemData::SetKind(int iKind) {
  if (iKind != MISSILEKIND_TORPEDO) {
    m_fCracking = MISSILE_CRACKING;
    m_fUnused = MISSILE_UNUSED;
    m_fECCM = MISSILE_ECCM;
    m_fDeharm = MISSILE_DEHARM;
    m_dwLifeTime = MISSILE_LIFE_TIME;
    m_dwAccuracy = MISSILE_ACCURACY;
    m_dwMinRange = MISSILE_MIN_RANGE;
    m_dwFuseRange = MISSILE_FUSE_RANGE;
    m_dwUnusedTimeA = MISSILE_UNUSED_TIME;
    m_dwUnusedTimeB = 0u;
    m_dwFuse = 0u;
  } else {
    m_dwLifeTime = TORPEDO_LIFE_TIME;
    m_fCracking = TORPEDO_CRACKING;
    m_fDeharm = TORPEDO_DEHARM;
    m_dwFuseRange = TORPEDO_FUSE_RANGE;
    m_dwAccuracy = 0u;
    m_fUnused = 0.0f;
    m_dwMinRange = 0u;
    m_dwUnusedTimeA = TORPEDO_UNUSED_TIME_A;
    m_fECCM = 0.0f;
    m_dwUnusedTimeB = TORPEDO_UNUSED_TIME_B;
    m_dwFuse = 1u;  // CTorpedoAI::ceFuseDistance
  }
  m_iKind = iKind;
}

// FUNCTION: AOA_2_8_0 0x4DD8D0
// ?Write@CMissileSystemData@@UAEXPAVCDataStream@@@Z
void CMissileSystemData::Write(CDataStream* pcStream) {
  CShipSystem::Write(pcStream);
  pcStream->Write((uint32)MISSILEDATA_ID);
  pcStream->Write((uint32)MISSILEDATA_VERSION);
  uint32 uMark = pcStream->BeginBlock();
  pcStream->Write(m_fCracking);
  pcStream->Write(m_fDeharm);
  pcStream->Write((uint32)m_dwLifeTime);
  pcStream->Write((uint32)m_dwAccuracy);
  pcStream->Write(m_fUnused);
  pcStream->Write((uint32)m_dwMinRange);
  pcStream->Write((uint32)m_dwFuseRange);
  pcStream->Write((uint32)m_dwUnusedTimeA);
  pcStream->Write(m_fECCM);
  pcStream->Write((uint32)m_iKind);
  pcStream->Write((uint32)m_dwFuse);
  pcStream->Write((uint32)m_dwUnusedTimeB);
  pcStream->EndBlock(uMark);
}

// FUNCTION: AOA_2_8_0 0x4DDC90
// ?Read@CMissileSystemData@@UAEXPAVCDataStream@@@Z
void CMissileSystemData::Read(CDataStream* pcStream) {
  CShipSystem::Read(pcStream);
  if (pcStream->GetReadLeft() < sizeof(uint32)) return;
  uint32 uId;
  pcStream->Read(uId);
  if (uId != MISSILEDATA_ID) {
    pcStream->Rewind(sizeof(uId));
    return;
  }
  uint32 uVer;
  pcStream->Read(uVer);
  if (VERSION_MAJOR(uVer) != VERSION_MAJOR(MISSILEDATA_VERSION)) {
    pcStream->SkipBlock();
    return;
  }
  uint32 uSize;
  pcStream->Read(uSize);
  pcStream->Read(m_fCracking);
  pcStream->Read(m_fDeharm);
  pcStream->Read((uint32&)m_dwLifeTime);
  pcStream->Read((uint32&)m_dwAccuracy);
  pcStream->Read(m_fUnused);
  pcStream->Read((uint32&)m_dwMinRange);
  pcStream->Read((uint32&)m_dwFuseRange);
  pcStream->Read((uint32&)m_dwUnusedTimeA);
  pcStream->Read(m_fECCM);
  if (VERSION_MINOR(uVer) >= MISSILEDATA_VER_KIND) {
    uint32 uValue;
    pcStream->Read(uValue);
    m_iKind = uValue;
    pcStream->Read(uValue);
    m_dwFuse = uValue;
    pcStream->Read((uint32&)m_dwUnusedTimeB);
  }
}

// FUNCTION: AOA_2_8_0 0x4DE030
// ?CopyFrom@CMissileSystemData@@UAEXPAVCShipSystem@@_N@Z
void CMissileSystemData::CopyFrom(CShipSystem* pcSrc, bool bAll) {
  CShipSystem::CopyFrom(pcSrc, bAll);
  CMissileSystemData* pcMissile = (CMissileSystemData*)pcSrc;
  m_fCracking = pcMissile->m_fCracking;
  m_fDeharm = pcMissile->m_fDeharm;
  m_dwLifeTime = pcMissile->m_dwLifeTime;
  m_dwAccuracy = pcMissile->m_dwAccuracy;
  m_fUnused = pcMissile->m_fUnused;
  m_dwMinRange = pcMissile->m_dwMinRange;
  m_dwFuseRange = pcMissile->m_dwFuseRange;
  m_dwUnusedTimeA = pcMissile->m_dwUnusedTimeA;
  m_fECCM = pcMissile->m_fECCM;
  m_dwFuse = pcMissile->m_dwFuse;
  m_iKind = pcMissile->m_iKind;
  m_dwUnusedTimeB = pcMissile->m_dwUnusedTimeB;
}

// The deleting destructor as called through the second base class.
// SYNTHETIC: AOA_2_8_0 0x4DE0E0
// ??_ECMissileSystemData@@WEA@AEPAXI@Z
