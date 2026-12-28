// A light of the 3D scene (0x4FC4D0-0x4FC97E; the original's file name is
// unknown).
#ifndef GFXLIGHT_HPP
#define GFXLIGHT_HPP

#include "GfxItemBase.hpp"

// CGfxLight::m_dwLightType (Direct3D counts from 1)
#define GFXLIGHT_POINT 0u
#define GFXLIGHT_SPOT 1u
#define GFXLIGHT_DIRECTIONAL 2u

// VTABLE: AOA_2_8_0 0x59ECF0
class CGfxLight : public CGfxItemBase {
 public:
  // As stored in the model file. The members of both are named after the words
  // that build 2.7.1 writes for them when it logs a light (0x572160).
  struct SData {
    void Reset() {
      memset(this, 0, sizeof(*this));
      m_fMultiplier = 1.0f;
    }

    CVector m_vTarget;    // +0x00 what it shines at
    float m_fOuterRange;  // +0x0C
    float m_fInnerRange;  // nothing uses it, nor the multiplier
    float m_fMultiplier;
    float m_fInnerCone;  // +0x18 the angles of its cone, in radians
    float m_fOuterCone;  // +0x1C
  };
  struct SAttenuation {
    void Set(float fConstant, float fLinear, float fQuadratic,
             float fSpotFalloff) {
      m_fConstant = fConstant;
      m_fLinear = fLinear;
      m_fQuadratic = fQuadratic;
      m_fSpotFalloff = fSpotFalloff;
    }

    float m_fConstant, m_fLinear, m_fQuadratic, m_fSpotFalloff;
  };

  CGfxLight(const CStr& rcName = CStr(""),
            DWORD dwLightType = GFXLIGHT_POINT);   // 0x4FC4D0
  virtual ~CGfxLight();                            // 0x4FC5B0
  CGfxLight& operator=(const CGfxLight& rcOther);  // 0x4FC5C0
  virtual void Write(CDataStream& rcStream);       // 0x4FC650
  virtual void Read(CDataStream& rcStream);        // 0x4FC7F0

  DWORD m_dwLightType;          // +0x204 GFXLIGHT_..
  CRGB_f m_cColor;              // +0x208
  SData m_sData;                // +0x214
  SAttenuation m_sAttenuation;  // +0x234
};

#endif
