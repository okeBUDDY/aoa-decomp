#ifndef GFXCOLOR_HPP
#define GFXCOLOR_HPP

// as in windows.h, which not every file includes
typedef unsigned char BYTE;
typedef unsigned long DWORD;

// A colour whose alpha starts opaque.
struct SGfxColor
{
    SGfxColor() { m_ucAlpha = 0xff; }
    SGfxColor(BYTE ucRed, BYTE ucGreen, BYTE ucBlue)
    {
        m_ucRed = ucRed;
        m_ucGreen = ucGreen;
        m_ucBlue = ucBlue;
        m_ucAlpha = 0xff;
    }
    SGfxColor(BYTE ucRed, BYTE ucGreen, BYTE ucBlue, BYTE ucAlpha) { Set(ucRed, ucGreen, ucBlue, ucAlpha); }
    // from a Direct3D colour (alpha on top; 0x4ffdc0)
    SGfxColor& operator=(DWORD dwColor)
    {
        m_ucBlue = (BYTE)dwColor;
        m_ucGreen = (BYTE)(dwColor >> 8);
        m_ucRed = (BYTE)(dwColor >> 16);
        m_ucAlpha = (BYTE)(dwColor >> 24);
        return *this;
    }
    // out-of-line copy at 0x49c770
    void Set(BYTE ucRed, BYTE ucGreen, BYTE ucBlue, BYTE ucAlpha)
    {
        m_ucRed = ucRed;
        m_ucGreen = ucGreen;
        m_ucBlue = ucBlue;
        m_ucAlpha = ucAlpha;
    }
    void SetRGB(BYTE ucRed, BYTE ucGreen, BYTE ucBlue)
    {
        m_ucRed = ucRed;
        m_ucGreen = ucGreen;
        m_ucBlue = ucBlue;
    }
    // multiplies every channel by fScale, at most 1 (0x49c790)
    SGfxColor& Scale(float fScale)
    {
        float fUsed = fScale > 1.0f ? 1.0f : fScale;
        m_ucRed = (BYTE)(m_ucRed * fUsed + 0.5f);
        m_ucGreen = (BYTE)(m_ucGreen * fUsed + 0.5f);
        m_ucBlue = (BYTE)(m_ucBlue * fUsed + 0.5f);
        m_ucAlpha = (BYTE)(m_ucAlpha * fUsed + 0.5f);
        return *this;
    }
    bool SameRGB(const SGfxColor& rsColor) const
    {
        return m_ucRed == rsColor.m_ucRed && m_ucGreen == rsColor.m_ucGreen && m_ucBlue == rsColor.m_ucBlue;
    }
    unsigned long GetARGB() const { return (((((m_ucAlpha << 8) | m_ucRed) << 8) | m_ucGreen) << 8) | m_ucBlue; }
    // red in the low byte, as GDI wants it
    unsigned long GetRef() const { return (((((m_ucAlpha << 8) | m_ucBlue) << 8) | m_ucGreen) << 8) | m_ucRed; }
    void Blend(const SGfxColor& rsOther, float f);      // 0x543c70 mixes in rsOther, all of it at f 0
    BYTE m_ucRed, m_ucGreen, m_ucBlue, m_ucAlpha;
};

// the original's name (assert text of CDataStream::Read)
typedef SGfxColor SRGB;

// A colour with its value in a surface's pixel format beside it, set by
// CDxSurface::PackColor. Placeholder name. Packed: the user list keeps one at
// an odd offset.
#pragma pack(push, 1)
struct SGfxPackedColor
{
    SGfxPackedColor() { m_dwPacked = 0; }
    SGfxPackedColor(const SGfxColor& rsColor) { m_sColor = rsColor; }

    SGfxColor     m_sColor;    // +0x00
    unsigned long m_dwPacked;  // +0x04
};
#pragma pack(pop)

#endif
