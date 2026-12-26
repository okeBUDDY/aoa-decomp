// Original file name unknown (UtilCode, linked just after WinUtilCode\MyDialog.cpp).
// FLAGS: /ML /W3 /GX /O2 /Ob2 /DWIN32 /DNDEBUG /D_WINDOWS /D_MBCS /DAOA_NO_ASSERT
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdarg.h>
#include "Str.hpp"
#include "DataStream.hpp"

#define STR_MAGIC 0x05765768

static char s_acFormatBuf[4096];   // 0x607d34

// FUNCTION: 0x5688a0
void CStr::Set(const char* pcStr)
{
    if (pcStr == NULL)
    {
        if (m_pcStr != NULL)
        {
            delete [] m_pcStr;
            m_pcStr = NULL;
        }
        m_uAlloc = 0;
        m_uLength = 0;
        return;
    }
    unsigned int uLen = strlen(pcStr);
    if (uLen > m_uAlloc || m_uAlloc == 0)
    {
        if (m_pcStr != NULL)
            delete [] m_pcStr;
        m_pcStr = new char[uLen + 1];
        m_uAlloc = uLen;
    }
    strcpy(m_pcStr, pcStr);
    m_uLength = uLen;
}

// FUNCTION: 0x568930 ?Compare@CStr@@QAE_NPBD_N@Z
bool CStr::Compare(const char* pcStr, bool bCaseSensitive)
{
    if (IsEmpty())
    {
        if (pcStr == NULL)
            return true;
        return false;
    }
    if (pcStr == NULL)
        return false;
    if (bCaseSensitive)
    {
        if (strcmp(m_pcStr, pcStr) == 0)
            return true;
        return false;
    }
    if (_stricmp(m_pcStr, pcStr) == 0)
        return true;
    return false;
}

// FUNCTION: 0x5689c0 ?CompareWild@CStr@@QAE_NPBD_N@Z
bool CStr::CompareWild(const char* pcStr, bool bCaseSensitive)
{
    if (IsEmpty())
    {
        if (pcStr == NULL)
            return true;
        return false;
    }
    if (pcStr == NULL)
        return false;

    unsigned int uLen;
    const char* pcStar = strchr(pcStr, '*');
    if (pcStar != NULL)
        uLen = pcStar - pcStr;
    else
    {
        pcStar = strchr(m_pcStr, '*');
        uLen = (pcStar != NULL) ? pcStar - m_pcStr : 0;
    }
    if (m_uLength < uLen)
        return false;
    if (uLen == 0)
    {
        uLen = strlen(pcStr);
        if (uLen == 0)
            return false;
        if (uLen > 0 && (int)m_uLength < (int)uLen)
            return false;
        else if ((int)m_uLength < (int)uLen)      // the same again: the code counts two reads of uLen here
            return false;
    }

    bool bMatch;
    if (bCaseSensitive)
        bMatch = strncmp(m_pcStr, pcStr, uLen) == 0;
    else
    {
        bMatch = true;
        for (int i = 0; i < (int)uLen; i++)
        {
            char cOwn = toupper(m_pcStr[i]);
            if (cOwn != (char)toupper(pcStr[i]))
            {
                bMatch = false;
                break;
            }
        }
    }
    return bMatch;
}

// FUNCTION: 0x568ae0
int CStr::Find(const char* pcStr)
{
    if (m_pcStr != NULL && pcStr != NULL)
    {
        const char* pcFound = strstr(m_pcStr, pcStr);
        if (pcFound != NULL)
            return pcFound - m_pcStr;
    }
    return -1;
}

// FUNCTION: 0x568b10
const char* CStr::Format(const char* pcFormat, ...)
{
    va_list args;
    va_start(args, pcFormat);
    vsprintf(s_acFormatBuf, pcFormat, args);
    Set(s_acFormatBuf);
    return m_pcStr;
}

// Near miss: the last m_pcStr is read again after the length is counted, as if the length were stored through a reference
// (that gives 10 bytes), but the original reads it before the store.
// FUNCTION: 0x568b40 ?AppendFormat@CStr@@QAAPBDPBDZZ
const char* CStr::AppendFormat(const char* pcFormat, ...)
{
    va_list args;
    va_start(args, pcFormat);
    vsprintf(s_acFormatBuf, pcFormat, args);
    unsigned int uAddLen = strlen(s_acFormatBuf);
    unsigned int uOldLen = m_uLength;
    if (m_uAlloc - uOldLen > uAddLen)
    {
        strcpy(m_pcStr + m_uLength, s_acFormatBuf);
    }
    else if (uOldLen != 0)
    {
        char* pcSave = s_acFormatBuf + uAddLen + 2;
        strcpy(pcSave, m_pcStr);
        if (m_pcStr != NULL)
            delete [] m_pcStr;
        m_uLength = 0;
        m_uAlloc = uOldLen + uAddLen;
        m_pcStr = new char[m_uAlloc + 1];
        m_pcStr[0] = '\0';
        strcpy(m_pcStr, pcSave);
        strcpy(m_pcStr + uOldLen, s_acFormatBuf);
    }
    else
    {
        Set(s_acFormatBuf);
        return m_pcStr;
    }
    UpdateLength();
    return m_pcStr;
}

// FUNCTION: 0x568ca0
bool SplitPath(const CStr& rcPath, CStr* pcDir, CStr* pcFile)
{
    if (rcPath.m_pcStr == NULL)
        return false;
    char* pcSep = strrchr(rcPath.m_pcStr, '\\');
    if (pcSep == NULL && (pcSep = strrchr(rcPath.m_pcStr, '/')) == NULL)
    {
        if (pcFile != NULL && pcFile != &rcPath)
            pcFile->Set(rcPath.m_pcStr);
        return true;
    }
    pcSep++;
    if (pcDir != NULL)
    {
        unsigned int uLen = pcSep - rcPath.m_pcStr;
        pcDir->Reserve(uLen);
        memcpy(pcDir->m_pcStr, rcPath.m_pcStr, uLen);
        pcDir->m_pcStr[uLen] = '\0';
        pcDir->UpdateLength();
    }
    if (pcFile != NULL)
    {
        unsigned int uLen = rcPath.m_uLength - (pcSep - rcPath.m_pcStr);
        pcFile->Reserve(uLen);
        memcpy(pcFile->m_pcStr, pcSep, uLen);
        pcFile->m_pcStr[uLen] = '\0';
        pcFile->UpdateLength();
    }
    return true;
}

// FUNCTION: 0x568e00
void CStr::Write(CDataStream& rcStream)
{
    rcStream.Write((uint32)STR_MAGIC);
    rcStream.Write(m_uLength);
    if (m_pcStr != NULL)
        rcStream.WriteData(m_pcStr, m_uLength + 1);
    else
        rcStream.WriteData("", 1);
}

// FUNCTION: 0x568e70
void CStr::Read(CDataStream& rcStream)
{
    m_uLength = 0;
    m_uAlloc = 0;
    if (m_pcStr != NULL)
        delete [] m_pcStr;
    m_pcStr = NULL;
    unsigned int uMagic;
    rcStream.Read(uMagic);
    unsigned int uLen;
    rcStream.Read(uLen);
    m_uLength = uLen;
    m_uAlloc = uLen;
    m_pcStr = new char[m_uLength + 1];
    rcStream.ReadData(m_pcStr, m_uLength + 1);
}

// FUNCTION: 0x568ee0
void CStr::Truncate(int iPos)
{
    m_pcStr[iPos] = '\0';
    UpdateLength();
}

// FUNCTION: 0x568f10
bool CStr::StripFromLast(char c)
{
    if (m_uLength != 0)
    {
        for (char* pc = m_pcStr + m_uLength - 1; pc != NULL && pc >= m_pcStr; pc--)
        {
            if (*pc == c)
            {
                *pc = '\0';
                UpdateLength();
                return true;
            }
        }
    }
    return false;
}
