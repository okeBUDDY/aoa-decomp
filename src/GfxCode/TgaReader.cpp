// Reads uncompressed true-color Targa images (original:
// D:\dv\aoa\Src\GfxCode\TgaReader.cpp).
#include "TgaReader.hpp"
#include "AoAAssert.hpp"
#include "GfxObj.hpp"
#include "Str.hpp"
#include "WinTypes.hpp"
#line 14 "D:\\dv\\aoa\\Src\\GfxCode\\TgaReader.cpp"

#define TRUE_COLOR_BYTES 3

// FUNCTION: AOA_2_8_0 0x50E8C0
// ??0CTgaInfo@@QAE@XZ
CTgaInfo::CTgaInfo() { Reset(); }

// 0x448020 (empty, folded)
CTgaInfo::~CTgaInfo() {}

// FUNCTION: AOA_2_8_0 0x50E8E0
// ?Reset@CTgaInfo@@QAEXXZ
void CTgaInfo::Reset() {
  m_iWidth = 0;
  m_iHeight = 0;
  m_iBits = 0;
  m_iBytes = 0;
  m_iPitch = 0;
  m_iSize = 0;
  m_iType = 0;
  m_iDescriptor = 0;
  m_bHdrOk = false;
}

#if AOA_VERSION >= AOA_2_9_2
// FUNCTION: AOA_2_9_2 0x550C30
// ?ReadHeader@CTgaInfo@@QAEHPBD@Z
int CTgaInfo::ReadHeader(const char* pcFile) {
  m_bHdrOk = false;
  STgaHeader sHdr = *(const STgaHeader*)pcFile;
  m_iType = sHdr.m_ucImageType;
  if (sHdr.m_ucImageType != TGA_TRUECOLOR) return 0;
  m_iDescriptor = sHdr.m_ucDescriptor;
  m_iBits = sHdr.m_ucBits;
  m_iWidth = sHdr.m_usWidth;
  m_iHeight = sHdr.m_usHeight;
  m_iBytes = m_iBits >> 3;
  m_iPitch = m_iWidth * m_iBytes;
  m_iSize = m_iPitch * m_iHeight;
  m_bHdrOk = true;
  return sizeof(STgaHeader);
}
#endif

// FUNCTION: AOA_2_8_0 0x50E900
// ?CopyPixels@CTgaInfo@@QAEXPADPBD@Z
void CTgaInfo::CopyPixels(char* pcDest, const char* pcPixels) {
  AOA_ASSERT(m_bHdrOk == true);
  switch (m_iDescriptor) {
    case TGA_TOP_DOWN:
      memcpy(pcDest, pcPixels, m_iSize);
      break;
    case TGA_BOTTOM_UP: {
      const char* pcRow = pcPixels + (m_iSize - m_iPitch);
      for (int y = 0; y < m_iHeight; y++) {
        memcpy(pcDest + m_iPitch * y, pcRow, m_iPitch);
        pcRow -= m_iPitch;
      }
    } break;
    case TGA_ALPHA_BITS: {
      const char* pcRow = pcPixels + (m_iSize - m_iPitch);
      for (int y = 0; y < m_iHeight; y++) {
        memcpy(pcDest + m_iPitch * y, pcRow, m_iPitch);
        pcRow -= m_iPitch;
      }
    } break;
    case TGA_MIRRORED:
      // the rows are mirrored too
      if (m_iBits == TGA_HIGH_COLOR_BITS) {
        const char* pcRow = pcPixels + (m_iSize - m_iPitch);
        for (int y = 0; y < m_iHeight; y++) {
          for (int x = 0; x < m_iWidth; x++)
            ((unsigned short*)(pcDest + m_iPitch * y))[x] =
                ((unsigned short*)pcRow)[m_iWidth - x - 1];
          pcRow -= m_iPitch;
        }
      } else if (m_iBits == TGA_TRUE_COLOR_BITS) {
        const char* pcRow = pcPixels + (m_iSize - m_iPitch);
        for (int y = 0; y < m_iHeight; y++) {
          for (int x = 0; x < m_iWidth; x++) {
            const char* pcFrom = pcRow + (m_iWidth - x - 1) * TRUE_COLOR_BYTES;
            char* pcTo = pcDest + m_iPitch * y + x * TRUE_COLOR_BYTES;
            pcTo[0] = pcFrom[0];
            pcTo[1] = pcFrom[1];
            pcTo[2] = pcFrom[2];
          }
          pcRow -= m_iPitch;
        }
      } else if (m_iBits == TGA_ALPHA_COLOR_BITS) {
        const char* pcRow = pcPixels + (m_iSize - m_iPitch);
        for (int y = 0; y < m_iHeight; y++) {
          for (int x = 0; x < m_iWidth; x++)
            ((unsigned long*)(pcDest + m_iPitch * y))[x] =
                ((unsigned long*)pcRow)[m_iWidth - x - 1];
          pcRow -= m_iPitch;
        }
      } else {
#line 139
        AOA_ASSERT(false);
      }
      break;
    case TGA_TOP_DOWN | TGA_MIRRORED:
#line 144
      AOA_ASSERT(0);
      // no break: 2.9.2's jump table shows that it goes on to the message
    default:
      g_cLog.Printf("Tga Descriptor [0x%.2x]", m_iDescriptor);
      AOA_ASSERT(0);
  }
}

// FUNCTION: AOA_2_8_0 0x50EC00
// ?Load@CTgaInfo@@QAEHAAPADPBD@Z
int CTgaInfo::Load(char*& rszTgaBuf, const char* pcFile) {
  const char* pcPixels = pcFile + ReadHeader(pcFile);
#line 161
  AOA_ASSERT(m_bHdrOk == true);
  if (!rszTgaBuf) rszTgaBuf = new char[m_iSize];
#line 168
  AOA_ASSERT(rszTgaBuf);
  CopyPixels(rszTgaBuf, pcPixels);
  return m_iSize;
}

// GUESS: not in the exe, the linker dropped it. Known from: "Texture" and
// "pcMat" of an assert stand behind this file's texts. Made up: the rest.
void CheckTextureMat(CGfxObj* pcObj) {
  CGfxMat* pcMat = pcObj->FindMat("Texture");
  AOA_ASSERT(pcMat);
}

// emitted here from headers
// FUNCTION: AOA_2_8_0 0x448020
// ??1CTgaInfo@@QAE@XZ

#if AOA_VERSION >= AOA_2_9_2
// here and not in the header, where one more name turns functions of other
// files
typedef char STgaHeaderSizeCheck[sizeof(STgaHeader) == 0x12u ? 1 : -1];
typedef char CTgaInfoSizeCheck[sizeof(CTgaInfo) == 0x24u ? 1 : -1];
#endif
