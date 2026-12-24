// GfxCode window base class (original: D:\dv\aoa\src\GfxCode\GfxWinBase.cpp).
#include "../AoAClientCode/StdAfx.h"
#include "WinMgr.hpp"
#include "../AoAClientCode/AoA_Gfx.hpp"
#include "../UtilCode/Timer.hpp"
#include "../UtilCode/AoAAssert.hpp"
#include "GfxWinBase.hpp"

extern CTimer* g_pTimer;            // 0x5e350c

static inline void CopyRectFields(RECT* prcDst, const RECT* prcSrc)
{
    prcDst->left = prcSrc->left;
    prcDst->top = prcSrc->top;
    prcDst->right = prcSrc->right;
    prcDst->bottom = prcSrc->bottom;
}

static inline void InsetRectFields(RECT* prc, const RECT* prcBy)
{
    prc->left += prcBy->left;
    prc->top += prcBy->top;
    prc->right -= prcBy->right;
    prc->bottom -= prcBy->bottom;
}

// FUNCTION: 0x4ee1d0
CGfxWinBase::CGfxWinBase()
{
    m_pcChildMgr = new CGfxWinMgr;
    m_pcGfxEngine = 0;
    m_pcSurface = NULL;
    m_dwUnke4 = 0;
    m_pcGfx = NULL;
    m_pcMgr = NULL;
    m_pcParent = NULL;
    m_pcListener = NULL;
    m_bFlag30 = false;
    m_bFlag31 = false;
    m_bUnk5b6 = false;
    m_bCapsLock = GetKeyState(VK_CAPITAL) != 0;
    m_dwShownAt = 0;
    m_bTimed = false;
    m_dwTimeout = 2000;
    m_dwFocusAt = 0;
    m_dwBlurAt = 0;
    m_bLimitX = 0;
    m_bLimitY = 0;
    m_dwTag = ((unsigned long)this & 0xffffff) | ('S' << 24);
    Init();
}

// FUNCTION: 0x4ee300
CGfxWinBase::CGfxWinBase(const CStr& rcText)
{
    m_pcChildMgr = new CGfxWinMgr;
    m_pcGfxEngine = 0;
    m_pcSurface = NULL;
    m_dwUnke4 = 0;
    m_pcGfx = NULL;
    m_pcMgr = NULL;
    m_pcParent = NULL;
    m_pcListener = NULL;
    m_bFlag30 = false;
    m_bFlag31 = false;
    m_bCapsLock = GetKeyState(VK_CAPITAL) != 0;
    m_dwShownAt = 0;
    m_bTimed = false;
    m_dwFocusAt = 0;
    m_dwBlurAt = 0;
    m_dwTimeout = 2000;
    m_bLimitX = 0;
    m_bLimitY = 0;
    m_dwTag = ((unsigned long)this & 0xffffff) | ('S' << 24);
    Init();
    SetText(rcText.Str());
}

// FUNCTION: 0x4ee430
CGfxWinBase::~CGfxWinBase()
{
    if (!m_pcParent && m_pcSurface)
    {
        delete m_pcSurface;
        m_pcSurface = NULL;
    }
    Unfocus(false);
    if (m_pcMgr)
        m_pcMgr->Remove(this);
    if (m_pcGfx)
    {
        delete m_pcGfx;
        m_pcGfx = NULL;
    }
    if (m_pcChildMgr)
    {
        delete m_pcChildMgr;
        m_pcChildMgr = NULL;
    }
    m_pcMgr = NULL;
    m_pcListener = NULL;
}

// FUNCTION: 0x4ee500
void CGfxWinBase::Unknown33(unsigned long dwArg)
{
    if (m_pcGfx)
        m_pcGfx->SetSurface((CDxSurface*)dwArg);
    m_pcChildMgr->Unknown4f1a50(dwArg);
}

// FUNCTION: 0x4ee6a0
void CGfxWinBase::AddChild(CGfxWinBase* pcGfxWin, bool bOwnsWin)
{
#line 164
    AOA_ASSERT(pcGfxWin);
    m_pcChildMgr->Add(pcGfxWin, bOwnsWin);
    CGfxWinBase* pcOld = pcGfxWin->m_pcParent;
    if (pcOld)
    {
        pcOld->m_pcChildMgr->Remove(pcGfxWin);
        if (pcGfxWin->m_pcListener == pcOld)
            pcGfxWin->m_pcListener = NULL;
        pcOld->m_bChildDirty = true;
    }
    pcGfxWin->m_pcParent = this;
    pcGfxWin->Unknown4efb50();
    m_bChildDirty = true;
}

// FUNCTION: 0x4ee730
void CGfxWinBase::Draw(unsigned long dwDest)
{
    Update(true);
    POINT pt;
    pt.x = m_rcHit.left + m_rcSrc.left;
    pt.y = m_rcSrc.top + m_rcHit.top;
    m_pcSurface->Blit(dwDest, &pt, &m_rcSrc);
}

// FUNCTION: 0x4ee790
bool CGfxWinBase::SetKeyMgr(CKeyMgr* pcKeyMgr)
{
#line 216
    AOA_ASSERT(pcKeyMgr);
    return m_pcChildMgr->SetKeyMgr(pcKeyMgr);
}

// FUNCTION: 0x4ee7d0
void CGfxWinBase::Update(bool bArg)
{
    if (m_bTimed && g_pTimer && g_pTimer->m_dwNow > m_dwTimeout + m_dwShownAt)
        Hide();
    Unknown4efd90();
    if (m_bVisible)
    {
        Unknown4efb50();
        if (m_pcSurface)
        {
            if (m_bRedraw)
            {
                m_bDirty = true;
                m_bChildDirty = true;
            }
            bool bRedraw = m_bRedraw;
            if (m_bRedraw && Unknown4())
                bRedraw = false;
            if (ClearDirty())
            {
                m_pcChildMgr->Update(m_bChildDirty);
                m_bChildDirty = false;
            }
            m_bRedraw = bRedraw;
        }
    }
}

// FUNCTION: 0x4eebd0
bool SGfxRect::Contains(int iX, int iY)
{
    if (iX < left)
        return false;
    if (iX > right)
        return false;
    if (iY < top)
        return false;
    bool b = iY <= bottom; return b;
}

// FUNCTION: 0x4eec10
void CGfxWinBase::SetFont(const CStr& rcName, int iSize, int iWeight)
{
    if (m_pcGfx)
    {
        delete m_pcGfx;
        m_pcGfx = NULL;
    }
    if (!rcName.IsEmpty())
    {
        m_pcGfx = new CGfx50a250(rcName.Str(), iSize, iWeight);
        if (m_pcSurface)
            m_pcGfx->SetSurface(m_pcSurface);
        m_bDirty = true;
    }
}

// FUNCTION: 0x4ef0b0
void CGfxWinBase::ClearBackColor()
{
    m_byBackAlpha = 0;
    m_bDirty = true;
    if (m_pcSurface && !m_pcParent)
        m_pcSurface->m_bOpaque = true;
}

// FUNCTION: 0x4ef0e0
void CGfxWinBase::SetBackColor(const SGfxColor& rsColor)
{
    m_byBackAlpha = 0xff;
    m_dwBackColor = (rsColor.m_ucAlpha << 24) | (rsColor.m_ucRed << 16) |
                    (rsColor.m_ucGreen << 8) | rsColor.m_ucBlue;
    if (m_pcSurface && !m_pcParent)
        m_pcSurface->m_bOpaque = false;
    m_bDirty = true;
}

// FUNCTION: 0x4ef130 ?SetMinSize@CGfxWinBase@@QAEXHH@Z
void CGfxWinBase::SetMinSize(int iWidth, int iHeight)
{
    m_iMinWidth = iWidth;
    m_iMinHeight = iHeight;
    // near-miss: the original reloads the rect after the OR test
    if (m_rcWin.bottom | m_rcWin.right | m_rcWin.top | m_rcWin.left)
    {
        int iW = m_rcWin.right - m_rcWin.left + 1;
        int iH = m_rcWin.bottom - m_rcWin.top + 1;
        if (iW < m_iMinWidth)
            iW = m_iMinWidth;
        if (iH < m_iMinHeight)
            iH = m_iMinHeight;
        SetSize(iW, iH, true);
    }
}

// FUNCTION: 0x4ef1a0
void CGfxWinBase::SetRect(const RECT* prc)
{
    SetScreenPos(prc->left, prc->top, true);
    SetSize(prc->right - prc->left + 1, prc->bottom - prc->top + 1, true);
}

// FUNCTION: 0x4ef1e0 ?SetScreenPos@CGfxWinBase@@UAEXHH_N@Z
void CGfxWinBase::SetScreenPos(int iX, int iY, bool bRedraw)
{
    POINT pt;
    pt.x = iX - m_rcWin.left - m_iOffX;
    pt.y = iY - m_rcWin.top - m_iOffY;
    MoveTo(pt.x, pt.y, bRedraw);
}

// FUNCTION: 0x4ef610 ?SetPadding@CGfxWinBase@@QAEXHH@Z
void CGfxWinBase::SetPadding(int iX, int iY)
{
    m_rcPad.left = m_rcPad.right = iX;
    m_rcPad.top = m_rcPad.bottom = iY;
    CopyRectFields(&m_rcClient, &m_rcFrame);
    if (m_sUnk84.m_bOn)
        InsetRectFields(&m_rcClient, &m_sUnk84.m_rc);
    InsetRectFields(&m_rcClient, &m_rcPad);
    m_bDirty = true;
}

// FUNCTION: 0x4ef720
void CGfxWinBase::SetUnk7c(int iA, int iB)
{
    m_iUnk7c = iA;
    m_iUnk80 = iB;
}

// FUNCTION: 0x4ef740
bool CGfxWinBase::HitTest(int iX, int iY)
{
    if (!m_bVisible)
        return false;
    if (iX < m_rcHit.left)
        return false;
    if (iX > m_rcHit.right)
        return false;
    if (iY < m_rcHit.top)
        return false;
    if (iY > m_rcHit.bottom)
        return false;
    return true;
}

// FUNCTION: 0x4ef790
void CGfxWinBase::SetTimed(bool bTimed, int iTimeout)
{
    m_bTimed = bTimed;
    if (iTimeout >= 0)
        m_dwTimeout = iTimeout;
}

// FUNCTION: 0x4ef7b0
void CGfxWinBase::SaveState()
{
    CopyRectFields(&m_rcSavedWin, &m_rcWin);
    CopyRectFields(&m_rcSavedHit, &m_rcHit);
    m_bSavedVisible = m_bVisible;
}

// FUNCTION: 0x4ef810
void CGfxWinBase::Hide()
{
    if (m_bVisible)
    {
        if (m_bFocused)
            Unfocus(false);
        m_bFlag30 = false;
        m_bFlag31 = false;
        m_bVisible = false;
        if (m_pcParent)
        {
            m_pcParent->Invalidate();
            m_pcParent->OnChildHidden(this);
        }
    }
}

// FUNCTION: 0x4ef860
void CGfxWinBase::Show()
{
    if (!m_bVisible)
    {
        m_bDirty = true;
        m_bVisible = true;
    }
    if (g_pTimer)
        m_dwShownAt = g_pTimer->m_dwNow;
}

// FUNCTION: 0x4ef880
void CGfxWinBase::Focus()
{
    if (!m_bFocused && m_bCanFocus)
    {
        if (!m_bVisible)
            Show();
        m_bFocused = true;
        if (g_pTimer)
            m_dwFocusAt = g_pTimer->m_dwNow;
        if (m_bRedrawOnFocus)
            m_bRedraw = true;
        if (m_pcMgr)
        {
            CGfxWinBase* pcOld = m_pcMgr->m_pcFocus;
            if (pcOld && pcOld != this)
                pcOld->Unfocus(false);
            m_pcMgr->m_pcFocus = this;
        }
        if (m_pcMgr)
            m_pcMgr->BringToFront(this);
        if (m_pcListener)
            m_pcListener->OnChildFocus(this, m_bFocused);
    }
}

// FUNCTION: 0x4ef910
void CGfxWinBase::Unfocus(bool bChildOnly)
{
    CGfxWinBase* pcChild = m_pcChildMgr->m_pcFocus;
    if (pcChild)
    {
        pcChild->Unfocus(true);
        if (bChildOnly)
            return;
    }
    if (m_bFocused)
    {
        m_bFocused = false;
        if (m_pcMgr)
            m_pcMgr->m_pcFocus = NULL;
        if (g_pTimer)
            m_dwBlurAt = g_pTimer->m_dwNow;
        if (m_bVisible)
        {
            if (m_pcListener)
                m_pcListener->OnChildFocus(this, m_bFocused);
            if (m_pcParent && !m_byBackAlpha)
                m_pcParent->Invalidate();
            m_bRedraw = true;
        }
    }
}

// FUNCTION: 0x4ef9a0
void CGfxWinBase::ToggleVisible()
{
    if (m_bVisible)
        Hide();
    else
        Show();
}

// FUNCTION: 0x4ef9b0
void CGfxWinBase::ToggleFocus()
{
    if (m_bFocused)
        Unfocus(false);
    else
        Focus();
}

// FUNCTION: 0x4ef9d0
void CGfxWinBase::Unknown28()
{
    if (m_pcChildMgr && m_pcChildMgr->m_pcFocus)
        m_pcChildMgr->m_pcFocus->Unknown28();
}

// FUNCTION: 0x4ef9f0
void CGfxWinBase::Unknown29()
{
    if (m_pcChildMgr && m_pcChildMgr->m_pcFocus)
        m_pcChildMgr->m_pcFocus->Unknown29();
}

// FUNCTION: 0x4efa10
void CGfxWinBase::Unknown30()
{
    if (m_pcChildMgr && m_pcChildMgr->m_pcFocus)
        m_pcChildMgr->m_pcFocus->Unknown30();
}

// FUNCTION: 0x4efa30
void CGfxWinBase::Unknown31()
{
    if (m_pcChildMgr && m_pcChildMgr->m_pcFocus)
        m_pcChildMgr->m_pcFocus->Unknown31();
}

// FUNCTION: 0x4efa90 ?SetGfxEngine@CGfxWinBase@@UAEXPAX@Z
// Near-miss, same as SetMinSize: the original reloads the rect after the OR test.
void CGfxWinBase::SetGfxEngine(void* pcGfxEngine)
{
#line 977
    AOA_ASSERT(pcGfxEngine);
    m_pcGfxEngine = pcGfxEngine;
    CDx7Api* pcApi = (CDx7Api*)pcGfxEngine;
    int iScreenHeight = pcApi->m_uHeight;
    int iScreenWidth = pcApi->m_uWidth;
    m_iScreenHeight = iScreenHeight;
    m_iScreenWidth = iScreenWidth;
    if (m_rcWin.bottom | m_rcWin.right | m_rcWin.top | m_rcWin.left)
    {
        int iWidth = m_rcWin.right - m_rcWin.left + 1;
        int iHeight = m_rcWin.bottom - m_rcWin.top + 1;
        if (iWidth > m_iScreenWidth)
            iWidth = m_iScreenWidth;
        if (iHeight > m_iScreenHeight)
            iHeight = m_iScreenHeight;
        SetSize(iWidth, iHeight, true);
    }
    m_pcChildMgr->SetGfxEngine(pcGfxEngine);
    m_bDirty = true;
}

// FUNCTION: 0x4efa50 ?BringToFront@CGfxWinBase@@QAEXXZ
void CGfxWinBase::BringToFront()
{
    if (m_pcMgr)
        m_pcMgr->BringToFront(this);
}

// FUNCTION: 0x4efa70 ?SendToBack@CGfxWinBase@@QAEXXZ
void CGfxWinBase::SendToBack()
{
    if (m_pcMgr)
        m_pcMgr->SendToBack(this);
}

// FUNCTION: 0x4f02b0 ?CalcClientRect@CGfxWinBase@@QAEXXZ
void CGfxWinBase::CalcClientRect()
{
    CopyRectFields(&m_rcClient, &m_rcFrame);
    if (m_sUnk84.m_bOn)
        InsetRectFields(&m_rcClient, &m_sUnk84.m_rc);
    InsetRectFields(&m_rcClient, &m_rcPad);
}

// FUNCTION: 0x4f0390
void CGfxWinBase::ClearChildren()
{
    m_pcChildMgr->RemoveAll();
}

// FUNCTION: 0x4f03a0
void CGfxWinBase::SetLimitsX(int iMin, int iMax)
{
    m_iMinX = iMin;
    m_iMaxX = iMax;
    m_bLimitX = 1;
}

// FUNCTION: 0x4f03c0
void CGfxWinBase::SetLimitsY(int iMin, int iMax)
{
    m_iMinY = iMin;
    m_iMaxY = iMax;
    m_bLimitY = 1;
}

// FUNCTION: 0x4f03e0
void CGfxWinBase::SetOffset(int iX, int iY)
{
    m_iOffX = iX;
    m_iOffY = iY;
}

// Inline virtuals from the header; the linker kept other objs' copies.
// FUNCTION: 0x4ee2e0 ??_GCGfxWinBase@@UAEPAXI@Z
// FUNCTION: 0x40e560 ?SetText@CGfxWinBase@@UAEXPBD@Z
// FUNCTION: 0x432230 ?ClearDirty@CGfxWinBase@@UAE_NXZ
// FUNCTION: 0x40e570 ?Invalidate@CGfxWinBase@@UAEXXZ
// FUNCTION: 0x40e580 ?SetFlag30@CGfxWinBase@@UAEX_N@Z
// FUNCTION: 0x40e590 ?SetFlag31@CGfxWinBase@@UAEX_N@Z
// FUNCTION: 0x40e5a0 ?SetCapsLock@CGfxWinBase@@UAEX_N@Z
// FUNCTION: 0x40e5b0 ?OnChildHidden@CGfxWinBase@@UAEXPAV1@@Z
// FUNCTION: 0x40e5c0 ?SetVisible@CGfxWinBase@@UAEX_N@Z
