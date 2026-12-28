// GDI font (original: D:\dv\aoa\src\GfxCode\GdiFont.cpp, 0x50A250-0x50A700,
// 0x43C bytes). Windows
// text uses its per-character widths to measure lines.
#ifndef GDIFONT_HPP
#define GDIFONT_HPP

#include "GfxColor.hpp"
#include "GfxNamed.hpp"
#include "Str.hpp"

#define CHAR_VALUES 256

class CDxSurface;

#if AOA_VERSION >= AOA_2_9_2
class CGdiFont {
#else
class CGdiFont : public CGfxNamed {
#endif
 public:
  CGdiFont();                                           // 0x50A250
  CGdiFont(const char* pcName, int iSize, int iWidth);  // 0x50A300
  ~CGdiFont();                                          // 0x50A400
#if AOA_VERSION < AOA_2_9_2
  // makes the font for its device context
  void SetSurface(CDxSurface* pcSurface);  // 0x50A430
#endif
  void Free();  // 0x50A490
  void Create(const CStr& rcName, int iSize,
              int iWidth);  // 0x50A4B0 (re)creates m_hFont

  // makes m_hFont again if something it depends on has changed
  HFONT GetHandle()  // 0x50AB70
  {
    if (m_bRecreate || !GetFontHandle())
      if (!IsStrEmpty(GetName())) Create(GetName(), m_iSize, m_iWidth);
    return m_hFont;
  }
  CGdiFont& operator=(const CGdiFont& rcFont);  // 0x50ABB0
  bool operator==(const CGdiFont& rcFont) const {
    return rcFont.m_iWidth == m_iWidth && rcFont.m_iSize == m_iSize &&
           strcmp(m_cName.Str(), rcFont.m_cName.Str()) == 0 &&
           m_bBold == rcFont.m_bBold && m_bItalic == rcFont.m_bItalic &&
           m_bUnderline == rcFont.m_bUnderline &&
           m_bStrikeOut == rcFont.m_bStrikeOut &&
           m_iSpacing == rcFont.m_iSpacing;
  }
#if AOA_VERSION >= AOA_2_9_2
  const CStr& GetName() const { return m_cName; }
#endif
  HFONT GetFontHandle() const { return m_hFont; }
  int GetSize() const { return m_iSize; }
  int GetWidth() const { return m_iWidth; }
  int GetSpacing() const { return m_iSpacing; }
  bool IsValid() const { return m_hFont != NULL; }
  void SetBold(bool bBold) {
    if (m_bBold != bBold) {
      m_bRecreate = true;
      m_bBold = bBold;
    }
  }
  void SetItalic(bool b) {
    if (m_bItalic != b) {
      m_bItalic = b;
      m_bRecreate = true;
    }
  }
  void SetColor(unsigned char ucRed, unsigned char ucGreen,
                unsigned char ucBlue) {
    m_sColor.SetRGB(ucRed, ucGreen, ucBlue);
    m_bColorSet = true;
    m_dwColor = m_sColor.GetRef();
  }

  void SetColor(const SGfxColor& rsColor) {
    m_sColor = rsColor;
    m_bColorSet = true;
    m_dwColor = m_sColor.GetRef();
  }

  void UseColor() { m_bColorSet = true; }
  void SetSpacing(int iSpacing) { m_iSpacing = iSpacing; }
  void ClearColor() { m_bColorSet = false; }

  HFONT m_hFont;   // +0x0C
  int m_iWidth;    // +0x10 average character width, 0 for the default
  int m_iSize;     // +0x14
  int m_iPixels;   // +0x18 height in pixels
  int m_iHeight;   // +0x1C
  int m_iSpacing;  // +0x20 extra space between characters
#if AOA_VERSION >= AOA_2_9_2
  CStr m_cName;  // +0x18 (what stands in front begins at +0x00)
#endif
  unsigned char m_bBold : 1;       // +0x24 bit 0
  unsigned char m_bItalic : 1;     //       bit 1
  unsigned char m_bUnderline : 1;  //       bit 2
  unsigned char m_bStrikeOut : 1;  //       bit 3
  unsigned char m_bColorSet : 1;   //       bit 4 m_dwColor set
  unsigned char m_abPadding[7];    // +0x25
  bool m_bRecreate;                // +0x2C
#if AOA_VERSION >= AOA_2_9_2
  bool m_bUnused2D;  // +0x2D only set to false
#endif
  int m_aiCharWidth[CHAR_VALUES];  // +0x30 indexed by (signed) char
  SGfxColor m_sColor;              // +0x430
  unsigned long m_dwColor;         // +0x434
#if AOA_VERSION < AOA_2_9_2
  CDxSurface* m_pcSurface;  // +0x438 whose device context the font is made for
#endif
};

// Selects fonts and text colors into a device context, skipping what is
// already selected (0x450 bytes, ctor 0x50A7F0).
class CGdiText {
 public:
  CGdiText();                            // 0x50A7F0
  void SetColor(unsigned long dwColor);  // 0x50A820
  void SetFont(CGdiFont* pcFont);        // 0x50A840

  HFONT GetFontHandle() const { return m_hFont; }

  HDC m_hDC;                // +0x000
  unsigned long m_dwColor;  // +0x004
  CGdiFont m_cFont;         // +0x008 copy of the font selected
  CGdiFont* m_pcDefFont;    // +0x444 used where a font leaves something unset
  bool m_bUnused;           // +0x448
  bool m_bChanged;  // +0x449 select the font again even if it looks the same
  HFONT m_hFont;    // +0x44C
};

#endif
