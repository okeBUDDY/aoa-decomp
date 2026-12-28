// Vertices in a flexible vertex format, with their indices (original:
// D:\dv\aoa\Src\DirectXCode\DxFVF.cpp, 0x52A5F0-0x52C7BF). The original names a
// pointer to one "pcFVF".
#ifndef DXFVF_HPP
#define DXFVF_HPP

#include <d3d.h>
#include <math.h>
#include "GfxColor.hpp"
#include "GfxVector.hpp"
#include "Rect.hpp"
#include "VarArray.hpp"

#define TRIANGLE_CORNERS 3
#define BOX_CORNERS 8u
#define RECT_CORNERS 4
#define INDICES_PER_RECT 6         // two triangles
#define FRAME_CORNERS 8u           // of AddFrame, two at each corner
#define CENTER_PART (1.0f / 3.0f)  // of the sum of three corners
#define POSITION_FLOATS 3          // x, y, z
#define RHW_POSITION_FLOATS 4u     // x, y, z, 1/w

// What a vertex holds, as the arguments of Setup and SetupStrip: a place on the
// screen or in the world, a normal, a color, and coordinates in one texture
#define VERTEX_SCREEN_COLOR true, true, false, 0u
#define VERTEX_SCREEN_COLOR_PICTURE true, true, false, 1u
#define VERTEX_SCREEN_PICTURE true, false, false, 1u
#define VERTEX_WORLD_COLOR false, true, false, 0u
#define VERTEX_WORLD_COLOR_PICTURE false, true, false, 1u
#define VERTEX_WORLD_NORMAL_COLOR false, true, true, 0u
#define VERTEX_WORLD_NORMAL_COLOR_PICTURE false, true, true, 1u

class CGfxBox;

struct SFVFUV {
  SFVFUV() {}
  SFVFUV(float fU, float fV) {
    u = fU;
    v = fV;
  }
  float u, v;
};

// 0x68 bytes; its destructor (out of line in AoA_Gfx) is 0x43A960.
#if AOA_VERSION >= AOA_2_9_2
// How many values a set of texture coordinates has.
enum ETexCoordKind {
  eTexCoord1 = 0,  // u
  eTexCoord2 = 1,  // u and v
  eTexCoord3 = 2,
  eTexCoord4 = 3
};

// One set of texture coordinates in a vertex.
struct STexCoordSet {
  STexCoordSet() { SetDefaults(); }
  void SetDefaults();  // 2.9.2: 0x5603E0

  unsigned int m_uIndex;  // +0x00 its place in the vertex, in dwords
  unsigned int m_uFloats;
  ETexCoordKind m_eKind;  // +0x08
};
#endif

class CGfxList {
 public:
  CGfxList();                               // 0x52A5F0
  void operator=(const CGfxList& rcOther);  // 0x52A660

  // the vertex format
  static DWORD MakeFVF(bool bRHW, bool bDiffuse, bool bNormal, bool bSpecular,
                       int iTexCount);  // 0x52A760
  void SetFVF(DWORD dwFVF);             // 0x52A7D0
  void Setup(bool bRHW, bool bDiffuse, bool bNormal,
             unsigned int uTexCount);  // 0x52A7E0
  void SetupStrip(bool bRHW, bool bDiffuse, bool bNormal,
                  unsigned int uTexCount);  // 0x52A880
  void SetupLines(bool bStrip, bool bRHW);  // 0x52A920
  bool HasDiffuse();                        // 0x52A950
  bool HasTex();                            // 0x52A960
  void SetPos(bool bPos, bool bRHW);        // 0x52A970
  void SetNormal(bool bNormal);             // 0x52A9C0
  void SetDiffuse(bool bDiffuse);           // 0x52A9E0
  void SetTexCount(unsigned int uCount);    // 0x52AA00
  void ClearTex();                          // 0x52AA60
  void Rebuild();                           // 0x52AA80
#if AOA_VERSION >= AOA_2_9_2
  // the bits for uCount sets of texture coordinates
  DWORD MakeTexFlags(unsigned int uCount);  // 2.9.2: 0x560400
#endif

  // new vertices and indices; without bKeep they replace the old ones
  WORD AddVertices(unsigned int uCount,
                   bool bKeep);  // 0x52ABD0 returns the first
  WORD* AddIndices(unsigned int uCount, bool bKeep);  // 0x52AD00
  void RemoveVertices(int iFirst, int iCount);        // 0x52AE20
  void RemoveIndices(int iFirst, int iCount);         // 0x52AF20
  WORD MoveVertices(int iFrom, int iTo, int iCount,
                    bool bFixIndices);               // 0x52B020
  WORD MoveIndices(int iFrom, int iTo, int iCount);  // 0x52B200

  // shapes; they return their first vertex
  WORD AddLine(const D3DVECTOR* pvEnd, DWORD dwEndColor,
               const D3DVECTOR* pvStart, DWORD dwStartColor);  // 0x52B330
  WORD AddRect(bool bKeep);   // 0x52B410 a rectangle
  WORD AddFrame(bool bKeep);  // 0x52B4F0 one with cut corners
  void SetFramePosition(int iVertex, const SRect* prc, float fBevel, float fZ,
                        float fRhw);  // 0x52B620
  WORD AddGrid(const CVector& rvCenter, const CVector& rvRight,
               const CVector& rvUp, const SFVFUV& rsSize,
               const struct SDxTexSize& cSegments);  // 0x52B740
#if AOA_VERSION >= AOA_2_9_2
  // a flat grid of lines fStep apart, with uLines lines inside its border
  WORD AddLineGrid(float fStep, unsigned int uLines);  // 2.9.2: 0x561470
#endif

  // vertex values
  void SetVertex(int iVertex, float fX, float fY, float fZ);  // 0x52BDF0
  void SetVertex(int iVertex, const CVector& rvPos) {
    SetVertex(iVertex, rvPos.x, rvPos.y, rvPos.z);
  }  // 0x531C40
  void SetVertices(int iVertex, unsigned int uCount,
                   const CVector* pvPos);  // 0x52BE50
  void SetVertexRHW(int iVertex, float fX, float fY, float fZ,
                    float fRhw);  // 0x52BF00
  void SetPosition(int iVertex, const SRect* prc, float fZ,
                   float fRhw);  // 0x52BF60
  void SetTexRect(int iVertex, int iStage, const SRect* prc, float fWidth,
                  float fHeight);  // 0x52C050
  void SetTexCoords(int iVertex, int iStage, const float* pfMin,
                    const float* pfMax);                  // 0x52C140
  void SetVertexColor(int iVertex, DWORD dwColor);        // 0x52C220
  void SetColor(int iVertex, int iCount, DWORD dwColor);  // 0x52C2A0
  void SetAllColors(const SGfxColor& rsColor);            // 0x52C340
  void SetVertexUV(int iVertex, unsigned int uIndex, float fU,
                   float fV);     // 0x52C3C0
  void AddToBox(CGfxBox* pcBox);  // 0x52C480
  void MakeCenters();             // 0x52C4F0 of the triangles

  void Draw(IDirect3DDevice7* piDevice, DWORD dwFlags);  // 0x52C5F0
  // draws iVertices vertices as iIndices indices (quads: 6 per 4)
  void DrawCount(IDirect3DDevice7* piDevice, int iVertices, int iIndices,
                 DWORD dwFlags);  // 0x52C6C0

  unsigned int GetVertexCount() {
    return m_uStride != 0u ? m_cDataArray.GetCount() / m_uStride : 0u;
  }
  unsigned int GetIndexCount() { return m_cIndices.GetCount(); }
  unsigned int GetStride() { return m_uStride; }
  DWORD GetFlags() { return m_uFlags; }  // both names stand in texts of asserts
  DWORD GetContentFlags() { return m_uFlags; }
  // the parts of a vertex
  float* GetVertex(unsigned int uVertex) {
    return (float*)&m_cDataArray[m_uStride * uVertex];
  }
  float* GetNormal(unsigned int uVertex) {
    return (float*)&m_cDataArray[m_uStride * uVertex + m_uNormalIndex];
  }
  DWORD* GetDiffuse(unsigned int uVertex) {
#ifdef AOA_GFX_LIBRARY  // even one more cast here turns functions of the game
    return (DWORD*)&m_cDataArray[m_uStride * uVertex + m_uDiffuseIndex];
#else
    return &m_cDataArray[m_uStride * uVertex + m_uDiffuseIndex];
#endif
  }
  DWORD* GetSpecular(unsigned int uVertex) {
#ifdef AOA_GFX_LIBRARY
    return (DWORD*)&m_cDataArray[m_uStride * uVertex + m_uSpecularIndex];
#else
    return &m_cDataArray[m_uStride * uVertex + m_uSpecularIndex];
#endif
  }
  float* GetUV(unsigned int uVertex) {
#if AOA_VERSION >= AOA_2_9_2
    return (
        float*)&m_cDataArray[m_uStride * uVertex + m_cTexCoordSets[0].m_uIndex];
#else
    return (float*)&m_cDataArray[m_uStride * uVertex + m_uTex1Index];
#endif
  }
  // drop the vertices; bFree frees the buffers too
  void Clear(bool bFree)  // 0x543080
  {
    if (bFree) {
      m_cDataArray.Remove(-1, -1);
      m_cIndices.Remove(-1, -1);
    } else {
      m_cDataArray.Empty();
      m_cIndices.Empty();
    }
  }
  void Reset() { Clear(true); }
  void Show(bool bShown) { m_bShown = bShown; }
  // drop the vertices but keep the buffers
  void Empty() {
    m_cDataArray.Empty();
    m_cIndices.Empty();
  }

  DWORD m_dwBuiltFVF;  // +0x00 the one the offsets are for
#ifdef AOA_GFX_LIBRARY
  // 2.9.2's library has an Add of its own for it (0x570880), so it isn't the
  // DWORD whose Add the game has too. The game's files show no other type: one
  // more template class turns six of their functions.
  CVarArray<float> m_cDataArray;  // +0x04
#else
  CVarArray<DWORD> m_cDataArray;  // +0x04
#endif
  CVarArray<WORD> m_cIndices;     // +0x18
  CVarArray<CVector> m_cCenters;  // +0x2C of the triangles
  DWORD m_uFlags;                 // +0x40 the format
  unsigned int m_uStride;         // +0x44 all of these in dwords
  unsigned int m_uNormalIndex;    // +0x48
  unsigned int m_uDiffuseIndex;   // +0x4C
  unsigned int m_uSpecularIndex;  // +0x50
  unsigned int m_uTex1Index;      // +0x54
  unsigned int m_uTexSize;        // +0x58
  unsigned int m_uVertexUVCount;  // +0x5C
  bool m_bShown;                  // +0x60
  bool m_bUnused;
#if AOA_VERSION >= AOA_2_9_2
  CVarArray<STexCoordSet> m_cTexCoordSets;  // 2.9.2: +0x64
#endif
  D3DPRIMITIVETYPE m_ePrimType;  // +0x64
};

#endif
