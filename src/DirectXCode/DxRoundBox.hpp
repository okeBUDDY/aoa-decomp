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
    WORD GetEdgeStart(WORD wEdge) { return (WORD)((m_wPoints - 1) * wEdge + 8); }
    WORD GetEdgeEnd(WORD wEdge)
    {
        return (WORD)((m_wPoints - 1) * wEdge + m_wEdgePoints + 7);
    }
    WORD GetFaceStart(WORD wFace)
    {
        return (WORD)((m_wPoints - 3) * wFace + m_wFirstFace + 24);
    }
    WORD GetFaceEnd(WORD wFace)
    {
        return (WORD)((m_wPoints - 3) * wFace + m_wFirstFace + m_wFacePoints + 23);
    }
    void AddStrip(WORD*& rpwIndex, WORD w1, WORD w2, WORD w3, WORD w4, WORD w5, WORD w6, WORD w7, WORD w8)
    {
        *rpwIndex++ = w5;
        *rpwIndex++ = w3;
        *rpwIndex++ = w6;
        *rpwIndex++ = w3;
        *rpwIndex++ = w2;
        *rpwIndex++ = w6;
        *rpwIndex++ = w6;
        *rpwIndex++ = w2;
        *rpwIndex++ = w1;
        *rpwIndex++ = w2;
        *rpwIndex++ = w7;
        *rpwIndex++ = w1;
        *rpwIndex++ = w2;
        *rpwIndex++ = w4;
        *rpwIndex++ = w7;
        *rpwIndex++ = w4;
        *rpwIndex++ = w8;
        *rpwIndex++ = w7;
    }
    // the triangles between an edge and the border of a face beside it
    void SetEdgeColor(const SGfxColor& rsColor) { SetColor(0, m_wFirstFace, rsColor.GetARGB()); }
    void AddEdge(WORD*& rpwIndex, WORD wFrom, WORD wTo, WORD wCount)
    {
        for (WORD i = 0; i < wCount; i++)
        {
            *rpwIndex++ = wFrom;
            *rpwIndex++ = wTo + 1;
            *rpwIndex++ = wTo;
            *rpwIndex++ = wFrom;
            *rpwIndex++ = wFrom + 1;
            *rpwIndex++ = wTo + 1;
            wFrom++;
            wTo++;
        }
    }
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
