#line 2 "D:\\dv\\aoa\\Src\\GfxCode\\GfxMat.cpp"
// Materials (original: D:\dv\aoa\Src\GfxCode\GfxMat.cpp).
#include "GfxMat.hpp"
#include "AoAAssert.hpp"
#include "DataStream.hpp"
#include "Str.hpp"
#include "WinTypes.hpp"

// Marks and versions of the stored forms (placeholder names).
#define GFXMAT_DATAID 0x8A75DA7A
#define GFXMATSTAGE_DATAID 0x7E37DA7A
#define GFXMAT_VERSION 0x10003

// FUNCTION: AOA_2_8_0 0x4FC980
// ??0CGfxMat@@QAE@PBD@Z
CGfxMat::CGfxMat(const char* pcName) {
  if (pcName) m_cName.Set(pcName);
  m_pcTarget = NULL;
  m_iLocks = 0;
  m_dwChanged = 0;
  m_uNumber = 0;
}

// FUNCTION: AOA_2_8_0 0x4FCA10
// ??1CGfxMat@@QAE@XZ
CGfxMat::~CGfxMat() {}

// FUNCTION: AOA_2_8_0 0x4FCA90
// ?Copy@CGfxMat@@QAEXABV1@@Z
void CGfxMat::Copy(const CGfxMat& rcOther) {
  m_cName = rcOther.m_cName;
  m_sData = rcOther.m_sData;
  Changed(ceAll);
  m_uNumber = rcOther.m_uNumber;
  m_cStages = rcOther.m_cStages;
}

// FUNCTION: AOA_2_8_0 0x4FCBA0
// ?SetStage@CGfxMat@@QAEPAVCGfxMatStage@@PBDJ@Z
CGfxMatStage* CGfxMat::SetStage(const char* pcName, long lStage) {
  if (lStage < 0) {
    unsigned int i;
    for (i = 0; i < m_cStages.m_uCount; i++) {
      if (m_cStages.m_pacList[i].IsFree()) {
        m_cStages.m_pacList[i].m_cName.Set(pcName);
        return &m_cStages.m_pacList[i];
      }
    }
    lStage = i;
  }
#line 64
  AOA_ASSERT(lStage <= 4);
  if (lStage >= (long)m_cStages.m_uCount) {
    long lNew = lStage - m_cStages.m_uCount + 1;
    long i = m_cStages.AddNew(lNew);
    long lEnd = i + lNew;
    for (; i < lEnd; i++) m_cStages.m_pacList[i].m_uIndex = i;
  }
  CGfxMatStage* pcStage = &m_cStages.m_pacList[lStage];
  pcStage->m_cName.Set(pcName);
  pcStage->m_dwType = 0;
  pcStage->m_uMapChannel = 0;
  return pcStage;
}

// FUNCTION: AOA_2_8_0 0x4FCC90
// ?FindStage@CGfxMat@@QAEPAVCGfxMatStage@@K@Z
CGfxMatStage* CGfxMat::FindStage(DWORD dwType) {
  for (unsigned int i = 0; i < m_cStages.m_uCount; i++)
    if (m_cStages.m_pacList[i].m_dwType == dwType)
      return &m_cStages.m_pacList[i];
  return NULL;
}

// FUNCTION: AOA_2_8_0 0x4FCCD0
// ?GetStage@CGfxMat@@QAEPAVCGfxMatStage@@I@Z
CGfxMatStage* CGfxMat::GetStage(unsigned int uStage) {
  if (uStage < m_cStages.m_uCount) return &m_cStages.m_pacList[uStage];
  return NULL;
}

// FUNCTION: AOA_2_8_0 0x4FCCF0
// ?RemoveStages@CGfxMat@@QAEXXZ
void CGfxMat::RemoveStages() { m_cStages.RemoveAll(); }

inline void CGfxMatStage::Write(CDataStream& rcStream) {
  rcStream.Write((uint32)GFXMATSTAGE_DATAID);
  rcStream.Write((uint32)GFXMAT_VERSION);
  rcStream.Write(m_cName);
  rcStream.Write((uint32)m_dwType);
  rcStream.WriteData(&m_sData, sizeof(m_sData));
  rcStream.Write(m_uIndex);
  rcStream.WriteData(&m_sBump, sizeof(m_sBump));
  rcStream.Write(m_uMapChannel);
}

// FUNCTION: AOA_2_8_0 0x4FCD30
// ?Write@CGfxMat@@QAEXAAVCDataStream@@@Z
void CGfxMat::Write(CDataStream& rcStream) {
  rcStream.Write((uint32)GFXMAT_DATAID);
  rcStream.Write((uint32)GFXMAT_VERSION);
  rcStream.Write(m_cName);
  rcStream.WriteData(&m_sData, sizeof(m_sData));
  rcStream.Write(m_uNumber);
  uint32 uStages = m_cStages.m_uCount;
  rcStream.Write(uStages);
  for (uint32 i = 0; i < uStages; i++) m_cStages.m_pacList[i].Write(rcStream);
}

// FUNCTION: AOA_2_8_0 0x4FD090
// ?Read@CGfxMat@@QAEXAAVCDataStream@@@Z
void CGfxMat::Read(CDataStream& rcStream) {
  uint32 uTemp;
  rcStream.Read(uTemp);
  if (uTemp != GFXMAT_DATAID) {
    rcStream.Rewind(sizeof(uTemp));
    ReadOld(rcStream, 0);
    return;
  }
  uint32 uVersion;
  rcStream.Read(uVersion);
  if (VERSION_MAJOR(uVersion) != VERSION_MAJOR(GFXMAT_VERSION)) {
    ReadOld(rcStream, uVersion);
    return;
  }
  m_cName.Read(rcStream);
  rcStream.ReadData(&m_sData, sizeof(m_sData));
  uVersion = VERSION_MINOR(uVersion);
  if (uVersion >= 2) rcStream.Read(m_uNumber);
  if (uVersion >= 3) {
    uint32 uStages;
    rcStream.Read(uStages);
    if (uStages)
      m_cStages.SetSize(uStages);
    else
      m_cStages.RemoveAll();
    for (uint32 i = 0; i < uStages; i++) m_cStages.m_pacList[i].Read(rcStream);
  }
  Changed(ceAll);
}

// FUNCTION: AOA_2_8_0 0x4FD3D0
// ?Changed@CGfxMat@@QAEXK@Z

// FUNCTION: AOA_2_8_0 0x4FD470
// ?ReadOld@CGfxMat@@QAE_NAAVCDataStream@@I@Z
bool CGfxMat::ReadOld(CDataStream& rcStream, uint32 uVersion) {
  if (uVersion != 0) return true;
  m_cName.Read(rcStream);
  rcStream.ReadData(&m_sData, sizeof(m_sData));
  uint32 uStages;
  rcStream.Read(uStages);
  for (uint32 i = 0; i < uStages; i++) {
    CGfxMatStage cStage(NULL);
    cStage.Read(rcStream);
  }
  Changed(ceAll);
  return true;
}

// FUNCTION: AOA_2_8_0 0x4FD670
// ??0CGfxMatStage@@QAE@PBD@Z
CGfxMatStage::CGfxMatStage(const char* pcName) {
  if (pcName) m_cName.Set(pcName);
  m_sData.m_wAmount = 100;
  m_sData.m_dwUnk04 = 0;
  m_sData.m_dwUnk08 = 0;
  m_sData.m_wUnk02 = 0;
  m_uIndex = 0;
  m_dwType = 0;
  m_sBump.m_f00 = m_sBump.m_f11 = 1.0f;
  m_sBump.m_bBySize = false;
  m_sBump.m_fMinSize = 25.0f;
  m_sBump.m_f10 = 0;
  m_sBump.m_f01 = 0;
  m_uMapChannel = 0;
}

inline void CGfxMatStage::ReadOld(CDataStream& rcStream, uint32 uVersion) {
  if (uVersion == 0) {
    m_cName.Read(rcStream);
    rcStream.ReadData(&m_sData, sizeof(m_sData));
    m_dwType = 0;
    m_uIndex = 0;
  }
}

// FUNCTION: AOA_2_8_0 0x4FD700
// ??1CGfxMatStage@@QAE@XZ
CGfxMatStage::~CGfxMatStage() {}

// FUNCTION: AOA_2_8_0 0x4FD710
// ?Read@CGfxMatStage@@QAEXAAVCDataStream@@@Z
void CGfxMatStage::Read(CDataStream& rcStream) {
  uint32 uTemp;
  rcStream.Read(uTemp);
  if (uTemp != GFXMATSTAGE_DATAID) {
    rcStream.Rewind(sizeof(uTemp));
    ReadOld(rcStream, 0);
    return;
  }
  uint32 uVersion;
  rcStream.Read(uVersion);
  if (VERSION_MAJOR(uVersion) != VERSION_MAJOR(GFXMAT_VERSION)) {
    ReadOld(rcStream, uVersion);
    return;
  }
  m_cName.Read(rcStream);
  rcStream.Read(uTemp);
  m_dwType = uTemp;
  rcStream.ReadData(&m_sData, sizeof(m_sData));
  rcStream.Read(m_uIndex);
  uVersion = VERSION_MINOR(uVersion);
  if (uVersion >= 2) rcStream.ReadData(&m_sBump, sizeof(m_sBump));
  if (uVersion >= 3) rcStream.Read(m_uMapChannel);
}

// TEMPLATE: AOA_2_8_0 0x4FDA30
// ??1?$CVarArray@VCGfxMatStage@@@@QAE@XZ
// TEMPLATE: AOA_2_8_0 0x4FDA70
// ?Remove@?$CVarArray@VCGfxMatStage@@@@QAEXJJ@Z
// TEMPLATE: AOA_2_8_0 0x4FDC00
// ?Add@?$CVarArray@VCGfxMatStage@@@@QAEIIPBVCGfxMatStage@@@Z
// FUNCTION: AOA_2_8_0 0x4FDEC0
// ??_FCGfxMatStage@@QAEXXZ
