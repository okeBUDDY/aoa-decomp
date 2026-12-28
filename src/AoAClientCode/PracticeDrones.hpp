// Three ships that fly along with the player and are put back when one of them
// is lost (0x4857D0-0x485E07). Nothing links it to the game any more. The
// original file name is unknown; the class has its name from a log text of
// build 2.7.1.
#ifndef PRACTICEDRONES_HPP
#define PRACTICEDRONES_HPP

#include "AutoPilot.hpp"
#include "GameView.hpp"
#include "VarArray.hpp"

// VTABLE: AOA_2_8_0 0x595EB8
class CWingman : public CGameView {
 public:
  // a ship and what flies it
  struct SDrone {
    ~SDrone();  // 0x4859C0

    int m_iMode;          // +0x00 0, or 4 for the first ship; nothing reads it
    CGameShip* m_pcShip;  // +0x04
    CAutoPilot m_cPilot;  // +0x08
    DWORD m_dwUnusedA;    // +0xB8
    DWORD m_dwUnusedB;    // +0xBC
    bool m_bUnused;       // +0xC0
    bool m_bActive;       // +0xC1
  };

  CWingman();                                       // 0x4857D0
  virtual ~CWingman();                              // 0x485840
  virtual void OnObjectRemoved(CGameShip* pcShip);  // 0x485C60 it is gone

  CGameShip* AddShip(const char* pcName, const char* pcVessel, float fX,
                     float fY, float fZ, DWORD dwShield);  // 0x4858E0
  void Reset();                                            // 0x4859F0

  CVarArray<SDrone> m_cDrones;     // +0x10
  CVarArray<CGameShip*> m_cShips;  // +0x24
  DWORD m_dwUnusedA;               // +0x38
  DWORD m_dwUnusedB;               // +0x3C
};

#endif
