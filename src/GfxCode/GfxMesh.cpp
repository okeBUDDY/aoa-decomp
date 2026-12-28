// Meshes (original: D:\dv\aoa\Src\GfxCode\GfxMesh.cpp).
#pragma hdrstop  // nothing was precompiled here (docs/pch.md)
#include "GfxMesh.hpp"
#if AOA_VERSION >= AOA_2_9_2
#include <new>  // its operator delete can't throw
#endif
#include <math.h>
#include "AoAAssert.hpp"
#include "DataStream.hpp"
#include "Random.hpp"
#include "Str.hpp"
#include "WinTypes.hpp"
#line 140 "D:\\dv\\aoa\\Src\\GfxCode\\GfxMesh.cpp"

#define SIMPLE_STATES 3u  // of "SimpleTextured"
#define SNAP_DIST 0.1f  // texture coordinates that near to a border go onto it
#define VERSION_1_1 0x10001u
// what each version added to the file
#define MESH_VER_DIFFUSE 2u  // colors of the vertices, in a list of their own
// the vertices as they are in memory, with their colors
#define MESH_VER_VERTEX 3u
#define MESH_VER_STATES 5u  // render states

// Mark and version of the stored form.
#define GFXMESH_DATAID 0x3492DA7Au
#define GFXMESH_VERSION 0x20005u

#if AOA_VERSION >= AOA_2_9_2
// FUNCTION: AOA_2_9_2 0x549CA0
// ?Read@CMeshGroup@@QAEXAAVCDataStream@@@Z
void CMeshGroup::Read(CDataStream& rcStream) {
  m_cName.Read(rcStream);
  uint32 uCount;
  rcStream.Read(uCount);
  m_cFaces.Set(uCount, NULL);
  rcStream.ReadData(m_cFaces.m_pacList, m_cFaces.GetCount() * sizeof(WORD));
}
#endif

#if AOA_VERSION >= AOA_2_9_2
// FUNCTION: AOA_2_9_2 0x549D00
// ?MeasureSides@SMeshFace@@QAEHABVCVector@@00@Z
int SMeshFace::MeasureSides(const CVector& rvA, const CVector& rvB,
                            const CVector& rvC) {
  m_afLength[0] = Distance(rvA, rvB);
  m_afLength[1] = Distance(rvC, rvB);
  m_afLength[2] = Distance(rvA, rvC);
  m_iLongest = 0;
  if (m_afLength[1] > m_afLength[0]) m_iLongest = 1;
  if (m_afLength[2] > m_afLength[m_iLongest]) m_iLongest = 2;
  m_vUnusedNormal.Clear();
  return m_iLongest;
}
#endif

// FUNCTION: AOA_2_8_0 0x4FDED0
// ?Shift@SMeshFace@@QAEXHF@Z
void SMeshFace::Shift(int iFrom, short sDelta) {
  for (int i = 0; i < MESH_FACE_CORNERS; i++)
    if (m_awVertex[i] >= iFrom) m_awVertex[i] += sDelta;
}

// FUNCTION: AOA_2_8_0 0x4FDF00
// ?Flip@SMeshFace@@QAEXXZ
void SMeshFace::Flip() {
  WORD wFirst = m_awVertex[0];
  m_awVertex[0] = m_awVertex[2];
  m_awVertex[2] = wFirst;
}

// FUNCTION: AOA_2_8_0 0x4FDF10
// ??0CGfxMesh@@QAE@PBD@Z
CGfxMesh::CGfxMesh(const char* pcName)
    : m_cVertices(true), m_cFaces(true), m_cPlanes(true) {
  if (pcName) m_cName.Set(pcName);
  SetType(ceTypeMesh);
  m_dwUnusedA = 0u;
  m_dwUnusedB = 0u;
  m_uReserved = 0u;
  m_bUnused = false;
  m_bTiled = false;
  m_bDiffuse = false;
  m_uTexCount = 1u;
  m_pcActiveRenderConfig = AddConfig();
  m_pcActiveRenderConfig->m_cName.Set("SimpleTextured");
#if AOA_VERSION >= AOA_2_9_2
  // left empty
  CMeshStates& rcStates = m_pcActiveRenderConfig->m_cStageStates[0];
  rcStates.Add(SIMPLE_STATES, NULL);
#else
  CMeshStates& rcStates = m_pcActiveRenderConfig->m_cStageStates.m_pacList[0];
  unsigned int uFirst = rcStates.Add(SIMPLE_STATES, NULL);
  rcStates[uFirst].m_dwType = D3DTSS_COLOROP;
  rcStates[uFirst].m_dwValue = D3DTOP_SELECTARG1;
  rcStates[uFirst + 1u].m_dwType = D3DTSS_MAGFILTER;
  rcStates[uFirst + 1u].m_dwValue = D3DTFG_LINEAR;
  rcStates[uFirst + 2u].m_dwType = D3DTSS_MINFILTER;
  rcStates[uFirst + 2u].m_dwValue = D3DTFN_LINEAR;
#endif
}

// FUNCTION: AOA_2_8_0 0x4FE1C0
// ??0SMeshState@@QAE@XZ
// SYNTHETIC: AOA_2_8_0 0x4FE1D0
// ??_GCGfxMesh@@UAEPAXI@Z

// FUNCTION: AOA_2_8_0 0x4FE1F0
// ?HasConfig@CGfxMesh@@QAE_NW4EConfig@1@@Z
bool CGfxMesh::HasConfig(EConfig eConfig) {
  CStr cName;
  GetConfigName(cName, eConfig);
  for (CMeshConfigNode* pcNode = m_cConfigs.m_pcFirstNode; pcNode;
       pcNode = pcNode->m_pcNext)
    if (pcNode->m_pcItem->m_cName.Compare(cName.m_pcStr, false)) return true;
  return false;
}

// FUNCTION: AOA_2_8_0 0x4FE2D0
// ??1CGfxMesh@@UAE@XZ
CGfxMesh::~CGfxMesh() {}

// FUNCTION: AOA_2_8_0 0x4FE440
// ?SetStageState@CGfxMesh@@QAEXHKK@Z
void CGfxMesh::SetStageState(int iStage, DWORD dwType, DWORD dwValue) {
  AOA_ASSERT(m_pcActiveRenderConfig);
  CMeshStates& rcStates =
      m_pcActiveRenderConfig->m_cStageStates.m_pacList[iStage];
  for (unsigned int i = 0u; i < rcStates.GetCount(); i++) {
    if (rcStates.m_pacList[i].m_dwType == dwType) {
      rcStates.m_pacList[i].m_dwValue = dwValue;
      return;
    }
  }
  SMeshState sState(dwType, dwValue);
  rcStates.Add(1u, &sState);
}

// FUNCTION: AOA_2_8_0 0x4FE4E0
// ?RemoveStageState@CGfxMesh@@QAEXHK@Z
void CGfxMesh::RemoveStageState(int iStage, DWORD dwType) {
  CMeshStates& rcStates =
      m_pcActiveRenderConfig->m_cStageStates.m_pacList[iStage];
  if (dwType != 0u) {
    for (unsigned int i = 0u; i < rcStates.GetCount(); i++) {
      if (rcStates.m_pacList[i].m_dwType == dwType) {
        rcStates.Remove(i, i);
        break;
      }
    }
  } else
    rcStates.Empty();
}

// FUNCTION: AOA_2_8_0 0x4FE5F0
// ?GetStates@CGfxMesh@@QAEPAV?$CVarArray@USMeshState@@@@XZ
CMeshStates* CGfxMesh::GetStates() {
#line 305
  AOA_ASSERT(m_pcActiveRenderConfig);
  return &m_pcActiveRenderConfig->m_cStates;
}

// FUNCTION: AOA_2_8_0 0x4FE630
// ?SetConfig@CGfxMesh@@QAE_NPBD_N@Z
bool CGfxMesh::SetConfig(const char* szName, bool bCreate) {
#line 321
  AOA_ASSERT(szName);
  CMeshRenderConfig* pcConfig = NULL;
  for (CMeshConfigNode* pcNode = m_cConfigs.m_pcFirstNode; pcNode;
       pcNode = pcNode->m_pcNext) {
    if (pcNode->GetItem()->m_cName.Compare(szName, false)) {
      pcConfig = pcNode->GetItem();
      break;
    }
  }
  bool bNew = false;
  if (!pcConfig && bCreate) {
    pcConfig = AddConfig();
    pcConfig->m_cName.Set(szName);
    bNew = true;
  }
  if (pcConfig) m_pcActiveRenderConfig = pcConfig;
  m_dwUnusedA = 0u;
  m_dwUnusedB = 0u;
  return bNew;
}

// FUNCTION: AOA_2_8_0 0x4FE6E0
// ?CopyMesh@CGfxMesh@@QAEXABV1@@Z
void CGfxMesh::CopyMesh(const CGfxMesh& cMesh) {
  Copy(cMesh);
  SetAxes(cMesh.m_cAxes);
  m_cVertices = cMesh.m_cVertices;
  m_cFaces = cMesh.m_cFaces;
  m_cPlanes = cMesh.m_cPlanes;
  m_cAxes = cMesh.m_cAxes;
  m_uReserved = cMesh.m_uReserved;
  m_cMatName = cMesh.m_cMatName;
  m_bTiled = cMesh.m_bTiled;
  m_bUnused = cMesh.m_bUnused;
  m_cConfigs.RemoveAll();
  SetActiveConfig(NULL);
#line 397
  AOA_ASSERT(cMesh.m_pcActiveRenderConfig);
  for (CMeshConfigNode* pcNode = cMesh.m_cConfigs.GetFirstNode(); pcNode;
       pcNode = pcNode->m_pcNext) {
    CMeshRenderConfig* pcConfig = AddConfig();
    pcConfig->m_cName = pcNode->GetItem()->m_cName;
    pcConfig->m_cStageStates = pcNode->GetItem()->m_cStageStates;
    pcConfig->m_cStates = pcNode->GetItem()->m_cStates;
    pcConfig->m_cMat.Copy(pcNode->GetItem()->m_cMat);
    if (pcConfig->m_cName == cMesh.m_pcActiveRenderConfig->m_cName)
      SetActiveConfig(pcConfig);
  }
#line 410
  AOA_ASSERT(m_pcActiveRenderConfig);
  m_dwUnusedA = 0u;
  m_dwUnusedB = 0u;
  m_bDiffuse = cMesh.m_bDiffuse;
  m_uTexCount = cMesh.m_uTexCount;
}

// FUNCTION: AOA_2_8_0 0x4FEA70
// ?CopyLook@CGfxMesh@@QAEXABV1@@Z
void CGfxMesh::CopyLook(const CGfxMesh& cMesh) {
  Copy(cMesh);
  SetAxes(cMesh.m_cAxes);
  m_cAxes = cMesh.m_cAxes;
  m_cMatName = cMesh.m_cMatName;
  m_uReserved = cMesh.m_uReserved;
  m_cConfigs.RemoveAll();
  m_pcActiveRenderConfig = NULL;
#line 456
  AOA_ASSERT(cMesh.m_pcActiveRenderConfig);
  for (CMeshConfigNode* pcNode = cMesh.m_cConfigs.m_pcFirstNode; pcNode;
       pcNode = pcNode->m_pcNext) {
    CMeshRenderConfig* pcConfig = m_cConfigs.AddNode()->m_pcItem;
    pcConfig->m_cName = pcNode->m_pcItem->m_cName;
    pcConfig->m_cStageStates = pcNode->m_pcItem->m_cStageStates;
    pcConfig->m_cStates = pcNode->m_pcItem->m_cStates;
    pcConfig->m_cMat.Copy(pcNode->m_pcItem->m_cMat);
    if (pcConfig->m_cName == cMesh.m_pcActiveRenderConfig->m_cName)
      m_pcActiveRenderConfig = pcConfig;
  }
#line 468
  AOA_ASSERT(m_pcActiveRenderConfig);
  m_dwUnusedA = 0u;
  m_dwUnusedB = 0u;
  m_bDiffuse = cMesh.m_bDiffuse;
  m_uTexCount = cMesh.m_uTexCount;
}

#if AOA_VERSION >= AOA_2_9_2
// FUNCTION: AOA_2_9_2 0x54A810
// ?SetAxes@CGfxMesh@@QAEXABVCMatrix3@@@Z
void CGfxMesh::SetAxes(const CMatrix3& rcAxes) {
  m_cAxes = rcAxes;
  m_cNode.SetAxes(rcAxes);
}
#endif

// FUNCTION: AOA_2_8_0 0x4FED40
// ?SnapUVs@CGfxMesh@@QAE_NM@Z
bool CGfxMesh::SnapUVs(float fTolerance) {
  bool bSnapped = false;
  float fMax = fTolerance + 1.0f;
  float fMin = -fTolerance;
  unsigned int uVertices = m_cVertices.GetCount();
  for (unsigned int i = 0u; i < uVertices; i++) {
    bool bChanged = false;
    SMeshVertex* psVertex = &m_cVertices.m_pacList[i];
    float fU = psVertex->m_asUV[0].u;
    float fV = psVertex->m_asUV[0].v;
    if (fU < 0.0f && fU > fMin) {
      fU = 0.0f;
      bChanged = true;
    } else if (fU > 1.0f && fU < fMax) {
      fU = 1.0f;
      bChanged = true;
    }
    if (fV < 0.0f && fV > fMin) {
      fV = 0.0f;
      bChanged = true;
    } else if (fV > 1.0f && fV < fMax) {
      fV = 1.0f;
      bChanged = true;
    }
    if (bChanged) {
      psVertex->m_asUV[0].u = fU;
      psVertex->m_asUV[0].v = fV;
      bSnapped = true;
    }
  }
  return bSnapped;
}

// FUNCTION: AOA_2_8_0 0x4FEE70
// ?Update@CGfxMesh@@QAEXXZ
void CGfxMesh::Update() {
  SnapUVs(SNAP_DIST);
  unsigned int uVertices = m_cVertices.m_uCount;
  CGfxBox cBox;
  m_bTiled = false;
  for (unsigned int i = 0u; i < uVertices; i++) {
    SMeshVertex* psVertex = &m_cVertices.m_pacList[i];
    cBox.AddPoint(&psVertex->m_vPos);
    if (!m_bTiled) {
      float fU = psVertex->m_asUV[0].u;
      float fV = psVertex->m_asUV[0].v;
      if (fU < 0.0f || fU > 1.0f || fV < 0.0f || fV > 1.0f) m_bTiled = true;
    }
  }
  SetBox(cBox);
  m_cPlanes.Assign(m_cFaces.m_uCount, NULL);
  for (i = 0u; i < m_cFaces.m_uCount; i++) UpdatePlane(i);
}

// GUESS: not in the exe, the linker dropped it. Known from: the exe's copy of
// CVarArray<short>::Add (0x502C70) stands in this object, between those for
// SMeshPlane and SMeshOldVertex, though nothing here that the game runs calls
// it. So a function above Read filled a list of short, the type that
// CDxBox's lists of points have; with WORD it would stand further up. Made
// up: the rest.
void ListCorners(CVarArray<short>& rcCorners, const CGfxMesh& rcMesh) {
  for (unsigned int i = 0u; i < rcMesh.m_cFaces.GetCount(); i++) {
    const WORD* pwVertex = rcMesh.m_cFaces.m_pacList[i].m_awVertex;
    rcCorners.Add((short)pwVertex[0]);
    rcCorners.Add((short)pwVertex[1]);
    rcCorners.Add((short)pwVertex[2]);
  }
}

// the order of two sets of states, by name
static inline int CompareNames(CMeshRenderConfig* pcConfigA,
                               CMeshRenderConfig* pcConfigB) {
  return strcmp(pcConfigA->m_cName.Str(), pcConfigB->m_cName.Str());
}

// FUNCTION: AOA_2_8_0 0x4FEF80
// ?Write@CGfxMesh@@UAEXAAVCDataStream@@@Z
void CGfxMesh::Write(CDataStream& rcStream) {
  const uint32 uVertexSize = sizeof(SMeshVertex);
  const uint32 uFaceSize = sizeof(SMeshFace);
  CGfxItemBase::Write(rcStream);
  const uint32 uDataID = GFXMESH_DATAID;
  const uint32 uVersion = GFXMESH_VERSION;
  rcStream.Write(uDataID);
  rcStream.Write(uVersion);
  rcStream.WriteData(&m_cAxes, sizeof(m_cAxes));
  rcStream.Write(m_cMatName);
  rcStream.Write(m_cVertices.GetCount());
  rcStream.Write(m_cFaces.GetCount());
  rcStream.WriteData(m_cVertices.m_pacList,
                     m_cVertices.GetCount() * uVertexSize);
  rcStream.WriteData(m_cFaces.m_pacList, m_cFaces.GetCount() * uFaceSize);
  rcStream.Write(m_cConfigs.GetCount());
  for (CMeshConfigNode* pcNode = m_cConfigs.m_pcFirstNode; pcNode;
       pcNode = pcNode->m_pcNext) {
    CMeshRenderConfig* pcConfig = pcNode->GetItem();
    rcStream.Write(pcConfig->m_cName);
    rcStream.Write(
        (uint32)(CompareNames(m_pcActiveRenderConfig, pcConfig) == 0));
    rcStream.Write(pcConfig->m_cStageStates.GetCount());
    for (uint32 i = 0u; i < pcConfig->m_cStageStates.GetCount(); i++) {
      rcStream.Write(pcConfig->m_cStageStates.m_pacList[i].GetCount());
      if (pcConfig->m_cStageStates.m_pacList[i].GetCount())
        rcStream.WriteData(pcConfig->m_cStageStates.m_pacList[i].m_pacList,
                           pcConfig->m_cStageStates.m_pacList[i].GetCount() *
                               sizeof(SMeshState));
    }
    pcConfig->m_cMat.Write(rcStream);
    rcStream.Write(pcConfig->m_cStates.GetCount());
    rcStream.WriteData(pcConfig->m_cStates.m_pacList,
                       pcConfig->m_cStates.GetCount() * sizeof(SMeshState));
  }
  rcStream.Write(m_uReserved);
  rcStream.Write((uint32)m_bDiffuse);
  rcStream.Write(m_uTexCount);
}

// uNum zeroed elements in place of the old ones
// a list of uNum new entries
template <class T>
static inline void SetNew(CVarArray<T>& rcList, uint32 uNum) {
  rcList.Set(uNum, NULL);
}

// empties the states of one stage and makes room for others
static inline void SetNewStates(CMeshRenderConfig* pcConfig, uint32 uStage,
                                uint32 uNum) {
  pcConfig->m_cStageStates[uStage].Set(uNum, NULL);
}

// reads a texture stage from a file
static inline void ReadStage(CGfxMatStage* pcStage, CDataStream& rcStream) {
  pcStage->Read(rcStream);
}

// Lists, their elements and the active configuration as the readers use them:
// 2.9.2 goes through the list's functions, which counts for what the compiler
// expands.
#if AOA_VERSION >= AOA_2_9_2
#define LIST_OF(cList) (cList).GetList()
#define ITEM_OF(cList, uIndex) (cList)[uIndex]
#define ACTIVE_CONFIG GetActiveConfig()
#else
#define LIST_OF(cList) (cList).m_pacList
#define ITEM_OF(cList, uIndex) (cList).m_pacList[uIndex]
#define ACTIVE_CONFIG m_pcActiveRenderConfig
#endif

// FUNCTION: AOA_2_8_0 0x4FF490
// ?Read@CGfxMesh@@UAEXAAVCDataStream@@@Z
void CGfxMesh::Read(CDataStream& rcStream) {
  uint32 i;
  CGfxItemBase::Read(rcStream);
  uint32 uDataID;
  rcStream.Read(uDataID);
  // the forms of older files
  if (uDataID != GFXMESH_DATAID) {
    rcStream.Rewind(sizeof(uDataID));
    ReadOld(rcStream, 0u);
    return;
  }
  uint32 uVersion;
  rcStream.Read(uVersion);
  if (VERSION_MAJOR(uVersion) != VERSION_MAJOR(GFXMESH_VERSION)) {
    ReadOld(rcStream, uVersion);
    return;
  }
  uint32 uMinor = VERSION_MINOR(uVersion);
  // the vertices and triangles
  rcStream.ReadData(&m_cAxes, sizeof(m_cAxes));
  rcStream.Read(m_cMatName);
  uint32 uVertices;
  rcStream.Read(uVertices);
  uint32 uFaces;
  rcStream.Read(uFaces);
  if (uVertices) {
    m_cVertices.SetSize(uVertices);
    if (uMinor >= MESH_VER_VERTEX)
      rcStream.ReadData(m_cVertices.m_pacList,
                        m_cVertices.GetCount() * sizeof(SMeshVertex));
    else {
      CVarArray<SMeshOldVertex> cOld(true);
      cOld.SetSize(uVertices);
      rcStream.ReadData(cOld.GetList(),
                        cOld.GetCount() * sizeof(SMeshOldVertex));
      for (i = 0u; i < uVertices; i++) {
        SMeshOldVertex* psOld = cOld.GetList() + i;
        SMeshVertex& rsVertex = m_cVertices.m_pacList[i];
        rsVertex.m_vPos = psOld->m_vPos;
        rsVertex.m_vNormal = psOld->m_vNormal;
        rsVertex.m_asUV[0] = psOld->m_sUV;
      }
    }
  } else
    m_cVertices.Remove(-1, -1);
  if (uFaces) {
    m_cFaces.SetSize(uFaces);
    rcStream.ReadData(m_cFaces.m_pacList,
#if AOA_VERSION >= AOA_2_9_2
                      m_cFaces.m_uCount * sizeof(SMeshFace));
#else
                      m_cFaces.GetCount() * sizeof(SMeshFace));
#endif
  } else
    m_cFaces.Remove(-1, -1);
  // the ways to draw it: states for each texture stage, a material, and states
  // for all
  m_cConfigs.RemoveAll();
  m_pcActiveRenderConfig = NULL;
  uint32 uConfigs;
  rcStream.Read(uConfigs);
  for (; uConfigs > 0u; uConfigs--) {
    CMeshRenderConfig* pcConfig = m_cConfigs.AddItem();
    rcStream.Read(pcConfig->m_cName);
    uint32 uActive = 0u;
    rcStream.Read(uActive);
    if (uActive == 1u) m_pcActiveRenderConfig = pcConfig;
    uint32 uStages = 0u;
    rcStream.Read(uStages);
    pcConfig->m_cStageStates.Set(uStages, NULL);
    for (i = 0u; i < uStages; i++) {
      uint32 uStates = 0u;
      rcStream.Read(uStates);
      if (uStates) {
#if AOA_VERSION >= AOA_2_9_2
        pcConfig->m_cStageStates[i].Set(uStates, NULL);
        rcStream.ReadData(
            pcConfig->m_cStageStates[i].GetList(),
            pcConfig->m_cStageStates[i].GetCount() * sizeof(SMeshState));
#else
        SetNewStates(pcConfig, i, uStates);
        rcStream.ReadData(
            pcConfig->m_cStageStates.GetList()[i].m_pacList,
            pcConfig->m_cStageStates[i].m_uCount * sizeof(SMeshState));
#endif
      }
    }
    if (uMinor <= MESH_VER_VERTEX) {
      uint32 uMatStages;
      rcStream.Read(uMatStages);
      pcConfig->m_cMat.RemoveStages();
      for (i = 0u; i < uMatStages; i++)
        ReadStage(pcConfig->m_cMat.SetStage(NULL, -1), rcStream);
    } else
      pcConfig->m_cMat.Read(rcStream);
    if (uMinor >= MESH_VER_STATES) {
      uint32 uStates;
      rcStream.Read(uStates);
      pcConfig->m_cStates.Set(uStates, (SMeshState*)rcStream.GetReadPtr(0));
      rcStream.Skip(pcConfig->m_cStates.GetCount() * sizeof(SMeshState));
    }
  }
  // if none is marked as the one in use, the first
  if (!m_pcActiveRenderConfig)
    m_pcActiveRenderConfig =
        m_cConfigs.m_pcFirstNode ? m_cConfigs.m_pcFirstNode->m_pcItem : NULL;
  if (uMinor >= MESH_VER_DIFFUSE) {
    rcStream.Read(m_uReserved);
    uint32 uTemp;
    rcStream.Read(uTemp);
    m_bDiffuse = uTemp != 0u;
    // only in this version the colors stand by themselves
    if (uMinor == MESH_VER_DIFFUSE) {
      CSimpleVarArray<DWORD> cColors;
      rcStream.Read(uTemp);
      if (uTemp) {
        SetNew(cColors, uTemp);
        rcStream.ReadData(LIST_OF(cColors), cColors.GetCount() * sizeof(DWORD));
        for (i = 0u; i < uTemp; i++)
          ITEM_OF(m_cVertices, i).m_sColor = ITEM_OF(cColors, i);
      }
    }
  }
  if (uMinor >= MESH_VER_VERTEX) rcStream.Read(m_uTexCount);
  Update();
  m_dwUnusedA = 0u;
  m_dwUnusedB = 0u;
}

// FUNCTION: AOA_2_8_0 0x4FFDC0
// ??4SGfxColor@@QAEAAU0@K@Z

// reads a named group of faces from a file
#if AOA_VERSION < AOA_2_9_2
static inline void ReadGroup(CMeshGroup& rcGroup, CDataStream& rcStream) {
  rcGroup.m_cName.Read(rcStream);
  uint32 uCount;
  rcStream.Read(uCount);
  rcGroup.m_cFaces.Set(uCount, NULL);
  rcStream.ReadData(rcGroup.m_cFaces.m_pacList,
                    rcGroup.m_cFaces.GetCount() * sizeof(WORD));
}
#endif

// FUNCTION: AOA_2_8_0 0x4FFDF0
// ?ReadOld@CGfxMesh@@QAE_NAAVCDataStream@@I@Z
bool CGfxMesh::ReadOld(CDataStream& rcStream, uint32 uVersion) {
  // the oldest form: groups of faces, of which only the name of the first one's
  // material is kept
  if (uVersion == 0u) {
    uint32 uTemp;
    rcStream.ReadData(&m_cAxes, sizeof(m_cAxes));
    SetAxes(m_cAxes);
    rcStream.Read(uTemp);
    m_cVertices.SetSize(uTemp);
    rcStream.Read(uTemp);
    m_cFaces.SetSize(uTemp);
    uint32 uGroups;
    rcStream.Read(uGroups);
    rcStream.ReadData(m_cVertices.m_pacList,
                      m_cVertices.GetCount() * sizeof(SMeshVertex));
    rcStream.ReadData(m_cFaces.m_pacList,
                      m_cFaces.GetCount() * sizeof(SMeshFace));
    for (uint32 i = 0u; i < uGroups; i++) {
      CMeshGroup cGroup;
#if AOA_VERSION >= AOA_2_9_2
      cGroup.Read(rcStream);
#else
      ReadGroup(cGroup, rcStream);
#endif
      if (i == 0u) m_cMatName = cGroup.m_cName;
    }
    CMatrix cMatrix(true);
    cMatrix.SetIdentity();
    m_cNode.SetMatrix(&cMatrix, true);
    Update();
    return true;
  }
  // the next one: a material name, and a single set of texture stages
  if (uVersion == VERSION_1_1) {
    uint32 uTemp;
    rcStream.ReadData(&m_cAxes, sizeof(m_cAxes));
    SetAxes(m_cAxes);
    rcStream.Read(m_cMatName);
    rcStream.Read(uTemp);
    m_cVertices.SetSize(uTemp);
    rcStream.Read(uTemp);
    m_cFaces.SetSize(uTemp);
    rcStream.ReadData(m_cVertices.m_pacList,
                      m_cVertices.GetCount() * sizeof(SMeshVertex));
    rcStream.ReadData(m_cFaces.m_pacList,
                      m_cFaces.GetCount() * sizeof(SMeshFace));
    // it becomes the only configuration
    m_cConfigs.RemoveAll();
    CMeshConfigNode* pcNode = m_cConfigs.AddNode();
    SetActiveConfig(pcNode->GetItem());
    ACTIVE_CONFIG->m_cName.Set("SimpleTextured");
    rcStream.Read(uTemp);
    ACTIVE_CONFIG->m_cMat.RemoveStages();
    for (uint32 i = 0u; i < uTemp; i++)
      ReadStage(m_pcActiveRenderConfig->m_cMat.SetStage(NULL, -1), rcStream);
    // the states of each stage
    uint32 uStages;
    rcStream.Read(uStages);
    SetNew(m_pcActiveRenderConfig->m_cStageStates, uStages);
    for (i = 0u; i < uStages; i++) {
      uint32 uStates;
      rcStream.Read(uStates);
      if (uStates) {
        SetNew(m_pcActiveRenderConfig->m_cStageStates[i], uStates);
        rcStream.ReadData(LIST_OF(m_pcActiveRenderConfig->m_cStageStates[i]),
                          m_pcActiveRenderConfig->m_cStageStates[i].GetCount() *
                              sizeof(SMeshState));
      }
    }
    Update();
    return true;
  }
  m_dwUnusedA = 0u;
  m_dwUnusedB = 0u;
  return false;
}

// FUNCTION: AOA_2_8_0 0x500500
// ??0CMeshNamed@@QAE@PBD@Z
// FUNCTION: AOA_2_8_0 0x500550
// ??1CMeshGroup@@QAE@XZ

// the lengths of a face's sides
static inline void SetLengths(SMeshPlane* psPlane) {
  psPlane->m_fLength1 = psPlane->m_vSide1.GetLen();
  psPlane->m_fLength2 = psPlane->m_vSide2.GetLen();
  psPlane->m_fLength3 = psPlane->m_vSide3.GetLen();
}

// a side of a face, from one corner to the next
static inline void SetSide(CVector& rvSide, const CVector& rvTo,
                           const CVector& rvFrom) {
  rvSide.SetDiff(rvTo, rvFrom);
}

// copies a corner of a face
#if AOA_VERSION >= AOA_2_9_2
#define SET_CORNER(vCorner, vPos) vCorner = vPos
#else
static inline void SetCorner(CVector& rvCorner, const CVector& rvPos) {
  rvCorner = rvPos;
}
#define SET_CORNER(vCorner, vPos) SetCorner(vCorner, vPos)
#endif

#if AOA_VERSION < AOA_2_9_2
// the lengths of a face's sides, and which one is the longest
static inline void MeasureSides(SMeshFace* psFace, const CVector& rvA,
                                const CVector& rvB, const CVector& rvC) {
  psFace->m_afLength[0] = Distance(rvA, rvB);
  psFace->m_afLength[1] = Distance(rvC, rvB);
  psFace->m_afLength[2] = Distance(rvA, rvC);
  psFace->m_iLongest = 0;
  if (psFace->m_afLength[1] > psFace->m_afLength[0]) psFace->m_iLongest = 1;
  if (psFace->m_afLength[2] > psFace->m_afLength[psFace->m_iLongest])
    psFace->m_iLongest = 2;
}
#endif

// FUNCTION: AOA_2_8_0 0x5005C0
// ?UpdatePlane@CGfxMesh@@QAE?AVCVector@@G@Z
CVector CGfxMesh::UpdatePlane(WORD wFace) {
  SMeshFace* psFace = &m_cFaces.m_pacList[wFace];
  CVector vA;
  CVector vC;
  CVector vB;
  vA = m_cVertices.m_pacList[psFace->m_awVertex[0]].m_vPos;
  vB = m_cVertices.m_pacList[psFace->m_awVertex[1]].m_vPos;
  vC = m_cVertices.m_pacList[psFace->m_awVertex[2]].m_vPos;
#if AOA_VERSION >= AOA_2_9_2
  int iLongest = psFace->MeasureSides(vA, vB, vC);
#else
  MeasureSides(psFace, vA, vB, vC);
  psFace->m_vUnusedNormal.Clear();
  int iLongest = psFace->m_iLongest;
#endif
  SMeshPlane* psPlane = &m_cPlanes.m_pacList[wFace];
  // the direction that the face looks in
  CVector& rvNormal = psPlane->m_vNormal;
  rvNormal = vC - vB;
  rvNormal.CrossWith(vA - vB);
  rvNormal.NormalizeLen();
  // two corners and the sides from them, chosen by which side is the longest
  switch (iLongest) {
    case 0:
      SET_CORNER(psPlane->m_vCorner, vA);
      psPlane->m_vSide1.SetDiff(vB, vA);
      psPlane->m_vSide2.SetDiff(vC, vA);
      SET_CORNER(psPlane->m_vCorner2, vC);
      psPlane->m_vSide3.SetDiff(vB, vC);
      break;
    case 1:
      SET_CORNER(psPlane->m_vCorner, vC);
      psPlane->m_vSide1.SetDiff(vB, vC);
      psPlane->m_vSide2.SetDiff(vA, vC);
      SET_CORNER(psPlane->m_vCorner2, vA);
      psPlane->m_vSide3.SetDiff(vB, vA);
      break;
    case 2:
      SET_CORNER(psPlane->m_vCorner, vA);
      psPlane->m_vSide1.SetDiff(vC, vA);
      SetSide(psPlane->m_vSide2, vB, vA);
      SET_CORNER(psPlane->m_vCorner2, vB);
      SetSide(psPlane->m_vSide3, vC, vB);
      break;
    default:
#line 1393
      AOA_ASSERT(false);
  }
  SetLengths(psPlane);
  return rvNormal;
}

// the same as CVector::Dot, added up in the order that the compiler likes
static inline float DotOf(const CVector& rvA, const CVector& rvB) {
  return rvA.x * rvB.x + rvA.y * rvB.y + rvA.z * rvB.z;
}

// FUNCTION: AOA_2_8_0 0x5009D0
// ?SetDiff@CVector@@QAEXABV1@0@Z

// DotOf with the terms added in another order
static inline float DotXZY(const CVector& rvA, const CVector& rvB) {
  return (rvA.x * rvB.x + rvA.z * rvB.z) + rvA.y * rvB.y;
}

// and by way of a pointer
static inline float DotXZYParts(const CVector* pvA, const CVector& rvB) {
  return ((pvA->x * rvB.x) + pvA->z * rvB.z) + (pvA->y * rvB.y);
}

// DotOf with the last product in brackets
static inline float DotXYZ(const CVector& rvA, const CVector& rvB) {
  return (rvA.x * rvB.x + rvA.y * rvB.y) + (rvA.z * rvB.z);
}

// turns a direction back out of a matrix
static inline void TurnBack(const CMatrix* pcMatrix, CVector& rvVec) {
  float fX = rvVec.x;
  float fY = rvVec.y;
  float fZ = rvVec.z;
  rvVec.Set((pcMatrix->m_vRight.x * fX) + (pcMatrix->m_vRight.y * fY) +
                (pcMatrix->m_vRight.z * fZ),
            (pcMatrix->m_vUp.x * fX) + (pcMatrix->m_vUp.y * fY) +
                (pcMatrix->m_vUp.z * fZ),
            (pcMatrix->m_vDir.x * fX) + (pcMatrix->m_vDir.y * fY) +
                (pcMatrix->m_vDir.z * fZ));
}

// FUNCTION: AOA_2_8_0 0x500A00
// ?HitTest@CGfxMesh@@UAE_NABVCVector@@0MPAVCGfxHitTest@@@Z
bool CGfxMesh::HitTest(const CVector& rvStart, const CVector& rvDir,
                       float fMaxDist, CGfxHitTest* pcTest) {
  CVector vStart = rvStart;
  CVector vDir = rvDir;
  ToLocalPos(&vStart.x, &vStart.y, &vStart.z);
  TurnBack(GetWorldMatrix(), vDir);
  if (!CGfxItemBase::HitTest(vStart, vDir, fMaxDist, pcTest)) return false;
  if (pcTest->IsEllipsoid()) {
    CVector vHit;
    if (m_cBox.HitEllipsoid(&vHit, vStart, vDir, fMaxDist, true) == 0.0f)
      return false;
    SGfxHit* psHit =
        &pcTest->m_cHitItemList.m_pacList[pcTest->m_cHitItemList.AddNew(1u)];
    psHit->m_vPos = vHit;
    psHit->pcGfxItem = this;
    return true;
  }
  if (pcTest->IsSpheresOnly()) {
    SGfxHit* psHit = &pcTest->m_cHitItemList[0u];
    float fRoot = sqrtf(psHit->m_fDist);
    psHit->m_vPos = vDir * fRoot + vStart;
    psHit->pcGfxItem = this;
    return true;
  }

  // does the ray go through the box, widened by its own radius?
  CVector vFrom;
  CVector vTo;
  vFrom = vStart;
  vTo = vDir * fMaxDist + vStart;
  float fRadius = pcTest->m_fRadius;
  if (fRadius != 0.0f) {
    CGfxBox cBox(m_cBox);
    cBox.Inflate(fRadius, fRadius, fRadius);
    if (!cBox.CrossesLine(vTo, vFrom)) return false;
  } else if (!m_cBox.CrossesLine(vTo, vFrom))
    return false;
  if (m_fRadius < pcTest->m_fBoxRadius) {
    SGfxHit* psHit =
        &pcTest->m_cHitItemList.m_pacList[pcTest->m_cHitItemList.AddNew(1u)];
    psHit->pcGfxItem = this;
    // (z is not squared in the original)
    psHit->m_fDist = vStart.x * vStart.x + vStart.y * vStart.y + vStart.z +
                     vStart.z - m_fRadius;
    return true;
  }

  // then the first triangle of the list that it meets from the front
  float& rfX = vDir.x;
  float& rfY = vDir.y;
  float& rfZ = vDir.z;
  rfX = vTo.x - vFrom.x;
  rfY = vTo.y - vFrom.y;
  rfZ = vTo.z - vFrom.z;
  float fLen = vDir.GetLenDot();
  vDir /= fLen;
  for (int i = 0; i < (int)m_cFaces.m_uCount; i++) {
    SMeshPlane* psPlane = m_cPlanes.GetList() + i;
    const CVector& rvNormal = psPlane->m_vNormal;
    if (DotXYZ(vDir, rvNormal) < 0.0f) {
      CVector vRel;
      float fLength1 = psPlane->m_fLength1;
      float fLength2 = psPlane->m_fLength2;
      float fLength3 = psPlane->m_fLength3;
      vRel.SetDiff(vFrom, psPlane->m_vCorner);
      float fDist = DotOf(vRel, rvNormal);
      if (Abs(fDist) > fLen) continue;
      // the point where it goes through the plane of the triangle
      CVector vDown = rvNormal;
      vDown *= -fDist;
      float fDown = DotXYZ(vDown, vDir);
      if (fDown <= 0.0f) continue;
      fDist = fDist / (fDown / fDist);
      if (fDist > fLen) continue;
      CVector vHit = vDir;
      vHit *= fDist;
      vHit += vFrom;
      vRel.SetDiff(vHit, psPlane->m_vCorner);
      // it lies in the triangle when it lies along its sides and the angles
      // to them fit into its corners
      float fAlong1 = DotOf(psPlane->m_vSide1, vRel);
      if (fAlong1 < 0.0f || fLength1 * fLength1 < fAlong1) continue;
      float fAlong2 = DotOf(vRel, psPlane->m_vSide2);
      if (fAlong2 < 0.0f) continue;
      if (fLength2 * fLength2 < fAlong2) {
        CVector vRel2;
        vRel2.SetDiff(vHit, psPlane->m_vCorner2);
        float fAlong3 = DotOf(vRel2, psPlane->m_vSide3);
        if (fAlong3 < 0.0f || fLength3 * fLength3 < fAlong3) continue;
        float fBack = -DotXZY(vRel2, psPlane->m_vSide1);
        float fCos = (fBack / fLength1 + fAlong3 / fLength3) /
                         sqrtf(DotOf(vRel2, vRel2)) -
                     1.0f;
        CVector vBack;
        vBack.Set(-psPlane->m_vSide1.x, -psPlane->m_vSide1.y,
                  -psPlane->m_vSide1.z);
        float fCorner = DotOf(vBack, psPlane->m_vSide3) / (fLength3 * fLength1);
        if (fCos < fCorner || fCos > 1.0) continue;
      }
      float fCos =
          (fAlong2 / fLength2 + fAlong1 / fLength1) / sqrtf(DotOf(vRel, vRel)) -
          1.0f;
      const CVector& rvSide1 = psPlane->m_vSide1;
      const CVector& rvSide2 = psPlane->m_vSide2;
      float fCorner = DotXZYParts(&rvSide2, rvSide1) / (fLength2 * fLength1);
      if (fCos < fCorner || fCos > 1.0) continue;
      SGfxHit* psHit =
          &pcTest->m_cHitItemList.m_pacList[pcTest->m_cHitItemList.AddNew(1u)];
      psHit->pcGfxItem = this;
      psHit->m_fDist = fDist;
      if (pcTest->WantsDetails()) {
        psHit->m_bHasPoint = true;
        psHit->m_vLocalNormal = rvNormal;
        psHit->m_vPos = vHit;
      }
      return true;
    }
  }
  return false;
}

// The product of two vectors, z last.
static inline float DotFlatFirst(const CVector& a, const CVector& b) {
  return (a.x * b.x + a.y * b.y) + a.z * b.z;
}

// and x last
static inline float DotXLast(const CVector& a, const CVector& b) {
  return (a.y * b.y + a.z * b.z) + a.x * b.x;
}

// the dot product, z first
static inline float DotFromZ(const D3DVECTOR& rvA, const D3DVECTOR& rvB) {
  return ((float)(rvA.z * rvB.z) + rvA.y * rvB.y) + rvA.x * rvB.x;
}

// FUNCTION: AOA_2_8_0 0x501280
// ?Touches@CGfxMesh@@QAE_NPAPAVCVector@@0HPAUSGfxTouch@@@Z
bool CGfxMesh::Touches(CVector** apvFrom, CVector** apvTo, int iLines,
                       SGfxTouch* psTouch) {
  CVector avDir[TOUCH_LINES];
  float afLen[TOUCH_LINES];
  CVector avRel[TOUCH_LINES];

  psTouch->m_bHasNormal = false;
  int iFaces = m_cFaces.GetCount();
  // the lines from this mesh, as directions with a length
  for (int i = 0; i < iLines; i++) {
    avRel[i] = *apvFrom[i] - m_cNode.GetPos();
    avDir[i] = *apvTo[i] - *apvFrom[i];
    afLen[i] = avDir[i].GetLen();
    avDir[i].DivideBy(afLen[i]);
    if (afLen[i] <= 0.0f) return false;
  }
  CVector vWay;
  vWay = *apvTo[TOUCH_MIDDLE_LINE] - *apvFrom[TOUCH_MIDDLE_LINE];
  avDir[TOUCH_MIDDLE_LINE] = vWay;
  afLen[TOUCH_MIDDLE_LINE] = vWay.GetLen();

  // as in HitTest, but only triangles that face the way
  for (int iFace = 0; iFace < iFaces; iFace++) {
    SMeshPlane* psPlane = &m_cPlanes.m_pacList[iFace];
    const CVector& rvNormal = psPlane->m_vNormal;
    if (afLen[TOUCH_MIDDLE_LINE] == 0.0f || vWay.Dot(rvNormal) < 0.0f) {
      CVector vSide1, vSide2, vSide3;
      vSide1 = psPlane->m_vSide1;
      vSide2 = psPlane->m_vSide2;
      vSide3 = psPlane->m_vSide3;
      float fLength2 = psPlane->m_fLength2;
      float fLength3 = psPlane->m_fLength3;
      float fLength1 = psPlane->m_fLength1;
      for (int iLine = 0; iLine < iLines; iLine++) {
        CVector vStart = avRel[iLine] - psPlane->m_vCorner;
        float fDist = (vStart.x * rvNormal.x + vStart.y * rvNormal.y) +
                      vStart.z * rvNormal.z;
        if (Abs(fDist) > afLen[iLine]) continue;
        CVector vDown = rvNormal;
        vDown *= -fDist;
        float fDown = vDown.Dot(avDir[iLine]);
        if (fDown < 0.0f) continue;
        float fRate = fDown / fDist;
        float fWay = fDist / fRate;
        if (fWay > afLen[iLine]) continue;
        CVector vHit = avDir[iLine];
        vHit *= fWay;
        vHit += avRel[iLine];
        CVector vRel;
        vRel = vHit - psPlane->m_vCorner;
        float fAlong1 = DotFromZ(vRel, vSide1);
        if (fAlong1 < 0.0f || fLength1 * fLength1 < fAlong1) continue;
        float fAlong2 = vRel.Dot(vSide2);
        if (fAlong2 < 0.0f) continue;
        if (fLength2 * fLength2 < fAlong2) {
          CVector vRel2;
          vRel2 = vHit - psPlane->m_vCorner2;
          float fAlong3 = vSide3.Dot(vRel2);
          if (fAlong3 < 0.0f || fLength3 * fLength3 < fAlong3) continue;
          float fBack = -DotFromZ(vRel2, vSide1);
          float fCos = (fBack / fLength1 + fAlong3 / fLength3) /
                           sqrtf(DotFlatFirst(vRel2, vRel2)) -
                       1.0f;
          CVector vBack;
          vBack.Set(-vSide1.x, -vSide1.y, -vSide1.z);
          float fCorner = DotXLast(vSide3, vBack) / (fLength1 * fLength3);
          if (fCos < fCorner || fCos > 1.0) continue;
        }
        float fCos = (fAlong1 / fLength1 + fAlong2 / fLength2) /
                         sqrtf(DotFlatFirst(vRel, vRel)) -
                     1.0f;
        float fCorner = DotFromZ(vSide2, vSide1) / (fLength1 * fLength2);
        if (fCos < fCorner || fCos > 1.0) continue;
        if (psTouch->m_bNormal != false) {
          psTouch->m_bHasNormal = true;
          psTouch->m_vPos = vHit;
          psTouch->m_vLocalNormal = rvNormal;
        }
        return true;
      }
    }
  }
  return false;
}

// TEMPLATE: AOA_2_8_0 0x501A70
// ?Set@?$CVarArray@G@@QAEXIPBG@Z

// Compiled from the headers (template members):
// TEMPLATE: AOA_2_8_0 0x501BB0
// ?AddNode@?$CLinkIDList@VCMeshRenderConfig@@I@@QAEPAV?$CLinkIDNode@VCMeshRenderConfig@@I@@XZ
// TEMPLATE: AOA_2_8_0 0x501D70
// ??1?$CVarArray@VCMeshStageStates@@@@QAE@XZ
// SYNTHETIC: AOA_2_8_0 0x501DB0
// ??_G?$CLinkIDNode@VCMeshRenderConfig@@I@@UAEPAXI@Z
// VTABLE: AOA_2_8_0 0x59ED38
// class CLinkIDNode<CMeshRenderConfig, unsigned int>
// FUNCTION: AOA_2_8_0 0x501EE0
// ??1CMeshRenderConfig@@QAE@XZ
// TEMPLATE: AOA_2_8_0 0x501F70
// ?Add@?$CVarArray@USMeshState@@@@QAEIIPBUSMeshState@@@Z
// TEMPLATE: AOA_2_8_0 0x5020C0
// ?Remove@?$CVarArray@VCMeshStageStates@@@@QAEXJJ@Z
// TEMPLATE: AOA_2_8_0 0x502220
// ?Add@?$CVarArray@VCMeshStageStates@@@@QAEIIPBVCMeshStageStates@@@Z
// TEMPLATE: AOA_2_8_0 0x502480
// ?Remove@?$CVarArray@USMeshVertex@@@@QAEXJJ@Z
// TEMPLATE: AOA_2_8_0 0x502570
// ?Add@?$CVarArray@USMeshVertex@@@@QAEIIPBUSMeshVertex@@@Z
// TEMPLATE: AOA_2_8_0 0x502730
// ?Remove@?$CVarArray@USMeshFace@@@@QAEXJJ@Z
// TEMPLATE: AOA_2_8_0 0x502820
// ?Add@?$CVarArray@USMeshFace@@@@QAEIIPBUSMeshFace@@@Z
// TEMPLATE: AOA_2_8_0 0x5029B0
// ?Remove@?$CVarArray@USMeshPlane@@@@QAEXJJ@Z
// TEMPLATE: AOA_2_8_0 0x502AD0
// ?Add@?$CVarArray@USMeshPlane@@@@QAEIIPBUSMeshPlane@@@Z
// TEMPLATE: AOA_2_8_0 0x5019D0
// ?Set@?$CVarArray@USMeshState@@@@QAEXIPBUSMeshState@@@Z
// TEMPLATE: AOA_2_8_0 0x501A10
// ?Set@?$CVarArray@VCMeshStageStates@@@@QAEXIPBVCMeshStageStates@@@Z
// TEMPLATE: AOA_2_8_0 0x502DB0
// ?Remove@?$CVarArray@USMeshOldVertex@@@@QAEXJJ@Z
// TEMPLATE: AOA_2_8_0 0x502EA0
// ?Add@?$CVarArray@USMeshOldVertex@@@@QAEIIPBUSMeshOldVertex@@@Z
#if AOA_VERSION >= AOA_2_9_2
// TEMPLATE: AOA_2_9_2 0x54CD40
// ??4?$CVarArray@USMeshState@@@@QAEAAV0@ABV0@@Z
// TEMPLATE: AOA_2_9_2 0x54CE80
// ??0?$CLinkIDNode@VCMeshRenderConfig@@I@@QAE@PAV?$CLinkIDList@VCMeshRenderConfig@@I@@@Z
// TEMPLATE: AOA_2_9_2 0x54D2D0
// ?Set@?$CVarArray@USMeshPlane@@@@QAEXIPBUSMeshPlane@@@Z
#endif

// only in 2.9.2 at a place of their own
// FUNCTION: AOA_2_9_2 0x50F1E0
// ??0SMeshUV@@QAE@XZ

#if AOA_VERSION >= AOA_2_9_2
// here and not in the header, where one more name turns functions of other
// files
typedef char CGfxMeshSizeCheck[sizeof(CGfxMesh) == 0x298u &&
                                       sizeof(SMeshVertex) == 0x40u &&
                                       sizeof(SMeshFace) == 0x24u &&
                                       sizeof(SMeshPlane) == 0x54u &&
                                       sizeof(CMeshRenderConfig) == 0x78u
                                   ? 1
                                   : -1];
#endif
