// The node of a model: where it is, which node it hangs on and its key frames
// (original: D:\dv\aoa\Src\GfxCode\GfxKtx.cpp, 0x4FAE70-0x4FC4CF). The
// original's names here: m_eNodeType, EType and pcNode; m_dwNumber,
// m_uLastEventKey, m_dwKeysPerSecond and m_dwEventStartTick are the words that
// build 2.7.1 writes for them (0x5702A0).
#ifndef GFXKTX_HPP
#define GFXKTX_HPP

#include <math.h>
#include "GfxMatrix.hpp"
#include "VarArray.hpp"

class CDataStream;

#define KTX_NO_NODE 0xFFFFu

// A key frame (0xB4 bytes).
struct SGfxKey {
#if AOA_VERSION >= AOA_2_9_2
  SGfxKey();  // 2.9.2: 0x548DD0
#else
  SGfxKey() { memset(this, 0, sizeof(SGfxKey)); }
#endif

  DWORD m_dwTime;  // +0x00
  DWORD m_dwNumber;
  // which of the values are set: bit 1 the turn, 2 the place, 3 the scale; only
  // the log of 2.7.1 (0x5702A0) uses it, in the files it is 14: all
  DWORD m_dwParts;
  CVector m_vPos;    // +0x0C
  CVector m_vScale;  // +0x18
  float m_fRotX;     // +0x24 a quaternion
  float m_fRotY;
  float m_fRotZ;
  float m_fRotW;           // +0x30
  BYTE m_abPadding[0x80];  // 0 in all of the game's files, as m_dwNumber
};

// A key frame in the first file format (0x30 bytes).
struct SGfxOldKey {
  DWORD m_dwTime;  // +0x00
  DWORD m_dwNumber;
  // which of the values are set: bit 1 the turn, 2 the place, 3 the scale; only
  // the log of 2.7.1 (0x5702A0) uses it, in the files it is 14: all
  DWORD m_dwParts;
  CVector m_vScale;  // +0x0C
  CVector m_vPos;    // +0x18
  float m_afUnused[3];
};

// VTABLE: AOA_2_8_0 0x59ECE8
class CGfxKtx {
 public:
  // what kind of item the node belongs to
  enum EType {
    ceNodeDummy = 0,
    ceNodeMesh = 1,
    ceNodeLight = 2,
    ceNodeCam = 3,
    ceNodeObj = 4,
    ceNodeNone = 5
  };

  CGfxKtx(EType eType);  // 0x4FAE70
  virtual ~CGfxKtx();    // 0x4FAF40
  // moves the frame on to dwTime; false when it is there already
  virtual bool SetTime(DWORD dwTime);         // 0x4FAF70, slot 1
  void SetPos(float fX, float fY, float fZ);  // 0x4FAFA0
  void SetPos(const SGfxKey& rsKey) {
    SetPos(rsKey.m_vPos);
  }  // to a key frame's position
  void SetPos(const D3DVECTOR& rvPos) {
    SetPos(rvPos.x, rvPos.y, rvPos.z);
  }  // 0x4FBB00
  // the axes, and with bPos the position
  void SetMatrix(CMatrix* pcMatrix, bool bPos);  // 0x4FAFD0
  // empty in the exe (0x4010F0, folded)
  void SetAxes(const class CMatrix3& rcAxes);
  const CVector& GetPos() const { return (const CVector&)m_cFrame.m_vPos; }
  CVector GetOffset(const CGfxKtx* pcFrom) const {
    return GetPos() - pcFrom->GetPos();
  }
  CMatrix* GetMatrix() { return &m_cFrame; }
  void SetParent(CGfxKtx* pcNode);    // 0x4FB010
  void Copy(const CGfxKtx& rcOther);  // 0x4FB060
  void Write(CDataStream& rcStream);  // 0x4FB190
  void Read(CDataStream& rcStream);   // 0x4FB640
  void SetKeyCount(unsigned int uKeys) { m_cKeys.Set(uKeys, NULL); }
  void ClearKeys() { m_cKeys.Fill(0u); }
  void ReadOld(CDataStream& rcStream, unsigned int uVersion);  // 0x4FBBC0

  EType m_eNodeType;             // +0x04
  unsigned int m_uId;            // +0x08
  unsigned int m_uParentId;      // +0x0C
  EType m_eParentType;           // +0x10
  DWORD m_dwTime;                // +0x14 of the last SetTime
  CGfxKtx* m_pcParent;           // +0x18
  unsigned int m_uLastEventKey;  // 0 in all of the game's files
  CVarArray<SGfxKey> m_cKeys;    // +0x20
  DWORD m_dwKeysPerSecond;       // 30
  DWORD m_dwEventStartTick;
  DWORD m_dwEventEndTick;  // only build 2.7.1 sets it (0x56FDF0)
  CVector m_vPivot;        // +0x40
  CModelFrame m_cFrame;    // +0x4C
  CVector m_vVelocity;     // +0xD0
};

#if AOA_VERSION < AOA_2_9_2  // its sizes are checked in the .cpp
typedef char CGfxKtxSizeCheck[sizeof(CGfxKtx) == 0xDCu ? 1 : -1];
#endif

#endif
