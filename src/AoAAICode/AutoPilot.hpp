// Steers a ship or missile towards another one or a point (0x4E3DE0-0x4E4D34),
// and the turning arithmetic it uses (0x4E0E80-0x4E1520). The original file
// names are unknown (directory ..\..\Src\AoAAICode).
#ifndef AUTOPILOT_HPP
#define AUTOPILOT_HPP

#include "GfxVector.hpp"
#include "VarArray.hpp"

class CGameShip;
class CGfxObj;
class CGfxTxtWin;

// How fast to turn to face a direction.
class CTurnMath {
 public:
  CTurnMath();  // 0x4C49D0 (folded)

  // The turn rate, in degrees a second, that brings pvAhead round to pvDir;
  // above 0 turns it to pvSide. fRate is the present one.
  float GetTurnRate(const D3DVECTOR* pvDir, const D3DVECTOR* pvAhead,
                    const D3DVECTOR* pvSide, float fRate, float fAccel,
                    float fMaxRate);  // 0x4E0E80
  // Turns pcShip towards pvDir.
  void TurnShip(CGameShip* pcShip, const D3DVECTOR* pvDir);  // 0x4E1030
#if AOA_VERSION >= AOA_2_8_2
  // Rolls pcShip until its upper side points where pcTarget's does.
  void RollLike(CGameShip* pcShip, CGameShip* pcTarget);
#endif
  // Turns a frame of a model (a turret) towards pvDir.
  void TurnFrame(CGfxObj* pcGfx, const CVector& rvMaxRates,
                 const D3DVECTOR* pvDir,
                 CVector vVelocity);  // 0x4E11A0

  float m_fAngle;  // +0x00 still to turn, in radians
};

class CAutoPilot {
 public:
  CAutoPilot();  // 0x4E3E90

  float GetDist() const { return m_fDist; }
  void SetSpeed(float fSpeed) { m_fSpeed = fSpeed; }
  // the point to fly to, off the target (in its own axes)
  void SetOffset(float fX, float fY, float fZ) { m_vOffset.Set(fX, fY, fZ); }
  void SetFromEdge(bool bOn) { m_bFromEdge = bOn; }
#if AOA_VERSION >= AOA_2_8_2
  void SetRollLikeTarget(bool bOn) { m_bRollLikeTarget = bOn; }
#endif
  void SetRange(float fRange);  // 0x4E3F70
#if AOA_VERSION >= AOA_2_8_2
  // false if it was the target already
  bool SetTarget(CGameShip* pcTarget);
  void CopyGoals(const CAutoPilot* pcFrom);
#else
  void SetTarget(CGameShip* pcTarget);  // 0x4E3F80
#endif
  // turn the pilot on or off for pcShip
  void SetActive(bool bOn, CGameShip* pcShip);  // 0x4E3FD0
#if AOA_VERSION >= AOA_2_8_2
  bool IsActive() const { return m_bOn; }
#endif
#if AOA_VERSION >= AOA_2_8_2
  // fly to a point; false if it flew there already
  bool SetPos(float fX, float fY, float fZ);
#else
  void SetPos(float fX, float fY, float fZ);  // 0x4E4050 fly to a point
#endif
  bool HasArrived(float fRange);  // 0x4E4100
  void Steer(CGfxObj* pcGfxObj, float fAccel,
             CGfxObj* pcTargetGfxObj);  // 0x4E4140
  void Update(CGameShip* pcShip);       // 0x4E4BB0

  CGameShip* m_pcTarget;  // +0x00
  float m_fRange;         // +0x04 how near it wants to get
#if AOA_VERSION >= AOA_2_8_2
  bool m_bRollLikeTarget;  // +0x08 once it flies towards the target
#endif
  bool m_bFromEdge;             // +0x08 m_fRange is between the hulls
  float m_fDist;                // +0x0C to the goal
  float m_fClosing;             // +0x10 speed at which m_fDist shrinks
  float m_fEta;                 // +0x14 s until it is there
  float m_fStopTime;            // +0x18 s to come to a stop
  bool m_bClosing;              // +0x1C
  bool m_bAccelerate;           // +0x1D
  bool m_bMatch;                // +0x1E take on m_vMatch
  CVector m_vWay;               // +0x20 to the goal, one long
  float m_fWantSpeed;           // +0x2C
  CVector m_vDir;               // +0x30 to turn to
  bool m_bBrake;                // +0x3C
  CVector m_vOffset;            // +0x40
  bool m_bMeet;                 // +0x4C fly to where the target will be
  CVector m_vGoal;              // +0x50 the point, without a target
  float m_fTargetSize;          // +0x5C
  bool m_bOn;                   // +0x60
  float m_fDistLeft;            // +0x64 until m_fRange is reached
  CVector m_vMatch;             // +0x68 velocity to match
  DWORD m_dwTime;               // +0x74 when m_vVelocity was taken
  CVector m_vVelocity;          // +0x78 the pilot's own
  CVarArray<CVector> m_cGoals;  // +0x84 points to fly to in turn
  int m_iGoal;                  // +0x98 in m_cGoals
  float m_fLastTargetSpeed;     // +0x9C
  CTurnMath m_cTurn;            // +0xA0
  CGfxTxtWin* m_pcWindow;       // +0xA4 shows what the pilot works out
  unsigned int m_uFirstRow;     // +0xA8 of m_pcWindow
  float m_fSpeed;               // +0xAC the most it may fly
};
#if AOA_VERSION >= AOA_2_9_2
// The autopilot does nothing until the player flies in an arena, or in
// training has asked for the help pages.
extern bool g_bPilotAllowed;
#endif

#endif
