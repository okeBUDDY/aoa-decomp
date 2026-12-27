// Lights of the 3D scene (0x4fc4d0-0x4fc97e; the original's file name is
// unknown).
#include "Str.hpp"
#include "WinTypes.hpp"
#include "AoAAssert.hpp"
#include "DataStream.hpp"
#include "GfxLight.hpp"

// FUNCTION: AOA_2_8_0 0x4fc4d0
// ??0CGfxLight@@QAE@ABVCStr@@K@Z
CGfxLight::CGfxLight(const CStr& rcName, DWORD dwLightType)
{
    SetName(rcName);
    SetType(ceTypeLight);
    m_sData.Reset();
    m_dwLightType = dwLightType;
    m_sUnk234.Set(1.0f, 0, 0, 1.0f);
}

// SYNTHETIC: AOA_2_8_0 0x4fc590
// ??_GCGfxLight@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x4fc5b0
// ??1CGfxLight@@UAE@XZ
CGfxLight::~CGfxLight()
{
}

// FUNCTION: AOA_2_8_0 0x4fc5c0
// ??4CGfxLight@@QAEAAV0@ABV0@@Z
CGfxLight& CGfxLight::operator=(const CGfxLight& rcOther)
{
    Copy(rcOther);
    m_dwLightType = rcOther.m_dwLightType;
    m_cColor = rcOther.m_cColor;
    m_sData = rcOther.m_sData;
    m_sUnk234.m_fUnk0 = rcOther.m_sUnk234.m_fUnk0;
    m_sUnk234.m_fUnk4 = rcOther.m_sUnk234.m_fUnk4;
    m_sUnk234.m_fUnk8 = rcOther.m_sUnk234.m_fUnk8;
    m_sUnk234.m_fUnkc = rcOther.m_sUnk234.m_fUnkc;
    return *this;
}

// FUNCTION: AOA_2_8_0 0x4fc650
// ?Write@CGfxLight@@UAEXAAVCDataStream@@@Z
void CGfxLight::Write(CDataStream& rcStream)
{
    CGfxItemBase::Write(rcStream);
    rcStream.Write((uint32)m_dwLightType);
    rcStream.Write(m_cColor);
    rcStream.WriteData(&m_sData, sizeof(m_sData));
}

// FUNCTION: AOA_2_8_0 0x4fc7f0
// ?Read@CGfxLight@@UAEXAAVCDataStream@@@Z
void CGfxLight::Read(CDataStream& rcStream)
{
    CGfxItemBase::Read(rcStream);
    uint32 uTemp;
    rcStream.Read(uTemp);
    m_dwLightType = uTemp;
    rcStream.Read(m_cColor);
    rcStream.ReadData(&m_sData, sizeof(m_sData));
}
