// The missile and torpedo system (0x4dd720 to 0x4de0e0). Placeholder names, also of the file.
#ifndef MISSILESYSTEMDATA_HPP
#define MISSILESYSTEMDATA_HPP

#include "AoA_ShipSystem.hpp"
#include "DataStream.hpp"

// VTABLE: AOA_2_8_0 0x59e57c CLifeLinkItem
// VTABLE: AOA_2_8_0 0x59e590 CClassLinker<CShipSystem>
class CMissileSystemData : public CShipSystem
{
public:
    CMissileSystemData();
    virtual ~CMissileSystemData();
    virtual void Reset();                                       // slot 12
    virtual void CopyFrom(CShipSystem* pcSrc, bool bAll);       // slot 17
    virtual void Write(CDataStream* pcStream);                  // slot 15
    virtual void Read(CDataStream* pcStream);                   // slot 16
    void SetKind(int iKind);

    // read through accessors: callers copy them with fld/fstp
    float GetCracking() const { return m_fCracking; }
    float GetDeharm() const { return m_fDeharm; }
    DWORD GetRange() const { return m_dwRange; }
    void SetCracking(float f) { m_fCracking = f; }
    void SetDeharm(float f) { m_fDeharm = f; }
    DWORD GetDC() const { return m_dwDC; }      // how long a missile lives
    DWORD GetFC() const { return m_dwFC; }      // what sets a torpedo's fuse
    float GetF4() const { return m_fF4; }
    int GetKind() const { return m_iKind; }

    float m_fCracking;          // +0xd4 its damage (names from a log text)
    float m_fDeharm;            // +0xd8
    DWORD m_dwDC;               // +0xdc
    DWORD m_dwAccuracy;         // +0xe0 percent, how well the missile flies (placeholder name)
    float m_fE4;                // +0xe4
    DWORD m_dwMinRange;         // +0xe8 not fired at anything nearer (placeholder name)
    DWORD m_dwRange;            // +0xec how near it has to be to go off (placeholder name)
    DWORD m_dwF0;               // +0xf0
    float m_fF4;                // +0xf4
    DWORD m_dwF8;               // +0xf8
    DWORD m_dwFC;               // +0xfc
    int   m_iKind;              // +0x100
};

#endif
