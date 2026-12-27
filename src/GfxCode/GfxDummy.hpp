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

// VTABLE: AOA_2_8_0 0x59ee1c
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
    // how its picture is placed
    struct SFlags
    {
        DWORD m_bPassable : 1;
        DWORD m_bUpright : 1;       // as the camera is
        DWORD m_bTurns : 1;         // towards the camera
        DWORD m_uUnk3 : 29;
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
    virtual void OnBoxChanged(CGfxBox& rcBox);      // 0x4010f0
    void SetImage(const CStr& rcName) { m_cImage = rcName; }
    void SetTurns(bool b) { m_sFlags.m_bTurns = b; }
    void SetUpright(bool b) { m_sFlags.m_bUpright = b; }
    void SetSource(const SRect& rs) { m_sSrc = rs; }
    void SetColor(const SGfxColor& rsColor) { m_sColor = rsColor; }

    // a render state for its picture
    void SetState(DWORD dwType, DWORD dwValue)
    {
        for (unsigned int i = 0; i < m_cStates.GetCount(); i++)
        {
            if (m_cStates[i].m_dwType == dwType)
            {
                m_cStates[i].m_dwValue = dwValue;
                return;
            }
        }
        SDummyState sState;
        sState.m_dwType = dwType;
        sState.m_dwValue = dwValue;
        m_cStates.Add(1, &sState);
    }

    DWORD       m_dwShape;          // +0x204 EShape
    DWORD       m_dwKind;           // what stands there: a model, in a terrain a turret, buoy..
    DWORD       m_dwVariant;        // of the turret in a terrain
    SFlags      m_sFlags;           // +0x210
    DWORD       m_dwScale;          // +0x214 CDxDynamicMesh::EScale
    CStr        m_cObjName;
    CStr        m_cImage;
    SRect       m_sSrc;             // +0x230
    SGfxColor   m_sColor;           // +0x240
    float       m_fUnk244;
    DWORD       m_dwPart;           // +0x248 of the ship, 4: a shield
    CVarArray<CDummyStates> m_cStageStates;  // +0x24c one list for each texture stage
    CVarArray<SDummyState> m_cStates;  // +0x260 render states
    SUnk274     m_sUnk274;
};

typedef char CGfxDummySizeCheck[sizeof(CGfxDummy) == 0x2b4 ? 1 : -1];

#endif
