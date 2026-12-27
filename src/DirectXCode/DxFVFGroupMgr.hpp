// What the shared vertex lists of CDxFVFGroupMgr (Dx7Api.hpp) hold (original:
// D:\dv\aoa\src\DirectXCode\DxFVFGroupMgr.cpp, 0x52e210-0x52fa2f). Placeholder
// names, except cFVF.
#ifndef DXFVFGROUPMGR_HPP
#define DXFVFGROUPMGR_HPP

#include "Dx7Api.hpp"
#include "GfxMesh.hpp"
#include "RadixSort.hpp"

// How a block is drawn. Blocks with the same settings share a list.
struct SDxFVFLook                                   // 0x64 bytes
{
    enum { ceTSSCount = 3 };

    SDxFVFLook() : m_cStates(true) { m_iGroup = -1; }
    SDxFVFLook& operator=(const SDxFVFLook& rsLook);        // 0x52e710
    bool operator==(const SDxFVFLook& rsLook) const;        // 0x52e800

    unsigned int m_uNumber;                 // +0x00 its place in m_cLooks
    DWORD m_dwTexture;                      // +0x04
    DWORD m_dwFVF;                          // +0x08
    int   m_iGroup;                         // +0x0c blocks that are drawn with the same frame
    bool  m_bUnk10;
    CSimpleVarArray<SMeshState> m_acStageStates[ceTSSCount];    // +0x14
    CVarArray<SMeshState> m_cStates;  // +0x50 render states
};

// The part of one source in a list.
struct SDxFVFBlock                                  // 0x10 bytes
{
    IDxFVFSource* m_pcSource;               // +0x00
    unsigned int  m_uLook;                  // +0x04
    unsigned int  m_uNumber;                // +0x08 its place in m_cBlocks
    int           m_iUnk0c;                 // +0x0c
};

// The list of one vertex format.
struct SDxFVFItem                                   // 0xcc bytes
{
    SDxFVFItem() {}

    CGfxList                cFVF;           // +0x00
    CRadixSort              m_cSort;        // +0x68 the blocks, by their looks
    CIndexList<SDxFVFBlock> m_cBlocks;      // +0x9c
};

// What was drawn with one call.
struct SDxDrawStats
{
    SDxDrawStats() { Clear(); }
    void Clear() { memset(this, 0, sizeof(*this)); }

    DWORD m_dwVertices;                     // +0x00
    DWORD m_dwIndices;                      // +0x04
    DWORD m_dwStageChanges;                 // +0x08
    DWORD m_dwStateChanges;                 // +0x0c

    static CVarArray<SDxDrawStats> s_cStats;    // 0x607828 the calls of this frame
};

#endif
