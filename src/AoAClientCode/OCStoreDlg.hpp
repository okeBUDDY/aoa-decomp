// Outerchange store page: buy ships, missiles, pods and guns, or sell them.
#ifndef OCSTOREDLG_HPP
#define OCSTOREDLG_HPP

#include "OCHdlr.hpp"

// The places of the store's tabs
#define STORETAB_SHIPS 0
#define STORETAB_MISSILES 1
#define STORETAB_PODS 2
#define STORETAB_GUNS 3
#define STORETAB_SELL 4

#define IDD_OC_STORE 0x92

// What a tab shows, as its item data and ShowItem have it: its place + 1.
enum {
  OC_TAB_SHIPS = 1,
  OC_TAB_MISSILES = 2,
  OC_TAB_PODS = 3,
  OC_TAB_GUNS = 4,
  OC_TAB_SELL = 5
};

// sizeof 0x94
// VTABLE: AOA_2_8_0 0x595B1C
class COCStoreDlg : public IOCNotify {
 public:
  COCStoreDlg();   // 0x475800
  ~COCStoreDlg();  // 0x475910

  virtual void OnCredits(char* pcData, unsigned int uSize);        // 0x475F20
  virtual void OnError(SOCReply* psReply);                         // 0x475F00
  virtual void OnStoreShips(char* pcData, unsigned int uSize);     // 0x476260
  virtual void OnStoreMissiles(char* pcData, unsigned int uSize);  // 0x476580
  virtual void OnStorePods(char* pcData, unsigned int uSize);      // 0x4768A0
  virtual void OnStoreGuns(char* pcData, unsigned int uSize);      // 0x476BD0
  virtual void OnOwned(char* pcData, unsigned int uSize);          // 0x475F50

  void FreeGdi();                                               // 0x475A20
  void Create(HINSTANCE hInstance, HWND hParent, int iUnused);  // 0x475A70
  void OnInitDialog(HWND hWnd);                                 // 0x475B20
  void DrawIcon();                                              // 0x476F00
  void ShowItem(int iItem, int iTab);                           // 0x477070
  void ShowShips();                                             // 0x477340
  void ShowPods();                                              // 0x477440
  void ShowGuns();                                              // 0x477540
  void ShowMissiles();                                          // 0x477640
  void ShowOwned();                                             // 0x477740
  void Show();                                                  // 0x477840
  void Hide();                                                  // 0x4778C0

  // the destructor frees through this, so the call stays out of line there
  void Close() { FreeGdi(); }
  void LoadIcon(const char* pcFile) {
    m_hIconBitmap =
        (HBITMAP)LoadImage(NULL, pcFile, IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE);
    m_hIconDC = NULL;
  }
  void MakeIconDC(HDC hDC);
  // show the list of the chosen tab
  void ShowTab() {
    int iTab = TabCtrl_GetCurSel(m_hTab);
    if (iTab == STORETAB_SHIPS)
      ShowShips();
    else if (iTab == STORETAB_MISSILES)
      ShowMissiles();
    else if (iTab == STORETAB_PODS)
      ShowPods();
    else if (iTab == STORETAB_GUNS)
      ShowGuns();
    else if (iTab == STORETAB_SELL)
      ShowOwned();
  }

  HWND m_hWnd;                      // +0x04
  CVarArray<SOCItem*> m_cShips;     // +0x08
  CVarArray<SOCItem*> m_cMissiles;  // +0x1C
  CVarArray<SOCItem*> m_cPods;      // +0x30
  CVarArray<SOCItem*> m_cGuns;      // +0x44
  CVarArray<SOCItem*> m_cOwned;     // +0x58
  HWND m_hDescription;              // +0x6C
  HWND m_hTab;                      // +0x70
  HWND m_hShipList;                 // +0x74
  HWND m_hMissileList;              // +0x78
  HWND m_hPodList;                  // +0x7C
  HWND m_hGunList;                  // +0x80
  HWND m_hOwnedList;                // +0x84
  HBITMAP m_hIconBitmap;            // +0x88
  HDC m_hIconDC;                    // +0x8C
  HFONT m_hFont;                    // +0x90
};

#endif
