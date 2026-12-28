// Log file used for g_cLog (0x608D38).
#ifndef LOGFILE_HPP
#define LOGFILE_HPP

#include <stdio.h>
#include <windows.h>
#include "Mutex.hpp"
#include "Str.hpp"

// the bits of SetFlags
#define LOG_OVERWRITE 0x01
#define LOG_UNUSED_OPTION 0x02
#define LOG_MILLISEC 0x04
#define LOG_NEWHEADER 0x08
#define LOG_DISABLED 0x10
#define LOG_NOTIME 0x20

#if AOA_VERSION >= AOA_2_9_2
// The same bits, as SetFlags reads them.
struct SLogFlags {
  unsigned int m_uOverwrite : 1;
  unsigned int m_uUnusedOption : 1;
  unsigned int m_uMillisec : 1;
  unsigned int m_uNewHeader : 1;
  unsigned int m_uDisabled : 1;
  unsigned int m_uNoTime : 1;
  unsigned int m_uUnusedOptionB : 1;
};
#endif

// m_pfFile after a write: "was open, now closed" (NULL means "never opened")
#define LOG_FILE_CLOSED ((FILE*)0xFFFF)

typedef void (*LOGCALLBACK)(const char* pcLine);

class CLogFile {
 public:
  CLogFile();
  CLogFile(const char* pcName, int iFlags);
  ~CLogFile();

  void OpenLog(const char* pcName);
  void RotateLogs(const char* pcBase, const char* pcDir, int iKeep);
  void SetFlags(int iFlags);
  void Close();
  void OpenFile();
  void Printf(const char* pcFormat, ...);

  bool Remove() { return remove(m_pcName->Str()) >= 0; }
  void CloseFile() {
#if AOA_VERSION >= AOA_2_9_2
    if (m_pfFile != NULL && m_pfFile != LOG_FILE_CLOSED) {
#else
    if (m_pfFile != NULL) {
#endif
      fflush(m_pfFile);
      fclose(m_pfFile);
      m_pfFile = LOG_FILE_CLOSED;
    }
  }

  FILE* m_pfFile;      // +0x00
  CStr* m_pcName;      // +0x04
  CStr* m_pcPrevName;  // +0x08
#if AOA_VERSION >= AOA_2_9_2 && !defined(AOA_GFX_LIBRARY)
  // +0x0C the constructor has run; Printf may be called before that. The
  // graphics library was built with an older header without it, so the log that
  // CDx7Api makes for itself is 4 bytes too short.
  bool m_bReady;
#endif
  FILE* m_pfPrevFile;     // +0x0C
  int m_iPrevFlags;       // +0x10
  bool m_bOverwrite;      // +0x14
  bool m_bPrevOverwrite;  // +0x15
  bool m_bUnusedOption;   // +0x16
  bool m_bTimestamp;      // +0x17
  bool m_bEnabled;        // +0x18
  bool m_bMillisec;       // +0x19
  bool m_bNewHeader;      // +0x1A
#if AOA_VERSION >= AOA_2_9_2
  bool m_bUnusedOptionB;  // +0x1F
#endif
  LOGCALLBACK m_pfnCallback;  // +0x1C
// only 2.8.0 locks the log while it writes a line or changes the file
#if AOA_VERSION < AOA_2_8_2
  CMutex m_cMutex;  // +0x20
#endif
};

extern CLogFile g_cLog;

void GetNextLogName(CStr& rcOut, const char* pcName, const char* pcDir);

#endif
