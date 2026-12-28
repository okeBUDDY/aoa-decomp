// A file on disk, with a stream to hold all of its contents (UtilCode; real
// class name unknown).
#ifndef DATAFILE_HPP
#define DATAFILE_HPP

#include "DataStream.hpp"
#include "VarArray.hpp"

// how a CDataFile is opened
enum EFileMode {
  FILE_READ = 1,
  FILE_WRITE = 2,
  FILE_BINARY = 4,
  FILE_LOAD = 8  // the constructor reads the whole file
};

// what Open and Load return and m_dwError holds
#define DATAFILE_OK 2
#define DATAFILE_NOT_OPENED 4
#define DATAFILE_NOT_WRITTEN 0x10  // not all of it (m_dwError only)

// bytes read at a time for the checksum of a file
#define CRC_BLOCK_SIZE 256000u
#if AOA_VERSION >= AOA_2_8_2
WORD CalcFileCrc16(FILE* pfFile);  // 0x56E9F0, of the whole file
#endif

class CDataFile {
 public:
  CDataFile();                               // 0x56A280
  CDataFile(const char* pcPath, int iMode);  // 0x56A350 and loads it
  ~CDataFile();                              // 0x56A4A0
  int Load(
      const char* pcPath,
      int iMode);  // 0x56A7E0 opens the file and reads all of it, DATAFILE_..
  int Open(const char* pcPath,
           int iMode);  // 0x56A5D0 DATAFILE_..
  // close the file and forget what was read
  void Reset() {
    Close();
    m_cData.Free();
    m_cPath.Empty();
  }
  void Rewind() { fseek(m_pfFile, 0, SEEK_SET); }
  void Close();  // 0x56A8E0
  bool IsLoaded() const { return m_bLoaded; }
  unsigned int GetSize() const { return m_uSize; }
  bool IsBinary() const { return (m_iMode & FILE_BINARY) != 0; }
  void Write(const char* pcData, int iSize);  // 0x56A890
  const char* GetText() { return m_cData.GetBuffer(); }
#if AOA_VERSION >= AOA_2_8_2
  FILE* GetFile() { return m_pfFile; }
#else
  WORD GetCrc();  // 0x56A900
#endif

  bool m_bLoaded;        // +0x00
  DWORD m_dwError;       // +0x04 DATAFILE_..
  unsigned int m_uSize;  // +0x08 bytes read
  FILE* m_pfFile;        // +0x0C
  CDataStream m_cData;   // +0x10 file contents (0x38 bytes)
  CStr m_cPath;          // +0x48
  int m_iMode;           // +0x54 EFileMode
  CStr m_cLine;          // +0x58 only built here
};

#endif
