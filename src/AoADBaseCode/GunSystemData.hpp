// The gun system (Z:\Src\AoADBaseCode\GunSystemData.hpp/.cpp). Placeholder:
// only what the matched functions use is declared.
#ifndef GUNSYSTEMDATA_HPP
#define GUNSYSTEMDATA_HPP

#include "../UtilCode/AoAAssert.hpp"
#include "AoA_ShipSystem.hpp"

class CGunShipSystem : public CShipSystem
{
public:
    CGunShipSystem();                                           // 0x4dba30
    virtual bool IsGunSystem();                                 // slot 7
    void LoadGuns(const SGunSystemRec* pcRec);                  // 0x4dd070
    void SetGunState(int iGun, int iState);                     // 0x4dc3a0
    bool IsReady();                                             // 0x4dc330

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
    void SetUnkFC(DWORD dw);                                    // 0x4dc0b0

    bool  m_bD4;                // +0xd4
    bool  m_bD5;                // +0xd5 latches once m_bD4 is set
    BYTE  m_abUnkD6[0x16];      // +0xd6
    DWORD m_dwReadyAt;          // +0xec timer tick (g_pTimer) it is ready again
    DWORD m_dwGunMask;          // +0xf0 one bit per gun group
    BYTE  m_abUnkF4[0x8];       // +0xf4
    DWORD m_dwUnkFC;            // +0xfc
    BYTE  m_abUnk100[0x1a];     // +0x100
    unsigned short m_usDamage;  // +0x11a damage per hit
    float m_fDamageScale;       // +0x11c
    unsigned short m_usRange;   // +0x120
    BYTE  m_abUnk122[0x3a];     // +0x122
    signed char m_cGrade;       // +0x15c the gun's weight in Update is m_cGrade / 4 + 1
    BYTE  m_abUnk15d[7];        // +0x15d (the factory news 0x164 bytes)
};

#endif
