// The mesh of a box with rounded edges (0x51E230 to 0x5210EA). The exe has
// no name for it; CDxRoundBox and its members are placeholder names.
#ifndef DXROUNDBOX_HPP
#define DXROUNDBOX_HPP

#include "DxFVF.hpp"

#define BOX_CORNERS 8
#define BOX_EDGES 12
#define FACE_CORNERS 24       // four on each side
#define BOX_COLOR 10, 35, 93  // of its edges, also that of CDxWaveCube

// 0x84 bytes. The vertices: the eight corners, the points along the twelve
// edges, then the points on the borders of the six faces.
class CDxRoundBox : public CGfxList {
 public:
  CDxRoundBox();  // 0x51E230

  // builds it around rvCenter, with iPoints points along an edge
  void Build(const CVector& rvCenter, float fSize,
             int iPoints);  // 0x51E280 (placeholder)

  // indices of vertices
  WORD GetEdgeStart(WORD wEdge) {
    return (m_wPoints - 1) * wEdge + BOX_CORNERS;
  }
  WORD GetEdgeEnd(WORD wEdge) {
    return (m_wPoints - 1) * wEdge + m_wEdgePoints + 7;
  }
  WORD GetFaceStart(WORD wFace) {
    return (m_wPoints - 3) * wFace + m_wFirstFace + 24;
  }
  WORD GetFaceEnd(WORD wFace) {
    return (m_wPoints - 3) * wFace + m_wFirstFace + m_wFacePoints + 23;
  }
  void AddStrip(WORD*& rpwIndex, WORD w1, WORD w2, WORD w3, WORD w4, WORD w5,
                WORD w6, WORD w7, WORD w8) {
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
  void SetEdgeColor(const SGfxColor& rsColor) {
    SetColor(0, m_wFirstFace, rsColor.GetARGB());
  }
  void AddEdge(WORD*& rpwIndex, WORD wFrom, WORD wTo, WORD wCount) {
    WORD i = 0;
    while (i < wCount) {
      *rpwIndex++ = wFrom;
      *rpwIndex++ = wTo + 1;
      *rpwIndex++ = wTo;
      *rpwIndex++ = wFrom;
      *rpwIndex++ = wFrom + 1;
      *rpwIndex++ = wTo + 1;
      wFrom++;
      wTo++;
      i++;
    }
  }
  void SetFaceColor(const SGfxColor& rsColor);  // 0x521000
  // copies the points of a face from a list with uPitch dwords a row
  void SetFace(WORD wFace, const float* pfFrom,
               unsigned int uPitch);                     // 0x521040
  void SetFaceVertex(WORD wIndex, const float* pfFrom);  // 0x5210C0

  CVector m_vCenter;  // +0x68
  float m_fUnk74;
  WORD m_wPoints;        // +0x78 along an edge
  WORD m_wEdgePoints;    // +0x7A without the corners
  WORD m_wFacePoints;    // +0x7C
  WORD m_wFirstFace;     // +0x7E the first vertex of the faces
  WORD m_wFaceVertices;  // +0x80
};

#endif
