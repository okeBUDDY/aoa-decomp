// Direct3D 7 wrapper (DirectXCode\Dx7Api.cpp, 0x519000-0x51c000). Only what
// callers need so far; names are placeholders.
#ifndef DX7API_HPP
#define DX7API_HPP

// Member of CDx7Api that tracks where the window's client area sits on screen.
class CDxDisplay
{
public:
    void SetPosition(int iX, int iY);   // 0x5193a0

    BYTE m_abUnrecovered[0x124];
    int  m_iX;                          // +0x124
    int  m_iY;                          // +0x128
};

class CDx7Api
{
public:
    void Setup(int iArg1, int iArg2);   // 0x51a440

    BYTE       m_abUnrecovered1[0x178];
    CDxDisplay m_cDisplay;              // +0x178
    BYTE       m_abUnrecovered2[0x2221];
    bool       m_bActive;               // +0x24c5
    BYTE       m_abUnrecovered3[0xd6];
    int        m_iMode;                 // +0x259c (2 = fullscreen?)
};

extern CDx7Api* g_pDx7Api;               // 0x6077b0

#endif
