#line 2 "D:\\dv\\aoa\\Src\\WinUtilCode\\MyDialog.cpp"
#if AOA_VERSION >= AOA_2_9_2
#line 2 "C:\\dv\\aoa\\src\\WinUtilCode\\MyDialog.cpp"
#endif
// Common dialog base. Original: D:\dv\aoa\Src\WinUtilCode\MyDialog.cpp.

// the headers below need these first
#include "StdAfx.h"

#include "AoAAssert.hpp"
#include "MyDialog.hpp"

// GLOBAL: AOA_2_8_0 0x5E11A0
int CMyDialog::s_iNextId = 1;

#define CLASS_NAME_LEN 64  // of a window's class
// The state image of a list's item: its check box
#define STATE_IMAGE_SHIFT 12
#define STATE_IMAGE_BITS 0xFu

// FUNCTION: AOA_2_8_0 0x566D90
// ??0CMyDialog@@QAE@I@Z
CMyDialog::CMyDialog(UINT nIDTemplate) {
  m_iId = s_iNextId;
  s_iNextId++;
  m_bUnusedA = true;
  m_bUnusedB = false;
  m_cCtrls.SetSimpleCopy(true);
  m_uDialogId = nIDTemplate;
  m_iUnusedC = 0;
  SetRect(&m_rcInParent, 0, 0, 0, 0);
}

// SYNTHETIC: AOA_2_8_0 0x566E90
// ??_GCMyDialog@@UAEPAXI@Z

// FUNCTION: AOA_2_8_0 0x566EB0
// ??0CMyDialog@@QAE@IPAVCWnd@@@Z
CMyDialog::CMyDialog(UINT nIDTemplate, CWnd* pParentWnd)
    : CDialog(nIDTemplate, pParentWnd) {
  m_iId = s_iNextId;
  s_iNextId++;
  m_bUnusedA = true;
  m_bUnusedB = false;
  m_cCtrls.SetSimpleCopy(true);
  m_uDialogId = nIDTemplate;
  m_iUnusedC = 0;
  SetRect(&m_rcInParent, 0, 0, 0, 0);
}

// Template and inline members this obj emits out of line:
// FUNCTION: AOA_2_8_0 0x5671E0
// ??1SEditInfo@@QAE@XZ
// TEMPLATE: AOA_2_8_0 0x5683D0
// ?SetKey@?$CLinkList@USEditInfo@@@@UAEXABI@Z
// TEMPLATE: AOA_2_8_0 0x5684C0
// ?Find@?$CLinkList@USEditInfo@@@@QAEPAV1@ABI@Z
// SYNTHETIC: AOA_2_8_0 0x5684F0
// ??_GSEditInfo@@QAEPAXI@Z
// TEMPLATE: AOA_2_8_0 0x5683E0
// ??1?$CLinkList@USEditInfo@@@@QAE@XZ
// VTABLE: AOA_2_8_0 0x59FA20
// class CLinkList<SEditInfo>

// FUNCTION: AOA_2_8_0 0x566FB0
// ??1CMyDialog@@UAE@XZ
CMyDialog::~CMyDialog() {
  for (UINT i = 0u; i < m_cCtrls.GetCount(); i++)
    m_cCtrls[i]->DialogClosed(GetDialogId());
}

// FUNCTION: AOA_2_8_0 0x5671F0
// ?Create@CMyDialog@@UAEXIPAVCWnd@@@Z
void CMyDialog::Create(UINT nIDTemplate, CWnd* pParentWnd) {
  CDialog::Create(nIDTemplate, pParentWnd);
  SetDialogId(nIDTemplate);
}

// FUNCTION: AOA_2_8_0 0x567220
// ?IsDialogMessageA@CMyDialog@@UAEHPAUtagMSG@@@Z
BOOL CMyDialog::IsDialogMessage(MSG* pMsg) {
#if AOA_VERSION >= AOA_2_9_2
  if (!m_hWnd) return FALSE;
#endif
  if (pMsg->message == WM_KEYDOWN && pMsg->wParam == VK_RETURN &&
      ::IsChild(m_hWnd, pMsg->hwnd)) {
    UINT uId = ::GetWindowLong(pMsg->hwnd, GWL_ID);
    EndEdit((WORD)uId);
    BeginEdit(uId, 0u);
    return TRUE;
  }
  return CWnd::IsDialogMessage(pMsg);
}

// FUNCTION: AOA_2_8_0 0x5672A0
// ?BeginEdit@CMyDialog@@QAEXIK@Z
void CMyDialog::BeginEdit(UINT uId, DWORD dwData) {
  m_sEdit.m_dwData = dwData;
  m_sEdit.m_uId = (WORD)uId;
  GetDlgItemText(m_sEdit.m_uId, m_sEdit.m_strText);
}

// Escape puts the old text back.
void CMyDialog::CancelEdit() {
  if (GetDlgItem(m_sEdit.m_uId))
    SetDlgItemText(m_sEdit.m_uId, m_sEdit.m_strText);
  m_sEdit.m_uId = 0u;
  m_bUnusedA = false;
  m_bUnusedB = true;
  GetParent()->SetFocus();
}

// FUNCTION: AOA_2_8_0 0x5672D0
// ?GetMessageMap@CMyDialog@@MBEPBUAFX_MSGMAP@@XZ
BEGIN_MESSAGE_MAP(CMyDialog, CDialog)
ON_WM_SIZE()
ON_WM_CLOSE()
ON_WM_DRAWITEM()
END_MESSAGE_MAP()

// An edit box got or lost the focus.
inline void CMyDialog::OnEditCommand(UINT uId, UINT uCode) {
#if AOA_VERSION >= AOA_2_9_2
  m_cStrings.GetItem((WORD)uId);
#else
  m_cStrings.Get((WORD)uId);
#endif
  switch (LOWORD(uCode)) {
    case EN_SETFOCUS:
      OnEditFocus(uId);
      break;
    case EN_KILLFOCUS:
      OnEditKillFocus(uId);
      break;
  }
}

// GUESS: not in the exe, the linker dropped it. Known from: this file's name
// stands in front of the texts of OnCtrlCommand, so an assert came first. Made
// up: the rest.
void SetListText(CListCtrl* pcListCtrl, int iItem, int iColumn,
                 const char* pcText) {
#line 133
  AOA_ASSERT(pcListCtrl);
  pcListCtrl->SetItemText(iItem, iColumn, pcText);
}

// Hands what a control reports to the listeners, by the class of its window.
// FUNCTION: AOA_2_8_0 0x5672E0
// ?OnCtrlCommand@CMyDialog@@QAE_NPAUHWND__@@II@Z
bool CMyDialog::OnCtrlCommand(HWND hWnd, UINT uId, UINT uCode) {
  SCtrlEvent sEvent;
  CStr cClass(CLASS_NAME_LEN);
  ::GetClassName(hWnd, cClass.m_pcStr, cClass.m_uAlloc);
  if (!::IsWindow(hWnd)) return false;

  if (cClass == "Button") {
    sEvent.m_wCtrlId = (WORD)uId;
    sEvent.m_uDialogId = GetDialogId();
    bool bChecked = IsDlgButtonChecked((WORD)uId) == BST_CHECKED;
    if ((WORD)uCode == BN_CLICKED) {
      for (UINT i = 0u; i < m_cCtrls.GetCount(); i++)
        m_cCtrls[i]->OnButton(&sEvent, bChecked);
    }
    return true;
  }
  if (cClass == "ComboBox") {
    OnComboCommand(uId, uCode, hWnd);
    return true;
  }
  if (cClass == "ListBox") {
    sEvent.m_wCtrlId = (WORD)uId;
    sEvent.m_uDialogId = GetDialogId();
    CListBox* pcList = (CListBox*)CWnd::FromHandle(hWnd);
    switch (LOWORD(uCode)) {
      case LBN_SELCHANGE:
        for (UINT i = 0u; i < m_cCtrls.GetCount(); i++)
          m_cCtrls[i]->OnListBoxSelect(&sEvent, pcList->GetCurSel());
        break;
    }
    return true;
  }
  if (cClass == "Edit") {
    OnEditCommand(uId, uCode);
    return true;
  }
  return false;
}

// Tells the listeners what an edit box holds now and selects its text.
// FUNCTION: AOA_2_8_0 0x567650
// ?EndEdit@CMyDialog@@QAEXG@Z
void CMyDialog::EndEdit(WORD wId) {
  CWnd* pcWnd = GetDlgItem(wId);
  if (!pcWnd) return;
  HWND hWnd = pcWnd->m_hWnd;
  if (!::IsWindow(hWnd)) return;
  CStr cClass(CLASS_NAME_LEN);
  ::GetClassName(hWnd, cClass.m_pcStr, cClass.m_uAlloc);
  if (cClass == "Button") {
  } else if (cClass == "ComboBox") {
  } else if (cClass == "ListBox") {
  } else if (cClass == "Edit") {
    CStr cText(TEXT_LEN);
    SCtrlEvent sEvent;
    sEvent.m_wCtrlId = wId;
    sEvent.m_uDialogId = GetDialogId();
    GetDlgItemText(wId, cText.m_pcStr, cText.m_uAlloc);
    for (UINT i = 0u; i < m_cCtrls.GetCount(); i++)
      m_cCtrls[i]->OnEditDone(&sEvent, &cText);
    if (!::IsWindow(hWnd)) return;
    ((CEdit*)pcWnd)->SetSel(0, -1, TRUE);
  }
}

// Enter takes over the edited text, Escape puts the old text back.
// FUNCTION: AOA_2_8_0 0x567900
// ?OnCommand@CMyDialog@@UAEHIJ@Z
BOOL CMyDialog::OnCommand(WPARAM wParam, LPARAM lParam) {
  UINT uId = LOWORD(wParam);
  UINT uCode = HIWORD(wParam);
#if AOA_VERSION < AOA_2_9_2
  m_cStrings.Get(uId);
#endif
  HWND hWnd = (HWND)lParam;
#if AOA_VERSION >= AOA_2_9_2
  if (!lParam && uId) GetDlgItem(uId, &hWnd);
#endif
  OnCtrlCommand(hWnd, uId, uCode);
  if (!lParam) {
    if (wParam == IDOK) {
      EndEdit(m_sEdit.GetId());
      BeginEdit(m_sEdit.GetId(), (DWORD)lParam);
      return FALSE;
    }
    if (wParam == IDCANCEL) {
      CancelEdit();
      return FALSE;
    }
  }
  if (!::IsWindow(hWnd)) return FALSE;
  return CWnd::OnCommand(wParam, lParam);
}

// FUNCTION: AOA_2_8_0 0x567A20
// ?OnSize@CMyDialog@@QAEXIHH@Z
void CMyDialog::OnSize(UINT nType, int cx, int cy) {
  Default();
  ::GetWindowRect(m_hWnd, &m_rcWindow);
  m_rcInParent = m_rcWindow;
  if (GetParent()) GetParent()->ScreenToClient(&m_rcInParent);
  OnResized(nType, cx, cy);
}

// FUNCTION: AOA_2_8_0 0x567AA0
// ?SetDialogId@CMyDialog@@UAEXI@Z
void CMyDialog::SetDialogId(UINT uId) {
  m_uDialogId = uId;
  HWND hWnd = GetSafeHwnd();
  if (hWnd) ::SetWindowLong(hWnd, GWL_USERDATA, uId);
}

// FUNCTION: AOA_2_8_0 0x567AC0
// ?OnNotify@CMyDialog@@UAEHIJPAJ@Z
BOOL CMyDialog::OnNotify(WPARAM wParam, LPARAM lParam, LRESULT* pResult) {
  CStr cClass(CLASS_NAME_LEN, true);
  NMHDR* pHdr = (NMHDR*)lParam;
  ::GetClassName(pHdr->hwndFrom, cClass.m_pcStr, CLASS_NAME_LEN);
  int iRes;
  if (cClass == "SysListView32" && (iRes = OnListNotify(pHdr)) >= 0) {
    *pResult = iRes;
    return iRes;
  }
  return CWnd::OnNotify(wParam, lParam, pResult);
}

// A new choice in a combo box goes to the listeners and, as a WM_NOTIFY with
// the text, to the parent.
// FUNCTION: AOA_2_8_0 0x567BC0
// ?OnComboCommand@CMyDialog@@QAEXGGPAUHWND__@@@Z
void CMyDialog::OnComboCommand(WORD wId, WORD wCode, HWND hWnd) {
  SCtrlEvent sEvent;
  sEvent.m_wCtrlId = wId;
  sEvent.m_uDialogId = GetDialogId();
  CComboBox* pcCombo = (CComboBox*)CWnd::FromHandle(hWnd);
  CStr cText(TEXT_LEN);
  switch (wCode) {
    case CBN_SELCHANGE: {
      int iSel = pcCombo->GetCurSel();
      if (iSel != CB_ERR) {
        pcCombo->GetLBText(iSel, cText.m_pcStr);
        sEvent.m_dwData = pcCombo->GetItemData(iSel);
        for (UINT i = 0u; i < m_cCtrls.GetCount(); i++)
          m_cCtrls[i]->OnComboSelect(&sEvent, iSel, &cText);
        NMHDR sHdr;
        sHdr.hwndFrom = GetSafeHwnd();
        sHdr.code = EN_CHANGE;
        sHdr.idFrom = (UINT)cText.m_pcStr;
        GetParent()->SendMessage(WM_NOTIFY, wId, (LPARAM)&sHdr);
      }
    } break;
  }
}

// Hands what happens in a list view on to the handlers of the controls.
// FUNCTION: AOA_2_8_0 0x567D10
// ?OnListNotify@CMyDialog@@QAEHPAUtagNMHDR@@@Z
int CMyDialog::OnListNotify(NMHDR* pHdr) {
  CListCtrl* pcList = (CListCtrl*)CWnd::FromHandle(pHdr->hwndFrom);
#line LINE_IN(500, 500, 503)
  AOA_ASSERT(pcList);

  SCtrlEvent sEvent;
  sEvent.m_wCtrlId = (WORD)pHdr->idFrom;
  sEvent.m_uDialogId = GetDialogId();
  sEvent.m_dwData = 0u;
  UINT i;

  switch (pHdr->code) {
    case LVN_BEGINDRAG:
      for (i = 0u; i < m_cCtrls.GetCount(); i++)
        m_cCtrls[i]->OnListBeginDrag(m_uDialogId, pHdr);
      return -1;

    case LVN_ITEMCHANGED: {
      NMLISTVIEW* pLV = (NMLISTVIEW*)pHdr;
      if (pLV->uChanged & LVIF_STATE) {
        sEvent.m_dwData = pcList->GetItemData(pLV->iItem);
        if ((pLV->uNewState & LVIS_FOCUSED) &&
            !(pLV->uOldState & LVIS_FOCUSED)) {
          for (i = 0u; i < m_cCtrls.GetCount(); i++)
            m_cCtrls[i]->OnListFocus(&sEvent, pLV->iItem);
        }
        UINT uNew = (pLV->uNewState >> STATE_IMAGE_SHIFT) & STATE_IMAGE_BITS;
        UINT uOld = (pLV->uOldState >> STATE_IMAGE_SHIFT) & STATE_IMAGE_BITS;
        if (uOld != uNew) {
          for (i = 0u; i < m_cCtrls.GetCount(); i++)
            m_cCtrls[i]->OnListStateImage(&sEvent, pLV->iItem, uNew);
          return -1;
        }
      }
      break;
    }

    case LVN_ENDLABELEDIT: {
      NMLVDISPINFO* pDI = (NMLVDISPINFO*)pHdr;
      if (pDI->item.pszText) {
        sEvent.m_dwData = pcList->GetItemData(pDI->item.iItem);
        for (i = 0u; i < m_cCtrls.GetCount(); i++)
          m_cCtrls[i]->OnListLabelEdit(&sEvent, pDI->item.iItem,
                                       pDI->item.pszText);
        return 1;
      }
      break;
    }

    case NM_RCLICK: {
      NMLISTVIEW* pLV = (NMLISTVIEW*)pHdr;
      if (pLV->iItem >= 0) {
        sEvent.m_dwData = pcList->GetItemData(pLV->iItem);
        for (i = 0u; i < m_cCtrls.GetCount(); i++)
          m_cCtrls[i]->OnListRClick(&sEvent, pLV->iItem, pLV->iSubItem);
        return -1;
      }
      break;
    }

    // F2 changes the name of a row
    case LVN_KEYDOWN:
      if (((NMLVKEYDOWN*)pHdr)->wVKey == VK_F2) {
        int iSel = pcList->GetNextItem(-1, LVNI_SELECTED);
        pcList->GetNextItem(iSel, LVNI_SELECTED);
        if (iSel >= 0) {
          pcList->EditLabel(iSel);
          return -1;
        }
      }
      break;

    case NM_DBLCLK: {
      NMLISTVIEW* pLV = (NMLISTVIEW*)pHdr;
      if (pLV->iItem >= 0) {
        sEvent.m_dwData = pcList->GetItemData(pLV->iItem);
        for (i = 0u; i < m_cCtrls.GetCount(); i++)
          m_cCtrls[i]->OnListDblClk(&sEvent, pLV->iItem, pLV->iSubItem);
      }
      break;
    }
  }
  return -1;
}

// FUNCTION: AOA_2_8_0 0x568090
// ?OnClose@CMyDialog@@QAEXXZ
void CMyDialog::OnClose() { ShowWindow(SW_HIDE); }

void CMyDialog::DoDataExchange(CDataExchange* pDX) {
  CDialog::DoDataExchange(pDX);
}

// Tags the window with the dialog ID, then lets every control set itself up;
// focus goes to the default control unless one of them took it.
// FUNCTION: AOA_2_8_0 0x5680A0
// ?OnInitDialog@CMyDialog@@UAEHXZ
BOOL CMyDialog::OnInitDialog() {
  CDialog::OnInitDialog();
  ::SetWindowLong(GetSafeHwnd(), GWL_USERDATA, m_uDialogId);
  bool bFocusSet = false;
  for (unsigned int i = 0u; i < m_cCtrls.m_uCount; i++)
    bFocusSet |= m_cCtrls.m_pacList[i]->OnDialogInit(this);
  return !bFocusSet;
}

// The ends of a slider.
inline int TrackBarMin(HWND hWnd) {
  return ::SendMessage(hWnd, TBM_GETRANGEMIN, 0u, 0);
}
inline int TrackBarMax(HWND hWnd) {
  return ::SendMessage(hWnd, TBM_GETRANGEMAX, 0u, 0);
}

// Tells the listeners of the dialog when it closes, shown or hidden, and when
// one of its sliders moves.
// FUNCTION: AOA_2_8_0 0x568100
// ?DefWindowProcA@CMyDialog@@UAEJIIJ@Z
LRESULT CMyDialog::DefWindowProc(UINT message, WPARAM wParam, LPARAM lParam) {
  switch (message) {
    case WM_DESTROY: {
      for (UINT i = 0u; i < m_cCtrls.GetCount(); i++)
        m_cCtrls[i]->DialogClosed(m_uDialogId);
      m_cCtrls.Remove(-1, -1);
    } break;
    case WM_MOVE:
    case WM_SIZE:
      ::GetWindowRect(m_hWnd, &m_rcInParent);
      if (GetParent()) GetParent()->ScreenToClient(&m_rcInParent);
      break;
    case WM_SHOWWINDOW: {
      for (UINT i = 0u; i < m_cCtrls.GetCount(); i++)
        m_cCtrls[i]->OnDialogShown(m_uDialogId, wParam != 0u);
    } break;
    case WM_HSCROLL: {
      UINT uCode = LOWORD(wParam);
      HWND hWnd = (HWND)lParam;
      SCtrlEvent sEvent;
      sEvent.m_uDialogId = GetDialogId();
      sEvent.m_wCtrlId = (WORD)::GetWindowLong(hWnd, GWL_ID);
      CStr cClass(CLASS_NAME_LEN);
      ::GetClassName(hWnd, cClass.m_pcStr, cClass.m_uAlloc);
      if (cClass == "msctls_trackbar32") {
        int iPos = ::SendMessage(hWnd, TBM_GETPOS, 0u, 0);
        int iMin = TrackBarMin(hWnd);
        int iMax = TrackBarMax((HWND)lParam);
        for (UINT i = 0u; i < m_cCtrls.GetCount(); i++)
          m_cCtrls[i]->OnTrackBar(&sEvent, uCode, iPos, iMin, iMax);
      }
    } break;
  }
  return CDialog::DefWindowProc(message, wParam, lParam);
}

// Lets every control draw its owner-drawn items, then MFC's default.
// FUNCTION: AOA_2_8_0 0x568370
// ?OnDrawItem@CMyDialog@@QAEXHPAUtagDRAWITEMSTRUCT@@@Z
void CMyDialog::OnDrawItem(int nIDCtl, LPDRAWITEMSTRUCT lpDrawItemStruct) {
  SCtrlEvent sEvent;
  sEvent.m_uDialogId = GetDialogId();
  sEvent.m_wCtrlId = (WORD)nIDCtl;
  for (unsigned int i = 0u; i < m_cCtrls.m_uCount; i++)
    m_cCtrls.m_pacList[i]->OnDrawItem(&sEvent, lpDrawItemStruct);
  CDialog::OnDrawItem(nIDCtl, lpDrawItemStruct);
}

// Out-of-line copies of inline and template code that the linker kept
// from this obj (or from an earlier obj with the same code):
// FUNCTION: AOA_2_8_0 0x40D0E0
// ?Reserve@CStr@@QAEXI@Z

// Compiled from headers in this file:
// FUNCTION: AOA_2_8_0 0x403830
// ?BeginModalState@CWnd@@UAEXXZ
// FUNCTION: AOA_2_8_0 0x403840
// ?EndModalState@CWnd@@UAEXXZ
// FUNCTION: AOA_2_8_0 0x403850
// ?AssertValid@CObject@@UBEXXZ
// FUNCTION: AOA_2_8_0 0x44E7F0
// ?Dump@CObject@@UBEXAAVCDumpContext@@@Z
