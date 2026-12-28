// What flies a player's wingman (build 2.9.2).
#ifndef WINGMANAI_HPP
#define WINGMANAI_HPP

#include "ObjectAI.hpp"

// An order of the leader.
struct SWingOrder {
  int m_iCommand;         // +0x0 WINGCMD_..
  CGameShip* m_pcTarget;  // +0x4
};

// Nothing in the client makes one, so only these two functions are left of it.
class CWingmanAI : public CRobotAI {
 public:
  // m_iFlightMode
  enum {
    FLIGHTMODE_FORMATION = 8,
    FLIGHTMODE_GUARD = 9,
    FLIGHTMODE_ATTACK = 11,
    FLIGHTMODE_PATROL = 13
  };

  void ProcessCommand(SWingOrder* psCommand);
  // tells the leader that the order arrived
  void AnswerCommand(int iCommand, int iFlightMode);
  void TellLeader(const char* pcText);

  BYTE m_abUnknownA[0x78];  // +0x2D0
  int m_iFlightMode;        // +0x348 FLIGHTMODE_..
  int m_iMissiles;          // +0x34C left to fire
  DWORD m_dwUnknown;        // +0x350
  CGameShip* m_pcLeader;    // +0x354
  CGameShip* m_pcGuarded;   // +0x358 the ship that it protects
};

#endif
