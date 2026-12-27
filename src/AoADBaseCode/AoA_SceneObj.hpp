// What a kind of ship, missile or pod is: its names, its flight limits and its
// systems. The object database holds one per type and every ship in the game
// has one of its own.
#ifndef AOA_SCENEOBJ_HPP
#define AOA_SCENEOBJ_HPP

#include "AoA_ShipSystem.hpp"
#include "Str.hpp"

#define SCENEOBJDATA_ID 0x5C0B0001  // the original's name (assert text)
#define SCENEOBJDATA_VER 0x10005
#define SCENEROLE_FIGHTER \
  2  // CSceneObj::m_uRole: one of the fighters to choose

// The type's name, a plain base after the ones with vtables, like CShipSysName.
// Placeholder name.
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
  unsigned short m_usAccel;
  unsigned short m_usTurnRateZ;
  unsigned short m_usTurnAccelZ;
  unsigned short m_usTurnRateY;
  unsigned short m_usTurnAccelY;
  unsigned short m_usTurnRateX;
  unsigned short m_usTurnAccelX;
  int m_iUnk10;  // not kept
  int m_iUnk14;  // now SFlightLimits::m_iUnk10
};

// How an object flies (20 bytes); its ship's flight state starts with a copy.
struct SFlightLimits {
  void Clear() { memset(this, 0, sizeof(*this)); }

  unsigned short m_usMaxSpeed;   // +0x00 a ship's state: what the player set
  unsigned short m_usAccel;      // +0x02
  unsigned short m_usTurnRateZ;  // +0x04
  unsigned short m_usTurnAccelZ;
  unsigned short m_usTurnRateY;
  unsigned short m_usTurnAccelY;
  unsigned short m_usTurnRateX;
  unsigned short m_usTurnAccelX;
  int m_iUnk10;  // +0x10
};

struct SSceneObjUnk124  // placeholder
{
  void Clear() { memset(this, 0, sizeof(*this)); }

  DWORD m_adwUnk00[4];
};

// A vessel's data and systems; CResMgr keeps one for each type. Named after the
// asserts' GetSceneObj().
// VTABLE: AOA_2_8_0 0x59DF4C CLifeLinker
// VTABLE: AOA_2_8_0 0x59DF5C CMultiConfig<CSystemConfig, unsigned int>
// VTABLE: AOA_2_8_0 0x59DF6C CClassLinker<CShipSystemManager>
class CSceneObj : public CSceneObjName, public CShipSystemManager {
 public:
  CSceneObj(const char* pcName);           // 0x4D0010
  virtual ~CSceneObj();                    // 0x4D0170
  void Reset();                            // 0x4D03C0 (placeholder name)
  void Read(class CDataStream& rcStream);  // 0x4D04F0
  void Write(
      class CDataStream& rcStream);  // called by nothing, so not in the exe
  bool ReadOld(
      class CDataStream& rcStream,
      unsigned int uVer);  // 0x4D08E0 versions 1 to 3 (placeholder name)
  // the weapon configurations of a player's ship (placeholder names); false
  // for another type or ID than this one
  bool WriteConfig(class CDataStream& rcStream);  // 0x4D0EA0
  bool ReadConfig(class CDataStream& rcStream);   // 0x4D1110
  void LoadSystemTypes();                         // 0x4D1490 (placeholder name)
  void SetGfxObj(class CGfxObj* pcGfx);           // 0x4D03A0 (placeholder name)

  // Takes over the type's systems (placeholder name).
  void CopyFrom(CSceneObj* pcSrc, bool bSerial);  // 0x4D0270

  // the missiles; placeholder names
  void CycleMissiles(bool bCycle);  // 0x4D1580
  bool HasMissiles();               // 0x4D15A0
  bool ReloadMissile();             // 0x4D1600
  void ReloadMissiles();            // 0x4D1670

  // whether a ray hits the mesh of a system (CGfxItemBase::HitTest), with
  // bAlive only of one that is not shot to pieces; pcHits lists the hits,
  // nearest first (placeholder name)
  bool HitTest(const class CVector& rvStart, const CVector& rvDir,
               float fMaxDist, class CGfxHitTest* pcHits,
               bool bAlive);  // 0x4D16D0

  SFlightLimits* GetLimits() { return &m_sLimits; }
  SSceneObjUnk124* GetUnk124() { return &m_sUnk124; }
  void SetObjClass(int iClass) { m_iObjClass = iClass; }
  void WriteWeapons(CDataStream& rcStream) { WriteWeaponConfig(rcStream); }
  const char* GetTypeName() const { return m_cTypeName; }
  int GetRole() const { return m_uRole; }
  const CStr* GetTypeNamePtr() const { return &m_cTypeName; }

  int m_iObjClass;            // +0x108 OBJCLASS_* of the vessel
  unsigned int m_uSerial;     // +0x10C
  SFlightLimits m_sLimits;    // +0x110
  SSceneObjUnk124 m_sUnk124;  // +0x124
  CStr m_cModel;    // +0x134 "S216": superiority, "A412": attack, "M414":
                    // multi-role fighter
  CStr m_cNation;   // +0x140
  CStr m_cUnk14c;   // +0x14C
  CStr m_cGfxName;  // +0x158 the model to show
  CStr m_cTitle;    // +0x164 the name in its people's language
  int m_iMaker;     // +0x170 where it was built, 1 to 20
  unsigned int m_uUnk174;  // +0x174
  unsigned int m_uMass;    // +0x178
  unsigned int m_uRole;    // +0x17C SCENEROLE_FIGHTER from
  DWORD m_dwUnk180;        // +0x180
};

#endif
