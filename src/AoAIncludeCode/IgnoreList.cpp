// CIgnore: the players whose messages are not shown (0x4956F0-0x4959D2).
// The original file name is not known.

// the headers below need these first
#include "LogFile.hpp"
#include "Str.hpp"
#include "WinTypes.hpp"

#include <stdio.h>
#include "AoAGame.h"

// FUNCTION: AOA_2_8_0 0x4956F0
// ??1CIgnore@@QAE@XZ
CIgnore::~CIgnore() { Clear(); }

// FUNCTION: AOA_2_8_0 0x495730
// ?AddToIgnoreList@CIgnore@@QAEXPBD@Z
void CIgnore::AddToIgnoreList(const char* pcName) {
  if (!pcName) return;
  for (SIgnoredName* psName = m_psFirst; psName; psName = psName->m_psNext)
    if (psName->m_cName.Compare(pcName, true)) return;
  SIgnoredName* psNew = new SIgnoredName;
  psNew->m_cName.Format("%s", pcName);
  g_cLog.Printf("CIgnore::AddToIgnoreList adding [%s]", psNew->m_cName.Str());
  psNew->m_psNext = m_psFirst;
  m_psFirst = psNew;
}

// FUNCTION: AOA_2_8_0 0x4957D0
// ?Remove@CIgnore@@QAEXPBD@Z
void CIgnore::Remove(const char* pcName) {
  if (!m_psFirst || !pcName) return;
  SIgnoredName* psPrev = NULL;
  for (SIgnoredName* psName = m_psFirst; psName; psName = psName->m_psNext) {
    if (psName->m_cName.Compare(pcName, true)) {
      g_cLog.Printf("[%s] removed from ignore list", psName->m_cName.Str());
      if (psPrev)
        psPrev->m_psNext = psName->m_psNext;
      else
        m_psFirst = psName->m_psNext;
      delete psName;
      return;
    }
    psPrev = psName;
  }
}

// FUNCTION: AOA_2_8_0 0x495860
// ?ReadInIgnoreList@CIgnore@@QAEXPBD@Z
void CIgnore::ReadInIgnoreList(const char* pcFile) {
  char acName[OBJECT_NAME_LEN];
  FILE* pFile = fopen(pcFile, "r");
  if (!pFile) {
    g_cLog.Printf("WARNING ::ReadInIgnoreList could not open [%s]", pcFile);
    return;
  }
  Clear();
  // a name of 64 letters writes its 0 behind acName
  while (fscanf(pFile, "%64s", acName) > 0) AddToIgnoreList(acName);
  fclose(pFile);
}

// FUNCTION: AOA_2_8_0 0x495920
// ?WriteOutIgnoreList@CIgnore@@QAEXPBD@Z
void CIgnore::WriteOutIgnoreList(const char* pcFile) {
  FILE* pFile = fopen(pcFile, "wb");
  if (!pFile) {
    g_cLog.Printf("WARNING ::WriteOutIgnoreList could not open [%s]", pcFile);
    return;
  }
  for (SIgnoredName* psName = m_psFirst; psName; psName = psName->m_psNext)
    fprintf(pFile, "%s\n", psName->m_cName.Str());
  fclose(pFile);
}

// FUNCTION: AOA_2_8_0 0x4959A0
// ?IsIgnored@CIgnore@@QAE_NPBD@Z
bool CIgnore::IsIgnored(const char* pcName) {
  if (pcName)
    for (SIgnoredName* psName = m_psFirst; psName; psName = psName->m_psNext)
      if (psName->m_cName.Compare(pcName, true)) return true;
  return false;
}

// Folded with 0x4C49D0 in the exe.
CIgnore::CIgnore() { m_psFirst = NULL; }
