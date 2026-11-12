// Log file used for g_cLog (0x608d38). Class and member names are placeholders.
#ifndef LOGFILE_HPP
#define LOGFILE_HPP

#include <windows.h>
#include <stdio.h>
#include "Str.hpp"
#include "Mutex.hpp"

enum
{
    LOG_OVERWRITE  = 0x01,
    LOG_FLAG_02    = 0x02,
    LOG_MILLISEC   = 0x04,
    LOG_NEWHEADER  = 0x08,
    LOG_DISABLED   = 0x10,
    LOG_NOTIME     = 0x20,
};

// m_pFile after a write: "was open, now closed" (NULL means "never opened")
#define LOG_FILE_CLOSED ((FILE*)0xffff)

typedef void (*LOGCALLBACK)(const char* pcLine);

class CLogFile
{
public:
    CLogFile();
    ~CLogFile();

    void OpenLog(const char* pcName);
    void RotateLogs(const char* pcBase, const char* pcDir, int iKeep);
    void SetFlags(int iFlags);
    void Close();
    void Printf(const char* pcFormat, ...);

    void CloseFile()
    {
        if (m_pFile != NULL)
        {
            fflush(m_pFile);
            fclose(m_pFile);
            m_pFile = LOG_FILE_CLOSED;
        }
    }

    FILE*       m_pFile;        // +0x00
    CStr*       m_pcName;       // +0x04
    CStr*       m_pcUnk08;      // +0x08
    int         m_iUnk0C;       // +0x0c
    int         m_iUnk10;       // +0x10
    bool        m_bOverwrite;   // +0x14
    bool        m_bUnk15;       // +0x15
    bool        m_bFlag02;      // +0x16
    bool        m_bTimestamp;   // +0x17
    bool        m_bEnabled;     // +0x18
    bool        m_bMillisec;    // +0x19
    bool        m_bNewHeader;   // +0x1a
    LOGCALLBACK m_pfnCallback;  // +0x1c
    CMutex      m_cMutex;       // +0x20
};

extern CLogFile g_cLog;

void GetNextLogName(CStr& rcOut, const char* pcName, const char* pcDir);

#endif
