// A placeholder item of a 3D object, with an image and the way to draw it
// (original: D:\dv\aoa\src\GfxCode\GfxDummy.cpp, 0x50ed30-0x50ff56).
// Placeholder names.
#ifndef GFXDUMMY_HPP
#define GFXDUMMY_HPP

#include "GfxItemBase.hpp"
#include "GfxColor.hpp"

// A render or texture stage state, as SMeshState (a type of its own: the exe
// has the functions of its lists twice).
struct SDummyState
{
    SDummyState() {}

    DWORD m_dwType;
    DWORD m_dwValue;
};

typedef CVarArray<SDummyState> CDummyStates;

class CGfxDummy : public CGfxItemBase
{
public:
    enum EShape
    {
        ceShapeBox       = 0,
        ceShapeSphere    = 1,       // the box's ellipsoid is a sphere
        ceShapeEllipsoid = 2,
        ceShapeMaxSphere = 3        // as wide as the box's largest side
    };
    enum { ceTSSCount = 3 };        // the original's name

    // meaning unknown; not stored
    struct SUnk274
    {
        SUnk274();                                  // 0x568510

        float m_afUnk00[3];
        float m_afUnk0c[3];
        float m_afUnk18[3];
        float m_fUnk24;
        float m_afUnk28[6];
    };

    CGfxDummy(const CStr& rcName = CStr(""));                  // 0x50ed30
    void Copy(const CGfxDummy& rcOther);            // 0x50ef60
    void CopyData(const CGfxDummy& rcOther);        // 0x50ef80
    virtual void Write(CDataStream& rcStream);      // 0x50f0d0
    virtual void Read(CDataStream& rcStream);       // 0x50f560
    void SetShape(DWORD dwShape);                   // 0x50fad0
    virtual bool HitTest(const CVector& rvStart, const CVector& rvDir, float fMaxDist, CGfxHitTest* pcTest);  // 0x50faf0
    virtual void OnBoxChanged(CGfxBox& rcBox) {}    // 0x4010f0

    DWORD       m_dwShape;          // +0x204 EShape
    DWORD       m_dwUnk208;
    DWORD       m_dwUnk20c;
    DWORD       m_dwUnk210;
    DWORD       m_dwUnk214;
    CStr        m_cUnk218;
    CStr        m_cUnk224;
    SRect       m_sSrc;             // +0x230
    SGfxColor   m_sColor;           // +0x240
    float       m_fUnk244;
    DWORD       m_dwUnk248;
    CVarArray<CDummyStates> m_cStageStates;  // +0x24c one list for each texture stage
    CSimpleVarArray<SDummyState> m_cStates;  // +0x260 render states
    SUnk274     m_sUnk274;
};

typedef char CGfxDummySizeCheck[sizeof(CGfxDummy) == 0x2b4 ? 1 : -1];

#endif
