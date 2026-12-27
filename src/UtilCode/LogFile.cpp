// Logger obj (UtilCode, follows the CStr obj). Original file name unknown.
// FLAGS: /ML /W3 /GX /O2 /Ob2 /DWIN32 /DNDEBUG /D_WINDOWS /D_MBCS /DAOA_NO_ASSERT
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include <time.h>
#include <direct.h>
#include "LogFile.hpp"

// The static init (ctor inlined + atexit) and its atexit destructor.
// FUNCTION: 0x568f70
// FUNCTION: 0x568f90
CLogFile g_cLog;

// The inline CMutex dtor; the exe keeps the copy from the client comm obj.
// FUNCTION: 0x434d10 ??1CMutex@@QAE@XZ

// FUNCTION: 0x568fa0
void GetNextLogName(CStr& rcOut, const char* pcName, const char* pcDir)
{
    CStr cDir;
    CStr cName;
    if (pcDir != NULL)
        cDir.Format(".\\%s\\", pcDir);

    const char* pcDot = strchr(pcName, '.');
    cName.Set(pcName);
    if (pcDot != NULL)
    {
        cName.m_pcStr[pcDot - pcName] = '\0';
        cName.UpdateLength();
    }

    int iMax = 0;
    CStr cPattern;
    cPattern.Format("%s%s*%s", cDir.Str(), cName.Str(), pcDot);

    WIN32_FIND_DATA sFind;
    HANDLE hFind = FindFirstFile(cPattern, &sFind);
    if (hFind != INVALID_HANDLE_VALUE)
    {
        do
        {
            int iDigit = strcspn(sFind.cFileName, "0123456789");
            char* pcExt = strchr(sFind.cFileName, '.');
            if (pcExt != NULL)
            {
                *pcExt = '\0';
                int iNum = atoi(sFind.cFileName + iDigit);
                if (iNum > iMax)
                    iMax = iNum;
            }
        } while (FindNextFile(hFind, &sFind));
        FindClose(hFind);
    }
    iMax++;

    if (pcDir != NULL)
        _mkdir(pcDir);

    rcOut.Format("%s%s%d%s", cDir.Str(), cName.Str(), iMax, pcDot);
}

// FUNCTION: 0x5691c0
CLogFile::CLogFile()
{
    m_pFile = NULL;
    m_pcName = new CStr("Default.log");
    SetFlags(0);
    m_pcUnk08 = new CStr;
    m_iUnk0C = 0;
    m_bUnk15 = false;
    m_iUnk10 = 0;
    m_pfnCallback = NULL;
}

// FUNCTION: 0x569270
CLogFile::~CLogFile()
{
    // same body as Close(), written out (Close is not inline)
    if (m_pFile == NULL)
        Printf("Closing log successfully.");
    if (m_pcName != NULL)
        m_pcName->Set("Default.log");
    m_pFile = NULL;
    if (m_pcName != NULL)
    {
        delete m_pcName;
        m_pcName = NULL;
    }
    if (m_pcUnk08 != NULL)
    {
        delete m_pcUnk08;
        m_pcUnk08 = NULL;
    }
}

#pragma auto_inline(off)
// FUNCTION: 0x569330 ?OpenLog@CLogFile@@QAEXPBD@Z
void CLogFile::OpenLog(const char* pcName)
{
    if (m_bEnabled)
    {
        m_pcName->Set(pcName);
        if (m_bNewHeader)
        {
            m_pFile = fopen(m_pcName->Str(), m_bOverwrite ? "w" : "a");
            if (m_pFile != NULL)
            {
                fprintf(m_pFile, "\n\n-----------------------------   New Logfile Start  ----------------------------\n");
                CloseFile();
            }
        }
        else
        {
            remove(m_pcName->Str());
            m_pFile = NULL;
        }
    }
}

#pragma auto_inline(on)

// FUNCTION: 0x5693e0
void CLogFile::RotateLogs(const char* pcBase, const char* pcDir, int iKeep)
{
    int iNum = iKeep + 5;
    CStr* pcNames = new CStr[iNum];
    CStr cDir;
    CStr cPattern;
    if (pcDir != NULL)
        cDir.Format(".\\%s\\", pcDir);
    cPattern.Format("%s*.log", pcBase);

    WIN32_FIND_DATA sFind;
    HANDLE hFind = FindFirstFile(cDir + cPattern, &sFind);
    if (hFind != INVALID_HANDLE_VALUE)
    {
        do
        {
            int iDigit = strcspn(sFind.cFileName, "0123456789");
            char* pcExt = strchr(sFind.cFileName, '.');
            if (pcExt != NULL)
            {
                *pcExt = '\0';
                int i = atoi(sFind.cFileName + iDigit);
                if (i < iNum)
                    pcNames[i] = sFind.cFileName;
            }
        } while (FindNextFile(hFind, &sFind));
        FindClose(hFind);
    }

    CStr cDst;
    CStr cSrc;
    for (int i = iNum - 1; i >= 0; i--)
    {
        if (!pcNames[i].IsEmpty())
        {
            cSrc.Format("%s%s.log", cDir.Str(), pcNames[i].m_pcStr);
            if (i >= iKeep)
                DeleteFile(cSrc);
            else
            {
                cDst.Format("%s%s%d.log", cDir.Str(), pcBase, i + 1);
                MoveFile(cSrc, cDst);
            }
        }
    }

    if (pcDir != NULL)
        _mkdir("Logs");

    cDst.Format("%s%s1.log", cDir.Str(), pcBase);
    m_cMutex.Lock();
    // same body as OpenLog(cDst), written out
    if (m_bEnabled)
    {
        m_pcName->Set(cDst);
        if (m_bNewHeader)
        {
            m_pFile = fopen(m_pcName->Str(), m_bOverwrite ? "w" : "a");
            if (m_pFile != NULL)
            {
                fprintf(m_pFile, "\n\n-----------------------------   New Logfile Start  ----------------------------\n");
                CloseFile();
            }
        }
        else
        {
            remove(m_pcName->Str());
            m_pFile = NULL;
        }
    }
    m_cMutex.Unlock();

    delete [] pcNames;
}

// FUNCTION: 0x5697c0
void CLogFile::SetFlags(int iFlags)
{
    m_bEnabled = true;
    m_bTimestamp = true;
    m_bOverwrite = false;
    m_bFlag02 = false;
    m_bMillisec = false;
    m_bNewHeader = false;
    if ((iFlags & LOG_OVERWRITE) == LOG_OVERWRITE)
    {
        m_bOverwrite = true;
    }
    if ((iFlags & LOG_FLAG_02) == LOG_FLAG_02)
    {
        m_bFlag02 = true;
    }
    if ((iFlags & LOG_DISABLED) == LOG_DISABLED)
    {
        m_bEnabled = false;
    }
    if ((iFlags & LOG_MILLISEC) == LOG_MILLISEC)
    {
        m_bMillisec = true;
    }
    if ((iFlags & LOG_NOTIME) == LOG_NOTIME)
    {
        m_bTimestamp = false;
    }
    if ((iFlags & LOG_NEWHEADER) == LOG_NEWHEADER)
    {
        m_bNewHeader = true;
    }
}

// FUNCTION: 0x569830
void CLogFile::Close()
{
    if (m_pFile == NULL)
        Printf("Closing log successfully.");
    if (m_pcName != NULL)
        m_pcName->Set("Default.log");
    m_pFile = NULL;
}

// FUNCTION: 0x569860
void CLogFile::Printf(const char* pcFormat, ...)
{
    if (pcFormat == NULL || pcFormat[0] == '\0')
        return;

    CStr cLine(0x100);
    if (m_bTimestamp)
    {
        time_t tNow = time(NULL);
        struct tm* psTime = localtime(&tNow);
        if (m_bMillisec)
            cLine.Format("%02d %02d:%02d:%02d.%03d> ", psTime->tm_mday, psTime->tm_hour,
                         psTime->tm_min, psTime->tm_sec, GetTickCount() % 1000);
        else
            cLine.Format("%02d %02d:%02d:%02d> ", psTime->tm_mday, psTime->tm_hour,
                         psTime->tm_min, psTime->tm_sec);
    }
    else if (m_bMillisec)
        cLine.Format("%03d> ", GetTickCount() % 1000);

    CStr cMsg(0x1000);
    va_list args;
    va_start(args, pcFormat);
    vsprintf(cMsg.m_pcStr, pcFormat, args);
    cMsg.UpdateLength();
    cLine.Format("%s %s\n", cLine.Str(), cMsg.Str());

    if (m_bEnabled)
    {
        m_cMutex.Lock();
        if (m_pcName != NULL && !m_pcName->IsEmpty())
        {
            if (m_pFile == NULL)
                OpenLog(m_pcName->Str());
            m_pFile = fopen(m_pcName->Str(), "a");
        }
        if (m_pFile == NULL)
        {
            m_cMutex.Unlock();
            return;
        }
        fwrite(cLine.Str(), 1, cLine.GetLength(), m_pFile);
        CloseFile();
    }
    if (m_pfnCallback != NULL)
        m_pfnCallback(cLine.Str());
    m_cMutex.Unlock();
}
