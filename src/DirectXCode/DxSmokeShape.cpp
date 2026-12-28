// The shapes of the .sfx effects: where particles start and what pushes them
// (DirectXCode, 0x5466E0-0x54837F; no assert names the file).
#include <d3d.h>
#include <math.h>
#include "AoA_Notify.hpp"
#include "DxSmokeEmitter.hpp"
#include "Str.hpp"
#include "WinTypes.hpp"

#include "Random.hpp"

#define DEFAULT_SHAPE_OUTER_SIZE 30.0f
#define DEGREES_PER_HALF_TURN 180.0f
// what each version added to the file
#define SHAPE_VER_NAME 2u
#define SHAPE_VER_FALLOFF 3u
#define SHAPE_VER_KEYS 4u
#if AOA_VERSION >= AOA_2_9_2
// SYNTHETIC: AOA_2_9_2 0x57B620
// $E
// SYNTHETIC: AOA_2_9_2 0x57B630
// $E
static CRandom s_cRandom;
#else
extern CRandom* g_pcRandom;  // 0x5E34EC
#endif
// GLOBAL: AOA_2_8_0 0x5DE434
unsigned int CFxShapeList::s_uNextShape = 1u;

// FUNCTION: AOA_2_8_0 0x5466E0
// ??0CFxShape@@QAE@XZ
CFxShape::CFxShape() : m_cKeys(true) {
#if AOA_VERSION < AOA_2_9_2
  const float fDefault = 1.0f;
#endif
  m_vPos.Clear();
  m_vDir.Set(0.0f, 1.0f, 0.0f);
  m_vSpeed.Clear();
#if AOA_VERSION >= AOA_2_9_2
  m_fStrength = 1.0f;
  m_vFalloff.SetAll(1.0f);
#else
  m_fStrength = fDefault;
  m_vFalloff.SetAll(fDefault);
#endif
  m_vInner.Clear();
  m_vOuter.SetAll(DEFAULT_SHAPE_OUTER_SIZE);
  m_vUnusedScale.Set(1.0f, 1.0f, 0.2f);
  m_vWorldDir = m_vDir;
  m_vWorldPos = m_vPos;
  m_cMatrix.SetIdentity();
  m_cFrame.SetIdentity();
  m_cWorld.SetIdentity();
  m_cKeys.Add(SFxKey(0.0f, 1.0f));
}

// FUNCTION: AOA_2_8_0 0x546950
// ??4CFxShape@@QAEXABV0@@Z
void CFxShape::operator=(const CFxShape& rcOther) {
  m_fStrength = rcOther.m_fStrength;
  m_vFalloff = rcOther.m_vFalloff;
  m_vInner = rcOther.m_vInner;
  m_vOuter = rcOther.m_vOuter;
  m_vUnusedScale = rcOther.m_vUnusedScale;
  m_vSpeed = rcOther.m_vSpeed;
  m_cMatrix = rcOther.m_cMatrix;
  m_cFrame = rcOther.m_cFrame;
  m_cWorld = rcOther.m_cWorld;
  m_vPos = rcOther.m_vPos;
  const CVector& rvDir = rcOther.m_vDir;
  m_vDir = rvDir;
  m_cKeys = rcOther.m_cKeys;
#if AOA_VERSION >= AOA_2_9_2
  SetMatrix(&m_cMatrix);
#else
  UpdateWorld();
#endif
}

// FUNCTION: AOA_2_8_0 0x546B70
// ?Scale@CFxShape@@QAEXM@Z
void CFxShape::Scale(float fScale) {
  m_fStrength *= fScale;
  m_vFalloff *= fScale;
  m_vInner *= fScale;
  m_vOuter *= fScale;
  m_vSpeed *= fScale;
  m_vPos *= fScale;
  for (unsigned int i = 0u; i < m_cKeys.m_uCount; i++)
    m_cKeys[i].m_fValue *= fScale;
}

// how far ahead a point beside the axis is on the edge of a cone
static inline float GetConeDist(float fX, float fY, float fAngle) {
  return sqrtf(fX * fX + fY * fY) /
         (float)tan(fAngle * (PI_CUT_OFF / DEGREES_PER_HALF_TURN));
}

// FUNCTION: AOA_2_8_0 0x546C50
// ?Spread@CFxShape@@QAEXPAUSFxParticle@@M@Z
void CFxShape::Spread(SFxParticle* psParticle, float fAngle) {
#if AOA_VERSION >= AOA_2_9_2
  float fAside = s_cRandom.Ran1() - 0.5f;
  float fUpward = s_cRandom.Ran1() - 0.5f;
#else
  float fAside = g_pcRandom->Ran1() - 0.5f;
  float fUpward = g_pcRandom->Ran1() - 0.5f;
#endif
  CVector& rvDir = psParticle->m_vDir;
  float fDist = GetConeDist(fUpward, fAside, fAngle);
  CVector vSide(-m_vWorldDir.x, m_vWorldDir.z, m_vWorldDir.y);
  CVector vUp;
  vUp.Cross(m_vWorldDir, vSide);
  rvDir = m_vWorldDir * fDist + vSide * fAside + vUp * fUpward;
  rvDir.Normalize();
}

// FUNCTION: AOA_2_8_0 0x546EE0
// ?Push@CFxShape@@QAE_NKMPAUSFxParticle@@M@Z
bool CFxShape::Push(DWORD dwTime, float fAt, SFxParticle* psParticle,
                    float fDrag) {
  m_fStrength = GetKeyValue(m_cKeys, fAt, 0.0f);
  if (m_fStrength == 0.0f ||
      (m_vInner.x > m_vOuter.x || m_vInner.y > m_vOuter.y ||
       m_vInner.z > m_vOuter.z))
    return false;
#if AOA_VERSION >= AOA_2_9_2
  s_cRandom.Ran1();
#else
  g_pcRandom->Ran1();
#endif
  // full strength in the inner box, then less and less up to the outer one
  float fDistX = ABS(psParticle->m_vPos.x - m_vWorldPos.x);
  float fDistY = ABS(psParticle->m_vPos.y - m_vWorldPos.y);
  float fDistZ = ABS(psParticle->m_vPos.z - m_vWorldPos.z);
  float fX = 1.0f;
  if (m_vFalloff.x != 0.0f && fDistX >= m_vInner.x)
    fX =
        1.0f - (fDistX - m_vInner.x) * m_vFalloff.x / (m_vOuter.x - m_vInner.x);
  float fY = 1.0f;
  if (m_vFalloff.y != 0.0f && fDistY >= m_vInner.y)
    fY =
        1.0f - (fDistY - m_vInner.y) * m_vFalloff.y / (m_vOuter.y - m_vInner.y);
  float fZ = 1.0f;
  if (m_vFalloff.z != 0.0f && fDistZ >= m_vInner.z)
    fZ =
        1.0f - (fDistZ - m_vInner.z) * m_vFalloff.z / (m_vOuter.z - m_vInner.z);
  if (fX < 0.0f) fX = 0.0f;
  if (fY < 0.0f) fY = 0.0f;
  if (fZ < 0.0f) fZ = 0.0f;
  // it has to be inside along all three axes
  float fOldX = fX;
  float fOldY = fY;
  fX *= fZ * fY;
  fY *= fOldX * fZ;
  fZ *= fOldY * fOldX;
  if (fX == 0.0f && fY == 0.0f && fZ == 0.0f) return false;
  // move it, and let it fly that way from now on
  CVector vPush = psParticle->m_vDir;
  float fScale = dwTime * m_fStrength / MS_PER_SECOND_F;
  fScale *= fDrag;
  vPush.x *= fScale * fX;
  vPush.y *= fScale * fY;
  vPush.z *= fScale * fZ;
  if (dwTime) {
    psParticle->m_vPos += vPush;
    psParticle->m_vDir = vPush;
    psParticle->m_vDir.Normalize();
  }
  return true;
}

#if AOA_VERSION >= AOA_2_9_2
// FUNCTION: AOA_2_9_2 0x57C360
// ?PushAway@CFxShape@@QAE_NKMPAUSFxParticle@@M@Z
bool CFxShape::PushAway(DWORD dwTime, float fAt, SFxParticle* psParticle,
                        float fDrag) {
  m_fStrength = GetKeyValue(m_cKeys, fAt, 0.0f);
  if (m_fStrength == 0.0f ||
      (m_vInner.x > m_vOuter.x || m_vInner.y > m_vOuter.y ||
       m_vInner.z > m_vOuter.z))
    return false;
  s_cRandom.Ran1();
  // full strength in the inner box, then less and less up to the outer one
  float fDistX = ABS(psParticle->m_vPos.x - m_vWorldPos.x);
  float fDistY = ABS(psParticle->m_vPos.y - m_vWorldPos.y);
  float fDistZ = ABS(psParticle->m_vPos.z - m_vWorldPos.z);
  float fX = 1.0f;
  float fY = 1.0f;
  float fZ = 1.0f;
  if (m_vFalloff.x != 0.0f && fDistX >= m_vInner.x)
    fX =
        1.0f - (fDistX - m_vInner.x) * m_vFalloff.x / (m_vOuter.x - m_vInner.x);
  if (m_vFalloff.y != 0.0f && fDistY >= m_vInner.y)
    fY =
        1.0f - (fDistY - m_vInner.y) * m_vFalloff.y / (m_vOuter.y - m_vInner.y);
  if (m_vFalloff.z != 0.0f && fDistZ >= m_vInner.z)
    fZ =
        1.0f - (fDistZ - m_vInner.z) * m_vFalloff.z / (m_vOuter.z - m_vInner.z);
  if (fX < 0.0f) fX = 0.0f;
  if (fY < 0.0f) fY = 0.0f;
  if (fZ < 0.0f) fZ = 0.0f;
  // it has to be inside along all three axes
  float fOldX = fX;
  float fOldY = fY;
  fX *= fZ * fY;
  fY *= fOldX * fZ;
  fZ *= fOldY * fOldX;
  if (fX == 0.0f && fY == 0.0f && fZ == 0.0f) return false;
  CVector vPush = m_vWorldDir;
  float fScale = dwTime * m_fStrength / MS_PER_SECOND_F;
  fScale *= fDrag;
  vPush.x *= fScale * fX;
  vPush.y *= fScale * fY;
  vPush.z *= fScale * fZ;
  if (dwTime) psParticle->m_vPos += vPush;
  return true;
}
#endif

// FUNCTION: AOA_2_8_0 0x5472C0
// ?SetPos@CFxShape@@QAEXMMM@Z
void CFxShape::SetPos(float fX, float fY, float fZ) {
  CVector& rvWorldPos = m_vWorldPos;
  CVector& rvWorldDir = m_vWorldDir;
  CFxMatrix& rcMatrix = m_cMatrix;
  CVector& rvPos = m_vPos;
  rvPos.Set(fX, fY, fZ);
#if AOA_VERSION >= AOA_2_9_2
  SetMatrix(&m_cMatrix);
#else

  // the steps of UpdateWorld
  rvWorldPos = m_vPos;
  rvWorldDir = m_vDir;
  m_cWorld = m_cFrame;
  m_cMatrix.Rotate(&m_vWorldPos);
  rcMatrix.Move(&m_vWorldPos);
  rcMatrix.TransformDir(&m_vWorldDir);
  for (int i = 0; i < ceFrameAxes; i++) {
    CVector* pvAxis = (CVector*)&((SMatrixRow*)&m_cWorld)[i].m_vAxis;
    m_cMatrix.TransformAxis(pvAxis, false);
  }
#endif
}

// FUNCTION: AOA_2_8_0 0x547480
// ?SetDir@CFxShape@@QAEXMMM@Z
void CFxShape::SetDir(float fX, float fY, float fZ) {
#if AOA_VERSION >= AOA_2_9_2
  m_vDir.Set(fX, fY, fZ);
#else
  m_vDir.Set(fX, fY, fZ);
#endif
  m_vDir.Normalize();
#if AOA_VERSION >= AOA_2_9_2
  const CVector& rvDir = m_vDir;
  CMatrix& rcFrame = m_cFrame;
  rcFrame.m_vUp = m_vDir;
  ((CVector&)rcFrame.m_vDir).Set(-m_vDir.x, m_vDir.z, rvDir.y);
  CVector& rvRight = (CVector&)rcFrame.m_vRight;
  rvRight.Cross(rcFrame.m_vDir, rcFrame.m_vUp);
  const CMatrix* pcMatrix = &m_cMatrix;
  SetMatrix(pcMatrix);
#else
  UpdateWorld();
#endif
}

// FUNCTION: AOA_2_8_0 0x5475F0
// ?Turn@CFxShape@@QAEXAAVCMatrix@@@Z
void CFxShape::Turn(CMatrix& rcMatrix) {
  ((CFxMatrix&)rcMatrix).Rotate(&m_vDir);
#if AOA_VERSION >= AOA_2_9_2
  for (int i = 0; i < ceFrameAxes; i++)
    ((CFxMatrix&)rcMatrix)
        .Rotate((CVector*)&((SMatrixRow*)&m_cFrame)[i].m_vAxis);
  SetMatrix(&m_cMatrix);
#else
  for (int i = 0; i < ceFrameAxes; i++)
    ((CFxMatrix&)rcMatrix)
        .TurnAxis((CVector*)&((SMatrixRow*)&m_cFrame)[i].m_vAxis);
  UpdateWorld();
#endif
}

// FUNCTION: AOA_2_8_0 0x547770
// ?SetMatrix@CFxShape@@QAEXPBVCMatrix@@@Z
void CFxShape::SetMatrix(const CMatrix* pcMatrix) {
  // [0], since with *pcMatrix it is so short that VC6 expands it in Read
  m_cMatrix = pcMatrix[0];
  UpdateWorld();
}

#define FX_SHAPE_MAGIC 0x80D1DA7Au
#define FX_SHAPE_LIST_MAGIC 0x8D85DA7Au
#define FX_SHAPE_VERSION 0x10000u

// FUNCTION: AOA_2_8_0 0x5478E0
// ?Read@CFxShape@@QAE_NPAVCDataStream@@@Z
bool CFxShape::Read(CDataStream* pcStream) {
  unsigned int uMagic;
  pcStream->Read(uMagic);
  if (uMagic != FX_SHAPE_MAGIC) {
    pcStream->Rewind(sizeof(uMagic));
    return false;
  }
  unsigned int uVersion;
  pcStream->Read(uVersion);
#if AOA_VERSION >= AOA_2_9_2
  if (VERSION_MAJOR(uVersion) != FX_SHAPE_VERSION)
    return ReadOther(pcStream, uVersion);
#else
  if (VERSION_MAJOR(uVersion) != FX_SHAPE_VERSION) {
    pcStream->SkipBlock();
    return false;
  }
#endif
#if AOA_VERSION >= AOA_2_9_2
  pcStream->Skip(sizeof(unsigned int));  // the size
#else
  unsigned int uSize;
  pcStream->Read(uSize);
#endif
  pcStream->Read((CXYZ_f&)m_vPos);
  pcStream->ReadDir((CXYZ_f&)m_vDir);
  m_vDir.NormalizeLen();
  const CVector& rvDir = m_vDir;
#if AOA_VERSION >= AOA_2_9_2
  m_cFrame.m_vUp = m_vDir;
  ((CVector&)m_cFrame.m_vDir).Set(-m_vDir.x, m_vDir.z, rvDir.y);
  ((CVector&)m_cFrame.m_vRight).Cross(m_cFrame.m_vDir, m_cFrame.m_vUp);
#else
  m_cFrame.m_vUp = m_vDir;
  ((CVector&)m_cFrame.m_vDir).Set(-m_vDir.x, m_vDir.z, rvDir.y);
  ((CVector&)m_cFrame.m_vRight).Cross(m_cFrame.m_vUp, m_cFrame.m_vDir);
#endif
  pcStream->Read(m_fStrength);
  float fFalloff;
  pcStream->Read(fFalloff);
  if (fFalloff != 0.0f)
#if AOA_VERSION >= AOA_2_9_2
    m_vFalloff.Set(fFalloff, fFalloff, fFalloff);
#else
    m_vFalloff.SetAll(fFalloff);
#endif

  pcStream->Read((CXYZ_f&)m_vInner);
  pcStream->Read((CXYZ_f&)m_vOuter);
  pcStream->Read((CXYZ_f&)m_vUnusedScale);
  unsigned int uMinor = VERSION_MINOR(uVersion);
  if (uMinor >= SHAPE_VER_NAME) pcStream->Read(m_cName);
  if (uMinor >= SHAPE_VER_FALLOFF) pcStream->Read((CXYZ_f&)m_vFalloff);
  if (uMinor >= SHAPE_VER_KEYS) {
    unsigned int uCount;
    pcStream->Read(uCount);
    if (uCount) {
      m_cKeys.Set(uCount, NULL);
#if AOA_VERSION >= AOA_2_9_2
      pcStream->ReadData(&m_cKeys[0u], m_cKeys.m_uCount * sizeof(SFxKey));
#else
      pcStream->ReadData(m_cKeys.m_pacList, m_cKeys.m_uCount * sizeof(SFxKey));
#endif
    } else
#if AOA_VERSION >= AOA_2_9_2
      m_cKeys.Remove(-1, -1);
#else
      m_cKeys.RemoveAll();
#endif
  } else {
    m_cKeys.Empty();
    m_cKeys.Add(SFxKey(0.0f, m_fStrength));
  }
  SetMatrix(&m_cMatrix);
  return true;
}

#if AOA_VERSION >= AOA_2_9_2
// Folded with CFxShapeList's in the exe.
bool CFxShape::ReadOther(CDataStream* pcStream, unsigned int uVersion) {
  pcStream->SkipBlock();
  return false;
}

#endif
// FUNCTION: AOA_2_8_0 0x547D60
// ?Read@CDataStream@@QAEXAAUCXYZ_f@@@Z

#if AOA_VERSION < AOA_2_9_2
// reads the version; skips the rest of the block if it isn't ours
static inline bool ReadVersion(CDataStream* pcStream, unsigned int& ruVersion) {
  pcStream->Read(ruVersion);
  if (VERSION_MAJOR(ruVersion) != FX_SHAPE_VERSION) {
    pcStream->SkipBlock();
    return false;
  }
  return true;
}
#endif

// FUNCTION: AOA_2_8_0 0x547DF0
// ?Read@CFxShapeList@@QAE_NPAVCDataStream@@@Z
bool CFxShapeList::Read(CDataStream* pcStream) {
  unsigned int uMagic;
  pcStream->Read(uMagic);
  if (uMagic != FX_SHAPE_LIST_MAGIC) {
    pcStream->Rewind(sizeof(uMagic));
    return false;
  }
  unsigned int uVersion;
#if AOA_VERSION >= AOA_2_9_2
  pcStream->Read(uVersion);
  if (VERSION_MAJOR(uVersion) != FX_SHAPE_VERSION)
    return ReadOther(pcStream, uVersion);
#else
  if (!ReadVersion(pcStream, uVersion)) return false;
#endif
  unsigned int uSize;
  pcStream->Read(uSize);
  unsigned int uCount;
  pcStream->Read(uCount);
#if AOA_VERSION >= AOA_2_9_2
  CLinkIDList<CFxShape, unsigned int>::RemoveAll();
#else
  RemoveAll();
#endif
  for (unsigned int i = 0u; i < uCount; i++) {
    AddShape()->Read(pcStream);
  }
  return true;
}

#if AOA_VERSION >= AOA_2_9_2
// FUNCTION: AOA_2_9_2 0x57CDE0
// ?ReadOther@CFxShapeList@@QAE_NPAVCDataStream@@I@Z
bool CFxShapeList::ReadOther(CDataStream* pcStream, unsigned int uVersion) {
  pcStream->SkipBlock();
  return false;
}
#endif

// TEMPLATE: AOA_2_8_0 0x5480F0
// ?AddNode@?$CLinkIDList@VCFxShape@@I@@QAEPAV?$CLinkIDNode@VCFxShape@@I@@XZ

// SYNTHETIC: AOA_2_8_0 0x548250
// SYNTHETIC: AOA_2_9_2 0x57CEB0
// ??_G?$CLinkIDNode@VCFxShape@@I@@UAEPAXI@Z
// VTABLE: AOA_2_8_0 0x59F56C
// class CLinkIDNode<CFxShape, unsigned int>

// emitted here from headers
// FUNCTION: AOA_2_8_0 0x41DED0
// ?GetLengthSq@CVector@@QBEMXZ
// FUNCTION: AOA_2_8_0 0x5413C0
// ??1CFxShape@@QAE@XZ

// Folded with 0x5386C0 in the exe.
CFxShapeList::CFxShapeList() { m_pcCurrent = NULL; }

#if AOA_VERSION >= AOA_2_9_2
// Folded with 0x5691D0, CDxObjMgr's, in the exe.
void CFxShapeList::RemoveAll() {
  CLinkIDList<CFxShape, unsigned int>::RemoveAll();
  m_pcCurrent = NULL;
}
#endif

// only in 2.9.2 at a place of their own
// FUNCTION: AOA_2_9_2 0x57C710
// ?SetPos@CFxShape@@QAEXMMM@Z
