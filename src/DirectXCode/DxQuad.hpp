// Pictures that turn towards the camera, each a rectangle in a shared vertex
// list (0x53CE70-0x53DCB1; the original's file name is unknown).
#ifndef DXQUAD_HPP
#define DXQUAD_HPP

#include "Dx7Api.hpp"
#include "DxFVF.hpp"
#include "GfxColor.hpp"
#include "GfxMatrix.hpp"
#include "Str.hpp"

// Writes its vertices into a shared list when asked.
// VTABLE: AOA_2_8_0 0x59F20C
class IDxFVFSource {
 public:
#if AOA_VERSION >= AOA_2_9_2
  IDxFVFSource() {}
#endif
  // wBase is the value that the indices count from; the numbers of
  // vertices and indices written go to the last two. False when the list has
  // no room for them.
  virtual bool Fill(CGfxList* pcList, WORD wFirstVertex, WORD wFirstIndex,
                    WORD wBase, WORD* pwVertices, WORD* pwIndices) = 0;
#if AOA_VERSION >= AOA_2_9_2
  virtual ~IDxFVFSource();  // 0x56EF50

  unsigned int m_uBlock;       // +0x04 its part of the shared lists
  CDxFVFGroupMgrPtr m_cOwner;  // +0x08 who has them
#endif
};

// VTABLE: AOA_2_8_0 0x59F514
class CDxQuad : public IDxFVFSource {
 public:
  enum EShape {
    ceRectangle = 0,
    cePyramid = 1  // with its top 25 units along m_vDir
  };

  struct SSize {
    void Set(float fWidth, float fHeight) {
      m_fWidth = fWidth;
      m_fHeight = fHeight;
    }

    float m_fWidth;
    float m_fHeight;
  };

  bool IsDrawn() const { return m_bShown && m_bVisible; }
  CDxQuad();           // 0x53CE70
  virtual ~CDxQuad();  // 0x53CF90
  virtual bool Fill(CGfxList* pcList, WORD wFirstVertex, WORD wFirstIndex,
                    WORD wBase, WORD* pwVertices, WORD* pwIndices);  // 0x53D6E0

  void SetAxes(const CVector& rvRight, const CVector& rvUp);  // 0x53D010
  void SetUV(const SFVFUV& rsMin, const SFVFUV& rsMax);       // 0x53D050
  void SetSize(float fWidth, float fHeight) { m_sSize.Set(fWidth, fHeight); }
  void SetSizeRange(float fMin, float fMax) {
    m_fMinSize = fMin;
    m_fMaxSize = fMax;
  }
  void SetSpin(float f) { m_fSpin = f; }
  void SetPos(float fX, float fY, float fZ) { m_vPos.Set(fX, fY, fZ); }
  void SetColor(const SGfxColor& rsColor) { m_sColor = rsColor; }
  // the part of the picture to show, 0 to 1
  void SetPart(const SFVFUV& rsMin, const SFVFUV& rsMax) {
    m_sMinUV = rsMin;
    m_sMaxUV = rsMax;
    m_bPart = rsMin.u != 0.0f || rsMin.v != 0.0f || rsMax.u != 1.0f ||
              rsMax.v != 1.0f;
  }
  // works out size and place for a view; false when it can't be seen
  bool Update(CDx7Api::SView* psView, CFrame* pcFrame);  // 0x53D0C0

  unsigned int m_uId;  // +0x04
  DWORD m_dwUnused;
  CStr m_cName;      // +0x0C
  float m_fSpin;     // +0x18 radians a second
  float m_fAngle;    // +0x1C
  float m_fMinSize;  // +0x20 on the screen
  float m_fMaxSize;  // +0x24
  EShape m_eShape;   // +0x28
#if AOA_VERSION < AOA_2_9_2
  unsigned int m_uBlock;  // +0x2C its part of the shared lists
#endif
  DWORD m_dwTexture;     // +0x30
  bool m_bStands;        // +0x34 the position is the lower edge's
  bool m_bTurns;         // +0x35 towards the camera
  bool m_bUpright;       // +0x36 as the camera is
  SSize m_sSize;         // +0x38
  CVector m_vPos;        // +0x40
  CVector m_vRight;      // +0x4C
  CVector m_vUp;         // +0x58
  CVector m_vDir;        // +0x64
  SFVFUV m_sMinUV;       // +0x70
  SFVFUV m_sMaxUV;       // +0x78
  bool m_bPart;          // +0x80 shows a part of the picture
  bool m_bVisible;       // +0x81
  bool m_bShown;         // +0x82
  float m_fDist;         // +0x84 to the camera
  CVector m_vToQuad;     // +0x88 from the camera
  SGfxColor m_sColor;    // +0x94
  float m_fDrawnWidth;   // +0x98
  float m_fDrawnHeight;  // +0x9C
  CMatrix m_cPlace;      // +0xA0
};

#if AOA_VERSION < AOA_2_9_2  // the sizes there are not all known yet
typedef char CDxQuadSizeCheck[sizeof(CDxQuad) == 0xE0u ? 1 : -1];
#endif

#endif
