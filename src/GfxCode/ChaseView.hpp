// The chase camera (0xB8 bytes, ctor 0x50D830, vtable 0x59EE18). The original's
// file name is unknown.
#ifndef CHASEVIEW_HPP
#define CHASEVIEW_HPP

#include "GfxMatrix.hpp"
#include "VarArray.hpp"

// SChaseMove::m_iAxis: what the camera turns about
#define CHASE_AXIS_UP 0
#define CHASE_AXIS_RIGHT 1
#define CHASE_AXIS_DIR 2

// One turn of a scripted camera movement (0x18 bytes).
struct SChaseMove {
  int m_iAxis;      // +0x00 CHASE_AXIS_..
  float m_fLimit;   // +0x04 radians to turn, 0 for no end
  float m_fSpeed;   // +0x08 radians a second
  float m_fTurned;  // +0x0C
  DWORD m_dwWait;   // +0x10 ms to wait after the turn
  bool m_bDone;     // +0x14
};

// VTABLE: AOA_2_8_0 0x59EE18
class CChaseView : public CMatrix {
 public:
  CChaseView();
  virtual void Update(DWORD dwNow);  // 0x50DDD0, slot 0
  void Reset();                      // 0x50D8F0
  // turn at fSpeed radians a second until fLimit (0 for no end)
  void TurnYaw(float fSpeed, float fLimit);    // 0x50D940
  void TurnPitch(float fSpeed, float fLimit);  // 0x50D9A0
  void TurnRoll(float fSpeed, float fLimit);   // 0x50DA00
  void SetEye(float fX, float fY,
              float fZ);  // 0x50DA60 stops following the target
  void SetTarget(const D3DVECTOR& rvTarget) { m_vTarget = rvTarget; }
  void SetDist(float fDist, bool bFollow);  // 0x50DA90
#if AOA_VERSION >= AOA_2_9_2
  // keeps fDist within m_sRange
  void SetDistInRange(float fDist);  // 0x545E00
#endif
  void SetView(const D3DVECTOR* pvDir, const D3DVECTOR* pvUp,
               const D3DVECTOR* pvRight);  // 0x50DB10
  void AddMove(int iAxis, float fSpeed, float fLimit,
               DWORD dwWait);  // 0x50DB60
  bool Step(SChaseMove* psMove,
            float fTime);  // 0x50DCD0 true once the turn is done
  // puts the eye m_fDist behind the target
  void Follow() {
    *m_pvPos = m_vTarget;
    *m_pvPos -= m_fDist * *m_pvDir;
  }

  D3DVECTOR* m_pvRight;            // +0x44 the matrix's own rows
  D3DVECTOR* m_pvDir;              // +0x48
  D3DVECTOR* m_pvUp;               // +0x4C
  D3DVECTOR* m_pvPos;              // +0x50
  D3DVECTOR m_vTarget;             // +0x54
  float m_fPitchSpeed;             // +0x60
  float m_fYawSpeed;               // +0x64
  float m_fRollSpeed;              // +0x68
  float m_fPitchLimit;             // +0x6C
  float m_fYawLimit;               // +0x70
  float m_fRollLimit;              // +0x74
  float m_fPitchTurned;            // +0x78
  float m_fYawTurned;              // +0x7C
  float m_fRollTurned;             // +0x80
  float m_fDistSpeed;              // +0x84
  SDistRange m_sRange;             // +0x88
  DWORD m_dwTime;                  // +0x90 of the last Update
  DWORD m_dwWaited;                // +0x94 since the current move was done
  CVarArray<SChaseMove> m_cMoves;  // +0x98
  int m_iMove;                     // +0xAC the current one
  bool m_bLoop;                    // +0xB0 start the moves over at the end
  bool m_bFollow;                  // +0xB1 the eye follows the target
  float m_fDist;                   // +0xB4 from the target
};

#endif
