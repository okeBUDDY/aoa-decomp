// The mesh of a box with rounded edges. The original file is not known.
#include "DxRoundBox.hpp"
#include <d3d.h>
#include "Str.hpp"
#include "WinTypes.hpp"

#define EDGES_PER_AXIS 4u
// lines of the faces' borders that run along one axis
#define BORDERS_PER_AXIS 8u
// points of an edge that a row inside a face doesn't have
#define FACE_ROW_LOSS 4u
#define BORDERS 24u         // of all faces
#define CORNER_INDICES 18u  // of six triangles
#define EDGE_ENDS 2u        // the corners, which an edge shares with others
#define BORDER_ROWS 3u      // rows of points along each corner's three borders

// FUNCTION: AOA_2_8_0 0x51E230
// ??0CDxRoundBox@@QAE@XZ
CDxRoundBox::CDxRoundBox() { Setup(false, true, false, 0u); }

// FUNCTION: AOA_2_8_0 0x51E280
// ?Build@CDxRoundBox@@QAEXABVCVector@@MH@Z
void CDxRoundBox::Build(const CVector& rvCenter, float fSize, int iPoints) {
  Clear(true);
  m_wPoints = (WORD)iPoints;
  WORD wRow = m_wPoints + 1u;
  m_wEdgePoints = wRow - EDGE_ENDS;
  m_wFacePoints = wRow - FACE_ROW_LOSS;
  m_wFirstFace = m_wEdgePoints * BOX_EDGES + BOX_CORNERS;
  m_wFaceVertices = (m_wFacePoints * BORDER_ROWS + BORDER_ROWS) * BOX_CORNERS;
  AddVertices(m_wFirstFace + m_wFaceVertices, false);
  m_cIndices.Fill(0u);
  SetEdgeColor(SGfxColor(BOX_COLOR));
  float fMax = fSize * 0.5f;
  m_vCenter = rvCenter;

  float fStep = fSize / m_wPoints;
  CVector vStepX(fStep, 0.0f, 0.0f);
  CVector vStepY(0.0f, fStep, 0.0f);
  CVector vStepZ(0.0f, 0.0f, fStep);
  CVector* pvStep = NULL;
  CVector vPos;
  unsigned int i;

  float fMin = -fMax;
  // the corners
  SetVertex(CORNER_LLL, fMin, fMin, fMin);
  SetVertex(CORNER_LLH, fMin, fMin, fMax);
  SetVertex(CORNER_LHL, fMin, fMax, fMin);
  SetVertex(CORNER_LHH, fMin, fMax, fMax);
  SetVertex(CORNER_HLL, fMax, fMin, fMin);
  SetVertex(CORNER_HLH, fMax, fMin, fMax);
  SetVertex(CORNER_HHL, fMax, fMax, fMin);
  DWORD* pdwVertex = (DWORD*)&m_cDataArray.m_pacList[m_uStride * BOX_CORNERS];
  unsigned int uStride = m_uStride;
  SetVertex(CORNER_HHH, fMax, fMax, fMax);

  // the edges
  for (i = BOX_CORNERS; i < m_wFirstFace; i++) {
    if ((i - BOX_CORNERS) % (wRow - EDGE_ENDS) == 0u) {
      unsigned int uLine = (i - BOX_CORNERS) / (wRow - EDGE_ENDS);
      if (uLine % EDGES_PER_AXIS == 0u) {
        switch (uLine / EDGES_PER_AXIS) {
          case AXIS_X:
            pvStep = &vStepX;
            break;
          case AXIS_Y:
            pvStep = &vStepY;
            break;
          case AXIS_Z:
            pvStep = &vStepZ;
            break;
        }
      }
      switch (uLine) {
        case EDGE_X_LL:
          vPos.Set(fMin, fMin, fMin);
          break;
        case EDGE_Y_LL:
          vPos.Set(fMin, fMin, fMin);
          break;
        case EDGE_Z_LL:
          vPos.Set(fMin, fMin, fMin);
          break;
        case EDGE_X_LH:
          vPos.Set(fMin, fMin, fMax);
          break;
        case EDGE_Y_LH:
          vPos.Set(fMin, fMin, fMax);
          break;
        case EDGE_X_HL:
          vPos.Set(fMin, fMax, fMin);
          break;
        case EDGE_Z_LH:
          vPos.Set(fMin, fMax, fMin);
          break;
        case EDGE_X_HH:
          vPos.Set(fMin, fMax, fMax);
          break;
        case EDGE_Y_HL:
          vPos.Set(fMax, fMin, fMin);
          break;
        case EDGE_Z_HL:
          vPos.Set(fMax, fMin, fMin);
          break;
        case EDGE_Y_HH:
          vPos.Set(fMax, fMin, fMax);
          break;
        case EDGE_Z_HH:
          vPos.Set(fMax, fMax, fMin);
          break;
      }
      vPos.x = vPos.x + pvStep->x;
      vPos.y = vPos.y + pvStep->y;
      vPos.z = vPos.z + pvStep->z;
    }
    *(CVector*)pdwVertex = vPos;
    pdwVertex += uStride;
    vPos.x = vPos.x + pvStep->x;
    vPos.y = vPos.y + pvStep->y;
    vPos.z = vPos.z + pvStep->z;
  }

  // the corners of the faces, one step in from the edges
  int iVertex = m_wFirstFace;
  pdwVertex = (DWORD*)&m_cDataArray
                  .m_pacList[(m_wFirstFace + FACE_CORNERS) * m_uStride];
  fSize = fStep - fMax;  // from here on the lower corner of a face
  SetVertex(iVertex++, fSize, fSize, fMin);
  SetVertex(iVertex++, fSize, fMin, fSize);
  SetVertex(iVertex++, fSize, fMin, fMax - fStep);
  SetVertex(iVertex++, fSize, fSize, fMax);
  SetVertex(iVertex++, fMax - fStep, fSize, fMin);
  SetVertex(iVertex++, fMax - fStep, fMin, fSize);
  SetVertex(iVertex++, fMax - fStep, fMin, fMax - fStep);
  SetVertex(iVertex++, fMax - fStep, fSize, fMax);
  SetVertex(iVertex++, fSize, fMax - fStep, fMin);
  SetVertex(iVertex++, fSize, fMax, fSize);
  SetVertex(iVertex++, fSize, fMax, fMax - fStep);
  SetVertex(iVertex++, fSize, fMax - fStep, fMax);
  SetVertex(iVertex++, fMax - fStep, fMax - fStep, fMin);
  SetVertex(iVertex++, fMax - fStep, fMax, fSize);
  SetVertex(iVertex++, fMax - fStep, fMax, fMax - fStep);
  SetVertex(iVertex++, fMax - fStep, fMax - fStep, fMax);
  SetVertex(iVertex++, fMin, fSize, fSize);
  SetVertex(iVertex++, fMin, fSize, fMax - fStep);
  SetVertex(iVertex++, fMax, fSize, fSize);
  SetVertex(iVertex++, fMax, fSize, fMax - fStep);
  SetVertex(iVertex++, fMin, fMax - fStep, fSize);
  SetVertex(iVertex++, fMin, fMax - fStep, fMax - fStep);
  SetVertex(iVertex++, fMax, fMax - fStep, fSize);
  SetVertex(iVertex++, fMax, fMax - fStep, fMax - fStep);

  // and their borders
  for (i = FACE_CORNERS; i < m_wFaceVertices; i++) {
    if ((i - FACE_CORNERS) % (wRow - FACE_ROW_LOSS) == 0u) {
      unsigned int uLine = (i - FACE_CORNERS) / (wRow - FACE_ROW_LOSS);
      if (uLine % BORDERS_PER_AXIS == 0u) {
        switch (uLine / BORDERS_PER_AXIS) {
          case AXIS_X:
            pvStep = &vStepX;
            break;
          case AXIS_Y:
            pvStep = &vStepY;
            break;
          case AXIS_Z:
            pvStep = &vStepZ;
            break;
        }
      }
      switch (uLine) {
        case BORDER_ZL_YL:
          vPos.Set(fSize, fSize, fMin);
          break;
        case BORDER_YL_ZL:
          vPos.Set(fSize, fMin, fSize);
          break;
        case BORDER_YL_ZH:
          vPos.Set(fSize, fMin, fMax - fStep);
          break;
        case BORDER_ZH_YL:
          vPos.Set(fSize, fSize, fMax);
          break;
        case BORDER_ZL_YH:
          vPos.Set(fSize, fMax - fStep, fMin);
          break;
        case BORDER_YH_ZL:
          vPos.Set(fSize, fMax, fSize);
          break;
        case BORDER_YH_ZH:
          vPos.Set(fSize, fMax, fMax - fStep);
          break;
        case BORDER_ZH_YH:
          vPos.Set(fSize, fMax - fStep, fMax);
          break;
        case BORDER_ZL_XL:
          vPos.Set(fSize, fSize, fMin);
          break;
        case BORDER_XL_ZL:
          vPos.Set(fMin, fSize, fSize);
          break;
        case BORDER_XL_ZH:
          vPos.Set(fMin, fSize, fMax - fStep);
          break;
        case BORDER_ZH_XL:
          vPos.Set(fSize, fSize, fMax);
          break;
        case BORDER_ZL_XH:
          vPos.Set(fMax - fStep, fSize, fMin);
          break;
        case BORDER_XH_ZL:
          vPos.Set(fMax, fSize, fSize);
          break;
        case BORDER_XH_ZH:
          vPos.Set(fMax, fSize, fMax - fStep);
          break;
        case BORDER_ZH_XH:
          vPos.Set(fMax - fStep, fSize, fMax);
          break;
        case BORDER_YL_XL:
          vPos.Set(fSize, fMin, fSize);
          break;
        case BORDER_XL_YL:
          vPos.Set(fMin, fSize, fSize);
          break;
        case BORDER_XL_YH:
          vPos.Set(fMin, fMax - fStep, fSize);
          break;
        case BORDER_YH_XL:
          vPos.Set(fSize, fMax, fSize);
          break;
        case BORDER_YL_XH:
          vPos.Set(fMax - fStep, fMin, fSize);
          break;
        case BORDER_XH_YL:
          vPos.Set(fMax, fSize, fSize);
          break;
        case BORDER_XH_YH:
          vPos.Set(fMax, fMax - fStep, fSize);
          break;
        case BORDER_YH_XH:
          vPos.Set(fMax - fStep, fMax, fSize);
          break;
      }
      vPos.x = vPos.x + pvStep->x;
      vPos.y = vPos.y + pvStep->y;
      vPos.z = vPos.z + pvStep->z;
    }
    *(CVector*)pdwVertex = vPos;
    pdwVertex += uStride;
    vPos.x = vPos.x + pvStep->x;
    vPos.y = vPos.y + pvStep->y;
    vPos.z = vPos.z + pvStep->z;
  }

  // all of it around the center
  pdwVertex = (DWORD*)m_cDataArray.m_pacList;
  for (i = 0u; i < GetVertexCount(); i++) {
    CVector* pvPos = (CVector*)pdwVertex;
    float fX = pvPos->x;
    pvPos->x = fX + m_vCenter.x;
    pvPos->y += m_vCenter.y;
    pvPos->z += m_vCenter.z;
    pdwVertex += uStride;
  }

  // the triangles between each edge and the borders at both sides of it
  WORD wCount = m_wPoints - FACE_ROW_LOSS;
  // two triangles for each step along a border; the room for the corners of
  // the faces stays empty
  WORD* pwIndex = AddIndices(
      wCount * (BORDERS * INDICES_PER_RECT) + FACE_CORNERS * CORNER_INDICES,
      false);
  AddEdge(pwIndex, GetFaceStart(BORDER_ZL_YL), GetEdgeStart(EDGE_X_LL) + 1u,
          wCount);
  AddEdge(pwIndex, GetEdgeStart(EDGE_X_HL) + 1u, GetFaceStart(BORDER_ZL_YH),
          wCount);
  AddEdge(pwIndex, GetEdgeStart(EDGE_Y_LL) + 1u, GetFaceStart(BORDER_ZL_XL),
          wCount);
  AddEdge(pwIndex, GetFaceStart(BORDER_ZL_XH), GetEdgeStart(EDGE_Y_HL) + 1u,
          wCount);
  AddEdge(pwIndex, GetEdgeStart(EDGE_X_LH) + 1u, GetFaceStart(BORDER_ZH_YL),
          wCount);
  AddEdge(pwIndex, GetFaceStart(BORDER_ZH_YH), GetEdgeStart(EDGE_X_HH) + 1u,
          wCount);
  AddEdge(pwIndex, GetEdgeStart(EDGE_Y_HH) + 1u, GetFaceStart(BORDER_ZH_XH),
          wCount);
  AddEdge(pwIndex, GetFaceStart(BORDER_ZH_XL), GetEdgeStart(EDGE_Y_LH) + 1u,
          wCount);
  AddEdge(pwIndex, GetFaceStart(BORDER_XH_YL), GetEdgeStart(EDGE_Z_HL) + 1u,
          wCount);
  AddEdge(pwIndex, GetEdgeStart(EDGE_Z_HH) + 1u, GetFaceStart(BORDER_XH_YH),
          wCount);
  AddEdge(pwIndex, GetEdgeStart(EDGE_Y_HL) + 1u, GetFaceStart(BORDER_XH_ZL),
          wCount);
  AddEdge(pwIndex, GetFaceStart(BORDER_XH_ZH), GetEdgeStart(EDGE_Y_HH) + 1u,
          wCount);
  AddEdge(pwIndex, GetEdgeStart(EDGE_Z_LL) + 1u, GetFaceStart(BORDER_XL_YL),
          wCount);
  AddEdge(pwIndex, GetFaceStart(BORDER_XL_YH), GetEdgeStart(EDGE_Z_LH) + 1u,
          wCount);
  AddEdge(pwIndex, GetFaceStart(BORDER_XL_ZL), GetEdgeStart(EDGE_Y_LL) + 1u,
          wCount);
  AddEdge(pwIndex, GetEdgeStart(EDGE_Y_LH) + 1u, GetFaceStart(BORDER_XL_ZH),
          wCount);
  AddEdge(pwIndex, GetFaceStart(BORDER_YH_ZL), GetEdgeStart(EDGE_X_HL) + 1u,
          wCount);
  AddEdge(pwIndex, GetEdgeStart(EDGE_X_HH) + 1u, GetFaceStart(BORDER_YH_ZH),
          wCount);
  AddEdge(pwIndex, GetEdgeStart(EDGE_Z_LH) + 1u, GetFaceStart(BORDER_YH_XL),
          wCount);
  AddEdge(pwIndex, GetFaceStart(BORDER_YH_XH), GetEdgeStart(EDGE_Z_HH) + 1u,
          wCount);
  AddEdge(pwIndex, GetEdgeStart(EDGE_X_LL) + 1u, GetFaceStart(BORDER_YL_ZL),
          wCount);
  AddEdge(pwIndex, GetFaceStart(BORDER_YL_ZH), GetEdgeStart(EDGE_X_LH) + 1u,
          wCount);
  AddEdge(pwIndex, GetFaceStart(BORDER_YL_XL), GetEdgeStart(EDGE_Z_LL) + 1u,
          wCount);
  AddEdge(pwIndex, GetEdgeStart(EDGE_Z_HL) + 1u, GetFaceStart(BORDER_YL_XH),
          wCount);
  // and at each corner, for the three faces that meet there
  AddStrip(pwIndex, CORNER_LLL, m_wFirstFace + FACE_POINT_ZL_LLL,
           GetFaceStart(BORDER_ZL_XL), GetFaceStart(BORDER_ZL_YL),
           GetEdgeStart(EDGE_Y_LL) + 1u, GetEdgeStart(EDGE_Y_LL),
           GetEdgeStart(EDGE_X_LL), GetEdgeStart(EDGE_X_LL) + 1u);
  AddStrip(pwIndex, CORNER_LLL, m_wFirstFace + FACE_POINT_YL_LLL,
           GetFaceStart(BORDER_YL_ZL), GetFaceStart(BORDER_YL_XL),
           GetEdgeStart(EDGE_X_LL) + 1u, GetEdgeStart(EDGE_X_LL),
           GetEdgeStart(EDGE_Z_LL), GetEdgeStart(EDGE_Z_LL) + 1u);
  AddStrip(pwIndex, CORNER_LLL, m_wFirstFace + FACE_POINT_XL_LLL,
           GetFaceStart(BORDER_XL_YL), GetFaceStart(BORDER_XL_ZL),
           GetEdgeStart(EDGE_Z_LL) + 1u, GetEdgeStart(EDGE_Z_LL),
           GetEdgeStart(EDGE_Y_LL), GetEdgeStart(EDGE_Y_LL) + 1u);
  AddStrip(pwIndex, CORNER_LLH, m_wFirstFace + FACE_POINT_XL_LLH,
           GetFaceStart(BORDER_XL_ZH), GetFaceEnd(BORDER_XL_YL),
           GetEdgeStart(EDGE_Y_LH) + 1u, GetEdgeStart(EDGE_Y_LH),
           GetEdgeEnd(EDGE_Z_LL), GetEdgeEnd(EDGE_Z_LL) - 1u);
  AddStrip(pwIndex, CORNER_LLH, m_wFirstFace + FACE_POINT_YL_LLH,
           GetFaceEnd(BORDER_YL_XL), GetFaceStart(BORDER_YL_ZH),
           GetEdgeEnd(EDGE_Z_LL) - 1u, GetEdgeEnd(EDGE_Z_LL),
           GetEdgeStart(EDGE_X_LH), GetEdgeStart(EDGE_X_LH) + 1u);
  AddStrip(pwIndex, CORNER_LLH, m_wFirstFace + FACE_POINT_ZH_LLH,
           GetFaceStart(BORDER_ZH_YL), GetFaceStart(BORDER_ZH_XL),
           GetEdgeStart(EDGE_X_LH) + 1u, GetEdgeStart(EDGE_X_LH),
           GetEdgeStart(EDGE_Y_LH), GetEdgeStart(EDGE_Y_LH) + 1u);
  AddStrip(pwIndex, CORNER_LHL, m_wFirstFace + FACE_POINT_YH_LHL,
           GetFaceStart(BORDER_YH_XL), GetFaceStart(BORDER_YH_ZL),
           GetEdgeStart(EDGE_Z_LH) + 1u, GetEdgeStart(EDGE_Z_LH),
           GetEdgeStart(EDGE_X_HL), GetEdgeStart(EDGE_X_HL) + 1u);
  AddStrip(pwIndex, CORNER_LHL, m_wFirstFace + FACE_POINT_ZL_LHL,
           GetFaceStart(BORDER_ZL_YH), GetFaceEnd(BORDER_ZL_XL),
           GetEdgeStart(EDGE_X_HL) + 1u, GetEdgeStart(EDGE_X_HL),
           GetEdgeEnd(EDGE_Y_LL), GetEdgeEnd(EDGE_Y_LL) - 1u);
  AddStrip(pwIndex, CORNER_LHL, m_wFirstFace + FACE_POINT_XL_LHL,
           GetFaceEnd(BORDER_XL_ZL), GetFaceStart(BORDER_XL_YH),
           GetEdgeEnd(EDGE_Y_LL) - 1u, GetEdgeEnd(EDGE_Y_LL),
           GetEdgeStart(EDGE_Z_LH), GetEdgeStart(EDGE_Z_LH) + 1u);
  AddStrip(pwIndex, CORNER_LHH, m_wFirstFace + FACE_POINT_YH_LHH,
           GetFaceStart(BORDER_YH_ZH), GetFaceEnd(BORDER_YH_XL),
           GetEdgeStart(EDGE_X_HH) + 1u, GetEdgeStart(EDGE_X_HH),
           GetEdgeEnd(EDGE_Z_LH), GetEdgeEnd(EDGE_Z_LH) - 1u);
  AddStrip(pwIndex, CORNER_LHH, m_wFirstFace + FACE_POINT_XL_LHH,
           GetFaceEnd(BORDER_XL_YH), GetFaceEnd(BORDER_XL_ZH),
           GetEdgeEnd(EDGE_Z_LH) - 1u, GetEdgeEnd(EDGE_Z_LH),
           GetEdgeEnd(EDGE_Y_LH), GetEdgeEnd(EDGE_Y_LH) - 1u);
  AddStrip(pwIndex, CORNER_LHH, m_wFirstFace + FACE_POINT_ZH_LHH,
           GetFaceEnd(BORDER_ZH_XL), GetFaceStart(BORDER_ZH_YH),
           GetEdgeEnd(EDGE_Y_LH) - 1u, GetEdgeEnd(EDGE_Y_LH),
           GetEdgeStart(EDGE_X_HH), GetEdgeStart(EDGE_X_HH) + 1u);
  AddStrip(pwIndex, CORNER_HLL, m_wFirstFace + FACE_POINT_XH_HLL,
           GetFaceStart(BORDER_XH_ZL), GetFaceStart(BORDER_XH_YL),
           GetEdgeStart(EDGE_Y_HL) + 1u, GetEdgeStart(EDGE_Y_HL),
           GetEdgeStart(EDGE_Z_HL), GetEdgeStart(EDGE_Z_HL) + 1u);
  AddStrip(pwIndex, CORNER_HLL, m_wFirstFace + FACE_POINT_YL_HLL,
           GetFaceStart(BORDER_YL_XH), GetFaceEnd(BORDER_YL_ZL),
           GetEdgeStart(EDGE_Z_HL) + 1u, GetEdgeStart(EDGE_Z_HL),
           GetEdgeEnd(EDGE_X_LL), GetEdgeEnd(EDGE_X_LL) - 1u);
  AddStrip(pwIndex, CORNER_HLL, m_wFirstFace + FACE_POINT_ZL_HLL,
           GetFaceEnd(BORDER_ZL_YL), GetFaceStart(BORDER_ZL_XH),
           GetEdgeEnd(EDGE_X_LL) - 1u, GetEdgeEnd(EDGE_X_LL),
           GetEdgeStart(EDGE_Y_HL), GetEdgeStart(EDGE_Y_HL) + 1u);
  AddStrip(pwIndex, CORNER_HLH, m_wFirstFace + FACE_POINT_ZH_HLH,
           GetFaceStart(BORDER_ZH_XH), GetFaceEnd(BORDER_ZH_YL),
           GetEdgeStart(EDGE_Y_HH) + 1u, GetEdgeStart(EDGE_Y_HH),
           GetEdgeEnd(EDGE_X_LH), GetEdgeEnd(EDGE_X_LH) - 1u);
  AddStrip(pwIndex, CORNER_HLH, m_wFirstFace + FACE_POINT_YL_HLH,
           GetFaceEnd(BORDER_YL_ZH), GetFaceEnd(BORDER_YL_XH),
           GetEdgeEnd(EDGE_X_LH) - 1u, GetEdgeEnd(EDGE_X_LH),
           GetEdgeEnd(EDGE_Z_HL), GetEdgeEnd(EDGE_Z_HL) - 1u);
  AddStrip(pwIndex, CORNER_HLH, m_wFirstFace + FACE_POINT_XH_HLH,
           GetFaceEnd(BORDER_XH_YL), GetFaceStart(BORDER_XH_ZH),
           GetEdgeEnd(EDGE_Z_HL) - 1u, GetEdgeEnd(EDGE_Z_HL),
           GetEdgeStart(EDGE_Y_HH), GetEdgeStart(EDGE_Y_HH) + 1u);
  AddStrip(pwIndex, CORNER_HHL, m_wFirstFace + FACE_POINT_YH_HHL,
           GetFaceEnd(BORDER_YH_ZL), GetFaceStart(BORDER_YH_XH),
           GetEdgeEnd(EDGE_X_HL) - 1u, GetEdgeEnd(EDGE_X_HL),
           GetEdgeStart(EDGE_Z_HH), GetEdgeStart(EDGE_Z_HH) + 1u);
  AddStrip(pwIndex, CORNER_HHL, m_wFirstFace + FACE_POINT_XH_HHL,
           GetFaceStart(BORDER_XH_YH), GetFaceEnd(BORDER_XH_ZL),
           GetEdgeStart(EDGE_Z_HH) + 1u, GetEdgeStart(EDGE_Z_HH),
           GetEdgeEnd(EDGE_Y_HL), GetEdgeEnd(EDGE_Y_HL) - 1u);
  AddStrip(pwIndex, CORNER_HHL, m_wFirstFace + FACE_POINT_ZL_HHL,
           GetFaceEnd(BORDER_ZL_XH), GetFaceEnd(BORDER_ZL_YH),
           GetEdgeEnd(EDGE_Y_HL) - 1u, GetEdgeEnd(EDGE_Y_HL),
           GetEdgeEnd(EDGE_X_HL), GetEdgeEnd(EDGE_X_HL) - 1u);
  AddStrip(pwIndex, CORNER_HHH, m_wFirstFace + FACE_POINT_YH_HHH,
           GetFaceEnd(BORDER_YH_XH), GetFaceEnd(BORDER_YH_ZH),
           GetEdgeEnd(EDGE_Z_HH) - 1u, GetEdgeEnd(EDGE_Z_HH),
           GetEdgeEnd(EDGE_X_HH), GetEdgeEnd(EDGE_X_HH) - 1u);
  AddStrip(pwIndex, CORNER_HHH, m_wFirstFace + FACE_POINT_ZH_HHH,
           GetFaceEnd(BORDER_ZH_YH), GetFaceEnd(BORDER_ZH_XH),
           GetEdgeEnd(EDGE_X_HH) - 1u, GetEdgeEnd(EDGE_X_HH),
           GetEdgeEnd(EDGE_Y_HH), GetEdgeEnd(EDGE_Y_HH) - 1u);
  AddStrip(pwIndex, CORNER_HHH, m_wFirstFace + FACE_POINT_XH_HHH,
           GetFaceEnd(BORDER_XH_ZH), GetFaceEnd(BORDER_XH_YH),
           GetEdgeEnd(EDGE_Y_HH) - 1u, GetEdgeEnd(EDGE_Y_HH),
           GetEdgeEnd(EDGE_Z_HH), GetEdgeEnd(EDGE_Z_HH) - 1u);
}

// inline functions of the class
// FUNCTION: AOA_2_8_0 0x520EA0
// ?GetEdgeEnd@CDxRoundBox@@QAEGG@Z
// FUNCTION: AOA_2_8_0 0x520EC0
// ?GetFaceStart@CDxRoundBox@@QAEGG@Z
// FUNCTION: AOA_2_8_0 0x520EE0
// ?GetFaceEnd@CDxRoundBox@@QAEGG@Z
// FUNCTION: AOA_2_8_0 0x520F00
// ?AddStrip@CDxRoundBox@@QAEXAAPAGGGGGGGGG@Z

// FUNCTION: AOA_2_8_0 0x521000
// ?SetFaceColor@CDxRoundBox@@QAEXABUSGfxColor@@@Z
void CDxRoundBox::SetFaceColor(const SGfxColor& rsColor) {
  SetColor(m_wFirstFace, m_wFaceVertices, rsColor.GetARGB());
}

// FUNCTION: AOA_2_8_0 0x521040
// ?SetFace@CDxRoundBox@@QAEXGPBMI@Z
void CDxRoundBox::SetFace(WORD wFace, const float* pfFrom,
                          unsigned int uPitch) {
  WORD wVertex = GetFaceStart(wFace);
  DWORD* pdwTo = (DWORD*)&m_cDataArray.m_pacList[wVertex * m_uStride];
  unsigned int uBytes = m_uStride * sizeof(DWORD);
  for (unsigned int i = 0u; i < m_wFacePoints; i++) {
    memcpy(pdwTo, pfFrom, uBytes);
    pdwTo = (DWORD*)((BYTE*)pdwTo + uBytes);
    pfFrom += uPitch;
  }
}

// FUNCTION: AOA_2_8_0 0x5210C0
// ?SetFaceVertex@CDxRoundBox@@QAEXGPBM@Z
void CDxRoundBox::SetFaceVertex(WORD wIndex, const float* pfFrom) {
  memcpy(&m_cDataArray.m_pacList[(m_wFirstFace + wIndex) * m_uStride], pfFrom,
         m_uStride * sizeof(DWORD));
}
