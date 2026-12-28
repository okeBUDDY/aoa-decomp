// Flies a computer player's fighter after one ship and shoots at it with its
// guns (0x4E3F00-0x4E4A00 of 2.8.2, D:\dv\aoa\src\AoAAICode\FighterAI.cpp).
// 2.8.0 has nothing of it.
#ifndef FIGHTERAI_HPP
#define FIGHTERAI_HPP

#include "ChatListener.h"
#include "GfxLinePath.hpp"
#include "ObjectAI.hpp"
#include "ShotPredictor.hpp"

#define AI_FIGHTER 4

class CFighterAI : public CObjectAI, public IChatListener {
 public:
  // m_cMode. Build 2.7.1 still acts on it (0x5501B0): it follows the prey ("I'm
  // Chasing you"), flies backwards away from it, comes slowly nearer while it
  // fires, or flies to places picked at random around itself.
  enum {
    FIGHTER_CHASE = 1,
    FIGHTER_BACK_OFF = 2,
    FIGHTER_ATTACK = 3,
    FIGHTER_DODGE = 4
  };

  CFighterAI();                                 // 0x4E3F00
  virtual void DoTick();                        // 0x4E41A0
  virtual int GetKind() { return AI_FIGHTER; }  // 0x4E4100
  virtual void OnObjDamaged(DWORD dwObject);    // 0x4E47F0

  void SetPrey(CGameShip* pcPrey);  // 0x4E47C0

  CGfxLinePath m_cPath;         // +0x2BC of the prey
  CShotPredictor m_cPredictor;  // +0x2F4
  SShotPrediction m_sShot;      // +0x304
  CGameShip* m_pcPrey;          // +0x330
  CVector m_vMiss;              // +0x334 by how much it aims beside the prey
  DWORD m_dwMissTime;           // +0x340 when m_vMiss was chosen
  // From here on only 2.7.1 uses most of the members (0x54FE30-0x551554 there,
  // where each stands 0xA4 lower); this build sets them and reads the ones
  // marked with *.
  CVector m_vGoTo;          // +0x344 where to fly while m_bGoTo is set
  bool m_bGoTo;             // +0x350
  bool m_bFollow;           // +0x351 fly after m_pcFollowed instead
  CGameShip* m_pcFollowed;  // +0x354 the constructor leaves it out
  DWORD m_dwThinkWait;      // +0x358 * ms from one DoTick to the next
  DWORD m_dwThinkTime;      // +0x35C * of the last DoTick
  CVector m_vPilotOffset;   // +0x360 given to the autopilot for those two
  DWORD m_dwUnusedA;        // +0x36C 300,000, maybe also a time in ms
  char m_cUnusedB;          // +0x370 the constructor leaves it out
  char m_cMode;             // +0x371 * FIGHTER_..
  DWORD m_dwPilotDist;      // +0x374 farther away the autopilot flies alone
  DWORD m_dwCloseDist;      // +0x378 behind the prey: farther away it is faster
  DWORD m_dwCatchUpSpeed;   // +0x37C than the prey by this,
  DWORD m_dwFallBackSpeed;  // +0x380 nearer slower by this
  DWORD m_dwFireDist;       // +0x384 it only fires when nearer
  DWORD m_dwJoustSpeed;     // +0x388 when both fly at each other
  DWORD m_dwAttackSpeed;    // +0x38C in FIGHTER_ATTACK
  DWORD m_dwBackOffDist;    // +0x390 in FIGHTER_BACK_OFF: farther away its
  DWORD m_dwBackOffSlower;  // +0x394 speed is the prey's less this,
  DWORD m_dwBackOffFaster;  // +0x398 nearer the prey's and this
  DWORD m_dwJoustDodgeDist;  // +0x39C nearer it moves aside when both fly at
                             // each other
  DWORD m_dwModeTime;        // +0x3A0 when it last acted on the mode
  // +0x3A4 ms of FIGHTER_DODGE, _CHASE, _BACK_OFF and _ATTACK after which it
  // changes to FIGHTER_ATTACK; but for the first only if the prey's shield is
  // still full
  DWORD m_adwModeLimits[4];
  float m_fFireTolerance;  // +0x3B4 it fires when the cosine of the angle to
                           // the prey is this near to 1
  DWORD m_dwStayChasing;  // +0x3B8 * chance in percent to stay in the mode when
  DWORD m_dwStayBackingOff;  // +0x3BC * it is hit
  DWORD m_dwStayAttacking;   // +0x3C0 *
  DWORD m_dwUnusedC;         // +0x3C4 the constructor leaves it out
  DWORD m_dwMoveAsideTime;   // +0x3C8 when m_dwMoveAside was chosen (never set)
  DWORD m_dwMoveAside;       // +0x3CC 1 to 4: up, down, left, right
  DWORD m_dwMoveAsideWait;   // +0x3D0 ms until it chooses another one
};

typedef char CheckFighterAI[sizeof(CFighterAI) == 0x3D4u ? 1 : -1];

#endif
