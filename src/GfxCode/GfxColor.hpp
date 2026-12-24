#ifndef GFXCOLOR_HPP
#define GFXCOLOR_HPP

// A colour whose alpha starts opaque.
struct SGfxColor
{
    SGfxColor() { m_ucAlpha = 0xff; }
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
    unsigned long GetARGB() const { return (((((m_ucAlpha << 8) | m_ucRed) << 8) | m_ucGreen) << 8) | m_ucBlue; }
    // red in the low byte, as GDI wants it
    unsigned long GetRef() const { return (((((m_ucAlpha << 8) | m_ucBlue) << 8) | m_ucGreen) << 8) | m_ucRed; }
    BYTE m_ucRed, m_ucGreen, m_ucBlue, m_ucAlpha;
};

#endif
