// The node of a model (original: D:\dv\aoa\Src\GfxCode\GfxKtx.cpp).
// clang-format off: functions change places otherwise (docs/pch.md)
#include "Str.hpp"
#include "WinTypes.hpp"
#include "AoAAssert.hpp"
#include "Dx7Api.hpp"
// clang-format on
#include "GfxKtx.hpp"
#include "DataStream.hpp"
#line 60 "D:\\dv\\aoa\\Src\\GfxCode\\GfxKtx.cpp"

// The first long of a node in a file; the low word of the second is the
// version. Files older than version 1 have KTXOBJ_DATAID_OLD and no version.
#define KTXOBJ_DATAID 0x8237u
#define KTXOBJ_DATAID_OLD 0x8236u
#define KTXOBJ_VERSION 0x10003u
#define MAX_FRAME_RATE 30u  // 3D Studio's
// what each version added to the file
#define KTX_VER_KEYS 1u
#define KTX_VER_MATRIX 3u

#if AOA_VERSION >= AOA_2_9_2
// FUNCTION: AOA_2_9_2 0x548DD0
// ??0SGfxKey@@QAE@XZ
SGfxKey::SGfxKey() { memset(this, 0, sizeof(SGfxKey)); }
#endif

// FUNCTION: AOA_2_8_0 0x4FAE70
// ??0CGfxKtx@@QAE@W4EType@0@@Z
CGfxKtx::CGfxKtx(EType eType) : m_eNodeType(eType) {
  m_dwUnusedA = 0u;
  m_dwUnusedB = 0u;
  m_uReserved = 0u;
  m_dwFramesPerSecond = MAX_FRAME_RATE;
  m_uId = KTX_NO_NODE;
  m_uParentId = KTX_NO_NODE;
  m_eParentType = ceNodeNone;
  m_pcParent = NULL;
  m_vPivot.Clear();
  m_cFrame.SetIdentity();
  m_vVelocity.Clear();
  m_cKeys.SetSimpleCopy(true);
}

// SYNTHETIC: AOA_2_8_0 0x4FAF20
// ??_GCGfxKtx@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x4FAF40
// ??1CGfxKtx@@UAE@XZ
CGfxKtx::~CGfxKtx() {}

// FUNCTION: AOA_2_8_0 0x4FAF70
// ?SetTime@CGfxKtx@@UAE_NK@Z
bool CGfxKtx::SetTime(DWORD dwTime) {
  if (dwTime == m_dwTime) return false;
  m_cFrame.Update(dwTime);
  m_dwTime = dwTime;
  return true;
}

// FUNCTION: AOA_2_8_0 0x4FAFA0
// ?SetPos@CGfxKtx@@QAEXMMM@Z
void CGfxKtx::SetPos(float fX, float fY, float fZ) {
  m_cFrame.m_vPos.x = fX;
  m_cFrame.m_vPos.y = fY;
  m_cFrame.m_vPos.z = fZ;
}

// FUNCTION: AOA_2_8_0 0x4FAFD0
// ?SetMatrix@CGfxKtx@@QAEXPAVCMatrix@@_N@Z
void CGfxKtx::SetMatrix(CMatrix* pcMatrix, bool bPos) {
  m_cFrame.CopyAxes(*pcMatrix);
#if AOA_VERSION >= AOA_2_9_2
  if (bPos)
    m_cFrame.PutPos(pcMatrix->m_vPos.x, pcMatrix->m_vPos.y, pcMatrix->m_vPos.z);
#else
  if (bPos) SetPos(pcMatrix->m_vPos.x, pcMatrix->m_vPos.y, pcMatrix->m_vPos.z);
#endif
}

// FUNCTION: AOA_2_8_0 0x4FB010
// ?SetParent@CGfxKtx@@QAEXPAV1@@Z
void CGfxKtx::SetParent(CGfxKtx* pcNode) {
  AOA_ASSERT(pcNode);
  m_pcParent = pcNode;
  m_uParentId = pcNode->m_uId;
  m_eParentType = pcNode->m_eNodeType;
}

// FUNCTION: AOA_2_8_0 0x4FB060
// ?Copy@CGfxKtx@@QAEXABV1@@Z
void CGfxKtx::Copy(const CGfxKtx& rcOther) {
  m_eNodeType = rcOther.m_eNodeType;
  m_uId = rcOther.m_uId;
  m_uParentId = rcOther.m_uParentId;
  m_eParentType = rcOther.m_eParentType;
  m_uReserved = rcOther.m_uReserved;
  m_vPivot = rcOther.m_vPivot;
  m_cKeys = rcOther.m_cKeys;
  m_dwFramesPerSecond = rcOther.m_dwFramesPerSecond;
  m_cFrame = rcOther.m_cFrame;
  m_vVelocity = rcOther.m_vVelocity;
}

// FUNCTION: AOA_2_8_0 0x4FB190
// ?Write@CGfxKtx@@QAEXAAVCDataStream@@@Z
void CGfxKtx::Write(CDataStream& rcStream) {
  rcStream.Write((uint32)KTXOBJ_DATAID);
  rcStream.Write((uint32)KTXOBJ_VERSION);
  rcStream.Write((uint32)m_eNodeType);
  if (m_pcParent) {
    rcStream.Write(m_pcParent->m_uId);
    rcStream.Write((uint32)m_pcParent->m_eNodeType);
  } else {
    rcStream.Write(m_uParentId);
    rcStream.Write((uint32)m_eParentType);
  }
  rcStream.Write(m_uReserved);
  rcStream.Write((const CXYZ_f&)m_vPivot);
  rcStream.Write(m_cKeys.m_uCount);
  if (m_cKeys.m_uCount)
    rcStream.WriteData(m_cKeys.m_pacList, m_cKeys.m_uCount * sizeof(SGfxKey));
  rcStream.Write(m_uId);
  rcStream.Write((const CMatrix_f&)(const CMatrix&)m_cFrame);
}

// FUNCTION: AOA_2_8_0 0x4FB520
// ?Write@CDataStream@@QAEXABUCXYZ_f@@@Z
// FUNCTION: AOA_2_8_0 0x4FB5B0
// ?Write@CDataStream@@QAEXABUCMatrix_f@@@Z

// FUNCTION: AOA_2_8_0 0x4FB640
// ?Read@CGfxKtx@@QAEXAAVCDataStream@@@Z
void CGfxKtx::Read(CDataStream& rcStream) {
  // two older forms
  uint32 uTemp;
  rcStream.Read(uTemp);
  if (uTemp == KTXOBJ_DATAID_OLD) {
    ReadOld(rcStream, 0u);
    return;
  }
#line 358
  AOA_ASSERT(uTemp == KTXOBJ_DATAID);
  uint32 uVersion;
  rcStream.Read(uVersion);
  if (VERSION_MAJOR(uVersion) != VERSION_MAJOR(KTXOBJ_VERSION)) {
    ReadOld(rcStream, uVersion);
    return;
  }
  rcStream.Read(uTemp);
#line 373
  AOA_ASSERT(m_eNodeType == (EType)uTemp);
  // what it hangs on
  rcStream.Read(m_uParentId);
  rcStream.Read(uTemp);
  m_eParentType = (EType)uTemp;
  rcStream.Read(m_uReserved);
  rcStream.Read((CXYZ_f&)m_vPivot);
  rcStream.Read(uTemp);
  // its places in time; it begins at the first
  uint32 uKeys = uTemp;
#if AOA_VERSION >= AOA_2_9_2
  m_cKeys.SetSize(uKeys);
#else
  m_cKeys.RemoveAll();
  m_cKeys.AddNew(uKeys);
#endif
  for (uint32 i = 0u; i < uTemp; i++)
    rcStream.ReadData(&m_cKeys.m_pacList[i], sizeof(SGfxKey));
  m_vVelocity.Clear();
  m_cFrame.SetIdentity();
  if (uTemp) {
    SGfxKey* psKey = m_cKeys.m_pacList;
    m_cFrame.SetQuaternion(psKey->m_fRotW, psKey->m_fRotX, psKey->m_fRotY,
                           psKey->m_fRotZ);
    SetPos(m_cKeys.m_pacList->m_vPos);
  }
  // later versions added more at the end
  uVersion = VERSION_MINOR(uVersion);
  if (uVersion > KTX_VER_KEYS) rcStream.Read(m_uId);
  if (uVersion >= KTX_VER_MATRIX) {
    CMatrix cMatrix(true);
    rcStream.Read((CMatrix_f&)cMatrix);
    SetMatrix(&cMatrix, true);
  }
}

// FUNCTION: AOA_2_8_0 0x4FBB00
// ?SetPos@CGfxKtx@@QAEXABU_D3DVECTOR@@@Z
// FUNCTION: AOA_2_8_0 0x4FBB30
// ?Read@CDataStream@@QAEXAAUCMatrix_f@@@Z

// FUNCTION: AOA_2_8_0 0x4FBBC0
// ?ReadOld@CGfxKtx@@QAEXAAVCDataStream@@I@Z
void CGfxKtx::ReadOld(CDataStream& rcStream, uint32 uVersion) {
  if (uVersion != 0u) return;
  uint32 uTemp;
  rcStream.Read(uTemp);
#line 437
  AOA_ASSERT(m_eNodeType == (EType)uTemp);
  rcStream.Read(m_uParentId);
  rcStream.Read(uTemp);
  m_eParentType = (EType)uTemp;
  rcStream.Read(m_uReserved);
  rcStream.Read((CXYZ_f&)m_vPivot);
  m_vVelocity.x = 0;
  m_vVelocity.y = 0;
  m_vVelocity.z = 0;
  m_cFrame.SetIdentity();
  rcStream.Read(uTemp);
  CVarArray<SGfxOldKey> cOldKeys(true);
#if AOA_VERSION >= AOA_2_9_2
  cOldKeys.SetSize(uTemp);
#else
  cOldKeys.RemoveAll();
  cOldKeys.AddNew(uTemp);
#endif
  if (uTemp) {
    rcStream.ReadData(cOldKeys.m_pacList, uTemp * sizeof(SGfxOldKey));
    SetKeyCount(uTemp);
    ClearKeys();
    for (uint32 i = 0u; i < uTemp; i++) {
      m_cKeys.m_pacList[i].m_vPos = cOldKeys.m_pacList[i].m_vPos;
      m_cKeys.m_pacList[i].m_vScale = cOldKeys.m_pacList[i].m_vScale;
      m_cKeys.m_pacList[i].m_dwParts = cOldKeys.m_pacList[i].m_dwParts;
      m_cKeys.m_pacList[i].m_dwUnused = cOldKeys.m_pacList[i].m_dwUnused;
      m_cKeys.m_pacList[i].m_dwTime = cOldKeys.m_pacList[i].m_dwTime;
    }
#if AOA_VERSION >= AOA_2_9_2
    SetPos(m_cKeys.m_pacList->m_vPos);
#else
    SetPos(m_cKeys.m_pacList[0]);
#endif
  } else
    m_cKeys.RemoveAll();
}

// (one of the empty functions folded at 0x4010F0)
void CGfxKtx::SetAxes(const CMatrix3& rcAxes) {}

// TEMPLATE: AOA_2_8_0 0x4FC020
// ?Set@?$CVarArray@USGfxKey@@@@QAEXIPBUSGfxKey@@@Z
// TEMPLATE: AOA_2_8_0 0x4FC060
// ?Remove@?$CVarArray@USGfxKey@@@@QAEXJJ@Z
// TEMPLATE: AOA_2_8_0 0x4FC160
// ?Fill@?$CVarArray@USGfxKey@@@@QAEXE@Z
// TEMPLATE: AOA_2_8_0 0x4FC1A0
// ?Add@?$CVarArray@USGfxKey@@@@QAEIIPBUSGfxKey@@@Z
// TEMPLATE: AOA_2_8_0 0x4FC350
// ?Add@?$CVarArray@USGfxOldKey@@@@QAEIIPBUSGfxOldKey@@@Z
// TEMPLATE: AOA_2_8_0 0x469FA0
// ?Remove@?$CVarArray@USGfxOldKey@@@@QAEXJJ@Z

#if AOA_VERSION >= AOA_2_9_2
// here and not in the header, where one more name turns functions of other
// files
typedef char CGfxKtxSizeCheck[sizeof(CGfxKtx) == 0xDCu ? 1 : -1];
#endif
