// Finds the edges that two faces of a mesh share (the exe has no name for this
// file).
#pragma hdrstop  // nothing was precompiled here (docs/pch.md)
#include "FaceInfo.hpp"
#if AOA_VERSION >= AOA_2_9_2
#include <new>  // its operator delete can't throw
#endif
#include <stdio.h>
#include <stdlib.h>
#include "AoAAssert.hpp"
#include "Random.hpp"
#include "Str.hpp"
#include "WinTypes.hpp"

// Its initializer is the inlined constructor.
// SYNTHETIC: AOA_2_8_0 0x503000
// $E
// SYNTHETIC: AOA_2_9_2 0x54F750
// $E
// GLOBAL: AOA_2_8_0 0x5E42F0
static CRandomGen s_cRandom(0);  // not used

// Small steps of the functions below.
static inline WORD GetIndex(const SMeshFace& rsFace, int iCorner) {
  return rsFace.m_awVertex[iCorner];
}
// whether a corner is the one in question
static inline bool IsCorner(int iCorner, int iWhich) {
  return iCorner == iWhich;
}
// whether all edges of a face are shared, by way of its list of flags
static inline bool AreAllShared(const SFaceEdges& rsEdges) {
#if AOA_VERSION >= AOA_2_9_2
  const bool* pbShared = rsEdges.m_abShared;
  return (pbShared[SFaceEdges::ceEdge01] & pbShared[SFaceEdges::ceEdge02] &
          pbShared[SFaceEdges::ceEdge12]) != 0;
#else
  return rsEdges.IsAllShared();
#endif
}
// whether two points are at most fDistance apart
static inline bool IsNear(const CVector& rvA, const CVector& rvB,
                          float fDistance) {
  return rvA.GetDistance(rvB) <= fDistance;
}
// lets all faces that use vertex uOld use vertex uNew
static inline void ReplaceVertex(CVarArray<SMeshFace>& rcFaces, uint32 uOld,
                                 uint32 uNew) {
  for (uint32 i = 0u; i < rcFaces.m_uCount; i++) {
    SMeshFace& rsFace = rcFaces.m_pacList[i];
    for (int n = 0; n < MESH_FACE_CORNERS; n++)
      if (rsFace.m_awVertex[n] == uOld) rsFace.m_awVertex[n] = (WORD)uNew;
  }
}

// 2.9.2 expands it here, and calls the one in ExplosionHdlr.cpp from there
#if AOA_VERSION < AOA_2_9_2
// FUNCTION: AOA_2_8_0 0x503230
// ?FindCorner@SMeshFace@@QBEHH@Z
#else
inline
#endif
int SMeshFace::FindCorner(int iVertex) const {
  if (GetIndex(*this, 0) == iVertex) return 0;
  if (GetIndex(*this, 1) == iVertex) return 1;
  return GetIndex(*this, 2) == iVertex ? 2 : FACE_NO_CORNER;
}

// TEMPLATE: AOA_2_8_0 0x503830
// ?Assign@?$CVarArray@USMeshVertex@@@@QAEXIPBUSMeshVertex@@@Z
// TEMPLATE: AOA_2_8_0 0x503870
// ?Assign@?$CVarArray@USMeshFace@@@@QAEXIPBUSMeshFace@@@Z

// TEMPLATE: AOA_2_8_0 0x5038B0
// ?Remove@?$CVarArray@USFaceEdges@@@@QAEXJJ@Z
// TEMPLATE: AOA_2_8_0 0x5039A0
// ?Add@?$CVarArray@USFaceEdges@@@@QAEIIPBUSFaceEdges@@@Z

// Merges vertices that lie within fDistance of each other in a copy of the
// mesh, then marks for each face the edges that another face has too.
// FUNCTION: AOA_2_8_0 0x503270
// ?FindSharedEdges@@YAXAAV?$CVarArray@USFaceEdges@@@@ABV?$CVarArray@USMeshVertex@@@@ABV?$CVarArray@USMeshFace@@@@M@Z
void FindSharedEdges(CVarArray<SFaceEdges>& rcEdges,
                     const CVarArray<SMeshVertex>& rcVertices,
                     const CVarArray<SMeshFace>& rcFaces, float fDistance) {
  CVarArray<SMeshVertex> cVertices(rcVertices);
  CVarArray<SMeshFace> cFaces(rcFaces);
  CVarArray<BYTE> cUsed(true);
  cUsed.SetSize(cVertices.m_uCount);
  cUsed.SetBytes();
  CVarArray<SMeshVertex> cMerged(true);

  // vertices at the same place count as one
  uint32 uVertices = cVertices.m_uCount;
  for (uint32 i = 0u; i < uVertices; i++) {
    if (cUsed[i]) continue;
    uint32 uNew = cMerged.Add(cVertices[i]);
    for (uint32 j = i + 1u; j < uVertices; j++) {
      if (cUsed[j]) continue;
#if AOA_VERSION >= AOA_2_9_2
      if (Distance(cVertices[j].m_vPos, cMerged[uNew].m_vPos) <= fDistance) {
#else
      if (IsNear(cVertices[j].m_vPos, cMerged[uNew].m_vPos, fDistance)) {
#endif
        cUsed[j] = true;
        ReplaceVertex(cFaces, j, uNew);
      }
    }
  }

  // then compare the edges of each two triangles
  uint32 uFaces = cFaces.m_uCount;
  rcEdges.SetSize(uFaces);
  rcEdges.Fill(0u);
  for (uint32 uFace = 0u; uFace < uFaces; uFace++) {
#if AOA_VERSION >= AOA_2_9_2
    const SMeshFace& rsOwn = cFaces.GetList()[uFace];
    int iA = GetIndex(rsOwn, 0);
    int iB = GetIndex(rsOwn, 1);
    int iC = GetIndex(rsOwn, 2);
#else
    int iA = GetIndex(cFaces.GetList()[uFace], 0);
    int iB = GetIndex(cFaces.GetList()[uFace], 1);
    int iC = GetIndex(cFaces.GetList()[uFace], 2);
#endif
    SFaceEdges& rsEdges = rcEdges.m_pacList[uFace];
    if (AreAllShared(rsEdges)) continue;
    for (uint32 uOther = uFace + 1u; uOther < uFaces; uOther++) {
      const SMeshFace* psFace = &cFaces.m_pacList[uOther];
      const SMeshFace& rsFace = *psFace;
      SFaceEdges& rsOther = rcEdges.m_pacList[uOther];
      if (AreAllShared(rsOther)) continue;
      int iCornerA = rsFace.FindCorner(iA);
      int iCornerB = rsFace.FindCorner(iB);
      int iCornerC = rsFace.FindCorner(iC);

      if (iCornerA != FACE_NO_CORNER) {
        if (iCornerB != FACE_NO_CORNER)
          rsEdges.m_abShared[SFaceEdges::ceEdge01] = true;
        else if (iCornerC != FACE_NO_CORNER)
          rsEdges.m_abShared[SFaceEdges::ceEdge02] = true;
      } else {
        if (iCornerB != FACE_NO_CORNER && iCornerC != FACE_NO_CORNER)
          rsEdges.m_abShared[SFaceEdges::ceEdge12] = true;
      }

      if (iCornerA != FACE_NO_CORNER) {
        if (IsCorner(iCornerA, 0)) {
          if (IsCorner(iCornerB, 1) || IsCorner(iCornerC, 1))
            rsOther.m_abShared[SFaceEdges::ceEdge01] = true;
          if (IsCorner(iCornerB, 2) || IsCorner(iCornerC, 2))
            rsOther.m_abShared[SFaceEdges::ceEdge02] = true;
        } else if (IsCorner(iCornerA, 1)) {
          if (IsCorner(iCornerB, 0) || IsCorner(iCornerC, 0))
            rsOther.m_abShared[SFaceEdges::ceEdge01] = true;
          if (IsCorner(iCornerB, 2) || IsCorner(iCornerC, 2))
            rsOther.m_abShared[SFaceEdges::ceEdge12] = true;
        } else if (IsCorner(iCornerA, 2)) {
          if (IsCorner(iCornerB, 0) || IsCorner(iCornerC, 0))
            rsOther.m_abShared[SFaceEdges::ceEdge02] = true;
          if (IsCorner(iCornerB, 1) || IsCorner(iCornerC, 1))
            rsOther.m_abShared[SFaceEdges::ceEdge12] = true;
        }
      } else {
        if (IsCorner(iCornerB, 0)) {
          if (IsCorner(iCornerC, 1))
            rsOther.m_abShared[SFaceEdges::ceEdge01] = true;
          else if (IsCorner(iCornerC, 2))
            rsOther.m_abShared[SFaceEdges::ceEdge02] = true;
        } else if (IsCorner(iCornerB, 1)) {
          if (IsCorner(iCornerC, 0))
            rsOther.m_abShared[SFaceEdges::ceEdge01] = true;
          else if (IsCorner(iCornerC, 2))
            rsOther.m_abShared[SFaceEdges::ceEdge12] = true;
        } else if (IsCorner(iCornerB, 2)) {
          if (IsCorner(iCornerC, 0))
            rsOther.m_abShared[SFaceEdges::ceEdge02] = true;
          else if (IsCorner(iCornerC, 1))
            rsOther.m_abShared[SFaceEdges::ceEdge12] = true;
        }
      }
    }
  }
}

#define OLD_PIECE_WIDTH 22.0f
#define OLD_PIECE_HEIGHT 18.0f

// GUESS: not in the exe, the linker dropped it. Known from: "pcNewFace", the
// assert of a face's SetVertex and the numbers -18, 18 and 22 stand between
// those of GfxMesh.cpp and GfxObj.cpp, all as in CExplosionHdlr::Break. Made
// up: the rest; Break has the same three numbers as the size of a piece.
void AddPieceFace(CVarArray<SMeshFace>& rcFaces, const CVector& rvMiddle) {
  if (rvMiddle.x > OLD_PIECE_WIDTH || rvMiddle.y > OLD_PIECE_HEIGHT ||
      rvMiddle.y < -OLD_PIECE_HEIGHT)
    return;
  SMeshFace* pcNewFace = &rcFaces[rcFaces.Add(1u, NULL)];
#line 166
  AOA_ASSERT(pcNewFace);
  for (unsigned int i = 0u; i < MESH_FACE_CORNERS; i++)
    pcNewFace->SetVertex(i, (WORD)i);
}

// In 2.9.2 the exe has the copy of this file:
// FUNCTION: AOA_2_9_2 0x54FEE0
// ?GetDistance@CVector@@QBEMABV1@@Z
