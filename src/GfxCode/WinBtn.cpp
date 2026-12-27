// 2D button window, 0x512bc0 to 0x512ff0.
// (a file of its own: the exe calls functions of CGfxWin here that VC6 would expand if they stood in this file; the name is a placeholder)
#include "Str.hpp"
#include "WinTypes.hpp"
#include "WinMgr.hpp"
#include "GameWndMgr.hpp"
#include "AoAAssert.hpp"

// FUNCTION: AOA_2_8_0 0x512bc0
// ??0CWinBtn@@QAE@PBD@Z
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
    m_sTimes.m_dwUnk0 = 0;
    m_sTimes.m_dwUnk4 = 120;
    m_cBtnNotify.SetSimpleCopy(true);
}

// SYNTHETIC: AOA_2_8_0 0x512ca0
// ??_GCWinBtn@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x512cc0
// ??1CWinBtn@@UAE@XZ

// FUNCTION: AOA_2_8_0 0x512d30
// ?SetMode@CWinBtn@@QAEXH@Z
void CWinBtn::SetMode(int iMode)
{
    if (m_iMode != iMode)
        m_iMode = iMode;
}

// FUNCTION: AOA_2_8_0 0x512d50
// ?OnMouse@CWinBtn@@UAEPAVCGfxWin@@PAVCGameWndMgr@@@Z
CGfxWin* CWinBtn::OnMouse(CGameWndMgr* pcMouse)
{
    CGfxWin* pcHit = CGfxWin::OnMouse(pcMouse);
    if (pcMouse->m_bChanged)
    {
        bool bInside = HitTest(pcMouse->GetX(), pcMouse->GetY());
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

// FUNCTION: AOA_2_8_0 0x512e10
// ?Press@CWinBtn@@QAEX_N00@Z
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

// FUNCTION: AOA_2_8_0 0x512ed0
// ?AddListener@CWinBtn@@QAEXPAVIWinBtnNotify@@PAVIWinNotify@@@Z
void CWinBtn::AddListener(IWinBtnNotify* pcBtnNotify, IWinNotify* pcNotify)
{
    if (pcNotify)
        Attach(pcNotify);
    for (unsigned int i = 0; i < m_cBtnNotify.GetCount(); i++)
        if (m_cBtnNotify[i] == pcBtnNotify)
            return;
    m_cBtnNotify.Add(1, &pcBtnNotify);
}
