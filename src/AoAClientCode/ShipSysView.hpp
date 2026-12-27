// The view through which a window follows a ship system. It was in the
// precompiled part of ShipSysBar.cpp, so it had a header of its own (file and
// class names are guesses).
#ifndef SHIPSYSVIEW_HPP
#define SHIPSYSVIEW_HPP

#include "LinkedView.hpp"
#include "AoA_ShipSystem.hpp"

// A view on a ship system.
class CShipSysView : public CLinkedView<CShipSystem>            // vtable 0x594878
{
public:
    CShipSysView() {}
    virtual void OnUpdate(int iWhat) = 0;                       // slot 5
    virtual void OnState(SShipSystemState* psState) = 0;        // slot 6

    CShipSystem* GetLinkToBase() { return m_pcLinker ? m_pcLinker->GetSelf() : NULL; }
};

#endif
