// The utility library's archive of files (file name unknown; the class is
// CDataHandler in its log messages).
// FLAGS: /ML /W3 /GX /O2 /Ob2 /DWIN32 /DNDEBUG /D_WINDOWS /D_MBCS /DAOA_NO_ASSERT
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "Str.hpp"
#include "Compress.hpp"
#include "Comm.hpp"
#include "LogFile.hpp"
#include "DataHandler.hpp"

#define DATA_VERSION     0x402
#define DATA_NO_ENTRY    0xffff
#define DATA_MAX_ENTRIES 65000
#define DATA_KEY_SIZE    0x100

// GLOBAL: AOA_2_8_0 0x59fa60
static const WORD s_wVersion = DATA_VERSION;

// The key block, then two words: the number of entries and the version
#define DATA_HEADER_SIZE (DATA_KEY_SIZE + 2 * sizeof(WORD))

// FUNCTION: AOA_2_8_0 0x56a980
CDataHandler::CDataHandler(const char* pcFile, bool bNew)
{
    m_pcCompress = new CCompress;
    m_pcCipher = new CCipher(NULL);
    m_pbUnk08 = new BYTE[1];
    m_pasEntries = new SDataEntry[1];
    m_pFile = NULL;
    if (pcFile == NULL)
        m_bOpen = false;
    else
        ReadIn(pcFile, bNew);
    m_bCaseSensitive = false;
    m_bWild = false;
}

// FUNCTION: AOA_2_8_0 0x56aa60
CDataHandler::~CDataHandler()
{
    if (m_pcCompress)
    {
        delete m_pcCompress;
        m_pcCompress = NULL;
    }
    if (m_pcCipher)
    {
        delete m_pcCipher;
        m_pcCipher = NULL;
    }
    if (m_pbUnk08)
    {
        delete [] m_pbUnk08;
        m_pbUnk08 = NULL;
    }
    if (m_pasEntries)
    {
        delete [] m_pasEntries;
        m_pasEntries = NULL;
    }
}

// FUNCTION: AOA_2_8_0 0x56aad0
bool CDataHandler::GetEntryInfo(WORD usIndex, SDataEntry* psEntry)
{
    if (!m_bOpen)
        return false;
    if (usIndex >= m_usEntries)
        return false;
    *psEntry = m_pasEntries[usIndex];
    return true;
}

// FUNCTION: AOA_2_8_0 0x56ab20
bool CDataHandler::FindEntry(const char* pcName, SDataEntry* psEntry)
{
    if (!m_bOpen)
        return false;
    WORD usIndex = Find(CStr(pcName));
    if (usIndex == DATA_NO_ENTRY)
        return false;
    *psEntry = m_pasEntries[usIndex];
    return true;
}

// FUNCTION: AOA_2_8_0 0x56ac00
bool CDataHandler::WriteRecord(const char* pcName, const void* pvData, int iCount, unsigned int uSize,
                            int iCipher, int iCompress)
{
    if (!m_bOpen)
        return false;
    WORD usIndex = Find(CStr(pcName));
    unsigned int uLen = iCount * uSize;
    if (uLen == 0)
        return false;

    BYTE* pbData = new BYTE[uLen];
    memcpy(pbData, pvData, uLen);
    WORD wCrc = CalcCrc16((const BYTE*)pvData, uLen, 0);
    switch (iCompress)
    {
    case 0:
        pbData = m_pcCompress->Compress(pbData, &uLen, false, true, true);
        break;
    case 1:
        pbData = m_pcCompress->Compress(pbData, &uLen, true, true, true);
        break;
    }
    switch (iCipher)
    {
    case 0:
        m_pcCipher->Encrypt(pbData, uLen);
        break;
    case 1:
        m_pcCipher->Encrypt(pbData, uLen, NULL);
        break;
    }

    if (usIndex == DATA_NO_ENTRY)
    {
        if (m_usEntries > DATA_MAX_ENTRIES)
            return false;
        usIndex = m_usEntries++;
        m_uFileSize += sizeof(SDataEntry);
        sprintf(m_pasEntries[usIndex].m_acName, pcName);
        m_pasEntries[usIndex].m_dwSize = 0;
    }
    m_pasEntries[usIndex].m_uCompress = iCompress;
    m_pasEntries[usIndex].m_iCipher = iCipher;
    m_pasEntries[usIndex].m_wCrc = wCrc;

    m_pFile = fopen(m_acFile, "rb+");
    if (m_pFile == NULL)
    {
        g_cLog.Printf("PANIC ::PutData could not open file [%s]", m_acFile);
        return false;
    }
    if (m_pasEntries[usIndex].m_dwSize == uLen)
    {
        fpos_t iPos = m_pasEntries[usIndex].m_iPos;
        fsetpos(m_pFile, &iPos);
        if (fwrite(pbData, uLen, 1, m_pFile) == 0)
        {
            if (pbData)
                delete [] pbData;
            fclose(m_pFile);
            return false;
        }
    }
    else
    {
        m_uFileSize += uLen - m_pasEntries[usIndex].m_dwSize;
        m_pasEntries[usIndex].m_dwSize = uLen;
        BYTE* pbAll = new BYTE[m_uFileSize];
        unsigned int uPos = 0;
        for (WORD i = 0; i < m_usEntries; i++)
        {
            if (i != usIndex)
            {
                fpos_t iPos = m_pasEntries[i].m_iPos;
                fsetpos(m_pFile, &iPos);
                fread(pbAll + uPos, m_pasEntries[i].m_dwSize, 1, m_pFile);
            }
            else
                memcpy(pbAll + uPos, pbData, uLen);
            m_pasEntries[i].m_iPos = uPos + m_usEntries * sizeof(SDataEntry) + DATA_HEADER_SIZE;
            uPos += m_pasEntries[i].m_dwSize;
        }
        fclose(m_pFile);
        m_pFile = fopen(m_acFile, "wb+");
        if (m_pFile == NULL)
        {
            if (pbAll)
                delete [] pbAll;
            if (pbData)
                delete [] pbData;
            return false;
        }
        WriteDirectory();
        fwrite(pbAll, 1, m_uFileSize - m_usEntries * sizeof(SDataEntry) - DATA_HEADER_SIZE, m_pFile);
        if (pbAll)
            delete [] pbAll;
    }
    fclose(m_pFile);
    if (pbData)
        delete [] pbData;
    ReadIn(m_acFile, false);
    return true;
}

// FUNCTION: AOA_2_8_0 0x56b070
void CDataHandler::WriteDirectory()
{
    unsigned int uSize = m_usEntries * sizeof(SDataEntry);
    BYTE* pbOut = new BYTE[uSize + 2 * sizeof(WORD)];
    BYTE abKey[DATA_KEY_SIZE];
    memcpy(abKey, m_pcCipher->m_abState, sizeof(abKey));
    m_pcCipher->Encrypt(abKey, sizeof(abKey));
    fwrite(abKey, 1, sizeof(abKey), m_pFile);
    memcpy(pbOut, &m_usEntries, sizeof(WORD));
    memcpy(pbOut + sizeof(WORD), &s_wVersion, sizeof(WORD));
    m_pcCipher->Encrypt(pbOut, 2 * sizeof(WORD), NULL);
    fwrite(pbOut, 2 * sizeof(WORD), 1, m_pFile);
    for (int i = 0; i < m_usEntries; i++)
        memcpy(pbOut + i * sizeof(SDataEntry), &m_pasEntries[i], sizeof(SDataEntry));
    m_pcCipher->Encrypt(pbOut, uSize, NULL);
    fwrite(pbOut, uSize, 1, m_pFile);
    if (pbOut)
        delete [] pbOut;
}

// FUNCTION: AOA_2_8_0 0x56b180
bool CDataHandler::ReadDirectory()
{
    BYTE abBuf[DATA_KEY_SIZE];
    fread(abBuf, 1, sizeof(abBuf), m_pFile);
    if (!m_bKeepKey)
    {
        m_pcCipher->Decrypt(abBuf, sizeof(abBuf));
        m_pcCipher->Init(abBuf);
    }
    fread(abBuf, 2 * sizeof(WORD), 1, m_pFile);
    m_pcCipher->Decrypt(abBuf, 2 * sizeof(WORD), NULL);
    memcpy(&m_usEntries, abBuf, sizeof(WORD));
    memcpy(&m_wVersion, abBuf + sizeof(WORD), sizeof(WORD));
    if (m_wVersion != DATA_VERSION)
    {
        m_bOpen = false;
        m_iError = 2;
        sprintf(m_acError, "Wrong archive version, want[v%X.%02X] read [v%X.%02X]",
                DATA_VERSION >> 8, DATA_VERSION & 0xff, HIBYTE(m_wVersion), LOBYTE(m_wVersion));
        return false;
    }
    sprintf(m_acError, "archive version %X.%02X", DATA_VERSION >> 8, LOBYTE(m_wVersion));

    unsigned int uSize = m_usEntries * sizeof(SDataEntry);
    BYTE* pbDir = new BYTE[uSize];
    fread(pbDir, uSize, 1, m_pFile);
    m_pcCipher->Decrypt(pbDir, uSize, NULL);
    if (m_pasEntries)
    {
        delete [] m_pasEntries;
        m_pasEntries = NULL;
    }
    m_pasEntries = new SDataEntry[m_usEntries + 1];
    for (int i = 0; i < m_usEntries; i++)
        m_pasEntries[i] = ((SDataEntry*)pbDir)[i];
    if (pbDir)
        delete [] pbDir;
    return true;
}

// FUNCTION: AOA_2_8_0 0x56b320
bool CDataHandler::ReadIn(const char* pcFile, bool bNew)
{
    m_iError = 0;
    m_bOpen = true;
    m_bKeepKey = false;
    strcpy(m_acFile, pcFile);
    if (bNew)
    {
        m_usEntries = 0;
        m_pFile = fopen(m_acFile, "wb+");
        if (m_pFile == NULL)
        {
            g_cLog.Printf("PANIC-- CDataHandler::ReadIn could not clobber [%s]", pcFile);
            m_bOpen = false;
            return false;
        }
        m_pcCipher->Init(NULL);
        WriteDirectory();
        fclose(m_pFile);
    }
    else
    {
        m_pFile = fopen(m_acFile, "rb");
        if (m_pFile == NULL)
        {
            m_bOpen = false;
            m_iError = 1;
            sprintf(m_acError, "File Not Found");
            return false;
        }
        if (!ReadDirectory())
        {
            fclose(m_pFile);
            return false;
        }
        fclose(m_pFile);
    }
    m_uFileSize = m_usEntries * sizeof(SDataEntry) + DATA_HEADER_SIZE;
    for (WORD i = 0; i < m_usEntries; i++)
        m_uFileSize += m_pasEntries[i].m_dwSize;
    return true;
}

// FUNCTION: AOA_2_8_0 0x56b470
// ?GetEntry@CDataHandler@@QAEPADHPAI@Z
char* CDataHandler::GetEntry(int iIndex, unsigned int* puSize)
{
    if (!m_bOpen)
        return NULL;
    if (iIndex >= m_usEntries)
        return NULL;
    unsigned int uLen = m_pasEntries[iIndex].m_dwSize;
    char* pcData = new char[uLen];
    m_pFile = fopen(m_acFile, "rb");
    fpos_t iPos = m_pasEntries[iIndex].m_iPos;
    fsetpos(m_pFile, &iPos);
    fread(pcData, uLen, 1, m_pFile);
    fclose(m_pFile);
    switch (m_pasEntries[iIndex].m_iCipher)
    {
    case 0:
        m_pcCipher->Decrypt((BYTE*)pcData, uLen);
        break;
    case 1:
        m_pcCipher->Decrypt((BYTE*)pcData, uLen, NULL);
        break;
    }
    char* pcOut = pcData;
    if (m_pasEntries[iIndex].m_uCompress <= 1)
        pcOut = m_pcCompress->Expand(pcData, &uLen);
    if (puSize)
        *puSize = uLen;
    return pcOut;
}

// FUNCTION: AOA_2_8_0 0x56b590
// ?GetEntry@CDataHandler@@QAEPADPBDPAI@Z
char* CDataHandler::GetEntry(const char* pcName, unsigned int* puSize)
{
    if (puSize)
        *puSize = 0;
    if (m_bOpen)
    {
        WORD usIndex = Find(CStr(pcName));
        if (usIndex != DATA_NO_ENTRY)
            return GetEntry((int)usIndex, puSize);
    }
    return NULL;
}

// FUNCTION: AOA_2_8_0 0x56b650
// ?GetEntry@CDataHandler@@QAEPADAAVCStr@@PAI@Z
char* CDataHandler::GetEntry(CStr& rcName, unsigned int* puSize)
{
    if (m_bOpen)
    {
        WORD usIndex = Find(rcName);
        if (usIndex != DATA_NO_ENTRY)
        {
            rcName.Set(m_pasEntries[usIndex].m_acName);
            return GetEntry((int)usIndex, puSize);
        }
    }
    return NULL;
}

// FUNCTION: AOA_2_8_0 0x56b6b0
WORD CDataHandler::UpdateCrc(const char* pcName)
{
    WORD usIndex = Find(CStr(pcName));
    if (usIndex != DATA_NO_ENTRY)
    {
        unsigned int uLen = m_pasEntries[usIndex].m_dwSize;
        char* pcData = new char[uLen];
        m_pFile = fopen(m_acFile, "rb");
        fpos_t iPos = m_pasEntries[usIndex].m_iPos;
        fsetpos(m_pFile, &iPos);
        fread(pcData, uLen, 1, m_pFile);
        fclose(m_pFile);
        switch (m_pasEntries[usIndex].m_iCipher)
        {
        case 0:
            m_pcCipher->Decrypt((BYTE*)pcData, uLen);
            break;
        case 1:
            m_pcCipher->Decrypt((BYTE*)pcData, uLen, NULL);
            break;
        }
        if (m_pasEntries[usIndex].m_uCompress <= 1)
            pcData = m_pcCompress->Expand(pcData, &uLen);
        m_pasEntries[usIndex].m_wCrc = CalcCrc16((const BYTE*)pcData, uLen, 0);
        m_pFile = fopen(m_acFile, "rb+");
        if (m_pFile)
        {
            WriteDirectory();
            fclose(m_pFile);
        }
        if (pcData)
            delete [] pcData;
        return m_pasEntries[usIndex].m_wCrc;
    }
    return 0;
}

// FUNCTION: AOA_2_8_0 0x56b880
WORD CDataHandler::GetEntryCrc(const char* pcName)
{
    WORD usIndex = Find(CStr(pcName));
    if (usIndex != DATA_NO_ENTRY)
        return m_pasEntries[usIndex].m_wCrc;
    return 0;
}

// FUNCTION: AOA_2_8_0 0x56b940
bool CDataHandler::GetEntrySize(const char* pcName, unsigned int* puSize)
{
    if (puSize)
        *puSize = 0;
    if (!m_bOpen || m_usEntries == 0)
        return false;
    WORD usIndex = Find(CStr(pcName));
    if (usIndex == DATA_NO_ENTRY)
        return false;
    if (puSize)
    {
        *puSize = m_pasEntries[usIndex].m_dwSize;
        char* pcData = new char[*puSize];
        m_pFile = fopen(m_acFile, "rb");
        fpos_t iPos = m_pasEntries[usIndex].m_iPos;
        fsetpos(m_pFile, &iPos);
        fread(pcData, *puSize, 1, m_pFile);
        fclose(m_pFile);
        switch (m_pasEntries[usIndex].m_iCipher)
        {
        case 0:
            m_pcCipher->Decrypt((BYTE*)pcData, *puSize);
            break;
        case 1:
            m_pcCipher->Decrypt((BYTE*)pcData, *puSize, NULL);
            break;
        }
        if (m_pasEntries[usIndex].m_uCompress <= 1)
            pcData = m_pcCompress->Expand(pcData, puSize);
        if (pcData)
            delete [] pcData;
    }
    return true;
}

// FUNCTION: AOA_2_8_0 0x56bad0
WORD CDataHandler::Find(CStr& rcName)
{
    if (!m_bOpen)
        return DATA_NO_ENTRY;
    if (m_usEntries == 0)
        return DATA_NO_ENTRY;
    for (WORD i = 0; i < m_usEntries; i++)
    {
        if (m_bWild)
        {
            if (rcName.CompareWild(m_pasEntries[i].m_acName, m_bCaseSensitive))
                return i;
        }
        if (rcName.Compare(m_pasEntries[i].m_acName, m_bCaseSensitive))
            return i;
    }
    return DATA_NO_ENTRY;
}
