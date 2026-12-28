// The list of the game's data files that the client comm keeps
// (0x4959E0-0x495BF8).
// The class is named in log texts of 2.0.0 to 2.7.1; the file name is a guess
// from that.

// the headers below need these first
#include "LogFile.hpp"
#include "Str.hpp"
#include "WinTypes.hpp"

#include "ClientComm.h"

#define FILES_END '~'  // begins the last entry

// GLOBAL: AOA_2_8_0 0x5CF6E8
static char* s_apcDataFiles[] = {
    "cursors.aoa", "data.aoa",    "hud.aoa", "sounds.aoa",
    "terrain.aoa", "scripts.aoa", "~"};

// FUNCTION: AOA_2_8_0 0x4959E0
// ??0CPackResourceList@@QAE@XZ
CPackResourceList::CPackResourceList() {
  for (m_iCount = 0; s_apcDataFiles[m_iCount][0] != FILES_END; m_iCount++);
  m_ppcNames = NULL;
  m_psManifest = NULL;
  SetNames(s_apcDataFiles, m_iCount);
}

// FUNCTION: AOA_2_8_0 0x495A20
// ??1CPackResourceList@@QAE@XZ
CPackResourceList::~CPackResourceList() {
  FreeNames();
  while (m_psManifest) {
    SManifestEntry* psNext = m_psManifest->m_psNext;
    SAFE_DELETE(m_psManifest);
    m_psManifest = psNext;
  }
}

// FUNCTION: AOA_2_8_0 0x495AA0
// ?SetNames@CPackResourceList@@QAEXPAPADH@Z
void CPackResourceList::SetNames(char** ppcNames, int iCount) {
  FreeNames();
  m_iCount = iCount;
  if (!m_iCount) return;
  m_ppcNames = new char*[m_iCount];
  for (int i = 0; i < m_iCount; i++) {
    m_ppcNames[i] = new char[strlen(ppcNames[i]) + 1u];
    strcpy(m_ppcNames[i], ppcNames[i]);
    g_cLog.Printf("premap: %s", ppcNames[i]);
  }
}

// FUNCTION: AOA_2_8_0 0x495B80
// ?AddToManifest@CPackResourceList@@QAEXPBD0@Z
void CPackResourceList::AddToManifest(const char* pcEntry, const char* pcFile) {
  SManifestEntry* psNew = new SManifestEntry;
  strcpy(psNew->m_szFile, pcFile);
  strcpy(psNew->m_szEntry, pcEntry);
  psNew->m_psNext = m_psManifest;
  m_psManifest = psNew;
}
