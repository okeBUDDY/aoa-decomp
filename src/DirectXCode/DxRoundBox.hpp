// The mesh of a box with rounded edges (0x51E230 to 0x5210EA). The exe has no
// name for it.
#ifndef DXROUNDBOX_HPP
#define DXROUNDBOX_HPP

#include "DxFVF.hpp"

#define BOX_EDGES 12u
#define FACE_CORNERS 24u      // four on each side
#define BOX_COLOR 10, 35, 93  // of its edges, also that of CDxWaveCube

#define AXIS_X 0
#define AXIS_Y 1
#define AXIS_Z 2

// Where things lie: X, Y or Z is an axis, L its low side and H its high side.
// The corners of the box, by x, y and z.
#define CORNER_LLL 0u
#define CORNER_LLH 1u
#define CORNER_LHL 2u
#define CORNER_LHH 3u
#define CORNER_HLL 4u
#define CORNER_HLH 5u
#define CORNER_HHL 6u
#define CORNER_HHH 7u
// Its edges: the axis along which they run, then the sides of the other two.
#define EDGE_X_LL 0u
#define EDGE_X_LH 1u
#define EDGE_X_HL 2u
#define EDGE_X_HH 3u
#define EDGE_Y_LL 4u
#define EDGE_Y_LH 5u
#define EDGE_Y_HL 6u
#define EDGE_Y_HH 7u
#define EDGE_Z_LL 8u
#define EDGE_Z_HL 9u
#define EDGE_Z_LH 10u
#define EDGE_Z_HH 11u
// The borders of its faces: the face, then the edge of it.
#define BORDER_ZL_YL 0u
#define BORDER_YL_ZL 1u
#define BORDER_YL_ZH 2u
#define BORDER_ZH_YL 3u
#define BORDER_ZL_YH 4u
#define BORDER_YH_ZL 5u
#define BORDER_YH_ZH 6u
#define BORDER_ZH_YH 7u
#define BORDER_ZL_XL 8u
#define BORDER_XL_ZL 9u
#define BORDER_XL_ZH 10u
#define BORDER_ZH_XL 11u
#define BORDER_ZL_XH 12u
#define BORDER_XH_ZL 13u
#define BORDER_XH_ZH 14u
#define BORDER_ZH_XH 15u
#define BORDER_YL_XL 16u
#define BORDER_XL_YL 17u
#define BORDER_XL_YH 18u
#define BORDER_YH_XL 19u
#define BORDER_YL_XH 20u
#define BORDER_XH_YL 21u
#define BORDER_XH_YH 22u
#define BORDER_YH_XH 23u
// The corners of its faces: the face, then the corner of the box beside it.
#define FACE_POINT_ZL_LLL 0u
#define FACE_POINT_YL_LLL 1u
#define FACE_POINT_YL_LLH 2u
#define FACE_POINT_ZH_LLH 3u
#define FACE_POINT_ZL_HLL 4u
#define FACE_POINT_YL_HLL 5u
#define FACE_POINT_YL_HLH 6u
#define FACE_POINT_ZH_HLH 7u
#define FACE_POINT_ZL_LHL 8u
#define FACE_POINT_YH_LHL 9u
#define FACE_POINT_YH_LHH 10u
#define FACE_POINT_ZH_LHH 11u
#define FACE_POINT_ZL_HHL 12u
#define FACE_POINT_YH_HHL 13u
#define FACE_POINT_YH_HHH 14u
#define FACE_POINT_ZH_HHH 15u
#define FACE_POINT_XL_LLL 16u
#define FACE_POINT_XL_LLH 17u
#define FACE_POINT_XH_HLL 18u
#define FACE_POINT_XH_HLH 19u
#define FACE_POINT_XL_LHL 20u
#define FACE_POINT_XL_LHH 21u
#define FACE_POINT_XH_HHL 22u
#define FACE_POINT_XH_HHH 23u

// 0x84 bytes. The vertices: the eight corners, the points along the twelve
// edges, then the points on the borders of the six faces.
class CDxRoundBox : public CGfxList {
 public:
  CDxRoundBox();  // 0x51E230

  // builds it around rvCenter, with iPoints points along an edge
  void Build(const CVector& rvCenter, float fSize,
             int iPoints);  // 0x51E280

  // indices of vertices
  WORD GetEdgeStart(WORD wEdge) {
    return (m_wPoints - 1u) * wEdge + BOX_CORNERS;
  }
  WORD GetEdgeEnd(WORD wEdge) {
    return (m_wPoints - 1u) * wEdge + m_wEdgePoints + (BOX_CORNERS - 1u);
  }
  WORD GetFaceStart(WORD wFace) {
    return (m_wPoints - 3u) * wFace + m_wFirstFace + FACE_CORNERS;
  }
  WORD GetFaceEnd(WORD wFace) {
    return (m_wPoints - 3u) * wFace + m_wFirstFace + m_wFacePoints +
           (FACE_CORNERS - 1u);
  }
  void AddStrip(WORD*& rpwIndex, WORD wCorner, WORD wFacePoint, WORD wBorderA,
                WORD wBorderB, WORD wEdgeANext, WORD wEdgeA, WORD wEdgeB,
                WORD wEdgeBNext) {
    *rpwIndex++ = wEdgeANext;
    *rpwIndex++ = wBorderA;
    *rpwIndex++ = wEdgeA;
    *rpwIndex++ = wBorderA;
    *rpwIndex++ = wFacePoint;
    *rpwIndex++ = wEdgeA;
    *rpwIndex++ = wEdgeA;
    *rpwIndex++ = wFacePoint;
    *rpwIndex++ = wCorner;
    *rpwIndex++ = wFacePoint;
    *rpwIndex++ = wEdgeB;
    *rpwIndex++ = wCorner;
    *rpwIndex++ = wFacePoint;
    *rpwIndex++ = wBorderB;
    *rpwIndex++ = wEdgeB;
    *rpwIndex++ = wBorderB;
    *rpwIndex++ = wEdgeBNext;
    *rpwIndex++ = wEdgeB;
  }
  void SetEdgeColor(const SGfxColor& rsColor) {
    SetColor(0, m_wFirstFace, rsColor.GetARGB());
  }
  // the triangles between an edge and the border of a face beside it
  void AddEdge(WORD*& rpwIndex, WORD wFrom, WORD wTo, WORD wCount) {
    WORD i = 0u;
    while (i < wCount) {
      *rpwIndex++ = wFrom;
      *rpwIndex++ = wTo + 1u;
      *rpwIndex++ = wTo;
      *rpwIndex++ = wFrom;
      *rpwIndex++ = wFrom + 1u;
      *rpwIndex++ = wTo + 1u;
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
  float m_fUnused;
  WORD m_wPoints;        // +0x78 along an edge
  WORD m_wEdgePoints;    // +0x7A without the corners
  WORD m_wFacePoints;    // +0x7C
  WORD m_wFirstFace;     // +0x7E the first vertex of the faces
  WORD m_wFaceVertices;  // +0x80
};

#endif
