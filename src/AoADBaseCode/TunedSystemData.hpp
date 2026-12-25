// The type 0xf ship system (TunedSystemData.cpp; placeholder names).
#ifndef TUNEDSYSTEMDATA_HPP
#define TUNEDSYSTEMDATA_HPP

#include "AoA_ShipSystem.hpp"
#include "../UtilCode/DataStream.hpp"

class CTunedShipSystem : public CShipSystem
{
public:
    CTunedShipSystem();
    virtual ~CTunedShipSystem();
    virtual void Reset();                                       // slot 12
    virtual void CopyFrom(CShipSystem* pcSrc, bool bAll);       // slot 17
    virtual void Write(CDataStream* pcStream);                  // slot 15
    virtual void Read(CDataStream* pcStream);                   // slot 16
    void SetKind(int iKind);

    // read through accessors: callers copy them with fld/fstp
    float GetD4() const { return m_fD4; }
    float GetD8() const { return m_fD8; }
    DWORD GetDC() const { return m_dwDC; }      // how long a missile lives
    DWORD GetFC() const { return m_dwFC; }      // what sets a torpedo's fuse
    float GetF4() const { return m_fF4; }
    int GetKind() const { return m_iKind; }

    float m_fD4;                // +0xd4
    float m_fD8;                // +0xd8
    DWORD m_dwDC;               // +0xdc
    DWORD m_dwE0;               // +0xe0
    float m_fE4;                // +0xe4
    DWORD m_dwE8;               // +0xe8
    DWORD m_dwEC;               // +0xec
    DWORD m_dwF0;               // +0xf0
    float m_fF4;                // +0xf4
    DWORD m_dwF8;               // +0xf8
    DWORD m_dwFC;               // +0xfc
    int   m_iKind;              // +0x100
};

#endif
