// A ship system whose tuning values are set by a kind (vtable 0x59e590,
// linked right after GunSystemData.cpp). The class and member names are
// placeholders; kind 4 gets its own table of values.
#include "../AoAClientCode/StdAfx.h"
#include "../UtilCode/LogFile.hpp"
#include "../UtilCode/DataStream.hpp"
#include "AoA_ShipSystem.hpp"

enum { TUNED_KIND_SPECIAL = 4 };

// Save block tag and version (version 1.2: the kind and the last flag
// pair arrived in minor version 2).
enum
{
    TUNEDDATAID  = 0x8137da7a,
    TUNEDDATAVER = 0x00010002
};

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

// FUNCTION: 0x4dd720 ??0CTunedShipSystem@@QAE@XZ
// FUNCTION: 0x4dd790 ??_GCTunedShipSystem@@UAEPAXI@Z
CTunedShipSystem::CTunedShipSystem()
{
    m_iKind = 1;
    Reset();
}

// FUNCTION: 0x4dd7b0 ??1CTunedShipSystem@@UAE@XZ
CTunedShipSystem::~CTunedShipSystem()
{
}

// FUNCTION: 0x4dd7d0 ?Reset@CTunedShipSystem@@UAEXXZ
void CTunedShipSystem::Reset()
{
    CShipSystem::Reset();
    SetKind(m_iKind);
}

// FUNCTION: 0x4dd7f0 ?SetKind@CTunedShipSystem@@QAEXH@Z
void CTunedShipSystem::SetKind(int iKind)
{
    if (iKind != TUNED_KIND_SPECIAL)
    {
        m_fD4 = 25.0f;
        m_fE4 = 3.0f;
        m_fF4 = 3.0f;
        m_fD8 = 10.0f;
        m_dwDC = 30000;
        m_dwE0 = 20;
        m_dwE8 = 5000;
        m_dwEC = 1500;
        m_dwF0 = 3000;
        m_dwF8 = 0;
        m_dwFC = 0;
    }
    else
    {
        m_dwDC = 30000;
        m_fD4 = 1000.0f;
        m_fD8 = 1000.0f;
        m_dwEC = 500;
        m_dwE0 = 0;
        m_fE4 = 0;
        m_dwE8 = 0;
        m_dwF0 = 1500;
        m_fF4 = 0;
        m_dwF8 = 10000;
        m_dwFC = 1;
    }
    m_iKind = iKind;
}

// FUNCTION: 0x4de030 ?CopyFrom@CTunedShipSystem@@UAEXPAVCShipSystem@@_N@Z
void CTunedShipSystem::CopyFrom(CShipSystem* pcSrc, bool bAll)
{
    CShipSystem::CopyFrom(pcSrc, bAll);
    CTunedShipSystem* pcTuned = (CTunedShipSystem*)pcSrc;
    m_fD4 = pcTuned->m_fD4;
    m_fD8 = pcTuned->m_fD8;
    m_dwDC = pcTuned->m_dwDC;
    m_dwE0 = pcTuned->m_dwE0;
    m_fE4 = pcTuned->m_fE4;
    m_dwE8 = pcTuned->m_dwE8;
    m_dwEC = pcTuned->m_dwEC;
    m_dwF0 = pcTuned->m_dwF0;
    m_fF4 = pcTuned->m_fF4;
    m_dwFC = pcTuned->m_dwFC;
    m_iKind = pcTuned->m_iKind;
    m_dwF8 = pcTuned->m_dwF8;
}

// FUNCTION: 0x4dd8d0 ?Write@CTunedShipSystem@@UAEXPAVCDataStream@@@Z
// Near miss (inline budget): the original calls BeginBlock (0x4499e0) and
// the last seven writes (0x451660/0x47c170) out of line and inlines the five
// field writes after the block; ours inlines BeginBlock and only four.
void CTunedShipSystem::Write(CDataStream* pcStream)
{
    CShipSystem::Write(pcStream);
    pcStream->Write((uint32)TUNEDDATAID);
    pcStream->Write((uint32)TUNEDDATAVER);
    uint32 uMark = pcStream->BeginBlock(sizeof(uint32));
    pcStream->Write(m_fD4);
    pcStream->Write(m_fD8);
    pcStream->Write((uint32)m_dwDC);
    pcStream->Write((uint32)m_dwE0);
    pcStream->Write(m_fE4);
    pcStream->Write((uint32)m_dwE8);
    pcStream->Write((uint32)m_dwEC);
    pcStream->Write((uint32)m_dwF0);
    pcStream->Write(m_fF4);
    pcStream->Write((uint32)m_iKind);
    pcStream->Write((uint32)m_dwFC);
    pcStream->Write((uint32)m_dwF8);
    pcStream->EndBlock(uMark);
}

// FUNCTION: 0x4ddc90 ?Read@CTunedShipSystem@@UAEXPAVCDataStream@@@Z
// Near miss (inline budget): the original calls Read(uint32&) and Skip
// (0x47c0f0, 0x4497b0) out of line on the wrong-version path, inlines the
// size and the first three field reads, and calls the rest out of line.
// Putting the main path first is worse.
void CTunedShipSystem::Read(CDataStream* pcStream)
{
    CShipSystem::Read(pcStream);
    if (pcStream->GetReadLeft() < sizeof(uint32))
        return;
    uint32 uId;
    pcStream->Read(uId);
    if (uId != TUNEDDATAID)
    {
        pcStream->Rewind(sizeof(uId));
        return;
    }
    uint32 uVer;
    pcStream->Read(uVer);
    if ((uVer & 0xffff0000) != (TUNEDDATAVER & 0xffff0000))
    {
        uint32 uSkip;
        pcStream->Read(uSkip);
        pcStream->Skip(uSkip);
        return;
    }
    uint32 uSize;
    pcStream->Read(uSize);
    pcStream->Read(m_fD4);
    pcStream->Read(m_fD8);
    pcStream->Read((uint32&)m_dwDC);
    pcStream->Read((uint32&)m_dwE0);
    pcStream->Read(m_fE4);
    pcStream->Read((uint32&)m_dwE8);
    pcStream->Read((uint32&)m_dwEC);
    pcStream->Read((uint32&)m_dwF0);
    pcStream->Read(m_fF4);
    if ((uVer & 0xffff) >= 2)
    {
        uint32 u;
        pcStream->Read(u);
        m_iKind = u;
        pcStream->Read(u);
        m_dwFC = u;
        pcStream->Read((uint32&)m_dwF8);
    }
}
