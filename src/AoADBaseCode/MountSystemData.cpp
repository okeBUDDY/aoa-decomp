// Mounts and their attachment slots. __FILE__ is
// Z:\Src\AoADBaseCode\MountSystemData.cpp; the obj follows
// MissileSystemData.cpp (0x4DE0E0-~0x4E0300).

// the headers below need these first
#include "LogFile.hpp"
#include "Str.hpp"
#include "WinTypes.hpp"

#include "AoA_SceneObj.hpp"
#include "AoA_ShipSystem.hpp"
#include "DataStream.hpp"
#include "ResMgr.hpp"

#define DEFAULT_MOUNT_ROOM 50u
#define DEFAULT_LAUNCH_PAUSE 10000u  // ms between two launches

// GLOBAL: AOA_2_8_0 0x5DAB24
static DWORD s_dwNextSlotId = 1u;

CMountSlot::CMountSlot() {
  m_dwSlotId = s_dwNextSlotId++;
  m_iType = 0;
  m_psType = NULL;
  m_bLoaded = false;
  m_iLoaded = 0;
  m_iSelected = 0;
  m_iCapacity = 0;
  m_bChanged = true;
}

// SYNTHETIC: AOA_2_8_0 0x4DE0F0
// ??_GCMountSlot@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x4DE110
// ??1CMountSlot@@UAE@XZ
CMountSlot::~CMountSlot() {}

// FUNCTION: AOA_2_8_0 0x4DE270
CMountSystemData* CMountSlot::GetMount() {
  return static_cast<CMountSystemData*>(GetLinkByData(MOUNTLINK_OWNER));
}

// FUNCTION: AOA_2_8_0 0x4DE2A0
void CMountSlot::SetMount(CMountSystemData* pcMount) {
  CLifeLinker* pcLink = GetLinkByData(MOUNTLINK_OWNER);
  if (pcLink) Unlink(pcLink, true);
  Link(pcMount, MOUNTLINK_OWNER, true);
  m_bChanged = true;
}

// FUNCTION: AOA_2_8_0 0x4DE470
void CMountSlot::SetType(CSceneObj* pcType) {
  if (m_cLinks.m_uCount && m_psType) Unlink(m_psType, true);
  if (pcType) {
    m_iType = pcType->m_iObjClass;
    m_cName = pcType->m_cTypeName;
    m_cTypeModel = pcType->m_cModel;
    m_bLoaded = true;
    Link(pcType, MOUNTLINK_TYPE, true);
    m_iCapacity = 1;
  } else {
    m_psType = NULL;
    m_cName.Empty();
    m_iType = 0;
    m_cTypeModel.Empty();
    m_iCapacity = 0;
  }
  m_iLoaded = m_iCapacity;
  m_bChanged = true;
}

// FUNCTION: AOA_2_8_0 0x4DE620
int CMountSlot::GetReadyCount() {
  int iCount = m_iSelected;
  if (iCount > m_iLoaded) iCount = m_iLoaded;
  return iCount;
}

// FUNCTION: AOA_2_8_0 0x4DE630
void CMountSlot::SetLoadedCount(int iCount) {
  if (iCount <= 0) {
    m_iLoaded = 0;
    m_bLoaded = false;
    m_bChanged = true;
    return;
  }
  m_iLoaded = iCount;
  m_bLoaded = true;
  m_bChanged = true;
}

// FUNCTION: AOA_2_8_0 0x4DE660
// ?AddLoaded@CMountSlot@@QAEHH@Z
int CMountSlot::AddLoaded(int iDelta) {
  m_iLoaded += iDelta;
  if (m_iLoaded <= 0) {
    m_iLoaded = 0;
    m_bLoaded = false;
  } else if (m_iLoaded > m_iCapacity)
    m_iLoaded = m_iCapacity;
  m_bChanged = true;
  return m_iLoaded;
}

// FUNCTION: AOA_2_8_0 0x4DE6A0
void CMountSlot::OnUnlink(unsigned long, unsigned long, bool) {
  m_psType = NULL;
  m_bChanged = true;
}

// FUNCTION: AOA_2_8_0 0x4DE6B0
bool CMountSlot::Read(CDataStream* pcStream) {
  if (pcStream->GetReadLeft() < sizeof(uint32)) return false;
  uint32 uId;
  pcStream->Read(uId);
  if (uId != MOUNTSLOTID) {
    pcStream->Rewind(sizeof(uId));
    return false;
  }
  uint32 uVer;
  pcStream->Read(uVer);
  if (uVer < MOUNTSLOTVER) {
    pcStream->SkipBlock();
    return false;
  }
  uint32 uSize;
  pcStream->Read(uSize);
  uint32 uInt;
  pcStream->Read(uInt);
  m_iType = uInt;
  pcStream->Read(m_cName);
  pcStream->Read(m_cTypeModel);
  pcStream->Read(uInt);
  m_iCapacity = uInt;
  SetLoaded(m_iCapacity);
  SetChanged();
  return true;
}

// FUNCTION: AOA_2_8_0 0x4DE9B0
// ??0CMountSystemData@@QAE@XZ
CMountSystemData::CMountSystemData() { Reset(); }

// SYNTHETIC: AOA_2_8_0 0x4DEB10
// ??_GCMountSystemData@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x4DEB30
// ??1CMountSystemData@@UAE@XZ
CMountSystemData::~CMountSystemData() {}

// FUNCTION: AOA_2_8_0 0x4DEC40
// ?Reset@CMountSystemData@@UAEXXZ
void CMountSystemData::Reset() {
  m_iSlotType = 0;
  m_dwMountRoom = DEFAULT_MOUNT_ROOM;
  m_dwTypes = 0u;
  m_pcSlotIter = NULL;
  m_bArmed = false;
  m_cSlots.RemoveAll();
  m_bChanged = true;
  m_dwLaunchTime = 0u;
  m_dwReloadTime = DEFAULT_LAUNCH_PAUSE;
  m_iType = ceSystemRackMount;
}

// FUNCTION: AOA_2_8_0 0x4DED40
bool CMountSystemData::IsAttachable(int iType) {
  switch (iType) {
    case OBJCLASS_FIGHTER:
      return (m_dwTypes & MOUNT_TAKES_FIGHTERS) ? true : false;
    case OBJCLASS_BOMBER:
      return (m_dwTypes & MOUNT_TAKES_BOMBERS) ? true : false;
    case OBJCLASS_CAPSHIP:
      return false;
    case OBJCLASS_MISSILE:
      return (m_dwTypes & MOUNT_TAKES_MISSILES) ? true : false;
    case OBJCLASS_TURRET:
      return (m_dwTypes & MOUNT_TAKES_TURRETS) ? true : false;
    case OBJCLASS_UNUSED_5005:
      return (m_dwTypes & MOUNT_TAKES_UNUSED_5005) ? true : false;
  }
  g_cLog.Printf("WARNING CMountSystemData::IsAttachable unhandled [%d]", iType);
  return false;
}

// One slot's block: the same id and version as the mount's own block.
inline void CMountSlot::Write(CDataStream* pcStream) {
  pcStream->Write((uint32)MOUNTSLOTID);
  pcStream->Write((uint32)MOUNTSLOTVER);
  uint32 uMark = pcStream->BeginBlock(sizeof(uint32));
  pcStream->Write((uint32)m_iType);
  pcStream->Write(m_cName);
  pcStream->Write(m_cTypeModel);
  pcStream->Write((uint32)m_iCapacity);
  pcStream->EndBlock(uMark);
}

// FUNCTION: AOA_2_8_0 0x4DEDD0
// ?Write@CMountSystemData@@UAEXPAVCDataStream@@@Z
// The system block, then the mount block (two fields and the slot count)
// holding one block per slot.
void CMountSystemData::Write(CDataStream* pcStream) {
  CShipSystem::Write(pcStream);
  pcStream->Write((uint32)MOUNTSLOTID);
  pcStream->Write((uint32)MOUNTSLOTVER);
  uint32 uMark = pcStream->BeginBlock(sizeof(uint32));
  pcStream->Write((uint32)m_dwMountRoom);
  pcStream->Write((uint32)m_dwTypes);
  pcStream->Write((uint32)m_cSlots.m_uNodeCount);
  for (CMountSlotNode* pcNode = m_cSlots.m_pcFirstNode; pcNode;
       pcNode = pcNode->m_pcNext)
    pcNode->m_pcItem->Write(pcStream);
  pcStream->EndBlock(uMark);
}

// FUNCTION: AOA_2_8_0 0x4DF0E0
// ?Read@CMountSystemData@@UAEXPAVCDataStream@@@Z
void CMountSystemData::Read(CDataStream* pcStream) {
  CShipSystem::Read(pcStream);
  m_bCustom = true;
  if (pcStream->GetReadLeft() < sizeof(uint32)) return;
  uint32 uId;
  pcStream->Read(uId);
  if (uId != MOUNTSLOTID) {
    pcStream->Rewind(sizeof(uId));
    return;
  }
  uint32 uVer;
  pcStream->Read(uVer);
  if (uVer < MOUNTSLOTVER) {
    pcStream->SkipBlock();
    return;
  }
  uint32 uSize;
  pcStream->Read(uSize);
  pcStream->Read((uint32&)m_dwMountRoom);
  pcStream->Read((uint32&)m_dwTypes);
  uint32 uCount;
  pcStream->Read(uCount);
  for (uint32 i = 0u; i < uCount; i++) {
    CMountSlot* pcSlot = m_cSlots.AddNode()->GetItem();
    pcSlot->Read(pcStream);
    pcSlot->SetMount(this);
  }
  SetChanged();
}

inline void CMountSlot::CopyFrom(const CMountSlot* pcSrc) {
  m_iType = pcSrc->m_iType;
  m_cName = pcSrc->m_cName;
  m_cTypeModel = pcSrc->m_cTypeModel;
  m_psType = NULL;
  m_iCapacity = pcSrc->m_iCapacity;
  m_bLoaded = pcSrc->m_bLoaded;
  m_iLoaded = pcSrc->m_iLoaded;
  m_bChanged = true;
}

// FUNCTION: AOA_2_8_0 0x4DF400
// ?CopyFrom@CMountSystemData@@UAEXPAVCShipSystem@@_N@Z
void CMountSystemData::CopyFrom(CShipSystem* pcSrc, bool bAll) {
  CShipSystem::CopyFrom(pcSrc, bAll);
  CMountSystemData* pcMount = (CMountSystemData*)pcSrc;
  m_dwMountRoom = pcMount->m_dwMountRoom;
  m_dwTypes = pcMount->m_dwTypes;
  RemoveSlots();
  for (CMountSlotNode* pcNode = pcMount->m_cSlots.m_pcFirstNode; pcNode;
       pcNode = pcNode->m_pcNext) {
    CMountSlot* pcSlot = m_cSlots.AddNode()->m_pcItem;
    pcSlot->CopyFrom(pcNode->m_pcItem);
    pcSlot->SetMount(this);
  }
  m_bChanged = true;
}

#if AOA_VERSION >= AOA_2_8_2
// FUNCTION: AOA_2_9_2 0x4DE290
// ?SetArmed@CMountSystemData@@QAEX_N@Z
// FUNCTION: AOA_2_8_2 0x4DF7A0
// ?SetArmed@CMountSystemData@@QAEX_N@Z
void CMountSystemData::SetArmed(bool b) {
  m_bChanged = true;
  m_bArmed = b;
}
#endif

// FUNCTION: AOA_2_8_0 0x4DF640
// ?AddSlot@CMountSystemData@@QAEPAVCMountSlot@@PAVCSceneObj@@@Z
CMountSlot* CMountSystemData::AddSlot(CSceneObj* pcType) {
  CMountSlot* pcSlot = FindSlotOfType(pcType);
  if (pcSlot) {
    pcSlot->m_iCapacity++;
    pcSlot->m_bChanged = true;
    m_bChanged = true;
    return pcSlot;
  }
  CLinkIDNode<CMountSlot, unsigned int>* pcNode = m_cSlots.AddNode();
  pcSlot = pcNode->m_pcItem;
  pcSlot->SetMount(this);
  pcSlot->SetType(pcType);
  m_bChanged = true;
  return pcSlot;
}

// FUNCTION: AOA_2_8_0 0x4DF8B0
CMountSlot* CMountSystemData::FindSlotOfType(CSceneObj* pcType) {
  CLinkIDNode<CMountSlot, unsigned int>* pcNode = m_cSlots.m_pcFirstNode;
  if (!pcNode) return NULL;
  for (;;) {
    CMountSlot* pcSlot = pcNode->m_pcItem;
    if (pcType && pcType->m_iObjClass == pcSlot->m_iType &&
        strcmp(pcType->m_cTypeName.Str(), pcSlot->m_cName.Str()) == 0 &&
        strcmp(pcType->m_cModel.Str(), pcSlot->m_cTypeModel.Str()) == 0)
      return pcNode->m_pcItem;
    pcNode = pcNode->m_pcNext;
    if (!pcNode) return NULL;
  }
}

// FUNCTION: AOA_2_8_0 0x4DF9A0
void CMountSystemData::RemoveSlots() {
  m_cSlots.RemoveAll();
  m_pcSlotIter = NULL;
  m_bChanged = true;
}

// FUNCTION: AOA_2_8_0 0x4DFA70
bool CMountSystemData::IsChanged() {
  if (m_bChanged) return true;
  for (CLinkIDNode<CMountSlot, unsigned int>* pcNode = m_cSlots.m_pcFirstNode;
       pcNode; pcNode = pcNode->m_pcNext) {
    if (pcNode->m_pcItem->m_bChanged) return true;
  }
  return false;
}

// FUNCTION: AOA_2_8_0 0x4DFAA0
void CMountSystemData::ClearChanged() {
  m_bChanged = false;
  for (CLinkIDNode<CMountSlot, unsigned int>* pcNode = m_cSlots.m_pcFirstNode;
       pcNode; pcNode = pcNode->m_pcNext)
    pcNode->m_pcItem->m_bChanged = false;
}

// FUNCTION: AOA_2_8_0 0x4DFAC0
// ?MoveSlot@CMountSystemData@@QAEXPAVCMountSlot@@I@Z
void CMountSystemData::MoveSlot(CMountSlot* pcSlot, unsigned int uIndex) {
  if (!pcSlot || !m_cSlots.m_uNodeCount) return;
  if (uIndex >= m_cSlots.m_uNodeCount) uIndex = m_cSlots.m_uNodeCount - 1u;
  for (CLinkIDNode<CMountSlot, unsigned int>* pcNode = m_cSlots.m_pcFirstNode;
       pcNode; pcNode = pcNode->m_pcNext) {
    if (pcNode->m_pcItem == pcSlot) {
      CLinkIDNode<CMountSlot, unsigned int>* pcRefNode =
          m_cSlots.GetNode(uIndex);
      if (pcRefNode) {
        if (pcRefNode->m_pcNext)
          pcNode->MoveBefore(pcRefNode);
        else
          pcNode->MoveAfter(pcRefNode);
      }
      return;
    }
  }
}

// FUNCTION: AOA_2_8_0 0x4DFC90
// ?FindSlot@CMountSystemData@@QAEPAVCMountSlot@@H@Z
CMountSlot* CMountSystemData::FindSlot(int iType) {
  m_pcSlotIter = NULL;
  m_iSlotType = iType;
  CMountSlotNode* pcNode = m_cSlots.m_pcFirstNode;
  while (!m_pcSlotIter && pcNode) {
    if (iType == 0 || pcNode->m_pcItem->m_iType == iType) m_pcSlotIter = pcNode;
    pcNode = pcNode->m_pcNext;
  }
  return GetNextSlot();
}

// FUNCTION: AOA_2_8_0 0x4DFD10
CMountSlot* CMountSystemData::GetNextSlot() {
  CMountSlot* pcSlot = NULL;
  if (m_pcSlotIter) {
    pcSlot = m_pcSlotIter->GetItem();
    m_pcSlotIter = m_pcSlotIter->m_pcNext;
    while (m_pcSlotIter && m_iSlotType &&
           m_pcSlotIter->GetItem()->m_iType != m_iSlotType)
      m_pcSlotIter = m_pcSlotIter->m_pcNext;
  }
  return pcSlot;
}

// FUNCTION: AOA_2_8_0 0x4DFD50
// ?CycleMissileSlot@CMountSystemData@@QAEPAVCMountSlot@@_N@Z
CMountSlot* CMountSystemData::CycleMissileSlot(bool bNext) {
  if (!bNext) return NULL;
  CMountSlot* pcFirst = FindSlot(OBJCLASS_MISSILE);
  if (!pcFirst) return NULL;
  MoveSlot(pcFirst, -1);
  pcFirst->m_iSelected = 0;
  pcFirst->m_bChanged = true;
  for (;;) {
    CMountSlot* pcSlot = FindSlot(OBJCLASS_MISSILE);
    if (!pcSlot || pcSlot == pcFirst) return NULL;
    if (pcSlot->m_iLoaded) {
      pcSlot->m_iSelected = 1;
      pcSlot->m_bChanged = true;
      return pcSlot;
    }
    MoveSlot(pcSlot, -1);
  }
}

// The deleting destructor as called through the second base class.
// TEMPLATE: AOA_2_8_0 0x4DFEA0
// ?AddNode@?$CLinkIDList@VCMountSlot@@I@@QAEPAV?$CLinkIDNode@VCMountSlot@@I@@XZ
// TEMPLATE: AOA_2_8_0 0x4E0060
// ?MoveAfter@?$CLinkIDNode@VCMountSlot@@I@@QAEXPAV1@@Z
// FUNCTION: AOA_2_8_0 0x4499E0
// ?BeginBlock@CDataStream@@QAEII@Z
// SYNTHETIC: AOA_2_8_0 0x4E01C0
// ??_G?$CLinkIDNode@VCMountSlot@@I@@UAEPAXI@Z
// VTABLE: AOA_2_8_0 0x59E65C
// class CLinkIDNode<CMountSlot, unsigned int>
// SYNTHETIC: AOA_2_8_0 0x4E02F0
// ??_ECMountSystemData@@WEA@AEPAXI@Z
