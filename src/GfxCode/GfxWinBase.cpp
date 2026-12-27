#line 2 "D:\\dv\\aoa\\src\\GfxCode\\GfxWinBase.cpp"
// GfxCode window base class (original: D:\dv\aoa\src\GfxCode\GfxWinBase.cpp).
#include "Str.hpp"
#include "WinTypes.hpp"
#include "WinMgr.hpp"
#include "AoA_Gfx.hpp"
#include "Timer.hpp"
#include "Point.hpp"
#include "DataStream.hpp"
#include "GameWndMgr.hpp"
#include "AoAAssert.hpp"
#include "GfxWinBase.hpp"

extern CTimer* g_pcTime;            // 0x5e350c

// What Write puts in front of a window's data.
#define GFXWIN_STREAM_ID      0x5f371800
#define GFXWIN_STREAM_VERSION 1

// whether the cursor is over a window that shows (placeholder name)
static inline bool IsUnder(const CGfxWinBase* pcWin, CGameWndMgr* pcMouse)
{
    return pcWin->IsHit(pcMouse->GetX(), pcMouse->GetY());
}

// FUNCTION: AOA_2_8_0 0x4ee1d0
// ??0CGfxWinBase@@QAE@XZ
CGfxWinBase::CGfxWinBase()
{
    m_pcChildMgr = new CGfxWinMgr;
    m_pcGfxEngine = 0;
    m_pcSurface = NULL;
    m_dwUnke4 = 0;
    m_pcGfx = NULL;
    m_pcWinMgr = NULL;
    m_pcParent = NULL;
    m_pcListener = NULL;
    m_bFlag30 = false;
    m_bFlag31 = false;
    m_bFitting = false;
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

// FUNCTION: AOA_2_8_0 0x4ee300
// ??0CGfxWinBase@@QAE@ABVCStr@@@Z
CGfxWinBase::CGfxWinBase(const CStr& rcText)
{
    m_pcChildMgr = new CGfxWinMgr;
    m_pcGfxEngine = 0;
    m_pcSurface = NULL;
    m_dwUnke4 = 0;
    m_pcGfx = NULL;
    m_pcWinMgr = NULL;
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

// FUNCTION: AOA_2_8_0 0x4ee430
// ??1CGfxWinBase@@UAE@XZ
CGfxWinBase::~CGfxWinBase()
{
    if (!m_pcParent && m_pcSurface)
    {
        delete m_pcSurface;
        m_pcSurface = NULL;
    }
    Unfocus(false);
    if (m_pcWinMgr)
        m_pcWinMgr->Remove(this);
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
    m_pcWinMgr = NULL;
    m_pcListener = NULL;
}

// FUNCTION: AOA_2_8_0 0x4ee500
// ?SetSurface@CGfxWinBase@@UAEXK@Z
void CGfxWinBase::SetSurface(unsigned long dwSurface)
{
    if (m_pcGfx)
        m_pcGfx->SetSurface((CDxSurface*)dwSurface);
    m_pcChildMgr->SetSurface(dwSurface);
}

// FUNCTION: AOA_2_8_0 0x4ee530
// ?Init@CGfxWinBase@@UAEXXZ
void CGfxWinBase::Init()
{
    if (!m_pcParent && m_pcSurface)
    {
        delete m_pcSurface;
        m_pcSurface = NULL;
    }
    m_dwUnke4 = 0;
    m_bTakesMouse = true;
    m_bVisible = false;
    m_bFocused = false;
    m_bScrolled = false;
    m_bKeepInX = true;
    m_bKeepInY = true;
    m_bUnk4b5 = true;
    m_bUnk4b6 = false;
    m_bCanFocus = true;
    m_bDragX = true;
    m_bDragY = true;
    m_bSizeX = true;
    m_bSizeY = true;
    m_bRedrawOnFocus = true;
    m_bEditable = false;
    m_bFlag30 = false;
    m_bFlag31 = false;
    m_bCapsLock = GetKeyState(VK_CAPITAL) != 0;
    m_bPosDirty = true;
    m_bRedraw = true;
    memset(&m_sBorder, 0, sizeof(m_sBorder));
    m_sBorder.m_dwColor = 0xf0f000;
    m_sBorder.m_bOn = false;
    m_rcLimits.Set(0, 0, 0, 0);
    SetPoint((POINT&)m_iOffX, 0, 0);    // as one point; two members in the class, see operator= 0x4104c0
    ClearBackColor();
    m_dwBackColor = 0x131313;
    SetPadding(0, 0);
    m_rcWin.Set(0, 0, 0, 0);
    m_rcHit.Set(0, 0, 0, 0);
    m_rcFrame.Set(0, 0, 0, 0);
    m_rcClient.Set(0, 0, 0, 0);
    SetExtent(m_sMinSize, 0, 0);
    SetExtent(m_sScreen, 1024, 1024);
    SetAlign(0, 0);
    ClearChildren();
}

// FUNCTION: AOA_2_8_0 0x4ee6a0
// ?AddChild@CGfxWinBase@@QAEXPAV1@_N@Z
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
    pcGfxWin->CreateSurface();
    m_bChildDirty = true;
}

// FUNCTION: AOA_2_8_0 0x4ee730
// ?Draw@CGfxWinBase@@QAEXK@Z
void CGfxWinBase::Draw(unsigned long dwDest)
{
    Update(true);
    POINT pt;
    pt.x = m_rcHit.left + m_rcSrc.left;
    pt.y = m_rcSrc.top + m_rcHit.top;
    m_pcSurface->Blit((CDxSurface*)dwDest, &pt, (SRect*)&m_rcSrc);
}

#line 189
// FUNCTION: AOA_2_8_0 0x4ee790
// ?SetKeyMgr@CGfxWinBase@@UAE_NPAVCKeyMgr@@@Z
bool CGfxWinBase::SetKeyMgr(CKeyMgr* pcKeyMgr)
{
#line 216
    AOA_ASSERT(pcKeyMgr);
    return m_pcChildMgr->SetKeyMgr(pcKeyMgr);
}

// FUNCTION: AOA_2_8_0 0x4ee7d0
// ?Update@CGfxWinBase@@QAEX_N@Z
void CGfxWinBase::Update(bool bArg)
{
    if (m_bTimed && g_pcTime && g_pcTime->m_dwNow > m_dwTimeout + m_dwShownAt)
        Hide();
    UpdatePos();
    if (m_bVisible)
    {
        CreateSurface();
        if (m_pcSurface)
        {
            if (m_bRedraw)
            {
                m_bDirty = true;
                m_bChildDirty = true;
            }
            bool bRedraw = m_bRedraw;
            if (m_bRedraw && DrawBackground())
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

// FUNCTION: AOA_2_8_0 0x4ee870
// ?DrawBackground@CGfxWinBase@@UAE_NXZ
bool CGfxWinBase::DrawBackground()
{
    SRect rcFrame = m_rcFrame;
    SRect rcClient = m_rcClient;
    SRect rc;
    if (m_sBorder.m_bOn && m_bRedraw && m_sBorder.m_dwStyle == 0)
    {
        rc = rcFrame;
        if (m_sBorder.top)
        {
            rc.SetHeight(m_sBorder.top);
            m_pcSurface->BlendRect(&rc, m_sBorder.m_dwColor);
        }
        if (m_sBorder.bottom)
        {
            rc.SetHeight(m_sBorder.bottom);
            rc.Offset(0, rcFrame.bottom - m_sBorder.bottom - rcFrame.top + 1);
            m_pcSurface->BlendRect(&rc, m_sBorder.m_dwColor);
        }
        rc = rcFrame;
        if (m_sBorder.left)
        {
            rc.SetWidth(m_sBorder.left);
            m_pcSurface->BlendRect(&rc, m_sBorder.m_dwColor);
        }
        if (m_sBorder.right)
        {
            rc.Offset(rcFrame.right - m_sBorder.right - rcFrame.left + 1, 0);
            rc.SetWidth(m_sBorder.right);
            m_pcSurface->BlendRect(&rc, m_sBorder.m_dwColor);
        }
    }
    if (m_bFocused && m_bRedrawOnFocus && m_bCanFocus)
    {
        rc = rcFrame;
        rc.bottom = rc.top;
        m_pcSurface->BlendRect(&rc, ~m_sBorder.m_dwColor);
    }
    if (m_byBackAlpha)
        m_pcSurface->BlendRect(&rcClient, m_dwBackColor);
    else if (!m_pcParent)
        m_pcSurface->BlendRect(&rcClient, 0);
    return true;
}

// FUNCTION: AOA_2_8_0 0x4eea40
// ?MouseHit@CGfxWinBase@@UAEPAV1@PAVCGameWndMgr@@@Z
CGfxWinBase* CGfxWinBase::MouseHit(CGameWndMgr* pcMouse)
{
    if (!m_bVisible)
    {
        if (pcMouse->m_pcGrabWin == this)
            pcMouse->m_pcGrabWin = NULL;
        return NULL;
    }
    if (m_bPosDirty)
        UpdatePos();
    if (pcMouse->m_pcGrabWin != this && !IsUnder(this, pcMouse))
        return m_pcChildMgr->MouseHit(pcMouse);
    if (!pcMouse->IsHeld(MOUSE_HELD_DOUBLE) && !m_bCanFocus)
        return NULL;
    CGfxWinBase* pcHit = this;
    if (pcMouse->m_pcGrabWin != this)
    {
        bool bFocus = true;
        CGfxWinBase* pcChild = m_pcChildMgr->MouseHit(pcMouse);
        if (pcChild)
        {
            if (!pcChild->m_bTakesMouse)
                bFocus = false;
            else
                pcHit = pcChild;
        }
        if (m_bTakesMouse && bFocus && m_bVisible && pcMouse->m_sLeft.m_bPressed)
            Focus();
    }
    if (pcHit == this && (m_bDragX | m_bDragY) && pcMouse->IsHeld(MOUSE_HELD_LEFT))
    {
        pcMouse->SetGrabWin(this);
        MoveTo(pcMouse->GetMoveX(), pcMouse->GetMoveY(), false);
        if (m_bLimitX)
        {
            int iX = m_rcWin.left + m_iOffX;
            if (iX <= m_rcLimits.left || iX >= m_rcLimits.right)
                pcMouse->SetCenter(m_rcHit.left + m_iOffX, pcMouse->GetY());
        }
        if (m_bLimitY)
        {
            int iY = m_rcWin.top + m_iOffY;
            if (iY <= m_rcLimits.top || iY >= m_rcLimits.bottom)
                pcMouse->SetCenter(pcMouse->GetX(), m_rcHit.top + m_iOffY);
        }
    }
    else if (pcMouse->m_pcGrabWin == this)
        pcMouse->SetGrabWin(NULL);
    return pcHit;
}

// FUNCTION: AOA_2_8_0 0x4eebd0
// ?Contains@SRect@@QBE_NHH@Z
bool SRect::Contains(int iX, int iY) const
{
    if (iX < left)
        return false;
    if (iX > right)
        return false;
    if (iY < top)
        return false;
    bool b = iY <= bottom; return b;
}

// FUNCTION: AOA_2_8_0 0x4eec10
// ?SetFont@CGfxWinBase@@QAEXABVCStr@@HH@Z
void CGfxWinBase::SetFont(const CStr& rcName, int iSize, int iWeight)
{
    if (m_pcGfx)
    {
        delete m_pcGfx;
        m_pcGfx = NULL;
    }
    if (!rcName.IsEmpty())
    {
        m_pcGfx = new CGdiFont(rcName.Str(), iSize, iWeight);
        if (m_pcSurface)
            m_pcGfx->SetSurface(m_pcSurface);
        m_bDirty = true;
    }
}

// FUNCTION: AOA_2_8_0 0x4eece0
// ?GetFont@CGfxWinBase@@QAEPAVCGdiFont@@XZ
CGdiFont* CGfxWinBase::GetFont()
{
    if (!m_pcGfx)
    {
        if (m_pcParent)
        {
            CGdiFont* pcFont = m_pcParent->GetFont();
            m_pcGfx = new CGdiFont(pcFont->m_cName.Str(), pcFont->GetSize(), pcFont->GetWidth());
        }
        else
            m_pcGfx = new CGdiFont("Verdana", 9, 6);
    }
    if (!m_pcGfx->IsValid() && m_pcSurface)
    {
        m_pcGfx->SetSurface(m_pcSurface);
        m_pcGfx->GetHandle();
    }
    return m_pcGfx;
}

// FUNCTION: AOA_2_8_0 0x4eee20
// ?SetBorder@CGfxWinBase@@QAEXHHPBUSGfxColor@@@Z
void CGfxWinBase::SetBorder(int iX, int iY, const SGfxColor* psColor)
{
    if (psColor)
        m_sBorder.m_dwColor = psColor->GetARGB();
    m_sBorder.left = iX;
    m_sBorder.top = iY;
    m_sBorder.right = iX;
    m_sBorder.bottom = iY;
    m_sBorder.m_bOn = true;
    m_sBorder.m_dwStyle = 0;
    CalcClientRect();
    m_bRedraw = true;
    m_bPosDirty = true;
}

// FUNCTION: AOA_2_8_0 0x4eef60
// ?SetBorder@CGfxWinBase@@QAEXHHHHPBUSGfxColor@@@Z
void CGfxWinBase::SetBorder(int iLeft, int iTop, int iRight, int iBottom, const SGfxColor* psColor)
{
    if (psColor)
        m_sBorder.m_dwColor = psColor->GetARGB();
    m_sBorder.left = iLeft;
    m_sBorder.top = iTop;
    m_sBorder.right = iRight;
    m_sBorder.bottom = iBottom;
    m_sBorder.m_bOn = true;
    m_sBorder.m_dwStyle = 0;
    CalcClientRect();
    m_bRedraw = true;
    m_bPosDirty = true;
}

// FUNCTION: AOA_2_8_0 0x4ef0b0
// ?ClearBackColor@CGfxWinBase@@QAEXXZ
void CGfxWinBase::ClearBackColor()
{
    m_byBackAlpha = 0;
    m_bDirty = true;
    if (m_pcSurface && !m_pcParent)
        m_pcSurface->m_bOpaque = true;
}

// FUNCTION: AOA_2_8_0 0x4ef0e0
// ?SetBackColor@CGfxWinBase@@QAEXABUSGfxColor@@@Z
void CGfxWinBase::SetBackColor(const SGfxColor& rsColor)
{
    m_byBackAlpha = 0xff;
    m_dwBackColor = (rsColor.m_ucAlpha << 24) | (rsColor.m_ucRed << 16) |
                    (rsColor.m_ucGreen << 8) | rsColor.m_ucBlue;
    if (m_pcSurface && !m_pcParent)
        m_pcSurface->m_bOpaque = false;
    m_bDirty = true;
}

// FUNCTION: AOA_2_8_0 0x4ef130
// ?SetMinSize@CGfxWinBase@@QAEXHH@Z
void CGfxWinBase::SetMinSize(int iWidth, int iHeight)
{
    m_sMinSize = CSize(iWidth, iHeight);
    if (m_rcWin.IsSet())
    {
        int iW = m_rcWin.GetWidth();
        int iH = m_rcWin.GetHeight();
        if (iW < m_sMinSize.cx)
            iW = m_sMinSize.cx;
        if (iH < m_sMinSize.cy)
            iH = m_sMinSize.cy;
        SetSize(iW, iH, true);
    }
}

// FUNCTION: AOA_2_8_0 0x4ef1a0
// ?SetRect@CGfxWinBase@@UAEXPBUSRect@@@Z
void CGfxWinBase::SetRect(const SRect* prc)
{
    SetScreenPos(prc->left, prc->top, true);
    SetSize(prc->right - prc->left + 1, prc->bottom - prc->top + 1, true);
}

// FUNCTION: AOA_2_8_0 0x4ef1e0
// ?SetScreenPos@CGfxWinBase@@UAEXHH_N@Z
void CGfxWinBase::SetScreenPos(int iX, int iY, bool bRedraw)
{
    POINT pt;
    pt.x = iX - m_rcWin.left - m_iOffX;
    pt.y = iY - m_rcWin.top - m_iOffY;
    MoveTo(pt.x, pt.y, bRedraw);
}

// FUNCTION: AOA_2_8_0 0x4ef220
// ?MoveTo@CGfxWinBase@@UAE_NHH_N@Z
bool CGfxWinBase::MoveTo(int iX, int iY, bool bRedraw)
{
    bRedraw |= m_bFitting;
    if (!m_bDragX && !m_bDragY && !bRedraw)
        return false;
    iX = m_bDragX || bRedraw ? iX : 0;
    iY = m_bDragY || bRedraw ? iY : 0;
    if (m_bLimitX)
    {
        int iPos = m_rcWin.left + m_iOffX;
        if (iPos + iX > m_rcLimits.right)
            iX = m_rcLimits.right - m_iOffX - m_rcWin.left;
        else if (iPos + iX < m_rcLimits.left)
            iX = m_rcLimits.left - m_iOffX - m_rcWin.left;
    }
    if (m_bLimitY)
    {
        int iPos = m_rcWin.top + m_iOffY;
        if (iPos + iY > m_rcLimits.bottom)
            iY = m_rcLimits.bottom - m_iOffY - m_rcWin.top;
        else if (iPos + iY < m_rcLimits.top)
            iY = m_rcLimits.top - m_iOffY - m_rcWin.top;
    }
    if (!iX && !iY)
        return false;
    m_rcHit.Offset(iX, iY);
    m_rcWin.Offset(iX, iY);
    if (m_pcParent)
    {
        m_rcClient.Offset(iX, iY);
        m_rcFrame.Offset(iX, iY);
        m_pcParent->Invalidate();
    }
    if (m_pcListener && (iX || iY) && (m_bDragX || m_bDragY) && !bRedraw)
        m_pcListener->OnChildMoved(this, iX, iY);
    m_bPosDirty = true;
    return true;
}

// FUNCTION: AOA_2_8_0 0x4ef400
// ?SetSize@CGfxWinBase@@UAE_NHH_N@Z
bool CGfxWinBase::SetSize(int iWidth, int iHeight, bool bRedraw)
{
    if ((DWORD)iWidth < (DWORD)m_sMinSize.cx)
    {
        iWidth = m_sMinSize.cx;
        bRedraw = true;
    }
    if ((DWORD)iHeight < (DWORD)m_sMinSize.cy)
    {
        iHeight = m_sMinSize.cy;
        bRedraw = true;
    }
    if ((DWORD)iWidth > (DWORD)m_sScreen.cx)
    {
        iWidth = m_sScreen.cx;
        bRedraw = true;
    }
    if ((DWORD)iHeight > (DWORD)m_sScreen.cy)
    {
        iHeight = m_sScreen.cy;
        bRedraw = true;
    }
    if (!(m_bFitting | bRedraw))
    {
        if (!m_bSizeX && !m_bSizeY)
            return false;
        if (!m_bSizeX)
            iWidth = m_rcWin.GetWidth();
        if (!m_bSizeY)
            iHeight = m_rcWin.GetHeight();
    }
    if (iWidth == m_rcWin.GetWidth() && iHeight == m_rcWin.GetHeight())
        return true;
    m_rcWin.SetSize(iWidth, iHeight);
    m_rcHit.SetSize(iWidth, iHeight);
    m_rcFrame.SetSize(iWidth, iHeight);
    CalcClientRect();
    if (m_pcParent)
        m_pcParent->Invalidate();
    m_bPosDirty = true;
    m_bRedraw = true;
    return true;
}

// FUNCTION: AOA_2_8_0 0x4ef610
// ?SetPadding@CGfxWinBase@@QAEXHH@Z
void CGfxWinBase::SetPadding(int iX, int iY)
{
    m_rcPad.left = m_rcPad.right = iX;
    m_rcPad.top = m_rcPad.bottom = iY;
    CalcClientRect();
    m_bDirty = true;
}

// FUNCTION: AOA_2_8_0 0x4ef720
// ?SetAlign@CGfxWinBase@@QAEXHH@Z
void CGfxWinBase::SetAlign(int iA, int iB)
{
    m_sAlign.cx = iA;
    m_sAlign.cy = iB;
}

// Folded with 0x53b940.
void CGfxWinBase::OnChildMoved(CGfxWinBase* pcChild, int, int)
{
}

// FUNCTION: AOA_2_8_0 0x4ef740
// ?HitTest@CGfxWinBase@@QAE_NHH@Z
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

// FUNCTION: AOA_2_8_0 0x4ef790
// ?SetTimed@CGfxWinBase@@QAEX_NH@Z
void CGfxWinBase::SetTimed(bool bTimed, int iTimeout)
{
    m_bTimed = bTimed;
    if (iTimeout >= 0)
        m_dwTimeout = iTimeout;
}

// FUNCTION: AOA_2_8_0 0x4ef7b0
// ?SaveState@CGfxWinBase@@QAEXXZ
void CGfxWinBase::SaveState()
{
    m_sSaved.m_rcWin = m_rcWin;
    m_sSaved.m_rcHit = m_rcHit;
    m_sSaved.m_bVisible = m_bVisible;
}

// FUNCTION: AOA_2_8_0 0x4ef810
// ?Hide@CGfxWinBase@@UAEXXZ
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

// FUNCTION: AOA_2_8_0 0x4ef860
// ?Show@CGfxWinBase@@UAEXXZ
void CGfxWinBase::Show()
{
    if (!m_bVisible)
    {
        m_bDirty = true;
        m_bVisible = true;
    }
    if (g_pcTime)
        m_dwShownAt = g_pcTime->m_dwNow;
}

// FUNCTION: AOA_2_8_0 0x4ef880
// ?Focus@CGfxWinBase@@UAEXXZ
void CGfxWinBase::Focus()
{
    if (!m_bFocused && m_bCanFocus)
    {
        if (!m_bVisible)
            Show();
        m_bFocused = true;
        if (g_pcTime)
            m_dwFocusAt = g_pcTime->m_dwNow;
        if (m_bRedrawOnFocus)
            m_bRedraw = true;
        if (m_pcWinMgr)
        {
            CGfxWinBase* pcOld = m_pcWinMgr->m_pcFocus;
            if (pcOld && pcOld != this)
                pcOld->Unfocus(false);
            m_pcWinMgr->m_pcFocus = this;
        }
        if (m_pcWinMgr)
            m_pcWinMgr->BringToFront(this);
        if (m_pcListener)
            m_pcListener->OnChildFocus(this, m_bFocused);
    }
}

// FUNCTION: AOA_2_8_0 0x4ef910
// ?Unfocus@CGfxWinBase@@UAEX_N@Z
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
        if (m_pcWinMgr)
            m_pcWinMgr->m_pcFocus = NULL;
        if (g_pcTime)
            m_dwBlurAt = g_pcTime->m_dwNow;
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

// FUNCTION: AOA_2_8_0 0x4ef9a0
// ?ToggleVisible@CGfxWinBase@@UAEXXZ
void CGfxWinBase::ToggleVisible()
{
    if (m_bVisible)
        Hide();
    else
        Show();
}

// FUNCTION: AOA_2_8_0 0x4ef9b0
// ?ToggleFocus@CGfxWinBase@@UAEXXZ
void CGfxWinBase::ToggleFocus()
{
    if (m_bFocused)
        Unfocus(false);
    else
        Focus();
}

// FUNCTION: AOA_2_8_0 0x4ef9d0
// ?ScrollUp@CGfxWinBase@@UAEXXZ
void CGfxWinBase::ScrollUp()
{
    if (m_pcChildMgr && m_pcChildMgr->m_pcFocus)
        m_pcChildMgr->m_pcFocus->ScrollUp();
}

// FUNCTION: AOA_2_8_0 0x4ef9f0
// ?ScrollDown@CGfxWinBase@@UAEXXZ
void CGfxWinBase::ScrollDown()
{
    if (m_pcChildMgr && m_pcChildMgr->m_pcFocus)
        m_pcChildMgr->m_pcFocus->ScrollDown();
}

// FUNCTION: AOA_2_8_0 0x4efa10
// ?ScrollToTop@CGfxWinBase@@UAEXXZ
void CGfxWinBase::ScrollToTop()
{
    if (m_pcChildMgr && m_pcChildMgr->m_pcFocus)
        m_pcChildMgr->m_pcFocus->ScrollToTop();
}

// FUNCTION: AOA_2_8_0 0x4efa30
// ?ScrollToEnd@CGfxWinBase@@UAEXXZ
void CGfxWinBase::ScrollToEnd()
{
    if (m_pcChildMgr && m_pcChildMgr->m_pcFocus)
        m_pcChildMgr->m_pcFocus->ScrollToEnd();
}

// FUNCTION: AOA_2_8_0 0x4efa50
// ?BringToFront@CGfxWinBase@@QAEXXZ
void CGfxWinBase::BringToFront()
{
    if (m_pcWinMgr)
        m_pcWinMgr->BringToFront(this);
}

// FUNCTION: AOA_2_8_0 0x4efa70
// ?SendToBack@CGfxWinBase@@QAEXXZ
void CGfxWinBase::SendToBack()
{
    if (m_pcWinMgr)
        m_pcWinMgr->SendToBack(this);
}

#line 741
// FUNCTION: AOA_2_8_0 0x4efa90
// ?SetGfxEngine@CGfxWinBase@@UAEXPAX@Z
void CGfxWinBase::SetGfxEngine(void* pcGfxEngine)
{
#line 977
    AOA_ASSERT(pcGfxEngine);
    m_pcGfxEngine = pcGfxEngine;
    CDx7Api* pcApi = (CDx7Api*)pcGfxEngine;
    SetExtent(m_sScreen, pcApi->m_uWidth, pcApi->m_uHeight);
    if (m_rcWin.IsSet())
    {
        int iWidth = m_rcWin.GetWidth();
        int iHeight = m_rcWin.GetHeight();
        if (iWidth > m_sScreen.cx)
            iWidth = m_sScreen.cx;
        if (iHeight > m_sScreen.cy)
            iHeight = m_sScreen.cy;
        SetSize(iWidth, iHeight, true);
    }
    m_pcChildMgr->SetGfxEngine(pcGfxEngine);
    m_bDirty = true;
}

// FUNCTION: AOA_2_8_0 0x4efb50
// ?CreateSurface@CGfxWinBase@@QAEXXZ
void CGfxWinBase::CreateSurface()
{
    if (!m_pcSurface)
    {
        m_bPosDirty = true;
        m_bRedraw = true;
        m_bDirty = true;
        if (m_pcParent)
        {
            if (!m_pcListener)
                m_pcListener = m_pcParent;
            m_pcSurface = m_pcParent->m_pcSurface;
            m_dwUnke4 = m_pcParent->m_dwUnke4;
            UpdatePos();
            if (m_pcSurface)
                SetSurface((unsigned long)m_pcSurface);
        }
        else
            m_pcSurface = (CGfxWinSurface*)new CDxSurface;
    }
    if (!m_pcParent && m_rcWin.IsSet() && m_pcSurface)
    {
        if (m_rcWin.GetWidth() > (int)m_pcSurface->m_dwSurfWidth || m_rcWin.GetHeight() > (int)m_pcSurface->m_dwSurfHeight)
            m_pcSurface->Free();
        if (!m_pcSurface->m_bLocked)
        {
            m_pcSurface->m_cName.Set("GfxWinBaseSurface");
            m_pcSurface->SetPlain(m_rcWin.GetWidth(), m_rcWin.GetHeight(), 0, false);
            m_pcSurface->Allocate(1, true, false);
            m_pcSurface->SetTransparencyColor(0, 0, 0);
            m_pcSurface->m_bOpaque = m_byBackAlpha == 0;
            UpdatePos();
            m_pcSurface->BlendRect(NULL, 0);
            SetSurface((unsigned long)m_pcSurface);
        }
        if (!m_pcSurface->m_bLocked)
        {
            g_cLog.Printf("ERROR [GfxWin:%s]: Unable to create render surface.", m_cText.Str());
            m_pcSurface->Free();
            if (m_pcSurface)
            {
                delete m_pcSurface;
                m_pcSurface = NULL;
            }
        }
    }
}

// FUNCTION: AOA_2_8_0 0x4efd90
// ?UpdatePos@CGfxWinBase@@QAEXXZ
void CGfxWinBase::UpdatePos()
{
    if (!m_pcSurface)
        return;
    if (m_pcParent)
    {
        m_rcHit.SetPos(m_pcParent->m_rcHit.left + m_pcParent->m_rcPad.left + m_pcParent->m_sBorder.left + m_rcWin.left,
                       m_pcParent->m_rcHit.top + m_pcParent->m_rcPad.top + m_pcParent->m_sBorder.top + m_rcWin.top);
        m_rcFrame.SetPos(m_pcParent->m_rcClient.left + m_rcWin.left, m_pcParent->m_rcClient.top + m_rcWin.top);
        CalcClientRect();
    }
    if (!m_bPosDirty)
        return;
    m_bPosDirty = false;
    if (!m_pcParent)
    {
        SRect rcScreen;
        rcScreen = ((CDx7Api*)m_pcGfxEngine)->m_rcClip;
        m_bFitting = true;
        if (m_rcHit.GetWidth() > rcScreen.GetWidth())
        {
            SetScreenPos(rcScreen.left, m_rcHit.top, false);
            SetSize(rcScreen.GetWidth(), m_rcWin.GetHeight(), false);
        }
        m_rcSrc = m_rcFrame;
        if (m_rcHit.right < rcScreen.left)
            MoveTo(rcScreen.left - m_rcHit.right + 5, 0, false);
        if (m_rcHit.left > rcScreen.right)
            MoveTo(rcScreen.right - m_rcHit.left - 5, 0, false);
        if (m_rcHit.left < rcScreen.left)
            m_rcSrc.left += rcScreen.left - m_rcHit.left;
        if (m_rcHit.right > rcScreen.right)
            m_rcSrc.right += rcScreen.right - m_rcHit.right;
        if ((m_rcHit.bottom - m_rcHit.top + 1) > (rcScreen.bottom - rcScreen.top + 1))
        {
            SetScreenPos(m_rcHit.left, rcScreen.top, false);
            SetSize(m_rcWin.GetWidth(), rcScreen.GetHeight(), false);
        }
        if (m_rcHit.bottom < rcScreen.top)
            MoveTo(0, rcScreen.top - m_rcHit.bottom + 5, false);
        if (m_rcHit.top > rcScreen.bottom)
            MoveTo(0, rcScreen.bottom - m_rcHit.top - 5, false);
        if (m_rcHit.top < rcScreen.top)
            m_rcSrc.top += rcScreen.top - m_rcHit.top;
        if (m_rcHit.bottom > rcScreen.bottom)
            m_rcSrc.bottom += rcScreen.bottom - m_rcHit.bottom;
    }
    else
    {
        m_bFitting = true;
        if (m_bKeepInX)
        {
            SRect rcParent;
            rcParent = m_pcParent->m_rcClient;
            if (m_rcFrame.GetWidth() > rcParent.GetWidth())
            {
                SetScreenPos(rcParent.left, m_rcFrame.top, false);
                SetSize(rcParent.GetWidth(), m_rcWin.GetHeight(), false);
            }
            if (m_rcFrame.left < rcParent.left)
                MoveTo(rcParent.left - m_rcFrame.left, 0, false);
            if (m_rcFrame.right > rcParent.right)
                MoveTo(rcParent.right - m_rcFrame.right, 0, false);
        }
        if (m_bKeepInY)
        {
            SRect rcParent;
            rcParent = m_pcParent->m_rcClient;
            if (m_rcFrame.GetHeight() > rcParent.GetHeight())
            {
                SetScreenPos(m_rcFrame.left, rcParent.top, false);
                SetSize(m_rcWin.GetWidth(), rcParent.GetHeight(), false);
            }
            if (m_rcFrame.top < rcParent.top)
                MoveTo(0, rcParent.top - m_rcFrame.top, false);
            if (m_rcFrame.bottom > rcParent.bottom)
                MoveTo(0, rcParent.bottom - m_rcFrame.bottom, false);
        }
    }
    m_bFitting = false;
}

// FUNCTION: AOA_2_8_0 0x4f02b0
// ?CalcClientRect@CGfxWinBase@@QAEXXZ
void CGfxWinBase::CalcClientRect()
{
    m_rcClient = m_rcFrame;
    if (m_sBorder.m_bOn)
    {
        m_rcClient.left += m_sBorder.left;
        m_rcClient.top += m_sBorder.top;
        m_rcClient.right -= m_sBorder.right;
        m_rcClient.bottom -= m_sBorder.bottom;
    }
    m_rcClient.left += m_rcPad.left;
    m_rcClient.top += m_rcPad.top;
    m_rcClient.right -= m_rcPad.right;
    m_rcClient.bottom -= m_rcPad.bottom;
}

// FUNCTION: AOA_2_8_0 0x4f0390
// ?ClearChildren@CGfxWinBase@@QAEXXZ
void CGfxWinBase::ClearChildren()
{
    m_pcChildMgr->RemoveAll();
}

// FUNCTION: AOA_2_8_0 0x4f03a0
// ?SetLimitsX@CGfxWinBase@@QAEXHH@Z
void CGfxWinBase::SetLimitsX(int iMin, int iMax)
{
    m_rcLimits.left = iMin;
    m_rcLimits.right = iMax;
    m_bLimitX = 1;
}

// FUNCTION: AOA_2_8_0 0x4f03c0
// ?SetLimitsY@CGfxWinBase@@QAEXHH@Z
void CGfxWinBase::SetLimitsY(int iMin, int iMax)
{
    m_rcLimits.top = iMin;
    m_rcLimits.bottom = iMax;
    m_bLimitY = 1;
}

// FUNCTION: AOA_2_8_0 0x4f03e0
// ?SetOffset@CGfxWinBase@@QAEXHH@Z
void CGfxWinBase::SetOffset(int iX, int iY)
{
    m_iOffX = iX;
    m_iOffY = iY;
}

// FUNCTION: AOA_2_8_0 0x4f0400
// ?Write@CGfxWinBase@@UAEXAAVCDataStream@@@Z
void CGfxWinBase::Write(CDataStream& rcStream)
{
    rcStream.Write((uint32)GFXWIN_STREAM_ID);
    rcStream.Write((uint32)GFXWIN_STREAM_VERSION);
    uint32 uBlock = rcStream.BeginBlock();
    rcStream.Write(m_rcHit);
    rcStream.Write((uint32)m_bVisible);
    rcStream.EndBlock(uBlock);
}

// Skips the data of another version, returns its size with the size field (placeholder name).
// CDataStream::SkipBlock is too short here: the exe calls the last Read below.
static inline uint32 SkipData(CDataStream& rcStream)
{
    uint32 uSize;
    rcStream.Read(uSize);
    long lSize = (long)uSize;
    rcStream.Skip(lSize);
    uint32 uSkipped = uSize + sizeof(uSize);
    return uSkipped;
}

// FUNCTION: AOA_2_8_0 0x4f06d0
// ?Read@CGfxWinBase@@UAE_NAAVCDataStream@@@Z
bool CGfxWinBase::Read(CDataStream& rcStream)
{
    uint32 uId, uVersion, uSize;
    rcStream.Read(uId);
    if (uId != GFXWIN_STREAM_ID)
    {
        rcStream.Rewind(sizeof(uId));
        return false;
    }
    rcStream.Read(uVersion);
    if (uVersion != GFXWIN_STREAM_VERSION)
    {
        SkipData(rcStream);
        return false;
    }
    rcStream.Read(uSize);
    SRect rcWin;
    rcStream.Read(rcWin);
    SetRect(&rcWin);
    uint32 uShown;
    rcStream.Read(uShown);
    SetVisible(uShown != 0);
    return true;
}

// Folded with CSysPowerBar's (0x432230) in the exe.
bool CGfxWinBase::ClearDirty()
{
    if (m_bDirty)
        m_bDirty = false;
    return true;
}

// Inline virtuals from the header; the linker kept other objs' copies.
// SYNTHETIC: AOA_2_8_0 0x4ee2e0
// ??_GCGfxWinBase@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x40e560
// ?SetText@CGfxWinBase@@UAEXPBD@Z
// FUNCTION: AOA_2_8_0 0x40e570
// ?Invalidate@CGfxWinBase@@UAEXXZ
// FUNCTION: AOA_2_8_0 0x40e580
// ?SetFlag30@CGfxWinBase@@UAEX_N@Z
// FUNCTION: AOA_2_8_0 0x40e590
// ?SetFlag31@CGfxWinBase@@UAEX_N@Z
// FUNCTION: AOA_2_8_0 0x40e5a0
// ?SetCapsLock@CGfxWinBase@@UAEX_N@Z
// FUNCTION: AOA_2_8_0 0x40e5b0
// ?OnChildHidden@CGfxWinBase@@UAEXPAV1@@Z
// FUNCTION: AOA_2_8_0 0x40e5c0
// ?SetVisible@CGfxWinBase@@UAEX_N@Z
