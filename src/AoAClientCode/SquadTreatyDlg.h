// Treaties page of the Squads window (IDD 0xba, ctor 0x401000, vtable
// 0x5929b8); same shape as the roster. Class and file names are placeholders.
#ifndef SQUADTREATYDLG_H
#define SQUADTREATYDLG_H

#include "SquadRosterDlg.h"

#define IDD_SQUAD_TREATY    0xba
// VTABLE: AOA_2_8_0 0x592938 IChatListener
// VTABLE: AOA_2_8_0 0x592958 IStationBase2
// VTABLE: AOA_2_8_0 0x5929b8 CDialog
class CSquadTreatyDlg : public CDialog, public IStationBase2, public IChatListener
{
public:
    CSquadTreatyDlg(CWnd* pcParent);    // 0x401000
    // Destructor is compiler-generated (0x4010a0).

    virtual void OnTreatyProposed(int iArg, bool bNotify);  // 0x401ad0
    virtual void OnTreatyAccepted(int iArg, bool bNotify);  // 0x401b20
    virtual void OnTreatyCanceled(int iArg, bool bNotify);  // 0x401b40
    virtual void SquadEvent7();                             // 0x402070 the squad list changed
    void FillSquadList(CVarArray<SSquadListEntry> cList);   // 0x402130
    virtual void OnTreatiesTo(CVarArray<STreaty>* pcList);      // 0x401b60
    virtual void OnTreatiesFrom(CVarArray<STreaty>* pcList);    // 0x401cd0
    virtual void OnTreatiesWith(CVarArray<STreaty>* pcList);    // 0x401e40
    virtual BOOL OnInitDialog();                            // 0x401110
    virtual void DoDataExchange(CDataExchange* pDX);        // 0x4010f0
    virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);   // 0x402830
    void ShowSquad(CString strSquad);                       // 0x4031a0
    void SetRank(int iRank);                                // 0x403270

    afx_msg void OnContextMenu(CWnd* pWnd, CPoint pos);     // 0x402270
    afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);    // 0x402320
    // Context menu commands (placeholder names).
    afx_msg void OnMenu40020();                             // 0x402350
    afx_msg void OnMenu40014();                             // 0x402540
    afx_msg void OnMenu40016();                             // 0x4025d0
    afx_msg void OnMenu40015();                             // 0x402660
    afx_msg void OnMenu40017();                             // 0x4026f0
    afx_msg void OnMenu40018();                             // 0x402780
    afx_msg void OnSquadDetails();                          // 0x402810
    // Skin control events (placeholder names).
    void OnClick53d();                                      // 0x401fc0
    void OnEvent504(LPDISPATCH pItem, long lArg, short sArg1, short sArg2);  // 0x402060
    void OnClick547();                                      // 0x402850
    void OnClick545();                                      // 0x402a60
    void OnClick544();                                      // 0x402c70
    void OnClick542();                                      // 0x402d10
    void OnClick541();                                      // 0x402db0
    void OnClick543();                                      // 0x402e50
    void OnClick546();                                      // 0x402ef0
    void OnClick540();                                      // 0x403100

    CGameListenerList* m_pcSquadMgr;    // +0x68
    CString m_strSquad;                 // +0x6c
    int     m_iRank;                    // +0x70 our rank in the squad (ESquadRank)

    DECLARE_MESSAGE_MAP()
    DECLARE_EVENTSINK_MAP()
};

#endif
