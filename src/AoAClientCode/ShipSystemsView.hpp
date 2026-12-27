// The view through which a window follows all systems of a ship. AoA_DamageDisp.cpp
// had it in front of AoA_ShipSystem.hpp, so it had a header of its own (file and
// class names are guesses).
#ifndef SHIPSYSTEMSVIEW_HPP
#define SHIPSYSTEMSVIEW_HPP

#include "ClassLinker.hpp"

class CShipSystemManager;

// A view on the systems of a ship; what CShipSystemManager::UpdateView calls, with nothing
// to do by default.
// VTABLE: AOA_2_8_0 0x593d14
class CShipSystemsView : public CLinkedView<CShipSystemManager>
{
public:
    virtual void OnData(CShipSystemManager* pcSystems) {}             // slot 6
    virtual void OnItem(CShipSystemManager* pcSystems) {}             // slot 7
    virtual void OnValue(int iValue) {}                         // slot 8

    CShipSystemManager* GetLinkToBase() { return m_pcLinker ? (CShipSystemManager*)m_pcLinker->m_pcSelf : NULL; }
};

#endif
