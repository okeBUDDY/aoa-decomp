// What a kind of ship, missile or pod is: its names, its flight limits and its
// systems. The object database holds one per type and every ship in the game
// has one of its own.
#ifndef AOA_SCENEOBJ_HPP
#define AOA_SCENEOBJ_HPP

#include "AoA_ShipSystem.hpp"
#include "Str.hpp"

#define SCENEOBJDATA_ID 0x5C0B0001u  // the original's name (assert text)
#define SCENEOBJDATA_VER 0x10005u
// CSceneObj::m_uRole: one of the fighters to choose
#define SCENEROLE_FIGHTER 2

// The type's name, a plain base after the ones with vtables, like CShipSysName.
class CSceneObjName {
 public:
  CSceneObjName(const char* pcName = NULL) {
    if (pcName) m_cTypeName.Set(pcName);
  }

  CStr m_cTypeName;  // +0x00
};

// How an object flies, in the files of version 1.
struct SOldFlightLimits {
  unsigned short m_usMaxSpeed;
  unsigned short m_usMaxAccel;
  unsigned short m_usMaxRollRate;
  unsigned short m_usMaxRollAccel;
  unsigned short m_usMaxPitchRate;
  unsigned short m_usMaxPitchAccel;
  unsigned short m_usMaxYawRate;
  unsigned short m_usMaxYawAccel;
  int m_iUnusedOld;  // not kept
  int m_iMass;       // now SFlightLimits::m_iMass
};

// How an object flies (20 bytes); its ship's flight state starts with a copy.
struct SFlightLimits {
  void Clear() { memset(this, 0, sizeof(*this)); }

  unsigned short m_usMaxSpeed;     // +0x00 a ship's state: what the player set
  unsigned short m_usMaxAccel;     // +0x02
  unsigned short m_usMaxRollRate;  // +0x04
  unsigned short m_usMaxRollAccel;
  unsigned short m_usMaxPitchRate;
  unsigned short m_usMaxPitchAccel;
  unsigned short m_usMaxYawRate;
  unsigned short m_usMaxYawAccel;
  int m_iMass;  // +0x10
};

struct SObjectReserved {
  void Clear() { memset(this, 0, sizeof(*this)); }

  DWORD m_adwReserved[4];
};

// who built a ship: CSceneObj::m_iMaker
#define MAKER_NSATYE 1
#define MAKER_TEHRKN 2
#define MAKER_CHRSK 3
#define MAKER_ILYA_KAUTE 4
#define MAKER_LASADI 5
#define MAKER_IMPERIUM 6
#define MAKER_ILIAT 7
#define MAKER_SULAMSATT 8
#define MAKER_KALOME 9
#define MAKER_ILYA_KALOMUE 10
#define MAKER_TCHGRAL 11
#define MAKER_BYATT 12
#define MAKER_KUMYAT 13
#define MAKER_AMERICAN 14
#define MAKER_TAU_ONE 15
#define MAKER_MYNX 16
#define MAKER_QUINLYNN 17
#define MAKER_KATOKA_CHYL 18
#define MAKER_RENALDI 19
#define MAKER_SOLMA 20

// A vessel's data and systems; CResMgr keeps one for each type. Named after the
// asserts' GetSceneObj().
// VTABLE: AOA_2_8_0 0x59DF4C CLifeLinker
// VTABLE: AOA_2_8_0 0x59DF5C CMultiConfig<CSystemConfig, unsigned int>
// VTABLE: AOA_2_8_0 0x59DF6C CClassLinker<CShipSystemManager>
class CSceneObj : public CSceneObjName, public CShipSystemManager {
 public:
  CSceneObj(const char* pcName);           // 0x4D0010
  virtual ~CSceneObj();                    // 0x4D0170
  void Reset();                            // 0x4D03C0
  void Read(class CDataStream& rcStream);  // 0x4D04F0
  void Write(
      class CDataStream& rcStream);  // called by nothing, so not in the exe
  bool ReadOld(class CDataStream& rcStream,
               unsigned int uVer);  // 0x4D08E0 versions 1 to 3
  // the weapon configurations of a player's ship; false
  // for another type or ID than this one
  bool WriteConfig(class CDataStream& rcStream);  // 0x4D0EA0
  bool ReadConfig(class CDataStream& rcStream);   // 0x4D1110
  void LoadSystemTypes();                         // 0x4D1490
  void SetGfxObj(class CGfxObj* pcGfx);           // 0x4D03A0

  // Takes over the type's systems.
  void CopyFrom(CSceneObj* pcSrc, bool bSerial);  // 0x4D0270

  // the missiles
  void CycleMissiles(bool bNext);  // 0x4D1580
  bool HasMissiles();              // 0x4D15A0
  bool SelectFirstMissile();       // 0x4D1600
  void SelectMissiles();           // 0x4D1670

  // whether a ray hits the mesh of a system (CGfxItemBase::HitTest), with
  // bAlive only of one that is not shot to pieces; pcHits lists the hits,
  // nearest first
  bool HitTest(const class CVector& rvStart, const CVector& rvDir,
               float fMaxDist, class CGfxHitTest* pcHits,
               bool bAlive);  // 0x4D16D0

  SFlightLimits* GetLimits() { return &m_sLimits; }
  SObjectReserved* GetReserved() { return &m_sReserved; }
  void SetObjClass(int iClass) { m_iObjClass = iClass; }
  void WriteWeapons(CDataStream& rcStream) { WriteWeaponConfig(rcStream); }
  const char* GetTypeName() const { return m_cTypeName; }
  int GetRole() const { return m_uRole; }
  const CStr* GetTypeNamePtr() const { return &m_cTypeName; }

#if AOA_VERSION >= AOA_2_9_2
  // ms until the torpedo may be fired, -1 while none is being armed
  int GetArmTime() const { return m_bArming ? m_iArmTime : -1; }
  // the mount that the torpedo hangs on
  int GetTorpedoMount() const { return m_bArming ? m_iTorpedoMount : -1; }
  int TickArmTime(DWORD dwTime);

  bool m_bArming;  // the pilot arms a torpedo
  bool m_bUnusedA;
  int m_iTorpedoMount;  // (GetTorpedoMount)
  int m_iArmTime;       // (GetArmTime); -1 until the first tick
#endif
  int m_iObjClass;              // +0x108 OBJCLASS_* of the vessel
  unsigned int m_uSerial;       // +0x10C
  SFlightLimits m_sLimits;      // +0x110
  SObjectReserved m_sReserved;  // +0x124
  CStr m_cModel;       // +0x134 "S216": superiority, "A412": attack, "M414":
                       // multi-role fighter
  CStr m_cNation;      // +0x140
  CStr m_cUnusedText;  // +0x14C empty in all of the game's objects
  CStr m_cGfxName;     // +0x158 the model to show
  CStr m_cTitle;       // +0x164 the name in its people's language
  int m_iMaker;        // +0x170 where it was built: MAKER_..
  unsigned int m_uUnusedSaved;  // +0x174
  unsigned int m_uMass;         // +0x178
  unsigned int m_uRole;         // +0x17C SCENEROLE_FIGHTER from
  DWORD m_dwUnused;             // +0x180
};

#endif
