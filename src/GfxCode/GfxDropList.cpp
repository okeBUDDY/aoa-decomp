#line 2 "D:\\dv\\aoa\\src\\GfxCode\\GfxDropList.cpp"
// Drop-down list window (original: D:\dv\aoa\src\GfxCode\GfxDropList.cpp).
#include "Str.hpp"
#include "WinTypes.hpp"
#include "LogFile.hpp"
#include "AoAAssert.hpp"
#include "GameWndMgr.hpp"
#include "GfxDropList.hpp"

static inline void ZeroRect(SRect* prc)
{
    prc->left = 0;
    prc->top = 0;
    prc->right = 0;
    prc->bottom = 0;
}

// SYNTHETIC: AOA_2_8_0 0x4ea2e0
// ??_GCGfxDropList@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x4ea270
// ??0CGfxDropList@@QAE@XZ
CGfxDropList::CGfxDropList()
{
    Init();
}

// FUNCTION: AOA_2_8_0 0x4ea300
// ?Init@CGfxDropList@@UAEXXZ
void CGfxDropList::Init()
{
    m_pcNotify = NULL;
    m_bDragX = 0;
    m_bDragY = 0;
    SetSizable(false, false);
    m_bRedrawOnFocus = 1;
    m_bEditable = 0;
    m_bUnk4b5 = 1;
    m_bUnk4b6 = 0;
    m_bCanFocus = 1;
    m_bHoverItems = 0;
    m_bUnk12cb2 = 0;
    m_bCloseOnLeave = 0;
    m_bCloseOnPick = 0;
    ZeroRect(&m_rcUnk160);
    m_bTakesMouse = 0;
    m_iHeight = 0;
    m_pcTopNode = NULL;
    m_pcHotNode = NULL;
    m_bPressOnly = 0;
}

// FUNCTION: AOA_2_8_0 0x4ea380
// ?SetCloseOnLeave@CGfxDropList@@QAEX_N@Z
void CGfxDropList::SetCloseOnLeave(bool bClose)
{
    if (m_bCloseOnLeave != bClose)
    {
        m_bCloseOnLeave = bClose;
        if (m_bCloseOnLeave)
            Hide();
    }
}

// FUNCTION: AOA_2_8_0 0x4ea3c0
// ?DrawBackground@CGfxDropList@@UAE_NXZ
bool CGfxDropList::DrawBackground()
{
    if (m_byBackAlpha)
        m_pcSurface->BlendRect(&m_rcFrame, m_dwBackColor);
    return true;
}

// the first node, or NULL when the list is empty
static inline CDropNode* FirstNode(CLinkIDList<SDropItem, unsigned int>& rcList)
{
    return rcList.m_pcFirstNode ? rcList.m_pcFirstNode : NULL;
}

// FUNCTION: AOA_2_8_0 0x4ea3f0
// ?ClearDirty@CGfxDropList@@UAE_NXZ
bool CGfxDropList::ClearDirty()
{
    if (!m_bDirty)
        return false;
    if (m_pcTopNode == NULL)
        m_pcTopNode = FirstNode(m_cItems);
    SRect rc = m_rcClient;
    int iY = m_rcClient.top;
    CGfxWinSurface* pcSurface = m_pcSurface;
    for (CDropNode* pcNode = m_pcTopNode; pcNode != NULL; pcNode = pcNode->m_pcNext)
    {
        SDropItem* pcItem = pcNode->m_pcItem;
        int iWidth = rc.GetWidth();
        pcItem->m_rc.SetWidth(iWidth);
        int iHeight = pcItem->m_rc.GetHeight();
        if (iHeight + iY > m_rcClient.bottom + 1)
            break;
        pcItem->m_rc.SetPos(rc.left, iY);
        if (m_bCanFocus)
        {
            if (pcItem->m_iState == BTN_STATE_DOWN)
                DrawDown(pcItem, pcSurface);
            else
                DrawUp(pcItem, pcSurface);
            if (m_bHoverItems && pcItem->m_iState == BTN_STATE_HOVER)
                DrawHover(pcItem, pcSurface);
        }
        else
        {
            if (pcItem->m_iState == BTN_STATE_OFF)
                DrawOff(pcItem, pcSurface);
            else
                DrawUp(pcItem, pcSurface);
        }
        iY += iHeight;
    }
    m_bDirty = false;
    return false;
}

// FUNCTION: AOA_2_8_0 0x4ea550
// ?DrawDown@CGfxDropList@@UAEXPAUSDropItem@@PAVCGfxWinSurface@@@Z
void CGfxDropList::DrawDown(SDropItem* pcItem, CGfxWinSurface* pcSurface)
{
    if (pcItem->m_iDrawState != BTN_STATE_DOWN || m_bRedraw)
    {
        if (m_pcNotify)
            m_pcNotify->OnDrawDown(m_dwTag, pcItem, m_pcSurface);
        pcItem->m_iDrawState = BTN_STATE_DOWN;
    }
}

// FUNCTION: AOA_2_8_0 0x4ea590
// ?DrawUp@CGfxDropList@@UAEXPAUSDropItem@@PAVCGfxWinSurface@@@Z
void CGfxDropList::DrawUp(SDropItem* pcItem, CGfxWinSurface* pcSurface)
{
    if (pcItem->m_iDrawState != BTN_STATE_UP || m_bRedraw)
    {
        if (m_pcNotify)
            m_pcNotify->OnDrawUp(m_dwTag, pcItem, m_pcSurface);
        pcItem->m_iDrawState = BTN_STATE_UP;
    }
}

// FUNCTION: AOA_2_8_0 0x4ea5d0
// ?DrawHover@CGfxDropList@@UAEXPAUSDropItem@@PAVCGfxWinSurface@@@Z
void CGfxDropList::DrawHover(SDropItem* pcItem, CGfxWinSurface* pcSurface)
{
    if (pcItem->m_iDrawState != BTN_STATE_HOVER || m_bRedraw)
    {
        if (m_pcNotify)
            m_pcNotify->OnDrawHover(m_dwTag, pcItem, m_pcSurface);
        pcItem->m_iDrawState = BTN_STATE_HOVER;
    }
}

// FUNCTION: AOA_2_8_0 0x4ea610
// ?DrawOff@CGfxDropList@@UAEXPAUSDropItem@@PAVCGfxWinSurface@@@Z
void CGfxDropList::DrawOff(SDropItem* pcItem, CGfxWinSurface* pcSurface)
{
    if (pcItem->m_iDrawState != BTN_STATE_OFF || m_bRedraw)
    {
        if (m_pcNotify)
            m_pcNotify->OnDrawOff(m_dwTag, pcItem, m_pcSurface);
        pcItem->m_iDrawState = BTN_STATE_OFF;
    }
}

// FUNCTION: AOA_2_8_0 0x4ea650
// ?SetDown@CGfxDropList@@UAEXPAUSDropItem@@@Z
void CGfxDropList::SetDown(SDropItem* pcItem)
{
    if (pcItem->m_iState != BTN_STATE_DOWN)
    {
        pcItem->m_iState = BTN_STATE_DOWN;
        if (m_pcNotify)
            m_pcNotify->OnDown(m_dwTag, pcItem);
        m_bDirty = true;
    }
}

// FUNCTION: AOA_2_8_0 0x4ea690
// ?SetUp@CGfxDropList@@UAEXPAUSDropItem@@@Z
void CGfxDropList::SetUp(SDropItem* pcItem)
{
    if (pcItem->m_iState != BTN_STATE_UP)
    {
        pcItem->m_iState = BTN_STATE_UP;
        if (m_pcNotify)
            m_pcNotify->OnUp(m_dwTag, pcItem);
        m_bDirty = true;
    }
}

// FUNCTION: AOA_2_8_0 0x4ea6d0
// ?SetHover@CGfxDropList@@UAEXPAUSDropItem@@@Z
void CGfxDropList::SetHover(SDropItem* pcItem)
{
    if (pcItem->m_iState != BTN_STATE_HOVER)
    {
        pcItem->m_iState = BTN_STATE_HOVER;
        if (m_pcNotify)
            m_pcNotify->OnHover(m_dwTag, pcItem);
        m_bDirty = true;
    }
}

// FUNCTION: AOA_2_8_0 0x4ea710
// ?Leave@CGfxDropList@@UAEXPAUSDropItem@@@Z
void CGfxDropList::Leave(SDropItem* pcItem)
{
    if (pcItem->m_iState == BTN_STATE_HOVER || pcItem->m_iState == BTN_STATE_DOWN)
    {
        pcItem->m_iState = BTN_STATE_UP;
        if (m_pcNotify)
            m_pcNotify->OnLeave(m_dwTag, pcItem);
        m_bDirty = true;
    }
}

// FUNCTION: AOA_2_8_0 0x4ea750
// ?NodeAt@CGfxDropList@@QAEPAV?$CLinkIDNode@USDropItem@@I@@HH@Z
CDropNode* CGfxDropList::NodeAt(int iX, int iY)
{
    int iLX = m_rcWin.left - m_rcHit.left + iX;
    int iLY = m_rcWin.top - m_rcHit.top + iY;
    int iTop = m_rcClient.top;
    if (iLX >= m_rcClient.left && iLX <= m_rcClient.right && iLY >= iTop && iLY <= m_rcClient.bottom)
    {
        for (CDropNode* pcNode = m_pcTopNode;
             pcNode != NULL && iTop <= iLY && iTop <= m_rcClient.bottom;
             pcNode = pcNode->m_pcNext)
        {
            SDropItem* pcItem = pcNode->m_pcItem;
            if (iLX >= pcItem->m_rc.left && iLX <= pcItem->m_rc.right &&
                iLY >= pcItem->m_rc.top && iLY <= pcItem->m_rc.bottom)
                return pcNode;
            iTop += pcItem->m_rc.bottom - pcItem->m_rc.top + 1;
        }
    }
    return NULL;
}

// FUNCTION: AOA_2_8_0 0x4ea7f0
// ?Hide@CGfxDropList@@UAEXXZ
void CGfxDropList::Hide()
{
    ClearHot();
    CGfxWinBase::Hide();
}

// FUNCTION: AOA_2_8_0 0x4ea860
// ?MouseHit@CGfxDropList@@UAEPAVCGfxWinBase@@PAVCGameWndMgr@@@Z
CGfxWinBase* CGfxDropList::MouseHit(CGameWndMgr* pcMouse)
{
    bool bHit = HitTest(pcMouse->GetX(), pcMouse->GetY());
    if (!m_bVisible || CGfxWinBase::MouseHit(pcMouse) != NULL)
    {
        if (bHit)
            Focus();
    }
    else if (!bHit)
    {
        if (m_bCloseOnLeave)
            Hide();
        else
            ClearHot();
        return NULL;
    }

    int iX = pcMouse->GetX() - m_rcHit.left;
    int iY = pcMouse->GetY() - m_rcHit.top;
    if (m_bCloseOnLeave && iX >= m_rcOpen.left && iX <= m_rcOpen.right &&
        iY >= m_rcOpen.top && iY <= m_rcOpen.bottom && !m_bVisible)
        Show();
    if (!m_bVisible)
        return NULL;

    bool bClick;
    if (m_bPressOnly)
        bClick = pcMouse->m_sLeft.m_bPressed;
    else
        bClick = pcMouse->m_sButtons.m_bLeft == 1;
    if (!bClick)
    {
        if (!m_bPressOnly && m_pcHotNode)
        {
            SDropItem* pcItem = m_pcHotNode->m_pcItem;
            if (pcItem->m_iState == BTN_STATE_DOWN)
            {
                if (m_bCloseOnPick)
                    Hide();
                else if (m_bHoverItems)
                    SetHover(pcItem);
                else
                    SetUp(pcItem);
            }
        }
    }
    else if (m_pcHotNode && m_pcHotNode->m_pcItem->m_iState == BTN_STATE_DOWN)
        return this;

    iY = pcMouse->GetY();
    SDropItem* pcHit = NULL;
    CDropNode* pcNode = NodeAt(pcMouse->GetX(), iY);
    if (pcNode)
        pcHit = pcNode->m_pcItem;
    if (pcNode != m_pcHotNode)
    {
        if (m_pcHotNode)
        {
            SDropItem* pcItem = m_pcHotNode->m_pcItem;
            if (pcItem->m_iState == BTN_STATE_HOVER)
                Leave(pcItem);
            else if (pcItem->m_iState == BTN_STATE_DOWN && !m_bPressOnly)
                SetUp(pcItem);
        }
        m_pcHotNode = pcNode;
        if (pcHit && m_bHoverItems && pcHit->m_iState != BTN_STATE_HOVER)
            SetHover(pcHit);
    }
    if (bClick && pcHit && pcHit->m_iState != BTN_STATE_DOWN)
        SetDown(pcHit);
    return this;
}

// FUNCTION: AOA_2_8_0 0x4eaa90
// ?SetNotify@CGfxDropList@@QAEXPAVIDropListNotify@@@Z
void CGfxDropList::SetNotify(IDropListNotify* pcNotify)
{
    if (m_pcNotify != pcNotify)
    {
#line 399
        AOA_ASSERT(pcNotify);
        AOA_ASSERT(m_pcNotify == NULL);
        m_pcNotify = pcNotify;
    }
}

// FUNCTION: AOA_2_8_0 0x4eab10
// ?AddItem@CGfxDropList@@QAEPAUSDropItem@@IHPBD@Z
SDropItem* CGfxDropList::AddItem(unsigned int uData, int iHeight, const char* pcText)
{
    CDropNode* pcNode = m_cItems.AddNode();
    pcNode->SetNodeID(uData);
    SDropItem* pcItem = pcNode->m_pcItem;
    pcItem->m_iIndex = m_cItems.m_uNodeCount - 1;
    if (pcText)
        pcItem->m_cText.Set(pcText);
    pcItem->m_iDrawState = BTN_STATE_NONE;
    pcItem->m_iState = BTN_STATE_UP;
    if (iHeight >= 0)
    {
        pcItem->m_rc = m_rcClient;
        pcItem->m_rc.bottom = pcItem->m_rc.top + iHeight - 1;
        m_iHeight += iHeight;
        SetSize(m_rcWin.GetWidth(), m_iHeight, true);
    }
    pcItem->m_dwData = uData;
    return pcItem;
}

// The list's node code (LinkList.hpp template COMDATs).
// TEMPLATE: AOA_2_8_0 0x4eabe0
// ?AddNode@?$CLinkIDList@USDropItem@@I@@QAEPAV?$CLinkIDNode@USDropItem@@I@@XZ
// SYNTHETIC: AOA_2_8_0 0x4ead30
// ??_G?$CLinkIDNode@USDropItem@@I@@UAEPAXI@Z
// VTABLE: AOA_2_8_0 0x59e948
// class CLinkIDNode<SDropItem, unsigned int>

// Compiled from headers in this file:
// FUNCTION: AOA_2_8_0 0x511010
// ??1SDropItem@@QAE@XZ

