#line 2 "D:\\dv\\aoa\\src\\GfxCode\\GfxWinBtn.cpp"
// FLAGS: /MD /W3 /GX /O2 /Ob2 /DWIN32 /DNDEBUG /D_WINDOWS /D_AFXDLL /D_MBCS
// Push button window (original: D:\dv\aoa\src\GfxCode\GfxWinBtn.cpp).
#include "Str.hpp"
#include "WinTypes.hpp"
#include "LogFile.hpp"
#include "Timer.hpp"
#include "AoAAssert.hpp"
#include "GameWndMgr.hpp"
#include "GfxWinBtn.hpp"

extern CTimer* g_pcTime;            // 0x5e350c

// The implicit destructor; the linker kept an earlier obj's copy.
// FUNCTION: AOA_2_8_0 0x4103a0
// ??1CGfxWinBtn@@UAE@XZ

// FUNCTION: AOA_2_8_0 0x4f0970
// ??0CGfxWinBtn@@QAE@XZ
CGfxWinBtn::CGfxWinBtn()
{
    Init();
}

// FUNCTION: AOA_2_8_0 0x4f0a20
// ??0CGfxWinBtn@@QAE@ABVCStr@@@Z
CGfxWinBtn::CGfxWinBtn(const CStr& rcText)
{
    Init();
    SetText(rcText.Str());
}

// FUNCTION: AOA_2_8_0 0x4f0af0
// ?Init@CGfxWinBtn@@UAEXXZ
void CGfxWinBtn::Init()
{
    m_bDragX = 0;
    m_bDragY = 0;
    SetUnk5(false, false);
    m_bRedrawOnFocus = 1;
    m_bEditable = 0;
    m_bUnk4b5 = 1;
    m_bUnk4b6 = 0;
    m_bCanFocus = 1;
    m_pcDrawNotify = NULL;
    m_iState = BTN_STATE_NONE;
    m_bUnk6b3 = 0;
    m_bDown = 0;
    m_bHover = 0;
    m_bRepeat = 0;
    m_bReleaseOff = 0;
    m_bToggle = 0;
    m_bHasHover = 0;
    m_bOff = 0;
    m_dwRepeatAt = 0;
    m_dwRepeatDelay = 120;
    m_cImages.SetSize(BTN_STATE_NONE);
    m_cImages.Fill(0);
    m_cSrcRects.SetSize(BTN_STATE_NONE);
    m_cSrcRects.Fill(0);
}

// FUNCTION: AOA_2_8_0 0x4f0bc0
// ?Unknown4@CGfxWinBtn@@UAE_NXZ
inline bool CGfxWinBtn::Unknown4()
{
    return true;
}

// FUNCTION: AOA_2_8_0 0x4f0bd0
// ?ClearDirty@CGfxWinBtn@@UAE_NXZ
bool CGfxWinBtn::ClearDirty()
{
    if (m_bDirty)
    {
        if (m_bCanFocus)
        {
            if (m_bDown)
                DrawDown();
            else
            {
                DrawUp();
                if ((m_bToggle | !m_bDown) && m_bHover && m_bHasHover)
                    DrawHover();
            }
        }
        else if (m_bOff)
            DrawOff();
        else
            DrawUp();
        m_bDirty = false;
    }
    return false;
}

// FUNCTION: AOA_2_8_0 0x4f0c70
// ?DrawImage@CGfxWinBtn@@QAEXPAVCGfxWinPart@@USRect@@@Z
void CGfxWinBtn::DrawImage(CGfxWinPart* pcImage, SRect rcSrc)
{
    if (pcImage)
    {
        if (m_rcClient.GetWidth() < rcSrc.GetWidth())
        {
            rcSrc.right = rcSrc.left + m_rcClient.GetWidth() - 1;
        }
        if (m_rcClient.GetHeight() < rcSrc.GetHeight())
        {
            rcSrc.right = rcSrc.left + m_rcClient.GetHeight() - 1;
        }
        POINT pt;
        pt.x = m_rcClient.left;
        pt.y = m_rcClient.top;
        pcImage->Blit(m_pcSurface, &pt, (SRect*)&rcSrc);
    }
}

// FUNCTION: AOA_2_8_0 0x4f0d20
// ?DrawDown@CGfxWinBtn@@UAEXXZ
void CGfxWinBtn::DrawDown()
{
    if (m_iState != BTN_STATE_DOWN || m_bRedraw)
    {
        if (m_cImages.m_pacList[BTN_STATE_DOWN])
            DrawImage(m_cImages.m_pacList[BTN_STATE_DOWN], m_cSrcRects.m_pacList[BTN_STATE_DOWN]);
        if (m_pcDrawNotify)
            m_pcDrawNotify->OnDrawState0(m_dwTag, m_pcSurface, (RECT*)&m_rcClient);
        m_iState = BTN_STATE_DOWN;
    }
}

// FUNCTION: AOA_2_8_0 0x4f0da0
// ?DrawUp@CGfxWinBtn@@UAEXXZ
void CGfxWinBtn::DrawUp()
{
    if (m_iState != BTN_STATE_UP || m_bRedraw)
    {
        if (m_cImages.m_pacList[BTN_STATE_UP])
            DrawImage(m_cImages.m_pacList[BTN_STATE_UP], m_cSrcRects.m_pacList[BTN_STATE_UP]);
        if (m_pcDrawNotify)
            m_pcDrawNotify->OnDrawState1(m_dwTag, m_pcSurface, (RECT*)&m_rcClient);
        m_iState = BTN_STATE_UP;
    }
}

// FUNCTION: AOA_2_8_0 0x4f0e20
// ?DrawHover@CGfxWinBtn@@UAEXXZ
void CGfxWinBtn::DrawHover()
{
    if (m_iState != BTN_STATE_HOVER || m_bRedraw)
    {
        if (m_cImages.m_pacList[BTN_STATE_HOVER])
            DrawImage(m_cImages.m_pacList[BTN_STATE_HOVER], m_cSrcRects.m_pacList[BTN_STATE_HOVER]);
        if (m_pcDrawNotify)
            m_pcDrawNotify->OnDrawState2(m_dwTag, m_pcSurface, (RECT*)&m_rcClient);
        m_iState = BTN_STATE_HOVER;
    }
}

// FUNCTION: AOA_2_8_0 0x4f0ea0
// ?DrawOff@CGfxWinBtn@@UAEXXZ
void CGfxWinBtn::DrawOff()
{
    if (m_iState != BTN_STATE_OFF || m_bRedraw)
    {
        if (m_cImages.m_pacList[BTN_STATE_OFF])
            DrawImage(m_cImages.m_pacList[BTN_STATE_OFF], m_cSrcRects.m_pacList[BTN_STATE_OFF]);
        if (m_pcDrawNotify)
            m_pcDrawNotify->OnDrawState3(m_dwTag, m_pcSurface, (RECT*)&m_rcClient);
        m_iState = BTN_STATE_OFF;
    }
}

// FUNCTION: AOA_2_8_0 0x4f0f20
// ?OnPress@CGfxWinBtn@@UAEXXZ
void CGfxWinBtn::OnPress()
{
    if (m_pcListener)
        m_pcListener->Unknown19(this);
    if (m_cListeners.m_uCount)
        for (unsigned int i = 0; i < m_cListeners.m_uCount; i++)
            m_cListeners.m_pacList[i]->OnPress(m_dwTag);
}

// FUNCTION: AOA_2_8_0 0x4f0f70
// ?OnRelease@CGfxWinBtn@@UAEXXZ
void CGfxWinBtn::OnRelease()
{
    if (m_pcListener)
        m_pcListener->Unknown19(this);
    if (m_cListeners.m_uCount)
        for (unsigned int i = 0; i < m_cListeners.m_uCount; i++)
            m_cListeners.m_pacList[i]->OnRelease(m_dwTag);
}

// FUNCTION: AOA_2_8_0 0x4f0fc0
// ?OnEnter@CGfxWinBtn@@UAEXXZ
void CGfxWinBtn::OnEnter()
{
    if (m_cListeners.m_uCount)
        for (unsigned int i = 0; i < m_cListeners.m_uCount; i++)
            m_cListeners.m_pacList[i]->OnEnter(m_dwTag);
}

// FUNCTION: AOA_2_8_0 0x4f1000
// ?OnLeave@CGfxWinBtn@@UAEXXZ
void CGfxWinBtn::OnLeave()
{
    if (m_cListeners.m_uCount)
        for (unsigned int i = 0; i < m_cListeners.m_uCount; i++)
            m_cListeners.m_pacList[i]->OnLeave(m_dwTag);
}

// FUNCTION: AOA_2_8_0 0x4f1040
// ?Unknown6@CGfxWinBtn@@UAEPAVCGfxWinBase@@PAVCGameWndMgr@@@Z
CGfxWinBase* CGfxWinBtn::Unknown6(CGameWndMgr* pcMouse)
{
    if (CGfxWinBase::Unknown6(pcMouse) == NULL)
    {
        if (!HitTest(pcMouse->GetX(), pcMouse->GetY()))
        {
            if (m_bDown && !m_bToggle)
            {
                m_bDirty = true;
                m_bDown = false;
            }
            if (m_bHover)
            {
                m_bHover = false;
                OnLeave();
                m_bDirty = true;
            }
        }
    }
    else
    {
        if (m_bRedrawOnFocus && !m_bHover && pcMouse->m_sButtons.m_bLeft != 1)
        {
            m_bHover = true;
            OnEnter();
            m_bDirty = true;
        }
        if (!m_bRepeat || pcMouse->m_sButtons.m_bLeft != 1 || pcMouse->m_sLeft.m_bPressed)
            m_dwRepeatAt = 0;
        bool bPress;
        if (m_bToggle)
            bPress = pcMouse->m_sLeft.m_bPressed;
        else
            bPress = pcMouse->m_sButtons.m_bLeft == 1;
        if ((!m_bDown || m_bRepeat) && bPress &&
            (!m_bRepeat || m_dwRepeatAt <= g_pcTime->m_dwNow))
        {
            m_bHover = false;
            m_dwRepeatAt = m_dwRepeatDelay + g_pcTime->m_dwNow;
            m_bDown = true;
            m_bDirty = true;
            OnPress();
            return this;
        }
        if (m_bToggle)
        {
            if (m_bDown && pcMouse->m_sLeft.m_bPressed)
            {
                m_bDown = false;
                m_bDirty = true;
                OnRelease();
                return this;
            }
        }
        else if (m_bDown && (pcMouse->m_sButtons.m_bLeft != 1 || m_bReleaseOff))
        {
            m_bDown = false;
            m_bDirty = true;
            OnRelease();
            return this;
        }
    }
    return NULL;
}

// FUNCTION: AOA_2_8_0 0x4f1200
// ?Press@CGfxWinBtn@@QAEXXZ
void CGfxWinBtn::Press()
{
    if (!m_bDown)
    {
        m_bDirty = true;
        m_bDown = true;
        OnPress();
    }
}

// FUNCTION: AOA_2_8_0 0x4f1220
// ?Release@CGfxWinBtn@@QAEXXZ
void CGfxWinBtn::Release()
{
    if (m_bDown)
    {
        m_bDirty = true;
        m_bDown = false;
        OnRelease();
    }
}

// FUNCTION: AOA_2_8_0 0x4f1240
// ?AddListener@CGfxWinBtn@@QAEXPAVIGfxBtnListener@@PAVIGfxBtnDrawNotify@@@Z
void CGfxWinBtn::AddListener(IGfxBtnListener* pcListener, IGfxBtnDrawNotify* pcDrawNotify)
{
    if (pcListener)
    {
        bool bFound = false;
        for (unsigned int i = 0; i < m_cListeners.GetCount(); i++)
            if (m_cListeners[i] == pcListener)
                bFound = true;
        if (!bFound)
            m_cListeners.Add(1, &pcListener);
    }
    if (pcDrawNotify)
    {
#line 378
        AOA_ASSERT(m_pcDrawNotify == NULL);
        m_pcDrawNotify = pcDrawNotify;
    }
}

// FUNCTION: AOA_2_8_0 0x4f13c0
// ?RemoveListener@CGfxWinBtn@@QAEXPAVIGfxBtnListener@@PAVIGfxBtnDrawNotify@@@Z
void CGfxWinBtn::RemoveListener(IGfxBtnListener* pcListener, IGfxBtnDrawNotify* pcDrawNotify)
{
    if (pcListener)
    {
        bool bMatch = false;
        for (unsigned int i = 0; i < m_cListeners.m_uCount; i++)
        {
            if (m_cListeners.m_pacList[i] == pcListener)
            {
                bMatch = true;
                m_cListeners.Remove(i, i);
            }
        }
#line 395
        AOA_ASSERT(bMatch);
    }
    if (pcDrawNotify)
    {
#line 400
        AOA_ASSERT(m_pcDrawNotify == pcDrawNotify);
        m_pcDrawNotify = NULL;
    }
}

// FUNCTION: AOA_2_8_0 0x4f1530
// ?SetDownImage@CGfxWinBtn@@QAEXPAVCGfxWinPart@@PBUSRect@@@Z
void CGfxWinBtn::SetDownImage(CGfxWinPart* pcImage, const SRect* prcSrc)
{
    m_cImages.m_pacList[BTN_STATE_DOWN] = pcImage;
    m_cSrcRects.m_pacList[BTN_STATE_DOWN] = *prcSrc;
    m_bDirty = true;
}

// FUNCTION: AOA_2_8_0 0x4f1570
// ?SetUpImage@CGfxWinBtn@@QAEXPAVCGfxWinPart@@PBUSRect@@@Z
void CGfxWinBtn::SetUpImage(CGfxWinPart* pcImage, const SRect* prcSrc)
{
    m_cImages.m_pacList[BTN_STATE_UP] = pcImage;
    m_cSrcRects.m_pacList[BTN_STATE_UP] = *prcSrc;
    m_bDirty = true;
}

// FUNCTION: AOA_2_8_0 0x4f15b0
// ?SetHoverImage@CGfxWinBtn@@QAEXPAVCGfxWinPart@@PBUSRect@@@Z
void CGfxWinBtn::SetHoverImage(CGfxWinPart* pcImage, const SRect* prcSrc)
{
    m_cImages.m_pacList[BTN_STATE_HOVER] = pcImage;
    m_cSrcRects.m_pacList[BTN_STATE_HOVER] = *prcSrc;
    if (m_bHasHover != 1)
    {
        m_bHasHover = true;
        m_bDirty = true;
    }
    m_bDirty = true;
}

// Out-of-line copies of inline and template code that the linker kept
// from this obj (or from an earlier obj with the same code):
// TEMPLATE: AOA_2_8_0 0x485480
// ?Add@?$CVarArray@USRect@@@@QAEIIPBUSRect@@@Z
