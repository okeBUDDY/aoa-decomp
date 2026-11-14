// The gun system (Z:\Src\AoADBaseCode\GunSystemData.hpp/.cpp). Placeholder:
// only what the matched functions use is declared.
#ifndef GUNSYSTEMDATA_HPP
#define GUNSYSTEMDATA_HPP

#include "../UtilCode/AoAAssert.hpp"
#include "AoA_ShipSystem.hpp"
#include "../UtilCode/DataStream.hpp"

// The gun configuration block in a saved ship (SaveConfig/LoadConfig).
enum
{
    GUNCONFIGID  = 0x508c0000,
    GUNCONFIGVER = 0x508c0001
};

struct SGunVec
{
    float x, y, z;
};

class CGunShipSystem : public CShipSystem
{
public:
    virtual void CopyFrom(CShipSystem* pcSrc, bool bAll);       // slot 17 0x4dcf80
    virtual void Drain(float fTime, float* pfUsed, float* pfOut); // slot 18 0x4dc0c0
    virtual void Tick(float fTime);                             // slot 20 0x4dc1e0
    bool CheckCharged();                                        // 0x4dd370
    CGunShipSystem();                                           // 0x4dba30
    virtual bool IsGunSystem();                                 // slot 7
    void LoadGuns(const SGunSystemRec* pcRec);                  // 0x4dd070
    void SetGunState(int iGun, bool bOn);                       // 0x4dc3a0 iGun < 0: just the flag
    void AddGun(int lGroup);                                    // 0x4dc410
    void RemoveGun(int lGroup);                                 // 0x4dc4b0
    bool IsReady();                                             // 0x4dc330
    int GetGradeValue();                                        // 0x4dbc10 (placeholder name)
    // the gun groups to and from a saved ship (placeholder names)
    void SaveConfig(CDataStream* pcStream);                     // 0x4dc550
    bool LoadConfig(CDataStream* pcStream);                     // 0x4dc6c0 false: no gun block here

    bool HasGun(int lGroup)
    {
#line 165
        AOA_ASSERT(lGroup < 32);
        return (m_dwGunMask & (1 << lGroup)) != 0;
    }

    // Read through an accessor: the original copies it with fld/fstp.
    float GetDamageScale() { return m_fDamageScale; }

    bool GetFlagD4();                                           // 0x4dc370
    void SetFlagD4(bool b);                                     // 0x4dc380
    void SetRate(float fRate);                                  // 0x4dc0b0
    void OnShot();                                              // 0x4dc2c0 reset the charge after a shot

    bool  m_bD4;                // +0xd4
    bool  m_bD5;                // +0xd5 latches once m_bD4 is set
    BYTE  m_abUnkD6[0x2];       // +0xd6
    DWORD m_dwOnGuns;           // +0xd8 one bit per gun group that is on
    BYTE  m_abUnkDC[0x4];       // +0xdc
    DWORD m_dwRefireTime;       // +0xe0 ticks between the last two full charges
    DWORD m_dwChargedAt;        // +0xe4 tick it was last full
    float m_fMissing;           // +0xe8 m_f70 - m_f84 at the last tick
    DWORD m_dwReadyAt;          // +0xec timer tick (g_pTimer) it is ready again
    uint32 m_dwGunMask;         // +0xf0 one bit per gun group
    int   m_iF4;                // +0xf4 counts down once per shot
    DWORD m_dwLastShot;         // +0xf8 timer tick of the last shot, backdated by the reload
    float m_fRate;              // +0xfc shots per second; 0 means m_f74 / m_f70
    short m_sHeat;              // +0x100 raised by m_sHeatPerShot per shot, cools in Drain
    short m_sHeatPerShot;       // +0x102
    short m_sCooling;           // +0x104 heat lost per second at full level
    BYTE  m_abUnk106[0x2];      // +0x106
    short m_sHeatHigh;          // +0x108 above it the gun cools at a third of the rate
    BYTE  m_abUnk10a[0x10];     // +0x10a
    unsigned short m_usDamage;  // +0x11a damage per hit
    float m_fDamageScale;       // +0x11c
    unsigned short m_usRange;   // +0x120
    BYTE  m_abUnk122[0x6];      // +0x122
    CStr  m_cStr128;            // +0x128
    CStr  m_cStr134;            // +0x134
    BYTE  m_abUnk140[0x4];      // +0x140
    SGunVec m_v144;             // +0x144
    SGunVec m_v150;             // +0x150
    int   m_iGrade;             // +0x15c the gun's weight in Update is (signed char)m_iGrade / 4 + 1
    DWORD m_dw160;              // +0x160 (the factory news 0x164 bytes)
};

#endif
