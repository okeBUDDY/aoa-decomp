// The trails of ships and missiles (original:
// D:\dv\aoa\src\DirectXCode\DxTrails.cpp, 0x55de10-0x55eb70).
#include "../AoAClientCode/StdAfx.h"
#include <math.h>
#include "../UtilCode/AoAAssert.hpp"
#include "../AoAClientCode/AoAGame.h"
#include "../AoAIncludeCode/AoA_DispMgr.hpp"
#include "DxTrails.hpp"

#define TRAIL_TEXTURE       "Msltr1.tga"
#define MAX_TRAIL_DIST      200000.0f   // farther trails are not drawn
#define MAX_TRAIL_STEP      10000.0f    // a longer one starts the path again
#define FAR_TRAIL_DIST      22000.0f    // where a trail is half as wide as it should be
#define LINE_FADE           200         // ms in which a line fades out
#define TRAIL_BEHIND        10.0f       // the trail goes this far past its first point

// the value at fX of the line through two points
static inline float Interpolate(float fX, float fX1, float fY1, float fX2, float fY2)
{
    return ((fY2 - fY1) * fX - (fX1 * fY2 - fX2 * fY1)) / (fX2 - fX1);
}

// FUNCTION: 0x55de10 ??0CDxTrails@@QAE@XZ
CDxTrails::CDxTrails()
{
    m_dwLastTime = 0;
    m_dwTexture = 0;
}

// FUNCTION: 0x55de30 ?Add@CDxTrails@@QAEXPAVCGameShip@@_NABVCVector@@@Z
void CDxTrails::Add(CGameShip* pcShip, bool bUnk, const CVector& rvOffset)
{
    STrailInfo* psTrailInfo = Find(pcShip, rvOffset);
    CGfxLinePath* pcPath;
    if (psTrailInfo)
    {
        pcPath = &psTrailInfo->m_cPath;
        pcPath->Clear();
        psTrailInfo->m_cLines.Empty();
        psTrailInfo->m_cStrip.Empty();
    }
    else
    {
        psTrailInfo = m_cTrails.AddNode()->m_pcItem;
        pcPath = &psTrailInfo->m_cPath;
        pcPath->m_fUnk20 = 100.0f;
        pcPath->m_fUnk24 = 1.0e9f;
        if (pcShip->m_bUnk1ed)
            psTrailInfo->m_cLines.SetupLines(true, false);
        else
            psTrailInfo->m_cLines.SetupLines(false, false);
        psTrailInfo->m_cStrip.SetupStrip(false, true, false, 1);
    }
#line 42 "D:\\dv\\aoa\\src\\DirectXCode\\DxTrails.cpp"
    AOA_ASSERT(psTrailInfo);
    psTrailInfo->m_pcShip = pcShip;
    psTrailInfo->m_vOffset = rvOffset;
    psTrailInfo->m_bUnkd4 = bUnk;
    psTrailInfo->m_vLast.Clear();
    psTrailInfo->m_dwLastTime = 0;
    psTrailInfo->m_bReleased = false;
    psTrailInfo->m_dwColor = g_cDispMgr.m_cInfos[pcShip->m_iWindowMode].m_asColors[0].m_sColor.GetARGB() & 0xffffff;
    if (pcShip->m_bUnk1ed)
    {
        psTrailInfo->m_cPath.m_dwMaxAge = 8000;
        pcPath->SetLimits(1.0f * 3.14159265f / 180.0f, 150);
        psTrailInfo->m_dwLife = 1500;
        psTrailInfo->m_iKind = STrailInfo::KIND_LINE;
    }
    else
    {
        psTrailInfo->m_cPath.m_dwMaxAge = 1000;
        pcPath->SetLimits(0.2f * 3.1415926f / 180.0f, 15);
        psTrailInfo->m_dwLife = 750;
        psTrailInfo->m_iKind = STrailInfo::KIND_SHIP;
    }
}

// FUNCTION: 0x55e050 ?Release@CDxTrails@@QAEXPAVCGameShip@@@Z
void CDxTrails::Release(CGameShip* pcShip)
{
    CTrailNode* pcNode = m_cTrails.m_pcFirstNode;
    while (pcNode)
    {
        STrailInfo* psInfo = pcNode->GetItem();
        CTrailNode* pcDone = NULL;
        if (psInfo->m_pcShip == pcShip)
        {
            pcDone = pcNode;
            psInfo->m_bReleased = true;
        }
        pcNode = pcNode->m_pcNext;
        if (pcDone)
            delete pcDone;
    }
}

// goes on to the next vertex in each of the three
static inline void NextVertex(CVector*& rpvPos, DWORD*& rpdwColor, float*& rpfUV, unsigned int uStride)
{
    rpvPos = (CVector*)((float*)rpvPos + uStride);
    rpdwColor += uStride;
    rpfUV += uStride;
}

// FUNCTION: 0x55e090 ?Update@CDxTrails@@QAEXPAUSView@CDx7Api@@@Z
// Near miss: the calls are the same; in the loop the exe writes both vertices before it moves on to the next place, ours keeps a copy of
// the old place, and other registers follow from that.
void CDxTrails::Update(CDx7Api::SView* psView)
{
    for (CTrailNode* pcNode = m_cTrails.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
    {
        STrailInfo* psInfo = pcNode->GetItem();
        CGameShipLabel* pcLabel = psInfo->m_pcShip->GetLabel();
        psInfo->m_dwColor = g_cDispMgr.m_cInfos[psInfo->m_pcShip->m_iWindowMode].m_asColors[0].m_sColor.GetARGB() & 0xffffff;
        CVector vPos = psInfo->m_vOffset;
        CFrame* pcFrame = &pcLabel->m_cModel.m_cFrame;
        pcFrame->Transform(&vPos);
        vPos.x += pcLabel->m_cModel.m_cFrame.m_vPos.x;
        vPos.y += pcLabel->m_cModel.m_cFrame.m_vPos.y;
        vPos.z += pcLabel->m_cModel.m_cFrame.m_vPos.z;
        SLinePathPoint* psNew = psInfo->m_cPath.AddPoint(vPos, psView->m_dwTime);
        if (psInfo->m_iKind == STrailInfo::KIND_SHIP && psNew && psNew->m_fLength > MAX_TRAIL_STEP)
            psInfo->m_cPath.Clear();
        DWORD dwLife = psInfo->m_dwLife;
        psInfo->m_cStrip.Empty();
        psInfo->m_cLines.Empty();
        int iFirst = -1;
        int iCount = psInfo->m_cPath.GetCountSince(psView->m_dwTime - dwLife, &iFirst);
        if (iCount > 0 && psInfo->m_pcShip->GetLabel()->m_fUnk168 < MAX_TRAIL_DIST)
        {
            int i = 0;
            if (psInfo->m_iKind == STrailInfo::KIND_LINE && iCount > 1)
            {
                float fScale = psView->m_fUnk98;
                float fNear = fScale * 0.5f;
                float fBase = fNear * 0.5f - FAR_TRAIL_DIST;
                float fRange = FAR_TRAIL_DIST - fNear;
                CGfxList* pcStrip = &psInfo->m_cStrip;
                pcStrip->AddVertices(iCount * 2 - 1, true);
                CVector* pvPos = (CVector*)pcStrip->GetVertex(0);
                DWORD* pdwColor = pcStrip->GetDiffuse(0);
                float* pfUV = pcStrip->GetUV(0);
                unsigned int uStride = pcStrip->GetStride();
                psInfo->m_cPath.GetLast();
                SLinePathPoint* psFirst = psInfo->m_cPath.GetAt(iFirst);
                float fLength = 0;
                SLinePathPoint* psPoint = psInfo->m_cPath.GetNext();
                *pvPos = psFirst->m_vPos - CVector(psPoint->m_vDir.x * TRAIL_BEHIND, psPoint->m_vDir.y * TRAIL_BEHIND, psPoint->m_vDir.z * TRAIL_BEHIND);
                *pdwColor = 0;
                pfUV[0] = 0;
                pfUV[1] = 0.5f;
                NextVertex(pvPos, pdwColor, pfUV, uStride);
                CStr cText((unsigned int)1024);
                while (psPoint)
                {
                    DWORD dwAge = psView->m_dwTime - psPoint->m_dwTime;
                    if (dwAge > dwLife)
                        dwAge = dwLife;
                    DWORD dwAlpha = 255 - dwAge * 255 / dwLife;
                    CVector vView;
                    vView.SetDiff(psPoint->m_vPos, (const CVector&)psView->m_vPos);
                    float fDist = vView.Normalize();
                    CVector vSide;
                    vSide.Cross(psPoint->m_vDir, vView);
                    vSide.Normalize();
                    float fWidth;
                    if (fDist > fNear)
                        fWidth = ((fDist * -0.5f - fBase) / fRange) * (fDist / fScale * 2.0f);
                    else
                        fWidth = 1.0f;
                    fWidth += (255 - dwAlpha) * (30.0f / 255.0f);
                    DWORD dwColor = (dwAlpha << 24) | 0xffffff;
                    vSide *= fWidth;
                    *pvPos = psPoint->m_vPos - vSide;
                    *pdwColor = dwColor;
                    pfUV[0] = fLength;
                    pfUV[1] = 0.1953125f;
                    NextVertex(pvPos, pdwColor, pfUV, uStride);
                    *pvPos = psPoint->m_vPos + vSide;
                    *pdwColor = dwColor;
                    pfUV[0] = fLength;
                    pfUV[1] = 0.8046875f;
                    NextVertex(pvPos, pdwColor, pfUV, uStride);
                    fLength += psPoint->m_fLength * 0.00125f;
                    psPoint = psInfo->m_cPath.GetNext();
                }
            }
            else
            {
                SLinePathPoint* psPrev = NULL;
                SLinePathPoint* psPoint = psInfo->m_cPath.GetLast();
                for (; psPoint && i < iCount; i++)
                {
                    DWORD dwAge = psView->m_dwTime - psPoint->m_dwTime;
                    if (dwAge > dwLife)
                        dwAge = dwLife;
                    DWORD dwFade;
                    if (dwAge < dwLife - LINE_FADE)
                        dwFade = 0;
                    else
                        dwFade = dwAge - (dwLife - LINE_FADE);
                    DWORD dwAlpha = (160 - dwFade * 160 / LINE_FADE) << 24;
                    if (psPrev)
                        psInfo->m_cLines.AddLine(&psPrev->m_vPos, dwAlpha | 0x696969, &psPoint->m_vPos, (psInfo->m_dwColor & 0xffffff) | dwAlpha);
                    psPrev = psPoint;
                    psPoint = psInfo->m_cPath.GetPrev();
                }
            }
        }
        psInfo->SetLast(vPos, psView->m_dwTime);
    }
    SetLastTime(psView->m_dwTime);
}

// FUNCTION: 0x55e780 ?LoadTexture@CDxTrails@@QAEXXZ
void CDxTrails::LoadTexture()
{
    m_dwTexture = g_pDx7Api->m_pImageMgr->Load(TRAIL_TEXTURE, false, 0, 0);
}

// FUNCTION: 0x55e7b0 ?Draw@CDxTrails@@QAEXPAUIDirect3DDevice7@@@Z
void CDxTrails::Draw(IDirect3DDevice7* piDevice)
{
    if (!piDevice || !g_pDx7Api)
        return;
    CDxRenderStates* pcStates = &g_pDx7Api->m_c3DSurface.m_cRenderStates;
    CDxStageStates* pcStages = &g_pDx7Api->m_c3DSurface.m_cStageStates;
    pcStates->Set(D3DRENDERSTATE_SRCBLEND, D3DBLEND_SRCALPHA);
    pcStates->Set(D3DRENDERSTATE_DESTBLEND, D3DBLEND_ONE);
    pcStates->Set(D3DRENDERSTATE_ZENABLE, FALSE);
    pcStates->Set(D3DRENDERSTATE_ALPHABLENDENABLE, TRUE);
    pcStates->Set(D3DRENDERSTATE_CULLMODE, D3DCULL_NONE);
    pcStages->SetModulate(0);
    g_pDx7Api->m_pImageMgr->SetTexture(m_dwTexture, 0, 0);
    pcStages->Set(0, D3DTSS_ADDRESS, D3DTADDRESS_WRAP);
    pcStages->Set(0, D3DTSS_MINFILTER, D3DTFN_LINEAR);
    pcStages->Set(0, D3DTSS_MAGFILTER, D3DTFG_LINEAR);
    for (CTrailNode* pcNode = m_cTrails.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
    {
        STrailInfo* psInfo = pcNode->GetItem();
        psInfo->m_cLines.Draw(piDevice, 0);
        psInfo->m_cStrip.Draw(piDevice, 0);
    }
    pcStates->Set(D3DRENDERSTATE_ALPHABLENDENABLE, FALSE);
    pcStates->Set(D3DRENDERSTATE_ZENABLE, TRUE);
    pcStates->Set(D3DRENDERSTATE_CULLMODE, D3DCULL_CCW);
}

// FUNCTION: 0x55e8b0 ?AddNode@?$CLinkIDList@USTrailInfo@@I@@QAEPAV?$CLinkIDNode@USTrailInfo@@I@@XZ
// FUNCTION: 0x55ea40 ??_G?$CLinkIDNode@USTrailInfo@@I@@UAEPAXI@Z
// FUNCTION: 0x55eb70 ??1STrailInfo@@QAE@XZ
// Near miss: the exe expands the vertex Remove of the lines and calls the strip's, ours the other way round.
