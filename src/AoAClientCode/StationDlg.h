// Station (lobby) dialog (IDD 0x80, ctor 0x408780). Name is a placeholder.
#ifndef STATIONDLG_H
#define STATIONDLG_H

#include "../WinUtilCode/MyDialog.hpp"

#define IDD_STATION 0x80

class CStationDlg : public CMyDialog
{
public:
    CStationDlg();

    // Members past CMyDialog (sizeof 0xd4) are not recovered yet; sizeof() is 0xec.
    DWORD m_adwUnrecovered[6];     // +0xd4
};

extern CStationDlg* g_pStationDlg;  // 0x5e2e10

// Global station window object (AoA_StationDlg.cpp). Placeholder name.
class CStationPanel : public CDialog
{
public:
    void ShowPanel();       // 0x457770
    void ShowPanel2();      // 0x4577b0
};

extern CStationPanel g_cStationPanel;   // 0x5e36f0

#endif
