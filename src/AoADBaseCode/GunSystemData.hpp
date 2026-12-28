// The gun system (Z:\Src\AoADBaseCode\GunSystemData.hpp/.cpp).
#ifndef GUNSYSTEMDATA_HPP
#define GUNSYSTEMDATA_HPP

#include "AoAAssert.hpp"
#include "AoA_ShipSystem.hpp"
#include "DataStream.hpp"

// the grades of the guns, named as the game names them
#define GUNGRADE_NONE 0
#define GUNGRADE_G250 1
#define GUNGRADE_G280 2
#define GUNGRADE_G310 3
#define GUNGRADE_G360 4
#define GUNGRADE_G410 5
#define GUNGRADE_G460 6
#define GUNGRADE_C550 7  // from here on cannons
#define GUNGRADE_C650 8
#define GUNGRADE_C750 9
#define GUNGRADE_C850 10

// The gun configuration block in a saved ship (SaveConfig/LoadConfig).
enum { GUNCONFIGID = 0x508C0000, GUNCONFIGVER = 0x508C0001 };

// The gun's own block in a saved ship (Write, Read 0x4DCBD0): id, then a
// version word whose high half is non-zero from version 1 on.
enum { GUNDATAID = 0x508D0000, GUNDATAVER = 0x508C0003 };

// VTABLE: AOA_2_8_0 0x59E50C CLifeLinkItem
// VTABLE: AOA_2_8_0 0x59E520 CClassLinker<CShipSystem>
class CGunSystemData : public CShipSystem {
 public:
  virtual void CopyFrom(CShipSystem* pcSrc, bool bAll);  // slot 17 0x4DCF80
  virtual void Drain(float fTime, float* pfUsed,
                     float* pfWanted);  // slot 18 0x4DC0C0
  virtual void Tick(float fTime);       // slot 20 0x4DC1E0
  bool CheckCharged();                  // 0x4DD370
  bool IsReloaded();                    // 0x4DD2F0
#if AOA_VERSION >= AOA_2_9_2
  // How long a gun takes from one shot to the next.
  enum EReload {
    ceReloadNormal = 0,
    ceReloadLargeShip = 1,
    ceReloadStation = 2,
  };
  void ResetReload(int iReload);
#else
  void ResetReload();  // 0x4DD440
#endif
  void RandomizeReload();                      // 0x4DD100
  void Cool(float fCool);                      // 0x4DD490 Drain's cooling step
  void AddGradeName(CStr& rcName);             // 0x4DD540 append "G250".."C850"
  CGunSystemData();                            // 0x4DBA30
  virtual bool IsGunSystem() { return true; }  // slot 7 0x4DBBC0
  // slot 10 0x4DBBD0 not while grade 0
  virtual void SetEnabled(bool bEnabled) {
    if (m_iGrade != GUNGRADE_NONE) m_bEnabled = bEnabled;
  }
  virtual void Reset();                                     // slot 12 0x4DBC90
  void LoadGuns(const SGunSystemRec* pcRec);                // 0x4DD070
  virtual void SetDefinition(const SShipSystemDef* pcDef);  // slot 9 0x4DD1B0
  virtual void GetDefinition(SShipSystemDef* pcDef);        // slot 11 0x4DD250
  // sets or clears one bit of a mask
  static void SetBit(DWORD& rdwMask, int iBit, bool bOn) {
    if (bOn)
      rdwMask |= 1u << iBit;
    else
      rdwMask &= ~(1u << iBit);
  }
  void SetGunState(int iGroup, bool bOn);  // 0x4DC3A0 iGroup < 0: just the flag
  void AddToGroup(int lGroup);             // 0x4DC410
  void RemoveFromGroup(int lGroup);        // 0x4DC4B0
  bool IsReady();                          // 0x4DC330
  int GetCaliber();                        // 0x4DBC10
  void SetGrade(char cGrade);  // 0x4DBD50 stats from the grade table
  // the gun groups to and from a saved ship
  virtual void Write(CDataStream* pcStream);  // slot 15 0x4DC890
  virtual void Read(CDataStream* pcStream);   // slot 16 0x4DCBD0
  void SaveConfig(CDataStream* pcStream);     // 0x4DC550
  bool LoadConfig(CDataStream* pcStream);  // 0x4DC6C0 false: no gun block here

  int GetGrade() { return m_iGrade; }
  bool IsInGroup(int lGroup) {
    // AoA_ShipSystem.cpp finds this header beside itself, so its folder is that
    // of the file: Z:\Src for 2.8.0, with the other files in later builds
#ifdef INCLUDED_BY_SHIP_SYSTEM
#if AOA_VERSION >= AOA_2_9_2
#line 165 "C:\\dv\\aoa\\Src\\AoADBaseCode\\GunSystemData.hpp"
#elif AOA_VERSION >= AOA_2_8_2
#line 165 "D:\\dv\\aoa\\Src\\AoADBaseCode\\GunSystemData.hpp"
#else
#line 165 "Z:\\Src\\AoADBaseCode\\GunSystemData.hpp"
#endif
#endif
#line LINE_IN(165, 165, 176)
    AOA_ASSERT(lGroup < 32);
    return (m_uGroups & (1u << lGroup)) ? true : false;
  }

  // Read through an accessor: the original copies it with fld/fstp.
  float GetDeharm() { return m_fDeharm; }

  bool IsTriggered();         // 0x4DC370
  void SetTriggered(bool b);  // 0x4DC380
  float GetRate() { return m_fRate; }
  // the rate it fires at now, 0 when it is too hot
  float GetSentRate() {
    return m_bTriggerToSend && m_sHeat < m_sHeatHigh ? m_fRate : 0.0f;
  }
  float GetLastRate() { return m_fSentRate; }
  void SetRate(float fRate);  // 0x4DC0B0
  void OnShot();              // 0x4DC2C0 reset the charge after a shot

  void SetNextShot(DWORD dwAt) { m_dwNextShot = dwAt; }
  // everything of its own from another gun; the original's is probably the
  // compiler's assignment of a struct at +0xD4
  void CopyGun(const CGunSystemData* pcSrc) {
    m_bTriggered = pcSrc->m_bTriggered;
    m_bTriggerToSend = pcSrc->m_bTriggerToSend;
    m_dwOnGroups = pcSrc->m_dwOnGroups;
    m_dwResetAt = pcSrc->m_dwResetAt;
    m_dwRefireTime = pcSrc->m_dwRefireTime;
    m_dwChargedAt = pcSrc->m_dwChargedAt;
    m_fMissing = pcSrc->m_fMissing;
    m_dwReadyAt = pcSrc->m_dwReadyAt;
    m_uGroups = pcSrc->m_uGroups;
    m_iShotsLeft = pcSrc->m_iShotsLeft;
    m_dwNextShot = pcSrc->m_dwNextShot;
    m_fRate = pcSrc->m_fRate;
    m_sHeat = pcSrc->m_sHeat;
    m_sHeatPerShot = pcSrc->m_sHeatPerShot;
    m_sCooling = pcSrc->m_sCooling;
    m_sHeatWarm = pcSrc->m_sHeatWarm;
    m_sHeatHigh = pcSrc->m_sHeatHigh;
    m_dwUnusedA = pcSrc->m_dwUnusedA;
    m_dwUnusedB = pcSrc->m_dwUnusedB;
    m_dwUnusedC = pcSrc->m_dwUnusedC;
    m_usUnused = pcSrc->m_usUnused;
    m_usCracking = pcSrc->m_usCracking;
    m_fDeharm = pcSrc->m_fDeharm;
    m_usMuzzleSpeed = pcSrc->m_usMuzzleSpeed;
    m_usShotLife = pcSrc->m_usShotLife;
    m_bTurretFire = pcSrc->m_bTurretFire;
#if AOA_VERSION >= AOA_2_9_2
    m_bSlow = pcSrc->m_bSlow;
#endif
    m_cFireSound = pcSrc->m_cFireSound;
    m_cUnusedSound = pcSrc->m_cUnusedSound;
    m_fSentRate = pcSrc->m_fSentRate;
    m_vUnusedNear = pcSrc->m_vUnusedNear;
    m_vUnusedFar = pcSrc->m_vUnusedFar;
    m_iGrade = pcSrc->m_iGrade;
    m_dwGunType = pcSrc->m_dwGunType;
  }

  bool m_bTriggered;       // +0xD4 the fire key is down, or the AI fires
  bool m_bTriggerToSend;   // +0xD5 stays set until EVENT_PROPAGATE_DELAYED_FIRE
  BYTE m_abPaddingA[0x2];  // +0xD6
  DWORD m_dwOnGroups;      // +0xD8 one bit per gun group that is on
  DWORD m_dwResetAt;       // +0xDC timer tick of the last Reset
  DWORD m_dwRefireTime;    // +0xE0 ticks between the last two full charges
  DWORD m_dwChargedAt;     // +0xE4 tick it was last full
  float m_fMissing;   // +0xE8 m_fMaxCharge - m_fCurrentCharge at the last tick
  DWORD m_dwReadyAt;  // +0xEC timer tick (g_pcTime) it is ready again
  uint32 m_uGroups;   // +0xF0 one bit per gun group
  int m_iShotsLeft;   // +0xF4 of a gun pod; -1 no limit
  // +0xF8 timer tick from which it may shoot again: the last shot's plus the
  // reload
  DWORD m_dwNextShot;
  float m_fRate;  // +0xFC shots per second; 0 means m_fMaxChargePerSec /
                  // m_fMaxCharge
  short m_sHeat;  // +0x100 raised by m_sHeatPerShot per shot, cools in Drain
  short m_sHeatPerShot;  // +0x102
  short m_sCooling;      // +0x104 heat lost per second at full level
  short m_sHeatWarm;  // +0x106 the heat display turns from yellow to red there
  short m_sHeatHigh;  // +0x108 above it the gun cools at a third of the rate
  DWORD m_dwUnusedA;  // +0x10C
  DWORD m_dwUnusedB;  // +0x110
  DWORD m_dwUnusedC;  // +0x114
  // +0x118 from the table of grades; only 2.7.1 reads it (0x53D470 there), for
  // the levels of a gun and a cannon
  unsigned short m_usUnused;
  unsigned short m_usCracking;  // +0x11A damage per hit
  float m_fDeharm;              // +0x11C
#if AOA_VERSION >= AOA_2_9_2
  unsigned short GetMuzzleSpeed() const { return m_usMuzzleSpeed; }
  unsigned short GetShotLife() const { return m_usShotLife; }
#endif
  unsigned short m_usMuzzleSpeed;  // +0x120 speed of a shot
  unsigned short m_usShotLife;     // +0x122 ms a shot flies
  bool m_bTurretFire;              // +0x124 set by the turret AI
#if AOA_VERSION >= AOA_2_9_2
  bool m_bSlow;  // three times as long from shot to shot
  BYTE m_abPaddingB[0x2];
#else
  BYTE m_abPaddingB[0x3];  // +0x125
#endif
  CStr m_cFireSound;     // +0x128
  CStr m_cUnusedSound;   // +0x134
  float m_fSentRate;     // +0x140 the rate the server was last told
  CXYZ_f m_vUnusedNear;  // +0x144
  CXYZ_f m_vUnusedFar;   // +0x150
  int m_iGrade;  // +0x15C the gun's weight in UpdateMuzzleSpeed is (signed
                 // char)m_iGrade / 4 + 1
  // +0x160 ceSystemGun, ceSystemCannon or ceSystemTurret (the
  // factory news 0x164 bytes)
  DWORD m_dwGunType;
};

// One row of the gun grade table (0x24 bytes, indexed by grade 0 to 11).
struct SGunGrade {
  int iCaliber;  // +0x00 250 to 850, not read: GetCaliber has its own
  unsigned short usMuzzleSpeed;  // +0x04
  unsigned short usShotLife;     // +0x06
  unsigned short usUnused;       // +0x08 goes up with the damage
  unsigned short usCracking;     // +0x0A
  float fDeharm;                 // +0x0C
  float fMaxChargePerSec;        // +0x10
  float fMaxCharge;              // +0x14
  short sHeatPerShot;            // +0x18
  short sCooling;                // +0x1A
  short sHeatWarm;               // +0x1C
  short sHeatHigh;               // +0x1E
  char cSound;                   // +0x20 ceSound* of a shot
};
extern SGunGrade g_asGunGrades[];  // 0x5D6A20

#endif
