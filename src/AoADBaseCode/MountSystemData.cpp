// Mounts and their attachment slots. __FILE__ is
// Z:\Src\AoADBaseCode\MountSystemData.cpp; the obj follows
// TunedSystemData.cpp (0x4de0e0-~0x4e0300). Only part of it is written.
#include "../AoAClientCode/StdAfx.h"
#include "../UtilCode/LogFile.hpp"
#include "AoA_ShipSystem.hpp"
#include "../AoAIncludeCode/ResMgr.hpp"
#include "../UtilCode/DataStream.hpp"

static DWORD s_dwNextSlotId = 1;    // 0x5dab24

inline CMountSlot::CMountSlot()
{
    m_dwUnk20 = s_dwNextSlotId++;
    m_iType = 0;
    m_psType = NULL;
    m_bLoaded = false;
    m_iLoaded = 0;
    m_iUnk4c = 0;
    m_iCount = 0;
    m_bChanged = true;
}

// FUNCTION: 0x4de0f0 ??_GCMountSlot@@UAEPAXI@Z
// FUNCTION: 0x4de110 ??1CMountSlot@@UAE@XZ
// Near miss (9 bytes): the inlined Unlink of each partner loads the link,
// then its data, then the owner id and vtable; ours loads the vtable before
// the owner id. Same register swap as ~CShipSystem.
CMountSlot::~CMountSlot()
{
}

// FUNCTION: 0x4de270
CMountShipSystem* CMountSlot::GetMount()
{
    return static_cast<CMountShipSystem*>(FindLink(MOUNTLINK_OWNER));
}

// FUNCTION: 0x4de2a0
void CMountSlot::SetMount(CMountShipSystem* pcMount)
{
    CLifeLinker* pcLink = FindLink(MOUNTLINK_OWNER);
    if (pcLink)
        Unlink(pcLink, true);
    Link(pcMount, MOUNTLINK_OWNER, true);
    m_bChanged = true;
}

// FUNCTION: 0x4de470
void CMountSlot::SetType(SObjTypeRec* psType)
{
    if (m_cLinks.m_uCount && m_psType)
        Unlink(&m_psType->m_cLinker, true);
    if (psType)
    {
        m_iType = psType->m_iClass;
        m_cName = psType->m_cName;
        m_cName2 = psType->m_cName2;
        m_bLoaded = true;
        Link(&psType->m_cLinker, MOUNTLINK_TYPE, true);
        m_iCount = 1;
    }
    else
    {
        m_psType = NULL;
        m_cName.Empty();
        m_iType = 0;
        m_cName2.Empty();
        m_iCount = 0;
    }
    m_iLoaded = m_iCount;
    m_bChanged = true;
}

// FUNCTION: 0x4de620
int CMountSlot::GetCount()
{
    int iCount = m_iUnk4c;
    if (iCount > m_iLoaded)
        iCount = m_iLoaded;
    return iCount;
}

// FUNCTION: 0x4de630
void CMountSlot::SetCount(int iCount)
{
    if (iCount <= 0)
    {
        m_iLoaded = 0;
        m_bLoaded = false;
        m_bChanged = true;
        return;
    }
    m_iLoaded = iCount;
    m_bLoaded = true;
    m_bChanged = true;
}

// FUNCTION: 0x4de660 ?AddCount@CMountSlot@@QAEHH@Z
int CMountSlot::AddCount(int iDelta)
{
    m_iLoaded += iDelta;
    if (m_iLoaded <= 0)
    {
        m_iLoaded = 0;
        m_bLoaded = false;
    }
    else if (m_iLoaded > m_iCount)
        m_iLoaded = m_iCount;
    m_bChanged = true;
    return m_iLoaded;
}

// FUNCTION: 0x4de6a0
void CMountSlot::OnUnlink(unsigned long, unsigned long, bool)
{
    m_psType = NULL;
    m_bChanged = true;
}

// FUNCTION: 0x4de6b0
bool CMountSlot::Read(CDataStream* pcStream)
{
    if (pcStream->GetReadLeft() < sizeof(uint32))
        return false;
    uint32 uId;
    pcStream->Read(uId);
    if (uId != MOUNTSLOTID)
    {
        pcStream->Rewind(sizeof(uId));
        return false;
    }
    uint32 uVer;
    pcStream->Read(uVer);
    if (uVer < MOUNTSLOTVER)
    {
        pcStream->SkipBlock();
        return false;
    }
    uint32 uSize;
    pcStream->Read(uSize);
    uint32 uInt;
    pcStream->Read(uInt);
    m_iType = uInt;
    pcStream->Read(m_cName);
    pcStream->Read(m_cName2);
    pcStream->Read(uInt);
    m_iCount = uInt;
    SetLoaded(m_iCount);
    SetChanged();
    return true;
}

// FUNCTION: 0x4de9b0 ??0CMountShipSystem@@QAE@XZ
CMountShipSystem::CMountShipSystem()
{
    Reset();
}

// FUNCTION: 0x4deb10 ??_GCMountShipSystem@@UAEPAXI@Z
// FUNCTION: 0x4deb30 ??1CMountShipSystem@@UAE@XZ
CMountShipSystem::~CMountShipSystem()
{
}

// FUNCTION: 0x4dec40 ?Reset@CMountShipSystem@@UAEXXZ
void CMountShipSystem::Reset()
{
    m_iSlotType = 0;
    m_dwUnkD4 = 50;
    m_dwTypes = 0;
    m_pcSlotIter = NULL;
    m_bUnkDD = false;
    m_cSlots.RemoveAll();
    m_bChanged = true;
    m_dwUnkF8 = 0;
    m_dwUnkFC = 10000;
    m_iType = SHIPSYS_TYPE_MOUNTS;
}

// FUNCTION: 0x4ded40
bool CMountShipSystem::IsAttachable(int iType)
{
    switch (iType)
    {
    case 0x5000:
        return (m_dwTypes & 0x08) ? true : false;
    case 0x5001:
        return (m_dwTypes & 0x10) ? true : false;
    case 0x5003:
        return (m_dwTypes & 0x04) ? true : false;
    case 0x5004:
        return (m_dwTypes & 0x02) ? true : false;
    case 0x5005:
        return (m_dwTypes & 0x01) ? true : false;
    }
    g_cLog.Printf("WARNING CMountSystemData::IsAttachable unhandled [%d]", iType);
    return false;
}

// One slot's block: the same id and version as the mount's own block.
inline void CMountSlot::Write(CDataStream* pcStream)
{
    pcStream->Write((uint32)MOUNTSLOTID);
    pcStream->Write((uint32)MOUNTSLOTVER);
    uint32 uMark = pcStream->BeginBlock(sizeof(uint32));
    pcStream->Write((uint32)m_iType);
    pcStream->Write(m_cName);
    pcStream->Write(m_cName2);
    pcStream->Write((uint32)m_iCount);
    pcStream->EndBlock(uMark);
}

// FUNCTION: 0x4dedd0 ?Write@CMountShipSystem@@UAEXPAVCDataStream@@@Z
// The system block, then the mount block (two fields and the slot count)
// holding one block per slot.
void CMountShipSystem::Write(CDataStream* pcStream)
{
    CShipSystem::Write(pcStream);
    pcStream->Write((uint32)MOUNTSLOTID);
    pcStream->Write((uint32)MOUNTSLOTVER);
    uint32 uMark = pcStream->BeginBlock(sizeof(uint32));
    pcStream->Write((uint32)m_dwUnkD4);
    pcStream->Write((uint32)m_dwTypes);
    pcStream->Write((uint32)m_cSlots.m_uNodeCount);
    for (CMountSlotNode* pcNode = m_cSlots.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
        pcNode->m_pcItem->Write(pcStream);
    pcStream->EndBlock(uMark);
}

// FUNCTION: 0x4df0e0 ?Read@CMountShipSystem@@UAEXPAVCDataStream@@@Z
void CMountShipSystem::Read(CDataStream* pcStream)
{
    CShipSystem::Read(pcStream);
    m_bA8 = true;
    if (pcStream->GetReadLeft() < sizeof(uint32))
        return;
    uint32 uId;
    pcStream->Read(uId);
    if (uId != MOUNTSLOTID)
    {
        pcStream->Rewind(sizeof(uId));
        return;
    }
    uint32 uVer;
    pcStream->Read(uVer);
    if (uVer < MOUNTSLOTVER)
    {
        pcStream->SkipBlock();
        return;
    }
    uint32 uSize;
    pcStream->Read(uSize);
    pcStream->Read((uint32&)m_dwUnkD4);
    pcStream->Read((uint32&)m_dwTypes);
    uint32 uCount;
    pcStream->Read(uCount);
    for (uint32 i = 0; i < uCount; i++)
    {
        CMountSlot* pcSlot = m_cSlots.AddNode()->GetItem();
        pcSlot->Read(pcStream);
        pcSlot->SetMount(this);
    }
    SetChanged();
}

inline void CMountSlot::CopyFrom(const CMountSlot* pcSrc)
{
    m_iType = pcSrc->m_iType;
    m_cName = pcSrc->m_cName;
    m_cName2 = pcSrc->m_cName2;
    m_psType = NULL;
    m_iCount = pcSrc->m_iCount;
    m_bLoaded = pcSrc->m_bLoaded;
    m_iLoaded = pcSrc->m_iLoaded;
    m_bChanged = true;
}

// FUNCTION: 0x4df400 ?CopyFrom@CMountShipSystem@@UAEXPAVCShipSystem@@_N@Z
void CMountShipSystem::CopyFrom(CShipSystem* pcSrc, bool bAll)
{
    CShipSystem::CopyFrom(pcSrc, bAll);
    CMountShipSystem* pcMount = (CMountShipSystem*)pcSrc;
    m_dwUnkD4 = pcMount->m_dwUnkD4;
    m_dwTypes = pcMount->m_dwTypes;
    RemoveSlots();
    for (CMountSlotNode* pcNode = pcMount->m_cSlots.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
    {
        CMountSlot* pcSlot = m_cSlots.AddNode()->m_pcItem;
        pcSlot->CopyFrom(pcNode->m_pcItem);
        pcSlot->SetMount(this);
    }
    m_bChanged = true;
}

// FUNCTION: 0x4df640 ?AddSlot@CMountShipSystem@@QAEPAVCMountSlot@@PAUSObjTypeRec@@@Z
// FUNCTION: 0x4dfea0 ?AddNode@?$CLinkIDList@VCMountSlot@@I@@QAEPAV?$CLinkIDNode@VCMountSlot@@I@@XZ
// Near miss (AddSlot, register allocation): the original keeps `this` on the
// stack and walks the slots in ecx (reloading psType each pass); ours keeps
// &m_cSlots on the stack. Same calls and layout otherwise.
CMountSlot* CMountShipSystem::AddSlot(SObjTypeRec* psType)
{
    CMountSlot* pcSlot = FindFreeSlot(psType);
    if (pcSlot)
    {
        pcSlot->m_iCount++;
        pcSlot->m_bChanged = true;
        m_bChanged = true;
        return pcSlot;
    }
    pcSlot = m_cSlots.AddNode()->m_pcItem;
    pcSlot->SetMount(this);
    pcSlot->SetType(psType);
    m_bChanged = true;
    return pcSlot;
}

// FUNCTION: 0x4df8b0
CMountSlot* CMountShipSystem::FindFreeSlot(SObjTypeRec* psType)
{
    CLinkIDNode<CMountSlot, unsigned int>* pcNode = m_cSlots.m_pcFirstNode;
    if (!pcNode)
        return NULL;
    for (;;)
    {
        CMountSlot* pcSlot = pcNode->m_pcItem;
        if (psType && psType->m_iClass == pcSlot->m_iType &&
            strcmp(psType->m_cName.Str(), pcSlot->m_cName.Str()) == 0 &&
            strcmp(psType->m_cName2.Str(), pcSlot->m_cName2.Str()) == 0)
            return pcNode->m_pcItem;
        pcNode = pcNode->m_pcNext;
        if (!pcNode)
            return NULL;
    }
}

// FUNCTION: 0x4df9a0
void CMountShipSystem::RemoveSlots()
{
    m_cSlots.RemoveAll();
    m_pcSlotIter = NULL;
    m_bChanged = true;
}

// FUNCTION: 0x4dfac0 ?MoveSlot@CMountShipSystem@@QAEXPAVCMountSlot@@I@Z
// FUNCTION: 0x4e0060 ?MoveAfter@?$CLinkIDNode@VCMountSlot@@I@@QAEXPAV1@@Z
// Out-of-line CDataStream::BeginBlock copy (Write calls it once its inline budget is spent).
// FUNCTION: 0x4499e0 ?BeginBlock@CDataStream@@QAEII@Z
// FUNCTION: 0x4e01c0 ??_G?$CLinkIDNode@VCMountSlot@@I@@UAEPAXI@Z
void CMountShipSystem::MoveSlot(CMountSlot* pcSlot, unsigned int uIndex)
{
    if (!pcSlot || !m_cSlots.m_uNodeCount)
        return;
    if (uIndex >= m_cSlots.m_uNodeCount)
        uIndex = m_cSlots.m_uNodeCount - 1;
    for (CLinkIDNode<CMountSlot, unsigned int>* pcNode = m_cSlots.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
    {
        if (pcNode->m_pcItem == pcSlot)
        {
            m_cSlots.MoveNode(pcNode, uIndex);
            return;
        }
    }
}

// FUNCTION: 0x4dfa70
bool CMountShipSystem::IsChanged()
{
    if (m_bChanged)
        return true;
    for (CLinkIDNode<CMountSlot, unsigned int>* pcNode = m_cSlots.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
    {
        if (pcNode->m_pcItem->m_bChanged)
            return true;
    }
    return false;
}

// FUNCTION: 0x4dfaa0
void CMountShipSystem::ClearChanged()
{
    m_bChanged = false;
    for (CLinkIDNode<CMountSlot, unsigned int>* pcNode = m_cSlots.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
        pcNode->m_pcItem->m_bChanged = false;
}

// FUNCTION: 0x4dfc90 ?FindSlot@CMountShipSystem@@QAEPAVCMountSlot@@H@Z
CMountSlot* CMountShipSystem::FindSlot(int iType)
{
    m_pcSlotIter = NULL;
    m_iSlotType = iType;
    CMountSlotNode* pcNode = m_cSlots.m_pcFirstNode;
    while (!m_pcSlotIter && pcNode)
    {
        if (iType == 0 || pcNode->m_pcItem->m_iType == iType)
            m_pcSlotIter = pcNode;
        pcNode = pcNode->m_pcNext;
    }
    return GetNextSlot();
}

// FUNCTION: 0x4dfd10
CMountSlot* CMountShipSystem::GetNextSlot()
{
    CMountSlot* pcSlot = NULL;
    if (m_pcSlotIter)
    {
        pcSlot = m_pcSlotIter->m_pcItem;
        m_pcSlotIter = m_pcSlotIter->m_pcNext;
        while (m_pcSlotIter && m_iSlotType && m_pcSlotIter->m_pcItem->m_iType != m_iSlotType)
            m_pcSlotIter = m_pcSlotIter->m_pcNext;
    }
    return pcSlot;
}

// FUNCTION: 0x4dfd50 ?CycleMissileSlot@CMountShipSystem@@QAEPAVCMountSlot@@_N@Z
// Near miss (inline budget, 488 bytes): the original inlines both FindSlots
// (with GetNextSlot) but calls MoveSlot (0x4dfac0) out of line; ours inlines
// MoveSlot too. The logic matches the original's.
CMountSlot* CMountShipSystem::CycleMissileSlot(bool bCycle)
{
    if (!bCycle)
        return NULL;
    CMountSlot* pcFirst = FindSlot(OBJCLASS_MISSILE);
    if (!pcFirst)
        return NULL;
    MoveSlot(pcFirst, -1);
    pcFirst->m_iUnk4c = 0;
    pcFirst->m_bChanged = true;
    for (;;)
    {
        CMountSlot* pcSlot = FindSlot(OBJCLASS_MISSILE);
        if (!pcSlot || pcSlot == pcFirst)
            return NULL;
        if (pcSlot->m_iLoaded)
        {
            pcSlot->m_iUnk4c = 1;
            pcSlot->m_bChanged = true;
            return pcSlot;
        }
        MoveSlot(pcSlot, -1);
    }
}

// The deleting destructor as called through the second base class.
// FUNCTION: 0x4e02f0 ??_ECMountShipSystem@@WEA@AEPAXI@Z
