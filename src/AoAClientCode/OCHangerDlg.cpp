#line 2 "D:\\dv\\aoa\\src\\AoAClientCode\\OCHangerDlg.cpp"
// D:\dv\aoa\src\AoAClientCode\OCHangerDlg.cpp: the Outerchange hanger page.
// The player picks a ship, one of its saved configurations, and the missiles
// and guns on its mounts.
#include "StdAfx.h"
#include "AoAGame.h"
#include "ClientComm.h"
#include "AoAAssert.hpp"
#include "OCHangerDlg.hpp"

// the hanger page
#define IDC_OC_SAVE         0x443
#define IDC_OC_SHIPS        0x49b
#define IDC_OC_PAGE_FRAME   0x49e       // on the parent: where the page goes
#define IDC_OC_TAB          0x4b2
#define IDC_OC_CONFIG       0x4b4
#define IDC_OC_PRICE        0x4b6
#define IDC_OC_ICON         0x4f1
#define IDC_OC_TAB_FRAME    0x4fc
// the racks page
#define IDC_OC_PREV_RACK    0x443
#define IDC_OC_ADD_MISSILE  0x444
#define IDC_OC_REMOVE_MISSILE 0x445
#define IDC_OC_MISSILES     0x49b
#define IDC_OC_RACK_LIST    0x4fd
#define IDC_OC_RACK         0x4ff
#define IDC_OC_RACK_SIZE    0x500
#define IDC_OC_RACK_SPACE   0x501
#define IDC_OC_RACK_LEFT    0x502
#define IDC_OC_NEXT_RACK    0x53a

#define OC_EMPTY_CONFIG     "--EMPTY--"

// GLOBAL: AOA_2_8_0 0x5e3834
static COCHangerDlg* s_pHangerDlg;

BOOL CALLBACK HangerDlgProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL CALLBACK HangerRacksDlgProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL CALLBACK HangerGunsDlgProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);

// FUNCTION: AOA_2_8_0 0x4721e0
// ??0COCHangerDlg@@QAE@XZ
COCHangerDlg::COCHangerDlg()
{
    m_hWnd = NULL;
    m_hRacksWnd = NULL;
    m_hGunsWnd = NULL;
    m_hIconBitmap = NULL;
    m_hIconDC = NULL;
    m_psMissiles = NULL;
    m_psGuns = NULL;
    m_psInventory = NULL;
    m_psConfigs = NULL;
    m_psConfigItems = NULL;
    m_psMounts = NULL;
    m_dwUnk44 = 0;
    m_uGuns = 0;
    m_uMissiles = 0;
    m_uRack = 1;
}

// FUNCTION: AOA_2_8_0 0x472290
// ??0SOCRack@@QAE@XZ

// FUNCTION: AOA_2_8_0 0x4722b0
// ??1COCHangerDlg@@QAE@XZ
COCHangerDlg::~COCHangerDlg()
{
    FreeIcon();
    m_hRacksWnd = NULL;
    m_hGunsWnd = NULL;
    m_hWnd = NULL;
    if (m_psMissiles)
    {
        delete [] m_psMissiles;
        m_psMissiles = NULL;
    }
    if (m_psGuns)
    {
        delete [] m_psGuns;
        m_psGuns = NULL;
    }
    if (m_psInventory)
    {
        delete [] m_psInventory;
        m_psInventory = NULL;
    }
    if (m_psConfigs)
    {
        delete [] m_psConfigs;
        m_psConfigs = NULL;
    }
    if (m_psConfigItems)
    {
        delete [] m_psConfigItems;
        m_psConfigItems = NULL;
    }
    if (m_psMounts)
    {
        delete [] m_psMounts;
        m_psMounts = NULL;
    }
    m_cShips.Empty();
}

// FUNCTION: AOA_2_8_0 0x4723e0
// ?Create@COCHangerDlg@@QAEXPAUHINSTANCE__@@PAUHWND__@@H@Z
void COCHangerDlg::Create(HINSTANCE hInstance, HWND hParent, int iArg)
{
    RECT sRect;
    RECT sTabRect;
    POINT sTopLeft, sBottomRight;
    s_pHangerDlg = this;
    m_hWnd = CreateDialog((HINSTANCE)GetWindowLong(hParent, GWL_HINSTANCE),
                          MAKEINTRESOURCE(IDD_OC_HANGER), hParent, HangerDlgProc);
    m_hRacksWnd = CreateDialog((HINSTANCE)GetWindowLong(m_hWnd, GWL_HINSTANCE),
                               MAKEINTRESOURCE(IDD_OC_RACKS), m_hWnd, HangerRacksDlgProc);
    m_hGunsWnd = CreateDialog((HINSTANCE)GetWindowLong(m_hWnd, GWL_HINSTANCE),
                              MAKEINTRESOURCE(IDD_OC_GUNS), m_hWnd, HangerGunsDlgProc);
    GetWindowRect(GetDlgItem(hParent, IDC_OC_PAGE_FRAME), &sRect);
    sTopLeft.x = sRect.left;
    sTopLeft.y = sRect.top;
    sBottomRight.x = sRect.right;
    sBottomRight.y = sRect.bottom;
    ScreenToClient(hParent, &sTopLeft);
    ScreenToClient(hParent, &sBottomRight);
    MoveWindow(m_hWnd, sTopLeft.x, sTopLeft.y, sBottomRight.x - sTopLeft.x,
               sBottomRight.y - sTopLeft.y, TRUE);
    GetWindowRect(GetDlgItem(m_hWnd, IDC_OC_TAB_FRAME), &sTabRect);
    sTopLeft.x = sTabRect.left;
    sTopLeft.y = sTabRect.top;
    sBottomRight.x = sTabRect.right;
    sBottomRight.y = sTabRect.bottom;
    ScreenToClient(m_hWnd, &sTopLeft);
    ScreenToClient(m_hWnd, &sBottomRight);
    MoveWindow(m_hRacksWnd, sTopLeft.x, sTopLeft.y, sBottomRight.x - sTopLeft.x,
               sBottomRight.y - sTopLeft.y, TRUE);
    MoveWindow(m_hGunsWnd, sTopLeft.x, sTopLeft.y, sBottomRight.x - sTopLeft.x,
               sBottomRight.y - sTopLeft.y, TRUE);
}

// FUNCTION: AOA_2_8_0 0x472560
// ?OnInitDialog@COCHangerDlg@@QAEXPAUHWND__@@@Z
void COCHangerDlg::OnInitDialog(HWND hWnd)
{
    TCITEM sTab;
    LVCOLUMN sColumn;
    if (m_hWnd && m_hIconDC)
        ReleaseDC(m_hWnd, m_hIconDC);
    m_hWnd = hWnd;
    g_pcComm->m_pcOCHdlr->AddListener(this);
    m_hShipList = GetDlgItem(m_hWnd, IDC_OC_SHIPS);
    m_hTab = GetDlgItem(m_hWnd, IDC_OC_TAB);
    m_hConfigCombo = GetDlgItem(m_hWnd, IDC_OC_CONFIG);

    memset(&sTab, 0, sizeof(sTab));
    sTab.mask = TCIF_TEXT | TCIF_PARAM;
    sTab.pszText = "Racks";
    sTab.lParam = 1;
    TabCtrl_InsertItem(m_hTab, 0, &sTab);
    memset(&sTab, 0, sizeof(sTab));
    sTab.mask = TCIF_TEXT | TCIF_PARAM;
    sTab.pszText = "Guns";
    sTab.lParam = 2;
    TabCtrl_InsertItem(m_hTab, 1, &sTab);
    memset(&sTab, 0, sizeof(sTab));
    sTab.mask = TCIF_TEXT | TCIF_PARAM;
    sTab.pszText = "Other Systems";
    sTab.lParam = 3;
    TabCtrl_InsertItem(m_hTab, 2, &sTab);

    sColumn.mask = LVCF_WIDTH | LVCF_TEXT;
    sColumn.pszText = "Ship";
    sColumn.cx = 75;
    ListView_InsertColumn(m_hShipList, 0, &sColumn);
}

// FUNCTION: AOA_2_8_0 0x4726b0
// ?OnInventory@COCHangerDlg@@UAEXPADI@Z
void COCHangerDlg::OnInventory(char* pcData, unsigned int uSize)
{
    m_uInventory = uSize / sizeof(SOCInventoryItem);
    if (m_psInventory)
    {
        delete [] m_psInventory;
        m_psInventory = NULL;
    }
    m_psInventory = (SOCInventoryItem*)new char[uSize];
    memcpy(m_psInventory, pcData, uSize);
    m_bInventory = true;
    CheckReady();
}

// FUNCTION: AOA_2_8_0 0x4727a0
// ?OnMounts@COCHangerDlg@@UAEXPADI@Z
void COCHangerDlg::OnMounts(char* pcData, unsigned int uSize)
{
    m_uMounts = uSize / sizeof(SOCMount);
    if (m_psMounts)
    {
        delete [] m_psMounts;
        m_psMounts = NULL;
    }
    m_psMounts = (SOCMount*)new char[uSize];
    memcpy(m_psMounts, pcData, uSize);
    m_bMounts = true;
    CheckReady();
}

// FUNCTION: AOA_2_8_0 0x472890
// ?OnConfigs@COCHangerDlg@@UAEXPADI@Z
void COCHangerDlg::OnConfigs(char* pcData, unsigned int uSize)
{
    m_uConfigs = uSize / sizeof(SOCConfig);
    if (m_psConfigs)
    {
        delete [] m_psConfigs;
        m_psConfigs = NULL;
    }
    m_psConfigs = (SOCConfig*)new char[uSize];
    memcpy(m_psConfigs, pcData, uSize);
    m_bConfigs = true;
    CheckReady();
}

// FUNCTION: AOA_2_8_0 0x472980
// ?OnConfigItems@COCHangerDlg@@UAEXPADI@Z
void COCHangerDlg::OnConfigItems(char* pcData, unsigned int uSize)
{
    m_uConfigItems = uSize / sizeof(SOCConfigItem);
    if (m_psConfigItems)
    {
        delete [] m_psConfigItems;
        m_psConfigItems = NULL;
    }
    m_psConfigItems = (SOCConfigItem*)new char[uSize];
    memcpy(m_psConfigItems, pcData, uSize);
    m_bConfigItems = true;
    CheckReady();
}

// FUNCTION: AOA_2_8_0 0x472a70
// ?OnMissileList@COCHangerDlg@@UAEXPADI@Z
void COCHangerDlg::OnMissileList(char* pcData, unsigned int uSize)
{
    char acText[60];
    m_uMissiles = uSize / sizeof(SOCMountItem);
    if (m_psMissiles)
    {
        delete [] m_psMissiles;
        m_psMissiles = NULL;
    }
    m_psMissiles = (SOCMountItem*)new char[uSize];
    ListView_DeleteAllItems(m_hMissileList);
    memcpy(m_psMissiles, pcData, uSize);
    SOCMountItem* psMissiles = (SOCMountItem*)pcData;
    for (unsigned int i = 0; i < m_uMissiles; i++)
    {
        LVITEM sItem;
        memset(&sItem, 0, sizeof(sItem));
        sItem.mask = LVIF_TEXT | LVIF_PARAM;
        sItem.iItem = i;
        sItem.iSubItem = 0;
        sItem.lParam = psMissiles[i].m_dwId;
        sItem.pszText = psMissiles[i].m_acName;
        ListView_InsertItem(m_hMissileList, &sItem);
        ListView_SetItem(m_hMissileList, &sItem);
        sItem.mask = LVIF_TEXT;
        sItem.iItem = i;
        sItem.iSubItem = 1;
        itoa(psMissiles[i].m_uSize, acText, 10);
        sItem.pszText = acText;
        ListView_InsertItem(m_hMissileList, &sItem);
        ListView_SetItem(m_hMissileList, &sItem);
        sItem.mask = LVIF_TEXT;
        sItem.iItem = i;
        sItem.iSubItem = 2;
        itoa(psMissiles[i].m_uSpace, acText, 10);
        sItem.pszText = acText;
        ListView_InsertItem(m_hMissileList, &sItem);
        ListView_SetItem(m_hMissileList, &sItem);
    }
    m_bMissiles = true;
    CheckReady();
}

// FUNCTION: AOA_2_8_0 0x472c90
// ?OnGunList@COCHangerDlg@@UAEXPADI@Z
void COCHangerDlg::OnGunList(char* pcData, unsigned int uSize)
{
    m_uGuns = uSize / sizeof(SOCMountItem);
    if (m_psGuns)
    {
        delete [] m_psGuns;
        m_psGuns = NULL;
    }
    m_psGuns = (SOCMountItem*)new char[uSize];
    memcpy(m_psGuns, pcData, uSize);
    m_bGuns = true;
    CheckReady();
}

// FUNCTION: AOA_2_8_0 0x472d80
// ?OnShips@COCHangerDlg@@UAEXPADI@Z
void COCHangerDlg::OnShips(char* pcData, unsigned int uSize)
{
    int iShips = uSize / sizeof(SOCInventoryItem);
    ListView_DeleteAllItems(m_hShipList);
    m_cShips.Empty();
    SOCInventoryItem* psItems = (SOCInventoryItem*)pcData;
    for (int i = 0; i < iShips; i++)
    {
        SOCShip* psShip = new SOCShip;
        m_cShips.Add(1, &psShip);
        strcpy(psShip->m_acBitmap, psItems[i].m_acBitmap);
        strcpy(psShip->m_acDescription, psItems[i].m_acDescription);
        strcpy(psShip->m_acName, psItems[i].m_acName);
        psShip->m_iPrice = psItems[i].m_iPrice;
        LVITEM sItem;
        memset(&sItem, 0, sizeof(sItem));
        sItem.mask = LVIF_TEXT | LVIF_PARAM;
        sItem.iItem = i;
        sItem.iSubItem = 0;
        sItem.pszText = psItems[i].m_acName;
        sItem.lParam = psItems[i].m_dwId;
        ListView_InsertItem(m_hShipList, &sItem);
        ListView_SetItem(m_hShipList, &sItem);
    }
    m_bShips = true;
    CheckReady();
}

void COCHangerDlg::OnError(SOCReply* psReply)
{
}

void COCHangerDlg::MakeIconDC(HDC hDC)
{
#line 354
    AOA_ASSERT(m_hIconBitmap);
    if (m_hWnd && m_hIconDC)
        DeleteDC(m_hIconDC);
    m_hIconDC = CreateCompatibleDC(hDC);
    SelectObject(m_hIconDC, m_hIconBitmap);
}

// FUNCTION: AOA_2_8_0 0x473030
// ?DrawIcon@COCHangerDlg@@QAEXXZ
void COCHangerDlg::DrawIcon()
{
    if (m_hIconBitmap)
    {
        HDC hDC = GetDC(GetDlgItem(m_hWnd, IDC_OC_ICON));
        if (!m_hIconDC)
            s_pHangerDlg->MakeIconDC(hDC);
        RECT sRect;
        POINT sTopLeft, sBottomRight;
        HWND hRectWnd = GetDlgItem(m_hWnd, IDC_OC_ICON);
#line 376
        AOA_ASSERT(hRectWnd);
        GetWindowRect(hRectWnd, &sRect);
        sTopLeft.x = sRect.left;
        sTopLeft.y = sRect.top;
        sBottomRight.x = sRect.right;
        sBottomRight.y = sRect.bottom;
        ScreenToClient(m_hWnd, &sTopLeft);
        ScreenToClient(m_hWnd, &sBottomRight);
        BitBlt(hDC, 1, 1, 128, 128, s_pHangerDlg->m_hIconDC, 0, 0, SRCCOPY);
        ReleaseDC(m_hWnd, hDC);
    }
}

// FUNCTION: AOA_2_8_0 0x473190
// ?ShowPrice@COCHangerDlg@@QAEXH@Z
void COCHangerDlg::ShowPrice(int iShip)
{
    char acPrice[20];
    if (iShip == 0)
        iShip = ListView_GetSelectionMark(m_hShipList);
    int iPrice = m_cShips[iShip]->m_iPrice;
    for (int i = 0; i < OC_MAX_GUNS; i++)
    {
        if (m_asGuns[i].m_bUsed)
        {
            int iSel = SendMessage(m_asGuns[i].m_hCombo, CB_GETCURSEL, 0, 0);
            iPrice += SendMessage(m_asGuns[i].m_hCombo, CB_GETITEMDATA, iSel, 0);
        }
    }
    itoa(iPrice, acPrice, 10);
    SetDlgItemText(m_hWnd, IDC_OC_PRICE, acPrice);
}

// FUNCTION: AOA_2_8_0 0x473240
// ?SaveConfig@COCHangerDlg@@QAEXXZ
void COCHangerDlg::SaveConfig()
{
    char acName[60];
    char acPrice[60];
    DWORD dwPlayerId = g_pcWorld->m_acSelf[0].m_pPlayer->m_dwId;
    GetDlgItemText(m_hWnd, IDC_OC_PRICE, acPrice, sizeof(acPrice));
    int iPrice = atoi(acPrice);
    GetDlgItemText(m_hWnd, IDC_OC_CONFIG, acName, sizeof(acName));
    if (strcmp(acName, OC_EMPTY_CONFIG) == 0)
    {
        MessageBox(NULL, "Please Enter a config name into the 'configuration' entry", "Ace of Angels", MB_OK);
        return;
    }
    int iShip = ListView_GetSelectionMark(m_hShipList);
    SOCShip* pcShip = m_cShips[iShip];
    g_pcComm->m_pcOCHdlr->SaveConfig(dwPlayerId, pcShip->m_acName, acName, iPrice);
}

// FUNCTION: AOA_2_8_0 0x473330
// ?OnConfigSaved@COCHangerDlg@@UAEXK@Z
void COCHangerDlg::OnConfigSaved(DWORD dwConfig)
{
    char acGun[60];
    m_iPending = 0;
    for (int i = 0; i < OC_MAX_RACKS; i++)
    {
        if (m_acRacks[i].m_bUsed)
        {
            for (unsigned int j = 0; j < m_acRacks[i].m_cMissiles.m_uCount; j++)
            {
                m_iPending++;
                g_pcComm->m_pcOCHdlr->AddConfigItem(dwConfig, m_acRacks[i].m_iMount, m_acRacks[i].m_cMissiles[j].m_pcStr);
            }
        }
        if (m_asGuns[i].m_bUsed)
        {
            int iSel = SendMessage(m_asGuns[i].m_hCombo, CB_GETCURSEL, 0, 0);
            SendMessage(m_asGuns[i].m_hCombo, CB_GETLBTEXT, iSel, (LPARAM)acGun);
            m_iPending++;
            g_pcComm->m_pcOCHdlr->AddConfigItem(dwConfig, m_asGuns[i].m_iMount, acGun);
        }
    }
}

// FUNCTION: AOA_2_8_0 0x473420
// ?OnConfigItemAdded@COCHangerDlg@@UAEXXZ
void COCHangerDlg::OnConfigItemAdded()
{
    m_iPending--;
    g_cLog.Printf("COCHangerDlg::OnConfigItemAdded [%d]", m_iPending);
    if (m_iPending == 0)
        g_pcComm->m_pcOCHdlr->NotifyChanged();
}

// FUNCTION: AOA_2_8_0 0x473460
// ?OnConfigChosen@COCHangerDlg@@QAEXXZ
void COCHangerDlg::OnConfigChosen()
{
    int i;
    for (i = 0; i < OC_MAX_RACKS; i++)
    {
        m_acRacks[i].m_uSpaceLeft = m_acRacks[i].m_uSpace;
        m_acRacks[i].m_cMissiles.Empty();
        SendMessage(m_asGuns[i].m_hCombo, CB_SETCURSEL, 0, 0);
    }
    SOCConfigItem* psItems = m_psConfigItems;
    if (psItems)
    {
        HWND hCombo = GetDlgItem(m_hWnd, IDC_OC_CONFIG);
        int iSel = SendMessage(hCombo, CB_GETCURSEL, 0, 0);
        DWORD dwConfig = SendMessage(hCombo, CB_GETITEMDATA, iSel, 0);
        for (unsigned int j = 0; j < m_uConfigItems; j++)
        {
            if (dwConfig == psItems[j].m_dwConfigId)
            {
                for (unsigned int k = 0; k < OC_MAX_RACKS; k++)
                {
                    if (m_acRacks[k].m_iMount == psItems[j].m_iMount)
                        LoadRack(k, psItems[j].m_dwItemId);
                }
                for (i = 0; i < OC_MAX_GUNS; i++)
                {
                    if (m_asGuns[i].m_iMount == psItems[j].m_iMount)
                    {
                        SOCMountItem* psGuns = m_psGuns;
                        DWORD dwItem = psItems[j].m_dwItemId;
                        if (psGuns)
                        {
                            for (unsigned int n = 0; n < m_uGuns; n++)
                            {
                                if (psGuns[n].m_dwId == dwItem)
                                {
                                    int iGun = SendMessage(m_asGuns[i].m_hCombo, CB_FINDSTRING, (WPARAM)-1, (LPARAM)psGuns[n].m_acName);
                                    SendMessage(m_asGuns[i].m_hCombo, CB_SETCURSEL, iGun, 0);
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    m_uRack = 1;
    ShowRack();
    ShowPrice(0);
}

// FUNCTION: AOA_2_8_0 0x473610
// ?FillGunCombo@COCHangerDlg@@QAEXH@Z
void COCHangerDlg::FillGunCombo(int iGun)
{
    int iItem = 0;
    if (m_psGuns)
    {
        SOCMountItem* psGuns = m_psGuns;
        for (unsigned int i = 0; i < m_uGuns; i++)
        {
            if (psGuns[i].m_uSize <= m_asGuns[iGun].m_uSize)
            {
                SendMessage(m_asGuns[iGun].m_hCombo, CB_INSERTSTRING, iItem, (LPARAM)psGuns[i].m_acName);
                SendMessage(m_asGuns[iGun].m_hCombo, CB_SETITEMDATA, iItem, psGuns[i].m_uSpace);
                ShowWindow(m_asGuns[iGun].m_hCombo, SW_SHOW);
                m_asGuns[iGun].m_bUsed = true;
                iItem++;
            }
        }
        SendMessage(m_asGuns[iGun].m_hCombo, CB_SETCURSEL, 0, 0);
    }
}

// FUNCTION: AOA_2_8_0 0x4736e0
// ?LoadRack@COCHangerDlg@@QAEXHK@Z
void COCHangerDlg::LoadRack(int iRack, DWORD dwItem)
{
    char acName[64];
    if (m_psMissiles)
    {
        SOCMountItem* psMissiles = m_psMissiles;
        for (unsigned int i = 0; i < m_uMissiles; i++)
        {
            if (psMissiles[i].m_dwId == dwItem)
            {
                strcpy(acName, psMissiles[i].m_acName);
                m_acRacks[iRack].m_cMissiles.Add(acName);
                m_acRacks[iRack].m_uSpaceLeft -= psMissiles[i].m_uSpace;
            }
        }
    }
}

// FUNCTION: AOA_2_8_0 0x4737f0
// ?ShowShip@COCHangerDlg@@QAEXH@Z
void COCHangerDlg::ShowShip(int iShip)
{
    LVITEM sItem;
    char acName[60];
    int i;
    memset(&sItem, 0, sizeof(sItem));
    sItem.mask = LVIF_TEXT | LVIF_PARAM;
    sItem.iItem = iShip;
    sItem.iSubItem = 0;
    sItem.cchTextMax = sizeof(acName);
    sItem.pszText = acName;
    ListView_GetItem(m_hShipList, &sItem);
    DWORD dwShip = sItem.lParam;
    LoadIcon(m_cShips[iShip]->m_acBitmap);

    int iRacks = 0;
    int iGuns = 0;
    for (i = 0; i < OC_MAX_RACKS; i++)
    {
        m_acRacks[i].m_uSpace = 0;
        m_acRacks[i].m_uSpaceLeft = 0;
        m_acRacks[i].m_iMount = 0;
        m_acRacks[i].m_uSize = 0;
        m_acRacks[i].m_cMissiles.Empty();
    }
    for (i = 0; i < OC_GUN_COMBOS; i++)
    {
        m_asGuns[i].m_uSize = 0;
        m_asGuns[i].m_iMount = 0;
        m_asGuns[i].m_dwUnk84 = 0;
        SendMessage(m_asGuns[i].m_hCombo, CB_RESETCONTENT, 0, 0);
        ShowWindow(m_asGuns[i].m_hCombo, SW_HIDE);
        m_asGuns[i].m_bUsed = false;
    }
    SOCMount* psMounts = m_psMounts;
    if (psMounts)
    {
        for (unsigned int j = 0; j < m_uMounts; j++)
        {
            if (dwShip == psMounts[j].m_dwShipId)
            {
                if (psMounts[j].m_iType == OC_MOUNT_RACK)
                {
                    // the original never sets m_bUsed here, so racks are never saved
                    m_acRacks[iRacks].m_uSpace = psMounts[j].m_uSpace;
                    m_acRacks[iRacks].m_uSpaceLeft = psMounts[j].m_uSpace;
                    m_acRacks[iRacks].m_iMount = psMounts[j].m_iId;
                    m_acRacks[iRacks].m_uSize = psMounts[j].m_uSize;
                    iRacks++;
                }
                else if (psMounts[j].m_iType == OC_MOUNT_GUN || psMounts[j].m_iType == OC_MOUNT_TURRET)
                {
                    m_asGuns[iGuns].m_iMount = psMounts[j].m_iId;
                    m_asGuns[iGuns].m_uSize = psMounts[j].m_uSize;
                    m_asGuns[iGuns].m_bUsed = true;
                    FillGunCombo(iGuns);
                    iGuns++;
                }
            }
        }
    }
    m_uRacks = iRacks;
    SOCConfig* psConfigs = m_psConfigs;
    if (psConfigs)
    {
        HWND hCombo = GetDlgItem(m_hWnd, IDC_OC_CONFIG);
        SendMessage(hCombo, CB_RESETCONTENT, 0, 0);
        int iItem = 0;
        for (unsigned int j = 0; j < m_uConfigs; j++)
        {
            if (psConfigs[j].m_dwShipId == dwShip)
            {
                SendMessage(hCombo, CB_INSERTSTRING, iItem, (LPARAM)psConfigs[j].m_acName);
                SendMessage(hCombo, CB_SETITEMDATA, iItem, psConfigs[j].m_dwId);
                iItem++;
            }
        }
        SendMessage(hCombo, CB_INSERTSTRING, iItem, (LPARAM)OC_EMPTY_CONFIG);
        SendMessage(hCombo, CB_SETITEMDATA, iItem, 0);
        SendMessage(hCombo, CB_SETCURSEL, iItem, 0);
    }
    m_uRack = 1;
    ShowRack();
    ShowPrice(iShip);
}

// FUNCTION: AOA_2_8_0 0x473a60
// ?Show@COCHangerDlg@@QAEXXZ
void COCHangerDlg::Show()
{
    if (m_hWnd)
    {
        ShowWindow(m_hWnd, SW_SHOW);
        ShowWindow(m_hRacksWnd, SW_SHOW);
        ShowWindow(m_hGunsWnd, SW_HIDE);
        ShowWindow(GetDlgItem(m_hWnd, 0x4db), SW_HIDE);
        TabCtrl_SetCurSel(m_hTab, 0);
        ShowTab();
        SetFocus(m_hWnd);
    }
}

// FUNCTION: AOA_2_8_0 0x473b30
// ?Hide@COCHangerDlg@@QAEXXZ
void COCHangerDlg::Hide()
{
    if (m_hWnd)
    {
        TabCtrl_SetCurSel(m_hTab, 0);
        ShowTab();
        ShowWindow(m_hWnd, SW_HIDE);
    }
}

// FUNCTION: AOA_2_8_0 0x473bd0
// ?HangerDlgProc@@YGHPAUHWND__@@IIJ@Z
BOOL CALLBACK HangerDlgProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    WORD wId = LOWORD(wParam);
    WORD wNotify = HIWORD(wParam);
    NMLISTVIEW* psNotify = (NMLISTVIEW*)lParam;
    switch (uMsg)
    {
    case WM_NOTIFY:
        switch (wParam)
        {
        case IDC_OC_SHIPS:
            if (psNotify->hdr.code == LVN_ITEMCHANGED && psNotify->iItem >= 0 &&
                (psNotify->uNewState & LVIS_SELECTED) && s_pHangerDlg != NULL)
            {
                s_pHangerDlg->ShowShip(psNotify->iItem);
                return TRUE;
            }
            break;
        case IDC_OC_TAB:
            if (psNotify->hdr.code == TCN_SELCHANGE && s_pHangerDlg != NULL)
            {
                s_pHangerDlg->ShowTab();
                return TRUE;
            }
            break;
        }
        return TRUE;
    case WM_INITDIALOG:
        if (s_pHangerDlg != NULL)
        {
            s_pHangerDlg->OnInitDialog(hWnd);
            s_pHangerDlg->LoadIcon("blank.bmp");
        }
        return FALSE;
    case WM_PAINT:
        if (s_pHangerDlg != NULL)
        {
            s_pHangerDlg->DrawIcon();
            return FALSE;
        }
        return TRUE;
    case WM_CLOSE:
        if (s_pHangerDlg != NULL)
            s_pHangerDlg->FreeIcon();
        return FALSE;
    case WM_SYSCOMMAND:
        if (wParam == SC_CLOSE)
            EndDialog(hWnd, 1);
        return FALSE;
    case WM_COMMAND:
        if (wId == IDC_OC_SAVE)
        {
            if (wNotify == 0 && s_pHangerDlg != NULL)
                s_pHangerDlg->SaveConfig();
        }
        else if (wId == IDC_OC_CONFIG)
        {
            if (wNotify == CBN_SELCHANGE && s_pHangerDlg != NULL)
                s_pHangerDlg->OnConfigChosen();
        }
        return TRUE;
    }
    return FALSE;
}

// FUNCTION: AOA_2_8_0 0x473e20
// ?ShowRack@COCHangerDlg@@QAEXXZ
void COCHangerDlg::ShowRack()
{
    char acText[20];
    itoa(m_acRacks[m_uRack - 1].m_uSize, acText, 10);
    SetDlgItemText(m_hRacksWnd, IDC_OC_RACK_SIZE, acText);
    itoa(m_acRacks[m_uRack - 1].m_uSpace, acText, 10);
    SetDlgItemText(m_hRacksWnd, IDC_OC_RACK_SPACE, acText);
    itoa(m_acRacks[m_uRack - 1].m_uSpaceLeft, acText, 10);
    SetDlgItemText(m_hRacksWnd, IDC_OC_RACK_LEFT, acText);
    itoa(m_uRack, acText, 10);
    SetDlgItemText(m_hRacksWnd, IDC_OC_RACK, acText);
    HWND hList = GetDlgItem(m_hRacksWnd, IDC_OC_RACK_LIST);
    SendMessage(hList, LB_RESETCONTENT, 0, 0);
    for (unsigned int i = 0; i < m_acRacks[m_uRack - 1].m_cMissiles.m_uCount; i++)
        SendMessage(hList, LB_ADDSTRING, 0, (LPARAM)m_acRacks[m_uRack - 1].m_cMissiles[i].Str());
}

// FUNCTION: AOA_2_8_0 0x473f50
// ?AddMissile@COCHangerDlg@@QAEXXZ
void COCHangerDlg::AddMissile()
{
    LVITEM sItem;
    char acName[64];
    HWND hList = GetDlgItem(m_hRacksWnd, IDC_OC_MISSILES);
    memset(&sItem, 0, sizeof(sItem));
    sItem.mask = LVIF_IMAGE;
    int iSel = ListView_GetSelectionMark(hList);
    sItem.mask = LVIF_TEXT | LVIF_PARAM;
    sItem.iItem = iSel;
    sItem.iSubItem = 0;
    ListView_GetItem(hList, &sItem);
    SOCMountItem* psMissiles = m_psMissiles;
    DWORD dwItem = sItem.lParam;
    if (psMissiles)
    {
        for (unsigned int i = 0; i < m_uMissiles; i++)
        {
            if (psMissiles[i].m_dwId == dwItem)
            {
                if (m_acRacks[m_uRack - 1].m_uSize < psMissiles[i].m_uSize)
                    MessageBox(NULL, "Too big for the Rack", "Ace of Angels", MB_OK);
                else if (m_acRacks[m_uRack - 1].m_uSpaceLeft < psMissiles[i].m_uSpace)
                    MessageBox(NULL, "Not enough space left", "Ace of Angels", MB_OK);
                else
                {
                    strcpy(acName, psMissiles[i].m_acName);
                        m_acRacks[m_uRack - 1].m_cMissiles.Add(acName);
                    m_acRacks[m_uRack - 1].m_uSpaceLeft -= psMissiles[i].m_uSpace;
                }
            }
        }
    }
    ShowRack();
}

// FUNCTION: AOA_2_8_0 0x474120
// ?RemoveMissile@COCHangerDlg@@QAEXXZ
void COCHangerDlg::RemoveMissile()
{
    char acName[60];
    HWND hList = GetDlgItem(m_hRacksWnd, IDC_OC_RACK_LIST);
    int iSel = SendMessage(hList, LB_GETCURSEL, 0, 0);
    SendMessage(hList, LB_GETTEXT, iSel, (LPARAM)acName);
    SendMessage(hList, LB_DELETESTRING, iSel, 0);
    SOCMountItem* psMissiles = m_psMissiles;
    if (psMissiles)
    {
        unsigned int i;
        for (i = 0; i < m_uMissiles; i++)
        {
            if (strcmp(psMissiles[i].m_acName, acName) == 0)
                m_acRacks[m_uRack - 1].m_uSpaceLeft += psMissiles[i].m_uSpace;
        }
        for (i = 0; i < m_acRacks[m_uRack - 1].m_cMissiles.m_uCount; i++)
        {
            if (strcmp(m_acRacks[m_uRack - 1].m_cMissiles[i].Str(), acName) == 0)
                m_acRacks[m_uRack - 1].m_cMissiles.Remove(i, i);
        }
    }
    ShowRack();
}

// FUNCTION: AOA_2_8_0 0x474350
// ?OnInitRacks@COCHangerDlg@@QAEXPAUHWND__@@@Z
void COCHangerDlg::OnInitRacks(HWND hWnd)
{
    LVCOLUMN sColumn;
    char acRack[20];
    m_hRacksWnd = hWnd;
    m_hMissileList = GetDlgItem(m_hRacksWnd, IDC_OC_MISSILES);
    sColumn.mask = LVCF_WIDTH | LVCF_TEXT;
    sColumn.pszText = "Item";
    sColumn.cx = 85;
    ListView_InsertColumn(m_hMissileList, 0, &sColumn);
    sColumn.pszText = "Mount";
    sColumn.cx = 45;
    ListView_InsertColumn(m_hMissileList, 1, &sColumn);
    sColumn.pszText = "Space";
    sColumn.cx = 45;
    ListView_InsertColumn(m_hMissileList, 2, &sColumn);
    itoa(m_uRack, acRack, 10);
    SetDlgItemText(m_hRacksWnd, IDC_OC_RACK, acRack);
}

// FUNCTION: AOA_2_8_0 0x474410
// ?HangerRacksDlgProc@@YGHPAUHWND__@@IIJ@Z
BOOL CALLBACK HangerRacksDlgProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    WORD wId = LOWORD(wParam);
    WORD wNotify = HIWORD(wParam);
    switch (uMsg)
    {
    case WM_INITDIALOG:
        if (s_pHangerDlg != NULL)
            s_pHangerDlg->OnInitRacks(hWnd);
        return FALSE;
    case WM_CLOSE:
        if (s_pHangerDlg != NULL)
            s_pHangerDlg->FreeIcon();
        return FALSE;
    case WM_COMMAND:
        switch (wId)
        {
        case IDC_OC_NEXT_RACK:
            if (wNotify == 0 && s_pHangerDlg != NULL)
            {
                s_pHangerDlg->m_uRack++;
                if (s_pHangerDlg->m_uRack > s_pHangerDlg->m_uRacks)
                    s_pHangerDlg->m_uRack = 1;
                s_pHangerDlg->ShowRack();
            }
            break;
        case IDC_OC_PREV_RACK:
            if (wNotify == 0 && s_pHangerDlg != NULL)
            {
                s_pHangerDlg->m_uRack--;
                if (s_pHangerDlg->m_uRack < 1)
                    s_pHangerDlg->m_uRack = s_pHangerDlg->m_uRacks;
                s_pHangerDlg->ShowRack();
            }
            break;
        case IDC_OC_ADD_MISSILE:
            if (wNotify == 0 && s_pHangerDlg != NULL)
                s_pHangerDlg->AddMissile();
            else
                break;
            // the original has no break here: adding also removes the chosen missile
        case IDC_OC_REMOVE_MISSILE:
            if (wNotify == 0 && s_pHangerDlg != NULL)
                s_pHangerDlg->RemoveMissile();
            break;
        }
        // no break here either
    case WM_SYSCOMMAND:
        if (wParam == SC_CLOSE)
            EndDialog(hWnd, 1);
        return FALSE;
    }
    return FALSE;
}

// FUNCTION: AOA_2_8_0 0x4746a0
// ?HangerGunsDlgProc@@YGHPAUHWND__@@IIJ@Z
BOOL CALLBACK HangerGunsDlgProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    WORD wNotify = HIWORD(wParam);
    switch (uMsg)
    {
    case WM_INITDIALOG:
        if (s_pHangerDlg != NULL)
            s_pHangerDlg->OnInitGuns(hWnd);
        return FALSE;
    case WM_CLOSE:
        if (s_pHangerDlg != NULL)
            s_pHangerDlg->FreeIcon();
        return FALSE;
    case WM_COMMAND:
        if (wNotify == CBN_SELCHANGE && s_pHangerDlg != NULL)
            s_pHangerDlg->ShowPrice(0);
        // no break in the original
    case WM_SYSCOMMAND:
        if (wParam == SC_CLOSE)
            EndDialog(hWnd, 1);
        return FALSE;
    }
    return FALSE;
}

// Compiled from headers in this file:
// FUNCTION: AOA_2_8_0 0x4cbe40
// ??1SOCRack@@QAE@XZ
