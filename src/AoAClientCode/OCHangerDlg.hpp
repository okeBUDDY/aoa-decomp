// Outerchange hanger page: the player's ships and what is mounted on them.
#ifndef OCHANGERDLG_HPP
#define OCHANGERDLG_HPP

#include "OCHdlr.hpp"
#include "Str.hpp"

#define IDD_OC_HANGER 0x90
#define IDD_OC_GUNS 0xA7
#define IDD_OC_RACKS 0xA8
#define IDC_OC_NOT_YET 0x4DB  // "System Config Not Yet Implemented"
#define IDC_OC_GUN1 0x4DF
#define IDC_OC_GUN2 0x49E
#define IDC_OC_GUN3 0x4E2
#define IDC_OC_GUN4 0x49F
#define IDC_OC_GUN5 0x4E7
#define IDC_OC_GUN6 0x4A0

// The tabs of the hanger page
#define HANGERTAB_RACKS 0
#define HANGERTAB_GUNS 1
#define HANGERTAB_OTHER 2  // "Other Systems"

#define OC_MAX_RACKS 8
#define OC_MAX_GUNS 8
#define OC_GUN_COMBOS 6  // combo boxes the guns page really has

// A missile rack of the ship on show.
struct SOCRack {
  CVarArray<CStr> m_cMissiles;  // +0x00
  unsigned int m_uSize;         // +0x14 the biggest missile it takes
  unsigned int m_uSpace;        // +0x18
  unsigned int m_uSpaceLeft;    // +0x1C
  int m_iMount;                 // +0x20
  bool m_bUsed;                 // +0x24
};

// A gun mount of the ship on show.
struct SOCGun {
  HWND m_hCombo;          // +0x00
  BYTE m_abUnused[0x78];  // +0x04
  unsigned int m_uSize;   // +0x7C the biggest gun it takes
  int m_iMount;           // +0x80
  DWORD m_dwUnused;       // +0x84
  bool m_bUsed;           // +0x88
};

// sizeof 0x6A4
// VTABLE: AOA_2_8_0 0x595A1C
class COCHangerDlg : public IOCNotify {
 public:
  COCHangerDlg();   // 0x4721E0
  ~COCHangerDlg();  // 0x4722B0

  virtual void OnShips(char* pcData, unsigned int uSize);  // 0x472D80
  virtual void OnError(SOCReply* psReply);                 // 0x4010F0 (folded)
  virtual void OnGunList(char* pcData, unsigned int uSize);      // 0x472C90
  virtual void OnMissileList(char* pcData, unsigned int uSize);  // 0x472A70
  virtual void OnConfigs(char* pcData, unsigned int uSize);      // 0x472890
  virtual void OnMounts(char* pcData, unsigned int uSize);       // 0x4727A0
  virtual void OnConfigItems(char* pcData, unsigned int uSize);  // 0x472980
  virtual void OnConfigSaved(DWORD dwConfig);                    // 0x473330
  virtual void OnConfigItemAdded();                              // 0x473420
  virtual void OnInventory(char* pcData, unsigned int uSize);    // 0x4726B0

  void Create(HINSTANCE hInstance, HWND hParent, int iUnused);  // 0x4723E0
  void OnInitDialog(HWND hWnd);                                 // 0x472560
  void DrawIcon();                                              // 0x473030
  void ShowPrice(int iShip);                                    // 0x473190
  void SaveConfig();                                            // 0x473240
  void OnConfigChosen();                                        // 0x473460
  void FillGunCombo(int iGun);                                  // 0x473610
  void LoadRack(int iRack, DWORD dwItem);                       // 0x4736E0
  void ShowShip(int iShip);                                     // 0x4737F0
  void Show();                                                  // 0x473A60
  void Hide();                                                  // 0x473B30
  void ShowRack();                                              // 0x473E20
  void AddMissile();                                            // 0x473F50
  void RemoveMissile();                                         // 0x474120
  void OnInitRacks(HWND hWnd);                                  // 0x474350

  void OnInitGuns(HWND hWnd) {
    m_hGunsWnd = hWnd;
    m_asGuns[0].m_hCombo = GetDlgItem(m_hGunsWnd, IDC_OC_GUN1);
    m_asGuns[1].m_hCombo = GetDlgItem(m_hGunsWnd, IDC_OC_GUN2);
    m_asGuns[2].m_hCombo = GetDlgItem(m_hGunsWnd, IDC_OC_GUN3);
    m_asGuns[3].m_hCombo = GetDlgItem(m_hGunsWnd, IDC_OC_GUN4);
    m_asGuns[4].m_hCombo = GetDlgItem(m_hGunsWnd, IDC_OC_GUN5);
    m_asGuns[5].m_hCombo = GetDlgItem(m_hGunsWnd, IDC_OC_GUN6);
  }
  void FreeIcon() {
    if (m_hIconDC) {
      DeleteDC(m_hIconDC);
      m_hIconDC = NULL;
    }
    if (m_hIconBitmap) {
      DeleteObject(m_hIconBitmap);
      m_hIconBitmap = NULL;
    }
  }
  void LoadIcon(const char* pcFile) {
    m_hIconBitmap =
        (HBITMAP)LoadImage(NULL, pcFile, IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE);
    m_hIconDC = NULL;
  }
  void MakeIconDC(HDC hDC);
  // show the page of the chosen tab
  void ShowTab() {
    int iTab = TabCtrl_GetCurSel(m_hTab);
    if (iTab == HANGERTAB_RACKS) {
      ShowWindow(m_hRacksWnd, SW_SHOW);
      ShowWindow(m_hGunsWnd, SW_HIDE);
      ShowWindow(GetDlgItem(m_hWnd, IDC_OC_NOT_YET), SW_HIDE);
    } else if (iTab == HANGERTAB_GUNS) {
      ShowWindow(m_hRacksWnd, SW_HIDE);
      ShowWindow(m_hGunsWnd, SW_SHOW);
      ShowWindow(GetDlgItem(m_hWnd, IDC_OC_NOT_YET), SW_HIDE);
    } else if (iTab == HANGERTAB_OTHER) {
      ShowWindow(m_hRacksWnd, SW_HIDE);
      ShowWindow(m_hGunsWnd, SW_HIDE);
      ShowWindow(GetDlgItem(m_hWnd, IDC_OC_NOT_YET), SW_SHOW);
    }
  }
  // once every list is here, select the first ship
  void CheckReady() {
    if (m_bShips && m_bConfigs && m_bConfigItems && m_bInventory && m_bMounts &&
        m_bMissiles && m_bGuns) {
      ListView_SetItemState(m_hShipList, 1, LVIS_FOCUSED | LVIS_SELECTED,
                            LVIS_ALL);
      ListView_SetItemState(m_hShipList, 0, LVIS_FOCUSED | LVIS_SELECTED,
                            LVIS_ALL);
    }
  }

  unsigned int m_uRack;             // +0x04 the rack on show, from 1
  unsigned int m_uRacks;            // +0x08
  CVarArray<SOCItem*> m_cShips;     // +0x0C
  HWND m_hWnd;                      // +0x20
  HWND m_hRacksWnd;                 // +0x24
  HWND m_hGunsWnd;                  // +0x28
  HWND m_hTab;                      // +0x2C
  HWND m_hShipList;                 // +0x30
  HWND m_hMissileList;              // +0x34
  HWND m_hConfigCombo;              // +0x38
  HBITMAP m_hIconBitmap;            // +0x3C
  HDC m_hIconDC;                    // +0x40
  DWORD m_dwUnused;                 // +0x44
  SOCInventoryItem* m_psInventory;  // +0x48
  SOCConfig* m_psConfigs;           // +0x4C
  SOCConfigItem* m_psConfigItems;   // +0x50
  SOCMount* m_psMounts;             // +0x54
  SOCMountItem* m_psMissiles;       // +0x58
  SOCMountItem* m_psGuns;           // +0x5C
  unsigned int m_uMissiles;         // +0x60
  unsigned int m_uGuns;             // +0x64
  unsigned int m_uInventory;        // +0x68
  unsigned int m_uMounts;           // +0x6C
  unsigned int m_uConfigs;          // +0x70
  unsigned int m_uConfigItems;      // +0x74
  int m_iPending;                   // +0x78 configuration items on their way
  BYTE m_abUnused[0x80];            // +0x7C
  SOCRack m_asRacks[OC_MAX_RACKS];  // +0xFC
  SOCGun m_asGuns[OC_MAX_GUNS];     // +0x23C
  bool m_bShips;                    // +0x69C which lists have come
  bool m_bConfigs;                  // +0x69D
  bool m_bConfigItems;              // +0x69E
  bool m_bInventory;                // +0x69F
  bool m_bMounts;                   // +0x6A0
  bool m_bMissiles;                 // +0x6A1
  bool m_bGuns;                     // +0x6A2
};

#endif
