// A ship's systems (hull, shields, engines, guns, ...) and the list that
// holds them (Z:\Src\AoADBaseCode\AoA_ShipSystem.cpp). Mostly placeholders:
// only the members the matched functions touch are named.
#ifndef AOA_SHIPSYSTEM_HPP
#define AOA_SHIPSYSTEM_HPP

#include "PtrDList.hpp"
#include "VarArray.hpp"
#include "IndexList.hpp"
#include "Str.hpp"
#include "LinkList.hpp"
#include "LifeLinker.hpp"
#include "MultiConfig.hpp"

// The types of ship systems, CShipSystem::m_iType. CShipSystem::AddTypeName gives their
// names; ceSystemShield, ceSystemScanner, ceSystemECM, ceDepricated16 and ceSystemLast
// stand in the exe's texts. CShipSystem::Create makes 0xd, 0xe and 0x11 a gun too.
#define ceSystemPowerPlant      0x0
#define ceSystemEngine          0x1
#define ceSystemHyperDrive      0x2
#define ceSystemInternalFuel    0x3
#define ceSystemShield          0x4
#define ceSystemShieldGenerator 0x5
#define ceSystemHull            0x6
#define ceSystemScanner         0x7
#define ceSystemECM             0x8
#define ceSystemCommunication   0x9
#define ceSystemCargo           0xa
#define ceSystemHangar          0xb
#define ceSystemGun             0xc     // CGunSystemData
#define ceSystemCannon          0xd     // only as a gun's type (CGunSystemData::m_dwGunType)
#define ceSystemTurret          0x11    // the same
#define ceSystemMissile         0xf     // CMissileSystemData
#define ceDepricated16          0x10
#define ceSystemExternalPod     0x12
#define ceSystemExternalFuel    0x13
#define ceSystemRackMount       0x14    // CMountSystemData
#define ceSystemInternalHull    0x15
#define ceSystemMissileLauncher 0x16
#define ceSystemGravDrive       0x17
#define ceSystemIDrive          0x18
#define ceSystemEWCenter        0x19
#define ceSystemBridge          0x1a
#define ceSystemFlagBridge      0x1b
#define ceSystemAuxCon          0x1c
#define ceSystemReactor         0x1d
#define ceSystemLast            0x1e    // number of system types
#define ceSystemNone            0x1f    // of a new CShipSystem

// The definition record a system is set up from and saved to
// (SetDefinition / GetDefinition). 0x11c bytes; the tail is unrecovered.
// The gun part of a system record or definition (packed, 0x15 bytes).
#pragma pack(push, 1)
struct SGunSystemRec
{
    char           cGrade;          // +0x00
    short          sHeatPerShot;    // +0x01
    short          sCooling;        // +0x03
    short          sHeatWarm;       // +0x05
    short          sHeatHigh;       // +0x07
    unsigned short us118;           // +0x09
    unsigned short usDamage;        // +0x0b
    float          fDamageScale;    // +0x0d
    unsigned short usMuzzleSpeed;   // +0x11
    unsigned short usShotLife;      // +0x13
};
#pragma pack(pop)

struct SShipSystemDef
{
    int   eSystemType;          // +0x00 (original name)
    float m_fMax;               // +0x04
    float m_fCapacity;          // +0x08
    float m_fWantedPower;       // +0x0c
    float m_fDrawnPower;        // +0x10
    float m_fMaxRate;           // +0x14
    float m_fMinPower;          // +0x18
    SGunSystemRec m_sGuns;      // +0x1c gun systems only
    BYTE  m_abUnk31[0xeb];      // +0x31
};


// The system record from the object database (CShipSystem::Load).
struct SShipSystemRec
{
    int   m_iType;              // +0x00
    float m_fMax;               // +0x04
    float m_fCapacity;          // +0x08
    DWORD m_dwUnk0c;            // +0x0c
    float m_fWantedPower;       // +0x10
    float m_fDrawnPower;        // +0x14
    DWORD m_dwUnk18;            // +0x18
    float m_fMaxRate;           // +0x1c
    float m_fMinPower;          // +0x20
    DWORD m_adwUnk24[2];        // +0x24
    BYTE  m_abGuns[1];          // +0x2c start of the gun record (SGunSystemRec)
};

// A system's running state (GetState).
struct SShipSystemState
{
    float m_fMax;               // +0x00
    float m_fCapacity;          // +0x04
    float m_fWantedPower;       // +0x08
    float m_fDrawnPower;        // +0x0c
    float m_fMaxRate;           // +0x10
    float m_fMinPower;          // +0x14
    float m_fEnergy;            // +0x18
    float m_fLevel;             // +0x1c
    float m_fReceived;          // +0x20
    float m_fMaxReceive;        // +0x24
    bool  m_bEnabled;           // +0x28
};

// How one system is set up in a configuration. Placeholder name.
struct SSystemConfigEntry
{
    SSystemConfigEntry()
    {
        m_iType = ceSystemNone;
        m_iGrade = 0;
        m_uId = 0xffff;
    }
    SSystemConfigEntry& operator=(const SSystemConfigEntry& rsOther)
    {
        m_cName = rsOther.m_cName;
        m_fWantedPower = rsOther.m_fWantedPower;
        m_fDrawnPower = rsOther.m_fDrawnPower;
        m_iType = rsOther.m_iType;
        m_iGrade = rsOther.m_iGrade;
        m_uId = rsOther.m_uId;
        return *this;
    }

    CStr         m_cName;       // +0x00
    int          m_iType;       // +0x0c ceSystem...
    int          m_iGrade;      // +0x10 a gun's grade, 0 for others
    unsigned int m_uId;         // +0x14 CShipSystem::m_dwId
    float        m_fWantedPower; // +0x18
    float        m_fDrawnPower; // +0x1c
};

#define SYSTEMCONFIGID       0x333c0000     // the original's name (assert text)
#define SYSTEMCONFIG_VERSION 0x333c0005

// How a ship's systems are set up (the "WEAPONCONFIG" of a player's ship).
// Placeholder names.
class CSystemConfig
{
public:
    CSystemConfig();                            // 0x4d19b0
    void Save(CPtrDataList<class CShipSystem>& rcSystems);      // 0x4d19e0 take the settings of these systems
    void Apply(CPtrDataList<class CShipSystem>& rcSystems);     // 0x4d1aa0 set them up, in this order
    void Write(class CDataStream& rcStream);    // 0x4d1ef0
    void Read(class CDataStream& rcStream);     // 0x4d23f0
    void ReadOld(class CDataStream& rcStream, unsigned int uVer);   // 0x4d2760

    CVarArray<SSystemConfigEntry> m_cEntries;   // +0x00
    int                           m_iGunGroup;  // +0x14 the gun group in use
    unsigned int                  m_uId;        // +0x18 its number
};

// Placeholder element and item types of the scene-object base's containers;
// only their sizes matter so far.

#include "ClassLinker.hpp"
class CShipSystem;
typedef CClassLinker<CShipSystem> CSceneObjBase;

// The name a system carries, a plain base at +0x60 (FindByName).
class CShipSysName
{
public:
    CShipSysName(const char* pcName = NULL) { if (pcName) m_cName.Set(pcName); }
    CStr m_cName;               // +0x00
    const CStr& GetName() const { return m_cName; }
};

// The values of the links between a system and the model item it is.
enum
{
    ceLinkSystemItem = 0x51870005,      // from the system to its item
    ceLinkItemSystem = 0x51870004       // from the item to its system
};

// One of a ship's systems. MSVC places the bases with vtables first, so the
// declaration order (name first) gives the original's layout and the
// original's destruction order (life linker, scene object, then name).
// The model item that a system is, by name and type (placeholder names).
struct SSystemItem
{
    CStr  m_cName;              // +0x00
    DWORD m_dwType;             // +0x0c 0 for a dummy

    SSystemItem() { m_dwType = 0; }
};

// VTABLE: AOA_2_8_0 0x59df88 CLifeLinkItem
// VTABLE: AOA_2_8_0 0x59df9c CClassLinker<CShipSystem>
class CShipSystem : public CShipSysName, public CSceneObjBase, public CLifeLinkItem
{
public:

    void SetLevel(float fLevel) { m_fLevel = fLevel; }
    void Hit() { if (m_fLevel >= 1.0f) m_fLevel -= 1.0f; else m_fLevel = 0; }
    void LinkItem(class CGfxItemBase* pcItem);   // inline in LinkGfxItems (placeholder name)
    CShipSystem();
    virtual ~CShipSystem();                                     // slot 0
    virtual void UpdateView(CView* pcGenView, int iWhat, int iArg); // slot 6
    virtual bool IsGunSystem();                                 // slot 7
    virtual void Load(const SShipSystemRec* pcRec);             // slot 8
    virtual void SetDefinition(const SShipSystemDef* pcDef);    // slot 9
    virtual void SetEnabled(bool bEnabled);                     // slot 10
    virtual void GetDefinition(SShipSystemDef* pcDef);          // slot 11
    virtual void Reset();                                       // slot 12
    virtual float GetPower(float fArg) { return 0.0f; }        // slot 13
    virtual bool TakeDamage(float* pfPercent, float* pfDamage, float* pfArg3);  // slot 14
    virtual void Write(class CDataStream* pcStream);            // slot 15 0x4d3220
    virtual void Read(class CDataStream* pcStream);             // slot 16 0x4d35b0
    virtual void CopyFrom(CShipSystem* pcSrc, bool bAll);       // slot 17 bAll: the ID and C4/D0 too
    virtual void Drain(float fTime, float* pfUsed, float* pfOut); // slot 18
    virtual float Charge(float fAvail);                         // slot 19 takes what it can of fAvail
    virtual void Tick(float fTime);                             // slot 20 0x4d4580

    void Init() { Reset(); }
    void GetState(SShipSystemState* pcState);
    bool ReadOldBlock(class CDataStream* pcStream, unsigned int uVer);  // 0x4d39f0 versions 2 and 3 (placeholder name)
    // append what kind of system it is to rcName (placeholder name)
    void AddTypeName(CStr& rcName, bool bShort);        // 0x4d3ca0
    static CShipSystem* Create(const char* pszName, unsigned int eType);
    bool IsActive();                                            // 0x4f0bc0 always (placeholder name)
    bool IsAutoRepair() const { return m_bAutoRepair; }
    bool IsRepairing() const { return m_bRepair; }
    float GetMax() const { return m_fMax; }
    DWORD GetId() const { return m_dwId; }
    float GetWantedPower() const { return m_fWantedPower; }
    float GetDrawnPower() const { return m_fDrawnPower; }
    float GetCapacity() const { return m_fCapacity; }
    float GetEnergy() const { return m_fEnergy; }
    float GetMinPower() const { return m_fMinPower; }
    float GetMaxRate() const { return m_fMaxRate; }
    float GetLevel() const { return m_fLevel; }
    void SetWantedPower(float f) { m_fWantedPower = f; }
    void SetDrawnPower(float f) { m_fDrawnPower = f; }

    float m_fMax;               // +0x6c
    float m_fCapacity;          // +0x70 most energy it holds
    float m_fMaxRate;           // +0x74 energy it takes in a second at most; what the power plant gives
    float m_fMinPower;          // +0x78 the least it draws
    float m_fWantedPower;       // +0x7c what it should draw in the end (ceDivWant)
    float m_fDrawnPower;        // +0x80 what it draws now, or what is drawn from the power plant
    float m_fEnergy;            // +0x84 energy it holds; of a shield, scanner or ECM what it got per second
    float m_fLevel;             // +0x88 what is left (m_fMax when full)
    float m_fReceived;          // +0x8c energy it got in this tick
    float m_fMaxReceive;        // +0x90 most it can take in this tick
    bool  m_bEnabled;           // +0x94
    bool  m_bRepair;            // +0x95 repaired until the repair points run out (Repair box)
    bool  m_bAutoRepair;        // +0x96 repaired while there are more than m_fAutoRepairPoint (Auto box)
    bool  m_bGetsRepair;        // +0x97 only within RepairSystems
    bool  m_bInHeatZone;        // +0x98 a gun cools at half the rate
    bool  m_bInRadiationZone;   // +0x99 the shield weakens
    int   m_iType;              // +0x9c ceSystem...
    DWORD m_dwSystemId;            // +0xa0
    DWORD m_dwId;               // +0xa4
    bool  m_bCustom;            // +0xa8 false: its values come from the type of its name (LoadSystemTypes)
    CStr  m_cAC;                // +0xac
    DWORD m_dwB8;               // +0xb8
    DWORD m_dwBC;               // +0xbc
    DWORD m_dwC0;               // +0xc0
    SSystemItem m_sItem;        // +0xc4 (the factory news 0xd4 bytes for a plain system)
};

// Vtable 0x59e4b0: soaks damage whole and scales it up once below half.
// VTABLE: AOA_2_8_0 0x59e49c CLifeLinkItem
// VTABLE: AOA_2_8_0 0x59e4b0 CClassLinker<CShipSystem>
class CShieldSystemData : public CShipSystem
{
public:
    CShieldSystemData() { s_fScale = 1.0f; }
    virtual void Drain(float fTime, float* pfUsed, float* pfOut);
    virtual void Tick(float fTime);
    virtual bool TakeDamage(float* pfPercent, float* pfScale, float* pfDamage);

    static float s_fScale;      // 0x5e427c reset by each new one
    float m_fLeastEnergy;       // +0xd4 it loses no more in this tick (Drain)
};

inline void CShieldSystemData::Drain(float fTime, float* pfUsed, float* pfOut)
{
    if (!m_bEnabled)
    {
        *pfUsed = 0.0f;
    }
    else
    {
        m_fReceived = fTime * m_fMinPower;
        *pfUsed = fTime * m_fDrawnPower;
    }
    *pfOut = 0.0f;
    float fStep = fTime * m_fMaxRate / 10.0f;
    float fBase = fTime * m_fEnergy;
    m_fMaxReceive = fTime * m_fWantedPower;
    if (m_fMaxReceive > fBase)
    {
        if (m_fMaxReceive - fBase > fStep)
            m_fMaxReceive = fBase + fStep;
    }
    else if (fBase - m_fMaxReceive > fStep)
    {
        m_fMaxReceive = fBase - fStep * 2;
    }
    m_fLeastEnergy = m_fMaxReceive - fStep * 2;
    m_fEnergy = fTime * m_fDrawnPower;
    m_fReceived += m_fEnergy - fTime * m_fMinPower;
    *pfOut = m_fMaxReceive - m_fEnergy;
}

// Turns the drawn amount into a rate; while it runs over half of m_fCapacity and
// the level is not full, the level refills by the current scale.
inline void CShieldSystemData::Tick(float fTime)
{
    if (m_fEnergy < m_fLeastEnergy)
        m_fEnergy = m_fLeastEnergy;
    float fRate = m_fEnergy / fTime;
    m_fEnergy = fRate;
    if (m_bInRadiationZone)
        m_fLevel = m_fLevel - fTime * 0.1f;
    if (m_fCapacity * 0.5f < fRate && m_fLevel < m_fMax)
    {
        if (s_fScale == 1.0f)
            m_fLevel += fRate / m_fCapacity * s_fScale * fTime * 0.1f;
        else if (s_fScale > 1.0f)
            m_fLevel += s_fScale * fTime * 0.1f;
    }
    if (m_fLevel > m_fMax)
        m_fLevel = m_fMax;
    NotifyViews(1, 0);
}

inline bool CShieldSystemData::TakeDamage(float* pfPercent, float* pfScale, float* pfDamage)
{
    if (m_fLevel <= 0.0f)
        return false;
    if (*pfDamage > m_fLevel)
    {
        m_fLevel = 0.0f;
        *pfDamage = 0.0f;
        return true;
    }
    m_fLevel -= *pfDamage;
    if (m_fLevel < m_fMax * 0.5f)
        *pfScale *= (1.0f - m_fLevel / m_fMax) + 1.0f;
    return true;
}

// Vtable 0x59e3e0: drains at its own rate.
// VTABLE: AOA_2_8_0 0x59e3cc CLifeLinkItem
// VTABLE: AOA_2_8_0 0x59e3e0 CClassLinker<CShipSystem>
class CEngineSystemData : public CShipSystem
{
public:
    virtual void Drain(float fTime, float* pfUsed, float* pfOut);
    virtual float Charge(float fAvail);
};

inline void CEngineSystemData::Drain(float fTime, float* pfUsed, float* pfOut)
{
    if (!m_bEnabled)
        *pfUsed = 0.0f;
    else
    {
        m_fReceived = fTime * m_fMinPower;
        *pfUsed = fTime * m_fDrawnPower;
    }
    *pfOut = 0.0f;
    float fCharge = fTime * m_fCapacity;
    m_fMaxReceive = fCharge;
    fTime *= m_fDrawnPower;
    if (m_fCapacity <= m_fDrawnPower)
        m_fReceived = fCharge;
    else
    {
        *pfOut = fCharge - fTime;
        m_fReceived = fTime;
    }
}

// Like CShipSystem::Charge, but what it takes does not add to m_fEnergy.
inline float CEngineSystemData::Charge(float fAvail)
{
    float fAmount;
    if (!m_bEnabled)
        fAmount = 0.0f;
    else
    {
        float fRoom = m_fMaxReceive - m_fReceived;
        fAmount = fRoom * 0.25f;
        float fMin = m_fCapacity * 0.2f;
        if (fAmount < fMin)
            fAmount = fMin;
        if (fAmount > fAvail)
            fAmount = fAvail;
        if (fAmount > fRoom)
            fAmount = fRoom;
        m_fEnergy += fAmount;
        m_fReceived += fAmount;
    }
    m_fEnergy -= fAmount;
    return fAmount;
}

// type 7: one extra member.
// VTABLE: AOA_2_8_0 0x59e2fc CLifeLinkItem
// VTABLE: AOA_2_8_0 0x59e310 CClassLinker<CShipSystem>
class CScannerSystemData : public CShipSystem
{
public:
    CScannerSystemData() { m_fCap = 0; }
    virtual void Drain(float fTime, float* pfUsed, float* pfOut);
    virtual void Tick(float fTime); // 0x4d6f00 (folded with CECMSystemData's)

    float m_fCap;                   // +0xd4 most m_fMaxReceive gets a second
};

inline void CScannerSystemData::Drain(float fTime, float* pfUsed, float* pfOut)
{
    if (!m_bEnabled)
    {
        *pfUsed = 0.0f;
    }
    else
    {
        m_fReceived = fTime * m_fMinPower;
        *pfUsed = fTime * m_fDrawnPower;
    }
    *pfOut = 0.0f;
    float fStep = fTime * m_fMaxRate;
    float fBase = fTime * m_fEnergy;
    float fWant = fTime * m_fWantedPower;
    float fCap = fTime * m_fCap;
    if (fWant > fCap)
        m_fMaxReceive = fCap;
    else
        m_fMaxReceive = fWant;
    if (m_fMaxReceive > fBase && m_fMaxReceive - fBase > fStep)
        m_fMaxReceive = fBase + fStep;
    m_fEnergy = fTime * m_fDrawnPower;
    m_fReceived += m_fEnergy - fTime * m_fMinPower;
    *pfOut = m_fMaxReceive - m_fEnergy;
}

inline void CScannerSystemData::Tick(float fTime)
{
    m_fEnergy = m_fEnergy / fTime;
    NotifyViews(1, 0);
}

// The I drive. Five classes (vtables 0x59e0a0-0x59e240) share this slot 14.
// VTABLE: AOA_2_8_0 0x59e08c CLifeLinkItem
// VTABLE: AOA_2_8_0 0x59e0a0 CClassLinker<CShipSystem>
class CIDriveSystemData : public CShipSystem
{
public:
    virtual bool TakeDamage(float* pfPercent, float* pfDamage, float* pfArg3);
};

inline bool CIDriveSystemData::TakeDamage(float* pfPercent, float* pfDamage, float* pfArg3)
{
    if (m_fLevel <= 0.0f)
        return false;
    float fAbsorb = m_fMax * 0.05f;
    if (fAbsorb > *pfDamage)
        fAbsorb = *pfDamage;
    float fOld = m_fLevel;
    m_fLevel -= *pfDamage;
    *pfDamage -= fAbsorb;
    *pfPercent = (fOld - m_fLevel) / fOld * 100.0f;
    return true;
}

// A system whose slot 13 scales by the level left and that takes no charge
// (the power plant). Its Charge is CShipSystem::GetPower's body,
// folded by the linker.
// VTABLE: AOA_2_8_0 0x59e434 CLifeLinkItem
// VTABLE: AOA_2_8_0 0x59e448 CClassLinker<CShipSystem>
class CPowerPlantSystemData : public CShipSystem
{
public:
    virtual float GetPower(float fArg);
    virtual float Charge(float fAvail);
};

inline float CPowerPlantSystemData::GetPower(float fArg)
{
    return (m_fLevel / m_fMax) * (fArg * m_fMaxRate);
}

// Scaled systems take no charge.
inline float CPowerPlantSystemData::Charge(float fAvail)
{
    return 0.0f;
}

// VTABLE: AOA_2_8_0 0x59e1c4 CLifeLinkItem
// VTABLE: AOA_2_8_0 0x59e1d8 CClassLinker<CShipSystem>
class CEWCenterSystemData : public CShipSystem
{
public:
    virtual bool TakeDamage(float* pfPercent, float* pfDamage, float* pfArg3);
};

inline bool CEWCenterSystemData::TakeDamage(float* pfPercent, float* pfDamage, float* pfArg3)
{
    if (m_fLevel <= 0.0f)
        return false;
    float fAbsorb = m_fMax * 0.05f;
    if (fAbsorb > *pfDamage)
        fAbsorb = *pfDamage;
    float fOld = m_fLevel;
    m_fLevel -= *pfDamage;
    *pfDamage -= fAbsorb;
    *pfPercent = (fOld - m_fLevel) / fOld * 100.0f;
    return true;
}

// VTABLE: AOA_2_8_0 0x59e15c CLifeLinkItem
// VTABLE: AOA_2_8_0 0x59e170 CClassLinker<CShipSystem>
class CFlagBridgeSystemData : public CShipSystem
{
public:
    virtual bool TakeDamage(float* pfPercent, float* pfDamage, float* pfArg3);
};

inline bool CFlagBridgeSystemData::TakeDamage(float* pfPercent, float* pfDamage, float* pfArg3)
{
    if (m_fLevel <= 0.0f)
        return false;
    float fAbsorb = m_fMax * 0.05f;
    if (fAbsorb > *pfDamage)
        fAbsorb = *pfDamage;
    float fOld = m_fLevel;
    m_fLevel -= *pfDamage;
    *pfDamage -= fAbsorb;
    *pfPercent = (fOld - m_fLevel) / fOld * 100.0f;
    return true;
}

// The other four with that slot 14 (vtables 0x59e108, 0x59e170, 0x59e1d8,
// 0x59e240: grav drive, flag bridge, EW center, aux con). None derives from another: the
// destructor of the first stands behind theirs. The linker folds the five
// equal functions.
// VTABLE: AOA_2_8_0 0x59e0f4 CLifeLinkItem
// VTABLE: AOA_2_8_0 0x59e108 CClassLinker<CShipSystem>
class CGravDriveSystemData : public CShipSystem
{
public:
    virtual bool TakeDamage(float* pfPercent, float* pfDamage, float* pfArg3);
};

inline bool CGravDriveSystemData::TakeDamage(float* pfPercent, float* pfDamage, float* pfArg3)
{
    if (m_fLevel <= 0.0f)
        return false;
    float fAbsorb = m_fMax * 0.05f;
    if (fAbsorb > *pfDamage)
        fAbsorb = *pfDamage;
    float fOld = m_fLevel;
    m_fLevel -= *pfDamage;
    *pfDamage -= fAbsorb;
    *pfPercent = (fOld - m_fLevel) / fOld * 100.0f;
    return true;
}

// The ECM: its own drain (0x4d6e20) and slot 20 (0x4d6f00).
// VTABLE: AOA_2_8_0 0x59e364 CLifeLinkItem
// VTABLE: AOA_2_8_0 0x59e378 CClassLinker<CShipSystem>
class CECMSystemData : public CShipSystem
{
public:
    virtual void Drain(float fTime, float* pfUsed, float* pfOut);
    virtual void Tick(float fTime);
};

inline void CECMSystemData::Drain(float fTime, float* pfUsed, float* pfOut)
{
    if (!m_bEnabled)
    {
        *pfUsed = 0.0f;
    }
    else
    {
        m_fReceived = fTime * m_fMinPower;
        *pfUsed = fTime * m_fDrawnPower;
    }
    *pfOut = 0.0f;
    float fStep = fTime * m_fMaxRate;
    float fBase = fTime * m_fEnergy;
    m_fMaxReceive = fTime * m_fWantedPower;
    if (m_fMaxReceive > fBase)
    {
        if (m_fMaxReceive - fBase > fStep)
            m_fMaxReceive = fBase + fStep;
    }
    else if (fBase - m_fMaxReceive > fStep)
    {
        m_fMaxReceive = fBase - fStep;
    }
    m_fEnergy = fTime * m_fDrawnPower;
    m_fReceived += m_fEnergy - fTime * m_fMinPower;
    *pfOut = m_fMaxReceive - m_fEnergy;
}

inline void CECMSystemData::Tick(float fTime)
{
    m_fEnergy = m_fEnergy / fTime;
    NotifyViews(1, 0);
}

// The reactor behaves like the power plant.
// VTABLE: AOA_2_8_0 0x59e294 CLifeLinkItem
// VTABLE: AOA_2_8_0 0x59e2a8 CClassLinker<CShipSystem>
class CReactorSystemData : public CShipSystem
{
public:
    virtual float GetPower(float fArg);
    virtual float Charge(float fAvail);
};

// Same as CPowerPlantSystemData; folded by the linker.
inline float CReactorSystemData::GetPower(float fArg)
{
    return (m_fLevel / m_fMax) * (fArg * m_fMaxRate);
}

inline float CReactorSystemData::Charge(float fAvail)
{
    return 0.0f;
}

// VTABLE: AOA_2_8_0 0x59e22c CLifeLinkItem
// VTABLE: AOA_2_8_0 0x59e240 CClassLinker<CShipSystem>
class CAuxConSystemData : public CShipSystem
{
public:
    virtual bool TakeDamage(float* pfPercent, float* pfDamage, float* pfArg3);
};

inline bool CAuxConSystemData::TakeDamage(float* pfPercent, float* pfDamage, float* pfArg3)
{
    if (m_fLevel <= 0.0f)
        return false;
    float fAbsorb = m_fMax * 0.05f;
    if (fAbsorb > *pfDamage)
        fAbsorb = *pfDamage;
    float fOld = m_fLevel;
    m_fLevel -= *pfDamage;
    *pfDamage -= fAbsorb;
    *pfPercent = (fOld - m_fLevel) / fOld * 100.0f;
    return true;
}

// A mount (group ceSystemRackMount); Z:\Src\AoADBaseCode\MountSystemData.cpp. Placeholder.
class CSceneObj;
class CShipSystemManager;
// One attachment slot of a mount (MountSystemData.cpp, vtable 0x59e5e4).
// It is linked to the object type it holds. Placeholder names.
class CMountSystemData;
enum { MOUNTSLOTID = 0x8097da7a, MOUNTSLOTVER = 0x10001 };  // the slot's data block
enum { MOUNTLINK_TYPE = 0xa7870001 };   // the slot's link to the type it holds
enum { MOUNTLINK_OWNER = 0xa7870002 };  // the slot's link to its mount
// VTABLE: AOA_2_8_0 0x59e5e4
class CMountSlot : public CLifeLinker
{
public:
    // the type it held went away (slot 1)
    virtual void OnUnlink(unsigned long dwOwnerId, unsigned long dwData, bool bLast);
    CMountSlot();                       // in MountSystemData.cpp, expanded everywhere
    virtual ~CMountSlot();              // 0x4de110
    CMountSystemData* GetMount();       // 0x4de270
    void SetMount(CMountSystemData* pcMount);   // 0x4de2a0 relink to pcMount
    bool Read(class CDataStream* pcStream);     // 0x4de6b0
    void Write(class CDataStream* pcStream);    // inline in MountSystemData.cpp
    void SetType(CSceneObj* psType);            // 0x4de470
    void CopyFrom(const CMountSlot* pcSrc);     // inline in MountSystemData.cpp; the type's record isn't linked
    const CStr& GetName() const { return m_cName; }
    void SetChanged() { m_bChanged = true; }
    void SetLoaded(int i) { m_bLoaded = i > 0; m_iLoaded = i; }
    int GetLoaded() const { return m_iLoaded; }
    int GetCount();                     // 0x4de620 what it can use now
    void SetCount(int iCount);          // 0x4de630
    int AddCount(int iDelta);           // 0x4de660 returns the new count

    DWORD         m_dwSlotId;            // +0x20 serial number
    bool          m_bChanged;           // +0x24
    int           m_iType;              // +0x28 attachment type (OBJCLASS_*)
    CStr          m_cName;              // +0x2c
    CStr          m_cName2;             // +0x38
    CSceneObj*  m_psType;               // +0x44
    int           m_iCount;             // +0x48 most it holds
    int           m_iSelected;             // +0x4c set to 1 when missiles are refilled
    int           m_iLoaded;            // +0x50
    bool          m_bLoaded;            // +0x54
};

typedef CLinkIDNode<CMountSlot, unsigned int> CMountSlotNode;

// The name is from IsAttachable's warning.
// VTABLE: AOA_2_8_0 0x59e5f4 CLifeLinkItem
// VTABLE: AOA_2_8_0 0x59e608 CClassLinker<CShipSystem>
class CMountSystemData : public CShipSystem
{
public:
    CMountSystemData();                 // 0x4de9b0
    virtual ~CMountSystemData();        // 0x4deb30
    virtual void Reset();               // slot 12 0x4dec40 drop the slots, back to defaults
    virtual void Write(class CDataStream* pcStream);    // slot 15 0x4dedd0
    virtual void Read(class CDataStream* pcStream);     // slot 16 0x4df0e0
    virtual void CopyFrom(CShipSystem* pcSrc, bool bAll);   // slot 17 0x4df400
    bool IsAttachable(int iType);       // 0x4ded40
    // the slot already holding type psType (same class and names), or NULL
    // (placeholder name)
    CMountSlot* FindFreeSlot(CSceneObj* psType); // 0x4df8b0
    // the first slot holding attachments of type iType (0: any); GetNextSlot goes on
    CMountSlot* FindSlot(int iType);    // 0x4dfc90
    CMountSlot* GetNextSlot();          // 0x4dfd10
    void RemoveSlots();                 // 0x4df9a0 (placeholder name)
    void MoveSlot(CMountSlot* pcSlot, unsigned int uIndex);  // 0x4dfac0 (placeholder name)
    // one more of psType: counts up the slot holding it, or adds a slot (placeholder name)
    CMountSlot* AddSlot(CSceneObj* psType);                  // 0x4df640
    // bCycle: send the first missile slot to the back, then keep cycling
    // until a loaded one is first; returns it (placeholder name)
    CMountSlot* CycleMissileSlot(bool bCycle);  // 0x4dfd50
    void SetChanged() { m_bChanged = true; }
    void SetArmed(bool b) { m_bArmed = b; }
    bool IsChanged();                   // 0x4dfa70 the mount or any slot
    void ClearChanged();                // 0x4dfaa0

    DWORD                     m_dwUnkD4;    // +0xd4
    DWORD                     m_dwTypes;    // +0xd8 attachment types it takes: bit 3 0x5000, 4 0x5001, 2 0x5003, 1 0x5004, 0 0x5005
    bool                      m_bChanged;   // +0xdc
    bool                      m_bArmed;     // +0xdd set when its missiles are refilled
    int                       m_iSlotType;  // +0xe0 FindSlot/GetNextSlot filter
    CLinkIDList<CMountSlot>   m_cSlots;     // +0xe4
    CLinkIDNode<CMountSlot, unsigned int>* m_pcSlotIter;  // +0xf4
    DWORD GetLaunchTime() const { return m_dwLaunchTime; }
    DWORD GetReloadTime() const { return m_dwReloadTime; }
    DWORD                     m_dwLaunchTime;    // +0xf8 time of the last launch
    DWORD                     m_dwReloadTime;    // +0xfc ms until the next one, 10000 when made
};

// CShipSystemManager::m_cGroups: one list per system type, made on demand.
typedef CIndexList< CPtrDataList<CShipSystem> > CShipSysGroupArray;

// The systems that damage goes to, by their places in s_aiHitSystems.
// Placeholder names.
struct SMainSystems
{
    SMainSystems() { memset(this, 0, sizeof(*this)); }

    enum
    {
        ceMainHull          = 0,
        ceMainMissiles      = 1,    // the first missile mount instead
        ceMainGun           = 2,    // a gun, a new one for every hit
        ceMainECM           = 3,
        ceMainScanner       = 4,
        ceMainCommunication = 5,
        ceMainEngine        = 6,
        ceMainShieldGen     = 7,
        ceMainPowerPlant    = 8,
        ceMainInternalHull  = 9,
        ceCount             = 10
    };
    CShipSystem* m_apcSystems[ceCount];
};

// The systems a ship holds at +0x188 (hull, shields, ...). The life linker tells
// of changes (1: cleared, 2: copied).
// VTABLE: AOA_2_8_0 0x59e024 CLifeLinker
// VTABLE: AOA_2_8_0 0x59e034 CMultiConfig<CSystemConfig, unsigned int>
// VTABLE: AOA_2_8_0 0x59e044 CClassLinker<CShipSystemManager>
class CShipSystemManager : public CClassLinker<CShipSystemManager>, public CMultiConfig<CSystemConfig>, public CLifeLinker
{
public:
    CShipSystemManager();                     // 0x4d4830
    virtual ~CShipSystemManager();            // 0x4d4a10
    virtual void SaveConfig(CSystemConfig* pcConfig, unsigned int uConfig);     // 0x4d8cc0
    virtual void ApplyConfig(CSystemConfig* pcConfig, unsigned int uConfig);    // 0x4d8cf0
    virtual void InitConfig(CSystemConfig* pcConfig, unsigned int uConfig);     // 0x4d8ee0
    void Read(class CDataStream& rcStream);                 // 0x4d4fe0 the systems
    void Write(class CDataStream& rcStream);                // called by nothing, so not in the exe
    // version 1 of the same; false for any other (placeholder name)
    bool ReadOld(class CDataStream& rcStream, unsigned int uVer);   // 0x4d5440
    void WriteWeaponConfig(class CDataStream& rcStream);    // 0x4d8fb0 (placeholder name)
    bool ReadWeaponConfig(class CDataStream& rcStream);     // 0x4d9310 (placeholder name)
    // put pcSystem at place iIndex of the list (placeholder name)
    void MoveSystem(CShipSystem* pcSystem, int iIndex);     // 0x4d86a0
    void SetCurrentValue(int iGroup);                       // 0x4d9a10 (placeholder name)
    void LinkGfxItems(class CGfxObj* pcGfx)  ;         // 0x4d9bd0 (placeholder name)

    CShipSystem* Get(int iGroup);       // 0x4d9d80 first system of a group (4 shields, 0x15 internal hull), -1 for all
    CShipSystem* GetNext();             // 0x4d9de0
    // make a system of type eType named rcName and file it in its group and the full list
    CShipSystem* AddSystem(const CStr& rcName, int eType);  // 0x4d83c0
    void RecountSystems();              // 0x4da6a0
    CShipSystem* AddSystemDef(const CStr& rcName, const SShipSystemDef* pcDef); // 0x4d5800
    // first/next mount system that can take an attachment of type iType (0x5000-0x5005)
    CShipSystem* GetFirstMount(int iType);  // 0x4d9e10
    CShipSystem* GetNextMount();            // 0x4d9f00
    CShipSystem* GetAt(int iIndex);
    CShipSystem* FindById(DWORD dwId);
    CShipSystem* FindByName(const char* pcName);
    CShipSystem* FindGunById(DWORD dwId, int iIndex);
    CShipSystem* FindBest(int iType, DWORD dwId, const char* pcName);
    CShipSystem* GetNthUntyped(int iIndex);
    void Clear() { RemoveAllSystems(); }
    // the constructor's defaults (placeholder name)
    void Init()
    {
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
        m_i98 = -1;
        m_dwUnka0 = 0;
        m_psMain = new SMainSystems;
        m_uMuzzleSpeed = 0;
    }
    int GetCurrentValue();
    void SetGuns(bool bOn)
    {
        int iGroup = GetCurrentValue();
        SetGunState(iGroup, bOn);
    }
    // make the guns go by the group in use again (placeholder name)
    void UpdateGunGroup() { SetCurrentValue(GetCurrentValue()); }
    void DoDamage(float fDamage, float fDetune);    // 0x4da030
    CShipSystem* GetMain(int i) { return m_psMain->m_apcSystems[i]; }
    float GetMaxRepair() const { return m_fMaxRepair; }
    // how many systems a group has
    unsigned int GetGroupSize(unsigned int uGroup)
    {
        return m_cGroups.IsUsed(uGroup) ? m_cGroups[uGroup]->GetCount() : 0;
    }
    // system uIndex of a group
    CShipSystem* GetSystem(unsigned int uGroup, unsigned int uIndex)
    {
        return m_cGroups.IsUsed(uGroup) == true ? m_cGroups[uGroup]->GetNodeItem(uIndex) : NULL;
    }
    // the same by the list's own item lookup, which the turrets use (placeholder name)
    CShipSystem* GetSystemItem(unsigned int uGroup, unsigned int uIndex)
    {
        if (m_cGroups.IsUsed(uGroup))
            return m_cGroups[uGroup]->GetItemAt(uIndex);
        return NULL;
    }
    signed char GetLevelPercent();  // 0x4d8530 over the systems that aren't type 4
    void UpdateView(CView* pcGenView, int iWhat, int iArg);
    unsigned int Update();                 // 0x4d8600 the average range of the ready guns, 0 without guns
    unsigned int CalcMuzzleSpeed();        // inline in Update (placeholder name)
    void SetGunState(int iGun, bool bOn);
    // copy pcSrc's systems; without bAppend drop ours first (placeholder name)
    void CopyFrom(CShipSystemManager* pcSrc, bool bAppend);   // 0x4d4e70
    void RemoveAllSystems();            // 0x4d4d10 (placeholder name)
    // move a system to place iPos of the list (placeholder name)
    void SetOrder(CShipSystem* pcSystem, int iPos);     // 0x4d86a0
    // every 5 s of timer time: charge, then tick, each system (placeholder name)
    void TickSystems();                 // 0x4d5910
    // every 30 ms: the one system that supplies power (GetPower != 0) feeds
    // the others' Drain, then the spare is offered to the rest through Charge
    // until it runs out or nobody takes more; then tick and share the pool.
    // The argument is unused. (placeholder name)
    void TickPower(float);              // 0x4d5aa0
    // share fTime's worth of the repair points among the systems to be repaired,
    // then tell the views (placeholder name)
    void RepairSystems(float fTime, float fScale); // 0x4d8a20

                                                        // +0x40 CMultiConfig, +0x58 CLifeLinker
    SMainSystems*                     m_psMain;         // +0x78
    bool                              m_bUnlimited;     // +0x7c the repair points are not used up
    BYTE                              m_abUnk7d[0x3];   // +0x7d
    float                             m_fRepairPoints;  // +0x80 what is left (50 for the player's ship)
    float                             m_fMaxRepair;     // +0x84 (50; an energy pod adds its own)
    float                             m_fRepairRate;    // +0x88 points per second (0.1)
    float                             m_fAutoRepairPoint; // +0x8c automatic repair stops there
    unsigned int                      m_uMuzzleSpeed;   // +0x90 weighted average over the ready guns (Update)
    BYTE                              m_abUnk94[0x4];   // +0x94
    int                               m_i98;            // +0x98
    BYTE                              m_abUnk9c[0x4];   // +0x9c
    DWORD                             m_dwUnka0;        // +0xa0
    BYTE                              m_abUnka4[0x8];   // +0xa4
    CPtrDataList<CShipSystem>         m_cSystems;       // +0xac every system
    CShipSysGroupArray                m_cGroups;        // +0xbc the systems of each group (0x30 bytes)
    CPtrDNode<CShipSystem>*           m_pcIter;         // +0xec Get/GetNext position
    int                               m_iIterGroup;     // +0xf0
    int                               m_iMountType;     // +0xf4 GetFirstMount/GetNextMount filter
    float                             m_fLastTick;      // +0xf8 timer ms of the last TickSystems; 0 with the lists
};

#endif
