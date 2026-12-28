// A camera in a model (0x4F8A70-0x4F8C81; the original's file name is
// unknown).
#include "AoAAssert.hpp"
#include "DataStream.hpp"
#include "GfxItemBase.hpp"
#include "Str.hpp"
#include "WinTypes.hpp"

// FUNCTION: AOA_2_8_0 0x4F8A70
// ??0CGfxCam@@QAE@ABVCStr@@@Z
CGfxCam::CGfxCam(const CStr& rcName) {
  SetName(rcName);
  SetType(ceTypeCam);
  memset(&m_sData, 0, sizeof(m_sData));
}

// SYNTHETIC: AOA_2_8_0 0x4F8AF0
// ??_GCGfxCam@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x4F8B10
// ??1CGfxCam@@UAE@XZ
CGfxCam::~CGfxCam() {}

// FUNCTION: AOA_2_8_0 0x4F8B20
// ??4CGfxCam@@QAEAAV0@ABV0@@Z
CGfxCam& CGfxCam::operator=(const CGfxCam& rcOther) {
  Copy(rcOther);
  m_sData = rcOther.m_sData;
  return *this;
}

// FUNCTION: AOA_2_8_0 0x4F8B50
// ?Write@CGfxCam@@UAEXAAVCDataStream@@@Z
void CGfxCam::Write(CDataStream& rcStream) {
  CGfxItemBase::Write(rcStream);
  rcStream.WriteData(&m_sData, sizeof(m_sData));
}

// FUNCTION: AOA_2_8_0 0x4F8BF0
// ?Read@CGfxCam@@UAEXAAVCDataStream@@@Z
void CGfxCam::Read(CDataStream& rcStream) {
  CGfxItemBase::Read(rcStream);
  rcStream.ReadData(&m_sData, sizeof(m_sData));
}
