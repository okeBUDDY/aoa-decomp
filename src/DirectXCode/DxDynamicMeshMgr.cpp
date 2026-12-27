#line 2 "D:\\dv\\aoa\\src\\DirectXCode\\DxDynamicMeshMgr.cpp"
// Meshes that are put into the shared vertex lists (original:
// D:\dv\aoa\src\DirectXCode\DxDynamicMeshMgr.cpp).
#include "Str.hpp"
#include "WinTypes.hpp"
#include <math.h>
#include <d3d.h>
#include "AoAAssert.hpp"
#include "DxDynamicMeshMgr.hpp"
#include "DxObj.hpp"

// SYNTHETIC: AOA_2_8_0 0x524630
// $E
// SYNTHETIC: AOA_2_8_0 0x524650
// $E
// GLOBAL: AOA_2_8_0 0x6077d0
CUpdateCounter<CUpdateUser> CDxDynamicMesh::s_cCounter(10);

// FUNCTION: AOA_2_8_0 0x524670
// ??0CDxDynamicMesh@@QAE@XZ
CDxDynamicMesh::CDxDynamicMesh()
    : m_cUser(new CUpdateUser(&s_cCounter)), m_cMatrix(true)
{
    m_uId = 0;
    m_uBlock = 0;
    m_dwTexture = 0;
    m_bVisible = false;
    m_bOn = true;
    m_fDist = -1.0f;
    m_vDir.Clear();
    m_vScale.Set(1.0f, 1.0f, 1.0f);
    m_iScale = ceScaleNone;
    m_bMoved = false;
    m_bRebuild = false;
    m_bSorted = false;
    m_bNearFirst = false;
    m_vSortDir.Clear();
    m_uStride = 0;
    m_cMatrix.SetIdentity();
    m_cFrame.SetIdentity();
    m_cBox.Reset();
    m_fRadius = 0;
}

// SYNTHETIC: AOA_2_8_0 0x524870
// ??_GCDxDynamicMesh@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x524890
// ??1CDxDynamicMesh@@UAE@XZ
CDxDynamicMesh::~CDxDynamicMesh()
{
    if (g_pcGfx != NULL && m_uBlock != 0)
        g_pcGfx->m_cQuadBlocks.Remove(m_uBlock, this);
}

// FUNCTION: AOA_2_8_0 0x5249f0
// ?AddLOD@CDxDynamicMesh@@QAEIPAVCGfxList@@PAVCMatrix@@_N@Z
unsigned int CDxDynamicMesh::AddLOD(CGfxList* pcMesh, CMatrix* pcMatrix, bool bShown)
{
    WORD wVertices = (WORD)pcMesh->GetVertexCount();
    unsigned int uLOD = m_cLODList.AddNew(1);
    SLOD* psLOD = &m_cLODList[uLOD];
    psLOD->m_fMinSize = 5.0f;
    psLOD->m_fMaxSize = 4096.0f;
    psLOD->m_bShown = bShown;
    psLOD->cMesh.Setup(false, true, true, 1);
    psLOD->cMesh = *pcMesh;
    psLOD->m_bInList = false;
    unsigned int uStride = psLOD->cMesh.GetStride();
    if (m_uStride == 0)
        m_uStride = uStride;
#line 69
    AOA_ASSERT(uStride == m_uStride);

    float* pfVertex = psLOD->cMesh.GetVertex(0);
    float* pfEnd = pfVertex + wVertices * uStride;
    while (pfVertex < pfEnd)
    {
        pcMatrix->Rotate((CVector*)pfVertex);
        pfVertex[0] += pcMatrix->m_vPos.x;
        pfVertex[1] += pcMatrix->m_vPos.y;
        pfVertex[2] += pcMatrix->m_vPos.z;
        pfVertex += uStride;
    }
    psLOD->cMesh.AddToBox(&m_cBox);
    m_fRadius = m_cBox.GetRadius();
    psLOD->cMesh.MakeCenters();
    if (bShown)
    {
        m_bRebuild = true;
        m_cCenters.Append(psLOD->cMesh.m_cCenters);
    }
    m_cUnsorted = m_cIndices;
    m_bMoved = true;
    return uLOD;
}

// FUNCTION: AOA_2_8_0 0x524bc0
// ?SetScale@CDxDynamicMesh@@QAEXMMM@Z
void CDxDynamicMesh::SetScale(float fX, float fY, float fZ)
{
    m_vScale.Set(fX, fY, fZ);
    m_bMoved = true;
}

// FUNCTION: AOA_2_8_0 0x524bf0
// ?SetSize@CDxDynamicMesh@@QAEXPBVCGfxBox@@_N@Z
void CDxDynamicMesh::SetSize(const CGfxBox* pcBox, bool bHalfDepth)
{
    float fZ = (pcBox->m_vMax.z - pcBox->m_vMin.z + 1.0f) / (m_cBox.m_vMax.z - m_cBox.m_vMin.z + 1.0f);
    if (bHalfDepth)
        fZ *= 0.5f;
    m_vScale.Set((pcBox->m_vMax.x - pcBox->m_vMin.x + 1.0f) / (m_cBox.m_vMax.x - m_cBox.m_vMin.x + 1.0f),
        (pcBox->m_vMax.y - pcBox->m_vMin.y + 1.0f) / (m_cBox.m_vMax.y - m_cBox.m_vMin.y + 1.0f), fZ);
    m_bMoved = true;
}

// FUNCTION: AOA_2_8_0 0x524c70
// ?SetColor@CDxDynamicMesh@@QAEXK@Z
void CDxDynamicMesh::SetColor(DWORD dwColor)
{
    if (m_cLODList.GetCount() == 0)
        return;
    for (unsigned int i = 0; i < m_cLODList.GetCount(); i++)
        m_cLODList[i].cMesh.SetColor(0, m_cLODList[i].cMesh.GetVertexCount(), dwColor);
    if (m_cLODList.GetCount() == 0 || m_cVertices.GetCount() == 0)
        return;
    DWORD* pdwColor = &m_cVertices[m_cLODList[0].cMesh.m_uDiffuseIndex];
    DWORD* pdwEnd = pdwColor + m_cVertices.GetCount();
    while (pdwColor < pdwEnd)
    {
        *pdwColor = dwColor;
        pdwColor += m_uStride;
    }
}

// FUNCTION: AOA_2_8_0 0x524d00
// ?SetFading@CDxDynamicMesh@@QAEXKPBVCVector@@M@Z
void CDxDynamicMesh::SetFading(DWORD dwColor, const CVector* pvPos, float fRange)
{
    if (m_cLODList.GetCount() == 0 || m_cVertices.GetCount() == 0)
        return;
    float* pfPos = (float*)m_cVertices.GetList();
    DWORD dwAlpha = dwColor >> 24;
    float fRangeSq = fRange * fRange;
    DWORD* pdwColor = &m_cVertices[m_cLODList[0].cMesh.m_uDiffuseIndex];
    for (unsigned int i = 0; i < m_cLODList.GetCount(); i++)
    {
        SLOD* psLOD = &m_cLODList[i];
        if (!psLOD->m_bShown)
            continue;
        DWORD* pdwMeshColor = psLOD->cMesh.GetDiffuse(0);
        DWORD* pdwEnd = pdwMeshColor + psLOD->cMesh.GetVertexCount() * m_uStride;
        dwColor &= 0xffffff;
        while (pdwMeshColor < pdwEnd)
        {
            DWORD dwLess = (DWORD)(((CVector*)pfPos)->GetDistanceSq(*pvPos) * dwAlpha / fRangeSq);
            DWORD dwNew = dwLess > dwAlpha ? 0 : dwAlpha - dwLess;
            *pdwMeshColor = *pdwColor = (dwNew << 24) | dwColor;
            pdwMeshColor += m_uStride;
            pdwColor += m_uStride;
            pfPos += m_uStride;
        }
    }
}

// FUNCTION: AOA_2_8_0 0x524e60
// ?SetFrame@CDxDynamicMesh@@QAEXPAVCMatrix@@_N@Z
void CDxDynamicMesh::SetFrame(CMatrix* pcMatrix, bool bNow)
{
    if (memcmp(&m_cMatrix, pcMatrix, sizeof(CMatrix)) != 0)
    {
        m_cMatrix = *pcMatrix;
        *m_cFrame.GetMatrix() = *pcMatrix;
        if (bNow)
        {
            if (m_bRebuild)
                Rebuild();
            UpdateVertices();
        }
        else
            m_bMoved = true;
    }
}

// the length of the line through a box of this size (placeholder name)
static inline float GetSpaceDiagonal(float fX, float fY, float fZ)
{
    float fSq = fX * fX + fY * fY + fZ * fZ;
    return (float)sqrt(fSq);
}

static inline void MovePoints(CVector* pvPoints, unsigned int uCount, const D3DVECTOR& rvMove)
{
    for (unsigned int i = 0; i < uCount; i++)
    {
        pvPoints[i].x += rvMove.x;
        pvPoints[i].y += rvMove.y;
        pvPoints[i].z += rvMove.z;
    }
}

// FUNCTION: AOA_2_8_0 0x524ee0
// ?UpdateVertices@CDxDynamicMesh@@AAEXXZ
void CDxDynamicMesh::UpdateVertices()
{
    if (m_cLODList.GetCount() == 0 || m_cVertices.GetCount() == 0 || !m_bOn)
        return;

    CVector vScale;
    switch (m_iScale)
    {
    case ceScaleFull:
        vScale = m_vScale;
        break;
    case ceScaleUniform:
    {
        float fScale = m_vScale.x < m_vScale.y ? m_vScale.x : m_vScale.y;
        vScale.x = fScale;
        vScale.y = fScale;
        vScale.z = fScale;
        break;
    }
    case ceScaleNone:
        vScale.Set(1.0f, 1.0f, 1.0f);
        break;
    }
    float fX = (m_cBox.m_vMax.x - m_cBox.m_vMin.x + 1.0f) * vScale.x;
    float fY = (m_cBox.m_vMax.y - m_cBox.m_vMin.y + 1.0f) * vScale.y;
    float fZ = (m_cBox.m_vMax.z - m_cBox.m_vMin.z + 1.0f) * vScale.z;
    m_fRadius = GetSpaceDiagonal(fX, fY, fZ);

    float* pfTo = (float*)m_cVertices.GetList();
    for (unsigned int i = 0; i < m_cLODList.GetCount(); i++)
    {
        SLOD* psLOD = &m_cLODList[i];
        if (!psLOD->m_bShown)
            continue;
        float* pfEnd = pfTo + psLOD->cMesh.m_cDataArray.GetCount();
        float* pfFrom = (float*)psLOD->cMesh.m_cDataArray.GetList();
        while (pfTo < pfEnd)
        {
            pfTo[0] = vScale.x * pfFrom[0];
            pfTo[1] = (vScale.y * pfFrom[1]);
            float fSZ = vScale.z * pfFrom[2];
            pfTo[2] = fSZ;
            float fZ = (m_cFrame.m_vUp.z * pfTo[1]);
            fZ += (m_cFrame.m_vRight.z * pfTo[0]);
            fZ += (m_cFrame.m_vDir.z * fSZ);
            float fY = (m_cFrame.m_vUp.y * pfTo[1]);
            fY += (m_cFrame.m_vRight.y * pfTo[0]);
            fY += m_cFrame.m_vDir.y * fSZ;
            pfTo[0] = (float)((float)(m_cFrame.m_vUp.x * pfTo[1]) + m_cFrame.m_vRight.x * pfTo[0] + (m_cFrame.m_vDir.x * fSZ));
            pfTo[1] = fY;
            pfTo[2] = fZ;
            pfTo[0] += m_cFrame.m_vPos.x;
            pfTo[1] += m_cFrame.m_vPos.y;
            pfTo[2] += m_cFrame.m_vPos.z;
            pfTo += m_uStride;
            pfFrom += m_uStride;
        }
    }

    if (m_bSorted)
    {
        unsigned int uCount = m_cCenters.GetCount();
        m_cFrame.RotateAll(m_cCenters.GetList(), uCount);
        MovePoints(m_cCenters.GetList(), uCount, m_cFrame.m_vPos);
        m_cSort.SetSize(uCount);
    }
    m_bMoved = false;
}

// FUNCTION: AOA_2_8_0 0x5251f0
// ?Rebuild@CDxDynamicMesh@@AAEXXZ
void CDxDynamicMesh::Rebuild()
{
    m_cVertices.Empty();
    m_cIndices.Empty();
    m_cCenters.Empty();
    WORD wFirst = 0;
    for (unsigned int i = 0; i < m_cLODList.GetCount(); i++)
    {
        SLOD* psLOD = &m_cLODList[i];
        if (psLOD->m_bShown)
        {
            m_cVertices.Append(psLOD->cMesh.m_cDataArray);
            WORD wIndices = (WORD)psLOD->cMesh.m_cIndices.GetCount();
            unsigned int uTo = m_cIndices.Add(wIndices, NULL);
            WORD* pwTo = &m_cIndices[uTo];
            WORD* pwFrom = psLOD->cMesh.m_cIndices.GetList();
            WORD* pwEnd = pwTo + wIndices;
            while (pwTo < pwEnd)
                *pwTo++ = *pwFrom++ + wFirst;
            m_cCenters.Append(psLOD->cMesh.m_cCenters);
            wFirst += (WORD)psLOD->cMesh.GetVertexCount();
        }
        psLOD->m_bInList = psLOD->m_bShown;
    }
    m_cUnsorted = m_cIndices;
    m_bRebuild = false;
}

// FUNCTION: AOA_2_8_0 0x525470
// ?Update@CDxDynamicMesh@@QAEXPAUSView@CDx7Api@@PAVCFrame@@@Z
void CDxDynamicMesh::Update(CDx7Api::SView* psView, CFrame* pcFrame)
{
    if (!s_cCounter.IsTurn(m_cUser.get(), psView->m_dwTime))
        return;

    CVector vPos = (const CVector&)m_cFrame.m_vPos;
    if (pcFrame != NULL)
        pcFrame->TransformPos(&vPos);
    m_vDir.SetDiff(vPos, (const CVector&)psView->m_vPos);
    m_fDist = m_vDir.GetLen();
    if (m_fDist < 0.001f)
    {
        m_bVisible = false;
        return;
    }
    m_vDir /= m_fDist;

    m_bVisible = false;
    unsigned int uCount = m_cLODList.GetCount();
    for (unsigned int i = 0; i < uCount; i++)
    {
        SLOD* psLOD = &m_cLODList[i];
        bool bShown = false;
        float fSize = ((float)((m_fRadius + m_fRadius)) * psView->m_fUnk98 / m_fDist);
        float fCos = ((float)(psView->m_cFrame.m_vDir.z * m_vDir.z) + m_vDir.x * psView->m_cFrame.m_vDir.x) + psView->m_cFrame.m_vDir.y * m_vDir.y;
        bool bInRange = fSize >= psLOD->m_fMinSize && fSize < psLOD->m_fMaxSize;
        if (fCos > 0.5f)
        {
            if (fSize > 10.0f)
                fCos = ((float)cos((float)acos(fCos) - (float)asin(m_fRadius / m_fDist)));
            if (fCos >= 0.0f && fCos >= psView->m_fMinCos && (uCount <= 1 || bInRange))
                bShown = true;
        }
        if (!bShown && uCount == 1)
            bShown = m_fRadius + 250.0f >= m_fDist ? true : false;
        m_bVisible |= bShown;
        if (psLOD->m_bShown != bShown)
        {
            if (bShown)
                ShowLOD(i);
            else
                HideLOD(i);
        }
        if (psLOD->m_bInList != bShown)
            m_bRebuild = true;
    }
    if (!m_bVisible)
        return;

    if (m_bRebuild)
        Rebuild();
    if (m_bMoved)
        UpdateVertices();
    if (!m_bSorted)
        return;

    CVector vToCamera = (const CVector&)psView->m_vPos;
    if (pcFrame != NULL)
    {
        vToCamera -= (const CVector&)pcFrame->m_vPos;
        pcFrame->TransformBack(&vToCamera, false);
    }
    else
        vToCamera -= (const CVector&)m_cFrame.m_vPos;
    CVector vDir = vToCamera;
    float fLen = (float)sqrt(vDir.z * vDir.z + (vDir.x * vDir.x) + vDir.y * vDir.y);
    if (fLen != 0.0f)
        vDir /= fLen;
    if (vDir.Dot(m_vSortDir) < 0.7071f)
    {
        for (unsigned int i = 0; i < m_cCenters.GetCount(); i++)
            m_cSort[i].m_dwKey = (DWORD)vToCamera.GetDistanceSq(m_cCenters[i]);
        m_cSort.Sort();
        DWORD* pdwOrder = m_cSort.m_pdwOrder;
        unsigned int uFaces = m_cUnsorted.GetCount() / 3;
        if (!m_bNearFirst)
            pdwOrder += uFaces - 1;
        WORD* pwFrom = m_cUnsorted.GetList();
        WORD* pwTo = m_cIndices.GetList();
        if (m_bNearFirst)
        {
            for (unsigned int i = 0; i < uFaces; i++)
            {
                unsigned int uIndex = *pdwOrder++ * 3;
                *pwTo++ = pwFrom[uIndex++];
                *pwTo++ = pwFrom[uIndex++];
                *pwTo++ = pwFrom[uIndex];
            }
        }
        else
        {
            for (unsigned int i = 0; i < uFaces; i++)
            {
                unsigned int uIndex = *pdwOrder-- * 3;
                *pwTo++ = pwFrom[uIndex++];
                *pwTo++ = pwFrom[uIndex++];
                *pwTo++ = pwFrom[uIndex];
            }
        }
        m_vSortDir = vDir;
    }
}

// FUNCTION: AOA_2_8_0 0x525a90
// ?Fill@CDxDynamicMesh@@UAE_NPAVCGfxList@@GGGPAG1@Z
bool CDxDynamicMesh::Fill(CGfxList* pcFVF, WORD wFirstVertex, WORD wFirstIndex, WORD wBase,
                          WORD* pwVertices, WORD* pwIndices)
{
    if (!IsDrawn())
    {
        *pwVertices = 0;
        *pwIndices = 0;
        return true;
    }
    *pwVertices = m_uStride != 0 ? (WORD)(m_cVertices.GetCount() / m_uStride) : 0;
    *pwIndices = (WORD)m_cIndices.GetCount();
#line 588
    AOA_ASSERT(pcFVF->GetContentFlags() == m_cLODList[0].cMesh.GetContentFlags());
    if (wFirstVertex + *pwVertices < (WORD)pcFVF->GetVertexCount()
        && wFirstIndex + *pwIndices < (WORD)pcFVF->m_cIndices.GetCount())
    {
        memcpy(pcFVF->GetVertex(wFirstVertex), m_cVertices.GetList(), m_cVertices.GetCount() * sizeof(DWORD));
        WORD* pwFrom = m_cIndices.GetList();
        WORD* pwTo = &pcFVF->m_cIndices[wFirstIndex];
        for (WORD i = 0; i < *pwIndices; i++)
            *pwTo++ = *pwFrom++ + wBase;
        return true;
    }
    return false;
}

// FUNCTION: AOA_2_8_0 0x525bf0
// ??0CDxDynamicMeshMgr@@QAE@XZ
CDxDynamicMeshMgr::CDxDynamicMeshMgr()
{
    m_cMeshes.SkipFirst();
    m_dwTime = 0;
    m_bChanged = false;
    SetGroup(0);
}

// FUNCTION: AOA_2_8_0 0x525cb0
// ??1CDxDynamicMeshMgr@@QAE@XZ
CDxDynamicMeshMgr::~CDxDynamicMeshMgr()
{
    if (m_uGroup != 0 && g_pcGfx != NULL)
        g_pcGfx->m_cQuadBlocks.RemoveGroup(m_uGroup);
}

// the picture of the dummy, or else of the mesh
static inline DWORD LoadTexture(const char* pcName)
{
    return g_pcGfx->m_pImageMgr->Load(pcName, 0, 0, 0);
}
static inline DWORD LoadTexture(CGfxMat* pcMat, CGfxDummy* pcDummy)
{
    DWORD dwTexture = 0;
    if (pcDummy != NULL && !pcDummy->m_cUnk224.IsEmpty())
        dwTexture = LoadTexture(pcDummy->m_cUnk224.Str());
    else if (pcMat != NULL)
    {
        CGfxMatStage* pcStage = pcMat->FindStage(0);
        if (pcStage != NULL)
            dwTexture = LoadTexture(pcStage->m_cName.m_pcStr);
    }
    return dwTexture;
}

// FUNCTION: AOA_2_8_0 0x525d70
// ?Add@CDxDynamicMeshMgr@@QAEPAVCDxDynamicMesh@@PAVCGfxMesh@@PAVCGfxDummy@@@Z
CDxDynamicMesh* CDxDynamicMeshMgr::Add(CGfxMesh* pcGfxMesh, CGfxDummy* pcDummy)
{
#line 633
    AOA_ASSERT(pcGfxMesh);
    DWORD dwTexture = LoadTexture(&pcGfxMesh->m_pcActiveRenderConfig->m_cMat, pcDummy);
    CStr cName;
    cName.Format("ResDyn_%s", pcGfxMesh->m_cName.Str());
    CDxMesh* pcDxMesh = g_pcGfx->GetMeshMgr()->Add(cName, true);
    if (pcDxMesh->m_sUses.m_iCount == 1)
    {
        pcDxMesh->m_ePrimType = D3DPT_TRIANGLELIST;
        pcDxMesh->SetFVF(CGfxList::MakeFVF(false, true, true, false, 1));
        pcDxMesh->Build(pcGfxMesh, false);
        pcDxMesh->Show(false);
        if (pcDummy != NULL && pcDxMesh->HasDiffuse())
            pcDxMesh->SetAllColors(pcDummy->m_sColor);
    }
    const CMeshStates* pcStageStates;
    const CMeshStates* pcStates;
    if (pcDummy != NULL)
        pcStageStates = (const CMeshStates*)pcDummy->m_cStageStates.GetList();
    else
        pcStageStates = pcGfxMesh->m_pcActiveRenderConfig->m_cStageStates.GetList();
    if (pcDummy != NULL)
        pcStates = (const CMeshStates*)&pcDummy->m_cStates;
    else
        pcStates = pcGfxMesh->GetStates();
    CGfxList* pcList = pcDxMesh;
    const char* pcName = pcGfxMesh->m_cName.m_pcStr;
    CDxDynamicMesh* pcMesh = AddMesh(pcList, pcGfxMesh->m_cNode.GetMatrix(), pcName, dwTexture,
        pcStageStates, SDxFVFLook::ceTSSCount, pcStates);
    if (pcDummy != NULL)
    {
        pcMesh->m_iScale = pcDummy->m_dwUnk214;
        pcMesh->m_bMoved = true;
    }
    pcMesh->SetLODSizes(0, pcGfxMesh->m_fMinSize, pcGfxMesh->m_fMaxSize);
    return pcMesh;
}

// FUNCTION: AOA_2_8_0 0x525f80
// ?Add@CDxDynamicMeshMgr@@QAEPAVCDxDynamicMesh@@PAVCGfxObj@@PAVCGfxDummy@@@Z
CDxDynamicMesh* CDxDynamicMeshMgr::Add(CGfxObj* pcGfxObj, CGfxDummy* pcDummy)
{
#line 688
    AOA_ASSERT(pcGfxObj);
    CStr cName;
    cName.Format("Dy%s", pcGfxObj->m_cName.Str());
    CDxObj* pcDxObj = g_pcGfx->GetObjMgr()->Find(cName);
    if (pcDxObj == NULL)
    {
        pcDxObj = g_pcGfx->GetObjMgr()->Add(cName);
        pcDxObj->Build(pcGfxObj, false, CGfxList::MakeFVF(false, true, true, false, 1));
        pcGfxObj->Link(pcDxObj, CGfxItemBase::ceLinkDxMesh, true);
        pcDxObj->Link(pcGfxObj, CDxObj::ceLinkGfxObj, true);
        pcDxObj->Show(false);
    }
#line 709
    AOA_ASSERT(pcDxObj->GetMeshCount());
    CDxMesh* pcDxMesh = pcDxObj->GetMesh(0);
    CGfxMesh* pcMesh = (CGfxMesh*)pcDxMesh->GetLinkByData(CGfxItemBase::ceLinkGfxItemBase);
    AOA_ASSERT(pcMesh);
    DWORD dwTexture = LoadTexture(&pcMesh->m_pcActiveRenderConfig->m_cMat, pcDummy);
    const CMeshStates* pcStageStates;
    const CMeshStates* pcStates;
    if (pcDummy != NULL)
        pcStageStates = (const CMeshStates*)pcDummy->m_cStageStates.GetList();
    else
        pcStageStates = pcMesh->m_pcActiveRenderConfig->m_cStageStates.GetList();
    if (pcDummy != NULL)
        pcStates = (const CMeshStates*)&pcDummy->m_cStates;
    else
        pcStates = pcMesh->GetStates();
    CGfxList* pcList = pcDxMesh;
    const char* pcName = pcMesh->m_cName.m_pcStr;
    CDxDynamicMesh* pcNew = AddMesh(pcList, pcMesh->m_cNode.GetMatrix(), pcName, dwTexture,
        pcStageStates, SDxFVFLook::ceTSSCount, pcStates);
    pcNew->SetLODSizes(0, pcMesh->m_fMinSize, pcMesh->m_fMaxSize);

    for (int i = 1; i < pcDxObj->GetMeshCount(); i++)
    {
        pcDxMesh = pcDxObj->GetMesh(i);
        pcMesh = (CGfxMesh*)pcDxMesh->GetLinkByData(CGfxItemBase::ceLinkGfxItemBase);
#line 746
        AOA_ASSERT(pcMesh);
        bool bShown = pcMesh->m_fMinSize <= 5.0f && pcMesh->m_fMaxSize >= 4000.0f;
        unsigned int uLOD = pcNew->AddLOD(pcDxMesh, pcMesh->m_cNode.GetMatrix(), bShown);
        pcNew->SetLODSizes(uLOD, pcMesh->m_fMinSize, pcMesh->m_fMaxSize);
    }
    if (pcDummy != NULL)
        pcNew->SetColor(pcDummy->m_sColor.GetARGB());
    return pcNew;
}

// FUNCTION: AOA_2_8_0 0x526410
// ?AddMesh@CDxDynamicMeshMgr@@QAEPAVCDxDynamicMesh@@PAVCGfxList@@PAVCMatrix@@PBDKPBV?$CVarArray@USMeshState@@@@I3@Z
CDxDynamicMesh* CDxDynamicMeshMgr::AddMesh(CGfxList* pcMesh, CMatrix* pcMatrix, const char* pcName, DWORD dwTexture,
                                           const CMeshStates* pcStageStates, unsigned int uStages, const CMeshStates* pcStates)
{
    unsigned int uId;
    CDxDynamicMesh* pcNew = m_cMeshes.AddNew(&uId);
    pcNew->m_uId = uId;
    pcNew->m_dwTexture = dwTexture;
    CStr cName;
    if (pcName != NULL)
        cName.Format("ResDyn_%s", pcName);
    else
        cName.Format("ResDyn_%d", uId);
    pcNew->m_cName.Set(cName.m_pcStr);
    pcNew->AddLOD(pcMesh, pcMatrix, true);
    if (GetGroup() == 0)
        m_uGroup = g_pcGfx->m_cQuadBlocks.AddGroup();

    SDxFVFLook sLook;
    sLook.m_bUnk10 = true;
    sLook.m_dwFVF = pcMesh->GetContentFlags();
    sLook.m_dwTexture = pcNew->m_dwTexture;
    sLook.m_iGroup = GetGroup();
    for (unsigned int i = 0; i < uStages; i++)
        (CMeshStates&)sLook.m_acStageStates[i] = pcStageStates[i];
    (CMeshStates&)sLook.m_cStates = *pcStates;
    int iPlace = FindMeshState(sLook.m_cStates, D3DRENDERSTATE_ALPHABLENDENABLE);
    if (iPlace >= 0 && sLook.m_cStates[iPlace].m_dwValue == TRUE)
        pcNew->m_bSorted = true;
    pcNew->m_uBlock = g_pcGfx->m_cQuadBlocks.Add(sLook, 0, pcNew);
    return pcNew;
}

// FUNCTION: AOA_2_8_0 0x5266f0
// ??1SDxFVFLook@@QAE@XZ

// FUNCTION: AOA_2_8_0 0x526730
// ?Get@CDxDynamicMeshMgr@@QAEPAVCDxDynamicMesh@@I@Z
CDxDynamicMesh* CDxDynamicMeshMgr::Get(unsigned int uId)
{
    return m_cMeshes.IsUsed(uId) ? m_cMeshes.m_cPtrList[uId] : NULL;
}

// CIndexList::Delete with the place by reference; as a member it changes four functions of
// other files, which depend on the number of declarations (placeholder name)
template <class T>
static inline void DeleteAt(CIndexList<T>& rcList, const unsigned int& uSlot)
{
    if (rcList.IsUsed(uSlot))
    {
        delete rcList.m_cPtrList[uSlot];
        rcList.m_cPtrList[uSlot] = NULL;
        rcList.PutFree(uSlot);
    }
}

// FUNCTION: AOA_2_8_0 0x526760
// ?Remove@CDxDynamicMeshMgr@@QAEXI@Z
void CDxDynamicMeshMgr::Remove(unsigned int uId)
{
    if (m_cMeshes.IsUsed(uId))
    {
        CDxDynamicMesh* pcMesh = m_cMeshes.m_cPtrList[uId];
        if (pcMesh != NULL)
            g_pcGfx->m_cQuadBlocks.Remove(pcMesh->m_uBlock, pcMesh);
        DeleteAt(m_cMeshes, uId);
        m_bChanged = true;
    }
}

// FUNCTION: AOA_2_8_0 0x5268a0
// ?Update@CDxDynamicMeshMgr@@QAEXPAUSView@CDx7Api@@PAVCMatrix@@@Z
void CDxDynamicMeshMgr::Update(CDx7Api::SView* psView, CMatrix* pcMatrix)
{
    m_dwTime = psView->m_dwTime;
    if (m_uGroup != 0 && pcMatrix != NULL)
        g_pcGfx->m_cQuadBlocks.SetGroupFrame(m_uGroup, pcMatrix);
    for (CDxDynamicMesh* pcMesh = m_cMeshes.GetFirst(); pcMesh != NULL; pcMesh = m_cMeshes.GetNext())
        pcMesh->Update(psView, pcMatrix);
    m_bChanged = false;
}

// TEMPLATE: AOA_2_8_0 0x526940
// ??1?$auto_ptr@VCUpdateUser@@@std@@QAE@XZ
// TEMPLATE: AOA_2_8_0 0x526a90
// ??1?$CVarArray@USLOD@CDxDynamicMesh@@@@QAE@XZ
// TEMPLATE: AOA_2_8_0 0x526ad0
// ?Remove@?$CVarArray@USLOD@CDxDynamicMesh@@@@QAEXJJ@Z
// TEMPLATE: AOA_2_8_0 0x526c40
// ?Add@?$CVarArray@USLOD@CDxDynamicMesh@@@@QAEIIPBUSLOD@CDxDynamicMesh@@@Z
// TEMPLATE: AOA_2_8_0 0x526e90
// ??1?$CIndexList@VCDxDynamicMesh@@@@QAE@XZ
// FUNCTION: AOA_2_8_0 0x526f20
// ??0SLOD@CDxDynamicMesh@@QAE@XZ
// FUNCTION: AOA_2_8_0 0x526f30
// ??1SLOD@CDxDynamicMesh@@QAE@XZ
