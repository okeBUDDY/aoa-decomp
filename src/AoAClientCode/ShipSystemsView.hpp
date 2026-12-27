// The view through which a window follows all systems of a ship. AoA_DamageDisp.cpp
// had it in front of AoA_ShipSystem.hpp, so it had a header of its own (file and
// class names are guesses).
#ifndef SHIPSYSTEMSVIEW_HPP
#define SHIPSYSTEMSVIEW_HPP

#include "LinkedView.hpp"

class CShipSystems;

// A view on the systems of a ship; the slots IGenObjView names, with nothing
// to do by default.
// VTABLE: AOA_2_8_0 0x593d14
class CShipSystemsView : public CLinkedView<CShipSystems>
{
public:
    virtual void OnData(CShipSystems* pcSystems) {}             // slot 6
    virtual void OnItem(CShipSystems* pcSystems) {}             // slot 7
    virtual void OnValue(int iValue) {}                         // slot 8

    CShipSystems* GetLinkToBase() { return m_pcLinker ? (CShipSystems*)m_pcLinker->m_pcSelf : NULL; }
};

#endif
