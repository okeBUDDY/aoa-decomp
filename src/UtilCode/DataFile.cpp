// A file on disk (UtilCode; the original's file and class names are unknown).
// clang-format off: tools/check.py reads the row whole
// FLAGS: /ML /W3 /GX /O2 /Ob2 /DWIN32 /DNDEBUG /D_WINDOWS /D_MBCS /DAOA_NO_ASSERT
// clang-format on

// the headers below need these first
#include <windows.h>

#include <stdio.h>
#include <string.h>
#include "Compress.hpp"
#include "DataFile.hpp"

#define MODE_TEXT_LEN 3u

// the length of an open file
static inline long FileLength(FILE* pf) {
  fpos_t iPos;
  fgetpos(pf, &iPos);
  fseek(pf, 0, SEEK_END);
  long lSize = ftell(pf);
  fsetpos(pf, &iPos);
  return lSize;
}

// FUNCTION: AOA_2_8_0 0x56A280
// ??0CDataFile@@QAE@XZ
CDataFile::CDataFile() {
  m_bLoaded = false;
  m_dwError = 0u;
  m_uSize = 0u;
  m_pfFile = NULL;
  m_iMode = FILE_READ;
  m_cLine.Reserve(LINE_LEN);
}

// FUNCTION: AOA_2_8_0 0x56A350
// ??0CDataFile@@QAE@PBDH@Z
CDataFile::CDataFile(const char* pcPath, int iMode) {
  m_bLoaded = false;
  m_dwError = 0u;
  m_uSize = 0u;
  m_pfFile = NULL;
  m_iMode = FILE_READ;
  m_cLine.Reserve(LINE_LEN);
  if (pcPath) {
    int iResult;
    if (iMode & FILE_LOAD)
      iResult = Load(pcPath, iMode);
    else
      iResult = Open(pcPath, iMode);
  }
}

// FUNCTION: AOA_2_8_0 0x56A4A0
CDataFile::~CDataFile() { Reset(); }

// FUNCTION: AOA_2_8_0 0x56A5D0
int CDataFile::Open(const char* pcPath, int iMode) {
  CStr cMode(MODE_TEXT_LEN);
  Reset();
  m_iMode = iMode;
  m_cPath.Set(pcPath);
#if AOA_VERSION >= AOA_2_9_2
  if (m_cPath.IsEmpty()) return DATAFILE_NOT_OPENED;
#endif
  if ((iMode & FILE_READ) && (iMode & FILE_WRITE))
    cMode = "w+";
  else if (iMode & FILE_READ)
    cMode = "r";
  else if (iMode & FILE_WRITE)
    cMode = "w";
  if (iMode & FILE_BINARY) cMode += "b";
  m_pfFile = fopen(pcPath, cMode.Str());
  if (m_pfFile == NULL) {
    m_dwError |= DATAFILE_NOT_OPENED;
    return DATAFILE_NOT_OPENED;
  }
  Rewind();
  m_uSize = FileLength(m_pfFile);
  m_bLoaded = true;
  return DATAFILE_OK;
}

// FUNCTION: AOA_2_8_0 0x56A7E0
int CDataFile::Load(const char* pcPath, int iMode) {
  int iResult = Open(pcPath, iMode);
  if (iResult != DATAFILE_OK) return iResult;
  unsigned int uSize = m_uSize;
  m_cData.ReadFile(m_pfFile, uSize);
  Rewind();
  return DATAFILE_OK;
}

// FUNCTION: AOA_2_8_0 0x56A890
void CDataFile::Write(const char* pcData, int iSize) {
  if (IsBinary()) {
    if (fwrite(pcData, 1u, iSize, m_pfFile) != iSize)
      m_dwError = DATAFILE_NOT_WRITTEN;
  } else
    fprintf(m_pfFile, pcData);
}

// FUNCTION: AOA_2_8_0 0x56A8E0
void CDataFile::Close() {
  if (m_pfFile) {
    fclose(m_pfFile);
    m_pfFile = NULL;
    m_bLoaded = false;
  }
}

#if AOA_VERSION < AOA_2_8_2
// FUNCTION: AOA_2_8_0 0x56A900
WORD CDataFile::GetCrc() {
  if (m_pfFile == NULL) return 0u;
  BYTE* pbBuf = new BYTE[CRC_BLOCK_SIZE];
  if (pbBuf == NULL) return 0u;
  WORD wCrc = 0u;
  Rewind();
  unsigned int uRead;
  do {
    uRead = fread(pbBuf, 1u, CRC_BLOCK_SIZE, m_pfFile);
    wCrc = CalcCrc16(pbBuf, uRead, wCrc);
  } while (uRead >= CRC_BLOCK_SIZE);
  delete[] pbBuf;
  return wCrc;
}
#endif
