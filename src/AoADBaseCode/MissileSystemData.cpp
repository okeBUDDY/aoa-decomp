// The missile and torpedo system; its values are set by a kind (vtable
// 0x59E590, linked right after GunSystemData.cpp). The class and member names
// are placeholders; kind 4 gets its own table of values.
// clang-format off: the headers below need these first
#include "Str.hpp"
#include "WinTypes.hpp"
#include "LogFile.hpp"
// clang-format on
#include "MissileSystemData.hpp"
#include "AoA_ShipSystem.hpp"
#include "DataStream.hpp"

// Save block tag and version (version 1.2: the kind and the last flag
// pair arrived in minor version 2).
enum { TUNEDDATAID = 0x8137DA7A, TUNEDDATAVER = 0x00010002 };

// FUNCTION: AOA_2_8_0 0x4DD720
// ??0CMissileSystemData@@QAE@XZ
// SYNTHETIC: AOA_2_8_0 0x4DD790
// ??_GCMissileSystemData@@UAEPAXI@Z
CMissileSystemData::CMissileSystemData() {
  m_iKind = 1;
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
  if (iKind != TUNED_KIND_TORPEDO) {
    m_fCracking = 25.0f;
    m_fUnke4 = 3.0f;
    m_fECCM = 3.0f;
    m_fDeharm = 10.0f;
    m_dwLifeTime = 30000;
    m_dwAccuracy = 20;
    m_dwMinRange = 5000;
    m_dwRange = 1500;
    m_dwUnkf0 = 3000;
    m_dwUnkf8 = 0;
    m_dwFuse = 0;
  } else {
    m_dwLifeTime = 30000;
    m_fCracking = 1000.0f;
    m_fDeharm = 1000.0f;
    m_dwRange = 500;
    m_dwAccuracy = 0;
    m_fUnke4 = 0;
    m_dwMinRange = 0;
    m_dwUnkf0 = 1500;
    m_fECCM = 0;
    m_dwUnkf8 = 10000;
    m_dwFuse = 1;
  }
  m_iKind = iKind;
}

// FUNCTION: AOA_2_8_0 0x4DD8D0
// ?Write@CMissileSystemData@@UAEXPAVCDataStream@@@Z
void CMissileSystemData::Write(CDataStream* pcStream) {
  CShipSystem::Write(pcStream);
  pcStream->Write((uint32)TUNEDDATAID);
  pcStream->Write((uint32)TUNEDDATAVER);
  uint32 uMark = pcStream->BeginBlock();
  pcStream->Write(m_fCracking);
  pcStream->Write(m_fDeharm);
  pcStream->Write((uint32)m_dwLifeTime);
  pcStream->Write((uint32)m_dwAccuracy);
  pcStream->Write(m_fUnke4);
  pcStream->Write((uint32)m_dwMinRange);
  pcStream->Write((uint32)m_dwRange);
  pcStream->Write((uint32)m_dwUnkf0);
  pcStream->Write(m_fECCM);
  pcStream->Write((uint32)m_iKind);
  pcStream->Write((uint32)m_dwFuse);
  pcStream->Write((uint32)m_dwUnkf8);
  pcStream->EndBlock(uMark);
}

// FUNCTION: AOA_2_8_0 0x4DDC90
// ?Read@CMissileSystemData@@UAEXPAVCDataStream@@@Z
void CMissileSystemData::Read(CDataStream* pcStream) {
  CShipSystem::Read(pcStream);
  if (pcStream->GetReadLeft() < sizeof(uint32)) return;
  uint32 uId;
  pcStream->Read(uId);
  if (uId != TUNEDDATAID) {
    pcStream->Rewind(sizeof(uId));
    return;
  }
  uint32 uVer;
  pcStream->Read(uVer);
  if ((uVer & 0xFFFF0000) != (TUNEDDATAVER & 0xFFFF0000)) {
    pcStream->SkipBlock();
    return;
  }
  uint32 uSize;
  pcStream->Read(uSize);
  pcStream->Read(m_fCracking);
  pcStream->Read(m_fDeharm);
  pcStream->Read((uint32&)m_dwLifeTime);
  pcStream->Read((uint32&)m_dwAccuracy);
  pcStream->Read(m_fUnke4);
  pcStream->Read((uint32&)m_dwMinRange);
  pcStream->Read((uint32&)m_dwRange);
  pcStream->Read((uint32&)m_dwUnkf0);
  pcStream->Read(m_fECCM);
  if ((uVer & 0xFFFF) >= 2) {
    uint32 u;
    pcStream->Read(u);
    m_iKind = u;
    pcStream->Read(u);
    m_dwFuse = u;
    pcStream->Read((uint32&)m_dwUnkf8);
  }
}

// FUNCTION: AOA_2_8_0 0x4DE030
// ?CopyFrom@CMissileSystemData@@UAEXPAVCShipSystem@@_N@Z
void CMissileSystemData::CopyFrom(CShipSystem* pcSrc, bool bAll) {
  CShipSystem::CopyFrom(pcSrc, bAll);
  CMissileSystemData* pcTuned = (CMissileSystemData*)pcSrc;
  m_fCracking = pcTuned->m_fCracking;
  m_fDeharm = pcTuned->m_fDeharm;
  m_dwLifeTime = pcTuned->m_dwLifeTime;
  m_dwAccuracy = pcTuned->m_dwAccuracy;
  m_fUnke4 = pcTuned->m_fUnke4;
  m_dwMinRange = pcTuned->m_dwMinRange;
  m_dwRange = pcTuned->m_dwRange;
  m_dwUnkf0 = pcTuned->m_dwUnkf0;
  m_fECCM = pcTuned->m_fECCM;
  m_dwFuse = pcTuned->m_dwFuse;
  m_iKind = pcTuned->m_iKind;
  m_dwUnkf8 = pcTuned->m_dwUnkf8;
}

// The deleting destructor as called through the second base class.
// SYNTHETIC: AOA_2_8_0 0x4DE0E0
// ??_ECMissileSystemData@@WEA@AEPAXI@Z
