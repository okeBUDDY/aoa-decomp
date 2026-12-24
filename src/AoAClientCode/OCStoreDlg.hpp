// Outerchange store page: buy ships, missiles, pods and guns, or sell them.
#ifndef OCSTOREDLG_HPP
#define OCSTOREDLG_HPP

#include "OCHdlr.hpp"

#define IDD_OC_STORE        0x92

// An item on one of the store's lists.
struct SOCStoreItem
{
    char m_acBitmap[OC_NAME_MAX];       // +0x000
    char m_acName[OC_NAME_MAX];         // +0x03c never filled in here
    char m_acDescription[4000];         // +0x078
    int  m_iPrice;                      // +0x1018 never filled in here
};

// The store's tabs, from 1.
enum
{
    OC_TAB_SHIPS    = 1,
    OC_TAB_MISSILES = 2,
    OC_TAB_PODS     = 3,
    OC_TAB_GUNS     = 4,
    OC_TAB_SELL     = 5
};

// vtable 0x595b1c, sizeof 0x94
class COCStoreDlg : public IOCNotify
{
public:
    COCStoreDlg();                      // 0x475800
    ~COCStoreDlg();                     // 0x475910

    virtual void OnCredits(char* pcData, unsigned int uSize);       // 0x475f20
    virtual void OnError(SOCReply* psReply);                        // 0x475f00
    virtual void OnStoreShips(char* pcData, unsigned int uSize);    // 0x476260
    virtual void OnStoreMissiles(char* pcData, unsigned int uSize); // 0x476580
    virtual void OnStorePods(char* pcData, unsigned int uSize);     // 0x4768a0
    virtual void OnStoreGuns(char* pcData, unsigned int uSize);     // 0x476bd0
    virtual void OnOwned(char* pcData, unsigned int uSize);         // 0x475f50

    void FreeGdi();                                                 // 0x475a20
    void Create(HINSTANCE hInstance, HWND hParent, int iArg);       // 0x475a70
    void OnInitDialog(HWND hWnd);                                   // 0x475b20
    void DrawIcon();                                                // 0x476f00
    void ShowItem(int iItem, int iTab);                             // 0x477070
    void ShowShips();                                               // 0x477340
    void ShowPods();                                                // 0x477440
    void ShowGuns();                                                // 0x477540
    void ShowMissiles();                                            // 0x477640
    void ShowOwned();                                               // 0x477740
    void Show();                                                    // 0x477840
    void Hide();                                                    // 0x4778c0

    // the destructor frees through this, so the call stays out of line there
    void Close() { FreeGdi(); }
    void LoadIcon(const char* pcFile)
    {
        m_hIconBitmap = (HBITMAP)LoadImage(NULL, pcFile, IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE);
        m_hIconDC = NULL;
    }
    void MakeIconDC(HDC hDC)
    {
#line 597 "D:\\dv\\aoa\\src\\AoAClientCode\\OCStoreDlg.cpp"
        AOA_ASSERT(m_hIconBitmap);
        if (m_hWnd && m_hIconDC)
            DeleteDC(m_hIconDC);
        m_hIconDC = CreateCompatibleDC(hDC);
        SelectObject(m_hIconDC, m_hIconBitmap);
    }
    // show the list of the chosen tab
    void ShowTab()
    {
        int iTab = TabCtrl_GetCurSel(m_hTab);
        if (iTab == 0)
            ShowShips();
        else if (iTab == 1)
            ShowMissiles();
        else if (iTab == 2)
            ShowPods();
        else if (iTab == 3)
            ShowGuns();
        else if (iTab == 4)
            ShowOwned();
    }

    HWND                     m_hWnd;            // +0x04
    CVarArray<SOCStoreItem*> m_cShips;          // +0x08
    CVarArray<SOCStoreItem*> m_cMissiles;       // +0x1c
    CVarArray<SOCStoreItem*> m_cPods;           // +0x30
    CVarArray<SOCStoreItem*> m_cGuns;           // +0x44
    CVarArray<SOCStoreItem*> m_cOwned;          // +0x58
    HWND                     m_hDescription;    // +0x6c
    HWND                     m_hTab;            // +0x70
    HWND                     m_hShipList;       // +0x74
    HWND                     m_hMissileList;    // +0x78
    HWND                     m_hPodList;        // +0x7c
    HWND                     m_hGunList;        // +0x80
    HWND                     m_hOwnedList;      // +0x84
    HBITMAP                  m_hIconBitmap;     // +0x88
    HDC                      m_hIconDC;         // +0x8c
    HFONT                    m_hFont;           // +0x90
};

#endif
