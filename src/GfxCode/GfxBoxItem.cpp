// An item that is only a box (0x4F8A70-0x4F8C81; the original's file name is
// unknown).
#include "AoAAssert.hpp"
#include "DataStream.hpp"
#include "GfxItemBase.hpp"
#include "Str.hpp"
#include "WinTypes.hpp"

// FUNCTION: AOA_2_8_0 0x4F8A70
// ??0CGfxBoxItem@@QAE@ABVCStr@@@Z
CGfxBoxItem::CGfxBoxItem(const CStr& rcName) {
  SetName(rcName);
  SetType(ceTypeBox);
  memset(&m_sData, 0, sizeof(m_sData));
}

// SYNTHETIC: AOA_2_8_0 0x4F8AF0
// ??_GCGfxBoxItem@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x4F8B10
// ??1CGfxBoxItem@@UAE@XZ
CGfxBoxItem::~CGfxBoxItem() {}

// FUNCTION: AOA_2_8_0 0x4F8B20
// ??4CGfxBoxItem@@QAEAAV0@ABV0@@Z
CGfxBoxItem& CGfxBoxItem::operator=(const CGfxBoxItem& rcOther) {
  Copy(rcOther);
  m_sData = rcOther.m_sData;
  return *this;
}

// FUNCTION: AOA_2_8_0 0x4F8B50
// ?Write@CGfxBoxItem@@UAEXAAVCDataStream@@@Z
void CGfxBoxItem::Write(CDataStream& rcStream) {
  CGfxItemBase::Write(rcStream);
  rcStream.WriteData(&m_sData, sizeof(m_sData));
}

// FUNCTION: AOA_2_8_0 0x4F8BF0
// ?Read@CGfxBoxItem@@UAEXAAVCDataStream@@@Z
void CGfxBoxItem::Read(CDataStream& rcStream) {
  CGfxItemBase::Read(rcStream);
  rcStream.ReadData(&m_sData, sizeof(m_sData));
}
