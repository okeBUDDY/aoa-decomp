// Packet compressor used by the client comm code. Class and member names are
// placeholders.
#ifndef COMPRESS_HPP
#define COMPRESS_HPP

typedef unsigned char BYTE;
typedef unsigned short WORD;

// Trailer byte appended to a compressed buffer:
//   low nibble = number of passes, high nibble = ratio,
//   COMP_SMALL: made with the table of 256 bytes, not that of 64 KB,
//   COMP_HAS_CRC: a 16-bit CRC precedes the trailer byte.
#define COMP_SMALL 0x04
#define COMP_HAS_CRC 0x08
#define COMP_STORED 0x10  // ratio 1, no passes: data stored as is

struct SCompTrailer {
  BYTE uPasses : 2;
  bool bSmall : 1;
  bool bCrc : 1;
  BYTE uRatio : 4;
};

WORD CalcCrc16(const BYTE* pbData, unsigned int uLen, WORD wInit);  // 0x56D850

class CCompress {
 public:
  CCompress();
  ~CCompress();

  BYTE* Compress(BYTE* pbSrc, unsigned int* puLen, bool bSmall, bool bCrc,
                 bool bMultiPass);
  void CompressInPlace(BYTE* pbBuf, unsigned int* puLen, bool bSmall, bool bCrc,
                       bool bMultiPass);
  void Decompress(BYTE* pbBuf, unsigned int* puLen,
                  unsigned int uMax);  // 0x56CD30
  char* Expand(char* pcBuf,
               unsigned int* puLen);  // 0x56CC00 a new buffer; frees pcBuf
                                      // (placeholder name)
  BYTE* Pass(BYTE* pbSrc, unsigned int* puLen, bool bSmall,
             bool bFree);  // 0x56CEA0
  BYTE* DoDecompress(BYTE* pbSrc, unsigned int* puLen, bool bSmall, BYTE bRatio,
                     bool bFree);  // 0x56D030

  BYTE* m_pbUnk00;  // +0x00 1-byte allocation
  WORD m_wHash;     // +0x04 where the next byte is predicted
  BYTE* m_pbWork;   // +0x08 64 KB work buffer
  BYTE m_bPasses;   // +0x0C
  BYTE m_bRatio;    // +0x0D
  WORD m_wCrc;      // +0x0E
  bool m_bSmall;    // +0x10 COMP_SMALL of the buffer
  bool m_bCrc;      // +0x11
};

#endif
