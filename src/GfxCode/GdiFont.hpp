// GDI font (original: D:\dv\aoa\src\GfxCode\GdiFont.cpp, 0x50a250-0x50a700,
// 0x43c bytes). Placeholder class name, kept from its ctor address. Windows
// text uses its per-character widths to measure lines.
#ifndef GDIFONT_HPP
#define GDIFONT_HPP

#include "../UtilCode/Str.hpp"

// the bytes in memory order as one dword (alpha in the top byte)
static inline unsigned long PackColor(const unsigned char* pb)
{
    return (pb[3] << 24) | (pb[2] << 16) | (pb[1] << 8) | pb[0];
}

class CGfx50a250
{
public:
    CGfx50a250();                                            // 0x50a250
    CGfx50a250(const char* pcName, int iSize, int iWeight);  // 0x50a300
    ~CGfx50a250();                                           // 0x50a400
    void Unknown50a430(unsigned long dwArg);                 // 0x50a430
    void Create(int iSize, int iWeight);                     // 0x50a4b0 (re)creates m_hFont

    int CharWidth(char c) const { return m_aiCharWidth[c]; }
    void SetColor(unsigned char ucRed, unsigned char ucGreen, unsigned char ucBlue)
    {
        m_abColor[0] = ucRed;
        m_abColor[1] = ucGreen;
        m_abColor[2] = ucBlue;
        m_bColorSet = 1;
        m_dwColor = PackColor(m_abColor);
    }

    CStr          m_cName;            // +0x00
    HFONT         m_hFont;            // +0x0c
    int           m_iWeight;          // +0x10
    int           m_iSize;            // +0x14
    unsigned long m_dwUnk18;          // +0x18
    int           m_iHeight;          // +0x1c
    unsigned long m_dwUnk20;          // +0x20
    unsigned char m_bFlags24 : 4;     // +0x24 bits 0-3
    unsigned char m_bColorSet : 1;    //       bit 4 m_dwColor set
    unsigned char m_abUnk25[7];       // +0x25
    bool          m_bRecreate;        // +0x2c
    unsigned char m_abPad2d[3];       // +0x2d
    int           m_aiCharWidth[256]; // +0x30 indexed by (signed) char
    unsigned char m_abColor[4];       // +0x430 red, green, blue, alpha
    unsigned long m_dwColor;          // +0x434
    unsigned long m_dwUnk438;         // +0x438
};

#endif
