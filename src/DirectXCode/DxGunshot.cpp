// The shots in flight (original: D:\dv\aoa\src\DirectXCode\DxGunshot.cpp,
// 0x531700-0x53307a).
#include "../AoAClientCode/StdAfx.h"
#include <math.h>
#include "../UtilCode/AoAAssert.hpp"
#include "../AoAClientCode/AoAGame.h"
#include "../AoAIncludeCode/AoA_Gunshot.hpp"
#include "DxGunshot.hpp"

#define SHOT_VERTEX        (D3DFVF_XYZ | D3DFVF_DIFFUSE)
#define SHOT_TEXTURE       "gs3.tga"
#define TEXTURE_SIZE       256.0f
#define MAX_SHOT_DIST      150000.0f
#define MIN_OTHER_AHEAD    140.0f       // nearer shots of other ships are left out
#define MIN_SHOT_COS       0.62469506f
#define GROW_TIME          50           // ms until a shot has its full length
#define FAR_SHOT_DIST      22000.0f     // where a shot is half as wide as it should be
#define MIN_SHOT_WIDTH     0.8f         // in pixels
#define MAX_BLOBS          4
#define BLOB_SHRINK        0.85f
#define BLOB_TEXTURE       0.21875f
#define NEAR_SHOT          10.0f
#define END_ON_COS         0.99619f     // 5 degrees
#define MIN_BEAM_ANGLE     0.0010471975f

// the value at fX of the line through two points
static inline float Interpolate(float fX, float fX1, float fY1, float fX2, float fY2)
{
    return ((fY2 - fY1) * fX - (fX1 * fY2 - fX2 * fY1)) / (fX2 - fX1);
}

static inline float Abs(float f)
{
    return f > 0.0f ? f : -f;
}

// FUNCTION: 0x531700 ??0CDxGunshot@@QAE@XZ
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

// FUNCTION: 0x5317e0 ??_GCDxGunshot@@UAEPAXI@Z

// FUNCTION: 0x531800 ??1CDxGunshot@@UAE@XZ
CDxGunshot::~CDxGunshot()
{
}

// FUNCTION: 0x531880 ?SetTarget@CDxGunshot@@QAEXPAVCDx3DSurface@@@Z
void CDxGunshot::SetTarget(CDx3DSurface* pcTarget)
{
#line 77 "D:\\dv\\aoa\\src\\DirectXCode\\DxGunshot.cpp"
    AOA_ASSERT(pcTarget);
    m_pcTarget = pcTarget;
    Load(SHOT_TEXTURE, true);
}

// FUNCTION: 0x5318c0 ?Update@CDxGunshot@@QAEXPAVCGameShip@@PAV?$CLinkIDNode@VCGunshot@@I@@PAUSView@CDx7Api@@@Z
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
        CGameShipLabel* pcLabel = pcSelf->m_pLabel;
        sInfo.vDir.SetDiff(*(CVector*)&pcShot->m_vPos, *(CVector*)&pcLabel->m_cModel.m_cFrame.m_vPos);
        sInfo.fDistFromSelf = sInfo.vDir.GetLenDot();
        CFrame* pcFrame = pcLabel->m_cModel.GetFrame();
        sInfo.vAxis.Set(pcFrame->m_vDir.x, pcFrame->m_vDir.y, pcFrame->m_vDir.z);
        sInfo.fAhead = sInfo.vDir.Dot(sInfo.vAxis);
        if (sInfo.fDistFromSelf < MAX_SHOT_DIST
            && (pcShot->m_pcShooter->m_dwNetId == pcSelf->m_dwNetId || sInfo.fAhead >= MIN_OTHER_AHEAD))
        {
            sInfo.fWidth = pcShot->m_dwUnk6c * 0.01f;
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
            if ((DWORD)pcShot->m_iUnk88 >= 7)
                sInfo.sColor.Set(255, 180, 180, 255);
            else
                sInfo.sColor.Set(255, 255, 255, 255);

            if (sInfo.fCos >= MIN_SHOT_COS)
            {
                if ((DWORD)pcShot->m_iUnk88 >= 5 && (DWORD)pcShot->m_iUnk88 < 7)
                {
                    sInfo.fTrailTime = 0.1f;
                    sInfo.dwColor = 0xffff9700;
                    sInfo.dwEndColor = 0x32f54d19;
                    sInfo.dwLineColor = 0xffff9700;
                    sInfo.dwLineEndColor = 0x32f54d19;
                    AddBeam(pcSelf, pcShot, &sInfo, psView);
                }
                else if ((DWORD)pcShot->m_iUnk88 >= 7)
                {
                    if ((DWORD)pcShot->m_iUnk88 >= 8)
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

// FUNCTION: 0x531c40 ?SetVertex@CGfxList@@QAEXHABVCVector@@@Z

static inline CVector Negated(const CVector& rvVec)
{
    float fX = -rvVec.x;
    float fY = -rvVec.y;
    float fZ = -rvVec.z;
    return CVector(fX, fY, fZ);
}
static inline void SetQuadColor(CGfxList* pcList, int iFirst, const SGfxColor& rsColor)
{
    pcList->SetColor(iFirst, 4, rsColor.GetARGB());
}

static inline void SetCornerUV(CGfxList* pcList, int iVertex, float fU, float fV) { pcList->SetVertexUV(iVertex, 0, fU, fV); }
static inline void ShrinkQuad(CVector& rvRight, CVector& rvUp)
{
    rvRight *= BLOB_SHRINK;
    rvUp *= BLOB_SHRINK;
}

// NormalizeLen with each part written as a quotient
static inline void ScaleToUnit(CVector& rvVec)
{
    float fLen = sqrtf(rvVec.GetLengthSq());
    rvVec.x = rvVec.x / fLen;
    rvVec.y = rvVec.y / fLen;
    rvVec.z = rvVec.z / fLen;
}

// FUNCTION: 0x531c60 ?AddBlobs@CDxGunshot@@QAEXPAVCGameShip@@PAVCGunshot@@PAUSInfo@1@PAUSView@CDx7Api@@@Z
// Near miss: 12 of 484 instructions differ, only in the stack places of vStep and of two temporaries in the loop.
void CDxGunshot::AddBlobs(CGameShip* pcSelf, CGunshot* pcShot, SInfo* psInfo, CDx7Api::SView* psView)
{
    CGfxList* pcList = &m_cLists[ceListQuads];
#line 407
    AOA_ASSERT(psInfo->fDistFromSelf);
    float fWidth = psInfo->fWidth * 1.2f;
    float fLength = psInfo->fLength;
    if (psInfo->fAhead < m_pcTarget->m_fNear + 2.0f)
        return;

    float fDist = psInfo->fDistFromSelf;
    float fView = psView->m_fUnk98;
    float fMinDist = fWidth;
    fMinDist *= fView * 0.3125f;
    if (fDist > fMinDist)
        fWidth = Interpolate(fDist, fMinDist, 1.0f, FAR_SHOT_DIST, 0.5f) * (fDist / fView * 3.2f);

    if (fView * fWidth / fDist < MIN_SHOT_WIDTH)
    {
        CVector vEnd = *(CVector*)&pcShot->m_vPos - *(CVector*)&pcShot->m_vAim * fLength;
        m_cLists[ceListLines].AddLine(&vEnd,
            psInfo->dwLineEndColor, &pcShot->m_vPos, psInfo->dwLineColor);
    }
    else
    {
        CVector vRight;
        CVector vUp;
        {
            CVector vDir;
            vDir = Negated(psInfo->vDir);
            CFrame* pcFrame = pcSelf->m_pLabel->m_cModel.GetFrame();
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
        vStep = Negated(*(CVector*)&pcShot->m_vAim) * (fWidth * 1.5f);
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
            ShrinkQuad(vRight, vUp);
        }
    }
}

// FUNCTION: 0x5322c0 ??XCVector@@QAEAAV0@M@Z

static inline void NormalizeAxis(CVector& rvAxis) { rvAxis.NormalizeLen(); }
// The first three corners of a quad along vBack.
static inline void SetBeamCorners(CGfxList* pcList, int iFirst, const CVector& vPos, const CVector& vRight, const CVector& vBack)
{
    pcList->SetVertex(iFirst, CVector(vPos.x + vRight.x, vPos.y + vRight.y, vPos.z + vRight.z));
    pcList->SetVertex(iFirst + 1, vPos + vRight + vBack);
    pcList->SetVertex(iFirst + 2, vPos - vRight + vBack);
}

static inline void SetNegated(CVector& rvTo, const CVector& rvFrom)
{
    rvTo = -rvFrom;
}

// FUNCTION: 0x5322f0 ?AddBeam@CDxGunshot@@QAEXPAVCGameShip@@PAVCGunshot@@PAUSInfo@1@PAUSView@CDx7Api@@@Z
// Near miss: all calls and nearly all instructions agree; left are the places of the locals on the stack, the order of a few
// loads and the first angle, which the exe keeps in a float on the stack.
void CDxGunshot::AddBeam(CGameShip* pcSelf, CGunshot* pcShot, SInfo* psInfo, CDx7Api::SView* psView)
{
    float fWidth = psInfo->fWidth * 1.1f;
    CModelFrame* pcFrame = &pcSelf->m_pLabel->m_cModel.m_cFrame;
    DWORD dwAge = pcShot->m_dwAge;
    CVector vAim = *(CVector*)&pcShot->m_vAim;
    CVector vTo;
    vTo = psInfo->vDir * psInfo->fDistFromSelf;
    float fView = psView->m_fUnk98;
    bool bFlag = true;
    if (vAim.Dot(*(CVector*)&pcFrame->m_vDir) < 0.0f)
        bFlag = false;
    // nothing can be said of a shot right beside the camera
    float fToAhead = vTo.Dot(pcFrame->m_vDir.x, pcFrame->m_vDir.y, pcFrame->m_vDir.z);
    float fToSide = vTo.Dot(pcFrame->m_vRight.x, pcFrame->m_vRight.y, pcFrame->m_vRight.z);
    if (fToAhead == 0.0f || (bFlag && fToAhead < NEAR_SHOT))
        return;

    float fScreenX = fView / fToAhead * fToSide;
    float fSpeed = (float)pcShot->m_dwMuzzleSpeed;
    float fTrail = fSpeed * psInfo->fTrailTime;
    float fTravel = dwAge * fSpeed * 0.001f;
    float fLength = fTrail;
    float fBright = 1.0f;
    if (fTrail > fTravel)
    {
        fLength = fTravel;
        if (fTravel < fTrail && Abs(fScreenX) > 100.0f)
            fBright = fTravel / fTrail;
    }

    CVector vTail = *(CVector*)&pcShot->m_vPos - vAim * fLength;
    CVector vFrom;
    vFrom = vTail - *(CVector*)&pcFrame->m_vPos;
    float fFromAhead = vFrom.x * pcFrame->m_vDir.x + vFrom.y * pcFrame->m_vDir.y + vFrom.z * pcFrame->m_vDir.z;
    if (fFromAhead == 0.0f || (!bFlag && fFromAhead < NEAR_SHOT))
        return;

    float fDist = vTo.GetLenRoot();
    if (fDist < MIN_VECTOR_LEN)
        return;
    vTo.x /= fDist;
    vTo.y /= fDist;
    vTo.z /= fDist;
    vFrom.NormalizeLen();
    float fToCos = Abs(vTo.Dot(vAim.x, vAim.y, vAim.z));
    float fFromCos = Abs(vFrom.x * vAim.x + vFrom.y * vAim.y + vFrom.z * vAim.z);
    DWORD dwColor = psInfo->dwColor;
    DWORD dwEndColor = psInfo->dwEndColor;

    CVector vRight;
    CVector vUp;
    CVector vBack;
    float fAngle = (float)(acos(fToCos) - acos(fFromCos));
    bFlag = true;
    if (Abs(fAngle) >= MIN_BEAM_ANGLE && fFromCos >= 0.0f)
    {
        vRight.Cross(vAim, vFrom);
        NormalizeAxis(vRight);
        vUp.Cross(vRight, pcFrame->m_vDir);
        NormalizeAxis(vUp);
        SetNegated(vBack, *(CVector*)&pcShot->m_vAim);
    }
    else
    {
        bFlag = false;
        vRight.Cross(vAim, pcFrame->m_vRight);
        NormalizeAxis(vRight);
        vUp.Cross(vRight, pcFrame->m_vDir);
        NormalizeAxis(vUp);
        SetNegated(vBack, *(CVector*)&pcShot->m_vAim);
    }

    float fMinDist = fWidth * fView * 0.5f;
    if (fDist > fMinDist)
        fWidth = Interpolate(fDist, fMinDist, 1.0f, FAR_SHOT_DIST, 0.5f) * (fDist / fView * 2.0f);
    if (fView * fWidth / fDist < MIN_SHOT_WIDTH)
    {
        m_cLists[ceListLines].AddLine(&vTail, psInfo->dwLineEndColor, &pcShot->m_vPos, psInfo->dwLineColor);
        return;
    }

    if (fFromAhead <= 11.0f)
        fLength -= NEAR_SHOT - fFromAhead + 1.0f;
    SRect rcTip;
    rcTip.SetPosSize(0, 0, 56, 56);
    SRect rcBeam;
    rcBeam.SetPosSize(0, 100, -(int)(fBright * -255.0f), 56);
    vRight *= fWidth;
    vUp *= fWidth;
    vBack *= fLength;
    CVector vPos = *(CVector*)&pcShot->m_vPos;
    CGfxList* pcList = &m_cLists[ceListQuads];
    if (fToCos > END_ON_COS && fFromCos > END_ON_COS)
    {
        CVector vCenter = vBack * 0.0898f * fBright + vPos;
        int iFirst = pcList->Enable(true);
        pcList->SetVertex(iFirst, vCenter + vRight - vUp);
        pcList->SetVertex(iFirst + 1, vCenter + vRight + vUp);
        pcList->SetVertex(iFirst + 2, vCenter - vRight + vUp);
        pcList->SetVertex(iFirst + 3, vCenter - vRight - vUp);
        pcList->SetColor(iFirst, 4, dwColor);
        pcList->SetTexRect(iFirst, 0, &rcTip, TEXTURE_SIZE, TEXTURE_SIZE);
    }
    if (bFlag)
    {
        int iFirst = pcList->Enable(true);
        SetBeamCorners(pcList, iFirst, vPos, vRight, vBack);
        pcList->SetVertex(iFirst + 3, vPos - vRight);
        pcList->SetColor(iFirst, 1, dwColor);
        pcList->SetColor(iFirst + 1, 2, dwEndColor);
        pcList->SetColor(iFirst + 3, 1, dwColor);
        pcList->SetTexRect(iFirst, 0, &rcBeam, TEXTURE_SIZE, TEXTURE_SIZE);
    }
}

// FUNCTION: 0x532f60 ?Draw@CDxGunshot@@QAEXPAUIDirect3DDevice7@@@Z
void CDxGunshot::Draw(IDirect3DDevice7* piDevice)
{
    CDxRenderStates* pcStates = &g_pDx7Api->m_c3DSurface.m_cRenderStates;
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
    g_pDx7Api->GetImageMgr()->Unknown534390();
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
