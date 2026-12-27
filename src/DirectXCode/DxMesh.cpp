#line 2 "D:\\dv\\aoa\\Src\\DirectXCode\\DxMesh.cpp"
#include "Str.hpp"
#include "WinTypes.hpp"
#include "DxMesh.hpp"

// GLOBAL: AOA_2_8_0 0x5de0c0
int CDxMeshMgr::s_iNextName = 1;

// FUNCTION: AOA_2_8_0 0x536450
// ??0CDxMesh@@QAE@XZ
CDxMesh::CDxMesh() : m_cFaceCenters(true)
{
    m_pcMgr = NULL;
    m_pcMat = NULL;
    m_bGrown = false;
    m_cFaceLines.Show(false);
    m_cVertexLines.Show(false);
    SetPos(true, false);
    m_bObjShown = true;
    m_bUseMatrix = true;
    m_bUseTextures = true;
    m_cBox.Reset();
}

// FUNCTION: AOA_2_8_0 0x5365a0
// ??1CDxMesh@@UAE@XZ
CDxMesh::~CDxMesh()
{
    RemoveMaterial();
    m_pcMat = NULL;
}

// FUNCTION: AOA_2_8_0 0x536790
// ?Clear@CDxMesh@@QAEXXZ
void CDxMesh::Clear()
{
    m_cFaceLines.Clear(true);
    m_cVertexLines.Clear(true);
    CGfxList::Clear(true);
    m_cBox.Reset();
    UnlinkAll();
    RemoveMaterial();
    m_pcMat = NULL;
}

// FUNCTION: AOA_2_8_0 0x5368f0
// ?OnUnlink@CDxMesh@@UAEXKK_N@Z
void CDxMesh::OnUnlink(unsigned long dwOwnerId, unsigned long dwData, bool bLast)
{
    m_sUses.Release();
}

// FUNCTION: AOA_2_8_0 0x536910
// ?OnLink@CDxMesh@@UAEXKK_N@Z
void CDxMesh::OnLink(unsigned long dwOwnerId, unsigned long dwData, bool bLast)
{
    m_sUses.Add();
}

// FUNCTION: AOA_2_8_0 0x536920
// ?OnFrameAlloc@CDxMesh@@UAEXPAUCDxTex@@PAUSDxFrameUse@@@Z
void CDxMesh::OnFrameAlloc(CDxTex* pcFrame, SDxFrameUse* psUse)
{
    float fWidth = (float)(int)pcFrame->m_pcSurface->m_dwSurfWidth;
    int iWidth = psUse->rcArea.GetWidth();
    float fHeight = (float)(int)pcFrame->m_pcSurface->m_dwSurfHeight;
    float fScaleU = iWidth / fWidth;
    int iHeight = psUse->rcArea.GetHeight();
    float fScaleV = iHeight / fHeight;
    float fU = psUse->rcArea.left;
    fU /= fWidth;
    float fV = psUse->rcArea.top;
    fV /= fHeight;
    CGfxMesh* pcBase = (CGfxMesh*)GetLinkByData(CGfxItemBase::ceLinkGfxItemBase);
    if (pcBase && !pcBase->m_bTiled)
    {
        float* pfUV = (float*)(m_cDataArray.GetList() + m_uTex1Index);
        unsigned int uStep = m_uStride - 2;
        unsigned int i = 0;
        while (i < pcBase->m_cVertices.GetCount())
        {
            const SMeshUV& rsUV = pcBase->m_cVertices[i].m_asUV[0];
            i++;
            *pfUV++ = fScaleU * rsUV.u + fU;
            *pfUV++ = (1.0f - rsUV.v) * fScaleV + fV;
            pfUV += uStep;
        }
    }
}

// FUNCTION: AOA_2_8_0 0x536a30
// ??4CDxMesh@@QAEAAV0@ABV0@@Z
CDxMesh& CDxMesh::operator=(const CDxMesh& rcOther)
{
    m_pcMgr = NULL;
    m_pcMat = NULL;
    m_cFaceLines = rcOther.m_cFaceLines;
    m_cVertexLines = rcOther.m_cVertexLines;
    m_bObjShown = rcOther.m_bObjShown;
    m_bUseMatrix = rcOther.m_bUseMatrix;
    m_bGrown = rcOther.m_bGrown;
    m_bUseTextures = rcOther.m_bUseTextures;
    m_cBox = rcOther.m_cBox;
    return *this;
}

// FUNCTION: AOA_2_8_0 0x536ae0
// ?SetMgr@CDxMesh@@QAEXPAVCDxMeshMgr@@@Z
void CDxMesh::SetMgr(CDxMeshMgr* pcMgr)
{
#line 144
    AOA_ASSERT(pcMgr);
    AOA_ASSERT(m_pcMgr == NULL);
    m_pcMgr = pcMgr;
}

// FUNCTION: AOA_2_8_0 0x536b50
// ?SetPlaceItem@CDxMesh@@QAEXPAVCGfxItemBase@@@Z
void CDxMesh::SetPlaceItem(CGfxItemBase* pcItem)
{
    if (pcItem)
    {
        CLifeLinker* pcOld = GetLinkByData(CGfxItemBase::ceLinkPlaceItem);
        if (pcOld)
            Unlink(pcOld, true);
        Link(pcItem, CGfxItemBase::ceLinkPlaceItem, true);
    }
}

// FUNCTION: AOA_2_8_0 0x536d20
// ?ToD3DMatrix@CDxMesh@@SAXPAU_D3DMATRIX@@PBVCMatrix@@@Z
void CDxMesh::ToD3DMatrix(D3DMATRIX* psOut, const CMatrix* pcMatrix)
{
    psOut->_11 = pcMatrix->m_vRight.x;
    psOut->_12 = pcMatrix->m_vRight.y;
    psOut->_13 = pcMatrix->m_vRight.z;
    psOut->_14 = pcMatrix->m_fPad0c;
    psOut->_21 = pcMatrix->m_vUp.x;
    psOut->_22 = pcMatrix->m_vUp.y;
    psOut->_23 = pcMatrix->m_vUp.z;
    psOut->_24 = pcMatrix->m_fPad1c;
    psOut->_31 = pcMatrix->m_vDir.x;
    psOut->_32 = pcMatrix->m_vDir.y;
    psOut->_33 = pcMatrix->m_vDir.z;
    psOut->_34 = pcMatrix->m_fPad2c;
    psOut->_41 = pcMatrix->m_vPos.x;
    psOut->_42 = pcMatrix->m_vPos.y;
    psOut->_43 = pcMatrix->m_vPos.z;
    psOut->_44 = pcMatrix->m_fPad3c;
}

// the three axes of a matrix (placeholder names, these four are expanded)
static inline void GetAxes(const CMatrix* pcMatrix, CVector& rvRight, CVector& rvUp, CVector& rvDir)
{
    rvRight.Set(pcMatrix->m_vRight.x, pcMatrix->m_vRight.y, pcMatrix->m_vRight.z);
    rvUp.Set(pcMatrix->m_vUp.x, pcMatrix->m_vUp.y, pcMatrix->m_vUp.z);
    rvDir.Set(pcMatrix->m_vDir.x, pcMatrix->m_vDir.y, pcMatrix->m_vDir.z);
}
static inline void GetPosition(const CMatrix* pcMatrix, CVector& rvPos)
{
    rvPos.x = pcMatrix->m_vPos.x;
    rvPos.y = pcMatrix->m_vPos.y;
    rvPos.z = pcMatrix->m_vPos.z;
}
// one axis by its parts, last part first
static inline float DotProduct(float fZ, float fY, float fX, const CVector& rvB)
{
    return fX * rvB.x + fY * rvB.y + fZ * rvB.z;
}
static inline void SetColumn(D3DMATRIX* psOut, int iColumn, const CVector& rvVec)
{
    psOut->m[0][iColumn] = rvVec.x;
    psOut->m[1][iColumn] = rvVec.y;
    psOut->m[2][iColumn] = rvVec.z;
}

// FUNCTION: AOA_2_8_0 0x536d90
// ?ToD3DInverse@CDxMesh@@SAXPAU_D3DMATRIX@@PBVCMatrix@@@Z
void CDxMesh::ToD3DInverse(D3DMATRIX* psOut, const CMatrix* pcMatrix)
{
    CVector vRight;
    CVector vUp;
    CVector vDir;
    GetAxes(pcMatrix, vRight, vUp, vDir);
    SetColumn(psOut, 0, vRight);
    psOut->_12 = vUp.x;
    psOut->_22 = vUp.y;
    psOut->_32 = vUp.z;
    psOut->_13 = vDir.x;
    psOut->_23 = vDir.y;
    psOut->_33 = vDir.z;
    CVector vPos;
    GetPosition(pcMatrix, vPos);
    psOut->_41 = -DotProduct(vRight.z, vRight.y, vRight.x, vPos);
    psOut->_42 = -DotProduct(vUp.z, vUp.y, vUp.x, vPos);
    psOut->_43 = -DotProduct(vDir.z, vDir.y, vDir.x, vPos);
}

// FUNCTION: AOA_2_8_0 0x536e80
// ?AddVertices@CDxMesh@@QAEIAAV?$CVarArray@USMeshVertex@@@@_N1@Z
unsigned int CDxMesh::AddVertices(CVarArray<SMeshVertex>& rcVertexList, bool bFlipV, bool bReplace)
{
#line 250
    AOA_ASSERT(rcVertexList.GetCount() > 0);
#line 252
    AOA_ASSERT(GetFlags());
    if (GetStride() == 0)
        Rebuild();
    if (bReplace)
        m_cBox.Reset();
#line 262
    AOA_ASSERT(GetStride() > 0);
    int wFirst = (WORD)CGfxList::AddVertices(rcVertexList.GetCount(), !bReplace);
    float* pfPos = GetVertex(wFirst);
    float* pfNormal = GetNormal(wFirst);
    DWORD* pdwDiffuse = GetDiffuse(wFirst);
    DWORD* pdwSpecular = GetSpecular(wFirst);
    float* pfUV = GetUV(wFirst);
    unsigned int uStride = m_uStride;
    unsigned int uUVCount = m_uVertexUVCount;
    int iCount = rcVertexList.GetCount();
    DWORD dwFlags = m_uFlags;
    for (int i = 0; i < iCount; i++)
    {
        pfPos[0] = D3DVAL(rcVertexList[i].m_vPos.x);
        pfPos[1] = D3DVAL(rcVertexList[i].m_vPos.y);
        pfPos[2] = D3DVAL(rcVertexList[i].m_vPos.z);
        m_cBox.AddPoint(pfPos[0], pfPos[1], pfPos[2]);
        if (dwFlags & D3DFVF_XYZRHW)
            pfPos[3] = 0.01f;
        if (dwFlags & D3DFVF_NORMAL)
        {
            pfNormal[0] = D3DVAL(rcVertexList[i].m_vNormal.x);
            pfNormal[1] = D3DVAL(rcVertexList[i].m_vNormal.y);
            pfNormal[2] = D3DVAL(rcVertexList[i].m_vNormal.z);
        }
        if (dwFlags & D3DFVF_DIFFUSE)
            *pdwDiffuse = rcVertexList[i].m_sColor.GetARGB();
        if (dwFlags & D3DFVF_SPECULAR)
            *pdwSpecular = 0;
        if (dwFlags & D3DFVF_TEXCOUNT_MASK)
        {
            for (unsigned int uTex = 0; uTex < uUVCount; uTex++)
            {
                pfUV[uTex * 2] = rcVertexList[i].m_asUV[uTex].u;
                if (bFlipV)
                    pfUV[uTex * 2 + 1] = 1.0f - rcVertexList[i].m_asUV[uTex].v;
                else
                    pfUV[uTex * 2 + 1] = rcVertexList[i].m_asUV[uTex].v;
            }
        }
        pfPos += uStride;
        pfNormal += uStride;
        pdwDiffuse += uStride;
        pdwSpecular += uStride;
        pfUV += uStride;
    }
    m_bGrown = true;
    return wFirst;
}

// FUNCTION: AOA_2_8_0 0x5371e0
// ?AddFaces@CDxMesh@@QAEIAAV?$CVarArray@USMeshFace@@@@G_N@Z
unsigned int CDxMesh::AddFaces(CVarArray<SMeshFace>& rcFaceList, WORD wFirstVertex, bool bReplace)
{
    unsigned int uFaces = rcFaceList.GetCount();
#line 361
    AOA_ASSERT(rcFaceList.GetCount() > 0);
    unsigned int uFirst = m_cIndices.GetCount();
    WORD* puiIndexData = AddIndices(uFaces * 3, !bReplace);
#line 366
    AOA_ASSERT(puiIndexData);
    for (unsigned int i = 0; i < uFaces; i++)
    {
        WORD* puiDest = &puiIndexData[i * 3];
        puiDest[0] = rcFaceList[i].m_awVertex[0] + wFirstVertex;
        puiDest[1] = rcFaceList[i].m_awVertex[1] + wFirstVertex;
        puiDest[2] = rcFaceList[i].m_awVertex[2] + wFirstVertex;
    }
    return uFirst;
}

// FUNCTION: AOA_2_8_0 0x5372b0
// ?MakeFaceLines@CDxMesh@@QAEXXZ
void CDxMesh::MakeFaceLines()
{
    CGfxMesh* pcBase = (CGfxMesh*)GetLinkByData(CGfxItemBase::ceLinkGfxItemBase);
    if (pcBase)
    {
#line 410
        AOA_ASSERT(pcBase->IsMesh());
        m_cFaceLines.Empty();
        m_cFaceLines.m_ePrimType = D3DPT_LINELIST;
        m_cFaceLines.SetFVF(D3DFVF_XYZ | D3DFVF_DIFFUSE);
        m_cFaceLines.Rebuild();
        unsigned int uStride = m_cFaceLines.m_uStride;
        m_cFaceLines.AddVertices(pcBase->m_cPlanes.GetCount() * 2, false);
        unsigned int uIndices = pcBase->m_cPlanes.GetCount() * 2;
        WORD* puiIndexData = m_cFaceLines.AddIndices(uIndices, false);
#line 426
        AOA_ASSERT(puiIndexData);
        MakeFaceCenters();
        for (unsigned int i = 0; i < uIndices; i++)
            puiIndexData[i] = (WORD)i;
        float fLength = (pcBase->m_cBox.m_fRadius / 10.0f) + 10.0f;
        for (unsigned int uFace = 0; uFace < pcBase->m_cPlanes.GetCount(); uFace++)
        {
            CVector* pvCenter = &m_cFaceCenters[uFace];
            unsigned int uFirst = uFace << 1;
            float* pfPos = m_cFaceLines.GetVertex(uFirst);
            DWORD* pdwColor = m_cFaceLines.GetDiffuse(uFirst);
            *(CVector*)pfPos = *pvCenter;
            *pdwColor = 0x11ff;
            pfPos += uStride;
            pdwColor += uStride;
            *(CVector*)pfPos = pcBase->m_cPlanes[uFace].m_vNormal * fLength + *pvCenter;
            *pdwColor = 0xffffff;
        }
    }
}

// FUNCTION: AOA_2_8_0 0x537510
// ?MakeFaceCenters@CDxMesh@@QAEXXZ
void CDxMesh::MakeFaceCenters()
{
    unsigned int uIndices = m_cIndices.GetCount();
    if (uIndices == 0)
        return;
    m_cFaceCenters.SetSize(uIndices / 3);
    WORD* pwIndex = m_cIndices.GetList();
    WORD* pwLast = pwIndex + m_cIndices.GetCount() - 1;
    DWORD* pdwData = m_cDataArray.GetList();
    unsigned int uStride = m_uStride;
    CVector* pvCenter = m_cFaceCenters.GetList();
    while (pwIndex <= pwLast)
    {
        *pvCenter = *(CVector*)(pdwData + *pwIndex++ * uStride);
        *pvCenter += *(CVector*)(pdwData + *pwIndex++ * uStride);
        *pvCenter += *(CVector*)(pdwData + *pwIndex++ * uStride);
        *pvCenter *= 1.0f / 3.0f;
        pvCenter++;
    }
}

// FUNCTION: AOA_2_8_0 0x537630
// ?MakeVertexLines@CDxMesh@@QAEXXZ
void CDxMesh::MakeVertexLines()
{
    CGfxMesh* pcBase = (CGfxMesh*)GetLinkByData(CGfxItemBase::ceLinkGfxItemBase);
    if (pcBase)
    {
#line 526
        AOA_ASSERT(pcBase->IsMesh());
        m_cVertexLines.Empty();
        m_cVertexLines.m_ePrimType = D3DPT_LINELIST;
        m_cVertexLines.SetFVF(D3DFVF_XYZ | D3DFVF_DIFFUSE);
        m_cVertexLines.Rebuild();
        unsigned int uStride = m_cVertexLines.m_uStride;
        m_cVertexLines.AddVertices(pcBase->m_cVertices.GetCount() * 2, false);
        unsigned int uIndices = pcBase->m_cVertices.GetCount() * 2;
        WORD* puiIndexData = m_cVertexLines.AddIndices(uIndices, false);
#line 545
        AOA_ASSERT(puiIndexData);
        for (unsigned int i = 0; i < uIndices; i++, puiIndexData++)
            *puiIndexData = (WORD)i;
        float fLength = pcBase->m_cBox.m_fRadius / 10.0f + 10.0f;
        for (unsigned int uVertex = 0; uVertex < pcBase->m_cVertices.GetCount(); uVertex++)
        {
            unsigned int uFirst = uVertex << 1;
            float* pfPos = m_cVertexLines.GetVertex(uFirst);
            DWORD* pdwColor = m_cVertexLines.GetDiffuse(uFirst);
            CVector vPos = pcBase->m_cVertices[uVertex].m_vPos;
            *(CVector*)pfPos = vPos;
            *pdwColor = 0xff1100;
            pfPos += uStride;
            pdwColor += uStride;
            *(CVector*)pfPos = pcBase->m_cVertices[uVertex].m_vNormal * fLength + vPos;
            *pdwColor = 0x303030;
        }
    }
}

// FUNCTION: AOA_2_8_0 0x537870
// ?SetMaterial@CDxMesh@@QAEXPAVCGfxMat@@@Z
void CDxMesh::SetMaterial(CGfxMat* pcMat)
{
    RemoveMaterial();
    m_pcMat = g_pcGfx->m_pcMatMgr->Add(pcMat->m_cName);
    m_pcMat->SetDiffuse(pcMat->m_sData.m_sColor16);
    m_pcMat->SetAmbient(pcMat->m_sData.m_sColor12);
    m_pcMat->SetGlow(pcMat->m_sData.m_wAmount10);
    pcMat->m_pcTarget = m_pcMat;
}

// FUNCTION: AOA_2_8_0 0x537920
// ?DrawPrimitive@CDxMesh@@QAEXPAVCGfxItemBase@@PAUIDirect3DDevice7@@K@Z
void CDxMesh::DrawPrimitive(CGfxItemBase* pcItem, IDirect3DDevice7* piDevice, DWORD dwFlags)
{
    D3DMATRIX sMatrix;
    CGfxItemBase* pcPlace = (CGfxItemBase*)GetLinkByData(CGfxItemBase::ceLinkPlaceItem);
    CGfxMesh* pcMesh;
    if (pcItem && pcItem->IsMesh())
        pcMesh = (CGfxMesh*)pcItem;
    else
        pcMesh = (CGfxMesh*)GetLinkByData(CGfxItemBase::ceLinkGfxItemBase);
    if (m_pcMat)
        m_pcMat->Use(false);
    CDxStageStates* pcStates = &g_pcGfx->m_c3DSurface.m_cStageStates;
    if (pcMesh && m_bUseTextures)
    {
        Select(0);
        for (unsigned int i = 0; i < 3; i++)
        {
            if (pcMesh->m_pcActiveRenderConfig->m_cStageStates[i].GetCount() == 0 && !pcMesh->m_pcActiveRenderConfig->m_cMat.GetStage(i))
                pcStates->Set(i, D3DTSS_COLOROP, D3DTOP_DISABLE);
            else
                pcStates->SetAll(i, &pcMesh->m_pcActiveRenderConfig->m_cStageStates[i], true);
        }
        CGfxMatStage* pcStage = pcMesh->m_pcActiveRenderConfig->m_cMat.FindStage(1);
        if (pcStage && pcStage->m_sTile.m_bBySize)
        {
            CGfxItemBase* pcParent = (CGfxItemBase*)pcMesh->GetLinkByData(ceLinkItemParent);
            if (pcParent)
            {
                float fSize = pcParent->m_fSize;
                if (fSize < pcStage->m_sTile.m_fMinSize)
                    fSize = pcStage->m_sTile.m_fMinSize;
                float fScale = 1.0f - pcStage->m_sTile.m_fMinSize / fSize;
                int iStage = pcStage->m_iIndex;
                float f00 = fScale * pcStage->m_sTile.m_fScaleX;
                float f01 = fScale * pcStage->m_sTile.m_fSkewXY;
                float f10 = fScale * pcStage->m_sTile.m_fSkewYX;
                float f11 = fScale * pcStage->m_sTile.m_fScaleY;
                pcStates->Set(iStage, D3DTSS_BUMPENVMAT00, *(DWORD*)&f00);
                pcStates->Set(iStage, D3DTSS_BUMPENVMAT01, *(DWORD*)&f01);
                pcStates->Set(iStage, D3DTSS_BUMPENVMAT10, *(DWORD*)&f10);
                pcStates->Set(iStage, D3DTSS_BUMPENVMAT11, *(DWORD*)&f11);
            }
        }
    }
    if (pcItem == NULL && pcMesh)
    {
        int iLinks = m_cLinks.GetCount();
        for (int i = 0; i < iLinks; i++)
        {
            CGfxItemBase* pcLink = (CGfxItemBase*)m_cLinks[i].m_pcLink;
            unsigned long dwData = pcLink->GetLinkData(this);
            if (pcLink && dwData == CGfxItemBase::ceLinkDxMesh)
            {
                ToD3DMatrix(&sMatrix, pcLink->GetWorldMatrix());
                piDevice->SetTransform(D3DTRANSFORMSTATE_WORLD, &sMatrix);
                if (m_bShown && GetVertexCount() != 0)
                    Draw(piDevice, dwFlags);
                if (m_cFaceLines.m_bShown && m_cFaceLines.GetVertexCount() != 0)
                    m_cFaceLines.Draw(piDevice, 0);
                if (m_cVertexLines.m_bShown && m_cVertexLines.GetVertexCount() != 0)
                    m_cVertexLines.Draw(piDevice, 0);
            }
            else
                g_cLog.Printf("WARNING (CDxMesh::DrawPrimitive) Mesh(%s) LinkType is not valid (%d)", CGfxNamed::m_cName.Str(), dwData);
        }
    }
    else
    {
        if (pcPlace == NULL)
            pcPlace = pcMesh;
        if (m_bUseMatrix && pcPlace)
        {
            ToD3DMatrix(&sMatrix, pcPlace->GetWorldMatrix());
            piDevice->SetTransform(D3DTRANSFORMSTATE_WORLD, &sMatrix);
        }
        if (m_bShown && GetVertexCount() != 0)
            Draw(piDevice, dwFlags);
        if (m_cFaceLines.m_bShown || m_cVertexLines.m_bShown)
            g_pcGfx->m_c3DSurface.m_cRenderStates.Set(D3DRENDERSTATE_LIGHTING, FALSE);
        if (m_cFaceLines.m_bShown && m_cFaceLines.GetVertexCount() != 0)
            m_cFaceLines.Draw(piDevice, 0);
        if (m_cVertexLines.m_bShown && m_cVertexLines.GetVertexCount() != 0)
            m_cVertexLines.Draw(piDevice, 0);
    }
}

// FUNCTION: AOA_2_8_0 0x537d50
// ?SetGfxItem@CDxMesh@@QAEXPAVCGfxItemBase@@@Z
void CDxMesh::SetGfxItem(CGfxItemBase* pcItem)
{
    Link(pcItem, CGfxItemBase::ceLinkGfxItemBase, true);
    pcItem->SetLinkData(this, CGfxItemBase::ceLinkDxMesh);
}

// FUNCTION: AOA_2_8_0 0x537e50
// ?Build@CDxMesh@@QAEXPAVCGfxMesh@@_N@Z
void CDxMesh::Build(CGfxMesh* pcMesh, bool bSetFormat)
{
#line 760
    AOA_ASSERT(GetLinkByData( CGfxItemBase::ceLinkGfxItemBase ) == NULL);
    m_ePrimType = D3DPT_TRIANGLELIST;
    if (bSetFormat)
    {
        SetPos(true, false);
        SetNormal(true);
        if (pcMesh->m_bDiffuse)
            SetDiffuse(true);
        unsigned int uTexCount = pcMesh->m_uTexCount;
        if (uTexCount > 0)
        {
            if (pcMesh->HasConfig(CGfxMesh::ceBumpMapped))
            {
                if (g_cDxSettings.m_bFlag0)
                {
                    uTexCount = 2;
                    pcMesh->SetConfig("BumpMapped", false);
                }
                else
                    pcMesh->SetConfig("SimpleTextured", false);
            }
            SetTexCount(uTexCount);
        }
    }
    AddVertices(pcMesh->m_cVertices, true, true);
    AddFaces(pcMesh->m_cFaces, 0, true);
    if (m_cFaceLines.m_bShown)
        MakeFaceLines();
    if (m_cVertexLines.m_bShown)
        MakeVertexLines();
    D3DDEVICEDESC7* psDevice = g_pcGfx->m_sDeviceEnum.GetCurrent();
    for (unsigned int uStage = 0; uStage < 3; uStage++)
    {
        CMeshStates& rcStates = pcMesh->m_pcActiveRenderConfig->m_cStageStates[uStage];
        int iState = FindMeshState(rcStates, D3DTSS_COLOROP);
        if (iState >= 0)
        {
            if (rcStates[iState].m_dwValue == D3DTOP_ADDSIGNED && 0 == (psDevice->dwTextureOpCaps & D3DTEXOPCAPS_ADDSIGNED))
            {
                g_cLog.Printf("Status: Replacing unsupported texture state with safe value.");
                SetMeshState(rcStates, rcStates[iState].m_dwType, D3DTOP_MODULATE);
            }
            if (rcStates[iState].m_dwValue == D3DTOP_ADD && 0 == (psDevice->dwTextureOpCaps & D3DTEXOPCAPS_ADD))
            {
                g_cLog.Printf("Status: Replacing unsupported texture state with safe value.");
                SetMeshState(rcStates, rcStates[iState].m_dwType, D3DTOP_MODULATE);
            }
        }
    }
}

// FUNCTION: AOA_2_8_0 0x5380e0
// ?BuildEdges@CDxMesh@@QAEXPAVCGfxMesh@@_N@Z
void CDxMesh::BuildEdges(CGfxMesh* pcMesh, bool bSetFormat)
{
#line 840
    AOA_ASSERT(GetLinkByData( CGfxItemBase::ceLinkGfxItemBase ) == NULL);
    m_ePrimType = D3DPT_LINELIST;
    if (bSetFormat)
    {
        SetFVF(0);
        SetPos(true, false);
        SetNormal(true);
        if (pcMesh->m_bDiffuse)
            SetDiffuse(true);
        if (pcMesh->m_uTexCount > 0)
            SetTexCount(pcMesh->m_uTexCount);
        else
            ClearTex();
    }
    AddVertices(pcMesh->m_cVertices, true, true);
    CVarArray<SMeshFace>& rcFaces = pcMesh->m_cFaces;
    for (unsigned int i = 0; i < rcFaces.GetCount(); i++)
    {
        AddFaceEdges(rcFaces[i]);
    }
}

// a dot product, y first
static inline float DotFromY(const CVector* pvA, const CVector& rvB)
{
    float fDot = pvA->y * rvB.y;
    fDot = fDot + pvA->z * rvB.z;
    fDot = fDot + pvA->x * rvB.x;
    return fDot;
}

// FUNCTION: AOA_2_8_0 0x538230
// ?SetFacingEdges@CDxMesh@@QAEXABVCVector@@@Z
void CDxMesh::SetFacingEdges(const CVector& rvDir)
{
    CGfxMesh* pcBase = (CGfxMesh*)GetLinkByData(CGfxItemBase::ceLinkGfxItemBase);
    if (pcBase)
    {
        CVarArray<SMeshPlane>& rcPlanes = pcBase->m_cPlanes;
        m_cIndices.Empty();
        m_ePrimType = D3DPT_LINELIST;
        for (unsigned int i = 0; i < pcBase->m_cFaces.GetCount(); i++)
        {
            SMeshFace& rsFace = pcBase->m_cFaces[i];
            if (DotFromY(&rvDir, rcPlanes[i].m_vNormal) < 0.0f)
                AddFaceEdges(rsFace);
        }
    }
}

// FUNCTION: AOA_2_8_0 0x538380
// ?ProjectTexture@CDxMesh@@QAEXIABVCVector@@0PBV2@@Z
void CDxMesh::ProjectTexture(unsigned int uStage, const CVector& rvCenter, const CVector& rvDir, const CVector* pvUp)
{
    if (uStage < m_uVertexUVCount)
    {
        CVarArray<DWORD>& rcData = m_cDataArray;
        CVector vRight;
        CVector vUp;
        if (pvUp == NULL)
        {
            vRight = CVector(0.0f, 1.0f, 0.0f);
            vRight.CrossWith(rvDir);
            vRight.NormalizeLen();
            vUp = rvDir;
            vUp.CrossWith(vRight);
            vUp.NormalizeLen();
        }
        else
        {
            vUp = rvDir;
            vUp.CrossWith(*pvUp);
            vUp.NormalizeLen();
            vRight = vUp;
            vRight.CrossWith(rvDir);
            vRight.NormalizeLen();
        }
        CGfxMesh* pcBase = (CGfxMesh*)GetLinkByData(CGfxItemBase::ceLinkGfxItemBase);
        float fSize = pcBase->m_fRadius * 2;
        float* pfUV = (float*)&m_cDataArray[m_uTex1Index + uStage * 2];
        DWORD* pdwPos = &rcData[0];
        unsigned int uStride = m_uStride;
        for (unsigned int i = 0; i < GetVertexCount(); i++)
        {
            CVector* pvPos = (CVector*)pdwPos;
            CVector vPos;
            vPos.SetDiff(*pvPos, rvCenter);
            float fU = vPos.Dot(vRight);
            float fV = vPos.Dot(vUp) / fSize + 0.5f;
            pfUV[0] = fU / fSize + 0.5f;
            pfUV[1] = fV;
            pdwPos += uStride;
            pfUV += uStride;
        }
    }
}

// FUNCTION: AOA_2_8_0 0x5386a0
// ?Dot@CVector@@QBEMABV1@@Z

// FUNCTION: AOA_2_8_0 0x5386c0
// ??0CDxMeshMgr@@QAE@XZ
CDxMeshMgr::CDxMeshMgr()
{
    m_pcCurrent = NULL;
}

CDxMeshMgr::~CDxMeshMgr()
{
}

// FUNCTION: AOA_2_8_0 0x5386e0
// ?Add@CDxMeshMgr@@QAEPAVCDxMesh@@XZ
CDxMesh* CDxMeshMgr::Add()
{
    CStr cName(128);
    cName.Format("Mesh%d", s_iNextName);
    return Add(cName, false);
}

// FUNCTION: AOA_2_8_0 0x5387f0
// ?Add@CDxMeshMgr@@QAEPAVCDxMesh@@ABVCStr@@_N@Z
CDxMesh* CDxMeshMgr::Add(const CStr& rcName, bool bShare)
{
    CDxMeshNode* pcNode = bShare ? FindName(rcName) : NULL;
    CDxMesh* pcMesh;
    if (pcNode)
    {
        pcMesh = pcNode->m_pcItem;
        pcMesh->m_sUses.Add();
    }
    else
    {
        pcMesh = AddNode()->m_pcItem;
        pcMesh->SetName(rcName);
        pcMesh->SetMgr(this);
    }
    return pcMesh;
}

// FUNCTION: AOA_2_8_0 0x538980
// ?Remove@CDxMeshMgr@@QAEXPAVCDxMesh@@PAVCLifeLinker@@@Z
void CDxMeshMgr::Remove(CDxMesh* pcDxMesh, CLifeLinker* pcUser)
{
#line 1137
    AOA_ASSERT(pcDxMesh->m_pcMgr == this);
    for (CDxMeshNode* pcNode = m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
    {
        if (pcNode->m_pcItem == pcDxMesh)
            break;
    }
    if (pcNode)
    {
        if (pcNode == m_pcCurrent)
            m_pcCurrent = NULL;
        if (pcUser && pcDxMesh->m_cLinks.m_uCount)
            pcUser->Unlink(pcDxMesh, true);
        pcDxMesh->m_sUses.Release();
        if (pcDxMesh->m_sUses.m_iCount <= 0)
            pcNode->DeleteNode();
    }
}

// FUNCTION: AOA_2_8_0 0x538ab0
// ?ProjectBumpTextures@CDxMeshMgr@@QAEXPBVCVector@@V2@0@Z
void CDxMeshMgr::ProjectBumpTextures(const CVector* pvEye, CVector vLight, const CVector* pvUp)
{
    for (CDxMeshNode* pcNode = m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
    {
        CDxMesh* pcMesh = pcNode->m_pcItem;
        CGfxList* pcList = pcMesh;
        if (pcList->m_uVertexUVCount > 1)
        {
            CGfxMesh* pcGfx = (CGfxMesh*)pcMesh->GetLinkByData(CGfxItemBase::ceLinkGfxItemBase);
            if (pcGfx && stricmp(pcGfx->GetActiveConfigName(), "BumpMapped") == 0)
            {
                CGfxItemBase* pcParent = (CGfxItemBase*)pcGfx->GetLinkByData(ceLinkItemParent);
                if (pcGfx->IsDrawn() && (!pcParent || pcParent->m_bInView))
                {
                    CVector vEye;
                    vEye = *pvEye - *(CVector*)pcGfx->GetWorldPos();
                    pcGfx->ToLocalDir(&vEye.x, &vEye.y, &vEye.z);
                    pcGfx->ToLocalDir(&vLight.x, &vLight.y, &vLight.z);
                    float fLen = vEye.GetLen();
                    vLight *= 512.0f;
                    vLight -= vEye;
                    vLight.NormalizeLen();
                    vEye = -vLight * fLen;
                    pcMesh->ProjectTexture(1, vEye, vLight, pvUp);
                }
            }
        }
    }
}

// the node before pcNode (placeholder name)
static inline CDxMeshNode* GetPrev(CDxMeshNode* pcNode)
{
    return pcNode->m_pcPrev;
}

// FUNCTION: AOA_2_8_0 0x538d20
// ?SortByTexture@CDxMeshMgr@@QAEXXZ
void CDxMeshMgr::SortByTexture()
{
    CDxMeshNode* pcNode = m_pcFirstNode;
    while (pcNode)
    {
        CDxMesh* pcMesh = pcNode->m_pcItem;
        CDxTex* psFrame = pcMesh->GetFrame(0);
        CDxMeshNode* pcBefore = pcNode->m_pcPrev;
        CDxMeshNode* pcThis = pcNode;
        pcNode = pcNode->m_pcNext;
        if (psFrame)
        {
            // the one just before already stands right
            CDxMeshNode* pcStart = pcBefore ? GetPrev(pcBefore) : NULL;
            for (CDxMeshNode* pcPrev = pcStart; pcPrev; pcPrev = pcPrev->m_pcPrev)
            {
                CDxMesh* pcOther = pcPrev->m_pcItem;
                if (pcOther->GetFrame(0) == psFrame)
                {
                    pcThis->MoveAfter(pcPrev);
                    break;
                }
            }
        }
    }
}

// FUNCTION: AOA_2_8_0 0x538ef0
// ?Draw@CDxMeshMgr@@QAEXPAUIDirect3DDevice7@@@Z
void CDxMeshMgr::Draw(IDirect3DDevice7* piDevice)
{
    CDxRenderStates* pcStates = &g_pcGfx->m_c3DSurface.m_cRenderStates;
    for (CDxMeshNode* pcNode = m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
    {
        CDxMesh* pcMesh = pcNode->m_pcItem;
        if (pcMesh->m_bObjShown && pcMesh->m_bShown)
        {
            for (unsigned int i = 0; i < pcMesh->m_cLinks.m_uCount; i++)
            {
                CGfxMesh* pcGfx = (CGfxMesh*)pcMesh->m_cLinks[i].m_pcLink;
                if (pcGfx->IsDrawn())
                {
                    if (pcGfx->m_eType == CGfxItemBase::ceTypeMesh)
                        pcStates->SetAll(pcGfx->GetStates(), true);
                    pcMesh->DrawPrimitive(pcGfx, piDevice, 0);
                }
            }
        }
    }
}

// TEMPLATE: AOA_2_8_0 0x538f80
// ?AddNode@?$CLinkIDList@VCDxMesh@@I@@QAEPAV?$CLinkIDNode@VCDxMesh@@I@@XZ
// SYNTHETIC: AOA_2_8_0 0x5390e0
// ??_G?$CLinkIDNode@VCDxMesh@@I@@UAEPAXI@Z
// VTABLE: AOA_2_8_0 0x59f44c
// class CLinkIDNode<CDxMesh, unsigned int>
// TEMPLATE: AOA_2_8_0 0x539210
// ??0?$CLinkIDNode@VCDxMesh@@I@@QAE@PAV?$CLinkIDList@VCDxMesh@@I@@@Z

// emitted here from headers
// SYNTHETIC: AOA_2_8_0 0x539330
// ??_ECDxMesh@@WCA@AEPAXI@Z
