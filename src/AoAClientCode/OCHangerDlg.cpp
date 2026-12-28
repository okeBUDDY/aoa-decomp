#line 2 "D:\\dv\\aoa\\src\\AoAClientCode\\OCHangerDlg.cpp"
#if AOA_VERSION >= AOA_2_9_2
#line 2 "C:\\dv\\aoa\\src\\AoAClientCode\\OCHangerDlg.cpp"
#endif
// D:\dv\aoa\src\AoAClientCode\OCHangerDlg.cpp: the Outerchange hanger page.
// The player picks a ship, one of its saved configurations, and the missiles
// and guns on its mounts.
#if AOA_VERSION >= AOA_2_8_2
#include <new>  // 2.8.2 has a header of the C++ library here
#endif
// clang-format off: functions change places otherwise (docs/pch.md)
#include "StdAfx.h"
// clang-format on
#include <windowsx.h>
#include "AoAAssert.hpp"
#include "AoAGame.h"
#include "ClientComm.h"
#include "OCHangerDlg.hpp"
#include "TerrainNames.hpp"

// the hanger page
#define IDC_OC_SAVE 0x443
#define IDC_HANGER_TAB 0x4B2
#define IDC_OC_CONFIG 0x4B4
#define IDC_HANGER_PRICE 0x4B6
#define IDC_HANGER_ICON 0x4F1
#define IDC_HANGER_TAB_FRAME 0x4FC
// the racks page
#define IDC_OC_PREV_RACK 0x443
#define IDC_OC_ADD_MISSILE 0x444
#define IDC_OC_REMOVE_MISSILE 0x445
#define IDC_RACKS_MISSILES 0x49B
#define IDC_OC_RACK_LIST 0x4FD
#define IDC_OC_RACK 0x4FF
#define IDC_OC_RACK_SIZE 0x500
#define IDC_OC_RACK_SPACE 0x501
#define IDC_OC_RACK_LEFT 0x502
#define IDC_OC_NEXT_RACK 0x53A

#define OC_EMPTY_CONFIG "--EMPTY--"
// the columns of the list of missiles
#define MISSILECOL_NAME 0
#define MISSILECOL_SIZE 1  // "Mount"
#define MISSILECOL_SPACE 2
#define SHIP_COLUMN_WIDTH 75
#define MISSILE_COLUMN_WIDTH 85
#define MOUNT_COLUMN_WIDTH 45
#define SPACE_COLUMN_WIDTH 45

// GLOBAL: AOA_2_8_0 0x5E3834
static COCHangerDlg* s_pHangerDlg;

BOOL CALLBACK HangerDlgProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL CALLBACK HangerRacksDlgProc(HWND hWnd, UINT uMsg, WPARAM wParam,
                                 LPARAM lParam);
BOOL CALLBACK HangerGunsDlgProc(HWND hWnd, UINT uMsg, WPARAM wParam,
                                LPARAM lParam);

// FUNCTION: AOA_2_8_0 0x4721E0
// ??0COCHangerDlg@@QAE@XZ
COCHangerDlg::COCHangerDlg() {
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
  m_dwUnused = 0u;
  m_uGuns = 0u;
  m_uMissiles = 0u;
  m_uRack = 1u;
}

// FUNCTION: AOA_2_8_0 0x472290
// ??0SOCRack@@QAE@XZ

// FUNCTION: AOA_2_8_0 0x4722B0
// ??1COCHangerDlg@@QAE@XZ
COCHangerDlg::~COCHangerDlg() {
  FreeIcon();
  m_hRacksWnd = NULL;
  m_hGunsWnd = NULL;
  m_hWnd = NULL;
  SAFE_DELETE_ARRAY(m_psMissiles);
  SAFE_DELETE_ARRAY(m_psGuns);
  SAFE_DELETE_ARRAY(m_psInventory);
  SAFE_DELETE_ARRAY(m_psConfigs);
  SAFE_DELETE_ARRAY(m_psConfigItems);
  SAFE_DELETE_ARRAY(m_psMounts);
  m_cShips.Empty();
}

// Opens the hanger and in it the pages for racks and guns, each in the place
// that a frame in the dialog keeps free.
// FUNCTION: AOA_2_8_0 0x4723E0
// ?Create@COCHangerDlg@@QAEXPAUHINSTANCE__@@PAUHWND__@@H@Z
void COCHangerDlg::Create(HINSTANCE hInstance, HWND hParent, int iUnused) {
  RECT sRect;
  RECT sTabRect;
  POINT sTopLeft, sBottomRight;
  s_pHangerDlg = this;
  m_hWnd = CreateDialog((HINSTANCE)GetWindowLong(hParent, GWL_HINSTANCE),
                        MAKEINTRESOURCE(IDD_OC_HANGER), hParent, HangerDlgProc);
  m_hRacksWnd =
      CreateDialog((HINSTANCE)GetWindowLong(m_hWnd, GWL_HINSTANCE),
                   MAKEINTRESOURCE(IDD_OC_RACKS), m_hWnd, HangerRacksDlgProc);
  m_hGunsWnd =
      CreateDialog((HINSTANCE)GetWindowLong(m_hWnd, GWL_HINSTANCE),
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
  GetWindowRect(GetDlgItem(m_hWnd, IDC_HANGER_TAB_FRAME), &sTabRect);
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

// Sets up the tabs and the list of ships.
// FUNCTION: AOA_2_8_0 0x472560
// ?OnInitDialog@COCHangerDlg@@QAEXPAUHWND__@@@Z
void COCHangerDlg::OnInitDialog(HWND hWnd) {
  TCITEM sTab;
  LVCOLUMN sColumn;
  if (m_hWnd && m_hIconDC) ReleaseDC(m_hWnd, m_hIconDC);
  m_hWnd = hWnd;
  g_pcComm->m_pcOCHdlr->AddListener(this);
  m_hShipList = GetDlgItem(m_hWnd, IDC_OC_SHIPS);
  m_hTab = GetDlgItem(m_hWnd, IDC_HANGER_TAB);
  m_hConfigCombo = GetDlgItem(m_hWnd, IDC_OC_CONFIG);

  memset(&sTab, 0, sizeof(sTab));
  sTab.mask = TCIF_TEXT | TCIF_PARAM;
  sTab.pszText = "Racks";
  sTab.lParam = HANGERTAB_RACKS + 1;
  TabCtrl_InsertItem(m_hTab, HANGERTAB_RACKS, &sTab);
  memset(&sTab, 0, sizeof(sTab));
  sTab.mask = TCIF_TEXT | TCIF_PARAM;
  sTab.pszText = "Guns";
  sTab.lParam = HANGERTAB_GUNS + 1;
  TabCtrl_InsertItem(m_hTab, HANGERTAB_GUNS, &sTab);
  memset(&sTab, 0, sizeof(sTab));
  sTab.mask = TCIF_TEXT | TCIF_PARAM;
  sTab.pszText = "Other Systems";
  sTab.lParam = HANGERTAB_OTHER + 1;
  TabCtrl_InsertItem(m_hTab, HANGERTAB_OTHER, &sTab);

  sColumn.mask = LVCF_WIDTH | LVCF_TEXT;
  sColumn.pszText = "Ship";
  sColumn.cx = SHIP_COLUMN_WIDTH;
  ListView_InsertColumn(m_hShipList, 0, &sColumn);
}

// FUNCTION: AOA_2_8_0 0x4726B0
// ?OnInventory@COCHangerDlg@@UAEXPADI@Z
void COCHangerDlg::OnInventory(char* pcData, unsigned int uSize) {
  m_uInventory = uSize / sizeof(SOCInventoryItem);
  SAFE_DELETE_ARRAY(m_psInventory);
  m_psInventory = (SOCInventoryItem*)new char[uSize];
  memcpy(m_psInventory, pcData, uSize);
  m_bInventory = true;
  CheckReady();
}

// FUNCTION: AOA_2_8_0 0x4727A0
// ?OnMounts@COCHangerDlg@@UAEXPADI@Z
void COCHangerDlg::OnMounts(char* pcData, unsigned int uSize) {
  m_uMounts = uSize / sizeof(SOCMount);
  SAFE_DELETE_ARRAY(m_psMounts);
  m_psMounts = (SOCMount*)new char[uSize];
  memcpy(m_psMounts, pcData, uSize);
  m_bMounts = true;
  CheckReady();
}

// FUNCTION: AOA_2_8_0 0x472890
// ?OnConfigs@COCHangerDlg@@UAEXPADI@Z
void COCHangerDlg::OnConfigs(char* pcData, unsigned int uSize) {
  m_uConfigs = uSize / sizeof(SOCConfig);
  SAFE_DELETE_ARRAY(m_psConfigs);
  m_psConfigs = (SOCConfig*)new char[uSize];
  memcpy(m_psConfigs, pcData, uSize);
  m_bConfigs = true;
  CheckReady();
}

// FUNCTION: AOA_2_8_0 0x472980
// ?OnConfigItems@COCHangerDlg@@UAEXPADI@Z
void COCHangerDlg::OnConfigItems(char* pcData, unsigned int uSize) {
  m_uConfigItems = uSize / sizeof(SOCConfigItem);
  SAFE_DELETE_ARRAY(m_psConfigItems);
  m_psConfigItems = (SOCConfigItem*)new char[uSize];
  memcpy(m_psConfigItems, pcData, uSize);
  m_bConfigItems = true;
  CheckReady();
}

// Keeps the kinds of missiles and lists them with their size and the space that
// they take.
// FUNCTION: AOA_2_8_0 0x472A70
// ?OnMissileList@COCHangerDlg@@UAEXPADI@Z
void COCHangerDlg::OnMissileList(char* pcData, unsigned int uSize) {
  char acText[OC_NAME_MAX];
  m_uMissiles = uSize / sizeof(SOCMountItem);
  SAFE_DELETE_ARRAY(m_psMissiles);
  m_psMissiles = (SOCMountItem*)new char[uSize];
  ListView_DeleteAllItems(m_hMissileList);
  memcpy(m_psMissiles, pcData, uSize);
  SOCMountItem* psMissiles = (SOCMountItem*)pcData;
  for (unsigned int i = 0u; i < m_uMissiles; i++) {
    LVITEM sItem;
    memset(&sItem, 0, sizeof(sItem));
    sItem.mask = LVIF_TEXT | LVIF_PARAM;
    sItem.iItem = i;
    sItem.iSubItem = MISSILECOL_NAME;
    sItem.lParam = psMissiles[i].m_dwId;
    sItem.pszText = psMissiles[i].m_acName;
    ListView_InsertItem(m_hMissileList, &sItem);
    ListView_SetItem(m_hMissileList, &sItem);
    sItem.mask = LVIF_TEXT;
    sItem.iItem = i;
    sItem.iSubItem = MISSILECOL_SIZE;
    itoa(psMissiles[i].m_uSize, acText, DECIMAL_RADIX);
    sItem.pszText = acText;
    ListView_InsertItem(m_hMissileList, &sItem);
    ListView_SetItem(m_hMissileList, &sItem);
    sItem.mask = LVIF_TEXT;
    sItem.iItem = i;
    sItem.iSubItem = MISSILECOL_SPACE;
    itoa(psMissiles[i].m_uSpace, acText, DECIMAL_RADIX);
    sItem.pszText = acText;
    ListView_InsertItem(m_hMissileList, &sItem);
    ListView_SetItem(m_hMissileList, &sItem);
  }
  m_bMissiles = true;
  CheckReady();
}

// FUNCTION: AOA_2_8_0 0x472C90
// ?OnGunList@COCHangerDlg@@UAEXPADI@Z
void COCHangerDlg::OnGunList(char* pcData, unsigned int uSize) {
  m_uGuns = uSize / sizeof(SOCMountItem);
  SAFE_DELETE_ARRAY(m_psGuns);
  m_psGuns = (SOCMountItem*)new char[uSize];
  memcpy(m_psGuns, pcData, uSize);
  m_bGuns = true;
  CheckReady();
}

// FUNCTION: AOA_2_8_0 0x472D80
// ?OnShips@COCHangerDlg@@UAEXPADI@Z
void COCHangerDlg::OnShips(char* pcData, unsigned int uSize) {
  int iShips = uSize / sizeof(SOCInventoryItem);
  ListView_DeleteAllItems(m_hShipList);
  m_cShips.Empty();
  SOCInventoryItem* psItems = (SOCInventoryItem*)pcData;
  for (int i = 0; i < iShips; i++) {
    SOCItem* psShip = new SOCItem;
    m_cShips.Add(1u, &psShip);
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

void COCHangerDlg::OnError(SOCReply* psReply) {}

void COCHangerDlg::MakeIconDC(HDC hDC) {
#line 354
  AOA_ASSERT(m_hIconBitmap);
  if (m_hWnd && m_hIconDC) DeleteDC(m_hIconDC);
  m_hIconDC = CreateCompatibleDC(hDC);
  SelectObject(m_hIconDC, m_hIconBitmap);
}

// FUNCTION: AOA_2_8_0 0x473030
// ?DrawIcon@COCHangerDlg@@QAEXXZ
void COCHangerDlg::DrawIcon() {
  if (m_hIconBitmap) {
    HDC hDC = GetDC(GetDlgItem(m_hWnd, IDC_HANGER_ICON));
    if (!m_hIconDC) s_pHangerDlg->MakeIconDC(hDC);
    RECT sRect;
    POINT sTopLeft, sBottomRight;
    HWND hRectWnd = GetDlgItem(m_hWnd, IDC_HANGER_ICON);
#line 376
    AOA_ASSERT(hRectWnd);
    GetWindowRect(hRectWnd, &sRect);
    sTopLeft.x = sRect.left;
    sTopLeft.y = sRect.top;
    sBottomRight.x = sRect.right;
    sBottomRight.y = sRect.bottom;
    ScreenToClient(m_hWnd, &sTopLeft);
    ScreenToClient(m_hWnd, &sBottomRight);
    BitBlt(hDC, ITEM_ICON_PLACE, ITEM_ICON_SIZE, s_pHangerDlg->m_hIconDC, 0, 0,
           SRCCOPY);
    ReleaseDC(m_hWnd, hDC);
  }
}

// FUNCTION: AOA_2_8_0 0x473190
// ?ShowPrice@COCHangerDlg@@QAEXH@Z
void COCHangerDlg::ShowPrice(int iShip) {
  char acPrice[OC_NUMBER_LEN];
  if (iShip == 0) iShip = ListView_GetSelectionMark(m_hShipList);
  int iPrice = m_cShips[iShip]->m_iPrice;
  for (int i = 0; i < OC_MAX_GUNS; i++) {
    if (m_asGuns[i].m_bUsed) {
      int iSel = ComboBox_GetCurSel(m_asGuns[i].m_hCombo);
      iPrice += ComboBox_GetItemData(m_asGuns[i].m_hCombo, iSel);
    }
  }
  itoa(iPrice, acPrice, DECIMAL_RADIX);
  SetDlgItemText(m_hWnd, IDC_HANGER_PRICE, acPrice);
}

// FUNCTION: AOA_2_8_0 0x473240
// ?SaveConfig@COCHangerDlg@@QAEXXZ
void COCHangerDlg::SaveConfig() {
  char acName[OC_NAME_MAX];
  char acPrice[OC_NAME_MAX];
  DWORD dwPlayerId = g_pcWorld->m_acSelf[0].m_psPlayer->m_dwId;
  GetDlgItemText(m_hWnd, IDC_HANGER_PRICE, acPrice, sizeof(acPrice));
  int iPrice = atoi(acPrice);
  GetDlgItemText(m_hWnd, IDC_OC_CONFIG, acName, sizeof(acName));
  if (strcmp(acName, OC_EMPTY_CONFIG) == 0) {
    MessageBox(NULL,
               "Please Enter a config name into the 'configuration' entry",
               GAME_TITLE, MB_OK);
    return;
  }
  int iShip = ListView_GetSelectionMark(m_hShipList);
  SOCItem* psShip = m_cShips[iShip];
  g_pcComm->m_pcOCHdlr->SaveConfig(dwPlayerId, psShip->m_acName, acName,
                                   iPrice);
}

// FUNCTION: AOA_2_8_0 0x473330
// ?OnConfigSaved@COCHangerDlg@@UAEXK@Z
void COCHangerDlg::OnConfigSaved(DWORD dwConfig) {
  char acGun[OC_NAME_MAX];
  m_iPending = 0;
  for (int i = 0; i < OC_MAX_RACKS; i++) {
    if (m_asRacks[i].m_bUsed) {
      for (unsigned int j = 0u; j < m_asRacks[i].m_cMissiles.m_uCount; j++) {
        m_iPending++;
        g_pcComm->m_pcOCHdlr->AddConfigItem(
            dwConfig, m_asRacks[i].m_iMount,
            m_asRacks[i].m_cMissiles[j].m_pcStr);
      }
    }
    if (m_asGuns[i].m_bUsed) {
      int iSel = ComboBox_GetCurSel(m_asGuns[i].m_hCombo);
      ComboBox_GetLBText(m_asGuns[i].m_hCombo, iSel, acGun);
      m_iPending++;
      g_pcComm->m_pcOCHdlr->AddConfigItem(dwConfig, m_asGuns[i].m_iMount,
                                          acGun);
    }
  }
}

// FUNCTION: AOA_2_8_0 0x473420
// ?OnConfigItemAdded@COCHangerDlg@@UAEXXZ
void COCHangerDlg::OnConfigItemAdded() {
  m_iPending--;
  g_cLog.Printf("COCHangerDlg::OnConfigItemAdded [%d]", m_iPending);
  if (m_iPending == 0) g_pcComm->m_pcOCHdlr->NotifyChanged();
}

// Puts the missiles and guns of the chosen configuration on the ship's
// mounts.
// FUNCTION: AOA_2_8_0 0x473460
// ?OnConfigChosen@COCHangerDlg@@QAEXXZ
void COCHangerDlg::OnConfigChosen() {
  int i;
  for (i = 0; i < OC_MAX_RACKS; i++) {
    m_asRacks[i].m_uSpaceLeft = m_asRacks[i].m_uSpace;
    m_asRacks[i].m_cMissiles.Empty();
    ComboBox_SetCurSel(m_asGuns[i].m_hCombo, 0);
  }
  SOCConfigItem* psItems = m_psConfigItems;
  if (psItems) {
    HWND hCombo = GetDlgItem(m_hWnd, IDC_OC_CONFIG);
    int iSel = ComboBox_GetCurSel(hCombo);
    DWORD dwConfig = ComboBox_GetItemData(hCombo, iSel);
    for (unsigned int j = 0u; j < m_uConfigItems; j++) {
      if (dwConfig == psItems[j].m_dwConfigId) {
        for (unsigned int k = 0u; k < OC_MAX_RACKS; k++) {
          if (m_asRacks[k].m_iMount == psItems[j].m_iMount)
            LoadRack(k, psItems[j].m_dwItemId);
        }
        for (i = 0; i < OC_MAX_GUNS; i++) {
          if (m_asGuns[i].m_iMount == psItems[j].m_iMount) {
            SOCMountItem* psGuns = m_psGuns;
            DWORD dwItem = psItems[j].m_dwItemId;
            if (psGuns) {
              for (unsigned int n = 0u; n < m_uGuns; n++) {
                if (psGuns[n].m_dwId == dwItem) {
                  int iGun = ComboBox_FindString(m_asGuns[i].m_hCombo, -1,
                                                 psGuns[n].m_acName);
                  ComboBox_SetCurSel(m_asGuns[i].m_hCombo, iGun);
                }
              }
            }
          }
        }
      }
    }
  }
  m_uRack = 1u;
  ShowRack();
  ShowPrice(0);
}

// Fills the list of a gun mount with the guns that are small enough for it.
// FUNCTION: AOA_2_8_0 0x473610
// ?FillGunCombo@COCHangerDlg@@QAEXH@Z
void COCHangerDlg::FillGunCombo(int iGun) {
  int iItem = 0;
  if (m_psGuns) {
    SOCMountItem* psGuns = m_psGuns;
    for (unsigned int i = 0u; i < m_uGuns; i++) {
      if (psGuns[i].m_uSize <= m_asGuns[iGun].m_uSize) {
        ComboBox_InsertString(m_asGuns[iGun].m_hCombo, iItem,
                              psGuns[i].m_acName);
        ComboBox_SetItemData(m_asGuns[iGun].m_hCombo, iItem,
                             psGuns[i].m_uSpace);
        ShowWindow(m_asGuns[iGun].m_hCombo, SW_SHOW);
        m_asGuns[iGun].m_bUsed = true;
        iItem++;
      }
    }
    ComboBox_SetCurSel(m_asGuns[iGun].m_hCombo, 0);
  }
}

// Puts a missile on a rack.
// FUNCTION: AOA_2_8_0 0x4736E0
// ?LoadRack@COCHangerDlg@@QAEXHK@Z
void COCHangerDlg::LoadRack(int iRack, DWORD dwItem) {
  char acName[OBJECT_NAME_LEN];
  if (m_psMissiles) {
    SOCMountItem* psMissiles = m_psMissiles;
    for (unsigned int i = 0u; i < m_uMissiles; i++) {
      if (psMissiles[i].m_dwId == dwItem) {
        strcpy(acName, psMissiles[i].m_acName);
        m_asRacks[iRack].m_cMissiles.Add(acName);
        m_asRacks[iRack].m_uSpaceLeft -= psMissiles[i].m_uSpace;
      }
    }
  }
}

// A ship was picked: shows its picture, its mounts and its saved
// configurations.
// FUNCTION: AOA_2_8_0 0x4737F0
// ?ShowShip@COCHangerDlg@@QAEXH@Z
void COCHangerDlg::ShowShip(int iShip) {
  LVITEM sItem;
  char acName[OC_NAME_MAX];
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
  for (i = 0; i < OC_MAX_RACKS; i++) {
    m_asRacks[i].m_uSpace = 0u;
    m_asRacks[i].m_uSpaceLeft = 0u;
    m_asRacks[i].m_iMount = 0;
    m_asRacks[i].m_uSize = 0u;
    m_asRacks[i].m_cMissiles.Empty();
  }
  for (i = 0; i < OC_GUN_COMBOS; i++) {
    m_asGuns[i].m_uSize = 0u;
    m_asGuns[i].m_iMount = 0;
    m_asGuns[i].m_dwUnused = 0u;
    ComboBox_ResetContent(m_asGuns[i].m_hCombo);
    ShowWindow(m_asGuns[i].m_hCombo, SW_HIDE);
    m_asGuns[i].m_bUsed = false;
  }
  SOCMount* psMounts = m_psMounts;
  if (psMounts) {
    for (unsigned int j = 0u; j < m_uMounts; j++) {
      if (dwShip == psMounts[j].m_dwShipId) {
        if (psMounts[j].m_iType == OC_MOUNT_RACK) {
          // the original never sets m_bUsed here, so racks are never saved
          m_asRacks[iRacks].m_uSpace = psMounts[j].m_uSpace;
          m_asRacks[iRacks].m_uSpaceLeft = psMounts[j].m_uSpace;
          m_asRacks[iRacks].m_iMount = psMounts[j].m_iId;
          m_asRacks[iRacks].m_uSize = psMounts[j].m_uSize;
          iRacks++;
        } else if (psMounts[j].m_iType == OC_MOUNT_GUN ||
                   psMounts[j].m_iType == OC_MOUNT_TURRET) {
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
  if (psConfigs) {
    HWND hCombo = GetDlgItem(m_hWnd, IDC_OC_CONFIG);
    ComboBox_ResetContent(hCombo);
    int iItem = 0;
    for (unsigned int j = 0u; j < m_uConfigs; j++) {
      if (psConfigs[j].m_dwShipId == dwShip) {
        ComboBox_InsertString(hCombo, iItem, psConfigs[j].m_acName);
        ComboBox_SetItemData(hCombo, iItem, psConfigs[j].m_dwId);
        iItem++;
      }
    }
    ComboBox_InsertString(hCombo, iItem, OC_EMPTY_CONFIG);
    ComboBox_SetItemData(hCombo, iItem, 0);
    ComboBox_SetCurSel(hCombo, iItem);
  }
  m_uRack = 1u;
  ShowRack();
  ShowPrice(iShip);
}

// FUNCTION: AOA_2_8_0 0x473A60
// ?Show@COCHangerDlg@@QAEXXZ
void COCHangerDlg::Show() {
  if (m_hWnd) {
    ShowWindow(m_hWnd, SW_SHOW);
    ShowWindow(m_hRacksWnd, SW_SHOW);
    ShowWindow(m_hGunsWnd, SW_HIDE);
    ShowWindow(GetDlgItem(m_hWnd, IDC_OC_NOT_YET), SW_HIDE);
    TabCtrl_SetCurSel(m_hTab, HANGERTAB_RACKS);
    ShowTab();
    SetFocus(m_hWnd);
  }
}

// FUNCTION: AOA_2_8_0 0x473B30
// ?Hide@COCHangerDlg@@QAEXXZ
void COCHangerDlg::Hide() {
  if (m_hWnd) {
    TabCtrl_SetCurSel(m_hTab, HANGERTAB_RACKS);
    ShowTab();
    ShowWindow(m_hWnd, SW_HIDE);
  }
}

// FUNCTION: AOA_2_8_0 0x473BD0
// ?HangerDlgProc@@YGHPAUHWND__@@IIJ@Z
BOOL CALLBACK HangerDlgProc(HWND hWnd, UINT uMsg, WPARAM wParam,
                            LPARAM lParam) {
  WORD wId = LOWORD(wParam);
  WORD wNotify = HIWORD(wParam);
  NMLISTVIEW* psNotify = (NMLISTVIEW*)lParam;
  switch (uMsg) {
    case WM_NOTIFY:
      switch (wParam) {
        case IDC_OC_SHIPS:
          if (psNotify->hdr.code == LVN_ITEMCHANGED && psNotify->iItem >= 0 &&
              (psNotify->uNewState & LVIS_SELECTED) && s_pHangerDlg != NULL) {
            s_pHangerDlg->ShowShip(psNotify->iItem);
            return TRUE;
          }
          break;
        case IDC_HANGER_TAB:
          if (psNotify->hdr.code == TCN_SELCHANGE && s_pHangerDlg != NULL) {
            s_pHangerDlg->ShowTab();
            return TRUE;
          }
          break;
      }
      return TRUE;
    case WM_INITDIALOG:
      if (s_pHangerDlg != NULL) {
        s_pHangerDlg->OnInitDialog(hWnd);
        s_pHangerDlg->LoadIcon("blank.bmp");
      }
      return FALSE;
    case WM_PAINT:
      if (s_pHangerDlg != NULL) {
        s_pHangerDlg->DrawIcon();
        return FALSE;
      }
      return TRUE;
    case WM_CLOSE:
      if (s_pHangerDlg != NULL) s_pHangerDlg->FreeIcon();
      return FALSE;
    case WM_SYSCOMMAND:
      if (wParam == SC_CLOSE) EndDialog(hWnd, 1);
      return FALSE;
    case WM_COMMAND:
      if (wId == IDC_OC_SAVE) {
        if (wNotify == BN_CLICKED && s_pHangerDlg != NULL)
          s_pHangerDlg->SaveConfig();
      } else if (wId == IDC_OC_CONFIG) {
        if (wNotify == CBN_SELCHANGE && s_pHangerDlg != NULL)
          s_pHangerDlg->OnConfigChosen();
      }
      return TRUE;
  }
  return FALSE;
}

// FUNCTION: AOA_2_8_0 0x473E20
// ?ShowRack@COCHangerDlg@@QAEXXZ
void COCHangerDlg::ShowRack() {
  char acText[OC_NUMBER_LEN];
  itoa(m_asRacks[m_uRack - 1u].m_uSize, acText, DECIMAL_RADIX);
  SetDlgItemText(m_hRacksWnd, IDC_OC_RACK_SIZE, acText);
  itoa(m_asRacks[m_uRack - 1u].m_uSpace, acText, DECIMAL_RADIX);
  SetDlgItemText(m_hRacksWnd, IDC_OC_RACK_SPACE, acText);
  itoa(m_asRacks[m_uRack - 1u].m_uSpaceLeft, acText, DECIMAL_RADIX);
  SetDlgItemText(m_hRacksWnd, IDC_OC_RACK_LEFT, acText);
  itoa(m_uRack, acText, DECIMAL_RADIX);
  SetDlgItemText(m_hRacksWnd, IDC_OC_RACK, acText);
  HWND hList = GetDlgItem(m_hRacksWnd, IDC_OC_RACK_LIST);
  ListBox_ResetContent(hList);
  for (unsigned int i = 0u; i < m_asRacks[m_uRack - 1u].m_cMissiles.m_uCount;
       i++)
    ListBox_AddString(hList, m_asRacks[m_uRack - 1u].m_cMissiles[i].Str());
}

// Puts the selected missile on the shown rack if it isn't too big for it.
// FUNCTION: AOA_2_8_0 0x473F50
// ?AddMissile@COCHangerDlg@@QAEXXZ
void COCHangerDlg::AddMissile() {
  LVITEM sItem;
  char acName[OBJECT_NAME_LEN];
  HWND hList = GetDlgItem(m_hRacksWnd, IDC_RACKS_MISSILES);
  memset(&sItem, 0, sizeof(sItem));
  sItem.mask = LVIF_IMAGE;
  int iSel = ListView_GetSelectionMark(hList);
  sItem.mask = LVIF_TEXT | LVIF_PARAM;
  sItem.iItem = iSel;
  sItem.iSubItem = 0;
  ListView_GetItem(hList, &sItem);
  SOCMountItem* psMissiles = m_psMissiles;
  DWORD dwItem = sItem.lParam;
  if (psMissiles) {
    for (unsigned int i = 0u; i < m_uMissiles; i++) {
      if (psMissiles[i].m_dwId == dwItem) {
        if (m_asRacks[m_uRack - 1u].m_uSize < psMissiles[i].m_uSize)
          MessageBox(NULL, "Too big for the Rack", GAME_TITLE, MB_OK);
        else if (m_asRacks[m_uRack - 1u].m_uSpaceLeft < psMissiles[i].m_uSpace)
          MessageBox(NULL, "Not enough space left", GAME_TITLE, MB_OK);
        else {
          strcpy(acName, psMissiles[i].m_acName);
          m_asRacks[m_uRack - 1u].m_cMissiles.Add(acName);
          m_asRacks[m_uRack - 1u].m_uSpaceLeft -= psMissiles[i].m_uSpace;
        }
      }
    }
  }
  ShowRack();
}

// FUNCTION: AOA_2_8_0 0x474120
// ?RemoveMissile@COCHangerDlg@@QAEXXZ
void COCHangerDlg::RemoveMissile() {
  char acName[OC_NAME_MAX];
  HWND hList = GetDlgItem(m_hRacksWnd, IDC_OC_RACK_LIST);
  int iSel = ListBox_GetCurSel(hList);
  ListBox_GetText(hList, iSel, acName);
  ListBox_DeleteString(hList, iSel);
  SOCMountItem* psMissiles = m_psMissiles;
  if (psMissiles) {
    unsigned int i;
    for (i = 0u; i < m_uMissiles; i++) {
      if (strcmp(psMissiles[i].m_acName, acName) == 0)
        m_asRacks[m_uRack - 1u].m_uSpaceLeft += psMissiles[i].m_uSpace;
    }
    for (i = 0u; i < m_asRacks[m_uRack - 1u].m_cMissiles.m_uCount; i++) {
      if (strcmp(m_asRacks[m_uRack - 1u].m_cMissiles[i].Str(), acName) == 0)
        m_asRacks[m_uRack - 1u].m_cMissiles.Remove(i, i);
    }
  }
  ShowRack();
}

// FUNCTION: AOA_2_8_0 0x474350
// ?OnInitRacks@COCHangerDlg@@QAEXPAUHWND__@@@Z
void COCHangerDlg::OnInitRacks(HWND hWnd) {
  LVCOLUMN sColumn;
  char acRack[OC_NUMBER_LEN];
  m_hRacksWnd = hWnd;
  m_hMissileList = GetDlgItem(m_hRacksWnd, IDC_RACKS_MISSILES);
  sColumn.mask = LVCF_WIDTH | LVCF_TEXT;
  sColumn.pszText = "Item";
  sColumn.cx = MISSILE_COLUMN_WIDTH;
  ListView_InsertColumn(m_hMissileList, MISSILECOL_NAME, &sColumn);
  sColumn.pszText = "Mount";
  sColumn.cx = MOUNT_COLUMN_WIDTH;
  ListView_InsertColumn(m_hMissileList, MISSILECOL_SIZE, &sColumn);
  sColumn.pszText = "Space";
  sColumn.cx = SPACE_COLUMN_WIDTH;
  ListView_InsertColumn(m_hMissileList, MISSILECOL_SPACE, &sColumn);
  itoa(m_uRack, acRack, DECIMAL_RADIX);
  SetDlgItemText(m_hRacksWnd, IDC_OC_RACK, acRack);
}

// FUNCTION: AOA_2_8_0 0x474410
// ?HangerRacksDlgProc@@YGHPAUHWND__@@IIJ@Z
BOOL CALLBACK HangerRacksDlgProc(HWND hWnd, UINT uMsg, WPARAM wParam,
                                 LPARAM lParam) {
  WORD wId = LOWORD(wParam);
  WORD wNotify = HIWORD(wParam);
  switch (uMsg) {
    case WM_INITDIALOG:
      if (s_pHangerDlg != NULL) s_pHangerDlg->OnInitRacks(hWnd);
      return FALSE;
    case WM_CLOSE:
      if (s_pHangerDlg != NULL) s_pHangerDlg->FreeIcon();
      return FALSE;
    case WM_COMMAND:
      switch (wId) {
        case IDC_OC_NEXT_RACK:
          if (wNotify == BN_CLICKED && s_pHangerDlg != NULL) {
            s_pHangerDlg->m_uRack++;
            if (s_pHangerDlg->m_uRack > s_pHangerDlg->m_uRacks)
              s_pHangerDlg->m_uRack = 1u;
            s_pHangerDlg->ShowRack();
          }
          break;
        case IDC_OC_PREV_RACK:
          if (wNotify == BN_CLICKED && s_pHangerDlg != NULL) {
            s_pHangerDlg->m_uRack--;
            if (s_pHangerDlg->m_uRack < 1u)
              s_pHangerDlg->m_uRack = s_pHangerDlg->m_uRacks;
            s_pHangerDlg->ShowRack();
          }
          break;
        case IDC_OC_ADD_MISSILE:
          if (wNotify == BN_CLICKED && s_pHangerDlg != NULL)
            s_pHangerDlg->AddMissile();
          else
            break;
          // the original has no break here: adding also removes the chosen
          // missile
        case IDC_OC_REMOVE_MISSILE:
          if (wNotify == BN_CLICKED && s_pHangerDlg != NULL)
            s_pHangerDlg->RemoveMissile();
          break;
      }
      // no break here either
    case WM_SYSCOMMAND:
      if (wParam == SC_CLOSE) EndDialog(hWnd, 1);
      return FALSE;
  }
  return FALSE;
}

// FUNCTION: AOA_2_8_0 0x4746A0
// ?HangerGunsDlgProc@@YGHPAUHWND__@@IIJ@Z
BOOL CALLBACK HangerGunsDlgProc(HWND hWnd, UINT uMsg, WPARAM wParam,
                                LPARAM lParam) {
  WORD wNotify = HIWORD(wParam);
  switch (uMsg) {
    case WM_INITDIALOG:
      if (s_pHangerDlg != NULL) s_pHangerDlg->OnInitGuns(hWnd);
      return FALSE;
    case WM_CLOSE:
      if (s_pHangerDlg != NULL) s_pHangerDlg->FreeIcon();
      return FALSE;
    case WM_COMMAND:
      if (wNotify == CBN_SELCHANGE && s_pHangerDlg != NULL)
        s_pHangerDlg->ShowPrice(0);
      // no break in the original
    case WM_SYSCOMMAND:
      if (wParam == SC_CLOSE) EndDialog(hWnd, 1);
      return FALSE;
  }
  return FALSE;
}

// Compiled from headers in this file:
// FUNCTION: AOA_2_8_0 0x4CBE40
// ??1SOCRack@@QAE@XZ
