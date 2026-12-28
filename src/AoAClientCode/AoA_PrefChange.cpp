// Original file: D:\dv\aoa\src\AoAClientCode\AoA_PrefChange.cpp
#include "AoA_PrefChange.hpp"
#include "Str.hpp"
#include "WinTypes.hpp"
#pragma hdrstop
#line 7 "D:\\dv\\aoa\\src\\AoAClientCode\\AoA_PrefChange.cpp"
#if AOA_VERSION >= AOA_2_9_2
#line 7 "C:\\dv\\aoa\\src\\AoAClientCode\\AoA_PrefChange.cpp"
#endif

// Out-of-line copies of header code:
// TEMPLATE: AOA_2_8_0 0x449390
// ?AddNode@?$CLinkIDList@VCDataStream@@VCStr@@@@QAEPAV?$CLinkIDNode@VCDataStream@@VCStr@@@@XZ
// TEMPLATE: AOA_2_8_0 0x449530
// ?GetItem@?$CLinkIDList@VCDataStream@@VCStr@@@@QAEPAVCDataStream@@ABVCStr@@@Z
// TEMPLATE: AOA_2_8_0 0x4495B0
// ?SetNodeID@?$CLinkIDNode@VCDataStream@@VCStr@@@@UAEXABVCStr@@@Z
// SYNTHETIC: AOA_2_8_0 0x4495D0
// ??_G?$CLinkIDNode@VCDataStream@@VCStr@@@@UAEPAXI@Z
// VTABLE: AOA_2_8_0 0x59541C
// class CLinkIDNode<CDataStream, class CStr>
// TEMPLATE: AOA_2_8_0 0x4495F0
// ??1?$CLinkIDNode@VCDataStream@@VCStr@@@@UAE@XZ
// FUNCTION: AOA_2_8_0 0x4497B0
// ?Skip@CDataStream@@QAEXJ@Z
// FUNCTION: AOA_2_8_0 0x449800
// ?GetReadPtr@CDataStream@@QAEPADJ@Z
// FUNCTION: AOA_2_8_0 0x4498F0
// ?Alloc@CDataStream@@QAEXI@Z
// FUNCTION: AOA_2_8_0 0x449990
// ?Reset@CDataStream@@QAEX_N@Z
// FUNCTION: AOA_2_8_0 0x449AF0
// ?RemoveCell@CDataStream@@QAEXI@Z
// FUNCTION: AOA_2_8_0 0x449BE0
// ?WriteCell@CDataStream@@QAEXIPBXI@Z

// FUNCTION: AOA_2_8_0 0x448B90
// ??0CPrefChange@@QAE@XZ
CPrefChange::CPrefChange() {}

// FUNCTION: AOA_2_8_0 0x448BA0
// ?Write@CPrefChange@@QAEXAAVCDataStream@@@Z
void CPrefChange::Write(CDataStream& rcStream) {
  rcStream.Write((uint32)PREFCHANGEDATAID);
  rcStream.Write((uint32)PREFCHANGEDATAVER);
  uint32 uCellID = rcStream.BeginBlock();
  rcStream.Write((uint32)m_uNodeCount);
  for (CLinkIDNode<CDataStream, CStr>* pcNode = m_pcFirstNode; pcNode;
       pcNode = pcNode->m_pcNext) {
    pcNode->m_cID.Write(rcStream);
    CDataStream* pcStream = pcNode->m_pcItem;
    rcStream.Write(pcStream->GetWritten());
    rcStream.WriteData(pcStream->GetBuffer(), pcStream->GetWritten());
  }
  rcStream.EndBlock(uCellID);
}

// FUNCTION: AOA_2_8_0 0x448F00
// ?Read@CPrefChange@@QAE_NAAVCDataStream@@@Z
bool CPrefChange::Read(CDataStream& rcStream) {
  uint32 uID;
  rcStream.Read(uID);
  if (uID != PREFCHANGEDATAID) {
    rcStream.Rewind(sizeof(uID));
    return false;
  }
  uint32 uVer;
  rcStream.Read(uVer);
#line 46
  AOA_ASSERT(uVer == PREFCHANGEDATAVER);
  uint32 uSize;
  rcStream.Read(uSize);
  CStr cName;
  uint32 uCount;
  rcStream.Read(uCount);
  for (uint32 i = 0u; i < uCount; i++) {
    cName.Read(rcStream);
    uint32 uDataSize;
    rcStream.Read(uDataSize);
    CDataStream* pcStream = GetStream(cName, true);
#line 60
    AOA_ASSERT(pcStream);
    pcStream->Alloc(uDataSize);
    pcStream->WriteData(rcStream.GetReadPtr(0), uDataSize);
    rcStream.Skip(uDataSize);
  }
  return true;
}

// FUNCTION: AOA_2_8_0 0x4492B0
// ?GetStream@CPrefChange@@QAEPAVCDataStream@@ABVCStr@@_N@Z
CDataStream* CPrefChange::GetStream(const CStr& rcName, bool bCreate) {
  CDataStream* pcStream = GetItem(rcName);
  if (bCreate && !pcStream) {
    CLinkIDNode<CDataStream, CStr>* pcNode = AddNode();
    pcNode->SetNodeID(rcName);
    pcStream = pcNode->m_pcItem;
  }
  if (pcStream) pcStream->Reset(true);
  return pcStream;
}
