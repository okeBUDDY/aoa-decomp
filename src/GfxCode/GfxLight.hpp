// A light of the 3D scene (0x4FC4D0-0x4FC97E; the original's file name is
// unknown). Placeholder names.
#ifndef GFXLIGHT_HPP
#define GFXLIGHT_HPP

#include "GfxItemBase.hpp"

// CGfxLight::m_dwLightType (Direct3D counts from 1)
#define GFXLIGHT_POINT 0
#define GFXLIGHT_SPOT 1
#define GFXLIGHT_DIRECTIONAL 2

// VTABLE: AOA_2_8_0 0x59ECF0
class CGfxLight : public CGfxItemBase {
 public:
  // as stored in the model file
  struct SData {
    void Reset() {
      memset(this, 0, sizeof(*this));
      m_fUnk14 = 1.0f;
    }

    CVector m_vTarget;  // +0x00 what it shines at
    float m_fRange;     // +0x0C
    DWORD m_dwUnk10;
    float m_fUnk14;
    float m_fInner;  // +0x18 the angles of its cone, in degrees
    float m_fOuter;  // +0x1C
  };
  struct SFade {
    void Set(float fConstant, float fLinear, float fSquare, float fFalloff) {
      m_fConstant = fConstant;
      m_fLinear = fLinear;
      m_fSquare = fSquare;
      m_fFalloff = fFalloff;
    }

    float m_fConstant, m_fLinear, m_fSquare, m_fFalloff;
  };

  CGfxLight(const CStr& rcName = CStr(""),
            DWORD dwLightType = GFXLIGHT_POINT);   // 0x4FC4D0
  virtual ~CGfxLight();                            // 0x4FC5B0
  CGfxLight& operator=(const CGfxLight& rcOther);  // 0x4FC5C0
  virtual void Write(CDataStream& rcStream);       // 0x4FC650
  virtual void Read(CDataStream& rcStream);        // 0x4FC7F0

  DWORD m_dwLightType;  // +0x204 GFXLIGHT_..
  CRGB_f m_cColor;      // +0x208
  SData m_sData;        // +0x214
  SFade m_sFade;        // +0x234
};

#endif
