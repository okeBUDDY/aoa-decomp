// A light of the 3D scene (0x4fc4d0-0x4fc97e; the original's file name is
// unknown). Placeholder names.
#ifndef GFXLIGHT_HPP
#define GFXLIGHT_HPP

#include "GfxItemBase.hpp"

// VTABLE: AOA_2_8_0 0x59ecf0
class CGfxLight : public CGfxItemBase
{
public:
    // as stored in the model file
    struct SData
    {
        void Reset()
        {
            memset(this, 0, sizeof(*this));
            m_fUnk14 = 1.0f;
        }

        D3DVECTOR m_vTarget;            // +0x00 what it shines at
        float m_fRange;                 // +0x0c
        DWORD m_dwUnk10;
        float m_fUnk14;
        float m_fInner;                 // +0x18 the angles of its cone, in degrees
        float m_fOuter;                 // +0x1c
    };
    struct SUnk234
    {
        void Set(float f0, float f4, float f8, float fc)
        {
            m_fUnk0 = f0;
            m_fUnk4 = f4;
            m_fUnk8 = f8;
            m_fUnkc = fc;
        }

        float m_fUnk0, m_fUnk4, m_fUnk8, m_fUnkc;
    };

    CGfxLight(const CStr& rcName = CStr(""), DWORD dwLightType = 0);   // 0x4fc4d0
    virtual ~CGfxLight();                           // 0x4fc5b0
    CGfxLight& operator=(const CGfxLight& rcOther); // 0x4fc5c0
    virtual void Write(CDataStream& rcStream);      // 0x4fc650
    virtual void Read(CDataStream& rcStream);       // 0x4fc7f0

    DWORD   m_dwLightType;          // +0x204
    CRGB_f  m_cColor;               // +0x208
    SData   m_sData;                // +0x214
    SUnk234 m_sUnk234;              // +0x234
};

#endif
