// Direct3D objects: the meshes and boxes of a model (original:
// D:\dv\aoa\Src\DirectXCode\DxObj.cpp, 0x53b5b0-0x53cf66). CDxObj, CDxObjMgr,
// AddRef and m_bContentCreated are the original's names; the others are
// placeholders.
#ifndef DXOBJ_HPP
#define DXOBJ_HPP

#include "DxMesh.hpp"
#include "DxBox.hpp"
#include "PtrDList.hpp"
#include "GfxObj.hpp"

class CDxObjMgr;

// Numbers the objects.
struct SDxObjId
{
    SDxObjId()
    {
        m_iId = s_iNextId;
        s_iNextId++;
    }

    int m_iId;
    static int s_iNextId;           // 0x5de2cc
};

// VTABLE: AOA_2_8_0 0x59f4e4
class CDxObj : public CLifeLinkItem, public CGfxNamed
{
public:
    enum { ceLinkGfxObj = 0x51870006 };     // from the object to its model

    CDxObj();                                       // 0x53b5b0
    virtual ~CDxObj();                              // 0x53b750
    virtual void OnUnlink(unsigned long dwOwnerId, unsigned long dwData, bool bLast);   // 0x53b940
    virtual void OnLink(unsigned long dwOwnerId, unsigned long dwData, bool bLast);     // 0x53b940 (folded)
    virtual int Unknown5() { return 0; }            // 0x53b720
    // pcObj is the one to draw, if it is linked to this; with NULL each is
    virtual void Draw(IDirect3DDevice7* piDevice, CGfxObj* pcObj, DWORD dwFlags);   // 0x53c0c0
    virtual void Unknown7(DWORD dwArg) {}           // 0x44e7f0

    void Show(bool bShow);                          // 0x53b950
    void SetGfxObj(CGfxObj* pcObj);                 // 0x53b980
    void RemoveMeshes();                            // 0x53bb30
    void RemoveUnk70();                             // 0x53bbe0
    void RemoveUnk84();                             // 0x53bc10
    // makes the meshes and boxes; bMaterials gives them their look, and dwFVF
    // is their vertex format, 0 for one that fits each
    void Build(CGfxObj* pcObj, bool bMaterials, DWORD dwFVF);   // 0x53bc50

    void SetSurface(CDx3DSurface* pcSurface)
    {
        if (m_pc3DSurface != pcSurface)
            m_pc3DSurface = pcSurface;
    }
    CStr& GetName() { return m_cName; }
    void SetName(const CStr& rcName) { m_cName = rcName; }
    CDxMesh* AddMesh(CGfxMesh* pcMesh)
    {
        CDxMesh* pcDxMesh;
        if (pcMesh->m_cName.IsEmpty())
            pcDxMesh = m_pcMeshMgr->Add();
        else
            pcDxMesh = m_pcMeshMgr->Add(pcMesh->m_cName, false);
        m_cMeshes.Add(pcDxMesh);
        return pcDxMesh;
    }
    void Clear()
    {
        RemoveMats();
        RemoveUnk70();
        RemoveUnk84();
        RemoveMeshes();
        m_bContentCreated = false;
    }
    int GetMeshCount() { return m_cMeshes.GetCount(); }
    CDxMesh* GetMesh(int iMesh) { return m_cMeshes[iMesh]; }
    void RemoveMats()
    {
        for (int i = 0, iCount = m_cMats.GetCount(); i < iCount; i++)
            m_pcMatMgr->Remove(m_cMats[i]);
        m_cMats.RemoveAll();
    }
    void SetCamMgr(class CDxCamMgr* pcMgr) { m_pcCamMgr = pcMgr; }
    void SetLightMgr(class CDxLightMgr* pcMgr) { m_pcLightMgr = pcMgr; }
    void SetMatMgr(CDxMatMgr* pcMgr) { m_pcMatMgr = pcMgr; }
    void SetImageMgr(CDxImageMgr* pcMgr) { m_pcImageMgr = pcMgr; }
    void SetMeshMgr(CDxMeshMgr* pcMgr) { m_pcMeshMgr = pcMgr; }
    void SetCheckDrawn(bool bOn) { m_bCheckDrawn = bOn; }
    void SetHideBoxes(bool bOn) { m_bHideBoxes = bOn; }

    SDxObjId              m_sId;            // +0x2c
    bool                  m_bContentCreated;    // +0x30
    bool                  m_bShown;         // +0x31 passed on to the meshes
    bool                  m_bCheckDrawn;    // +0x32 asks each item whether it is drawn
    bool                  m_bUseMatrix;     // +0x33 passed on to the meshes
    bool                  m_bHideBoxes;     // +0x34
    bool                  m_bHideMeshes;    // +0x35
    DWORD                 m_adwUnk38[4];
    CVarArray<CDxMesh*>   m_cMeshes;        // +0x48
    CVarArray<CDxMat*>    m_cMats;          // +0x5c
    CVarArray<DWORD>      m_cUnk70;
    CVarArray<DWORD>      m_cUnk84;
    CLinkIDList<CDxBox>   m_cBoxes;         // +0x98
    CDx3DSurface*         m_pc3DSurface;    // +0xa8 the next ones come from the manager
    CDxMeshMgr*           m_pcMeshMgr;      // +0xac
    CDxMatMgr*            m_pcMatMgr;       // +0xb0
    class CDxCamMgr*      m_pcCamMgr;       // +0xb4
    class CDxLightMgr*    m_pcLightMgr;
    CDxImageMgr*          m_pcImageMgr;     // +0xbc
};

typedef CPtrDNode<CDxObj> CDxObjNode;

class CDxObjMgr : public CPtrDataList<CDxObj>
{
public:
    CDxObjMgr();                                    // 0x53c350
    ~CDxObjMgr();                                   // 0x53c370

    void SetSurface(CDx3DSurface* pcSurface);       // 0x53c420
    void RemoveUnused();                            // 0x53c450 those without a model
    void Remove(CDxObj* pcDxObj);                   // 0x53c4c0
    void Unknown7(DWORD dwArg);                     // 0x53c500
    void RemoveAll();                               // 0x53c530
    CDxObj* Find(const CStr& rcName);               // 0x53c5e0
    CDxObj* Add(const CStr& rcName);                // 0x53c690
    // the object with the model's name, made if there is none; with bNew also
    // if that one has a model already
    CDxObj* AddRef(CGfxObj* pcObj, bool bNew);      // 0x53c750
    void Add(CDxObj* pcDxObj);                      // 0x53c8b0

    CDxObjNode* FindName(const CStr& rcName)
    {
        if (m_pcCurrent && m_pcCurrent->m_pcItem->GetName() == rcName)
            return m_pcCurrent;
        for (CDxObjNode* pcNode = m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
        {
            if (pcNode->GetItem()->GetName().Compare(rcName.Str(), false))
            {
                m_pcCurrent = pcNode;
                break;
            }
        }
        return pcNode;
    }
    void RemoveNode(CDxObjNode* pcNode)
    {
        if (pcNode)
        {
            if (m_pcCurrent == pcNode)
                m_pcCurrent = NULL;
            pcNode->DeleteNode();
        }
    }

    CDxObjNode*   m_pcCurrent;      // +0x10 the last one found
    CDx3DSurface* m_pc3DSurface;    // +0x14 the next ones are for the objects
    CDxMeshMgr*   m_pcMeshMgr;      // +0x18
    CDxMatMgr*    m_pcMatMgr;       // +0x1c
    class CDxCamMgr* m_pcCamMgr;    // +0x20
    class CDxLightMgr* m_pcLightMgr;    // +0x24
    CDxImageMgr*  m_pcImageMgr;     // +0x28
};

typedef char CDxObjSizeCheck[sizeof(CDxObj) == 0xc0 && sizeof(CDxObjMgr) == 0x2c ? 1 : -1];

#endif
