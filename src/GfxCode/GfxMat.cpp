// Materials (original: D:\dv\aoa\Src\GfxCode\GfxMat.cpp).
#include "GfxMat.hpp"
#include "AoAAssert.hpp"
#include "DataStream.hpp"
#include "Str.hpp"
#include "WinTypes.hpp"
#line 15 "D:\\dv\\aoa\\Src\\GfxCode\\GfxMat.cpp"

// Marks and versions of the stored forms.
#define GFXMAT_DATAID 0x8A75DA7Au
#define GFXMATSTAGE_DATAID 0x7E37DA7Au
#define GFXMAT_VERSION 0x10003u
#define DEFAULT_BUMP_SIZE 25.0f
// what each version added to the file
#define MAT_VER_NUMBER 2u
#define MAT_VER_STAGES 3u
#define STAGE_VER_BUMP 2u
#define STAGE_VER_CHANNEL 3u

// FUNCTION: AOA_2_8_0 0x4FC980
// ??0CGfxMat@@QAE@PBD@Z
CGfxMat::CGfxMat(const char* pcName) {
  if (pcName) m_cName.Set(pcName);
  m_pcTarget = NULL;
  m_iLocks = 0;
  m_dwChanged = 0u;
  m_uNumber = 0u;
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
    for (i = 0u; i < m_cStages.m_uCount; i++) {
      if (m_cStages.m_pacList[i].IsFree()) {
        m_cStages.m_pacList[i].m_cName.Set(pcName);
        return &m_cStages.m_pacList[i];
      }
    }
    lStage = i;
  }
  AOA_ASSERT(lStage <= 4);
  if (lStage >= (long)m_cStages.m_uCount) {
    long lNew = lStage - m_cStages.m_uCount + 1u;
    long i = m_cStages.AddNew(lNew);
    long lEnd = i + lNew;
    for (; i < lEnd; i++) m_cStages.m_pacList[i].m_uIndex = i;
  }
  CGfxMatStage* pcStage = &m_cStages.m_pacList[lStage];
  pcStage->m_cName.Set(pcName);
  pcStage->m_dwType = 0u;
  pcStage->m_uMapChannel = 0u;
  return pcStage;
}

// FUNCTION: AOA_2_8_0 0x4FCC90
// ?FindStage@CGfxMat@@QAEPAVCGfxMatStage@@K@Z
CGfxMatStage* CGfxMat::FindStage(DWORD dwType) {
  for (unsigned int i = 0u; i < m_cStages.m_uCount; i++)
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

#if AOA_VERSION < AOA_2_9_2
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
#endif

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
  for (uint32 i = 0u; i < uStages; i++) m_cStages.m_pacList[i].Write(rcStream);
}

// FUNCTION: AOA_2_8_0 0x4FD090
// ?Read@CGfxMat@@QAEXAAVCDataStream@@@Z
void CGfxMat::Read(CDataStream& rcStream) {
  uint32 uDataId;
  rcStream.Read(uDataId);
  if (uDataId != GFXMAT_DATAID) {
    rcStream.Rewind(sizeof(uDataId));
    ReadOld(rcStream, 0u);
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
  if (uVersion >= MAT_VER_NUMBER) rcStream.Read(m_uNumber);
  if (uVersion >= MAT_VER_STAGES) {
    uint32 uStages;
    rcStream.Read(uStages);
    if (uStages)
      m_cStages.SetSize(uStages);
    else
      m_cStages.RemoveAll();
    for (uint32 i = 0u; i < uStages; i++) m_cStages.m_pacList[i].Read(rcStream);
  }
  Changed(ceAll);
}

// FUNCTION: AOA_2_8_0 0x4FD3D0
// ?Changed@CGfxMat@@QAEXK@Z

// FUNCTION: AOA_2_8_0 0x4FD470
// ?ReadOld@CGfxMat@@QAE_NAAVCDataStream@@I@Z
bool CGfxMat::ReadOld(CDataStream& rcStream, uint32 uVersion) {
#if AOA_VERSION >= AOA_2_9_2
  if (uVersion == 0u) {
    m_cName.Read(rcStream);
    rcStream.ReadData(&m_sData, sizeof(m_sData));
    uint32 uStages;
    rcStream.Read(uStages);
    for (uint32 i = 0u; i < uStages; i++) {
      CGfxMatStage cStage(NULL);
      cStage.Read(rcStream);
    }
    Changed(ceAll);
    return true;
  }
  return true;
#else
  if (uVersion != 0u) return true;
  m_cName.Read(rcStream);
  rcStream.ReadData(&m_sData, sizeof(m_sData));
  uint32 uStages;
  rcStream.Read(uStages);
  for (uint32 i = 0u; i < uStages; i++) {
    CGfxMatStage cStage(NULL);
    cStage.Read(rcStream);
  }
  Changed(ceAll);
  return true;
#endif
}

// FUNCTION: AOA_2_8_0 0x4FD670
// ??0CGfxMatStage@@QAE@PBD@Z
CGfxMatStage::CGfxMatStage(const char* pcName) {
  if (pcName) m_cName.Set(pcName);
  m_sData.m_wAmount = FULL_PERCENT;
  m_sData.m_dwUnusedA = 0u;
  m_sData.m_dwUnusedB = 0u;
  m_sData.m_wUnused = 0u;
  m_uIndex = 0u;
  m_dwType = 0u;
  m_sBump.m_f00 = m_sBump.m_f11 = 1.0f;
  m_sBump.m_bBySize = false;
  m_sBump.m_fMinSize = DEFAULT_BUMP_SIZE;
  m_sBump.m_f10 = 0;
  m_sBump.m_f01 = 0;
  m_uMapChannel = 0u;
}

#if AOA_VERSION < AOA_2_9_2
inline void CGfxMatStage::ReadOld(CDataStream& rcStream, uint32 uVersion) {
  if (uVersion == 0u) {
    m_cName.Read(rcStream);
    rcStream.ReadData(&m_sData, sizeof(m_sData));
    m_dwType = 0u;
    m_uIndex = 0u;
  }
}
#endif

// FUNCTION: AOA_2_8_0 0x4FD700
// ??1CGfxMatStage@@QAE@XZ
CGfxMatStage::~CGfxMatStage() {}

#if AOA_VERSION >= AOA_2_9_2
// FUNCTION: AOA_2_9_2 0x5507D0
// ??4CGfxMatStage@@QAEXABV0@@Z
void CGfxMatStage::operator=(const CGfxMatStage& rcOther) {
  m_cName = rcOther.m_cName;
  m_sData = rcOther.m_sData;
  m_dwType = rcOther.m_dwType;
  m_uIndex = rcOther.m_uIndex;
  m_sBump = rcOther.m_sBump;
  m_uMapChannel = rcOther.m_uMapChannel;
}

// FUNCTION: AOA_2_9_2 0x550830
// ?Write@CGfxMatStage@@QAEXAAVCDataStream@@@Z
void CGfxMatStage::Write(CDataStream& rcStream) {
  rcStream.Write((uint32)GFXMATSTAGE_DATAID);
  rcStream.Write((uint32)GFXMAT_VERSION);
  rcStream.Write(m_cName);
  rcStream.Write((uint32)m_dwType);
  rcStream.WriteData(&m_sData, sizeof(m_sData));
  rcStream.Write(m_uIndex);
  rcStream.WriteData(&m_sBump, sizeof(m_sBump));
  rcStream.Write(m_uMapChannel);
}
#endif

// FUNCTION: AOA_2_8_0 0x4FD710
// ?Read@CGfxMatStage@@QAEXAAVCDataStream@@@Z
void CGfxMatStage::Read(CDataStream& rcStream) {
  uint32 uTemp;
  rcStream.Read(uTemp);
  if (uTemp != GFXMATSTAGE_DATAID) {
    rcStream.Rewind(sizeof(uTemp));
    ReadOld(rcStream, 0u);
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
  uint32 uMinor = VERSION_MINOR(uVersion);
  if (uMinor >= STAGE_VER_BUMP) rcStream.ReadData(&m_sBump, sizeof(m_sBump));
  if (uMinor >= STAGE_VER_CHANNEL) rcStream.Read(m_uMapChannel);
}

#if AOA_VERSION >= AOA_2_9_2
// FUNCTION: AOA_2_9_2 0x5509B0
// ?ReadOld@CGfxMatStage@@QAE_NAAVCDataStream@@I@Z
bool CGfxMatStage::ReadOld(CDataStream& rcStream, uint32 uVersion) {
  if (uVersion == 0u) {
    m_cName.Read(rcStream);
    rcStream.ReadData(&m_sData, sizeof(m_sData));
    m_dwType = 0u;
    m_uIndex = 0u;
    return true;
  }
  return false;
}
#endif

// TEMPLATE: AOA_2_8_0 0x4FDA30
// ??1?$CVarArray@VCGfxMatStage@@@@QAE@XZ
// TEMPLATE: AOA_2_8_0 0x4FDA70
// ?Remove@?$CVarArray@VCGfxMatStage@@@@QAEXJJ@Z
// TEMPLATE: AOA_2_8_0 0x4FDC00
// ?Add@?$CVarArray@VCGfxMatStage@@@@QAEIIPBVCGfxMatStage@@@Z
// FUNCTION: AOA_2_8_0 0x4FDEC0
// ??_FCGfxMatStage@@QAEXXZ

#if AOA_VERSION >= AOA_2_9_2
// here and not in the header, where one more name turns functions of other
// files
typedef char CGfxMatSizeCheck
    [sizeof(CGfxMat) == 0x44u && sizeof(CGfxMatStage) == 0x3Cu ? 1 : -1];
#endif
