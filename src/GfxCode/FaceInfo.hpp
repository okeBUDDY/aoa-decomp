// Src/GfxCode/FaceInfo.hpp: which edges of a mesh face are shared
#ifndef FACEINFO_HPP
#define FACEINFO_HPP

#include "GfxMesh.hpp"

// One flag per edge of a face: corners 0-1, 0-2 and 1-2 (placeholder names).
struct SFaceEdges
{
    enum EEdge
    {
        ceEdge01 = 0,
        ceEdge02,
        ceEdge12,
        ceEdgeCount
    };
    bool IsAllShared() const
    {
        return (m_abShared[ceEdge01] & m_abShared[ceEdge02] & m_abShared[ceEdge12]) != 0;
    }

    bool m_abShared[ceEdgeCount];   // +0x00
};

void FindSharedEdges(CVarArray<SFaceEdges>& rcEdges, const CVarArray<SMeshVertex>& rcVertices,
                     const CVarArray<SMeshFace>& rcFaces, float fDistance);

#endif
