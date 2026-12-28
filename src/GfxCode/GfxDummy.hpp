// A placeholder item of a 3D object, with an image and the way to draw it
// (original: D:\dv\aoa\src\GfxCode\GfxDummy.cpp, 0x50ED30-0x50FF56).
#ifndef GFXDUMMY_HPP
#define GFXDUMMY_HPP

#include "GfxColor.hpp"
#include "GfxItemBase.hpp"
#if AOA_VERSION >= AOA_2_9_2
#include "NamedValues.hpp"

#define DUMMY_CATEGORY "Category"  // of its values: what stands there
#endif

// A render or texture stage state, as SMeshState (a type of its own: the exe
// has the functions of its lists twice).
struct SDummyState {
  SDummyState() {}

  DWORD m_dwType;
  DWORD m_dwValue;
};

typedef CVarArray<SDummyState> CDummyStates;

// VTABLE: AOA_2_8_0 0x59EE1C
class CGfxDummy : public CGfxItemBase
#if AOA_VERSION >= AOA_2_9_2
    ,
                  public CNamedValues<DWORD>
#endif
{
 public:
  enum EShape {
    ceShapeBox = 0,
    ceShapeSphere = 1,  // the box's ellipsoid is a sphere
    ceShapeEllipsoid = 2,
    ceShapeMaxSphere = 3  // as wide as the box's largest side
  };
  // how its picture is placed
  struct SFlags {
    DWORD m_bPassable : 1;
    DWORD m_bUpright : 1;  // as the camera is
    DWORD m_bTurns : 1;    // towards the camera
    // bit 3 is set in the files on turrets, launchers, bays and logo pictures
    DWORD m_uUnused : 29;
  };

  enum { ceTSSCount = 3 };  // the original's name

  // meaning unknown; not stored
  struct SUnusedPhysics {
    SUnusedPhysics();  // 0x568510

    float m_afUnusedA[3];
    float m_afUnusedB[3];
    float m_afUnusedC[3];
    float m_fUnused;
    float m_afUnusedD[6];
  };

  CGfxDummy(const CStr& rcName = CStr(""));   // 0x50ED30
  void Copy(const CGfxDummy& rcOther);        // 0x50EF60
  void CopyData(const CGfxDummy& rcOther);    // 0x50EF80
  virtual void Write(CDataStream& rcStream);  // 0x50F0D0
  virtual void Read(CDataStream& rcStream);   // 0x50F560
  void SetShape(DWORD dwShape);               // 0x50FAD0
  virtual bool HitTest(const CVector& rvStart, const CVector& rvDir,
                       float fMaxDist, CGfxHitTest* pcTest);  // 0x50FAF0
  virtual void OnBoxChanged(CGfxBox& rcBox);                  // 0x4010F0
#if AOA_VERSION >= AOA_2_9_2
  // what stands there: a model, in a terrain a buoy, a gate..
  DWORD GetCategory() { return GetValue(DUMMY_CATEGORY); }
#else
  DWORD GetCategory() { return m_dwCategory; }
#endif
  void SetImage(const CStr& rcName) { m_cImage = rcName; }
  void SetTurns(bool b) { m_sFlags.m_bTurns = b; }
  void SetUpright(bool b) { m_sFlags.m_bUpright = b; }
  void SetSource(const SRect& rs) { m_sSrc = rs; }
  void SetColor(const SGfxColor& rsColor) { m_sColor = rsColor; }

  // a render state for its picture
#if AOA_VERSION >= AOA_2_9_2
  // the clean-up code of SetTarget and SetShip counts both references
  void SetState(DWORD dwType, DWORD dwValue) {
    CDummyStates& rcStates = m_cStates;
    for (unsigned int i = 0u; i < rcStates.GetCount(); i++) {
      if (rcStates[i].m_dwType == dwType) {
        SDummyState& rsState = rcStates[i];
        rsState.m_dwValue = dwValue;
        return;
      }
    }
    SDummyState sState;
    sState.m_dwType = dwType;
    sState.m_dwValue = dwValue;
    rcStates.Add(1u, &sState);
  }
#else
  void SetState(DWORD dwType, DWORD dwValue) {
    for (unsigned int i = 0u; i < m_cStates.GetCount(); i++) {
      if (m_cStates[i].m_dwType == dwType) {
        m_cStates[i].m_dwValue = dwValue;
        return;
      }
    }
    SDummyState sState;
    sState.m_dwType = dwType;
    sState.m_dwValue = dwValue;
    m_cStates.Add(1u, &sState);
  }
#endif

  DWORD m_dwShape;  // +0x204 EShape
#if AOA_VERSION >= AOA_2_9_2
  DWORD m_adwUnused[2];
#else
  // what stands there: a model, in a terrain a turret, buoy..
  DWORD m_dwCategory;
  DWORD m_dwVariant;  // of the turret in a terrain
#endif
  SFlags m_sFlags;  // +0x210
  DWORD m_dwScale;  // +0x214 CDxDynamicMesh::EScale
  CStr m_cObjName;
  CStr m_cImage;
  SRect m_sSrc;             // +0x230
  SGfxColor m_sColor;       // +0x240
  float m_fUnusedLogoSize;  // in the files 5 for the logos on ships, else 0
  uint32 m_uPart;           // +0x248 of the ship, 4: a shield
  CVarArray<CDummyStates>
      m_cStageStates;                // +0x24C one list for each texture stage
  CVarArray<SDummyState> m_cStates;  // +0x260 render states
  SUnusedPhysics m_sUnusedPhysics;
};

#if AOA_VERSION < AOA_2_9_2  // its sizes are checked in the .cpp
typedef char CGfxDummySizeCheck[sizeof(CGfxDummy) == 0x2B4u ? 1 : -1];
#endif

#endif
