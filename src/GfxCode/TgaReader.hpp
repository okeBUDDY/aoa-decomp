// Reads uncompressed true-color Targa images (original:
// D:\dv\aoa\Src\GfxCode\TgaReader.cpp, 0x50E8C0-0x50ED22). m_bHdrOk, rszTgaBuf
// and IsValidHeader are the original's names, from its assert texts.
#ifndef TGAREADER_HPP
#define TGAREADER_HPP

#pragma pack(push, 1)
struct STgaHeader {
  unsigned char m_ucIdLength;      // +0x00
  unsigned char m_ucColorMapType;  // +0x01
  unsigned char m_ucImageType;     // +0x02 TGA_TRUECOLOR
  unsigned short m_usMapFirst;     // +0x03
  unsigned short m_usMapLength;    // +0x05
  unsigned char m_ucMapBits;       // +0x07
  unsigned short m_usOriginX;      // +0x08
  unsigned short m_usOriginY;      // +0x0A
  unsigned short m_usWidth;        // +0x0C
  unsigned short m_usHeight;       // +0x0E
  unsigned char m_ucBits;          // +0x10 per pixel
  unsigned char m_ucDescriptor;    // +0x11 TGA_TOP_DOWN ..
};
#pragma pack(pop)

#define TGA_TRUECOLOR 2  // m_ucImageType: uncompressed true color
// m_ucDescriptor
#define TGA_BOTTOM_UP 0    // the last row first
#define TGA_TOP_DOWN 0x20  // the first row first
#define TGA_ALPHA_BITS 8   // the last row first, 8 bits of alpha
// the last row first, each from the right (the format says 0x10)
#define TGA_MIRRORED 1
// a picture's bits per pixel
#define TGA_HIGH_COLOR_BITS 16
#define TGA_TRUE_COLOR_BITS 24
#define TGA_ALPHA_COLOR_BITS 32

#if AOA_VERSION < AOA_2_9_2  // the sizes there are not all known yet
typedef char STgaHeaderSizeCheck[sizeof(STgaHeader) == 0x12u ? 1 : -1];
#endif

class CTgaInfo {
 public:
  CTgaInfo();    // 0x50E8C0
  ~CTgaInfo();   // 0x448020 (empty, folded)
  void Reset();  // 0x50E8E0
  // copies the pixels to pcDest with the top row first
  void CopyPixels(char* pcDest, const char* pcPixels);  // 0x50E900
  // reads the image at pcFile into rszTgaBuf, which is allocated when NULL;
  // returns its size in bytes
  int Load(char*& rszTgaBuf, const char* pcFile);  // 0x50EC00
  bool IsValidHeader() const { return m_bHdrOk; }
  int GetWidth() const { return m_iWidth; }
  int GetHeight() const { return m_iHeight; }
  int GetBits() const { return m_iBits; }

  // returns the header's size, or 0 when the image type isn't supported
#if AOA_VERSION >= AOA_2_9_2
  int ReadHeader(const char* pcFile);  // 2.9.2: 0x550C30
#else
  int ReadHeader(const char* pcFile) {
    m_bHdrOk = false;
    STgaHeader sHdr = *(const STgaHeader*)pcFile;
    m_iType = sHdr.m_ucImageType;
    if (sHdr.m_ucImageType != TGA_TRUECOLOR) return 0;
    m_iBits = sHdr.m_ucBits;
    m_iDescriptor = sHdr.m_ucDescriptor;
    m_iWidth = sHdr.m_usWidth;
    m_iHeight = sHdr.m_usHeight;
    m_iBytes = m_iBits >> 3;
    m_iPitch = m_iWidth * m_iBytes;
    m_iSize = m_iPitch * m_iHeight;
    m_bHdrOk = true;
    return sizeof(STgaHeader);
  }
#endif

  int m_iWidth;       // +0x00
  int m_iHeight;      // +0x04
  int m_iBits;        // +0x08 per pixel
  int m_iBytes;       // +0x0C per pixel
  int m_iPitch;       // +0x10
  int m_iSize;        // +0x14
  int m_iType;        // +0x18
  int m_iDescriptor;  // +0x1C
  bool m_bHdrOk;      // +0x20
};

#if AOA_VERSION < AOA_2_9_2  // the sizes there are not all known yet
typedef char CTgaInfoSizeCheck[sizeof(CTgaInfo) == 0x24u ? 1 : -1];
#endif

#endif
