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
class CGunShipSystem : public CShipSystem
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
    CGunShipSystem();                                           // 0x4dba30
    virtual void SetEnabled(bool bEnabled);                     // slot 10 0x4dbbd0 not while grade 0
    virtual void Reset();                                       // slot 12 0x4dbc90
    virtual bool IsGunSystem();                                 // slot 7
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
    int GetGradeValue();                                        // 0x4dbc10 (placeholder name)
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

    bool GetFlagD4();                                           // 0x4dc370
    void SetFlagD4(bool b);                                     // 0x4dc380
    float GetRate() { return m_fRate; }
    // the rate it fires at now, 0 when it is too hot (placeholder name)
    float GetSentRate() { return m_bD5 && m_sHeat < m_sHeatHigh ? m_fRate : 0.0f; }
    float GetLastRate() { return m_fSentRate; }
    void SetRate(float fRate);                                  // 0x4dc0b0
    void OnShot();                                              // 0x4dc2c0 reset the charge after a shot

    // everything of its own from another gun; the original's is probably the
    void SetLastShot(DWORD dwAt) { m_dwLastShot = dwAt; }
    // compiler's assignment of a struct at +0xd4 (placeholder name)
    void CopyGun(const CGunShipSystem* pcSrc)
    {
        m_bD4 = pcSrc->m_bD4;
        m_bD5 = pcSrc->m_bD5;
        m_dwOnGuns = pcSrc->m_dwOnGuns;
        m_dwResetAt = pcSrc->m_dwResetAt;
        m_dwRefireTime = pcSrc->m_dwRefireTime;
        m_dwChargedAt = pcSrc->m_dwChargedAt;
        m_fMissing = pcSrc->m_fMissing;
        m_dwReadyAt = pcSrc->m_dwReadyAt;
        m_dwGunMask = pcSrc->m_dwGunMask;
        m_iF4 = pcSrc->m_iF4;
        m_dwLastShot = pcSrc->m_dwLastShot;
        m_fRate = pcSrc->m_fRate;
        m_sHeat = pcSrc->m_sHeat;
        m_sHeatPerShot = pcSrc->m_sHeatPerShot;
        m_sCooling = pcSrc->m_sCooling;
        m_s106 = pcSrc->m_s106;
        m_sHeatHigh = pcSrc->m_sHeatHigh;
        m_dw10c = pcSrc->m_dw10c;
        m_dw110 = pcSrc->m_dw110;
        m_dw114 = pcSrc->m_dw114;
        m_us118 = pcSrc->m_us118;
        m_usDamage = pcSrc->m_usDamage;
        m_fDamageScale = pcSrc->m_fDamageScale;
        m_usRange = pcSrc->m_usRange;
        m_us122 = pcSrc->m_us122;
        m_b124 = pcSrc->m_b124;
        m_cStr128 = pcSrc->m_cStr128;
        m_cStr134 = pcSrc->m_cStr134;
        m_fSentRate = pcSrc->m_fSentRate;
        m_v144 = pcSrc->m_v144;
        m_v150 = pcSrc->m_v150;
        m_iGrade = pcSrc->m_iGrade;
        m_dw160 = pcSrc->m_dw160;
    }

    bool  m_bD4;                // +0xd4
    bool  m_bD5;                // +0xd5 latches once m_bD4 is set
    BYTE  m_abUnkD6[0x2];       // +0xd6
    DWORD m_dwOnGuns;           // +0xd8 one bit per gun group that is on
    DWORD m_dwResetAt;          // +0xdc timer tick of the last Reset
    DWORD m_dwRefireTime;       // +0xe0 ticks between the last two full charges
    DWORD m_dwChargedAt;        // +0xe4 tick it was last full
    float m_fMissing;           // +0xe8 m_f70 - m_f84 at the last tick
    DWORD m_dwReadyAt;          // +0xec timer tick (g_pcTime) it is ready again
    uint32 m_dwGunMask;         // +0xf0 one bit per gun group
    int   m_iF4;                // +0xf4 counts down once per shot
    DWORD m_dwLastShot;         // +0xf8 timer tick of the last shot, backdated by the reload
    float m_fRate;              // +0xfc shots per second; 0 means m_f74 / m_f70
    short m_sHeat;              // +0x100 raised by m_sHeatPerShot per shot, cools in Drain
    short m_sHeatPerShot;       // +0x102
    short m_sCooling;           // +0x104 heat lost per second at full level
    short m_s106;               // +0x106
    short m_sHeatHigh;          // +0x108 above it the gun cools at a third of the rate
    BYTE  m_abUnk10a[2];        // +0x10a
    DWORD m_dw10c;              // +0x10c
    DWORD m_dw110;              // +0x110
    DWORD m_dw114;              // +0x114
    unsigned short m_us118;     // +0x118
    unsigned short m_usDamage;  // +0x11a damage per hit
    float m_fDamageScale;       // +0x11c
    unsigned short m_usRange;   // +0x120
    unsigned short m_us122;     // +0x122
    bool  m_b124;               // +0x124
    BYTE  m_abUnk125[0x3];      // +0x125
    CStr  m_cStr128;            // +0x128
    CStr  m_cStr134;            // +0x134
    float m_fSentRate;          // +0x140 the rate the server was last told
    CXYZ_f m_v144;             // +0x144
    CXYZ_f m_v150;             // +0x150
    int   m_iGrade;             // +0x15c the gun's weight in Update is (signed char)m_iGrade / 4 + 1
    DWORD m_dw160;              // +0x160 (the factory news 0x164 bytes)
};

// One row of the gun grade table (0x24 bytes, indexed by grade 0 to 11).
struct SGunGrade
{
    int   iUnk00;               // +0x00 250 to 850, not used by the client
    unsigned short usRange;     // +0x04
    unsigned short us02;        // +0x06
    unsigned short us04;        // +0x08
    unsigned short usDamage;    // +0x0a
    float fDamageScale;         // +0x0c
    float f0c;                  // +0x10
    float f10;                  // +0x14
    short sHeatPerShot;         // +0x18
    short sCooling;             // +0x1a
    short s18;                  // +0x1c
    short sHeatHigh;            // +0x1e
    char  cName;                // +0x20 index into the sound name table
};
extern SGunGrade g_asGunGrades[];   // 0x5d6a20

#endif
