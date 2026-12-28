// Lights of the 3D scene (0x4FC4D0-0x4FC97E; the original's file name is
// unknown).
#include "GfxLight.hpp"
#include "AoAAssert.hpp"
#include "DataStream.hpp"
#include "Str.hpp"
#include "WinTypes.hpp"

// FUNCTION: AOA_2_8_0 0x4FC4D0
// ??0CGfxLight@@QAE@ABVCStr@@K@Z
CGfxLight::CGfxLight(const CStr& rcName, DWORD dwLightType) {
  SetName(rcName);
  SetType(ceTypeLight);
  m_sData.Reset();
  m_dwLightType = dwLightType;
  m_sAttenuation.Set(1.0f, 0, 0, 1.0f);
}

// SYNTHETIC: AOA_2_8_0 0x4FC590
// ??_GCGfxLight@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x4FC5B0
// ??1CGfxLight@@UAE@XZ
CGfxLight::~CGfxLight() {}

// FUNCTION: AOA_2_8_0 0x4FC5C0
// ??4CGfxLight@@QAEAAV0@ABV0@@Z
CGfxLight& CGfxLight::operator=(const CGfxLight& rcOther) {
  Copy(rcOther);
  m_dwLightType = rcOther.m_dwLightType;
  m_cColor = rcOther.m_cColor;
  m_sData = rcOther.m_sData;
  m_sAttenuation.m_fConstant = rcOther.m_sAttenuation.m_fConstant;
  m_sAttenuation.m_fLinear = rcOther.m_sAttenuation.m_fLinear;
  m_sAttenuation.m_fQuadratic = rcOther.m_sAttenuation.m_fQuadratic;
  m_sAttenuation.m_fSpotFalloff = rcOther.m_sAttenuation.m_fSpotFalloff;
  return *this;
}

// FUNCTION: AOA_2_8_0 0x4FC650
// ?Write@CGfxLight@@UAEXAAVCDataStream@@@Z
void CGfxLight::Write(CDataStream& rcStream) {
  CGfxItemBase::Write(rcStream);
  rcStream.Write((uint32)m_dwLightType);
  rcStream.Write(m_cColor);
  rcStream.WriteData(&m_sData, sizeof(m_sData));
}

// FUNCTION: AOA_2_8_0 0x4FC7F0
// ?Read@CGfxLight@@UAEXAAVCDataStream@@@Z
void CGfxLight::Read(CDataStream& rcStream) {
  CGfxItemBase::Read(rcStream);
  uint32 uLightType;
  rcStream.Read(uLightType);
  m_dwLightType = uLightType;
  rcStream.Read(m_cColor);
  rcStream.ReadData(&m_sData, sizeof(m_sData));
}
