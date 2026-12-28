// The teams of the game (0x4C9940-0x4C9D9A).

// the headers below need these first
#include "LogFile.hpp"
#include "Str.hpp"
#include "WinTypes.hpp"

#include "AoAGame.h"

// FUNCTION: AOA_2_8_0 0x4C9940
CTeam::CTeam() {
  strcpy(m_szName, "--");
  m_dwTag = 0u;
  m_pcNext = NULL;
  m_iShips = 0;
  m_pcOwner = NULL;
  m_pcMembers = NULL;
  m_bUnused = false;
}

// FUNCTION: AOA_2_8_0 0x4C9980
CTeam::~CTeam() {
  while (m_pcMembers) {
    STeamMember* pcNext = m_pcMembers->m_pcNext;
    delete m_pcMembers;
    m_pcMembers = pcNext;
  }
}

// FUNCTION: AOA_2_8_0 0x4C99B0
// ??0CTeamHdlr@@QAE@XZ
CTeamHdlr::CTeamHdlr() {
  m_pcFirst = NULL;
  m_dwLastTag = 0u;
}

// FUNCTION: AOA_2_8_0 0x4C99C0
CTeamHdlr::~CTeamHdlr() {
  while (m_pcFirst) Delete(m_pcFirst);
}

// FUNCTION: AOA_2_8_0 0x4C9A30
CTeam* CTeamHdlr::Create(const char* pcName, DWORD dwTag) {
#if AOA_VERSION >= AOA_2_8_2
  // without a number by its name
  CTeam* pcTeam = dwTag ? FindByTag(dwTag) : Find(pcName);
#else
  CTeam* pcTeam = NULL;
  for (CTeam* pc = m_pcFirst; pc; pc = pc->m_pcNext) {
    if (pc->m_dwTag == dwTag) {
      pcTeam = pc;
      break;
    }
  }
#endif
  if (!pcTeam) {
    pcTeam = new CTeam;
    pcTeam->m_pcNext = m_pcFirst;
    m_pcFirst = pcTeam;
  }
  if (strlen(pcName) > sizeof(pcTeam->m_szName) - 1u) {
    strncpy(pcTeam->m_szName, pcName, sizeof(pcTeam->m_szName));
    pcTeam->m_szName[sizeof(pcTeam->m_szName) - 1u] = 0;
  } else
    strcpy(pcTeam->m_szName, pcName);
#if AOA_VERSION >= AOA_2_8_2
  for (CTeam* pc = m_pcFirst; pc; pc = pc->m_pcNext)
#else
  for (pc = m_pcFirst; pc; pc = pc->m_pcNext)
#endif
    if (pc->m_dwTag > m_dwLastTag) m_dwLastTag = pc->m_dwTag + 1u;
  if (dwTag)
    pcTeam->m_dwTag = dwTag;
  else
    pcTeam->m_dwTag = ++m_dwLastTag;
  return pcTeam;
}

// FUNCTION: AOA_2_8_0 0x4C9B40
void CTeamHdlr::Remove(CGameShip* pcShip) {
  if (!pcShip) return;
  CTeam* pcTeam = pcShip->m_pcTeam;
  if (!pcTeam) return;
  pcTeam->m_iShips--;
  pcShip->m_pcTeam = NULL;
  if (pcTeam->m_iShips <= 0) Delete(pcTeam);
}

// FUNCTION: AOA_2_8_0 0x4C9BD0
CTeam* CTeamHdlr::ObjectToTeam(CGameShip* pcShip, CTeam* pcTeam) {
  if (!pcTeam) {
    g_cLog.Printf("WARNING CTeamHdlr::ObjectToTeam1 T NULL");
    return NULL;
  }
  if (!pcShip) return NULL;
  for (CTeam* pc = m_pcFirst; pc; pc = pc->m_pcNext)
    if (pcTeam->m_dwTag == pc->m_dwTag && pcTeam != pc)
      g_cLog.Printf(
          "PANIC--CTeamHdlr::ObjectToTeam [%s] has same tag as [%s] : %d",
          pc->m_szName, pcTeam->m_szName, pc->m_dwTag);
  CTeam* pcOld = pcShip->m_pcTeam;
  if (pcOld) {
    pcOld->m_iShips--;
    pcShip->m_pcTeam = NULL;
    if (pcOld->m_iShips <= 0) Delete(pcOld);
  }
  pcTeam->m_iShips++;
  pcShip->m_pcTeam = pcTeam;
  return pcTeam;
}

// FUNCTION: AOA_2_8_0 0x4C9CD0
CTeam* CTeamHdlr::ObjectToTeam(CGameShip* pcShip, const char* pcName,
                               DWORD dwTag) {
  if (!pcShip) return NULL;
  CTeam* pcTeam = Create(pcName, dwTag);
  if (!pcTeam) {
    g_cLog.Printf("WARNING CTeamHdlr::ObjectToTeam3 T NULL");
    return NULL;
  }
  return ObjectToTeam(pcShip, pcTeam);
}

// FUNCTION: AOA_2_8_0 0x4C9D20
CTeam* CTeamHdlr::Find(const char* pcName) {
  if (!pcName) return NULL;
  for (CTeam* pc = m_pcFirst; pc; pc = pc->m_pcNext)
    if (!strcmp(pc->m_szName, pcName)) return pc;
  return NULL;
}

// FUNCTION: AOA_2_8_0 0x4C9D80
CTeam* CTeamHdlr::FindByTag(DWORD dwTag) {
  for (CTeam* pc = m_pcFirst; pc; pc = pc->m_pcNext)
    if (pc->m_dwTag == dwTag) return pc;
  return NULL;
}
