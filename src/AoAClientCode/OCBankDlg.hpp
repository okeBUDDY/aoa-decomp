// Outerchange bank page: credits, inventory, transaction history and credit
// transfers (OCBankDlg.cpp). The class name is a placeholder.
#ifndef OCBANKDLG_HPP
#define OCBANKDLG_HPP

#include "OCHdlr.hpp"
#include "OCNameSearch.hpp"

#define IDD_OC_BANK     0x8f

// sizeof 0x10
// VTABLE: AOA_2_8_0 0x5959c8
class COCBankDlg : public IOCNotify
{
public:
    COCBankDlg();                       // 0x4719f0
    ~COCBankDlg();                      // 0x471a50

    virtual void OnInventory(char* pcData, unsigned int uSize);     // 0x471cd0
    virtual void OnTransactions(char* pcData, unsigned int uSize);  // 0x471de0
    virtual void OnError(SOCReply* psReply);            // 0x4010f0 (folded)
    virtual void OnCredits(char* pcData, unsigned int uSize);       // 0x471ca0
    virtual void Unknown20(DWORD dwArg);                // 0x4010f0 (folded), nothing calls it

    void Create(HINSTANCE hInstance, HWND hParent, int iArg);   // 0x471a90
    void OnInitDialog(HWND hWnd);                       // 0x471b40
    void Hide();                                        // 0x472040
    bool Transfer();                                    // expanded (placeholder name)
    void Show();                                        // 0x47ab80 (shared by several dialogs)

    HWND           m_hWnd;              // +0x04
    HWND           m_hHistoryList;      // +0x08
    COCNameSearch* m_pcNameSearch;      // +0x0c
};

#endif
