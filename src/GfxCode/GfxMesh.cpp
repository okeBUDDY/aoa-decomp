#line 2 "D:\\dv\\aoa\\Src\\GfxCode\\GfxMesh.cpp"
// Meshes (original: D:\dv\aoa\Src\GfxCode\GfxMesh.cpp).
#include <malloc.h>       // not used here, it only sets the number of declarations (docs/pch.md)
#include "Str.hpp"
#include "WinTypes.hpp"
#include <math.h>
#include "AoAAssert.hpp"
#include "DataStream.hpp"
#include "GfxMesh.hpp"

DWORD g_dwUnused2;          // 0x5e42e8 nothing in the exe refers to it (placeholder name)

// Mark and version of the stored form (placeholder names).
#define GFXMESH_DATAID      0x3492da7a
#define GFXMESH_VERSION     0x20005

// FUNCTION: AOA_2_8_0 0x4fded0
// ?Shift@SMeshFace@@QAEXHF@Z
void SMeshFace::Shift(int iFrom, short sDelta)
{
    for (int i = 0; i < 3; i++)
        if (m_awVertex[i] >= iFrom)
            m_awVertex[i] += sDelta;
}

// FUNCTION: AOA_2_8_0 0x4fdf00
// ?Flip@SMeshFace@@QAEXXZ
void SMeshFace::Flip()
{
    WORD wFirst = m_awVertex[0];
    m_awVertex[0] = m_awVertex[2];
    m_awVertex[2] = wFirst;
}

// FUNCTION: AOA_2_8_0 0x4fdf10
// ??0CGfxMesh@@QAE@PBD@Z
CGfxMesh::CGfxMesh(const char* pcName) : m_cVertices(true), m_cFaces(true), m_cPlanes(true)
{
    if (pcName)
        m_cName.Set(pcName);
    SetType(ceTypeMesh);
    m_dwUnk28c = 0;
    m_dwUnk290 = 0;
    m_dwUnk210 = 0;
    m_bUnk294 = false;
    m_bTiled = false;
    m_bDiffuse = false;
    m_uTexCount = 1;
    m_pcActiveRenderConfig = AddConfig();
    m_pcActiveRenderConfig->m_cName.Set("SimpleTextured");
    CMeshStates& rcStates = m_pcActiveRenderConfig->m_cStageStates.m_pacList[0];
    unsigned int uFirst = rcStates.Add(3, NULL);
    rcStates[uFirst].m_dwType = D3DTSS_COLOROP;
    rcStates[uFirst].m_dwValue = D3DTOP_SELECTARG1;
    rcStates[uFirst + 1].m_dwType = D3DTSS_MAGFILTER;
    rcStates[uFirst + 1].m_dwValue = D3DTFG_LINEAR;
    rcStates[uFirst + 2].m_dwType = D3DTSS_MINFILTER;
    rcStates[uFirst + 2].m_dwValue = D3DTFN_LINEAR;
}

// FUNCTION: AOA_2_8_0 0x4fe1c0
// ??0SMeshState@@QAE@XZ
// SYNTHETIC: AOA_2_8_0 0x4fe1d0
// ??_GCGfxMesh@@UAEPAXI@Z

// FUNCTION: AOA_2_8_0 0x4fe1f0
// ?HasConfig@CGfxMesh@@QAE_NW4EConfig@1@@Z
bool CGfxMesh::HasConfig(EConfig eConfig)
{
    CStr cName;
    GetConfigName(cName, eConfig);
    for (CMeshConfigNode* pcNode = m_cConfigs.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
        if (pcNode->m_pcItem->m_cName.Compare(cName.m_pcStr, false))
            return true;
    return false;
}

// FUNCTION: AOA_2_8_0 0x4fe2d0
// ??1CGfxMesh@@UAE@XZ
CGfxMesh::~CGfxMesh()
{
}

// FUNCTION: AOA_2_8_0 0x4fe440
// ?SetStageState@CGfxMesh@@QAEXHKK@Z
void CGfxMesh::SetStageState(int iStage, DWORD dwType, DWORD dwValue)
{
#line 251
    AOA_ASSERT(m_pcActiveRenderConfig);
    CMeshStates& rcStates = m_pcActiveRenderConfig->m_cStageStates.m_pacList[iStage];
    for (unsigned int i = 0; i < rcStates.GetCount(); i++)
    {
        if (rcStates.m_pacList[i].m_dwType == dwType)
        {
            rcStates.m_pacList[i].m_dwValue = dwValue;
            return;
        }
    }
    SMeshState sState(dwType, dwValue);
    rcStates.Add(1, &sState);
}

// FUNCTION: AOA_2_8_0 0x4fe4e0
// ?RemoveStageState@CGfxMesh@@QAEXHK@Z
void CGfxMesh::RemoveStageState(int iStage, DWORD dwType)
{
    CMeshStates& rcStates = m_pcActiveRenderConfig->m_cStageStates.m_pacList[iStage];
    if (dwType != 0)
    {
        for (unsigned int i = 0; i < rcStates.GetCount(); i++)
        {
            if (rcStates.m_pacList[i].m_dwType == dwType)
            {
                rcStates.Remove(i, i);
                break;
            }
        }
    }
    else
        rcStates.Empty();
}

// FUNCTION: AOA_2_8_0 0x4fe5f0
// ?GetStates@CGfxMesh@@QAEPAV?$CVarArray@USMeshState@@@@XZ
CMeshStates* CGfxMesh::GetStates()
{
#line 305
    AOA_ASSERT(m_pcActiveRenderConfig);
    return &m_pcActiveRenderConfig->m_cStates;
}

// FUNCTION: AOA_2_8_0 0x4fe630
// ?SetConfig@CGfxMesh@@QAE_NPBD_N@Z
bool CGfxMesh::SetConfig(const char* szName, bool bCreate)
{
#line 321
    AOA_ASSERT(szName);
    CMeshRenderConfig* pcConfig = NULL;
    for (CMeshConfigNode* pcNode = m_cConfigs.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
    {
        if (pcNode->GetItem()->m_cName.Compare(szName, false))
        {
            pcConfig = pcNode->GetItem();
            break;
        }
    }
    bool bNew = false;
    if (!pcConfig && bCreate)
    {
        pcConfig = AddConfig();
        pcConfig->m_cName.Set(szName);
        bNew = true;
    }
    if (pcConfig)
        m_pcActiveRenderConfig = pcConfig;
    m_dwUnk28c = 0;
    m_dwUnk290 = 0;
    return bNew;
}

// FUNCTION: AOA_2_8_0 0x4fe6e0
// ?CopyMesh@CGfxMesh@@QAEXABV1@@Z
void CGfxMesh::CopyMesh(const CGfxMesh& cMesh)
{
    Copy(cMesh);
    SetAxes(cMesh.m_cAxes);
    m_cVertices = cMesh.m_cVertices;
    m_cFaces = cMesh.m_cFaces;
    m_cPlanes = cMesh.m_cPlanes;
    m_cAxes = cMesh.m_cAxes;
    m_dwUnk210 = cMesh.m_dwUnk210;
    m_cMatName = cMesh.m_cMatName;
    m_bTiled = cMesh.m_bTiled;
    m_bUnk294 = cMesh.m_bUnk294;
    m_cConfigs.RemoveAll();
    SetActiveConfig(NULL);
#line 397
    AOA_ASSERT(cMesh.m_pcActiveRenderConfig);
    for (CMeshConfigNode* pcNode = cMesh.m_cConfigs.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
    {
        CMeshRenderConfig* pcConfig = m_cConfigs.AddNode()->GetItem();
        pcConfig->m_cName = pcNode->GetItem()->m_cName;
        pcConfig->m_cStageStates = pcNode->GetItem()->m_cStageStates;
        pcConfig->m_cStates = pcNode->GetItem()->m_cStates;
        pcConfig->m_cMat.Copy(pcNode->GetItem()->m_cMat);
        if (pcConfig->m_cName == cMesh.m_pcActiveRenderConfig->m_cName)
            SetActiveConfig(pcConfig);
    }
#line 410
    AOA_ASSERT(m_pcActiveRenderConfig);
    m_dwUnk28c = 0;
    m_dwUnk290 = 0;
    m_bDiffuse = cMesh.m_bDiffuse;
    m_uTexCount = cMesh.m_uTexCount;
}

// FUNCTION: AOA_2_8_0 0x4fea70
// ?CopyLook@CGfxMesh@@QAEXABV1@@Z
void CGfxMesh::CopyLook(const CGfxMesh& cMesh)
{
    Copy(cMesh);
    SetAxes(cMesh.m_cAxes);
    m_cAxes = cMesh.m_cAxes;
    m_cMatName = cMesh.m_cMatName;
    m_dwUnk210 = cMesh.m_dwUnk210;
    m_cConfigs.RemoveAll();
    m_pcActiveRenderConfig = NULL;
#line 456
    AOA_ASSERT(cMesh.m_pcActiveRenderConfig);
    for (CMeshConfigNode* pcNode = cMesh.m_cConfigs.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
    {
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
    m_dwUnk28c = 0;
    m_dwUnk290 = 0;
    m_bDiffuse = cMesh.m_bDiffuse;
    m_uTexCount = cMesh.m_uTexCount;
}

// FUNCTION: AOA_2_8_0 0x4fed40
// ?SnapUVs@CGfxMesh@@QAE_NM@Z
bool CGfxMesh::SnapUVs(float fTolerance)
{
    bool bSnapped = false;
    float fMax = fTolerance + 1.0f;
    float fMin = -fTolerance;
    unsigned int uVertices = m_cVertices.GetCount();
    for (unsigned int i = 0; i < uVertices; i++)
    {
        bool bChanged = false;
        SMeshVertex* psVertex = &m_cVertices.m_pacList[i];
        float fU = psVertex->m_asUV[0].u;
        float fV = psVertex->m_asUV[0].v;
        if (fU < 0.0f && fU > fMin)
        {
            fU = 0.0f;
            bChanged = true;
        }
        else if (fU > 1.0f && fU < fMax)
        {
            fU = 1.0f;
            bChanged = true;
        }
        if (fV < 0.0f && fV > fMin)
        {
            fV = 0.0f;
            bChanged = true;
        }
        else if (fV > 1.0f && fV < fMax)
        {
            fV = 1.0f;
            bChanged = true;
        }
        if (bChanged)
        {
            psVertex->m_asUV[0].u = fU;
            psVertex->m_asUV[0].v = fV;
            bSnapped = true;
        }
    }
    return bSnapped;
}

// FUNCTION: AOA_2_8_0 0x4fee70
// ?Update@CGfxMesh@@QAEXXZ
void CGfxMesh::Update()
{
    SnapUVs(0.1f);
    unsigned int uVertices = m_cVertices.m_uCount;
    CGfxBox cBox;
    m_bTiled = false;
    for (unsigned int i = 0; i < uVertices; i++)
    {
        SMeshVertex* psVertex = &m_cVertices.m_pacList[i];
        cBox.AddPoint(&psVertex->m_vPos);
        if (!m_bTiled)
        {
            float fU = psVertex->m_asUV[0].u;
            float fV = psVertex->m_asUV[0].v;
            if (fU < 0.0f || fU > 1.0f || fV < 0.0f || fV > 1.0f)
                m_bTiled = true;
        }
    }
    SetBox(cBox);
    m_cPlanes.SetSize(m_cFaces.m_uCount);
    for (i = 0; i < m_cFaces.m_uCount; i++)
        UpdatePlane(i);
}

// Writes a name, one inline level above CDataStream::Write.
static inline void WriteName(CDataStream& rcStream, CStr& rcName)
{
    rcStream.Write(rcName);
}

static inline int CompareNames(CMeshRenderConfig* pcConfigA, CMeshRenderConfig* pcConfigB)
{
    return strcmp(pcConfigA->m_cName.Str(), pcConfigB->m_cName.Str());
}

// FUNCTION: AOA_2_8_0 0x4fef80
// ?Write@CGfxMesh@@UAEXAAVCDataStream@@@Z
void CGfxMesh::Write(CDataStream& rcStream)
{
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
    rcStream.WriteData(m_cVertices.m_pacList, m_cVertices.GetCount() * uVertexSize);
    rcStream.WriteData(m_cFaces.m_pacList, m_cFaces.GetCount() * uFaceSize);
    rcStream.Write(m_cConfigs.GetCount());
    for (CMeshConfigNode* pcNode = m_cConfigs.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
    {
        CMeshRenderConfig* pcConfig = pcNode->GetItem();
        WriteName(rcStream, pcConfig->m_cName);
        rcStream.Write((uint32)(CompareNames(m_pcActiveRenderConfig, pcConfig) == 0));
        rcStream.Write(pcConfig->m_cStageStates.GetCount());
        for (uint32 i = 0; i < pcConfig->m_cStageStates.GetCount(); i++)
        {
            rcStream.Write(pcConfig->m_cStageStates.m_pacList[i].GetCount());
            if (pcConfig->m_cStageStates.m_pacList[i].GetCount())
                rcStream.WriteData(pcConfig->m_cStageStates.m_pacList[i].m_pacList,
                    pcConfig->m_cStageStates.m_pacList[i].GetCount() * sizeof(SMeshState));
        }
        pcConfig->m_cMat.Write(rcStream);
        rcStream.Write(pcConfig->m_cStates.GetCount());
        rcStream.WriteData(pcConfig->m_cStates.m_pacList, pcConfig->m_cStates.GetCount() * sizeof(SMeshState));
    }
    rcStream.Write((uint32)m_dwUnk210);
    rcStream.Write((uint32)m_bDiffuse);
    rcStream.Write(m_uTexCount);
}

static inline void ReadName(CDataStream& rcStream, CStr& rcName)
{
    rcStream.Read(rcName);
}

static inline void RemoveConfigs(CGfxMesh* pcMesh)
{
    pcMesh->m_cConfigs.RemoveAll();
}

// uNum zeroed elements in place of the old ones
template <class T>
static inline void SetNew(CVarArray<T>& rcList, uint32 uNum)
{
    rcList.Set(uNum, NULL);
}

// empties the states of one stage and makes room for others
static inline void SetNewStates(CMeshRenderConfig* pcConfig, uint32 uStage, uint32 uNum)
{
    pcConfig->m_cStageStates[uStage].Set(uNum, NULL);
}

static inline void ReadStage(CGfxMatStage* pcStage, CDataStream& rcStream)
{
    pcStage->Read(rcStream);
}

// the bytes that a list of states takes in the stream
static inline uint32 GetStatesSize(const CMeshStates& rcStates)
{
    return rcStates.GetCount() * sizeof(SMeshState);
}

// FUNCTION: AOA_2_8_0 0x4ff490
// ?Read@CGfxMesh@@UAEXAAVCDataStream@@@Z
void CGfxMesh::Read(CDataStream& rcStream)
{
    uint32 i;
    CGfxItemBase::Read(rcStream);
    uint32 uDataID;
    rcStream.Read(uDataID);
    if (uDataID != GFXMESH_DATAID)
    {
        rcStream.Rewind(sizeof(uDataID));
        ReadOld(rcStream, 0);
        return;
    }
    uint32 uVersion;
    rcStream.Read(uVersion);
    if ((uVersion & 0xffff0000) != 0x20000)
    {
        ReadOld(rcStream, uVersion);
        return;
    }
    uint32 uMinor = uVersion & 0xffff;
    rcStream.ReadData(&m_cAxes, sizeof(m_cAxes));
    rcStream.Read(m_cMatName);
    uint32 uVertices;
    rcStream.Read(uVertices);
    uint32 uFaces;
    rcStream.Read(uFaces);
    if (uVertices)
    {
        m_cVertices.SetSize(uVertices);
        if (uMinor >= 3)
            rcStream.ReadData(m_cVertices.m_pacList, m_cVertices.GetCount() * sizeof(SMeshVertex));
        else
        {
            CVarArray<SMeshOldVertex> cOld(true);
            cOld.SetSize(uVertices);
            rcStream.ReadData(cOld.GetList(), cOld.GetCount() * sizeof(SMeshOldVertex));
            for (i = 0; i < uVertices; i++)
            {
                SMeshOldVertex* psOld = cOld.GetList() + i;
                SMeshVertex& rsVertex = m_cVertices.m_pacList[i];
                rsVertex.m_vPos = psOld->m_vPos;
                rsVertex.m_vNormal = psOld->m_vNormal;
                rsVertex.m_asUV[0] = psOld->m_sUV;
            }
        }
    }
    else
        m_cVertices.Remove(-1, -1);
    if (uFaces)
    {
        m_cFaces.SetSize(uFaces);
        rcStream.ReadData(m_cFaces.m_pacList, m_cFaces.GetCount() * sizeof(SMeshFace));
    }
    else
        m_cFaces.Remove(-1, -1);
    RemoveConfigs(this);
    m_pcActiveRenderConfig = NULL;
    uint32 uConfigs;
    rcStream.Read(uConfigs);
    for (; uConfigs > 0; uConfigs--)
    {
        CMeshRenderConfig* pcConfig = m_cConfigs.AddItem();
        ReadName(rcStream, pcConfig->m_cName);
        uint32 uActive = 0;
        rcStream.Read(uActive);
        if (uActive == 1)
            m_pcActiveRenderConfig = pcConfig;
        uint32 uStages = 0;
        rcStream.Read(uStages);
        pcConfig->m_cStageStates.Set(uStages, NULL);
        for (i = 0; i < uStages; i++)
        {
            uint32 uStates = 0;
            rcStream.Read(uStates);
            if (uStates)
            {
                SetNewStates(pcConfig, i, uStates);
                rcStream.ReadData(pcConfig->m_cStageStates.GetList()[i].m_pacList,
                    pcConfig->m_cStageStates[i].m_uCount * sizeof(SMeshState));
            }
        }
        if (uMinor <= 3)
        {
            uint32 uMatStages;
            rcStream.Read(uMatStages);
            pcConfig->m_cMat.RemoveStages();
            for (i = 0; i < uMatStages; i++)
                ReadStage(pcConfig->m_cMat.SetStage(NULL, -1), rcStream);
        }
        else
            pcConfig->m_cMat.Read(rcStream);
        if (uMinor >= 5)
        {
            uint32 uStates;
            rcStream.Read(uStates);
            pcConfig->m_cStates.Set(uStates, (SMeshState*)rcStream.GetReadPtr(0));
            rcStream.Skip(GetStatesSize(pcConfig->m_cStates));
        }
    }
    if (!m_pcActiveRenderConfig)
        m_pcActiveRenderConfig = m_cConfigs.m_pcFirstNode ? m_cConfigs.m_pcFirstNode->m_pcItem : NULL;
    if (uMinor >= 2)
    {
        rcStream.Read(*(uint32*)&m_dwUnk210);
        uint32 uTemp;
        rcStream.Read(uTemp);
        m_bDiffuse = uTemp != 0;
        if (uMinor == 2)
        {
            CSimpleVarArray<DWORD> cColors;
            rcStream.Read(uTemp);
            if (uTemp)
            {
                SetNew(cColors, uTemp);
                rcStream.ReadData(cColors.m_pacList, cColors.GetCount() * sizeof(DWORD));
                for (i = 0; i < uTemp; i++)
                    m_cVertices.m_pacList[i].m_sColor = cColors.m_pacList[i];
            }
        }
    }
    if (uMinor >= 3)
        rcStream.Read(m_uTexCount);
    Update();
    m_dwUnk28c = 0;
    m_dwUnk290 = 0;
}

// FUNCTION: AOA_2_8_0 0x4ffdc0
// ??4SGfxColor@@QAEAAU0@K@Z

static inline void ReadGroup(CMeshGroup& rcGroup, CDataStream& rcStream)
{
    rcGroup.m_cName.Read(rcStream);
    uint32 uCount;
    rcStream.Read(uCount);
    rcGroup.m_cFaces.Set(uCount, NULL);
    rcStream.ReadData(rcGroup.m_cFaces.m_pacList, rcGroup.m_cFaces.GetCount() * sizeof(WORD));
}

static inline void CopyName(CStr& rcTo, const CStr& rcFrom)
{
    rcTo = rcFrom;
}

// FUNCTION: AOA_2_8_0 0x4ffdf0
// ?ReadOld@CGfxMesh@@QAE_NAAVCDataStream@@I@Z
bool CGfxMesh::ReadOld(CDataStream& rcStream, uint32 uVersion)
{
    if (uVersion == 0)
    {
        uint32 uTemp;
        rcStream.ReadData(&m_cAxes, sizeof(m_cAxes));
        SetAxes(m_cAxes);
        rcStream.Read(uTemp);
        m_cVertices.SetSize(uTemp);
        rcStream.Read(uTemp);
        m_cFaces.SetSize(uTemp);
        uint32 uGroups;
        rcStream.Read(uGroups);
        rcStream.ReadData(m_cVertices.m_pacList, m_cVertices.GetCount() * sizeof(SMeshVertex));
        rcStream.ReadData(m_cFaces.m_pacList, m_cFaces.GetCount() * sizeof(SMeshFace));
        for (uint32 i = 0; i < uGroups; i++)
        {
            CMeshGroup cGroup;
            ReadGroup(cGroup, rcStream);
            if (i == 0)
                CopyName(m_cMatName, cGroup.m_cName);
        }
        CMatrix cMatrix(true);
        cMatrix.SetIdentity();
        m_cNode.SetMatrix(&cMatrix, true);
        Update();
        return true;
    }
    if (uVersion == 0x10001)
    {
        uint32 uTemp;
        rcStream.ReadData(&m_cAxes, sizeof(m_cAxes));
        SetAxes(m_cAxes);
        rcStream.Read(m_cMatName);
        rcStream.Read(uTemp);
        m_cVertices.SetSize(uTemp);
        rcStream.Read(uTemp);
        m_cFaces.SetSize(uTemp);
        rcStream.ReadData(m_cVertices.m_pacList, m_cVertices.GetCount() * sizeof(SMeshVertex));
        rcStream.ReadData(m_cFaces.m_pacList, m_cFaces.GetCount() * sizeof(SMeshFace));
        m_cConfigs.RemoveAll();
        CMeshConfigNode* pcNode = m_cConfigs.AddNode();
        m_pcActiveRenderConfig = pcNode->m_pcItem;
        m_pcActiveRenderConfig->m_cName.Set("SimpleTextured");
        rcStream.Read(uTemp);
        m_pcActiveRenderConfig->m_cMat.RemoveStages();
        for (uint32 i = 0; i < uTemp; i++)
            ReadStage(m_pcActiveRenderConfig->m_cMat.SetStage(NULL, -1), rcStream);
        uint32 uStages;
        rcStream.Read(uStages);
        SetNew(m_pcActiveRenderConfig->m_cStageStates, uStages);
        for (i = 0; i < uStages; i++)
        {
            uint32 uStates;
            rcStream.Read(uStates);
            if (uStates)
            {
                SetNew(m_pcActiveRenderConfig->m_cStageStates.m_pacList[i], uStates);
                rcStream.ReadData(m_pcActiveRenderConfig->m_cStageStates.m_pacList[i].m_pacList, m_pcActiveRenderConfig->m_cStageStates.m_pacList[i].GetCount() * sizeof(SMeshState));
            }
        }
        Update();
        return true;
    }
    m_dwUnk28c = 0;
    m_dwUnk290 = 0;
    return false;
}

// FUNCTION: AOA_2_8_0 0x500500
// ??0CMeshNamed@@QAE@PBD@Z
// FUNCTION: AOA_2_8_0 0x500550
// ??1CMeshGroup@@QAE@XZ

static inline void SetLength(float& rfLength, float fLength)
{
    rfLength = fLength;
}

static inline void SetLengths(SMeshPlane* psPlane)
{
    SetLength(psPlane->m_fLength1, psPlane->m_vSide1.GetLen());
    SetLength(psPlane->m_fLength2, psPlane->m_vSide2.GetLen());
    SetLength(psPlane->m_fLength3, psPlane->m_vSide3.GetLen());
}

static inline void SetSide(CVector& rvSide, const CVector& rvTo, const CVector& rvFrom)
{
    rvSide.SetDiff(rvTo, rvFrom);
}

static inline void SetCorner(CVector& rvCorner, const CVector& rvPos)
{
    rvCorner = rvPos;
}

// the lengths of a face's sides, and which one is the longest
static inline void MeasureSides(SMeshFace* psFace, const CVector& rvA, const CVector& rvB, const CVector& rvC)
{
    psFace->m_afLength[0] = Distance(rvA, rvB);
    psFace->m_afLength[1] = Distance(rvC, rvB);
    psFace->m_afLength[2] = Distance(rvA, rvC);
    psFace->m_iLongest = 0;
    if (psFace->m_afLength[1] > psFace->m_afLength[0])
        psFace->m_iLongest = 1;
    if (psFace->m_afLength[2] > psFace->m_afLength[psFace->m_iLongest])
        psFace->m_iLongest = 2;
}

// FUNCTION: AOA_2_8_0 0x5005c0
// ?UpdatePlane@CGfxMesh@@QAE?AVCVector@@G@Z
CVector CGfxMesh::UpdatePlane(WORD wFace)
{
    SMeshFace* psFace = &m_cFaces.m_pacList[wFace];
    CVector vA;
    CVector vC;
    CVector vB;
    vA = m_cVertices.m_pacList[psFace->m_awVertex[0]].m_vPos;
    vB = m_cVertices.m_pacList[psFace->m_awVertex[1]].m_vPos;
    vC = m_cVertices.m_pacList[psFace->m_awVertex[2]].m_vPos;
    MeasureSides(psFace, vA, vB, vC);
    psFace->m_vUnk08.Clear();
    int iLongest = psFace->m_iLongest;
    SMeshPlane* psPlane = &m_cPlanes.m_pacList[wFace];
    CVector& rvNormal = psPlane->m_vNormal;
    rvNormal = vC - vB;
    rvNormal.CrossWith(vA - vB);
    rvNormal.NormalizeLen();
    switch (iLongest)
    {
    case 0:
        SetCorner(psPlane->m_vCorner, vA);
        psPlane->m_vSide1.SetDiff(vB, vA);
        psPlane->m_vSide2.SetDiff(vC, vA);
        SetCorner(psPlane->m_vCorner2, vC);
        psPlane->m_vSide3.SetDiff(vB, vC);
        break;
    case 1:
        SetCorner(psPlane->m_vCorner, vC);
        psPlane->m_vSide1.SetDiff(vB, vC);
        psPlane->m_vSide2.SetDiff(vA, vC);
        SetCorner(psPlane->m_vCorner2, vA);
        psPlane->m_vSide3.SetDiff(vB, vA);
        break;
    case 2:
        SetCorner(psPlane->m_vCorner, vA);
        psPlane->m_vSide1.SetDiff(vC, vA);
        SetSide(psPlane->m_vSide2, vB, vA);
        SetCorner(psPlane->m_vCorner2, vB);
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
static inline float DotOf(const CVector& rvA, const CVector& rvB)
{
    return rvA.x * rvB.x + rvA.y * rvB.y + rvA.z * rvB.z;
}

// FUNCTION: AOA_2_8_0 0x5009d0
// ?SetDiff@CVector@@QAEXABV1@0@Z

// DotOf with the terms added in another order
static inline float DotXZY(const CVector& rvA, const CVector& rvB)
{
    return (rvA.x * rvB.x + rvA.z * rvB.z) + rvA.y * rvB.y;
}

// and by way of a pointer
static inline float DotXZYParts(const CVector* pvA, const CVector& rvB)
{
    return ((pvA->x * rvB.x) + pvA->z * rvB.z) + (pvA->y * rvB.y);
}

// DotOf with the last product in brackets
static inline float DotXYZ(const CVector& rvA, const CVector& rvB)
{
    return (rvA.x * rvB.x + rvA.y * rvB.y) + (rvA.z * rvB.z);
}

// turns a direction back out of a matrix
static inline void TurnBack(const CMatrix* pcMatrix, CVector& rvVec)
{
    float fX = rvVec.x;
    float fY = rvVec.y;
    float fZ = rvVec.z;
    rvVec.Set((pcMatrix->m_vRight.x * fX) + (pcMatrix->m_vRight.y * fY) + (pcMatrix->m_vRight.z * fZ),
              (pcMatrix->m_vUp.x * fX) + (pcMatrix->m_vUp.y * fY) + (pcMatrix->m_vUp.z * fZ),
              (pcMatrix->m_vDir.x * fX) + (pcMatrix->m_vDir.y * fY) + (pcMatrix->m_vDir.z * fZ));
}

// FUNCTION: AOA_2_8_0 0x500a00
// ?HitTest@CGfxMesh@@UAE_NABVCVector@@0MPAVCGfxHitTest@@@Z
bool CGfxMesh::HitTest(const CVector& rvStart, const CVector& rvDir, float fMaxDist, CGfxHitTest* pcTest)
{
    CVector vStart = rvStart;
    CVector vDir = rvDir;
    ToLocalPos(&vStart.x, &vStart.y, &vStart.z);
    TurnBack((CMatrix*)GetWorldMatrix(), vDir);
    if (!CGfxItemBase::HitTest(vStart, vDir, fMaxDist, pcTest))
        return false;
    if (pcTest->IsEllipsoid())
    {
        CVector vHit;
        if (m_cBox.HitEllipsoid(&vHit, vStart, vDir, fMaxDist, true) == 0.0f)
            return false;
        SGfxHit* psHit = &pcTest->m_cHitItemList.m_pacList[pcTest->m_cHitItemList.AddNew(1)];
        psHit->m_vPos = vHit;
        psHit->pcGfxItem = this;
        return true;
    }
    if (pcTest->IsList())
    {
        SGfxHit* psHit = &pcTest->m_cHitItemList[0];
        float fRoot = sqrtf(psHit->m_fDist);
        psHit->m_vPos = vDir * fRoot + vStart;
        psHit->pcGfxItem = this;
        return true;
    }

    CVector vFrom;
    CVector vTo;
    vFrom = vStart;
    vTo = vDir * fMaxDist + vStart;
    float fRadius = pcTest->m_fRadius;
    if (fRadius != 0.0f)
    {
        CGfxBox cBox(m_cBox);
        cBox.Inflate(fRadius, fRadius, fRadius);
        if (!cBox.CrossesLine(vTo, vFrom))
            return false;
    }
    else if (!m_cBox.CrossesLine(vTo, vFrom))
        return false;
    if (m_fRadius < pcTest->m_fMaxDist)
    {
        SGfxHit* psHit = &pcTest->m_cHitItemList.m_pacList[pcTest->m_cHitItemList.AddNew(1)];
        psHit->pcGfxItem = this;
        // (z is not squared in the original)
        psHit->m_fDist = vStart.x * vStart.x + vStart.y * vStart.y + vStart.z + vStart.z - m_fRadius;
        return true;
    }

    float& rfX = vDir.x;
    float& rfY = vDir.y;
    float& rfZ = vDir.z;
    rfX = vTo.x - vFrom.x;
    rfY = vTo.y - vFrom.y;
    rfZ = vTo.z - vFrom.z;
    float fLen = vDir.GetLenDot();
    vDir /= fLen;
    for (int i = 0; i < (int)m_cFaces.m_uCount; i++)
    {
        SMeshPlane* psPlane = m_cPlanes.GetList() + i;
        const CVector& rvNormal = psPlane->m_vNormal;
        if (DotXYZ(vDir, rvNormal) < 0.0f)
        {
            CVector vRel;
            float fLength1 = psPlane->m_fLength1;
            float fLength2 = psPlane->m_fLength2;
            float fLength3 = psPlane->m_fLength3;
            vRel.SetDiff(vFrom, psPlane->m_vCorner);
            float fDist = DotOf(vRel, rvNormal);
            if (Abs(fDist) > fLen)
                continue;
            CVector vDown = rvNormal;
            vDown *= -fDist;
            float fDown = DotXYZ(vDown, vDir);
            if (fDown <= 0.0f)
                continue;
            fDist = fDist / (fDown / fDist);
            if (fDist > fLen)
                continue;
            CVector vHit = vDir;
            vHit *= fDist;
            vHit += vFrom;
            vRel.SetDiff(vHit, psPlane->m_vCorner);
            float fAlong1 = DotOf(psPlane->m_vSide1, vRel);
            if (fAlong1 < 0.0f || fLength1 * fLength1 < fAlong1)
                continue;
            float fAlong2 = DotOf(vRel, psPlane->m_vSide2);
            if (fAlong2 < 0.0f)
                continue;
            if (fLength2 * fLength2 < fAlong2)
            {
                CVector vRel2;
                vRel2.SetDiff(vHit, psPlane->m_vCorner2);
                float fAlong3 = DotOf(vRel2, psPlane->m_vSide3);
                if (fAlong3 < 0.0f || fLength3 * fLength3 < fAlong3)
                    continue;
                float fBack = -DotXZY(vRel2, psPlane->m_vSide1);
                float fCos = (fBack / fLength1 + fAlong3 / fLength3) / sqrtf(DotOf(vRel2, vRel2)) - 1.0f;
                CVector vBack;
                vBack.Set(-psPlane->m_vSide1.x, -psPlane->m_vSide1.y, -psPlane->m_vSide1.z);
                float fCorner = DotOf(vBack, psPlane->m_vSide3) / (fLength3 * fLength1);
                if (fCos < fCorner || fCos > 1.0)
                    continue;
            }
            float fCos = (fAlong2 / fLength2 + fAlong1 / fLength1) / sqrtf(DotOf(vRel, vRel)) - 1.0f;
            const CVector& rvSide1 = psPlane->m_vSide1;
            const CVector& rvSide2 = psPlane->m_vSide2;
            float fCorner = DotXZYParts(&rvSide2, rvSide1) / (fLength2 * fLength1);
            if (fCos < fCorner || fCos > 1.0)
                continue;
            SGfxHit* psHit = &pcTest->m_cHitItemList.m_pacList[pcTest->m_cHitItemList.AddNew(1)];
            psHit->pcGfxItem = this;
            psHit->m_fDist = fDist;
            if (pcTest->IsSpheres())
            {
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
static inline float DotFlatFirst(const CVector& a, const CVector& b) { return (a.x * b.x + a.y * b.y) + a.z * b.z; }

// and x last
static inline float DotXLast(const CVector& a, const CVector& b) { return (a.y * b.y + a.z * b.z) + a.x * b.x; }

// the dot product, z first
static inline float DotFromZ(const D3DVECTOR& rvA, const D3DVECTOR& rvB)
{
    return ((float)(rvA.z * rvB.z) + rvA.y * rvB.y) + rvA.x * rvB.x;
}

// FUNCTION: AOA_2_8_0 0x501280
// ?Touches@CGfxMesh@@QAE_NPAPAVCVector@@0HPAUSGfxTouch@@@Z
bool CGfxMesh::Touches(CVector** apvFrom, CVector** apvTo, int iLines, SGfxTouch* psTouch)
{
    CVector avDir[4];
    float afLen[4];
    CVector avRel[4];

    psTouch->m_bHasNormal = false;
    int iFaces = m_cFaces.GetCount();
    for (int i = 0; i < iLines; i++)
    {
        avRel[i] = *apvFrom[i] - m_cNode.GetPos();
        avDir[i] = *apvTo[i] - *apvFrom[i];
        afLen[i] = avDir[i].GetLen();
        avDir[i].DivideBy(afLen[i]);
        if (afLen[i] <= 0.0f)
            return false;
    }
    CVector vWay;
    vWay = *apvTo[3] - *apvFrom[3];
    avDir[3] = vWay;
    afLen[3] = vWay.GetLen();

    for (int iFace = 0; iFace < iFaces; iFace++)
    {
        SMeshPlane* psPlane = &m_cPlanes.m_pacList[iFace];
        const CVector& rvNormal = psPlane->m_vNormal;
        if (afLen[3] == 0.0f || vWay.Dot(rvNormal) < 0.0f)
        {
            CVector vSide1, vSide2, vSide3;
            vSide1 = psPlane->m_vSide1;
            vSide2 = psPlane->m_vSide2;
            vSide3 = psPlane->m_vSide3;
            float fLength2 = psPlane->m_fLength2;
            float fLength3 = psPlane->m_fLength3;
            float fLength1 = psPlane->m_fLength1;
            for (int iLine = 0; iLine < iLines; iLine++)
            {
                CVector vStart = avRel[iLine] - psPlane->m_vCorner;
                float fDist = (vStart.x * rvNormal.x + vStart.y * rvNormal.y) + vStart.z * rvNormal.z;
                if (Abs(fDist) > afLen[iLine])
                    continue;
                CVector vDown = rvNormal;
                vDown *= -fDist;
                float fDown = vDown.Dot(avDir[iLine]);
                if (fDown < 0.0f)
                    continue;
                float fRate = fDown / fDist;
                float fWay = fDist / fRate;
                if (fWay > afLen[iLine])
                    continue;
                CVector vHit = avDir[iLine];
                vHit *= fWay;
                vHit += avRel[iLine];
                CVector vRel;
                vRel = vHit - psPlane->m_vCorner;
                float fAlong1 = DotFromZ(vRel, vSide1);
                if (fAlong1 < 0.0f || fLength1 * fLength1 < fAlong1)
                    continue;
                float fAlong2 = vRel.Dot(vSide2);
                if (fAlong2 < 0.0f)
                    continue;
                if (fLength2 * fLength2 < fAlong2)
                {
                    CVector vRel2;
                    vRel2 = vHit - psPlane->m_vCorner2;
                    float fAlong3 = vSide3.Dot(vRel2);
                    if (fAlong3 < 0.0f || fLength3 * fLength3 < fAlong3)
                        continue;
                    float fBack = -DotFromZ(vRel2, vSide1);
                    float fCos = (fBack / fLength1 + fAlong3 / fLength3) / sqrtf(DotFlatFirst(vRel2, vRel2)) - 1.0f;
                    CVector vBack;
                    vBack.Set(-vSide1.x, -vSide1.y, -vSide1.z);
                    float fCorner = DotXLast(vSide3, vBack) / (fLength1 * fLength3);
                    if (fCos < fCorner || fCos > 1.0)
                        continue;
                }
                float fCos = (fAlong1 / fLength1 + fAlong2 / fLength2) / sqrtf(DotFlatFirst(vRel, vRel)) - 1.0f;
                float fCorner = DotFromZ(vSide2, vSide1) / (fLength1 * fLength2);
                if (fCos < fCorner || fCos > 1.0)
                    continue;
                if (psTouch->m_bNormal != false)
                {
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

// TEMPLATE: AOA_2_8_0 0x501a70
// ?Set@?$CVarArray@G@@QAEXIPBG@Z

// Compiled from the headers (template members):
// TEMPLATE: AOA_2_8_0 0x501bb0
// ?AddNode@?$CLinkIDList@VCMeshRenderConfig@@I@@QAEPAV?$CLinkIDNode@VCMeshRenderConfig@@I@@XZ
// TEMPLATE: AOA_2_8_0 0x501d70
// ??1?$CVarArray@VCMeshStageStates@@@@QAE@XZ
// SYNTHETIC: AOA_2_8_0 0x501db0
// ??_G?$CLinkIDNode@VCMeshRenderConfig@@I@@UAEPAXI@Z
// VTABLE: AOA_2_8_0 0x59ed38
// class CLinkIDNode<CMeshRenderConfig, unsigned int>
// FUNCTION: AOA_2_8_0 0x501ee0
// ??1CMeshRenderConfig@@QAE@XZ
// TEMPLATE: AOA_2_8_0 0x501f70
// ?Add@?$CVarArray@USMeshState@@@@QAEIIPBUSMeshState@@@Z
// TEMPLATE: AOA_2_8_0 0x5020c0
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
// TEMPLATE: AOA_2_8_0 0x5029b0
// ?Remove@?$CVarArray@USMeshPlane@@@@QAEXJJ@Z
// TEMPLATE: AOA_2_8_0 0x502ad0
// ?Add@?$CVarArray@USMeshPlane@@@@QAEIIPBUSMeshPlane@@@Z
// TEMPLATE: AOA_2_8_0 0x5019d0
// ?Set@?$CVarArray@USMeshState@@@@QAEXIPBUSMeshState@@@Z
// TEMPLATE: AOA_2_8_0 0x501a10
// ?Set@?$CVarArray@VCMeshStageStates@@@@QAEXIPBVCMeshStageStates@@@Z
// TEMPLATE: AOA_2_8_0 0x502db0
// ?Remove@?$CVarArray@USMeshOldVertex@@@@QAEXJJ@Z
// TEMPLATE: AOA_2_8_0 0x502ea0
// ?Add@?$CVarArray@USMeshOldVertex@@@@QAEIIPBUSMeshOldVertex@@@Z
