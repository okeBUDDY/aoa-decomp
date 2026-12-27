// The missile and torpedo system; its values are set by a kind (vtable 0x59e590,
// linked right after GunSystemData.cpp). The class and member names are
// placeholders; kind 4 gets its own table of values.
#include "Str.hpp"
#include "WinTypes.hpp"
#include "LogFile.hpp"
#include "DataStream.hpp"
#include "AoA_ShipSystem.hpp"
#include "MissileSystemData.hpp"

enum { TUNED_KIND_SPECIAL = 4 };

// Save block tag and version (version 1.2: the kind and the last flag
// pair arrived in minor version 2).
enum
{
    TUNEDDATAID  = 0x8137da7a,
    TUNEDDATAVER = 0x00010002
};

// FUNCTION: AOA_2_8_0 0x4dd720
// ??0CMissileSystemData@@QAE@XZ
// SYNTHETIC: AOA_2_8_0 0x4dd790
// ??_GCMissileSystemData@@UAEPAXI@Z
CMissileSystemData::CMissileSystemData()
{
    m_iKind = 1;
    Reset();
}

// FUNCTION: AOA_2_8_0 0x4dd7b0
// ??1CMissileSystemData@@UAE@XZ
CMissileSystemData::~CMissileSystemData()
{
}

// FUNCTION: AOA_2_8_0 0x4dd7d0
// ?Reset@CMissileSystemData@@UAEXXZ
void CMissileSystemData::Reset()
{
    CShipSystem::Reset();
    SetKind(m_iKind);
}

// FUNCTION: AOA_2_8_0 0x4dd7f0
// ?SetKind@CMissileSystemData@@QAEXH@Z
void CMissileSystemData::SetKind(int iKind)
{
    if (iKind != TUNED_KIND_SPECIAL)
    {
        m_fCracking = 25.0f;
        m_fE4 = 3.0f;
        m_fF4 = 3.0f;
        m_fDeharm = 10.0f;
        m_dwDC = 30000;
        m_dwAccuracy = 20;
        m_dwMinRange = 5000;
        m_dwRange = 1500;
        m_dwF0 = 3000;
        m_dwF8 = 0;
        m_dwFC = 0;
    }
    else
    {
        m_dwDC = 30000;
        m_fCracking = 1000.0f;
        m_fDeharm = 1000.0f;
        m_dwRange = 500;
        m_dwAccuracy = 0;
        m_fE4 = 0;
        m_dwMinRange = 0;
        m_dwF0 = 1500;
        m_fF4 = 0;
        m_dwF8 = 10000;
        m_dwFC = 1;
    }
    m_iKind = iKind;
}

// FUNCTION: AOA_2_8_0 0x4dd8d0
// ?Write@CMissileSystemData@@UAEXPAVCDataStream@@@Z
void CMissileSystemData::Write(CDataStream* pcStream)
{
    CShipSystem::Write(pcStream);
    pcStream->Write((uint32)TUNEDDATAID);
    pcStream->Write((uint32)TUNEDDATAVER);
    uint32 uMark = pcStream->BeginBlock();
    pcStream->Write(m_fCracking);
    pcStream->Write(m_fDeharm);
    pcStream->Write((uint32)m_dwDC);
    pcStream->Write((uint32)m_dwAccuracy);
    pcStream->Write(m_fE4);
    pcStream->Write((uint32)m_dwMinRange);
    pcStream->Write((uint32)m_dwRange);
    pcStream->Write((uint32)m_dwF0);
    pcStream->Write(m_fF4);
    pcStream->Write((uint32)m_iKind);
    pcStream->Write((uint32)m_dwFC);
    pcStream->Write((uint32)m_dwF8);
    pcStream->EndBlock(uMark);
}

// FUNCTION: AOA_2_8_0 0x4ddc90
// ?Read@CMissileSystemData@@UAEXPAVCDataStream@@@Z
void CMissileSystemData::Read(CDataStream* pcStream)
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
        pcStream->SkipBlock();
        return;
    }
    uint32 uSize;
    pcStream->Read(uSize);
    pcStream->Read(m_fCracking);
    pcStream->Read(m_fDeharm);
    pcStream->Read((uint32&)m_dwDC);
    pcStream->Read((uint32&)m_dwAccuracy);
    pcStream->Read(m_fE4);
    pcStream->Read((uint32&)m_dwMinRange);
    pcStream->Read((uint32&)m_dwRange);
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

// FUNCTION: AOA_2_8_0 0x4de030
// ?CopyFrom@CMissileSystemData@@UAEXPAVCShipSystem@@_N@Z
void CMissileSystemData::CopyFrom(CShipSystem* pcSrc, bool bAll)
{
    CShipSystem::CopyFrom(pcSrc, bAll);
    CMissileSystemData* pcTuned = (CMissileSystemData*)pcSrc;
    m_fCracking = pcTuned->m_fCracking;
    m_fDeharm = pcTuned->m_fDeharm;
    m_dwDC = pcTuned->m_dwDC;
    m_dwAccuracy = pcTuned->m_dwAccuracy;
    m_fE4 = pcTuned->m_fE4;
    m_dwMinRange = pcTuned->m_dwMinRange;
    m_dwRange = pcTuned->m_dwRange;
    m_dwF0 = pcTuned->m_dwF0;
    m_fF4 = pcTuned->m_fF4;
    m_dwFC = pcTuned->m_dwFC;
    m_iKind = pcTuned->m_iKind;
    m_dwF8 = pcTuned->m_dwF8;
}

// The deleting destructor as called through the second base class.
// SYNTHETIC: AOA_2_8_0 0x4de0e0
// ??_ECMissileSystemData@@WEA@AEPAXI@Z
