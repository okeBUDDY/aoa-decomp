// Views on the game: objects linked to it that it tells about its ships
// (the CClassLinker of ..\..\Src\UtilCode\ClassLinker.hpp is the other end).
// Class names are placeholders. Include AoAGame.h first.
#ifndef GAMEVIEW_HPP
#define GAMEVIEW_HPP

#include "ClassLinker.hpp"

class CAOAWorld;
class CGameShip;

// A view on the game: what CAOAWorld::UpdateView calls, with nothing to do by default.
// VTABLE: AOA_2_8_0 0x5954d4
class CGameView : public CLinkedView<CAOAWorld>
{
public:
    virtual void OnObjectAllocated(CGameShip* pcShip) {}        // slot 6
    virtual void OnSelfAdded(CGameShip* pcShip, bool bSelf) {}
    virtual void OnObjectCreated(CGameShip* pcShip) {}
    virtual void OnObjectLoaded(CGameShip* pcShip) {}
    virtual void OnObjectNameChanged(CGameShip* pcShip, bool bSelf) {}     // slot 10
    virtual void OnPlayerLoaded(CGameShip* pcShip, bool bSelf) {}
    virtual void OnObjectRemoved(CGameShip* pcShip) {}
    virtual void OnSelfRemoved(CGameShip* pcShip, bool bSelf) {}
    virtual void OnObjectVesselChanged(CGameShip* pcShip, bool bSelf) {}
    virtual void OnObjectGfxChanged(CGameShip* pcShip, bool bSelf) {}    // slot 15
    virtual void OnKtxParamChange(CGameShip* pcShip, bool bSelf) {}
    virtual void OnObjectDied(CGameShip* pcShip, bool bSelf) {}
    virtual void OnSelfSpectates(CGameShip* pcShip, bool bSelf) {}
    virtual void OnWorldGone() {}                                 // slot 19
};

#endif
