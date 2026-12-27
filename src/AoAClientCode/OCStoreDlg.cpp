#line 2 "D:\\dv\\aoa\\src\\AoAClientCode\\OCStoreDlg.cpp"
// D:\dv\aoa\src\AoAClientCode\OCStoreDlg.cpp: the Outerchange store page.
#include <sys/stat.h>       // not used here, it only sets the number of declarations (docs/pch.md)
#include "StdAfx.h"
#include "AoAGame.h"
#include "ClientComm.h"
#include "AoAAssert.hpp"
#include "OCStoreDlg.hpp"
// decides the order of two register reloads.
#include "KeyMgr.hpp"

#define IDC_OC_QUANTITY     0x473
#define IDC_OC_DESCRIPTION  0x474
#define IDC_OC_CREDITS      0x475
#define IDC_OC_TAB          0x498
#define IDC_OC_SHIPS        0x49b
#define IDC_OC_MISSILES     0x49c
#define IDC_OC_PODS         0x49d
#define IDC_OC_OWNED        0x49e
#define IDC_OC_GUNS         0x49f
#define IDC_OC_PAGE_FRAME   0x49e       // on the parent: where the page goes
#define IDC_OC_BUY          0x4aa
#define IDC_OC_SELL         0x4ab
#define IDC_OC_ICON         0x4ac
#define IDC_OC_ITEM         0x4ad
#define IDC_OC_PRICE        0x4ae
#define IDC_OC_ITEM2        0x4af
#define IDC_OC_TOTAL        0x4b0

// GLOBAL: AOA_2_8_0 0x5e383c
static COCStoreDlg* s_pStoreDlg;

BOOL CALLBACK StoreDlgProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);

// FUNCTION: AOA_2_8_0 0x475800
// ??0COCStoreDlg@@QAE@XZ
COCStoreDlg::COCStoreDlg()
{
    LOGFONT sFont;
    m_hWnd = NULL;
    m_hIconBitmap = NULL;
    m_hIconDC = NULL;
    m_hTab = NULL;
    m_hShipList = NULL;
    m_hMissileList = NULL;
    m_hPodList = NULL;
    m_hGunList = NULL;
    s_pStoreDlg = this;
    sFont.lfHeight = 12;
    sFont.lfWidth = 0;
    sFont.lfCharSet = 0;
    sFont.lfClipPrecision = 0;
    sFont.lfEscapement = 0;
    strcpy(sFont.lfFaceName, "Georgia");
    sFont.lfItalic = FALSE;
    sFont.lfStrikeOut = FALSE;
    sFont.lfUnderline = FALSE;
    sFont.lfOrientation = 0;
    sFont.lfOutPrecision = 0;
    sFont.lfPitchAndFamily = 0;
    sFont.lfQuality = 0;
    sFont.lfWeight = FW_NORMAL;
    m_hFont = CreateFontIndirect(&sFont);
}

// FUNCTION: AOA_2_8_0 0x475910
// ??1COCStoreDlg@@QAE@XZ
COCStoreDlg::~COCStoreDlg()
{
    Close();
    m_hWnd = NULL;
    m_cShips.Empty();
    m_cMissiles.Empty();
    m_cPods.Empty();
    m_cOwned.Empty();
    m_cGuns.Empty();
}

// FUNCTION: AOA_2_8_0 0x475a20
// ?FreeGdi@COCStoreDlg@@QAEXXZ
void COCStoreDlg::FreeGdi()
{
    if (m_hIconDC)
    {
        DeleteDC(m_hIconDC);
        m_hIconDC = NULL;
    }
    if (m_hIconBitmap)
    {
        DeleteObject(m_hIconBitmap);
        m_hIconBitmap = NULL;
    }
    if (m_hFont)
        DeleteObject(m_hFont);
}

// FUNCTION: AOA_2_8_0 0x475a70
// ?Create@COCStoreDlg@@QAEXPAUHINSTANCE__@@PAUHWND__@@H@Z
void COCStoreDlg::Create(HINSTANCE hInstance, HWND hParent, int iArg)
{
    RECT sRect;
    POINT sTopLeft, sBottomRight;
    s_pStoreDlg = this;
    m_hWnd = CreateDialog((HINSTANCE)GetWindowLong(hParent, GWL_HINSTANCE),
                          MAKEINTRESOURCE(IDD_OC_STORE), hParent, StoreDlgProc);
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

// FUNCTION: AOA_2_8_0 0x475b20
// ?OnInitDialog@COCStoreDlg@@QAEXPAUHWND__@@@Z
void COCStoreDlg::OnInitDialog(HWND hWnd)
{
    TCITEM sTab;
    LVCOLUMN sColumn;
    if (m_hWnd && m_hIconDC)
        ReleaseDC(m_hWnd, m_hIconDC);
    m_hWnd = hWnd;
    g_pcComm->m_pcOCHdlr->AddListener(this);
    m_hTab = GetDlgItem(m_hWnd, IDC_OC_TAB);
    m_hDescription = GetDlgItem(m_hWnd, IDC_OC_DESCRIPTION);

    memset(&sTab, 0, sizeof(sTab));
    sTab.mask = TCIF_TEXT | TCIF_PARAM;
    sTab.pszText = "Ships";
    sTab.lParam = 1;
    TabCtrl_InsertItem(m_hTab, 0, &sTab);
    memset(&sTab, 0, sizeof(sTab));
    sTab.mask = TCIF_TEXT | TCIF_PARAM;
    sTab.pszText = "Missiles";
    sTab.lParam = 2;
    TabCtrl_InsertItem(m_hTab, 1, &sTab);
    memset(&sTab, 0, sizeof(sTab));
    sTab.mask = TCIF_TEXT | TCIF_PARAM;
    sTab.pszText = "Pods";
    sTab.lParam = 3;
    TabCtrl_InsertItem(m_hTab, 2, &sTab);
    memset(&sTab, 0, sizeof(sTab));
    sTab.mask = TCIF_TEXT | TCIF_PARAM;
    sTab.pszText = "Guns";
    sTab.lParam = 4;
    TabCtrl_InsertItem(m_hTab, 3, &sTab);
    memset(&sTab, 0, sizeof(sTab));
    sTab.mask = TCIF_TEXT | TCIF_PARAM;
    sTab.pszText = "Sell";
    sTab.lParam = 5;
    TabCtrl_InsertItem(m_hTab, 4, &sTab);

    m_hShipList = GetDlgItem(m_hWnd, IDC_OC_SHIPS);
    m_hMissileList = GetDlgItem(m_hWnd, IDC_OC_MISSILES);
    m_hPodList = GetDlgItem(m_hWnd, IDC_OC_PODS);
    m_hGunList = GetDlgItem(m_hWnd, IDC_OC_GUNS);
    m_hOwnedList = GetDlgItem(m_hWnd, IDC_OC_OWNED);

    sColumn.mask = LVCF_WIDTH | LVCF_TEXT;
    sColumn.pszText = "Item Name";
    sColumn.cx = 150;
    ListView_InsertColumn(m_hShipList, 0, &sColumn);
    sColumn.pszText = "Quantity";
    sColumn.cx = 100;
    ListView_InsertColumn(m_hShipList, 1, &sColumn);
    sColumn.pszText = "Selling Price";
    sColumn.cx = 100;
    ListView_InsertColumn(m_hShipList, 2, &sColumn);
    sColumn.mask = LVCF_WIDTH | LVCF_TEXT;
    sColumn.pszText = "Item Name";
    sColumn.cx = 150;
    ListView_InsertColumn(m_hMissileList, 0, &sColumn);
    sColumn.pszText = "Quantity";
    sColumn.cx = 100;
    ListView_InsertColumn(m_hMissileList, 1, &sColumn);
    sColumn.pszText = "Selling Price";
    sColumn.cx = 100;
    ListView_InsertColumn(m_hMissileList, 2, &sColumn);
    sColumn.mask = LVCF_WIDTH | LVCF_TEXT;
    sColumn.pszText = "Item Name";
    sColumn.cx = 150;
    ListView_InsertColumn(m_hPodList, 0, &sColumn);
    sColumn.pszText = "Quantity";
    sColumn.cx = 100;
    ListView_InsertColumn(m_hPodList, 1, &sColumn);
    sColumn.pszText = "Selling Price";
    sColumn.cx = 100;
    ListView_InsertColumn(m_hPodList, 2, &sColumn);
    sColumn.mask = LVCF_WIDTH | LVCF_TEXT;
    sColumn.pszText = "Item Name";
    sColumn.cx = 150;
    ListView_InsertColumn(m_hGunList, 0, &sColumn);
    sColumn.pszText = "Quantity";
    sColumn.cx = 100;
    ListView_InsertColumn(m_hGunList, 1, &sColumn);
    sColumn.pszText = "Selling Price";
    sColumn.cx = 100;
    ListView_InsertColumn(m_hGunList, 2, &sColumn);
    sColumn.mask = LVCF_WIDTH | LVCF_TEXT;
    sColumn.pszText = "Item Name";
    sColumn.cx = 150;
    ListView_InsertColumn(m_hOwnedList, 0, &sColumn);
    sColumn.pszText = "Quantity";
    sColumn.cx = 100;
    ListView_InsertColumn(m_hOwnedList, 1, &sColumn);
    sColumn.pszText = "Buying Price";
    sColumn.cx = 100;
    ListView_InsertColumn(m_hOwnedList, 2, &sColumn);
}

// FUNCTION: AOA_2_8_0 0x475f00
// ?OnError@COCStoreDlg@@UAEXPAUSOCReply@@@Z
void COCStoreDlg::OnError(SOCReply* psReply)
{
    MessageBox(NULL, "ERROR: Unable to Process Transaction", "Error", MB_OK);
}

// FUNCTION: AOA_2_8_0 0x475f20
// ?OnCredits@COCStoreDlg@@UAEXPADI@Z
void COCStoreDlg::OnCredits(char* pcData, unsigned int uSize)
{
    float* pfCredits = (float*)pcData;
    SetDlgItemInt(m_hWnd, IDC_OC_CREDITS, (UINT)*pfCredits, FALSE);
}

// FUNCTION: AOA_2_8_0 0x475f50
// ?OnOwned@COCStoreDlg@@UAEXPADI@Z
void COCStoreDlg::OnOwned(char* pcData, unsigned int uSize)
{
    int iItems = uSize / sizeof(SOCInventoryItem);
    g_cLog.Printf("size %d : Length %d : Items %d", sizeof(SOCInventoryItem), uSize, iItems);
    m_cOwned.Empty();
    ListView_DeleteAllItems(m_hOwnedList);
    SOCInventoryItem* psItems = (SOCInventoryItem*)pcData;
    for (int i = 0; i < iItems; i++)
    {
        SOCStoreItem* psNew = new SOCStoreItem;
        m_cOwned.Add(1, &psNew);
        strcpy(psNew->m_acBitmap, psItems[i].m_acBitmap);
        strcpy(psNew->m_acDescription, psItems[i].m_acDescription);
        float fDiscount = psItems[i].m_fDiscount;
        DWORD dwStock = psItems[i].m_dwStock;
        DWORD dwPrice = psItems[i].m_dwPrice;
        DWORD dwFullStock = psItems[i].m_dwFullStock;
        if (dwStock == 0)
            fDiscount = fDiscount * 2;
        else if (dwFullStock / dwStock > 4)
            fDiscount = fDiscount * 2;
        else
            fDiscount = dwFullStock * fDiscount / (dwStock * 2);
        LVITEM sItem;
        memset(&sItem, 0, sizeof(sItem));
        sItem.mask = LVIF_TEXT;
        sItem.iItem = i;
        sItem.iSubItem = 0;
        sItem.pszText = psItems[i].m_acName;
        ListView_InsertItem(m_hOwnedList, &sItem);
        ListView_SetItem(m_hOwnedList, &sItem);
        sItem.iSubItem = 1;
        // the original writes the numbers over the name in the reply buffer
        itoa(psItems[i].m_iQuantity, sItem.pszText, 10);
        ListView_InsertItem(m_hOwnedList, &sItem);
        ListView_SetItem(m_hOwnedList, &sItem);
        sItem.iSubItem = 2;
        itoa((int)((float)dwPrice - (dwPrice * fDiscount)), sItem.pszText, 10);
        ListView_InsertItem(m_hOwnedList, &sItem);
        ListView_SetItem(m_hOwnedList, &sItem);
    }
}

// FUNCTION: AOA_2_8_0 0x476260
// ?OnStoreShips@COCStoreDlg@@UAEXPADI@Z
void COCStoreDlg::OnStoreShips(char* pcData, unsigned int uSize)
{
    int iSkipped = 0;
    int iItems = uSize / sizeof(SOCInventoryItem);
    g_cLog.Printf("size %d : Length %d : Items %d", sizeof(SOCInventoryItem), uSize, iItems);
    m_cShips.Empty();
    ListView_DeleteAllItems(m_hShipList);
    SOCInventoryItem* psItems = (SOCInventoryItem*)pcData;
    for (int i = 0; i < iItems; i++)
    {
        if (psItems[i].m_dwFullStock != 0)
        {
            SOCStoreItem* psNew = new SOCStoreItem;
            m_cShips.Add(1, &psNew);
            strcpy(psNew->m_acBitmap, psItems[i].m_acBitmap);
            strcpy(psNew->m_acDescription, psItems[i].m_acDescription);
            DWORD dwStock = psItems[i].m_dwStock;
            DWORD dwFullStock = psItems[i].m_dwFullStock;
            DWORD dwPrice = psItems[i].m_dwPrice;
            int iPrice;
            if (dwStock != 0)
            {
                if (dwFullStock / dwStock > 4)
                    iPrice = dwPrice * 2;
                else
                    iPrice = (int)(dwPrice * ((float)dwFullStock / (float)dwStock * 0.5f));
            }
            else
                iPrice = 0;
            LVITEM sItem;
            memset(&sItem, 0, sizeof(sItem));
            sItem.mask = LVIF_TEXT;
            sItem.iItem = i - iSkipped;
            sItem.iSubItem = 0;
            sItem.pszText = psItems[i].m_acName;
            ListView_InsertItem(m_hShipList, &sItem);
            ListView_SetItem(m_hShipList, &sItem);
            sItem.iSubItem = 1;
            // the original writes the numbers over the name in the reply buffer
            itoa(psItems[i].m_dwStock, sItem.pszText, 10);
            ListView_InsertItem(m_hShipList, &sItem);
            ListView_SetItem(m_hShipList, &sItem);
            sItem.iSubItem = 2;
            itoa(iPrice, sItem.pszText, 10);
            ListView_InsertItem(m_hShipList, &sItem);
            ListView_SetItem(m_hShipList, &sItem);
        }
        else
            iSkipped++;
    }
}

// FUNCTION: AOA_2_8_0 0x476580
// ?OnStoreMissiles@COCStoreDlg@@UAEXPADI@Z
void COCStoreDlg::OnStoreMissiles(char* pcData, unsigned int uSize)
{
    int iSkipped = 0;
    int iItems = uSize / sizeof(SOCInventoryItem);
    g_cLog.Printf("size %d : Length %d : Items %d", sizeof(SOCInventoryItem), uSize, iItems);
    m_cMissiles.Empty();
    ListView_DeleteAllItems(m_hMissileList);
    SOCInventoryItem* psItems = (SOCInventoryItem*)pcData;
    for (int i = 0; i < iItems; i++)
    {
        if (psItems[i].m_dwFullStock != 0)
        {
            DWORD dwStock = psItems[i].m_dwStock;
            DWORD dwFullStock = psItems[i].m_dwFullStock;
            DWORD dwPrice = psItems[i].m_dwPrice;
            int iPrice;
            if (dwStock != 0)
            {
                if (dwFullStock / dwStock > 4)
                    iPrice = dwPrice * 2;
                else
                    iPrice = (int)(dwPrice * ((float)dwFullStock / (float)dwStock * 0.5f));
            }
            else
                iPrice = 0;
            SOCStoreItem* psNew = new SOCStoreItem;
            m_cMissiles.Add(1, &psNew);
            strcpy(psNew->m_acBitmap, psItems[i].m_acBitmap);
            strcpy(psNew->m_acDescription, psItems[i].m_acDescription);
            LVITEM sItem;
            memset(&sItem, 0, sizeof(sItem));
            sItem.mask = LVIF_TEXT;
            sItem.iItem = i - iSkipped;
            sItem.iSubItem = 0;
            sItem.pszText = psItems[i].m_acName;
            ListView_InsertItem(m_hMissileList, &sItem);
            ListView_SetItem(m_hMissileList, &sItem);
            sItem.iSubItem = 1;
            // the original writes the numbers over the name in the reply buffer
            itoa(psItems[i].m_dwStock, sItem.pszText, 10);
            ListView_InsertItem(m_hMissileList, &sItem);
            ListView_SetItem(m_hMissileList, &sItem);
            sItem.iSubItem = 2;
            itoa(iPrice, sItem.pszText, 10);
            ListView_InsertItem(m_hMissileList, &sItem);
            ListView_SetItem(m_hMissileList, &sItem);
        }
        else
            iSkipped++;
    }
}

// FUNCTION: AOA_2_8_0 0x4768a0
// ?OnStorePods@COCStoreDlg@@UAEXPADI@Z
void COCStoreDlg::OnStorePods(char* pcData, unsigned int uSize)
{
    int iSkipped = 0;
    int iItems = uSize / sizeof(SOCInventoryItem);
    g_cLog.Printf("size %d : Length %d : Items %d", sizeof(SOCInventoryItem), uSize, iItems);
    m_cPods.Empty();
    ListView_DeleteAllItems(m_hPodList);
    SOCInventoryItem* psItems = (SOCInventoryItem*)pcData;
    for (int i = 0; i < iItems; i++)
    {
        if (psItems[i].m_dwFullStock != 0)
        {
            DWORD dwStock = psItems[i].m_dwStock;
            DWORD dwFullStock = psItems[i].m_dwFullStock;
            DWORD dwPrice = psItems[i].m_dwPrice;
            int iPrice;
            if (dwStock != 0)
            {
                if (dwFullStock / dwStock > 4)
                    iPrice = dwPrice * 2;
                else
                    iPrice = (int)(dwPrice * ((float)dwFullStock / (float)dwStock * 0.5f));
            }
            else
                iPrice = 0;
            SOCStoreItem* psNew = new SOCStoreItem;
            memset(psNew, 0, sizeof(*psNew));
            m_cPods.Add(1, &psNew);
            strcpy(psNew->m_acBitmap, psItems[i].m_acBitmap);
            strcpy(psNew->m_acDescription, psItems[i].m_acDescription);
            LVITEM sItem;
            memset(&sItem, 0, sizeof(sItem));
            sItem.mask = LVIF_TEXT;
            sItem.iItem = i - iSkipped;
            sItem.iSubItem = 0;
            sItem.pszText = psItems[i].m_acName;
            ListView_InsertItem(m_hPodList, &sItem);
            ListView_SetItem(m_hPodList, &sItem);
            sItem.iSubItem = 1;
            // the original writes the numbers over the name in the reply buffer
            itoa(psItems[i].m_dwStock, sItem.pszText, 10);
            ListView_InsertItem(m_hPodList, &sItem);
            ListView_SetItem(m_hPodList, &sItem);
            sItem.iSubItem = 2;
            itoa(iPrice, sItem.pszText, 10);
            ListView_InsertItem(m_hPodList, &sItem);
            ListView_SetItem(m_hPodList, &sItem);
        }
        else
            iSkipped++;
    }
}

// FUNCTION: AOA_2_8_0 0x476bd0
// ?OnStoreGuns@COCStoreDlg@@UAEXPADI@Z
void COCStoreDlg::OnStoreGuns(char* pcData, unsigned int uSize)
{
    int iSkipped = 0;
    int iItems = uSize / sizeof(SOCInventoryItem);
    g_cLog.Printf("size %d : Length %d : Items %d", sizeof(SOCInventoryItem), uSize, iItems);
    m_cGuns.Empty();
    ListView_DeleteAllItems(m_hGunList);
    SOCInventoryItem* psItems = (SOCInventoryItem*)pcData;
    for (int i = 0; i < iItems; i++)
    {
        if (psItems[i].m_dwFullStock != 0)
        {
            DWORD dwStock = psItems[i].m_dwStock;
            DWORD dwFullStock = psItems[i].m_dwFullStock;
            DWORD dwPrice = psItems[i].m_dwPrice;
            int iPrice;
            if (dwStock != 0)
            {
                if (dwFullStock / dwStock > 4)
                    iPrice = dwPrice * 2;
                else
                    iPrice = (int)(dwPrice * ((float)dwFullStock / (float)dwStock * 0.5f));
            }
            else
                iPrice = 0;
            SOCStoreItem* psNew = new SOCStoreItem;
            m_cGuns.Add(1, &psNew);
            strcpy(psNew->m_acBitmap, psItems[i].m_acBitmap);
            strcpy(psNew->m_acDescription, psItems[i].m_acDescription);
            LVITEM sItem;
            memset(&sItem, 0, sizeof(sItem));
            sItem.mask = LVIF_TEXT;
            sItem.iItem = i - iSkipped;
            sItem.iSubItem = 0;
            sItem.pszText = psItems[i].m_acName;
            ListView_InsertItem(m_hGunList, &sItem);
            ListView_SetItem(m_hGunList, &sItem);
            sItem.iSubItem = 1;
            // the original writes the numbers over the name in the reply buffer
            itoa(psItems[i].m_dwStock, sItem.pszText, 10);
            ListView_InsertItem(m_hGunList, &sItem);
            ListView_SetItem(m_hGunList, &sItem);
            sItem.iSubItem = 2;
            itoa(iPrice, sItem.pszText, 10);
            ListView_InsertItem(m_hGunList, &sItem);
            ListView_SetItem(m_hGunList, &sItem);
        }
        else
            iSkipped++;
    }
}

void COCStoreDlg::MakeIconDC(HDC hDC)
{
#line 597
    AOA_ASSERT(m_hIconBitmap);
    if (m_hWnd && m_hIconDC)
        DeleteDC(m_hIconDC);
    m_hIconDC = CreateCompatibleDC(hDC);
    SelectObject(m_hIconDC, m_hIconBitmap);
}

// FUNCTION: AOA_2_8_0 0x476f00
// ?DrawIcon@COCStoreDlg@@QAEXXZ
void COCStoreDlg::DrawIcon()
{
    if (m_hIconBitmap)
    {
        HDC hDC = GetDC(GetDlgItem(m_hWnd, IDC_OC_ICON));
        if (!m_hIconDC)
            s_pStoreDlg->MakeIconDC(hDC);
        RECT sRect;
        POINT sTopLeft, sBottomRight;
        HWND hRectWnd = GetDlgItem(m_hWnd, IDC_OC_ICON);
#line 619
        AOA_ASSERT(hRectWnd);
        GetWindowRect(hRectWnd, &sRect);
        sTopLeft.x = sRect.left;
        sTopLeft.y = sRect.top;
        sBottomRight.x = sRect.right;
        sBottomRight.y = sRect.bottom;
        ScreenToClient(m_hWnd, &sTopLeft);
        ScreenToClient(m_hWnd, &sBottomRight);
        BitBlt(hDC, 1, 1, 128, 128, s_pStoreDlg->m_hIconDC, 0, 0, SRCCOPY);
        ReleaseDC(m_hWnd, hDC);
    }
}

// FUNCTION: AOA_2_8_0 0x477070
// ?ShowItem@COCStoreDlg@@QAEXHH@Z
void COCStoreDlg::ShowItem(int iItem, int iTab)
{
    LVITEM sItem;
    char acName[60];
    char acPrice[60];
    HWND hList;
    switch (iTab)
    {
    case OC_TAB_SHIPS:    hList = m_hShipList; break;
    case OC_TAB_MISSILES: hList = m_hMissileList; break;
    case OC_TAB_PODS:     hList = m_hPodList; break;
    case OC_TAB_GUNS:     hList = m_hGunList; break;
    case OC_TAB_SELL:     hList = m_hOwnedList; break;
    }
    memset(&sItem, 0, sizeof(sItem));
    sItem.mask = LVIF_TEXT | LVIF_PARAM;
    sItem.iItem = iItem;
    sItem.iSubItem = 0;
    sItem.cchTextMax = sizeof(acName);
    sItem.pszText = acName;
    ListView_GetItem(hList, &sItem);
    SetDlgItemText(m_hWnd, IDC_OC_ITEM, acName);
    SetDlgItemText(m_hWnd, IDC_OC_ITEM2, acName);
    sItem.iSubItem = 2;
    sItem.pszText = acPrice;
    ListView_GetItem(hList, &sItem);
    SetDlgItemInt(m_hWnd, IDC_OC_TOTAL, GetDlgItemInt(m_hWnd, IDC_OC_QUANTITY, NULL, FALSE) * atoi(acPrice), FALSE);
    SetDlgItemInt(m_hWnd, IDC_OC_PRICE, atoi(acPrice), FALSE);
    switch (iTab)
    {
    case OC_TAB_SHIPS:
        LoadIcon(m_cShips[iItem]->m_acBitmap);
        SendMessage(GetDlgItem(m_hWnd, IDC_OC_DESCRIPTION), WM_SETTEXT, 0, (LPARAM)m_cShips[iItem]->m_acDescription);
        break;
    case OC_TAB_MISSILES:
        LoadIcon(m_cMissiles[iItem]->m_acBitmap);
        SendMessage(GetDlgItem(m_hWnd, IDC_OC_DESCRIPTION), WM_SETTEXT, 0, (LPARAM)m_cMissiles[iItem]->m_acDescription);
        break;
    case OC_TAB_PODS:
        LoadIcon(m_cPods[iItem]->m_acBitmap);
        SendMessage(GetDlgItem(m_hWnd, IDC_OC_DESCRIPTION), WM_SETTEXT, 0, (LPARAM)m_cPods[iItem]->m_acDescription);
        break;
    case OC_TAB_GUNS:
        LoadIcon(m_cGuns[iItem]->m_acBitmap);
        SendMessage(GetDlgItem(m_hWnd, IDC_OC_DESCRIPTION), WM_SETTEXT, 0, (LPARAM)m_cGuns[iItem]->m_acDescription);
        break;
    case OC_TAB_SELL:
        LoadIcon(m_cOwned[iItem]->m_acBitmap);
        SendMessage(GetDlgItem(m_hWnd, IDC_OC_DESCRIPTION), WM_SETTEXT, 0, (LPARAM)m_cOwned[iItem]->m_acDescription);
        break;
    }
    RedrawWindow(m_hWnd, NULL, NULL, RDW_INVALIDATE | RDW_UPDATENOW);
}

// FUNCTION: AOA_2_8_0 0x477340
// ?ShowShips@COCStoreDlg@@QAEXXZ
void COCStoreDlg::ShowShips()
{
    ListView_SetItemState(m_hShipList, 1, LVIS_FOCUSED | LVIS_SELECTED, 0xf);
    ListView_SetItemState(m_hShipList, 0, LVIS_FOCUSED | LVIS_SELECTED, 0xf);
    ShowWindow(m_hGunList, SW_HIDE);
    ShowWindow(m_hPodList, SW_HIDE);
    ShowWindow(m_hShipList, SW_SHOW);
    ShowWindow(m_hMissileList, SW_HIDE);
    ShowWindow(m_hOwnedList, SW_HIDE);
    EnableWindow(GetDlgItem(m_hWnd, IDC_OC_BUY), TRUE);
    EnableWindow(GetDlgItem(m_hWnd, IDC_OC_SELL), FALSE);
    EnableWindow(GetDlgItem(m_hWnd, IDC_OC_QUANTITY), FALSE);
    ShowWindow(GetDlgItem(m_hWnd, IDC_OC_BUY), SW_SHOWNORMAL);
    ShowWindow(GetDlgItem(m_hWnd, IDC_OC_SELL), SW_HIDE);
    SetDlgItemInt(m_hWnd, IDC_OC_QUANTITY, 1, FALSE);
}

// FUNCTION: AOA_2_8_0 0x477440
// ?ShowPods@COCStoreDlg@@QAEXXZ
void COCStoreDlg::ShowPods()
{
    ListView_SetItemState(m_hPodList, 1, LVIS_FOCUSED | LVIS_SELECTED, 0xf);
    ListView_SetItemState(m_hPodList, 0, LVIS_FOCUSED | LVIS_SELECTED, 0xf);
    ShowWindow(m_hGunList, SW_HIDE);
    ShowWindow(m_hPodList, SW_SHOW);
    ShowWindow(m_hShipList, SW_HIDE);
    ShowWindow(m_hMissileList, SW_HIDE);
    ShowWindow(m_hOwnedList, SW_HIDE);
    EnableWindow(GetDlgItem(m_hWnd, IDC_OC_BUY), TRUE);
    EnableWindow(GetDlgItem(m_hWnd, IDC_OC_SELL), FALSE);
    EnableWindow(GetDlgItem(m_hWnd, IDC_OC_QUANTITY), TRUE);
    ShowWindow(GetDlgItem(m_hWnd, IDC_OC_BUY), SW_SHOWNORMAL);
    ShowWindow(GetDlgItem(m_hWnd, IDC_OC_SELL), SW_HIDE);
    SetDlgItemInt(m_hWnd, IDC_OC_QUANTITY, 1, FALSE);
}

// FUNCTION: AOA_2_8_0 0x477540
// ?ShowGuns@COCStoreDlg@@QAEXXZ
void COCStoreDlg::ShowGuns()
{
    ListView_SetItemState(m_hGunList, 1, LVIS_FOCUSED | LVIS_SELECTED, 0xf);
    ListView_SetItemState(m_hGunList, 0, LVIS_FOCUSED | LVIS_SELECTED, 0xf);
    ShowWindow(m_hGunList, SW_SHOW);
    ShowWindow(m_hPodList, SW_HIDE);
    ShowWindow(m_hShipList, SW_HIDE);
    ShowWindow(m_hMissileList, SW_HIDE);
    ShowWindow(m_hOwnedList, SW_HIDE);
    EnableWindow(GetDlgItem(m_hWnd, IDC_OC_BUY), TRUE);
    EnableWindow(GetDlgItem(m_hWnd, IDC_OC_SELL), FALSE);
    EnableWindow(GetDlgItem(m_hWnd, IDC_OC_QUANTITY), TRUE);
    ShowWindow(GetDlgItem(m_hWnd, IDC_OC_BUY), SW_SHOWNORMAL);
    ShowWindow(GetDlgItem(m_hWnd, IDC_OC_SELL), SW_HIDE);
    SetDlgItemInt(m_hWnd, IDC_OC_QUANTITY, 1, FALSE);
}

// FUNCTION: AOA_2_8_0 0x477640
// ?ShowMissiles@COCStoreDlg@@QAEXXZ
void COCStoreDlg::ShowMissiles()
{
    ListView_SetItemState(m_hMissileList, 1, LVIS_FOCUSED | LVIS_SELECTED, 0xf);
    ListView_SetItemState(m_hMissileList, 0, LVIS_FOCUSED | LVIS_SELECTED, 0xf);
    ShowWindow(m_hGunList, SW_HIDE);
    ShowWindow(m_hPodList, SW_HIDE);
    ShowWindow(m_hShipList, SW_HIDE);
    ShowWindow(m_hMissileList, SW_SHOW);
    ShowWindow(m_hOwnedList, SW_HIDE);
    EnableWindow(GetDlgItem(m_hWnd, IDC_OC_BUY), TRUE);
    EnableWindow(GetDlgItem(m_hWnd, IDC_OC_SELL), FALSE);
    EnableWindow(GetDlgItem(m_hWnd, IDC_OC_QUANTITY), TRUE);
    ShowWindow(GetDlgItem(m_hWnd, IDC_OC_BUY), SW_SHOWNORMAL);
    ShowWindow(GetDlgItem(m_hWnd, IDC_OC_SELL), SW_HIDE);
    SetDlgItemInt(m_hWnd, IDC_OC_QUANTITY, 1, FALSE);
}

// FUNCTION: AOA_2_8_0 0x477740
// ?ShowOwned@COCStoreDlg@@QAEXXZ
void COCStoreDlg::ShowOwned()
{
    ListView_SetItemState(m_hOwnedList, 1, LVIS_FOCUSED | LVIS_SELECTED, 0xf);
    ListView_SetItemState(m_hOwnedList, 0, LVIS_FOCUSED | LVIS_SELECTED, 0xf);
    ShowWindow(m_hGunList, SW_HIDE);
    ShowWindow(m_hPodList, SW_HIDE);
    ShowWindow(m_hShipList, SW_HIDE);
    ShowWindow(m_hMissileList, SW_HIDE);
    ShowWindow(m_hOwnedList, SW_SHOW);
    EnableWindow(GetDlgItem(m_hWnd, IDC_OC_BUY), FALSE);
    EnableWindow(GetDlgItem(m_hWnd, IDC_OC_SELL), TRUE);
    EnableWindow(GetDlgItem(m_hWnd, IDC_OC_QUANTITY), TRUE);
    ShowWindow(GetDlgItem(m_hWnd, IDC_OC_BUY), SW_HIDE);
    ShowWindow(GetDlgItem(m_hWnd, IDC_OC_SELL), SW_SHOWNORMAL);
    SetDlgItemInt(m_hWnd, IDC_OC_QUANTITY, 1, FALSE);
}

// FUNCTION: AOA_2_8_0 0x477840
// ?Show@COCStoreDlg@@QAEXXZ
void COCStoreDlg::Show()
{
    if (m_hWnd)
    {
        ShowWindow(m_hWnd, SW_SHOW);
        TabCtrl_SetCurSel(m_hTab, 0);
        ShowTab();
    }
}

// FUNCTION: AOA_2_8_0 0x4778c0
// ?Hide@COCStoreDlg@@QAEXXZ
void COCStoreDlg::Hide()
{
    if (m_hWnd)
    {
        TabCtrl_SetCurSel(m_hTab, 0);
        ShowTab();
        ShowWindow(m_hWnd, SW_HIDE);
    }
}

// FUNCTION: AOA_2_8_0 0x477980
// ?StoreDlgProc@@YGHPAUHWND__@@IIJ@Z
BOOL CALLBACK StoreDlgProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    char acItem[60];
    WORD wId = LOWORD(wParam);
    WORD wNotify = HIWORD(wParam);
    NMLISTVIEW* psNotify = (NMLISTVIEW*)lParam;
    switch (uMsg)
    {
    case WM_NOTIFY:
        switch (wParam)
        {
        case IDC_OC_TAB:
            if (psNotify->hdr.code == TCN_SELCHANGE && s_pStoreDlg != NULL)
            {
                s_pStoreDlg->ShowTab();
                return TRUE;
            }
            break;
        case IDC_OC_SHIPS:
            if (psNotify->hdr.code == LVN_ITEMCHANGED && psNotify->iItem >= 0 &&
                (psNotify->uNewState & LVIS_SELECTED) && s_pStoreDlg != NULL)
            {
                s_pStoreDlg->ShowItem(psNotify->iItem, OC_TAB_SHIPS);
                return TRUE;
            }
            break;
        case IDC_OC_MISSILES:
            if (psNotify->hdr.code == LVN_ITEMCHANGED && psNotify->iItem >= 0 &&
                (psNotify->uNewState & LVIS_SELECTED) && s_pStoreDlg != NULL)
            {
                s_pStoreDlg->ShowItem(psNotify->iItem, OC_TAB_MISSILES);
                return TRUE;
            }
            break;
        case IDC_OC_PODS:
            if (psNotify->hdr.code == LVN_ITEMCHANGED && psNotify->iItem >= 0 &&
                (psNotify->uNewState & LVIS_SELECTED) && s_pStoreDlg != NULL)
            {
                s_pStoreDlg->ShowItem(psNotify->iItem, OC_TAB_PODS);
                return TRUE;
            }
            break;
        case IDC_OC_GUNS:
            if (psNotify->hdr.code == LVN_ITEMCHANGED && psNotify->iItem >= 0 &&
                (psNotify->uNewState & LVIS_SELECTED) && s_pStoreDlg != NULL)
            {
                s_pStoreDlg->ShowItem(psNotify->iItem, OC_TAB_GUNS);
                return TRUE;
            }
            break;
        case IDC_OC_OWNED:
            if (psNotify->hdr.code == LVN_ITEMCHANGED && psNotify->iItem >= 0 &&
                (psNotify->uNewState & LVIS_SELECTED) && s_pStoreDlg != NULL)
            {
                s_pStoreDlg->ShowItem(psNotify->iItem, OC_TAB_SELL);
                return TRUE;
            }
            break;
        }
        return TRUE;
    case WM_INITDIALOG:
        if (s_pStoreDlg != NULL)
        {
            s_pStoreDlg->OnInitDialog(hWnd);
            s_pStoreDlg->LoadIcon("na.bmp");
        }
        return FALSE;
    case WM_PAINT:
        if (s_pStoreDlg != NULL)
        {
            s_pStoreDlg->DrawIcon();
            return FALSE;
        }
        return TRUE;
    case WM_CLOSE:
        if (s_pStoreDlg != NULL)
            s_pStoreDlg->FreeGdi();
        return FALSE;
    case WM_SYSCOMMAND:
        if (wParam == SC_CLOSE)
            EndDialog(hWnd, 1);
        return FALSE;
    case WM_COMMAND:
        if (wId == IDC_OC_BUY)
        {
            if (wNotify == 0)
            {
                HWND& rhWnd = s_pStoreDlg->m_hWnd;
                GetDlgItemText(rhWnd, IDC_OC_ITEM, acItem, sizeof(acItem));
                g_pcComm->m_pcOCHdlr->Buy(g_pcWorld->m_acSelf[0].m_pPlayer->m_dwId, acItem,
                                               GetDlgItemInt(rhWnd, IDC_OC_QUANTITY, NULL, FALSE));
                return TRUE;
            }
        }
        else if (wId == IDC_OC_SELL)
        {
            if (wNotify == 0)
            {
                HWND& rhWnd = s_pStoreDlg->m_hWnd;
                GetDlgItemText(rhWnd, IDC_OC_ITEM, acItem, sizeof(acItem));
                g_pcComm->m_pcOCHdlr->Sell(g_pcWorld->m_acSelf[0].m_pPlayer->m_dwId, acItem,
                                               GetDlgItemInt(rhWnd, IDC_OC_QUANTITY, NULL, FALSE));
            }
        }
        return TRUE;
    }
    return FALSE;
}
