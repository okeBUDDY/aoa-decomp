// Boxes drawn as lines (0x51DB00-0x51E224; the original's file name is
// unknown).
#include "DxBox.hpp"
#include "DxMesh.hpp"
#include "Str.hpp"
#include "WinTypes.hpp"

#define AXIS_X_COLOR 0xFFFF0000u
#define AXIS_Y_COLOR 0xFF0000FFu
#define AXIS_Z_COLOR 0xFF00FF00u
#define MAX_AXIS 30.0f  // meters
#define AXIS_ENDS 6u    // a line for each of the three axes
#define AXIS_SCALE 10.0f
#define DEFAULT_BOX_COLOR 0xFFFFFFu
#define LINE_STRIP_LEN 10u  // the box's edges as one line and three pairs
#define PAIR_INDICES 6u

// FUNCTION: AOA_2_8_0 0x51DB00
// ??0CDxBox@@QAE@PBVCGfxBox@@@Z
CDxBox::CDxBox(const CGfxBox* pcBox) : m_cPlace(true) {
  m_cVertices.SetSimpleCopy(true);
  m_cLines.SetSimpleCopy(true);
  m_cPairs.SetSimpleCopy(true);
  m_iUnusedIsSet = 0;
  m_bShowAxes = false;
  m_cAxes.SetupLines(false, false);
  m_cPlace.SetIdentity();
  if (pcBox) SetBox(pcBox, DEFAULT_BOX_COLOR);
}

// SYNTHETIC: AOA_2_8_0 0x51DC10
// ??_GCDxBox@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x51DC30
// ??1CDxBox@@UAE@XZ
// (written by the compiler)

// Copies a list by way of Assign.
static inline void CopyList(CVarArray<short>& rcTo,
                            const CVarArray<short>& rcFrom) {
  rcTo.m_bSimpleCopy = rcFrom.m_bSimpleCopy;
  rcTo.Assign(rcFrom.m_uCount, rcFrom.m_pacList);
}

// FUNCTION: AOA_2_8_0 0x51DD60
// ??4CDxBox@@QAEAAV0@ABV0@@Z
CDxBox& CDxBox::operator=(const CDxBox& rcOther) {
  m_cName = rcOther.m_cName;
  m_cVertices = rcOther.m_cVertices;
  m_cLines = rcOther.m_cLines;
  CopyList(m_cPairs, rcOther.m_cPairs);
  m_bShowAxes = rcOther.m_bShowAxes;
  m_cAxes = rcOther.m_cAxes;
  m_iUnusedIsSet = rcOther.m_iUnusedIsSet;
  return *this;
}

// Three colored lines from the origin along the axes, half the box's radius
// long at most.
// FUNCTION: AOA_2_8_0 0x51DE40
// ?SetAxes@CDxBox@@QAEXPBVCGfxBox@@@Z
void CDxBox::SetAxes(const CGfxBox* pcBox) {
  WORD wFirst = m_cAxes.AddVertices(AXIS_ENDS, false);
  WORD* pwIndex = m_cAxes.AddIndices(AXIS_ENDS, false);
  float* pfVertex = m_cAxes.GetVertex(wFirst);
  unsigned int uStride = m_cAxes.GetStride();
  for (int i = 0; i < AXES; i++) {
    float* pfStart = pfVertex + i * uStride * 2u;
    pfStart[0] = 0.0f;
    pfStart[1] = 0.0f;
    pfStart[2] = 0.0f;
  }
  for (WORD w = 0u; w < AXIS_ENDS; w++) *pwIndex++ = w;

  float fLength = pcBox->m_fRadius * 0.5f;
  if (fLength > MAX_AXIS) fLength = MAX_AXIS;
  fLength *= AXIS_SCALE;

  pfVertex += uStride;
  ((CVector*)pfVertex)->Set(fLength, 0.0f, 0.0f);
  pfVertex += AXES;
  *(DWORD*)(pfVertex - uStride) = AXIS_X_COLOR;
  *(DWORD*)pfVertex = AXIS_X_COLOR;
  pfVertex += uStride + 1u;
  pfVertex[0] = 0.0f;
  pfVertex[1] = fLength;
  pfVertex[2] = 0.0f;
  pfVertex += AXES;
  *(DWORD*)(pfVertex - uStride) = AXIS_Y_COLOR;
  *(DWORD*)pfVertex = AXIS_Y_COLOR;
  pfVertex += uStride + 1u;
  float fTop = pcBox->m_vMax.z;
  ((CVector*)pfVertex)->Set(0.0f, 0.0f, fTop + fLength);
  pfVertex += AXES;
  *(DWORD*)(pfVertex - uStride) = AXIS_Z_COLOR;
  *(DWORD*)pfVertex = AXIS_Z_COLOR;
}

// Makes the lines for the twelve edges of the box, and for its axes.
// FUNCTION: AOA_2_8_0 0x51DF40
// ?SetBox@CDxBox@@QAEXPBVCGfxBox@@K@Z
void CDxBox::SetBox(const CGfxBox* pcBox, DWORD dwColor) {
  m_iUnusedIsSet = 1;
  // nine edges in one strip, the other three as pairs
  m_cLines.SetSize(LINE_STRIP_LEN);
  m_cLines[0u] = BOX_LOW_Y;
  m_cLines[1u] = BOX_ALL_HIGH;
  m_cLines[2u] = BOX_LOW_Z;
  m_cLines[3u] = BOX_HIGH_X;
  m_cLines[4u] = BOX_LOW_Y;
  m_cLines[5u] = BOX_HIGH_Z;
  m_cLines[6u] = BOX_ALL_LOW;
  m_cLines[7u] = BOX_HIGH_Y;
  m_cLines[8u] = BOX_LOW_X;
  m_cLines[9u] = BOX_HIGH_Z;
  m_cPairs.SetSize(PAIR_INDICES);
  m_cPairs[0u] = BOX_ALL_HIGH;
  m_cPairs[1u] = BOX_LOW_X;
  m_cPairs[2u] = BOX_LOW_Z;
  m_cPairs[3u] = BOX_HIGH_Y;
  m_cPairs[4u] = BOX_HIGH_X;
  m_cPairs[5u] = BOX_ALL_LOW;

  // a corner is an end of the box with one coordinate of the other end
  D3DVECTOR avCorners[BOX_CORNERS];
  avCorners[BOX_ALL_HIGH] = pcBox->m_vMax;
  avCorners[BOX_ALL_LOW] = pcBox->m_vMin;
  avCorners[BOX_LOW_X] = pcBox->m_vMax;
  avCorners[BOX_LOW_X].x = pcBox->m_vMin.x;
  avCorners[BOX_LOW_Y] = pcBox->m_vMax;
  avCorners[BOX_LOW_Y].y = pcBox->m_vMin.y;
  avCorners[BOX_LOW_Z] = pcBox->m_vMax;
  avCorners[BOX_LOW_Z].z = pcBox->m_vMin.z;
  avCorners[BOX_HIGH_X] = pcBox->m_vMin;
  avCorners[BOX_HIGH_X].x = pcBox->m_vMax.x;
  avCorners[BOX_HIGH_Y] = pcBox->m_vMin;
  avCorners[BOX_HIGH_Y].y = pcBox->m_vMax.y;
  avCorners[BOX_HIGH_Z] = pcBox->m_vMin;
  avCorners[BOX_HIGH_Z].z = pcBox->m_vMax.z;

  m_cVertices.SetSize(BOX_CORNERS);
  for (unsigned int i = 0u; i < BOX_CORNERS; i++) {
    const D3DVECTOR& rvCorner = avCorners[i];
    m_cVertices[i].m_vPos.x = rvCorner.x;
    m_cVertices[i].m_vPos.y = rvCorner.y;
    m_cVertices[i].m_vPos.z = rvCorner.z;
    m_cVertices[i].m_dwDiffuse = dwColor;
  }
  SetAxes(pcBox);
}

// FUNCTION: AOA_2_8_0 0x51E160
// ?SetColor@CDxBox@@QAEXK@Z
void CDxBox::SetColor(DWORD dwColor) {
  for (unsigned int i = 0u; i < m_cVertices.GetCount(); i++)
    m_cVertices[i].m_dwDiffuse = dwColor;
}

// FUNCTION: AOA_2_8_0 0x51E190
// ?Draw@CDxBox@@QAEXPAUIDirect3DDevice7@@_N@Z
void CDxBox::Draw(IDirect3DDevice7* piDevice, bool bPlace) {
  if (bPlace) {
    D3DMATRIX sMatrix;
    CDxMesh::ToD3DMatrix(&sMatrix, &m_cPlace);
    piDevice->SetTransform(D3DTRANSFORMSTATE_WORLD, &sMatrix);
  }
  if (m_bShowAxes) m_cAxes.Draw(piDevice, 0u);
  if (m_cLines.GetCount())
    piDevice->DrawIndexedPrimitive(
        D3DPT_LINESTRIP, D3DFVF_LVERTEX, m_cVertices.GetList(),
        m_cVertices.GetCount(), (LPWORD)m_cLines.GetList(), m_cLines.GetCount(),
        0u);
  if (m_cPairs.GetCount())
    piDevice->DrawIndexedPrimitive(
        D3DPT_LINELIST, D3DFVF_LVERTEX, m_cVertices.GetList(),
        m_cVertices.GetCount(), (LPWORD)m_cPairs.GetList(), m_cPairs.GetCount(),
        0u);
}

#if AOA_VERSION >= AOA_2_9_2
// here and not in the header, where one more name turns functions of other
// files
typedef char CDxBoxSizeCheck[sizeof(CDxBox) == 0x12Cu ? 1 : -1];
#endif
