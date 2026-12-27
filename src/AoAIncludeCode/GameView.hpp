// Views on the game: objects linked to it that it tells about its ships
// (the CClassLinker of ..\..\Src\UtilCode\ClassLinker.hpp is the other end).
// Class names are placeholders. Include AoAGame.h first.
#ifndef GAMEVIEW_HPP
#define GAMEVIEW_HPP

#include "LinkedView.hpp"

class CAoAGame;
class CGameShip;

// A view on the game: the slots IGenView names, with nothing to do by default.
// VTABLE: AOA_2_8_0 0x5954d4
class CGameView : public CLinkedView<CAoAGame>
{
public:
    virtual void OnEvent1(CGameShip* pcShip) {}                 // slot 6
    virtual void OnEvent2(CGameShip* pcShip, bool bSelf) {}
    virtual void OnEvent3(CGameShip* pcShip) {}
    virtual void OnEvent5(CGameShip* pcShip) {}
    virtual void OnEvent6(CGameShip* pcShip, bool bSelf) {}     // slot 10
    virtual void OnEvent4(CGameShip* pcShip, bool bSelf) {}
    virtual void OnEvent7(CGameShip* pcShip) {}
    virtual void OnEvent8(CGameShip* pcShip, bool bSelf) {}
    virtual void OnEvent9(CGameShip* pcShip, bool bSelf) {}
    virtual void OnEvent10(CGameShip* pcShip, bool bSelf) {}    // slot 15
    virtual void OnEvent12(CGameShip* pcShip, bool bSelf) {}
    virtual void OnEvent11(CGameShip* pcShip, bool bSelf) {}
    virtual void OnEvent13(CGameShip* pcShip, bool bSelf) {}
    virtual void OnEvent14() {}                                 // slot 19
};

#endif
