// the headers below need these first
#include "Dx7Api.hpp"
#include "Str.hpp"
#include "WinTypes.hpp"

#include "DxFVF.hpp"
#include "GfxBox.hpp"
#line 12 "D:\\dv\\aoa\\Src\\DirectXCode\\DxFVF.cpp"
#if AOA_VERSION >= AOA_2_9_2
#line 12 "Z:\\src\\Dx7Api\\DxFVF.cpp"
#endif

#define LISTS_STEP 128u  // how the lists grow
#define NO_VERTEX 0xFFFFu
// The original adds this to a place that is counted in floats, so only stage 0
// comes out right; no caller uses another.
#define TEX_COORD_BYTES (2 * sizeof(float))
#define FRAME_INDICES 18  // six triangles
#if AOA_VERSION >= AOA_2_9_2
#define NEW_GRID_COLOR MakeARGB(45u, 77u, 129u, 180u)
#else
#define NEW_GRID_COLOR 0xB42D4D81u  // the same
#endif
#define LINE_GRID_COLOR 0xFF1E1E1Eu
#define FLOOR_GRID_COLOR 0xFF338500u
#define FLOOR_SPOT_COLOR 0x89FF0000u
#define INDICES_PER_LINE 2u
#define RHW_INDEX 3  // behind the position

// GLOBAL: AOA_2_8_0 0x60781C
DWORD g_dwFrameTriangles = 0u;  // triangles drawn this frame
// GLOBAL: AOA_2_8_0 0x607820
DWORD g_dwFrameVertices = 0u;  // vertices

#if AOA_VERSION >= AOA_2_9_2
// FUNCTION: AOA_2_9_2 0x5603E0
// ?SetDefaults@STexCoordSet@@QAEXXZ
void STexCoordSet::SetDefaults() {
  m_uIndex = 0u;
  m_uFloats = 2u;
  m_eKind = eTexCoord2;
}

// FUNCTION: AOA_2_9_2 0x560400
// ?MakeTexFlags@CGfxList@@QAEKI@Z
DWORD CGfxList::MakeTexFlags(unsigned int uCount) {
  DWORD dwFlags = uCount << D3DFVF_TEXCOUNT_SHIFT;
  for (unsigned int i = 0u; i < uCount; i++) {
    switch (m_cTexCoordSets[i].m_eKind) {
      case eTexCoord1:
        dwFlags |= D3DFVF_TEXCOORDSIZE1(i);
        m_cTexCoordSets[i].m_uFloats = 1u;
        break;
      case eTexCoord2:
        dwFlags |= D3DFVF_TEXCOORDSIZE2(i);
        m_cTexCoordSets[i].m_uFloats = 2u;
        break;
      case eTexCoord3:
        dwFlags |= D3DFVF_TEXCOORDSIZE3(i);
        m_cTexCoordSets[i].m_uFloats = 3u;
        break;
      case eTexCoord4:
        dwFlags |= D3DFVF_TEXCOORDSIZE4(i);
        m_cTexCoordSets[i].m_uFloats = 4u;
        break;
    }
  }
  return dwFlags;
}
#endif

// FUNCTION: AOA_2_8_0 0x52A5F0
// ??0CGfxList@@QAE@XZ
#if AOA_VERSION >= AOA_2_9_2
CGfxList::CGfxList()
    : m_cDataArray(true),
      m_cIndices(true),
      m_cCenters(true),
      m_cTexCoordSets(true) {
#else
CGfxList::CGfxList() : m_cDataArray(true), m_cIndices(true), m_cCenters(true) {
#endif
  m_cDataArray.SetGrowBy(LISTS_STEP);
  m_cIndices.SetGrowBy(LISTS_STEP);
  m_uFlags = 0u;
  m_uStride = 0u;
  m_uNormalIndex = 0u;
  m_uDiffuseIndex = 0u;
  m_uSpecularIndex = 0u;
  m_uTex1Index = 0u;
  m_uTexSize = 0u;
  m_bShown = true;
  m_ePrimType = D3DPT_TRIANGLELIST;
  m_dwBuiltFVF = 0u;
  m_uVertexUVCount = 0u;
  m_bUnused = true;
#if AOA_VERSION >= AOA_2_9_2
  m_cTexCoordSets.SetSize(D3DDP_MAXTEXCOORD);
#endif
}

// FUNCTION: AOA_2_8_0 0x52A660
// ??4CGfxList@@QAEXABV0@@Z
void CGfxList::operator=(const CGfxList& rcOther) {
  m_ePrimType = rcOther.m_ePrimType;
  m_dwBuiltFVF = rcOther.m_dwBuiltFVF;
  m_cDataArray = rcOther.m_cDataArray;
  m_cIndices = rcOther.m_cIndices;
  m_uFlags = rcOther.m_uFlags;
  m_uStride = rcOther.m_uStride;
  m_uNormalIndex = rcOther.m_uNormalIndex;
  m_uDiffuseIndex = rcOther.m_uDiffuseIndex;
  m_uSpecularIndex = rcOther.m_uSpecularIndex;
  m_uTex1Index = rcOther.m_uTex1Index;
  m_uTexSize = rcOther.m_uTexSize;
  m_bShown = rcOther.m_bShown;
  m_uVertexUVCount = rcOther.m_uVertexUVCount;
  m_bUnused = rcOther.m_bUnused;
  m_cCenters = rcOther.m_cCenters;
#if AOA_VERSION >= AOA_2_9_2
  m_cTexCoordSets = rcOther.m_cTexCoordSets;
#endif
}

// The four functions of 2.7.1 below that are not in this exe. They were members
// of CGfxList; declared there they would turn functions of other files a few
// bytes off, so they stand in a class of their own here.
class CGfxListUncalled : public CGfxList {
 public:
  void ConvertFrom(CGfxList& rcOther);  // a copy in this list's own format
  WORD AddLineGrid(float fStep, int iLines);
  WORD AddFloorGrid(float fStep, int iLines);
  void ShiftTexture(float fU, float fV);
};

// Not in the exe, the linker dropped it, as nothing calls it. Written after the
// build of September 2001 (2.7.1), which still has it (docs/guesses.md); the
// name is ours. Here it shows by the "m_uStride" of AddVertices, which stands
// in front of the texts of MakeFVF.
void CGfxListUncalled::ConvertFrom(CGfxList& rcOther) {
  Rebuild();
  Reset();
  AddVertices(rcOther.GetVertexCount(), false);
  AddIndices(rcOther.m_cIndices.GetCount(), false);
  m_cIndices = rcOther.m_cIndices;

  float* pfFrom = rcOther.GetVertex(0u);
  float* pfTo = GetVertex(0u);
  float* pfNormal = GetNormal(0u);
  DWORD* pdwDiffuse = GetDiffuse(0u);
  DWORD* pdwSpecular = GetSpecular(0u);
  float* pfUV = GetUV(0u);
  int iCount = GetVertexCount();
  for (int i = 0; i < iCount; i++) {
    *(CVector*)pfTo = *(CVector*)pfFrom;
    if (m_uFlags & rcOther.m_uFlags & D3DFVF_XYZRHW)
      pfTo[RHW_INDEX] = pfFrom[RHW_INDEX];
    if (m_uFlags & rcOther.m_uFlags & D3DFVF_NORMAL)
      *(CVector*)pfNormal = *(CVector*)&pfFrom[rcOther.m_uNormalIndex];
    // the original takes the colors for floats here
    if (m_uFlags & rcOther.m_uFlags & D3DFVF_DIFFUSE)
      *pdwDiffuse = (DWORD)pfFrom[rcOther.m_uDiffuseIndex];
    if (m_uFlags & rcOther.m_uFlags & D3DFVF_SPECULAR)
      *pdwSpecular = (DWORD)pfFrom[rcOther.m_uSpecularIndex];
    if ((m_uFlags | rcOther.m_uFlags) & D3DFVF_TEXCOUNT_MASK) {
      unsigned int uTexCount =
          (m_uFlags & D3DFVF_TEXCOUNT_MASK) >> D3DFVF_TEXCOUNT_SHIFT;
      unsigned int uOtherCount =
          (rcOther.m_uFlags & D3DFVF_TEXCOUNT_MASK) >> D3DFVF_TEXCOUNT_SHIFT;
      memcpy(pfUV, &pfFrom[rcOther.m_uTex1Index],
             __min(uTexCount, uOtherCount) * TEX_COORD_BYTES);
    }
    pfFrom += rcOther.m_uStride;
    pfTo += m_uStride;
    pfNormal += m_uStride;
    pdwDiffuse += m_uStride;
    pdwSpecular += m_uStride;
    pfUV += m_uStride;
  }
}

// FUNCTION: AOA_2_8_0 0x52A760
// ?MakeFVF@CGfxList@@SAK_N000H@Z
DWORD CGfxList::MakeFVF(bool bRHW, bool bDiffuse, bool bNormal, bool bSpecular,
                        int iTexCount) {
  DWORD dwFVF = bRHW ? D3DFVF_XYZRHW : D3DFVF_XYZ;
  if (bNormal) {
#line 144
    AOA_ASSERT(bRHW == false);
    dwFVF |= D3DFVF_NORMAL;
  }
  if (bDiffuse) dwFVF |= D3DFVF_DIFFUSE;
  if (bSpecular) dwFVF |= D3DFVF_SPECULAR;
  if (iTexCount) dwFVF |= iTexCount << D3DFVF_TEXCOUNT_SHIFT;
  return dwFVF;
}

// FUNCTION: AOA_2_8_0 0x52A7D0
// ?SetFVF@CGfxList@@QAEXK@Z
void CGfxList::SetFVF(DWORD dwFVF) {
  m_uFlags = dwFVF;
#if AOA_VERSION >= AOA_2_9_2
  m_uVertexUVCount = (m_uFlags & D3DFVF_TEXCOUNT_MASK) >> D3DFVF_TEXCOUNT_SHIFT;
#endif
  Rebuild();
}

// FUNCTION: AOA_2_8_0 0x52A7E0
// ?Setup@CGfxList@@QAEX_N00I@Z
void CGfxList::Setup(bool bRHW, bool bDiffuse, bool bNormal,
                     unsigned int uTexCount) {
  m_ePrimType = D3DPT_TRIANGLELIST;
  m_uFlags = bRHW ? D3DFVF_XYZRHW : D3DFVF_XYZ;
  SetDiffuse(bDiffuse);
  SetNormal(bNormal);
  SetTexCount(uTexCount);
  Rebuild();
}

// FUNCTION: AOA_2_8_0 0x52A880
// ?SetupStrip@CGfxList@@QAEX_N00I@Z
void CGfxList::SetupStrip(bool bRHW, bool bDiffuse, bool bNormal,
                          unsigned int uTexCount) {
  m_ePrimType = D3DPT_TRIANGLESTRIP;
  m_uFlags = bRHW ? D3DFVF_XYZRHW : D3DFVF_XYZ;
  SetDiffuse(bDiffuse);
  SetNormal(bNormal);
  SetTexCount(uTexCount);
  Rebuild();
}

// FUNCTION: AOA_2_8_0 0x52A920
// ?SetupLines@CGfxList@@QAEX_N0@Z
void CGfxList::SetupLines(bool bStrip, bool bRHW) {
  m_ePrimType = bStrip ? D3DPT_LINESTRIP : D3DPT_LINELIST;
  m_uFlags = bRHW ? D3DFVF_XYZRHW : D3DFVF_XYZ;
  SetDiffuse(true);
  Rebuild();
}

// FUNCTION: AOA_2_8_0 0x52A950
// ?HasDiffuse@CGfxList@@QAE_NXZ
bool CGfxList::HasDiffuse() { return m_uFlags & D3DFVF_DIFFUSE ? true : false; }

// FUNCTION: AOA_2_8_0 0x52A960
// ?HasTex@CGfxList@@QAE_NXZ
bool CGfxList::HasTex() {
  return m_uFlags & D3DFVF_TEXCOUNT_MASK ? true : false;
}

// FUNCTION: AOA_2_8_0 0x52A970
// ?SetPos@CGfxList@@QAEX_N0@Z
void CGfxList::SetPos(bool bPos, bool bRHW) {
  if (!bRHW) {
    m_uFlags &= ~D3DFVF_XYZRHW;
    if (bPos)
      m_uFlags |= D3DFVF_XYZ;
    else
      m_uFlags &= ~D3DFVF_XYZ;
  } else {
    m_uFlags &= ~(D3DFVF_XYZ | D3DFVF_NORMAL);
    if (bPos)
      m_uFlags |= D3DFVF_XYZRHW;
    else
      m_uFlags &= ~D3DFVF_XYZRHW;
  }
}

// FUNCTION: AOA_2_8_0 0x52A9C0
// ?SetNormal@CGfxList@@QAEX_N@Z
void CGfxList::SetNormal(bool bNormal) {
  if (!(m_uFlags & D3DFVF_XYZRHW) && bNormal)
    m_uFlags |= D3DFVF_NORMAL;
  else
    m_uFlags &= ~D3DFVF_NORMAL;
}

// FUNCTION: AOA_2_8_0 0x52A9E0
// ?SetDiffuse@CGfxList@@QAEX_N@Z
void CGfxList::SetDiffuse(bool bDiffuse) {
  if (bDiffuse)
    m_uFlags |= D3DFVF_DIFFUSE;
  else
    m_uFlags &= ~D3DFVF_DIFFUSE;
}

// FUNCTION: AOA_2_8_0 0x52AA00
// ?SetTexCount@CGfxList@@QAEXI@Z
void CGfxList::SetTexCount(unsigned int uCount) {
  ClearTex();
#line 270
  AOA_ASSERT(uCount <= 3);
  m_uVertexUVCount = uCount;
#if AOA_VERSION >= AOA_2_9_2
  m_uFlags |= MakeTexFlags(uCount);
  Rebuild();
#else
  m_uFlags |= uCount << D3DFVF_TEXCOUNT_SHIFT;
#endif
}

// FUNCTION: AOA_2_8_0 0x52AA60
// ?ClearTex@CGfxList@@QAEXXZ
void CGfxList::ClearTex() {
  m_uFlags &= ~D3DFVF_TEXCOUNT_MASK;
  m_uVertexUVCount = 0u;
}

// Works out for a new vertex format how long a vertex is and where its parts
// are. The vertices are lost.
// FUNCTION: AOA_2_8_0 0x52AA80
// ?Rebuild@CGfxList@@QAEXXZ
void CGfxList::Rebuild() {
  if (m_uFlags == m_dwBuiltFVF) return;
  m_cDataArray.RemoveAll();
  m_uStride = 0u;
  m_uNormalIndex = 0u;
  m_uDiffuseIndex = 0u;
  m_uSpecularIndex = 0u;
  m_uTex1Index = 0u;
  if (m_uFlags & D3DFVF_XYZ) {
    m_uStride = POSITION_FLOATS * sizeof(float);
    m_uNormalIndex = POSITION_FLOATS * sizeof(float);
    m_uDiffuseIndex = POSITION_FLOATS * sizeof(float);
    m_uSpecularIndex = POSITION_FLOATS * sizeof(float);
    m_uTex1Index = POSITION_FLOATS * sizeof(float);
  } else if (m_uFlags & D3DFVF_XYZRHW) {
    m_uStride = RHW_POSITION_FLOATS * sizeof(float);
    m_uNormalIndex = RHW_POSITION_FLOATS * sizeof(float);
    m_uDiffuseIndex = RHW_POSITION_FLOATS * sizeof(float);
    m_uSpecularIndex = RHW_POSITION_FLOATS * sizeof(float);
    m_uTex1Index = RHW_POSITION_FLOATS * sizeof(float);
  }
  if (m_uFlags & D3DFVF_NORMAL) {
    m_uStride += POSITION_FLOATS * sizeof(float);
    m_uDiffuseIndex += POSITION_FLOATS * sizeof(float);
    m_uSpecularIndex += POSITION_FLOATS * sizeof(float);
    m_uTex1Index += POSITION_FLOATS * sizeof(float);
  }
  if (m_uFlags & D3DFVF_DIFFUSE) {
    m_uStride += sizeof(DWORD);
    m_uSpecularIndex += sizeof(DWORD);
    m_uTex1Index += sizeof(DWORD);
  }
  if (m_uFlags & D3DFVF_SPECULAR) {
    m_uStride += sizeof(DWORD);
    m_uTex1Index += sizeof(DWORD);
  }
#if AOA_VERSION >= AOA_2_9_2
  unsigned int uTexSize = 0u;
  for (unsigned int i = 0u; i < m_uVertexUVCount; i++) {
    m_cTexCoordSets[i].m_uIndex = (m_uTex1Index + uTexSize) / sizeof(float);
    uTexSize += m_cTexCoordSets[i].m_uFloats * sizeof(float);
  }
  m_uStride += uTexSize;
#else
  m_uVertexUVCount = (m_uFlags & D3DFVF_TEXCOUNT_MASK) >> D3DFVF_TEXCOUNT_SHIFT;
  m_uTexSize = m_uVertexUVCount * 2u * sizeof(float);
  m_uStride += m_uTexSize;
#endif
  // clang-format off: the text is compiled
#line 341
  AOA_ASSERT(m_uStride % sizeof( float ) == 0);
  // clang-format on
  m_uStride /= sizeof(float);
  m_uNormalIndex /= sizeof(float);
  m_uDiffuseIndex /= sizeof(float);
  m_uSpecularIndex /= sizeof(float);
  m_uTex1Index /= sizeof(float);
#if AOA_VERSION < AOA_2_9_2
  m_uTexSize /= sizeof(float);
#endif
  m_dwBuiltFVF = m_uFlags;
}

// FUNCTION: AOA_2_8_0 0x52ABD0
// ?AddVertices@CGfxList@@QAEGI_N@Z
WORD CGfxList::AddVertices(unsigned int uCount, bool bKeep) {
  if (!bKeep) m_cDataArray.Remove(-1, -1);
#line 361
  AOA_ASSERT(m_uStride);
  return m_cDataArray.Add(m_uStride * uCount, NULL) / m_uStride;
}

// FUNCTION: AOA_2_8_0 0x52AD00
// ?AddIndices@CGfxList@@QAEPAGI_N@Z
WORD* CGfxList::AddIndices(unsigned int uCount, bool bKeep) {
  if (!bKeep) m_cIndices.Remove(-1, -1);
  if (uCount == 0u) return NULL;
  int iFirst = m_cIndices.Add(uCount, NULL);
  if (iFirst < 0) return NULL;
  return &m_cIndices[iFirst];
}

// FUNCTION: AOA_2_8_0 0x52AE20
// ?RemoveVertices@CGfxList@@QAEXHH@Z
void CGfxList::RemoveVertices(int iFirst, int iCount) {
  iFirst *= m_uStride;
  iCount *= m_uStride;
  if (iCount == 0) return;
  if (iFirst < 0) iFirst = m_cDataArray.GetCount() - iCount;
  if (iFirst < 0 || iCount < 0)
    m_cDataArray.Remove(-1, -1);
  else
    m_cDataArray.Remove(iFirst, iFirst + iCount - 1);
}

// FUNCTION: AOA_2_8_0 0x52AF20
// ?RemoveIndices@CGfxList@@QAEXHH@Z
void CGfxList::RemoveIndices(int iFirst, int iCount) {
  if (iCount == 0) return;
  if (iFirst < 0) iFirst = m_cIndices.GetCount() - iCount;
  if (iFirst < 0 || iCount < 0)
    m_cIndices.Remove(-1, -1);
  else
    m_cIndices.Remove(iFirst, iFirst + iCount - 1);
}

// moves iCount vertices from iFrom to before iTo; returns where they went
// FUNCTION: AOA_2_8_0 0x52B020
// ?MoveVertices@CGfxList@@QAEGHHH_N@Z
WORD CGfxList::MoveVertices(int iFrom, int iTo, int iCount, bool bFixIndices) {
  int iVertices = GetVertexCount();
  if (iFrom < 0 || iFrom + iCount > iVertices) return NO_VERTEX;
  if (iTo < 0) iTo = 0;
  if (iTo > iVertices) iTo = iVertices;
  if (iTo == iFrom) return iTo;
  unsigned int uSize = m_uStride * iCount * sizeof(DWORD);
  DWORD* pdwSaved = (DWORD*)new BYTE[uSize];
  DWORD* pdwFrom = (DWORD*)&m_cDataArray[iFrom * m_uStride];
  memcpy(pdwSaved, pdwFrom, uSize);
  // the vertices that make room, and how far they go
  unsigned int uFirst;
  unsigned int uLast;
  int iShift;
  if (iFrom < iTo) {
    uFirst = iFrom + iCount;
    uLast = iTo - 1;
    iShift = -iCount;
    iTo -= iCount;
    unsigned int uMove = (iTo - iFrom) * m_uStride * sizeof(DWORD);
    memcpy(pdwFrom, (BYTE*)pdwFrom + uSize, uMove);
    memcpy((BYTE*)pdwFrom + uMove, pdwSaved, uSize);
  } else {
    uFirst = iTo;
    uLast = iFrom - 1;
    iShift = iCount;
    DWORD* pdwTo = (DWORD*)&m_cDataArray[iTo * m_uStride];
    memmove((BYTE*)pdwTo + uSize, pdwTo,
            (iFrom - iTo) * m_uStride * sizeof(DWORD));
    memcpy(pdwTo, pdwSaved, uSize);
  }
  if (bFixIndices) {
    int iMoved = iTo - iFrom;
    unsigned int uFromLast = iFrom + iCount - 1;
    for (unsigned int i = 0u; i < m_cIndices.GetCount(); i++) {
      WORD& rwIndex = m_cIndices[i];
      if (rwIndex >= uFirst && rwIndex <= uLast)
        rwIndex += iShift;
      else if (rwIndex >= (unsigned int)iFrom && rwIndex <= uFromLast)
        rwIndex += iMoved;
    }
  }
  if (pdwSaved) delete[] (BYTE*)pdwSaved;
  return iTo;
}

// FUNCTION: AOA_2_8_0 0x52B200
// ?MoveIndices@CGfxList@@QAEGHHH@Z
WORD CGfxList::MoveIndices(int iFrom, int iTo, int iCount) {
  int iIndices = m_cIndices.GetCount();
  if (iFrom < 0 || iFrom + iCount > iIndices) return NO_VERTEX;
  if (iTo < 0) iTo = 0;
  if (iTo > iIndices) iTo = iIndices;
  if (iTo == iFrom) return iTo;
  unsigned int uSize = iCount * sizeof(WORD);
  WORD* pwSaved = (WORD*)new BYTE[uSize];
  WORD* pwFrom = &m_cIndices[iFrom];
  memcpy(pwSaved, pwFrom, uSize);
  if (iFrom < iTo) {
    iTo -= iCount;
    unsigned int uMove = (iTo - iFrom) * sizeof(WORD);
    memcpy(pwFrom, (BYTE*)pwFrom + uSize, uMove);
    memcpy((BYTE*)pwFrom + uMove, pwSaved, uSize);
  } else {
    WORD* pwTo = &m_cIndices[iTo];
    memmove((BYTE*)pwTo + uSize, pwTo, (iFrom - iTo) * sizeof(WORD));
    memcpy(pwTo, pwSaved, uSize);
  }
  if (pwSaved) delete[] (BYTE*)pwSaved;
  return iTo;
}

// FUNCTION: AOA_2_8_0 0x52B330
// ?AddLine@CGfxList@@QAEGPBU_D3DVECTOR@@K0K@Z
WORD CGfxList::AddLine(const D3DVECTOR* pvEnd, DWORD dwEndColor,
                       const D3DVECTOR* pvStart, DWORD dwStartColor) {
  WORD wFirst = AddVertices(2u, true);
  WORD* pwIndex = AddIndices(2u, true);
  pwIndex[0] = wFirst;
  pwIndex[1] = wFirst + 1u;
  float* pfPos = (float*)&m_cDataArray[wFirst * m_uStride];
  DWORD* pdwColor = (DWORD*)&m_cDataArray[wFirst * m_uStride + m_uDiffuseIndex];
  *pfPos++ = pvStart->x;
  *pfPos++ = pvStart->y;
  *pfPos = pvStart->z;
  *pdwColor = dwStartColor;
  pfPos += m_uStride - 2u;
  pdwColor += m_uStride;
  *pfPos++ = pvEnd->x;
  *pfPos++ = pvEnd->y;
  *pfPos = pvEnd->z;
  *pdwColor = dwEndColor;
  return wFirst;
}

// FUNCTION: AOA_2_8_0 0x52B410
// ?AddRect@CGfxList@@QAEG_N@Z
WORD CGfxList::AddRect(bool bKeep) {
#line 649
  AOA_ASSERT(m_uStride);
  if (!bKeep) {
    m_cDataArray.Remove(-1, -1);
    m_cIndices.Remove(-1, -1);
  }
  WORD wFirst = m_cDataArray.AddNew(m_uStride * RECT_CORNERS);
  wFirst = wFirst / (WORD)m_uStride;
  int iIndex = m_cIndices.AddNew(INDICES_PER_RECT);
  m_cIndices[iIndex] = wFirst;
  m_cIndices[iIndex + 1] = wFirst + 1u;
  m_cIndices[iIndex + 2] = wFirst + 2u;
  m_cIndices[iIndex + 3] = wFirst;
  m_cIndices[iIndex + 4] = wFirst + 2u;
  m_cIndices[iIndex + 5] = wFirst + 3u;
  return wFirst;
}

// FUNCTION: AOA_2_8_0 0x52B4F0
// ?AddFrame@CGfxList@@QAEG_N@Z
WORD CGfxList::AddFrame(bool bKeep) {
  WORD wFirst = AddVertices(FRAME_CORNERS, bKeep);
  WORD* pwIndex = AddIndices(FRAME_INDICES, bKeep);
  *pwIndex++ = wFirst;
  *pwIndex++ = wFirst + 1u;
  *pwIndex++ = wFirst + 2u;
  *pwIndex++ = wFirst;
  *pwIndex++ = wFirst + 2u;
  *pwIndex++ = wFirst + 3u;
  *pwIndex++ = wFirst + 3u;
  *pwIndex++ = wFirst + 2u;
  *pwIndex++ = wFirst + 4u;
  *pwIndex++ = wFirst + 3u;
  *pwIndex++ = wFirst + 4u;
  *pwIndex++ = wFirst + 5u;
  *pwIndex++ = wFirst + 5u;
  *pwIndex++ = wFirst + 4u;
  *pwIndex++ = wFirst + 6u;
  *pwIndex++ = wFirst + 5u;
  *pwIndex++ = wFirst + 6u;
  *pwIndex++ = wFirst + 7u;
  return wFirst;
}

// Puts the eight corners of a panel with cut corners around prc.
// FUNCTION: AOA_2_8_0 0x52B620
// ?SetFramePosition@CGfxList@@QAEXHPBUSRect@@MMM@Z
void CGfxList::SetFramePosition(int iVertex, const SRect* prc, float fBevel,
                                float fZ, float fRhw) {
#line 695
  AOA_ASSERT(m_uFlags & D3DFVF_XYZRHW);
  unsigned int uSkip = m_uStride - 1u;
  float* pfPos = (float*)&m_cDataArray[m_uStride * iVertex];
  float* pfZ = pfPos + 2;
  // a mistake of the original: it counts the indices, not the corners, and
  // writes behind the frame
  for (int i = 0; i < FRAME_INDICES; i++) {
    *pfZ++ = fZ;
    *pfZ = fRhw;
    pfZ += uSkip;
  }
  float fLeft = prc->left - 0.5f;
  float fTop = prc->top - 0.5f;
  float fRight = prc->right + 0.5f;
  float fBottom = prc->bottom + 0.5f;
  *pfPos++ = fLeft + fBevel;
  *pfPos = fTop;
  pfPos += uSkip;
  *pfPos++ = fRight - fBevel;
  *pfPos = fTop;
  pfPos += uSkip;
  *pfPos++ = fRight;
  *pfPos = fTop + fBevel;
  pfPos += uSkip;
  *pfPos++ = fLeft;
  *pfPos = fTop + fBevel;
  pfPos += uSkip;
  *pfPos++ = fRight;
  *pfPos = fBottom - fBevel;
  pfPos += uSkip;
  *pfPos++ = fLeft;
  *pfPos = fBottom - fBevel;
  pfPos += uSkip;
  *pfPos++ = fRight - fBevel;
  *pfPos = fBottom;
  pfPos += uSkip;
  *pfPos++ = fLeft + fBevel;
  *pfPos = fBottom;
}

// The next two are not in the exe, as nothing calls them. Written after 2.7.1
// (docs/guesses.md); the names are ours. Here they show by the assert of
// SetVertex, which stands in front of the texts of AddGrid.

// a square grid of lines around 0, 0 in the plane of the screen, with iLines
// lines between its borders, fStep apart
WORD CGfxListUncalled::AddLineGrid(float fStep, int iLines) {
  unsigned int uCells = iLines + 1;
  unsigned int uPoints = iLines + 2;
  unsigned int uIndices = uCells * uPoints * 2u * INDICES_PER_LINE;
#line 780
  AOA_ASSERT(m_uStride);
  WORD wFirst = m_cDataArray.Add(m_uStride * uPoints * uPoints, NULL);
  wFirst = wFirst / (int)m_uStride;
  SetColor(wFirst, uPoints * uPoints, LINE_GRID_COLOR);

  float fHalf = (float)uCells * fStep * 0.5f;
  int iVertex = wFirst;
  float fY = fHalf;
  unsigned int uRow, i;
  for (uRow = 0u; uRow < uPoints; uRow++) {
    float fX = -fHalf;
    for (i = 0u; i < uPoints; i++) {
      SetVertex(iVertex + i, fX, fY, 0);
      fX += fStep;
    }
    fY -= fStep;
    iVertex += uPoints;
  }

  int iIndex = m_cIndices.Add(uIndices, NULL);
  unsigned int uEnds = uCells * INDICES_PER_LINE;
  for (uRow = 0u; uRow < uPoints; uRow++) {
    for (i = 0u; i < uEnds; i++)
      m_cIndices[iIndex + uRow * uEnds + i] =
          uRow * uPoints + (i >> 1) + (i & 1u);
  }
  iIndex += uIndices >> 1;
  for (uRow = 0u; uRow < uPoints; uRow++) {
    for (i = 0u; i < uEnds; i++)
      m_cIndices[iIndex + uRow * uEnds + i] =
          ((i >> 1) + (i & 1u)) * uPoints + uRow;
  }
  return wFirst;
}

// a square floor around 0, 0 in the plane of x and z; every other vertex of
// every other row gets another color
WORD CGfxListUncalled::AddFloorGrid(float fStep, int iLines) {
  unsigned int uCells = iLines + 1;
  unsigned int uPoints = iLines + 2;
#line 850
  AOA_ASSERT(m_uStride);
  WORD wFirst = m_cDataArray.Add(m_uStride * uPoints * uPoints, NULL);
  wFirst = wFirst / (int)m_uStride;
  SetColor(wFirst, uPoints * uPoints, FLOOR_GRID_COLOR);

  float fHalf = (float)uCells * fStep * 0.5f;
  int iVertex = wFirst;
  float fZ = fHalf;
  unsigned int uRow;
  for (uRow = 0u; uRow < uPoints; uRow++) {
    float fX = -fHalf;
    for (unsigned int i = 0u; i < uPoints; i++) {
      SetVertex(iVertex + i, fX, 0, fZ);
      fX += fStep;
    }
    fZ -= fStep;
    iVertex += uPoints;
  }

  int iIndex = m_cIndices.Add(
      (uPoints * INDICES_PER_RECT - INDICES_PER_RECT) * uCells, NULL);
  for (uRow = 0u; uRow < uCells; uRow++) {
    WORD wRow = uRow * uPoints;
    for (WORD wVertex = wRow; wVertex < wRow - 1 + uPoints; wVertex++) {
      m_cIndices[iIndex++] = wVertex;
      m_cIndices[iIndex++] = wVertex + 1;
      m_cIndices[iIndex++] = wVertex + uPoints + 1;
      m_cIndices[iIndex++] = wVertex;
      m_cIndices[iIndex++] = wVertex + uPoints + 1;
      m_cIndices[iIndex++] = wVertex + uPoints;
      if (wVertex % 2 && uRow % 2) SetVertexColor(wVertex, FLOOR_SPOT_COLOR);
    }
  }
  return wFirst;
}

#if AOA_VERSION >= AOA_2_9_2
// The same grid of lines as above, but in the plane of x and z.
// FUNCTION: AOA_2_9_2 0x561470
// ?AddLineGrid@CGfxList@@QAEGMI@Z
WORD CGfxList::AddLineGrid(float fStep, unsigned int uLines) {
  unsigned int uPoints = uLines + 2u;
  unsigned int uCells = uLines + 1u;
  unsigned int uVertices = uPoints * uPoints;
  unsigned int uIndices = uCells * uPoints * 2u * INDICES_PER_LINE;
  WORD wFirst = m_cDataArray.Add(m_uStride * uVertices, NULL);
  int iFirst = wFirst;
  iFirst /= (int)m_uStride;
  SetColor(iFirst, uVertices, FLOOR_GRID_COLOR);

  float fHalf = (float)uCells * fStep * 0.5f;
  float fZ = fHalf;
  unsigned int uRow, i;
  for (uRow = 0u; uRow < uPoints; uRow++) {
    int iRowFirst = iFirst + uRow * uPoints;
    float fX = -fHalf;
    for (i = 0u; i < uPoints; i++) {
      SetVertex(iRowFirst + i, fX, 0, fZ);
      fX += fStep;
    }
    fZ -= fStep;
  }

  // the lines along x, then the ones along z
  int iIndex = m_cIndices.Add(uIndices, NULL);
  unsigned int uEnds = uCells * INDICES_PER_LINE;
  for (uRow = 0u; uRow < uPoints; uRow++) {
    for (i = 0u; i < uEnds; i++)
      m_cIndices.GetList()[iIndex + uRow * uEnds + i] =
          uRow * uPoints + (i >> 1) + (i & 1u);
  }
  iIndex += uIndices >> 1;
  for (uRow = 0u; uRow < uPoints; uRow++) {
    for (i = 0u; i < uEnds; i++)
      m_cIndices.GetList()[iIndex + uRow * uEnds + i] =
          ((i >> 1) + (i & 1u)) * uPoints + uRow;
  }
  return iFirst;
}
#endif

#if AOA_VERSION >= AOA_2_9_2
inline DWORD MakeARGB(BYTE ucRed, BYTE ucGreen, BYTE ucBlue, BYTE ucAlpha) {
  SGfxColor sColor;
  sColor.Set(ucRed, ucGreen, ucBlue, ucAlpha);
  return sColor.GetARGB();
}
#endif

// a rectangle of cSegments quads around rvCenter, wound so that the
// diagonals make a star
// FUNCTION: AOA_2_8_0 0x52B740
// ?AddGrid@CGfxList@@QAEGABVCVector@@00ABUSFVFUV@@ABUSDxTexSize@@@Z
WORD CGfxList::AddGrid(const CVector& rvCenter, const CVector& rvRight,
                       const CVector& rvUp, const SFVFUV& rsSize,
                       const SDxTexSize& cSegments) {
#line 891
  AOA_ASSERT(cSegments.lx >= 1 && cSegments.ly >= 1);
  // both versions do the same, worded differently
#if AOA_VERSION >= AOA_2_9_2
  int iVertexRows = cSegments.ly + 1;
  unsigned int uVertices = iVertexRows * (cSegments.lx + 1);
#else
  int iVertices = (cSegments.ly + 1) * (cSegments.lx + 1);
#endif
#line 896
  AOA_ASSERT(m_uStride);
#if AOA_VERSION >= AOA_2_9_2
  unsigned int uAdded = uVertices * m_uStride;
  WORD wFirst = m_cDataArray.Add(uAdded, NULL);
  int iFirst = wFirst;
  iFirst /= (int)m_uStride;
#else
  CVarArray<DWORD>& rcData = m_cDataArray;
  WORD wFirst = rcData.Add(m_uStride * iVertices, NULL);
  int iFirst = wFirst / (int)m_uStride;
#endif
#if AOA_VERSION >= AOA_2_9_2
  SetColor(iFirst, uVertices, NEW_GRID_COLOR);
#else
  DWORD dwColor = NEW_GRID_COLOR;
  SetColor(iFirst, iVertices, dwColor);
#endif

  // the upper left corner, and the steps to the next vertex
  SFVFUV sPart = rsSize;
  // both versions do the same, worded differently
#if AOA_VERSION >= AOA_2_9_2
  float fHalfU = sPart.u * 0.5f;
  sPart.u = fHalfU;
  float fHalfV = sPart.v * 0.5f;
  sPart.v = fHalfV;
#else
  sPart.u = (sPart.u * 0.5f);
  sPart.v = sPart.v * 0.5f;
#endif
  CVector vRow = -rvRight * sPart.u + rvUp * sPart.v + rvCenter;
  float fStepU = rsSize.u / cSegments.lx;
  sPart.u = fStepU;
  sPart.v = rsSize.v / cSegments.ly;
  CVector vStepX = rvRight * sPart.u;
  CVector vStepY = -rvUp * sPart.v;

  // the vertices, row by row
  unsigned int uColumns = cSegments.lx + 1;
  int uStride = m_uStride;
  // both versions do the same, worded differently
#if AOA_VERSION >= AOA_2_9_2
  unsigned int uFirstValue = m_uStride * iFirst;
  float* pfRow = &m_cDataArray[uFirstValue];
#else
  DWORD* pdwRow = (DWORD*)&rcData[iFirst * uStride];
  float* pfRow = (float*)pdwRow;
#endif
  int uRow = m_uStride * uColumns;
  int iRow = 0;
  for (iRow = 0; iRow <= cSegments.ly; iRow++) {
    int iRowStart = iRow * uRow;
    float* pfPos = &pfRow[iRowStart];
    float fRow = (float)iRow;
    CVector vPos = vRow + vStepY * fRow;
    for (unsigned int i = 0u; i < uColumns; i++) {
      CVector* pvPos = (CVector*)pfPos;
      *pvPos = vPos;
      pfPos += uStride;
      vPos.x = vPos.x + vStepX.x;
      vPos.y = vStepX.y + vPos.y;
      vPos.z = vStepX.z + vPos.z;
    }
  }

  // two triangles for each square; the way they are cut changes in the middle,
  // so that the grid is the same in all four quarters
  int iColumns = cSegments.lx + 1;
  const int& riRows = cSegments.ly + 1;
  int iBands = riRows - 1;
  // both versions do the same, worded differently
#if AOA_VERSION >= AOA_2_9_2
  int iBandIndices = (iColumns - 1) * INDICES_PER_RECT;
  int iIndices = iBandIndices * iBands;
#else
  int iIndices = (iColumns * INDICES_PER_RECT - INDICES_PER_RECT) * iBands;
#endif
  int iIndex = m_cIndices.Add(iIndices, NULL);
  // both versions do the same, worded differently
#if AOA_VERSION >= AOA_2_9_2
  for (iRow = 0; iRow < riRows - 1; iRow++) {
#else
  for (iRow = 0; iRow < iBands; iRow++) {
#endif
    int iMiddle = cSegments.ly >> 1;
    bool bFlip = iRow > iMiddle;
    WORD wRow = iColumns * iRow;
    for (short sVertex = wRow; sVertex < wRow - 1 + iColumns; sVertex++) {
      m_cIndices[iIndex++] = sVertex;
      m_cIndices[iIndex++] = sVertex + 1;
      int iColumn = sVertex - wRow;
      // both versions do the same, worded differently
#if AOA_VERSION >= AOA_2_9_2
      int iHalf = cSegments.lx >> 1;
      if (iColumn == iHalf) bFlip = bFlip == false;
#else
      if (iColumn == cSegments.lx >> 1) bFlip = bFlip == false;
#endif
      if (bFlip) {
        m_cIndices[iIndex++] = sVertex + iColumns + 1;
        m_cIndices[iIndex++] = sVertex;
        m_cIndices[iIndex++] = sVertex + iColumns + 1;
      } else {
        m_cIndices[iIndex++] = sVertex + iColumns;
        m_cIndices[iIndex++] = sVertex + 1;
        m_cIndices[iIndex++] = sVertex + iColumns + 1;
      }
      m_cIndices[iIndex++] = sVertex + iColumns;
    }
  }
  return iFirst;
}

// FUNCTION: AOA_2_8_0 0x52BDF0
// ?SetVertex@CGfxList@@QAEXHMMM@Z
void CGfxList::SetVertex(int iVertex, float fX, float fY, float fZ) {
#line 990
  AOA_ASSERT(m_cDataArray.GetCount() > 0);
  float* pfPos = (float*)&m_cDataArray[m_uStride * iVertex];
  pfPos[0] = fX;
  pfPos[1] = fY;
  pfPos[2] = fZ;
}

// FUNCTION: AOA_2_8_0 0x52BE50
// ?SetVertices@CGfxList@@QAEXHIPBVCVector@@@Z
void CGfxList::SetVertices(int iVertex, unsigned int uCount,
                           const CVector* pvPos) {
#line 1002
  AOA_ASSERT(m_cDataArray.GetCount() > 0);
  AOA_ASSERT(uCount <= GetVertexCount());
  DWORD* pdwPos = (DWORD*)&m_cDataArray[m_uStride * iVertex];
  for (unsigned int i = 0u; i < uCount; i++) {
    *(CVector*)pdwPos = *pvPos++;
    pdwPos += m_uStride;
  }
}

// FUNCTION: AOA_2_8_0 0x52BF00
// ?SetVertexRHW@CGfxList@@QAEXHMMMM@Z
void CGfxList::SetVertexRHW(int iVertex, float fX, float fY, float fZ,
                            float fRhw) {
#line 1016
  AOA_ASSERT(m_cDataArray.GetCount() > 0);
  float* pfPos = (float*)&m_cDataArray[m_uStride * iVertex];
  pfPos[0] = fX;
  pfPos[1] = fY;
  pfPos[2] = fZ;
  pfPos[3] = fRhw;
}

// FUNCTION: AOA_2_8_0 0x52BF60
// ?SetPosition@CGfxList@@QAEXHPBUSRect@@MM@Z
void CGfxList::SetPosition(int iVertex, const SRect* prc, float fZ,
                           float fRhw) {
#line 1029
  AOA_ASSERT(m_cDataArray.GetCount() > 0);
  float* pfPos = (float*)&m_cDataArray[m_uStride * iVertex];
  unsigned int uSkip = m_uStride - POSITION_FLOATS;
  float fLeft = prc->left - 0.5f;
  float fRight = prc->right + 0.5f;
  float fTop = prc->top - 0.5f;
  float fBottom = prc->bottom + 0.5f;
  *pfPos++ = fLeft;
  *pfPos++ = fTop;
  *pfPos++ = fZ;
  *pfPos = fRhw;
  pfPos += uSkip;
  *pfPos++ = fRight;
  *pfPos++ = fTop;
  *pfPos++ = fZ;
  *pfPos = fRhw;
  pfPos += uSkip;
  *pfPos++ = fRight;
  *pfPos++ = fBottom;
  *pfPos++ = fZ;
  *pfPos = fRhw;
  pfPos += uSkip;
  *pfPos++ = fLeft;
  *pfPos++ = fBottom;
  *pfPos++ = fZ;
  *pfPos = fRhw;
}

// where a vertex has its place in the picture of a stage
#if AOA_VERSION >= AOA_2_9_2
#define TEX_COORD_INDEX(iVertex, iStage) \
  (m_uStride * (iVertex) + m_cTexCoordSets[iStage].m_uIndex)
#else
#define TEX_COORD_INDEX(iVertex, iStage) \
  (m_uStride * (iVertex) + m_uTex1Index + (iStage) * TEX_COORD_BYTES)
#endif

// FUNCTION: AOA_2_8_0 0x52C050
// ?SetTexRect@CGfxList@@QAEXHHPBUSRect@@MM@Z
void CGfxList::SetTexRect(int iVertex, int iStage, const SRect* prc,
                          float fWidth, float fHeight) {
#line 1064
  AOA_ASSERT(m_cDataArray.GetCount() > 0);
  AOA_ASSERT(m_uVertexUVCount > 0);
  float fLeft = prc->left / fWidth;
  float fRight = (prc->right + 1.0f) / fWidth;
  float fTop = prc->top / fHeight;
  float fBottom = (prc->bottom + 1.0f) / fHeight;
  float* pfUV = (float*)&m_cDataArray[TEX_COORD_INDEX(iVertex, iStage)];
  unsigned int uSkip = m_uStride - 1u;
  *pfUV++ = fLeft;
  *pfUV = fTop;
  pfUV += uSkip;
  *pfUV++ = fRight;
  *pfUV = fTop;
  pfUV += uSkip;
  *pfUV++ = fRight;
  *pfUV = fBottom;
  pfUV += uSkip;
  *pfUV++ = fLeft;
  *pfUV = fBottom;
}

// FUNCTION: AOA_2_8_0 0x52C140
// ?SetTexCoords@CGfxList@@QAEXHHPBM0@Z
void CGfxList::SetTexCoords(int iVertex, int iStage, const float* pfMin,
                            const float* pfMax) {
#line 1092
  AOA_ASSERT(m_cDataArray.GetCount() > 0);
  AOA_ASSERT(m_uVertexUVCount > 0);
  float fLeft = pfMin[0];
  float fTop = pfMin[1];
  float fRight = pfMax[0];
  float fBottom = pfMax[1];
  float* pfUV = (float*)&m_cDataArray[TEX_COORD_INDEX(iVertex, iStage)];
  unsigned int uSkip = m_uStride - 1u;
  *pfUV++ = fLeft;
  *pfUV = fTop;
  pfUV += uSkip;
  *pfUV++ = fRight;
  *pfUV = fTop;
  pfUV += uSkip;
  *pfUV++ = fRight;
  *pfUV = fBottom;
  pfUV += uSkip;
  *pfUV++ = fLeft;
  *pfUV = fBottom;
}

// Not in the exe, as nothing calls it. Written after 2.7.1 (docs/guesses.md);
// the name is ours. Here it shows by "GetStride() > 0" between the texts of the
// functions around it.
void CGfxListUncalled::ShiftTexture(float fU, float fV) {
#line 1138
  AOA_ASSERT(GetVertexCount() > 0);
#line 1118
  AOA_ASSERT(GetStride() > 0);
  if (HasTex()) {
    float* pfUV = GetUV(0u);
    int iCount = GetVertexCount();
    for (int i = 0; i < iCount; i++) {
      pfUV[0] += fU;
      pfUV[1] += fV;
      pfUV += m_uStride;
    }
  }
}

// FUNCTION: AOA_2_8_0 0x52C220
// ?SetVertexColor@CGfxList@@QAEXHK@Z
void CGfxList::SetVertexColor(int iVertex, DWORD dwColor) {
#line 1152
  AOA_ASSERT(m_uFlags & D3DFVF_DIFFUSE);
#line 1155
  AOA_ASSERT(m_cDataArray.GetCount() > 0);
  if (!(m_uFlags & D3DFVF_DIFFUSE)) return;
  *(DWORD*)&m_cDataArray[m_uStride * iVertex + m_uDiffuseIndex] = dwColor;
}

// FUNCTION: AOA_2_8_0 0x52C2A0
// ?SetColor@CGfxList@@QAEXHHK@Z
void CGfxList::SetColor(int iVertex, int iCount, DWORD dwColor) {
#if AOA_VERSION >= AOA_2_9_2
  if (!(m_uFlags & D3DFVF_DIFFUSE)) return;
#else
#line 1167
  AOA_ASSERT(m_uFlags & D3DFVF_DIFFUSE);
#endif
#line 1170
  AOA_ASSERT(m_cDataArray.GetCount() > 0);
  DWORD* pdwColor =
      (DWORD*)&m_cDataArray[m_uStride * iVertex + m_uDiffuseIndex];
  for (int i = 0; i < iCount; i++) {
    *pdwColor = dwColor;
    pdwColor += m_uStride;
  }
}

// FUNCTION: AOA_2_8_0 0x52C340
// ?SetAllColors@CGfxList@@QAEXABUSGfxColor@@@Z
void CGfxList::SetAllColors(const SGfxColor& rsColor) {
#if AOA_VERSION >= AOA_2_9_2
  if (!(m_uFlags & D3DFVF_DIFFUSE)) return;
#else
#line 1186
  AOA_ASSERT(m_uFlags & D3DFVF_DIFFUSE);
#endif
  int iCount = GetVertexCount();
  SetColor(0, iCount, rsColor.GetARGB());
}

// FUNCTION: AOA_2_8_0 0x52C3C0
// ?SetVertexUV@CGfxList@@QAEXHIMM@Z
void CGfxList::SetVertexUV(int iVertex, unsigned int uIndex, float fU,
                           float fV) {
#line 1220
  AOA_ASSERT(uIndex < m_uVertexUVCount);
  AOA_ASSERT(m_cDataArray.GetCount() > 0);
#line 1223
  AOA_ASSERT(m_uTex1Index);
#if AOA_VERSION >= AOA_2_9_2
  float* pfUV = (float*)&m_cDataArray[m_uStride * iVertex +
                                      m_cTexCoordSets[uIndex].m_uIndex];
#else
  float* pfUV =
      (float*)&m_cDataArray[m_uTex1Index + m_uStride * iVertex + uIndex * 2u];
#endif
  *pfUV++ = fU;
  *pfUV = fV;
}

// FUNCTION: AOA_2_8_0 0x52C480
// ?AddToBox@CGfxList@@QAEXPAVCGfxBox@@@Z
void CGfxList::AddToBox(CGfxBox* pcBox) {
#line 1235
  AOA_ASSERT(pcBox);
  DWORD* pdwPos = (DWORD*)m_cDataArray.GetList();
  for (unsigned int i = 0u; i < GetVertexCount(); i++) {
    pcBox->AddPoint((D3DVECTOR*)pdwPos);
    pdwPos += m_uStride;
  }
}

// FUNCTION: AOA_2_8_0 0x52C4F0
// ?MakeCenters@CGfxList@@QAEXXZ
void CGfxList::MakeCenters() {
  unsigned int uIndices = m_cIndices.GetCount();
  if (uIndices == 0u) return;
  m_cCenters.SetSize(uIndices / TRIANGLE_CORNERS);
  WORD* pwIndex = m_cIndices.GetList();
  WORD* pwLast = pwIndex + m_cIndices.GetCount() - 1u;
  DWORD* pdwData = (DWORD*)m_cDataArray.GetList();
  unsigned int uStride = m_uStride;
  CVector* pvCenter = m_cCenters.GetList();
  while (pwIndex <= pwLast) {
    *pvCenter = *(CVector*)(pdwData + *pwIndex++ * uStride);
    *pvCenter += *(CVector*)(pdwData + *pwIndex++ * uStride);
    *pvCenter += *(CVector*)(pdwData + *pwIndex++ * uStride);
    *pvCenter *= CENTER_PART;
    pvCenter++;
  }
}

// FUNCTION: AOA_2_8_0 0x52C5F0
// ?Draw@CGfxList@@QAEXPAUIDirect3DDevice7@@K@Z
void CGfxList::Draw(IDirect3DDevice7* piDevice, DWORD dwFlags) {
  int iVertices = GetVertexCount();
  if (iVertices == 0) return;
  if (dwFlags == -1) dwFlags = 0u;
  HRESULT hr;
  if (m_cIndices.GetCount() != 0u) {
    hr = piDevice->DrawIndexedPrimitive(
        m_ePrimType, m_uFlags, m_cDataArray.m_pacList, iVertices,
        m_cIndices.m_pacList, m_cIndices.m_uCount, dwFlags);
    g_dwFrameTriangles += m_cIndices.GetCount() / TRIANGLE_CORNERS;
  } else {
    hr = piDevice->DrawPrimitive(m_ePrimType, m_uFlags, m_cDataArray.m_pacList,
                                 iVertices, dwFlags);
    g_dwFrameTriangles += iVertices / TRIANGLE_CORNERS;
  }
  g_dwFrameVertices += iVertices;
  if (hr != D3D_OK)
#line LINE_IN(1304, 1304, 1362)
    DxReportError(hr, "(Error) FVF DrawPrimitive failed.", __FILE__, __LINE__);
}

// FUNCTION: AOA_2_8_0 0x52C6C0
// ?DrawCount@CGfxList@@QAEXPAUIDirect3DDevice7@@HHK@Z
void CGfxList::DrawCount(IDirect3DDevice7* piDevice, int iVertices,
                         int iIndices, DWORD dwFlags) {
  if (iVertices < 0 || iVertices > (int)GetVertexCount())
    iVertices = GetVertexCount();
  if (iVertices == 0) return;
  if (iIndices < 0 || iIndices > (int)m_cIndices.GetCount())
    iIndices = m_cIndices.GetCount();
  if (dwFlags == -1) dwFlags = 0u;
  HRESULT hr;
  if (iIndices != 0) {
    hr = piDevice->DrawIndexedPrimitive(
        m_ePrimType, m_uFlags, m_cDataArray.m_pacList, iVertices,
        m_cIndices.m_pacList, iIndices, dwFlags);
    g_dwFrameTriangles += iIndices / TRIANGLE_CORNERS;
  } else {
    hr = piDevice->DrawPrimitive(m_ePrimType, m_uFlags, m_cDataArray.m_pacList,
                                 iVertices, dwFlags);
    g_dwFrameTriangles += iVertices / TRIANGLE_CORNERS;
  }
  g_dwFrameVertices += iVertices;
  if (hr != D3D_OK)
#line LINE_IN(1345, 1345, 1403)
    DxReportError(hr, "(Error) FVF DrawPrimitive failed.", __FILE__, __LINE__);
}
// TEMPLATE: AOA_2_8_0 0x502C70
// ?Add@?$CVarArray@G@@QAEIIPBG@Z

// only in 2.9.2 at a place of their own
// TEMPLATE: AOA_2_9_2 0x5623E0
// ?Add@?$CVarArray@USTexCoordSet@@@@QAEIIPBUSTexCoordSet@@@Z
