#ifndef GFXCOLOR_HPP
#define GFXCOLOR_HPP

// as in windows.h, which not every file includes
typedef unsigned char BYTE;
typedef unsigned long DWORD;

#define COLOR_RGB_MASK 0xFFFFFFu  // a packed color without its alpha
#define ALPHA_SHIFT 24            // where the alpha stands in a packed color
#define RED_SHIFT 16
#define GREEN_SHIFT 8
#define COLOR_BYTE_MASK 0xFFu
#define COLOR_MAX 255  // full strength of one color or of the alpha
#define COLOR_MAX_F 255.0f
#define COLOR_VALUES 256u  // all values of one color
#define COLOR_TO_SHARE (1.0f / 255.0f)
#define COLOR_OPAQUE 0xFF000000u  // alpha that lets nothing through
#define COLOR_WHITE 0xFFFFFFFFu
#define WINDOW_BACK_COLOR 10u, 10u, 10u  // dark gray, behind tables and texts

// color depths, in bits per pixel
#define HIGH_COLOR_BITS 16u
#define TRUE_COLOR_BITS 24u
#define ALPHA_COLOR_BITS 32u  // true color with an alpha byte
#define FULL_ALPHA_BITS 8u
#define BITS_PER_COLOR 8u  // of red, green or blue in a packed color
#define RGB_BYTES 3u       // of a true color pixel

// A color whose alpha starts opaque.
struct SGfxColor {
  SGfxColor() { m_ucAlpha = COLOR_MAX; }
  SGfxColor(BYTE ucRed, BYTE ucGreen, BYTE ucBlue) {
    m_ucRed = ucRed;
    m_ucGreen = ucGreen;
    m_ucBlue = ucBlue;
    m_ucAlpha = COLOR_MAX;
  }
  SGfxColor(BYTE ucRed, BYTE ucGreen, BYTE ucBlue, BYTE ucAlpha) {
    Set(ucRed, ucGreen, ucBlue, ucAlpha);
  }
  // from a Direct3D color (alpha on top; 0x4FFDC0)
  SGfxColor& operator=(DWORD dwColor) {
    m_ucBlue = (BYTE)dwColor;
    m_ucGreen = (BYTE)(dwColor >> GREEN_SHIFT);
    m_ucRed = (BYTE)(dwColor >> RED_SHIFT);
    m_ucAlpha = (BYTE)(dwColor >> ALPHA_SHIFT);
    return *this;
  }
  // out-of-line copy at 0x49C770
  void Set(BYTE ucRed, BYTE ucGreen, BYTE ucBlue, BYTE ucAlpha) {
    m_ucRed = ucRed;
    m_ucGreen = ucGreen;
    m_ucBlue = ucBlue;
    m_ucAlpha = ucAlpha;
  }
  void SetRGB(BYTE ucRed, BYTE ucGreen, BYTE ucBlue) {
    m_ucRed = ucRed;
    m_ucGreen = ucGreen;
    m_ucBlue = ucBlue;
  }
  // multiplies every channel by fScale, at most 1 (0x49C790)
  SGfxColor& Scale(float fScale) {
    float fUsed = fScale > 1.0f ? 1.0f : fScale;
    m_ucRed = (BYTE)(m_ucRed * fUsed + 0.5f);
    m_ucGreen = (BYTE)(m_ucGreen * fUsed + 0.5f);
    m_ucBlue = (BYTE)(m_ucBlue * fUsed + 0.5f);
    m_ucAlpha = (BYTE)(m_ucAlpha * fUsed + 0.5f);
    return *this;
  }
#if AOA_VERSION >= AOA_2_8_2
  // the same for the three colors only
  void ScaleRGB(float fScale) {
    float fUsed = fScale > 1.0f ? 1.0f : fScale;
    m_ucRed = (BYTE)(m_ucRed * fUsed + 0.5f);
    m_ucGreen = (BYTE)(m_ucGreen * fUsed + 0.5f);
    m_ucBlue = (BYTE)(m_ucBlue * fUsed + 0.5f);
  }
#endif
  bool SameRGB(const SGfxColor& rsColor) const {
    return m_ucRed == rsColor.m_ucRed && m_ucGreen == rsColor.m_ucGreen &&
           m_ucBlue == rsColor.m_ucBlue;
  }
  unsigned long GetARGB() const {
    return (((((m_ucAlpha << 8) | m_ucRed) << 8) | m_ucGreen) << 8) | m_ucBlue;
  }
  // red in the low byte, as GDI wants it
  unsigned long GetRef() const {
    return (((((m_ucAlpha << 8) | m_ucBlue) << 8) | m_ucGreen) << 8) | m_ucRed;
  }
  void Blend(const SGfxColor& rsOther,
             float f);  // 0x543C70 mixes in rsOther, all of it at f 0
  BYTE m_ucRed, m_ucGreen, m_ucBlue, m_ucAlpha;
};

// the original's name (assert text of CDataStream::Read)
typedef SGfxColor SRGB;

// A color with its value in a surface's pixel format beside it, set by
// CDxSurface::PackColor. Packed: the user list keeps one at
// an odd offset.
#pragma pack(push, 1)
struct SGfxPackedColor {
  SGfxPackedColor() { m_dwPacked = 0u; }
  SGfxPackedColor(const SGfxColor& rsColor) { m_sColor = rsColor; }

  SGfxColor m_sColor;        // +0x00
  unsigned long m_dwPacked;  // +0x04
};
#pragma pack(pop)

#endif
