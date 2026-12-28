// Direct3D meshes and their list (original:
// D:\dv\aoa\Src\DirectXCode\DxMesh.cpp, 0x536450-0x53932F). CDxMesh,
// DrawPrimitive, m_pcMgr and IsMesh are the original's names.
#ifndef DXMESH_HPP
#define DXMESH_HPP

#include "Dx7Api.hpp"
#include "DxFVF.hpp"
#include "DxMat.hpp"
#include "GfxBox.hpp"
#include "GfxItemBase.hpp"
#include "GfxMesh.hpp"
#include "LifeLinker.hpp"
#include "LinkList.hpp"

class CDxMeshMgr;

// How many use the mesh.
struct SDxMeshUses {
  SDxMeshUses() { m_iCount = 1; }

  void Add() { m_iCount++; }
  void Release() {
    m_iCount--;
    if (m_iCount < 0) m_iCount = 0;
  }

  int m_iCount;
};

// VTABLE: AOA_2_8_0 0x59F424 CDxTexView
// VTABLE: AOA_2_8_0 0x59F438 CLifeLinkItem
class CDxMesh : public CGfxList,
                public CLifeLinkItem,
                public CGfxNamed,
                public CDxTexView {
 public:
  CDxMesh();                                   // 0x536450
  virtual ~CDxMesh();                          // 0x5365A0
  CDxMesh& operator=(const CDxMesh& rcOther);  // 0x536A30

  // each link counts as a use
  virtual void OnUnlink(unsigned long dwOwnerId, unsigned long dwData,
                        bool bByPartner);  // 0x5368F0
  virtual void OnLink(unsigned long dwOwnerId, unsigned long dwData,
                      bool bByPartner);  // 0x536910
  // moves the texture places to the block that the texture got
  virtual void OnFrameAlloc(CDxTex* pcFrame, SDxFrameUse* psUse);  // 0x536920

  void Clear();                             // 0x536790
  void SetMgr(CDxMeshMgr* pcMgr);           // 0x536AE0
  void SetPlaceItem(CGfxItemBase* pcItem);  // 0x536B50
  void SetGfxItem(CGfxItemBase* pcItem);    // 0x537D50
  static void ToD3DMatrix(D3DMATRIX* psOut,
                          const CMatrix* pcMatrix);  // 0x536D20
  static void ToD3DInverse(D3DMATRIX* psOut,
                           const CMatrix* pcMatrix);  // 0x536D90

  // both return the first new one; bFlipV turns the texture upside down
  unsigned int AddVertices(CVarArray<SMeshVertex>& rcVertexList, bool bFlipV,
                           bool bReplace);  // 0x536E80
  unsigned int AddFaces(CVarArray<SMeshFace>& rcFaceList, WORD wFirstVertex,
                        bool bReplace);  // 0x5371E0
  void MakeFaceLines();                  // 0x5372B0
  void MakeFaceCenters();                // 0x537510
  void MakeVertexLines();                // 0x537630
  void SetMaterial(CGfxMat* pcMat);      // 0x537870

  // pcItem gives the look and the place, if it is a mesh; with NULL the mesh
  // is drawn once for each item it is linked to
  void DrawPrimitive(CGfxItemBase* pcItem, IDirect3DDevice7* piDevice,
                     DWORD dwFlags);  // 0x537920
  // copies the mesh; bSetFormat also sets the vertex format for it
  void Build(CGfxMesh* pcMesh, bool bSetFormat);       // 0x537E50
  void BuildEdges(CGfxMesh* pcMesh, bool bSetFormat);  // 0x5380E0
  // only the edges of the triangles that face against rvDir
  void SetFacingEdges(const CVector& rvDir);  // 0x538230
  // texture places as seen along rvDir
  void ProjectTexture(unsigned int uStage, const CVector& rvCenter,
                      const CVector& rvDir, const CVector* pvUp);  // 0x538380

  const CStr& GetName() { return CGfxNamed::m_cName; }
  void SetName(const CStr& rcName) { CGfxNamed::m_cName = rcName; }
  void AddFaceEdges(const SMeshFace& rsFace) {
    WORD* pwIndex = AddIndices(2u, true);
    pwIndex[0] = rsFace.m_awVertex[2];
    pwIndex[1] = rsFace.m_awVertex[0];
    pwIndex = AddIndices(2u, true);
    pwIndex[0] = rsFace.m_awVertex[1];
    pwIndex[1] = rsFace.m_awVertex[2];
    pwIndex = AddIndices(2u, true);
    pwIndex[0] = rsFace.m_awVertex[0];
    pwIndex[1] = rsFace.m_awVertex[1];
  }
#if AOA_VERSION >= AOA_2_9_2
  void RemoveMaterial();  // 2.9.2: 0x56CB00
  // the lines that show the normals; they are made when first needed
  void ShowFaceLines(bool bShow);    // 2.9.2: 0x56D3B0
  void ShowVertexLines(bool bShow);  // 2.9.2: 0x56D400
#endif
  void ReleaseMaterial() {
    if (g_pcGfx && m_pcMat) {
      CDxMat* pcMat = m_pcMat;
      g_pcGfx->m_pcMatMgr->Remove(pcMat);
    }
  }

  // +0x000 CLifeLinker, +0x020 CDxTexView, +0x078 CGfxList, +0x0E0 CGfxNamed
  SDxMeshUses m_sUses;                // +0x0EC
  CDxMeshMgr* m_pcMgr;                // +0x0F0
  CDxMat* m_pcMat;                    // +0x0F4
  CGfxList m_cFaceLines;              // +0x0F8 the normals
  CGfxList m_cVertexLines;            // +0x160
  CGfxBox m_cBox;                     // +0x1C8
  CVarArray<CVector> m_cFaceCenters;  // +0x1F4
  bool m_bObjShown;
  bool m_bUseMatrix;    // +0x209
  bool m_bUseTextures;  // +0x20A
  bool m_bGrown;        // set when vertices were added
};

typedef CLinkIDNode<CDxMesh, unsigned int> CDxMeshNode;

class CDxMeshMgr : public CLinkIDList<CDxMesh> {
 public:
  CDxMeshMgr();    // 0x5386C0
  ~CDxMeshMgr();   // 0x535640 (folded)
  CDxMesh* Add();  // 0x5386E0 named by its number
  // a use of the mesh with that name, which is added if there is none;
  // without bShare always a new one
  CDxMesh* Add(const CStr& rcName, bool bShare);  // 0x5387F0
  // one use less; the mesh goes with the last
  void Remove(CDxMesh* pcDxMesh, CLifeLinker* pcUser);  // 0x538980

  // aim the second texture of the bump mapped meshes at the light
  void ProjectBumpTextures(const CVector* pvEye, CVector vLight,
                           const CVector* pvUp);  // 0x538AB0
  void SortByTexture();  // 0x538D20 brings the meshes of one texture together
  void Draw(IDirect3DDevice7* piDevice);  // 0x538EF0

  // the mesh with that name, first tried where the last one was
#if AOA_VERSION >= AOA_2_9_2
  CDxMeshNode* FindName(const CStr& rcName);  // 2.9.2: 0x56E7C0
#else
  CDxMeshNode* FindName(const CStr& rcName) {
    if (m_pcCurrent && m_pcCurrent->m_pcItem->GetName() == rcName)
      return m_pcCurrent;
    for (CDxMeshNode* pcNode = m_pcFirstNode; pcNode;
         pcNode = pcNode->m_pcNext) {
      if (pcNode->m_pcItem->GetName() == rcName) {
        m_pcCurrent = pcNode;
        break;
      }
    }
    return pcNode;
  }
#endif

  CDxMeshNode* m_pcCurrent;  // +0x10 the last one found
  static int s_iNextName;    // 0x5DE0C0
};

#if AOA_VERSION < AOA_2_9_2  // its sizes are checked in the .cpp
typedef char CDxMeshSizeCheck
    [sizeof(CDxMesh) == 0x20Cu && sizeof(CDxMeshMgr) == 0x14u ? 1 : -1];
#endif

#endif
