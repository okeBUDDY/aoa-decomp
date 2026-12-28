// What flies a ship, a missile or a turret by a script
// (original directory: ..\..\Src\AoAAICode). The class names CObjectAI and
// CMissileAI come from log texts, which also call the first CPlayerAI.
#ifndef OBJECTAI_HPP
#define OBJECTAI_HPP

#include "AoAGame.h"
#include "AoA_ShipSystem.hpp"
#include "AutoPilot.hpp"
#include "LifeLinker.hpp"
#include "ShotPredictor.hpp"
#include "TargetingAI.hpp"

// The AIs give TurnTo this part of the speed they want
#define AI_SPEED_PART 0.86f
#define AI_BACK_DIST 4000u    // a target nearer than that lets it back off
#define AI_COAST_DIST 11000u  // and one nearer than that lets it coast
// The cosine of the angle to a ship may be this much below 1 where one faces
// the other
#define AI_FACING_SLACK 0.005

// what holds when a script says nothing about it
#define AI_ACQUIRE_RANGE 15000.0f
#define AI_ATTACK_THREAT 76
#define AI_HIGH_THREAT_SIGHT 0.02f
#define AI_OPEN_FIRE_SIGHT 0.2f
#define AI_DODGE_TIME 3000  // ms, like the next three
#define AI_JINK_TIME 750
#define AI_RETURN_FIRE_TIME 3000
#define AI_REACQUIRE_TIME 1000
#define AI_DODGE_PROXIMITY 3000
#define AI_WAYPOINT_SPEED 4000.0f
#define AI_TARGET_SPEED 1000.0f

class CAIScript;
class CGunSystemData;
class CGfxItemBase;
struct SAIEvent;

// The PARAMS block of a script (0x48 bytes). The members are named after the
// keywords.
struct SAIParams {
  SAIParams() { Clear(); }
  void Clear() {
    m_cInitialMode = 0;
    m_fMaxAcquireRangeSq = AI_ACQUIRE_RANGE * AI_ACQUIRE_RANGE;
    m_iAttackThreat = AI_ATTACK_THREAT;
    m_fPredictorHighThreat = AI_HIGH_THREAT_SIGHT;
    m_fPredictorOpenFire = AI_OPEN_FIRE_SIGHT;
    m_iMsToDodge = AI_DODGE_TIME;
    m_iMsToNextJink = AI_JINK_TIME;
    m_iMsToReturnFire = AI_RETURN_FIRE_TIME;
    m_iDodgeProximity = AI_DODGE_PROXIMITY;
    m_iMsToReacquire = AI_REACQUIRE_TIME;
    m_fWaypointSpeed = AI_WAYPOINT_SPEED;
    m_fTargetSpeed = AI_TARGET_SPEED;
    memset(m_adwUnused, 0, sizeof(m_adwUnused));
  }
  void Reset();  // 0x4E5260 the same out of line

  char m_cInitialMode;           // +0x00 INITIALMODE
  float m_fMaxAcquireRangeSq;    // +0x04 MAXAQUIRERANGE (squared)
  int m_iAttackThreat;           // +0x08 ATTACKIFTHREATLEVELISLESSTHAN
  float m_fPredictorHighThreat;  // +0x0C PREDICTORSITEDISTTOHIGHTHREAT
  float m_fPredictorOpenFire;    // +0x10 PREDICTORSITEDISTANCETOOPENFIRE
  int m_iMsToDodge;              // +0x14 MILLISECONDSTODODGE
  int m_iMsToNextJink;           // +0x18 MILLISECONDSTONEXTJINK
  int m_iMsToReturnFire;         // +0x1C MILLISECONDSTORETURNFIRE
  int m_iDodgeProximity;         // +0x20 PROXIMITYTOTARGETBEFOREDODGING
  int m_iMsToReacquire;          // +0x24 MILLISECONDSTOREAQUIRE
  float m_fWaypointSpeed;        // +0x28 SPEEDTOAPPROACHWAYPOINTS
  float m_fTargetSpeed;          // +0x2C SPEEDTOAPPROACHTARGETS
  DWORD m_adwUnused[6];          // +0x30
};

// A named point of a script.
struct SAIWaypoint {
  float m_fX;  // +0x00
  float m_fY;
  float m_fZ;
  CStr m_cName;  // +0x0C
};

// A point that moves.
struct SAimPoint {
  float GetPosZ() const { return m_vPos.z; }

  D3DVECTOR m_vPos;       // +0x00
  D3DVECTOR m_vVelocity;  // +0x0C
};

// What CObjectAI::GetKind returns, one for each class
#define AI_NONE 0
#define AI_ROBOT 1
#define AI_MISSILE 2
#define AI_TURRET 3
#define AI_WINGMAN 5
#define AI_SCRIPTED 6
#define AI_TORPEDO 7

// VTABLE: AOA_2_8_0 0x59E714
class CObjectAI  // 0x2B8 bytes, 0x59E714
{
 public:
  // m_sParams.m_cInitialMode, what DoTick does
  enum {
    MODE_IDLE = 0,
    MODE_JINK = 1,  // these four are the robots'
    MODE_RETURN_FIRE = 2,
    MODE_ATTACK = 3,
    MODE_WAYPOINT = 4,
    MODE_GO_HOME = 5,
    MODE_INTERCEPT = 6,
    MODE_WAIT = 7
  };

  CObjectAI();                               // 0x4E52C0
  virtual ~CObjectAI();                      // slot 0, 0x4E5520
  virtual void DoTick();                     // slot 1, 0x4E5600
  virtual int GetKind() { return AI_NONE; }  // slot 2, 0x53B720 (folded)
  virtual void SetObjectControlling(CGameShip* pcShip);  // slot 3, 0x4E59E0
  virtual void SetTarget(CGameShip* pcTarget) {
    m_pcTarget = pcTarget;
  }  // slot 4
  virtual bool ProcessEvent(SAIEvent* psEvent);  // slot 5, 0x4E6060
  // one for each mode
  virtual void TickJink() {}        // slot 6
  virtual void TickAttack() {}      // slot 7
  virtual void TickIdle() {}        // slot 8
  virtual void TickReturnFire() {}  // slot 9
  virtual void TickGoHome() {}      // slot 10
  virtual void TickWaypoint();      // slot 11, 0x4E6080
  virtual void TickIntercept();     // slot 12, 0x4E61A0
  virtual void TickWait();          // slot 13, 0x4E6220
  virtual bool UpdateTeam();        // slot 14, 0x4E59F0

#if AOA_VERSION >= AOA_2_9_2
  // flies to fRange from pcTarget
  void InitInterceptAI(CGameShip* pcTarget, float fRange);
#else
  void InitInterceptAI(CGameShip* pcTarget);  // 0x4E57B0
#endif
  void InitInterceptAI(float fSpeed, DWORD dwDelay, float fInterceptUnused,
                       const SAIWaypoint* psWaypoint);  // 0x4E5830
  CTargetingAI* Start();                                // 0x4E5950
  void SetGuess(float fX, float fY, float fZ);          // 0x4E5A40
  void SetName(const char* pcName);                     // 0x4E5A70
  // -100 to 100: how much pcShip is a danger
  int GetThreat(CGameShip* pcShip);  // 0x4E5AA0
  void TurnTo(const SAimPoint* psPoint, float fRate,
              float fSpeed);                      // 0x4E5B60
  CGameShip* AquireHostileTarget();               // 0x4E5E40
  float GetPredictorAngleCos(CGameShip* pcShip);  // 0x4E6280
  float GetPredictorAngleCos(CGfxItemBase* pcSelf,
                             CGfxItemBase* pcTgt);  // 0x4E62D0

  // how straight pcShip aims at this one
  float GetAimAtMeCos(CGameShip* pcShip) {
    if (!m_pcObjControlling->m_pcGfxObj) return 0.0f;
    if (!pcShip->m_pcGfxObj) return 0.0f;
    return GetPredictorAngleCos((CGfxItemBase*)pcShip->m_pcGfxObj,
                                (CGfxItemBase*)m_pcObjControlling->m_pcGfxObj);
  }
  void DeletePilot();  // inline in ObjectAI.cpp

  float GetAccuracy() const { return m_fAccuracy; }
  CTargetingAI* GetTargeting() { return m_pcTargeting; }

  CObjectAI* m_pcNext;            // +0x004
  int m_iUnused;                  // +0x008
  bool m_bOnTarget;               // +0x00C
  CAIScript* m_pcScript;          // +0x010
  SAIParams m_sParams;            // +0x014
  CGameShip* m_pcObjControlling;  // +0x05C
  CShipSystem* m_pcSystem;  // +0x060 the system it controls, NULL for the ship
  DWORD m_dwScanTime;       // +0x064 when to look for a target again
  int m_iTargetDist;        // +0x068
  // A way of several waypoints. Only 2.7.1 still flies one, in MODE_WAYPOINT
  // (0x555770 there): the next one once it gets farther away from this one
  // again within m_fWaypointRange, idle after the last. This build only clears
  // them.
  SAIWaypoint* m_pasWay;        // +0x06C
  unsigned int m_uWayCount;     // +0x070
  unsigned int m_uWayPlace;     // +0x074
  CTargetingAI* m_pcTargeting;  // +0x078
  // +0x07C (never set from 2.9.2 on, where the ship has the autopilot)
  CAutoPilot* m_pcPilot;
  CGameShip* m_pcTarget;   // +0x080
  float m_fECMRatio;       // +0x084
  float m_fAccuracy;       // +0x088 0 to m_fMaxAccuracy
  float m_fECMEffect;      // +0x08C
  float m_fMaxAccuracy;    // +0x090 for a missile: from the server's message
  DWORD m_dwUnusedD;       // +0x094
  float m_fBreakEvenDist;  // +0x098
  float m_fFastSpeed;      // +0x09C
  float m_fFastFactor;     // +0x0A0
  CVector m_vHome;         // +0x0A4
  float m_fHomeDist;       // +0x0B0
  CVector m_vWaypoint;     // +0x0B4
  float m_fCruiseSpeed;    // +0x0C0
  float m_fWaypointRange;  // +0x0C4 DISTANCETOWAYPOINTENGINEHAPPY
  CVector m_vGuess;        // +0x0C8 off the target's position
  DWORD m_dwWayTime;  // +0x0D4 when to look at the distance again, see m_pasWay
  DWORD m_dwWayDist;  // +0x0D8 the last distance to the waypoint
  bool m_bRemove;     // +0x0DC
  bool m_bUnusedA;    // +0x0DD
  SShipState m_sState;             // +0x0E0
  char m_szName[OBJECT_NAME_LEN];  // +0x248
  bool m_bUnusedB;                 // +0x288
  bool m_bUnusedC;                 // +0x289
  CShotPredictor* m_pcPredictor;   // +0x28C
  DWORD m_dwWaitTime;              // +0x290
  DWORD m_dwWait;                  // +0x294 ms
  float m_fInterceptUnused;        // +0x298
  SAIWaypoint m_sIntercept;        // +0x29C
  DWORD m_dwTeam;                  // +0x2B4
};

// Only does what its script says.
// VTABLE: AOA_2_8_0 0x59DCD0
class CScriptedAI : public CObjectAI  // 0x2B8 bytes
{
 public:
  virtual ~CScriptedAI() {}
  virtual void DoTick();                         // 0x4E3B10
  virtual int GetKind() { return AI_SCRIPTED; }  // 0x4B5270
};

// Flies a torpedo, which keeps going straight until its fuse goes off
// (0x59FA24; the name is from a log text).
// VTABLE: AOA_2_8_0 0x59FA24
class CTorpedoAI : public CObjectAI  // 0x2C8 bytes
{
 public:
  // CMissileSystemData::m_dwFuse of the torpedo's system
  enum EFuse { ceFuseDistance = 1, ceFuseTime = 2 };
  enum { ceMissTime = 5000 };

  CTorpedoAI();                                 // 0x568560
  virtual ~CTorpedoAI() {}                      // 0x5685D0
  virtual void DoTick();                        // 0x5687E0
  virtual int GetKind() { return AI_TORPEDO; }  // 0x5685A0

  void Launch(CGameShip* pcTorpedo, CGameShip* pcTarget);  // 0x5685E0

  DWORD m_dwLaunched;    // +0x2B8 when, 0: not yet
  bool m_bUnused;        // +0x2BC
  bool m_bAtTarget;      // +0x2BD
  DWORD m_dwFlightTime;  // +0x2C0 ms to the target
  DWORD m_dwLifeTime;    // +0x2C4 ms until it is gone
};

// Flies a missile after its target (0x59E6D0;
// D:\dv\aoa\Src\AoAAICode\Missile_AI.cpp).
// VTABLE: AOA_2_8_0 0x59E6D0
class CMissileAI : public CObjectAI  // 0x37C bytes
{
 public:
  int GetGfxItemId() const { return m_iGfxItemId; }
  CMissileAI();                                 // 0x4E4D40
  virtual ~CMissileAI();                        // 0x4E4E40
  virtual void DoTick();                        // 0x4E4EB0
  virtual int GetKind() { return AI_MISSILE; }  // 0x4E4DE0

  void Launch(DWORD dwSystemId);  // 0x4E5110

  // +0x2B8 the missile's own limits when it was new, -1: not yet known
  float m_fAccel;
  float m_fTurnAccel;   // +0x2BC
  float m_fTurnRate;    // +0x2C0
  DWORD m_dwSystemId;   // +0x2C4 the system of the target that it flies to
  int m_iGfxItemId;     // +0x2C8 of the object that shows it
  CAutoPilot m_cPilot;  // +0x2CC
};

// Flies a computer player's ship by robot_ai.scr (0x59E75C).
// VTABLE: AOA_2_8_0 0x59E75C
class CRobotAI : public CObjectAI  // 0x2D0 bytes
{
 public:
  CRobotAI();             // 0x4E6420
                          // slot 0, 0x4E6480 the compiler's own
  virtual void DoTick();  // 0x4E6490
  virtual int GetKind() { return AI_ROBOT; }  // 0x521210 (folded)
  virtual void TickJink();                    // 0x4E66A0 jinking
  virtual void TickAttack();                  // 0x4E66E0 after the target
  virtual void TickIdle();                    // 0x4E68B0
  virtual void TickReturnFire();  // 0x4E6940 hit, before it returns fire
  virtual void TickGoHome();      // 0x4E6A20 back to m_vHome

  void Jink();  // 0x4E6B10 a random turn

  // the self ship it is after
  CPlayer* GetPrey() { return m_pcObjControlling->m_pcTargetShip; }
  // the engine by the distance to the target
  void SetEngine() {
    if ((DWORD)m_iTargetDist < AI_BACK_DIST) {
      m_pcObjControlling->m_sState.m_dwControls &= ~CONTROL_FORWARD;
      m_pcObjControlling->m_sState.m_dwControls |= CONTROL_BACK;
    } else {
      if ((DWORD)m_iTargetDist < AI_COAST_DIST)
        m_pcObjControlling->m_sState.m_dwControls &= ~CONTROL_FORWARD;
      else
        m_pcObjControlling->m_sState.m_dwControls |= CONTROL_FORWARD;
      m_pcObjControlling->m_sState.m_dwControls &= ~CONTROL_BACK;
    }
  }

  int m_iThreat;          // +0x2B8 of the target
  DWORD m_dwModeTime;     // +0x2BC when to leave the mode
  DWORD m_dwDodgeTime;    // +0x2C0 when to stop dodging
  bool m_bNew;            // +0x2C4
  float m_fMaxSpeed;      // +0x2C8 the ship's own when it was new
  CPlayer* m_pcAssigned;  // +0x2CC the ship to go after, NULL: any
};

// Aims and fires a turret (0x59E7B4, 0x59E7F0). A turret is an object of its
// own, or a gun of a ship.
// VTABLE: AOA_2_8_0 0x59E7B4 CObjectAI
// VTABLE: AOA_2_8_0 0x59E7F0 CTargetSeeker
class CTurretAI : public CObjectAI,
                  public CTargetSeeker  // 0x2E8 bytes
{
 public:
  CTurretAI();            // 0x4E9410
                          // slot 0, 0x4E94C0 the compiler's own
  virtual void DoTick();  // slot 1, 0x4E9660
  virtual int GetKind() { return AI_TURRET; }            // slot 2, 0x4E9490
  virtual void SetObjectControlling(CGameShip* pcShip);  // slot 3, 0x4E9CB0
  // log text: "CTurretAI::SetTarget"; ChangeTarget is the one to call
  virtual void SetTarget(CGameShip* pcTarget);  // slot 4, 0x4E9520

  // CTargetSeeker's
  virtual bool ChangeTarget(CGameShip* pcTarget);  // slot 1, 0x4E9550
  virtual CGfxItemBase* GetGfx();                  // slot 2, 0x4E9610

  CGunSystemData* GetGun() { return (CGunSystemData*)m_pcSystem; }
  // sets m_bOnTarget by how far it still has to turn: nearer than 15 km it
  // may be up to 10 degrees off, else 2
  void CheckAim(float fDist);

  CTurnMath m_cTurn;            // +0x2D0
  CShotPredictor m_cPredictor;  // +0x2D4
  bool m_bShipGun;              // +0x2E4 a gun of a ship
#if AOA_VERSION >= AOA_2_9_2
  bool m_bTeamChosen;  // it has the enemies of the base that is nearer
#endif
};

typedef char CheckTurretAI[sizeof(CTurretAI) == 0x2E8u ? 1 : -1];

#endif
