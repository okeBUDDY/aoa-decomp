// A ship's systems (hull, shields, engines, guns, ...) and the list that
// holds them (Z:\Src\AoADBaseCode\AoA_ShipSystem.cpp).
#ifndef AOA_SHIPSYSTEM_HPP
#define AOA_SHIPSYSTEM_HPP

#include "IndexList.hpp"
#include "LifeLinker.hpp"
#include "LinkList.hpp"
#include "MultiConfig.hpp"
#include "PtrDList.hpp"
#include "Str.hpp"
#include "VarArray.hpp"

// The types of ship systems, CShipSystem::m_iType. CShipSystem::AddTypeName
// gives their names; ceSystemShield, ceSystemScanner, ceSystemECM,
// ceDepricated16 and ceSystemLast stand in the exe's texts. CShipSystem::Create
// makes 0xD, 0xE and 0x11 a gun too.
#define ceSystemPowerPlant 0x0
#define ceSystemEngine 0x1
#define ceSystemHyperDrive 0x2
#define ceSystemInternalFuel 0x3
#define ceSystemShield 0x4
#define ceSystemShieldGenerator 0x5
#define ceSystemHull 0x6
#define ceSystemScanner 0x7
#define ceSystemECM 0x8
#define ceSystemCommunication 0x9
#define ceSystemCargo 0xA
#define ceSystemHangar 0xB
#define ceSystemGun 0xC  // CGunSystemData
// only as a gun's type (CGunSystemData::m_dwGunType)
#define ceSystemCannon 0xD
#define ceSystemTurret 0x11  // the same
#define ceSystemMissile 0xF  // CMissileSystemData
#define ceDepricated16 0x10
#define ceSystemExternalPod 0x12
#define ceSystemExternalFuel 0x13
#define ceSystemRackMount 0x14  // CMountSystemData
#define ceSystemInternalHull 0x15
#define ceSystemMissileLauncher 0x16
#define ceSystemGravDrive 0x17
#define ceSystemIDrive 0x18
#define ceSystemEWCenter 0x19
#define ceSystemBridge 0x1A
#define ceSystemFlagBridge 0x1B
#define ceSystemAuxCon 0x1C
#define ceSystemReactor 0x1D
#define ceSystemLast 0x1E  // number of system types
#define ceSystemNone 0x1F  // of a new CShipSystem

// CMountSystemData::m_dwTypes
#define MOUNT_TAKES_GUNS 0x01u
#define MOUNT_TAKES_TURRETS 0x02u
#define MOUNT_TAKES_MISSILES 0x04u
#define MOUNT_TAKES_FIGHTERS 0x08u
#define MOUNT_TAKES_BOMBERS 0x10u

// The classes of objects (CSceneObj::m_iObjClass, CMountSlot::m_iType); the
// words are those of the records in the game's AoAObjects.odb; the log of
// build 2.7.1 has the same ones, with Gunboat and Big Ship for 0x5001 and
// 0x5002
#define OBJCLASS_FIGHTER 0x5000
#define OBJCLASS_BOMBER 0x5001
#define OBJCLASS_CAPSHIP 0x5002
#define OBJCLASS_MISSILE 0x5003
#define OBJCLASS_TURRET 0x5004
#define OBJCLASS_GUN 0x5005  // no object has it
#define OBJCLASS_MINE_POD1 0x5006
#define OBJCLASS_MINE_POD2 0x5007
#define OBJCLASS_MINE_POD3 0x5008
#define OBJCLASS_TRANSPORT_POD 0x5009
#define OBJCLASS_ENERGY_MODULE_POD 0x500A
#define OBJCLASS_GUN_POD 0x500B
#define OBJCLASS_CANNON_POD 0x500C
#define OBJCLASS_GRAVITY_BOOST_POD 0x500D
#define OBJCLASS_SHIELD_BOOST_POD 0x500E
#define OBJCLASS_REPAIR_BOOST_POD 0x500F
#define OBJCLASS_CHAFF_POD 0x5010
#define OBJCLASS_DECOY_POD1 0x5011
#define OBJCLASS_DECOY_POD2 0x5012
#define OBJCLASS_ECM_POD 0x5013
#define OBJCLASS_ECCM_POD 0x5014
#define OBJCLASS_FUEL_POD 0x5015
#define OBJCLASS_TURRET_MINE_GUN 0x5016
#define OBJCLASS_ENTANGLE_GUN 0x5017
#define OBJCLASS_NUKE_POD 0x5018
#define OBJCLASS_MOD_POD 0x5019
#define OBJCLASS_SHIELD_ENFORCER_POD 0x501A
// a gun in the original's code too, but nothing says which kind
#define ceSystemOtherGun 0xE
#define NO_SYSTEM_ID 0xFFFFu
// the drawn power moves by such a part of its maximum in a second
#define SHIELD_POWER_STEPS 10.0f
#define RADIATION_SHIELD_LOSS 0.1f  // levels a second
#define SHIELD_REFILL_RATE 0.1f     // levels a second at full power

// The gun part of a system record or definition (packed, 0x15 bytes).
#pragma pack(push, 1)
struct SGunSystemRec {
  char cGrade;                   // +0x00
  short sHeatPerShot;            // +0x01
  short sCooling;                // +0x03
  short sHeatWarm;               // +0x05
  short sHeatHigh;               // +0x07
  unsigned short usUnused;       // +0x09
  unsigned short usCracking;     // +0x0B
  float fDeharm;                 // +0x0D
  unsigned short usMuzzleSpeed;  // +0x11
  unsigned short usShotLife;     // +0x13
};
#pragma pack(pop)

// The definition record a system is set up from and saved to
// (SetDefinition / GetDefinition). 0x11C bytes; nothing reads the end of it.
struct SShipSystemDef {
  int eSystemType;             // +0x00 (original name)
  float m_fMax;                // +0x04
  float m_fMaxCharge;          // +0x08
  float m_fDesiredCharge;      // +0x0C
  float m_fBaseCharge;         // +0x10
  float m_fMaxChargePerSec;    // +0x14
  float m_fMinChargeRequired;  // +0x18
  SGunSystemRec m_sGuns;       // +0x1C gun systems only
  BYTE m_abPadding[0xEB];      // +0x31
};

// The system record from the object database (CShipSystem::Load).
struct SShipSystemRec {
  int m_iType;                 // +0x00
  float m_fMax;                // +0x04
  float m_fMaxCharge;          // +0x08
  DWORD m_dwUnused;            // +0x0C
  float m_fDesiredCharge;      // +0x10
  float m_fBaseCharge;         // +0x14
  DWORD m_dwUnusedB;           // +0x18
  float m_fMaxChargePerSec;    // +0x1C
  float m_fMinChargeRequired;  // +0x20
  DWORD m_adwUnused[2];        // +0x24
  BYTE m_abGuns[1];            // +0x2C start of the gun record (SGunSystemRec)
};

// A system's running state (GetState).
struct SShipSystemState {
  float m_fMax;                   // +0x00
  float m_fMaxCharge;             // +0x04
  float m_fDesiredCharge;         // +0x08
  float m_fBaseCharge;            // +0x0C
  float m_fMaxChargePerSec;       // +0x10
  float m_fMinChargeRequired;     // +0x14
  float m_fCurrentCharge;         // +0x18
  float m_fLevel;                 // +0x1C
  float m_fPowerAppliedThisTick;  // +0x20
  float m_fMaxThisTick;           // +0x24
  bool m_bEnabled;                // +0x28
};

// How one system is set up in a configuration.
struct SSystemConfigEntry {
  SSystemConfigEntry() {
    m_iType = ceSystemNone;
    m_iGrade = 0;
    m_uId = NO_SYSTEM_ID;
  }
  SSystemConfigEntry& operator=(const SSystemConfigEntry& rsOther) {
    m_cName = rsOther.m_cName;
    m_fDesiredCharge = rsOther.m_fDesiredCharge;
    m_fBaseCharge = rsOther.m_fBaseCharge;
    m_iType = rsOther.m_iType;
    m_iGrade = rsOther.m_iGrade;
    m_uId = rsOther.m_uId;
    return *this;
  }

  CStr m_cName;            // +0x00
  int m_iType;             // +0x0C ceSystem...
  int m_iGrade;            // +0x10 a gun's grade, 0 for others
  unsigned int m_uId;      // +0x14 CShipSystem::m_dwId
  float m_fDesiredCharge;  // +0x18
  float m_fBaseCharge;     // +0x1C
};

#define SYSTEMCONFIGID 0x333C0000u  // the original's name (assert text)
#define SYSTEMCONFIG_VERSION 0x333C0005u

// How a ship's systems are set up (the "WEAPONCONFIG" of a player's ship).
class CSystemConfig {
 public:
  CSystemConfig();  // 0x4D19B0
  void Save(CPtrDataList<class CShipSystem>&
                rcSystems);  // 0x4D19E0 take the settings of these systems
  void Apply(CPtrDataList<class CShipSystem>&
                 rcSystems);  // 0x4D1AA0 set them up, in this order
  void Write(class CDataStream& rcStream);                       // 0x4D1EF0
  void Read(class CDataStream& rcStream);                        // 0x4D23F0
  void ReadOld(class CDataStream& rcStream, unsigned int uVer);  // 0x4D2760

  CVarArray<SSystemConfigEntry> m_cEntries;  // +0x00
  int m_iGunGroup;                           // +0x14 the gun group in use
  unsigned int m_uId;                        // +0x18 its number
};

#include "ClassLinker.hpp"

// What a system tells its views (CShipSysView)
#define SYSVIEW_ALL 0    // any change (0 of CClassLinker::NotifyViews)
#define SYSVIEW_STATE 1  // its level, power or orders: OnState

// What a CShipSystemManager tells its links (CTargetWindow::OnNotify)
#define SYSTEMSLINK_CLEARED 1u  // it has no systems any more
#define SYSTEMSLINK_CHANGED 2u  // it has a new list
class CShipSystem;
typedef CClassLinker<CShipSystem> CSceneObjBase;

// The name a system carries, a plain base at +0x60 (FindByName).
class CShipSysName {
 public:
  CShipSysName(const char* pcName = NULL) {
    if (pcName) m_cName.Set(pcName);
  }
  CStr m_cName;  // +0x00
  const CStr& GetName() const { return m_cName; }
};

// The values of the links between a system and the model item it is.
enum {
  ceLinkSystemItem =
      0x51870005,  // from the system or its targeting AI to the item
  ceLinkItemSystem = 0x51870004  // from the item to its system
};

// The model item that a system is, by name and type.
struct SSystemItem {
  CStr m_cName;    // +0x00
  DWORD m_dwType;  // +0x0C 0 for a dummy

  SSystemItem() { m_dwType = 0u; }
};

#define ANY_SYSTEM (-1)  // as the group to look for

// of its maximum, how much of a hit a system keeps from the next one
#define SOAK_PART 0.05f

// One of a ship's systems. MSVC places the bases with vtables first, so the
// declaration order (name first) gives the original's layout and the
// original's destruction order (life linker, scene object, then name).
// VTABLE: AOA_2_8_0 0x59DF88 CLifeLinkItem
// VTABLE: AOA_2_8_0 0x59DF9C CClassLinker<CShipSystem>
class CShipSystem : public CShipSysName,
                    public CSceneObjBase,
                    public CLifeLinkItem {
 public:
  void SetLevel(float fLevel) { m_fLevel = fLevel; }
  void Hit() {
    if (m_fLevel >= 1.0f)
      m_fLevel -= 1.0f;
    else
      m_fLevel = 0;
  }
#if AOA_VERSION >= AOA_2_9_2
  void LoseLevel(int iLoss) {
    float fLoss = (float)iLoss;
    if (fLoss <= m_fLevel)
      m_fLevel -= fLoss;
    else
      m_fLevel = 0;
  }
#endif
  void LinkItem(class CGfxItemBase* pcItem);  // inline in LinkGfxItems
  CShipSystem();
  virtual ~CShipSystem();                                              // slot 0
  virtual void UpdateView(CView* pcGenView, int iWhat, int iSubject);  // slot 6
  virtual bool IsGunSystem();                                          // slot 7
  virtual void Load(const SShipSystemRec* pcRec);                      // slot 8
  virtual void SetDefinition(const SShipSystemDef* pcDef);             // slot 9
  virtual void SetEnabled(bool bEnabled);               // slot 10
  virtual void GetDefinition(SShipSystemDef* pcDef);    // slot 11
  virtual void Reset();                                 // slot 12
  virtual float GetPower(float fTime) { return 0.0f; }  // slot 13
  // slot 14, takes a hit: cracking hurts the hull and the systems, deharm the
  // shields (names from log texts)
  virtual bool TakeDamage(float* pfPercent, float* pfCracking, float* pfDeharm);
  virtual void Write(class CDataStream* pcStream);  // slot 15 0x4D3220
  virtual void Read(class CDataStream* pcStream);   // slot 16 0x4D35B0
  virtual void CopyFrom(CShipSystem* pcSrc,
                        bool bAll);  // slot 17 bAll: its ID and its item too
  virtual void Drain(float fTime, float* pfUsed, float* pfWanted);  // slot 18
  virtual float Charge(float fAvail);  // slot 19 takes what it can of fAvail
  virtual void Tick(float fTime);      // slot 20 0x4D4580

  // TakeDamage of the systems that always tell the share of the level lost
  bool SoakDamage(float* pfPercent, float* pfCracking) {
    if (m_fLevel <= 0.0f) return false;
    float fAbsorb = m_fMax * SOAK_PART;
    if (fAbsorb > *pfCracking) fAbsorb = *pfCracking;
    float fOld = m_fLevel;
    m_fLevel -= *pfCracking;
    *pfCracking -= fAbsorb;
    *pfPercent = (fOld - m_fLevel) / fOld * PERCENT_PER_WHOLE;
    return true;
  }
  void Init() { Reset(); }
  void GetState(SShipSystemState* pcState);
  bool ReadOldBlock(class CDataStream* pcStream,
                    unsigned int uVer);  // 0x4D39F0 versions 2 and 3
  // append what kind of system it is to rcName
  void AddTypeName(CStr& rcName, bool bShort);  // 0x4D3CA0
  static CShipSystem* Create(const char* pszName, unsigned int eType);
  bool IsActive();  // 0x4F0BC0 always
  bool IsAutoRepair() const { return m_bAutoRepair; }
  bool IsRepairing() const { return m_bRepair; }
  float GetMax() const { return m_fMax; }
  DWORD GetId() const { return m_dwId; }
  float GetDesiredCharge() const { return m_fDesiredCharge; }
  float GetBaseCharge() const { return m_fBaseCharge; }
  float GetMaxCharge() const { return m_fMaxCharge; }
  float GetCurrentCharge() const { return m_fCurrentCharge; }
  float GetMinChargeRequired() const { return m_fMinChargeRequired; }
  float GetMaxChargePerSec() const { return m_fMaxChargePerSec; }
  float GetLevel() const { return m_fLevel; }
  void SetDesiredCharge(float f) { m_fDesiredCharge = f; }
  void SetBaseCharge(float f) { m_fBaseCharge = f; }

  // The names of the charges are the original's: build 2.7.1 kept a function
  // (0x53D340) that writes them to the log, one after the other.
  float m_fMax;                // +0x6C
  float m_fMaxCharge;          // +0x70 most energy it holds
  float m_fMaxChargePerSec;    // +0x74 what the power plant gives
  float m_fMinChargeRequired;  // +0x78 the least it draws
  float m_fDesiredCharge;  // +0x7C what it should draw in the end (ceDivWant)
  float m_fBaseCharge;     // +0x80 what it draws now, or what is drawn from the
                           // power plant
  float m_fCurrentCharge;  // +0x84 energy it holds; of a shield, scanner or ECM
                           // what it got per second
  float m_fLevel;          // +0x88 what is left (m_fMax when full)
  float m_fPowerAppliedThisTick;  // +0x8C energy it got
  float m_fMaxThisTick;           // +0x90 most it can take
  bool m_bEnabled;                // +0x94
  // +0x95 repaired until the repair points run out (Repair box)
  bool m_bRepair;
  bool m_bAutoRepair;       // +0x96 repaired while there are more than
                            // m_fAutoRepairPoint (Auto box)
  bool m_bGetsRepair;       // +0x97 only within RepairSystems
  bool m_bInHeatZone;       // +0x98 a gun cools at half the rate
  bool m_bInRadiationZone;  // +0x99 the shield weakens
  int m_iType;              // +0x9C ceSystem...
  DWORD m_dwSystemId;       // +0xA0
  DWORD m_dwId;             // +0xA4
  bool m_bCustom;  // +0xA8 false: its values come from the type of its name
                   // (LoadSystemTypes)
  // The next four only stand in the object database
  CStr m_cModel;  // +0xAC of a gun ("G-360", "T-650"); of a missile and a rack
                  // its type, "1" to "4"
  DWORD m_dwUnusedFlags;  // +0xB8 always 15
  // +0xBC of a missile: 10 of type I, 15 II, 20 III; of a gun its
  // grade
  DWORD m_dwSize;
  DWORD m_dwRoom;  // +0xC0 of a rack, in the same measure: IIA 15, IIB 30
  // +0xC4 (the factory news 0xD4 bytes for a plain system)
  SSystemItem m_sItem;
};

// The graphics object that shows a system (the name is from log texts).
inline class CGfxObj* GetGfxLink(CShipSystem* pcSystem) {
  return (class CGfxObj*)pcSystem->GetLinkByData(ceLinkSystemItem);
}

#define CHARGE_PART 0.25f  // of the energy still missing, taken at once
#define CHARGE_LEAST 0.2f  // but at least this part of the capacity

// how fast shields refill, reset by each new shield system
extern float g_fShieldScale;

// Vtable 0x59E4B0: soaks damage whole and scales it up once below half.
// VTABLE: AOA_2_8_0 0x59E49C CLifeLinkItem
// VTABLE: AOA_2_8_0 0x59E4B0 CClassLinker<CShipSystem>
class CShieldSystemData : public CShipSystem {
 public:
  CShieldSystemData() { g_fShieldScale = 1.0f; }
  virtual void Drain(float fTime, float* pfUsed, float* pfWanted);
  virtual void Tick(float fTime);
  virtual bool TakeDamage(float* pfPercent, float* pfCracking, float* pfDeharm);

  float m_fLeastEnergy;  // +0xD4 it loses no more in this tick (Drain)
};

inline void CShieldSystemData::Drain(float fTime, float* pfUsed,
                                     float* pfWanted) {
  if (!m_bEnabled) {
    *pfUsed = 0.0f;
  } else {
    m_fPowerAppliedThisTick = fTime * m_fMinChargeRequired;
    *pfUsed = fTime * m_fBaseCharge;
  }
  *pfWanted = 0.0f;
  float fStep = fTime * m_fMaxChargePerSec / SHIELD_POWER_STEPS;
  float fBase = fTime * m_fCurrentCharge;
  m_fMaxThisTick = fTime * m_fDesiredCharge;
  if (m_fMaxThisTick > fBase) {
    if (m_fMaxThisTick - fBase > fStep) m_fMaxThisTick = fBase + fStep;
  } else if (fBase - m_fMaxThisTick > fStep) {
    m_fMaxThisTick = fBase - fStep * 2;
  }
  m_fLeastEnergy = m_fMaxThisTick - fStep * 2;
  m_fCurrentCharge = fTime * m_fBaseCharge;
  m_fPowerAppliedThisTick += m_fCurrentCharge - fTime * m_fMinChargeRequired;
  *pfWanted = m_fMaxThisTick - m_fCurrentCharge;
}

// Turns the drawn amount into a rate; while it runs over half of m_fMaxCharge
// and the level is not full, the level refills by the current scale.
inline void CShieldSystemData::Tick(float fTime) {
  if (m_fCurrentCharge < m_fLeastEnergy) m_fCurrentCharge = m_fLeastEnergy;
  float fRate = m_fCurrentCharge / fTime;
  m_fCurrentCharge = fRate;
  if (m_bInRadiationZone) m_fLevel = m_fLevel - fTime * RADIATION_SHIELD_LOSS;
  if (m_fMaxCharge * 0.5f < fRate && m_fLevel < m_fMax) {
    if (g_fShieldScale == 1.0f)
      m_fLevel +=
          fRate / m_fMaxCharge * g_fShieldScale * fTime * SHIELD_REFILL_RATE;
    else if (g_fShieldScale > 1.0f)
      m_fLevel += g_fShieldScale * fTime * SHIELD_REFILL_RATE;
  }
  if (m_fLevel > m_fMax) m_fLevel = m_fMax;
  NotifyViews(SYSVIEW_STATE, 0);
}

inline bool CShieldSystemData::TakeDamage(float* pfPercent, float* pfCracking,
                                          float* pfDeharm) {
#if AOA_VERSION >= AOA_2_9_2
  // switched off; the constants below still count in the files (docs/pch.md)
  return true;
#endif
  if (m_fLevel <= 0.0f) return false;
  if (*pfDeharm > m_fLevel) {
    m_fLevel = 0.0f;
    *pfDeharm = 0.0f;
    return true;
  }
  m_fLevel -= *pfDeharm;
  if (m_fLevel < m_fMax * 0.5f)
    *pfCracking *= (1.0f - m_fLevel / m_fMax) + 1.0f;
  return true;
}

// Vtable 0x59E3E0: drains at its own rate.
// VTABLE: AOA_2_8_0 0x59E3CC CLifeLinkItem
// VTABLE: AOA_2_8_0 0x59E3E0 CClassLinker<CShipSystem>
class CEngineSystemData : public CShipSystem {
 public:
  virtual void Drain(float fTime, float* pfUsed, float* pfWanted);
  virtual float Charge(float fAvail);
};

inline void CEngineSystemData::Drain(float fTime, float* pfUsed,
                                     float* pfWanted) {
  if (!m_bEnabled)
    *pfUsed = 0.0f;
  else {
    m_fPowerAppliedThisTick = fTime * m_fMinChargeRequired;
    *pfUsed = fTime * m_fBaseCharge;
  }
  *pfWanted = 0.0f;
  float fCharge = fTime * m_fMaxCharge;
  m_fMaxThisTick = fCharge;
  fTime *= m_fBaseCharge;
  if (m_fMaxCharge <= m_fBaseCharge)
    m_fPowerAppliedThisTick = fCharge;
  else {
    *pfWanted = fCharge - fTime;
    m_fPowerAppliedThisTick = fTime;
  }
}

// Like CShipSystem::Charge, but what it takes does not add to m_fCurrentCharge.
inline float CEngineSystemData::Charge(float fAvail) {
  float fAmount;
  if (!m_bEnabled)
    fAmount = 0.0f;
  else {
    float fRoom = m_fMaxThisTick - m_fPowerAppliedThisTick;
    fAmount = fRoom * CHARGE_PART;
    float fMin = m_fMaxCharge * CHARGE_LEAST;
    if (fAmount < fMin) fAmount = fMin;
    if (fAmount > fAvail) fAmount = fAvail;
    if (fAmount > fRoom) fAmount = fRoom;
    m_fCurrentCharge += fAmount;
    m_fPowerAppliedThisTick += fAmount;
  }
  m_fCurrentCharge -= fAmount;
  return fAmount;
}

// type 7: one extra member.
// VTABLE: AOA_2_8_0 0x59E2FC CLifeLinkItem
// VTABLE: AOA_2_8_0 0x59E310 CClassLinker<CShipSystem>
class CScannerSystemData : public CShipSystem {
 public:
  CScannerSystemData() { m_fCap = 0; }
  virtual void Drain(float fTime, float* pfUsed, float* pfWanted);
  virtual void Tick(float fTime);  // 0x4D6F00 (folded with CECMSystemData's)

  float m_fCap;  // +0xD4 most m_fMaxThisTick gets a second
};

inline void CScannerSystemData::Drain(float fTime, float* pfUsed,
                                      float* pfWanted) {
  if (!m_bEnabled) {
    *pfUsed = 0.0f;
  } else {
    m_fPowerAppliedThisTick = fTime * m_fMinChargeRequired;
    *pfUsed = fTime * m_fBaseCharge;
  }
  *pfWanted = 0.0f;
  float fStep = fTime * m_fMaxChargePerSec;
  float fBase = fTime * m_fCurrentCharge;
  float fWant = fTime * m_fDesiredCharge;
  float fCap = fTime * m_fCap;
  if (fWant > fCap)
    m_fMaxThisTick = fCap;
  else
    m_fMaxThisTick = fWant;
  if (m_fMaxThisTick > fBase && m_fMaxThisTick - fBase > fStep)
    m_fMaxThisTick = fBase + fStep;
  m_fCurrentCharge = fTime * m_fBaseCharge;
  m_fPowerAppliedThisTick += m_fCurrentCharge - fTime * m_fMinChargeRequired;
  *pfWanted = m_fMaxThisTick - m_fCurrentCharge;
}

inline void CScannerSystemData::Tick(float fTime) {
  m_fCurrentCharge = m_fCurrentCharge / fTime;
  NotifyViews(SYSVIEW_STATE, 0);
}

// The I drive. Five classes (vtables 0x59E0A0-0x59E240) share this slot 14.
// VTABLE: AOA_2_8_0 0x59E08C CLifeLinkItem
// VTABLE: AOA_2_8_0 0x59E0A0 CClassLinker<CShipSystem>
class CIDriveSystemData : public CShipSystem {
 public:
  virtual bool TakeDamage(float* pfPercent, float* pfCracking, float* pfDeharm);
};

inline bool CIDriveSystemData::TakeDamage(float* pfPercent, float* pfCracking,
                                          float* pfDeharm) {
  return SoakDamage(pfPercent, pfCracking);
}

// A system whose slot 13 scales by the level left and that takes no charge
// (the power plant). Its Charge is CShipSystem::GetPower's body,
// folded by the linker.
// VTABLE: AOA_2_8_0 0x59E434 CLifeLinkItem
// VTABLE: AOA_2_8_0 0x59E448 CClassLinker<CShipSystem>
class CPowerPlantSystemData : public CShipSystem {
 public:
  virtual float GetPower(float fTime);
  virtual float Charge(float fAvail);
};

inline float CPowerPlantSystemData::GetPower(float fTime) {
  return (m_fLevel / m_fMax) * (fTime * m_fMaxChargePerSec);
}

// Scaled systems take no charge.
inline float CPowerPlantSystemData::Charge(float fAvail) { return 0.0f; }

// VTABLE: AOA_2_8_0 0x59E1C4 CLifeLinkItem
// VTABLE: AOA_2_8_0 0x59E1D8 CClassLinker<CShipSystem>
class CEWCenterSystemData : public CShipSystem {
 public:
  virtual bool TakeDamage(float* pfPercent, float* pfCracking, float* pfDeharm);
};

inline bool CEWCenterSystemData::TakeDamage(float* pfPercent, float* pfCracking,
                                            float* pfDeharm) {
  return SoakDamage(pfPercent, pfCracking);
}

// VTABLE: AOA_2_8_0 0x59E15C CLifeLinkItem
// VTABLE: AOA_2_8_0 0x59E170 CClassLinker<CShipSystem>
class CFlagBridgeSystemData : public CShipSystem {
 public:
  virtual bool TakeDamage(float* pfPercent, float* pfCracking, float* pfDeharm);
};

inline bool CFlagBridgeSystemData::TakeDamage(float* pfPercent,
                                              float* pfCracking,
                                              float* pfDeharm) {
  return SoakDamage(pfPercent, pfCracking);
}

// The other four with that slot 14 (vtables 0x59E108, 0x59E170, 0x59E1D8,
// 0x59E240: grav drive, flag bridge, EW center, aux con). None derives from
// another: the destructor of the first stands behind theirs. The linker folds
// the five equal functions.
// VTABLE: AOA_2_8_0 0x59E0F4 CLifeLinkItem
// VTABLE: AOA_2_8_0 0x59E108 CClassLinker<CShipSystem>
class CGravDriveSystemData : public CShipSystem {
 public:
  virtual bool TakeDamage(float* pfPercent, float* pfCracking, float* pfDeharm);
};

inline bool CGravDriveSystemData::TakeDamage(float* pfPercent,
                                             float* pfCracking,
                                             float* pfDeharm) {
  return SoakDamage(pfPercent, pfCracking);
}

// The ECM: its own drain (0x4D6E20) and slot 20 (0x4D6F00).
// VTABLE: AOA_2_8_0 0x59E364 CLifeLinkItem
// VTABLE: AOA_2_8_0 0x59E378 CClassLinker<CShipSystem>
class CECMSystemData : public CShipSystem {
 public:
  virtual void Drain(float fTime, float* pfUsed, float* pfWanted);
  virtual void Tick(float fTime);
};

inline void CECMSystemData::Drain(float fTime, float* pfUsed, float* pfWanted) {
  if (!m_bEnabled) {
    *pfUsed = 0.0f;
  } else {
    m_fPowerAppliedThisTick = fTime * m_fMinChargeRequired;
    *pfUsed = fTime * m_fBaseCharge;
  }
  *pfWanted = 0.0f;
  float fStep = fTime * m_fMaxChargePerSec;
  float fBase = fTime * m_fCurrentCharge;
  m_fMaxThisTick = fTime * m_fDesiredCharge;
  if (m_fMaxThisTick > fBase) {
    if (m_fMaxThisTick - fBase > fStep) m_fMaxThisTick = fBase + fStep;
  } else if (fBase - m_fMaxThisTick > fStep) {
    m_fMaxThisTick = fBase - fStep;
  }
  m_fCurrentCharge = fTime * m_fBaseCharge;
  m_fPowerAppliedThisTick += m_fCurrentCharge - fTime * m_fMinChargeRequired;
  *pfWanted = m_fMaxThisTick - m_fCurrentCharge;
}

inline void CECMSystemData::Tick(float fTime) {
  m_fCurrentCharge = m_fCurrentCharge / fTime;
  NotifyViews(SYSVIEW_STATE, 0);
}

// The reactor behaves like the power plant.
// VTABLE: AOA_2_8_0 0x59E294 CLifeLinkItem
// VTABLE: AOA_2_8_0 0x59E2A8 CClassLinker<CShipSystem>
class CReactorSystemData : public CShipSystem {
 public:
  virtual float GetPower(float fTime);
  virtual float Charge(float fAvail);
};

// Same as CPowerPlantSystemData; folded by the linker.
inline float CReactorSystemData::GetPower(float fTime) {
  return (m_fLevel / m_fMax) * (fTime * m_fMaxChargePerSec);
}

inline float CReactorSystemData::Charge(float fAvail) { return 0.0f; }

// VTABLE: AOA_2_8_0 0x59E22C CLifeLinkItem
// VTABLE: AOA_2_8_0 0x59E240 CClassLinker<CShipSystem>
class CAuxConSystemData : public CShipSystem {
 public:
  virtual bool TakeDamage(float* pfPercent, float* pfCracking, float* pfDeharm);
};

inline bool CAuxConSystemData::TakeDamage(float* pfPercent, float* pfCracking,
                                          float* pfDeharm) {
  return SoakDamage(pfPercent, pfCracking);
}

class CSceneObj;
class CShipSystemManager;
// One attachment slot of a mount (MountSystemData.cpp, vtable 0x59E5E4).
// It is linked to the object type it holds.
class CMountSystemData;
enum {
  MOUNTSLOTID = 0x8097DA7Au,
  MOUNTSLOTVER = 0x10001
};  // the slot's data block
enum { MOUNTLINK_TYPE = 0xA7870001u };   // the slot's link to the type it holds
enum { MOUNTLINK_OWNER = 0xA7870002u };  // the slot's link to its mount
// VTABLE: AOA_2_8_0 0x59E5E4
class CMountSlot : public CLifeLinker {
 public:
  // the type it held went away (slot 1)
  virtual void OnUnlink(unsigned long dwOwnerId, unsigned long dwData,
                        bool bByPartner);
  CMountSlot();                  // in MountSystemData.cpp, expanded everywhere
  virtual ~CMountSlot();         // 0x4DE110
  CMountSystemData* GetMount();  // 0x4DE270
  void SetMount(CMountSystemData* pcMount);  // 0x4DE2A0 relink to pcMount
  bool Read(class CDataStream* pcStream);    // 0x4DE6B0
  void Write(class CDataStream* pcStream);   // inline in MountSystemData.cpp
  void SetType(CSceneObj* pcType);           // 0x4DE470
  void CopyFrom(const CMountSlot* pcSrc);  // inline in MountSystemData.cpp; the
                                           // type's record isn't linked
  const CStr& GetName() const { return m_cName; }
  void SetChanged() { m_bChanged = true; }
  void SetLoaded(int i) {
    m_bLoaded = i > 0;
    m_iLoaded = i;
  }
  int GetLoaded() const { return m_iLoaded; }
  int GetReadyCount();              // 0x4DE620 what it can use now
  void SetLoadedCount(int iCount);  // 0x4DE630
  int AddLoaded(int iDelta);        // 0x4DE660 returns the new count

  DWORD m_dwSlotId;     // +0x20 serial number
  bool m_bChanged;      // +0x24
  int m_iType;          // +0x28 OBJCLASS_* of what hangs here
  CStr m_cName;         // +0x2C
  CStr m_cTypeModel;    // +0x38 its type's m_cModel
  CSceneObj* m_psType;  // +0x44
  int m_iCapacity;      // +0x48 most it holds
  int m_iSelected;      // +0x4C set to 1 when missiles are refilled
  int m_iLoaded;        // +0x50
  bool m_bLoaded;       // +0x54
};

typedef CLinkIDNode<CMountSlot, unsigned int> CMountSlotNode;

// A mount (group ceSystemRackMount; Z:\Src\AoADBaseCode\MountSystemData.cpp).
// The name is from IsAttachable's warning.
// VTABLE: AOA_2_8_0 0x59E5F4 CLifeLinkItem
// VTABLE: AOA_2_8_0 0x59E608 CClassLinker<CShipSystem>
class CMountSystemData : public CShipSystem {
 public:
  CMountSystemData();           // 0x4DE9B0
  virtual ~CMountSystemData();  // 0x4DEB30
  virtual void Reset();  // slot 12 0x4DEC40 drop the slots, back to defaults
  virtual void Write(class CDataStream* pcStream);       // slot 15 0x4DEDD0
  virtual void Read(class CDataStream* pcStream);        // slot 16 0x4DF0E0
  virtual void CopyFrom(CShipSystem* pcSrc, bool bAll);  // slot 17 0x4DF400
  bool IsAttachable(int iType);                          // 0x4DED40
  // the slot already holding type pcType (same class and names), or NULL
  CMountSlot* FindSlotOfType(CSceneObj* pcType);  // 0x4DF8B0
  // the first slot holding attachments of type iType (0: any); GetNextSlot goes
  // on
  CMountSlot* FindSlot(int iType);  // 0x4DFC90
  CMountSlot* GetNextSlot();        // 0x4DFD10
  void RemoveSlots();               // 0x4DF9A0
  void MoveSlot(CMountSlot* pcSlot,
                unsigned int uIndex);  // 0x4DFAC0
  // one more of pcType: counts up the slot holding it, or adds a slot
  CMountSlot* AddSlot(CSceneObj* pcType);  // 0x4DF640
  // bNext: send the first missile slot to the back, then go on until a
  // loaded one is first; returns it. Without bNext it does nothing, so the
  // key for the previous missile has no effect.
  CMountSlot* CycleMissileSlot(bool bNext);  // 0x4DFD50
  void SetChanged() { m_bChanged = true; }
#if AOA_VERSION >= AOA_2_8_2
  bool IsArmed() const { return m_bArmed; }
  void SetArmed(bool b);
#else
  void SetArmed(bool b) { m_bArmed = b; }
#endif
  bool IsChanged();     // 0x4DFA70 the mount or any slot
  void ClearChanged();  // 0x4DFAA0

  // +0xD4 what the missiles' m_dwSize may come to: rack IIA 15,
  // IIB 30, ID 40
  DWORD m_dwMountRoom;
  DWORD m_dwTypes;                   // +0xD8 what it takes, MOUNT_TAKES_*
  bool m_bChanged;                   // +0xDC
  bool m_bArmed;                     // +0xDD set when its missiles are refilled
  int m_iSlotType;                   // +0xE0 FindSlot/GetNextSlot filter
  CLinkIDList<CMountSlot> m_cSlots;  // +0xE4
  CLinkIDNode<CMountSlot, unsigned int>* m_pcSlotIter;  // +0xF4
  DWORD GetLaunchTime() const { return m_dwLaunchTime; }
  DWORD GetReloadTime() const { return m_dwReloadTime; }
  DWORD m_dwLaunchTime;  // +0xF8 time of the last launch
  DWORD m_dwReloadTime;  // +0xFC ms until the next one, 10000 when made
};

// CShipSystemManager::m_cGroups: one list per system type, made on demand.
typedef CIndexList<CPtrDataList<CShipSystem> > CShipSysGroupArray;

// The systems that damage goes to, by their places in s_aiHitSystems.
struct SMainSystems {
  SMainSystems() { memset(this, 0, sizeof(*this)); }

  enum {
    ceMainHull = 0,
    ceMainMissiles = 1,  // the first missile mount instead
    ceMainGun = 2,       // a gun, a new one for every hit
    ceMainECM = 3,
    ceMainScanner = 4,
    ceMainCommunication = 5,
    ceMainEngine = 6,
    ceMainShieldGen = 7,
    ceMainPowerPlant = 8,
    ceMainInternalHull = 9,
    ceCount = 10
  };
  CShipSystem* m_apcSystems[ceCount];
};

// The systems a ship holds at +0x188 (hull, shields, ...). The life linker
// tells of changes (1: cleared, 2: copied).
// VTABLE: AOA_2_8_0 0x59E024 CLifeLinker
// VTABLE: AOA_2_8_0 0x59E034 CMultiConfig<CSystemConfig, unsigned int>
// VTABLE: AOA_2_8_0 0x59E044 CClassLinker<CShipSystemManager>
class CShipSystemManager : public CClassLinker<CShipSystemManager>,
                           public CMultiConfig<CSystemConfig>,
                           public CLifeLinker {
 public:
  CShipSystemManager();           // 0x4D4830
  virtual ~CShipSystemManager();  // 0x4D4A10
  virtual void SaveConfig(CSystemConfig* pcConfig,
                          unsigned int uConfig);  // 0x4D8CC0
  virtual void ApplyConfig(CSystemConfig* pcConfig,
                           unsigned int uConfig);  // 0x4D8CF0
  virtual void InitConfig(CSystemConfig* pcConfig,
                          unsigned int uConfig);  // 0x4D8EE0
  void Read(class CDataStream& rcStream);         // 0x4D4FE0 the systems
  void Write(
      class CDataStream& rcStream);  // called by nothing, so not in the exe
  // version 1 of the same; false for any other
  bool ReadOld(class CDataStream& rcStream, unsigned int uVer);  // 0x4D5440
  void WriteWeaponConfig(class CDataStream& rcStream);           // 0x4D8FB0
  bool ReadWeaponConfig(class CDataStream& rcStream);            // 0x4D9310
  // put pcSystem at place iIndex of the list
  void MoveSystem(CShipSystem* pcSystem, int iIndex);  // 0x4D86A0
  void SetGunGroup(int iGroup);                        // 0x4D9A10
  void LinkGfxItems(class CGfxObj* pcGfx);             // 0x4D9BD0

  CShipSystem* Get(int iGroup);  // 0x4D9D80 first system of a group (4 shields,
                                 // 0x15 internal hull), -1 for all
  CShipSystem* GetNext();        // 0x4D9DE0
  // make a system of type eType named rcName and file it in its group and the
  // full list
  CShipSystem* AddSystem(const CStr& rcName, int eType);  // 0x4D83C0
  void FindMainSystems();  // fills m_psMain                                  //
                           // 0x4DA6A0
  CShipSystem* AddSystemDef(const CStr& rcName,
                            const SShipSystemDef* pcDef);  // 0x4D5800
  // first/next mount system that can take an object of class iType
  CShipSystem* GetFirstMount(int iType);  // 0x4D9E10
  CShipSystem* GetNextMount();            // 0x4D9F00
  CShipSystem* GetAt(int iIndex);
  CShipSystem* FindById(DWORD dwId);
  CShipSystem* FindByName(const char* pcName);
  CShipSystem* FindGunById(DWORD dwId, int iIndex);
  CShipSystem* FindBest(int iType, DWORD dwId, const char* pcName);
  CShipSystem* GetNthPowerPlant(int iIndex);
  void Clear() { RemoveAllSystems(); }
  // the constructor's defaults
  void Init() {
    m_bUnlimited = true;
    m_fLastTick = 0;
    m_cSystems.SetUnique(true);
    m_fRepairPoints = 0;
    m_fMaxRepair = 0;
    m_fRepairRate = 0;
    m_fAutoRepairPoint = 0;
    m_iIterGroup = ceSystemNone;
    m_iMountType = -1;
    m_pcIter = NULL;
    m_iGunGroup = -1;
    m_dwUnused = 0u;
    m_psMain = new SMainSystems;
    m_uMuzzleSpeed = 0u;
  }
  int GetGunGroup();
  void SetGuns(bool bOn) {
    int iGroup = GetGunGroup();
    SetGunState(iGroup, bOn);
  }
  // make the guns go by the group in use again
  void UpdateGunGroup() { SetGunGroup(GetGunGroup()); }
  void DoDamage(float fCracking, float fDetune);  // 0x4DA030
  CShipSystem* GetMain(int i) { return m_psMain->m_apcSystems[i]; }
  float GetMaxRepair() const { return m_fMaxRepair; }
  // how many systems a group has
  unsigned int GetGroupSize(unsigned int uGroup) {
    return m_cGroups.IsUsed(uGroup) ? m_cGroups[uGroup]->GetCount() : 0u;
  }
  // system uIndex of a group
  CShipSystem* GetSystem(unsigned int uGroup, unsigned int uIndex) {
    return m_cGroups.IsUsed(uGroup) == true
               ? m_cGroups[uGroup]->GetNodeItem(uIndex)
               : NULL;
  }
  // the same by the list's own item lookup, which the turrets use
  CShipSystem* GetSystemItem(unsigned int uGroup, unsigned int uIndex) {
    if (m_cGroups.IsUsed(uGroup)) return m_cGroups[uGroup]->GetItemAt(uIndex);
    return NULL;
  }
#if AOA_VERSION >= AOA_2_9_2
  // over the systems that aren't type 4; the sums too if they are asked for
  signed char GetLevelPercent(float* pfLevel = NULL, float* pfMax = NULL);
  // spreads the damage of a large ship over at most iMost of its systems
  void DamageSystems(float fDamage, int iMost, float fPercent);
#else
  signed char
  GetLevelPercent();  // 0x4D8530 over the systems that aren't type 4
#endif
  void UpdateView(CView* pcGenView, int iWhat, int iSubject);
  unsigned int UpdateMuzzleSpeed();  // 0x4D8600 the average muzzle speed of the
                                     // ready guns, 0 without guns
  unsigned int CalcMuzzleSpeed();    // inline in UpdateMuzzleSpeed
  void SetGunState(int iGroup, bool bOn);
  // copy pcSrc's systems; without bAppend drop ours first
  void CopyFrom(CShipSystemManager* pcSrc, bool bAppend);  // 0x4D4E70
  void RemoveAllSystems();                                 // 0x4D4D10
  // every 5 s of timer time: charge, then tick, each system
  void TickSystems();  // 0x4D5910
  // every 30 ms: the one system that supplies power (GetPower != 0) feeds
  // the others' Drain, then the spare is offered to the rest through Charge
  // until it runs out or nobody takes more; then tick and share the pool.
  // The argument is unused.
  void ProcessTick(float);  // 0x4D5AA0
  // share fTime's worth of the repair points among the systems to be repaired,
  // then tell the views
  void RepairSystems(float fTime, float fScale);  // 0x4D8A20

  // +0x40 CMultiConfig, +0x58 CLifeLinker
  SMainSystems* m_psMain;    // +0x78
  bool m_bUnlimited;         // +0x7C the repair points are not used up
  BYTE m_abPaddingA[0x3];    // +0x7D
  float m_fRepairPoints;     // +0x80 what is left (50 for the player's ship)
  float m_fMaxRepair;        // +0x84 (50; an energy pod adds its own)
  float m_fRepairRate;       // +0x88 points per second (0.1)
  float m_fAutoRepairPoint;  // +0x8C automatic repair stops there
  // +0x90 weighted average over the ready guns (Update)
  unsigned int m_uMuzzleSpeed;
  BYTE m_abPaddingB[0x4];  // +0x94
  int m_iGunGroup;  // +0x98 without a configuration: the gun group in use, or
                    // -1
  BYTE m_abPaddingC[0x4];                // +0x9C
  DWORD m_dwUnused;                      // +0xA0
  BYTE m_abPaddingD[0x8];                // +0xA4
  CPtrDataList<CShipSystem> m_cSystems;  // +0xAC every system
  CShipSysGroupArray m_cGroups;  // +0xBC the systems of each group (0x30 bytes)
  CPtrDNode<CShipSystem>* m_pcIter;  // +0xEC Get/GetNext position
  int m_iIterGroup;                  // +0xF0
  int m_iMountType;                  // +0xF4 GetFirstMount/GetNextMount filter
  // +0xF8 timer ms of the last TickSystems; 0 with the lists
  float m_fLastTick;
};

#endif
