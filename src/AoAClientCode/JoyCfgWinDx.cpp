#line 2 "D:\\dv\\aoa\\src\\AoAClientCode\\JoyCfgWinDx.cpp"
// AoAClientCode\JoyCfgWinDx.cpp: the window that sets the curve of the joystick.
#include "Str.hpp"
#include "WinTypes.hpp"
#include "JoyCfgWinDx.hpp"
#include "AoAScene.h"
#include "GameWndMgr.hpp"
#include "AoAAssert.hpp"
#include "PlayerLoginInfo.hpp"

// FUNCTION: AOA_2_8_0 0x46a340
// ??0CJoyCfgWin@@QAE@XZ
CJoyCfgWin::CJoyCfgWin()
    : CGfxWin(NULL), m_cBlock(0)
{
    SetName("JoyCfg Win");
    m_dwTexture = 0;
    m_iFrame = 0;
    m_iBack = 0;
    m_iTrack = 0;
    m_iThumb = 0;
    m_iGraphBack = 0;
    SetCanActivate(true);
    SetMargins(10, 10, 10, 10);
    m_bLoadSize = false;
    m_sGraph.SetAll(0, 0, 0, 0);
    m_cBlock.Setup(1, 1, 0, 1);
    m_cCurve.SetupLines(true, true);
    m_cSlider.SetHorizontal(true);
    m_cSlider.SetMinThumb(10);
    m_cSlider.SetPage(1);
    m_cSlider.SetRange(0, 100);
    m_cSlider.AddListener(this, this);
    Attach(this);
    Show(false);
    AddChild(&m_cSlider, false);
    AddChild(&m_cTitle, false);
    AddChild(&m_cClose, false);
    m_cClose.AddListener(this, NULL);
    m_cTitle.SetCanActivate(false);
    m_cTitle.SetCanFocus(false);
    MoveTo(400, 200);
    SetSize(150, 100);
    m_fCurve = 0.5f;
    m_cSlider.SetPos(0);
}

// SYNTHETIC: AOA_2_8_0 0x46a580
// ??_GCJoyCfgWin@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x46a5a0
// ??1CJoyCfgWin@@UAE@XZ

// FUNCTION: AOA_2_8_0 0x46a7a0
// ?Setup@CJoyCfgWin@@QAEXXZ
void CJoyCfgWin::Setup()
{
    const int iTexWidth = 128, iTexHeight = 128;                        // CtrlCfg1.tga
    const int iFrameX = 0x5b, iFrameY = 0x4b, iSide = 5, iEdge = 16;    // the frame's parts in it
    const int iThumbX = 0x5c, iThumbSide = 3, iThumbCap = 4;            // and the thumb's
#line 57
    AOA_ASSERT(g_pcGfx);
    AOA_ASSERT(g_pcGfx->IsActive());
    m_dwTexture = g_pcGfx->GetImageMgr()->Load("CtrlCfg1.tga", 0, 0, 0);

    m_iFrame = m_cBlock.AddFrame(8, 0);
    m_cBlock.SetColor(m_iFrame, &SWinColor(0x2e, 0x43, 0x65, 0x78));
    m_iBack = m_cBlock.AddRects(1, 0);
    m_cBlock.SetColor(m_iBack, &SWinColor(0x11, 0x20, 0x31, 0x78));
    m_cBlock.SetTex(m_iBack, &SRect(0x70, 0x70, 0x7f, 0x7f), iTexWidth, iTexHeight);
    m_iTrack = m_cBlock.AddRects(1, 0);
    m_cBlock.SetColor(m_iTrack, &SWinColor(0x37, 0x37, 0x37, 0x32));
    m_cBlock.SetTex(m_iTrack, &SRect(0x70, 0x70, 0x7f, 0x7f), iTexWidth, iTexHeight);
    m_iThumb = m_cBlock.AddFrame(8, 0);
    m_iGraphBack = m_cBlock.AddRects(1, 0);
    m_cBlock.SetColor(m_iGraphBack, &SWinColor(0, 0, 0, 0x78));
    m_cBlock.SetTex(m_iGraphBack, &SRect(0x70, 0x70, 0x7f, 0x7f), iTexWidth, iTexHeight);

    SRect sTex;
    sTex.SetPosSize(0x3e, 0x72, 13, 13);
    m_cClose.SetBlock(&m_cBlock, NULL, &SWinPoint(iTexWidth, iTexHeight));
    m_cClose.SetState(DXBTN_UP, &SWinColor(0xc8, 0xc8, 0xc8, 0x78), &sTex, 0);
    m_cClose.SetState(DXBTN_DOWN, &SWinColor(0xff, 0xff, 0xff, 0xff), &sTex, 0);
    m_cClose.SetState(DXBTN_HOVER, &SWinColor(0xff, 0, 0xff, 0xff), &sTex, 0);

    SRect sTopLeft, sBottomLeft, sTopRight, sBottomRight, sTop, sBottom, sLeft, sRight;
    sTopLeft.SetPosSize(iFrameX, iFrameY, iSide, iSide);
    sBottomLeft.SetPosSize(iFrameX, iFrameY + iSide, iSide, -iSide);
    sTopRight.SetPosSize(iFrameX + iSide, iFrameY, -iSide, iSide);
    sBottomRight.SetPosSize(iFrameX + iSide, iFrameY + iSide, -iSide, -iSide);
    sTop.SetPosSize(iFrameX + iSide, iFrameY, iEdge, iSide);
    sBottom.SetPosSize(iFrameX + iSide, iFrameY + iSide, iEdge, -iSide);
    sLeft.SetPosSize(iFrameX, iFrameY + iSide, iSide, iEdge);
    sRight.SetPosSize(iFrameX + iSide, iFrameY + iSide, -iSide, iEdge);
    m_cBlock.SetFrameTex(m_iFrame, &sTopLeft, &sBottomLeft, &sTopRight, &sBottomRight, &sTop, &sBottom,
        &sLeft, &sRight, iTexWidth, iTexHeight);
    sTopLeft.SetPosSize(iThumbX, 0, iThumbSide, iThumbCap);
    sBottomLeft.SetPosSize(iThumbX, iThumbCap + 23, iThumbSide, iThumbCap);
    sTopRight.SetPosSize(iThumbX + iThumbSide + 8, 0, iThumbSide, iThumbCap);
    sBottomRight.SetPosSize(iThumbX + iThumbSide + 8, iThumbCap + 23, iThumbSide, iThumbCap);
    sTop.SetPosSize(iThumbX + iThumbSide, 0, 8, iThumbCap);
    sBottom.SetPosSize(iThumbX + iThumbSide, iThumbCap + 23, 8, iThumbCap);
    sLeft.SetPosSize(iThumbX, iThumbCap, iThumbSide, 23);
    sRight.SetPosSize(iThumbX + iThumbSide + 8, iThumbCap, iThumbSide, 23);
    m_cBlock.SetFrameTex(m_iThumb, &sTopLeft, &sBottomLeft, &sTopRight, &sBottomRight, &sTop, &sBottom,
        &sLeft, &sRight, iTexWidth, iTexHeight);

    m_cTitle.Setup(g_pcGfx, m_dwTexture, &SRect(0x70, 0x70, 0x7f, 0x7f), &SWinPoint(iTexWidth, iTexHeight));
    m_cTitle.SetColors(&SWinColor(0xf7, 0xbb, 0x31), &SWinColor(0, 0, 0, 0));
    m_cTitle.SetText("Joystick Curve:");
    float fPos = (0.5f - g_cLoginInfo.GetJoyCurve()) * 99.0f;
    m_cSlider.SetPos((int)(fPos * 4.0f));
    Layout();
}

// FUNCTION: AOA_2_8_0 0x46ada0
// ?OnKey@CJoyCfgWin@@UAE_NPAVCKeyMgr@@@Z
bool CJoyCfgWin::OnKey(CKeyMgr* pcKeyMgr)
{
    if (!m_bActive)
        return false;
    bool bUsed = CGfxWin::OnKey(pcKeyMgr);
    if (!bUsed)
    {
        bUsed = true;
        switch (pcKeyMgr->m_byLastChar)
        {
        case VK_LEFT:
            m_cSlider.Step(-1);
            break;
        case VK_RIGHT:
            m_cSlider.Step(1);
            break;
        default:
            bUsed = false;
        }
    }
    return bUsed;
}

// FUNCTION: AOA_2_8_0 0x46ae20
// ?OnSlide@CJoyCfgWin@@UAEXHHPAUSRect@@@Z
void CJoyCfgWin::OnSlide(int iId, int iPos, SRect* psThumb)
{
    m_cBlock.SetFrame(m_iThumb, psThumb, &SWinPoint(3, 4));
    float fPos = iPos * 0.25f;
    g_cLoginInfo.m_fJoyCurve = m_fCurve = 0.5f - fPos / 99.0f;
    UpdateCurve();
}

// FUNCTION: AOA_2_8_0 0x46ae90
// ?OnPress@CJoyCfgWin@@UAEXPAVCWinBtn@@_N1@Z
void CJoyCfgWin::OnPress(CWinBtn* pcBtn, bool bDown, bool bInside)
{
    if (pcBtn == &m_cClose && bDown)
    {
        ShowSceneMessage("Joystick Curve display can be recalled using <F3>");
        Show(false);
    }
}

// FUNCTION: AOA_2_8_0 0x46aed0
// ?OnWinScreenMoved@CJoyCfgWin@@UAEXPAUSWinRef@@PAUSRect@@@Z
void CJoyCfgWin::OnWinScreenMoved(SWinRef* pcRef, SRect* psScreen)
{
    if (pcRef->m_iId == GetId())
        Layout();
    else if (pcRef->m_iId == m_cSlider.GetId())
        m_cBlock.SetRect(m_iTrack, psScreen);
}

// FUNCTION: AOA_2_8_0 0x46af10
// ?OnWinSized@CJoyCfgWin@@UAEXPAUSWinRef@@PAUSRect@@1@Z
void CJoyCfgWin::OnWinSized(SWinRef* pcRef, SRect* psWindow, SRect* psScreen)
{
    if (pcRef->m_iId == GetId())
    {
        Layout();
        SRect sRect;
        sRect.SetPosSize(m_sInner.GetWidth() - 13, -3, 13, 13);
        m_cClose.SetRect(&sRect);
        sRect.left = 0;
        sRect.right = m_sInner.GetWidth() - 1;
        sRect.bottom = m_sInner.GetHeight() - 1;
        sRect.top = sRect.bottom - 15;
        m_cSlider.SetRect(&sRect);
    }
    else if (pcRef->m_iId == m_cSlider.GetId())
        m_cBlock.SetRect(m_iTrack, psScreen);
}

// FUNCTION: AOA_2_8_0 0x46afd0
// ?Layout@CJoyCfgWin@@QAEXXZ
void CJoyCfgWin::Layout()
{
    m_cBlock.SetFrame(m_iFrame, &m_sScreen, &SWinPoint(5, 5));
    SRect sBack = m_sScreen;
    sBack.Inflate(-5, -5);
    m_cBlock.SetRect(m_iBack, &sBack);
    m_cTitle.SetRect(&SRect(0, -5, 100, 10));
    m_sGraph = m_sScreen;
    m_sGraph.Inflate(-10, -10);
    m_sGraph.top += 12;
    m_sGraph.bottom -= 18;
    m_cBlock.SetRect(m_iGraphBack, &m_sGraph);
}

// FUNCTION: AOA_2_8_0 0x46b0f0
// ?UpdateCurve@CJoyCfgWin@@QAEXXZ
void CJoyCfgWin::UpdateCurve()
{
    if (m_cCurve.GetVertexCount() == 0)
    {
        m_cCurve.AddVertices(CURVE_POINTS, false);
        m_cCurve.SetColor(0, 2, 0xff0f77f7);
        m_cCurve.SetColor(CURVE_POINTS - 1, 1, 0xff0f77f7);
        m_cCurve.SetColor(2, CURVE_POINTS - 3, 0xffb477f7);
    }
    float fStep = m_sGraph.GetWidth() / (float)CURVE_STEPS;
    m_cCurve.SetVertexRHW(0, m_sGraph.right - 0.5f, m_sGraph.top - 0.5f, 0.0f, 1.0f);
    float fX = m_sGraph.left;
    float fLinear = (0.25f - GetCurve()) * -4.0f;
    float fSquare = 1.0f - fLinear;
    for (int i = 1; i < CURVE_POINTS; i++)
    {
        float fT = (fX - m_sGraph.left) / m_sGraph.GetWidth();
        float fAbs = fT > 0.0f ? fT : -fT;
        float fY = m_sGraph.bottom - (fT * fT * fSquare + fAbs * fLinear) * m_sGraph.GetHeight();
        m_cCurve.SetVertexRHW(i, fX - 0.5f, fY - 0.5f, 0.0f, 1.0f);
        fX += fStep;
    }
}

// FUNCTION: AOA_2_8_0 0x46b280
// ?OnWinActivate@CJoyCfgWin@@UAEXPAUSWinRef@@_N@Z
void CJoyCfgWin::OnWinActivate(SWinRef* pcRef, bool bOn)
{
    if (pcRef->m_iId == GetId())
    {
        if (bOn)
        {
            m_cBlock.SetColor(m_iFrame, &SWinColor(0x0f, 0x77, 0xf7));
            m_cBlock.SetColor(m_iBack, &SWinColor(0x11, 0x20, 0x31));
            m_cBlock.SetColor(m_iTrack, &SWinColor(0, 0, 0));
        }
        else
        {
            m_cBlock.SetColor(m_iFrame, &SWinColor(0x2e, 0x43, 0x65, 0x78));
            m_cBlock.SetColor(m_iBack, &SWinColor(0x11, 0x20, 0x31, 0x78));
            m_cBlock.SetColor(m_iTrack, &SWinColor(0, 0, 0, 0x78));
        }
    }
}

// FUNCTION: AOA_2_8_0 0x46b390
// ?Draw@CJoyCfgWin@@UAEXXZ
void CJoyCfgWin::Draw()
{
    if (!m_bVisible)
        return;
    IDirect3DDevice7* piDev = g_pcGfx->m_c3DSurface.m_pDevice;
#line 295
    AOA_ASSERT(piDev);
    g_pcGfx->GetImageMgr()->SetCurrentTexture(m_dwTexture, 0, 0);
    CDxStageStates* pcStages = &g_pcGfx->m_c3DSurface.m_cStageStates;
    pcStages->Set(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
    pcStages->Set(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
    pcStages->Set(0, D3DTSS_MINFILTER, D3DTFN_POINT);
    pcStages->Set(0, D3DTSS_MAGFILTER, D3DTFG_POINT);
    CDxRenderStates* pcStates = &g_pcGfx->m_c3DSurface.m_cRenderStates;
    pcStates->Set(D3DRENDERSTATE_ALPHABLENDENABLE, TRUE);
    pcStates->Set(D3DRENDERSTATE_SRCBLEND, D3DBLEND_SRCALPHA);
    pcStates->Set(D3DRENDERSTATE_DESTBLEND, D3DBLEND_INVSRCALPHA);
    pcStates->Set(D3DRENDERSTATE_ZENABLE, FALSE);
    pcStates->Set(D3DRENDERSTATE_CLIPPING, FALSE);
    m_cBlock.Draw(piDev);
    m_cTitle.Draw(piDev);
    g_pcGfx->GetImageMgr()->UnbindAll();
    pcStages->Set(0, D3DTSS_COLOROP, D3DTOP_SELECTARG2);
    m_cCurve.Draw(piDev, 0);
    pcStates->Set(D3DRENDERSTATE_CLIPPING, TRUE);
    pcStates->Set(D3DRENDERSTATE_ZENABLE, TRUE);
}

// emitted here from headers
// TEMPLATE: AOA_2_8_0 0x456740
// ?Remove@?$CVarArray@VCDxFVFBlock@@@@QAEXJJ@Z
// TEMPLATE: AOA_2_8_0 0x456930
// ??4?$CIndexList@USBlock@CDxFVFBlock@@@@QAEXABV0@@Z
