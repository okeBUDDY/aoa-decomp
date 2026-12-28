// Original: D:\dv\aoa\src\AoAIncludeCode\AoA_Notify.cpp
// Station notify records and the comm object's list of them (CAOANotify).

// the headers below need these first
#include <stdlib.h>
#include <windows.h>
#include "LogFile.hpp"

#include "DataStream.hpp"
#include "WinTypes.hpp"
#pragma hdrstop
#include "AoA_Notify.hpp"
#line 20 "D:\\dv\\aoa\\src\\AoAIncludeCode\\AoA_Notify.cpp"
#if AOA_VERSION >= AOA_2_9_2
#line 20 "C:\\dv\\aoa\\src\\AoAIncludeCode\\AoA_Notify.cpp"
#endif

enum {
  NOTIFY_DATAID = 0x806761D1u,
  NOTIFY_VERSION = 0x10002,
  NOTIFY_VERSION_OLD = 0x10001
};

#define NOTIFY_FILE_ROOM 0x800u  // the streams grow when it is not enough
#define NOTIFY_KEY_ROOM 0x400u
#define NOTIFY_FILE_LEN 16  // of a file's name
#if AOA_VERSION >= AOA_2_9_2
#define NOTIFY_FILE_NAME "%010d"  // from the id
#else
#define NOTIFY_FILE_NAME "%010ld"
#endif

// FUNCTION: AOA_2_8_0 0x4A0560
// ??0SNotifyRecord@@QAE@XZ
SNotifyRecord::SNotifyRecord() {
  m_iArena = ARENA_OFFLINE;
#if AOA_VERSION < AOA_2_8_2
  m_iSquad = 0;
#endif
  m_bFlagged = 0u;
  m_usMinutesOnline = 0u;
  m_psNext = NULL;
  m_dwRank = 0u;
#if AOA_VERSION >= AOA_2_8_2
  m_acSquad[0] = '\0';
#endif
}

// FUNCTION: AOA_2_8_0 0x4A0590
// ??0SNotifyKey@@QAE@XZ
SNotifyKey::SNotifyKey() {
  m_dwType = 0u;
  m_dwId = 0u;
}

// FUNCTION: AOA_2_8_0 0x4A05B0
// ?Read@SNotifyKey@@QAE_NAAVCDataStream@@@Z
bool SNotifyKey::Read(CDataStream& rcStream) {
  uint32 uId;
  rcStream.Read(uId);
  if (uId != NOTIFY_DATAID) {
    rcStream.Rewind(sizeof(uId));
    return false;
  }
  uint32 uVersion;
  rcStream.Read(uVersion);
  switch (uVersion) {
    case NOTIFY_VERSION_OLD:
      rcStream.Read((uint32&)m_dwId);
      rcStream.Read(m_cName);
      rcStream.ReadData(&m_dwType, sizeof(m_dwType));
      m_byRank = 0u;
      return true;
    case NOTIFY_VERSION:
      rcStream.Read((uint32&)m_dwId);
      rcStream.Read(m_cName);
      rcStream.ReadData(&m_dwType, sizeof(m_dwType));
      rcStream.ReadByte(m_byRank);
      return true;
    default:
      rcStream.Rewind(sizeof(uVersion));
      return false;
  }
}

void SNotifyKey::Write(CDataStream& rcStream) {
  rcStream.Write((uint32)NOTIFY_DATAID);
  rcStream.Write((uint32)NOTIFY_VERSION);
  rcStream.Write((uint32)m_dwId);
  rcStream.Write(m_cName);
  rcStream.WriteData(&m_dwType, sizeof(m_dwType));
  rcStream.WriteByte(m_byRank);
}

// FUNCTION: AOA_2_8_0 0x4A08E0
// ??0CAOANotify@@QAE@XZ
CAOANotify::CAOANotify() {
  m_psFirst = NULL;
  m_pcDataHdlr = NULL;
  m_pcNotify = NULL;
  m_iFillIndex = -1;
  m_pcNextArena = NULL;
}

// FUNCTION: AOA_2_8_0 0x4A0910
// ??1CAOANotify@@QAE@XZ
CAOANotify::~CAOANotify() {
  if (m_pcNotify) m_pcNotify->ClearPlayers();
  ClearRecords();
  if (m_pcNotify) {
    for (CLinkIDNode<SArenaInfo, unsigned int>* pcNode =
             m_cArenas.m_pcFirstNode;
         pcNode; pcNode = pcNode->m_pcNext)
      m_pcNotify->RemoveArena(pcNode->GetItem());
  }
  m_pcNextArena = NULL;
  m_cArenas.RemoveAll();
  SAFE_DELETE(m_pcDataHdlr);
}

// FUNCTION: AOA_2_8_0 0x4A0B20
// ?SetNotify@CAOANotify@@QAEXPAVINotifyListener@@@Z
void CAOANotify::SetNotify(INotifyListener* pcNotify) {
#line 122
  AOA_ASSERT(m_pcNotify == NULL);
  m_pcNotify = pcNotify;
}

// FUNCTION: AOA_2_8_0 0x4A0B60
// ?RemoveListener@CAOANotify@@QAEXPAVINotifyListener@@@Z
void CAOANotify::RemoveListener(INotifyListener* pcNotify) {
  if (m_pcNotify) {
#line 133
    AOA_ASSERT(m_pcNotify == pcNotify);
    m_pcNotify = NULL;
  }
}

// FUNCTION: AOA_2_8_0 0x4A0BA0
// ?Find@CAOANotify@@QAEPAUSNotifyRecord@@H@Z
SNotifyRecord* CAOANotify::Find(int iId) {
  for (SNotifyRecord* psRecord = m_psFirst; psRecord;
       psRecord = psRecord->m_psNext)
    if (psRecord->m_dwId == (DWORD)iId) return psRecord;
  return NULL;
}

// FUNCTION: AOA_2_8_0 0x4A0BC0
// ?Init@CAOANotify@@QAEXPBD@Z
void CAOANotify::Init(const char* pcFile) {
  if (m_pcNotify) m_pcNotify->ClearPlayers();
  ClearRecords();
  if (m_pcDataHdlr)
    g_cLog.Printf(
        "PANIC -- CAOANotify::Init called after SetDataHandler, using new data "
        "file(%s) old(%s)",
        pcFile, m_pcDataHdlr->m_acFile);
  SAFE_DELETE(m_pcDataHdlr);
  m_pcDataHdlr = new CDataHandler(pcFile, false);
#line 163
  AOA_ASSERT(m_pcDataHdlr);
  if (!m_pcDataHdlr->m_bOpen) m_pcDataHdlr->ReadIn(pcFile, true);
  if (!m_pcDataHdlr->m_bOpen) {
    g_cLog.Printf("PANIC CAOANotify::Init -- unable to open [%s]", pcFile);
    SAFE_DELETE(m_pcDataHdlr);
  }
}

// FUNCTION: AOA_2_8_0 0x4A0D20
// ?GetFileRecord@CAOANotify@@QAE_NPAUSNotifyKey@@H@Z
bool CAOANotify::GetFileRecord(SNotifyKey* pcFillInfo, int iId) {
  if (!m_pcDataHdlr) {
    g_cLog.Printf("WARNING CAOANotify::GetFileRecord 2 m_pcDataHdlr null");
    return false;
  }
  char acName[NOTIFY_FILE_LEN];
  unsigned int uSize;
  sprintf(acName, NOTIFY_FILE_NAME, iId);
  char* szBuf = m_pcDataHdlr->GetEntry(acName, &uSize);
  if (!szBuf) return false;
  CDataStream* pcStream = new CDataStream(NOTIFY_FILE_ROOM);
  pcStream->SetBuffer(szBuf, uSize);
  pcFillInfo->Read(*pcStream);
  delete pcStream;
  return true;
}

// FUNCTION: AOA_2_8_0 0x4A0F50
// ?GetFileRecord@CAOANotify@@QAE_NPAUSNotifyKey@@PBD@Z
bool CAOANotify::GetFileRecord(SNotifyKey* pcKey, const char* pcName) {
  if (!m_pcDataHdlr) {
    g_cLog.Printf("WARNING CAOANotify::GetFileRecord 2 m_pcDataHdlr null");
    return false;
  }
  CDataStream* pcStream = new CDataStream(NOTIFY_KEY_ROOM);
  bool bFound = false;
  int i = 0;
  SDataEntry sEntry;
  while (m_pcDataHdlr->GetEntryInfo(i, &sEntry)) {
#line 235
    AOA_ASSERT(m_pcDataHdlr);
    unsigned int uSize;
    char* szBuf = m_pcDataHdlr->GetEntry(sEntry.m_acName, &uSize);
    if (szBuf) {
      pcStream->SetBuffer(szBuf, uSize);
      pcKey->Read(*pcStream);
      if (pcKey->IsName(pcName)) {
        bFound = true;
        break;
      }
    }
    i++;
  }
  delete pcStream;
  return bFound;
}

// FUNCTION: AOA_2_8_0 0x4A11B0
// ?GetRecord@CAOANotify@@QAE_NPAUSNotifyRecord@@H@Z
bool CAOANotify::GetRecord(SNotifyRecord* pcFillInfo, int iId) {
#line 265
  AOA_ASSERT(pcFillInfo);
  SNotifyRecord* psRecord = Find(iId);
  if (psRecord) {
    *pcFillInfo = *psRecord;
    return true;
  }
  if (!GetFileRecord(pcFillInfo, iId)) return false;
  pcFillInfo->ClearState();
#if AOA_VERSION >= AOA_2_8_2
  pcFillInfo->m_acSquad[0] = '\0';
#endif
  return true;
}

// FUNCTION: AOA_2_8_0 0x4A1280
// ?FillNext@CAOANotify@@QAE_NPAUSNotifyRecord@@_N@Z
bool CAOANotify::FillNext(SNotifyRecord* pcFillRecord, bool bRestart) {
#line 327
  AOA_ASSERT(pcFillRecord);
  if (++m_iFillIndex < 0 || bRestart) m_iFillIndex = 0;
  unsigned int uSize = 0u;
#line 334
  AOA_ASSERT(m_pcDataHdlr);
  char* szBuf = m_pcDataHdlr->GetEntry(m_iFillIndex, &uSize);
  if (szBuf == NULL) return false;
  CDataStream cStream;
  cStream.SetBuffer(szBuf, uSize);
  pcFillRecord->Read(cStream);
  return true;
}

// FUNCTION: AOA_2_8_0 0x4A1450
// ?NextArena@CAOANotify@@QAEPAUSArenaInfo@@_N@Z
SArenaInfo* CAOANotify::NextArena(bool bRestart) {
  m_pcNextArena = NULL;
  if (bRestart) m_pcNextArena = m_cArenas.m_pcFirstNode;
  return m_pcNextArena ? m_pcNextArena->m_pcItem : NULL;
}

// FUNCTION: AOA_2_8_0 0x4A1470
// ?FindArena@CAOANotify@@QAEPAUSArenaInfo@@H@Z
SArenaInfo* CAOANotify::FindArena(int iId) {
  for (CLinkIDNode<SArenaInfo, unsigned int>* pcNode = m_cArenas.m_pcFirstNode;
       pcNode; pcNode = pcNode->m_pcNext)
    if (pcNode->m_pcItem->m_dwId == (DWORD)iId) return pcNode->m_pcItem;
  return NULL;
}

// FUNCTION: AOA_2_8_0 0x4A14A0
// ?GetTotalPlayers@CAOANotify@@QAEHXZ
int CAOANotify::GetTotalPlayers() {
  int iPlayers = 0;
  for (CLinkIDNode<SArenaInfo, unsigned int>* pcNode = m_cArenas.m_pcFirstNode;
       pcNode; pcNode = pcNode->m_pcNext) {
    SArenaInfo* psArena = pcNode->m_pcItem;
    if (psArena->m_dwId != (DWORD)ARENA_OFFLINE &&
        psArena->m_dwId != ARENA_STATION)
      iPlayers += psArena->m_iPlayers;
  }
  return iPlayers;
}

// FUNCTION: AOA_2_8_0 0x4A14D0
// ?AddNotificationEntry@CAOANotify@@QAEPAUSNotifyRecord@@PAUSNotifyKey@@@Z
SNotifyRecord* CAOANotify::AddNotificationEntry(SNotifyKey* pcRecord) {
  if (pcRecord == NULL) {
    g_cLog.Printf("WARNING CAOANotify::AddNotificationEntry null pcRecord");
    return NULL;
  }
  SNotifyRecord* pcEntry;
  for (pcEntry = m_psFirst; pcEntry; pcEntry = pcEntry->m_psNext) {
    if (pcEntry->m_dwId == pcRecord->m_dwId) {
      g_cLog.Printf(
          "WARNING CAOANotify::AddNotificationEntry adding duplicate [%d]",
          pcRecord->m_dwId);
      return pcEntry;
    }
  }
  pcEntry = new SNotifyRecord;
  pcEntry->m_dwType = pcRecord->m_dwType;
  pcEntry->m_dwId = pcRecord->m_dwId;
  pcEntry->m_cName = pcRecord->m_cName;
  pcEntry->m_byRank = pcRecord->m_byRank;
  pcEntry->m_bFlagged = 0u;
  pcEntry->m_psNext = m_psFirst;
  m_psFirst = pcEntry;
  if (m_pcNotify) m_pcNotify->AddPlayer(pcEntry, PLAYERCHANGE_NONE);
  return pcEntry;
}

// FUNCTION: AOA_2_8_0 0x4A15B0
// ?FlagArenas@CAOANotify@@QAEXXZ
void CAOANotify::FlagArenas() {
  if (m_pcNotify)
    for (CLinkIDNode<SArenaInfo, unsigned int>* pcNode =
             m_cArenas.m_pcFirstNode;
         pcNode; pcNode = pcNode->m_pcNext)
      pcNode->m_pcItem->m_bRemoved = true;
}

// FUNCTION: AOA_2_8_0 0x4A15D0
// ?PurgeFlaggedArenas@CAOANotify@@QAEXXZ
void CAOANotify::PurgeFlaggedArenas() {
  if (!m_pcNotify) return;
  CLinkIDNode<SArenaInfo, unsigned int>* pcNode = m_cArenas.m_pcFirstNode;
  while (pcNode) {
    CLinkIDNode<SArenaInfo, unsigned int>* pcFlagged = NULL;
    if (pcNode->m_pcItem->m_bRemoved) pcFlagged = pcNode;
    pcNode = pcNode->m_pcNext;
    if (pcFlagged) {
      DWORD dwId = pcFlagged->m_pcItem->m_dwId;
      CLinkIDNode<SArenaInfo, unsigned int>* pcFound;
      for (pcFound = m_cArenas.m_pcFirstNode; pcFound;
           pcFound = pcFound->m_pcNext)
        if (pcFound->m_pcItem->m_dwId == dwId) break;
      if (pcFound) {
        if (m_pcNotify) m_pcNotify->RemoveArena(pcFound->m_pcItem);
        if (m_pcNextArena == pcFound) m_pcNextArena = NULL;
        delete pcFound;
      }
    }
  }
}

// FUNCTION: AOA_2_8_0 0x4A1650
// ?PurgeFlagged@CAOANotify@@QAEXXZ
void CAOANotify::PurgeFlagged() {
  bool bFound;
  do {
    bFound = false;
    SNotifyRecord* psPrev = NULL;
    for (SNotifyRecord* psRecord = m_psFirst; psRecord;
         psRecord = psRecord->m_psNext) {
      if (psRecord->m_bFlagged) {
        psRecord->m_iArena = ARENA_OFFLINE;
        psRecord->m_usMinutesOnline = 0u;
        if (m_pcNotify) m_pcNotify->RemovePlayer(psRecord->m_dwId);
        if (psPrev)
          psPrev->m_psNext = psRecord->m_psNext;
        else
          m_psFirst = psRecord->m_psNext;
        delete psRecord;
        bFound = true;
        break;
      }
      psPrev = psRecord;
    }
  } while (bFound);
}

// FUNCTION: AOA_2_8_0 0x4A16C0
// ?AddFileRecord@CAOANotify@@QAEXPAUSNotifyKey@@H@Z
void CAOANotify::AddFileRecord(SNotifyKey* pcRecord, int iUnused) {
  if (!pcRecord) {
    g_cLog.Printf("WARNING CAOANotify::AddFileRecord null pcRecord");
    return;
  }
  char acName[NOTIFY_FILE_LEN];
  sprintf(acName, NOTIFY_FILE_NAME, pcRecord->GetId());
  CDataStream* pcStream = new CDataStream(NOTIFY_KEY_ROOM);
  pcRecord->Write(*pcStream);
#line 612
  AOA_ASSERT(m_pcDataHdlr);
  if (!m_pcDataHdlr->PutData(acName, pcStream->GetBuffer(), 1,
                             pcStream->GetWritten(), DATA_CIPHER_FILE_KEY,
                             DATA_COMPRESS))
    g_cLog.Printf(
        "PANIC -- CAOANotify::AddFileRecord %s did NOT write successfully 1",
        acName);
  if (!m_pcDataHdlr->GetEntrySize(acName, NULL))
    g_cLog.Printf(
        "PANIC -- CAOANotify::AddFileRecord %s did NOT write successfully 2",
        acName);
  delete pcStream;
}

// FUNCTION: AOA_2_8_0 0x4A1990
// ?UpdatePlayer@CAOANotify@@QAEXPBDKHH@Z
void CAOANotify::UpdatePlayer(const char* pcName, DWORD dwId, int iRank,
                              int iUnused) {
  SNotifyKey sKey;
  sKey.m_cName.Set(pcName);
  sKey.m_dwId = dwId;
  sKey.m_byRank = iRank;
  AddFileRecord(&sKey, iUnused);
}

// FUNCTION: AOA_2_8_0 0x4A1A30
// ?SetPlayerState@CAOANotify@@QAEXKHGHK@Z
// FUNCTION: AOA_2_8_2 0x4A22D0
// FUNCTION: AOA_2_9_2 0x49F6E0
// ?SetPlayerState@CAOANotify@@QAEXKPBDGHK@Z
#if AOA_VERSION >= AOA_2_8_2
void CAOANotify::SetPlayerState(DWORD dwId, const char* pcSquad,
#else
void CAOANotify::SetPlayerState(DWORD dwId, int iSquad,
#endif
                                unsigned short usMinutes, int iArena,
                                DWORD dwRank) {
  SNotifyRecord* psRecord = Find(dwId);
  if (psRecord) {
    int iChanged = 0;
    psRecord->m_dwRank = dwRank;
    if (psRecord->m_iArena != iArena) {
      iChanged = PLAYERCHANGE_ARENA;
      psRecord->m_iArena = iArena;
    }
    if (psRecord->m_usMinutesOnline != usMinutes) {
      iChanged |= PLAYERCHANGE_MINUTES;
      psRecord->m_usMinutesOnline = usMinutes;
    }
#if AOA_VERSION >= AOA_2_8_2
    if (strcmp(psRecord->m_acSquad, pcSquad) != 0) {
      strcpy(psRecord->m_acSquad, pcSquad);
      iChanged |= PLAYERCHANGE_SQUAD;
    }
#else
    if (psRecord->m_iSquad != iSquad) {
      iChanged |= PLAYERCHANGE_SQUAD;
      psRecord->m_iSquad = iSquad;
    }
#endif
    if (m_pcNotify && iChanged) m_pcNotify->AddPlayer(psRecord, iChanged);
  }
}

// FUNCTION: AOA_2_8_0 0x4A1AB0
// ?SetGameServerInfo@CAOANotify@@QAEXPAUSArenaInfo@@@Z
void CAOANotify::SetGameServerInfo(SArenaInfo* psGameServer) {
  if (!psGameServer) {
    g_cLog.Printf("WARNING -- CAOANotify::SetGameServerInfo psGameServer NULL");
    return;
  }
  CLinkIDNode<SArenaInfo, unsigned int>* pcOld =
      FindArenaNode(psGameServer->m_dwId);
  CLinkIDNode<SArenaInfo, unsigned int>* pcNode =
      pcOld ? pcOld : m_cArenas.AddNode();
  SArenaInfo* psItem = pcNode->m_pcItem;
  *psItem = *psGameServer;
  psItem->m_bRemoved = false;
  if (m_pcNotify) m_pcNotify->OnArenaUpdate(psItem, pcOld == NULL);
}

// FUNCTION: AOA_2_8_0 0x4A1B90
// ?FlagRecords@CAOANotify@@QAEXXZ
void CAOANotify::FlagRecords() {
  for (SNotifyRecord* psRecord = m_psFirst; psRecord;
       psRecord = psRecord->m_psNext)
    psRecord->m_bFlagged = 1u;
}

// FUNCTION: AOA_2_8_0 0x4A1BB0
// ?UnflagRecord@CAOANotify@@QAE_NK@Z
bool CAOANotify::UnflagRecord(DWORD dwId) {
  for (SNotifyRecord* psRecord = m_psFirst; psRecord;
       psRecord = psRecord->m_psNext) {
    if (psRecord->m_dwId == dwId) {
      psRecord->m_bFlagged = 0u;
      return true;
    }
  }
  return false;
}

// Compiled from the headers.
// FUNCTION: AOA_2_8_0 0x4A1BE0
// ?Rewind@CDataStream@@QAEXJ@Z
// TEMPLATE: AOA_2_8_0 0x4A1C20
// ?AddNode@?$CLinkIDList@USArenaInfo@@I@@QAEPAV?$CLinkIDNode@USArenaInfo@@I@@XZ
// SYNTHETIC: AOA_2_8_0 0x4A1D90
// ??_G?$CLinkIDNode@USArenaInfo@@I@@UAEPAXI@Z
// VTABLE: AOA_2_8_0 0x59D3DC
// class CLinkIDNode<SArenaInfo, unsigned int>
// FUNCTION: AOA_2_8_0 0x4A1EC0
// ?WriteByte@CDataStream@@QAEXE@Z
// FUNCTION: AOA_2_8_0 0x4A1F40
// ?ReadByte@CDataStream@@QAEXAAE@Z
