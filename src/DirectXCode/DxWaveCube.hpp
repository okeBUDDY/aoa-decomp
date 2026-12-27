// The cube around a part of space, plain or with waves on its sides
// (original: CDxWaveCube). Members are placeholder names.
#ifndef DXWAVECUBE_HPP
#define DXWAVECUBE_HPP

#include "DxRoundBox.hpp"
#include "GfxBox.hpp"
#include "Dx7Api.hpp"

// 0x360 bytes
class CDxWaveCube
{
public:
    enum EType { ceTypeSimple = 0, ceTypeWavy = 1 };
    enum { ceFaceCount = 6 };           // -x, +x, +z, -z, +y, -y
    enum { ceUpdateTime = 33, ceMaxDist = 40000, ceMaxAlpha = 200, ceWaveTime = 9000 };

    CDxWaveCube();                                      // 0x55ff40
    CGfxList& GetFace(int iFace) { return m_acFaces[iFace]; }
    void LoadTexture();                                 // 0x560050
    void Update(CDx7Api::SView* psView);                // 0x560080
    void InitSimple(const CGfxBox* pcBox);              // 0x5600b0
    void UpdateSimple(CDx7Api::SView* psView);          // 0x560600
    void InitWavy(const CGfxBox* pcBox);                // 0x5608f0
    void UpdateWavy(CDx7Api::SView* psView);            // 0x560e10
    void Draw(IDirect3DDevice7* piDevice);              // 0x561a30

    DWORD         m_dwTexture;          // +0x00
    int           m_eType;              // +0x04
    CGfxList      m_acFaces[ceFaceCount];   // +0x08
    DWORD         m_dwTime;             // +0x278 of the last update
    SDxTexSize    m_sSegments;          // +0x27c of a side
    SFVFUV        m_sSize;              // +0x284 of a side
    unsigned int  m_uAlpha;             // +0x28c
    CDxRoundBox        m_cEdges;             // +0x290 the rounded edges of the wavy one
    CVarArray<int> m_cOrder;                   // +0x314 the sides, farthest first
    CGfxBox       m_cBox;               // +0x328
    CVector       m_vCenter;            // +0x354
};

#endif
