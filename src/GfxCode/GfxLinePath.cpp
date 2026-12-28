// Flown paths (original: D:\dv\aoa\src\GfxCode\GfxLinePath.cpp).

// the headers below need these first
#include <d3d.h>
#include <math.h>
#include "Str.hpp"
#include "WinTypes.hpp"

#include "AoAAssert.hpp"
#include "DataStream.hpp"
#include "GfxLinePath.hpp"
#line 13 "D:\\dv\\aoa\\src\\GfxCode\\GfxLinePath.cpp"

#define GFXLINEPATH_VERSION 0x10001u
#define POINTS_STEP 100u   // how the list grows
#define DEFAULT_BEND 5.0f  // degrees after which there is a new point
#define DEFAULT_MIN_LINE_LEN 1.0f
#define DEFAULT_MAX_LINE_LEN 10.0f
#define DEFAULT_SPAN 500u  // ms
#define DEFAULT_AGE 8000u  // ms that a point is kept
#if AOA_VERSION >= AOA_2_8_2
#define MIN_STEP_LEN 0.1f
#define MIN_BEND_LEN 0.02f  // a shorter step says nothing about a bend
#else
#define MIN_STEP_LEN 0.01f
#endif
#define PATH_VER_POINTS 1u  // files from this version on hold the points

// FUNCTION: AOA_2_8_0 0x510230
// ??0CGfxLinePath@@QAE@XZ
CGfxLinePath::CGfxLinePath() {
  m_cPoints.SetSimpleCopy(true);
  m_cPoints.SetGrowBy(POINTS_STEP);
  m_iLast = 0;
  m_fMinCos = (float)cos(DEFAULT_BEND * DEGREE);
  m_fMinLineLen = DEFAULT_MIN_LINE_LEN;
  m_fMaxLineLen = DEFAULT_MAX_LINE_LEN;
  m_dwMaxSpan = DEFAULT_SPAN;
  m_dwMaxAge = DEFAULT_AGE;
  m_dwLastTrim = 0u;
}

// FUNCTION: AOA_2_8_0 0x510290
// ?SetLimits@CGfxLinePath@@QAEXMK@Z
void CGfxLinePath::SetLimits(float fBend, DWORD dwMaxSpan) {
  m_fMinCos = (float)cos(fBend);
  m_dwMaxSpan = dwMaxSpan;
}

// FUNCTION: AOA_2_8_0 0x5102B0
// ?Clear@CGfxLinePath@@QAEXXZ
void CGfxLinePath::Clear() {
  m_iCur = 0;
  m_iLast = 0;
  m_cPoints.Empty();
}

// FUNCTION: AOA_2_8_0 0x5102D0
// ?Write@CGfxLinePath@@UAEXAAVCDataStream@@@Z
void CGfxLinePath::Write(CDataStream& rcStream) {
  rcStream.Write((uint32)GFXLINEPATH_VERSION);
  uint32 uCount = m_cPoints.GetCount();
  rcStream.Write(uCount);
  if (uCount != 0u) {
    for (uint32 i = 0u; i < uCount; i++) {
      SLinePathPoint& rsPoint = m_cPoints[i];
      rcStream.Write((uint32)rsPoint.m_dwTime);
      rcStream.Write((const CXYZ_f&)rsPoint.m_vPos);
    }
  }
}

// FUNCTION: AOA_2_8_0 0x5104F0
// ?Read@CGfxLinePath@@UAEXAAVCDataStream@@@Z
void CGfxLinePath::Read(CDataStream& rcStream) {
  uint32 uVersion;
  rcStream.Read(uVersion);
  if (VERSION_MAJOR(uVersion) == VERSION_MAJOR(GFXLINEPATH_VERSION)) {
    Clear();
    if (VERSION_MINOR(uVersion) >= PATH_VER_POINTS) {
      uint32 uCount;
      rcStream.Read(uCount);
      if (uCount != 0u) {
        for (uint32 i = 0u; i < uCount; i++) {
          uint32 uTime;
          CVector vPos;
          rcStream.Read(uTime);
          rcStream.Read((CXYZ_f&)vPos);
          AddPoint(vPos, uTime);
        }
      }
    }
  }
}

// FUNCTION: AOA_2_8_0 0x510740
// ?GetCountSince@CGfxLinePath@@QAEHKPAH@Z
int CGfxLinePath::GetCountSince(DWORD dwTime, int* piFirst) {
  int iCount = m_cPoints.GetCount();
  if (iCount == 0) return iCount;
  if (dwTime == 0u) {
    if (piFirst != NULL) *piFirst = 0;
    return iCount;
  }
  int iFound = 0;
  for (int i = iCount - 1; i >= 0; i--, iFound++) {
    if (m_cPoints[i].m_dwTime < dwTime) {
      if (piFirst != NULL && iFound != 0) *piFirst = i;
      return iFound + 1;
    }
  }
  if (piFirst != NULL) *piFirst = 0;
  return iCount;
}

// FUNCTION: AOA_2_8_0 0x5107C0
// ?AddPoint@CGfxLinePath@@QAEPAUSLinePathPoint@@ABVCVector@@K@Z
// vDir.y is written through a reference in the last two places; the exe reads
// it back from memory there.
SLinePathPoint* CGfxLinePath::AddPoint(const CVector& rvPos, DWORD dwTime) {
  if (dwTime - m_dwLastTrim > m_dwMaxAge / 2u) {
    int iOld = 0;
    for (uint32 i = 0u; i < m_cPoints.GetCount(); i++) {
      if (dwTime - m_cPoints[i].m_dwTime <= m_dwMaxAge) break;
      iOld++;
    }
    if (iOld > 0) m_cPoints.Remove(0, iOld - 1);
    int iCount = m_cPoints.GetCount();
    if (m_iLast >= iCount) m_iLast = iCount > 0 ? iCount - 1 : 0;
    m_dwLastTrim = dwTime;
  }

  uint32 uCount = m_cPoints.GetCount();
  if (uCount == 0u) {
    SLinePathPoint* psFirst = &m_cPoints[m_cPoints.Add(1u, NULL)];
    psFirst->m_vPos = rvPos;
    psFirst->m_vDir.Clear();
    psFirst->m_fLength = 0.0f;
    psFirst->m_dwSpan = 0u;
    psFirst->m_dwTime = dwTime;
    psFirst->m_fCos = 1.0f;
    return psFirst;
  }

  SLinePathPoint* psLast = &m_cPoints[uCount - 1u];
  CVector vDir(rvPos.x - psLast->m_vPos.x, rvPos.y - psLast->m_vPos.y,
               rvPos.z - psLast->m_vPos.z);
#if AOA_VERSION >= AOA_2_8_2
  float fMagnitude = vDir.GetLenRoot();
#else
  float fMagnitude = vDir.GetLenDot();
#endif
  if (fMagnitude < MIN_STEP_LEN) {
    psLast->m_dwSpan += dwTime - psLast->m_dwTime;
    psLast->m_dwTime = dwTime;
    return psLast;
  }

#if AOA_VERSION >= AOA_2_8_2
  bool bSameLine = false;
  if (m_iLast > 1) {
    float fLineLen = (m_cPoints[m_iLast - 1].m_vPos - rvPos).GetLenDot();
    bSameLine = fLineLen < m_fMinLineLen || fLineLen > m_fMaxLineLen;
  }
#endif

  SLinePathPoint* psNew;
  DWORD dwBefore;
  float fCos;
  float& rfY = vDir.y;
  if (m_iLast != 0) {
#line LINE_IN(300, 306, 306)
    AOA_ASSERT(fMagnitude);
    vDir /= fMagnitude;
    fCos = vDir.Dot(psLast->m_vDir);
#if AOA_VERSION >= AOA_2_8_2
    DWORD dwSpan = dwTime - psLast->m_dwTime;
    bool bNew =
        !bSameLine && ((fCos < m_fMinCos && fMagnitude > MIN_BEND_LEN) ||
                       dwSpan > m_dwMaxSpan);
#else
    bool bNew = fCos < m_fMinCos || dwTime - psLast->m_dwTime > m_dwMaxSpan;
#endif
    if (bNew) {
      dwBefore = psLast->m_dwTime;
      m_iLast = m_cPoints.Add(1u, NULL);
      psNew = &m_cPoints[m_iLast];
      psNew->m_dwTime = dwTime;
    } else {
      // still the same line: move its end
      psNew = psLast;
      SLinePathPoint* psStart = &m_cPoints[m_iLast - 1];
      dwBefore = psStart->m_dwTime;
#if AOA_VERSION >= AOA_2_8_2
      vDir.SetDiff(rvPos, psStart->m_vPos);
      fMagnitude = vDir.NormalizeNonZero();
#else
      float fX = rvPos.x - psStart->m_vPos.x;
      vDir.x = fX;
      rfY = rvPos.y - psStart->m_vPos.y;
      vDir.z = rvPos.z - psStart->m_vPos.z;
      fMagnitude = vDir.GetLenDot();
#line 339
      AOA_ASSERT(fMagnitude);
      vDir /= fMagnitude;
#endif
      fCos = vDir.Dot(psStart->m_vDir);
    }
  } else {
    dwBefore = psLast->m_dwTime;
    m_iLast = m_cPoints.Add(1u, NULL);
    psNew = &m_cPoints[m_iLast];
    psNew->m_dwTime = dwTime;
#if AOA_VERSION >= AOA_2_8_2
    vDir.SetDiff(rvPos, psLast->m_vPos);
    fMagnitude = vDir.NormalizeNonZero();
#else
    float fX = rvPos.x - psLast->m_vPos.x;
    vDir.x = fX;
    rfY = rvPos.y - psLast->m_vPos.y;
    vDir.z = rvPos.z - psLast->m_vPos.z;
    fMagnitude = vDir.GetLenDot();
#line 356
    AOA_ASSERT(fMagnitude);
    vDir /= fMagnitude;
#endif
    fCos = 1.0f;
  }
  psNew->m_vPos = rvPos;
#if AOA_VERSION >= AOA_2_8_2
  psNew->m_fLength = fMagnitude;
  psNew->m_vDir = vDir;
  psNew->m_fCos = fCos;
  psNew->m_dwSpan = dwTime - dwBefore;
#else
  psNew->m_fCos = fCos;
  psNew->m_vDir = vDir;
  psNew->m_dwSpan = dwTime - dwBefore;
  psNew->m_fLength = fMagnitude;
#endif
  return psNew;
}

// TEMPLATE: AOA_2_8_0 0x510C20
// ?Add@?$CVarArray@USLinePathPoint@@@@QAEIIPBUSLinePathPoint@@@Z
