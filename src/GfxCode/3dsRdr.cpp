#line 2 "D:\\dv\\aoa\\Src\\GfxCode\\3dsRdr.cpp"
// Reads the files of 3D Studio (original: D:\dv\aoa\Src\GfxCode\3dsRdr.cpp).
// Nothing uses it, and the linker dropped all of it from 2.8.0 on. Build 2.7.1
// has it at 0x590470 to 0x598F00 and names the file and m_fMasterScale in its
// asserts. Written out here are the walk through the chunks and four small
// ones of the about 70 functions there that read a chunk, among them the start
// of the one for a node, which looks for the point in its name, and the one for
// a material's name, whose assert names pcMat.
#include <string.h>

#include "AoAAssert.hpp"
#include "GfxObj.hpp"
#include "Str.hpp"
#include "WinTypes.hpp"

#define CHUNK_HEAD_LEN 6u  // its number and its length
#define LOG_INDENT 4       // for each level of chunks

class C3dsReader;
typedef void (C3dsReader::*READCHUNK)(unsigned int uPos, unsigned int uSize);

struct S3dsChunkKind {
  WORD m_wId;
  const char* m_pcName;
  READCHUNK m_pfnRead;  // NULL: the chunk is left out
};

// A material as the reader collects it.
struct S3dsMat {
  CStr m_cName;
  CGfxMat::SData m_sData;
};

class C3dsReader {
 public:
  void ReadChunks(unsigned int uPos, unsigned int uSize);  // 2.7.1: 0x593590
  void ReadMain(unsigned int uPos, unsigned int uSize);    // 2.7.1: 0x5936B0
  void ReadMeshVersion(unsigned int uPos,
                       unsigned int uSize);  // 2.7.1: 0x593750
  void ReadMasterScale(unsigned int uPos,
                       unsigned int uSize);  // 2.7.1: 0x593870
  // 2.7.1: the start of 0x596AB0; tells whether the node is left out
  bool ReadNodeName(unsigned int uPos, unsigned int uSize);
  void ReadMatName(unsigned int uPos, unsigned int uSize);  // 2.7.1: 0x595410

 private:
  int FindKind(WORD wId);  // -1 if it isn't known
  S3dsMat* GetLastMat() {
    return m_cMats.m_uCount ? &m_cMats.m_pacList[m_cMats.m_uCount - 1u] : NULL;
  }

  int m_iIndent;  // of the log
  DWORD m_dwMeshVersion;
  float m_fMasterScale;
  CGfxMat* m_pcEditMat;  // the object's material that is being read
  CVarArray<S3dsMat> m_cMats;
  const char* m_pcFile;  // the whole file
  S3dsChunkKind* m_psKinds;
  int m_iKinds;
};

int C3dsReader::FindKind(WORD wId) {
  for (int i = 0; i < m_iKinds; i++)
    if (m_psKinds[i].m_wId == wId) return i;
  return -1;
}

void C3dsReader::ReadChunks(unsigned int uPos, unsigned int uSize) {
  unsigned int uEnd = uPos + uSize;
  m_iIndent += LOG_INDENT;
  while (uPos < uEnd) {
    WORD wId = *(const WORD*)(m_pcFile + uPos);
    unsigned int uChunkSize = *(const DWORD*)(m_pcFile + uPos + sizeof(wId));
    int iKind = FindKind(wId);
    if (iKind < 0)
      g_cLog.Printf("%*s( UNKOWN [0x%.4X]: size = %d @ %d:%X )", m_iIndent, "",
                    wId, uChunkSize, uPos, uPos);
    else if (m_psKinds[iKind].m_pfnRead == NULL)
      g_cLog.Printf("%*s( Ignoring %s[0x%.4X]: size = %d @ %d:%X )", m_iIndent,
                    "", m_psKinds[iKind].m_pcName, wId, uChunkSize, uPos, uPos);
    else
      (this->*m_psKinds[iKind].m_pfnRead)(uPos + CHUNK_HEAD_LEN,
                                          uChunkSize - CHUNK_HEAD_LEN);
    uPos += uChunkSize;
  }
  m_iIndent -= LOG_INDENT;
}

void C3dsReader::ReadMain(unsigned int uPos, unsigned int uSize) {
  g_cLog.Printf("%*sCHUNK_MAIN: size = %d @ %d:%X", m_iIndent, "", uSize, uPos,
                uPos);
  ReadChunks(uPos, uSize);
}

void C3dsReader::ReadMeshVersion(unsigned int uPos, unsigned int uSize) {
  g_cLog.Printf("%*sMESH_VERSION: size = %d @ %d:%X", m_iIndent, "", uSize,
                uPos, uPos);
  m_dwMeshVersion = *(const DWORD*)(m_pcFile + uPos);
  g_cLog.Printf("%*sMesh version = 0x%.8X", m_iIndent, "", m_dwMeshVersion);
}

void C3dsReader::ReadMasterScale(unsigned int uPos, unsigned int uSize) {
  g_cLog.Printf("%*sMASTER_SCALE: size = %d @ %d:%X", m_iIndent, "", uSize,
                uPos, uPos);
  m_fMasterScale = *(const float*)(m_pcFile + uPos);
  g_cLog.Printf("%*sMaster Scale = %.3f", m_iIndent, "", m_fMasterScale);
  if (m_fMasterScale != 1.0) {
    g_cLog.Printf("WARNING: master scale is not processed!");
#line 95
    AOA_ASSERT(m_fMasterScale == 1.0);
  }
}

bool C3dsReader::ReadNodeName(unsigned int uPos, unsigned int uSize) {
  g_cLog.Printf("%*sNODE_HDR: size = %d @ %d:%X", m_iIndent, "", uSize, uPos,
                uPos);
  const char* pcName = m_pcFile + uPos;
  g_cLog.Printf("%*sNode name: %s", m_iIndent, "", pcName);
  if (strchr(pcName, '.') == NULL) return false;
  g_cLog.Printf("%*sIgnoring [%s]", m_iIndent, "", pcName);
  return true;
}

// In 2.7.1 the object's material gets its name by way of a function of CGfxObj.
void C3dsReader::ReadMatName(unsigned int uPos, unsigned int uSize) {
  g_cLog.Printf("%*sMAT_NAME: size = %d @ %d:%X", m_iIndent, "", uSize, uPos,
                uPos);
  S3dsMat* pcMat = GetLastMat();
#line 1019
  AOA_ASSERT(pcMat);
  pcMat->m_cName.Set(m_pcFile + uPos);
  if (m_pcEditMat) {
    m_pcEditMat->m_cName.Set(m_pcFile + uPos);
    g_cLog.Printf("%*s%s", m_iIndent, "", m_pcEditMat->m_cName.Str());
  }
}

// GUESS: not in the exe, the linker dropped it. Known from: "Texture" stands
// behind "pcMat" and in front of the texts of GfxDummy.cpp. 2.7.1 has no such
// text here. Made up: the rest.
CGfxMat* FindTextureMat(CGfxObj* pcObj) { return pcObj->FindMat("Texture"); }
