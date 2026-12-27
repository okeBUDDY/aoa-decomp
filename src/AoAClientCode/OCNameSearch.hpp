// Outerchange player / squad name search dialog (OCNameSearch.cpp).
#ifndef OCNAMESEARCH_HPP
#define OCNAMESEARCH_HPP

#include "AOAStationDlg.h"

#define IDD_OC_NAME_SEARCH  0x91

// sizeof 0xc. It listens to the squad manager, which
// delivers the search results.
// VTABLE: AOA_2_8_0 0x595abc
class COCNameSearch : public ISquadListener
{
public:
    COCNameSearch();                                // 0x475270
    ~COCNameSearch();                               // 0x475280

    virtual void OnPlayersFound();                     // 0x475470
    virtual void OnSquadsFound();                     // 0x4752d0

    void Create(HINSTANCE hInstance, HWND hParent, int iArg);   // 0x475290
    void OnInitDialog(HWND hWnd);                   // 0x475670
    void OnSearch();                                // 0x475390
    void Show();                                    // 0x47ab80 (shared by several dialogs)
    void ShowResults(CVarArray<SSquadListEntry> cList);     // 0x475530

    HWND m_hWnd;                        // +0x04
    HWND m_hResultsListWnd;             // +0x08
};

#endif
