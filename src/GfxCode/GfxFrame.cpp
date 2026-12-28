// Spinning frames (0x50AC70-0x50AF03; the original's file name is unknown).
#include <math.h>
#include "Dx7Api.hpp"
#include "GfxMatrix.hpp"
#include "Str.hpp"
#include "WinTypes.hpp"

#define FRAME_DEFAULT_RANGE 0.0f, 1000.0f

// FUNCTION: AOA_2_8_0 0x50AC70
// ??0CModelFrame@@QAE@XZ
CModelFrame::CModelFrame() : CMatrix(true) {
  m_dwTime = 0u;
  m_vSpeed.x = 0.0f;
  m_vSpeed.y = 0.0f;
  m_vSpeed.z = 0.0f;
  m_vCenter.x = 0.0f;
  m_vCenter.y = 0.0f;
  m_vCenter.z = 0.0f;
  m_fDist = 0.0f;
  m_fDistSpeed = 0.0f;
  m_bOrbit = false;
  m_sRange.Set(FRAME_DEFAULT_RANGE);
  m_fAccel = 0.0f;
  m_fTarget = 0.0f;
  m_fTurned = 0.0f;
  m_bAccel = false;
}

// FUNCTION: AOA_2_8_0 0x50ACC0
// ?CopyAxes@CModelFrame@@QAEXABVCFrame@@@Z
void CModelFrame::CopyAxes(const CFrame& rcFrame) {
  for (int i = 0; i < AXES; i++)
    ((SMatrixRow*)&m_vRight)[i].m_vAxis =
        ((const SMatrixRow*)&rcFrame.m_vRight)[i].m_vAxis;
}

// FUNCTION: AOA_2_8_0 0x50AD00
// ?SetSpin@CModelFrame@@QAEXMM_NM@Z
void CModelFrame::SetSpin(float fSpeed, float fAccel, bool bAccel,
                          float fTarget) {
  m_vSpeed.x = fSpeed;
  m_fAccel = fAccel;
  if (bAccel) m_fTarget = fTarget;
  m_bAccel = bAccel;
}

// Turns and moves the frame by its speeds for the time since the last call.
// FUNCTION: AOA_2_8_0 0x50AD30
// ?Update@CModelFrame@@UAEXK@Z
void CModelFrame::Update(DWORD dwNow) {
  DWORD dwElapsed = m_dwTime ? dwNow - m_dwTime : 0u;
  m_dwTime = dwNow;
  if (!dwElapsed) return;
  float fTime = dwElapsed / MS_PER_SECOND_F;
  float fAngle = fTime * m_vSpeed.x;
  if (m_bAccel) {
    if (m_vSpeed.x > 0.0f) {
      m_vSpeed.x += fTime * m_fAccel;
      if (m_fTurned < m_fTarget) {
        if (fAngle + m_fTurned > m_fTarget) fAngle = m_fTarget - m_fTurned;
      } else
        fAngle = 0.0f;
    } else {
      m_vSpeed.x -= fTime * m_fAccel;
      if (m_fTurned > m_fTarget) {
        if (fAngle + m_fTurned < m_fTarget) fAngle = m_fTarget - m_fTurned;
      } else
        fAngle = 0.0f;
    }
  }
  if (fAngle != 0.0f) {
    RotateRight(fAngle);
    m_fTurned += fAngle;
  }
  if (m_vSpeed.y != 0.0f) RotateUp(fTime * m_vSpeed.y);
  if (m_vSpeed.z != 0.0f) RotateDir(fTime * m_vSpeed.z);
  if (m_fDistSpeed != 0.0f) {
    m_fDist += fTime * m_fDistSpeed;
    if (m_fDist < m_sRange.m_fMin) m_fDist = m_sRange.m_fMin;
    if (m_fDist > m_sRange.m_fMax) m_fDist = m_sRange.m_fMax;
  }
  if (m_bOrbit) {
    D3DVECTOR* pvPos = &m_vPos;
    *pvPos = m_vCenter;
    // 2.9.2 measures the distance along the up axis
#if AOA_VERSION >= AOA_2_9_2
    *pvPos -= m_fDist * m_vUp;
#else
    *pvPos -= m_fDist * m_vDir;
#endif
  }
}
