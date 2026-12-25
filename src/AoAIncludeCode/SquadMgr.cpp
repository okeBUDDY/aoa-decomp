// The squad manager (CGameListenerList), SquadMgr.cpp per its __FILE__
// references. The squad requests are
// one-line forwarders to the comm object.
#include "../AoAClientCode/StdAfx.h"
#define LINKLIST_DEFINE_FIND
#include "../UtilCode/LogFile.hpp"
#include "../UtilCode/DataStream.hpp"
#include "../AoAClientCode/AOAStationDlg.h"
#include "../AoAClientCode/ClientComm.h"

// Marks a stored squad; the version comes next.
#define SQUAD_MAGIC   0x75a67181
#define SQUAD_VERSION 0x10001

// FUNCTION: 0x4c4c90 ?Read@SSquadData@@QAE_NPAVCDataStream@@@Z
bool SSquadData::Read(CDataStream* pcStream)
{
    uint32 uMagic;
    uint32 uVersion;
    uint32 uCount;
    pcStream->Read(uMagic);
    if (uMagic != SQUAD_MAGIC)
    {
        pcStream->Rewind(sizeof(uMagic));
        return false;
    }
    pcStream->Read(uVersion);
    pcStream->Read(m_cName);
    pcStream->Read(m_cStr4c);
    pcStream->Read((uint32&)m_dwId);
    pcStream->Read(uCount);
    if (uCount)
    {
        m_cMembers.SetSize(uCount);
        pcStream->ReadData(m_cMembers.GetList(), m_cMembers.GetCount() * sizeof(DWORD));
    }
    else
        m_cMembers.RemoveAll();
    return true;
}

inline void SSquadData::Write(CDataStream* pcStream)
{
    uint32 uMagic = SQUAD_MAGIC;
    uint32 uVersion = SQUAD_VERSION;
    pcStream->Write(uMagic);
    pcStream->Write(uVersion);
    pcStream->Write(m_cName);
    pcStream->Write(m_cStr4c);
    pcStream->Write((uint32)m_dwId);
    uint32 uCount = m_cMembers.GetCount();
    pcStream->Write(uCount);
    for (unsigned int i = 0; i < uCount; i++)
        pcStream->Write((uint32)m_cMembers[i]);
}

// FUNCTION: 0x4c4fd0 ??0SSquadData@@QAE@XZ
SSquadData::SSquadData()
    : m_cMembers(true)
{
}

// Near miss: the original's copy starts with m_bSimpleCopy = true (the by-value lists of
// OCNameSearch.cpp need false), and loads m_uGrowBy before the count.
// FUNCTION: 0x4c5060 ?GetMembers@SSquadData@@QAE?AV?$CVarArray@K@@XZ
// FUNCTION: 0x4c5190 ?SetName@SSquadData@@QAEXPBD@Z
void SSquadData::SetName(const char* pcName)
{
    if (m_cName == pcName)
        return;
    m_cName = pcName;
    NotifyViews(1, 1);
}

// FUNCTION: 0x4c5360 ?SetLeader@SSquadData@@QAEXK@Z
void SSquadData::SetLeader(DWORD dwId)
{
    AddMember(dwId);
    if (m_cMembers.GetCount() > 1 && m_dwId != dwId)
    {
        for (unsigned int i = 0; i < m_cMembers.GetCount(); i++)
        {
            if (m_cMembers[i] == dwId)
            {
                m_cMembers.MoveItem(i, 0);
                return;
            }
        }
    }
}

// FUNCTION: 0x4c5470 ?AddMember@SSquadData@@QAEXK@Z
void SSquadData::AddMember(DWORD dwId)
{
    if (HasMember(dwId))
        return;
    m_cMembers.Add(dwId);
    NotifyViews(1, 2);
}

// FUNCTION: 0x4c5620
bool SSquadData::HasMember(DWORD dwId)
{
    for (unsigned int i = 0; i < m_cMembers.GetCount(); i++)
        if (m_cMembers[i] == dwId)
            return true;
    return false;
}

// FUNCTION: 0x4c5650
void SSquadData::UpdateView(IGenObjView* pcGenView, int iWhat, int iArg)
{
    CSquadDataView* pcView = (CSquadDataView*)(CClassView*)pcGenView;
#line 267
    AOA_ASSERT(pcGenView);
    switch (iWhat)
    {
    case 1:
        pcView->OnData(this, iArg);
        break;
    case 2:
        pcView->OnChanged(this);
        break;
    case 3:
        pcView->OnRemoved(this);
        break;
    }
}

// FUNCTION: 0x4c56c0
CGameListenerList::CGameListenerList()
    : m_cListeners(true)
{
    m_pcData = NULL;
    InitStore("SquadList.dat");
}

// FUNCTION: 0x4c5810
CGameListenerList::~CGameListenerList()
{
    if (m_pcData)
    {
        delete m_pcData;
        m_pcData = NULL;
    }
}

// FUNCTION: 0x4c5a60 ?InitStore@CGameListenerList@@QAEXPBD@Z
void CGameListenerList::InitStore(const char* pcFile)
{
    if (!pcFile)
    {
        g_cLog.Printf("WARNING -- CSquadInfo::Init Trying szFileStore NULL");
        return;
    }
    m_pcData = new CDataHdlr(pcFile, 0);
    if (!m_pcData->m_bOpen)
        m_pcData->Create(pcFile, 1);
    if (!m_pcData->m_bOpen)
    {
        g_cLog.Printf("PANIC -- CSquadInfo::Init unable to open [%s]", pcFile);
        if (m_pcData)
        {
            delete m_pcData;
            m_pcData = NULL;
        }
    }
    m_cInvites.Remove(-1, -1);
}

// FUNCTION: 0x4c5b70 ?FindSquadById@CGameListenerList@@QAEPAUSSquadData@@K@Z
SSquadData* CGameListenerList::FindSquadById(DWORD dwId)
{
    for (CLinkIDNode<SSquadData, unsigned int>* pcNode = m_cSquadData.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
        if (pcNode->GetItem()->m_dwId == dwId)
            return pcNode->GetItem();
    SSquadData cSquad;
    g_pClientComm->SendGetSquadRecord(dwId);
    if (ReadSquad(&cSquad, dwId))
        return AddSquad(&cSquad);
    return NULL;
}

// FUNCTION: 0x4c5dd0 ?FindSquad@CGameListenerList@@QAEPAUSSquadData@@PBD@Z
SSquadData* CGameListenerList::FindSquad(const char* pcSquad)
{
    for (CLinkIDNode<SSquadData, unsigned int>* pcNode = m_cSquadData.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
        if (pcNode->GetItem()->m_cName.CompareWild(pcSquad, false))
            return pcNode->GetItem();
    for (unsigned int i = 0; i < m_pcData->m_usEntries; i++)
    {
        unsigned int uSize;
        SSquadData* psSquad = (SSquadData*)m_pcData->GetEntry(i, &uSize);
        if (psSquad)
        {
            if (psSquad->m_cName.CompareWild(pcSquad, false))
            {
                g_pClientComm->SendGetSquadRecord(psSquad->m_dwId);
                AddSquad(psSquad);
                delete psSquad;
                return FindSquad(pcSquad);
            }
            delete psSquad;
        }
    }
    return NULL;
}

// FUNCTION: 0x4c5e90 ?AddSquad@CGameListenerList@@QAEPAUSSquadData@@PAU2@@Z
// Near-miss: ours expands three assignments that the original calls.
SSquadData* CGameListenerList::AddSquad(SSquadData* psNew)
{
    for (CLinkIDNode<SSquadData, unsigned int>* pcNode = m_cSquadData.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
    {
        if (pcNode->GetItem()->m_dwId == psNew->m_dwId)
        {
            *pcNode->GetItem() = *psNew;
            return pcNode->GetItem();
        }
    }
    SSquadData* pcSquad = m_cSquadData.AddNode()->m_pcItem;
#line 482
    AOA_ASSERT(pcSquad);
    *pcSquad = *psNew;
    for (unsigned int i = 0; i < m_cListeners.GetCount(); i++)
        m_cListeners[i]->SquadEvent0((int)pcSquad);
    return pcSquad;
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

// FUNCTION: 0x4c61e0 ?SendSquadNote@CGameListenerList@@QAEXPBD00@Z
void CGameListenerList::SendSquadNote(const char* pcTo, const char* pcFrom, const char* pcText)
{
    SSquadNotePacket sNote;
    memset(&sNote, 0, sizeof(sNote));
    strcpy(sNote.m_acTo, pcTo);
    strcpy(sNote.m_acFrom, pcFrom);
    strcpy(sNote.m_acText, pcText);
    g_pClientComm->SendSquadNote(&sNote);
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

// FUNCTION: 0x4c6660
void CGameListenerList::AddListener(IStationBase2* pListener)
{
    if (!pListener)
        return;
    for (unsigned int i = 0; i < m_cListeners.GetCount(); i++)
    {
        if (m_cListeners[i] == pListener)
            return;
    }
    m_cListeners.Add(1, &pListener);
}

// FUNCTION: 0x4c6760
void CGameListenerList::RemoveListener(IStationBase2* pListener)
{
    if (!pListener)
        return;
    for (unsigned int i = 0; i < m_cListeners.GetCount(); i++)
    {
        if (m_cListeners[i] == pListener)
        {
            m_cListeners.Remove(i, i);
            return;
        }
    }
}

// FUNCTION: 0x4c6390 ?ProcessReturnCommand@CGameListenerList@@QAEXPAUSSquadReturn@@@Z
void CGameListenerList::ProcessReturnCommand(SSquadReturn* psReturn)
{
    if (!psReturn)
    {
        g_cLog.Printf("WARNING CSquadMgr::ProcessReturnCommand NULL psSquadCommand");
        return;
    }
    switch (psReturn->m_cCommand)
    {
    case 0:
    case 1:
        DoGetSquadReturn(psReturn);
        break;
    case 2:
        DoInviteReturn(psReturn);
        break;
    case 3:
        DoAcceptInvitationReturn(psReturn);
        break;
    case 5:
        break;
    case 6:
        break;
    case 7:
        break;
    case 8:
        break;
    case 9:
        break;
    case 10:
        break;
    case 11:
        break;
    case 12:
        break;
    case 17:
        break;
    case 13:
        DoSetSquadLeaderReturn(psReturn);
        break;
    case 14:
        DoCreateSquadReturn(psReturn);
        break;
    case 20:
        DoDisbandSquadReturn(psReturn);
        break;
    case 15:
        DoSquadDisbandedReturn(psReturn);
        break;
    case 16:
        DoLeaveSquadReturn(psReturn);
        break;
    case 18:
        DoUninviteReturn(psReturn);
        break;
    case 21:
        DoSearchPlayerReturn(psReturn);
        break;
    case 22:
        DoSearchSquadReturn(psReturn);
        break;
    case 24:
        DoTreatyAcceptedReturn(psReturn);
        break;
    case 25:
        DoTreatyCanceledReturn(psReturn);
        break;
    case 26:
        DoTreatyProposedReturn(psReturn);
        break;
    case 27:
    {
        for (unsigned int i = 0; i < m_cListeners.GetCount(); i++)
            m_cListeners[i]->SquadEvent23((int)psReturn->m_acOwnSquad, (int)psReturn->m_acOtherSquad, psReturn->m_dwKind);
        break;
    }
    default:
        g_cLog.Printf("WARNING CSquadMgr::ProcessReturnCommand unhandled command code [%d]", psReturn->m_cCommand);
        sprintf(m_acError, "AoA Internal Error #1001");
        break;
    }
    g_cLog.Printf("CSquadMgr::ProcessReturnCommand exit");
}

inline void CGameListenerList::DoAcceptInvitationReturn(SSquadReturn* psReturn)
{
    if (psReturn->m_cResult && psReturn->m_cResult != 5 && psReturn->m_cResult != 8)
    {
        g_cLog.Printf("WARNING CSquadMgr::DoAcceptInvitationReturn unhandled command code [%d]", psReturn->m_cResult);
        sprintf(m_acError, "AoA Internal Error #1061%d", psReturn->m_cResult);
    }
}

inline void CGameListenerList::DoSetSquadLeaderReturn(SSquadReturn* psReturn)
{
    if (psReturn->m_cResult && psReturn->m_cResult != 5 && psReturn->m_cResult != 10)
        g_cLog.Printf("WARNING CSquadMgr::DoSetSquadLeaderReturn unhandled result code [%d]", psReturn->m_cResult);
}

inline void CGameListenerList::DoDisbandSquadReturn(SSquadReturn* psReturn)
{
    switch (psReturn->m_cResult)
    {
    case 0:
    {
        for (unsigned int i = 0; i < m_cListeners.GetCount(); i++)
            m_cListeners[i]->SquadEvent5();
        break;
    }
    case 4:
        break;
    case 5:
        break;
    default:
        g_cLog.Printf("WARNING CSquadMgr::DoDisbandSquadReturn unhandled result code [%d]", psReturn->m_cResult);
        break;
    }
}

inline void CGameListenerList::DoSquadDisbandedReturn(SSquadReturn* psReturn)
{
    switch (psReturn->m_cResult)
    {
    case 0:
        break;
    case 4:
        break;
    case 5:
        break;
    default:
        g_cLog.Printf("WARNING CSquadMgr::DoDisbandSquadReturn unhandled result code [%d]", psReturn->m_cResult);
        break;
    }
}

inline void CGameListenerList::DoLeaveSquadReturn(SSquadReturn* psReturn)
{
    if (psReturn->m_cResult)
    {
        if (psReturn->m_cResult != 5 && psReturn->m_cResult != 9)
            g_cLog.Printf("WARNING CSquadMgr::DoLeaveSquadReturn unhandled result code [%d]", psReturn->m_cResult);
    }
    else
    {
        for (unsigned int i = 0; i < m_cListeners.GetCount(); i++)
            m_cListeners[i]->SquadEvent4();
    }
}

inline void CGameListenerList::DoUninviteReturn(SSquadReturn* psReturn)
{
    g_cLog.Printf("WARNING CSquadMgr::DoInviteReturn unhandled result code [%d]", psReturn->m_cResult);
}

// FUNCTION: 0x4c6830 ?ReadSquad@CGameListenerList@@QAE_NPAUSSquadData@@K@Z
bool CGameListenerList::ReadSquad(SSquadData* psSquad, DWORD dwId)
{
    char acName[16];
    sprintf(acName, "%010ld", dwId);
#line 795
    AOA_ASSERT(m_pcData);
    unsigned int uSize;
    char* pcEntry = m_pcData->GetEntry(acName, &uSize);
    if (!pcEntry)
        return false;
    CDataStream* pcStream = new CDataStream(0x400);
    pcStream->Replace(pcEntry, uSize);
    psSquad->Read(pcStream);
    delete pcStream;
    return true;
}

// FUNCTION: 0x4c6a60 ?WriteSquad@CGameListenerList@@QAEXPAUSSquadData@@@Z
void CGameListenerList::WriteSquad(SSquadData* psSquad)
{
    if (!psSquad)
    {
        g_cLog.Printf("WARNING CSquadMgr::SetFileRecord null pcRecord");
        return;
    }
    char acName[16];
    sprintf(acName, "%010ld", psSquad->GetId());
    CDataStream* pcStream = new CDataStream(0x400);
    psSquad->Write(pcStream);
#line 837
    AOA_ASSERT(m_pcData);
    if (!m_pcData->WriteRecord(acName, pcStream->GetBuffer(), 1, pcStream->GetWritten(), 1, 0))
        g_cLog.Printf("PANIC -- CSquadMgr::SetFileRecord %s did NOT write successfully 1", acName);
    if (!m_pcData->Commit(acName, 0))
        g_cLog.Printf("PANIC -- CSquadMgr::SetFileRecord %s did NOT write successfully 2", acName);
    delete pcStream;
    for (unsigned int i = 0; i < m_cListeners.GetCount(); i++)
        m_cListeners[i]->SquadEvent16((int)psSquad);
}

// FUNCTION: 0x4c6cf0 ?UpdateSquad@CGameListenerList@@QAEXPAUSSquadData@@@Z
void CGameListenerList::UpdateSquad(SSquadData* psSquad)
{
    if (!psSquad)
    {
        g_cLog.Printf("WARNING CSquadMgr::SetFileRecord null pcRecord");
        return;
    }
    FindSquadById(psSquad->GetId());
    for (CLinkIDNode<SSquadData, unsigned int>* pcNode = m_cSquadData.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
    {
        if (pcNode->GetItem()->GetId() == psSquad->GetId())
        {
            pcNode->GetItem()->m_cMembers.RemoveAll();
            for (unsigned int i = 0; i < psSquad->GetMembers().GetCount(); i++)
                pcNode->GetItem()->AddMember(psSquad->GetMembers()[i]);
            for (i = 0; i < m_cListeners.GetCount(); i++)
                m_cListeners[i]->SquadEvent16((int)psSquad);
            WriteSquad(pcNode->GetItem());
        }
    }
}

// FUNCTION: 0x4c6ef0 ?RemoveRequest@CGameListenerList@@QAEXK@Z
void CGameListenerList::RemoveRequest(DWORD dwId)
{
    g_pClientComm->SendRemoveRequest(dwId);
    for (unsigned int i = 0; i < m_cRequests.GetCount(); i++)
        if (m_cRequests[i].m_dwUnk24 == dwId)
            m_cRequests.Remove(i, i);
}

// FUNCTION: 0x4c7090 ?AddMessage@CGameListenerList@@QAEXPAUSSquadMessage@@@Z
// Near-miss: registers; the original keeps MoveItem's second index in the parameter slot.
void CGameListenerList::AddMessage(SSquadMessage* pMsg)
{
    SStationEntry sEntry;
    sEntry.m_cStr0 = pMsg->m_acText;
    sEntry.m_cStr0c = pMsg->m_acArgA;
    sEntry.m_cStr18 = pMsg->m_acArgB;
    sEntry.m_dwUnk24 = pMsg->m_dwId;
    sEntry.m_dwUnk28 = pMsg->m_byType;
    m_cRequests.MoveItem(m_cRequests.Add(sEntry), 0);
    for (unsigned int i = 0; i < m_cListeners.GetCount(); i++)
        m_cListeners[i]->SquadEvent13();
}

// FUNCTION: 0x4c7330 ?SetLeader@CGameListenerList@@QAEXKK@Z
void CGameListenerList::SetLeader(DWORD dwSquad, DWORD dwLeader)
{
    FindSquadById(dwSquad);
    for (CLinkIDNode<SSquadData, unsigned int>* pcNode = m_cSquadData.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
    {
        if (pcNode->GetItem()->m_dwId == dwSquad)
        {
            pcNode->GetItem()->SetLeader(dwLeader);
            WriteSquad(pcNode->GetItem());
        }
    }
}

// FUNCTION: 0x4c7550 ?DoGetSquadReturn@CGameListenerList@@QAEXPAUSSquadReturn@@@Z
// Near-miss: ours expands the SSquadData constructor inside FindSquadById, the original calls it.
void CGameListenerList::DoGetSquadReturn(SSquadReturn* psReturn)
{
    if (psReturn->m_cResult)
        return;
    SSquadRecord sRecord = psReturn->m_sSquad;
    SSquadData* psOld = FindSquadById(sRecord.m_dwId);
    SSquadData* psSquad = new SSquadData;
    if (psOld)
        *psSquad = *psOld;
    psSquad->SetName(sRecord.m_acName);
    psSquad->SetText(sRecord.m_acText);
    psSquad->SetLeader(sRecord.m_dwLeader);
    psSquad->SetId(sRecord.m_dwId);
    g_pGame->MarkPlayer(sRecord.m_dwId, sRecord.m_dwLeader);
    WriteSquad(psSquad);
    delete psSquad;
    sprintf(m_acError, "Squad [%s] updated", sRecord.m_acName);
    if (g_pGame->m_acSelf[0].m_pPlayer->m_dwUnk38 == sRecord.m_dwId)
        g_pClientComm->SendRequestSquadList(sRecord.m_acName);
    g_pClientComm->SetSquad(sRecord.m_dwId);
}

// FUNCTION: 0x4c7a60 ?DoCreateSquadReturn@CGameListenerList@@QAEXPAUSSquadReturn@@@Z
void CGameListenerList::DoCreateSquadReturn(SSquadReturn* psReturn)
{
    unsigned int i;
    switch (psReturn->m_cResult)
    {
    case 0:
        for (i = 0; i < m_cListeners.GetCount(); i++)
            m_cListeners[i]->OnSquadDlgDone();
        break;
    case 2:
        for (i = 0; i < m_cListeners.GetCount(); i++)
            m_cListeners[i]->OnSquadNameTaken();
        break;
    case 3:
        for (i = 0; i < m_cListeners.GetCount(); i++)
            m_cListeners[i]->OnAlreadyLeader();
        break;
    default:
        g_cLog.Printf("WARNING CSquadMgr::DoCreateSquadReturn unhandled result code [%d]", psReturn->m_cResult);
        break;
    }
}

#pragma auto_inline(off)
// FUNCTION: 0x4c7b00 ?DoInviteReturn@CGameListenerList@@QAEXPAUSSquadReturn@@@Z
void CGameListenerList::DoInviteReturn(SSquadReturn* psReturn)
{
    switch (psReturn->m_cResult)
    {
    case 0:
    {
        for (unsigned int i = 0; i < m_cListeners.GetCount(); i++)
            m_cListeners[i]->SquadEvent8();
        break;
    }
    case 5:
        break;
    case 6:
        break;
    default:
        g_cLog.Printf("WARNING CSquadMgr::DoInviteReturn unhandled result code [%d]", psReturn->m_cResult);
        break;
    }
}

#pragma auto_inline(on)

// FUNCTION: 0x4c7b60 ?DoSearchPlayerReturn@CGameListenerList@@QAEXPAUSSquadReturn@@@Z
void CGameListenerList::DoSearchPlayerReturn(SSquadReturn* psReturn)
{
    SSquadListEntry sEntry;
    if (psReturn->m_usCount <= 10)
    {
        m_cMembers.Remove(-1, -1);
        for (unsigned int i = 0; i < psReturn->m_usCount; i++)
        {
            sEntry.m_cName = psReturn->m_asFound[i].m_acName;
            sEntry.m_dwId = psReturn->m_asFound[i].m_dwId;
            m_cMembers.Add(sEntry);
            g_pClientComm->GetSquadMgr()->UpdatePlayer(psReturn->m_asFound[i].m_acName, psReturn->m_asFound[i].m_dwId,
                                                       psReturn->m_asFound[i].m_cRank, 1);
        }
        for (i = 0; i < m_cListeners.GetCount(); i++)
            m_cListeners[i]->SquadEvent6();
    }
    else
        g_cLog.Printf("WARNING CSquadMgr::DoSearchPlayerReturn returned [%d] hits", psReturn->m_usCount);
}

// FUNCTION: 0x4c7c90 ?DoSearchSquadReturn@CGameListenerList@@QAEXPAUSSquadReturn@@@Z
void CGameListenerList::DoSearchSquadReturn(SSquadReturn* psReturn)
{
    SSquadListEntry sEntry;
    if (psReturn->m_usCount <= 10)
    {
        m_cSquads.Remove(-1, -1);
        for (unsigned int i = 0; i < psReturn->GetCount(); i++)
        {
            sEntry.m_cName = psReturn->m_asFound[i].m_acName;
            sEntry.m_dwId = psReturn->m_asFound[i].m_dwId;
            m_cSquads.Add(sEntry);
        }
        for (i = 0; i < m_cListeners.GetCount(); i++)
            m_cListeners[i]->SquadEvent7();
    }
    else
        g_cLog.Printf("WARNING CSquadMgr::DoSearchPlayerReturn returned [%d] hits", psReturn->m_usCount);
}

// FUNCTION: 0x4c7da0 ?DoTreatyAcceptedReturn@CGameListenerList@@QAEXPAUSSquadReturn@@@Z
void CGameListenerList::DoTreatyAcceptedReturn(SSquadReturn* psReturn)
{
    CVarArray<STreaty> cList;
    STreaty cTreaty;
    cTreaty.m_cOwnSquad = psReturn->m_acOwnSquad;
    cTreaty.m_cOtherSquad = psReturn->m_acOtherSquad;
    cTreaty.m_iKind = psReturn->m_dwKind;
    cList.Add(cTreaty);
    for (unsigned int i = 0; i < m_cListeners.GetCount(); i++)
        m_cListeners[i]->OnTreatyAccepted((int)&cList, psReturn->m_cResult == 0);
}

// FUNCTION: 0x4c7ed0 ?DoTreatyCanceledReturn@CGameListenerList@@QAEXPAUSSquadReturn@@@Z
void CGameListenerList::DoTreatyCanceledReturn(SSquadReturn* psReturn)
{
    CVarArray<STreaty> cList;
    STreaty cTreaty;
    cTreaty.m_cOwnSquad = psReturn->m_acOwnSquad;
    cTreaty.m_cOtherSquad = psReturn->m_acOtherSquad;
    cTreaty.m_iKind = psReturn->m_dwKind;
    cList.Add(cTreaty);
    for (unsigned int i = 0; i < m_cListeners.GetCount(); i++)
        m_cListeners[i]->OnTreatyCanceled((int)&cList, psReturn->m_cResult == 0);
}

// FUNCTION: 0x4c8000 ?DoTreatyProposedReturn@CGameListenerList@@QAEXPAUSSquadReturn@@@Z
void CGameListenerList::DoTreatyProposedReturn(SSquadReturn* psReturn)
{
    CVarArray<STreaty> cList;
    STreaty cTreaty;
    cTreaty.m_cOwnSquad = psReturn->m_acOwnSquad;
    cTreaty.m_cOtherSquad = psReturn->m_acOtherSquad;
    cTreaty.m_iKind = psReturn->m_dwKind;
    cList.Add(cTreaty);
    for (unsigned int i = 0; i < m_cListeners.GetCount(); i++)
        m_cListeners[i]->OnTreatyProposed((int)&cList, psReturn->m_cResult == 0);
}

// FUNCTION: 0x4c8130
void CGameListenerList::OnOwnSquadList()
{
    unsigned int uCount;
    DWORD* pdwSquads = g_pGame->m_acSelf[0].GetEligibleSquadList(&uCount);
    CGamePlayer* pPlayer = g_pGame->m_acSelf[0].m_pPlayer;
    DWORD dwSquad = pPlayer->m_dwUnk38;
    unsigned int i;
    for (i = 0; i < uCount; i++)
        if (pdwSquads[i] == dwSquad)
            break;
    if (i == uCount)
    {
        pPlayer->m_dwFlags &= ~4;
        if (uCount)
        {
            dwSquad = pdwSquads[0];
            if (g_pGame->m_acSelf[0].m_dwActiveSquad == dwSquad)
                g_pGame->m_acSelf[0].m_pPlayer->m_dwFlags |= 4;
        }
        g_pGame->m_acSelf[0].m_pPlayer->m_dwUnk38 = dwSquad;
    }
    for (i = 0; i < m_cListeners.GetCount(); i++)
        m_cListeners[i]->SquadEvent14(dwSquad);
}

// FUNCTION: 0x4c81e0
void CGameListenerList::Refresh()
{
    for (unsigned int i = 0; i < m_cListeners.GetCount(); i++)
        m_cListeners[i]->SquadEvent15();
}

// FUNCTION: 0x4c8210 ?SetTreatiesTo@CGameListenerList@@QAEXPAV?$CVarArray@USTreaty@@@@@Z
void CGameListenerList::SetTreatiesTo(CVarArray<STreaty>* pcList)
{
    for (unsigned int i = 0; i < m_cListeners.GetCount(); i++)
        m_cListeners[i]->OnTreatiesTo(pcList);
}

// FUNCTION: 0x4c8240 ?SetTreatiesFrom@CGameListenerList@@QAEXPAV?$CVarArray@USTreaty@@@@@Z
void CGameListenerList::SetTreatiesFrom(CVarArray<STreaty>* pcList)
{
    for (unsigned int i = 0; i < m_cListeners.GetCount(); i++)
        m_cListeners[i]->OnTreatiesFrom(pcList);
}

// FUNCTION: 0x4c8270 ?SetTreatiesWith@CGameListenerList@@QAEXPAV?$CVarArray@USTreaty@@@@@Z
void CGameListenerList::SetTreatiesWith(CVarArray<STreaty>* pcList)
{
    for (unsigned int i = 0; i < m_cListeners.GetCount(); i++)
        m_cListeners[i]->OnTreatiesWith(pcList);
}

// Compiled from the headers (inlines, template members and deleting destructors).
// FUNCTION: 0x4c5040 ??_GSSquadData@@UAEPAXI@Z
// FUNCTION: 0x4b1550 ??1SSquadData@@UAE@XZ
// FUNCTION: 0x4c57f0 ??_GCGameListenerList@@UAEPAXI@Z
// FUNCTION: 0x4c8320 ?AddNode@?$CLinkIDList@USSquadData@@I@@QAEPAV?$CLinkIDNode@USSquadData@@I@@XZ
// FUNCTION: 0x4b4e40 ?NotifyViews@?$CClassLinker@USSquadData@@@@QAEXIH@Z
// FUNCTION: 0x4c8600 ?MoveItem@?$CVarArray@K@@QAEXII@Z
// FUNCTION: 0x4c82a0 ??0?$CClassLinker@USSquadData@@@@QAE@XZ
// FUNCTION: 0x4c78e0 ??4?$CClassLinker@USSquadData@@@@QAEAAV0@ABV0@@Z
// FUNCTION: 0x4b4fb0 ??1?$CClassLinker@USSquadData@@@@UAE@XZ
// FUNCTION: 0x4c84d0 ??_G?$CLinkIDNode@USSquadData@@I@@UAEPAXI@Z
// FUNCTION: 0x4c86a0 ??4SStationEntry@@QAEAAU0@ABU0@@Z
// FUNCTION: 0x4c86f0 ??0SStationEntry@@QAE@ABU0@@Z
