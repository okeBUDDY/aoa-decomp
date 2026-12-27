// The Squads window (template 0x84, ctor 0x404c10, vtable 0x593150, sizeof
// 0x8c): a modeless dialog the station's Squads skin button opens. It owns
// three child pages of 0x74 bytes each. Class and file names are placeholders,
// after the captions.
#ifndef SQUADSDLG_H
#define SQUADSDLG_H

#include <memory>
#include "SquadRosterDlg.h"
#include "SquadTreatyDlg.h"
#include "SquadMessagesDlg.h"

#define IDC_SQUAD_COMBO 0x465

// VTABLE: AOA_2_8_0 0x5930d0 IChatListener
// VTABLE: AOA_2_8_0 0x5930f0 ISquadListener
// VTABLE: AOA_2_8_0 0x593150 CDialog
class CSquadsDlg : public CDialog, public ISquadListener, public IChatListener
{
public:
    CSquadsDlg(CWnd* pcParent);     // 0x404c10
    // Destructor is compiler-generated (0x404d50).

    virtual BOOL OnInitDialog();        // 0x404df0
    virtual void DoDataExchange(CDataExchange* pDX);    // 0x4010f0 (folded)
    virtual void OnActiveSquad(int iSquadId);    // 0x4054a0 select squad iSquadId
    virtual void OnSquadChanged(struct SSquadData* psSquad);    // 0x4010f0 (empty, folded)

    afx_msg void OnSelChangeSquad();    // 0x4056f0 (combo box 0x465)
    // Click events of the skin buttons.
    void OnRosters();                  // 0x4058c0
    void OnDiplomacy();                  // 0x405a90
    void OnMessages();                  // 0x405c60
    void OnLeaveSquad();                  // 0x405e30
    void OnCreateSquad();               // 0x405ef0 (0x548)
    void OnRetireSquad();                  // 0x405f00
    afx_msg void OnClose();             // 0x405880

    std::auto_ptr<CSquadTreatyDlg> m_pcTreaty;     // +0x68
    std::auto_ptr<CSquadRosterDlg> m_pcRoster;   // +0x70
    std::auto_ptr<CSquadMessagesDlg>     m_pcMessages;    // +0x78
    CSquadMgr* m_pcSquadMgr;    // +0x80
    DWORD* m_pdwSquads;                 // +0x84 the own squads (GetEligibleSquadList)
    DWORD m_dwPlayerId;                 // +0x88 the own player id

    DECLARE_MESSAGE_MAP()
    DECLARE_EVENTSINK_MAP()
};

#endif
