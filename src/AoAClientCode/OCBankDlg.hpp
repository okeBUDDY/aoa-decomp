// Outerchange bank page: credits, inventory, transaction history and credit
// transfers (OCBankDlg.cpp).
#ifndef OCBANKDLG_HPP
#define OCBANKDLG_HPP

#include "OCHdlr.hpp"
#include "OCNameSearch.hpp"

#define IDD_OC_BANK 0x8F

// sizeof 0x10
// VTABLE: AOA_2_8_0 0x5959C8
class COCBankDlg : public IOCNotify {
 public:
  COCBankDlg();   // 0x4719F0
  ~COCBankDlg();  // 0x471A50

  virtual void OnInventory(char* pcData, unsigned int uSize);     // 0x471CD0
  virtual void OnTransactions(char* pcData, unsigned int uSize);  // 0x471DE0
  virtual void OnError(SOCReply* psReply);  // 0x4010F0 (folded)
  virtual void OnCredits(char* pcData, unsigned int uSize);  // 0x471CA0
  virtual void OnUnusedEvent(
      DWORD dwUnused);  // 0x4010F0 (folded), nothing calls it

  void Create(HINSTANCE hInstance, HWND hParent, int iUnused);  // 0x471A90
  void OnInitDialog(HWND hWnd);                                 // 0x471B40
  void Hide();                                                  // 0x472040
  bool Transfer();                                              // expanded
  void Show();  // 0x47AB80 (shared by several dialogs)

  HWND m_hWnd;                    // +0x04
  HWND m_hHistoryList;            // +0x08
  COCNameSearch* m_pcNameSearch;  // +0x0C
};

#endif
