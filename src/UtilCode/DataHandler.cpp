// The utility library's archive of files (file name unknown; the class is
// CDataHandler in its log messages).
// clang-format off: tools/check.py reads the row whole
// FLAGS: /ML /W3 /GX /O2 /Ob2 /DWIN32 /DNDEBUG /D_WINDOWS /D_MBCS /DAOA_NO_ASSERT
// clang-format on

// the headers below need these first
#include <stdio.h>
#include <string.h>
#include <windows.h>
#include "Comm.hpp"
#include "Compress.hpp"
#include "LogFile.hpp"
#include "Str.hpp"

#include "AoAAssert.hpp"
#include "DataHandler.hpp"

#define DATA_VERSION 0x402u
#define DATA_NO_ENTRY 0xFFFFu
#define DATA_MAX_ENTRIES 65000u
#define DATA_KEY_SIZE 0x100u

// GLOBAL: AOA_2_8_0 0x59FA60
static const WORD s_wVersion = DATA_VERSION;

// The key block, then two words: the number of entries and the version
#define DATA_HEADER_SIZE (DATA_KEY_SIZE + 2 * sizeof(WORD))

// FUNCTION: AOA_2_8_0 0x56A980
CDataHandler::CDataHandler(const char* pcFile, bool bNew) {
  m_pcCompress = new CCompress;
  m_pcCipher = new CCipher(NULL);
  m_pbUnusedByte = new BYTE[1];
  m_pasEntries = new SDataEntry[1];
  m_pfFile = NULL;
  if (pcFile == NULL)
    m_bOpen = false;
  else
    ReadIn(pcFile, bNew);
  m_bCaseSensitive = false;
  m_bWild = false;
}

// FUNCTION: AOA_2_8_0 0x56AA60
CDataHandler::~CDataHandler() {
  SAFE_DELETE(m_pcCompress);
  SAFE_DELETE(m_pcCipher);
  SAFE_DELETE_ARRAY(m_pbUnusedByte);
  SAFE_DELETE_ARRAY(m_pasEntries);
}

// FUNCTION: AOA_2_8_0 0x56AAD0
bool CDataHandler::GetEntryInfo(WORD wIndex, SDataEntry* psEntry) {
  if (!m_bOpen) return false;
  if (wIndex >= m_wEntries) return false;
  *psEntry = m_pasEntries[wIndex];
  return true;
}

// FUNCTION: AOA_2_8_0 0x56AB20
bool CDataHandler::FindEntry(const char* pcName, SDataEntry* psEntry) {
  if (!m_bOpen) return false;
  WORD wIndex = Find(CStr(pcName));
  if (wIndex == DATA_NO_ENTRY) return false;
  *psEntry = m_pasEntries[wIndex];
  return true;
}

// Stores a record in the archive, packed and enciphered as asked for.
// FUNCTION: AOA_2_8_0 0x56AC00
bool CDataHandler::PutData(const char* pcName, const void* pvData, int iCount,
                           unsigned int uSize, int iCipher, int iCompress) {
  if (!m_bOpen) return false;
  WORD wIndex = Find(CStr(pcName));
  unsigned int uLen = iCount * uSize;
  if (uLen == 0u) return false;

  BYTE* pbData = new BYTE[uLen];
  memcpy(pbData, pvData, uLen);
  WORD wCrc = CalcCrc16((const BYTE*)pvData, uLen, 0u);
  switch (iCompress) {
    case DATA_COMPRESS:
      pbData = m_pcCompress->Compress(pbData, &uLen, false, true, true);
      break;
    case DATA_COMPRESS_SMALL:
      pbData = m_pcCompress->Compress(pbData, &uLen, true, true, true);
      break;
  }
  switch (iCipher) {
    case DATA_CIPHER_BUILT_IN:
      m_pcCipher->Encrypt(pbData, uLen);
      break;
    case DATA_CIPHER_FILE_KEY:
      m_pcCipher->Encrypt(pbData, uLen, NULL);
      break;
  }

  // a new record
  if (wIndex == DATA_NO_ENTRY) {
    if (m_wEntries > DATA_MAX_ENTRIES) return false;
    wIndex = m_wEntries++;
    m_uFileSize += sizeof(SDataEntry);
    sprintf(m_pasEntries[wIndex].m_acName, pcName);
    m_pasEntries[wIndex].m_dwSize = 0u;
  }
  m_pasEntries[wIndex].m_uCompress = iCompress;
  m_pasEntries[wIndex].m_iCipher = iCipher;
  m_pasEntries[wIndex].m_wCrc = wCrc;

  m_pfFile = fopen(m_acFile, "rb+");
  if (m_pfFile == NULL) {
    g_cLog.Printf("PANIC ::PutData could not open file [%s]", m_acFile);
    return false;
  }
  // of the same size: write over the old one; else write the whole file again
  if (m_pasEntries[wIndex].m_dwSize == uLen) {
    fpos_t iPos = m_pasEntries[wIndex].m_iPos;
    fsetpos(m_pfFile, &iPos);
    if (fwrite(pbData, uLen, 1u, m_pfFile) == 0u) {
      if (pbData) delete[] pbData;
      fclose(m_pfFile);
      return false;
    }
  } else {
    m_uFileSize += uLen - m_pasEntries[wIndex].m_dwSize;
    m_pasEntries[wIndex].m_dwSize = uLen;
    BYTE* pbAll = new BYTE[m_uFileSize];
    unsigned int uPos = 0u;
    for (WORD i = 0u; i < m_wEntries; i++) {
      if (i != wIndex) {
        fpos_t iPos = m_pasEntries[i].m_iPos;
        fsetpos(m_pfFile, &iPos);
        fread(pbAll + uPos, m_pasEntries[i].m_dwSize, 1u, m_pfFile);
      } else
        memcpy(pbAll + uPos, pbData, uLen);
      m_pasEntries[i].m_iPos =
          uPos + m_wEntries * sizeof(SDataEntry) + DATA_HEADER_SIZE;
      uPos += m_pasEntries[i].m_dwSize;
    }
    fclose(m_pfFile);
    m_pfFile = fopen(m_acFile, "wb+");
    if (m_pfFile == NULL) {
      if (pbAll) delete[] pbAll;
      if (pbData) delete[] pbData;
      return false;
    }
    WriteDirectory();
    fwrite(pbAll, 1u,
           m_uFileSize - m_wEntries * sizeof(SDataEntry) - DATA_HEADER_SIZE,
           m_pfFile);
    if (pbAll) delete[] pbAll;
  }
  fclose(m_pfFile);
  if (pbData) delete[] pbData;
  ReadIn(m_acFile, false);
  return true;
}

// FUNCTION: AOA_2_8_0 0x56B070
void CDataHandler::WriteDirectory() {
  unsigned int uSize = m_wEntries * sizeof(SDataEntry);
  BYTE* pbOut = new BYTE[uSize + 2u * sizeof(WORD)];
  BYTE abKey[DATA_KEY_SIZE];
  memcpy(abKey, m_pcCipher->m_abState, sizeof(abKey));
  m_pcCipher->Encrypt(abKey, sizeof(abKey));
  fwrite(abKey, 1u, sizeof(abKey), m_pfFile);
  memcpy(pbOut, &m_wEntries, sizeof(WORD));
  memcpy(pbOut + sizeof(WORD), &s_wVersion, sizeof(WORD));
  m_pcCipher->Encrypt(pbOut, 2u * sizeof(WORD), NULL);
  fwrite(pbOut, 2u * sizeof(WORD), 1u, m_pfFile);
  for (int i = 0; i < m_wEntries; i++)
    memcpy(pbOut + i * sizeof(SDataEntry), &m_pasEntries[i],
           sizeof(SDataEntry));
  m_pcCipher->Encrypt(pbOut, uSize, NULL);
  fwrite(pbOut, uSize, 1u, m_pfFile);
  if (pbOut) delete[] pbOut;
}

// The start of the archive: the key, the number of entries and the version,
// then the entries. All but the key itself is encrypted with that key.
// FUNCTION: AOA_2_8_0 0x56B180
bool CDataHandler::ReadDirectory() {
  BYTE abBuf[DATA_KEY_SIZE];
  fread(abBuf, 1u, sizeof(abBuf), m_pfFile);
  if (!m_bKeepKey) {
    m_pcCipher->Decrypt(abBuf, sizeof(abBuf));
    m_pcCipher->Init(abBuf);
  }
  fread(abBuf, 2u * sizeof(WORD), 1u, m_pfFile);
  m_pcCipher->Decrypt(abBuf, 2u * sizeof(WORD), NULL);
  memcpy(&m_wEntries, abBuf, sizeof(WORD));
  memcpy(&m_wVersion, abBuf + sizeof(WORD), sizeof(WORD));
  if (m_wVersion != DATA_VERSION) {
    m_bOpen = false;
    m_iError = DATA_WRONG_VERSION;
    sprintf(m_acError, "Wrong archive version, want[v%X.%02X] read [v%X.%02X]",
            HIBYTE(DATA_VERSION), LOBYTE(DATA_VERSION), HIBYTE(m_wVersion),
            LOBYTE(m_wVersion));
    return false;
  }
  sprintf(m_acError, "archive version %X.%02X", HIBYTE(DATA_VERSION),
          LOBYTE(m_wVersion));

  unsigned int uSize = m_wEntries * sizeof(SDataEntry);
  BYTE* pbDir = new BYTE[uSize];
  fread(pbDir, uSize, 1u, m_pfFile);
  m_pcCipher->Decrypt(pbDir, uSize, NULL);
  SAFE_DELETE_ARRAY(m_pasEntries);
  m_pasEntries = new SDataEntry[m_wEntries + 1u];
  for (int i = 0; i < m_wEntries; i++)
    m_pasEntries[i] = ((SDataEntry*)pbDir)[i];
  if (pbDir) delete[] pbDir;
  return true;
}

// Opens an archive and reads its directory, or makes an empty one if bNew.
// FUNCTION: AOA_2_8_0 0x56B320
bool CDataHandler::ReadIn(const char* pcFile, bool bNew) {
  m_iError = 0;
  m_bOpen = true;
  m_bKeepKey = false;
  strcpy(m_acFile, pcFile);
  if (bNew) {
    m_wEntries = 0u;
    m_pfFile = fopen(m_acFile, "wb+");
    if (m_pfFile == NULL) {
      g_cLog.Printf("PANIC-- CDataHandler::ReadIn could not clobber [%s]",
                    pcFile);
      m_bOpen = false;
      return false;
    }
    m_pcCipher->Init(NULL);
    WriteDirectory();
    fclose(m_pfFile);
  } else {
    m_pfFile = fopen(m_acFile, "rb");
    if (m_pfFile == NULL) {
      m_bOpen = false;
      m_iError = DATA_FILE_NOT_FOUND;
      sprintf(m_acError, "File Not Found");
      return false;
    }
    if (!ReadDirectory()) {
      fclose(m_pfFile);
      return false;
    }
    fclose(m_pfFile);
  }
  m_uFileSize = m_wEntries * sizeof(SDataEntry) + DATA_HEADER_SIZE;
  for (WORD i = 0u; i < m_wEntries; i++)
    m_uFileSize += m_pasEntries[i].m_dwSize;
  return true;
}

// Reads, decrypts and unpacks an entry. The caller has to delete the result.
// FUNCTION: AOA_2_8_0 0x56B470
// ?GetEntry@CDataHandler@@QAEPADHPAI@Z
char* CDataHandler::GetEntry(int iIndex, unsigned int* puSize) {
  if (!m_bOpen) return NULL;
  if (iIndex >= m_wEntries) return NULL;
  unsigned int uLen = m_pasEntries[iIndex].m_dwSize;
  char* pcData = new char[uLen];
  m_pfFile = fopen(m_acFile, "rb");
  fpos_t iPos = m_pasEntries[iIndex].m_iPos;
  fsetpos(m_pfFile, &iPos);
  fread(pcData, uLen, 1u, m_pfFile);
  fclose(m_pfFile);
  switch (m_pasEntries[iIndex].m_iCipher) {
    case DATA_CIPHER_BUILT_IN:
      m_pcCipher->Decrypt((BYTE*)pcData, uLen);
      break;
    case DATA_CIPHER_FILE_KEY:
      m_pcCipher->Decrypt((BYTE*)pcData, uLen, NULL);
      break;
  }
  char* pcOut = pcData;
  if (m_pasEntries[iIndex].m_uCompress <= DATA_COMPRESS_SMALL)
    pcOut = m_pcCompress->Expand(pcData, &uLen);
  if (puSize) *puSize = uLen;
  return pcOut;
}

// FUNCTION: AOA_2_8_0 0x56B590
// ?GetEntry@CDataHandler@@QAEPADPBDPAI@Z
char* CDataHandler::GetEntry(const char* pcName, unsigned int* puSize) {
  if (puSize) *puSize = 0u;
  if (m_bOpen) {
    WORD wIndex = Find(CStr(pcName));
    if (wIndex != DATA_NO_ENTRY) return GetEntry((int)wIndex, puSize);
  }
  return NULL;
}

// FUNCTION: AOA_2_8_0 0x56B650
// ?GetEntry@CDataHandler@@QAEPADAAVCStr@@PAI@Z
char* CDataHandler::GetEntry(CStr& rcName, unsigned int* puSize) {
  if (m_bOpen) {
    WORD wIndex = Find(rcName);
    if (wIndex != DATA_NO_ENTRY) {
      rcName.Set(m_pasEntries[wIndex].m_acName);
      return GetEntry((int)wIndex, puSize);
    }
  }
  return NULL;
}

// Works out the checksum of an entry anew and stores it in the archive.
// FUNCTION: AOA_2_8_0 0x56B6B0
WORD CDataHandler::UpdateCrc(const char* pcName) {
  WORD wIndex = Find(CStr(pcName));
  if (wIndex != DATA_NO_ENTRY) {
    unsigned int uLen = m_pasEntries[wIndex].m_dwSize;
    char* pcData = new char[uLen];
    m_pfFile = fopen(m_acFile, "rb");
    fpos_t iPos = m_pasEntries[wIndex].m_iPos;
    fsetpos(m_pfFile, &iPos);
    fread(pcData, uLen, 1u, m_pfFile);
    fclose(m_pfFile);
    switch (m_pasEntries[wIndex].m_iCipher) {
      case DATA_CIPHER_BUILT_IN:
        m_pcCipher->Decrypt((BYTE*)pcData, uLen);
        break;
      case DATA_CIPHER_FILE_KEY:
        m_pcCipher->Decrypt((BYTE*)pcData, uLen, NULL);
        break;
    }
    if (m_pasEntries[wIndex].m_uCompress <= DATA_COMPRESS_SMALL)
      pcData = m_pcCompress->Expand(pcData, &uLen);
    m_pasEntries[wIndex].m_wCrc = CalcCrc16((const BYTE*)pcData, uLen, 0u);
    m_pfFile = fopen(m_acFile, "rb+");
    if (m_pfFile) {
      WriteDirectory();
      fclose(m_pfFile);
    }
    if (pcData) delete[] pcData;
    return m_pasEntries[wIndex].m_wCrc;
  }
  return 0u;
}

// FUNCTION: AOA_2_8_0 0x56B880
WORD CDataHandler::GetEntryCrc(const char* pcName) {
  WORD wIndex = Find(CStr(pcName));
  if (wIndex != DATA_NO_ENTRY) return m_pasEntries[wIndex].m_wCrc;
  return 0u;
}

// The size of the plain data. The directory has only the packed size, so the
// entry is read and unpacked for it.
// FUNCTION: AOA_2_8_0 0x56B940
bool CDataHandler::GetEntrySize(const char* pcName, unsigned int* puSize) {
  if (puSize) *puSize = 0u;
  if (!m_bOpen || m_wEntries == 0u) return false;
  WORD wIndex = Find(CStr(pcName));
  if (wIndex == DATA_NO_ENTRY) return false;
  if (puSize) {
    *puSize = m_pasEntries[wIndex].m_dwSize;
    char* pcData = new char[*puSize];
    m_pfFile = fopen(m_acFile, "rb");
    fpos_t iPos = m_pasEntries[wIndex].m_iPos;
    fsetpos(m_pfFile, &iPos);
    fread(pcData, *puSize, 1u, m_pfFile);
    fclose(m_pfFile);
    switch (m_pasEntries[wIndex].m_iCipher) {
      case DATA_CIPHER_BUILT_IN:
        m_pcCipher->Decrypt((BYTE*)pcData, *puSize);
        break;
      case DATA_CIPHER_FILE_KEY:
        m_pcCipher->Decrypt((BYTE*)pcData, *puSize, NULL);
        break;
    }
    if (m_pasEntries[wIndex].m_uCompress <= DATA_COMPRESS_SMALL)
      pcData = m_pcCompress->Expand(pcData, puSize);
    if (pcData) delete[] pcData;
  }
  return true;
}

// FUNCTION: AOA_2_8_0 0x56BAD0
WORD CDataHandler::Find(CStr& rcName) {
  if (!m_bOpen) return DATA_NO_ENTRY;
  if (m_wEntries == 0u) return DATA_NO_ENTRY;
  for (WORD i = 0u; i < m_wEntries; i++) {
    if (m_bWild) {
      if (rcName.CompareWild(m_pasEntries[i].m_acName, m_bCaseSensitive))
        return i;
    }
    if (rcName.Compare(m_pasEntries[i].m_acName, m_bCaseSensitive)) return i;
  }
  return DATA_NO_ENTRY;
}
