// GDI font (original: D:\dv\aoa\src\GfxCode\GdiFont.cpp, 0x50a250-0x50a700,
// 0x43c bytes). Placeholder class name, kept from its ctor address. Windows
// text uses its per-character widths to measure lines.
#ifndef GDIFONT_HPP
#define GDIFONT_HPP

#include "../UtilCode/Str.hpp"
#include "GfxColor.hpp"

class CDxSurface;

// The font handle. Its empty destructor shows in the font's constructors,
// whose exception state counts one more member than the name.
class CFontHandle
{
public:
    CFontHandle() {}
    ~CFontHandle() {}
    void operator=(HFONT hFont) { m_hFont = hFont; }
    operator HFONT() const { return m_hFont; }

    HFONT m_hFont;
};

class CGfx50a250
{
public:
    CGfx50a250();                                            // 0x50a250
    CGfx50a250(const char* pcName, int iSize, int iWidth);  // 0x50a300
    ~CGfx50a250();                                           // 0x50a400
    void SetSurface(CDxSurface* pcSurface);                  // 0x50a430 makes the font for its device context
    void Free();                                             // 0x50a490
    void Create(const CStr& rcName, int iSize, int iWidth); // 0x50a4b0 (re)creates m_hFont

    // makes m_hFont again if something it depends on has changed
    HFONT GetHandle()                                        // 0x50ab70
    {
        if (m_bRecreate || !m_hFont)
            if (!IsStrEmpty(m_cName))
                Create(m_cName, m_iSize, m_iWidth);
        return m_hFont;
    }
    CGfx50a250& operator=(const CGfx50a250& rcFont);         // 0x50abb0
    bool operator==(const CGfx50a250& rcFont) const
    {
        return rcFont.m_iWidth == m_iWidth && rcFont.m_iSize == m_iSize && strcmp(m_cName.Str(), rcFont.m_cName.Str()) == 0 &&
            m_bBold == rcFont.m_bBold && m_bItalic == rcFont.m_bItalic && m_bUnderline == rcFont.m_bUnderline &&
            m_bStrikeOut == rcFont.m_bStrikeOut && m_iSpacing == rcFont.m_iSpacing;
    }
    int GetSize() const { return m_iSize; }
    int GetWidth() const { return m_iWidth; }
    int GetSpacing() const { return m_iSpacing; }
    bool IsValid() const { return m_hFont != NULL; }
    int CharWidth(char c) const { return m_aiCharWidth[c]; }
    void SetBold(bool b)
    {
        if (m_bBold != b)
        {
            m_bRecreate = true;
            m_bBold = b;
        }
    }
    void SetItalic(bool b)
    {
        if (m_bItalic != b)
        {
            m_bItalic = b;
            m_bRecreate = true;
        }
    }
    void SetColor(unsigned char ucRed, unsigned char ucGreen, unsigned char ucBlue)
    {
        m_sColor.SetRGB(ucRed, ucGreen, ucBlue);
        m_bColorSet = 1;
        m_dwColor = m_sColor.GetRef();
    }

    void SetColor(const SGfxColor& rsColor)
    {
        m_sColor = rsColor;
        m_bColorSet = 1;
        m_dwColor = m_sColor.GetRef();
    }

    void UseColor() { m_bColorSet = 1; }
    void SetSpacing(int iSpacing) { m_iSpacing = iSpacing; }
    void ClearColor() { m_bColorSet = 0; }

    CStr          m_cName;            // +0x00
    CFontHandle   m_hFont;            // +0x0c
    int           m_iWidth;           // +0x10 average character width, 0 for the default
    int           m_iSize;            // +0x14
    int           m_iPixels;          // +0x18 height in pixels
    int           m_iHeight;          // +0x1c
    int           m_iSpacing;         // +0x20 extra space between characters
    unsigned char m_bBold : 1;        // +0x24 bit 0
    unsigned char m_bItalic : 1;      //       bit 1
    unsigned char m_bUnderline : 1;   //       bit 2
    unsigned char m_bStrikeOut : 1;   //       bit 3
    unsigned char m_bColorSet : 1;    //       bit 4 m_dwColor set
    unsigned char m_abUnk25[7];       // +0x25
    bool          m_bRecreate;        // +0x2c
    unsigned char m_abPad2d[3];       // +0x2d
    int           m_aiCharWidth[256]; // +0x30 indexed by (signed) char
    SGfxColor     m_sColor;           // +0x430
    unsigned long m_dwColor;          // +0x434
    CDxSurface*   m_pcSurface;        // +0x438 whose device context the font is made for
};

// Selects fonts and text colours into a device context, skipping what is
// already selected (0x450 bytes, ctor 0x50a7f0). Placeholder names.
class CGdiText
{
public:
    CGdiText();                                              // 0x50a7f0
    void SetColor(unsigned long dwColor);                    // 0x50a820
    void SetFont(CGfx50a250* pcFont);                        // 0x50a840

    HFONT GetFontHandle() const { return m_hFont; }

    HDC           m_hDC;              // +0x000
    unsigned long m_dwColor;          // +0x004
    CGfx50a250    m_cFont;            // +0x008 copy of the font selected
    CGfx50a250*   m_pcDefFont;        // +0x444 used where a font leaves something unset
    bool          m_bUnk448;          // +0x448
    bool          m_bChanged;         // +0x449 select the font again even if it looks the same
    HFONT         m_hFont;            // +0x44c
};

#endif
