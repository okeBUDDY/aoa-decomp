// Logger obj (UtilCode, follows the CStr obj). Original file name unknown.
// clang-format off: tools/check.py reads the row whole
// FLAGS: /ML /W3 /GX /O2 /Ob2 /DWIN32 /DNDEBUG /D_WINDOWS /D_MBCS /DAOA_NO_ASSERT
// clang-format on
#include "LogFile.hpp"
#include <direct.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <windows.h>
#include "AoAAssert.hpp"

#define SPARE_LOG_NAMES 5
#define LINE_START_LEN 0x100u
#define LOG_MESSAGE_LEN 0x1000u

// The static init (ctor inlined + atexit) and its atexit destructor.
// SYNTHETIC: AOA_2_8_0 0x568F70
// $E
// SYNTHETIC: AOA_2_8_0 0x568F90
// $E
// GLOBAL: AOA_2_8_0 0x608D38
CLogFile g_cLog;

// The inline CMutex dtor; the exe keeps the copy from the client comm obj.
// FUNCTION: AOA_2_8_0 0x434D10
// ??1CMutex@@QAE@XZ

// the number in the name of a log file, false if the name has no ending
static inline bool GetLogNumber(char* pcFile, int& riNum) {
  int iDigit = strcspn(pcFile, "0123456789");
  char* pcExt = strchr(pcFile, '.');
  if (pcExt == NULL) return false;
  *pcExt = '\0';
  riNum = atoi(pcFile + iDigit);
  return true;
}

// Gives the name with number 1 for a new log. The older logs move up by one
// number first, and those from iKeep on are deleted. Nothing calls it and the
// linker dropped it from 2.8.0 on; build 2.7.1 has it at 0x60A1A0.
void RotateLogNames(CStr& rcOut, const char* pcName, const char* pcDir,
                    int iKeep) {
  int iNum = iKeep + SPARE_LOG_NAMES;
  CStr* pcNames = new CStr[iNum];
  CStr cDir;
  CStr cName;
  if (pcDir != NULL) cDir.Format(".\\%s\\", pcDir);

  const char* pcDot = strchr(pcName, '.');
  cName.Set(pcName);
  if (pcDot != NULL) {
    cName.m_pcStr[pcDot - pcName] = '\0';
    cName.UpdateLength();
  }

  WIN32_FIND_DATA sFind;
  HANDLE hFind = FindFirstFile(cDir + cName, &sFind);
  if (hFind != INVALID_HANDLE_VALUE) {
    do {
      int i;
      if (GetLogNumber(sFind.cFileName, i)) {
        if (i < iNum) pcNames[i] = sFind.cFileName;
      }
    } while (FindNextFile(hFind, &sFind));
    FindClose(hFind);
  }

  CStr cDst;
  CStr cSrc;
  for (int i = iNum - 1; i >= 0; i--) {
    if (!pcNames[i].IsEmpty()) {
      cSrc.Format("%s%s%s", cDir.Str(), pcNames[i].m_pcStr, pcDot);
      if (i >= iKeep)
        DeleteFile(cSrc);
      else {
        cDst.Format("%s%s%d%s", cDir.Str(), pcName, i + 1, pcDot);
        MoveFile(cSrc, cDst);
      }
    }
  }

  if (pcDir != NULL) _mkdir(pcDir);

  rcOut.Format("%s%s1%s", cDir.Str(), cName.Str(), pcDot);
  delete[] pcNames;
}

// The name for a new log: one number higher than the highest one there is.
// pcName has to contain a dot.
// FUNCTION: AOA_2_8_0 0x568FA0
void GetNextLogName(CStr& rcOut, const char* pcName, const char* pcDir) {
  CStr cDir;
  CStr cName;
  if (pcDir != NULL) cDir.Format(".\\%s\\", pcDir);

  const char* pcDot = strchr(pcName, '.');
  cName.Set(pcName);
  if (pcDot != NULL) {
    cName.m_pcStr[pcDot - pcName] = '\0';
    cName.UpdateLength();
  }

  int iMax = 0;
  CStr cPattern;
  cPattern.Format("%s%s*%s", cDir.Str(), cName.Str(), pcDot);

  WIN32_FIND_DATA sFind;
  HANDLE hFind = FindFirstFile(cPattern, &sFind);
  if (hFind != INVALID_HANDLE_VALUE) {
    do {
      int iNum;
      if (GetLogNumber(sFind.cFileName, iNum)) {
        if (iNum > iMax) iMax = iNum;
      }
    } while (FindNextFile(hFind, &sFind));
    FindClose(hFind);
  }
  iMax++;

  if (pcDir != NULL) _mkdir(pcDir);

  rcOut.Format("%s%s%d%s", cDir.Str(), cName.Str(), iMax, pcDot);
}

#if AOA_VERSION >= AOA_2_9_2
// FUNCTION: AOA_2_9_2 0x526590
// ??H@YA?AVCStr@@ABV0@PBD@Z
CStr operator+(const CStr& rcLeft, const char* pcRight) {
  unsigned int uLeft = rcLeft.m_uLength;
  unsigned int uRight = pcRight ? strlen(pcRight) : 0u;
  CStr cResult(uLeft + uRight + 1u, CStr::RAW_BUFFER);
  if (uLeft) memcpy(cResult.m_pcStr, rcLeft.Str(), uLeft + 1u);
  if (uRight) memcpy(cResult.m_pcStr + uLeft, pcRight, uRight + 1u);
  cResult.m_uLength = cResult.m_pcStr == NULL ? 0u : strlen(cResult.m_pcStr);
  return cResult;
}
#endif

// FUNCTION: AOA_2_8_0 0x5691C0
CLogFile::CLogFile() {
  m_pfFile = NULL;
  m_pcName = new CStr("Default.log");
#if AOA_VERSION >= AOA_2_9_2
  m_bOverwrite = true;
  m_bUnusedOption = false;
  m_bEnabled = true;
  m_bMillisec = true;
  m_bTimestamp = true;
  m_bNewHeader = true;
#else
  SetFlags(0);
#endif
  m_pcUnusedText = new CStr;
  m_iUnusedA = 0;
  m_bUnused = false;
  m_iUnusedB = 0;
  m_pfnCallback = NULL;
#if AOA_VERSION >= AOA_2_9_2
  m_bReady = true;
#endif
}

// GUESS: not in the exe, the linker dropped it. Known from: the header line of
// a new log stands in front of the text of Close. Made up: the rest; probably a
// constructor that took a file name.
void WriteLogStart(FILE* pfFile) {
  fprintf(pfFile,
          "\n\n-----------------------------   New Logfile Start  "
          "----------------------------\n");
}

// FUNCTION: AOA_2_8_0 0x569270
CLogFile::~CLogFile() {
  Close();
  SAFE_DELETE(m_pcName);
  SAFE_DELETE(m_pcUnusedText);
}

// FUNCTION: AOA_2_8_0 0x569330
// ?OpenLog@CLogFile@@QAEXPBD@Z
void CLogFile::OpenLog(const char* pcName) {
  if (m_bEnabled) {
    *m_pcName = pcName;
    if (m_bNewHeader) {
      m_pfFile = fopen(m_pcName->Str(), m_bOverwrite ? "w" : "a");
      if (m_pfFile != NULL) {
        fprintf(m_pfFile,
                "\n\n-----------------------------   New Logfile Start  "
                "----------------------------\n");
        CloseFile();
      }
    } else {
      remove(m_pcName->Str());
      m_pfFile = NULL;
    }
  }
}

// Opens number 1 of the logs. The older ones move up by one number first, and
// those from iKeep on are deleted.
// FUNCTION: AOA_2_8_0 0x5693E0
void CLogFile::RotateLogs(const char* pcBase, const char* pcDir, int iKeep) {
  int iNum = iKeep + SPARE_LOG_NAMES;
  CStr* pcNames = new CStr[iNum];
  CStr cDir;
  CStr cPattern;
  if (pcDir != NULL) cDir.Format(".\\%s\\", pcDir);
  cPattern.Format("%s*.log", pcBase);

  WIN32_FIND_DATA sFind;
  HANDLE hFind = FindFirstFile(cDir + cPattern, &sFind);
  if (hFind != INVALID_HANDLE_VALUE) {
    do {
      int i;
      if (GetLogNumber(sFind.cFileName, i)) {
        if (i < iNum) pcNames[i] = sFind.cFileName;
      }
    } while (FindNextFile(hFind, &sFind));
    FindClose(hFind);
  }

  CStr cDst;
  CStr cSrc;
  for (int i = iNum - 1; i >= 0; i--) {
    if (!pcNames[i].IsEmpty()) {
      cSrc.Format("%s%s.log", cDir.Str(), pcNames[i].m_pcStr);
      if (i >= iKeep)
        DeleteFile(cSrc);
      else {
        cDst.Format("%s%s%d.log", cDir.Str(), pcBase, i + 1);
        MoveFile(cSrc, cDst);
      }
    }
  }

  if (pcDir != NULL) _mkdir("Logs");

  cDst.Format("%s%s1.log", cDir.Str(), pcBase);
#if AOA_VERSION < AOA_2_8_2
  m_cMutex.Lock();
#endif
  OpenLog(cDst);
#if AOA_VERSION < AOA_2_8_2
  m_cMutex.Unlock();
#endif

  delete[] pcNames;
}

// FUNCTION: AOA_2_8_0 0x5697C0
void CLogFile::SetFlags(int iFlags) {
#if AOA_VERSION >= AOA_2_9_2
  SLogFlags sFlags = *(SLogFlags*)&iFlags;
  m_bOverwrite = sFlags.m_uOverwrite;
  m_bUnusedOption = sFlags.m_uUnusedOption;
  m_bEnabled = !sFlags.m_uDisabled;
  m_bMillisec = sFlags.m_uMillisec;
  m_bTimestamp = !sFlags.m_uNoTime;
  m_bNewHeader = sFlags.m_uNewHeader;
  m_bUnusedOptionB = sFlags.m_uUnusedOptionB;
#else
  m_bEnabled = true;
  m_bTimestamp = true;
  m_bOverwrite = false;
  m_bUnusedOption = false;
  m_bMillisec = false;
  m_bNewHeader = false;
  if ((iFlags & LOG_OVERWRITE) == LOG_OVERWRITE) {
    m_bOverwrite = true;
  }
  if ((iFlags & LOG_UNUSED_OPTION) == LOG_UNUSED_OPTION) {
    m_bUnusedOption = true;
  }
  if ((iFlags & LOG_DISABLED) == LOG_DISABLED) {
    m_bEnabled = false;
  }
  if ((iFlags & LOG_MILLISEC) == LOG_MILLISEC) {
    m_bMillisec = true;
  }
  if ((iFlags & LOG_NOTIME) == LOG_NOTIME) {
    m_bTimestamp = false;
  }
  if ((iFlags & LOG_NEWHEADER) == LOG_NEWHEADER) {
    m_bNewHeader = true;
  }
#endif
}

// FUNCTION: AOA_2_8_0 0x569830
void CLogFile::Close() {
  if (m_pfFile == NULL) Printf("Closing log successfully.");
  if (m_pcName != NULL) m_pcName->Set("Default.log");
  m_pfFile = NULL;
}

// Opens the log's file for one more line (in the original
// probably a member like CloseFile, but one more member in LogFile.hpp flips
// other files).
static inline void OpenFile(CLogFile* pcLog) {
  if (pcLog->m_pcName != NULL && !pcLog->m_pcName->IsEmpty()) {
    if (pcLog->m_pfFile == NULL) pcLog->OpenLog(pcLog->m_pcName->Str());
    pcLog->m_pfFile = fopen(pcLog->m_pcName->Str(), "a");
  }
}

// Writes a line with the time in front and hands it to the callback too. The
// mutex is unlocked at the end even if the log is off and it was never locked.
// FUNCTION: AOA_2_8_0 0x569860
void CLogFile::Printf(const char* pcFormat, ...) {
#if AOA_VERSION >= AOA_2_9_2
  if (!m_bReady) return;
#endif
  if (pcFormat == NULL || pcFormat[0] == '\0') return;

  CStr cLine(LINE_START_LEN);
  if (m_bTimestamp) {
    time_t tNow = time(NULL);
    struct tm* psTime = localtime(&tNow);
    if (m_bMillisec)
      cLine.Format("%02d %02d:%02d:%02d.%03d> ", psTime->tm_mday,
                   psTime->tm_hour, psTime->tm_min, psTime->tm_sec,
                   GetTickCount() % MS_PER_SECOND);
    else
      cLine.Format("%02d %02d:%02d:%02d> ", psTime->tm_mday, psTime->tm_hour,
                   psTime->tm_min, psTime->tm_sec);
  } else if (m_bMillisec)
    cLine.Format("%03d> ", GetTickCount() % MS_PER_SECOND);

  CStr cMsg(LOG_MESSAGE_LEN);
  va_list args;
  va_start(args, pcFormat);
  vsprintf(cMsg.m_pcStr, pcFormat, args);
  cMsg.UpdateLength();
  cLine.Format("%s %s\n", cLine.Str(), cMsg.Str());

  if (m_bEnabled) {
#if AOA_VERSION < AOA_2_8_2
    m_cMutex.Lock();
#endif
    OpenFile(this);
    if (m_pfFile == NULL) {
#if AOA_VERSION < AOA_2_8_2
      m_cMutex.Unlock();
#endif
      return;
    }
    fwrite(cLine.Str(), 1u, cLine.GetLength(), m_pfFile);
    CloseFile();
  }
  if (m_pfnCallback != NULL) m_pfnCallback(cLine.Str());
#if AOA_VERSION < AOA_2_8_2
  m_cMutex.Unlock();
#endif
}
