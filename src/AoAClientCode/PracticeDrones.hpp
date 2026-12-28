// Three ships that fly along with the player and are put back when one of them
// is lost (0x4857D0-0x485E07). Nothing links it to the game any more. The
// original file name is unknown; the class has its name from a log text of
// build 2.7.1, which also has the code that gives the wingmen their orders
// (0x4CBBC0-0x4CCF90): only that reads the mode, the escorted ship, the target,
// the next enemy and the times.
#ifndef PRACTICEDRONES_HPP
#define PRACTICEDRONES_HPP

#include "AutoPilot.hpp"
#include "GameView.hpp"
#include "VarArray.hpp"

// What a wingman does (CWingman::SDrone::m_iMode, with the texts of 2.7.1)
#define WINGMODE_IN_LINE 0        // "Falling in line"
#define WINGMODE_ESCORT 1         // "Escorting..."
#define WINGMODE_SUPPORT 2        // "I'll fly support"
#define WINGMODE_YOUR_TARGET 3    // "Engaging your Target"
#define WINGMODE_CLOSEST 4        // "Locking on to closest Target"
#define WINGMODE_WAIT_IN_RANGE 5  // "Waiting for Enemies in Range"

// VTABLE: AOA_2_8_0 0x595EB8
class CWingman : public CGameView {
 public:
  // a ship and what flies it
  struct SDrone {
    ~SDrone();  // 0x4859C0

    int m_iMode;              // +0x00 WINGMODE_*
    CGameShip* m_pcShip;      // +0x04
    CAutoPilot m_cPilot;      // +0x08
    CGameShip* m_pcEscorted;  // +0xB8 the ship whose target it attacks
    CGameShip* m_pcTarget;    // +0xBC the ship its AI was last made for
    bool m_bTakesOrders;      // +0xC0
    bool m_bActive;           // +0xC1
  };

  CWingman();                                       // 0x4857D0
  virtual ~CWingman();                              // 0x485840
  virtual void OnObjectRemoved(CGameShip* pcShip);  // 0x485C60 it is gone

  CGameShip* AddShip(const char* pcName, const char* pcVessel, float fX,
                     float fY, float fZ, DWORD dwShield);  // 0x4858E0
  void Reset();                                            // 0x4859F0

  CVarArray<SDrone> m_cDrones;     // +0x10
  CVarArray<CGameShip*> m_cShips;  // +0x24
  DWORD m_dwNextEnemy;             // +0x38 which vessel is the next enemy
  DWORD m_dwTickTime;              // +0x3C of the last update
};

#endif
