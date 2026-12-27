// The gun system (Z:\Src\AoADBaseCode\GunSystemData.hpp/.cpp). Placeholder:
// only what the matched functions use is declared.
#ifndef GUNSYSTEMDATA_HPP
#define GUNSYSTEMDATA_HPP

#include "AoAAssert.hpp"
#include "AoA_ShipSystem.hpp"
#include "DataStream.hpp"

// The gun configuration block in a saved ship (SaveConfig/LoadConfig).
enum
{
    GUNCONFIGID  = 0x508c0000,
    GUNCONFIGVER = 0x508c0001
};

// The gun's own block in a saved ship (Write, Read 0x4dcbd0): id, then a
// version word whose high half is non-zero from version 1 on.
enum
{
    GUNDATAID  = 0x508d0000,
    GUNDATAVER = 0x508c0003
};

// VTABLE: AOA_2_8_0 0x59e50c CLifeLinkItem
// VTABLE: AOA_2_8_0 0x59e520 CClassLinker<CShipSystem>
class CGunSystemData : public CShipSystem
{
public:
    virtual void CopyFrom(CShipSystem* pcSrc, bool bAll);       // slot 17 0x4dcf80
    virtual void Drain(float fTime, float* pfUsed, float* pfOut); // slot 18 0x4dc0c0
    virtual void Tick(float fTime);                             // slot 20 0x4dc1e0
    bool CheckCharged();                                        // 0x4dd370
    bool IsReloaded();                                          // 0x4dd2f0 (placeholder name)
    void ResetReload();                                         // 0x4dd440 (placeholder name)
    void RandomizeReload();                                     // 0x4dd100 (placeholder name)
    void Cool(float fCool);                                     // 0x4dd490 Drain's cooling step
    void AddGradeName(CStr& rcName);                            // 0x4dd540 append "G250".."C850"
    CGunSystemData();                                           // 0x4dba30
    virtual bool IsGunSystem() { return true; }                 // slot 7 0x4dbbc0
    // slot 10 0x4dbbd0 not while grade 0
    virtual void SetEnabled(bool bEnabled)
    {
        if (m_iGrade != 0)
            m_bEnabled = bEnabled;
    }
    virtual void Reset();                                       // slot 12 0x4dbc90
    void LoadGuns(const SGunSystemRec* pcRec);                  // 0x4dd070
    virtual void SetDefinition(const SShipSystemDef* pcDef);    // slot 9 0x4dd1b0
    virtual void GetDefinition(SShipSystemDef* pcDef);          // slot 11 0x4dd250
    // sets or clears one bit of a mask (placeholder name)
    static void SetBit(DWORD& rdwMask, int iBit, bool bOn)
    {
        if (bOn)
            rdwMask |= 1 << iBit;
        else
            rdwMask &= ~(1 << iBit);
    }
    void SetGunState(int iGun, bool bOn);                       // 0x4dc3a0 iGun < 0: just the flag
    void AddGun(int lGroup);                                    // 0x4dc410
    void RemoveGun(int lGroup);                                 // 0x4dc4b0
    bool IsReady();                                             // 0x4dc330
    int GetCaliber();                                           // 0x4dbc10 (placeholder name)
    void SetGrade(char cGrade);                                 // 0x4dbd50 stats from the grade table
    // the gun groups to and from a saved ship (placeholder names)
    virtual void Write(CDataStream* pcStream);                  // slot 15 0x4dc890
    virtual void Read(CDataStream* pcStream);                   // slot 16 0x4dcbd0
    void SaveConfig(CDataStream* pcStream);                     // 0x4dc550
    bool LoadConfig(CDataStream* pcStream);                     // 0x4dc6c0 false: no gun block here

    int GetGrade() { return m_iGrade; }
    bool HasGun(int lGroup)
    {
#ifdef AOA_BUILT_FROM_Z   // AoA_ShipSystem.cpp, which the original compiled from Z:\Src and finds this header beside itself
#line 165 "Z:\\Src\\AoADBaseCode\\GunSystemData.hpp"
#endif
#line 165
        AOA_ASSERT(lGroup < 32);
        return (m_dwGunMask & (1 << lGroup)) ? true : false;
    }

    // Read through an accessor: the original copies it with fld/fstp.
    float GetDamageScale() { return m_fDamageScale; }

    bool IsTriggered();                                         // 0x4dc370
    void SetTriggered(bool b);                                  // 0x4dc380
    float GetRate() { return m_fRate; }
    // the rate it fires at now, 0 when it is too hot (placeholder name)
    float GetSentRate() { return m_bTriggerToSend && m_sHeat < m_sHeatHigh ? m_fRate : 0.0f; }
    float GetLastRate() { return m_fSentRate; }
    void SetRate(float fRate);                                  // 0x4dc0b0
    void OnShot();                                              // 0x4dc2c0 reset the charge after a shot

    // everything of its own from another gun; the original's is probably the
    void SetLastShot(DWORD dwAt) { m_dwLastShot = dwAt; }
    // compiler's assignment of a struct at +0xd4 (placeholder name)
    void CopyGun(const CGunSystemData* pcSrc)
    {
        m_bTriggered = pcSrc->m_bTriggered;
        m_bTriggerToSend = pcSrc->m_bTriggerToSend;
        m_dwOnGuns = pcSrc->m_dwOnGuns;
        m_dwResetAt = pcSrc->m_dwResetAt;
        m_dwRefireTime = pcSrc->m_dwRefireTime;
        m_dwChargedAt = pcSrc->m_dwChargedAt;
        m_fMissing = pcSrc->m_fMissing;
        m_dwReadyAt = pcSrc->m_dwReadyAt;
        m_dwGunMask = pcSrc->m_dwGunMask;
        m_iShotsLeft = pcSrc->m_iShotsLeft;
        m_dwLastShot = pcSrc->m_dwLastShot;
        m_fRate = pcSrc->m_fRate;
        m_sHeat = pcSrc->m_sHeat;
        m_sHeatPerShot = pcSrc->m_sHeatPerShot;
        m_sCooling = pcSrc->m_sCooling;
        m_sHeatWarm = pcSrc->m_sHeatWarm;
        m_sHeatHigh = pcSrc->m_sHeatHigh;
        m_dw10c = pcSrc->m_dw10c;
        m_dw110 = pcSrc->m_dw110;
        m_dw114 = pcSrc->m_dw114;
        m_us118 = pcSrc->m_us118;
        m_usDamage = pcSrc->m_usDamage;
        m_fDamageScale = pcSrc->m_fDamageScale;
        m_usMuzzleSpeed = pcSrc->m_usMuzzleSpeed;
        m_usShotLife = pcSrc->m_usShotLife;
        m_bTurretFire = pcSrc->m_bTurretFire;
        m_cFireSound = pcSrc->m_cFireSound;
        m_cStr134 = pcSrc->m_cStr134;
        m_fSentRate = pcSrc->m_fSentRate;
        m_v144 = pcSrc->m_v144;
        m_v150 = pcSrc->m_v150;
        m_iGrade = pcSrc->m_iGrade;
        m_dwGunType = pcSrc->m_dwGunType;
    }

    bool  m_bTriggered;         // +0xd4 the fire key is down, or the AI fires
    bool  m_bTriggerToSend;     // +0xd5 stays set until EVENT_PROPAGATE_DELAYED_FIRE
    BYTE  m_abUnkD6[0x2];       // +0xd6
    DWORD m_dwOnGuns;           // +0xd8 one bit per gun group that is on
    DWORD m_dwResetAt;          // +0xdc timer tick of the last Reset
    DWORD m_dwRefireTime;       // +0xe0 ticks between the last two full charges
    DWORD m_dwChargedAt;        // +0xe4 tick it was last full
    float m_fMissing;           // +0xe8 m_fCapacity - m_fEnergy at the last tick
    DWORD m_dwReadyAt;          // +0xec timer tick (g_pcTime) it is ready again
    uint32 m_dwGunMask;         // +0xf0 one bit per gun group
    int   m_iShotsLeft;         // +0xf4 of a gun pod; -1 no limit
    DWORD m_dwLastShot;         // +0xf8 timer tick of the last shot, backdated by the reload
    float m_fRate;              // +0xfc shots per second; 0 means m_fMaxRate / m_fCapacity
    short m_sHeat;              // +0x100 raised by m_sHeatPerShot per shot, cools in Drain
    short m_sHeatPerShot;       // +0x102
    short m_sCooling;           // +0x104 heat lost per second at full level
    short m_sHeatWarm;          // +0x106 the heat display turns from yellow to red there
    short m_sHeatHigh;          // +0x108 above it the gun cools at a third of the rate
    BYTE  m_abUnk10a[2];        // +0x10a
    DWORD m_dw10c;              // +0x10c
    DWORD m_dw110;              // +0x110
    DWORD m_dw114;              // +0x114
    unsigned short m_us118;     // +0x118
    unsigned short m_usDamage;  // +0x11a damage per hit
    float m_fDamageScale;       // +0x11c
    unsigned short m_usMuzzleSpeed; // +0x120 speed of a shot
    unsigned short m_usShotLife; // +0x122 ms a shot flies
    bool  m_bTurretFire;        // +0x124 set by the turret AI
    BYTE  m_abUnk125[0x3];      // +0x125
    CStr  m_cFireSound;         // +0x128
    CStr  m_cStr134;            // +0x134
    float m_fSentRate;          // +0x140 the rate the server was last told
    CXYZ_f m_v144;             // +0x144
    CXYZ_f m_v150;             // +0x150
    int   m_iGrade;             // +0x15c the gun's weight in Update is (signed char)m_iGrade / 4 + 1
    DWORD m_dwGunType;          // +0x160 ceSystemGun, ceSystemCannon or ceSystemTurret (the factory news 0x164 bytes)
};

// One row of the gun grade table (0x24 bytes, indexed by grade 0 to 11).
struct SGunGrade
{
    int   iCaliber;             // +0x00 250 to 850, not read: GetCaliber has its own
    unsigned short usMuzzleSpeed; // +0x04
    unsigned short usShotLife;  // +0x06
    unsigned short us04;        // +0x08
    unsigned short usDamage;    // +0x0a
    float fDamageScale;         // +0x0c
    float fMaxRate;             // +0x10
    float fCapacity;            // +0x14
    short sHeatPerShot;         // +0x18
    short sCooling;             // +0x1a
    short sHeatWarm;            // +0x1c
    short sHeatHigh;            // +0x1e
    char  cName;                // +0x20 index into the sound name table
};
extern SGunGrade g_asGunGrades[];   // 0x5d6a20

#endif
