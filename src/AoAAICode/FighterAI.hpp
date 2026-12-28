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
  // m_cMode; that these are the modes is a guess, only the numbers are known
  enum {
    FIGHTER_ATTACK = 1,
    FIGHTER_CHASE = 2,
    FIGHTER_RETREAT = 3,
    FIGHTER_DODGE = 4
  };

  CFighterAI();                                 // 0x4E3F00
  virtual void DoTick();                        // 0x4E41A0
  virtual int GetKind() { return AI_FIGHTER; }  // 0x4E4100
  virtual void OnUnusedEvent(DWORD dwUnused);   // 0x4E47F0

  void SetPrey(CGameShip* pcPrey);  // 0x4E47C0

  CGfxLinePath m_cPath;         // +0x2BC of the prey
  CShotPredictor m_cPredictor;  // +0x2F4
  SShotPrediction m_sShot;      // +0x304
  CGameShip* m_pcPrey;          // +0x330
  CVector m_vMiss;              // +0x334 by how much it aims beside the prey
  DWORD m_dwMissTime;           // +0x340 when m_vMiss was chosen
  DWORD m_adwUnusedA[3];        // +0x344
  bool m_bUnusedB;              // +0x350
  bool m_bUnusedC;              // +0x351
  DWORD m_dwUnusedD;            // +0x354 the constructor leaves it out
  DWORD m_dwThinkWait;          // +0x358 ms from one DoTick to the next
  DWORD m_dwThinkTime;          // +0x35C of the last DoTick
  DWORD m_adwUnusedE[3];        // +0x360
  DWORD m_dwUnusedF;            // +0x36C 300,000, maybe also a time in ms
  char m_cUnusedG;              // +0x370 the constructor leaves it out
  char m_cMode;                 // +0x371 FIGHTER_..
  // From here on nothing reads the numbers but for the three chances; most look
  // like times in ms, a pair of them for each mode.
  DWORD m_dwUnusedTimeA;     // +0x374
  DWORD m_dwUnusedTimeB;     // +0x378
  DWORD m_dwUnusedTimeC;     // +0x37C
  DWORD m_dwUnusedTimeD;     // +0x380
  DWORD m_dwUnusedTimeE;     // +0x384
  DWORD m_dwUnusedTimeF;     // +0x388
  DWORD m_dwUnusedTimeG;     // +0x38C
  DWORD m_dwUnusedTimeH;     // +0x390
  DWORD m_dwUnusedTimeI;     // +0x394
  DWORD m_dwUnusedTimeJ;     // +0x398
  DWORD m_dwUnusedTimeK;     // +0x39C
  DWORD m_dwUnusedL;         // +0x3A0
  DWORD m_adwUnusedM[4];     // +0x3A4
  float m_fUnusedN;          // +0x3B4
  DWORD m_dwStayAttacking;   // +0x3B8 chance in percent to stay in the mode
  DWORD m_dwStayChasing;     // +0x3BC when it is hit
  DWORD m_dwStayRetreating;  // +0x3C0
  DWORD m_dwUnusedO;         // +0x3C4 the constructor leaves it out
  DWORD m_dwUnusedP;         // +0x3C8
  DWORD m_dwUnusedQ;         // +0x3CC
  DWORD m_dwUnusedR;         // +0x3D0
};

typedef char CheckFighterAI[sizeof(CFighterAI) == 0x3D4u ? 1 : -1];

#endif
