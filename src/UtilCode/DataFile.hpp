// File loaded whole into memory (UtilCode; real class name unknown).
// ctor 0x56a280, dtor 0x56a4a0, Open 0x56a7e0. Size 0x64.
#ifndef DATAFILE_HPP
#define DATAFILE_HPP

#include "DataStream.hpp"
#include "VarArray.hpp"

class CDataFile
{
public:
    CDataFile();                                    // 0x56a280
    ~CDataFile();                                   // 0x56a4a0
    void Open(const char* pcPath, int iMode);       // 0x56a7e0 (mode 5 = read whole file)
    int  Load(const char* pcPath, int iMode);       // 0x56a5d0 2 when the file was read (placeholder name)
    void Close();                                   // 0x56a8e0 (placeholder name)
    WORD GetCrc();                                  // 0x56a900 (placeholder name)

    bool                m_bLoaded;                  // +0x00
    DWORD               m_dwUnk04;                  // +0x04
    unsigned int        m_uSize;                    // +0x08 bytes read
    DWORD               m_dwUnk0c;                  // +0x0c
    CDataStream         m_cData;                    // +0x10 file contents (0x38 bytes)
    DWORD               m_adwUnrecovered[7];        // +0x48
};

#endif
