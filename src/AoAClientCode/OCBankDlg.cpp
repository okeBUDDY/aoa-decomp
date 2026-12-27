// The Outerchange bank page: credits, inventory, transaction history and
// credit transfers. The obj starts at 0x471990; its file name is a placeholder.
#include "StdAfx.h"
#include "AoAGame.h"
#include "ClientComm.h"
#include "AoAAssert.hpp"
#include "OCBankDlg.hpp"

#define IDC_OC_SEARCH       0x443
#define IDC_OC_AMOUNT       0x474
#define IDC_OC_TRANSFER_TO  0x475
#define IDC_OC_HISTORY      0x49b
#define IDC_OC_PAGE_FRAME   0x49e       // on the parent: where the page goes
#define IDC_OC_CREDITS      0x4a1
#define IDC_OC_TRANSFER     0x4a5
#define IDC_OC_INVENTORY    0x4f2

// SYNTHETIC: AOA_2_8_0 0x471990
// $E
// SYNTHETIC: AOA_2_8_0 0x4719b0
// $E
// GLOBAL: AOA_2_8_0 0x5e3820
COCBankDlg g_cOCBankDlg;
// GLOBAL: AOA_2_8_0 0x5e3830
static COCBankDlg* s_pBankDlg = NULL;

BOOL CALLBACK BankDlgProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);

// FUNCTION: AOA_2_8_0 0x4719f0
// ??0COCBankDlg@@QAE@XZ
COCBankDlg::COCBankDlg()
{
    m_hWnd = NULL;
    m_pcNameSearch = new COCNameSearch;
}

// FUNCTION: AOA_2_8_0 0x471a50
// ??1COCBankDlg@@QAE@XZ
COCBankDlg::~COCBankDlg()
{
    m_hWnd = NULL;
    if (m_pcNameSearch)
    {
        delete m_pcNameSearch;
        m_pcNameSearch = NULL;
    }
}

// FUNCTION: AOA_2_8_0 0x471a90
// ?Create@COCBankDlg@@QAEXPAUHINSTANCE__@@PAUHWND__@@H@Z
void COCBankDlg::Create(HINSTANCE hInstance, HWND hParent, int iArg)
{
    RECT sRect;
    POINT sTopLeft, sBottomRight;
    s_pBankDlg = this;
    m_hWnd = CreateDialog((HINSTANCE)GetWindowLong(hParent, GWL_HINSTANCE),
                          MAKEINTRESOURCE(IDD_OC_BANK), hParent, BankDlgProc);
    GetWindowRect(GetDlgItem(hParent, IDC_OC_PAGE_FRAME), &sRect);
    sTopLeft.x = sRect.left;
    sTopLeft.y = sRect.top;
    sBottomRight.x = sRect.right;
    sBottomRight.y = sRect.bottom;
    ScreenToClient(hParent, &sTopLeft);
    ScreenToClient(hParent, &sBottomRight);
    MoveWindow(m_hWnd, sTopLeft.x, sTopLeft.y, sBottomRight.x - sTopLeft.x,
               sBottomRight.y - sTopLeft.y, TRUE);
}

// FUNCTION: AOA_2_8_0 0x471b40
// ?OnInitDialog@COCBankDlg@@QAEXPAUHWND__@@@Z
void COCBankDlg::OnInitDialog(HWND hWnd)
{
    m_hWnd = hWnd;
    g_pcComm->m_pcOCHdlr->AddListener(this);
    m_hHistoryList = GetDlgItem(m_hWnd, IDC_OC_HISTORY);
    HWND hInventory = GetDlgItem(m_hWnd, IDC_OC_INVENTORY);

    LVCOLUMN sColumn;
    sColumn.mask = LVCF_WIDTH | LVCF_TEXT;
    sColumn.pszText = "Item Name";
    sColumn.cx = 125;
    ListView_InsertColumn(hInventory, 0, &sColumn);
    sColumn.pszText = "Quantity";
    sColumn.cx = 65;
    ListView_InsertColumn(hInventory, 1, &sColumn);

    sColumn.mask = LVCF_WIDTH | LVCF_TEXT;
    sColumn.pszText = "Date";
    sColumn.cx = 70;
    ListView_InsertColumn(m_hHistoryList, 0, &sColumn);
    sColumn.pszText = "Type";
    sColumn.cx = 70;
    ListView_InsertColumn(m_hHistoryList, 1, &sColumn);
    sColumn.pszText = "To/From";
    sColumn.cx = 70;
    ListView_InsertColumn(m_hHistoryList, 2, &sColumn);
    sColumn.pszText = "Item";
    sColumn.cx = 70;
    ListView_InsertColumn(m_hHistoryList, 3, &sColumn);
    sColumn.pszText = "Quantity";
    sColumn.cx = 30;
    ListView_InsertColumn(m_hHistoryList, 4, &sColumn);
    sColumn.pszText = "Price";
    sColumn.cx = 30;
    ListView_InsertColumn(m_hHistoryList, 5, &sColumn);
}

// FUNCTION: AOA_2_8_0 0x471ca0
// ?OnCredits@COCBankDlg@@UAEXPADI@Z
void COCBankDlg::OnCredits(char* pcData, unsigned int uSize)
{
    float* pfCredits = (float*)pcData;
    SetDlgItemInt(m_hWnd, IDC_OC_CREDITS, (UINT)*pfCredits, FALSE);
}

// Sends the credits (expanded in BankDlgProc; its texts show that it stands here).
bool COCBankDlg::Transfer()
{
    char acTo[60];
    int iCredits = GetDlgItemInt(m_hWnd, IDC_OC_AMOUNT, NULL, TRUE);
    GetDlgItemText(m_hWnd, IDC_OC_TRANSFER_TO, acTo, sizeof(acTo));
    if (acTo != NULL)
        g_pcComm->m_pcOCHdlr->TransferCredits(iCredits, g_pcWorld->m_acSelf[0].m_pPlayer->m_dwId, acTo, 0);
    else
    {
        MessageBox(NULL, "Unable to Transfer credits cannot find Player or Squad", "Transaction", MB_OK);
        return false;
    }
    return true;
}

// FUNCTION: AOA_2_8_0 0x471cd0
// ?OnInventory@COCBankDlg@@UAEXPADI@Z
void COCBankDlg::OnInventory(char* pcData, unsigned int uSize)
{
    LVITEM sItem;
    int iItems = uSize / sizeof(SOCInventoryItem);
    g_cLog.Printf("size %d : Length %d : Items %d", sizeof(SOCInventoryItem), uSize, iItems);
    HWND hList = GetDlgItem(m_hWnd, IDC_OC_INVENTORY);
    ListView_DeleteAllItems(hList);
    SOCInventoryItem* psList = (SOCInventoryItem*)pcData;
    for (int i = 0; i < iItems; i++)
    {
        SOCInventoryItem* psEntry = &psList[i];
        memset(&sItem, 0, sizeof(sItem));
        sItem.mask = LVIF_TEXT;
        sItem.iItem = i;
        sItem.iSubItem = 0;
        sItem.pszText = psEntry->m_acName;
        ListView_InsertItem(hList, &sItem);
        ListView_SetItem(hList, &sItem);
        sItem.iSubItem = 1;
        // the original writes the quantity over the name in the reply buffer
        itoa(psEntry->m_iQuantity, sItem.pszText, 10);
        ListView_InsertItem(hList, &sItem);
        ListView_SetItem(hList, &sItem);
    }
}

// FUNCTION: AOA_2_8_0 0x471de0
// ?OnTransactions@COCBankDlg@@UAEXPADI@Z
void COCBankDlg::OnTransactions(char* pcData, unsigned int uSize)
{
    LVITEM sItem;
    char acText[60];
    int iItems = uSize / sizeof(SOCTransaction);
    g_cLog.Printf("size %d : Length %d : Items %d", sizeof(SOCTransaction), uSize, iItems);
    ListView_DeleteAllItems(m_hHistoryList);
    SOCTransaction* psEntry = (SOCTransaction*)pcData;
    for (int i = 0; i < iItems; i++, psEntry++)
    {
        memset(&sItem, 0, sizeof(sItem));
        sItem.mask = LVIF_TEXT;
        sItem.iItem = i;
        sItem.iSubItem = 0;
        sItem.pszText = psEntry->m_acDate;
        ListView_InsertItem(m_hHistoryList, &sItem);
        ListView_SetItem(m_hHistoryList, &sItem);
        switch (psEntry->m_iType)
        {
        case OC_TRANSFER:
            strcpy(acText, "Transfer");
            break;
        case OC_BUY:
            strcpy(acText, "Purchase");
            break;
        case OC_SELL:
            strcpy(acText, "Sale");
            break;
        }
        sItem.iSubItem = 1;
        sItem.pszText = acText;
        ListView_InsertItem(m_hHistoryList, &sItem);
        ListView_SetItem(m_hHistoryList, &sItem);
        sItem.iSubItem = 2;
        sItem.pszText = psEntry->m_acToFrom;
        ListView_InsertItem(m_hHistoryList, &sItem);
        ListView_SetItem(m_hHistoryList, &sItem);
        sItem.iSubItem = 3;
        sItem.pszText = psEntry->m_acItem;
        ListView_InsertItem(m_hHistoryList, &sItem);
        ListView_SetItem(m_hHistoryList, &sItem);
        sItem.iSubItem = 4;
        itoa(psEntry->m_iQuantity, acText, 10);
        sItem.pszText = acText;
        ListView_InsertItem(m_hHistoryList, &sItem);
        ListView_SetItem(m_hHistoryList, &sItem);
        sItem.iSubItem = 5;
        itoa(psEntry->m_iPrice, acText, 10);
        sItem.pszText = acText;
        ListView_InsertItem(m_hHistoryList, &sItem);
        ListView_SetItem(m_hHistoryList, &sItem);
    }
}

void COCBankDlg::OnError(SOCReply* psReply)
{
}

void COCBankDlg::Unknown20(DWORD dwArg)
{
}

// FUNCTION: AOA_2_8_0 0x472040
// ?Hide@COCBankDlg@@QAEXXZ
void COCBankDlg::Hide()
{
    if (m_hWnd)
        ShowWindow(m_hWnd, SW_HIDE);
}

void COCBankDlg::Show()
{
    if (m_hWnd)
        ShowWindow(m_hWnd, SW_SHOW);
}

// FUNCTION: AOA_2_8_0 0x472060
// ?BankDlgProc@@YGHPAUHWND__@@IIJ@Z
BOOL CALLBACK BankDlgProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    WORD wId = LOWORD(wParam);
    WORD wNotify = HIWORD(wParam);
    switch (uMsg)
    {
    case WM_NOTIFY:
        return TRUE;
    case WM_INITDIALOG:
        if (s_pBankDlg != NULL)
            s_pBankDlg->OnInitDialog(hWnd);
        return FALSE;
    case WM_CLOSE:
        return FALSE;
    case WM_SYSCOMMAND:
        if (wParam == SC_CLOSE)
            EndDialog(hWnd, 1);
        return FALSE;
    case WM_COMMAND:
        switch (wId)
        {
        case IDC_OC_TRANSFER:
            if (wNotify == 0 && s_pBankDlg != NULL)
            {
                if (!s_pBankDlg->Transfer())
                    return FALSE;
            }
            break;
        case IDC_OC_SEARCH:
            if (wNotify == 0 && s_pBankDlg != NULL)
            {
                COCNameSearch*& rpc = s_pBankDlg->m_pcNameSearch;
                rpc->Create(NULL, s_pBankDlg->m_hWnd, 0);
                rpc->Show();
            }
            break;
        }
        return FALSE;
    }
    return FALSE;
}
