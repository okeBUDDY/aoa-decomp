#line 2 "D:\\dv\\aoa\\src\\AoADBaseCode\\AoA_SceneObj.cpp"
// What a kind of ship, missile or pod is, and the configurations of a ship's
// systems (0x4D0010-0x4D2280). __FILE__ is
// D:\dv\aoa\src\AoADBaseCode\AoA_SceneObj.cpp.
// clang-format off: the headers below need these first
#include "Str.hpp"
#include "WinTypes.hpp"
#include "LogFile.hpp"
// clang-format on
#include "AoA_SceneObj.hpp"
#include "DataStream.hpp"
#include "GfxItemBase.hpp"
#include "GunSystemData.hpp"
#include "ResMgr.hpp"
#include "Timer.hpp"

extern CResMgr g_cResMgr;  // 0x5E4200

// GLOBAL: AOA_2_8_0 0x5DA3E0
static unsigned int s_uNextSerial = 1;

// SYNTHETIC: AOA_2_8_0 0x4D0150
// ??_GCSceneObj@@UAEPAXI@Z

// FUNCTION: AOA_2_8_0 0x4D0010
// ??0CSceneObj@@QAE@PBD@Z
CSceneObj::CSceneObj(const char* pcName) {
  m_iObjClass = 0;
  m_uRole = 0;
  m_uMass = 0;
  m_dwUnk180 = 0;
  m_sLimits.Clear();
  m_sUnk124.Clear();
  m_uUnk174 = 0;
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
  m_sUnk124 = pcSrc->m_sUnk124;
  m_cModel = pcSrc->m_cModel;
  m_cNation = pcSrc->m_cNation;
  m_iMaker = pcSrc->m_iMaker;
  m_cUnk14c = pcSrc->m_cUnk14c;
  m_cGfxName = pcSrc->m_cGfxName;
  m_uMass = pcSrc->m_uMass;
  m_uRole = pcSrc->m_uRole;
  m_uUnk174 = pcSrc->m_uUnk174;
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
  m_sUnk124.Clear();
  m_cModel.Free();
  m_cNation.Free();
  m_iMaker = 0;
  m_cUnk14c.Free();
  m_cGfxName.Free();
  RemoveAllSystems();
  m_uUnk174 = 0;
  m_sLimits.m_usMaxSpeed = 900;
  m_sLimits.m_usAccel = 300;
  m_sLimits.m_usTurnAccelX = m_sLimits.m_usTurnRateX = 45;
  m_sLimits.m_usTurnAccelY = m_sLimits.m_usTurnRateY = 45;
  m_sLimits.m_usTurnAccelZ = m_sLimits.m_usTurnRateZ = 45;
  m_sLimits.m_iUnk10 = 100;
}

// FUNCTION: AOA_2_8_0 0x4D04F0
// ?Read@CSceneObj@@QAEXAAVCDataStream@@@Z
void CSceneObj::Read(CDataStream& rcStream) {
  uint32 uID;
  uint32 uVer;
  uint32 uClass;

  rcStream.Read(uID);
#line 414
  AOA_ASSERT(uID == SCENEOBJDATA_ID);
  rcStream.Read(uVer);
  if ((uVer & 0xFFFF0000) != 0x10000) {
    ReadOld(rcStream, uVer);
    return;
  }
  rcStream.Read(uClass);
  m_iObjClass = uClass;
  m_cTypeName.Read(rcStream);
  m_cModel.Read(rcStream);
  m_cNation.Read(rcStream);
  m_cUnk14c.Read(rcStream);
  m_cGfxName.Read(rcStream);
  rcStream.Read(m_uRole);
  rcStream.Read(m_uMass);
  rcStream.ReadData(&m_sLimits, sizeof(m_sLimits));
  rcStream.ReadData(&m_sUnk124, sizeof(m_sUnk124));
  CShipSystemManager::Read(rcStream);
  rcStream.Read(m_uUnk174);
  rcStream.Read(m_cTitle);
  uint32 uMaker;
  rcStream.Read(uMaker);
  m_iMaker = uMaker;
  if ((uVer & 0xFFFF) >= 5) rcStream.Read(m_uSerial);
  LoadSystemTypes();
}

// The counterpart of Read, which only SOdbRecord::Write used. The linker
// dropped both.
void CSceneObj::Write(CDataStream& rcStream) {
  rcStream.Write((uint32)SCENEOBJDATA_ID);
  rcStream.Write((uint32)SCENEOBJDATA_VER);
  rcStream.Write((uint32)m_iObjClass);
  rcStream.Write(m_cTypeName);
  rcStream.Write(m_cModel);
  rcStream.Write(m_cNation);
  rcStream.Write(m_cUnk14c);
  rcStream.Write(m_cGfxName);
  rcStream.Write(m_uRole);
  rcStream.Write(m_uMass);
  rcStream.WriteData(&m_sLimits, sizeof(m_sLimits));
  rcStream.WriteData(&m_sUnk124, sizeof(m_sUnk124));
  CShipSystemManager::Write(rcStream);
  rcStream.Write(m_uUnk174);
  rcStream.Write(m_cTitle);
  rcStream.Write((uint32)m_iMaker);
  rcStream.Write(m_uSerial);
}

// FUNCTION: AOA_2_8_0 0x4D08E0
// ?ReadOld@CSceneObj@@QAE_NAAVCDataStream@@I@Z
bool CSceneObj::ReadOld(CDataStream& rcStream, unsigned int uVer) {
  if (uVer == 1) {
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
    m_cUnk14c.Read(rcStream);
    m_cGfxName.Read(rcStream);
    rcStream.Read(m_uRole);
    rcStream.Read(m_uMass);
    SOldFlightLimits sOld;
    rcStream.ReadData(&sOld, sizeof(sOld));
    m_sLimits.m_usMaxSpeed = sOld.m_usMaxSpeed;
    m_sLimits.m_usAccel = sOld.m_usAccel;
    m_sLimits.m_usTurnRateZ = sOld.m_usTurnRateZ;
    m_sLimits.m_usTurnAccelZ = sOld.m_usTurnAccelZ;
    m_sLimits.m_usTurnRateY = sOld.m_usTurnRateY;
    m_sLimits.m_usTurnAccelY = sOld.m_usTurnAccelY;
    m_sLimits.m_usTurnRateX = sOld.m_usTurnRateX;
    m_sLimits.m_usTurnAccelX = sOld.m_usTurnAccelX;
    m_sLimits.m_iUnk10 = sOld.m_iUnk14;
    rcStream.ReadData(GetUnk124(), sizeof(m_sUnk124));
    CShipSystemManager::Read(rcStream);
    return true;
  } else if (uVer == 2 || uVer == 3) {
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
    m_cUnk14c.Read(rcStream);
    m_cGfxName.Read(rcStream);
    rcStream.Read(m_uRole);
    rcStream.Read(m_uMass);
    rcStream.ReadData(GetLimits(), sizeof(m_sLimits));
    rcStream.ReadData(GetUnk124(), sizeof(m_sUnk124));
    CShipSystemManager::Read(rcStream);
    if (uVer == 3) rcStream.Read(m_uUnk174);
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
  CStr cTag((unsigned int)0x80);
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
    rcStream.Skip(cTag.GetLength() + 1);
    ReadWeaponConfig(rcStream);
  }
  UpdateGunGroup();
  return true;
}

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
void CSceneObj::CycleMissiles(bool bCycle) {
  CMountSystemData* pcMount =
      (CMountSystemData*)GetFirstMount(OBJCLASS_MISSILE);
  if (pcMount) pcMount->CycleMissileSlot(bCycle);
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
        if (pcSlot->GetCount()) return true;
      }
    }
  }
  return false;
}

// FUNCTION: AOA_2_8_0 0x4D1600
// ?ReloadMissile@CSceneObj@@QAE_NXZ
bool CSceneObj::ReloadMissile() {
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
  return false;
}

// FUNCTION: AOA_2_8_0 0x4D1670
// ?ReloadMissiles@CSceneObj@@QAEXXZ
void CSceneObj::ReloadMissiles() {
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
  for (CShipSystem* pcSystem = Get(4); pcSystem; pcSystem = GetNext()) {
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
