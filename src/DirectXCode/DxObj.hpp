// Direct3D objects: the meshes and boxes of a model (original:
// D:\dv\aoa\Src\DirectXCode\DxObj.cpp, 0x53B5B0-0x53CF66). CDxObj, CDxObjMgr,
// AddRef and m_bContentCreated are the original's names.
#ifndef DXOBJ_HPP
#define DXOBJ_HPP

#include "DxBox.hpp"
#include "DxMesh.hpp"
#if AOA_VERSION < AOA_2_9_2
#include "GfxObj.hpp"
#endif
#include "PtrDList.hpp"

class CGfxObj;
class CDxObjMgr;

// what CDxObj::GetKind returns
#define DXOBJ_PLAIN 0
#define DXOBJ_CAP_SHIP 1  // CDxCapShipMesh

// Numbers the objects.
struct SDxObjId {
  SDxObjId() {
    m_iId = s_iNextId;
    s_iNextId++;
  }

  int m_iId;
  static int s_iNextId;  // 0x5DE2CC
};

// VTABLE: AOA_2_8_0 0x59F4E4
class CDxObj : public CLifeLinkItem, public CGfxNamed {
 public:
  enum { ceLinkGfxObj = 0x51870006 };  // from the object to its model

  CDxObj();           // 0x53B5B0
  virtual ~CDxObj();  // 0x53B750
  virtual void OnUnlink(unsigned long dwOwnerId, unsigned long dwData,
                        bool bByPartner);  // 0x53B940
  virtual void OnLink(unsigned long dwOwnerId, unsigned long dwData,
                      bool bByPartner);          // 0x53B940 (folded)
  virtual int GetKind() { return DXOBJ_PLAIN; }  // 0x53B720
  // pcObj is the one to draw, if it is linked to this; with NULL each is
  virtual void Draw(IDirect3DDevice7* piDevice, CGfxObj* pcObj,
                    DWORD dwFlags);      // 0x53C0C0
  virtual void OnFrame(DWORD dwView) {}  // 0x44E7F0

  void Show(bool bShow);           // 0x53B950
  void SetGfxObj(CGfxObj* pcObj);  // 0x53B980
  void RemoveMeshes();             // 0x53BB30
  void RemoveCams();               // 0x53BBE0
  void RemoveLights();             // 0x53BC10
  // makes the meshes and boxes; bMaterials gives them their look, and dwFVF
  // is their vertex format, 0 for one that fits each
  void Build(CGfxObj* pcObj, bool bMaterials, DWORD dwFVF);  // 0x53BC50

#if AOA_VERSION >= AOA_2_9_2
  void SetSurface(CDx3DSurface* pcSurface);  // 2.9.2: 0x568650
#else
  void SetSurface(CDx3DSurface* pcSurface) {
    if (m_pc3DSurface != pcSurface) m_pc3DSurface = pcSurface;
  }
#endif
  CStr& GetName() { return m_cName; }
  void SetName(const CStr& rcName) { m_cName = rcName; }
#if AOA_VERSION >= AOA_2_9_2
  CDxMesh* AddMesh(const CStr& rcName);  // 2.9.2: 0x568830
  CDxBox* AddBox(const CStr& rcName);    // 2.9.2: 0x568900
  void Clear();                          // 2.9.2: 0x568670
#else
  CDxMesh* AddMesh(CGfxMesh* pcMesh) {
    CDxMesh* pcDxMesh;
    if (pcMesh->m_cName.IsEmpty())
      pcDxMesh = m_pcMeshMgr->Add();
    else
      pcDxMesh = m_pcMeshMgr->Add(pcMesh->m_cName, false);
    m_cMeshes.Add(pcDxMesh);
    return pcDxMesh;
  }
  void Clear() {
    RemoveMats();
    RemoveCams();
    RemoveLights();
    RemoveMeshes();
    m_bContentCreated = false;
  }
#endif
  int GetMeshCount() { return m_cMeshes.GetCount(); }
  CDxMesh* GetMesh(int iMesh) { return m_cMeshes[iMesh]; }
#if AOA_VERSION >= AOA_2_9_2
  void RemoveMats();  // 2.9.2: 0x5689F0
#else
  void RemoveMats() {
    for (int i = 0, iCount = m_cMats.GetCount(); i < iCount; i++)
      m_pcMatMgr->Remove(m_cMats[i]);
    m_cMats.RemoveAll();
  }
#endif
  void SetCamMgr(class CDxCamMgr* pcMgr) { m_pcCamMgr = pcMgr; }
  void SetLightMgr(class CDxLightMgr* pcMgr) { m_pcLightMgr = pcMgr; }
  void SetMatMgr(CDxMatMgr* pcMgr) { m_pcMatMgr = pcMgr; }
  void SetImageMgr(CDxImageMgr* pcMgr) { m_pcImageMgr = pcMgr; }
  void SetMeshMgr(CDxMeshMgr* pcMgr) { m_pcMeshMgr = pcMgr; }
  void SetCheckDrawn(bool bOn) { m_bCheckDrawn = bOn; }
  void SetHideBoxes(bool bOn) { m_bHideBoxes = bOn; }

  SDxObjId m_sId;          // +0x2C
  bool m_bContentCreated;  // +0x30
  bool m_bShown;           // +0x31 passed on to the meshes
  bool m_bCheckDrawn;      // +0x32 asks each item whether it is drawn
  bool m_bUseMatrix;       // +0x33 passed on to the meshes
  bool m_bHideBoxes;       // +0x34
  bool m_bHideMeshes;      // +0x35
  // the part of the screen that it was drawn on; only build 2.0.0 sets it
  // (Draw)
  SRect m_rcExtents;
  CVarArray<CDxMesh*> m_cMeshes;  // +0x48
  CVarArray<CDxMat*> m_cMats;     // +0x5C
  CVarArray<DWORD> m_cCams;  // +0x70 nothing is ever added to these two; named
  CVarArray<DWORD> m_cLights;    // +0x84 after the order of the managers below
  CLinkIDList<CDxBox> m_cBoxes;  // +0x98
  CDx3DSurface* m_pc3DSurface;   // +0xA8 the next ones come from the manager
  CDxMeshMgr* m_pcMeshMgr;       // +0xAC
  CDxMatMgr* m_pcMatMgr;         // +0xB0
  class CDxCamMgr* m_pcCamMgr;   // +0xB4
  class CDxLightMgr* m_pcLightMgr;
  CDxImageMgr* m_pcImageMgr;  // +0xBC
};

typedef CPtrDNode<CDxObj> CDxObjNode;

class CDxObjMgr : public CPtrDataList<CDxObj> {
 public:
  CDxObjMgr();   // 0x53C350
  ~CDxObjMgr();  // 0x53C370

  void SetSurface(CDx3DSurface* pcSurface);  // 0x53C420
  void RemoveUnused();                       // 0x53C450 those without a model
  void Remove(CDxObj* pcDxObj);              // 0x53C4C0
  void OnFrame(DWORD dwView);                // 0x53C500
  void RemoveAll();                          // 0x53C530
  CDxObj* Find(const CStr& rcName);          // 0x53C5E0
  CDxObj* Add(const CStr& rcName);           // 0x53C690
  // the object with the model's name, made if there is none; with bNew also
  // if that one has a model already
  CDxObj* AddRef(CGfxObj* pcObj, bool bNew);  // 0x53C750
  void Add(CDxObj* pcDxObj);                  // 0x53C8B0

#if AOA_VERSION >= AOA_2_9_2
  CDxObjNode* FindName(const CStr& rcName);  // 2.9.2: 0x569210
#else
  CDxObjNode* FindName(const CStr& rcName) {
    if (m_pcCurrent && m_pcCurrent->m_pcItem->GetName() == rcName)
      return m_pcCurrent;
    for (CDxObjNode* pcNode = m_pcFirstNode; pcNode;
         pcNode = pcNode->m_pcNext) {
      if (pcNode->GetItem()->GetName().Compare(rcName.Str(), false)) {
        m_pcCurrent = pcNode;
        break;
      }
    }
    return pcNode;
  }
#endif
  void RemoveNode(CDxObjNode* pcNode) {
    if (pcNode) {
      if (m_pcCurrent == pcNode) m_pcCurrent = NULL;
      pcNode->DeleteNode();
    }
  }

  CDxObjNode* m_pcCurrent;          // +0x10 the last one found
  CDx3DSurface* m_pc3DSurface;      // +0x14 the next ones are for the objects
  CDxMeshMgr* m_pcMeshMgr;          // +0x18
  CDxMatMgr* m_pcMatMgr;            // +0x1C
  class CDxCamMgr* m_pcCamMgr;      // +0x20
  class CDxLightMgr* m_pcLightMgr;  // +0x24
  CDxImageMgr* m_pcImageMgr;        // +0x28
};

#if AOA_VERSION < AOA_2_9_2  // its sizes are checked in the .cpp
typedef char
    CDxObjSizeCheck[sizeof(CDxObj) == 0xC0u && sizeof(CDxObjMgr) == 0x2Cu ? 1
                                                                          : -1];
#endif

#endif
