// Meshes that are put into the shared vertex lists, moved by the processor
// (original: D:\dv\aoa\src\DirectXCode\DxDynamicMeshMgr.cpp,
// 0x524630-0x526f7f). Placeholder names, except m_cLODList, cMesh, m_uStride
// and the file's.
#ifndef DXDYNAMICMESHMGR_HPP
#define DXDYNAMICMESHMGR_HPP

#include "DxQuad.hpp"
#include "DxFVFGroupMgr.hpp"
#include "../UtilCode/IndexList.hpp"
#include "../UtilCode/RadixSort.hpp"
#include "../UtilCode/UpdateCounter.hpp"
#include "../GfxCode/GfxBox.hpp"

class CGfxDummy;
class CGfxObj;

// Holds the user of a counter.
class CUpdateUserPtr
{
public:
    CUpdateUserPtr(CUpdateUser* pcUser)
    {
        m_pcUser = pcUser;
        m_bOwned = pcUser != NULL;
    }
    ~CUpdateUserPtr()                               // 0x526940
    {
        if (m_bOwned)
            delete m_pcUser;
    }

    bool         m_bOwned;          // +0x00
    CUpdateUser* m_pcUser;          // +0x04
};

class CDxDynamicMesh : public IDxFVFSource
{
public:
    // a version of the mesh for a range of sizes on the screen
    struct SLOD
    {
        CGfxList cMesh;
        float    m_fMinSize;        // +0x68
        float    m_fMaxSize;        // +0x6c
        bool     m_bShown;          // +0x70
        bool     m_bInList;         // +0x71 m_cVertices has it
    };

    enum EScale
    {
        ceScaleNone    = 0,
        ceScaleUniform = 1,         // by the smaller of x and y
        ceScaleFull    = 2
    };

    CDxDynamicMesh();                               // 0x524670
    virtual ~CDxDynamicMesh();                      // 0x524890
    virtual bool Fill(CGfxList* pcList, WORD wFirstVertex, WORD wFirstIndex, WORD wBase,
                      WORD* pwVertices, WORD* pwIndices);       // 0x525a90

    // returns its place in the list; pcMatrix is the mesh's place in the model
    unsigned int AddLOD(CGfxList* pcMesh, CMatrix* pcMatrix, bool bShown);  // 0x5249f0
    void SetScale(float fX, float fY, float fZ);    // 0x524bc0
    // scales the mesh to the size of the box
    void SetSize(const CGfxBox* pcBox, bool bHalfDepth);        // 0x524bf0
    void SetColor(DWORD dwColor);                   // 0x524c70
    // sets the colour, and lowers its alpha with the distance from pvPos
    void SetFading(DWORD dwColor, const CVector* pvPos, float fRange);      // 0x524d00
    // with bNow the vertices are up to date when it returns
    void SetFrame(CMatrix* pcMatrix, bool bNow);    // 0x524e60
    void Update(CDx7Api::SView* psView, CFrame* pcFrame);       // 0x525470

    bool IsDrawn() const { return m_bOn && m_bVisible; }
    void SetScaling(EScale eScale)
    {
        m_iScale = eScale;
        m_bMoved = true;
    }
    void SetLODSizes(unsigned int uLOD, float fMinSize, float fMaxSize)
    {
        m_cLODList[uLOD].m_fMinSize = fMinSize;
        m_cLODList[uLOD].m_fMaxSize = fMaxSize;
    }
    void ShowLOD(unsigned int uLOD)
    {
        SLOD* psLOD = &m_cLODList[uLOD];
        if (psLOD->m_bShown != true)
        {
            psLOD->m_bShown = true;
            m_bRebuild = true;
            m_bMoved = true;
        }
    }
    void HideLOD(unsigned int uLOD)
    {
        SLOD* psLOD = &m_cLODList[uLOD];
        if (psLOD->m_bShown)
        {
            psLOD->m_bShown = false;
            m_bRebuild = true;
            m_bMoved = true;
        }
    }

    unsigned int m_uId;             // +0x04
    CStr      m_cName;              // +0x08
    CUpdateUserPtr m_cUser;         // +0x14
    CVarArray<SLOD> m_cLODList;     // +0x1c
    CGfxBox   m_cBox;               // +0x30
    float     m_fRadius;            // +0x5c
    unsigned int m_uBlock;          // +0x60 its part of the shared lists
    DWORD     m_dwTexture;          // +0x64
    bool      m_bSorted;            // +0x68 the triangles are sorted by their distance
    bool      m_bNearFirst;         // +0x69
    CRadixSort m_cSort;             // +0x6c
    CVector   m_vSortDir;           // +0xa0 to the camera at the last sort
    CMatrix   m_cMatrix;            // +0xac as given to SetFrame
    CModelFrame m_cFrame;           // +0xec
    bool      m_bVisible;           // +0x170
    bool      m_bOn;                // +0x171
    CVector   m_vScale;             // +0x174
    int       m_iScale;             // +0x180 EScale
    bool      m_bMoved;             // +0x184 the vertices are out of date
    bool      m_bUnk185;
    bool      m_bRebuild;           // +0x186 the vertices belong to other versions
    float     m_fDist;              // +0x188 from the camera
    CVector   m_vDir;               // +0x18c from the camera
    unsigned int m_uStride;         // +0x198
    CSimpleVarArray<DWORD>   m_cVertices;       // +0x19c of all shown versions
    CSimpleVarArray<WORD>    m_cIndices;        // +0x1b0
    CSimpleVarArray<WORD>    m_cUnsorted;       // +0x1c4 the same before the sort
    CSimpleVarArray<CVector> m_cCenters;        // +0x1d8 of the triangles

    static CUpdateCounter<CUpdateUser> s_cCounter;  // 0x6077d0

private:
    void UpdateVertices();                          // 0x524ee0
    void Rebuild();                                 // 0x5251f0
};

typedef char CDxDynamicMeshSizeCheck[sizeof(CDxDynamicMesh) == 0x1ec && sizeof(CDxDynamicMesh::SLOD) == 0x74 ? 1 : -1];

class CDxDynamicMeshMgr
{
public:
    CDxDynamicMeshMgr();                            // 0x525bf0
    ~CDxDynamicMeshMgr();                           // 0x525cb0

    // pcDummy, if given, has the picture, the states and the scale
    CDxDynamicMesh* Add(CGfxMesh* pcGfxMesh, CGfxDummy* pcDummy);   // 0x525d70
    // each mesh of the object is a version of the new one
    CDxDynamicMesh* Add(CGfxObj* pcGfxObj, CGfxDummy* pcDummy);     // 0x525f80
    CDxDynamicMesh* AddMesh(CGfxList* pcMesh, CMatrix* pcMatrix, const char* pcName, DWORD dwTexture,
                            const CMeshStates* pcStageStates, unsigned int uStages, const CMeshStates* pcStates);  // 0x526410
    CDxDynamicMesh* Get(unsigned int uId);          // 0x526730
    void Remove(unsigned int uId);                  // 0x526760
    void Update(CDx7Api::SView* psView, CMatrix* pcMatrix);         // 0x5268a0
    void SetGroup(unsigned int uGroup) { m_uGroup = uGroup; }
    unsigned int GetGroup() const { return m_uGroup; }

    DWORD        m_dwTime;          // +0x00 of the last Update
    DWORD        m_adwUnk04[6];
    unsigned int m_uGroup;          // +0x1c of its blocks
    bool         m_bChanged;        // +0x20
    CIndexList<CDxDynamicMesh> m_cMeshes;   // +0x24 by their numbers
};

#endif
