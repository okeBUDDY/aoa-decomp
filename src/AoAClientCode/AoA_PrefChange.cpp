// Original file: D:\dv\aoa\src\AoAClientCode\AoA_PrefChange.cpp
#include "StdAfx.h"
#define LINKLIST_DEFINE_FIND
#include "AoA_PrefChange.hpp"

// Out-of-line copies of header code:
// FUNCTION: 0x449390 ?AddNode@?$CLinkIDList@VCDataStream@@VCStr@@@@QAEPAV?$CLinkIDNode@VCDataStream@@VCStr@@@@XZ
// FUNCTION: 0x449530 ?GetItem@?$CLinkIDList@VCDataStream@@VCStr@@@@QAEPAVCDataStream@@ABVCStr@@@Z
// FUNCTION: 0x4495b0 ?SetNodeID@?$CLinkIDNode@VCDataStream@@VCStr@@@@UAEXABVCStr@@@Z
// FUNCTION: 0x4495d0 ??_G?$CLinkIDNode@VCDataStream@@VCStr@@@@UAEPAXI@Z
// FUNCTION: 0x4495f0 ??1?$CLinkIDNode@VCDataStream@@VCStr@@@@UAE@XZ
// FUNCTION: 0x4497b0 ?Skip@CDataStream@@QAEXJ@Z
// FUNCTION: 0x449800 ?GetReadPtr@CDataStream@@QAEPADJ@Z
// FUNCTION: 0x4498f0 ?Alloc@CDataStream@@QAEXI@Z
// FUNCTION: 0x449990 ?Reset@CDataStream@@QAEX_N@Z
// FUNCTION: 0x449af0 ?RemoveCell@CDataStream@@QAEXI@Z
// FUNCTION: 0x449be0 ?WriteCell@CDataStream@@QAEXIPBXI@Z

// FUNCTION: 0x448b90
CPrefChange::CPrefChange()
{
}

// FUNCTION: 0x448ba0 ?Write@CPrefChange@@QAEXAAVCDataStream@@@Z
// Near miss (inline budget): the original calls BeginBlock out of line.
void CPrefChange::Write(CDataStream& rcStream)
{
    rcStream.Write((uint32)PREFCHANGEDATAID);
    rcStream.Write((uint32)PREFCHANGEDATAVER);
    uint32 uCellID = rcStream.BeginBlock(sizeof(uint32));
    rcStream.Write((uint32)m_uNodeCount);
    for (CLinkIDNode<CDataStream, CStr>* pcNode = m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
    {
        pcNode->m_cID.Write(rcStream);
        CDataStream* pcStream = pcNode->m_pcItem;
        rcStream.Write(pcStream->GetWritten());
        rcStream.WriteData(pcStream->GetBuffer(), pcStream->GetWritten());
    }
    rcStream.EndBlock(uCellID);
}

// FUNCTION: 0x448f00
bool CPrefChange::Read(CDataStream& rcStream)
{
    uint32 uID;
    rcStream.Read(uID);
    if (uID != PREFCHANGEDATAID)
    {
        rcStream.Rewind(sizeof(uID));
        return false;
    }
    uint32 uVer;
    rcStream.Read(uVer);
#line 46 "D:\\dv\\aoa\\src\\AoAClientCode\\AoA_PrefChange.cpp"
    AOA_ASSERT(uVer == PREFCHANGEDATAVER);
    uint32 uSize;
    rcStream.Read(uSize);
    CStr cName;
    uint32 uCount;
    rcStream.Read(uCount);
    for (uint32 i = 0; i < uCount; i++)
    {
        cName.Read(rcStream);
        uint32 uDataSize;
        rcStream.Read(uDataSize);
        CDataStream* pcStream = GetStream(cName, true);
#line 60 "D:\\dv\\aoa\\src\\AoAClientCode\\AoA_PrefChange.cpp"
        AOA_ASSERT(pcStream);
        pcStream->Alloc(uDataSize);
        pcStream->WriteData(rcStream.GetReadPtr(0), uDataSize);
        rcStream.Skip(uDataSize);
    }
    return true;
}

// FUNCTION: 0x4492b0
CDataStream* CPrefChange::GetStream(const CStr& rcName, bool bCreate)
{
    CDataStream* pcStream = GetItem(rcName);
    if (bCreate && !pcStream)
    {
        CLinkIDNode<CDataStream, CStr>* pcNode = AddNode();
        pcNode->SetNodeID(rcName);
        pcStream = pcNode->m_pcItem;
    }
    if (pcStream)
        pcStream->Reset(true);
    return pcStream;
}
