// The Squads window (template 0x84). The original file name is unknown.
#include "StdAfx.h"
#include "StationChildB.h"
#include "StationDlg.h"
#include "../AoAIncludeCode/PlayerLoginInfo.hpp"
#include "../AoAIncludeCode/AoA_Notify.hpp"
#include "ClientComm.h"

#define DISPID_BUTTON_CLICK 1
#define IDC_CREATE_SQUAD    0x548

// FUNCTION: 0x404c10
CStationChildB::CStationChildB(CWnd* pcParent)
    : CDialog(IDD_STATION_SQUADS, pcParent),
      m_pcTreaty(new CSquadTreatyDlg(NULL)),
      m_pcRoster(new CSquadRosterDlg(NULL)),
      m_pcPageC(new CSquadPageC(NULL))
{
}

// CObject::operator delete (afx.inl), the out-of-line COMDAT the EH unwind
// funclets of the ctor call when a page's ctor throws.
// FUNCTION: 0x404d20 ??3CObject@@SGXPAX@Z

// FUNCTION: 0x404d30 ??_GCStationChildB@@UAEPAXI@Z
// FUNCTION: 0x404d50 ??1CStationChildB@@UAE@XZ

// FUNCTION: 0x404de0 ?GetMessageMap@CStationChildB@@MBEPBUAFX_MSGMAP@@XZ
BEGIN_MESSAGE_MAP(CStationChildB, CDialog)
    ON_CBN_SELCHANGE(IDC_SQUAD_COMBO, OnSelChangeSquad)
    ON_WM_CLOSE()
END_MESSAGE_MAP()

// FUNCTION: 0x4054a0
void CStationChildB::SquadEvent14(int iSquadId)
{
    unsigned int uCount;
    m_pdwSquads = g_pAOAStationDlg->GetEligibleSquadList(&uCount);
    CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_SQUAD_COMBO);
    pCombo->ResetContent();
    if (m_pdwSquads)
    {
        int iRank = RANK_MEMBER;
        CString strSquad;
        for (unsigned int i = 0; i < uCount; i++)
        {
            SSquadData* pSquad = m_pcSquadMgr->FindSquadById(m_pdwSquads[i]);
            if (pSquad)
            {
                int iIndex = pCombo->InsertString(i, pSquad->m_cName.Str());
                if (m_pdwSquads[i] == (DWORD)iSquadId)
                {
                    pCombo->SetCurSel(iIndex);
                    pCombo->GetLBText(pCombo->GetCurSel(), strSquad);
                    m_pcRoster->ShowSquad(strSquad);
                    m_pcPageC->SetSquad(strSquad);
                    if (m_pcSquadMgr->FindSquad(strSquad)->m_cMembers.m_pacList[0] == m_dwPlayerId)
                        iRank = RANK_SQUAD_LEADER;
                    else
                    {
                        SNotifyKey cKey;
                        if (g_pClientComm->m_pSquadMgr->Fetch((SNotifyRecord*)&cKey, m_dwPlayerId))
                            iRank = cKey.m_bRank;
                    }
                }
            }
        }
        m_pcRoster->SetRank(iRank);
        m_pcTreaty->SetRank(iRank);
        m_pcTreaty->ShowSquad(strSquad);
        m_pcPageC->SetRank(iRank);
        m_pcRoster->ShowWindow(SW_HIDE);
        m_pcTreaty->ShowWindow(SW_HIDE);
        m_pcPageC->ShowWindow(SW_SHOW);
    }
}

// FUNCTION: 0x4056f0
void CStationChildB::OnSelChangeSquad()
{
    CString strSquad;
    CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_SQUAD_COMBO);
    pCombo->GetLBText(pCombo->GetCurSel(), strSquad);
    g_pClientComm->SendChangeMySquad("", strSquad);

    int iRank = RANK_MEMBER;
    if (m_pcSquadMgr->FindSquad(strSquad)->m_cMembers.m_pacList[0] == m_dwPlayerId)
        iRank = RANK_SQUAD_LEADER;
    else
    {
        // Fetch fills only the record's leading (key) fields.
        SNotifyKey cKey;
        if (g_pClientComm->m_pSquadMgr->Fetch((SNotifyRecord*)&cKey, m_dwPlayerId))
            iRank = cKey.m_bRank;
    }

    m_pcTreaty->ShowSquad(strSquad);
    m_pcTreaty->SetRank(iRank);
    m_pcRoster->ShowSquad(strSquad);
    m_pcRoster->SetRank(iRank);
    m_pcPageC->SetRank(iRank);
    m_pcPageC->SetSquad(strSquad);
}

// FUNCTION: 0x405880
void CStationChildB::OnClose()
{
    DestroyWindow();
    CDialog::OnClose();
}

// FUNCTION: 0x4058a0 ?_GetBaseEventSinkMap@CStationChildB@@KGPBUAFX_EVENTSINKMAP@@XZ
// FUNCTION: 0x4058b0 ?GetEventSinkMap@CStationChildB@@MBEPBUAFX_EVENTSINKMAP@@XZ
BEGIN_EVENTSINK_MAP(CStationChildB, CDialog)
    ON_EVENT(CStationChildB, 0x54a, DISPID_BUTTON_CLICK, OnClick54a, VTS_NONE)
    ON_EVENT(CStationChildB, 0x54b, DISPID_BUTTON_CLICK, OnClick54b, VTS_NONE)
    ON_EVENT(CStationChildB, 0x54c, DISPID_BUTTON_CLICK, OnClick54c, VTS_NONE)
    ON_EVENT(CStationChildB, 0x546, DISPID_BUTTON_CLICK, OnClick546, VTS_NONE)
    ON_EVENT(CStationChildB, IDC_CREATE_SQUAD, DISPID_BUTTON_CLICK, OnCreateSquad, VTS_NONE)
    ON_EVENT(CStationChildB, 0x547, DISPID_BUTTON_CLICK, OnClick547, VTS_NONE)
END_EVENTSINK_MAP()

// FUNCTION: 0x405ef0
void CStationChildB::OnCreateSquad()
{
    if (g_pAOAStationDlg)
        g_pAOAStationDlg->ShowSquadNameDlg();
}

// FUNCTION: 0x405e30
void CStationChildB::OnClick546()
{
    CString strSquad;
    CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_SQUAD_COMBO);
    pCombo->GetLBText(pCombo->GetCurSel(), strSquad);
    if (MessageBox("Leave Current Squad, are you sure?", "warning", MB_OKCANCEL) != IDCANCEL)
        m_pcSquadMgr->LeaveSquad(g_cLoginInfo.m_cName.Str(), strSquad);
}

// FUNCTION: 0x405f00
void CStationChildB::OnClick547()
{
    CString strSquad;
    CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_SQUAD_COMBO);
    pCombo->GetLBText(pCombo->GetCurSel(), strSquad);
    if (MessageBox("Retire squad, are you sure?", "warning", MB_OKCANCEL) != IDCANCEL &&
        m_pcSquadMgr->FindSquad(strSquad)->m_cMembers.m_pacList[0] == m_dwPlayerId)
    {
        m_pcSquadMgr->RetireSquad(strSquad);
    }
}
