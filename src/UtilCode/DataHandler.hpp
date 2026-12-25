// The utility library's archive of files (.gob, .odb): a key block, a header, the
// directory and the data, all of it enciphered and each entry compressed.
// The original calls the class CDataHandler (its log messages name it).
#ifndef DATAHANDLER_HPP
#define DATAHANDLER_HPP

class CCompress;
class CCipher;

// An entry of a CDataHdlr's directory, as it is in the file.
struct SDataEntry                    // 0x118 bytes
{
    char    m_acName[0xfe];          // +0x00
    WORD    m_wCrc;                  // +0xfe of the data as it was given
    __int64 m_iPos;                  // +0x100 where the data is in the file (an fpos_t)
    DWORD   m_dwSize;                // +0x108
    unsigned int m_uCompress;        // +0x10c 0 or 1: compressed (1 for text)
    int     m_iCipher;               // +0x110 0: with the built-in key, 1: with the file's own
};

// UtilCode store the records are serialized in.
class CDataHdlr                      // 0x178 bytes
{
public:
    CDataHdlr(const char* pcFile = NULL, bool bNew = false);           // 0x56a980
    ~CDataHdlr();                                       // 0x56aa60
    // Open the file and read its directory, or start a new one when bNew is set.
    bool Create(const char* pcFile, bool bNew);         // 0x56b320
    // The entry called pcName as a new heap buffer (NULL if there is none).
    char* GetEntry(const char* pcName, unsigned int* puSize);   // 0x56b590
    // the same; rcName becomes the name as it is stored (placeholder name)
    char* GetEntry(CStr& rcName, unsigned int* puSize); // 0x56b650
    WORD  GetEntryCrc(const char* pcName);              // 0x56b880 (placeholder name)
    // Entry iIndex as a new heap buffer (NULL past the end); its size goes to *puSize.
    char* GetEntry(int iIndex, unsigned int* puSize);    // 0x56b470

    // The directory entry of entry iIndex; false past the end.
    bool  GetEntryInfo(WORD usIndex, struct SDataEntry* psEntry);   // 0x56aad0 (placeholder name)
    // Add or replace an entry; the file is written anew when its size changes.
    bool  WriteRecord(const char* pcName, const void* pvData, int iCount, unsigned int uSize,
                      int iCipher, int iCompress);      // 0x56ac00 (PutData in its log message)
    bool  FindEntry(const char* pcName, struct SDataEntry* psEntry);     // 0x56ab20 (placeholder name)
    // Work an entry's checksum out again and store it (placeholder name)
    WORD  UpdateCrc(const char* pcName);            // 0x56b6b0
    bool  Commit(const char* pcName, int iArg);     // 0x56b940 (placeholder name)
    // whether there is an entry pcName; its size goes to *puSize (the same function, placeholder name)
    bool  GetEntrySize(const char* pcName, unsigned int* puSize);   // 0x56b940
    // The entry's number, 0xffff if there is none (placeholder names from here on)
    WORD  Find(CStr& rcName);                       // 0x56bad0
    void  WriteDirectory();                         // 0x56b070
    bool  ReadDirectory();                          // 0x56b180

    CCompress* m_pcCompress;         // +0x00
    CCipher*   m_pcCipher;           // +0x04 the file's own key
    BYTE* m_pbUnk08;                 // +0x08 1-byte allocation
    WORD  m_wVersion;                // +0x0c
    bool  m_bOpen;                   // +0x0e
    bool  m_bKeepKey;                // +0x0f leave the key alone when reading the directory
    int   m_iError;                  // +0x10 1: file not found, 2: wrong version
    char  m_acError[0x50];           // +0x14 what went wrong (placeholder name)
    WORD  m_usEntries;               // +0x64
    struct SDataEntry* m_pasEntries; // +0x68
    unsigned int m_uFileSize;        // +0x6c
    char  m_acFile[0x100];           // +0x70 the data file's name
    struct _iobuf* m_pFile;          // +0x170 open only during a call
    bool  m_bCaseSensitive;          // +0x174
    bool  m_bWild;                   // +0x175 names may hold wild cards
    bool  IsValid() const { return m_bOpen; }
    void  SetCaseSensitive(bool b) { m_bCaseSensitive = b; }
};

#endif
