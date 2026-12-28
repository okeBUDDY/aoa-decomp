// A ship's systems and the list that holds them. __FILE__ is
// Z:\Src\AoADBaseCode\AoA_ShipSystem.cpp (0x4D247E-0x4D9F90).
#define INCLUDED_BY_SHIP_SYSTEM
// the headers below need these first
#if AOA_VERSION < AOA_2_8_2
#include "Timer.hpp"
#else
// first, since its place decides the order of two loads in Apply
#include "Random.hpp"

// their operator delete throws nothing
#if AOA_VERSION >= AOA_2_9_2
#include <set>
#else
#include <new>
#endif
#endif
#if AOA_VERSION >= AOA_2_9_2
#include <search.h>  // not used here, it only sets the number of declarations (docs/pch.md)
#endif
#include "Str.hpp"
#include "WinTypes.hpp"

#include "AoA_ShipSystem.hpp"
#include "Timer.hpp"
#pragma hdrstop
#include "AOAStationDlg.h"
#include "GfxObj.hpp"
#include "GunSystemData.hpp"
#include "MissileSystemData.hpp"
#include "Random.hpp"
#include "ShipSysView.hpp"
#include "ShipSystemsView.hpp"

#define HIT_ROLLS 16  // s_acHitRows: the random numbers for a hit
// Ran1() stays below 1, so the last row is never drawn
#define LAST_HIT_ROLL 15.0f
#define HIT_ROWS 5
#define HIT_PLACES 5
#define BAD_HIT_ROW 10
// The saved configurations before SYSTEMCONFIG_VERSION, named after what each
// one added or dropped.
#define SYSTEMCONFIG_VER_FIRST 0x333C0001u
#define SYSTEMCONFIG_VER_SIZE 0x333C0002u
#define SYSTEMCONFIG_VER_GUN_GROUP 0x333C0003u
#define SYSTEMCONFIG_VER_NO_IDS 0x333C0004u
// The versions of a saved system: before SHIPSYSDATAVER a plain number, since
// then minor versions.
#define OLD_SYSTEM_VER_RECORD 2u      // with a whole database record
#define OLD_SYSTEM_VER_DEFINITION 3u  // with the definition
#define SYSTEM_VER_FIRST 1u
#define SYSTEM_VER_ID 2u  // the system's id behind the rest
#define SAVED_RECORD_SIZE 300
#define MANAGER_VER_FIRST 1u
#define WEAPONCONFIG_VER_NAMES 1u  // finds the guns by their names
#define WEAPONCONFIG_VER_TYPES 2u  // by type, id and name
#define UNUSED_FLAGS 0xFu
#define SYSTEMS_TICK_TIME 5000.0f  // ms between two ticks of the systems
#define POWER_TICK_TIME 30.0f      // ms between two ticks of the power
// a full shield with it lets nothing through
#define FULL_SHIELD_ENERGY 1000.0f
// what is left of a shield after a stronger detune
#define BROKEN_SHIELD_LEVEL 0.1f
// a shield below so many times the damage lets some of it through
#define BLEED_SHIELD_FACTOR 2.5f
#define BLEED_PART 0.05f  // how much of what the shield lacks may come through
#line 96 "Z:\\Src\\AoADBaseCode\\AoA_ShipSystem.cpp"
#if AOA_VERSION >= AOA_2_8_2
#line 96 "D:\\dv\\aoa\\Src\\AoADBaseCode\\AoA_ShipSystem.cpp"
#endif
#if AOA_VERSION >= AOA_2_9_2
#line 95 "C:\\dv\\aoa\\Src\\AoADBaseCode\\AoA_ShipSystem.cpp"
#endif

// SYNTHETIC: AOA_2_8_0 0x4D19A0
// $E
// GLOBAL: AOA_2_8_0 0x5E4268
CTimer g_cTimer;

extern CRandom* g_pcRandom;  // 0x5E34EC

// GLOBAL: AOA_2_8_0 0x5DA444
static DWORD s_dwNextSystemId = 1u;

// What a hit inside the ship damages: the row of a random number from 0 to
// 15, then per row the hits each place takes and the place in SMainSystems.
// GLOBAL: AOA_2_8_0 0x5DA448
static signed char s_acHitRows[HIT_ROLLS] = {0, 0, 0, 0, 0, 1, 1, 1,
                                             1, 2, 2, 2, 3, 3, 4, BAD_HIT_ROW};
// GLOBAL: AOA_2_8_0 0x5DA458
static int s_aiHits[HIT_ROWS][HIT_PLACES] = {{3, 3, 1, 1, 1},
                                             {1, 3, 1, 1, 1},
                                             {3, 1, 1, 1, 1},
                                             {3, 1, 1, 1, 1},
                                             {1, 1, 2, 1, 1}};
// GLOBAL: AOA_2_8_0 0x5DA4BC
static int s_aiHitSystems[HIT_ROWS][HIT_PLACES] = {
    {SMainSystems::ceMainHull, SMainSystems::ceMainHull,
     SMainSystems::ceMainMissiles, SMainSystems::ceMainEngine,
     SMainSystems::ceMainGun},
    {SMainSystems::ceMainMissiles, SMainSystems::ceMainHull,
     SMainSystems::ceMainECM, SMainSystems::ceMainGun,
     SMainSystems::ceMainEngine},
    {SMainSystems::ceMainHull, SMainSystems::ceMainMissiles,
     SMainSystems::ceMainGun, SMainSystems::ceMainCommunication,
     SMainSystems::ceMainPowerPlant},
    {SMainSystems::ceMainHull, SMainSystems::ceMainGun,
     SMainSystems::ceMainEngine, SMainSystems::ceMainHull,
     SMainSystems::ceMainECM},
    {SMainSystems::ceMainHull, SMainSystems::ceMainScanner,
     SMainSystems::ceMainPowerPlant, SMainSystems::ceMainECM,
     SMainSystems::ceMainCommunication}};

// FUNCTION: AOA_2_8_0 0x4D19B0
// ??0CSystemConfig@@QAE@XZ
CSystemConfig::CSystemConfig() {
  m_iGunGroup = 0;
  m_uId = (unsigned int)-1;
}

// FUNCTION: AOA_2_8_0 0x4D19E0
// ?Save@CSystemConfig@@QAEXAAV?$CPtrDataList@VCShipSystem@@@@@Z
void CSystemConfig::Save(CPtrDataList<CShipSystem>& rcSystems) {
  m_cEntries.SetSize(rcSystems.GetCount());
  unsigned int i = 0u;
  for (CPtrDNode<CShipSystem>* pcNode = rcSystems.m_pcFirstNode; pcNode;
       pcNode = pcNode->m_pcNext) {
    CShipSystem* pcSystem = pcNode->m_pcItem;
    if (!pcSystem->m_cName.IsEmpty()) {
      m_cEntries[i].m_cName = pcSystem->m_cName;
      m_cEntries[i].m_iType = pcSystem->m_iType;
      if (pcSystem->IsGunSystem())
        m_cEntries[i].m_iGrade =
            (signed char)((CGunSystemData*)pcSystem)->m_iGrade;
      else
        m_cEntries[i].m_iGrade = 0;
      m_cEntries[i].m_uId = pcSystem->m_dwId;
      m_cEntries[i].m_fBaseCharge = pcSystem->GetBaseCharge();
      m_cEntries[i].m_fDesiredCharge = pcSystem->GetDesiredCharge();
      i++;
    }
  }
}

// FUNCTION: AOA_2_8_0 0x4D1AA0
// ?Apply@CSystemConfig@@QAEXAAV?$CPtrDataList@VCShipSystem@@@@@Z
void CSystemConfig::Apply(CPtrDataList<CShipSystem>& rcSystems) {
  CPtrDNode<CShipSystem>* pcLast = NULL;
  for (unsigned int i = 0u; i < m_cEntries.GetCount(); i++) {
    CPtrDNode<CShipSystem>* pcFound = NULL;
    if (m_cEntries[i].m_cName.IsEmpty()) continue;
    CPtrDNode<CShipSystem>* pcNode;
    pcNode = pcLast ? pcLast : rcSystems.GetFirstNode();
    int iFound = 0;
    for (; pcNode; pcNode = pcNode->m_pcNext) {
      if (pcNode->m_pcItem->m_cName == m_cEntries[i].m_cName) {
        iFound++;
        pcFound = pcNode;
      }
    }
    if (!pcFound || iFound > 1) {
      for (pcNode = pcLast ? pcLast : rcSystems.GetFirstNode(); pcNode;
           pcNode = pcNode->m_pcNext) {
        CShipSystem* pcSystem = pcNode->m_pcItem;
        if (pcSystem->m_iType == m_cEntries[i].m_iType &&
            pcSystem->m_dwId == m_cEntries[i].m_uId)
          pcFound = pcNode;
      }
    }
    if (!pcFound) {
      for (pcNode = pcLast ? pcLast : rcSystems.GetFirstNode(); pcNode;
           pcNode = pcNode->m_pcNext) {
        if (pcNode->m_pcItem->m_iType == m_cEntries[i].m_iType)
          pcFound = pcNode;
      }
      if (!pcFound) return;
    }
    if (pcLast != pcFound) {
      if (!pcLast)
        pcFound->MoveBefore(rcSystems.m_pcFirstNode);
      else
        pcFound->MoveAfter(pcLast);
      pcLast = pcFound;
    }
    CShipSystem* pcSystem = pcFound->m_pcItem;
    pcSystem->SetBaseCharge(m_cEntries[i].m_fBaseCharge);
    pcSystem->SetDesiredCharge(m_cEntries[i].m_fDesiredCharge);
  }
}

// FUNCTION: AOA_2_8_0 0x4D1EF0
// ?Write@CSystemConfig@@QAEXAAVCDataStream@@@Z
void CSystemConfig::Write(CDataStream& rcStream) {
  rcStream.Write((uint32)SYSTEMCONFIGID);
  rcStream.Write((uint32)SYSTEMCONFIG_VERSION);
  uint32 uBlock = rcStream.BeginBlock();
  rcStream.Write(m_cEntries.GetCount());
  for (unsigned int i = 0u; i < m_cEntries.GetCount(); i++) {
    SSystemConfigEntry& rsEntry = m_cEntries[i];
    rcStream.Write(rsEntry.m_cName);
    rcStream.Write((uint32)rsEntry.m_iType);
    rcStream.Write((uint32)rsEntry.m_iGrade);
    rcStream.Write((uint32)rsEntry.m_uId);
    rcStream.Write(rsEntry.m_fBaseCharge);
    rcStream.Write(rsEntry.m_fDesiredCharge);
  }
  rcStream.Write((uint32)m_iGunGroup);
  rcStream.EndBlock(uBlock);
}

// FUNCTION: AOA_2_8_0 0x4D2280
// ?EndBlock@CDataStream@@QAEII@Z
// (inline in DataStream.hpp)

// FUNCTION: AOA_2_8_0 0x4D23F0
// ?Read@CSystemConfig@@QAEXAAVCDataStream@@@Z
void CSystemConfig::Read(CDataStream& rcStream) {
  uint32 uID;
  rcStream.Read(uID);
#line LINE_IN(242, 242, 252)
  AOA_ASSERT(uID == SYSTEMCONFIGID);
  uint32 uVer;
  rcStream.Read(uVer);
  if (uVer < SYSTEMCONFIG_VERSION) {
    ReadOld(rcStream, uVer);
    return;
  }
  uint32 uSize;
  rcStream.Read(uSize);
  uint32 uCount;
  rcStream.Read(uCount);
  m_cEntries.Set(uCount, NULL);
  for (uint32 i = 0u; i < uCount; i++) {
    SSystemConfigEntry* psEntry = &m_cEntries[i];
    psEntry->m_cName.Read(rcStream);
    uint32 uValue;
    rcStream.Read(uValue);
    psEntry->m_iType = uValue;
    rcStream.Read(uValue);
    psEntry->m_iGrade = uValue;
    rcStream.Read(psEntry->m_uId);
    rcStream.Read(psEntry->m_fBaseCharge);
    rcStream.Read(psEntry->m_fDesiredCharge);
  }
  rcStream.Read((uint32&)m_iGunGroup);
}

// FUNCTION: AOA_2_8_0 0x4D2760
// ?ReadOld@CSystemConfig@@QAEXAAVCDataStream@@I@Z
void CSystemConfig::ReadOld(CDataStream& rcStream, uint32 uVer) {
  // All old versions hold the same entries; later ones have a size in front and
  // the gun group behind, the last one no more ids
  if (uVer == SYSTEMCONFIG_VER_FIRST) {
    uint32 uCount;
    rcStream.Read(uCount);
    m_cEntries.Set(uCount, NULL);
    for (uint32 i = 0u; i < uCount; i++) {
      SSystemConfigEntry* psEntry = &m_cEntries[i];
      psEntry->m_cName.Read(rcStream);
      rcStream.Read(psEntry->m_fBaseCharge);
      rcStream.Read(psEntry->m_fDesiredCharge);
      uint32 uId;
      rcStream.Read(uId);
    }
  } else if (uVer == SYSTEMCONFIG_VER_SIZE) {
    uint32 uSize;
    rcStream.Read(uSize);
    uint32 uCount;
    rcStream.Read(uCount);
    m_cEntries.Set(uCount, NULL);
    for (uint32 i = 0u; i < uCount; i++) {
      SSystemConfigEntry* psEntry = &m_cEntries[i];
      psEntry->m_cName.Read(rcStream);
      rcStream.Read(psEntry->m_fBaseCharge);
      rcStream.Read(psEntry->m_fDesiredCharge);
      uint32 uId;
      rcStream.Read(uId);
    }
  } else if (uVer == SYSTEMCONFIG_VER_GUN_GROUP) {
    uint32 uSize;
    rcStream.Read(uSize);
    uint32 uCount;
    rcStream.Read(uCount);
    m_cEntries.Set(uCount, NULL);
    for (uint32 i = 0u; i < uCount; i++) {
      SSystemConfigEntry* psEntry = &m_cEntries[i];
      psEntry->m_cName.Read(rcStream);
      rcStream.Read(psEntry->m_fBaseCharge);
      rcStream.Read(psEntry->m_fDesiredCharge);
      uint32 uId;
      rcStream.Read(uId);
    }
    rcStream.Read((uint32&)m_iGunGroup);
  } else if (uVer == SYSTEMCONFIG_VER_NO_IDS) {
    uint32 uSize;
    rcStream.Read(uSize);
    uint32 uCount;
    rcStream.Read(uCount);
    m_cEntries.Set(uCount, NULL);
    for (uint32 i = 0u; i < uCount; i++) {
      SSystemConfigEntry* psEntry = &m_cEntries[i];
      psEntry->m_cName.Read(rcStream);
      rcStream.Read(psEntry->m_fBaseCharge);
      rcStream.Read(psEntry->m_fDesiredCharge);
    }
    rcStream.Read((uint32&)m_iGunGroup);
  }
}

// TEMPLATE: AOA_2_8_0 0x422470
// ?IsUsed@?$CIndexList@V?$CPtrDataList@VCShipSystem@@@@@@QAE_NI@Z
// TEMPLATE: AOA_2_8_0 0x422490
// ?GetNodeAt@?$CPtrDataList@VCShipSystem@@@@QAEPAV?$CPtrDNode@VCShipSystem@@@@I@Z
// TEMPLATE: AOA_2_8_0 0x4D1970
// ?GetViewCount@?$CClassLinker@VCShipSystem@@@@UAEIXZ
// FUNCTION: AOA_2_8_0 0x4D2CA0
// ??0CShipSystem@@QAE@XZ
// SYNTHETIC: AOA_2_8_0 0x4D2DC0
// ??_GCShipSystem@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x4D2DE0
// ??1CLifeLinkItem@@UAE@XZ
// FUNCTION: AOA_2_8_0 0x443700
// ?Unlink@CLifeLinker@@QAEXPAV1@_N@Z
// FUNCTION: AOA_2_8_0 0x4D4F80
// ?Notify@CLifeLinker@@QAEHKKK@Z
// SYNTHETIC: AOA_2_8_0 0x4D2F00
// ??_GCLifeLinkItem@@UAEPAXI@Z
// SYNTHETIC: AOA_2_8_0 0x4D63E0
// ??_GCShieldSystemData@@UAEPAXI@Z
// SYNTHETIC: AOA_2_8_0 0x4D6B10
// ??_GCScannerSystemData@@UAEPAXI@Z
// TEMPLATE: AOA_2_8_0 0x4DAE80
// ?RebuildIndex@?$CClassLinker@VCShipSystem@@@@QAEXXZ
// TEMPLATE: AOA_2_8_0 0x4DA850
// ??1?$CClassLinker@VCShipSystem@@@@UAE@XZ
// VTABLE: AOA_2_8_0 0x59E004
// class CClassLinker<CShipSystem>
// TEMPLATE: AOA_2_8_0 0x4B4C60
// ?RemoveView@?$CClassLinker@VCShipSystem@@@@UAEXPAV?$CLinkedView@VCShipSystem@@@@@Z
// TEMPLATE: AOA_2_8_0 0x4B4E10
// ?GetViewData@?$CClassLinker@VCShipSystem@@@@UAEKH@Z
// TEMPLATE: AOA_2_8_0 0x4B5190
// ?UpdateView@?$CClassLinker@VCShipSystem@@@@UAEXPAV?$CLinkedView@VCShipSystem@@@@HH@Z
// SYNTHETIC: AOA_2_8_0 0x4DAE20
// ??_G?$CClassLinker@VCShipSystem@@@@UAEPAXI@Z
// TEMPLATE: AOA_2_8_0 0x4DAEC0
// ?Add@?$CPtrDataList@VCShipSystem@@@@QAEPAV?$CPtrDNode@VCShipSystem@@@@PAVCShipSystem@@ABK_N@Z
// FUNCTION: AOA_2_8_0 0x4D9D10
// ?SetLinkData@CLifeLinker@@QAEXPAV1@K@Z
// TEMPLATE: AOA_2_8_0 0x4DACC0
// ?MoveBefore@?$CPtrDNode@VCShipSystem@@@@QAEXPAV1@@Z
// SYNTHETIC: AOA_2_8_0 0x4DAE40
// ??_G?$CClassLinker@VCShipSystemManager@@@@UAEPAXI@Z
// VTABLE: AOA_2_8_0 0x59E070
// class CClassLinker<CShipSystemManager>
// TEMPLATE: AOA_2_8_0 0x4DAA30
// ??1?$CClassLinker@VCShipSystemManager@@@@UAE@XZ
// SYNTHETIC: AOA_2_8_0 0x4DAE60
// ??_G?$CMultiConfig@VCSystemConfig@@I@@UAEPAXI@Z
// VTABLE: AOA_2_8_0 0x59E060
// class CMultiConfig<CSystemConfig, unsigned int>
// TEMPLATE: AOA_2_8_0 0x4DAC10
// ??1?$CMultiConfig@VCSystemConfig@@I@@UAE@XZ
// TEMPLATE: AOA_2_8_0 0x4DB1F0
// ?Remove@?$CVarArray@USSystemConfigEntry@@@@QAEXJJ@Z
// TEMPLATE: AOA_2_8_0 0x4DB330
// ?Add@?$CVarArray@USSystemConfigEntry@@@@QAEIIPBUSSystemConfigEntry@@@Z
// FUNCTION: AOA_2_8_0 0x4DB560
// ??0SSystemConfigEntry@@QAE@XZ
// TEMPLATE: AOA_2_8_0 0x4DB580
// TEMPLATE: AOA_2_9_2 0x4D9BD0
// ??1?$CIndexList@V?$CPtrDataList@VCShipSystem@@@@@@QAE@XZ
// TEMPLATE: AOA_2_8_0 0x4DB6D0
// TEMPLATE: AOA_2_9_2 0x4D9D30
// ?MakeAt@?$CIndexList@V?$CPtrDataList@VCShipSystem@@@@@@QAEPAV?$CPtrDataList@VCShipSystem@@@@I@Z
// TEMPLATE: AOA_2_8_0 0x4DB820
// ?DeleteAll@?$CIndexList@V?$CPtrDataList@VCShipSystem@@@@@@QAEXXZ
// FUNCTION: AOA_2_8_0 0x4D8E90
// ?IsInGroup@CGunSystemData@@QAE_NH@Z
// SYNTHETIC: AOA_2_8_0 0x4D49F0
// ??_GCShipSystemManager@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x4D9720
// ??1CGunSystemData@@UAE@XZ
CShipSystem::CShipSystem() : m_dwSystemId(s_dwNextSystemId++) {
  Init();
  m_dwId = m_dwSystemId;
}

// FUNCTION: AOA_2_8_0 0x4D2F20
// ?IsGunSystem@CShipSystem@@UAE_NXZ
bool CShipSystem::IsGunSystem() { return m_iType == ceSystemGun; }

// FUNCTION: AOA_2_8_0 0x4D2F30
// ??1CShipSystem@@UAE@XZ
CShipSystem::~CShipSystem() {}

// FUNCTION: AOA_2_8_0 0x4D30B0
// ?CopyFrom@CShipSystem@@UAEXPAV1@_N@Z
void CShipSystem::CopyFrom(CShipSystem* pcSrc, bool bAll) {
  m_cName = pcSrc->m_cName;
  m_cModel = pcSrc->m_cModel;
  m_dwUnusedFlags = pcSrc->m_dwUnusedFlags;
  m_dwSize = pcSrc->m_dwSize;
  m_dwRoom = pcSrc->m_dwRoom;
  m_bCustom = pcSrc->m_bCustom;
  if (bAll) m_dwId = pcSrc->m_dwId;
  SShipSystemDef cDef;
  pcSrc->GetDefinition(&cDef);
  SetDefinition(&cDef);
  if (bAll) {
    m_sItem.m_cName = pcSrc->m_sItem.m_cName;
    m_sItem.m_dwType = pcSrc->m_sItem.m_dwType;
  }
}

// FUNCTION: AOA_2_8_0 0x4D3180
// ?Reset@CShipSystem@@UAEXXZ
void CShipSystem::Reset() {
  m_iType = ceSystemNone;
  m_fPowerAppliedThisTick = 0;
  m_fMax = 0;
  m_fLevel = 0;
  m_fMaxCharge = 0;
  m_fCurrentCharge = 0;
  m_fMaxChargePerSec = 0;
  m_fMaxThisTick = 0;
  m_fMinChargeRequired = 0;
  m_bEnabled = false;
  m_fDesiredCharge = 0;
  m_fBaseCharge = 0;
  m_cModel.Empty();
  m_dwUnusedFlags = UNUSED_FLAGS;
  m_dwSize = 0u;
  m_dwRoom = 0u;
  m_bCustom = true;
  m_bRepair = false;
  m_bAutoRepair = false;
  m_bGetsRepair = false;
  m_bInHeatZone = false;
  m_bInRadiationZone = false;
}

// FUNCTION: AOA_2_8_0 0x4D3210
// ?SetEnabled@CShipSystem@@UAEX_N@Z
INLINE_FROM_2_8_2 void CShipSystem::SetEnabled(bool bEnabled) {
  m_bEnabled = bEnabled;
}

// The block of one system: id, version, size, then what Write puts there.
enum { SHIPSYSTEMDATA_ID = 0x55DA7A01, SHIPSYSDATAVER = 0x40002 };

// The block of all systems (Read), and that of the gun groups
// (WriteWeaponConfig). The first name is the original's (assert text).
enum {
  SYSTEM_MANAGER_DATA_ID = 0x55867001,
  SYSTEM_MANAGER_DATA_OLD = 0x5D39,  // the id of version 1
  SYSTEM_MANAGER_DATA_VER = 2,
  WEAPONCONFIGID = 0x739C0000,
  WEAPONCONFIGVER = 0x10002
};

// FUNCTION: AOA_2_8_0 0x4D3220
// ?Write@CShipSystem@@UAEXPAVCDataStream@@@Z
void CShipSystem::Write(CDataStream* pcStream) {
  pcStream->Write((uint32)SHIPSYSTEMDATA_ID);
  pcStream->Write((uint32)SHIPSYSDATAVER);
  uint32 uMark = pcStream->BeginBlock();
  pcStream->Write(m_cName);
  SShipSystemDef sDef;
  GetDefinition(&sDef);
  pcStream->WriteData(&sDef, sizeof(sDef));
  pcStream->Write(m_sItem.m_cName);
  pcStream->Write((uint32)m_sItem.m_dwType);
  pcStream->Write((uint32)m_bCustom);
  pcStream->Write(m_cModel);
  pcStream->Write((uint32)m_dwUnusedFlags);
  pcStream->Write((uint32)m_dwSize);
  pcStream->Write((uint32)m_dwRoom);
  pcStream->Write((uint32)m_dwId);
  pcStream->EndBlock(uMark);
}

// FUNCTION: AOA_2_8_0 0x4D35B0
// ?Read@CShipSystem@@UAEXPAVCDataStream@@@Z
void CShipSystem::Read(CDataStream* pcStream) {
  uint32 uID;
  pcStream->Read(uID);
#line LINE_IN(486, 486, 496)
  AOA_ASSERT(uID == SHIPSYSTEMDATA_ID);
  uint32 uVer;
  pcStream->Read(uVer);
  uint32 uSize;
  pcStream->Read(uSize);
  if (VERSION_MAJOR(uVer) != VERSION_MAJOR(SHIPSYSDATAVER)) {
    if (!ReadOldBlock(pcStream, uVer)) pcStream->Skip(uSize);
    return;
  }
  uVer = VERSION_MINOR(uVer);
  if (uVer >= SYSTEM_VER_FIRST) {
    m_cName.Read(*pcStream);
    SShipSystemDef sProperties;
    pcStream->ReadData(&sProperties, sizeof(sProperties));
    if (sProperties.eSystemType == ceSystemCannon ||
        sProperties.eSystemType == ceSystemOtherGun ||
        sProperties.eSystemType == ceSystemTurret)
      sProperties.eSystemType = ceSystemGun;
#line LINE_IN(514, 514, 524)
    AOA_ASSERT(sProperties.eSystemType != ceDepricated16);
    SetDefinition(&sProperties);
    pcStream->Read(m_sItem.m_cName);
    uint32 uItemType;
    pcStream->Read(uItemType);
    m_sItem.m_dwType = uItemType;
    uint32 uValue;
    pcStream->Read(uValue);
    m_bCustom = uValue != 0u;
    pcStream->Read(m_cModel);
    pcStream->Read(uValue);
    m_dwUnusedFlags = uValue;
    pcStream->Read((uint32&)m_dwSize);
    pcStream->Read((uint32&)m_dwRoom);
  }
  if (uVer >= SYSTEM_VER_ID) pcStream->Read((uint32&)m_dwId);
}

// FUNCTION: AOA_2_8_0 0x4D39F0
// ?ReadOldBlock@CShipSystem@@QAE_NPAVCDataStream@@I@Z
// The body of a version 2 or 3 system block: version 3 saved the definition,
// version 2 a whole 300-byte database record.
bool CShipSystem::ReadOldBlock(CDataStream* pcStream, uint32 uVer) {
  if (uVer == OLD_SYSTEM_VER_DEFINITION) {
    m_cName.Read(*pcStream);
    SShipSystemDef sDef;
    pcStream->ReadData(&sDef, sizeof(sDef));
    SetDefinition(&sDef);
    pcStream->Read(m_sItem.m_cName);
    uint32 uItemType;
    pcStream->Read(uItemType);
    m_sItem.m_dwType = uItemType;
    return true;
  } else if (uVer == OLD_SYSTEM_VER_RECORD) {
    m_cName.Read(*pcStream);
    BYTE abRec[SAVED_RECORD_SIZE];
    pcStream->ReadData(abRec, sizeof(abRec));
    Load((const SShipSystemRec*)abRec);
    pcStream->Read(m_sItem.m_cName);
    uint32 uItemType;
    pcStream->Read(uItemType);
    m_sItem.m_dwType = uItemType;
    return true;
  }
  return false;
}

// FUNCTION: AOA_2_8_0 0x4D3CA0
// ?AddTypeName@CShipSystem@@QAEXAAVCStr@@_N@Z
void CShipSystem::AddTypeName(CStr& rcName, bool bShort) {
  switch (m_iType) {
    case ceSystemPowerPlant:
      if (bShort)
        rcName.Format("%sPower", rcName.Str());
      else
        rcName.Format("%sPower Plant", rcName.Str());
      break;
    case ceSystemEngine:
      rcName.Format("%sEngine", rcName.Str());
      break;
    case ceSystemHyperDrive:
      if (bShort)
        rcName.Format("%sHypDrv", rcName.Str());
      else
        rcName.Format("%sHyper Drive", rcName.Str());
      break;
    case ceSystemInternalFuel:
      if (bShort)
        rcName.Format("%sIntFuel", rcName.Str());
      else
        rcName.Format("%sInternal Fuel Tank", rcName.Str());
      break;
    case ceSystemShield:
      rcName.Format("%sShield", rcName.Str());
      break;
    case ceSystemShieldGenerator:
      if (bShort)
        rcName.Format("%sShlGen", rcName.Str());
      else
        rcName.Format("%sShield Generator", rcName.Str());
      break;
    case ceSystemHull:
      rcName.Format("%sHull", rcName.Str());
      break;
    case ceSystemInternalHull:
      if (bShort)
        rcName.Format("%sI-Hull", rcName.Str());
      else
        rcName.Format("%sInternal Hull", rcName.Str());
      break;
    case ceSystemScanner:
      if (bShort)
        rcName.Format("%sECCM", rcName.Str());
      else
        rcName.Format("%sScanner", rcName.Str());
      break;
    case ceSystemECM:
      rcName.Format("%sECM", rcName.Str());
      break;
    case ceSystemCommunication:
      if (bShort)
        rcName.Format("%sComm", rcName.Str());
      else
        rcName.Format("%sCommunication", rcName.Str());
      break;
    case ceSystemCargo:
      rcName.Format("%sCargo", rcName.Str());
      break;
    case ceSystemHangar:
      rcName.Format("%sHangar", rcName.Str());
      break;
    case ceSystemGun:
      ((CGunSystemData*)this)->AddGradeName(rcName);
      break;
    case ceSystemMissile:
      rcName.Format("%sMissle", rcName.Str());
      break;
    case ceSystemExternalPod:
      if (bShort)
        rcName.Format("%sExtPod", rcName.Str());
      else
        rcName.Format("%sExternal Pod", rcName.Str());
      break;
    case ceSystemExternalFuel:
      if (bShort)
        rcName.Format("%sExtFuel", rcName.Str());
      else
        rcName.Format("%sExternal Fuel Tank", rcName.Str());
      break;
    case ceSystemRackMount:
      if (bShort)
        rcName.Format("%sRack", rcName.Str());
      else
        rcName.Format("%sRack Mount", rcName.Str());
      break;
    case ceSystemMissileLauncher:
      if (bShort)
        rcName.Format("%sMisl", rcName.Str());
      else
        rcName.Format("%sMissile Launcher", rcName.Str());
      break;
    case ceSystemGravDrive:
      if (bShort)
        rcName.Format("%sGDrv", rcName.Str());
      else
        rcName.Format("%sGrav Drive", rcName.Str());
      break;
    case ceSystemIDrive:
      if (bShort)
        rcName.Format("%sIDrv", rcName.Str());
      else
        rcName.Format("%sI Drive", rcName.Str());
      break;
    case ceSystemEWCenter:
      if (bShort)
        rcName.Format("%sEWc", rcName.Str());
      else
        rcName.Format("%sEW Center", rcName.Str());
      break;
    case ceSystemBridge:
      if (bShort)
        rcName.Format("%sBrdg", rcName.Str());
      else
        rcName.Format("%sBridge", rcName.Str());
      break;
    case ceSystemFlagBridge:
      if (bShort)
        rcName.Format("%sFBrdg", rcName.Str());
      else
        rcName.Format("%sFlag Bridge", rcName.Str());
      break;
    case ceSystemAuxCon:
      if (bShort)
        rcName.Format("%sACon", rcName.Str());
      else
        rcName.Format("%sAux Con", rcName.Str());
      break;
    case ceSystemReactor:
      if (bShort)
        rcName.Format("%sReac", rcName.Str());
      else
        rcName.Format("%sReactor", rcName.Str());
      break;
    case ceSystemNone:
      rcName.Format("%s.none.", rcName.Str());
      break;
    default:
      rcName.Format("%s.xxx.", rcName.Str());
      break;
  }
}

// GUESS: not in the exe, the linker dropped it. Known from: "bLinkFound", the
// assert of SetLinkData, stands between "%sPower" and "pcSystem". Made up: the
// rest.
void SetSystemLink(CLifeLinker* pcItem, CShipSystem* pcSystem, DWORD dwData) {
  pcItem->SetLinkData(pcSystem, dwData);
}

// FUNCTION: AOA_2_8_0 0x4D4340
// ?SetDefinition@CShipSystem@@UAEXPBUSShipSystemDef@@@Z
void CShipSystem::SetDefinition(const SShipSystemDef* pcDef) {
  m_fMax = pcDef->m_fMax;
  m_fMaxCharge = pcDef->m_fMaxCharge;
  SetDesiredCharge(pcDef->m_fDesiredCharge);
  m_fBaseCharge = pcDef->m_fBaseCharge;
  m_fMaxChargePerSec = pcDef->m_fMaxChargePerSec;
  m_fMinChargeRequired = pcDef->m_fMinChargeRequired;
  m_iType = pcDef->eSystemType;
  m_fLevel = m_fMax;
}

// FUNCTION: AOA_2_8_0 0x4D4380
// ?Load@CShipSystem@@UAEXPBUSShipSystemRec@@@Z
void CShipSystem::Load(const SShipSystemRec* pcRec) {
  m_fMax = pcRec->m_fMax;
  m_fMaxCharge = pcRec->m_fMaxCharge;
  SetDesiredCharge(pcRec->m_fDesiredCharge);
  m_fBaseCharge = pcRec->m_fBaseCharge;
  m_fMaxChargePerSec = pcRec->m_fMaxChargePerSec;
  m_fMinChargeRequired = pcRec->m_fMinChargeRequired;
  m_iType = pcRec->m_iType;
  m_fLevel = m_fMax;
  if (IsGunSystem())
    ((CGunSystemData*)this)->LoadGuns((const SGunSystemRec*)pcRec->m_abGuns);
}

// FUNCTION: AOA_2_8_0 0x4D43E0
// ?GetDefinition@CShipSystem@@UAEXPAUSShipSystemDef@@@Z
void CShipSystem::GetDefinition(SShipSystemDef* pcDef) {
  memset(pcDef, 0, sizeof(SShipSystemDef));
  pcDef->m_fMax = m_fMax;
  pcDef->m_fMaxCharge = m_fMaxCharge;
  pcDef->m_fDesiredCharge = m_fDesiredCharge;
  pcDef->m_fBaseCharge = m_fBaseCharge;
  pcDef->m_fMaxChargePerSec = m_fMaxChargePerSec;
  pcDef->m_fMinChargeRequired = m_fMinChargeRequired;
  pcDef->eSystemType = m_iType;
}

// FUNCTION: AOA_2_8_0 0x4D4430
// ?GetState@CShipSystem@@QAEXPAUSShipSystemState@@@Z
void CShipSystem::GetState(SShipSystemState* pcState) {
  pcState->m_fMax = m_fMax;
  pcState->m_fMaxCharge = m_fMaxCharge;
  pcState->m_fDesiredCharge = GetDesiredCharge();
  pcState->m_fBaseCharge = m_fBaseCharge;
  pcState->m_fMaxChargePerSec = m_fMaxChargePerSec;
  pcState->m_fMinChargeRequired = m_fMinChargeRequired;
  pcState->m_fCurrentCharge = m_fCurrentCharge;
  pcState->m_fLevel = m_fLevel;
  pcState->m_fPowerAppliedThisTick = m_fPowerAppliedThisTick;
  pcState->m_fMaxThisTick = m_fMaxThisTick;
  pcState->m_bEnabled = m_bEnabled;
}

// FUNCTION: AOA_2_8_0 0x4D4490
// ?Drain@CShipSystem@@UAEXMPAM0@Z
void CShipSystem::Drain(float fTime, float* pfUsed, float* pfWanted) {
  if (!m_bEnabled) {
    *pfUsed = 0.0f;
    *pfWanted = 0.0f;
    return;
  }
  m_fPowerAppliedThisTick = fTime * m_fMinChargeRequired;
  *pfUsed = fTime * m_fBaseCharge;
  *pfWanted = 0.0f;
}

// FUNCTION: AOA_2_8_0 0x4D44E0
// ?Charge@CShipSystem@@UAEMM@Z
float CShipSystem::Charge(float fAvail) {
  if (!m_bEnabled) return 0.0f;
  float fRoom = m_fMaxThisTick - m_fPowerAppliedThisTick;
  float fAmount = fRoom * CHARGE_PART;
  float fMin = m_fMaxCharge * CHARGE_LEAST;
  if (fAmount < fMin) fAmount = fMin;
  if (fAmount > fAvail) fAmount = fAvail;
  if (fAmount > fRoom) fAmount = fRoom;
  m_fCurrentCharge += fAmount;
  m_fPowerAppliedThisTick += fAmount;
  return fAmount;
}

// FUNCTION: AOA_2_8_0 0x4D4580
// ?Tick@CShipSystem@@UAEXM@Z
void CShipSystem::Tick(float) { NotifyViews(SYSVIEW_STATE, 0); }

// FUNCTION: AOA_2_8_0 0x4D46F0
// ?UpdateView@CShipSystem@@UAEXPAV?$CLinkedView@VCShipSystem@@@@HH@Z
void CShipSystem::UpdateView(CLinkedView<CShipSystem>* pcGenView, int iWhat,
                             int) {
#line LINE_IN(1014, 1014, 1024)
  AOA_ASSERT(pcGenView);
  switch (iWhat) {
    case SYSVIEW_ALL:
      pcGenView->OnUpdate(SYSVIEW_ALL);
      break;
    case SYSVIEW_STATE: {
      SShipSystemState cState;
      GetState(&cState);
      ((CShipSysView*)pcGenView)->OnState(&cState);
    } break;
  }
}

// FUNCTION: AOA_2_8_0 0x4D47B0
// ?TakeDamage@CShipSystem@@UAE_NPAM00@Z
// Soaks up to 5% of the system's maximum from the damage; the whole damage
// comes off the level. pfPercent gets the share of the level lost.
bool CShipSystem::TakeDamage(float* pfPercent, float* pfCracking,
                             float* pfDeharm) {
  if (m_fLevel <= 0.0f) return false;
  float fAbsorb = m_fMax * SOAK_PART;
  if (fAbsorb > *pfCracking) fAbsorb = *pfCracking;
  float fOld = m_fLevel;
  m_fLevel -= *pfCracking;
  *pfCracking -= fAbsorb;
  if (pfPercent) *pfPercent = (fOld - m_fLevel) / fOld * PERCENT_PER_WHOLE;
  return true;
}

// FUNCTION: AOA_2_8_0 0x4D4830
// ??0CShipSystemManager@@QAE@XZ
CShipSystemManager::CShipSystemManager() { Init(); }

// FUNCTION: AOA_2_8_0 0x4D4A10
// ??1CShipSystemManager@@UAE@XZ
CShipSystemManager::~CShipSystemManager() {
  SAFE_DELETE(m_psMain);
  m_cSystems.RemoveAll();
}

// FUNCTION: AOA_2_8_0 0x4D4D10
// ?RemoveAllSystems@CShipSystemManager@@QAEXXZ
// Drop every system and group, then tell the linked partners.
void CShipSystemManager::RemoveAllSystems() {
  m_fLastTick = 0.0f;
  m_cGroups.DeleteAll();
  m_cSystems.RemoveAll();
  m_pcIter = NULL;
  Notify(0u, SYSTEMSLINK_CLEARED, (unsigned long)this);
  FindMainSystems();
}

// Adds a system that has no definition yet.
static inline CShipSystem* MakeSystem(CShipSystemManager* pcSystems,
                                      const CStr& rcName, int eType) {
  return pcSystems->AddSystem(rcName, eType);
}

// FUNCTION: AOA_2_8_0 0x4D4E70
// ?CopyFrom@CShipSystemManager@@QAEXPAV1@_N@Z
void CShipSystemManager::CopyFrom(CShipSystemManager* pcSrc, bool bAppend) {
  if (!bAppend) Clear();
  for (CPtrDNode<CShipSystem>* pcNode = pcSrc->m_cSystems.GetFirstNode();
       pcNode; pcNode = pcNode->GetNext()) {
    CShipSystem* pcSys = pcNode->GetItem();
    CShipSystem* pcNew = MakeSystem(this, CStr(""), pcSys->m_iType);
    pcNew->CopyFrom(pcSys, true);
  }
  Notify(0u, SYSTEMSLINK_CHANGED, (unsigned long)this);
}

// FUNCTION: AOA_2_8_0 0x4D4FE0
// ?Read@CShipSystemManager@@QAEXAAVCDataStream@@@Z
void CShipSystemManager::Read(CDataStream& rcStream) {
  uint32 uID;
  rcStream.Read(uID);
  if (uID == SYSTEM_MANAGER_DATA_OLD) {
    ReadOld(rcStream, MANAGER_VER_FIRST);
    return;
  }
#line LINE_IN(1230, 1230, 1246)
  AOA_ASSERT(uID == SYSTEM_MANAGER_DATA_ID);
  uint32 uVer;
  rcStream.Read(uVer);
  uint32 uSize;
  rcStream.Read(uSize);
  if (uVer != SYSTEM_MANAGER_DATA_VER) {
    if (!ReadOld(rcStream, uVer)) rcStream.Skip(uSize);
    return;
  }
  RemoveAllSystems();
  uint32 uCount;
  rcStream.Read(uCount);
  for (uint32 i = 0u; i < uCount; i++) {
    uint32 uType;
    rcStream.Read(uType);
    if (uType == ceSystemCannon || uType == ceSystemOtherGun ||
        uType == ceSystemTurret)
      uType = ceSystemGun;
#line LINE_IN(1260, 1260, 1276)
    AOA_ASSERT(uType != ceDepricated16);
    CShipSystem* pcSystem = AddSystem(CStr(""), uType);
#line LINE_IN(1263, 1263, 1279)
    AOA_ASSERT(pcSystem);
    pcSystem->Read(&rcStream);
    // a gun without a grade empties the whole group of guns
    if (pcSystem->IsGunSystem() &&
        ((CGunSystemData*)pcSystem)->GetGrade() == GUNGRADE_NONE &&
        m_cGroups.IsUsed(ceSystemGun)) {
      m_cGroups[ceSystemGun]->RemoveAll();
    }
  }
  Notify(0u, SYSTEMSLINK_CHANGED, (unsigned long)this);
}

// GUESS: not in the exe, the linker dropped it, the counterpart of Read for
// CSceneObj::Write (docs/guesses.md).
void CShipSystemManager::Write(CDataStream& rcStream) {
  rcStream.Write((uint32)SYSTEM_MANAGER_DATA_ID);
  rcStream.Write((uint32)SYSTEM_MANAGER_DATA_VER);
  uint32 uMark = rcStream.BeginBlock();
  rcStream.Write(m_cSystems.GetCount());
  for (CShipSystem* pcSystem = Get(ANY_SYSTEM); pcSystem;
       pcSystem = GetNext()) {
    rcStream.Write((uint32)pcSystem->m_iType);
    pcSystem->Write(&rcStream);
  }
  rcStream.EndBlock(uMark);
}

// FUNCTION: AOA_2_8_0 0x4D5440
// ?ReadOld@CShipSystemManager@@QAE_NAAVCDataStream@@I@Z
bool CShipSystemManager::ReadOld(CDataStream& rcStream, uint32 uVer) {
  if (uVer == MANAGER_VER_FIRST) {
    uint32 uSize;
    rcStream.Read(uSize);
    uint32 uCount;
    rcStream.Read(uCount);
    for (uint32 i = 0u; i < uCount; i++) {
      CStr cName(rcStream.GetReadPtr(0));
      rcStream.Skip(cName.GetLength() + 1u);
      SShipSystemDef sDef;
      rcStream.ReadData(&sDef, sizeof(sDef));
      CShipSystem* pcSystem = FindByName(cName);
      if (!pcSystem) pcSystem = AddSystem(cName, sDef.eSystemType);
      pcSystem->SetDefinition(&sDef);
      if (pcSystem->IsGunSystem() &&
          ((CGunSystemData*)pcSystem)->GetGrade() == GUNGRADE_NONE &&
          m_cGroups.IsUsed(ceSystemGun)) {
        m_cGroups[ceSystemGun]->RemoveAll();
      }
    }
    return true;
  }
  return false;
}

// FUNCTION: AOA_2_8_0 0x4D5800
// ?AddSystemDef@CShipSystemManager@@QAEPAVCShipSystem@@ABVCStr@@PBUSShipSystemDef@@@Z
CShipSystem* CShipSystemManager::AddSystemDef(const CStr& rcName,
                                              const SShipSystemDef* pcDef) {
  CShipSystem* pcSystem = AddSystem(rcName, pcDef->eSystemType);
  pcSystem->SetDefinition(pcDef);
  if (pcSystem->IsGunSystem() &&
      ((CGunSystemData*)pcSystem)->GetGrade() == GUNGRADE_NONE &&
      m_cGroups.IsUsed(ceSystemGun)) {
    m_cGroups[ceSystemGun]->RemoveAll();
  }
  return pcSystem;
}

// FUNCTION: AOA_2_8_0 0x4D5910
// ?TickSystems@CShipSystemManager@@QAEXXZ
void CShipSystemManager::TickSystems() {
  float fNow = (float)g_cTimer.Now();
  if (m_fLastTick == 0.0f) {
    m_fLastTick = fNow;
    return;
  }
  float fTime = fNow - m_fLastTick;
  if (fTime < SYSTEMS_TICK_TIME) return;
  fTime /= MS_PER_SECOND_F;
  m_fLastTick = fNow;
  // nothing reads these two sums
  float fIdle = 0.0f;
  float fCharged = 0.0f;
  CPtrDNode<CShipSystem>* pcNode;
  for (pcNode = m_cSystems.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext) {
    CShipSystem* pcSys = pcNode->m_pcItem;
    if (pcSys->m_fLevel <= 0.0f)
      pcSys->m_fCurrentCharge = 0.0f;
    else if (pcSys->m_bEnabled) {
      float fPower = pcSys->GetPower(fTime);
      if (fPower != 0.0f)
        fCharged += fPower;
      else
        fIdle += pcSys->GetMaxChargePerSec() * fTime;
    }
  }
  for (pcNode = m_cSystems.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext) {
    CShipSystem* pcSys = pcNode->m_pcItem;
    if (pcSys->m_fLevel != 0.0f && pcSys->m_bEnabled) {
      float fPower = pcSys->GetPower(fTime);
      if (fPower != 0.0f)
        fCharged += fPower;
      else
        fIdle += pcSys->GetMaxChargePerSec() * fTime;
    }
  }
  for (pcNode = m_cSystems.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
    pcNode->m_pcItem->Tick(fTime);
  RepairSystems(fTime, 1.0f);
}

// FUNCTION: AOA_2_8_0 0x4D5AA0
// ?ProcessTick@CShipSystemManager@@QAEXM@Z
void CShipSystemManager::ProcessTick(float) {
  float fSysUsed;
  float fSysWanted;
  float fUsed = 0.0f;
  float fWanted = 0.0f;
  float fNow = (float)g_cTimer.Now();
  if (m_fLastTick == 0.0f) {
    m_fLastTick = fNow;
    return;
  }
  float fTime = fNow - m_fLastTick;
  if (fTime < POWER_TICK_TIME) return;
  fTime /= MS_PER_SECOND_F;
  CShipSystem* pcSource = NULL;
  // What the power plant gives in this time, what the others use to run and
  // what they want on top of that
  float fSupply = 0.0f;
  float fDrawn = 0.0f;
  m_fLastTick = fNow;
  CPtrDNode<CShipSystem>* pcNode;
  for (pcNode = m_cSystems.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext) {
    CShipSystem* pcSys = pcNode->m_pcItem;
    if (pcSys->m_fLevel <= 0.0f)
      pcSys->m_fCurrentCharge = 0.0f;
    else if (pcSys->m_bEnabled) {
      float fPower = pcSys->GetPower(fTime);
      if (fPower != 0.0f) {
        fSupply += fPower;
        pcSource = pcSys;
      } else {
        fSysUsed = 0.0f;
        fSysWanted = 0.0f;
        pcSys->Drain(fTime, &fSysUsed, &fSysWanted);
        fDrawn += fTime * pcSys->m_fBaseCharge;
        if (fSysUsed > 0.0f) fUsed += fSysUsed;
        if (fSysWanted > 0.0f) fWanted += fSysWanted;
      }
    }
  }
  if (!pcSource) return;
  pcSource->m_fBaseCharge = fDrawn / fTime;
  float fTotal = fUsed;
  pcSource->m_fDesiredCharge = fUsed / fTime;
  // hand out the rest in rounds, until nothing is left or nobody takes any more
  if (fWanted > 0.0f) {
    fSupply -= fUsed;
    float fLast = 0.0f;
    while (fSupply > 0.0f && fSupply != fLast) {
      fLast = fSupply;
      for (pcNode = m_cSystems.m_pcFirstNode; pcNode;
           pcNode = pcNode->m_pcNext) {
        CShipSystem* pcSys = pcNode->m_pcItem;
        if (pcSys->m_fLevel <= 0.0f)
          pcSys->m_fCurrentCharge = 0.0f;
        else if (pcSys->m_bEnabled && pcSys->m_iType != ceSystemPowerPlant) {
          if (pcSys->GetCurrentCharge() >= pcSys->GetMaxCharge())
            pcSys->m_fCurrentCharge = pcSys->GetMaxCharge();
          else {
            if (pcSys->m_fPowerAppliedThisTick < pcSys->m_fMaxThisTick) {
              float fPower = pcSys->Charge(fSupply);
              fTotal += fPower;
              fSupply -= fPower;
            }
            if (fSupply <= 0.0f) goto done;
          }
        }
      }
    }
  }
done:
  // what all of them took, then their own work
  pcSource->m_fDesiredCharge = fTotal / fTime;
  for (pcNode = m_cSystems.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
    pcNode->m_pcItem->Tick(fTime);
  RepairSystems(fTime, 1.0f);
}

// FUNCTION: AOA_2_8_0 0x4D5DB0
// ?GetAt@CShipSystemManager@@QAEPAVCShipSystem@@H@Z
CShipSystem* CShipSystemManager::GetAt(int iIndex) {
  CPtrDNode<CShipSystem>* pcNode = m_cSystems.m_pcFirstNode;
  for (int i = 0; pcNode; i++) {
    if (i == iIndex) return pcNode->m_pcItem;
    pcNode = pcNode->m_pcNext;
  }
  return NULL;
}

// FUNCTION: AOA_2_8_0 0x4D5DE0
// ?FindById@CShipSystemManager@@QAEPAVCShipSystem@@K@Z
CShipSystem* CShipSystemManager::FindById(DWORD dwId) {
  for (CPtrDNode<CShipSystem>* pcNode = m_cSystems.m_pcFirstNode; pcNode;
       pcNode = pcNode->m_pcNext)
    if (pcNode->m_pcItem->m_dwId == dwId) return pcNode->m_pcItem;
  return NULL;
}

// FUNCTION: AOA_2_8_0 0x4D5E10
// ?FindGunById@CShipSystemManager@@QAEPAVCShipSystem@@KH@Z
// iIndex 0 finds the first gun system with that ID; otherwise the iIndex'th,
// or the last one when there are fewer.
CShipSystem* CShipSystemManager::FindGunById(DWORD dwId, int iIndex) {
  CPtrDNode<CShipSystem>* pcNode;
  if (iIndex == 0) {
    for (pcNode = m_cSystems.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext) {
      CShipSystem* pcSystem = pcNode->m_pcItem;
      if (pcSystem->m_dwId == dwId && pcSystem->IsGunSystem())
        return pcNode->m_pcItem;
    }
    return NULL;
  }
  int iCount = 0;
  for (pcNode = m_cSystems.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext) {
    CShipSystem* pcSystem = pcNode->m_pcItem;
    if (pcSystem->m_dwId == dwId && pcSystem->IsGunSystem()) iCount++;
  }
  if (iCount) {
    for (pcNode = m_cSystems.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext) {
      CShipSystem* pcSystem = pcNode->m_pcItem;
      if (pcSystem->m_dwId == dwId && pcSystem->IsGunSystem()) {
        iCount--;
        iIndex--;
        if (iCount == 0 || iIndex == 0) return pcNode->m_pcItem;
      }
    }
  }
  return NULL;
}

// SYNTHETIC: AOA_2_8_0 0x4D7170
// ??_GCECMSystemData@@UAEPAXI@Z
// SYNTHETIC: AOA_2_8_0 0x4D7190
// ??_GCReactorSystemData@@UAEPAXI@Z
// SYNTHETIC: AOA_2_8_0 0x4D71B0
// ??_GCAuxConSystemData@@UAEPAXI@Z
// SYNTHETIC: AOA_2_8_0 0x4D71D0
// ??_GCEWCenterSystemData@@UAEPAXI@Z
// SYNTHETIC: AOA_2_8_0 0x4D71F0
// ??_GCFlagBridgeSystemData@@UAEPAXI@Z
// SYNTHETIC: AOA_2_8_0 0x4D7210
// ??_GCGravDriveSystemData@@UAEPAXI@Z
// SYNTHETIC: AOA_2_8_0 0x4D7230
// ??_GCIDriveSystemData@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x4D7250
// ??1CPowerPlantSystemData@@UAE@XZ
// FUNCTION: AOA_2_8_0 0x4D7440
// ??1CEngineSystemData@@UAE@XZ
// FUNCTION: AOA_2_8_0 0x4D7630
// ??1CECMSystemData@@UAE@XZ
// FUNCTION: AOA_2_8_0 0x4D7820
// ??1CReactorSystemData@@UAE@XZ
// FUNCTION: AOA_2_8_0 0x4D7A10
// ??1CAuxConSystemData@@UAE@XZ
// FUNCTION: AOA_2_8_0 0x4D7C00
// ??1CEWCenterSystemData@@UAE@XZ
// FUNCTION: AOA_2_8_0 0x4D7DF0
// ??1CFlagBridgeSystemData@@UAE@XZ
// FUNCTION: AOA_2_8_0 0x4D7FE0
// ??1CGravDriveSystemData@@UAE@XZ
// FUNCTION: AOA_2_8_0 0x4D81D0
// ??1CIDriveSystemData@@UAE@XZ

// FUNCTION: AOA_2_8_0 0x4D65F0
// ?Drain@CShieldSystemData@@UAEXMPAM0@Z
// FUNCTION: AOA_2_8_0 0x4D66E0
// ?Tick@CShieldSystemData@@UAEXM@Z
// FUNCTION: AOA_2_8_0 0x4D6940
// ?TakeDamage@CShieldSystemData@@UAE_NPAM00@Z
// FUNCTION: AOA_2_8_0 0x4D69D0
// ?Drain@CEngineSystemData@@UAEXMPAM0@Z
// FUNCTION: AOA_2_8_0 0x4D6A60
// ?Charge@CEngineSystemData@@UAEMM@Z
// FUNCTION: AOA_2_8_0 0x4D6D20
// ?Drain@CScannerSystemData@@UAEXMPAM0@Z
// FUNCTION: AOA_2_8_0 0x4D6E20
// ?Drain@CECMSystemData@@UAEXMPAM0@Z
// FUNCTION: AOA_2_8_0 0x4D6F00
// ?Tick@CECMSystemData@@UAEXM@Z
// FUNCTION: AOA_2_8_0 0x4D7080
// ?GetPower@CReactorSystemData@@UAEMM@Z
// FUNCTION: AOA_2_8_0 0x4D70A0
// ?Charge@CReactorSystemData@@UAEMM@Z
// FUNCTION: AOA_2_8_0 0x4D70B0
// ?TakeDamage@CAuxConSystemData@@UAE_NPAM00@Z

// FUNCTION: AOA_2_8_0 0x4D5ED0
// ?Create@CShipSystem@@SAPAV1@PBDI@Z
// Makes the system for one type and names it. Cannons, turrets and
// ceSystemOtherGun are guns as well; ceDepricated16 is fatal.
CShipSystem* CShipSystem::Create(const char* pszName, unsigned int eType) {
  CShipSystem* pcSystem;
  if (eType == ceSystemCannon || eType == ceSystemOtherGun ||
      eType == ceSystemTurret)
    eType = ceSystemGun;
#line LINE_IN(1785, 1785, 1801)
  AOA_ASSERT(eType != ceDepricated16);
  switch (eType) {
    case ceSystemGun:
      pcSystem = new CGunSystemData;
      break;
    case ceSystemShield:
      pcSystem = new CShieldSystemData;
      break;
    case ceSystemPowerPlant:
      pcSystem = new CPowerPlantSystemData;
      break;
    case ceSystemEngine:
      pcSystem = new CEngineSystemData;
      break;
    case ceSystemECM:
      pcSystem = new CECMSystemData;
      break;
    case ceSystemScanner:
      pcSystem = new CScannerSystemData;
      break;
    case ceSystemRackMount:
      pcSystem = new CMountSystemData;
      break;
    case ceSystemMissile:
      pcSystem = new CMissileSystemData;
      break;
    case ceSystemReactor:
      pcSystem = new CReactorSystemData;
      break;
    case ceSystemAuxCon:
      pcSystem = new CAuxConSystemData;
      break;
    case ceSystemEWCenter:
      pcSystem = new CEWCenterSystemData;
      break;
    case ceSystemFlagBridge:
      pcSystem = new CFlagBridgeSystemData;
      break;
    case ceSystemGravDrive:
      pcSystem = new CGravDriveSystemData;
      break;
    case ceSystemIDrive:
      pcSystem = new CIDriveSystemData;
      break;
    case ceSystemHyperDrive:
    case ceSystemInternalFuel:
    case ceSystemShieldGenerator:
    case ceSystemHull:
    case ceSystemCommunication:
    case ceSystemCargo:
    case ceSystemHangar:
    case ceSystemExternalPod:
    case ceSystemExternalFuel:
    case ceSystemInternalHull:
    case ceSystemMissileLauncher:
    case ceSystemBridge:
      pcSystem = new CShipSystem;
      break;
    default:
      g_cLog.Printf("WARNING - Unknown system type [%d]", eType);
      pcSystem = new CShipSystem;
      break;
  }
  if (pcSystem) {
    pcSystem->m_cName = pszName;
    pcSystem->m_iType = eType;
  }
  return pcSystem;
}

// GLOBAL: AOA_2_8_0 0x5E427C
float g_fShieldScale;

// The subclasses' deleting dtors call their (compiler-made) dtors, which
// inline ~CShipSystem.
// SYNTHETIC: AOA_2_8_0 0x4D7130
// ??_GCPowerPlantSystemData@@UAEPAXI@Z
// SYNTHETIC: AOA_2_8_0 0x4D7150
// ??_GCEngineSystemData@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x4D83C0
// ?AddSystem@CShipSystemManager@@QAEPAVCShipSystem@@ABVCStr@@H@Z
CShipSystem* CShipSystemManager::AddSystem(const CStr& rcName, int eType) {
#line LINE_IN(1881, 1881, 1897)
  AOA_ASSERT(eType < ceSystemLast);
  CShipSystem* pcSystem = CShipSystem::Create(rcName.Str(), eType);
#line LINE_IN(1884, 1884, 1900)
  AOA_ASSERT(pcSystem);
  if (!m_cGroups.IsUsed(eType)) m_cGroups.MakeAt(eType);
  unsigned long dwKey = pcSystem->m_dwSystemId;
  m_cGroups[eType]->AddItem(pcSystem, dwKey, false);
  dwKey = pcSystem->m_dwSystemId;
  m_cSystems.AddItem(pcSystem, dwKey, true);
  FindMainSystems();
  return pcSystem;
}

// FUNCTION: AOA_2_8_0 0x4D84B0
// ?FindByName@CShipSystemManager@@QAEPAVCShipSystem@@PBD@Z
CShipSystem* CShipSystemManager::FindByName(const char* pcName) {
  for (CPtrDNode<CShipSystem>* pcNode = m_cSystems.m_pcFirstNode; pcNode;
       pcNode = pcNode->m_pcNext)
    if (pcNode->GetItem()->m_cName == pcName) return pcNode->GetItem();
  return NULL;
}

// FUNCTION: AOA_2_8_0 0x4D8530
// ?GetLevelPercent@CShipSystemManager@@QAECXZ
#if AOA_VERSION >= AOA_2_9_2
// FUNCTION: AOA_2_9_2 0x4D6E00
// ?GetLevelPercent@CShipSystemManager@@QAECPAM0@Z
signed char CShipSystemManager::GetLevelPercent(float* pfLevel, float* pfMax) {
#else
signed char CShipSystemManager::GetLevelPercent() {
#endif
  float fLevel = 0;
  float fCount = 0;
  float fMax = 0;
  for (CPtrDNode<CShipSystem>* pcNode = m_cSystems.m_pcFirstNode; pcNode;
       pcNode = pcNode->m_pcNext) {
    CShipSystem* pcSystem = pcNode->m_pcItem;
    SShipSystemDef cDef;
    pcSystem->GetDefinition(&cDef);
    if (cDef.eSystemType != ceSystemShield) {
      fCount += 1.0f;
      // read into locals first: that loads the member before the sum
      float fSysLevel = pcSystem->m_fLevel;
      fLevel += fSysLevel;
      float fSysMax = pcSystem->m_fMax;
      fMax += fSysMax;
    }
  }
#if AOA_VERSION >= AOA_2_9_2
  if (fCount == 0 || fMax == 0) {
    if (pfLevel) *pfLevel = PERCENT_PER_WHOLE;
    if (pfMax) *pfMax = PERCENT_PER_WHOLE;
    return 0;
  }
  if (pfLevel) *pfLevel = fLevel;
  if (pfMax) *pfMax = fMax;
#else
  if (fCount == 0 || fMax == 0) return 0;
#endif
  signed char cPercent =
      (signed char)(fLevel / fCount / (fMax / fCount) * PERCENT_PER_WHOLE);
  if (cPercent < 0) return 0;
  if (cPercent > FULL_PERCENT) return FULL_PERCENT;
  return cPercent;
}

inline unsigned int CShipSystemManager::CalcMuzzleSpeed() {
  unsigned int uSum = 0u;
  int iWeight = 0;
  for (CPtrDNode<CShipSystem>* pcNode = m_cGroups[ceSystemGun]->m_pcFirstNode;
       pcNode; pcNode = pcNode->m_pcNext) {
    CGunSystemData* pcGuns = (CGunSystemData*)pcNode->m_pcItem;
    if (pcGuns->IsReady()) {
      int iGunWeight = ((signed char)pcGuns->m_iGrade >> 2) + 1;
      uSum += pcGuns->m_usMuzzleSpeed * iGunWeight;
      iWeight += iGunWeight;
    }
  }
  if (iWeight) return m_uMuzzleSpeed = (uSum + (iWeight >> 1)) / iWeight;
  return m_uMuzzleSpeed;
}
// FUNCTION: AOA_2_8_0 0x4D8600
// ?UpdateMuzzleSpeed@CShipSystemManager@@QAEIXZ
unsigned int CShipSystemManager::UpdateMuzzleSpeed() {
  if (!m_cGroups.IsUsed(ceSystemGun)) return 0u;
  return CalcMuzzleSpeed();
}

// Compiled from the headers (inlines, template members and deleting
// destructors).
// FUNCTION: AOA_2_8_0 0x4D6400
// ??1CShieldSystemData@@UAE@XZ
// FUNCTION: AOA_2_8_0 0x4D6B30
// ??1CScannerSystemData@@UAE@XZ

// The deleting destructor as called through the second base class (for
// CShipSystemManager also the third).
// SYNTHETIC: AOA_2_8_0 0x4DB950
// ??_ECEWCenterSystemData@@WEA@AEPAXI@Z
// SYNTHETIC: AOA_2_8_0 0x4DB960
// ??_ECEngineSystemData@@WEA@AEPAXI@Z
// SYNTHETIC: AOA_2_8_0 0x4DB970
// ??_ECFlagBridgeSystemData@@WEA@AEPAXI@Z
// SYNTHETIC: AOA_2_8_0 0x4DB980
// ??_ECScannerSystemData@@WEA@AEPAXI@Z
// SYNTHETIC: AOA_2_8_0 0x4DB990
// ??_ECGravDriveSystemData@@WEA@AEPAXI@Z
// SYNTHETIC: AOA_2_8_0 0x4DB9A0
// ??_ECECMSystemData@@WEA@AEPAXI@Z
// SYNTHETIC: AOA_2_8_0 0x4DB9B0
// ??_ECReactorSystemData@@WEA@AEPAXI@Z
// SYNTHETIC: AOA_2_8_0 0x4DB9C0
// ??_ECAuxConSystemData@@WEA@AEPAXI@Z
// SYNTHETIC: AOA_2_8_0 0x4DB9D0
// ??_ECShipSystem@@WEA@AEPAXI@Z
// SYNTHETIC: AOA_2_8_0 0x4DB9E0
// ??_ECShipSystemManager@@WEA@AEPAXI@Z
// SYNTHETIC: AOA_2_8_0 0x4DB9F0
// ??_ECShipSystemManager@@WFI@AEPAXI@Z
// SYNTHETIC: AOA_2_8_0 0x4DBA00
// ??_ECIDriveSystemData@@WEA@AEPAXI@Z
// SYNTHETIC: AOA_2_8_0 0x4DBA10
// ??_ECPowerPlantSystemData@@WEA@AEPAXI@Z
// SYNTHETIC: AOA_2_8_0 0x4DBA20
// ??_ECShieldSystemData@@WEA@AEPAXI@Z

// FUNCTION: AOA_2_8_0 0x4D86A0
// ?MoveSystem@CShipSystemManager@@QAEXPAVCShipSystem@@H@Z
void CShipSystemManager::MoveSystem(CShipSystem* pcSystem, int iIndex) {
  CPtrDNode<CShipSystem>* pcNode = m_cSystems.FindNode(pcSystem);
#line LINE_IN(2042, 2042, 2072)
  AOA_ASSERT(pcNode);
  if (iIndex >= (int)m_cSystems.GetCount())
    pcNode->MoveAfter(m_cSystems.m_pcLastNode);
  else if (iIndex <= 0)
    pcNode->MoveBefore(m_cSystems.m_pcFirstNode);
  else {
    CPtrDNode<CShipSystem>* pcRef = m_cSystems.GetNodeAt(iIndex);
    if (pcRef) pcNode->MoveBefore(pcRef);
  }
}

// FUNCTION: AOA_2_8_0 0x4D89E0
// ?GetNthPowerPlant@CShipSystemManager@@QAEPAVCShipSystem@@H@Z
CShipSystem* CShipSystemManager::GetNthPowerPlant(int iIndex) {
  for (CPtrDNode<CShipSystem>* pcNode = m_cSystems.m_pcFirstNode; pcNode;
       pcNode = pcNode->m_pcNext) {
    CShipSystem* pcSystem = pcNode->m_pcItem;
    if (pcSystem && pcSystem->m_iType == ceSystemPowerPlant && iIndex-- == 0)
      return pcSystem;
  }
  return NULL;
}

// FUNCTION: AOA_2_8_0 0x4D8A20
// ?RepairSystems@CShipSystemManager@@QAEXMM@Z
void CShipSystemManager::RepairSystems(float fTime, float fScale) {
  float fWanting = 0.0f;
  CPtrDNode<CShipSystem>* pcNode;
  for (pcNode = m_cSystems.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext) {
    CShipSystem* pcSys = pcNode->m_pcItem;
    if (pcSys->m_iType == ceSystemShield) continue;
    if ((m_fRepairPoints > 0.0f && pcSys->m_bRepair) ||
        (m_fRepairPoints > m_fAutoRepairPoint && pcSys->m_bAutoRepair)) {
      fWanting += 1.0f;
      pcSys->m_bGetsRepair = true;
    } else {
      pcSys->m_bRepair = false;
      pcSys->m_bGetsRepair = false;
    }
  }
  if (fWanting > 0.0f) {
    fTime = fTime * m_fRepairRate / fWanting * fScale;
    for (pcNode = m_cSystems.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext) {
      CShipSystem* pcSys = pcNode->m_pcItem;
      if (pcSys->m_bGetsRepair && m_fRepairPoints > 0.0f) {
        pcSys->m_fLevel = pcSys->GetLevel() + fTime;
        if (!m_bUnlimited) m_fRepairPoints -= fTime;
        if (pcSys->GetLevel() > pcSys->GetMax())
          pcSys->m_fLevel = pcSys->GetMax();
      }
      pcSys->m_bGetsRepair = false;
    }
    if (m_fRepairPoints < 0.0f) m_fRepairPoints = 0.0f;
  }
  NotifyViews(SYSTEMSVIEW_REPAIRED, 0);
}

// FUNCTION: AOA_2_8_0 0x4D8CC0
// ?SaveConfig@CShipSystemManager@@UAEXPAVCSystemConfig@@I@Z
void CShipSystemManager::SaveConfig(CSystemConfig* pcConfig,
                                    unsigned int uConfig) {
  pcConfig->Save(m_cSystems);
  pcConfig->m_uId = uConfig;
  if (m_iGunGroup >= 0) pcConfig->m_iGunGroup = m_iGunGroup;
}

// FUNCTION: AOA_2_8_0 0x4D8CF0
// ?ApplyConfig@CShipSystemManager@@UAEXPAVCSystemConfig@@I@Z
void CShipSystemManager::ApplyConfig(CSystemConfig* pcConfig,
                                     unsigned int uConfig) {
  pcConfig->Apply(m_cSystems);
  SetGunGroup(pcConfig->m_iGunGroup);
}

// FUNCTION: AOA_2_8_0 0x4D8EE0
// ?InitConfig@CShipSystemManager@@UAEXPAVCSystemConfig@@I@Z
void CShipSystemManager::InitConfig(CSystemConfig* pcConfig,
                                    unsigned int uConfig) {
  pcConfig->m_uId = uConfig;
}

// the system of the type that best matches the ID and name (both, else either)
// FUNCTION: AOA_2_8_0 0x4D8EF0
// ?FindBest@CShipSystemManager@@QAEPAVCShipSystem@@HKPBD@Z
CShipSystem* CShipSystemManager::FindBest(int iType, DWORD dwId,
                                          const char* pcName) {
  CPtrDNode<CShipSystem>* pcBest = NULL;
  unsigned int uBest = 0u;
  for (CPtrDNode<CShipSystem>* pcNode = m_cSystems.m_pcFirstNode; pcNode;
       pcNode = pcNode->m_pcNext) {
    CShipSystem* pcSystem = pcNode->m_pcItem;
    if (pcSystem->m_iType != iType) continue;
    unsigned int uScore = 0u;
    if (pcSystem->m_dwId == dwId) uScore = 1u;
    const char* pcWant = pcName ? pcName : "";
    if (strcmp(pcSystem->m_cName.Str(), pcWant) == 0) uScore++;
    if (uScore > uBest) {
      pcBest = pcNode;
      uBest = uScore;
      if (uScore == 2u) break;
    }
  }
  if (pcBest) return pcBest->m_pcItem;
  return NULL;
}

// FUNCTION: AOA_2_8_0 0x4D8FB0
// ?WriteWeaponConfig@CShipSystemManager@@QAEXAAVCDataStream@@@Z
void CShipSystemManager::WriteWeaponConfig(CDataStream& rcStream) {
  rcStream.Write((uint32)WEAPONCONFIGID);
  rcStream.Write((uint32)WEAPONCONFIGVER);
  if (!m_cGroups.IsUsed(ceSystemGun)) {
    rcStream.Write((uint32)0);
    return;
  }
  rcStream.Write(m_cGroups[ceSystemGun]->GetCount());
  for (CPtrDNode<CShipSystem>* pcNode = m_cGroups[ceSystemGun]->m_pcFirstNode;
       pcNode; pcNode = pcNode->m_pcNext) {
    CGunSystemData* pcGun = (CGunSystemData*)pcNode->m_pcItem;
    rcStream.Write((uint32)pcGun->m_iType);
    rcStream.Write((uint32)pcGun->m_dwId);
    rcStream.Write(pcGun->m_cName);
    pcGun->SaveConfig(&rcStream);
  }
}

// FUNCTION: AOA_2_8_0 0x4D9310
// ?ReadWeaponConfig@CShipSystemManager@@QAE_NAAVCDataStream@@@Z
bool CShipSystemManager::ReadWeaponConfig(CDataStream& rcStream) {
  uint32 uID;
  rcStream.Read(uID);
  if (uID != WEAPONCONFIGID) {
    rcStream.RewindWrite(sizeof(uID));
    return false;
  }
  uint32 uVer;
  rcStream.Read(uVer);
  uint32 uCount;
  rcStream.Read(uCount);
  if (VERSION_MINOR(uVer) <= WEAPONCONFIG_VER_NAMES) {
    CStr cName((unsigned int)LINE_LEN);
    for (uint32 i = 0u; i < uCount; i++) {
      cName.Empty();
      rcStream.Read(cName);
      CShipSystem* pcSys = FindByName(cName);
      if (!pcSys) return false;
#line LINE_IN(2293, 2293, 2323)
      AOA_ASSERT(pcSys->IsGunSystem());
      if (!((CGunSystemData*)pcSys)->LoadConfig(&rcStream)) return false;
    }
  } else if (VERSION_MINOR(uVer) == WEAPONCONFIG_VER_TYPES) {
    CStr cName((unsigned int)LINE_LEN);
    CGunSystemData cSkipped;  // reads past a gun that is gone
    for (uint32 i = 0u; i < uCount; i++) {
      cName.Empty();
      uint32 uType;
      rcStream.Read(uType);
      uint32 uId;
      rcStream.Read(uId);
      rcStream.Read(cName);
      CGunSystemData* pcGun = (CGunSystemData*)FindBest(uType, uId, cName);
      if (pcGun)
        pcGun->LoadConfig(&rcStream);
      else
        cSkipped.LoadConfig(&rcStream);
    }
  }
  return true;
}

// CIndexList::IsUsed in one step; SetGunGroup has room for
// IsInGroup only this way
static inline bool HasGuns(CIndexList<CPtrDataList<CShipSystem> >& rcGroups) {
  return ceSystemGun < rcGroups.m_cPtrList.m_uCount &&
         rcGroups.GetSlot(ceSystemGun);
}

// FUNCTION: AOA_2_8_0 0x4D9940
// ?SetGunState@CShipSystemManager@@QAEXH_N@Z
void CShipSystemManager::SetGunState(int iGroup, bool bOn) {
  if (HasGuns(m_cGroups)) {
    for (CPtrDNode<CShipSystem>* pcNode = m_cGroups[ceSystemGun]->m_pcFirstNode;
         pcNode; pcNode = pcNode->m_pcNext) {
      CGunSystemData* pcGuns = (CGunSystemData*)pcNode->m_pcItem;
      if (pcGuns->IsInGroup(iGroup)) pcGuns->SetGunState(iGroup, bOn);
    }
  }
}

// FUNCTION: AOA_2_8_0 0x4D99D0
// ?GetGunGroup@CShipSystemManager@@QAEHXZ
int CShipSystemManager::GetGunGroup() {
  CSystemConfig* pcConfig = GetConfig(m_idCurConfig);
  if (pcConfig) return pcConfig->m_iGunGroup;
  return m_iGunGroup < 0 ? 0 : m_iGunGroup;
}

// FUNCTION: AOA_2_8_0 0x4D9A10
// ?SetGunGroup@CShipSystemManager@@QAEXH@Z
void CShipSystemManager::SetGunGroup(int iGroup) {
  SetGuns(false);
  m_iGunGroup = iGroup;
  const unsigned int& ruConfig = m_idCurConfig;
  CSystemConfig* pcConfig = GetConfig(ruConfig);
  if (pcConfig) pcConfig->m_iGunGroup = iGroup;
  NotifyViews(SYSTEMSVIEW_GUN_GROUP, 0);
}

inline void CShipSystem::LinkItem(CGfxItemBase* pcItem) {
  CLifeLinker* pcOld = GetLinkByData(ceLinkSystemItem);
  if (pcOld) Unlink(pcOld, true);
  Link(pcItem, ceLinkSystemItem, true);
  pcItem->SetLinkData(this, ceLinkItemSystem);
}

// FUNCTION: AOA_2_8_0 0x4D9BD0
// ?LinkGfxItems@CShipSystemManager@@QAEXPAVCGfxObj@@@Z
// Link each system to the item of the model that its m_sItem.m_cName names.
void CShipSystemManager::LinkGfxItems(CGfxObj* pcGfx) {
  for (CPtrDNode<CShipSystem>* pcNode = m_cSystems.m_pcFirstNode; pcNode;
       pcNode = pcNode->m_pcNext) {
    CShipSystem* pcSystem = pcNode->m_pcItem;
    if (pcSystem->m_sItem.m_cName.IsEmpty()) continue;
    CGfxItemBase* pcItem;
    if (pcSystem->m_sItem.m_dwType == 0u)
      pcItem = pcGfx->FindItem(CGfxItemBase::ceTypeDummy,
                               pcSystem->m_sItem.m_cName.Str());
    else
      pcItem = pcGfx->FindItem((CGfxItemBase::EType)pcSystem->m_sItem.m_dwType,
                               pcSystem->m_sItem.m_cName.Str());
    if (pcItem) {
      pcSystem->LinkItem(pcItem);
      pcSystem->m_sItem.m_cName = pcItem->m_cName;
      pcSystem->m_sItem.m_dwType = pcItem->m_eType;
    } else {
      g_cLog.Printf("WARNING: [%s] link for sys [%s] NOT FOUND!",
                    pcSystem->m_sItem.m_cName.Str(), pcSystem->m_cName.Str());
    }
  }
}

// FUNCTION: AOA_2_8_0 0x4D9D80
// ?Get@CShipSystemManager@@QAEPAVCShipSystem@@H@Z
CShipSystem* CShipSystemManager::Get(int iGroup) {
  m_iIterGroup = iGroup;
  if (iGroup == ANY_SYSTEM)
    m_pcIter = m_cSystems.GetFirstNode();
  else if (m_cGroups.IsUsed(iGroup) == true)
    m_pcIter = m_cGroups[iGroup]->GetFirstNode();
  else
    m_pcIter = NULL;
  CShipSystem* pcSystem = m_pcIter ? m_pcIter->GetItem() : NULL;
  return pcSystem;
}

// FUNCTION: AOA_2_8_0 0x4D9DE0
// ?GetNext@CShipSystemManager@@QAEPAVCShipSystem@@XZ
CShipSystem* CShipSystemManager::GetNext() {
  if (m_pcIter) m_pcIter = m_pcIter->GetNext();
  return m_pcIter ? m_pcIter->GetItem() : NULL;
}

// FUNCTION: AOA_2_8_0 0x4D9E10
// ?GetFirstMount@CShipSystemManager@@QAEPAVCShipSystem@@H@Z
CShipSystem* CShipSystemManager::GetFirstMount(int iType) {
  m_iMountType = iType;
  CShipSystem* pcSystem = Get(ceSystemRackMount);
  while (pcSystem && !((CMountSystemData*)pcSystem)->IsAttachable(iType))
    pcSystem = GetNextMount();
  return pcSystem;
}

// FUNCTION: AOA_2_8_0 0x4D9F00
// ?GetNextMount@CShipSystemManager@@QAEPAVCShipSystem@@XZ
CShipSystem* CShipSystemManager::GetNextMount() {
  m_iIterGroup = ceSystemRackMount;
  CShipSystem* pcSystem = GetNext();
  while (pcSystem && !((CMountSystemData*)pcSystem)->IsAttachable(m_iMountType))
    pcSystem = GetNext();
  return pcSystem;
}

// FUNCTION: AOA_2_8_0 0x4D9F80
// ?UpdateView@CShipSystemManager@@UAEXPAV?$CLinkedView@VCShipSystemManager@@@@HH@Z
void CShipSystemManager::UpdateView(CLinkedView<CShipSystemManager>* pcGenView,
                                    int iWhat, int) {
#line LINE_IN(2521, 2521, 2551)
  AOA_ASSERT(pcGenView);
  switch (iWhat) {
    case SYSTEMSVIEW_REPAIRED:
      ((CShipSystemsView*)pcGenView)->OnRepaired(this);
      break;
    case SYSTEMSVIEW_ITEM:
      ((CShipSystemsView*)pcGenView)->OnItem(this);
      break;
    case SYSTEMSVIEW_GUN_GROUP:
      ((CShipSystemsView*)pcGenView)->OnGunGroup(GetGunGroup());
      break;
  }
}

// FUNCTION: AOA_2_8_0 0x4DA030
// ?DoDamage@CShipSystemManager@@QAEXMM@Z
void CShipSystemManager::DoDamage(float fCracking, float fDetune) {
  CShipSystem* pcShield = Get(ceSystemShield);
  if (!pcShield) {
    g_cLog.Printf(
        "WARNING CShipSystemManager::DoDamage no shield system.. normal?");
    return;
  }
  // the fuller the shield and its energy, the less gets through at all
  float fReforce =
      1.0f - pcShield->m_fLevel / pcShield->m_fMax *
                 (pcShield->GetCurrentCharge() / FULL_SHIELD_ENERGY);
  if (fReforce < 0.0f) fReforce = 0.0f;
#if AOA_VERSION < AOA_2_8_2
  g_cLog.Printf("reforce[%f] Cracking[%.1f] Detune[%.1f]", fReforce, fCracking,
                fDetune);
#endif
  fCracking = fReforce * fCracking;
  fDetune = fReforce * fDetune;
  // first the shield loses strength, then a hit that is stronger than what is
  // left of it bleeds through
  if (fDetune > pcShield->GetLevel())
    pcShield->SetLevel(BROKEN_SHIELD_LEVEL);
  else
    pcShield->SetLevel(pcShield->GetLevel() - fDetune);
#if AOA_VERSION >= AOA_2_8_2
  unsigned int uBleed;
  if (pcShield->GetLevel() < fCracking)
    uBleed = (int)(fCracking - pcShield->GetLevel());
  else
    uBleed = 0u;
#else
  unsigned int uBleed = 0u;
  if (pcShield->GetLevel() < fCracking)
    uBleed = (int)(fCracking - pcShield->GetLevel());
#endif
  fDetune = fCracking * BLEED_SHIELD_FACTOR;
  if (pcShield->GetLevel() < fDetune && fCracking != 0.0f) {
#if AOA_VERSION >= AOA_2_8_2
    uBleed += (unsigned char)g_pcRandom->RandRange(
        0, (int)((fDetune - pcShield->GetLevel()) * BLEED_PART));
#else
    uBleed += (unsigned char)g_pcRandom->RandUpTo(
        (int)((fDetune - pcShield->GetLevel()) * BLEED_PART));
#endif
#if AOA_VERSION < AOA_2_8_2
    g_cLog.Printf("Bleed term- %.3f",
                  pcShield->GetLevel() / (fCracking * fCracking *
                                          BLEED_SHIELD_FACTOR * BLEED_PART));
#endif
  }
#if AOA_VERSION < AOA_2_8_2
  g_cLog.Printf("[%.1f crack, %.1f shield] %d bleed", fCracking,
                pcShield->GetLevel(), uBleed);
#endif

  // Each point that bleeds through hits one system: a random row of the table,
  // in it the first place that is not used up yet; behind the last one the
  // inner hull
  int aiHits[HIT_ROWS][HIT_PLACES];
  memcpy(aiHits, s_aiHits, sizeof(aiHits));
  for (; uBleed > 0u; uBleed--) {
#if AOA_VERSION >= AOA_2_8_2
    int iRow = s_acHitRows[(unsigned char)g_pcRandom->RandRange(
        0, (int)LAST_HIT_ROLL - 1)];
#else
    int iRow = s_acHitRows[(unsigned char)(g_pcRandom->Ran1() * LAST_HIT_ROLL)];
#endif
    if (iRow >= BAD_HIT_ROW) {
      g_cLog.Printf("PANIC CShipSystemManager::DoDamage Index was [%d]", iRow);
      continue;
    }
    int iPlace = 0;
    // (the original looks at the place before it checks the limit)
    while (aiHits[iRow][iPlace] == 0 && iPlace < HIT_PLACES) iPlace++;
    if (iPlace >= HIT_PLACES) {
#if AOA_VERSION >= AOA_2_8_2
      CShipSystem* pcSystem =
          m_psMain->m_apcSystems[SMainSystems::ceMainInternalHull];
#else
      CShipSystem* pcSystem = GetMain(SMainSystems::ceMainInternalHull);
#endif
      if (pcSystem) pcSystem->Hit();
    } else {
      switch (s_aiHitSystems[iRow][iPlace]) {
        case SMainSystems::ceMainHull:
          g_pcSound->Play(ceSoundGUN1, false, true);
          break;
        case SMainSystems::ceMainMissiles:
        case SMainSystems::ceMainGun:
          g_pcSound->Play(ceSoundGUN4, false, true);
          break;
        case SMainSystems::ceMainCommunication:
          g_pcSound->Play(ceSoundGUN3, false, true);
          break;
        case SMainSystems::ceMainEngine:
        case SMainSystems::ceMainPowerPlant:
          g_pcSound->Play(ceSoundENGINEHIT1, false, true);
          break;
        case SMainSystems::ceMainECM:
        case SMainSystems::ceMainScanner:
          g_pcSound->Play(ceSoundOFF1, false, true);
          break;
      }
      aiHits[iRow][iPlace]--;
      if (s_aiHitSystems[iRow][iPlace] == SMainSystems::ceMainMissiles) {
        // a hit missile mount is no longer armed
        GetFirstMount(OBJCLASS_MISSILE);
        CMountSystemData* pcMount =
            (CMountSystemData*)GetFirstMount(OBJCLASS_MISSILE);
        if (pcMount) {
          CMountSlot* pcSlot = pcMount->FindSlot(OBJCLASS_MISSILE);
          pcSlot->AddLoaded(0);
#if AOA_VERSION >= AOA_2_8_2
          pcMount->SetArmed(false);
#else
          pcMount->m_bArmed = false;
#endif
        }
      } else if (s_aiHitSystems[iRow][iPlace] == SMainSystems::ceMainGun) {
        // any of the guns
        int iGuns = GetGroupSize(ceSystemGun);
        if (iGuns)
          m_psMain->m_apcSystems[s_aiHitSystems[iRow][iPlace]] =
#if AOA_VERSION >= AOA_2_8_2
              GetSystem(ceSystemGun, g_pcRandom->RandUpTo(iGuns - 1));
#else
              GetSystem(ceSystemGun, g_pcRandom->RandRange(0, iGuns - 1));
#endif
      }
#if AOA_VERSION >= AOA_2_8_2
      CShipSystem* pcSystem =
          m_psMain->m_apcSystems[s_aiHitSystems[iRow][iPlace]];
#else
      CShipSystem* pcSystem = GetMain(s_aiHitSystems[iRow][iPlace]);
#endif
      if (pcSystem) pcSystem->Hit();
    }
  }
}

#if AOA_VERSION >= AOA_2_9_2
#define SURFACE_DAMAGE_PART 0.5f
#define HIT_COUNT_UNKNOWN -1
#define HIT_TABLE_END -1

struct SHitShare {
  int m_iSystem;
  int m_iMost;  // damage that one hit of it takes
};

// the systems that every hit of a large ship reaches
// GLOBAL: AOA_2_9_2 0x5DB36C
static int s_aiSurfaceSystems[] = {
    ceSystemHull,        ceSystemMissile,      ceSystemShield,
    ceSystemExternalPod, ceSystemExternalFuel, ceSystemRackMount,
    HIT_TABLE_END,
};
// GLOBAL: AOA_2_9_2 0x5DB388
static SHitShare s_asHitShares[] = {
    {ceSystemPowerPlant, 6},
    {ceSystemEngine, 6},
    {ceSystemHyperDrive, 7},
    {ceSystemInternalFuel, 1},
    {ceSystemShieldGenerator, 1},
    {ceSystemScanner, 8},
    {ceSystemECM, 8},
    {ceSystemCommunication, 10},
    {ceSystemCargo, 1},
    {ceSystemHangar, 1},
    {ceSystemGun, 1},
    {ceSystemInternalHull, 3},
    {ceSystemMissileLauncher, 1},
    {ceSystemGravDrive, 5},
    {ceSystemIDrive, 5},
    {ceSystemEWCenter, 8},
    {ceSystemBridge, 10},
    {ceSystemFlagBridge, 10},
    {ceSystemAuxCon, 15},
    {ceSystemReactor, 7},
    {HIT_TABLE_END, HIT_TABLE_END},
};
// GLOBAL: AOA_2_9_2 0x5DB430
static int s_iHitShares = HIT_COUNT_UNKNOWN;
// GLOBAL: AOA_2_9_2 0x5DB434
static int s_iSurfaceSystems = HIT_COUNT_UNKNOWN;

static inline int PickSurfaceSystem() {
  return s_aiSurfaceSystems[g_pcRandom->RandInside(-1, s_iSurfaceSystems)];
}

// FUNCTION: AOA_2_9_2 0x4D8E70
// ?DamageSystems@CShipSystemManager@@QAEXMHM@Z
void CShipSystemManager::DamageSystems(float fDamage, int iMost,
                                       float fPercent) {
  if (s_iHitShares == HIT_COUNT_UNKNOWN) {
    s_iHitShares = 0;
    while (s_asHitShares[s_iHitShares].m_iSystem != HIT_TABLE_END)
      s_iHitShares++;
  }
  if (s_iSurfaceSystems == HIT_COUNT_UNKNOWN) {
    s_iSurfaceSystems = 0;
    while (s_aiSurfaceSystems[s_iSurfaceSystems] != HIT_TABLE_END)
      s_iSurfaceSystems++;
  }
  m_cSystems.GetCount();
  int iSystems = 0;
  for (CPtrDNode<CShipSystem>* pcNode = m_cSystems.m_pcFirstNode; pcNode;
       pcNode = pcNode->m_pcNext)
    iSystems++;
  fPercent = fPercent / PERCENT_PER_WHOLE;
  // half of it hits the outside
  CShipSystem* pcSystem = Get(PickSurfaceSystem());
  fDamage *= SURFACE_DAMAGE_PART;
  if (pcSystem) pcSystem->LoseLevel((int)fDamage);
  // the rest goes inside
  for (int iHit = 0; fDamage > 0.0f && iHit++ < iMost;) {
    int iShare = g_pcRandom->RandInside(-1, s_iHitShares);
    pcSystem = Get(s_asHitShares[iShare].m_iSystem);
    if (pcSystem) {
      float fShare = (float)s_asHitShares[iShare].m_iMost;
      if (fDamage < fShare) break;
      float fLoss = fDamage / fShare * fShare * fPercent;
      fDamage -= fLoss;
      pcSystem->LoseLevel((int)fLoss);
    }
  }
}
#endif

#if AOA_VERSION < AOA_2_9_2
// GUESS: not in the exe, the linker dropped it. Known from: "ECM" stands behind
// the texts of DoDamage. Made up: the rest.
void SetECMName(CStr& rcName) { rcName = "ECM"; }
#endif

// FUNCTION: AOA_2_8_0 0x4DA6A0
// ?FindMainSystems@CShipSystemManager@@QAEXXZ
void CShipSystemManager::FindMainSystems() {
  for (int i = 0; i < SMainSystems::ceCount; i++)
    m_psMain->m_apcSystems[i] = NULL;
  m_psMain->m_apcSystems[SMainSystems::ceMainHull] = Get(ceSystemHull);
  m_psMain->m_apcSystems[SMainSystems::ceMainECM] = Get(ceSystemECM);
  m_psMain->m_apcSystems[SMainSystems::ceMainScanner] = Get(ceSystemScanner);
  m_psMain->m_apcSystems[SMainSystems::ceMainEngine] = Get(ceSystemEngine);
  m_psMain->m_apcSystems[SMainSystems::ceMainShieldGen] =
      Get(ceSystemShieldGenerator);
  m_psMain->m_apcSystems[SMainSystems::ceMainPowerPlant] =
      Get(ceSystemPowerPlant);
  m_psMain->m_apcSystems[SMainSystems::ceMainCommunication] =
      Get(ceSystemCommunication);
  m_psMain->m_apcSystems[SMainSystems::ceMainInternalHull] =
      Get(ceSystemInternalHull);
}

// emitted here from headers
// FUNCTION: AOA_2_8_0 0x4C7870
// ??8@YA_NABVCStr@@PBD@Z

// Folded with 0x4F0BC0 in the exe.
bool CShipSystem::IsActive() { return true; }

// only in 2.9.2 at a place of their own
// SYNTHETIC: AOA_2_9_2 0x4D9960
// ??_G?$CClassLinker@VCShipSystem@@@@UAEPAXI@Z
// SYNTHETIC: AOA_2_9_2 0x4DA100
// ??_G?$CPtrDataList@VCShipSystem@@@@QAEPAXI@Z
// TEMPLATE: AOA_2_9_2 0x4DA410
// ?DeleteFree@?$CIndexList@V?$CPtrDataList@VCShipSystem@@@@@@QAEXXZ
// TEMPLATE: AOA_2_9_2 0x4D9BA0
// ?Set@?$CVarArray@USSystemConfigEntry@@@@QAEXIPBUSSystemConfigEntry@@@Z
