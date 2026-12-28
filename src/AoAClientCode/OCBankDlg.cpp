// The Outerchange bank page: credits, inventory, transaction history and
// credit transfers. The obj starts at 0x471990.

// the headers below need these first
#include "StdAfx.h"

#include "AoAAssert.hpp"
#include "AoAGame.h"
#include "ClientComm.h"
#include "OCBankDlg.hpp"
#include "TerrainNameTable.hpp"

#define INVENTORYCOLUMN_ITEM 0
#define INVENTORYCOLUMN_QUANTITY 1
#define HISTORYCOLUMN_DATE 0
#define HISTORYCOLUMN_TYPE 1
#define HISTORYCOLUMN_PARTNER 2  // who it went to or came from
#define HISTORYCOLUMN_ITEM 3
#define HISTORYCOLUMN_QUANTITY 4
#define HISTORYCOLUMN_PRICE 5
#define IDC_OC_SEARCH 0x443
#define IDC_OC_AMOUNT 0x474
#define IDC_OC_TRANSFER_TO 0x475
#define IDC_OC_HISTORY 0x49B
#define IDC_BANK_CREDITS 0x4A1
#define IDC_OC_TRANSFER 0x4A5
#define IDC_OC_INVENTORY 0x4F2
#define ITEM_COLUMN_WIDTH 125  // of the inventory
#define QUANTITY_COLUMN_WIDTH 65
#define HISTORY_TEXT_COLUMN_WIDTH 70
#define HISTORY_NUMBER_COLUMN_WIDTH 30

// SYNTHETIC: AOA_2_8_0 0x471990
// $E
// SYNTHETIC: AOA_2_8_0 0x4719B0
// $E
// GLOBAL: AOA_2_8_0 0x5E3820
COCBankDlg g_cOCBankDlg;
// GLOBAL: AOA_2_8_0 0x5E3830
static COCBankDlg* s_pBankDlg = NULL;

BOOL CALLBACK BankDlgProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);

// FUNCTION: AOA_2_8_0 0x4719F0
// ??0COCBankDlg@@QAE@XZ
COCBankDlg::COCBankDlg() {
  m_hWnd = NULL;
  m_pcNameSearch = new COCNameSearch;
}

// FUNCTION: AOA_2_8_0 0x471A50
// ??1COCBankDlg@@QAE@XZ
COCBankDlg::~COCBankDlg() {
  m_hWnd = NULL;
  SAFE_DELETE(m_pcNameSearch);
}

// FUNCTION: AOA_2_8_0 0x471A90
// ?Create@COCBankDlg@@QAEXPAUHINSTANCE__@@PAUHWND__@@H@Z
void COCBankDlg::Create(HINSTANCE hInstance, HWND hParent, int iUnused) {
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

// Sets up the columns of the two lists, the inventory and the history.
// FUNCTION: AOA_2_8_0 0x471B40
// ?OnInitDialog@COCBankDlg@@QAEXPAUHWND__@@@Z
void COCBankDlg::OnInitDialog(HWND hWnd) {
  m_hWnd = hWnd;
  g_pcComm->m_pcOCHdlr->AddListener(this);
  m_hHistoryList = GetDlgItem(m_hWnd, IDC_OC_HISTORY);
  HWND hInventory = GetDlgItem(m_hWnd, IDC_OC_INVENTORY);

  LVCOLUMN sColumn;
  sColumn.mask = LVCF_WIDTH | LVCF_TEXT;
  sColumn.pszText = "Item Name";
  sColumn.cx = ITEM_COLUMN_WIDTH;
  ListView_InsertColumn(hInventory, INVENTORYCOLUMN_ITEM, &sColumn);
  sColumn.pszText = "Quantity";
  sColumn.cx = QUANTITY_COLUMN_WIDTH;
  ListView_InsertColumn(hInventory, INVENTORYCOLUMN_QUANTITY, &sColumn);

  sColumn.mask = LVCF_WIDTH | LVCF_TEXT;
  sColumn.pszText = "Date";
  sColumn.cx = HISTORY_TEXT_COLUMN_WIDTH;
  ListView_InsertColumn(m_hHistoryList, HISTORYCOLUMN_DATE, &sColumn);
  sColumn.pszText = "Type";
  sColumn.cx = HISTORY_TEXT_COLUMN_WIDTH;
  ListView_InsertColumn(m_hHistoryList, HISTORYCOLUMN_TYPE, &sColumn);
  sColumn.pszText = "To/From";
  sColumn.cx = HISTORY_TEXT_COLUMN_WIDTH;
  ListView_InsertColumn(m_hHistoryList, HISTORYCOLUMN_PARTNER, &sColumn);
  sColumn.pszText = "Item";
  sColumn.cx = HISTORY_TEXT_COLUMN_WIDTH;
  ListView_InsertColumn(m_hHistoryList, HISTORYCOLUMN_ITEM, &sColumn);
  sColumn.pszText = "Quantity";
  sColumn.cx = HISTORY_NUMBER_COLUMN_WIDTH;
  ListView_InsertColumn(m_hHistoryList, HISTORYCOLUMN_QUANTITY, &sColumn);
  sColumn.pszText = "Price";
  sColumn.cx = HISTORY_NUMBER_COLUMN_WIDTH;
  ListView_InsertColumn(m_hHistoryList, HISTORYCOLUMN_PRICE, &sColumn);
}

// FUNCTION: AOA_2_8_0 0x471CA0
// ?OnCredits@COCBankDlg@@UAEXPADI@Z
void COCBankDlg::OnCredits(char* pcData, unsigned int uSize) {
  float* pfCredits = (float*)pcData;
  SetDlgItemInt(m_hWnd, IDC_BANK_CREDITS, (UINT)*pfCredits, FALSE);
}

// Sends the credits (expanded in BankDlgProc; its texts show that it stands
// here).
bool COCBankDlg::Transfer() {
  char acTo[OC_NAME_MAX];
  int iCredits = GetDlgItemInt(m_hWnd, IDC_OC_AMOUNT, NULL, TRUE);
  GetDlgItemText(m_hWnd, IDC_OC_TRANSFER_TO, acTo, sizeof(acTo));
  if (acTo != NULL)
    g_pcComm->m_pcOCHdlr->TransferCredits(
        iCredits, g_pcWorld->m_acSelf[0].m_psPlayer->m_dwId, acTo, 0);
  else {
    MessageBox(NULL, "Unable to Transfer credits cannot find Player or Squad",
               "Transaction", MB_OK);
    return false;
  }
  return true;
}

// FUNCTION: AOA_2_8_0 0x471CD0
// ?OnInventory@COCBankDlg@@UAEXPADI@Z
void COCBankDlg::OnInventory(char* pcData, unsigned int uSize) {
  LVITEM sItem;
  int iItems = uSize / sizeof(SOCInventoryItem);
  g_cLog.Printf("size %d : Length %d : Items %d", sizeof(SOCInventoryItem),
                uSize, iItems);
  HWND hList = GetDlgItem(m_hWnd, IDC_OC_INVENTORY);
  ListView_DeleteAllItems(hList);
  SOCInventoryItem* psList = (SOCInventoryItem*)pcData;
  for (int i = 0; i < iItems; i++) {
    SOCInventoryItem* psEntry = &psList[i];
    memset(&sItem, 0, sizeof(sItem));
    sItem.mask = LVIF_TEXT;
    sItem.iItem = i;
    sItem.iSubItem = INVENTORYCOLUMN_ITEM;
    sItem.pszText = psEntry->m_acName;
    ListView_InsertItem(hList, &sItem);
    ListView_SetItem(hList, &sItem);
    sItem.iSubItem = INVENTORYCOLUMN_QUANTITY;
    // the original writes the quantity over the name in the reply buffer
    itoa(psEntry->m_iQuantity, sItem.pszText, DECIMAL_RADIX);
    ListView_InsertItem(hList, &sItem);
    ListView_SetItem(hList, &sItem);
  }
}

// Lists the transactions: transfers, purchases and sales.
// FUNCTION: AOA_2_8_0 0x471DE0
// ?OnTransactions@COCBankDlg@@UAEXPADI@Z
void COCBankDlg::OnTransactions(char* pcData, unsigned int uSize) {
  LVITEM sItem;
  char acText[OC_NAME_MAX];
  int iItems = uSize / sizeof(SOCTransaction);
  g_cLog.Printf("size %d : Length %d : Items %d", sizeof(SOCTransaction), uSize,
                iItems);
  ListView_DeleteAllItems(m_hHistoryList);
  SOCTransaction* psEntry = (SOCTransaction*)pcData;
  for (int i = 0; i < iItems; i++, psEntry++) {
    memset(&sItem, 0, sizeof(sItem));
    sItem.mask = LVIF_TEXT;
    sItem.iItem = i;
    sItem.iSubItem = HISTORYCOLUMN_DATE;
    sItem.pszText = psEntry->m_acDate;
    ListView_InsertItem(m_hHistoryList, &sItem);
    ListView_SetItem(m_hHistoryList, &sItem);
    switch (psEntry->m_iType) {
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
    sItem.iSubItem = HISTORYCOLUMN_TYPE;
    sItem.pszText = acText;
    ListView_InsertItem(m_hHistoryList, &sItem);
    ListView_SetItem(m_hHistoryList, &sItem);
    sItem.iSubItem = HISTORYCOLUMN_PARTNER;
    sItem.pszText = psEntry->m_acToFrom;
    ListView_InsertItem(m_hHistoryList, &sItem);
    ListView_SetItem(m_hHistoryList, &sItem);
    sItem.iSubItem = HISTORYCOLUMN_ITEM;
    sItem.pszText = psEntry->m_acItem;
    ListView_InsertItem(m_hHistoryList, &sItem);
    ListView_SetItem(m_hHistoryList, &sItem);
    sItem.iSubItem = HISTORYCOLUMN_QUANTITY;
    itoa(psEntry->m_iQuantity, acText, DECIMAL_RADIX);
    sItem.pszText = acText;
    ListView_InsertItem(m_hHistoryList, &sItem);
    ListView_SetItem(m_hHistoryList, &sItem);
    sItem.iSubItem = HISTORYCOLUMN_PRICE;
    itoa(psEntry->m_iPrice, acText, DECIMAL_RADIX);
    sItem.pszText = acText;
    ListView_InsertItem(m_hHistoryList, &sItem);
    ListView_SetItem(m_hHistoryList, &sItem);
  }
}

void COCBankDlg::OnError(SOCReply* psReply) {}

void COCBankDlg::OnUnusedEvent(DWORD dwUnused) {}

// FUNCTION: AOA_2_8_0 0x472040
// ?Hide@COCBankDlg@@QAEXXZ
void COCBankDlg::Hide() {
  if (m_hWnd) ShowWindow(m_hWnd, SW_HIDE);
}

void COCBankDlg::Show() {
  if (m_hWnd) ShowWindow(m_hWnd, SW_SHOW);
}

// FUNCTION: AOA_2_8_0 0x472060
// ?BankDlgProc@@YGHPAUHWND__@@IIJ@Z
BOOL CALLBACK BankDlgProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
  WORD wId = LOWORD(wParam);
  WORD wNotify = HIWORD(wParam);
  switch (uMsg) {
    case WM_NOTIFY:
      return TRUE;
    case WM_INITDIALOG:
      if (s_pBankDlg != NULL) s_pBankDlg->OnInitDialog(hWnd);
      return FALSE;
    case WM_CLOSE:
      return FALSE;
    case WM_SYSCOMMAND:
      if (wParam == SC_CLOSE) EndDialog(hWnd, 1);
      return FALSE;
    case WM_COMMAND:
      switch (wId) {
        case IDC_OC_TRANSFER:
          if (wNotify == BN_CLICKED && s_pBankDlg != NULL) {
            if (!s_pBankDlg->Transfer()) return FALSE;
          }
          break;
        case IDC_OC_SEARCH:
          if (wNotify == BN_CLICKED && s_pBankDlg != NULL) {
            COCNameSearch*& rpcNameSearch = s_pBankDlg->m_pcNameSearch;
            rpcNameSearch->Create(NULL, s_pBankDlg->m_hWnd, 0);
            rpcNameSearch->Show();
          }
          break;
      }
      return FALSE;
  }
  return FALSE;
}
