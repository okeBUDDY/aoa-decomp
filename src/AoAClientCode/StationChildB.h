// The Squads window (template 0x84, ctor 0x404c10, vtable 0x593150, sizeof
// 0x8c): a modeless dialog the station's Squads skin button opens. It owns
// three child pages of 0x74 bytes each. Class and file names are placeholders.
#ifndef STATIONCHILDB_H
#define STATIONCHILDB_H

#include <memory>
#include "SquadRosterDlg.h"
#include "SquadTreatyDlg.h"
#include "SquadPageC.h"

#define IDC_SQUAD_COMBO 0x465

// VTABLE: AOA_2_8_0 0x5930d0 IChatListener
// VTABLE: AOA_2_8_0 0x5930f0 IStationBase2
// VTABLE: AOA_2_8_0 0x593150 CDialog
class CStationChildB : public CDialog, public IStationBase2, public IChatListener
{
public:
    CStationChildB(CWnd* pcParent);     // 0x404c10
    // Destructor is compiler-generated (0x404d50).

    virtual BOOL OnInitDialog();        // 0x404df0
    virtual void DoDataExchange(CDataExchange* pDX);    // 0x4010f0 (folded)
    virtual void SquadEvent14(int iSquadId);    // 0x4054a0 select squad iSquadId
    virtual void SquadEvent16(int iArg);    // 0x4010f0 (empty, folded)

    afx_msg void OnSelChangeSquad();    // 0x4056f0 (combo box 0x465)
    // Click events of the skin buttons (placeholder names).
    void OnClick54a();                  // 0x4058c0
    void OnClick54b();                  // 0x405a90
    void OnClick54c();                  // 0x405c60
    void OnClick546();                  // 0x405e30
    void OnCreateSquad();               // 0x405ef0 (0x548)
    void OnClick547();                  // 0x405f00
    afx_msg void OnClose();             // 0x405880

    std::auto_ptr<CSquadTreatyDlg> m_pcTreaty;     // +0x68
    std::auto_ptr<CSquadRosterDlg> m_pcRoster;   // +0x70
    std::auto_ptr<CSquadPageC>     m_pcPageC;    // +0x78
    CGameListenerList* m_pcSquadMgr;    // +0x80
    DWORD* m_pdwSquads;                 // +0x84 the own squads (GetEligibleSquadList)
    DWORD m_dwPlayerId;                 // +0x88 the own player id

    DECLARE_MESSAGE_MAP()
    DECLARE_EVENTSINK_MAP()
};

#endif
