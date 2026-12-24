// 2D window base and button (original: D:\dv\aoa\src\GfxCode\WinBase.cpp).
#include "../AoAClientCode/StdAfx.h"
#include "WinMgr.hpp"
#include "GameWndMgr.hpp"
#include "../AoAIncludeCode/KeyMgr.hpp"
#include "../UtilCode/DataStream.hpp"
#include "../UtilCode/Timer.hpp"
#include "../UtilCode/AoAAssert.hpp"

extern CTimer* g_pTimer;             // 0x5e350c

#define WIN_STREAM_ID       0x7317ba2e
#define WIN_STREAM_VERSION  0x00010001

// Near miss: ours takes the address of m_cName early (lea ecx) and reuses it.
// FUNCTION: 0x510da0 ??0CGfxWin@@QAE@PBD@Z
CGfxWin::CGfxWin(const char* pcName)
{
    m_bVisible = 0;
    m_bCanFocus = 1;
    m_bCanActivate = 0;
    m_bUnk4b3 = 0;
    m_bCanHover = 0;
    m_bFocused = 0;
    m_bActive = 0;
    m_bUnk4b7 = 0;
    m_bDragX = 1;
    m_bDragY = 1;
    m_bUnk5b2 = 1;
    m_bUnk5b3 = 1;
    m_bUnk5b4 = 0;
    m_bRedrawOnActivate = 0;
    m_bAutoHide = 0;
    m_bLimitX = 0;
    m_bLimitY = 0;
    m_bResized = 0;
    m_bUnk6b2 = 0;
    m_bDirty = 0;
    m_bHover = 0;
    m_bGrabCursor = 1;
    m_bHoverAlone = 1;
    m_bUnk6b7 = 1;
    m_bLoadSize = 1;
    m_uUnk08 = 0;
    if (pcName)
        m_sRef.m_cName.Set(pcName);
    m_sRef.m_dwTag = 0;
    m_sRef.m_iId = 0;
    m_dwShownAt = 0;
    m_dwShowFor = 2000;
    m_dwUnk28 = 0;
    m_dwUnk2c = 0;
    m_sLimits.SetPosSize(0, 0, 1024, 768);
    m_iGrabX = 0;
    m_iGrabY = 0;
    m_iMinWidth = 0;
    m_iMinHeight = 0;
    m_iMaxWidth = 1024;
    m_iMaxHeight = 1024;
    m_sBorder.Set(0, 0, 0, 0);
    m_sColor.Set(0, 0, 0, 0xff);
    m_sBackColor.Set(0xff, 0xff, 0xff, 0xff);
    m_sMargins.Set(0, 0, 0, 0);
    m_sWindow.Set(0, 0, 0, 0);
    m_sClient = m_sWindow;
    m_sInner = m_sClient;
    m_sScreen = m_sWindow;
    m_sSaved.m_bSet = false;
    m_sSaved.m_bVisible = false;
    m_sSaved.m_sWindow = m_sWindow;
    m_dwUnkD4 = 0;
    m_pcChildMgr = new CWinMgr;
    m_pcChildMgr->SetOwner(this);
    m_pcMgr = 0;
    m_pcParent = 0;
    m_cNotify.SetSimpleCopy(true);
    m_cUnkF8.SetSimpleCopy(true);
}

#pragma auto_inline(off)
// FUNCTION: 0x511020 ??1CGfxWin@@UAE@XZ
CGfxWin::~CGfxWin()
{
    if (m_pcMgr)
        m_pcMgr->Remove(this);
    if (m_pcChildMgr)
    {
        delete m_pcChildMgr;
        m_pcChildMgr = 0;
    }
}
#pragma auto_inline(on)

#pragma auto_inline(off)
// FUNCTION: 0x511100 ?Attach@CGfxWin@@QAEXPAVIWinNotify@@@Z
void CGfxWin::Attach(IWinNotify* pcNotify)
{
    if (!pcNotify)
        return;
    for (unsigned int i = 0; i < m_cNotify.GetCount(); i++)
        if (m_cNotify[i] == pcNotify)
            return;
    m_cNotify.Add(1, &pcNotify);
}
#pragma auto_inline(on)

// FUNCTION: 0x511240 ?Detach@CGfxWin@@QAEXPAVIWinNotify@@@Z
void CGfxWin::Detach(IWinNotify* pcNotify)
{
    for (unsigned int i = 0; i < m_cNotify.GetCount(); i++)
        if (m_cNotify[i] == pcNotify)
        {
            m_cNotify.Remove(i, i);
            return;
        }
}

// FUNCTION: 0x511330 ?SetParent@CGfxWin@@QAEXPAV1@@Z
void CGfxWin::SetParent(CGfxWin* pcParent)
{
    if (m_pcParent != pcParent)
    {
        m_pcParent = pcParent;
        if (pcParent)
            UpdateScreenRect();
    }
}

// FUNCTION: 0x511350 ?AddChild@CGfxWin@@QAEXPAV1@_N@Z
void CGfxWin::AddChild(CGfxWin* pcWin, bool bOwnsWin)
{
    m_pcChildMgr->Add(pcWin, bOwnsWin);
}

#pragma auto_inline(off)
// FUNCTION: 0x511370 ?SetName@CGfxWin@@QAEXPBD@Z
void CGfxWin::SetName(const char* pcName)
{
    if (pcName && strcmp(m_sRef.m_cName.Str(), pcName) != 0)
    {
        m_sRef.m_cName.Set(pcName);
        for (unsigned int i = 0; i < m_cNotify.GetCount(); i++)
            m_cNotify[i]->OnWinName(&m_sRef, &m_sRef.m_cName);
    }
}
#pragma auto_inline(on)

// FUNCTION: 0x511400 ?SetMgr@CGfxWin@@QAEXPAVCWinMgr@@@Z
void CGfxWin::SetMgr(CWinMgr* pcMgr)
{
    m_pcMgr = pcMgr;
}

// FUNCTION: 0x511410 ?Unknown3@CGfxWin@@UAEXXZ
void CGfxWin::Unknown3()
{
    m_pcChildMgr->Unknown514980();
}

// FUNCTION: 0x511420 ?Update@CGfxWin@@UAEXXZ
void CGfxWin::Update()
{
    m_pcChildMgr->Draw();
}

// FUNCTION: 0x511430 ?Draw@CGfxWin@@UAEXXZ
void CGfxWin::Draw()
{
    m_pcChildMgr->DrawOverlays();
}

// FUNCTION: 0x511440 ?MoveTo@CGfxWin@@QAE_NHH@Z
bool CGfxWin::MoveTo(int iX, int iY)
{
    if (m_bLimitX)
    {
        if (iX < m_sLimits.left)
            iX = m_sLimits.left;
        int iWidth = m_sWindow.right - m_sWindow.left;
        if (iX + iWidth > m_sLimits.right)
            iX = m_sLimits.right - iWidth;
    }
    if (m_bLimitY)
    {
        if (iY < m_sLimits.top)
            iY = m_sLimits.top;
        int iHeight = m_sWindow.bottom - m_sWindow.top;
        if (iY + iHeight > m_sLimits.bottom)
            iY = m_sLimits.bottom - iHeight;
    }
    if (m_sWindow.left == iX && m_sWindow.top == iY)
    {
        UpdateScreenRect();
        return false;
    }
    m_sWindow.SetPos(iX, iY);
    CalcClient();
    UpdateScreenRect();
    OnChanged(true, false);
    for (unsigned int i = 0; i < m_cNotify.GetCount(); i++)
        m_cNotify[i]->OnWinMoved(&m_sRef, &m_sWindow);
    return true;
}

// FUNCTION: 0x511620 ?SetPosSize@CGfxWin@@QAEXHHHH@Z
void CGfxWin::SetPosSize(int iX, int iY, int iWidth, int iHeight)
{
    MoveTo(iX, iY);
    SetSize(iWidth, iHeight);
}

#pragma auto_inline(off)
// Near miss: register choice only (bMoved in bl, original al).
// FUNCTION: 0x511650 ?Drag@CGfxWin@@QAEXHH@Z
void CGfxWin::Drag(int iX, int iY)
{
    bool bMoved = false;
    if (m_bCanFocus)
    {
        iX += m_sWindow.left;
        iY += m_sWindow.top;
        if (!m_bDragX)
            iX = m_sWindow.left;
        else if (m_sWindow.left != iX)
            bMoved = true;
        if (!m_bDragY)
            iY = m_sWindow.top;
        else if (m_sWindow.top != iY)
            bMoved = true;
        if (bMoved)
            MoveTo(iX, iY);
    }
}
#pragma auto_inline(on)

// FUNCTION: 0x5116b0 ?SetSize@CGfxWin@@QAE_NHH@Z
bool CGfxWin::SetSize(int iWidth, int iHeight)
{
    if (iWidth < m_iMinWidth)
        iWidth = m_iMinWidth;
    if (iWidth > m_iMaxWidth)
        iWidth = m_iMaxWidth;
    if (iHeight < m_iMinHeight)
        iHeight = m_iMinHeight;
    if (iHeight > m_iMaxHeight)
        iHeight = m_iMaxHeight;
    bool bChanged = false;
    if (m_sWindow.GetWidth() != iWidth)
        bChanged = true;
    if (m_sWindow.GetHeight() != iHeight)
        bChanged = true;
    if (bChanged)
    {
        m_sWindow.SetSize(iWidth, iHeight);
        CalcClient();
        m_sScreen.SetSize(iWidth, iHeight);
        m_bResized = 1;
        m_bDirty = 1;
        OnChanged(false, true);
        for (unsigned int i = 0; i < m_cNotify.GetCount(); i++)
            m_cNotify[i]->OnWinSized(&m_sRef, &m_sWindow, &m_sScreen);
    }
    return bChanged;
}

// FUNCTION: 0x511860 ?SetRect@CGfxWin@@QAEXPBUSRect@@@Z
void CGfxWin::SetRect(const SRect* psRect)
{
    MoveTo(psRect->left, psRect->top);
    SetSize(psRect->GetWidth(), psRect->GetHeight());
}

// FUNCTION: 0x5118a0 ?SetLimits@CGfxWin@@QAEX_N0PBUSRect@@@Z
void CGfxWin::SetLimits(bool bX, bool bY, const SRect* psLimits)
{
    m_bLimitX = bX;
    m_bLimitY = bY;
    if ((bX || bY) && psLimits)
        m_sLimits = *psLimits;
}

// FUNCTION: 0x511900 ?SetMargins@CGfxWin@@QAEXHHHH@Z
void CGfxWin::SetMargins(int iLeft, int iTop, int iRight, int iBottom)
{
    m_sMargins.Set(iLeft, iTop, iRight, iBottom);
    CalcInner();
    m_bResized = 1;
    m_bDirty = 1;
    for (unsigned int i = 0; i < m_cNotify.GetCount(); i++)
        m_cNotify[i]->OnWinMargins(&m_sRef, &m_sMargins);
}

// FUNCTION: 0x5119e0 ?SetMinSize@CGfxWin@@QAEXHH@Z
void CGfxWin::SetMinSize(int iWidth, int iHeight)
{
    if (m_iMinWidth != iWidth || m_iMinHeight != iHeight)
    {
        m_iMinWidth = iWidth;
        m_iMinHeight = iHeight;
        SetSize(m_sWindow.GetWidth(), m_sWindow.GetHeight());
    }
}

// FUNCTION: 0x511a30 ?SetMaxSize@CGfxWin@@QAEXHH@Z
void CGfxWin::SetMaxSize(int iWidth, int iHeight)
{
    if (m_iMaxWidth != iWidth || m_iMaxHeight != iHeight)
    {
        m_iMaxWidth = iWidth;
        m_iMaxHeight = iHeight;
        SetSize(m_sWindow.GetWidth(), m_sWindow.GetHeight());
    }
}

// FUNCTION: 0x511a80 ?SetCanFocus@CGfxWin@@QAEX_N@Z
void CGfxWin::SetCanFocus(bool bOn)
{
    m_bCanFocus = bOn;
    if (!bOn && m_bFocused)
        Focus(false);
}

// FUNCTION: 0x511ba0 ?SetCanActivate@CGfxWin@@QAEX_N@Z
void CGfxWin::SetCanActivate(bool bOn)
{
    m_bCanActivate = bOn;
    if (!bOn && m_bActive)
        Activate(false);
}

#pragma auto_inline(off)
// FUNCTION: 0x511c10 ?SetCanHover@CGfxWin@@QAEX_N@Z
void CGfxWin::SetCanHover(bool bOn)
{
    m_bCanHover = bOn;
    if (!bOn && m_bHover)
        SetHover(false);
}
#pragma auto_inline(on)

// FUNCTION: 0x511c40 ?SetAutoHide@CGfxWin@@QAEX_NH@Z
void CGfxWin::SetAutoHide(bool bOn, int iShowFor)
{
    m_bAutoHide = bOn;
    if (iShowFor >= 0)
        m_dwShowFor = iShowFor;
}

// FUNCTION: 0x511c70 ?Tick@CGfxWin@@QAEXK@Z
void CGfxWin::Tick(unsigned long dwNow)
{
    m_pcChildMgr->Update(dwNow);
    if (m_bAutoHide && m_dwShownAt != 0)
        if (dwNow > m_dwShownAt + m_dwShowFor)
            Show(false);
}

// FUNCTION: 0x511cb0 ?ToggleShow@CGfxWin@@QAEXXZ
void CGfxWin::ToggleShow()
{
    Show(!m_bVisible);
}

#pragma auto_inline(off)
// FUNCTION: 0x511cc0 ?Show@CGfxWin@@QAEX_N@Z
void CGfxWin::Show(bool bShow)
{
    if (m_bVisible != bShow)
    {
        m_bVisible = bShow;
        m_bDirty = 1;
        if (bShow)
        {
            if (g_pTimer)
                m_dwShownAt = g_pTimer->m_dwNow;
        }
        else
        {
            m_dwShownAt = 0;
            if (m_bFocused)
                Focus(false);
        }
        if (!m_pcParent)
            m_pcChildMgr->Unknown514ec0(bShow);
        for (unsigned int i = 0; i < m_cNotify.GetCount(); i++)
            m_cNotify[i]->OnWinShown(&m_sRef, m_bVisible);
    }
}
#pragma auto_inline(on)

// FUNCTION: 0x511e00 ?Unknown8@CGfxWin@@UAEX_N@Z
void CGfxWin::Unknown8(bool bOn)
{
    m_pcChildMgr->Unknown514ec0(bOn);
}

// FUNCTION: 0x511e20 ?Focus@CGfxWin@@QAEX_N@Z
void CGfxWin::Focus(bool bOn)
{
    if (m_bFocused != bOn)
    {
        m_bFocused = bOn;
        if (!m_bFocused)
            Activate(false);
        else if (m_bCanActivate)
            Activate(true);
        for (unsigned int i = 0; i < m_cNotify.GetCount(); i++)
            m_cNotify[i]->OnWinFocus(&m_sRef, m_bFocused);
    }
}

// FUNCTION: 0x511f30 ?Activate@CGfxWin@@QAEX_N@Z
void CGfxWin::Activate(bool bOn)
{
    if (m_bCanActivate && m_bActive != bOn)
    {
        m_bActive = bOn;
        if (m_bRedrawOnActivate)
            m_bDirty = 1;
        for (unsigned int i = 0; i < m_cNotify.GetCount(); i++)
            m_cNotify[i]->OnWinActivate(&m_sRef, m_bActive);
    }
}

#pragma auto_inline(off)
// FUNCTION: 0x511fa0 ?SetHover@CGfxWin@@QAEX_N@Z
void CGfxWin::SetHover(bool bOn)
{
    if (bOn)
    {
        if (m_bHover)
            return;
        m_bHover = 1;
    }
    else
    {
        if (!m_bHover)
            return;
        m_bHover = 0;
    }
    for (unsigned int i = 0; i < m_cNotify.GetCount(); i++)
        m_cNotify[i]->OnWinHover(&m_sRef, m_bHover);
}
#pragma auto_inline(on)

// FUNCTION: 0x512000 ?SaveState@CGfxWin@@QAEXXZ
void CGfxWin::SaveState()
{
    m_sSaved.m_sWindow = m_sWindow;
    m_sSaved.m_bVisible = m_bVisible;
    m_sSaved.m_bSet = true;
}

// FUNCTION: 0x512050 ?RestoreState@CGfxWin@@QAEX_N@Z
void CGfxWin::RestoreState(bool bShowOnly)
{
    if (m_sSaved.m_bSet)
    {
        if (!bShowOnly)
            SetRect(&m_sSaved.m_sWindow);
        Show(m_sSaved.m_bVisible);
    }
}

#pragma auto_inline(off)
// Inline here only: the other files call it out of line.
// FUNCTION: 0x512290 ?GetInnerScreenRect@CGfxWin@@QAEXPAUSRect@@@Z
inline void CGfxWin::GetInnerScreenRect(SRect* psRect)
{
    if (psRect)
    {
        if (m_pcParent)
        {
            m_pcParent->GetInnerScreenRect(psRect);
            psRect->Offset(m_sWindow.left, m_sWindow.top);
            psRect->Offset(m_sInner.left, m_sInner.top);
            psRect->SetSize(m_sInner.GetWidth(), m_sInner.GetHeight());
        }
        else
        {
            *psRect = m_sInner;
            psRect->Offset(m_sWindow.left, m_sWindow.top);
        }
    }
}

// FUNCTION: 0x5120c0 ?UpdateScreenRect@CGfxWin@@QAE_NXZ
bool CGfxWin::UpdateScreenRect()
{
    SRect sScreen;
    GetScreenRect(&sScreen);
    bool bMoved = m_sScreen.left != sScreen.left || m_sScreen.top != sScreen.top;
    m_sScreen = sScreen;
    if (bMoved)
    {
        OnChanged(true, false);
        for (unsigned int i = 0; i < m_cNotify.GetCount(); i++)
            m_cNotify[i]->OnWinScreenMoved(&m_sRef, &m_sScreen);
        if (m_pcChildMgr)
            m_pcChildMgr->UpdateScreenRects();
    }
    return bMoved;
}

// FUNCTION: 0x512270 ?SetSize@SRect@@QAEXHH@Z

// FUNCTION: 0x512390 ?HitTest@CGfxWin@@QAE_NHH@Z
bool CGfxWin::HitTest(int iX, int iY)
{
    if (iX < m_sScreen.left)
        return false;
    if (iX > m_sScreen.right)
        return false;
    if (iY < m_sScreen.top)
        return false;
    bool b = iY <= m_sScreen.bottom;
    return b;
}
#pragma auto_inline(on)

// FUNCTION: 0x5123d0 ?OnKey@CGfxWin@@UAE_NPAVCKeyMgr@@@Z
bool CGfxWin::OnKey(CKeyMgr* pcKeyMgr)
{
    if (!m_bVisible)
        return false;
#line 832
    AOA_ASSERT(pcKeyMgr);
    bool bUsed = m_pcChildMgr->OnKey(pcKeyMgr);
    if (!bUsed)
    {
        bUsed = true;
        if (pcKeyMgr->IsDown(0x68))
            Activate(false);
        else
            bUsed = false;
    }
    return bUsed;
}

// Near miss: the original calls Activate out of line from the inlined Focus.
// FUNCTION: 0x5124a0 ?OnMouse@CGfxWin@@UAEPAV1@PAVCGameWndMgr@@@Z
CGfxWin* CGfxWin::OnMouse(CGameWndMgr* pcMouse)
{
    bool bDragged = pcMouse->m_pcDragWin == this;
    if (!m_bVisible)
    {
        if (bDragged)
            pcMouse->m_pcDragWin = 0;
        return 0;
    }
    bool bInside = pcMouse->IsOver(&m_sScreen);
    if (m_bCanHover)
    {
        if (bDragged || bInside)
        {
            if (!m_bHover)
            {
                if (!bDragged && m_bHoverAlone && m_pcMgr)
                {
                    CGfxWin* pcOther = m_pcMgr->FindHover(this);
                    if (pcOther)
                        pcOther->SetHover(false);
                }
                SetHover(true);
            }
        }
        else if (m_bHover)
            SetHover(false);
    }
    if (m_bCanFocus)
    {
        CGfxWin* pcHit = m_pcChildMgr->OnMouse(pcMouse);
        if (pcHit)
            return pcHit;
        if (pcMouse->m_bChanged || pcMouse->m_sButtons.m_bLeft == 1)
        {
            if (!bDragged)
            {
                if (!bInside || !pcMouse->m_bChanged)
                    return 0;
                if (!m_bFocused && m_bCanFocus)
                    Focus(true);
                if (!m_bActive && m_bCanActivate)
                    Activate(true);
                pcMouse->m_pcDragWin = this;
                if (m_bGrabCursor)
                {
                    m_iGrabX = pcMouse->m_iCursorX - m_sScreen.left;
                    m_iGrabY = pcMouse->m_iCursorY - m_sScreen.top;
                }
            }
            if (pcMouse->m_sButtons.m_bLeft == 1)
            {
                Drag(pcMouse->m_iCursorX - pcMouse->m_iLastX, pcMouse->m_iCursorY - pcMouse->m_iLastY);
                if (m_bGrabCursor)
                    pcMouse->SetCenter(m_iGrabX + m_sScreen.left, m_iGrabY + m_sScreen.top);
            }
            return this;
        }
        if (pcMouse->m_pcDragWin == this)
            pcMouse->m_pcDragWin = 0;
    }
    return 0;
}

// FUNCTION: 0x5126f0 ?Write@CGfxWin@@UAEXPAVCDataStream@@@Z
void CGfxWin::Write(CDataStream* pcStream)
{
    pcStream->Write((uint32)WIN_STREAM_ID);
    pcStream->Write((uint32)WIN_STREAM_VERSION);
    pcStream->Write(m_sScreen);
    pcStream->Write((uint32)m_bVisible);
}

// FUNCTION: 0x5128f0 ?Read@CGfxWin@@UAE_NPAVCDataStream@@_N@Z
bool CGfxWin::Read(CDataStream* pcStream, bool bSize)
{
    bSize &= m_bLoadSize;
    uint32 uId;
    pcStream->Read(uId);
    if (uId != WIN_STREAM_ID)
    {
        pcStream->Rewind(sizeof(uId));
        return false;
    }
    uint32 uVersion;
    pcStream->Read(uVersion);
    if ((uVersion & 0xffff0000) != (WIN_STREAM_VERSION & 0xffff0000))
    {
#line 962
        AOA_ASSERT(false);
    }
    SRect sRect;
    pcStream->Read(sRect);
    if (bSize)
        SetRect(&sRect);
    else
        MoveTo(sRect.left, sRect.top);
    uint32 uVisible;
    pcStream->Read(uVisible);
    Show(uVisible != 0);
    return true;
}

// FUNCTION: 0x512ba0 ?BringToTop@CGfxWin@@QAEXXZ
void CGfxWin::BringToTop()
{
    if (m_pcMgr)
        m_pcMgr->BringToTop(this);
}

// FUNCTION: 0x512bc0 ??0CWinBtn@@QAE@PBD@Z
CWinBtn::CWinBtn(const char* pcName) : CGfxWin(0)
{
    if (pcName)
        SetName(pcName);
    m_uUnk110 = 0;
    m_bPressed = 0;
    m_bDragX = 0;
    m_bDragY = 0;
    m_bUnk5b2 = 0;
    m_bUnk5b3 = 0;
    m_bGrabCursor = 0;
    Show(true);
    SetCanHover(true);
    m_iMode = 0;
    m_dwUnk118 = 0;
    m_dwUnk11c = 120;
    m_cBtnNotify.SetSimpleCopy(true);
}

// FUNCTION: 0x512ca0 ??_GCWinBtn@@UAEPAXI@Z
// FUNCTION: 0x512cc0 ??1CWinBtn@@UAE@XZ

// FUNCTION: 0x512d30 ?SetMode@CWinBtn@@QAEXH@Z
void CWinBtn::SetMode(int iMode)
{
    if (m_iMode != iMode)
        m_iMode = iMode;
}

// Near miss: register choice (the button state in eax, ours edx).
// FUNCTION: 0x512d50 ?OnMouse@CWinBtn@@UAEPAVCGfxWin@@PAVCGameWndMgr@@@Z
CGfxWin* CWinBtn::OnMouse(CGameWndMgr* pcMouse)
{
    CGfxWin* pcHit = CGfxWin::OnMouse(pcMouse);
    if (pcMouse->m_bChanged)
    {
        bool bInside = HitTest(pcMouse->m_iCursorX, pcMouse->m_iCursorY);
        if (m_iMode == 0)
        {
            if (pcHit && pcMouse->m_sButtons.m_bLeft == 1)
            {
                if (m_bPressed)
                    return pcHit;
                Press(true, bInside, true);
                return pcHit;
            }
            Press(false, bInside, true);
            SetHover(false);
            return pcHit;
        }
        if (m_iMode == 1)
            if (pcHit && pcMouse->m_sButtons.m_bLeft == 1)
                Press(!m_bPressed, bInside, true);
    }
    return pcHit;
}

// FUNCTION: 0x512e10 ?Press@CWinBtn@@QAEX_N00@Z
void CWinBtn::Press(bool bDown, bool bInside, bool bNotify)
{
    if (bDown)
    {
        if (!m_bPressed)
        {
            m_bPressed = 1;
            OnPress(true, false);
            if (bNotify)
                for (unsigned int i = 0; i < m_cBtnNotify.GetCount(); i++)
                    m_cBtnNotify[i]->OnPress(this, true, false);
        }
    }
    else if (m_bPressed)
    {
        m_bPressed = 0;
        OnPress(false, bInside);
        if (bNotify)
            for (unsigned int i = 0; i < m_cBtnNotify.GetCount(); i++)
                m_cBtnNotify[i]->OnPress(this, false, bInside);
    }
}

// FUNCTION: 0x512ed0 ?AddListener@CWinBtn@@QAEXPAVIWinBtnNotify@@PAVIWinNotify@@@Z
void CWinBtn::AddListener(IWinBtnNotify* pcBtnNotify, IWinNotify* pcNotify)
{
    if (pcNotify)
        Attach(pcNotify);
    for (unsigned int i = 0; i < m_cBtnNotify.GetCount(); i++)
        if (m_cBtnNotify[i] == pcBtnNotify)
            return;
    m_cBtnNotify.Add(1, &pcBtnNotify);
}

// Compiled from headers in this file:
// FUNCTION: 0x410320 ??4SRect@@QAEAAU0@ABU0@@Z
