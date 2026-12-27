#include "Str.hpp"
#include "WinTypes.hpp"
#include "LogFile.hpp"
#include "DxLight.hpp"

// GLOBAL: AOA_2_8_0 0x5de06c
unsigned long CDxLight::s_dwNextIndex = 1;

// colours and vectors as Direct3D has them
struct SLightColor : public D3DCOLORVALUE
{
    SLightColor(float fR, float fG, float fB, float fA)
    {
        r = fR;
        g = fG;
        b = fB;
        a = fA;
    }
    SLightColor(const CRGB_f& rcColor)
    {
        r = rcColor.r;
        g = rcColor.g;
        b = rcColor.b;
        a = 1.0f;
    }
};
static inline float ToRadians(float fDegrees)
{
    fDegrees *= 3.1415926f / 180.0f;
    return fDegrees;
}
static inline void SetCone(float& rfA, float& rfB, float fA, float fB)
{
    rfA = ToRadians(fA);
    rfB = ToRadians(fB);
}
static inline void SetF(float& rf, float f)
{
    rf = f;
}
struct SLightVector : public D3DVECTOR
{
    SLightVector(const CVector& rvVec)
    {
        x = rvVec.x;
        y = rvVec.y;
        z = rvVec.z;
    }
};

// FUNCTION: AOA_2_8_0 0x5352b0
// ??0CDxLight@@QAE@XZ
CDxLight::CDxLight()
{
    m_dwIndex = s_dwNextIndex;
    s_dwNextIndex++;
    memset(&m_sLight, 0, sizeof(m_sLight));
    m_bOn = true;
}

// SYNTHETIC: AOA_2_8_0 0x535360
// ??_GCDxLight@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x535380
// ??1CDxLight@@UAE@XZ
CDxLight::~CDxLight()
{
    if (m_bOn)
    {
        m_bOn = false;
        Enable();
    }
}

// FUNCTION: AOA_2_8_0 0x535400
// ?Apply@CDxLight@@QAEXXZ
void CDxLight::Apply()
{
    m_sLight.dcvDiffuse = SLightColor(m_cColor);
    m_sLight.dcvAmbient = SLightColor(0.0f, 0.0f, 0.0f, 0.0f);
    m_sLight.dcvSpecular = SLightColor(0.0f, 0.0f, 0.0f, 0.0f);
    switch (m_dwLightType)
    {
    case 0:
        m_sLight.dltType = D3DLIGHT_POINT;
        break;
    case 1:
        m_sLight.dltType = D3DLIGHT_SPOT;
        break;
    case 2:
        m_sLight.dltType = D3DLIGHT_DIRECTIONAL;
        break;
    }
    m_sLight.dvPosition = SLightVector(GetPos());
    m_sLight.dvDirection = SLightVector(*(CVector*)&m_sData.m_vTarget - GetPos());
    SetF(m_sLight.dvRange, m_sData.m_fRange);
    SetF(m_sLight.dvFalloff, m_sFade.m_fFalloff);
    SetF(m_sLight.dvAttenuation0, m_sFade.m_fConstant);
    SetF(m_sLight.dvAttenuation1, m_sFade.m_fLinear);
    SetF(m_sLight.dvAttenuation2, m_sFade.m_fSquare);
    SetCone(m_sLight.dvTheta, m_sLight.dvPhi, m_sData.m_fInner, m_sData.m_fOuter);
    if (g_pcGfx && g_pcGfx->GetDev())
        g_pcGfx->GetDev()->SetLight(m_dwIndex, &m_sLight);
}

CDxLightMgr::CDxLightMgr()
{
}

// FUNCTION: AOA_2_8_0 0x535640
// ??1CDxLightMgr@@QAE@XZ
CDxLightMgr::~CDxLightMgr()
{
}

// FUNCTION: AOA_2_8_0 0x5356f0
// ?ApplyAll@CDxLightMgr@@QAEXXZ
void CDxLightMgr::ApplyAll()
{
    for (CLinkIDNode<CDxLight, unsigned int>* pcNode = m_cLights.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
    {
        CDxLight* pcLight = pcNode->GetItem();
        pcLight->Apply();
        pcLight->Enable();
    }
}

// FUNCTION: AOA_2_8_0 0x535740
// ?Add@CDxLightMgr@@QAEPAVCDxLight@@PBD@Z
CDxLight* CDxLightMgr::Add(const char* pcName)
{
    CDxLight* pcLight = m_cLights.AddItem();
    if (pcName)
        pcLight->m_cName = pcName;
    pcLight->Apply();
    pcLight->Enable();
    return pcLight;
}

// FUNCTION: AOA_2_8_0 0x5357a0
// ?Find@CDxLightMgr@@QAEPAVCDxLight@@K@Z
CDxLight* CDxLightMgr::Find(unsigned long dwIndex)
{
    for (CLinkIDNode<CDxLight, unsigned int>* pcNode = m_cLights.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
        if (pcNode->GetItem()->m_dwIndex == dwIndex)
            return pcNode->GetItem();
    return NULL;
}

// TEMPLATE: AOA_2_8_0 0x5357d0
// ?AddNode@?$CLinkIDList@VCDxLight@@I@@QAEPAV?$CLinkIDNode@VCDxLight@@I@@XZ
// SYNTHETIC: AOA_2_8_0 0x5359b0
// ??_G?$CLinkIDNode@VCDxLight@@I@@UAEPAXI@Z
// VTABLE: AOA_2_8_0 0x59f40c
// class CLinkIDNode<CDxLight, unsigned int>
