#line 2 "D:\\dv\\aoa\\src\\AoADBaseCode\\AoA_SceneObj.cpp"
#if AOA_VERSION >= AOA_2_9_2
#line 2 "C:\\dv\\aoa\\src\\AoADBaseCode\\AoA_SceneObj.cpp"
#endif
// What a kind of ship, missile or pod is, and the configurations of a ship's
// systems (0x4D0010-0x4D2280). __FILE__ is
// D:\dv\aoa\src\AoADBaseCode\AoA_SceneObj.cpp.

// the headers below need these first
#if AOA_VERSION >= AOA_2_8_2
#include <new>  // its operator delete throws nothing
#endif
#include "LogFile.hpp"
#include "Str.hpp"
#include "WinTypes.hpp"

#include "AoA_SceneObj.hpp"
#include "DataStream.hpp"
#include "GfxItemBase.hpp"
#include "GunSystemData.hpp"
#include "ResMgr.hpp"
#include "Timer.hpp"

// How an object flies until its type is read.
#define DEFAULT_MAX_SPEED 900u
#define DEFAULT_ACCEL 300u
#define DEFAULT_TURN_RATE 45u  // degrees a second, also its acceleration
#define DEFAULT_MASS 100u
// The versions of a saved type: before SCENEOBJDATA_VER a plain number, since
// then minor versions.
#define OLD_OBJECT_VER_FIRST 1u         // with SOldFlightLimits
#define OLD_OBJECT_VER_LIMITS 2u        // with SFlightLimits
#define OLD_OBJECT_VER_UNUSED_SAVED 3u  // m_uUnusedSaved behind the systems
#define OBJECT_VER_SERIAL 5u

extern CResMgr g_cResMgr;  // 0x5E4200

// GLOBAL: AOA_2_8_0 0x5DA3E0
static unsigned int s_uNextSerial = 1u;

// SYNTHETIC: AOA_2_8_0 0x4D0150
// ??_GCSceneObj@@UAEPAXI@Z

// FUNCTION: AOA_2_8_0 0x4D0010
// ??0CSceneObj@@QAE@PBD@Z
CSceneObj::CSceneObj(const char* pcName) {
  m_iObjClass = 0;
  m_uRole = 0u;
  m_uMass = 0u;
  m_dwUnused = 0u;
  m_sLimits.Clear();
  m_sReserved.Clear();
  m_uUnusedSaved = 0u;
  if (pcName) m_cTypeName = pcName;
  m_uSerial = s_uNextSerial;
  s_uNextSerial++;
}

// FUNCTION: AOA_2_8_0 0x4D0170
// ??1CSceneObj@@UAE@XZ
CSceneObj::~CSceneObj() { m_iObjClass = 0; }

// FUNCTION: AOA_2_8_0 0x4D0270
// ?CopyFrom@CSceneObj@@QAEXPAV1@_N@Z
void CSceneObj::CopyFrom(CSceneObj* pcSrc, bool bSerial) {
  m_cTypeName = pcSrc->m_cTypeName;
  m_iObjClass = pcSrc->m_iObjClass;
  m_sLimits = pcSrc->m_sLimits;
  m_sReserved = pcSrc->m_sReserved;
  m_cModel = pcSrc->m_cModel;
  m_cNation = pcSrc->m_cNation;
  m_iMaker = pcSrc->m_iMaker;
  m_cUnusedText = pcSrc->m_cUnusedText;
  m_cGfxName = pcSrc->m_cGfxName;
  m_uMass = pcSrc->m_uMass;
  m_uRole = pcSrc->m_uRole;
  m_uUnusedSaved = pcSrc->m_uUnusedSaved;
  m_cTitle = pcSrc->m_cTitle;
  if (bSerial) m_uSerial = pcSrc->m_uSerial;
  CShipSystemManager::CopyFrom(pcSrc, false);
}

// FUNCTION: AOA_2_8_0 0x4D03A0
// ?SetGfxObj@CSceneObj@@QAEXPAVCGfxObj@@@Z
void CSceneObj::SetGfxObj(CGfxObj* pcGfx) {
  if (pcGfx) LinkGfxItems(pcGfx);
}

// FUNCTION: AOA_2_8_0 0x4D03C0
// ?Reset@CSceneObj@@QAEXXZ
void CSceneObj::Reset() {
  m_iObjClass = 0;
  m_sLimits.Clear();
  m_sReserved.Clear();
  m_cModel.Free();
  m_cNation.Free();
  m_iMaker = 0;
  m_cUnusedText.Free();
  m_cGfxName.Free();
  RemoveAllSystems();
#if AOA_VERSION < AOA_2_9_2
  m_uUnusedSaved = 0u;
#endif
  m_sLimits.m_usMaxSpeed = DEFAULT_MAX_SPEED;
  m_sLimits.m_usMaxAccel = DEFAULT_ACCEL;
  m_sLimits.m_usMaxYawAccel = m_sLimits.m_usMaxYawRate = DEFAULT_TURN_RATE;
  m_sLimits.m_usMaxPitchAccel = m_sLimits.m_usMaxPitchRate = DEFAULT_TURN_RATE;
  m_sLimits.m_usMaxRollAccel = m_sLimits.m_usMaxRollRate = DEFAULT_TURN_RATE;
  m_sLimits.m_iMass = DEFAULT_MASS;
#if AOA_VERSION >= AOA_2_9_2
  m_uUnusedSaved = 0u;
  m_bArming = false;
#endif
}

// FUNCTION: AOA_2_8_0 0x4D04F0
// ?Read@CSceneObj@@QAEXAAVCDataStream@@@Z
void CSceneObj::Read(CDataStream& rcStream) {
  uint32 uID;
  uint32 uVer;
  uint32 uClass;

  rcStream.Read(uID);
#line LINE_IN(414, 414, 416)
  AOA_ASSERT(uID == SCENEOBJDATA_ID);
  rcStream.Read(uVer);
  if (VERSION_MAJOR(uVer) != VERSION_MAJOR(SCENEOBJDATA_VER)) {
    ReadOld(rcStream, uVer);
    return;
  }
  rcStream.Read(uClass);
  m_iObjClass = uClass;
  m_cTypeName.Read(rcStream);
  m_cModel.Read(rcStream);
  m_cNation.Read(rcStream);
  m_cUnusedText.Read(rcStream);
  m_cGfxName.Read(rcStream);
  rcStream.Read(m_uRole);
  rcStream.Read(m_uMass);
  rcStream.ReadData(&m_sLimits, sizeof(m_sLimits));
  rcStream.ReadData(&m_sReserved, sizeof(m_sReserved));
  CShipSystemManager::Read(rcStream);
  rcStream.Read(m_uUnusedSaved);
  rcStream.Read(m_cTitle);
  uint32 uMaker;
  rcStream.Read(uMaker);
  m_iMaker = uMaker;
  if (VERSION_MINOR(uVer) >= OBJECT_VER_SERIAL) rcStream.Read(m_uSerial);
  LoadSystemTypes();
}

// GUESS: not in the exe, the linker dropped it, the counterpart of Read for
// SOdbRecord::Write (docs/guesses.md).
void CSceneObj::Write(CDataStream& rcStream) {
  rcStream.Write((uint32)SCENEOBJDATA_ID);
  rcStream.Write((uint32)SCENEOBJDATA_VER);
  rcStream.Write((uint32)m_iObjClass);
  rcStream.Write(m_cTypeName);
  rcStream.Write(m_cModel);
  rcStream.Write(m_cNation);
  rcStream.Write(m_cUnusedText);
  rcStream.Write(m_cGfxName);
  rcStream.Write(m_uRole);
  rcStream.Write(m_uMass);
  rcStream.WriteData(&m_sLimits, sizeof(m_sLimits));
  rcStream.WriteData(&m_sReserved, sizeof(m_sReserved));
  CShipSystemManager::Write(rcStream);
  rcStream.Write(m_uUnusedSaved);
  rcStream.Write(m_cTitle);
  rcStream.Write((uint32)m_iMaker);
  rcStream.Write(m_uSerial);
}

// FUNCTION: AOA_2_8_0 0x4D08E0
// ?ReadOld@CSceneObj@@QAE_NAAVCDataStream@@I@Z
bool CSceneObj::ReadOld(CDataStream& rcStream, unsigned int uVer) {
  if (uVer == OLD_OBJECT_VER_FIRST) {
    uint32 uUnused;
    rcStream.Read(uUnused);
    uint32 uClass;
    rcStream.Read(uClass);
    SetObjClass(uClass);
    m_cTypeName.Read(rcStream);
    m_cModel.Read(rcStream);
    m_cNation.Read(rcStream);
    CStr cUnused;
    cUnused.Read(rcStream);
    m_cUnusedText.Read(rcStream);
    m_cGfxName.Read(rcStream);
    rcStream.Read(m_uRole);
    rcStream.Read(m_uMass);
    SOldFlightLimits sOld;
    rcStream.ReadData(&sOld, sizeof(sOld));
    m_sLimits.m_usMaxSpeed = sOld.m_usMaxSpeed;
    m_sLimits.m_usMaxAccel = sOld.m_usMaxAccel;
    m_sLimits.m_usMaxRollRate = sOld.m_usMaxRollRate;
    m_sLimits.m_usMaxRollAccel = sOld.m_usMaxRollAccel;
    m_sLimits.m_usMaxPitchRate = sOld.m_usMaxPitchRate;
    m_sLimits.m_usMaxPitchAccel = sOld.m_usMaxPitchAccel;
    m_sLimits.m_usMaxYawRate = sOld.m_usMaxYawRate;
    m_sLimits.m_usMaxYawAccel = sOld.m_usMaxYawAccel;
    m_sLimits.m_iMass = sOld.m_iMass;
    rcStream.ReadData(GetReserved(), sizeof(m_sReserved));
    CShipSystemManager::Read(rcStream);
    return true;
  } else if (uVer == OLD_OBJECT_VER_LIMITS ||
             uVer == OLD_OBJECT_VER_UNUSED_SAVED) {
    uint32 uUnused;
    rcStream.Read(uUnused);
    uint32 uClass;
    rcStream.Read(uClass);
    SetObjClass(uClass);
    m_cTypeName.Read(rcStream);
    m_cModel.Read(rcStream);
    m_cNation.Read(rcStream);
    CStr cUnused;
    cUnused.Read(rcStream);
    m_cUnusedText.Read(rcStream);
    m_cGfxName.Read(rcStream);
    rcStream.Read(m_uRole);
    rcStream.Read(m_uMass);
    rcStream.ReadData(GetLimits(), sizeof(m_sLimits));
    rcStream.ReadData(GetReserved(), sizeof(m_sReserved));
    CShipSystemManager::Read(rcStream);
    if (uVer == OLD_OBJECT_VER_UNUSED_SAVED) rcStream.Read(m_uUnusedSaved);
  }
  LoadSystemTypes();
  return false;
}

// FUNCTION: AOA_2_8_0 0x4D0EA0
// ?WriteConfig@CSceneObj@@QAE_NAAVCDataStream@@@Z
bool CSceneObj::WriteConfig(CDataStream& rcStream) {
  rcStream.Write(CStr("VESSEL"));
  rcStream.Write(m_cTypeName);
  rcStream.Write(CStr("ID"));
  rcStream.Write(m_cModel);
  if (WriteConfigs(rcStream)) {
    rcStream.WriteString("WEAPONCONFIG");
    WriteWeapons(rcStream);
    // The exe's frame proves an unused CStr behind the two tags, but not where
    // it stood.
    CStr cTag;
    return true;
  }
  return false;
}

// FUNCTION: AOA_2_8_0 0x4D1110
// ?ReadConfig@CSceneObj@@QAE_NAAVCDataStream@@@Z
bool CSceneObj::ReadConfig(CDataStream& rcStream) {
  CStr cTag((unsigned int)LINE_LEN);
  cTag.Read(rcStream);
  if (cTag == "VESSEL") {
    cTag.Read(rcStream);
    if (!(cTag == m_cTypeName)) return false;
  }
  cTag.Read(rcStream);
  if (cTag == "ID") {
    cTag.Read(rcStream);
    if (!(cTag == m_cModel)) return false;
  }
  ReadConfigs(rcStream);
  cTag = "WEAPONCONFIG";
  const char* pcNext = rcStream.GetReadPtr(0);
  if (cTag == pcNext) {
    rcStream.Skip(cTag.GetLength() + 1u);
    ReadWeaponConfig(rcStream);
  }
  UpdateGunGroup();
  return true;
}

#if AOA_VERSION >= AOA_2_9_2
// FUNCTION: AOA_2_9_2 0x4CFDE0
// ?TickArmTime@CSceneObj@@QAEHK@Z
int CSceneObj::TickArmTime(DWORD dwTime) {
  if (!m_bArming) return -1;
  m_iArmTime -= dwTime;
  if (m_iArmTime < 0) m_iArmTime = 0;
  return m_iArmTime;
}
#endif

// FUNCTION: AOA_2_8_0 0x4D1490
// ?LoadSystemTypes@CSceneObj@@QAEXXZ
void CSceneObj::LoadSystemTypes() {
  for (CShipSystem* pcSystem = Get(ANY_SYSTEM); pcSystem;
       pcSystem = GetNext()) {
    if (!pcSystem->m_bCustom && !pcSystem->m_cName.IsEmpty() &&
        pcSystem->m_iType != ceSystemRackMount) {
      CStr cType(pcSystem->m_cName);
      cType.StripFromLast('_');
      CShipSystem* pcType = g_cResMgr.FindSystem(cType);
      if (pcType) {
        pcSystem->CopyFrom(pcType, false);
        pcSystem->m_bCustom = false;
      }
    }
  }
}

// FUNCTION: AOA_2_8_0 0x4D1580
// ?CycleMissiles@CSceneObj@@QAEX_N@Z
void CSceneObj::CycleMissiles(bool bNext) {
  CMountSystemData* pcMount =
      (CMountSystemData*)GetFirstMount(OBJCLASS_MISSILE);
  if (pcMount) pcMount->CycleMissileSlot(bNext);
}

// FUNCTION: AOA_2_8_0 0x4D15A0
// ?HasMissiles@CSceneObj@@QAE_NXZ
bool CSceneObj::HasMissiles() {
  for (CMountSystemData* pcMount =
           (CMountSystemData*)GetFirstMount(OBJCLASS_MISSILE);
       pcMount; pcMount = (CMountSystemData*)GetNextMount()) {
    if (pcMount->m_bArmed) {
      for (CMountSlot* pcSlot = pcMount->FindSlot(OBJCLASS_MISSILE); pcSlot;
           pcSlot = pcMount->GetNextSlot()) {
        if (pcSlot->GetReadyCount()) return true;
      }
    }
  }
  return false;
}

// FUNCTION: AOA_2_8_0 0x4D1600
// ?SelectFirstMissile@CSceneObj@@QAE_NXZ
bool CSceneObj::SelectFirstMissile() {
  for (CMountSystemData* pcMount =
           (CMountSystemData*)GetFirstMount(OBJCLASS_MISSILE);
       pcMount; pcMount = (CMountSystemData*)GetNextMount()) {
    if (pcMount->m_bArmed) {
      for (CMountSlot* pcSlot = pcMount->FindSlot(OBJCLASS_MISSILE); pcSlot;
           pcSlot = pcMount->GetNextSlot()) {
        if (pcSlot->m_iLoaded > 0) {
          pcSlot->m_iSelected = 1;
          pcSlot->m_bChanged = true;
          return true;
        }
      }
    }
  }
#if AOA_VERSION >= AOA_2_8_2
  // none is armed: arm the first mount that has some
  for (pcMount = (CMountSystemData*)GetFirstMount(OBJCLASS_MISSILE); pcMount;
       pcMount = (CMountSystemData*)GetNextMount()) {
    CMountSlot* pcSlot = pcMount->FindSlot(OBJCLASS_MISSILE);
    if (pcSlot && pcSlot->m_iLoaded > 0) {
      pcMount->SetArmed(true);
      pcSlot->m_iSelected = 1;
      pcSlot->m_bChanged = true;
      return true;
    }
  }
#endif
  return false;
}

// FUNCTION: AOA_2_8_0 0x4D1670
// ?SelectMissiles@CSceneObj@@QAEXXZ
void CSceneObj::SelectMissiles() {
  for (CMountSystemData* pcMount =
           (CMountSystemData*)GetFirstMount(OBJCLASS_MISSILE);
       pcMount; pcMount = (CMountSystemData*)GetNextMount()) {
    if (pcMount->m_bArmed) {
      for (CMountSlot* pcSlot = pcMount->FindSlot(OBJCLASS_MISSILE); pcSlot;
           pcSlot = pcMount->GetNextSlot()) {
        if (pcSlot->m_iLoaded > 0) {
          pcSlot->m_iSelected = 1;
          pcSlot->m_bChanged = true;
        }
      }
    }
  }
}

// FUNCTION: AOA_2_8_0 0x4D16D0
// ?HitTest@CSceneObj@@QAE_NABVCVector@@0MPAVCGfxHitTest@@_N@Z
bool CSceneObj::HitTest(const CVector& rvStart, const CVector& rvDir,
                        float fMaxDist, CGfxHitTest* pcHits, bool bAlive) {
  if (pcHits) pcHits->m_cHitItemList.RemoveAll();
  bool bHit = false;
  for (CShipSystem* pcSystem = Get(ceSystemShield); pcSystem;
       pcSystem = GetNext()) {
    if (bAlive && !(pcSystem->m_fLevel > 0.0f)) continue;
    CGfxItemBase* pcItem = (CGfxItemBase*)GetGfxLink(pcSystem);
    if (pcItem && (!pcHits || !pcHits->IsSkipped((DWORD)pcItem))) {
      if (pcItem->HitTest(rvStart, rvDir, fMaxDist, pcHits)) {
        bHit = true;
        if (pcHits && pcHits->m_bFirstOnly) break;
      }
    }
  }
  if (bHit) {
    // nearest first
    SGfxHit sHit;
    int i = 0;
    int iCount = pcHits->m_cHitItemList.GetCount();
    while (i < iCount) {
      int j;
      for (j = i; j + 1 < iCount; j++) {
        if (!(pcHits->m_cHitItemList[j].m_fDist >
              pcHits->m_cHitItemList[j + 1].m_fDist))
          break;
      }
      if (j != i) {
        sHit = pcHits->m_cHitItemList[j];
        pcHits->m_cHitItemList[j] = pcHits->m_cHitItemList[i];
        pcHits->m_cHitItemList[i] = sHit;
        continue;
      }
      for (j = 0; j < iCount; j++) {
        if (pcHits->m_cHitItemList[j].m_fDist >
            pcHits->m_cHitItemList[i].m_fDist) {
          sHit = pcHits->m_cHitItemList[j];
          pcHits->m_cHitItemList[j] = pcHits->m_cHitItemList[i];
          pcHits->m_cHitItemList[i] = sHit;
          break;
        }
      }
      i++;
    }
    for (int k = 0; k < iCount; k++) {
      SGfxHit* psHit = &pcHits->m_cHitItemList[k];
      if (psHit->m_bHasPoint) {
        psHit->m_vNormal = psHit->m_vLocalNormal;
        psHit->pcGfxItem->GetWorldMatrix()->Transform(&psHit->m_vNormal);
        const CVector& rvPos = psHit->pcGfxItem->GetPos();
        psHit->m_vPos += rvPos;
      }
    }
  }
  return bHit;
}

// emitted here from headers
// TEMPLATE: AOA_2_8_0 0x456A40
// ?MakeConfig@?$CMultiConfig@VCSystemConfig@@I@@QAEPAVCSystemConfig@@I@Z
// SYNTHETIC: AOA_2_8_0 0x4D1980
// ??_ECSceneObj@@WEA@AEPAXI@Z
// SYNTHETIC: AOA_2_8_0 0x4D1990
// ??_ECSceneObj@@WFI@AEPAXI@Z
