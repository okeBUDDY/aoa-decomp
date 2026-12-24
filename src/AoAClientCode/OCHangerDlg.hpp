// Outerchange hanger page: the player's ships and what is mounted on them.
#ifndef OCHANGERDLG_HPP
#define OCHANGERDLG_HPP

#include "OCHdlr.hpp"
#include "../UtilCode/Str.hpp"

#define IDD_OC_HANGER       0x90
#define IDD_OC_GUNS         0xa7
#define IDD_OC_RACKS        0xa8

#define OC_MAX_RACKS        8
#define OC_MAX_GUNS         8
#define OC_GUN_COMBOS       6           // combo boxes the guns page really has

// A ship the player owns.
struct SOCShip
{
    char m_acBitmap[OC_NAME_MAX];       // +0x000
    char m_acName[OC_NAME_MAX];         // +0x03c
    char m_acDescription[4000];         // +0x078
    int  m_iPrice;                      // +0x1018
};

// A missile rack of the ship on show.
struct SOCRack
{
    CVarArray<CStr> m_cMissiles;        // +0x00
    unsigned int    m_uSize;            // +0x14 the biggest missile it takes
    unsigned int    m_uSpace;           // +0x18
    unsigned int    m_uSpaceLeft;       // +0x1c
    int             m_iMount;           // +0x20
    bool            m_bUsed;            // +0x24
};

// A gun mount of the ship on show.
struct SOCGun
{
    HWND         m_hCombo;              // +0x00
    BYTE         m_abUnk04[0x78];       // +0x04
    unsigned int m_uSize;               // +0x7c the biggest gun it takes
    int          m_iMount;              // +0x80
    DWORD        m_dwUnk84;             // +0x84
    bool         m_bUsed;               // +0x88
};

// vtable 0x595a1c, sizeof 0x6a4
class COCHangerDlg : public IOCNotify
{
public:
    COCHangerDlg();                     // 0x4721e0
    ~COCHangerDlg();                    // 0x4722b0

    virtual void OnShips(char* pcData, unsigned int uSize);         // 0x472d80
    virtual void OnGunList(char* pcData, unsigned int uSize);       // 0x472c90
    virtual void OnMissileList(char* pcData, unsigned int uSize);   // 0x472a70
    virtual void OnConfigs(char* pcData, unsigned int uSize);       // 0x472890
    virtual void OnMounts(char* pcData, unsigned int uSize);        // 0x4727a0
    virtual void OnConfigItems(char* pcData, unsigned int uSize);   // 0x472980
    virtual void OnConfigSaved(DWORD dwConfig);                     // 0x473330
    virtual void OnConfigItemAdded();                               // 0x473420
    virtual void OnInventory(char* pcData, unsigned int uSize);     // 0x4726b0

    void Create(HINSTANCE hInstance, HWND hParent, int iArg);       // 0x4723e0
    void OnInitDialog(HWND hWnd);                                   // 0x472560
    void DrawIcon();                                                // 0x473030
    void ShowPrice(int iShip);                                      // 0x473190
    void SaveConfig();                                              // 0x473240
    void OnConfigChosen();                                          // 0x473460
    void FillGunCombo(int iGun);                                    // 0x473610
    void LoadRack(int iRack, DWORD dwItem);                         // 0x4736e0
    void ShowShip(int iShip);                                       // 0x4737f0
    void Show();                                                    // 0x473a60
    void Hide();                                                    // 0x473b30
    void ShowRack();                                                // 0x473e20
    void AddMissile();                                              // 0x473f50
    void RemoveMissile();                                           // 0x474120
    void OnInitRacks(HWND hWnd);                                    // 0x474350

    void OnInitGuns(HWND hWnd)
    {
        m_hGunsWnd = hWnd;
        m_asGuns[0].m_hCombo = GetDlgItem(m_hGunsWnd, 0x4df);
        m_asGuns[1].m_hCombo = GetDlgItem(m_hGunsWnd, 0x49e);
        m_asGuns[2].m_hCombo = GetDlgItem(m_hGunsWnd, 0x4e2);
        m_asGuns[3].m_hCombo = GetDlgItem(m_hGunsWnd, 0x49f);
        m_asGuns[4].m_hCombo = GetDlgItem(m_hGunsWnd, 0x4e7);
        m_asGuns[5].m_hCombo = GetDlgItem(m_hGunsWnd, 0x4a0);
    }
    void FreeIcon()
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
    }
    void LoadIcon(const char* pcFile)
    {
        m_hIconBitmap = (HBITMAP)LoadImage(NULL, pcFile, IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE);
        m_hIconDC = NULL;
    }
    void MakeIconDC(HDC hDC)
    {
#line 354 "D:\\dv\\aoa\\src\\AoAClientCode\\OCHangerDlg.cpp"
        AOA_ASSERT(m_hIconBitmap);
        if (m_hWnd && m_hIconDC)
            DeleteDC(m_hIconDC);
        m_hIconDC = CreateCompatibleDC(hDC);
        SelectObject(m_hIconDC, m_hIconBitmap);
    }
    // show the page of the chosen tab
    void ShowTab()
    {
        int iTab = TabCtrl_GetCurSel(m_hTab);
        if (iTab == 0)
        {
            ShowWindow(m_hRacksWnd, SW_SHOW);
            ShowWindow(m_hGunsWnd, SW_HIDE);
            ShowWindow(GetDlgItem(m_hWnd, 0x4db), SW_HIDE);
        }
        else if (iTab == 1)
        {
            ShowWindow(m_hRacksWnd, SW_HIDE);
            ShowWindow(m_hGunsWnd, SW_SHOW);
            ShowWindow(GetDlgItem(m_hWnd, 0x4db), SW_HIDE);
        }
        else if (iTab == 2)
        {
            ShowWindow(m_hRacksWnd, SW_HIDE);
            ShowWindow(m_hGunsWnd, SW_HIDE);
            ShowWindow(GetDlgItem(m_hWnd, 0x4db), SW_SHOW);
        }
    }
    // once every list is here, select the first ship
    void CheckReady()
    {
        if (m_bShips && m_bConfigs && m_bConfigItems && m_bInventory && m_bMounts && m_bMissiles && m_bGuns)
        {
            ListView_SetItemState(m_hShipList, 1, LVIS_FOCUSED | LVIS_SELECTED, 0xf);
            ListView_SetItemState(m_hShipList, 0, LVIS_FOCUSED | LVIS_SELECTED, 0xf);
        }
    }

    unsigned int        m_uRack;        // +0x04 the rack on show, from 1
    unsigned int        m_uRacks;       // +0x08
    CVarArray<SOCShip*> m_cShips;       // +0x0c
    HWND                m_hWnd;         // +0x20
    HWND                m_hRacksWnd;    // +0x24
    HWND                m_hGunsWnd;     // +0x28
    HWND                m_hTab;         // +0x2c
    HWND                m_hShipList;    // +0x30
    HWND                m_hMissileList; // +0x34
    HWND                m_hConfigCombo; // +0x38
    HBITMAP             m_hIconBitmap;  // +0x3c
    HDC                 m_hIconDC;      // +0x40
    DWORD               m_dwUnk44;      // +0x44
    SOCInventoryItem*   m_psInventory;  // +0x48
    SOCConfig*          m_psConfigs;    // +0x4c
    SOCConfigItem*      m_psConfigItems;// +0x50
    SOCMount*           m_psMounts;     // +0x54
    SOCMountItem*       m_psMissiles;   // +0x58
    SOCMountItem*       m_psGuns;       // +0x5c
    unsigned int        m_uMissiles;    // +0x60
    unsigned int        m_uGuns;        // +0x64
    unsigned int        m_uInventory;   // +0x68
    unsigned int        m_uMounts;      // +0x6c
    unsigned int        m_uConfigs;     // +0x70
    unsigned int        m_uConfigItems; // +0x74
    int                 m_iPending;     // +0x78 configuration items on their way
    BYTE                m_abUnk7c[0x80];// +0x7c
    SOCRack             m_acRacks[OC_MAX_RACKS];    // +0xfc
    SOCGun              m_asGuns[OC_MAX_GUNS];      // +0x23c
    bool                m_bShips;       // +0x69c which lists have come
    bool                m_bConfigs;     // +0x69d
    bool                m_bConfigItems; // +0x69e
    bool                m_bInventory;   // +0x69f
    bool                m_bMounts;      // +0x6a0
    bool                m_bMissiles;    // +0x6a1
    bool                m_bGuns;        // +0x6a2
};

#endif
