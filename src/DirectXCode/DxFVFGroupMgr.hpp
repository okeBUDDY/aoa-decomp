// What the shared vertex lists of CDxFVFGroupMgr (Dx7Api.hpp) hold (original:
// D:\dv\aoa\src\DirectXCode\DxFVFGroupMgr.cpp, 0x52E210-0x52FA2F). The
// original's names here: cFVF.
#ifndef DXFVFGROUPMGR_HPP
#define DXFVFGROUPMGR_HPP

#include "Dx7Api.hpp"
#include "GfxMesh.hpp"
#include "RadixSort.hpp"

#if AOA_VERSION >= AOA_2_9_2
// Lists of states copy with memcpy from the start (compare SquadMgr.hpp).
inline CVarArray<SMeshState>::CVarArray() {
  m_uCount = 0u;
  m_uFree = 0u;
  m_uGrowBy = 2u;
  m_pacList = NULL;
  m_bSimpleCopy = true;
}
#endif

// How a block is drawn. Blocks with the same settings share a list.
struct SDxFVFLook  // 0x64 bytes
{
  enum { ceTSSCount = 3 };

#if AOA_VERSION >= AOA_2_9_2
  SDxFVFLook() { m_iGroup = -1; }
#else
  SDxFVFLook() : m_cStates(true) { m_iGroup = -1; }
#endif
#if AOA_VERSION >= AOA_2_9_2
  SDxFVFLook& operator=(const SDxFVFLook& rsLook) {
    m_uNumber = rsLook.m_uNumber;
    m_dwTexture = rsLook.m_dwTexture;
    m_dwFVF = rsLook.m_dwFVF;
    m_bUnusedSwitch = rsLook.m_bUnusedSwitch;
    m_iGroup = rsLook.m_iGroup;
    for (int i = 0; i < ceTSSCount; i++)
      m_acStageStates[i].CVarArray<SMeshState>::operator=(
          rsLook.m_acStageStates[i]);
    m_cStates = rsLook.m_cStates;
    return *this;
  }
  bool operator==(const SDxFVFLook& rsLook) const {
    if (m_dwTexture != rsLook.m_dwTexture || m_dwFVF != rsLook.m_dwFVF ||
        m_bUnusedSwitch != rsLook.m_bUnusedSwitch ||
        m_iGroup != rsLook.m_iGroup)
      return false;
    for (unsigned int i = 0u; i < ceTSSCount; i++) {
      if (m_acStageStates[i].m_uCount != rsLook.m_acStageStates[i].m_uCount)
        return false;
      for (unsigned int j = 0u; j < m_acStageStates[i].m_uCount; j++)
        if (m_acStageStates[i].m_pacList[j] !=
            rsLook.m_acStageStates[i].m_pacList[j])
          return false;
    }
    if (m_cStates.m_uCount != rsLook.m_cStates.m_uCount) return false;
    for (unsigned int j = 0u; j < m_cStates.m_uCount; j++)
      if (m_cStates.m_pacList[j] != rsLook.m_cStates.m_pacList[j]) return false;
    return true;
  }
#else
  SDxFVFLook& operator=(const SDxFVFLook& rsLook);  // 0x52E710
  bool operator==(const SDxFVFLook& rsLook) const;  // 0x52E800
#endif

  unsigned int m_uNumber;  // +0x00 its place in m_cLooks
  DWORD m_dwTexture;       // +0x04
  DWORD m_dwFVF;           // +0x08
  int m_iGroup;            // +0x0C blocks that are drawn with the same frame
  bool m_bUnusedSwitch;    // true in every look, only compared
  CSimpleVarArray<SMeshState> m_acStageStates[ceTSSCount];  // +0x14
  CVarArray<SMeshState> m_cStates;  // +0x50 render states
};

// The part of one source in a list.
struct SDxFVFBlock  // 0x10 bytes
{
  IDxFVFSource* m_pcSource;  // +0x00
  unsigned int m_uLook;      // +0x04
  unsigned int m_uNumber;    // +0x08 its place in m_cBlocks
  int m_iUnused;             // +0x0C
};

// The list of one vertex format.
struct SDxFVFItem  // 0xCC bytes
{
  SDxFVFItem() {}

  CGfxList cFVF;                      // +0x00
  CRadixSort m_cSort;                 // +0x68 the blocks, by their looks
  CIndexList<SDxFVFBlock> m_cBlocks;  // +0x9C
};

// What was drawn with one call.
struct SDxDrawStats {
  SDxDrawStats() { Clear(); }
  void Clear() { memset(this, 0, sizeof(*this)); }

  DWORD m_dwVertices;      // +0x00
  DWORD m_dwIndices;       // +0x04
  DWORD m_dwStageChanges;  // +0x08
  DWORD m_dwStateChanges;  // +0x0C

  static CVarArray<SDxDrawStats> s_cStats;  // 0x607828 the calls of this frame
};

#endif
