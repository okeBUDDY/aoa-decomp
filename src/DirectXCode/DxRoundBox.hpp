// The mesh of a box with rounded edges (0x51e230 to 0x5210ea). The exe has
// no name for it; CDxRoundBox and its members are placeholder names.
#ifndef DXROUNDBOX_HPP
#define DXROUNDBOX_HPP

#include "DxFVF.hpp"

// 0x84 bytes. The vertices: the eight corners, the points along the twelve
// edges, then the points on the borders of the six faces.
class CDxRoundBox : public CGfxList
{
public:
    CDxRoundBox();                                                           // 0x51e230

    // builds it around rvCenter, with wPoints points along an edge
    void Build(const CVector& rvCenter, float fSize, WORD wPoints);    // 0x51e280 (placeholder)
    // indices of vertices
    WORD GetEdgeEnd(WORD wEdge);          // 0x520ea0
    WORD GetFaceStart(WORD wFace);        // 0x520ec0
    WORD GetFaceEnd(WORD wFace);   // 0x520ee0
    // the six triangles of a strip between two edges
    void AddStrip(WORD*& rpwIndex, WORD w1, WORD w2, WORD w3, WORD w4, WORD w5, WORD w6, WORD w7, WORD w8);       // 0x520f00
    void SetFaceColor(const SGfxColor& rsColor);                        // 0x521000
    // copies the points of a face from a list with uPitch dwords a row
    void SetFace(WORD wFace, const float* pfFrom, unsigned int uPitch); // 0x521040
    void SetFaceVertex(WORD wIndex, const float* pfFrom);               // 0x5210c0

    CVector m_vCenter;          // +0x68
    float   m_fUnk74;
    WORD    m_wPoints;          // +0x78 along an edge
    WORD    m_wEdgePoints;      // +0x7a without the corners
    WORD    m_wFacePoints;      // +0x7c
    WORD    m_wFirstFace;       // +0x7e the first vertex of the faces
    WORD    m_wFaceVertices;    // +0x80
};

#endif
