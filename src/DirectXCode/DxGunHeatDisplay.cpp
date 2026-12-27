#line 2 "D:\\dv\\aoa\\src\\DirectXCode\\DxGunHeatDisplay.cpp"
// FLAGS: /MD /W3 /GX /O2 /Ob2 /DWIN32 /DNDEBUG /D_WINDOWS /D_AFXDLL /D_MBCS
// The round heat gauges of the guns (original:
// D:\dv\aoa\src\DirectXCode\DxGunHeatDisplay.cpp, 0x52fd60-0x5316fb).
#include <stddef.h>       // not used here, it only sets the number of declarations (docs/pch.md)
#include "Str.hpp"
#include "WinTypes.hpp"
#include <math.h>
#include "AoAAssert.hpp"
#include "DxGunHeatDisplay.hpp"
#include "Dx7Api.hpp"
#include "AoA_ShipSystem.hpp"
#include "GunSystemData.hpp"
#define GAUGE_WIDTH    22
#define NO_GUN         (-2)
#define TEXT_FONT      3
#define TEXT_LENGTH    32
#define TEXT_FLAGS     0x10

static inline int Round(float f)
{
    return (int)(f >= 0.0f ? f + 0.5 : f - 0.5);
}

// FUNCTION: AOA_2_8_0 0x52fd60
// ??0CDxGunHeatDisplay@@QAE@XZ
CDxGunHeatDisplay::CDxGunHeatDisplay()
{
    m_pcSystems = NULL;
    SetSizable(false, false);
    m_bRedrawOnFocus = false;
    m_bTakesMouse = false;
    m_cText.Set("GunDisplay");
}

// SYNTHETIC: AOA_2_8_0 0x52fe30
// ??_GCDxGunHeatDisplay@@UAEPAXI@Z

// FUNCTION: AOA_2_8_0 0x52fe50
// ??1CDxGunHeatDisplay@@UAE@XZ

// FUNCTION: AOA_2_8_0 0x530050
// ?OnUnlink@CDxGunHeatDisplay@@UAEXKK_N@Z
void CDxGunHeatDisplay::OnUnlink(unsigned long dwOwnerId, unsigned long dwData, bool bLast)
{
    m_pcSystems = NULL;
    m_cGauges.RemoveAll();
}

// one below the other from the top left of the window
inline void CDxGunHeatDisplay::PlaceGauges()
{
    CVector vPos;
    vPos = CVector((float)m_rcWin.left, (float)m_rcWin.top, 0.0f);
    for (CLinkIDNode<CDxGunHeat, unsigned int>* pcNode = m_cGauges.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
    {
        CDxGunHeat* pcGauge = pcNode->m_pcItem;
        float fRadius = pcGauge->GetRadius();
        pcGauge->SetPos(vPos.x + fRadius, vPos.y + fRadius);
        vPos.y += fRadius * 2.5f;
    }
}

// FUNCTION: AOA_2_8_0 0x530110
// ?MoveTo@CDxGunHeatDisplay@@UAE_NHH_N@Z
bool CDxGunHeatDisplay::MoveTo(int iX, int iY, bool bRedraw)
{
    bool bMoved = CGfxWinBase::MoveTo(iX, iY, bRedraw);
    if (bMoved)
    {
        PlaceGauges();
        UpdateGauges();
    }
    return bMoved;
}

bool CDxGunHeatDisplay::DrawBackground()
{
    return CGfxWinBase::DrawBackground();
}

bool CDxGunHeatDisplay::ClearDirty()
{
    return CGfxWinBase::ClearDirty();
}

// FUNCTION: AOA_2_8_0 0x530220
// ?SetSystems@CDxGunHeatDisplay@@QAEXPAVCShipSystemManager@@@Z
void CDxGunHeatDisplay::SetSystems(CShipSystemManager* pcSceneObj)
{
#line 84
    AOA_ASSERT(pcSceneObj);
    if (m_pcSystems)
        Unlink(m_pcSystems, true);
    Link(pcSceneObj, 1, true);
    m_pcSystems = pcSceneObj;

    int iHeight = 0;
    for (CShipSystem* pcSystem = m_pcSystems->Get(-1); pcSystem; pcSystem = m_pcSystems->GetNext())
    {
        if (pcSystem->IsGunSystem())
        {
            CDxGunHeat* pcGauge = m_cGauges.AddNode()->m_pcItem;
            iHeight += Round(pcGauge->GetRadius() * 2.5f);
        }
    }
    SetSize(GAUGE_WIDTH, iHeight ? iHeight : 10, true);
    PlaceGauges();
    UpdateGauges();
}

// FUNCTION: AOA_2_8_0 0x530500
// ?UpdateGauges@CDxGunHeatDisplay@@QAEXXZ
void CDxGunHeatDisplay::UpdateGauges()
{
    if (m_pcSystems)
    {
        CLinkIDNode<CDxGunHeat, unsigned int>* pcNode = m_cGauges.m_pcFirstNode;
        for (CShipSystem* pcSystem = m_pcSystems->Get(-1); pcSystem && pcNode; pcSystem = m_pcSystems->GetNext())
        {
            if (pcSystem->IsGunSystem())
            {
                pcNode->m_pcItem->Update((CGunSystemData*)pcSystem);
                pcNode = pcNode->m_pcNext;
            }
        }
    }
}

// FUNCTION: AOA_2_8_0 0x530560
// ?DrawGauges@CDxGunHeatDisplay@@QAEXPAUIDirect3DDevice7@@@Z
void CDxGunHeatDisplay::DrawGauges(IDirect3DDevice7* piDevice)
{
    CDxRenderStates* pcStates = &g_pcGfx->m_c3DSurface.m_cRenderStates;
    pcStates->Set(D3DRENDERSTATE_ALPHABLENDENABLE, TRUE);
    pcStates->Set(D3DRENDERSTATE_SRCBLEND, D3DBLEND_SRCALPHA);
    pcStates->Set(D3DRENDERSTATE_DESTBLEND, D3DBLEND_INVSRCALPHA);
    pcStates->Set(D3DRENDERSTATE_ZENABLE, FALSE);
    g_pcGfx->GetImageMgr()->UnbindAll();
    CDxStageStates* pcStages = &g_pcGfx->m_c3DSurface.m_cStageStates;
    pcStages->Set(0, D3DTSS_COLOROP, D3DTOP_SELECTARG2);
    pcStages->Set(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
    pcStages->Set(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG2);
    pcStages->Set(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
    for (CLinkIDNode<CDxGunHeat, unsigned int>* pcNode = m_cGauges.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
        pcNode->m_pcItem->Draw(piDevice);
    pcStates->Set(D3DRENDERSTATE_ALPHABLENDENABLE, FALSE);
}

// FUNCTION: AOA_2_8_0 0x530630
// ??0CDxGunHeat@@QAE@XZ
CDxGunHeat::CDxGunHeat() : m_cOuterEdge(true), m_cDiscEdge(true), m_cInnerEdge(true)
{
    m_cDisc.Setup(true, true, false, 0);
    m_cRing.SetupStrip(true, true, false, 0);
    m_iHeat = -1;
    m_iCharge = -1;
    m_dwText = 0;
    m_iSegments = 28;
    m_fInner = 7.0f;
    m_fGap = 1.0f;
    m_fWidth = 3.0f;
    Build();
    m_vPos.Set(-1.0f, -1.0f, 0.0f);
    SetPos(100.0f, 300.0f);
}

// FUNCTION: AOA_2_8_0 0x530770
// ??1CDxGunHeat@@QAE@XZ
CDxGunHeat::~CDxGunHeat()
{
    if (g_pcGfx && m_dwText)
        g_pcGfx->m_pTextMgr->RemoveText(m_dwText);
    m_dwText = 0;
}

// FUNCTION: AOA_2_8_0 0x5308b0
// ?Build@CDxGunHeat@@QAEXXZ
void CDxGunHeat::Build()
{
    int iDiscVertices = m_iSegments + 2;
    unsigned int uDisc = m_cDisc.AddVertices(m_iSegments + 2, false);
    unsigned int uRing = m_cRing.AddVertices(m_iSegments * 2 + 2, false);
    int iIndices = m_iSegments * 3;
    WORD* pwIndex = m_cDisc.AddIndices(iIndices, false);
    WORD i;
    for (i = 0; i < iIndices; i++)
    {
        // each triangle starts at the center
        WORD wCorner = i % 3;
        if (wCorner == 0)
            *pwIndex++ = 0;
        else
            *pwIndex++ = i / 3 - wCorner + 3;
    }

    int iQuarter = m_iSegments >> 2;
    float fStep = 3.14159265f / (iQuarter * 2.0f);
    m_cDiscEdge.SetSimpleCopy(true);
    m_cDiscEdge.SetSize(iQuarter + 1);
    m_cInnerEdge.SetSimpleCopy(true);
    m_cInnerEdge.SetSize(iQuarter + 1);
    m_cOuterEdge.SetSimpleCopy(true);
    m_cOuterEdge.SetSize(iQuarter + 1);
    float fRadius = GetRadius();
    float fAngle = 0.0f;
    for (i = 0; i < m_cDiscEdge.GetCount(); i++)
    {
        float fSin = (float)sin(fAngle);
        float fCos = (float)cos(fAngle);
        m_cDiscEdge[i].x = fSin * m_fInner;
        m_cDiscEdge[i].y = fCos * m_fInner;
        m_cInnerEdge[i].x = (m_fInner + m_fGap) * fSin;
        m_cInnerEdge[i].y = (m_fInner + m_fGap) * fCos;
        m_cOuterEdge[i].x = fSin * fRadius;
        m_cOuterEdge[i].y = fCos * fRadius;
        fAngle += fStep;
    }

    float* pfDisc = m_cDisc.GetVertex(uDisc);
    float* pfRing = m_cRing.GetVertex(uRing);
    WORD wDiscStride = m_cDisc.GetStride();
    WORD wRingStride = m_cRing.GetStride();
    for (i = 0; i < iDiscVertices; i++)
    {
        pfDisc[(WORD)(i * wDiscStride) + 2] = 0.0f;
        pfDisc[(WORD)(i * wDiscStride) + 3] = 1.0f;
    }
    for (i = 0; i < m_cRing.GetVertexCount(); i++)
    {
        pfRing[(WORD)(i * wRingStride) + 2] = 0.0f;
        pfRing[(WORD)(i * wRingStride) + 3] = 1.0f;
    }
}

// a point of a quarter circle
static inline CVector& GetPoint(CVarArray<CVector>& rcEdge, int iPoint)
{
    unsigned int uPoint = iPoint;
    return rcEdge[uPoint];
}

// FUNCTION: AOA_2_8_0 0x530b60
// ?SetPos@CDxGunHeat@@QAEXMM@Z
void CDxGunHeat::SetPos(float fX, float fY)
{
    if (fX == m_vPos.x && fY == m_vPos.y)
        return;
    m_vPos.Set(fX, fY, 0.0f);
    if (m_dwText && g_pcGfx)
    {
        POINT ptText;
        ptText.x = (int)(GetRadius() + m_vPos.x + 2.0f);
        ptText.y = (int)m_vPos.y - 4;
        g_pcGfx->m_pTextMgr->PlaceText(0, m_dwText, NULL, 0x963c7ace, TEXT_FLAGS, &ptText, false, 0);
    }

    float* pfDisc = m_cDisc.GetVertex(0);
    WORD wDiscSkip = m_cDisc.GetStride() - 2;
    WORD wRingSkip = m_cRing.GetStride() - 2;
    WORD wQuarter = m_iSegments >> 2;

    float* pfRing = m_cRing.GetVertex(0);
#define PUT_POINT(pf, wSkip, fPointX, fPointY)  \
    *pf++ = fPointX;                            \
    *pf = fPointY;                              \
    pf += wSkip + 1

    int i;
    CVector& rvCenter = m_vPos;
    PUT_POINT(pfDisc, wDiscSkip, rvCenter.x, rvCenter.y);
    for (i = 0; i < wQuarter; i++)
    {
        PUT_POINT(pfRing, wRingSkip, m_vPos.x - GetPoint(m_cOuterEdge, i).x, m_vPos.y - GetPoint(m_cOuterEdge, i).y);
        PUT_POINT(pfRing, wRingSkip, m_vPos.x - GetPoint(m_cInnerEdge, i).x, m_vPos.y - GetPoint(m_cInnerEdge, i).y);
        PUT_POINT(pfDisc, wDiscSkip, m_vPos.x - GetPoint(m_cDiscEdge, i).x, m_vPos.y - GetPoint(m_cDiscEdge, i).y);
    }
    for (i = wQuarter; i > 0; i--)
    {
        PUT_POINT(pfRing, wRingSkip, m_vPos.x - GetPoint(m_cOuterEdge, i).x, m_vPos.y + GetPoint(m_cOuterEdge, i).y);
        PUT_POINT(pfRing, wRingSkip, m_vPos.x - GetPoint(m_cInnerEdge, i).x, m_vPos.y + GetPoint(m_cInnerEdge, i).y);
        PUT_POINT(pfDisc, wDiscSkip, m_vPos.x - GetPoint(m_cDiscEdge, i).x, m_vPos.y + GetPoint(m_cDiscEdge, i).y);
    }
    for (i = 0; i < wQuarter; i++)
    {
        PUT_POINT(pfRing, wRingSkip, m_vPos.x + GetPoint(m_cOuterEdge, i).x, m_vPos.y + GetPoint(m_cOuterEdge, i).y);
        PUT_POINT(pfRing, wRingSkip, m_vPos.x + GetPoint(m_cInnerEdge, i).x, m_vPos.y + GetPoint(m_cInnerEdge, i).y);
        PUT_POINT(pfDisc, wDiscSkip, m_vPos.x + GetPoint(m_cDiscEdge, i).x, m_vPos.y + GetPoint(m_cDiscEdge, i).y);
    }
    for (i = wQuarter; i > 0; i--)
    {
        PUT_POINT(pfRing, wRingSkip, m_vPos.x + GetPoint(m_cOuterEdge, i).x, m_vPos.y - GetPoint(m_cOuterEdge, i).y);
        PUT_POINT(pfRing, wRingSkip, m_vPos.x + GetPoint(m_cInnerEdge, i).x, m_vPos.y - GetPoint(m_cInnerEdge, i).y);
        PUT_POINT(pfDisc, wDiscSkip, m_vPos.x + GetPoint(m_cDiscEdge, i).x, m_vPos.y - GetPoint(m_cDiscEdge, i).y);
    }
    // the last points close the circles
    float fRadius = GetRadius();
    PUT_POINT(pfRing, wRingSkip, m_vPos.x, m_vPos.y - fRadius);
    *pfRing++ = *pfDisc++ = m_vPos.x;
    *pfRing = *pfDisc = m_vPos.y - m_fInner;
}

// FUNCTION: AOA_2_8_0 0x530fb0
// ?Update@CDxGunHeat@@QAEXPAVCGunSystemData@@@Z
void CDxGunHeat::Update(CGunSystemData* pcGun)
{
    if (m_cDisc.GetVertexCount() == 0 || m_cRing.GetVertexCount() == 0)
        return;

    if ((char)pcGun->m_iGrade == 0)
    {
        if (m_iCharge != NO_GUN)
        {
            m_cDisc.SetAllColors(SGfxColor(0x55, 0x55, 0x55, 0x55));
            m_cRing.SetAllColors(SGfxColor(0x37, 0x37, 0x37, 0x37));
        }
        m_iCharge = NO_GUN;
    }

    CStr cGrade((unsigned int)TEXT_LENGTH);
    pcGun->AddGradeName(cGrade);
    if (m_dwText)
        g_pcGfx->GetTextMgr()->SetText(m_dwText, cGrade.m_pcStr);
    else if (g_pcGfx && g_pcGfx->m_bActive)
    {
        m_dwText = g_pcGfx->GetTextMgr()->CreateText(cGrade.m_pcStr, TEXT_FONT, 1, TEXT_LENGTH);
        int iTextX = (int)(GetRadius() + m_vPos.x + 2.0f);
        int iTextY = (int)m_vPos.y - 4;
        POINT ptText = { iTextX, iTextY };
        g_pcGfx->GetTextMgr()->PlaceText(0, m_dwText, NULL, 0x964870bb, TEXT_FLAGS, &ptText, false, 0);
    }

    // the ring shows how much of the charge is there
    float fCharge = pcGun->GetEnergy();
    int iLit = (int)(m_cRing.GetVertexCount() * fCharge / pcGun->GetCapacity());
    DWORD* pdwColor = m_cRing.GetDiffuse(0);
    WORD wStride = m_cRing.GetStride();
    if (iLit > (int)m_cRing.GetVertexCount())
        iLit = m_cRing.GetVertexCount();
    for (int i = 0; i < iLit; i++)
    {
        WORD wAt = (WORD)(i * wStride);
        if (i % 2)
            pdwColor[wAt] = 0x968585ad;
        else
            pdwColor[wAt] = 0x505079d4;
    }
    for (; iLit < (int)m_cRing.GetVertexCount(); iLit++)
    {
        WORD wAt = (WORD)(iLit * wStride);
        if (iLit % 2)
            pdwColor[wAt] = 0x6e8e7212;
        else
            pdwColor[wAt] = 0x1e8e7212;
    }
    m_iCharge = (int)pcGun->GetEnergy();

    // the disc shows the heat, from blue to red
    PALETTEENTRY sDisc;
    int iHeat = pcGun->m_sHeat;
    int iHigh = pcGun->m_sHeatHigh;
    if (iHeat != m_iHeat && iHigh != 0)
    {
        if (iHeat > iHigh)
            iHeat = iHigh;
        int iSegment = m_iSegments * iHeat / iHigh;
        int iWarm = pcGun->m_sHeatWarm;
        SGfxColor sSlice;
        if (iHeat <= iWarm)
        {
            BYTE ucPart = iHeat * 255 / iWarm;
            sSlice.SetRGB(ucPart, ucPart, 255 - ucPart);
        }
        else
        {
            sSlice.SetRGB(255, 255 + (iWarm - iHeat) * 255 / (iHigh - iWarm), 0);
        }

        sDisc.peFlags = 0x5a;
        int iHalf = iHigh >> 1;
        int iPart = iHeat;
        if (iPart < 0)
            iPart = 0;
        if (iPart <= iHalf)
        {
            sDisc.peBlue = 255 - iPart * 141 / iHalf;
            sDisc.peGreen = iPart * 162 / iHalf;
            sDisc.peRed = iPart * 164 / iHalf;
        }
        else
        {
            iPart -= iHalf;
            sDisc.peBlue = 114 - iPart * 114 / (iHigh - iHalf);
            sDisc.peGreen = 162 - iPart * 162 / (iHigh - iHalf);
            sDisc.peRed = 164 + iPart * 91 / (iHigh - iHalf);
        }

        BYTE ucAlpha = iHeat * 255 / iHigh;
        m_cDisc.SetAllColors((SGfxColor&)sDisc);
        sSlice.m_ucAlpha = ucAlpha;
        m_cDisc.SetColor(0, 1, sSlice.GetARGB());
        sSlice.m_ucAlpha = 0xbe - (ucAlpha >> 2);
        if (iSegment)
            m_cDisc.SetColor(1, iSegment + 1, sSlice.GetARGB());
        m_iHeat = iHeat;
        return;
    }
}

// TEMPLATE: AOA_2_8_0 0x531460
// ?AddNode@?$CLinkIDList@VCDxGunHeat@@I@@QAEPAV?$CLinkIDNode@VCDxGunHeat@@I@@XZ
// SYNTHETIC: AOA_2_8_0 0x5315c0
// ??_G?$CLinkIDNode@VCDxGunHeat@@I@@UAEPAXI@Z
// VTABLE: AOA_2_8_0 0x59f354
// class CLinkIDNode<CDxGunHeat, unsigned int>

// emitted here from headers
// SYNTHETIC: AOA_2_8_0 0x5316f0
// ??_ECDxGunHeatDisplay@@WBCM@AEPAXI@Z
