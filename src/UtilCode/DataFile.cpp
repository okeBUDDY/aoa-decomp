// A file on disk (UtilCode; the original's file and class names are unknown).
// FLAGS: /ML /W3 /GX /O2 /Ob2 /DWIN32 /DNDEBUG /D_WINDOWS /D_MBCS /DAOA_NO_ASSERT
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "DataFile.hpp"
#include "Compress.hpp"

#define CRC_BLOCK_SIZE 256000

// the length of an open file
static inline long FileLength(FILE* pf)
{
    fpos_t iPos;
    fgetpos(pf, &iPos);
    fseek(pf, 0, SEEK_END);
    long lSize = ftell(pf);
    fsetpos(pf, &iPos);
    return lSize;
}

// FUNCTION: 0x56a280 ??0CDataFile@@QAE@XZ
CDataFile::CDataFile()
{
    m_bLoaded = false;
    m_dwError = 0;
    m_uSize = 0;
    m_pFile = NULL;
    m_iMode = FILE_READ;
    m_cLine.Reserve(0x80);
}

// Near miss: 2 bytes, the last m_pFile goes through edx instead of eax.
// FUNCTION: 0x56a350 ??0CDataFile@@QAE@PBDH@Z
CDataFile::CDataFile(const char* pcPath, int iMode)
{
    m_bLoaded = false;
    m_dwError = 0;
    m_uSize = 0;
    m_pFile = NULL;
    m_iMode = FILE_READ;
    m_cLine.Reserve(0x80);
    if (pcPath)
    {
        if (iMode & FILE_LOAD)
            Open(pcPath, iMode);
        else
            Load(pcPath, iMode);
    }
}

// FUNCTION: 0x56a4a0
CDataFile::~CDataFile()
{
    Close();
    m_cData.Free();
    m_cPath.Empty();
}

// FUNCTION: 0x56a5d0
int CDataFile::Load(const char* pcPath, int iMode)
{
    CStr cMode(3u);
    Reset();
    m_iMode = iMode;
    m_cPath.Set(pcPath);
    if ((iMode & FILE_READ) && (iMode & FILE_WRITE))
        cMode = "w+";
    else if (iMode & FILE_READ)
        cMode = "r";
    else if (iMode & FILE_WRITE)
        cMode = "w";
    if (iMode & FILE_BINARY)
        cMode += "b";
    m_pFile = fopen(pcPath, cMode.Str());
    if (m_pFile == NULL)
    {
        m_dwError |= 4;
        return 4;
    }
    Rewind();
    m_uSize = FileLength(m_pFile);
    m_bLoaded = true;
    return 2;
}

// Near miss: 4 bytes, m_pFile goes through the next scratch register, twice.
// FUNCTION: 0x56a7e0
int CDataFile::Open(const char* pcPath, int iMode)
{
    int iResult = Load(pcPath, iMode);
    if (iResult != 2)
        return iResult;
    unsigned int uSize = m_uSize;
    m_cData.ReadFile(m_pFile, uSize);
    Rewind();
    return 2;
}

// FUNCTION: 0x56a890
void CDataFile::Write(const char* pcData, int iSize)
{
    if (IsBinary())
    {
        if (fwrite(pcData, 1, iSize, m_pFile) != iSize)
            m_dwError = 0x10;
    }
    else
        fprintf(m_pFile, pcData);
}

// FUNCTION: 0x56a8e0
void CDataFile::Close()
{
    if (m_pFile)
    {
        fclose(m_pFile);
        m_pFile = NULL;
        m_bLoaded = false;
    }
}

// FUNCTION: 0x56a900
WORD CDataFile::GetCrc()
{
    if (m_pFile == NULL)
        return 0;
    BYTE* pbBuf = new BYTE[CRC_BLOCK_SIZE];
    if (pbBuf == NULL)
        return 0;
    WORD wCrc = 0;
    Rewind();
    unsigned int uRead;
    do
    {
        uRead = fread(pbBuf, 1, CRC_BLOCK_SIZE, m_pFile);
        wCrc = CalcCrc16(pbBuf, uRead, wCrc);
    } while (uRead >= CRC_BLOCK_SIZE);
    delete [] pbBuf;
    return wCrc;
}
