// The squad manager (CGameListenerList), SquadMgr.cpp per its __FILE__
// references. Most of it is still unwritten. The squad requests are
// one-line forwarders to the comm object.
#include "../AoAClientCode/StdAfx.h"
#include "../AoAClientCode/AOAStationDlg.h"
#include "../AoAClientCode/ClientComm.h"

// FUNCTION: 0x4c5620
bool SSquadData::HasMember(DWORD dwId)
{
    for (unsigned int i = 0; i < m_cMembers.m_uCount; i++)
        if (m_cMembers.m_pacList[i] == dwId)
            return true;
    return false;
}

// FUNCTION: 0x4c6040 ?InviteToSquad@CGameListenerList@@QAEXPBD0@Z
void CGameListenerList::InviteToSquad(const char* pcHandle, const char* pcSquad)
{
    g_pClientComm->SendInviteToSquad(pcHandle, pcSquad);
}

// FUNCTION: 0x4c6060 ?UnInviteToSquad@CGameListenerList@@QAEXPBD0@Z
void CGameListenerList::UnInviteToSquad(const char* pcHandle, const char* pcSquad)
{
    g_pClientComm->SendUnInviteToSquad(pcHandle, pcSquad);
}

// FUNCTION: 0x4c6080 ?AcceptInvitation@CGameListenerList@@QAEXPBD0@Z
void CGameListenerList::AcceptInvitation(const char* pcHandle, const char* pcSquad)
{
    g_pClientComm->SendAcceptInvitation(pcHandle, pcSquad);
}

// FUNCTION: 0x4c60a0 ?AcceptInvitationB@CGameListenerList@@QAEXPBD0@Z
void CGameListenerList::AcceptInvitationB(const char* pcHandle, const char* pcSquad)
{
    g_pClientComm->SendAcceptInvitationB(pcHandle, pcSquad);
}

// FUNCTION: 0x4c60c0 ?SolicitInvitation@CGameListenerList@@QAEXPBD0@Z
void CGameListenerList::SolicitInvitation(const char* pcHandle, const char* pcSquad)
{
    g_pClientComm->SendSolicitInvitation(pcHandle, pcSquad);
}

// FUNCTION: 0x4c60e0 ?UnSolicitInvitation@CGameListenerList@@QAEXPBD0@Z
void CGameListenerList::UnSolicitInvitation(const char* pcHandle, const char* pcSquad)
{
    g_pClientComm->SendUnSolicitInvitation(pcHandle, pcSquad);
}

// FUNCTION: 0x4c6100 ?DenyAllInvites@CGameListenerList@@QAEXPBD0@Z
void CGameListenerList::DenyAllInvites(const char* pcHandle, const char* pcSquad)
{
    g_pClientComm->SendDenyAllInvites(pcHandle, pcSquad);
}

// FUNCTION: 0x4c6120 ?DenyAllInvitesB@CGameListenerList@@QAEXPBD@Z
void CGameListenerList::DenyAllInvitesB(const char* pcName)
{
    g_pClientComm->SendDenyAllInvitesB(pcName);
}

// FUNCTION: 0x4c6140 ?DenyAllInvitesC@CGameListenerList@@QAEXPBD@Z
void CGameListenerList::DenyAllInvitesC(const char* pcName)
{
    g_pClientComm->SendDenyAllInvitesC(pcName);
}

// FUNCTION: 0x4c6160 ?DenySolicitation@CGameListenerList@@QAEXPBD0@Z
void CGameListenerList::DenySolicitation(const char* pcHandle, const char* pcSquad)
{
    g_pClientComm->SendDenySolicitation(pcHandle, pcSquad);
}

// FUNCTION: 0x4c6180 ?RemovePlayerB@CGameListenerList@@QAEXPBD@Z
void CGameListenerList::RemovePlayerB(const char* pcName)
{
    g_pClientComm->SendRemovePlayerFromSquadB(pcName);
}

// FUNCTION: 0x4c61a0 ?RemovePlayerC@CGameListenerList@@QAEXPBD@Z
void CGameListenerList::RemovePlayerC(const char* pcName)
{
    g_pClientComm->SendRemovePlayerFromSquadC(pcName);
}

// FUNCTION: 0x4c61c0 ?SetSquadLeader@CGameListenerList@@QAEXPBD0@Z
void CGameListenerList::SetSquadLeader(const char* pcHandle, const char* pcSquad)
{
    g_pClientComm->SetSquadLeader(pcHandle, pcSquad);
}

// FUNCTION: 0x4c6290 ?PurgeSquad@CGameListenerList@@QAEXPBD@Z
void CGameListenerList::PurgeSquad(const char* pcSquad)
{
    g_pClientComm->SendPurgeSquad(pcSquad);
}

// FUNCTION: 0x4c62b0 ?RetireSquad@CGameListenerList@@QAEXPBD@Z
void CGameListenerList::RetireSquad(const char* pcSquad)
{
    g_pClientComm->SendRetireSquad(pcSquad);
}

// FUNCTION: 0x4c62d0 ?LeaveSquad@CGameListenerList@@QAEXPBD0@Z
void CGameListenerList::LeaveSquad(const char* pcHandle, const char* pcSquad)
{
    g_pClientComm->SendLeaveSquad(pcHandle, pcSquad);
}

// FUNCTION: 0x4c62f0 ?ExpelMember@CGameListenerList@@QAEXPADPBD@Z
void CGameListenerList::ExpelMember(char* pcHandle, const char* pcSquad)
{
    g_pClientComm->SendRemovePlayerFromSquad(pcHandle, pcSquad);
}

// FUNCTION: 0x4c6310 ?ChangeMySquad@CGameListenerList@@QAEXPBD0@Z
void CGameListenerList::ChangeMySquad(const char* pcHandle, const char* pcSquad)
{
    g_pClientComm->SendChangeMySquad(pcHandle, pcSquad);
}

// FUNCTION: 0x4c6330 ?SearchPlayerName@CGameListenerList@@QAEXPBD@Z
void CGameListenerList::SearchPlayerName(const char* pcName)
{
    g_pClientComm->SendRequestSearchOfPlayerName(pcName);
}

// FUNCTION: 0x4c6350 ?SearchSquadName@CGameListenerList@@QAEXPBD@Z
void CGameListenerList::SearchSquadName(const char* pcName)
{
    g_pClientComm->SendRequestSearchOfSquadName(pcName);
}

// FUNCTION: 0x4c6370 ?RequestSquadList@CGameListenerList@@QAEXPBD@Z
void CGameListenerList::RequestSquadList(const char* pcName)
{
    g_pClientComm->SendRequestSquadList(pcName);
}

// FUNCTION: 0x4c7470 ?TreatyAction@CGameListenerList@@QAEXPBDPADH@Z
void CGameListenerList::TreatyAction(const char* pcSquad, char* pcOther, int iAction)
{
    g_pClientComm->SendTreatyAction(pcSquad, pcOther, iAction);
}

// FUNCTION: 0x4c7490 ?TreatyReply@CGameListenerList@@QAEXPBDPADH@Z
void CGameListenerList::TreatyReply(const char* pcSquad, char* pcOther, int iType)
{
    g_pClientComm->SendTreatyReply(pcSquad, pcOther, iType);
}

// FUNCTION: 0x4c74b0 ?ProposeTreaty@CGameListenerList@@QAEXPBDPADH@Z
void CGameListenerList::ProposeTreaty(const char* pcSquad, char* pcOther, int iType)
{
    g_pClientComm->SendProposeSquadTreaty(pcSquad, pcOther, iType);
}

// The comm object's virtual slots 3-5 (station requests 8-10).
// FUNCTION: 0x4c74d0 ?RequestTreatiesTo@CGameListenerList@@QAEXPBD@Z
void CGameListenerList::RequestTreatiesTo(const char* pcSquad)
{
    g_pClientComm->RequestTreatiesTo(pcSquad);
}

// FUNCTION: 0x4c74f0 ?RequestTreatiesFrom@CGameListenerList@@QAEXPBD@Z
void CGameListenerList::RequestTreatiesFrom(const char* pcSquad)
{
    g_pClientComm->RequestTreatiesFrom(pcSquad);
}

// FUNCTION: 0x4c7510 ?RequestTreatiesWith@CGameListenerList@@QAEXPBD@Z
void CGameListenerList::RequestTreatiesWith(const char* pcSquad)
{
    g_pClientComm->RequestTreatiesWith(pcSquad);
}

// FUNCTION: 0x4c7530 ?SetMemberRank@CGameListenerList@@QAEXPADPBDH@Z
void CGameListenerList::SetMemberRank(char* pcHandle, const char* pcSquad, int iRank)
{
    g_pClientComm->SendMakeDeputy(pcHandle, pcSquad, iRank);
}
