// DirectDraw surface wrapper (DirectXCode\DxSurface.cpp, ~0x54a000).
// Only what callers need so far; member names are placeholders.
#ifndef DXSURFACE_HPP
#define DXSURFACE_HPP

class CDxSurface
{
public:
    virtual ~CDxSurface();                        // vtable slot 0
    virtual void Free();                          // vtable slot 1

    bool Reset(int iArg1, int iArg2);             // 0x54a7d0 true when the surface was lost and recreated
    int  Flip(int iArg);                          // 0x54aa00
    HRESULT Fill(RECT* prc, int iArg);            // 0x54af80
    void FillArea(int iArg) { Fill(&m_rcArea, iArg); }

    BYTE m_abUnrecovered1[0x70];                  // +0x04
    RECT m_rcArea;                                // +0x74 (passed to Fill)
    BYTE m_abUnrecovered2[0xe4];                  // +0x84 (size up to CDx7Api+0x178)
};

#endif
