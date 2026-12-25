// Finds the edges that two faces of a mesh share (the exe has no name for this file).
#include "../AoAClientCode/StdAfx.h"
#include <stdio.h>
#include <stdlib.h>
#include "../UtilCode/Random.hpp"
#include "FaceInfo.hpp"

// Its initializer is the inlined constructor.
// FUNCTION: 0x503000
static CRandomGen s_cRandom(0);     // 0x5e42f0 not used

// FUNCTION: 0x503230 ?FindCorner@SMeshFace@@QBEHH@Z
int SMeshFace::FindCorner(int iVertex) const
{
    if (m_awVertex[0] == iVertex)
        return 0;
    if (m_awVertex[1] == iVertex)
        return 1;
    return m_awVertex[2] == iVertex ? 2 : 3;
}

// FUNCTION: 0x503830 ?Set@?$CVarArray@USMeshVertex@@@@QAEXIPBUSMeshVertex@@@Z
// FUNCTION: 0x503870 ?Set@?$CVarArray@USMeshFace@@@@QAEXIPBUSMeshFace@@@Z

// FUNCTION: 0x5038b0 ?Remove@?$CVarArray@USFaceEdges@@@@QAEXJJ@Z
// FUNCTION: 0x5039a0 ?Add@?$CVarArray@USFaceEdges@@@@QAEIIPBUSFaceEdges@@@Z

// Merges vertices that lie within fDistance of each other in a copy of the mesh, then
// marks for each face the edges that another face has too.
// FUNCTION: 0x503270 ?FindSharedEdges@@YAXAAV?$CVarArray@USFaceEdges@@@@ABV?$CVarArray@USMeshVertex@@@@ABV?$CVarArray@USMeshFace@@@@M@Z
// Near miss: the exe calls CVarArray::Set (0x503830, 0x503870) for the two copies, which
// we expand, and expands all four destructors.
void FindSharedEdges(CVarArray<SFaceEdges>& rcEdges, const CVarArray<SMeshVertex>& rcVertices,
                     const CVarArray<SMeshFace>& rcFaces, float fDistance)
{
    CVarArray<SMeshVertex> cVertices(rcVertices);
    CVarArray<SMeshFace> cFaces(rcFaces);
    CSimpleVarArray<bool> cUsed;
    cUsed.SetSize(cVertices.m_uCount);
    cUsed.Fill(0);
    CSimpleVarArray<SMeshVertex> cMerged;

    uint32 uVertices = cVertices.m_uCount;
    for (uint32 i = 0; i < uVertices; i++)
    {
        if (cUsed.m_pacList[i])
            continue;
        uint32 uNew = cMerged.Add(cVertices.m_pacList[i]);
        for (uint32 j = i + 1; j < uVertices; j++)
        {
            if (cUsed.m_pacList[j])
                continue;
            if (cVertices.m_pacList[j].m_vPos.GetDistance(cMerged.m_pacList[uNew].m_vPos) <= fDistance)
            {
                cUsed.m_pacList[j] = true;
                for (uint32 k = 0; k < cFaces.m_uCount; k++)
                {
                    SMeshFace& rsFace = cFaces.m_pacList[k];
                    for (int n = 0; n < 3; n++)
                        if (rsFace.m_awVertex[n] == j)
                            rsFace.m_awVertex[n] = (WORD)uNew;
                }
            }
        }
    }

    uint32 uFaces = cFaces.m_uCount;
    rcEdges.SetSize(uFaces);
    rcEdges.Fill(0);
    for (uint32 uFace = 0; uFace < uFaces; uFace++)
    {
        int iA = cFaces.m_pacList[uFace].m_awVertex[0];
        int iB = cFaces.m_pacList[uFace].m_awVertex[1];
        int iC = cFaces.m_pacList[uFace].m_awVertex[2];
        SFaceEdges& rsEdges = rcEdges.m_pacList[uFace];
        if (rsEdges.IsAllShared())
            continue;
        for (uint32 uOther = uFace + 1; uOther < uFaces; uOther++)
        {
            SFaceEdges& rsOther = rcEdges.m_pacList[uOther];
            if (rsOther.IsAllShared())
                continue;
            int iCornerA = cFaces.m_pacList[uOther].FindCorner(iA);
            int iCornerB = cFaces.m_pacList[uOther].FindCorner(iB);
            int iCornerC = cFaces.m_pacList[uOther].FindCorner(iC);

            if (iCornerA != 3 && iCornerB != 3)
                rsEdges.m_abShared[SFaceEdges::ceEdge01] = true;
            else if (iCornerA != 3 && iCornerC != 3)
                rsEdges.m_abShared[SFaceEdges::ceEdge02] = true;
            else if (iCornerB != 3 && iCornerC != 3)
                rsEdges.m_abShared[SFaceEdges::ceEdge12] = true;

            if (iCornerA == 0)
            {
                if (iCornerB == 1 || iCornerC == 1)
                    rsOther.m_abShared[SFaceEdges::ceEdge01] = true;
                if (iCornerB == 2 || iCornerC == 2)
                    rsOther.m_abShared[SFaceEdges::ceEdge02] = true;
            }
            else if (iCornerA == 1)
            {
                if (iCornerB == 0 || iCornerC == 0)
                    rsOther.m_abShared[SFaceEdges::ceEdge01] = true;
                if (iCornerB == 2 || iCornerC == 2)
                    rsOther.m_abShared[SFaceEdges::ceEdge12] = true;
            }
            else if (iCornerA == 2)
            {
                if (iCornerB == 0 || iCornerC == 0)
                    rsOther.m_abShared[SFaceEdges::ceEdge02] = true;
                if (iCornerB == 1 || iCornerC == 1)
                    rsOther.m_abShared[SFaceEdges::ceEdge12] = true;
            }
            else if (iCornerB == 0)
            {
                if (iCornerC == 1)
                    rsOther.m_abShared[SFaceEdges::ceEdge01] = true;
                else if (iCornerC == 2)
                    rsOther.m_abShared[SFaceEdges::ceEdge02] = true;
            }
            else if (iCornerB == 1)
            {
                if (iCornerC == 0)
                    rsOther.m_abShared[SFaceEdges::ceEdge01] = true;
                else if (iCornerC == 2)
                    rsOther.m_abShared[SFaceEdges::ceEdge12] = true;
            }
            else if (iCornerB == 2)
            {
                if (iCornerC == 0)
                    rsOther.m_abShared[SFaceEdges::ceEdge02] = true;
                else if (iCornerC == 1)
                    rsOther.m_abShared[SFaceEdges::ceEdge12] = true;
            }
        }
    }
}
