// Packet compressor used by the client comm code. Class and member names are placeholders.
#ifndef COMPRESS_HPP
#define COMPRESS_HPP

typedef unsigned char  BYTE;
typedef unsigned short WORD;

// Trailer byte appended to a compressed buffer:
//   low nibble = number of passes, high nibble = ratio,
//   COMP_HAS_CRC: a 16-bit CRC precedes the trailer byte.
#define COMP_FLAG    0x04
#define COMP_HAS_CRC 0x08
#define COMP_STORED  0x10   // ratio 1, no passes: data stored as is

WORD CalcCrc16(const BYTE* pbData, unsigned int uLen, WORD wInit);   // 0x56d850

class CCompress
{
public:
    CCompress();
    ~CCompress();

    BYTE* Compress(BYTE* pbSrc, unsigned int* puLen, bool bFlag, bool bCrc, bool bMultiPass);
    void  CompressInPlace(BYTE* pbBuf, unsigned int* puLen, bool bFlag, bool bCrc, bool bMultiPass);
    void  Decompress(BYTE* pbBuf, unsigned int* puLen, unsigned int uMax);   // 0x56cd30
    char* Expand(char* pcBuf, unsigned int* puLen);   // 0x56cc00 a new buffer; frees pcBuf (placeholder name)
    BYTE* Pass(BYTE* pbSrc, unsigned int* puLen, bool bFlag, int iUnk);   // 0x56cea0

    BYTE*        m_pbUnk00;     // +0x00 1-byte allocation
    unsigned int m_uUnk04;      // +0x04
    BYTE*        m_pbWork;      // +0x08 64 KB work buffer
    BYTE         m_bPasses;     // +0x0c
    BYTE         m_bRatio;      // +0x0d
    WORD         m_wCrc;        // +0x0e
    BYTE         m_bUnk10;      // +0x10
    bool         m_bCrc;        // +0x11
};

#endif
