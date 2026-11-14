// Flexible-vertex-format vertex buffer (DirectXCode\DxFVF.cpp, around
// 0x52a5f0-0x52c800). The class name is a placeholder (the original names a
// pointer to one "pcFVF"); members are named after what they are known to do.
#ifndef DXFVF_HPP
#define DXFVF_HPP

#include "../UtilCode/VarArray.hpp"

// Element types of the arrays below. Only their identity matters so far: each
// one gets its own CVarArray<T>::Remove (0x41ea50, 0x441c10, 0x441ce0).
struct SGfxElem41ea50 { DWORD m_dw; };
struct SGfxElem441c10 { WORD m_w; };   // 2 bytes (Remove 0x441c10 moves words)
struct SGfxElem441ce0 { DWORD m_adw[3]; };

// 0x68-byte render list (ctor 0x52a5f0; its out-of-line dtor in AoA_Gfx is 0x43a960).
class CGfxList
{
public:
    CGfxList();                                          // 0x52a5f0
    CGfxList& operator=(const CGfxList& rcOther);        // 0x52a660
    void SetFVF(DWORD dwFVF);                            // 0x52a7d0
    void Setup(int iArg1, int iArg2, int iArg3, int iArg4);   // 0x52a7e0
    void SetTexCount(unsigned int uCount);               // 0x52aa00
    void Rebuild();                                      // 0x52aa80
    int  Enable(int iArg);                               // 0x52b410 returns the new vertex
    void SetPosition(int iVertex, const RECT* prc, int iArg, float fRhw);   // 0x52bf60
    void SetTexCoords(int iVertex, int iStage, const DWORD* pdwMin, const DWORD* pdwMax);   // 0x52c140
    void SetColor(int iArg1, int iArg2, DWORD dwColor);  // 0x52c2a0
    void Draw(IDirect3DDevice7* piDevice, int iArg);     // 0x52c5f0
    // draws iVertices vertices as iIndices indices (quads: 6 per 4)
    void DrawCount(IDirect3DDevice7* piDevice, int iVertices, int iIndices, int iArg);   // 0x52c6c0

    // primitives queued since the last Empty
    unsigned int GetPrimCount()
    {
        if (m_uVertsPerPrim == 0)
            return 0;
        return m_a04.m_uCount / m_uVertsPerPrim;
    }
    // drop the queued vertices but keep the buffers
    void Empty()
    {
        m_a04.Empty();
        m_a18.Empty();
    }

    DWORD                         m_dwUnk00;   // +0x00
    CVarArray<SGfxElem41ea50>     m_a04;       // +0x04
    CVarArray<SGfxElem441c10>     m_a18;       // +0x18
    CVarArray<SGfxElem441ce0>     m_a2c;       // +0x2c
    DWORD                         m_dwFVF;     // +0x40
    unsigned int                  m_uVertsPerPrim;   // +0x44
    BYTE                          m_abUnrecovered[0x1c];   // +0x48
    DWORD                         m_dwPrimType;      // +0x64 D3DPRIMITIVETYPE
};

#endif
