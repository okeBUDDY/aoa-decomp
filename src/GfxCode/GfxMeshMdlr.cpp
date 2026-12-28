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
      // both versions do the same, worded differently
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
    // both versions do the same, worded differently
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

#if AOA_VERSION < AOA_2_9_2
// The function below needs objects; the ones above were compiled without them.
#include "GfxObj.hpp"

CGfxMesh* AddNamedMesh(CGfxObj* pcObj, const char* szName);  // GfxObj.cpp

#define SEGMENT_WIDTH 22.0f  // half of it, across the way it flies
#define SEGMENT_HEIGHT 18.0f
#define SEGMENT_THICKNESS 10.0f
#define SEGMENT_SPEED 300       // units a second
#define SEGMENT_SPEED_MORE 100  // up to so much more
#define MIN_SEGMENT_FACES 5u
#define MIN_AXIS_LEN 0.01f
#define SAME_CORNER_DIST 0.01f
#define SEGMENT_FRONT_COLOR 0xFFFFFFFFu  // white
#define SEGMENT_BACK_COLOR 0xFFFF0000u   // red
#define RANDOM_AXIS_PART ((float)g_pcRandom->RandRange(-100, 100))

static inline float GetDot(const CVector& a, const CVector& b) {
  return a.x * b.x + a.y * b.y + a.z * b.z;
}
// adds vertices of one color to a mesh
static inline void AddVertices(CGfxMesh* pcMesh,
                               const CVarArray<SMeshVertex>& rcVertices,
                               DWORD dwColor) {
  unsigned int i = pcMesh->m_cVertices.m_uCount;
  pcMesh->m_cVertices.Add(rcVertices.m_uCount, rcVertices.m_pacList);
  for (; i < pcMesh->m_cVertices.m_uCount; i++)
    pcMesh->m_cVertices.m_pacList[i].m_sColor = dwColor;
}

// Gives the corners of faces, three after three, their vertices. In 2.7.1 these
// lines stand in the function below. In 2.8.0 the text of SetVertex's assert
// comes in front of "pcNewFace", so they had moved by then; that they became a
// function is a guess.
void SetCorners(CVarArray<SMeshFace>& rcFaces,
                const CVarArray<DWORD>& rcIndices) {
  for (unsigned int i = 0u; i < rcIndices.m_uCount; i++)
    rcFaces.m_pacList[i / MESH_FACE_CORNERS].SetVertex(
        i % MESH_FACE_CORNERS, (WORD)rcIndices.m_pacList[i]);
}

// Not in the exe, the linker dropped it: nothing calls it. It is written after
// build 2.7.1, which still has it (0x57C6D0, 3,744 bytes). An older way than
// CExplosionHdlr::Break to blow an object up: the pieces become meshes of the
// object itself, "Segment 0" and so on, and the meshes they come from stay
// whole. The names are ours, and so is the type of the second argument, which
// is never used. In 2.7.1 a mesh has a list of its own for the colors.
void BreakIntoSegments(CGfxObj* pcObj, DWORD, const CVector& rvPos,
                       unsigned int uMaxSegments) {
  if (!g_pcRandom) return;
  unsigned int uSegments = 0u;
  unsigned int uTries = 0u;
  for (CGfxMeshNode* pcNode = pcObj->m_cMeshes.m_pcFirstNode; pcNode;
       pcNode = pcNode->m_pcNext) {
    CGfxMesh* pcMesh = pcNode->m_pcItem;
    CVarArray<SMeshVertex> cVertices(true);
    CVarArray<SMeshFace> cFaces(true);
    cFaces = pcMesh->m_cFaces;
    while (uSegments < uMaxSegments && uTries < uMaxSegments) {
      cVertices = pcMesh->m_cVertices;
      CStr cName;
      cName.Format("Segment %d", uSegments);
      CGfxMesh* pcSegment = AddNamedMesh(pcObj, cName.Str());
      pcSegment->CopyLook(*pcMesh);
      pcSegment->m_cName = cName;
      pcSegment->m_bTiled = true;
      pcSegment->m_bUnused = true;

      // the piece is what lies in a random beam from rvPos on
      CVector vDir(RANDOM_AXIS_PART, RANDOM_AXIS_PART, RANDOM_AXIS_PART);
      float fLen = vDir.GetLen();
      if (fLen < MIN_AXIS_LEN) {
        uTries++;
        continue;
      }
      vDir.DivideBy(fLen);
      CVector vUp(RANDOM_AXIS_PART, RANDOM_AXIS_PART, RANDOM_AXIS_PART);
      fLen = vUp.GetLen();
      if (fLen < MIN_AXIS_LEN) {
        uTries++;
        continue;
      }
      vUp.DivideBy(fLen);
      CVector vSide = vUp;
      vSide.CrossWith(vDir);
      vSide.NormalizeLen();
      vUp = vDir;
      vUp.CrossWith(vSide);
      vUp.NormalizeLen();
      pcSegment->m_cNode.m_vVelocity =
          vDir *
          (float)(g_pcRandom->RandRange(0, SEGMENT_SPEED_MORE) + SEGMENT_SPEED);

      CVarArray<SMeshFace> cNewFaces(true);
      cNewFaces.SetGrowBy(cFaces.m_uCount);
      CVarArray<DWORD> cIndices(true);
      cIndices.SetGrowBy(cFaces.m_uCount * MESH_FACE_CORNERS);
      float fDist =
          (float)g_pcRandom->RandRange(0, (unsigned int)pcMesh->m_fRadius >> 2);
      unsigned int i;
      for (i = 0u; i < cVertices.m_uCount; i++) {
        CVector vRel;
        vRel.SetDiff(cVertices.m_pacList[i].m_vPos, rvPos);
        if (GetDot(vRel, vDir) < fDist) continue;
        float fSide = GetDot(vRel, vSide);
        if (fSide > SEGMENT_WIDTH || fSide < -SEGMENT_WIDTH) continue;
        float fUp = GetDot(vRel, vUp);
        if (fUp > SEGMENT_HEIGHT || fUp < -SEGMENT_HEIGHT) continue;
        // its triangles move over to the piece
        unsigned int uCount = cFaces.m_uCount;
        int iFace = 0;
        for (unsigned int j = 0u; j < uCount; j++) {
          SMeshFace& rsFace = cFaces.m_pacList[iFace];
          if (rsFace.FindCorner(i) != FACE_NO_CORNER) {
            cNewFaces.Add(rsFace);
            for (unsigned int k = 0u; k < MESH_FACE_CORNERS; k++)
              cIndices.Add((DWORD)rsFace.GetVertex(k));
            cFaces.Remove(iFace, iFace);
          } else
            iFace++;
        }
      }
      unsigned int uNewFaces = cNewFaces.m_uCount;
      if (uNewFaces < MIN_SEGMENT_FACES || uNewFaces <= 0u) {
        uTries++;
        continue;
      }

      // only the vertices that the piece uses: each new one changes places
      // with the vertex that has its number
      CVarArray<SMeshVertex> cNewVertices(true);
      cNewVertices.SetGrowBy(uNewFaces * MESH_FACE_CORNERS);
      unsigned int n;
      for (n = 0u; n < cIndices.m_uCount; n++) {
        unsigned int uOld = cIndices.m_pacList[n];
        if (uOld == cNewVertices.m_uCount) {
          cNewVertices.Add(cVertices.m_pacList[uOld]);
        } else if (uOld > cNewVertices.m_uCount) {
          unsigned int uNew = cNewVertices.Add(cVertices.m_pacList[uOld]);
          for (unsigned int k = n; k < cIndices.m_uCount; k++) {
            if (cIndices.m_pacList[k] == uNew) {
              cVertices.m_pacList[uOld] = cVertices.m_pacList[uNew];
              cIndices.m_pacList[k] = uOld;
            } else if (cIndices.m_pacList[k] == uOld)
              cIndices.m_pacList[k] = uNew;
          }
        }
      }

      // its front
      unsigned int uNewVertices = cNewVertices.m_uCount;
      AddVertices(pcSegment, cNewVertices, SEGMENT_FRONT_COLOR);
      SetCorners(cNewFaces, cIndices);
      pcSegment->AddFaces((WORD)uNewFaces, cNewFaces.m_pacList);

      CVarArray<SFaceEdges> cEdges;
      FindSharedEdges(cEdges, pcSegment->m_cVertices, pcSegment->m_cFaces,
                      SAME_CORNER_DIST);

      // its back is the front turned over and moved by the thickness
      for (n = 0u; n < uNewFaces; n++) {
        cNewFaces.m_pacList[n].Shift(0, (short)uNewVertices);
        cNewFaces.m_pacList[n].Flip();
      }
      for (n = 0u; n < uNewVertices; n++) {
        CVector& rvVertex = cNewVertices.m_pacList[n].m_vPos;
        rvVertex.x -= vDir.x * SEGMENT_THICKNESS;
        rvVertex.y -= vDir.y * SEGMENT_THICKNESS;
        rvVertex.z -= vDir.z * SEGMENT_THICKNESS;
      }
      AddVertices(pcSegment, cNewVertices, SEGMENT_BACK_COLOR);
      pcSegment->AddFaces((WORD)uNewFaces, cNewFaces.m_pacList);

      // sides along the edges that no other triangle shares
      unsigned int uFaces = pcSegment->m_cFaces.m_uCount >> 1;
      WORD wBase = (WORD)((WORD)pcSegment->m_cVertices.m_uCount >> 1);
      for (i = 0u; i < uFaces; i++) {
        const SFaceEdges& rsEdges = cEdges.m_pacList[i];
        if (rsEdges.IsAllShared()) continue;
        if (!rsEdges.m_abShared[SFaceEdges::ceEdge01]) {
          SMeshFace* pcNewFace = pcSegment->AddFaces(2u, NULL);
#line 484
          AOA_ASSERT(pcNewFace);
          const SMeshFace* psFace = &pcSegment->m_cFaces.m_pacList[i];
          pcNewFace->m_awVertex[0] = psFace->m_awVertex[0];
          pcNewFace->m_awVertex[1] = psFace->m_awVertex[0] + wBase;
          pcNewFace->m_awVertex[2] = psFace->m_awVertex[1];
          pcNewFace++;
          pcNewFace->m_awVertex[0] = psFace->m_awVertex[0] + wBase;
          pcNewFace->m_awVertex[1] = psFace->m_awVertex[1] + wBase;
          pcNewFace->m_awVertex[2] = psFace->m_awVertex[1];
        }
        if (!rsEdges.m_abShared[SFaceEdges::ceEdge02]) {
          SMeshFace* pcNewFace = pcSegment->AddFaces(2u, NULL);
#line 498
          AOA_ASSERT(pcNewFace);
          const SMeshFace* psFace = &pcSegment->m_cFaces.m_pacList[i];
          pcNewFace->m_awVertex[0] = psFace->m_awVertex[0];
          pcNewFace->m_awVertex[1] = psFace->m_awVertex[2];
          pcNewFace->m_awVertex[2] = psFace->m_awVertex[0] + wBase;
          pcNewFace++;
          pcNewFace->m_awVertex[0] = psFace->m_awVertex[0] + wBase;
          pcNewFace->m_awVertex[1] = psFace->m_awVertex[2];
          pcNewFace->m_awVertex[2] = psFace->m_awVertex[2] + wBase;
        }
        if (!rsEdges.m_abShared[SFaceEdges::ceEdge12]) {
          SMeshFace* pcNewFace = pcSegment->AddFaces(2u, NULL);
#line 514
          AOA_ASSERT(pcNewFace);
          const SMeshFace* psFace = &pcSegment->m_cFaces.m_pacList[i];
          pcNewFace->m_awVertex[0] = psFace->m_awVertex[1];
          pcNewFace->m_awVertex[1] = psFace->m_awVertex[1] + wBase;
          pcNewFace->m_awVertex[2] = psFace->m_awVertex[2];
          pcNewFace++;
          pcNewFace->m_awVertex[0] = psFace->m_awVertex[1] + wBase;
          pcNewFace->m_awVertex[1] = psFace->m_awVertex[2] + wBase;
          pcNewFace->m_awVertex[2] = psFace->m_awVertex[2];
        }
      }
      uSegments++;
    }
  }
}

#endif

// In 2.9.2 the exe has the copy of this file:
// FUNCTION: AOA_2_9_2 0x54FEE0
// ?GetDistance@CVector@@QBEMABV1@@Z
