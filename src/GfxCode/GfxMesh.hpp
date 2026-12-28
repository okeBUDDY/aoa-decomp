// Meshes: vertices, triangles and the ways to draw them (original:
// D:\dv\aoa\Src\GfxCode\GfxMesh.cpp, 0x4FDED0-0x50A250). The original's names
// here: m_pcActiveRenderConfig, szName and cMesh.
#ifndef GFXMESH_HPP
#define GFXMESH_HPP

// clang-format off: its users compile differently otherwise (docs/pch.md)
#include "LinkList.hpp"
#include "Dx3DSurface.hpp"
#include "GfxItemBase.hpp"
#include "GfxColor.hpp"
#include "GfxMat.hpp"
// clang-format on

#define MAX_TEX_COORDS 8u
#define MESH_FACE_CORNERS 3
#define MESH_TEX_COORDS 4  // places on a texture that a vertex holds
// the lines of an object that Touches tests: three edges of its box and the way
// of its middle until the next frame
#define TOUCH_LINES 4
#define TOUCH_MIDDLE_LINE 3

// Three axes without a position.
class CMatrix3 {
 public:
  CMatrix3() { SetIdentity(); }
  void SetIdentity() {
    memset(m_aaf, 0, sizeof(m_aaf));
    m_aaf[0][0] = 1.0f;
    m_aaf[1][1] = 1.0f;
    m_aaf[2][2] = 1.0f;
  }

  float m_aaf[AXES][AXES];
};

// A place on a texture.
struct SMeshUV {
  SMeshUV() {}  // 0x4FE1C0

  float u, v;
};

struct SMeshVertex {
  CVector m_vPos;                   // +0x00
  SMeshUV m_asUV[MESH_TEX_COORDS];  // +0x0C
  CVector m_vNormal;                // +0x2C
  SGfxColor m_sColor;               // +0x38
  DWORD m_dwUnused;
};

// The vertices of old files (0x20 bytes).
struct SMeshOldVertex {
  CVector m_vPos;     // +0x00
  SMeshUV m_sUV;      // +0x0C
  CVector m_vNormal;  // +0x14
};

#define FACE_NO_CORNER 3

#if AOA_VERSION >= AOA_2_9_2
// not used here: it only sets how many names VC6 has seen (docs/pch.md)
#include <malloc.h>
// In 2.9.2 a face copies its data in one piece.
struct SFaceData {
  WORD m_awVertex[MESH_FACE_CORNERS];  // +0x00
  WORD m_wUnused;
  CVector m_vUnusedNormal;
  int m_iLongest;                       // +0x14 the longest side
  float m_afLength[MESH_FACE_CORNERS];  // +0x18 of the sides
};
struct SMeshFace : public SFaceData {
  void operator=(const SMeshFace& rsOther);
#else
struct SMeshFace {
#endif
  enum EIndex { ceIndexINVALID = 3 };

  SMeshFace() {
    m_iLongest = ceIndexINVALID;
    m_vUnusedNormal.Clear();
  }
  // adds sDelta to the corners from iFrom on
  void Shift(int iFrom, short sDelta);  // 0x4FDED0
  void Flip();                          // 0x4FDF00

#if AOA_VERSION >= AOA_2_9_2
  // works out the lengths of the sides, given the corners; the longest side
  int MeasureSides(const CVector& rvA, const CVector& rvB, const CVector& rvC);
#endif
  // the corner that uses vertex iVertex, or FACE_NO_CORNER
  int FindCorner(int iVertex) const;  // 0x503230 (GfxMeshMdlr.cpp)
  // the indices are checked (asserts in FaceInfo.hpp)
  WORD GetVertex(unsigned int uIndex) const {
#line 246 "..\\..\\Src\\GfxCode\\FaceInfo.hpp"
#if AOA_VERSION >= AOA_2_9_2
#line 246 "..\\..\\src\\gfxapi\\FaceInfo.hpp"
#endif
#line 246
    AOA_ASSERT(uIndex < ceIndexINVALID);
    return m_awVertex[uIndex];
  }
  void SetVertex(unsigned int uIndex, WORD wVertex) {
#line 253
    AOA_ASSERT(uIndex < ceIndexINVALID);
    m_awVertex[uIndex] = wVertex;
  }

#if AOA_VERSION < AOA_2_9_2
  WORD m_awVertex[MESH_FACE_CORNERS];  // +0x00
  WORD m_wUnused;
  CVector m_vUnusedNormal;
  int m_iLongest;                       // +0x14 the longest side
  float m_afLength[MESH_FACE_CORNERS];  // +0x18 of the sides
#endif
};
#if AOA_VERSION >= AOA_2_9_2
inline void SMeshFace::operator=(const SMeshFace& rsOther) {
  (SFaceData&)* this = rsOther;
}
#endif

// A triangle worked out for hit tests: its two ends of the longest side first.
struct SMeshPlane {
  CVector m_vCorner2;  // +0x00
  CVector m_vCorner;   // +0x0C
  CVector m_vNormal;   // +0x18
  CVector m_vSide1;    // +0x24
  CVector m_vSide2;    // +0x30
  CVector m_vSide3;    // +0x3C
  float m_fLength1;    // +0x48
  float m_fLength2;    // +0x4C
  float m_fLength3;    // +0x50
};

// A Direct3D texture stage state, or a render state.
struct SMeshState {
  SMeshState() {}  // folded with 0x4FE1C0
  SMeshState(DWORD dwType, DWORD dwValue) {
    m_dwType = dwType;
    m_dwValue = dwValue;
  }

  void Set(DWORD dwType, DWORD dwValue) {
    m_dwType = dwType;
    m_dwValue = dwValue;
  }
  bool operator!=(const SMeshState& rs) const {
    return m_dwType != rs.m_dwType || m_dwValue != rs.m_dwValue;
  }
  DWORD m_dwType;
  DWORD m_dwValue;
};

typedef CVarArray<SMeshState> CMeshStates;

// The states of one stage of a mesh: a list that copies with memcpy from the
// start.
class CMeshStageStates : public CVarArray<SMeshState> {
 public:
  CMeshStageStates() { m_bSimpleCopy = true; }
#if AOA_VERSION < AOA_2_9_2
  CMeshStageStates& operator=(const CMeshStageStates& rcOther) {
    m_bSimpleCopy = rcOther.m_bSimpleCopy;
    Set(rcOther.m_uCount, rcOther.m_pacList);
    return *this;
  }
#endif
};

// the place of the state in a list, or -1
inline int FindMeshState(CMeshStates& rcStates, DWORD dwType) {
  for (unsigned int i = 0u; i < rcStates.m_uCount; i++)
    if (rcStates.m_pacList[i].m_dwType == dwType) return i;
  return -1;
}
// changes a state of a list, or adds it if the list has none of the kind
inline void SetMeshState(CMeshStates& rcStates, DWORD dwType, DWORD dwValue) {
  for (unsigned int i = 0u; i < rcStates.m_uCount; i++)
    if (rcStates.m_pacList[i].m_dwType == dwType) {
      rcStates.m_pacList[i].m_dwValue = dwValue;
      return;
    }
  rcStates.Add(SMeshState(dwType, dwValue));
}

// Sets a state of a list, or adds it. A macro: the exe works out the value
// after the search, and expands all of them (DxRenderStates, DxStageStates).
// Plain braces, no do-while: that adds a block behind each one.
#define PUT_STATE(pcStates, dwType, dwValue)       \
  {                                                \
    int iPlace = FindMeshState(*pcStates, dwType); \
    DWORD dwNew = dwValue;                         \
    if (iPlace < 0)                                \
      pcStates->Add(SMeshState(dwType, dwNew));    \
    else                                           \
      (*pcStates)[iPlace].m_dwValue = dwNew;       \
  }

// One way to draw a mesh (0x78 bytes).
class CMeshRenderConfig {
 public:
  CMeshRenderConfig() : m_cMat(NULL), m_cStageStates(false), m_cStates(true) {
    m_cStageStates.SetSize(MAX_TEX_COORDS);
  }

  CStr m_cName;                                // +0x00
  CGfxMat m_cMat;                              // +0x0C
  CVarArray<CMeshStageStates> m_cStageStates;  // +0x50 one list for each stage
  CMeshStates m_cStates;                       // +0x64 render states
};

typedef CLinkIDNode<CMeshRenderConfig, unsigned int> CMeshConfigNode;

// Something with a name (ctor 0x500500).
class CMeshNamed {
 public:
  CMeshNamed(const char* pcName = NULL) {
    if (pcName) m_cName.Set(pcName);
  }

  CStr m_cName;  // +0x00
};

// A named list of triangles in the oldest files (dtor 0x500550).
class CMeshGroup : public CMeshNamed {
 public:
#if AOA_VERSION >= AOA_2_9_2
  void Read(CDataStream& rcStream);
#endif
  CSimpleVarArray<WORD> m_cFaces;  // +0x0C
};

// How two objects touch (CGfxObj::Touches).
struct SGfxTouch {
  SGfxTouch() { m_bNormal = true; }

  bool m_bNormal;          // +0x00 the normal is wanted
  bool m_bHasNormal;       // +0x01 and was found
  CVector m_vLocalNormal;  // +0x04 in the axes of the object that was hit
  CVector m_vNormal;       // +0x10
  CVector m_vPos;          // +0x1C from that object
};

// VTABLE: AOA_2_8_0 0x59ED14
class CGfxMesh : public CGfxItemBase {
 public:
  enum EConfig { ceSimpleTextured = 0, ceBumpMapped = 1 };

  CGfxMesh(const char* pcName = NULL);        // 0x4FDF10
  virtual ~CGfxMesh();                        // 0x4FE2D0
  virtual void Write(CDataStream& rcStream);  // 0x4FEF80
  virtual void Read(CDataStream& rcStream);   // 0x4FF490
  virtual bool HitTest(const CVector& rvStart, const CVector& rvDir,
                       float fMaxDist, CGfxHitTest* pcTest);  // 0x500A00

  // whether one of iLines lines, given by their ends, goes through a triangle;
  // the fourth is a way that is travelled
  bool Touches(CVector** apvFrom, CVector** apvTo, int iLines,
               SGfxTouch* psTouch);  // 0x501280

  static void GetConfigName(CStr& rcName, EConfig eConfig) {
    switch (eConfig) {
      case ceSimpleTextured:
        rcName.Set("SimpleTextured");
        break;
      case ceBumpMapped:
        rcName.Set("BumpMapped");
        break;
      default:
        rcName.Set("Unknown");
    }
  }
  bool HasConfig(EConfig eConfig);                              // 0x4FE1F0
  void SetStageState(int iStage, DWORD dwType, DWORD dwValue);  // 0x4FE440
  void RemoveStageState(int iStage, DWORD dwType);              // 0x4FE4E0
  CMeshStates* GetStates();                                     // 0x4FE5F0
  // makes the config with that name the active one, a new one with bCreate;
  // true for a new one
  bool SetConfig(const char* szName, bool bCreate);  // 0x4FE630
  const char* GetActiveConfigName() const {
    return m_pcActiveRenderConfig ? m_pcActiveRenderConfig->m_cName.Str() : "";
  }
  void CopyMesh(const CGfxMesh& cMesh);  // 0x4FE6E0
  // all but the vertices and the triangles
  void CopyLook(const CGfxMesh& cMesh);  // 0x4FEA70
  // moves texture places just outside 0 and 1 to the edge
  bool SnapUVs(float fTolerance);  // 0x4FED40
  // works out the box, the planes and m_bTiled
  void Update();  // 0x4FEE70
  // the plane of a triangle, and its normal
  CVector UpdatePlane(WORD wFace);  // 0x5005C0

  bool ReadOld(CDataStream& rcStream, uint32 uVersion);  // 0x4FFDF0
#if AOA_VERSION >= AOA_2_9_2
  void SetAxes(const CMatrix3& rcAxes);
#else
  void SetAxes(const CMatrix3& rcAxes) {
    m_cAxes = rcAxes;
    m_cNode.SetAxes(rcAxes);
  }
#endif

  CMeshRenderConfig* FindConfig(const char* szName) {
    CMeshRenderConfig* pcConfig = NULL;
    for (CMeshConfigNode* pcNode = m_cConfigs.m_pcFirstNode; pcNode;
         pcNode = pcNode->m_pcNext) {
      if (pcNode->m_pcItem->m_cName.Compare(szName, false)) {
        pcConfig = pcNode->m_pcItem;
        break;
      }
    }
    return pcConfig;
  }
  SMeshFace* GetFace(unsigned int uFace) { return &m_cFaces.m_pacList[uFace]; }
#if AOA_VERSION >= AOA_2_9_2
  CMeshRenderConfig* GetActiveConfig() { return m_pcActiveRenderConfig; }
#endif
  void SetActiveConfig(CMeshRenderConfig* pcConfig) {
    m_pcActiveRenderConfig = pcConfig;
  }
  CMeshRenderConfig* AddConfig() {
    CLinkIDNode<CMeshRenderConfig, unsigned int>* pcNode = m_cConfigs.AddNode();
    return pcNode->m_pcItem;
  }

  CStr m_cMatName;
  uint32 m_uReserved;  // 0 in all of the game's files
  CLinkIDList<CMeshRenderConfig, unsigned int> m_cConfigs;  // +0x214
  CMeshRenderConfig* m_pcActiveRenderConfig;                // +0x224
  CMatrix3 m_cAxes;
  CVarArray<SMeshVertex> m_cVertices;  // +0x24C
  CVarArray<SMeshFace> m_cFaces;       // +0x260
  unsigned int m_uTexCount;
  CVarArray<SMeshPlane> m_cPlanes;  // +0x278 one for each triangle
  DWORD m_dwUnusedA;
  DWORD m_dwUnusedB;
  bool m_bUnused;
  bool m_bTiled;  // +0x295 some texture place is outside 0 to 1
  bool m_bDiffuse;
};

#if AOA_VERSION < AOA_2_9_2  // its sizes are checked in the .cpp
typedef char CGfxMeshSizeCheck[sizeof(CGfxMesh) == 0x298u &&
                                       sizeof(SMeshVertex) == 0x40u &&
                                       sizeof(SMeshFace) == 0x24u &&
                                       sizeof(SMeshPlane) == 0x54u &&
                                       sizeof(CMeshRenderConfig) == 0x78u
                                   ? 1
                                   : -1];
#endif

#endif
