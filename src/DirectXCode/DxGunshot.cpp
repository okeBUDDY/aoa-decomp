#line 2 "D:\\dv\\aoa\\src\\DirectXCode\\DxGunshot.cpp"
// The shots in flight (original: D:\dv\aoa\src\DirectXCode\DxGunshot.cpp,
// 0x531700-0x53307a).
#include "Str.hpp"
#include "WinTypes.hpp"
#include <math.h>
#include "AoAAssert.hpp"
#include "AoAGame.h"
#include "GfxObj.hpp"
#include "AoA_Gunshot.hpp"
#include "DxGunshot.hpp"

#define SHOT_VERTEX        (D3DFVF_XYZ | D3DFVF_DIFFUSE)
#define SHOT_TEXTURE       "gs3.tga"
#define TEXTURE_SIZE       256.0f
#define MAX_SHOT_DIST      150000.0f
#define MIN_OTHER_AHEAD    140.0f       // nearer shots of other ships are left out
#define GROW_TIME          50           // ms until a shot has its full length
#define FAR_SHOT_DIST      22000.0f     // where a shot is half as wide as it should be
#define MIN_SHOT_WIDTH     0.8f         // in pixels
#define MAX_BLOBS          4
#define BLOB_SHRINK        0.85f
#define BLOB_TEXTURE       0.21875f
#define NEAR_SHOT          10.0f
#define END_ON_COS         0.99619f     // 5 degrees
#define MIN_BEAM_ANGLE     0.0010471975f

// the cosine of the widest angle from the view's axis at which a shot shows
// GLOBAL: AOA_2_8_0 0x59f35c
const float MIN_VIEW_COS = 0.62469506f;

// the value at fX of the line through two points
static inline float Interpolate(float fX, float fX1, float fY1, float fX2, float fY2)
{
    return ((fY2 - fY1) * fX - (fX1 * fY2 - fX2 * fY1)) / (fX2 - fX1);
}

static inline float Abs(float f)
{
    return f > 0.0f ? f : -f;
}

// FUNCTION: AOA_2_8_0 0x531700
// ??0CDxGunshot@@QAE@XZ
CDxGunshot::CDxGunshot()
{
    m_pcTarget = NULL;
    m_dwUnk70 = 0;
    m_dwUnk74 = 0;
    m_cLists.SetSize(ceListCount);
    for (unsigned int i = 0; i < m_cLists.GetCount(); i++)
    {
        DWORD dwFVF = SHOT_VERTEX;
        D3DPRIMITIVETYPE eType = D3DPT_TRIANGLELIST;
        switch (i)
        {
        case ceListLines:
            eType = D3DPT_LINELIST;
            break;
        case ceListQuads:
            dwFVF = SHOT_VERTEX | D3DFVF_TEX1;
            break;
        }
        m_cLists[i].m_ePrimType = eType;
        m_cLists[i].SetFVF(dwFVF);
        m_cLists[i].Rebuild();
    }
}

// SYNTHETIC: AOA_2_8_0 0x5317e0
// ??_GCDxGunshot@@UAEPAXI@Z

// FUNCTION: AOA_2_8_0 0x531800
// ??1CDxGunshot@@UAE@XZ
CDxGunshot::~CDxGunshot()
{
}

// FUNCTION: AOA_2_8_0 0x531880
// ?SetTarget@CDxGunshot@@QAEXPAVCDx3DSurface@@@Z
void CDxGunshot::SetTarget(CDx3DSurface* pcTarget)
{
#line 77
    AOA_ASSERT(pcTarget);
    m_pcTarget = pcTarget;
    SetTexture(SHOT_TEXTURE, true);
}

// FUNCTION: AOA_2_8_0 0x5318c0
// ?Update@CDxGunshot@@QAEXPAVCGameShip@@PAV?$CLinkIDNode@VCGunshot@@I@@PAUSView@CDx7Api@@@Z
void CDxGunshot::Update(CGameShip* pcSelf, CLinkIDNode<CGunshot, unsigned int>* pcNode, CDx7Api::SView* psView)
{
#line 88
    AOA_ASSERT(m_pcTarget);
    AOA_ASSERT(pcSelf);

    for (unsigned int i = 0; i < m_cLists.GetCount(); i++)
        m_cLists[i].Empty();

    if (!pcNode)
        return;
    SInfo sInfo;
    for (CLinkIDNode<CGunshot, unsigned int>* pcCur = pcNode; pcCur; pcCur = pcCur->m_pcNext)
    {
        CGunshot* pcShot = pcCur->m_pcItem;
        CGfxObj* pcLabel = pcSelf->m_pLabel;
        sInfo.vDir.SetDiff(*(CVector*)&pcShot->m_vPos, *(CVector*)&pcLabel->m_cNode.m_cFrame.m_vPos);
        sInfo.fDistFromSelf = sInfo.vDir.GetLenDot();
        CFrame* pcFrame = pcLabel->m_cNode.GetMatrix();
        sInfo.vAxis.Set(pcFrame->m_vDir.x, pcFrame->m_vDir.y, pcFrame->m_vDir.z);
        sInfo.fAhead = sInfo.vDir.Dot(sInfo.vAxis);
        if (sInfo.fDistFromSelf < MAX_SHOT_DIST
            && (pcShot->m_pcShooter->m_dwNetId == pcSelf->m_dwNetId || sInfo.fAhead >= MIN_OTHER_AHEAD))
        {
            sInfo.fWidth = pcShot->m_dwCaliber / 100.0f;
            sInfo.fWidth *= 56.0f;
            sInfo.fWidth /= 36.0f;
            sInfo.fLength = pcShot->m_dwMuzzleSpeed * 2.5f;
            sInfo.fLength /= 60.0f;
            float fStart = sInfo.fLength / 12.0f;
            if (pcShot->m_dwAge < GROW_TIME)
            {
                sInfo.fLength = (sInfo.fLength - fStart) * pcShot->m_dwAge / GROW_TIME + fStart;
            }
            sInfo.vDir /= sInfo.fDistFromSelf;
            sInfo.fCos = sInfo.fAhead / sInfo.fDistFromSelf;
            if ((DWORD)pcShot->m_iGrade >= 7)
                sInfo.sColor.Set(255, 180, 180, 255);
            else
                sInfo.sColor.Set(255, 255, 255, 255);

            if (sInfo.fCos >= MIN_VIEW_COS)
            {
                if ((DWORD)pcShot->m_iGrade >= 5 && (DWORD)pcShot->m_iGrade < 7)
                {
                    sInfo.fTrailTime = 0.1f;
                    sInfo.dwColor = 0xffff9700;
                    sInfo.dwEndColor = 0x32f54d19;
                    sInfo.dwLineColor = 0xffff9700;
                    sInfo.dwLineEndColor = 0x32f54d19;
                    AddBeam(pcSelf, pcShot, &sInfo, psView);
                }
                else if ((DWORD)pcShot->m_iGrade >= 7)
                {
                    if ((DWORD)pcShot->m_iGrade >= 8)
                        sInfo.sColor.Set(0x2e, 0xff, 0xe9, 255);
                    else
                        sInfo.sColor.Set(255, 0xa8, 0, 255);
                    sInfo.dwLineColor = sInfo.sColor.GetARGB();
                    sInfo.dwLineEndColor = (sInfo.dwColor & 0xffffff) | 0xb4000000;   // dwColor has no value yet
                    AddBlobs(pcSelf, pcShot, &sInfo, psView);
                }
                else
                {
                    sInfo.fWidth *= 0.8f;
                    sInfo.fTrailTime = 0.1f;
                    sInfo.dwColor = 0xffffffff;
                    sInfo.dwEndColor = 0x64ffffff;
                    sInfo.dwLineColor = 0xffffe1a8;
                    sInfo.dwLineEndColor = 0x64f08148;
                    AddBeam(pcSelf, pcShot, &sInfo, psView);
                }
            }
        }
    }
}

// FUNCTION: AOA_2_8_0 0x531c40
// ?SetVertex@CGfxList@@QAEXHABVCVector@@@Z

static inline void SetWay(CVector& rvTo, const CVector& rvA, const CVector& rvB)
{
    float fX = rvA.x - rvB.x;
    float fY = rvA.y - rvB.y;
    float fZ = rvA.z - rvB.z;
    rvTo.Set(fX, fY, fZ);
}
static inline void SetNegative(CVector& rvTo, const CVector& rvVec)
{
    float fX = -rvVec.x;
    float fY = -rvVec.y;
    float fZ = -rvVec.z;
    rvTo.Set(fX, fY, fZ);
}
static inline CVector Negated(const CVector& rvVec)
{
    CVector vOut;
    float fX = -rvVec.x;
    float fY = -rvVec.y;
    float fZ = -rvVec.z;
    vOut.Set(fX, fY, fZ);
    return vOut;
}
static inline CVector Scaled(const CVector& rvVec, float fScale)
{
    float fX = rvVec.x * fScale;
    float fY = rvVec.y * fScale;
    float fZ = rvVec.z * fScale;
    CVector vOut;
    vOut.Set(fX, fY, fZ);
    return vOut;
}
static inline void SetQuadColor(CGfxList* pcList, int iFirst, const SGfxColor& rsColor)
{
    pcList->SetColor(iFirst, 4, rsColor.GetARGB());
}

static inline void SetCornerUV(CGfxList* pcList, int iVertex, float fU, float fV) { pcList->SetVertexUV(iVertex, 0, fU, fV); }

// NormalizeLen with each part written as a quotient
static inline void ScaleToUnit(CVector& rvVec)
{
    float fLen = sqrtf(rvVec.GetLengthSq());
    rvVec.x = rvVec.x / fLen;
    rvVec.y = rvVec.y / fLen;
    rvVec.z = rvVec.z / fLen;
}

// FUNCTION: AOA_2_8_0 0x531c60
// ?AddBlobs@CDxGunshot@@QAEXPAVCGameShip@@PAVCGunshot@@PAUSInfo@1@PAUSView@CDx7Api@@@Z
void CDxGunshot::AddBlobs(CGameShip* pcSelf, CGunshot* pcShot, SInfo* psInfo, CDx7Api::SView* psView)
{
    CGfxList* pcList = &m_cLists[ceListQuads];
#line 407
    AOA_ASSERT(psInfo->fDistFromSelf);
    float fWidth = psInfo->fWidth * 1.2f;
    float fLength = psInfo->fLength;
    float fNear = m_pcTarget->m_fNear + 2.0f;
    if (psInfo->fAhead < fNear)
        return;

    float fDist = psInfo->fDistFromSelf;
    float fView = psView->m_fViewDist;
    float fMinDist = fWidth;
    fMinDist *= fView * 0.3125f;
    if (fDist > fMinDist)
        fWidth = Interpolate(fDist, fMinDist, 1.0f, FAR_SHOT_DIST, 0.5f) * (fDist / fView * 3.2f);

    if (fView * fWidth / fDist < MIN_SHOT_WIDTH)
    {
        CVector vEnd;
        SetWay(vEnd, *(CVector*)&pcShot->m_vPos, Scaled(*(CVector*)&pcShot->m_vAim, fLength));
        m_cLists[ceListLines].AddLine(&vEnd,
            psInfo->dwLineEndColor, &pcShot->m_vPos, psInfo->dwLineColor);
        return;
    }

    CVector vRight;
    CVector vUp;
    {
        CVector vDir;
        vDir = Negated(psInfo->vDir);
        CFrame* pcFrame = pcSelf->m_pLabel->m_cNode.GetMatrix();
        vUp.Set(pcFrame->m_vUp.x, pcFrame->m_vUp.y, pcFrame->m_vUp.z);
        vRight = vDir;
        vRight.CrossWith(vUp);
        vRight.NormalizeLen();
        vUp = vRight;
        vUp.CrossWith(vDir);
        ScaleToUnit(vUp);
    }
    CVector vPos = *(CVector*)&pcShot->m_vPos;
    vUp *= fWidth;
    vRight *= fWidth;
    CVector vStep;
    {
        CVector vBack;
        SetNegative(vBack, *(CVector*)&pcShot->m_vAim);
        vStep = Scaled(vBack, fWidth * 1.5f);
    }
    for (int i = 0; i < MAX_BLOBS; i++)
    {
        int iFirst = pcList->Enable(true);
        SetQuadColor(pcList, iFirst, psInfo->sColor);
        pcList->SetVertex(iFirst, vPos - vRight + vUp);
        pcList->SetVertex(iFirst + 1, vPos + vRight + vUp);
        pcList->SetVertex(iFirst + 2, vPos + vRight - vUp);
        pcList->SetVertex(iFirst + 3, vPos - vRight - vUp);
        SetCornerUV(pcList, iFirst, 0, 0);
        SetCornerUV(pcList, iFirst + 1, BLOB_TEXTURE, 0);
        SetCornerUV(pcList, iFirst + 2, BLOB_TEXTURE, BLOB_TEXTURE);
        SetCornerUV(pcList, iFirst + 3, 0, BLOB_TEXTURE);
        vPos += vStep;
        vRight *= BLOB_SHRINK;
        vUp *= BLOB_SHRINK;
    }
}

// FUNCTION: AOA_2_8_0 0x5322c0
// ??XCVector@@QAEAAV0@M@Z

// written out, so that it stays inside the function that calls it
static inline void SetScaled(CVector& rvTo, const CVector& rvFrom, float fScale)
{
    float fX = rvFrom.x * fScale;
    float fY = rvFrom.y * fScale;
    float fZ = rvFrom.z * fScale;
    rvTo.Set(fX, fY, fZ);
}

static inline void SetDifference(CVector& rvTo, const CVector& rvA, const CVector& rvB)
{
    rvTo.Set(rvA.x - rvB.x, rvA.y - rvB.y, rvA.z - rvB.z);
}

static inline CVector GetScaled(const CVector& rvFrom, float fScale)
{
    CVector vTo;
    vTo.Set(rvFrom.x * fScale, rvFrom.y * fScale, rvFrom.z * fScale);
    return vTo;
}

static inline float DotXz(const CVector& rvA, const CVector& rvB)
{
    return (rvA.x * rvB.x + rvA.z * rvB.z) + rvA.y * rvB.y;
}

static inline float DotXy(const CVector& rvA, const CVector& rvB)
{
    return (rvA.x * rvB.x + rvA.y * rvB.y) + rvA.z * rvB.z;
}

// the first vector by its parts, as locals or handed over one by one
static inline float DotParts(const CVector& rvA, const CVector& rvB)
{
    float fX = rvA.x;
    float fY = rvA.y;
    float fZ = rvA.z;
    return fX * rvB.x + fY * rvB.y + fZ * rvB.z;
}

static inline float DotProduct(float fZ, float fY, float fX, const CVector& rvB)
{
    return fX * rvB.x + fY * rvB.y + fZ * rvB.z;
}

static inline float DotAhead(float fY, float fZ, float fX, const CVector& rvB)
{
    return (fX * rvB.x + fZ * rvB.z) + fY * rvB.y;
}

static inline float GetSpeed(const CGunshot* pcShot)
{
    return (float)pcShot->m_dwMuzzleSpeed;
}

static inline void SetQuadColor(CGfxList* pcList, int iFirst, int nCount, DWORD dwColor)
{
    pcList->SetColor(iFirst, nCount, dwColor);
}

static inline void SetCorner(CGfxList* pcList, int iVertex, const CVector& rvPos)
{
    pcList->SetVertex(iVertex, rvPos);
}

// the other three corners of the beam
static inline void SetCorners(CGfxList* pcList, int iFirst, const CVector& vPos, const CVector& vRight, const CVector& vBack)
{
    pcList->SetVertex(iFirst + 1, vPos + vRight + vBack);
    pcList->SetVertex(iFirst + 2, vPos - vRight + vBack);
    pcList->SetVertex(iFirst + 3, vPos - vRight);
}

#define ABS(x) ((x) > 0.0f ? (x) : -(x))

// FUNCTION: AOA_2_8_0 0x5322f0
// ?AddBeam@CDxGunshot@@QAEXPAVCGameShip@@PAVCGunshot@@PAUSInfo@1@PAUSView@CDx7Api@@@Z
void CDxGunshot::AddBeam(CGameShip* pcSelf, CGunshot* pcShot, SInfo* psInfo, CDx7Api::SView* psView)
{
    float fWidth = psInfo->fWidth * 1.1f;
    CModelFrame* pcFrame = &pcSelf->m_pLabel->m_cNode.m_cFrame;
    DWORD dwAge = pcShot->m_dwAge;
    CVector vAim = *(CVector*)&pcShot->m_vAim;
    CVector vTo;
    {
        CVector vRel;
        SetScaled(vRel, psInfo->vDir, psInfo->fDistFromSelf);
        vTo = vRel;
    }
    bool bFlag = true;
    float fView = psView->m_fViewDist;
    if (DotParts(vAim, *(CVector*)&pcFrame->m_vDir) < 0.0f)
        bFlag = false;
    // nothing can be said of a shot right beside the camera
    float fToAhead = DotAhead(pcFrame->m_vDir.y, pcFrame->m_vDir.z, pcFrame->m_vDir.x, vTo);
    CVector vToCam;
    vToCam.x = DotProduct(pcFrame->m_vRight.z, pcFrame->m_vRight.y, pcFrame->m_vRight.x, vTo);
    if (fToAhead == 0.0f || (bFlag && fToAhead < NEAR_SHOT))
        return;

    float fScreenX = fView / fToAhead * vToCam.x;
    float fSpeed = GetSpeed(pcShot);
    float fTrail;
    float fLength = fTrail = fSpeed * psInfo->fTrailTime;
    float fTravel = fSpeed * (float)dwAge / 1000.0f;
    float fBright = 1.0f;
    if (fTrail > fTravel)
    {
        fLength = fTravel;
        if (fTravel < fTrail && Abs(fScreenX) > 100.0f)
            fBright = fTravel / fTrail;
    }

    CVector vTail = *(CVector*)&pcShot->m_vPos - GetScaled(vAim, fLength);
    CVector vFrom;
    {
        CVector vRel;
        SetDifference(vRel, vTail, *(CVector*)&pcFrame->m_vPos);
        vFrom = vRel;
    }
    CVector vCam;
    vCam.z = DotXz(vFrom, *(CVector*)&pcFrame->m_vDir);
    if (vCam.z == 0.0f || (!bFlag && vCam.z < NEAR_SHOT))
        return;

    float fDist = vTo.GetLenRoot();
    if (fDist < MIN_VECTOR_LEN)
        return;
    vTo /= fDist;
    vFrom.NormalizeLen();
    float fToCos = Abs(DotXy(vTo, vAim));
    float fFromCos = Abs(DotXy(vFrom, vAim));
    DWORD dwColor = psInfo->dwColor;
    DWORD dwEndColor = psInfo->dwEndColor;

    CVector vRight;
    CVector vUp;
    CVector vBack;
    float fToAngle = acosf(fToCos);
    float fFromAngle = acosf(fFromCos);
    bFlag = true;
    if (ABS(fToAngle - fFromAngle) >= MIN_BEAM_ANGLE && fFromCos >= 0.0f)
    {
        vRight.Cross(vAim, vFrom);
        vRight.NormalizeLen();
        vUp.Cross(vRight, pcFrame->m_vDir);
        vUp.NormalizeLen();
        vBack = -*(CVector*)&pcShot->m_vAim;
    }
    else
    {
        bFlag = false;
        vRight.Cross(vAim, pcFrame->m_vRight);
        vRight.NormalizeLen();
        vUp.Cross(vRight, pcFrame->m_vDir);
        vUp.NormalizeLen();
        vBack = -*(CVector*)&pcShot->m_vAim;
    }

    float fFullWidth = fWidth;
    float fMinDist = fView * fFullWidth * 0.5f;
    if (fDist > fMinDist)
        fWidth = Interpolate(fDist, fMinDist, 1.0f, FAR_SHOT_DIST, 0.5f) * (fDist / fView * 2.0f);
    if (fView * fWidth / fDist < MIN_SHOT_WIDTH)
    {
        m_cLists[ceListLines].AddLine(&vTail, psInfo->dwLineEndColor, &pcShot->m_vPos, psInfo->dwLineColor);
        return;
    }

    if (vCam.z <= 11.0f)
        fLength -= NEAR_SHOT - vCam.z + 1.0f;
    SRect rcTip;
    SRect rcBeam;
    rcTip.SetPosSize(0, 0, 56, 56);
    rcBeam.SetPosSize(0, 100, -(int)(fBright * -255.0f), 56);
    vRight *= fWidth;
    vUp *= fWidth;
    vBack *= fLength;
    CVector vPos = *(CVector*)&pcShot->m_vPos;
    CGfxList* pcList = &m_cLists[ceListQuads];
    if (fToCos > END_ON_COS && fFromCos > END_ON_COS)
    {
        CVector vCenter = vPos + vBack * 0.0898f * fBright;
        int iFirst = pcList->Enable(true);
        pcList->SetVertex(iFirst, vCenter + vRight - vUp);
        pcList->SetVertex(iFirst + 1, vCenter + vRight + vUp);
        pcList->SetVertex(iFirst + 2, vCenter - vRight + vUp);
        pcList->SetVertex(iFirst + 3, vCenter - vRight - vUp);
        SetQuadColor(pcList, iFirst, 4, dwColor);
        pcList->SetTexRect(iFirst, 0, &rcTip, TEXTURE_SIZE, TEXTURE_SIZE);
    }
    if (bFlag)
    {
        int iFirst = pcList->Enable(true);
        SetCorner(pcList, iFirst, vPos + vRight);
        SetCorners(pcList, iFirst, vPos, vRight, vBack);
        SetQuadColor(pcList, iFirst, 1, dwColor);
        SetQuadColor(pcList, iFirst + 1, 2, dwEndColor);
        SetQuadColor(pcList, iFirst + 3, 1, dwColor);
        pcList->SetTexRect(iFirst, 0, &rcBeam, TEXTURE_SIZE, TEXTURE_SIZE);
    }
}

// FUNCTION: AOA_2_8_0 0x532f60
// ?Draw@CDxGunshot@@QAEXPAUIDirect3DDevice7@@@Z
void CDxGunshot::Draw(IDirect3DDevice7* piDevice)
{
    CDxRenderStates* pcStates = &g_pcGfx->m_c3DSurface.m_cRenderStates;
    pcStates->Set(D3DRENDERSTATE_SRCBLEND, D3DBLEND_SRCALPHA);
    pcStates->Set(D3DRENDERSTATE_DESTBLEND, D3DBLEND_ONE);
    CDxStageStates* pcStages = &m_pcTarget->m_cStageStates;
    pcStages->Set(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
    pcStages->Set(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
    pcStages->Set(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
    pcStages->Set(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
    pcStages->Set(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
    pcStages->Set(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
    pcStages->Set(0, D3DTSS_MINFILTER, D3DTFN_LINEAR);
    pcStages->Set(0, D3DTSS_MAGFILTER, D3DTFG_LINEAR);
    g_pcGfx->GetImageMgr()->UnbindAll();
    for (unsigned int i = 0; i < m_cLists.GetCount(); i++)
    {
        CGfxList* pcList = &m_cLists[i];
        if (pcList->GetVertexCount())
        {
            if (i == ceListLines)
                pcStages->Set(0, D3DTSS_COLOROP, D3DTOP_SELECTARG2);
            else if (i == ceListQuads)
            {
                pcStages->Set(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
                Select(0);
            }
            pcList->Draw(piDevice, 0);
        }
    }
}
