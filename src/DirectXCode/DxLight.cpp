// the headers below need these first
#include "LogFile.hpp"
#include "Str.hpp"
#include "WinTypes.hpp"

#include "DxLight.hpp"

#define DEGREES_PER_HALF_TURN 180.0f

// GLOBAL: AOA_2_8_0 0x5DE06C
unsigned long CDxLight::s_dwNextIndex = 1u;

// colors and vectors as Direct3D has them
struct SLightColor : public D3DCOLORVALUE {
  SLightColor(float fR, float fG, float fB, float fA) {
    r = fR;
    g = fG;
    b = fB;
    a = fA;
  }
  SLightColor(const CRGB_f& rcColor) {
    r = rcColor.r;
    g = rcColor.g;
    b = rcColor.b;
    a = 1.0f;
  }
};
// degrees as radians
static inline float ToRadians(float fDegrees) {
  fDegrees *= PI_CUT_OFF / DEGREES_PER_HALF_TURN;
  return fDegrees;
}
// the inner and the outer angle of a spotlight, given in degrees
static inline void SetCone(float& rfInner, float& rfOuter, float fInner,
                           float fOuter) {
  rfInner = ToRadians(fInner);
  rfOuter = ToRadians(fOuter);
}
// sets one of the numbers of a light
static inline void SetFloat(float& rfValue, float fValue) { rfValue = fValue; }
struct SLightVector : public D3DVECTOR {
  SLightVector(const CVector& rvVec) {
    x = rvVec.x;
    y = rvVec.y;
    z = rvVec.z;
  }
};

// FUNCTION: AOA_2_8_0 0x5352B0
// ??0CDxLight@@QAE@XZ
CDxLight::CDxLight() {
  m_dwIndex = s_dwNextIndex;
  s_dwNextIndex++;
  memset(&m_sLight, 0, sizeof(m_sLight));
  m_bOn = true;
}

// SYNTHETIC: AOA_2_8_0 0x535360
// ??_GCDxLight@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x535380
// ??1CDxLight@@UAE@XZ
CDxLight::~CDxLight() {
#if AOA_VERSION >= AOA_2_9_2
  TurnOff();
#else
  if (m_bOn) {
    m_bOn = false;
    Enable();
  }
#endif
}

#if AOA_VERSION >= AOA_2_9_2
// 0x569CA0, which other functions share
// FUNCTION: AOA_2_9_2 0x569CA0
// ?TurnOff@CDxLight@@QAEXXZ
void CDxLight::TurnOff() { SetOn(false); }

// FUNCTION: AOA_2_9_2 0x569CB0
// ?Update@CDxLight@@QAEXXZ
void CDxLight::Update() {
  Apply();
  Enable();
}

// FUNCTION: AOA_2_9_2 0x569CF0
// ?SetOn@CDxLight@@QAEX_N@Z
void CDxLight::SetOn(bool bOn) {
  if (m_bOn != bOn) {
    m_bOn = bOn;
    Enable();
  }
}
#endif

// FUNCTION: AOA_2_8_0 0x535400
// ?Apply@CDxLight@@QAEXXZ
void CDxLight::Apply() {
  m_sLight.dcvDiffuse = SLightColor(m_cColor);
  m_sLight.dcvAmbient = SLightColor(0.0f, 0.0f, 0.0f, 0.0f);
  m_sLight.dcvSpecular = SLightColor(0.0f, 0.0f, 0.0f, 0.0f);
  switch (m_dwLightType) {
    case GFXLIGHT_POINT:
      m_sLight.dltType = D3DLIGHT_POINT;
      break;
    case GFXLIGHT_SPOT:
      m_sLight.dltType = D3DLIGHT_SPOT;
      break;
    case GFXLIGHT_DIRECTIONAL:
      m_sLight.dltType = D3DLIGHT_DIRECTIONAL;
      break;
  }
  m_sLight.dvPosition = SLightVector(GetPos());
  m_sLight.dvDirection = SLightVector((CVector&)m_sData.m_vTarget - GetPos());
  SetFloat(m_sLight.dvRange, m_sData.m_fOuterRange);
  SetFloat(m_sLight.dvFalloff, m_sAttenuation.m_fSpotFalloff);
  SetFloat(m_sLight.dvAttenuation0, m_sAttenuation.m_fConstant);
  SetFloat(m_sLight.dvAttenuation1, m_sAttenuation.m_fLinear);
  SetFloat(m_sLight.dvAttenuation2, m_sAttenuation.m_fQuadratic);
  SetCone(m_sLight.dvTheta, m_sLight.dvPhi, m_sData.m_fInnerCone,
          m_sData.m_fOuterCone);
  if (g_pcGfx && g_pcGfx->GetDev())
    g_pcGfx->GetDev()->SetLight(m_dwIndex, &m_sLight);
}

CDxLightMgr::CDxLightMgr() {}

// FUNCTION: AOA_2_8_0 0x535640
// ??1CDxLightMgr@@QAE@XZ
CDxLightMgr::~CDxLightMgr() {}

// FUNCTION: AOA_2_8_0 0x5356F0
// ?ApplyAll@CDxLightMgr@@QAEXXZ
void CDxLightMgr::ApplyAll() {
  for (CLinkIDNode<CDxLight, unsigned int>* pcNode = m_cLights.m_pcFirstNode;
       pcNode; pcNode = pcNode->m_pcNext) {
    CDxLight* pcLight = pcNode->GetItem();
    pcLight->Update();
  }
}

// FUNCTION: AOA_2_8_0 0x535740
// ?Add@CDxLightMgr@@QAEPAVCDxLight@@PBD@Z
CDxLight* CDxLightMgr::Add(const char* pcName) {
  CDxLight* pcLight = m_cLights.AddItem();
  if (pcName) pcLight->m_cName = pcName;
  pcLight->Update();
  return pcLight;
}

// FUNCTION: AOA_2_8_0 0x5357A0
// ?Find@CDxLightMgr@@QAEPAVCDxLight@@K@Z
CDxLight* CDxLightMgr::Find(unsigned long dwIndex) {
  for (CLinkIDNode<CDxLight, unsigned int>* pcNode = m_cLights.m_pcFirstNode;
       pcNode; pcNode = pcNode->m_pcNext)
    if (pcNode->GetItem()->m_dwIndex == dwIndex) return pcNode->GetItem();
  return NULL;
}

// TEMPLATE: AOA_2_8_0 0x5357D0
// ?AddNode@?$CLinkIDList@VCDxLight@@I@@QAEPAV?$CLinkIDNode@VCDxLight@@I@@XZ
// SYNTHETIC: AOA_2_8_0 0x5359B0
// ??_G?$CLinkIDNode@VCDxLight@@I@@UAEPAXI@Z
// VTABLE: AOA_2_8_0 0x59F40C
// class CLinkIDNode<CDxLight, unsigned int>
