// Log file used for g_cLog (0x608D38).
#ifndef LOGFILE_HPP
#define LOGFILE_HPP

#include <stdio.h>
#include <windows.h>
#include "Mutex.hpp"
#include "Str.hpp"

enum {
  LOG_OVERWRITE = 0x01,
  LOG_UNUSED_OPTION = 0x02,
  LOG_MILLISEC = 0x04,
  LOG_NEWHEADER = 0x08,
  LOG_DISABLED = 0x10,
  LOG_NOTIME = 0x20,
};

// m_pfFile after a write: "was open, now closed" (NULL means "never opened")
#define LOG_FILE_CLOSED ((FILE*)0xFFFF)

typedef void (*LOGCALLBACK)(const char* pcLine);

class CLogFile {
 public:
  CLogFile();
  ~CLogFile();

  void OpenLog(const char* pcName);
  void RotateLogs(const char* pcBase, const char* pcDir, int iKeep);
  void SetFlags(int iFlags);
  void Close();
  void Printf(const char* pcFormat, ...);

  void CloseFile() {
    if (m_pfFile != NULL) {
      fflush(m_pfFile);
      fclose(m_pfFile);
      m_pfFile = LOG_FILE_CLOSED;
    }
  }

  FILE* m_pfFile;             // +0x00
  CStr* m_pcName;             // +0x04
  CStr* m_pcUnusedText;       // +0x08
  int m_iUnusedA;             // +0x0C
  int m_iUnusedB;             // +0x10
  bool m_bOverwrite;          // +0x14
  bool m_bUnused;             // +0x15
  bool m_bUnusedOption;       // +0x16
  bool m_bTimestamp;          // +0x17
  bool m_bEnabled;            // +0x18
  bool m_bMillisec;           // +0x19
  bool m_bNewHeader;          // +0x1A
  LOGCALLBACK m_pfnCallback;  // +0x1C
  CMutex m_cMutex;            // +0x20
};

extern CLogFile g_cLog;

void GetNextLogName(CStr& rcOut, const char* pcName, const char* pcDir);

#endif
