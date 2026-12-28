#line 2 "D:\\dv\\aoa\\src\\GfxCode\\ImgFx.cpp"
// Draws a picture with 4 bits of alpha on a 16 bit surface (original:
// D:\dv\aoa\src\GfxCode\ImgFx.cpp). Nothing uses it, and the linker dropped all
// of it from 2.8.0 on. Build 2.7.1 has it at 0x58EC10 to 0x58F8A5, and names
// the file and m_bIsFormatted, m_szImageBuf and m_pcTargetSurface in its
// asserts. The two functions for 565 and 555 are one here.
// Not linked for 2.8.0 and 2.8.2: it would bring two functions of USER32.dll
// more than the import tables there count.
#include "AoAAssert.hpp"
#include "DxSurface.hpp"
#include "Str.hpp"
#include "TgaReader.hpp"
#include "WinTypes.hpp"

#define IMAGE_PIXEL_BYTES 4
#define IMAGE_SURFACE_BITS 16
#define IMAGE_BITCOUNTS_555 0x555u
#define ALPHA_TOP_BITS_SHIFT 28  // the upper four bits of the alpha
#define FULL_ALPHA 15u
#define ALPHA_LIFT 7u  // added to the alpha of a pixel's own color
#define BLUE_MASK 0x1Fu
#define GREEN_MASK_565 0x7E0u
#define RED_MASK_565 0xF800u
#define GREEN_MASK_555 0x3E0u
#define RED_MASK_555 0x7C00u
// from a color in 32 bits to its place in 16 bits
#define RED_SHIFT_565 8
#define GREEN_SHIFT_565 5
#define RED_SHIFT_555 9
#define GREEN_SHIFT_555 6
#define BLUE_SHIFT_16_BIT 3
// how far SpreadColor moves the red and the green
#define SPREAD_RED_SHIFT 8
#define SPREAD_GREEN_SHIFT 4
#define ALPHA_BITS 4  // the lowest bits of a pixel, under its colors
#define SECOND_PIXEL_SHIFT 16
// half a step in each part of a spread color
#define SPREAD_ROUND_565 0x4010080u
#define SPREAD_ROUND_555 0x2010080u

class CImgFx {
 public:
  CImgFx();                                  // 2.7.1: 0x58EC10
  ~CImgFx();                                 // 2.7.1: 0x58EC80
  void SetTarget(CDxSurface* pcSurface);     // 2.7.1: 0x58ECB0
  void MoveTo(int iX, int iY);               // 2.7.1: 0x58ED20
  void Load(const char* pcTgaFile);          // 2.7.1: 0x58EDE0
  void SetSize(int iWidth, int iHeight);     // 2.7.1: 0x58EEA0
  void MakeBuffer(int iWidth, int iHeight);  // 2.7.1: 0x58EF40
  void Format();                             // 2.7.1: 0x58EFB0
  void FormatPixels();                       // 2.7.1: 0x58F070
  void Draw();                               // 2.7.1: 0x58F3B0
  // 2.7.1: 0x58F490 and 0x58F6E0
  void Blend(DWORD dwRedMask, DWORD dwGreenMask);

 private:
  int m_iWidth;                   // +0x00
  int m_iHeight;                  // +0x04
  int m_iPitch;                   // +0x08 bytes per row of the buffer
  int m_iSurfaceBits;             // +0x0C
  int m_iPixelBytes;              // +0x10
  DWORD m_dwBitCounts;            // +0x14 of the surface, BITCOUNTS_565 ..
  int m_iBufSize;                 // +0x18
  bool m_bUnused;                 // +0x1C
  RECT m_rcPlace;                 // +0x20 on the surface
  int m_iX;                       // +0x30
  int m_iY;                       // +0x34
  int m_iFirstByte;               // +0x38 of m_rcPlace in the surface
  int m_iRowSkip;                 // +0x3C from a row's end to the next one
  CDxSurface* m_pcTargetSurface;  // +0x40
  char* m_szImageBuf;             // +0x44
  bool m_bIsFormatted;            // +0x48
};

// The parts of a 16 bit color far enough from each other to be multiplied by an
// alpha of 4 bits
static inline DWORD SpreadColor(DWORD dwColor, DWORD dwRedMask,
                                DWORD dwGreenMask) {
  return (dwColor & dwRedMask) << SPREAD_RED_SHIFT |
         (dwColor & dwGreenMask) << SPREAD_GREEN_SHIFT | dwColor & BLUE_MASK;
}

static inline DWORD PackColor(DWORD dwSpread, DWORD dwRedMask,
                              DWORD dwGreenMask) {
  return dwSpread >> SPREAD_RED_SHIFT & dwRedMask |
         dwSpread >> SPREAD_GREEN_SHIFT & dwGreenMask | dwSpread & BLUE_MASK;
}

CImgFx::CImgFx() {
  m_iWidth = 0;
  m_iHeight = 0;
  m_iPitch = 0;
  m_iSurfaceBits = 0;
  m_iPixelBytes = IMAGE_PIXEL_BYTES;
  m_dwBitCounts = 0u;
  m_iBufSize = 0;
  m_bUnused = false;
  SetRectEmpty(&m_rcPlace);
  m_iX = 0;
  m_iY = 0;
  m_iFirstByte = 0;
  m_iRowSkip = 0;
  m_pcTargetSurface = NULL;
  m_szImageBuf = NULL;
  m_bIsFormatted = false;
}

CImgFx::~CImgFx() {
  if (m_szImageBuf) delete m_szImageBuf;
  m_szImageBuf = NULL;
}

void CImgFx::SetTarget(CDxSurface* pcSurface) {
  m_pcTargetSurface = pcSurface;
  m_dwBitCounts = pcSurface->GetBitCounts();
  MoveTo(m_iX, m_iY);
  if (!m_bIsFormatted && m_szImageBuf) Format();
}

void CImgFx::MoveTo(int iX, int iY) {
  m_iX = iX;
  m_iY = iY;
  OffsetRect(&m_rcPlace, iX - m_rcPlace.left, iY - m_rcPlace.top);
  if (m_pcTargetSurface) {
    int iPitch = m_pcTargetSurface->GetSurface(-1).sDDSD.lPitch;
    m_iFirstByte = iPitch * iY + m_pcTargetSurface->m_uBytesPerPixel * iX;
    m_iRowSkip = iPitch - m_pcTargetSurface->m_uBytesPerPixel * m_iWidth;
  }
}

void CImgFx::Load(const char* pcTgaFile) {
  CTgaInfo cTga;
  int iHeader = cTga.ReadHeader(pcTgaFile);
  MakeBuffer(cTga.GetWidth(), cTga.GetHeight());
  cTga.CopyPixels(m_szImageBuf, pcTgaFile + iHeader);
}

void CImgFx::SetSize(int iWidth, int iHeight) {
  if (m_szImageBuf) delete m_szImageBuf;
  m_szImageBuf = NULL;
  m_iWidth = iWidth;
  m_iHeight = iHeight;
  m_rcPlace.right = m_rcPlace.left + iWidth - 1;
  m_rcPlace.bottom = m_rcPlace.top + iHeight - 1;
  m_iSurfaceBits = IMAGE_SURFACE_BITS;
  m_iPixelBytes = IMAGE_PIXEL_BYTES;
  m_iPitch = m_iWidth * IMAGE_PIXEL_BYTES;
  if (m_pcTargetSurface)
    m_iRowSkip = m_pcTargetSurface->GetSurface(-1).sDDSD.lPitch - m_iPitch;
  m_iBufSize = m_iHeight * m_iPitch;
}

void CImgFx::MakeBuffer(int iWidth, int iHeight) {
  SetSize(iWidth, iHeight);
  if (m_szImageBuf && (iWidth != m_iWidth || iHeight != m_iHeight)) {
    delete m_szImageBuf;
    m_szImageBuf = NULL;
  }
  if (!m_szImageBuf) m_szImageBuf = new char[m_iBufSize];
}

void CImgFx::Format() {
  if (!m_pcTargetSurface || !m_szImageBuf) return;
#line 153
  AOA_ASSERT(m_bIsFormatted == false);
  if (m_iPixelBytes != IMAGE_PIXEL_BYTES) {
    g_cLog.Printf("Unsupported image pixe size [%d] for image s[%d %d]",
                  m_iPixelBytes, m_iWidth, m_iHeight);
    AOA_ASSERT(0);
  }
  FormatPixels();
}

// Turns each pixel into the surface's color, spread and already multiplied by
// its alpha unless that is full, and what is left of the surface's own color.
void CImgFx::FormatPixels() {
  AOA_ASSERT(m_bIsFormatted == false);
  AOA_ASSERT(m_szImageBuf);
  AOA_ASSERT(m_pcTargetSurface);

  bool b565 = m_dwBitCounts == BITCOUNTS_565;
  if (!b565 && m_dwBitCounts != IMAGE_BITCOUNTS_555) {
    g_cLog.Printf(
        "ERROR: Unsupported target surface format [0x%x] for image s[%d %d]",
        m_dwBitCounts, m_iWidth, m_iHeight);
    AOA_ASSERT(false);
    return;
  }
  DWORD dwRedMask = b565 ? RED_MASK_565 : RED_MASK_555;
  DWORD dwGreenMask = b565 ? GREEN_MASK_565 : GREEN_MASK_555;
  int iRedShift = b565 ? RED_SHIFT_565 : RED_SHIFT_555;
  int iGreenShift = b565 ? GREEN_SHIFT_565 : GREEN_SHIFT_555;

  DWORD* pdwPixel = (DWORD*)m_szImageBuf;
  for (int i = 0; i < m_iWidth * m_iHeight; i++) {
    DWORD dwPixel = *pdwPixel;
    DWORD dwAlpha = dwPixel >> ALPHA_TOP_BITS_SHIFT;
    DWORD dwWeight = min(dwAlpha + ALPHA_LIFT, FULL_ALPHA);
    DWORD dwColor = dwPixel >> iRedShift & dwRedMask |
                    dwPixel >> iGreenShift & dwGreenMask |
                    dwPixel >> BLUE_SHIFT_16_BIT & BLUE_MASK;
    if (dwAlpha == FULL_ALPHA)
      dwColor <<= ALPHA_BITS;
    else
      dwColor = (SpreadColor(dwColor, dwRedMask, dwGreenMask) << ALPHA_BITS) *
                    dwWeight +
                (b565 ? SPREAD_ROUND_565 : SPREAD_ROUND_555);
    *pdwPixel++ = dwColor | FULL_ALPHA - dwAlpha;
  }
  m_bIsFormatted = true;
}

void CImgFx::Draw() {
#line 201
  AOA_ASSERT(m_bIsFormatted == true);
  AOA_ASSERT(m_szImageBuf);
  AOA_ASSERT(m_pcTargetSurface);
  if (m_dwBitCounts == BITCOUNTS_565)
    Blend(RED_MASK_565, GREEN_MASK_565);
  else if (m_dwBitCounts == IMAGE_BITCOUNTS_555)
    Blend(RED_MASK_555, GREEN_MASK_555);
}

// Goes by pairs of pixels. A pair with one that is wholly clear is left out.
void CImgFx::Blend(DWORD dwRedMask, DWORD dwGreenMask) {
  const DWORD* pdwPixel = (const DWORD*)m_szImageBuf;
  BYTE* pbDest =
      (BYTE*)m_pcTargetSurface->GetSurface(-1).sDDSD.lpSurface + m_iFirstByte;
  for (int y = 0; y < m_iHeight; y++) {
    for (int x = 0; x < m_iWidth; x += 2) {
      WORD* pwDest = (WORD*)pbDest;
      DWORD dwClearA = pdwPixel[0] & FULL_ALPHA;
      DWORD dwClearB = pdwPixel[1] & FULL_ALPHA;
      if (dwClearA != FULL_ALPHA && dwClearB != FULL_ALPHA) {
        DWORD dwColorA = pdwPixel[0] >> ALPHA_BITS;
        DWORD dwColorB = pdwPixel[1] >> ALPHA_BITS;
        if (dwClearA != 0u && dwClearB != 0u) {
          dwColorA += SpreadColor(pwDest[0], dwRedMask, dwGreenMask) * dwClearA;
          dwColorB += SpreadColor(pwDest[1], dwRedMask, dwGreenMask) * dwClearB;
        }
        if (dwClearA != 0u)
          dwColorA = PackColor(dwColorA >> ALPHA_BITS, dwRedMask, dwGreenMask);
        if (dwClearB != 0u)
          dwColorB = PackColor(dwColorB >> ALPHA_BITS, dwRedMask, dwGreenMask);
        *(DWORD*)pbDest = dwColorB << SECOND_PIXEL_SHIFT | dwColorA;
      }
      pdwPixel += 2;
      pbDest += 2 * sizeof(WORD);
    }
    pbDest += m_iRowSkip;
  }
}
