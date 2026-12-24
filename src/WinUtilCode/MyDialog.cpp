// Common dialog base. Original: D:\dv\aoa\Src\WinUtilCode\MyDialog.cpp.
#include "../AoAClientCode/StdAfx.h"
#include "MyDialog.hpp"
#include "../UtilCode/AoAAssert.hpp"

int CMyDialog::s_iNextId;

// FUNCTION: 0x566d90
CMyDialog::CMyDialog(UINT nIDTemplate)
{
    m_iId = s_iNextId;
    s_iNextId++;
    m_b8c = true;
    m_b8d = false;
    m_cCtrls.SetSimpleCopy(true);
    m_uDialogId = nIDTemplate;
    m_i90 = 0;
    SetRect(&m_rcClient, 0, 0, 0, 0);
}

// FUNCTION: 0x566e90 ??_GCMyDialog@@UAEPAXI@Z

// FUNCTION: 0x566eb0
CMyDialog::CMyDialog(UINT nIDTemplate, CWnd* pParentWnd)
    : CDialog(nIDTemplate, pParentWnd)
{
    m_iId = s_iNextId;
    s_iNextId++;
    m_b8c = true;
    m_b8d = false;
    m_cCtrls.SetSimpleCopy(true);
    m_uDialogId = nIDTemplate;
    m_i90 = 0;
    SetRect(&m_rcClient, 0, 0, 0, 0);
}

// Template and inline members this obj emits out of line:
// FUNCTION: 0x5671e0 ??1SDlgString@@QAE@XZ
// FUNCTION: 0x5683d0 ?SetKey@?$CLinkList@USDlgString@@@@UAEXABI@Z
// FUNCTION: 0x5683e0 ??1?$CLinkList@USDlgString@@@@QAE@XZ

// FUNCTION: 0x566fb0 ??1CMyDialog@@UAE@XZ
// Near-miss (202 of 560 bytes): the original calls the payload's scalar
// deleting dtor (0x5684f0) for the head node's data instead of inlining it,
// and keeps a zero in edi; both look like the inline budget running out.
CMyDialog::~CMyDialog()
{
    for (UINT i = 0; i < m_cCtrls.GetCount(); i++)
        m_cCtrls[i]->DialogClosed(m_uDialogId);
}

// FUNCTION: 0x5671f0
void CMyDialog::Create(UINT nIDTemplate, CWnd* pParentWnd)
{
    CDialog::Create(nIDTemplate, pParentWnd);
    SetDialogId(nIDTemplate);
}

// FUNCTION: 0x567220
BOOL CMyDialog::IsDialogMessage(MSG* pMsg)
{
    if (pMsg->message == WM_KEYDOWN && pMsg->wParam == VK_RETURN &&
        ::IsChild(m_hWnd, pMsg->hwnd))
    {
        UINT uId = ::GetWindowLong(pMsg->hwnd, GWL_ID);
        EndEdit((WORD)uId);
        BeginEdit(uId, 0);
        return TRUE;
    }
    return CWnd::IsDialogMessage(pMsg);
}

// FUNCTION: 0x5672a0 ?BeginEdit@CMyDialog@@QAEXIK@Z
void CMyDialog::BeginEdit(UINT uId, DWORD dwData)
{
    m_sEdit.m_dwData = dwData;
    m_sEdit.m_uId = (WORD)uId;
    GetDlgItemText(m_sEdit.m_uId, m_sEdit.m_strText);
}

// FUNCTION: 0x5672e0
bool CMyDialog::OnCtrlCommand(HWND hWnd, UINT uId, UINT uCode)
{
    SCtrlEvent sEvent;
    CStr cClass(64u);
    ::GetClassName(hWnd, cClass.m_pcStr, cClass.m_uAlloc);
    if (!::IsWindow(hWnd))
        return false;

    if (cClass == "Button")
    {
        sEvent.m_wCtrlId = (WORD)uId;
        sEvent.m_uDialogId = m_uDialogId;
        bool bChecked = IsDlgButtonChecked((WORD)uId) == 1;
        if ((WORD)uCode == BN_CLICKED)
        {
            for (UINT i = 0; i < m_cCtrls.GetCount(); i++)
                m_cCtrls[i]->OnButton(&sEvent, bChecked);
        }
        return true;
    }
    if (cClass == "ComboBox")
    {
        OnComboCommand(uId, uCode, hWnd);
        return true;
    }
    if (cClass == "ListBox")
    {
        sEvent.m_wCtrlId = (WORD)uId;
        sEvent.m_uDialogId = m_uDialogId;
        CListBox* pcList = (CListBox*)CWnd::FromHandle(hWnd);
        if (LOWORD(uCode) == LBN_SELCHANGE)
        {
            for (UINT i = 0; i < m_cCtrls.GetCount(); i++)
                m_cCtrls[i]->OnListBoxSelect(&sEvent, pcList->GetCurSel());
        }
        return true;
    }
    if (cClass == "Edit")
    {
        m_cStrings.Get((WORD)uId);
        if ((WORD)uCode == EN_SETFOCUS)
            BeginEdit(uId, 0);
        else if ((WORD)uCode == EN_KILLFOCUS)
            EndEdit((WORD)uId);
        return true;
    }
    return false;
}

// FUNCTION: 0x5672d0 ?GetMessageMap@CMyDialog@@MBEPBUAFX_MSGMAP@@XZ
BEGIN_MESSAGE_MAP(CMyDialog, CDialog)
    ON_WM_SIZE()
    ON_WM_CLOSE()
    ON_WM_DRAWITEM()
END_MESSAGE_MAP()

// FUNCTION: 0x567a20
void CMyDialog::OnSize(UINT nType, int cx, int cy)
{
    Default();
    ::GetWindowRect(m_hWnd, &m_rcWindow);
    m_rcClient = m_rcWindow;
    if (GetParent())
        GetParent()->ScreenToClient(&m_rcClient);
    OnResized(nType, cx, cy);
}

// FUNCTION: 0x567ac0 ?OnNotify@CMyDialog@@UAEHIJPAJ@Z
BOOL CMyDialog::OnNotify(WPARAM wParam, LPARAM lParam, LRESULT* pResult)
{
    CStr cClass(64, true);
    NMHDR* pHdr = (NMHDR*)lParam;
    ::GetClassName(pHdr->hwndFrom, cClass.m_pcStr, 64);
    int iRes;
    if (cClass == "SysListView32" && (iRes = OnListNotify(pHdr)) >= 0)
    {
        *pResult = iRes;
        return iRes;
    }
    return CWnd::OnNotify(wParam, lParam, pResult);
}

// FUNCTION: 0x567d10
int CMyDialog::OnListNotify(NMHDR* pHdr)
{
    CListCtrl* pcList = (CListCtrl*)CWnd::FromHandle(pHdr->hwndFrom);
#line 500
    AOA_ASSERT(pcList);

    SCtrlEvent sEvent;
    sEvent.m_wCtrlId = (WORD)pHdr->idFrom;
    sEvent.m_uDialogId = m_uDialogId;
    sEvent.m_dwData = 0;
    UINT i;

    switch (pHdr->code)
    {
    case LVN_BEGINDRAG:
        for (i = 0; i < m_cCtrls.GetCount(); i++)
            m_cCtrls[i]->OnListBeginDrag(m_uDialogId, pHdr);
        return -1;

    case LVN_ITEMCHANGED:
    {
        NMLISTVIEW* pLV = (NMLISTVIEW*)pHdr;
        if (pLV->uChanged & LVIF_STATE)
        {
            sEvent.m_dwData = pcList->GetItemData(pLV->iItem);
            if ((pLV->uNewState & LVIS_FOCUSED) && !(pLV->uOldState & LVIS_FOCUSED))
            {
                for (i = 0; i < m_cCtrls.GetCount(); i++)
                    m_cCtrls[i]->OnListFocus(&sEvent, pLV->iItem);
            }
            UINT uNew = (pLV->uNewState >> 12) & 0xf;
            UINT uOld = (pLV->uOldState >> 12) & 0xf;
            if (uOld != uNew)
            {
                for (i = 0; i < m_cCtrls.GetCount(); i++)
                    m_cCtrls[i]->OnListStateImage(&sEvent, pLV->iItem, uNew);
                return -1;
            }
        }
        break;
    }

    case LVN_ENDLABELEDIT:
    {
        NMLVDISPINFO* pDI = (NMLVDISPINFO*)pHdr;
        if (pDI->item.pszText)
        {
            sEvent.m_dwData = pcList->GetItemData(pDI->item.iItem);
            for (i = 0; i < m_cCtrls.GetCount(); i++)
                m_cCtrls[i]->OnListLabelEdit(&sEvent, pDI->item.iItem, pDI->item.pszText);
            return 1;
        }
        break;
    }

    case NM_RCLICK:
    {
        NMLISTVIEW* pLV = (NMLISTVIEW*)pHdr;
        if (pLV->iItem >= 0)
        {
            sEvent.m_dwData = pcList->GetItemData(pLV->iItem);
            for (i = 0; i < m_cCtrls.GetCount(); i++)
                m_cCtrls[i]->OnListRClick(&sEvent, pLV->iItem, pLV->iSubItem);
            return -1;
        }
        break;
    }

    case LVN_KEYDOWN:
        if (((NMLVKEYDOWN*)pHdr)->wVKey == VK_F2)
        {
            int iSel = pcList->GetNextItem(-1, LVNI_SELECTED);
            pcList->GetNextItem(iSel, LVNI_SELECTED);
            if (iSel >= 0)
            {
                pcList->EditLabel(iSel);
                return -1;
            }
        }
        break;

    case NM_DBLCLK:
    {
        NMLISTVIEW* pLV = (NMLISTVIEW*)pHdr;
        if (pLV->iItem >= 0)
        {
            sEvent.m_dwData = pcList->GetItemData(pLV->iItem);
            for (i = 0; i < m_cCtrls.GetCount(); i++)
                m_cCtrls[i]->OnListDblClk(&sEvent, pLV->iItem, pLV->iSubItem);
        }
        break;
    }
    }
    return -1;
}

// FUNCTION: 0x567aa0
void CMyDialog::SetDialogId(UINT uId)
{
    m_uDialogId = uId;
    HWND hWnd = GetSafeHwnd();
    if (hWnd)
        ::SetWindowLong(hWnd, GWL_USERDATA, uId);
}

// FUNCTION: 0x568090
void CMyDialog::OnClose()
{
    ShowWindow(SW_HIDE);
}

// FUNCTION: 0x5680a0
// Tags the window with the dialog ID, then lets every control set itself up;
// focus goes to the default control unless one of them took it.
BOOL CMyDialog::OnInitDialog()
{
    CDialog::OnInitDialog();
    ::SetWindowLong(GetSafeHwnd(), GWL_USERDATA, m_uDialogId);
    bool bFocusSet = false;
    for (unsigned int i = 0; i < m_cCtrls.m_uCount; i++)
        bFocusSet |= m_cCtrls.m_pacList[i]->OnDialogInit(this);
    return !bFocusSet;
}

// FUNCTION: 0x568370
// Lets every control draw its owner-drawn items, then MFC's default.
void CMyDialog::OnDrawItem(int nIDCtl, LPDRAWITEMSTRUCT lpDrawItemStruct)
{
    SCtrlEvent sEvent;
    sEvent.m_uDialogId = m_uDialogId;
    sEvent.m_wCtrlId = (WORD)nIDCtl;
    for (unsigned int i = 0; i < m_cCtrls.m_uCount; i++)
        m_cCtrls.m_pacList[i]->OnDrawItem(&sEvent, lpDrawItemStruct);
    CDialog::OnDrawItem(nIDCtl, lpDrawItemStruct);
}

// Out-of-line copies of inline and template code that the linker kept
// from this obj (or from an earlier obj with the same code):
// FUNCTION: 0x40d0e0 ?Reserve@CStr@@QAEXI@Z

// Compiled from headers in this file:
// FUNCTION: 0x403830 ?BeginModalState@CWnd@@UAEXXZ
// FUNCTION: 0x403840 ?EndModalState@CWnd@@UAEXXZ
// FUNCTION: 0x403850 ?AssertValid@CObject@@UBEXXZ
// FUNCTION: 0x44e7f0 ?Dump@CObject@@UBEXAAVCDumpContext@@@Z
