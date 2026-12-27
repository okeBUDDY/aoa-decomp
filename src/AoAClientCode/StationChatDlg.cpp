// Lobby chat window: a list box of chat lines and an edit box, shown from the
// station dialog's "ChatButton". The original file name is unknown.
#include "StdAfx.h"
#include "ActiveSkin.h"
#include "StationDlg.h"
#include "ClientComm.h"
#include "AOAStationDlg.h"
#include "PlayerLoginInfo.hpp"

#define IDC_CHAT_SKIN       0x504   // ActiveSkin form control
#define IDC_CHAT_EDIT       0x473
#define IDC_CHAT_LIST       0x49b
#define DISPID_SKIN_CLICK   5       // _ISkinFormEvents::Click

#define CHAT_UI_WIDTH       0x20d
#define CHAT_LINE_LEN       70      // characters per list box line
#define CHAT_TEXT_COLOR     RGB(0x00, 0x40, 0xff)

// FUNCTION: AOA_2_8_0 0x4081e0
CStationChatDlg::CStationChatDlg(CWnd* pcParent)
    : CDialog(IDD_STATION_CHAT, pcParent)
{
}

void CStationChatDlg::DoDataExchange(CDataExchange* pDX)
{
}

// SYNTHETIC: AOA_2_8_0 0x408250
// ??_GCStationChatDlg@@UAEPAXI@Z

// FUNCTION: AOA_2_8_0 0x408270
// ??1CStationChatDlg@@UAE@XZ
// Compiler-generated (no vtable stores at its start).

// FUNCTION: AOA_2_8_0 0x4082c0
// ?GetMessageMap@CStationChatDlg@@MBEPBUAFX_MSGMAP@@XZ
BEGIN_MESSAGE_MAP(CStationChatDlg, CDialog)
    ON_EN_CHANGE(IDC_CHAT_EDIT, OnChangeChatEdit)
    ON_WM_CTLCOLOR()
END_MESSAGE_MAP()

// FUNCTION: AOA_2_8_0 0x4082d0
BOOL CStationChatDlg::OnInitDialog()
{
    CDialog::OnInitDialog();
    g_pcComm->AddChatListener(this);

    CWnd* pcList = GetDlgItem(IDC_CHAT_LIST);
    CWnd* pcEdit = GetDlgItem(IDC_CHAT_EDIT);
    if (g_cLoginInfo.IsOffline())
    {
        pcList->EnableWindow(FALSE);
        pcEdit->EnableWindow(FALSE);
    }
    CLoginUI::Create(CHAT_UI_WIDTH, this);
    return TRUE;
}

// FUNCTION: AOA_2_8_0 0x408350
// ?OnChatText@CStationChatDlg@@UAEXXZ
// Appends the received text to the list box in lines of CHAT_LINE_LEN
// characters and selects the last line.
void CStationChatDlg::OnChatText()
{
    char* pcText = g_pcComm->GetChatText();
    CWnd* pcList = GetDlgItem(IDC_CHAT_LIST);

    int iLen = strlen(pcText);
    if (pcText[iLen - 1] == '\n')
        pcText[iLen - 1] = 0;
    iLen--;

    for (int iLines = iLen / CHAT_LINE_LEN + 1; iLines > 0; iLines--)
    {
        char acLine[256];
        memset(acLine, 0, sizeof(acLine));
        int iCount = iLen;
        if (iCount >= CHAT_LINE_LEN)
            iCount = CHAT_LINE_LEN;
        memcpy(acLine, pcText, iCount);
        ::SendMessage(pcList->m_hWnd, LB_ADDSTRING, 0, (LPARAM)acLine);
        memcpy(pcText, pcText + iCount, iCount);
    }

    int iCount = ::SendMessage(pcList->m_hWnd, LB_GETCOUNT, 0, 0);
    ::SendMessage(pcList->m_hWnd, LB_SETCURSEL, iCount - 1, 0);
}

// FUNCTION: AOA_2_8_0 0x408460
// ?OnChangeChatEdit@CStationChatDlg@@QAEXXZ
// Enter in the multi-line edit box adds a second line: send the text (without
// its CR/LF) to the station server and clear the box.
void CStationChatDlg::OnChangeChatEdit()
{
    CWnd* pcEdit = GetDlgItem(IDC_CHAT_EDIT);
    if (::SendMessage(pcEdit->m_hWnd, EM_GETLINECOUNT, 0, 0) > 1)
    {
        CString cText;
        pcEdit->GetWindowText(cText);

        ISkinFormPtr pForm = GetDlgItem(IDC_CHAT_SKIN)->GetControlUnknown();
        ISkinObjectDisp* pSend;
        pForm->get_SkinObject(&pSend);
        pSend->raw_FindObject(L"Send", &pSend);
        pSend->raw_ExecuteScript(L"goto - OnMouseDown");

        if (strlen(cText.GetBuffer(0)) > 1)
        {
            cText.GetBufferSetLength(strlen(cText.GetBuffer(0)) - 2);
            if (g_pcAOAStationDlg)
                g_pcComm->SendChatTextToStation(g_pcAOAStationDlg->GetPlayerId(), cText, 0);
        }
        pcEdit->SetWindowText("");
    }
}

// FUNCTION: AOA_2_8_0 0x408620
HBRUSH CStationChatDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
    HBRUSH hbr = CDialog::OnCtlColor(pDC, pWnd, nCtlColor);
    pDC->SetTextColor(CHAT_TEXT_COLOR);
    return hbr;
}

// FUNCTION: AOA_2_8_0 0x408650
// ?GetEventSinkMap@CStationChatDlg@@MBEPBUAFX_EVENTSINKMAP@@XZ
BEGIN_EVENTSINK_MAP(CStationChatDlg, CDialog)
    ON_EVENT(CStationChatDlg, IDC_CHAT_SKIN, DISPID_SKIN_CLICK, OnClickSkin, VTS_DISPATCH)
END_EVENTSINK_MAP()

// FUNCTION: AOA_2_8_0 0x408660
// ?OnClickSkin@CStationChatDlg@@QAEXPAUIDispatch@@@Z
// The skin's "Send" button presses Enter in the edit box.
void CStationChatDlg::OnClickSkin(LPDISPATCH SkinObject)
{
    ISkinFormPtr pForm = GetDlgItem(IDC_CHAT_SKIN)->GetControlUnknown();

    ISkinObjectDisp* pSend;
    pForm->get_SkinObject(&pSend);
    pSend->raw_FindObject(L"Send", &pSend);

    if (SkinObject == pSend)
        GetDlgItem(IDC_CHAT_EDIT)->SendMessage(WM_CHAR, VK_RETURN, 0);
}
