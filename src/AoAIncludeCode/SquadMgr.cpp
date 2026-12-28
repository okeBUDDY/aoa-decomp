#line 2 "D:\\dv\\aoa\\src\\AoAIncludeCode\\SquadMgr.cpp"
#if AOA_VERSION >= AOA_2_9_2
#line 2 "C:\\dv\\aoa\\src\\AoAIncludeCode\\SquadMgr.cpp"
#endif
// The squad manager (CSquadMgr), SquadMgr.cpp per its __FILE__ references. The
// squad requests are one-line forwarders to the comm object.

// the headers below need these first
#if AOA_VERSION >= AOA_2_9_2
#include <setjmp.h>  // not used here, it only sets the number of declarations (docs/pch.md)
#endif
#include "LogFile.hpp"
#include "Str.hpp"
#include "WinTypes.hpp"

#include "AOAStationDlg.h"
#include "ClientComm.h"
#include "DataStream.hpp"
#include "TerrainNames.hpp"
// Not used here: operator= of the squad link (0x4C78E0) depends on the number
// of declarations.

// Marks a stored squad; the version comes next.
#define SQUAD_MAGIC 0x75A67181u
#define SQUAD_VERSION 0x10001u

#define SQUAD_FILE_ROOM 0x400u  // the stream grows when it is not enough
#define SQUAD_FILE_LEN 16       // of a file's name
#if AOA_VERSION >= AOA_2_9_2
#define SQUAD_FILE_NAME "%010d"  // from the id
#else
#define SQUAD_FILE_NAME "%010ld"
#endif

// A list of ids as it is stored in the stream.
inline void ReadIds(CDataStream* pcStream, DWORD* pdwIds, unsigned int uCount) {
  pcStream->ReadData(pdwIds, uCount * sizeof(DWORD));
}

// FUNCTION: AOA_2_8_0 0x4C4C90
// ?Read@CSquadInfo@@QAE_NPAVCDataStream@@@Z
bool CSquadInfo::Read(CDataStream* pcStream) {
  uint32 uMagic;
  uint32 uVersion;
  uint32 uCount;
  pcStream->Read(uMagic);
  if (uMagic != SQUAD_MAGIC) {
    pcStream->Rewind(sizeof(uMagic));
    return false;
  }
  pcStream->Read(uVersion);
  pcStream->Read(m_cName);
  pcStream->Read(m_cText);
  pcStream->Read((uint32&)m_dwId);
  pcStream->Read(uCount);
  if (uCount) {
    m_cMembers.Assign(uCount, NULL);
#if AOA_VERSION >= AOA_2_9_2  // the same, worded otherwise
    ReadIds(pcStream, m_cMembers.GetList(), m_cMembers.GetCount());
#else
    pcStream->ReadData(m_cMembers.GetList(),
                       m_cMembers.GetCount() * sizeof(DWORD));
#endif
  } else
    m_cMembers.RemoveAll();
  return true;
}

// As it is stored in the squad file.
inline void CSquadInfo::Write(CDataStream* pcStream) {
  uint32 uMagic = SQUAD_MAGIC;
  uint32 uVersion = SQUAD_VERSION;
  pcStream->Write(uMagic);
  pcStream->Write(uVersion);
  pcStream->Write(m_cName);
  pcStream->Write(m_cText);
  pcStream->Write((uint32)m_dwId);
  uint32 uCount = m_cMembers.GetCount();
  pcStream->Write(uCount);
  for (unsigned int i = 0u; i < uCount; i++)
    pcStream->Write((uint32)m_cMembers[i]);
}

// FUNCTION: AOA_2_8_0 0x4C4FD0
// ??0CSquadInfo@@QAE@XZ
CSquadInfo::CSquadInfo() {}

// FUNCTION: AOA_2_8_0 0x4C5060
// ?GetMembers@CSquadInfo@@QAE?AV?$CVarArray@K@@XZ
CVarArray<DWORD> CSquadInfo::GetMembers() { return m_cMembers; }

// FUNCTION: AOA_2_8_0 0x4C5190
// ?SetName@CSquadInfo@@QAEXPBD@Z
void CSquadInfo::SetName(const char* pcName) {
  if (m_cName == pcName) return;
  m_cName = pcName;
  NotifyViews(SQUADVIEW_DATA, SQUADDATA_NAME);
}

// FUNCTION: AOA_2_8_0 0x4C5360
// ?SetLeader@CSquadInfo@@QAEXK@Z
void CSquadInfo::SetLeader(DWORD dwId) {
  AddMember(dwId);
  // the original's slip: it compares the squad's id, not the leader's
  if (m_cMembers.GetCount() > 1u && m_dwId != dwId) {
    for (unsigned int i = 0u; i < m_cMembers.GetCount(); i++) {
      if (m_cMembers[i] == dwId) {
        m_cMembers.MoveItem(i, 0u);
        return;
      }
    }
  }
}

// FUNCTION: AOA_2_8_0 0x4C5470
// ?AddMember@CSquadInfo@@QAEXK@Z
void CSquadInfo::AddMember(DWORD dwId) {
  if (HasMember(dwId)) return;
  m_cMembers.Add(dwId);
  NotifyViews(SQUADVIEW_DATA, SQUADDATA_MEMBERS);
}

// FUNCTION: AOA_2_8_0 0x4C5620
// ?HasMember@CSquadInfo@@QAE_NK@Z
bool CSquadInfo::HasMember(DWORD dwId) {
  for (unsigned int i = 0u; i < m_cMembers.GetCount(); i++)
    if (m_cMembers[i] == dwId) return true;
  return false;
}

// FUNCTION: AOA_2_8_0 0x4C5650
// ?UpdateView@CSquadInfo@@UAEXPAV?$CLinkedView@VCSquadInfo@@@@HH@Z
void CSquadInfo::UpdateView(CLinkedView<CSquadInfo>* pcGenView, int iWhat,
                            int iSubject) {
  CSquadDataView* pcView = (CSquadDataView*)pcGenView;
#line LINE_IN(267, 269, 269)
  AOA_ASSERT(pcGenView);
  switch (iWhat) {
    case SQUADVIEW_DATA:
      pcView->OnData(this, iSubject);
      break;
    case SQUADVIEW_CHANGED:
      pcView->OnChanged(this);
      break;
    case SQUADVIEW_REMOVED:
      pcView->OnRemoved(this);
      break;
  }
}

// FUNCTION: AOA_2_8_0 0x4C56C0
// ??0CSquadMgr@@QAE@XZ
CSquadMgr::CSquadMgr() : m_cListeners(true) {
  m_pcData = NULL;
  Init("SquadList.dat");
}

// FUNCTION: AOA_2_8_0 0x4C5810
// ??1CSquadMgr@@UAE@XZ
CSquadMgr::~CSquadMgr() { SAFE_DELETE(m_pcData); }

void CSquadMgr::OnPlayerLoaded(CGameShip* pcShip, bool bSelf) {}

void CSquadMgr::OnSelfRemoved(CGameShip* pcShip, bool bSelf) {}

// FUNCTION: AOA_2_8_0 0x4C5A60
// ?Init@CSquadMgr@@QAEXPBD@Z
void CSquadMgr::Init(const char* szFileStore) {
  if (!szFileStore) {
    g_cLog.Printf("WARNING -- CSquadInfo::Init Trying szFileStore NULL");
    return;
  }
  m_pcData = new CDataHandler(szFileStore, false);
  if (!m_pcData->m_bOpen) m_pcData->ReadIn(szFileStore, true);
  if (!m_pcData->m_bOpen) {
    g_cLog.Printf("PANIC -- CSquadInfo::Init unable to open [%s]", szFileStore);
    SAFE_DELETE(m_pcData);
  }
  m_cInvites.Remove(-1, -1);
}

// FUNCTION: AOA_2_8_0 0x4C5B70
// ?FindSquadById@CSquadMgr@@QAEPAVCSquadInfo@@K@Z
CSquadInfo* CSquadMgr::FindSquadById(DWORD dwId) {
  for (CLinkIDNode<CSquadInfo, unsigned int>* pcNode =
           m_cSquadData.m_pcFirstNode;
       pcNode; pcNode = pcNode->m_pcNext)
    if (pcNode->GetItem()->GetId() == dwId) return pcNode->m_pcItem;
  CSquadInfo cSquad;
  g_pcComm->SendGetSquadRecord(dwId);
  if (GetFileRecord(&cSquad, dwId)) return AddSquad(&cSquad);
  return NULL;
}

// FUNCTION: AOA_2_8_0 0x4C5DD0
// ?FindSquad@CSquadMgr@@QAEPAVCSquadInfo@@PBD@Z
CSquadInfo* CSquadMgr::FindSquad(const char* pcSquad) {
  for (CLinkIDNode<CSquadInfo, unsigned int>* pcNode =
           m_cSquadData.m_pcFirstNode;
       pcNode; pcNode = pcNode->m_pcNext)
    if (pcNode->GetItem()->m_cName.CompareWild(pcSquad, false))
      return pcNode->GetItem();
  for (unsigned int i = 0u; i < m_pcData->m_wEntries; i++) {
    unsigned int uSize;
    // the original's slip: the entry is what Write stored, not an object
    CSquadInfo* psSquad = (CSquadInfo*)m_pcData->GetEntry(i, &uSize);
    if (psSquad) {
      if (psSquad->m_cName.CompareWild(pcSquad, false)) {
        g_pcComm->SendGetSquadRecord(psSquad->m_dwId);
        AddSquad(psSquad);
        delete psSquad;
        return FindSquad(pcSquad);
      }
      delete psSquad;
    }
  }
  return NULL;
}

// FUNCTION: AOA_2_8_0 0x4C5E90
// ?AddSquad@CSquadMgr@@QAEPAVCSquadInfo@@PAV2@@Z
CSquadInfo* CSquadMgr::AddSquad(CSquadInfo* psNew) {
  for (CLinkIDNode<CSquadInfo, unsigned int>* pcNode =
           m_cSquadData.m_pcFirstNode;
       pcNode; pcNode = pcNode->m_pcNext) {
    if (pcNode->GetItem()->m_dwId == psNew->m_dwId) {
      *pcNode->GetItem() = *psNew;
      return pcNode->GetItem();
    }
  }
  CSquadInfo* pcSquad = m_cSquadData.AddItem();
#line LINE_IN(482, 484, 484)
  AOA_ASSERT(pcSquad);
  *pcSquad = *psNew;
  for (unsigned int i = 0u; i < m_cListeners.GetCount(); i++)
    m_cListeners[i]->OnSquadAdded(pcSquad);
  return pcSquad;
}

// FUNCTION: AOA_2_8_0 0x4C6040
// ?InviteToSquad@CSquadMgr@@QAEXPBD0@Z
void CSquadMgr::InviteToSquad(const char* pcHandle, const char* pcSquad) {
  g_pcComm->SendInviteToSquad(pcHandle, pcSquad);
}

// FUNCTION: AOA_2_8_0 0x4C6060
// ?UnInviteToSquad@CSquadMgr@@QAEXPBD0@Z
void CSquadMgr::UnInviteToSquad(const char* pcHandle, const char* pcSquad) {
  g_pcComm->SendUnInviteToSquad(pcHandle, pcSquad);
}

// FUNCTION: AOA_2_8_0 0x4C6080
// ?AcceptInvitation@CSquadMgr@@QAEXPBD0@Z
void CSquadMgr::AcceptInvitation(const char* pcHandle, const char* pcSquad) {
  g_pcComm->SendAcceptInvitation(pcHandle, pcSquad);
}

// FUNCTION: AOA_2_8_0 0x4C60A0
// ?AcceptSolicitation@CSquadMgr@@QAEXPBD0@Z
void CSquadMgr::AcceptSolicitation(const char* pcHandle, const char* pcSquad) {
  g_pcComm->SendAcceptSolicitation(pcHandle, pcSquad);
}

// FUNCTION: AOA_2_8_0 0x4C60C0
// ?SolicitInvitation@CSquadMgr@@QAEXPBD0@Z
void CSquadMgr::SolicitInvitation(const char* pcHandle, const char* pcSquad) {
  g_pcComm->SendSolicitInvitation(pcHandle, pcSquad);
}

// FUNCTION: AOA_2_8_0 0x4C60E0
// ?UnSolicitInvitation@CSquadMgr@@QAEXPBD0@Z
void CSquadMgr::UnSolicitInvitation(const char* pcHandle, const char* pcSquad) {
  g_pcComm->SendUnSolicitInvitation(pcHandle, pcSquad);
}

// FUNCTION: AOA_2_8_0 0x4C6100
// ?DenyInvite@CSquadMgr@@QAEXPBD0@Z
void CSquadMgr::DenyInvite(const char* pcHandle, const char* pcSquad) {
  g_pcComm->SendDenyInvite(pcHandle, pcSquad);
}

// FUNCTION: AOA_2_8_0 0x4C6120
// ?DenyAllInvites@CSquadMgr@@QAEXPBD@Z
void CSquadMgr::DenyAllInvites(const char* pcName) {
  g_pcComm->SendDenyAllInvites(pcName);
}

// FUNCTION: AOA_2_8_0 0x4C6140
// ?UndenyAllInvites@CSquadMgr@@QAEXPBD@Z
void CSquadMgr::UndenyAllInvites(const char* pcName) {
  g_pcComm->SendUndenyAllInvites(pcName);
}

// FUNCTION: AOA_2_8_0 0x4C6160
// ?DenySolicitation@CSquadMgr@@QAEXPBD0@Z
void CSquadMgr::DenySolicitation(const char* pcHandle, const char* pcSquad) {
  g_pcComm->SendDenySolicitation(pcHandle, pcSquad);
}

// FUNCTION: AOA_2_8_0 0x4C6180
// ?DenyAllSolicitations@CSquadMgr@@QAEXPBD@Z
void CSquadMgr::DenyAllSolicitations(const char* pcName) {
  g_pcComm->SendDenyAllSolicitations(pcName);
}

// FUNCTION: AOA_2_8_0 0x4C61A0
// ?UndenyAllSolicitations@CSquadMgr@@QAEXPBD@Z
void CSquadMgr::UndenyAllSolicitations(const char* pcName) {
  g_pcComm->SendUndenyAllSolicitations(pcName);
}

// FUNCTION: AOA_2_8_0 0x4C61C0
// ?SetSquadLeader@CSquadMgr@@QAEXPBD0@Z
void CSquadMgr::SetSquadLeader(const char* pcHandle, const char* pcSquad) {
  g_pcComm->SetSquadLeader(pcHandle, pcSquad);
}

// FUNCTION: AOA_2_8_0 0x4C61E0
// ?CreateSquad@CSquadMgr@@QAEXPBD00@Z
void CSquadMgr::CreateSquad(const char* pcLeader, const char* pcSquad,
                            const char* pcText) {
  SPacketSquadCommand sCreate;
  memset(&sCreate, 0, sizeof(sCreate));
  strcpy(sCreate.m_acHandle, pcLeader);
  strcpy(sCreate.m_acSquad, pcSquad);
  strcpy(sCreate.m_acText, pcText);
  g_pcComm->SendCreateSquad(&sCreate);
}

// FUNCTION: AOA_2_8_0 0x4C6290
// ?PurgeSquad@CSquadMgr@@QAEXPBD@Z
void CSquadMgr::PurgeSquad(const char* pcSquad) {
  g_pcComm->SendPurgeSquad(pcSquad);
}

// FUNCTION: AOA_2_8_0 0x4C62B0
// ?RetireSquad@CSquadMgr@@QAEXPBD@Z
void CSquadMgr::RetireSquad(const char* pcSquad) {
  g_pcComm->SendRetireSquad(pcSquad);
}

// FUNCTION: AOA_2_8_0 0x4C62D0
// ?LeaveSquad@CSquadMgr@@QAEXPBD0@Z
void CSquadMgr::LeaveSquad(const char* pcHandle, const char* pcSquad) {
  g_pcComm->SendLeaveSquad(pcHandle, pcSquad);
}

// FUNCTION: AOA_2_8_0 0x4C62F0
// ?ExpelMember@CSquadMgr@@QAEXPADPBD@Z
void CSquadMgr::ExpelMember(char* pcHandle, const char* pcSquad) {
  g_pcComm->SendRemovePlayerFromSquad(pcHandle, pcSquad);
}

// FUNCTION: AOA_2_8_0 0x4C6310
// ?ChangeMySquad@CSquadMgr@@QAEXPBD0@Z
void CSquadMgr::ChangeMySquad(const char* pcHandle, const char* pcSquad) {
#if AOA_VERSION >= AOA_2_8_2
  g_pcComm->SendChangeMySquad(pcSquad);
#else
  g_pcComm->SendChangeMySquad(pcHandle, pcSquad);
#endif
}

// FUNCTION: AOA_2_8_0 0x4C6330
// ?SearchPlayerName@CSquadMgr@@QAEXPBD@Z
void CSquadMgr::SearchPlayerName(const char* pcName) {
  g_pcComm->SendRequestSearchOfPlayerName(pcName);
}

// FUNCTION: AOA_2_8_0 0x4C6350
// ?SearchSquadName@CSquadMgr@@QAEXPBD@Z
void CSquadMgr::SearchSquadName(const char* pcName) {
  g_pcComm->SendRequestSearchOfSquadName(pcName);
}

// FUNCTION: AOA_2_8_0 0x4C6370
// ?RequestSquadList@CSquadMgr@@QAEXPBD@Z
void CSquadMgr::RequestSquadList(const char* pcName) {
  g_pcComm->SendRequestSquadList(pcName);
}

// What the station answered to one of the squad commands; the listeners are the
// dialogs that show squads.
inline void CSquadMgr::DoAcceptInvitationReturn(SSquadReturn* psReturn) {
  if (psReturn->m_cResult) {
    if (psReturn->m_cResult != SQUADRESULT_ANSWERED &&
        psReturn->m_cResult != SQUADRESULT_ACCEPT) {
      g_cLog.Printf(
          "WARNING CSquadMgr::DoAcceptInvitationReturn unhandled command code "
          "[%d]",
          psReturn->m_cResult);
      sprintf(m_acError, "AoA Internal Error #1061%d", psReturn->m_cResult);
    }
#if AOA_VERSION >= AOA_2_8_2
  } else {
    for (unsigned int i = 0u; i < m_cListeners.GetCount(); i++)
      m_cListeners[i]->OnInviteAccepted();
#endif
  }
}

inline void CSquadMgr::DoSetSquadLeaderReturn(SSquadReturn* psReturn) {
  if (psReturn->m_cResult && psReturn->m_cResult != SQUADRESULT_ANSWERED &&
      psReturn->m_cResult != SQUADRESULT_LEADER)
    g_cLog.Printf(
        "WARNING CSquadMgr::DoSetSquadLeaderReturn unhandled result code [%d]",
        psReturn->m_cResult);
}

inline void CSquadMgr::DoDisbandSquadReturn(SSquadReturn* psReturn) {
  switch (psReturn->m_cResult) {
    case SQUADRESULT_OK: {
      for (unsigned int i = 0u; i < m_cListeners.GetCount(); i++)
        m_cListeners[i]->OnSquadDisbanded();
      break;
    }
    case SQUADRESULT_DISBAND:
      break;
    case SQUADRESULT_ANSWERED:
      break;
    default:
      g_cLog.Printf(
          "WARNING CSquadMgr::DoDisbandSquadReturn unhandled result code [%d]",
          psReturn->m_cResult);
      break;
  }
}

inline void CSquadMgr::DoSquadDisbandedReturn(SSquadReturn* psReturn) {
  switch (psReturn->m_cResult) {
    case SQUADRESULT_OK:
      break;
    case SQUADRESULT_DISBAND:
      break;
    case SQUADRESULT_ANSWERED:
      break;
    default:
      g_cLog.Printf(
          "WARNING CSquadMgr::DoDisbandSquadReturn unhandled result code [%d]",
          psReturn->m_cResult);
      break;
  }
}

inline void CSquadMgr::DoLeaveSquadReturn(SSquadReturn* psReturn) {
  if (psReturn->m_cResult) {
    if (psReturn->m_cResult != SQUADRESULT_ANSWERED &&
        psReturn->m_cResult != SQUADRESULT_LEAVE)
      g_cLog.Printf(
          "WARNING CSquadMgr::DoLeaveSquadReturn unhandled result code [%d]",
          psReturn->m_cResult);
  } else {
    for (unsigned int i = 0u; i < m_cListeners.GetCount(); i++)
      m_cListeners[i]->OnSquadLeft();
  }
}

inline void CSquadMgr::DoUninviteReturn(SSquadReturn* psReturn) {
  g_cLog.Printf("WARNING CSquadMgr::DoInviteReturn unhandled result code [%d]",
                psReturn->m_cResult);
}

// FUNCTION: AOA_2_8_0 0x4C6390
// ?ProcessReturnCommand@CSquadMgr@@QAEXPAUSSquadReturn@@@Z
void CSquadMgr::ProcessReturnCommand(SSquadReturn* psSquadCommand) {
  if (!psSquadCommand) {
    g_cLog.Printf(
        "WARNING CSquadMgr::ProcessReturnCommand NULL psSquadCommand");
    return;
  }
  switch (psSquadCommand->m_cCommand) {
    case 0:
    case SQUAD_GET_RECORD:
      DoGetSquadReturn(psSquadCommand);
      break;
    case SQUAD_INVITE:
      DoInviteReturn(psSquadCommand);
      break;
    case SQUAD_ACCEPT:
      DoAcceptInvitationReturn(psSquadCommand);
      break;
    case SQUAD_SOLICIT:
      break;
    case SQUAD_UNSOLICIT:
      break;
    case SQUAD_DENY_SOLICIT:
      break;
    case SQUAD_DENY_ALL_SOLICITS:
      break;
    case SQUAD_UNDENY_ALL_SOLICITS:
      break;
    case SQUAD_DENY_INVITE:
      break;
    case SQUAD_DENY_ALL_INVITES:
      break;
    case SQUAD_UNDENY_ALL_INVITES:
      break;
    case SQUAD_REMOVE_PLAYER:
      break;
    case SQUAD_SET_LEADER:
      DoSetSquadLeaderReturn(psSquadCommand);
      break;
    case SQUAD_CREATE:
      DoCreateSquadReturn(psSquadCommand);
      break;
    case SQUAD_RETIRE:
      DoDisbandSquadReturn(psSquadCommand);
      break;
    case SQUAD_PURGE:
      DoSquadDisbandedReturn(psSquadCommand);
      break;
    case SQUAD_LEAVE:
      DoLeaveSquadReturn(psSquadCommand);
      break;
    case SQUAD_UNINVITE:
      DoUninviteReturn(psSquadCommand);
      break;
    case SQUAD_SEARCH_PLAYER:
      DoSearchPlayerReturn(psSquadCommand);
      break;
    case SQUAD_SEARCH_SQUAD:
      DoSearchSquadReturn(psSquadCommand);
      break;
    case SQUAD_TREATY_ACCEPT:
      DoTreatyAcceptedReturn(psSquadCommand);
      break;
    case SQUAD_TREATY_CANCEL:
      DoTreatyCanceledReturn(psSquadCommand);
      break;
    case SQUAD_TREATY_PROPOSE:
      DoTreatyProposedReturn(psSquadCommand);
      break;
    case SQUAD_SET_RANK: {
      for (unsigned int i = 0u; i < m_cListeners.GetCount(); i++)
        m_cListeners[i]->OnRankChanged(psSquadCommand->m_acOwnSquad,
                                       psSquadCommand->m_acOtherSquad,
                                       psSquadCommand->m_dwKind);
      break;
    }
#if AOA_VERSION >= AOA_2_8_2
    case SQUAD_ACCEPT_SOLICIT: {
      for (unsigned int i = 0u; i < m_cListeners.GetCount(); i++)
        m_cListeners[i]->OnSolicitationAccepted();
      break;
    }
    case SQUAD_CHANGE_MINE:
      break;
#endif
    default:
      g_cLog.Printf(
          "WARNING CSquadMgr::ProcessReturnCommand unhandled command code [%d]",
          psSquadCommand->m_cCommand);
      sprintf(m_acError, "AoA Internal Error #1001");
      break;
  }
  g_cLog.Printf("CSquadMgr::ProcessReturnCommand exit");
}

// FUNCTION: AOA_2_8_0 0x4C6660
// ?AddListener@CSquadMgr@@QAEXPAVISquadListener@@@Z
void CSquadMgr::AddListener(ISquadListener* pListener) {
  if (!pListener) return;
  for (unsigned int i = 0u; i < m_cListeners.GetCount(); i++) {
    if (m_cListeners[i] == pListener) return;
  }
  m_cListeners.Add(1u, &pListener);
}

// FUNCTION: AOA_2_8_0 0x4C6760
// ?RemoveListener@CSquadMgr@@QAEXPAVISquadListener@@@Z
void CSquadMgr::RemoveListener(ISquadListener* pListener) {
  if (!pListener) return;
  for (unsigned int i = 0u; i < m_cListeners.GetCount(); i++) {
    if (m_cListeners[i] == pListener) {
      m_cListeners.Remove(i, i);
      return;
    }
  }
}

// FUNCTION: AOA_2_8_0 0x4C6830
// ?GetFileRecord@CSquadMgr@@QAE_NPAVCSquadInfo@@K@Z
bool CSquadMgr::GetFileRecord(CSquadInfo* psSquad, DWORD dwId) {
  char acName[SQUAD_FILE_LEN];
  sprintf(acName, SQUAD_FILE_NAME, dwId);
#line LINE_IN(795, 789, 789)
  AOA_ASSERT(m_pcData);
  unsigned int uSize;
  char* pcEntry = m_pcData->GetEntry(acName, &uSize);
  if (!pcEntry) return false;
  CDataStream* pcStream = new CDataStream(SQUAD_FILE_ROOM);
  pcStream->SetBuffer(pcEntry, uSize);
  psSquad->Read(pcStream);
  delete pcStream;
  return true;
}

// FUNCTION: AOA_2_8_0 0x4C6A60
// ?SetFileRecord@CSquadMgr@@QAEXPAVCSquadInfo@@@Z
void CSquadMgr::SetFileRecord(CSquadInfo* psSquad) {
  if (!psSquad) {
    g_cLog.Printf("WARNING CSquadMgr::SetFileRecord null pcRecord");
    return;
  }
  char acName[SQUAD_FILE_LEN];
  sprintf(acName, SQUAD_FILE_NAME, psSquad->GetId());
  CDataStream* pcStream = new CDataStream(SQUAD_FILE_ROOM);
  psSquad->Write(pcStream);
#line LINE_IN(837, 831, 831)
  AOA_ASSERT(m_pcData);
  if (!m_pcData->PutData(acName, pcStream->GetBuffer(), 1,
                         pcStream->GetWritten(), DATA_CIPHER_FILE_KEY,
                         DATA_COMPRESS))
    g_cLog.Printf(
        "PANIC -- CSquadMgr::SetFileRecord %s did NOT write successfully 1",
        acName);
  if (!m_pcData->GetEntrySize(acName, NULL))
    g_cLog.Printf(
        "PANIC -- CSquadMgr::SetFileRecord %s did NOT write successfully 2",
        acName);
  delete pcStream;
  for (unsigned int i = 0u; i < m_cListeners.GetCount(); i++)
    m_cListeners[i]->OnSquadChanged(psSquad);
}

// FUNCTION: AOA_2_8_0 0x4C6CF0
// ?UpdateSquad@CSquadMgr@@QAEXPAVCSquadInfo@@@Z
void CSquadMgr::UpdateSquad(CSquadInfo* psSquad) {
  if (!psSquad) {
    g_cLog.Printf("WARNING CSquadMgr::SetFileRecord null pcRecord");
    return;
  }
  FindSquadById(psSquad->GetId());
  for (CLinkIDNode<CSquadInfo, unsigned int>* pcNode =
           m_cSquadData.m_pcFirstNode;
       pcNode; pcNode = pcNode->m_pcNext) {
    if (pcNode->GetItem()->GetId() == psSquad->GetId()) {
      pcNode->GetItem()->m_cMembers.RemoveAll();
      for (unsigned int i = 0u; i < psSquad->GetMembers().GetCount(); i++)
        pcNode->GetItem()->AddMember(psSquad->GetMembers()[i]);
      for (i = 0u; i < m_cListeners.GetCount(); i++)
        m_cListeners[i]->OnSquadChanged(psSquad);
      SetFileRecord(pcNode->GetItem());
    }
  }
}

// FUNCTION: AOA_2_8_0 0x4C6EF0
// ?RemoveRequest@CSquadMgr@@QAEXK@Z
void CSquadMgr::RemoveRequest(DWORD dwId) {
  g_pcComm->SendDeleteSquadMessage(dwId);
  for (unsigned int i = 0u; i < m_cRequests.GetCount(); i++)
    if (m_cRequests[i].m_sId.m_dwId == dwId) m_cRequests.Remove(i, i);
}

// FUNCTION: AOA_2_8_0 0x4C7090
// ?AddMessage@CSquadMgr@@QAEXPAUSSquadMessage@@@Z
void CSquadMgr::AddMessage(SSquadMessage* pMsg) {
  SSquadRequestEntry sEntry;
  sEntry.m_cText = pMsg->m_acText;
  sEntry.m_cFrom = pMsg->m_acFrom;
  sEntry.m_sSquad.m_cName.Set(pMsg->m_acSquad);
  sEntry.m_sId.m_dwId = pMsg->m_dwId;
  sEntry.m_sId.m_dwKind = pMsg->m_byType;
  unsigned int uNew = m_cRequests.Add(sEntry);
  m_cRequests.MoveItem(uNew, 0u);
  for (unsigned int i = 0u; i < m_cListeners.GetCount(); i++)
    m_cListeners[i]->OnRequestsChanged();
}

// FUNCTION: AOA_2_8_0 0x4C7330
// ?SetLeader@CSquadMgr@@QAEXKK@Z
void CSquadMgr::SetLeader(DWORD dwSquad, DWORD dwLeader) {
  FindSquadById(dwSquad);
  for (CLinkIDNode<CSquadInfo, unsigned int>* pcNode =
           m_cSquadData.m_pcFirstNode;
       pcNode; pcNode = pcNode->m_pcNext) {
    if (pcNode->GetItem()->m_dwId == dwSquad) {
      pcNode->GetItem()->SetLeader(dwLeader);
      SetFileRecord(pcNode->GetItem());
    }
  }
}

// FUNCTION: AOA_2_8_0 0x4C7470
// ?ProposeTreaty@CSquadMgr@@QAEXPBDPADH@Z
void CSquadMgr::ProposeTreaty(const char* pcSquad, char* pcOther, int iKind) {
  g_pcComm->SendProposeSquadTreaty(pcSquad, pcOther, iKind);
}

// FUNCTION: AOA_2_8_0 0x4C7490
// ?AcceptTreaty@CSquadMgr@@QAEXPBDPADH@Z
void CSquadMgr::AcceptTreaty(const char* pcSquad, char* pcOther, int iKind) {
  g_pcComm->SendAcceptSquadTreaty(pcSquad, pcOther, iKind);
}

// FUNCTION: AOA_2_8_0 0x4C74B0
// ?CancelTreaty@CSquadMgr@@QAEXPBDPADH@Z
void CSquadMgr::CancelTreaty(const char* pcSquad, char* pcOther, int iKind) {
  g_pcComm->SendCancelSquadTreaty(pcSquad, pcOther, iKind);
}

// FUNCTION: AOA_2_8_0 0x4C74D0
// ?RequestTreatiesTo@CSquadMgr@@QAEXPBD@Z
void CSquadMgr::RequestTreatiesTo(const char* pcSquad) {
  g_pcComm->RequestTreatiesTo(pcSquad);
}

// FUNCTION: AOA_2_8_0 0x4C74F0
// ?RequestTreatiesFrom@CSquadMgr@@QAEXPBD@Z
void CSquadMgr::RequestTreatiesFrom(const char* pcSquad) {
  g_pcComm->RequestTreatiesFrom(pcSquad);
}

// FUNCTION: AOA_2_8_0 0x4C7510
// ?RequestTreatiesWith@CSquadMgr@@QAEXPBD@Z
void CSquadMgr::RequestTreatiesWith(const char* pcSquad) {
  g_pcComm->RequestTreatiesWith(pcSquad);
}

// FUNCTION: AOA_2_8_0 0x4C7530
// ?SetMemberRank@CSquadMgr@@QAEXPADPBDH@Z
void CSquadMgr::SetMemberRank(char* pcHandle, const char* pcSquad, int iRank) {
  g_pcComm->SendMakeDeputy(pcHandle, pcSquad, iRank);
}

// FUNCTION: AOA_2_8_0 0x4C7550
// ?DoGetSquadReturn@CSquadMgr@@QAEXPAUSSquadReturn@@@Z
void CSquadMgr::DoGetSquadReturn(SSquadReturn* psReturn) {
  if (psReturn->m_cResult) return;
  SSquadRecord sRecord = psReturn->m_sSquad;
  CSquadInfo* psOld = FindSquadById(sRecord.m_dwId);
  CSquadInfo* psSquad = new CSquadInfo;
  if (psOld) *psSquad = *psOld;
  psSquad->SetName(sRecord.m_acName);
  psSquad->SetText(sRecord.m_acText);
  psSquad->SetLeader(sRecord.m_dwLeader);
  psSquad->SetId(sRecord.m_dwId);
  g_pcWorld->SetSquadLeader(sRecord.m_dwId, sRecord.m_dwLeader);
  SetFileRecord(psSquad);
  delete psSquad;
  sprintf(m_acError, "Squad [%s] updated", sRecord.m_acName);
  if (g_pcWorld->GetSelf()->GetPlayer()->GetSquad() == sRecord.m_dwId)
    g_pcComm->SendRequestSquadList(sRecord.m_acName);
#if AOA_VERSION < AOA_2_8_2
  g_pcComm->SetSquad(sRecord.m_dwId);
#endif
}

// FUNCTION: AOA_2_8_0 0x4C7A60
// ?DoCreateSquadReturn@CSquadMgr@@QAEXPAUSSquadReturn@@@Z
void CSquadMgr::DoCreateSquadReturn(SSquadReturn* psReturn) {
  unsigned int i;
  switch (psReturn->m_cResult) {
    case SQUADRESULT_OK:
      for (i = 0u; i < m_cListeners.GetCount(); i++)
        m_cListeners[i]->OnSquadDlgDone();
      break;
    case SQUADRESULT_NAME_TAKEN:
      for (i = 0u; i < m_cListeners.GetCount(); i++)
        m_cListeners[i]->OnSquadNameTaken();
      break;
    case SQUADRESULT_ALREADY_LEADER:
      for (i = 0u; i < m_cListeners.GetCount(); i++)
        m_cListeners[i]->OnAlreadyLeader();
      break;
    default:
      g_cLog.Printf(
          "WARNING CSquadMgr::DoCreateSquadReturn unhandled result code [%d]",
          psReturn->m_cResult);
      break;
  }
}

#pragma auto_inline(off)  // open: ProcessReturnCommand calls it; an unused
                          // object with a destructor in the function would
                          // explain it, but leaves no trace that proves it
// FUNCTION: AOA_2_8_0 0x4C7B00
// ?DoInviteReturn@CSquadMgr@@QAEXPAUSSquadReturn@@@Z
void CSquadMgr::DoInviteReturn(SSquadReturn* psReturn) {
  switch (psReturn->m_cResult) {
    case SQUADRESULT_OK: {
      for (unsigned int i = 0u; i < m_cListeners.GetCount(); i++)
        m_cListeners[i]->OnInviteSent();
      break;
    }
    case SQUADRESULT_ANSWERED:
      break;
    case SQUADRESULT_INVITE:
      break;
    default:
      g_cLog.Printf(
          "WARNING CSquadMgr::DoInviteReturn unhandled result code [%d]",
          psReturn->m_cResult);
      break;
  }
}

#pragma auto_inline(on)

// FUNCTION: AOA_2_8_0 0x4C7B60
// ?DoSearchPlayerReturn@CSquadMgr@@QAEXPAUSSquadReturn@@@Z
void CSquadMgr::DoSearchPlayerReturn(SSquadReturn* psReturn) {
  SSquadListEntry sEntry;
  if (psReturn->m_wCount <= MAX_SEARCH_HITS) {
    m_cFoundPlayers.Remove(-1, -1);
    for (unsigned int i = 0u; i < psReturn->m_wCount; i++) {
      sEntry.m_cName = psReturn->m_asFound[i].m_acName;
      sEntry.m_dwId = psReturn->m_asFound[i].m_dwId;
      m_cFoundPlayers.Add(sEntry);
      g_pcComm->GetAOANotify()->UpdatePlayer(psReturn->m_asFound[i].m_acName,
                                             psReturn->m_asFound[i].m_dwId,
                                             psReturn->m_asFound[i].m_cRank, 1);
    }
    for (i = 0u; i < m_cListeners.GetCount(); i++)
      m_cListeners[i]->OnPlayersFound();
  } else
    g_cLog.Printf("WARNING CSquadMgr::DoSearchPlayerReturn returned [%d] hits",
                  psReturn->m_wCount);
}

// FUNCTION: AOA_2_8_0 0x4C7C90
// ?DoSearchSquadReturn@CSquadMgr@@QAEXPAUSSquadReturn@@@Z
void CSquadMgr::DoSearchSquadReturn(SSquadReturn* psReturn) {
  SSquadListEntry sEntry;
  if (psReturn->m_wCount <= MAX_SEARCH_HITS) {
    m_cFoundSquads.Remove(-1, -1);
    for (unsigned int i = 0u; i < psReturn->GetCount(); i++) {
      sEntry.m_cName = psReturn->m_asFound[i].m_acName;
      sEntry.m_dwId = psReturn->m_asFound[i].m_dwId;
      m_cFoundSquads.Add(sEntry);
    }
    for (i = 0u; i < m_cListeners.GetCount(); i++)
      m_cListeners[i]->OnSquadsFound();
  } else
    g_cLog.Printf("WARNING CSquadMgr::DoSearchPlayerReturn returned [%d] hits",
                  psReturn->m_wCount);
}

// FUNCTION: AOA_2_8_0 0x4C7DA0
// ?DoTreatyAcceptedReturn@CSquadMgr@@QAEXPAUSSquadReturn@@@Z
void CSquadMgr::DoTreatyAcceptedReturn(SSquadReturn* psReturn) {
  CVarArray<STreaty> cList;
  STreaty cTreaty;
  cTreaty.m_cOwnSquad = psReturn->m_acOwnSquad;
  cTreaty.m_cOtherSquad = psReturn->m_acOtherSquad;
  cTreaty.m_iKind = psReturn->m_dwKind;
  cList.Add(cTreaty);
  for (unsigned int i = 0u; i < m_cListeners.GetCount(); i++)
    m_cListeners[i]->OnTreatyAccepted(&cList,
                                      psReturn->m_cResult == SQUADRESULT_OK);
}

// FUNCTION: AOA_2_8_0 0x4C7ED0
// ?DoTreatyCanceledReturn@CSquadMgr@@QAEXPAUSSquadReturn@@@Z
void CSquadMgr::DoTreatyCanceledReturn(SSquadReturn* psReturn) {
  CVarArray<STreaty> cList;
  STreaty cTreaty;
  cTreaty.m_cOwnSquad = psReturn->m_acOwnSquad;
  cTreaty.m_cOtherSquad = psReturn->m_acOtherSquad;
  cTreaty.m_iKind = psReturn->m_dwKind;
  cList.Add(cTreaty);
  for (unsigned int i = 0u; i < m_cListeners.GetCount(); i++)
    m_cListeners[i]->OnTreatyCanceled(&cList,
                                      psReturn->m_cResult == SQUADRESULT_OK);
}

// FUNCTION: AOA_2_8_0 0x4C8000
// ?DoTreatyProposedReturn@CSquadMgr@@QAEXPAUSSquadReturn@@@Z
void CSquadMgr::DoTreatyProposedReturn(SSquadReturn* psReturn) {
  CVarArray<STreaty> cList;
  STreaty cTreaty;
  cTreaty.m_cOwnSquad = psReturn->m_acOwnSquad;
  cTreaty.m_cOtherSquad = psReturn->m_acOtherSquad;
  cTreaty.m_iKind = psReturn->m_dwKind;
  cList.Add(cTreaty);
  for (unsigned int i = 0u; i < m_cListeners.GetCount(); i++)
    m_cListeners[i]->OnTreatyProposed(&cList,
                                      psReturn->m_cResult == SQUADRESULT_OK);
}

#if AOA_VERSION < AOA_2_8_2
// FUNCTION: AOA_2_8_0 0x4C8130
// ?OnOwnSquadList@CSquadMgr@@QAEXXZ
void CSquadMgr::OnOwnSquadList() {
  unsigned int uCount;
  DWORD* pdwSquads = g_pcWorld->m_acSelf[0].GetEligibleSquadList(&uCount);
  CGamePlayer* pPlayer = g_pcWorld->m_acSelf[0].m_psPlayer;
  DWORD dwSquad = pPlayer->m_dwSquad;
  unsigned int i;
  for (i = 0u; i < uCount; i++)
    if (pdwSquads[i] == dwSquad) break;
  if (i == uCount) {
    pPlayer->m_dwFlags &= ~PLAYER_SQUAD_LEADER;
    if (uCount) {
      dwSquad = pdwSquads[0];
      if (g_pcWorld->m_acSelf[0].m_dwActiveSquad == dwSquad)
        g_pcWorld->m_acSelf[0].m_psPlayer->m_dwFlags |= PLAYER_SQUAD_LEADER;
    }
    g_pcWorld->m_acSelf[0].m_psPlayer->m_dwSquad = dwSquad;
  }
  for (i = 0u; i < m_cListeners.GetCount(); i++)
    m_cListeners[i]->OnActiveSquad(dwSquad);
}
#endif

#if AOA_VERSION >= AOA_2_8_2
// FUNCTION: AOA_2_9_2 0x4C6C60
// ?DoSquadListArrival@CSquadMgr@@QAEXIPAUSSquadListRecord@@@Z
// FUNCTION: AOA_2_8_2 0x4C8290
// ?DoSquadListArrival@CSquadMgr@@QAEXIPAUSSquadListRecord@@@Z
void CSquadMgr::DoSquadListArrival(unsigned int uCount,
                                   SSquadListRecord* psSquads) {
  for (unsigned int i = 0u; i < m_cListeners.GetCount(); i++)
    m_cListeners[i]->OnSelfSquadListArrival(uCount, psSquads);
}

// FUNCTION: AOA_2_9_2 0x4C6CA0
// ?DoSquadMessagesArrival@CSquadMgr@@QAEXIPAUSSquadMessageRecord@@@Z
// FUNCTION: AOA_2_8_2 0x4C82D0
// ?DoSquadMessagesArrival@CSquadMgr@@QAEXIPAUSSquadMessageRecord@@@Z
void CSquadMgr::DoSquadMessagesArrival(unsigned int uCount,
                                       SSquadMessageRecord* psMessages) {
  g_cLog.Printf("CSquadMgr::DoSquadMessagesArrival");
  for (unsigned int i = 0u; i < m_cListeners.GetCount(); i++)
    m_cListeners[i]->OnSquadMessagesArrival(uCount, psMessages);
}

// FUNCTION: AOA_2_9_2 0x4C6CF0
// ?DoSquadRosterArrival@CSquadMgr@@QAEXPAUSSquadRosterHeader@@PAUSSquadRosterRecord@@I@Z
// FUNCTION: AOA_2_8_2 0x4C8320
// ?DoSquadRosterArrival@CSquadMgr@@QAEXPAUSSquadRosterHeader@@PAUSSquadRosterRecord@@I@Z
void CSquadMgr::DoSquadRosterArrival(SSquadRosterHeader* psSquad,
                                     SSquadRosterRecord* psMembers,
                                     unsigned int uCount) {
  for (unsigned int i = 0u; i < m_cListeners.GetCount(); i++)
    m_cListeners[i]->DoSquadRosterReturned(psSquad, psMembers, uCount);
}
#endif

// FUNCTION: AOA_2_8_0 0x4C81E0
// ?NotifyLeaderChanged@CSquadMgr@@QAEXXZ
void CSquadMgr::NotifyLeaderChanged() {
  for (unsigned int i = 0u; i < m_cListeners.GetCount(); i++)
    m_cListeners[i]->OnLeaderChanged();
}

// FUNCTION: AOA_2_8_0 0x4C8210
// ?SetTreatiesTo@CSquadMgr@@QAEXPAV?$CVarArray@USTreaty@@@@@Z
void CSquadMgr::SetTreatiesTo(CVarArray<STreaty>* pcList) {
  for (unsigned int i = 0u; i < m_cListeners.GetCount(); i++)
    m_cListeners[i]->OnTreatiesTo(pcList);
}

// FUNCTION: AOA_2_8_0 0x4C8240
// ?SetTreatiesFrom@CSquadMgr@@QAEXPAV?$CVarArray@USTreaty@@@@@Z
void CSquadMgr::SetTreatiesFrom(CVarArray<STreaty>* pcList) {
  for (unsigned int i = 0u; i < m_cListeners.GetCount(); i++)
    m_cListeners[i]->OnTreatiesFrom(pcList);
}

// FUNCTION: AOA_2_8_0 0x4C8270
// ?SetTreatiesWith@CSquadMgr@@QAEXPAV?$CVarArray@USTreaty@@@@@Z
void CSquadMgr::SetTreatiesWith(CVarArray<STreaty>* pcList) {
  for (unsigned int i = 0u; i < m_cListeners.GetCount(); i++)
    m_cListeners[i]->OnTreatiesWith(pcList);
}

// Compiled from the headers (inlines, template members and deleting
// destructors).
// SYNTHETIC: AOA_2_8_0 0x4C5040
// ??_GCSquadInfo@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x4B1550
// ??1CSquadInfo@@UAE@XZ
// SYNTHETIC: AOA_2_8_0 0x4C57F0
// ??_GCSquadMgr@@UAEPAXI@Z
// TEMPLATE: AOA_2_8_0 0x4C8320
// ?AddNode@?$CLinkIDList@VCSquadInfo@@I@@QAEPAV?$CLinkIDNode@VCSquadInfo@@I@@XZ
// TEMPLATE: AOA_2_8_0 0x4B4E40
// ?NotifyViews@?$CClassLinker@VCSquadInfo@@@@QAEXIH@Z
// TEMPLATE: AOA_2_8_0 0x4C8600
// ?MoveItem@?$CVarArray@K@@QAEXII@Z
// TEMPLATE: AOA_2_8_0 0x4C82A0
// ??0?$CClassLinker@VCSquadInfo@@@@QAE@XZ
// TEMPLATE: AOA_2_8_0 0x4C78E0
// ??4?$CClassLinker@VCSquadInfo@@@@QAEAAV0@ABV0@@Z
// TEMPLATE: AOA_2_8_0 0x4B4FB0
// ??1?$CClassLinker@VCSquadInfo@@@@UAE@XZ
// SYNTHETIC: AOA_2_8_0 0x4C84D0
// ??_G?$CLinkIDNode@VCSquadInfo@@I@@UAEPAXI@Z
// VTABLE: AOA_2_8_0 0x59DF08
// class CLinkIDNode<CSquadInfo, unsigned int>
// FUNCTION: AOA_2_8_0 0x4C86A0
// ??4SSquadRequestEntry@@QAEAAU0@ABU0@@Z
// FUNCTION: AOA_2_8_0 0x4C86F0
// ??0SSquadRequestEntry@@QAE@ABU0@@Z
// TEMPLATE: AOA_2_8_2 0x45E7D0
// ??1?$CVarArray@USSquadRequestEntry@@@@QAE@XZ
// TEMPLATE: AOA_2_9_2 0x45E3E0
// ??1?$CVarArray@USSquadRequestEntry@@@@QAE@XZ

// only in 2.9.2 at a place of their own
// TEMPLATE: AOA_2_9_2 0x4C71F0
// ?Set@?$CVarArray@K@@QAEXIPBK@Z
// TEMPLATE: AOA_2_9_2 0x4C7310
// ?Remove@?$CVarArray@USInviteEntry@@@@QAEXJJ@Z
