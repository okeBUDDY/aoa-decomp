// The utility library's archive of files (.gob, .odb): a key block, a header,
// the directory and the data, all of it enciphered and each entry compressed.
// The class name is from a log message.
#ifndef DATAHANDLER_HPP
#define DATAHANDLER_HPP

class CCompress;
class CCipher;

// How an entry is compressed: iCompress of CDataHandler::PutData
#define DATA_COMPRESS 0        // with the table of 64 KB
#define DATA_COMPRESS_SMALL 1  // with the table of 256 bytes, better for text
// and enciphered: iCipher
#define DATA_CIPHER_BUILT_IN 0  // with the key in the program
#define DATA_CIPHER_FILE_KEY 1  // with the file's own
// m_iError
#define DATA_FILE_NOT_FOUND 1
#define DATA_WRONG_VERSION 2

// An entry of a CDataHandler's directory, as it is in the file.
struct SDataEntry  // 0x118 bytes
{
  char m_acName[0xFE];       // +0x00
  WORD m_wCrc;               // +0xFE of the data as it was given
  __int64 m_iPos;            // +0x100 where the data is in the file (an fpos_t)
  DWORD m_dwSize;            // +0x108
  unsigned int m_uCompress;  // +0x10C DATA_COMPRESS..; more: not compressed
  int m_iCipher;             // +0x110 DATA_CIPHER_..
};

// An archive, opened by name. The file itself is open only during a call.
class CDataHandler  // 0x178 bytes
{
 public:
  CDataHandler(const char* pcFile = NULL, bool bNew = false);  // 0x56A980
  ~CDataHandler();                                             // 0x56AA60
  // Open the file and read its directory, or start a new one when bNew is set.
  bool ReadIn(const char* pcFile, bool bNew);  // 0x56B320
  // The entry called pcName as a new heap buffer (NULL if there is none).
  char* GetEntry(const char* pcName, unsigned int* puSize);  // 0x56B590
  // the same; rcName becomes the name as it is stored
  char* GetEntry(CStr& rcName, unsigned int* puSize);  // 0x56B650
  WORD GetEntryCrc(const char* pcName);                // 0x56B880
  // Entry iIndex as a new heap buffer (NULL past the end); its size goes to
  // *puSize.
  char* GetEntry(int iIndex, unsigned int* puSize);  // 0x56B470

  // The directory entry of entry iIndex; false past the end.
  bool GetEntryInfo(WORD wIndex,
                    struct SDataEntry* psEntry);  // 0x56AAD0
  // Add or replace an entry; the file is written anew when its size changes.
  bool PutData(const char* pcName, const void* pvData, int iCount,
               unsigned int uSize, int iCipher, int iCompress);  // 0x56AC00
  bool FindEntry(const char* pcName,
                 struct SDataEntry* psEntry);  // 0x56AB20
  // Work an entry's checksum out again and store it
  WORD UpdateCrc(const char* pcName);  // 0x56B6B0
  // whether there is an entry pcName; its size goes to *puSize, for which the
  // whole entry is read and expanded
  bool GetEntrySize(const char* pcName, unsigned int* puSize);  // 0x56B940
  // The entry's number, 0xFFFF if there is none
  WORD Find(CStr& rcName);  // 0x56BAD0
  void WriteDirectory();    // 0x56B070
  bool ReadDirectory();     // 0x56B180

  CCompress* m_pcCompress;  // +0x00
  CCipher* m_pcCipher;      // +0x04 the file's own key
  BYTE* m_pbUnusedByte;     // +0x08 1-byte allocation
  WORD m_wVersion;          // +0x0C
  bool m_bOpen;             // +0x0E
  bool m_bKeepKey;       // +0x0F leave the key alone when reading the directory
  int m_iError;          // +0x10 DATA_FILE_NOT_FOUND or DATA_WRONG_VERSION
  char m_acError[0x50];  // +0x14 what went wrong
  WORD m_wEntries;       // +0x64
  struct SDataEntry* m_pasEntries;  // +0x68
  unsigned int m_uFileSize;         // +0x6C
  char m_acFile[0x100];             // +0x70 the data file's name
  struct _iobuf* m_pfFile;          // +0x170 open only during a call
  bool m_bCaseSensitive;            // +0x174
  bool m_bWild;                     // +0x175 names may hold wild cards
  bool IsValid() const { return m_bOpen; }
  void SetCaseSensitive(bool b) { m_bCaseSensitive = b; }
};

#endif
