// The object database (D:\dv\aoa\Src\AoADBaseCode\AoA_ObjDBase.cpp): named
// objects, ship types, ship systems and missions, loaded from data files when
// they are first asked for.
#if AOA_VERSION >= AOA_2_9_2
#include <new>  // its operator delete throws nothing
#endif
#include "AoAGame.h"
#include "AoA_MissionData.hpp"
#include "AoA_Notify.hpp"
#include "AoA_ShipSystem.hpp"
#include "GfxObj.hpp"
#include "ResMgr.hpp"
#include "Str.hpp"
#include "WinTypes.hpp"

#define INDEX_ENTRY_NAME "DataBaseIndex"
#define HEADER_ENTRY_NAME "DataBaseHeader"  // only in build 2.7.1's code

// SYNTHETIC: AOA_2_8_0 0x4CDE40
// $E
// SYNTHETIC: AOA_2_8_0 0x4CDE60
// $E
// GLOBAL: AOA_2_8_0 0x5E4200
CResMgr g_cResMgr;

// GLOBAL: AOA_2_8_0 0x5DA2A0
static unsigned int s_uNextId = 1u;

// FUNCTION: AOA_2_8_0 0x4CDE70
// ??1SOdbRecord@@QAE@XZ
SOdbRecord::~SOdbRecord() { Clear(); }

// FUNCTION: AOA_2_8_0 0x4CDEE0
// ?Clear@SOdbRecord@@QAEXXZ
void SOdbRecord::Clear() {
  switch (m_iType) {
    case ODBTYPE_SCENEOBJ:
      SAFE_DELETE(m_pcSceneObj);
      break;
    case ODBTYPE_GFXOBJ:
      SAFE_DELETE(m_pcGfxObj);
      break;
    case ODBTYPE_SHIPSYSTEM:
      SAFE_DELETE(m_pcSystem);
      break;
    case ODBTYPE_MISSION:
      SAFE_DELETE(m_pcMission);
    default:
#line 82 "D:\\dv\\aoa\\Src\\AoADBaseCode\\AoA_ObjDBase.cpp"
#if AOA_VERSION >= AOA_2_9_2
#line 82 "C:\\dv\\aoa\\Src\\AoADBaseCode\\AoA_ObjDBase.cpp"
#endif
#line LINE_IN(82, 83, 83)
      AOA_ASSERT(pcVoidUnionPtr == NULL);
  }
  m_iType = 0;
}

// Not in the exe, the linker dropped it: the text is that of build 2.7.1
// (0x532810), only the name is ours. The type's name in the data files.
static const char* GetOdbExt(int iType) {
  switch (iType) {
    case ODBTYPE_SCENEOBJ:
      return ODBEXT_SCENEOBJ;
    case ODBTYPE_GFXOBJ:
      return ODBEXT_GFXOBJ;
    case ODBTYPE_SHIPSYSTEM:
      return ODBEXT_SHIPSYSTEM;
    case ODBTYPE_MISSION:
      return ODBEXT_MISSION;
  }
  return "";
}

// Not in the exe, the linker dropped it: the text is that of build 2.7.1
// (0x5320D0), only the name is ours (docs/guesses.md).
void SOdbRecord::Write(CDataStream& rcStream) {
  if (!pcVoidUnionPtr || !m_iType) return;
  rcStream.WriteString(GetOdbExt(m_iType));
  switch (m_iType) {
    case ODBTYPE_SCENEOBJ:
      if (m_pcSceneObj) m_pcSceneObj->Write(rcStream);
      break;
    case ODBTYPE_GFXOBJ:
      if (m_pcGfxObj) m_pcGfxObj->Write(rcStream);
      break;
    case ODBTYPE_SHIPSYSTEM:
      if (m_pcSystem) {
        rcStream.Write((uint32)m_pcSystem->m_iType);
        m_pcSystem->Write(&rcStream);
      }
      break;
    case ODBTYPE_MISSION:
      if (m_pcMission) m_pcMission->Write(rcStream);
      // no break in 2.7.1 either
    default:
#line 155
      AOA_ASSERT(false);
  }
}

// FUNCTION: AOA_2_8_0 0x4CDF80
// ?Read@SOdbRecord@@QAEXAAVCDataStream@@@Z
void SOdbRecord::Read(CDataStream& rcStream) {
  CStr cType(rcStream.ReadString());
  if (cType == ODBEXT_SCENEOBJ) {
    m_iType = ODBTYPE_SCENEOBJ;
    if (!m_pcSceneObj) m_pcSceneObj = new CSceneObj(NULL);
    m_pcSceneObj->Read(rcStream);
    m_cName = m_pcSceneObj->m_cTypeName;
  } else if (cType == ODBEXT_GFXOBJ) {
    m_iType = ODBTYPE_GFXOBJ;
    if (!m_pcGfxObj) m_pcGfxObj = new CGfxObj;
    m_pcGfxObj->Read(rcStream);
    m_cName = m_pcGfxObj->m_cName;
  } else if (cType == ODBEXT_SHIPSYSTEM) {
    m_iType = ODBTYPE_SHIPSYSTEM;
    uint32 uSysType;
    rcStream.Read(uSysType);
    SAFE_DELETE(m_pcSystem);
    m_pcSystem = CShipSystem::Create("", uSysType);
    m_pcSystem->Read(&rcStream);
    m_cName = m_pcSystem->m_cName;
  } else if (cType == ODBEXT_MISSION) {
    m_iType = ODBTYPE_MISSION;
    if (!m_pcMission) m_pcMission = new CMission(NULL);
    m_pcMission->Read(rcStream);
    m_cName = m_pcMission->m_cName;
  } else
    g_cLog.Printf("WARNING [SOdbRecord::Read]: Reading unkown record type.");
}

// FUNCTION: AOA_2_8_0 0x4CE340
// ??0CResMgr@@QAE@XZ
CResMgr::CResMgr() : m_cListeners(true) {
#if AOA_VERSION >= AOA_2_9_2
  m_pcObjTypeNode = NULL;
#else
  m_dwUnused = 0u;
#endif
  m_iUnused = -1;
  m_bClosing = false;
  m_psIndex = NULL;
}

// SYNTHETIC: AOA_2_8_0 0x4CE3C0
// ??_GCResMgr@@UAEPAXI@Z

// FUNCTION: AOA_2_8_0 0x4CE3E0
// ??1CResMgr@@UAE@XZ
CResMgr::~CResMgr() {
  m_bClosing = true;
  RemoveRecords();
  m_bClosing = false;
  Notify(0u, ODBLINK_CHANGED, 0u);
  for (unsigned int i = 0u; i < m_cListeners.m_uCount; i++)
    m_cListeners[i]->OnClose();
  SAFE_DELETE(m_psIndex);
}

// FUNCTION: AOA_2_8_0 0x4CE660
// ?AddRecord@CResMgr@@QAEPAUSOdbRecord@@_NHIPBD@Z
SOdbRecord* CResMgr::AddRecord(bool bCreate, int iType, unsigned int uSysType,
                               const char* pcName) {
  SOdbRecord* psRecord = pcName ? FindRecord(iType, pcName) : NULL;
  if (!psRecord) {
    unsigned int uId = s_uNextId++;
    psRecord = NewRecord(uId);
#line LINE_IN(357, 358, 358)
    AOA_ASSERT(psRecord);
    psRecord->m_iType = iType;
    if (pcName) psRecord->m_cName = pcName;
  }
  if (bCreate && !psRecord->pcVoidUnionPtr) {
    switch (iType) {
      case ODBTYPE_SCENEOBJ:
        psRecord->m_pcSceneObj = new CSceneObj(NULL);
        psRecord->m_pcSceneObj->m_cTypeName = psRecord->m_cName;
        break;
      case ODBTYPE_GFXOBJ:
        psRecord->m_pcGfxObj = new CGfxObj;
        psRecord->m_pcGfxObj->m_cName = psRecord->m_cName;
        break;
      case ODBTYPE_SHIPSYSTEM:
        psRecord->m_pcSystem = CShipSystem::Create(psRecord->m_cName, uSysType);
        break;
      case ODBTYPE_MISSION:
        psRecord->m_pcMission = new CMission(NULL);
        psRecord->m_pcMission->m_cName.Set(psRecord->m_cName);
        break;
      default:
#line LINE_IN(387, 388, 388)
        AOA_ASSERT(false);
    }
  }
  if (!m_bClosing) {
    Notify(0u, ODBLINK_CHANGED, 0u);
    for (unsigned int i = 0u; i < m_cListeners.m_uCount; i++)
      m_cListeners[i]->OnRecord(iType, psRecord->m_cName,
                                psRecord->pcVoidUnionPtr);
  }
  return psRecord;
}

// FUNCTION: AOA_2_8_0 0x4CE8E0
// ?GetType@CResMgr@@QAEHAAVCStr@@@Z
int CResMgr::GetType(CStr& rcName) {
  const char* pcStart = rcName.Str();
  const char* pcDot = pcStart + rcName.GetLength() - 1u;
  while (pcDot != pcStart && *pcDot != '.') pcDot--;
  if (pcDot == pcStart) return 0;
  int iType = 0;
  if (pcDot) {
    CStr cExt(pcDot + 1);
    if (cExt == ODBEXT_SCENEOBJ)
      iType = ODBTYPE_SCENEOBJ;
    else if (cExt == ODBEXT_GFXOBJ)
      iType = ODBTYPE_GFXOBJ;
    else if (cExt == ODBEXT_SHIPSYSTEM)
      iType = ODBTYPE_SHIPSYSTEM;
    else if (cExt == ODBEXT_MISSION)
      iType = ODBTYPE_MISSION;
    if (iType) rcName.Truncate(pcDot - pcStart);
  }
  return iType;
}

// Gives rcName the extension szExt.
void CResMgr::SetExt(CStr& rcName, const char* szExt) {
#line LINE_IN(460, 461, 461)
  AOA_ASSERT(szExt);
  GetType(rcName);
  AddExt(rcName, szExt);
}

// FUNCTION: AOA_2_8_0 0x4CEB20
// ?GetDataHdlr@CResMgr@@QAEPAVCDataHandler@@VCStr@@@Z
CDataHandler* CResMgr::GetDataHdlr(CStr cFile) {
  CPtrIDNode<CDataHandler, CStr>* pcNode;
  for (pcNode = m_cHandlers.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
    if (cFile.Compare(pcNode->GetItem()->m_acFile, false)) break;
  if (pcNode) return pcNode->m_pcItem;
  CDataHandler* pcDataHdlr = new CDataHandler(NULL, false);
#line LINE_IN(491, 492, 492)
  AOA_ASSERT(pcDataHdlr);
  pcDataHdlr->m_bCaseSensitive = false;
  pcDataHdlr->m_bWild = true;
  bool bOk = pcDataHdlr->ReadIn(cFile, false);
  if (!bOk) {
    g_cLog.Printf("[GetDataHdlr] unable to find data file [%s]", cFile.Str());
    return NULL;
  }
#line LINE_IN(500, 501, 501)
  AOA_ASSERT(pcDataHdlr->IsValid());
  AddDataHdlr(pcDataHdlr, cFile);
  CStr cName((unsigned int)OBJECT_NAME_LEN);
  SDataEntry sEntry;
  for (unsigned int i = 0u; pcDataHdlr->GetEntryInfo(i, &sEntry); i++) {
    if (strcmp(sEntry.m_acName, INDEX_ENTRY_NAME) == 0) {
      SAFE_DELETE(m_psIndex);
      unsigned int uSize;
      m_psIndex = (SOdbIndexEntry*)pcDataHdlr->GetEntry(i, &uSize);
      m_uIndexCount = uSize / sizeof(SOdbIndexEntry);
    } else {
      cName.Set(sEntry.m_acName);
      int iType = GetType(cName);
      if (iType) {
        SOdbRecord* psRecord = AddRecord(false, iType, 0u, cName);
        psRecord->m_cFile = cFile;
      }
    }
  }
  return pcDataHdlr;
}

// FUNCTION: AOA_2_8_0 0x4CEE20
// ?GetDataHdlr@CResMgr@@QAEPAVCDataHandler@@PBD@Z
CDataHandler* CResMgr::GetDataHdlr(const char* pcFile) {
  return GetDataHdlr(CStr(pcFile));
}

// FUNCTION: AOA_2_8_0 0x4CEE50
// ??YCStr@@QAEAAV0@D@Z

#if AOA_VERSION >= AOA_2_9_2
// GUESS: not in the exe, the linker dropped it. Known from: GetFighterNames has
// a clean-up state less than the other functions with a CDataStream, so one in
// front of it needed ~CDataStream too. Build 2.7.1 kept such functions here,
// and this is the last of them (0x534320 there). Its name is ours.
// Loads everything that a data file holds.
void CResMgr::LoadDataFile(const char* pcFile) {
  CDataHandler* pcDataHdlr = GetDataHdlr(CStr(pcFile));
  unsigned int uSize;
  char* pcHeader = pcDataHdlr->GetEntry(HEADER_ENTRY_NAME, &uSize);
  SAFE_DELETE(pcHeader);
  CStr cName((unsigned int)OBJECT_NAME_LEN);
  SDataEntry sEntry;
  for (unsigned int i = 0u; pcDataHdlr->GetEntryInfo(i, &sEntry); i++) {
    if (strcmp(sEntry.m_acName, INDEX_ENTRY_NAME) == 0) {
      SAFE_DELETE(m_psIndex);
      m_psIndex = (SOdbIndexEntry*)pcDataHdlr->GetEntry(i, &uSize);
      m_uIndexCount = uSize / sizeof(SOdbIndexEntry);
    } else {
      char* pcData = pcDataHdlr->GetEntry(i, &uSize);
      AOA_ASSERT(pcData);
      cName.Set(sEntry.m_acName);
      int iType = GetType(cName);
      if (iType) {
        CDataStream cStream;
        cStream.SetBuffer(pcData, uSize);
        AddRecord(false, iType, 0u, cName)->Read(cStream);
      }
    }
  }
  for (unsigned int j = 0u; j < m_cListeners.m_uCount; j++)
    m_cListeners[j]->OnClose();
}
#endif

// FUNCTION: AOA_2_8_0 0x4CEEC0
// ?GetFighterNames@CResMgr@@QAEXPAV?$CVarArray@VCStr@@@@PBD@Z
void CResMgr::GetFighterNames(CVarArray<CStr>* pcNames,
                              const char* pcDataBase) {
  CDataHandler* pcDataHdlr = GetDataHdlr(CStr(pcDataBase));
  CStr cName((unsigned int)OBJECT_NAME_LEN);
  SDataEntry sEntry;
  for (unsigned int i = 0u; pcDataHdlr->GetEntryInfo(i, &sEntry); i++) {
    cName.Set(sEntry.m_acName);
    if (GetType(cName) == ODBTYPE_SCENEOBJ) {
      SOdbRecord* psRecord = FindRecord(ODBTYPE_SCENEOBJ, cName);
      if (!psRecord || !psRecord->pcVoidUnionPtr) {
        unsigned int uSize = 0u;
        char* pcData = pcDataHdlr->GetEntry(i, &uSize);
        CDataStream cStream;
        cStream.SetBuffer(pcData, uSize);
        psRecord = AddRecord(false, ODBTYPE_SCENEOBJ, 0u, cName);
        psRecord->Read(cStream);
      }
      CSceneObj* pcSceneObj = psRecord->GetSceneObj();
      if (!pcSceneObj) return;
      if (pcSceneObj->GetRole() == SCENEROLE_FIGHTER)
        pcNames->Add(1u, pcSceneObj->GetTypeNamePtr());
    }
  }
}

// FUNCTION: AOA_2_8_0 0x4CF160
// ?FindObjType@CResMgr@@QAEPAVCSceneObj@@PBD@Z
CSceneObj* CResMgr::FindObjType(const char* pcName) {
  SOdbRecord* psRecord = FindRecordWild(ODBTYPE_SCENEOBJ, pcName);
  if (psRecord) {
    if (!psRecord->pcVoidUnionPtr && !psRecord->m_cFile.IsEmpty()) {
      CDataHandler* pcDataHdlr = GetDataHdlr(psRecord->m_cFile);
#line LINE_IN(804, 823, 843)
      AOA_ASSERT(pcDataHdlr);
      CStr cName((unsigned int)OBJECT_NAME_LEN, CStr::CLEAR_BUFFER);
      cName = psRecord->m_cName;
      SetExt(cName, ODBEXT_SCENEOBJ);
      unsigned int uSize = 0u;
      char* pcData = pcDataHdlr->GetEntry(cName, &uSize);
      if (pcData) {
        CDataStream cStream;
        cStream.SetBuffer(pcData, uSize);
        psRecord->Read(cStream);
      }
    }
    return psRecord->GetSceneObj();
  }
  return NULL;
}

// FUNCTION: AOA_2_8_0 0x4CF3C0
// ?FindObjType@CResMgr@@QAEPAVCSceneObj@@I@Z
CSceneObj* CResMgr::FindObjType(unsigned int uId) {
  if (m_psIndex && (uId & ITEMID_OBJECT)) {
    for (unsigned int i = 0u; i < m_uIndexCount; i++) {
      if (uId == m_psIndex[i].m_uId) return FindObjType(m_psIndex[i].m_acName);
    }
  }
  return NULL;
}

// FUNCTION: AOA_2_8_0 0x4CF410
// ?FindGfxObj@CResMgr@@QAEPAXPBD@Z
void* CResMgr::FindGfxObj(const char* pcName) {
  SOdbRecord* psRecord = FindRecordWild(ODBTYPE_GFXOBJ, pcName);
  if (psRecord) {
    if (!psRecord->pcVoidUnionPtr && !psRecord->m_cFile.IsEmpty()) {
      CDataHandler* pcDataHdlr = GetDataHdlr(psRecord->m_cFile);
#line LINE_IN(885, 904, 924)
      AOA_ASSERT(pcDataHdlr);
      CStr cName((unsigned int)OBJECT_NAME_LEN, CStr::CLEAR_BUFFER);
      cName = psRecord->m_cName;
      SetExt(cName, ODBEXT_GFXOBJ);
      unsigned int uSize = 0u;
      char* pcData = pcDataHdlr->GetEntry(cName, &uSize);
      if (pcData) {
        CDataStream cStream;
        cStream.SetBuffer(pcData, uSize);
        psRecord->Read(cStream);
      }
    }
    return psRecord->GetGfxObj();
  }
  return NULL;
}

#if AOA_VERSION >= AOA_2_9_2
// FUNCTION: AOA_2_9_2 0x4CDF90
// ?GetFirstObjType@CResMgr@@QAEPAVCSceneObj@@XZ
CSceneObj* CResMgr::GetFirstObjType() {
  for (CLinkIDNode<SOdbRecord, unsigned int>* pcNode = m_cRecords.m_pcFirstNode;
       pcNode; pcNode = pcNode->m_pcNext) {
    SOdbRecord* psRecord = pcNode->m_pcItem;
    if (psRecord->m_iType == ODBTYPE_SCENEOBJ) {
      m_pcObjTypeNode = pcNode;
      return psRecord->m_pcSceneObj;
    }
  }
  return NULL;
}

// FUNCTION: AOA_2_9_2 0x4CDFC0
// ?GetNextObjType@CResMgr@@QAEPAVCSceneObj@@XZ
CSceneObj* CResMgr::GetNextObjType() {
  CLinkIDNode<SOdbRecord, unsigned int>* pcNode = m_pcObjTypeNode;
  pcNode = pcNode != NULL ? pcNode->GetNext() : NULL;
  for (; pcNode; pcNode = pcNode->m_pcNext) {
    SOdbRecord* psRecord = pcNode->m_pcItem;
    if (psRecord->m_iType == ODBTYPE_SCENEOBJ) {
      m_pcObjTypeNode = pcNode;
      return psRecord->m_pcSceneObj;
    }
  }
  return NULL;
}
#endif

// FUNCTION: AOA_2_8_0 0x4CF670
// ?FindSystem@CResMgr@@QAEPAVCShipSystem@@PBD@Z
CShipSystem* CResMgr::FindSystem(const char* pcName) {
  SOdbRecord* psRecord = FindRecordWild(ODBTYPE_SHIPSYSTEM, pcName);
  if (psRecord) {
    if (!psRecord->pcVoidUnionPtr && !psRecord->m_cFile.IsEmpty()) {
      CDataHandler* pcDataHdlr = GetDataHdlr(psRecord->m_cFile);
#line LINE_IN(1102, 1121, 1141)
      AOA_ASSERT(pcDataHdlr);
      CStr cName((unsigned int)OBJECT_NAME_LEN, CStr::CLEAR_BUFFER);
      cName = psRecord->m_cName;
      SetExt(cName, ODBEXT_SHIPSYSTEM);
      unsigned int uSize = 0u;
      char* pcData = pcDataHdlr->GetEntry(cName, &uSize);
      if (pcData) {
        CDataStream cStream;
        cStream.SetBuffer(pcData, uSize);
        psRecord->Read(cStream);
      }
    }
    return psRecord->GetSystem();
  }
  return NULL;
}

// FUNCTION: AOA_2_8_0 0x4CF8D0
// ?FindSystem@CResMgr@@QAEPAVCShipSystem@@I@Z
CShipSystem* CResMgr::FindSystem(unsigned int uId) {
  if (m_psIndex && (uId & ITEMID_SYSTEM)) {
    for (unsigned int i = 0u; i < m_uIndexCount; i++) {
      if (uId == m_psIndex[i].m_uId) return FindSystem(m_psIndex[i].m_acName);
    }
  }
  return NULL;
}

// TEMPLATE: AOA_2_8_0 0x4CF920
// ?AddNode@?$CLinkIDList@USOdbRecord@@I@@QAEPAV?$CLinkIDNode@USOdbRecord@@I@@ABI@Z
// SYNTHETIC: AOA_2_8_0 0x4CFAC0
// ??_G?$CLinkIDNode@USOdbRecord@@I@@UAEPAXI@Z
// VTABLE: AOA_2_8_0 0x59DF3C
// class CLinkIDNode<SOdbRecord, unsigned int>
// TEMPLATE: AOA_2_8_0 0x4CFBF0
// ?Add@?$CPtrIDList@VCDataHandler@@VCStr@@@@QAEPAV?$CPtrIDNode@VCDataHandler@@VCStr@@@@PAVCDataHandler@@ABVCStr@@_N@Z
// SYNTHETIC: AOA_2_8_0 0x4CFE80
// ??_G?$CPtrIDNode@VCDataHandler@@VCStr@@@@UAEPAXI@Z
// VTABLE: AOA_2_8_0 0x59DF44
// class CPtrIDNode<CDataHandler, class CStr>
// TEMPLATE: AOA_2_8_0 0x4CFEA0
// ??1?$CPtrIDNode@VCDataHandler@@VCStr@@@@UAE@XZ

// only in 2.9.2 at a place of their own
// SYNTHETIC: AOA_2_9_2 0x4CCD30
// ??_GCResMgr@@UAEPAXI@Z
