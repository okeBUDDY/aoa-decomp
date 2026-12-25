// A file on disk, with a stream to hold all of its contents (UtilCode; real
// class name unknown).
#ifndef DATAFILE_HPP
#define DATAFILE_HPP

#include "DataStream.hpp"
#include "VarArray.hpp"

// how a CDataFile is opened
enum EFileMode
{
    FILE_READ   = 1,
    FILE_WRITE  = 2,
    FILE_BINARY = 4,
    FILE_LOAD   = 8     // the constructor reads the whole file
};

class CDataFile
{
public:
    CDataFile();                                    // 0x56a280
    CDataFile(const char* pcPath, int iMode);       // 0x56a350 and loads it
    ~CDataFile();                                   // 0x56a4a0
    int  Open(const char* pcPath, int iMode);       // 0x56a7e0 (mode 5 = read whole file), 2 when it was read
    int  Load(const char* pcPath, int iMode);       // 0x56a5d0 2 when the file was read (placeholder name)
    // close the file and forget what was read (placeholder name)
    void Reset()
    {
        Close();
        m_cData.Free();
        m_cPath.Empty();
    }
    void Rewind() { fseek(m_pFile, 0, SEEK_SET); }
    void Close();                                   // 0x56a8e0 (placeholder name)
    bool IsLoaded() const { return m_bLoaded; }
    unsigned int GetSize() const { return m_uSize; }
    bool IsBinary() const { return (m_iMode & FILE_BINARY) != 0; }
    void Write(const char* pcData, int iSize);      // 0x56a890 (placeholder name)
    const char* GetText() { return m_cData.GetBuffer(); }
    WORD GetCrc();                                  // 0x56a900 (placeholder name)

    bool                m_bLoaded;                  // +0x00
    DWORD               m_dwError;                  // +0x04 4: could not be opened, 0x10: not all written
    unsigned int        m_uSize;                    // +0x08 bytes read
    FILE*               m_pFile;                    // +0x0c
    CDataStream         m_cData;                    // +0x10 file contents (0x38 bytes)
    CStr                m_cPath;                    // +0x48
    int                 m_iMode;                    // +0x54 EFileMode
    CStr                m_cLine;                    // +0x58 only built here (placeholder name)
};

#endif
