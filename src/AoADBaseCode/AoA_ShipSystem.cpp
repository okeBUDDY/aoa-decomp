// A ship's systems and the list that holds them. __FILE__ is
// Z:\Src\AoADBaseCode\AoA_ShipSystem.cpp (0x4d247e-0x4d9f90).
#define AOA_BUILT_FROM_Z
#include <time.h>       // not used here, it only sets the number of declarations (docs/pch.md)
#include "Str.hpp"
#include "WinTypes.hpp"
#include "AoA_ShipSystem.hpp"
#include "ShipSysView.hpp"
#include "ShipSystemsView.hpp"
#include "GunSystemData.hpp"
#include "MissileSystemData.hpp"
#include "Timer.hpp"
#include "Random.hpp"
#include "GfxObj.hpp"
#include "AOAStationDlg.h"
#line 16 "Z:\\Src\\AoADBaseCode\\AoA_ShipSystem.cpp"

// SYNTHETIC: AOA_2_8_0 0x4d19a0
// $E
// GLOBAL: AOA_2_8_0 0x5e4268
CTimer g_cTimer;

extern CRandom* g_pcRandom;          // 0x5e34ec

// GLOBAL: AOA_2_8_0 0x5da444
static DWORD s_dwNextSystemId = 1;

// What a hit inside the ship damages: the row of a random number from 0 to
// 15, then per row the hits each place takes and the place in SMainSystems.
// GLOBAL: AOA_2_8_0 0x5da448
static signed char s_acHitRows[16] = { 0, 0, 0, 0, 0, 1, 1, 1, 1, 2, 2, 2, 3, 3, 4, 10 };
// GLOBAL: AOA_2_8_0 0x5da458
static int s_aiHits[5][5] =
{
    { 3, 3, 1, 1, 1 },
    { 1, 3, 1, 1, 1 },
    { 3, 1, 1, 1, 1 },
    { 3, 1, 1, 1, 1 },
    { 1, 1, 2, 1, 1 }
};
// GLOBAL: AOA_2_8_0 0x5da4bc
static int s_aiHitSystems[5][5] =
{
    { 0, 0, 1, 6, 2 },
    { 1, 0, 3, 2, 6 },
    { 0, 1, 2, 5, 8 },
    { 0, 2, 6, 0, 3 },
    { 0, 4, 8, 3, 5 }
};


// FUNCTION: AOA_2_8_0 0x4d19b0
// ??0CSystemConfig@@QAE@XZ
CSystemConfig::CSystemConfig()
{
    m_iGunGroup = 0;
    m_uId = (unsigned int)-1;
}

// FUNCTION: AOA_2_8_0 0x4d19e0
// ?Save@CSystemConfig@@QAEXAAV?$CPtrDataList@VCShipSystem@@@@@Z
void CSystemConfig::Save(CPtrDataList<CShipSystem>& rcSystems)
{
    m_cEntries.SetSize(rcSystems.GetCount());
    unsigned int i = 0;
    for (CPtrDNode<CShipSystem>* pcNode = rcSystems.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
    {
        CShipSystem* pcSystem = pcNode->m_pcItem;
        if (!pcSystem->m_cName.IsEmpty())
        {
            m_cEntries[i].m_cName = pcSystem->m_cName;
            m_cEntries[i].m_iType = pcSystem->m_iType;
            if (pcSystem->IsGunSystem())
                m_cEntries[i].m_iGrade = (signed char)((CGunSystemData*)pcSystem)->m_iGrade;
            else
                m_cEntries[i].m_iGrade = 0;
            m_cEntries[i].m_uId = pcSystem->m_dwId;
            m_cEntries[i].m_fDrawnPower = pcSystem->GetDrawnPower();
            m_cEntries[i].m_fWantedPower = pcSystem->GetWantedPower();
            i++;
        }
    }
}

// FUNCTION: AOA_2_8_0 0x4d1aa0
// ?Apply@CSystemConfig@@QAEXAAV?$CPtrDataList@VCShipSystem@@@@@Z
void CSystemConfig::Apply(CPtrDataList<CShipSystem>& rcSystems)
{
    CPtrDNode<CShipSystem>* pcLast = NULL;
    for (unsigned int i = 0; i < m_cEntries.GetCount(); i++)
    {
        SSystemConfigEntry* psEntry = &m_cEntries[i];
        CPtrDNode<CShipSystem>* pcFound = NULL;
        if (psEntry->m_cName.IsEmpty())
            continue;
        CPtrDNode<CShipSystem>* pcNode;
        pcNode = pcLast ? pcLast : rcSystems.GetFirstNode();
        int iFound = 0;
        for (; pcNode; pcNode = pcNode->m_pcNext)
        {
            if (pcNode->m_pcItem->m_cName == m_cEntries[i].m_cName)
            {
                iFound++;
                pcFound = pcNode;
            }
        }
        if (!pcFound || iFound > 1)
        {
            for (pcNode = pcLast ? pcLast : rcSystems.GetFirstNode(); pcNode; pcNode = pcNode->m_pcNext)
            {
                if (pcNode->m_pcItem->m_iType == psEntry->m_iType && pcNode->m_pcItem->m_dwId == psEntry->m_uId)
                    pcFound = pcNode;
            }
        }
        if (!pcFound)
        {
            for (pcNode = pcLast ? pcLast : rcSystems.GetFirstNode(); pcNode; pcNode = pcNode->m_pcNext)
            {
                if (pcNode->m_pcItem->m_iType == psEntry->m_iType)
                    pcFound = pcNode;
            }
            if (!pcFound)
                return;
        }
        if (pcLast != pcFound)
        {
            if (!pcLast)
                pcFound->MoveBefore(rcSystems.m_pcFirstNode);
            else
                pcFound->MoveAfter(pcLast);
            pcLast = pcFound;
        }
        CShipSystem* pcSystem = pcFound->m_pcItem;
        pcSystem->SetDrawnPower(m_cEntries[i].m_fDrawnPower);
        pcSystem->SetWantedPower(m_cEntries[i].m_fWantedPower);
    }
}

// FUNCTION: AOA_2_8_0 0x4d1ef0
// ?Write@CSystemConfig@@QAEXAAVCDataStream@@@Z
void CSystemConfig::Write(CDataStream& rcStream)
{
    rcStream.Write((uint32)SYSTEMCONFIGID);
    rcStream.Write((uint32)SYSTEMCONFIG_VERSION);
    uint32 uBlock = rcStream.BeginBlock();
    rcStream.Write(m_cEntries.GetCount());
    for (unsigned int i = 0; i < m_cEntries.GetCount(); i++)
    {
        SSystemConfigEntry& rsEntry = m_cEntries[i];
        rcStream.Write(rsEntry.m_cName);
        rcStream.Write((uint32)rsEntry.m_iType);
        rcStream.Write((uint32)rsEntry.m_iGrade);
        rcStream.Write((uint32)rsEntry.m_uId);
        rcStream.Write(rsEntry.m_fDrawnPower);
        rcStream.Write(rsEntry.m_fWantedPower);
    }
    rcStream.Write((uint32)m_iGunGroup);
    rcStream.EndBlock(uBlock);
}

// FUNCTION: AOA_2_8_0 0x4d2280
// ?EndBlock@CDataStream@@QAEII@Z
// (inline in DataStream.hpp)

// FUNCTION: AOA_2_8_0 0x4d23f0
// ?Read@CSystemConfig@@QAEXAAVCDataStream@@@Z
void CSystemConfig::Read(CDataStream& rcStream)
{
    uint32 uID;
    rcStream.Read(uID);
#line 242
    AOA_ASSERT(uID == SYSTEMCONFIGID);
    uint32 uVer;
    rcStream.Read(uVer);
    if (uVer < SYSTEMCONFIG_VERSION)
    {
        ReadOld(rcStream, uVer);
        return;
    }
    uint32 uSize;
    rcStream.Read(uSize);
    uint32 uCount;
    rcStream.Read(uCount);
    m_cEntries.SetSize(uCount);
    for (uint32 i = 0; i < uCount; i++)
    {
        SSystemConfigEntry* psEntry = &m_cEntries[i];
        psEntry->m_cName.Read(rcStream);
        uint32 uValue;
        rcStream.Read(uValue);
        psEntry->m_iType = uValue;
        rcStream.Read(uValue);
        psEntry->m_iGrade = uValue;
        rcStream.Read(psEntry->m_uId);
        rcStream.Read(psEntry->m_fDrawnPower);
        rcStream.Read(psEntry->m_fWantedPower);
    }
    rcStream.Read((uint32&)m_iGunGroup);
}

// FUNCTION: AOA_2_8_0 0x4d2760
// ?ReadOld@CSystemConfig@@QAEXAAVCDataStream@@I@Z
void CSystemConfig::ReadOld(CDataStream& rcStream, uint32 uVer)
{
    if (uVer == 0x333c0001)
    {
        uint32 uCount;
        rcStream.Read(uCount);
        m_cEntries.SetSize(uCount);
        for (uint32 i = 0; i < uCount; i++)
        {
            SSystemConfigEntry* psEntry = &m_cEntries[i];
            psEntry->m_cName.Read(rcStream);
            rcStream.Read(psEntry->m_fDrawnPower);
            rcStream.Read(psEntry->m_fWantedPower);
            uint32 uId;
            rcStream.Read(uId);
        }
    }
    else if (uVer == 0x333c0002)
    {
        uint32 uSize;
        rcStream.Read(uSize);
        uint32 uCount;
        rcStream.Read(uCount);
        m_cEntries.SetSize(uCount);
        for (uint32 i = 0; i < uCount; i++)
        {
            SSystemConfigEntry* psEntry = &m_cEntries[i];
            psEntry->m_cName.Read(rcStream);
            rcStream.Read(psEntry->m_fDrawnPower);
            rcStream.Read(psEntry->m_fWantedPower);
            uint32 uId;
            rcStream.Read(uId);
        }
    }
    else if (uVer == 0x333c0003)
    {
        uint32 uSize;
        rcStream.Read(uSize);
        uint32 uCount;
        rcStream.Read(uCount);
        m_cEntries.SetSize(uCount);
        for (uint32 i = 0; i < uCount; i++)
        {
            SSystemConfigEntry* psEntry = &m_cEntries[i];
            psEntry->m_cName.Read(rcStream);
            rcStream.Read(psEntry->m_fDrawnPower);
            rcStream.Read(psEntry->m_fWantedPower);
            uint32 uId;
            rcStream.Read(uId);
        }
        rcStream.Read((uint32&)m_iGunGroup);
    }
    else if (uVer == 0x333c0004)
    {
        uint32 uSize;
        rcStream.Read(uSize);
        uint32 uCount;
        rcStream.Read(uCount);
        m_cEntries.SetSize(uCount);
        for (uint32 i = 0; i < uCount; i++)
        {
            SSystemConfigEntry* psEntry = &m_cEntries[i];
            psEntry->m_cName.Read(rcStream);
            rcStream.Read(psEntry->m_fDrawnPower);
            rcStream.Read(psEntry->m_fWantedPower);
        }
        rcStream.Read((uint32&)m_iGunGroup);
    }
}

// TEMPLATE: AOA_2_8_0 0x422470
// ?IsUsed@?$CIndexList@V?$CPtrDataList@VCShipSystem@@@@@@QAE_NI@Z
// TEMPLATE: AOA_2_8_0 0x422490
// ?GetNodeAt@?$CPtrDataList@VCShipSystem@@@@QAEPAV?$CPtrDNode@VCShipSystem@@@@I@Z
// TEMPLATE: AOA_2_8_0 0x4d1970
// ?GetViewCount@?$CClassLinker@VCShipSystem@@@@UAEIXZ
// FUNCTION: AOA_2_8_0 0x4d2ca0
// ??0CShipSystem@@QAE@XZ
// SYNTHETIC: AOA_2_8_0 0x4d2dc0
// ??_GCShipSystem@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x4d2de0
// ??1CLifeLinkItem@@UAE@XZ
// FUNCTION: AOA_2_8_0 0x443700
// ?Unlink@CLifeLinker@@QAEXPAV1@_N@Z
// FUNCTION: AOA_2_8_0 0x4d4f80
// ?Notify@CLifeLinker@@QAEHKKK@Z
// SYNTHETIC: AOA_2_8_0 0x4d2f00
// ??_GCLifeLinkItem@@UAEPAXI@Z
// SYNTHETIC: AOA_2_8_0 0x4d63e0
// ??_GCShieldSystemData@@UAEPAXI@Z
// SYNTHETIC: AOA_2_8_0 0x4d6b10
// ??_GCScannerSystemData@@UAEPAXI@Z
// TEMPLATE: AOA_2_8_0 0x4dae80
// ?RebuildIndex@?$CClassLinker@VCShipSystem@@@@QAEXXZ
// TEMPLATE: AOA_2_8_0 0x4da850
// ??1?$CClassLinker@VCShipSystem@@@@UAE@XZ
// VTABLE: AOA_2_8_0 0x59e004
// class CClassLinker<CShipSystem>
// TEMPLATE: AOA_2_8_0 0x4b4c60
// ?RemoveView@?$CClassLinker@VCShipSystem@@@@UAEXPAV?$CLinkedView@VCShipSystem@@@@@Z
// TEMPLATE: AOA_2_8_0 0x4b4e10
// ?GetViewData@?$CClassLinker@VCShipSystem@@@@UAEKH@Z
// TEMPLATE: AOA_2_8_0 0x4b5190
// ?UpdateView@?$CClassLinker@VCShipSystem@@@@UAEXPAV?$CLinkedView@VCShipSystem@@@@HH@Z
// SYNTHETIC: AOA_2_8_0 0x4dae20
// ??_G?$CClassLinker@VCShipSystem@@@@UAEPAXI@Z
// TEMPLATE: AOA_2_8_0 0x4daec0
// ?Add@?$CPtrDataList@VCShipSystem@@@@QAEPAV?$CPtrDNode@VCShipSystem@@@@PAVCShipSystem@@ABK_N@Z
// FUNCTION: AOA_2_8_0 0x4d9d10
// ?SetLinkData@CLifeLinker@@QAEXPAV1@K@Z
// TEMPLATE: AOA_2_8_0 0x4dacc0
// ?MoveBefore@?$CPtrDNode@VCShipSystem@@@@QAEXPAV1@@Z
// SYNTHETIC: AOA_2_8_0 0x4dae40
// ??_G?$CClassLinker@VCShipSystemManager@@@@UAEPAXI@Z
// VTABLE: AOA_2_8_0 0x59e070
// class CClassLinker<CShipSystemManager>
// TEMPLATE: AOA_2_8_0 0x4daa30
// ??1?$CClassLinker@VCShipSystemManager@@@@UAE@XZ
// SYNTHETIC: AOA_2_8_0 0x4dae60
// ??_G?$CMultiConfig@VCSystemConfig@@I@@UAEPAXI@Z
// VTABLE: AOA_2_8_0 0x59e060
// class CMultiConfig<CSystemConfig, unsigned int>
// TEMPLATE: AOA_2_8_0 0x4dac10
// ??1?$CMultiConfig@VCSystemConfig@@I@@UAE@XZ
// TEMPLATE: AOA_2_8_0 0x4db1f0
// ?Remove@?$CVarArray@USSystemConfigEntry@@@@QAEXJJ@Z
// TEMPLATE: AOA_2_8_0 0x4db330
// ?Add@?$CVarArray@USSystemConfigEntry@@@@QAEIIPBUSSystemConfigEntry@@@Z
// FUNCTION: AOA_2_8_0 0x4db560
// ??0SSystemConfigEntry@@QAE@XZ
// TEMPLATE: AOA_2_8_0 0x4db580
// ??1?$CIndexList@V?$CPtrDataList@VCShipSystem@@@@@@QAE@XZ
// TEMPLATE: AOA_2_8_0 0x4db6d0
// ?MakeAt@?$CIndexList@V?$CPtrDataList@VCShipSystem@@@@@@QAEPAV?$CPtrDataList@VCShipSystem@@@@I@Z
// TEMPLATE: AOA_2_8_0 0x4db820
// ?DeleteAll@?$CIndexList@V?$CPtrDataList@VCShipSystem@@@@@@QAEXXZ
// FUNCTION: AOA_2_8_0 0x4d8e90
// ?HasGun@CGunSystemData@@QAE_NH@Z
// SYNTHETIC: AOA_2_8_0 0x4d49f0
// ??_GCShipSystemManager@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x4d9720
// ??1CGunSystemData@@UAE@XZ
CShipSystem::CShipSystem()
    : m_dwSystemId(s_dwNextSystemId++)
{
    Init();
    m_dwId = m_dwSystemId;
}

// FUNCTION: AOA_2_8_0 0x4d2f20
// ?IsGunSystem@CShipSystem@@UAE_NXZ
bool CShipSystem::IsGunSystem()
{
    return m_iType == ceSystemGun;
}

// FUNCTION: AOA_2_8_0 0x4d2f30
// ??1CShipSystem@@UAE@XZ
CShipSystem::~CShipSystem()
{
}

// FUNCTION: AOA_2_8_0 0x4d30b0
// ?CopyFrom@CShipSystem@@UAEXPAV1@_N@Z
void CShipSystem::CopyFrom(CShipSystem* pcSrc, bool bAll)
{
    m_cName = pcSrc->m_cName;
    m_cAC = pcSrc->m_cAC;
    m_dwB8 = pcSrc->m_dwB8;
    m_dwBC = pcSrc->m_dwBC;
    m_dwC0 = pcSrc->m_dwC0;
    m_bCustom = pcSrc->m_bCustom;
    if (bAll)
        m_dwId = pcSrc->m_dwId;
    SShipSystemDef cDef;
    pcSrc->GetDefinition(&cDef);
    SetDefinition(&cDef);
    if (bAll)
    {
        m_sItem.m_cName = pcSrc->m_sItem.m_cName;
        m_sItem.m_dwType = pcSrc->m_sItem.m_dwType;
    }
}

// FUNCTION: AOA_2_8_0 0x4d3180
// ?Reset@CShipSystem@@UAEXXZ
void CShipSystem::Reset()
{
    m_iType = ceSystemNone;
    m_fReceived = 0;
    m_fMax = 0;
    m_fLevel = 0;
    m_fCapacity = 0;
    m_fEnergy = 0;
    m_fMaxRate = 0;
    m_fMaxReceive = 0;
    m_fMinPower = 0;
    m_bEnabled = false;
    m_fWantedPower = 0;
    m_fDrawnPower = 0;
    m_cAC.Empty();
    m_dwB8 = 0xf;
    m_dwBC = 0;
    m_dwC0 = 0;
    m_bCustom = true;
    m_bRepair = false;
    m_bAutoRepair = false;
    m_bGetsRepair = false;
    m_bInHeatZone = false;
    m_bInRadiationZone = false;
}

// FUNCTION: AOA_2_8_0 0x4d3210
// ?SetEnabled@CShipSystem@@UAEX_N@Z
void CShipSystem::SetEnabled(bool bEnabled)
{
    m_bEnabled = bEnabled;
}

// The saved-system block: id, version, a size field, then the name, the
// definition, the second name, D0, A8, the third name and the four ids.
enum
{
    SHIPSYSTEMDATA_ID  = 0x55da7a01,
    SHIPSYSDATAVER = 0x40002
};

// The block of all systems (Read), and that of the gun groups
// (WriteWeaponConfig). The first name is the original's (assert text).
enum
{
    SYSTEM_MANAGER_DATA_ID   = 0x55867001,
    SYSTEM_MANAGER_DATA_OLD  = 0x5d39,          // the id of version 1
    SYSTEM_MANAGER_DATA_VER  = 2,
    WEAPONCONFIGID           = 0x739c0000,
    WEAPONCONFIGVER          = 0x10002
};

// FUNCTION: AOA_2_8_0 0x4d3220
// ?Write@CShipSystem@@UAEXPAVCDataStream@@@Z
void CShipSystem::Write(CDataStream* pcStream)
{
    pcStream->Write((uint32)SHIPSYSTEMDATA_ID);
    pcStream->Write((uint32)SHIPSYSDATAVER);
    uint32 uMark = pcStream->BeginBlock();
    pcStream->Write(m_cName);
    SShipSystemDef sDef;
    GetDefinition(&sDef);
    pcStream->WriteData(&sDef, sizeof(sDef));
    pcStream->Write(m_sItem.m_cName);
    pcStream->Write((uint32)m_sItem.m_dwType);
    pcStream->Write((uint32)m_bCustom);
    pcStream->Write(m_cAC);
    pcStream->Write((uint32)m_dwB8);
    pcStream->Write((uint32)m_dwBC);
    pcStream->Write((uint32)m_dwC0);
    pcStream->Write((uint32)m_dwId);
    pcStream->EndBlock(uMark);
}

#line 460
// FUNCTION: AOA_2_8_0 0x4d35b0
// ?Read@CShipSystem@@UAEXPAVCDataStream@@@Z
void CShipSystem::Read(CDataStream* pcStream)
{
    uint32 uID;
    pcStream->Read(uID);
#line 486
    AOA_ASSERT(uID == SHIPSYSTEMDATA_ID);
    uint32 uVer;
    pcStream->Read(uVer);
    uint32 uSize;
    pcStream->Read(uSize);
    if ((uVer & 0xffff0000) != (SHIPSYSDATAVER & 0xffff0000))
    {
        if (!ReadOldBlock(pcStream, uVer))
            pcStream->Skip(uSize);
        return;
    }
    uVer &= 0xffff;
    if (uVer >= 1)
    {
        m_cName.Read(*pcStream);
        SShipSystemDef sProperties;
        pcStream->ReadData(&sProperties, sizeof(sProperties));
        if (sProperties.eSystemType == ceSystemCannon || sProperties.eSystemType == 0xe ||
            sProperties.eSystemType == ceSystemTurret)
            sProperties.eSystemType = ceSystemGun;
#line 514
        AOA_ASSERT(sProperties.eSystemType != ceDepricated16);
        SetDefinition(&sProperties);
        pcStream->Read(m_sItem.m_cName);
        uint32 uD0;
        pcStream->Read(uD0);
        m_sItem.m_dwType = uD0;
        uint32 uValue;
        pcStream->Read(uValue);
        m_bCustom = uValue != 0;
        pcStream->Read(m_cAC);
        pcStream->Read(uValue);
        m_dwB8 = uValue;
        pcStream->Read((uint32&)m_dwBC);
        pcStream->Read((uint32&)m_dwC0);
    }
    if (uVer >= 2)
        pcStream->Read((uint32&)m_dwId);
}

// FUNCTION: AOA_2_8_0 0x4d39f0
// ?ReadOldBlock@CShipSystem@@QAE_NPAVCDataStream@@I@Z
// The body of a version 2 or 3 system block: version 3 saved the definition,
// version 2 a whole 300-byte database record.
bool CShipSystem::ReadOldBlock(CDataStream* pcStream, uint32 uVer)
{
    if (uVer == 3)
    {
        m_cName.Read(*pcStream);
        SShipSystemDef sDef;
        pcStream->ReadData(&sDef, sizeof(sDef));
        SetDefinition(&sDef);
        pcStream->Read(m_sItem.m_cName);
        uint32 uD0;
        pcStream->Read(uD0);
        m_sItem.m_dwType = uD0;
        return true;
    }
    else if (uVer == 2)
    {
        m_cName.Read(*pcStream);
        BYTE abRec[300];
        pcStream->ReadData(abRec, sizeof(abRec));
        Load((const SShipSystemRec*)abRec);
        pcStream->Read(m_sItem.m_cName);
        uint32 uD0;
        pcStream->Read(uD0);
        m_sItem.m_dwType = uD0;
        return true;
    }
    return false;
}

// FUNCTION: AOA_2_8_0 0x4d3ca0
// ?AddTypeName@CShipSystem@@QAEXAAVCStr@@_N@Z
void CShipSystem::AddTypeName(CStr& rcName, bool bShort)
{
    switch (m_iType)
    {
    case ceSystemPowerPlant:
        if (bShort)
            rcName.Format("%sPower", rcName.Str());
        else
            rcName.Format("%sPower Plant", rcName.Str());
        break;
    case ceSystemEngine:
        rcName.Format("%sEngine", rcName.Str());
        break;
    case ceSystemHyperDrive:
        if (bShort)
            rcName.Format("%sHypDrv", rcName.Str());
        else
            rcName.Format("%sHyper Drive", rcName.Str());
        break;
    case ceSystemInternalFuel:
        if (bShort)
            rcName.Format("%sIntFuel", rcName.Str());
        else
            rcName.Format("%sInternal Fuel Tank", rcName.Str());
        break;
    case ceSystemShield:
        rcName.Format("%sShield", rcName.Str());
        break;
    case ceSystemShieldGenerator:
        if (bShort)
            rcName.Format("%sShlGen", rcName.Str());
        else
            rcName.Format("%sShield Generator", rcName.Str());
        break;
    case ceSystemHull:
        rcName.Format("%sHull", rcName.Str());
        break;
    case ceSystemInternalHull:
        if (bShort)
            rcName.Format("%sI-Hull", rcName.Str());
        else
            rcName.Format("%sInternal Hull", rcName.Str());
        break;
    case ceSystemScanner:
        if (bShort)
            rcName.Format("%sECCM", rcName.Str());
        else
            rcName.Format("%sScanner", rcName.Str());
        break;
    case ceSystemECM:
        rcName.Format("%sECM", rcName.Str());
        break;
    case ceSystemCommunication:
        if (bShort)
            rcName.Format("%sComm", rcName.Str());
        else
            rcName.Format("%sCommunication", rcName.Str());
        break;
    case ceSystemCargo:
        rcName.Format("%sCargo", rcName.Str());
        break;
    case ceSystemHangar:
        rcName.Format("%sHangar", rcName.Str());
        break;
    case ceSystemGun:
        ((CGunSystemData*)this)->AddGradeName(rcName);
        break;
    case ceSystemMissile:
        rcName.Format("%sMissle", rcName.Str());
        break;
    case ceSystemExternalPod:
        if (bShort)
            rcName.Format("%sExtPod", rcName.Str());
        else
            rcName.Format("%sExternal Pod", rcName.Str());
        break;
    case ceSystemExternalFuel:
        if (bShort)
            rcName.Format("%sExtFuel", rcName.Str());
        else
            rcName.Format("%sExternal Fuel Tank", rcName.Str());
        break;
    case ceSystemRackMount:
        if (bShort)
            rcName.Format("%sRack", rcName.Str());
        else
            rcName.Format("%sRack Mount", rcName.Str());
        break;
    case ceSystemMissileLauncher:
        if (bShort)
            rcName.Format("%sMisl", rcName.Str());
        else
            rcName.Format("%sMissile Launcher", rcName.Str());
        break;
    case ceSystemGravDrive:
        if (bShort)
            rcName.Format("%sGDrv", rcName.Str());
        else
            rcName.Format("%sGrav Drive", rcName.Str());
        break;
    case ceSystemIDrive:
        if (bShort)
            rcName.Format("%sIDrv", rcName.Str());
        else
            rcName.Format("%sI Drive", rcName.Str());
        break;
    case ceSystemEWCenter:
        if (bShort)
            rcName.Format("%sEWc", rcName.Str());
        else
            rcName.Format("%sEW Center", rcName.Str());
        break;
    case ceSystemBridge:
        if (bShort)
            rcName.Format("%sBrdg", rcName.Str());
        else
            rcName.Format("%sBridge", rcName.Str());
        break;
    case ceSystemFlagBridge:
        if (bShort)
            rcName.Format("%sFBrdg", rcName.Str());
        else
            rcName.Format("%sFlag Bridge", rcName.Str());
        break;
    case ceSystemAuxCon:
        if (bShort)
            rcName.Format("%sACon", rcName.Str());
        else
            rcName.Format("%sAux Con", rcName.Str());
        break;
    case ceSystemReactor:
        if (bShort)
            rcName.Format("%sReac", rcName.Str());
        else
            rcName.Format("%sReactor", rcName.Str());
        break;
    case ceSystemNone:
        rcName.Format("%s.none.", rcName.Str());
        break;
    default:
        rcName.Format("%s.xxx.", rcName.Str());
        break;
    }
}

// FUNCTION: AOA_2_8_0 0x4d4340
// ?SetDefinition@CShipSystem@@UAEXPBUSShipSystemDef@@@Z
void CShipSystem::SetDefinition(const SShipSystemDef* pcDef)
{
    m_fMax = pcDef->m_fMax;
    m_fCapacity = pcDef->m_fCapacity;
    SetWantedPower(pcDef->m_fWantedPower);
    m_fDrawnPower = pcDef->m_fDrawnPower;
    m_fMaxRate = pcDef->m_fMaxRate;
    m_fMinPower = pcDef->m_fMinPower;
    m_iType = pcDef->eSystemType;
    m_fLevel = m_fMax;
}

// FUNCTION: AOA_2_8_0 0x4d4380
// ?Load@CShipSystem@@UAEXPBUSShipSystemRec@@@Z
void CShipSystem::Load(const SShipSystemRec* pcRec)
{
    m_fMax = pcRec->m_fMax;
    m_fCapacity = pcRec->m_fCapacity;
    SetWantedPower(pcRec->m_fWantedPower);
    m_fDrawnPower = pcRec->m_fDrawnPower;
    m_fMaxRate = pcRec->m_fMaxRate;
    m_fMinPower = pcRec->m_fMinPower;
    m_iType = pcRec->m_iType;
    m_fLevel = m_fMax;
    if (IsGunSystem())
        ((CGunSystemData*)this)->LoadGuns((const SGunSystemRec*)pcRec->m_abGuns);
}

// FUNCTION: AOA_2_8_0 0x4d43e0
// ?GetDefinition@CShipSystem@@UAEXPAUSShipSystemDef@@@Z
void CShipSystem::GetDefinition(SShipSystemDef* pcDef)
{
    memset(pcDef, 0, sizeof(SShipSystemDef));
    pcDef->m_fMax = m_fMax;
    pcDef->m_fCapacity = m_fCapacity;
    pcDef->m_fWantedPower = m_fWantedPower;
    pcDef->m_fDrawnPower = m_fDrawnPower;
    pcDef->m_fMaxRate = m_fMaxRate;
    pcDef->m_fMinPower = m_fMinPower;
    pcDef->eSystemType = m_iType;
}

// FUNCTION: AOA_2_8_0 0x4d4430
// ?GetState@CShipSystem@@QAEXPAUSShipSystemState@@@Z
void CShipSystem::GetState(SShipSystemState* pcState)
{
    pcState->m_fMax = m_fMax;
    pcState->m_fCapacity = m_fCapacity;
    pcState->m_fWantedPower = GetWantedPower();
    pcState->m_fDrawnPower = m_fDrawnPower;
    pcState->m_fMaxRate = m_fMaxRate;
    pcState->m_fMinPower = m_fMinPower;
    pcState->m_fEnergy = m_fEnergy;
    pcState->m_fLevel = m_fLevel;
    pcState->m_fReceived = m_fReceived;
    pcState->m_fMaxReceive = m_fMaxReceive;
    pcState->m_bEnabled = m_bEnabled;
}

// FUNCTION: AOA_2_8_0 0x4d4490
// ?Drain@CShipSystem@@UAEXMPAM0@Z
void CShipSystem::Drain(float fTime, float* pfUsed, float* pfOut)
{
    if (!m_bEnabled)
    {
        *pfUsed = 0.0f;
        *pfOut = 0.0f;
        return;
    }
    m_fReceived = fTime * m_fMinPower;
    *pfUsed = fTime * m_fDrawnPower;
    *pfOut = 0.0f;
}

// FUNCTION: AOA_2_8_0 0x4d44e0
// ?Charge@CShipSystem@@UAEMM@Z
float CShipSystem::Charge(float fAvail)
{
    if (!m_bEnabled)
        return 0.0f;
    float fRoom = m_fMaxReceive - m_fReceived;
    float fAmount = fRoom * 0.25f;
    float fMin = m_fCapacity * 0.2f;
    if (fAmount < fMin)
        fAmount = fMin;
    if (fAmount > fAvail)
        fAmount = fAvail;
    if (fAmount > fRoom)
        fAmount = fRoom;
    m_fEnergy += fAmount;
    m_fReceived += fAmount;
    return fAmount;
}

// FUNCTION: AOA_2_8_0 0x4d4580
// ?Tick@CShipSystem@@UAEXM@Z
void CShipSystem::Tick(float)
{
    NotifyViews(1, 0);
}

#line 788
// FUNCTION: AOA_2_8_0 0x4d46f0
// ?UpdateView@CShipSystem@@UAEXPAV?$CLinkedView@VCShipSystem@@@@HH@Z
void CShipSystem::UpdateView(CLinkedView<CShipSystem>* pcGenView, int iWhat, int)
{
#line 1014
    AOA_ASSERT(pcGenView);
    switch (iWhat)
    {
    case 0:
        pcGenView->OnUpdate(0);
        break;
    case 1:
        {
            SShipSystemState cState;
            GetState(&cState);
            ((CShipSysView*)pcGenView)->OnState(&cState);
        }
        break;
    }
}

// FUNCTION: AOA_2_8_0 0x4d47b0
// ?TakeDamage@CShipSystem@@UAE_NPAM00@Z
// Soaks up to 5% of the system's maximum from the damage; the whole damage
// comes off the level. pfPercent gets the share of the level lost.
bool CShipSystem::TakeDamage(float* pfPercent, float* pfDamage, float* pfArg3)
{
    if (m_fLevel <= 0.0f)
        return false;
    float fAbsorb = m_fMax * 0.05f;
    if (fAbsorb > *pfDamage)
        fAbsorb = *pfDamage;
    float fOld = m_fLevel;
    m_fLevel -= *pfDamage;
    *pfDamage -= fAbsorb;
    if (pfPercent)
        *pfPercent = (fOld - m_fLevel) / fOld * 100.0f;
    return true;
}

// FUNCTION: AOA_2_8_0 0x4d4830
// ??0CShipSystemManager@@QAE@XZ
CShipSystemManager::CShipSystemManager()
{
    Init();
}

// FUNCTION: AOA_2_8_0 0x4d4a10
// ??1CShipSystemManager@@UAE@XZ
CShipSystemManager::~CShipSystemManager()
{
    if (m_psMain)
    {
        delete m_psMain;
        m_psMain = NULL;
    }
    m_cSystems.RemoveAll();
}

// FUNCTION: AOA_2_8_0 0x4d4d10
// ?RemoveAllSystems@CShipSystemManager@@QAEXXZ
// Drop every system and group, then tell the linked partners (1: cleared).
void CShipSystemManager::RemoveAllSystems()
{
    m_fLastTick = 0.0f;
    m_cGroups.DeleteAll();
    m_cSystems.RemoveAll();
    m_pcIter = NULL;
    Notify(0, 1, (unsigned long)this);
    RecountSystems();
}

// Adds a system that has no definition yet (placeholder name).
static inline CShipSystem* MakeSystem(CShipSystemManager* pcSystems, const CStr& rcName, int eType)
{
    return pcSystems->AddSystem(rcName, eType);
}

// FUNCTION: AOA_2_8_0 0x4d4e70
// ?CopyFrom@CShipSystemManager@@QAEXPAV1@_N@Z
void CShipSystemManager::CopyFrom(CShipSystemManager* pcSrc, bool bAppend)
{
    if (!bAppend)
        Clear();
    for (CPtrDNode<CShipSystem>* pcNode = pcSrc->m_cSystems.GetFirstNode(); pcNode; pcNode = pcNode->GetNext())
    {
        CShipSystem* pcSys = pcNode->GetItem();
        CShipSystem* pcNew = MakeSystem(this, CStr(""), pcSys->m_iType);
        pcNew->CopyFrom(pcSys, true);
    }
    Notify(0, 2, (unsigned long)this);
}

#line 1219
// FUNCTION: AOA_2_8_0 0x4d4fe0
// ?Read@CShipSystemManager@@QAEXAAVCDataStream@@@Z
void CShipSystemManager::Read(CDataStream& rcStream)
{
    uint32 uID;
    rcStream.Read(uID);
    if (uID == SYSTEM_MANAGER_DATA_OLD)
    {
        ReadOld(rcStream, 1);
        return;
    }
#line 1230
    AOA_ASSERT(uID == SYSTEM_MANAGER_DATA_ID);
    uint32 uVer;
    rcStream.Read(uVer);
    uint32 uSize;
    rcStream.Read(uSize);
    if (uVer != SYSTEM_MANAGER_DATA_VER)
    {
        if (!ReadOld(rcStream, uVer))
            rcStream.Skip(uSize);
        return;
    }
    RemoveAllSystems();
    uint32 uCount;
    rcStream.Read(uCount);
    for (uint32 i = 0; i < uCount; i++)
    {
        uint32 uType;
        rcStream.Read(uType);
        if (uType == ceSystemCannon || uType == 0xe || uType == ceSystemTurret)
            uType = ceSystemGun;
#line 1260
        AOA_ASSERT(uType != ceDepricated16);
        CShipSystem* pcSystem = AddSystem(CStr(""), uType);
#line 1263
        AOA_ASSERT(pcSystem);
        pcSystem->Read(&rcStream);
        if (pcSystem->IsGunSystem() && ((CGunSystemData*)pcSystem)->GetGrade() == 0 &&
            m_cGroups.IsUsed(ceSystemGun))
        {
            m_cGroups[ceSystemGun]->RemoveAll();
        }
    }
    Notify(0, 2, (unsigned long)this);
}

// The counterpart of Read, which only CSceneObj::Write used. The linker dropped both.
void CShipSystemManager::Write(CDataStream& rcStream)
{
    rcStream.Write((uint32)SYSTEM_MANAGER_DATA_ID);
    rcStream.Write((uint32)SYSTEM_MANAGER_DATA_VER);
    uint32 uMark = rcStream.BeginBlock();
    rcStream.Write(m_cSystems.GetCount());
    for (CShipSystem* pcSystem = Get(-1); pcSystem; pcSystem = GetNext())
    {
        rcStream.Write((uint32)pcSystem->m_iType);
        pcSystem->Write(&rcStream);
    }
    rcStream.EndBlock(uMark);
}

// FUNCTION: AOA_2_8_0 0x4d5440
// ?ReadOld@CShipSystemManager@@QAE_NAAVCDataStream@@I@Z
bool CShipSystemManager::ReadOld(CDataStream& rcStream, uint32 uVer)
{
    if (uVer == 1)
    {
        uint32 uSize;
        rcStream.Read(uSize);
        uint32 uCount;
        rcStream.Read(uCount);
        for (uint32 i = 0; i < uCount; i++)
        {
            CStr cName(rcStream.GetReadPtr(0));
            rcStream.Skip(cName.GetLength() + 1);
            SShipSystemDef sDef;
            rcStream.ReadData(&sDef, sizeof(sDef));
            CShipSystem* pcSystem = FindByName(cName);
            if (!pcSystem)
                pcSystem = AddSystem(cName, sDef.eSystemType);
            pcSystem->SetDefinition(&sDef);
            if (pcSystem->IsGunSystem() && ((CGunSystemData*)pcSystem)->GetGrade() == 0 &&
                m_cGroups.IsUsed(ceSystemGun))
            {
                m_cGroups[ceSystemGun]->RemoveAll();
            }
        }
        return true;
    }
    return false;
}

// FUNCTION: AOA_2_8_0 0x4d5800
// ?AddSystemDef@CShipSystemManager@@QAEPAVCShipSystem@@ABVCStr@@PBUSShipSystemDef@@@Z
CShipSystem* CShipSystemManager::AddSystemDef(const CStr& rcName, const SShipSystemDef* pcDef)
{
    CShipSystem* pcSystem = AddSystem(rcName, pcDef->eSystemType);
    pcSystem->SetDefinition(pcDef);
    if (pcSystem->IsGunSystem() && ((CGunSystemData*)pcSystem)->GetGrade() == 0 &&
        m_cGroups.IsUsed(ceSystemGun))
    {
        m_cGroups[ceSystemGun]->RemoveAll();
    }
    return pcSystem;
}

// FUNCTION: AOA_2_8_0 0x4d5910
// ?TickSystems@CShipSystemManager@@QAEXXZ
void CShipSystemManager::TickSystems()
{
    float fNow = (float)g_cTimer.Now();
    if (m_fLastTick == 0.0f)
    {
        m_fLastTick = fNow;
        return;
    }
    float fTime = fNow - m_fLastTick;
    if (fTime < 5000.0f)
        return;
    fTime /= 1000.0f;
    m_fLastTick = fNow;
    float fIdle = 0.0f;
    float fCharged = 0.0f;
    CPtrDNode<CShipSystem>* pcNode;
    for (pcNode = m_cSystems.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
    {
        CShipSystem* pcSys = pcNode->m_pcItem;
        if (pcSys->m_fLevel <= 0.0f)
            pcSys->m_fEnergy = 0.0f;
        else if (pcSys->m_bEnabled)
        {
            float f = pcSys->GetPower(fTime);
            if (f != 0.0f)
                fCharged += f;
            else
                fIdle += pcSys->GetMaxRate() * fTime;
        }
    }
    for (pcNode = m_cSystems.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
    {
        CShipSystem* pcSys = pcNode->m_pcItem;
        if (pcSys->m_fLevel != 0.0f && pcSys->m_bEnabled)
        {
            float f = pcSys->GetPower(fTime);
            if (f != 0.0f)
                fCharged += f;
            else
                fIdle += pcSys->GetMaxRate() * fTime;
        }
    }
    for (pcNode = m_cSystems.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
        pcNode->m_pcItem->Tick(fTime);
    RepairSystems(fTime, 1.0f);
}

// FUNCTION: AOA_2_8_0 0x4d5aa0
// ?TickPower@CShipSystemManager@@QAEXM@Z
void CShipSystemManager::TickPower(float)
{
    float fA;
    float fB;
    float fUsed = 0.0f;
    float fWanted = 0.0f;
    float fNow = (float)g_cTimer.Now();
    if (m_fLastTick == 0.0f)
    {
        m_fLastTick = fNow;
        return;
    }
    float fTime = fNow - m_fLastTick;
    if (fTime < 30.0f)
        return;
    fTime /= 1000.0f;
    CShipSystem* pcSource = NULL;
    float fSupply = 0.0f;
    float fDrawn = 0.0f;
    m_fLastTick = fNow;
    CPtrDNode<CShipSystem>* pcNode;
    for (pcNode = m_cSystems.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
    {
        CShipSystem* pcSys = pcNode->m_pcItem;
        if (pcSys->m_fLevel <= 0.0f)
            pcSys->m_fEnergy = 0.0f;
        else if (pcSys->m_bEnabled)
        {
            float f = pcSys->GetPower(fTime);
            if (f != 0.0f)
            {
                fSupply += f;
                pcSource = pcSys;
            }
            else
            {
                fA = 0.0f;
                fB = 0.0f;
                pcSys->Drain(fTime, &fA, &fB);
                fDrawn += fTime * pcSys->m_fDrawnPower;
                if (fA > 0.0f)
                    fUsed += fA;
                if (fB > 0.0f)
                    fWanted += fB;
            }
        }
    }
    if (!pcSource)
        return;
    pcSource->m_fDrawnPower = fDrawn / fTime;
    float fTotal = fUsed;
    pcSource->m_fWantedPower = fUsed / fTime;
    if (fWanted > 0.0f)
    {
        fSupply -= fUsed;
        float fLast = 0.0f;
        while (fSupply > 0.0f && fSupply != fLast)
        {
            fLast = fSupply;
            for (pcNode = m_cSystems.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
            {
                CShipSystem* pcSys = pcNode->m_pcItem;
                if (pcSys->m_fLevel <= 0.0f)
                    pcSys->m_fEnergy = 0.0f;
                else if (pcSys->m_bEnabled && pcSys->m_iType != ceSystemPowerPlant)
                {
                    if (pcSys->GetEnergy() >= pcSys->GetCapacity())
                        pcSys->m_fEnergy = pcSys->GetCapacity();
                    else
                    {
                        if (pcSys->m_fReceived < pcSys->m_fMaxReceive)
                        {
                            float f = pcSys->Charge(fSupply);
                            fTotal += f;
                            fSupply -= f;
                        }
                        if (fSupply <= 0.0f)
                            goto done;
                    }
                }
            }
        }
    }
done:
    pcSource->m_fWantedPower = fTotal / fTime;
    for (pcNode = m_cSystems.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
        pcNode->m_pcItem->Tick(fTime);
    RepairSystems(fTime, 1.0f);
}

// FUNCTION: AOA_2_8_0 0x4d5db0
// ?GetAt@CShipSystemManager@@QAEPAVCShipSystem@@H@Z
CShipSystem* CShipSystemManager::GetAt(int iIndex)
{
    CPtrDNode<CShipSystem>* pcNode = m_cSystems.m_pcFirstNode;
    for (int i = 0; pcNode; i++)
    {
        if (i == iIndex)
            return pcNode->m_pcItem;
        pcNode = pcNode->m_pcNext;
    }
    return NULL;
}

// FUNCTION: AOA_2_8_0 0x4d5de0
// ?FindById@CShipSystemManager@@QAEPAVCShipSystem@@K@Z
CShipSystem* CShipSystemManager::FindById(DWORD dwId)
{
    for (CPtrDNode<CShipSystem>* pcNode = m_cSystems.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
        if (pcNode->m_pcItem->m_dwId == dwId)
            return pcNode->m_pcItem;
    return NULL;
}

// FUNCTION: AOA_2_8_0 0x4d5e10
// ?FindGunById@CShipSystemManager@@QAEPAVCShipSystem@@KH@Z
// iIndex 0 finds the first gun system with that ID; otherwise the iIndex'th,
// or the last one when there are fewer.
CShipSystem* CShipSystemManager::FindGunById(DWORD dwId, int iIndex)
{
    CPtrDNode<CShipSystem>* pcNode;
    if (iIndex == 0)
    {
        for (pcNode = m_cSystems.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
        {
            CShipSystem* pcSystem = pcNode->m_pcItem;
            if (pcSystem->m_dwId == dwId && pcSystem->IsGunSystem())
                return pcNode->m_pcItem;
        }
        return NULL;
    }
    int iCount = 0;
    for (pcNode = m_cSystems.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
    {
        CShipSystem* pcSystem = pcNode->m_pcItem;
        if (pcSystem->m_dwId == dwId && pcSystem->IsGunSystem())
            iCount++;
    }
    if (iCount)
    {
        for (pcNode = m_cSystems.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
        {
            CShipSystem* pcSystem = pcNode->m_pcItem;
            if (pcSystem->m_dwId == dwId && pcSystem->IsGunSystem())
            {
                iCount--;
                iIndex--;
                if (iCount == 0 || iIndex == 0)
                    return pcNode->m_pcItem;
            }
        }
    }
    return NULL;
}

#line 2063
// SYNTHETIC: AOA_2_8_0 0x4d7170
// ??_GCECMSystemData@@UAEPAXI@Z
// SYNTHETIC: AOA_2_8_0 0x4d7190
// ??_GCReactorSystemData@@UAEPAXI@Z
// SYNTHETIC: AOA_2_8_0 0x4d71b0
// ??_GCAuxConSystemData@@UAEPAXI@Z
// SYNTHETIC: AOA_2_8_0 0x4d71d0
// ??_GCEWCenterSystemData@@UAEPAXI@Z
// SYNTHETIC: AOA_2_8_0 0x4d71f0
// ??_GCFlagBridgeSystemData@@UAEPAXI@Z
// SYNTHETIC: AOA_2_8_0 0x4d7210
// ??_GCGravDriveSystemData@@UAEPAXI@Z
// SYNTHETIC: AOA_2_8_0 0x4d7230
// ??_GCIDriveSystemData@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x4d7250
// ??1CPowerPlantSystemData@@UAE@XZ
// FUNCTION: AOA_2_8_0 0x4d7440
// ??1CEngineSystemData@@UAE@XZ
// FUNCTION: AOA_2_8_0 0x4d7630
// ??1CECMSystemData@@UAE@XZ
// FUNCTION: AOA_2_8_0 0x4d7820
// ??1CReactorSystemData@@UAE@XZ
// FUNCTION: AOA_2_8_0 0x4d7a10
// ??1CAuxConSystemData@@UAE@XZ
// FUNCTION: AOA_2_8_0 0x4d7c00
// ??1CEWCenterSystemData@@UAE@XZ
// FUNCTION: AOA_2_8_0 0x4d7df0
// ??1CFlagBridgeSystemData@@UAE@XZ
// FUNCTION: AOA_2_8_0 0x4d7fe0
// ??1CGravDriveSystemData@@UAE@XZ
// FUNCTION: AOA_2_8_0 0x4d81d0
// ??1CIDriveSystemData@@UAE@XZ

// FUNCTION: AOA_2_8_0 0x4d65f0
// ?Drain@CShieldSystemData@@UAEXMPAM0@Z
// FUNCTION: AOA_2_8_0 0x4d66e0
// ?Tick@CShieldSystemData@@UAEXM@Z
// FUNCTION: AOA_2_8_0 0x4d6940
// ?TakeDamage@CShieldSystemData@@UAE_NPAM00@Z
// FUNCTION: AOA_2_8_0 0x4d69d0
// ?Drain@CEngineSystemData@@UAEXMPAM0@Z
// FUNCTION: AOA_2_8_0 0x4d6a60
// ?Charge@CEngineSystemData@@UAEMM@Z
// FUNCTION: AOA_2_8_0 0x4d6d20
// ?Drain@CScannerSystemData@@UAEXMPAM0@Z
// FUNCTION: AOA_2_8_0 0x4d6e20
// ?Drain@CECMSystemData@@UAEXMPAM0@Z
// FUNCTION: AOA_2_8_0 0x4d6f00
// ?Tick@CECMSystemData@@UAEXM@Z
// FUNCTION: AOA_2_8_0 0x4d7080
// ?GetPower@CPowerPlantSystemData@@UAEMM@Z
// FUNCTION: AOA_2_8_0 0x4d70a0
// ?Charge@CPowerPlantSystemData@@UAEMM@Z
// FUNCTION: AOA_2_8_0 0x4d70b0
// ?TakeDamage@CIDriveSystemData@@UAE_NPAM00@Z

// FUNCTION: AOA_2_8_0 0x4d5ed0
// ?Create@CShipSystem@@SAPAV1@PBDI@Z
// Makes the system for one type and names it. 0xd, 0xe and 0x11 are
// guns as well; ceDepricated16 is fatal.
CShipSystem* CShipSystem::Create(const char* pszName, unsigned int eType)
{
    CShipSystem* pcSystem;
    if (eType == ceSystemCannon || eType == 0xe || eType == ceSystemTurret)
        eType = ceSystemGun;
#line 1785
    AOA_ASSERT(eType != ceDepricated16);
    switch (eType)
    {
    case ceSystemGun:
        pcSystem = new CGunSystemData;
        break;
    case ceSystemShield:
        pcSystem = new CShieldSystemData;
        break;
    case ceSystemPowerPlant:
        pcSystem = new CPowerPlantSystemData;
        break;
    case ceSystemEngine:
        pcSystem = new CEngineSystemData;
        break;
    case ceSystemECM:
        pcSystem = new CECMSystemData;
        break;
    case ceSystemScanner:
        pcSystem = new CScannerSystemData;
        break;
    case ceSystemRackMount:
        pcSystem = new CMountSystemData;
        break;
    case ceSystemMissile:
        pcSystem = new CMissileSystemData;
        break;
    case ceSystemReactor:
        pcSystem = new CReactorSystemData;
        break;
    case ceSystemAuxCon:
        pcSystem = new CAuxConSystemData;
        break;
    case ceSystemEWCenter:
        pcSystem = new CEWCenterSystemData;
        break;
    case ceSystemFlagBridge:
        pcSystem = new CFlagBridgeSystemData;
        break;
    case ceSystemGravDrive:
        pcSystem = new CGravDriveSystemData;
        break;
    case ceSystemIDrive:
        pcSystem = new CIDriveSystemData;
        break;
    case ceSystemHyperDrive:
    case ceSystemInternalFuel:
    case ceSystemShieldGenerator:
    case ceSystemHull:
    case ceSystemCommunication:
    case ceSystemCargo:
    case ceSystemHangar:
    case ceSystemExternalPod:
    case ceSystemExternalFuel:
    case ceSystemInternalHull:
    case ceSystemMissileLauncher:
    case ceSystemBridge:
        pcSystem = new CShipSystem;
        break;
    default:
        g_cLog.Printf("WARNING - Unknown system type [%d]", eType);
        pcSystem = new CShipSystem;
        break;
    }
    if (pcSystem)
    {
        pcSystem->m_cName = pszName;
        pcSystem->m_iType = eType;
    }
    return pcSystem;
}

// GLOBAL: AOA_2_8_0 0x5e427c
float CShieldSystemData::s_fScale;

// The subclasses' deleting dtors call their (compiler-made) dtors, which
// inline ~CShipSystem.
// SYNTHETIC: AOA_2_8_0 0x4d7130
// ??_GCPowerPlantSystemData@@UAEPAXI@Z
// SYNTHETIC: AOA_2_8_0 0x4d7150
// ??_GCEngineSystemData@@UAEPAXI@Z
#line 1659
// FUNCTION: AOA_2_8_0 0x4d83c0
// ?AddSystem@CShipSystemManager@@QAEPAVCShipSystem@@ABVCStr@@H@Z
CShipSystem* CShipSystemManager::AddSystem(const CStr& rcName, int eType)
{
#line 1881
    AOA_ASSERT(eType < ceSystemLast);
    CShipSystem* pcSystem = CShipSystem::Create(rcName.Str(), eType);
#line 1884
    AOA_ASSERT(pcSystem);
    if (!m_cGroups.IsUsed(eType))
        m_cGroups.MakeAt(eType);
    unsigned long dwKey = pcSystem->m_dwSystemId;
    m_cGroups[eType]->AddItem(pcSystem, dwKey, false);
    dwKey = pcSystem->m_dwSystemId;
    m_cSystems.AddItem(pcSystem, dwKey, true);
    RecountSystems();
    return pcSystem;
}

// FUNCTION: AOA_2_8_0 0x4d84b0
// ?FindByName@CShipSystemManager@@QAEPAVCShipSystem@@PBD@Z
CShipSystem* CShipSystemManager::FindByName(const char* pcName)
{
    for (CPtrDNode<CShipSystem>* pcNode = m_cSystems.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
        if (pcNode->GetItem()->m_cName == pcName)
            return pcNode->GetItem();
    return NULL;
}

// FUNCTION: AOA_2_8_0 0x4d8530
// ?GetLevelPercent@CShipSystemManager@@QAECXZ
signed char CShipSystemManager::GetLevelPercent()
{
    float fLevel = 0;
    float fCount = 0;
    float fMax = 0;
    for (CPtrDNode<CShipSystem>* pcNode = m_cSystems.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
    {
        CShipSystem* pcSystem = pcNode->m_pcItem;
        SShipSystemDef cDef;
        pcSystem->GetDefinition(&cDef);
        if (cDef.eSystemType != 4)
        {
            fCount += 1.0f;
            // read into locals first: that loads the member before the sum
            float fSysLevel = pcSystem->m_fLevel;
            fLevel += fSysLevel;
            float fSysMax = pcSystem->m_fMax;
            fMax += fSysMax;
        }
    }
    if (fCount == 0 || fMax == 0)
        return 0;
    signed char cPercent = (signed char)(fLevel / fCount / (fMax / fCount) * 100.0f);
    if (cPercent < 0)
        return 0;
    if (cPercent > 100)
        return 100;
    return cPercent;
}

inline unsigned int CShipSystemManager::CalcMuzzleSpeed()
{
    unsigned int uSum = 0;
    int iWeight = 0;
    for (CPtrDNode<CShipSystem>* pcNode = m_cGroups[ceSystemGun]->m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
    {
        CGunSystemData* pcGuns = (CGunSystemData*)pcNode->m_pcItem;
        if (pcGuns->IsReady())
        {
            int iGunWeight = ((signed char)pcGuns->m_iGrade >> 2) + 1;
            uSum += pcGuns->m_usMuzzleSpeed * iGunWeight;
            iWeight += iGunWeight;
        }
    }
    if (iWeight)
        return m_uMuzzleSpeed = (uSum + (iWeight >> 1)) / iWeight;
    return m_uMuzzleSpeed;
}
// FUNCTION: AOA_2_8_0 0x4d8600
// ?Update@CShipSystemManager@@QAEIXZ
unsigned int CShipSystemManager::Update()
{
    if (!m_cGroups.IsUsed(ceSystemGun))
        return 0;
    return CalcMuzzleSpeed();
}

#line 2597
// Compiled from the headers (inlines, template members and deleting destructors).
// FUNCTION: AOA_2_8_0 0x4d6400
// ??1CShieldSystemData@@UAE@XZ
// FUNCTION: AOA_2_8_0 0x4d6b30
// ??1CScannerSystemData@@UAE@XZ

// The deleting destructor as called through the second base class (for CShipSystemManager also the third).
// SYNTHETIC: AOA_2_8_0 0x4db950
// ??_ECEWCenterSystemData@@WEA@AEPAXI@Z
// SYNTHETIC: AOA_2_8_0 0x4db960
// ??_ECEngineSystemData@@WEA@AEPAXI@Z
// SYNTHETIC: AOA_2_8_0 0x4db970
// ??_ECFlagBridgeSystemData@@WEA@AEPAXI@Z
// SYNTHETIC: AOA_2_8_0 0x4db980
// ??_ECScannerSystemData@@WEA@AEPAXI@Z
// SYNTHETIC: AOA_2_8_0 0x4db990
// ??_ECGravDriveSystemData@@WEA@AEPAXI@Z
// SYNTHETIC: AOA_2_8_0 0x4db9a0
// ??_ECECMSystemData@@WEA@AEPAXI@Z
// SYNTHETIC: AOA_2_8_0 0x4db9b0
// ??_ECReactorSystemData@@WEA@AEPAXI@Z
// SYNTHETIC: AOA_2_8_0 0x4db9c0
// ??_ECAuxConSystemData@@WEA@AEPAXI@Z
// SYNTHETIC: AOA_2_8_0 0x4db9d0
// ??_ECShipSystem@@WEA@AEPAXI@Z
// SYNTHETIC: AOA_2_8_0 0x4db9e0
// ??_ECShipSystemManager@@WEA@AEPAXI@Z
// SYNTHETIC: AOA_2_8_0 0x4db9f0
// ??_ECShipSystemManager@@WFI@AEPAXI@Z
// SYNTHETIC: AOA_2_8_0 0x4dba00
// ??_ECIDriveSystemData@@WEA@AEPAXI@Z
// SYNTHETIC: AOA_2_8_0 0x4dba10
// ??_ECPowerPlantSystemData@@WEA@AEPAXI@Z
// SYNTHETIC: AOA_2_8_0 0x4dba20
// ??_ECShieldSystemData@@WEA@AEPAXI@Z

// FUNCTION: AOA_2_8_0 0x4d86a0
// ?MoveSystem@CShipSystemManager@@QAEXPAVCShipSystem@@H@Z
void CShipSystemManager::MoveSystem(CShipSystem* pcSystem, int iIndex)
{
    CPtrDNode<CShipSystem>* pcNode = m_cSystems.FindNode(pcSystem);
#line 2042
    AOA_ASSERT(pcNode);
    if (iIndex >= (int)m_cSystems.GetCount())
        pcNode->MoveAfter(m_cSystems.m_pcLastNode);
    else if (iIndex <= 0)
        pcNode->MoveBefore(m_cSystems.m_pcFirstNode);
    else
    {
        CPtrDNode<CShipSystem>* pcRef = m_cSystems.GetNodeAt(iIndex);
        if (pcRef)
            pcNode->MoveBefore(pcRef);
    }
}

// FUNCTION: AOA_2_8_0 0x4d89e0
// ?GetNthUntyped@CShipSystemManager@@QAEPAVCShipSystem@@H@Z
CShipSystem* CShipSystemManager::GetNthUntyped(int iIndex)
{
    for (CPtrDNode<CShipSystem>* pcNode = m_cSystems.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
    {
        CShipSystem* pcSystem = pcNode->m_pcItem;
        if (pcSystem && pcSystem->m_iType == ceSystemPowerPlant && iIndex-- == 0)
            return pcSystem;
    }
    return NULL;
}

// FUNCTION: AOA_2_8_0 0x4d8a20
// ?RepairSystems@CShipSystemManager@@QAEXMM@Z
void CShipSystemManager::RepairSystems(float fTime, float fScale)
{
    float fWanting = 0.0f;
    CPtrDNode<CShipSystem>* pcNode;
    for (pcNode = m_cSystems.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
    {
        CShipSystem* pcSys = pcNode->m_pcItem;
        if (pcSys->m_iType == ceSystemShield)
            continue;
        if ((m_fRepairPoints > 0.0f && pcSys->m_bRepair) || (m_fRepairPoints > m_fAutoRepairPoint && pcSys->m_bAutoRepair))
        {
            fWanting += 1.0f;
            pcSys->m_bGetsRepair = true;
        }
        else
        {
            pcSys->m_bRepair = false;
            pcSys->m_bGetsRepair = false;
        }
    }
    if (fWanting > 0.0f)
    {
        fTime = fTime * m_fRepairRate / fWanting * fScale;
        for (pcNode = m_cSystems.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
        {
            CShipSystem* pcSys = pcNode->m_pcItem;
            if (pcSys->m_bGetsRepair && m_fRepairPoints > 0.0f)
            {
                pcSys->m_fLevel = pcSys->GetLevel() + fTime;
                if (!m_bUnlimited)
                    m_fRepairPoints -= fTime;
                if (pcSys->GetLevel() > pcSys->GetMax())
                    pcSys->m_fLevel = pcSys->GetMax();
            }
            pcSys->m_bGetsRepair = false;
        }
        if (m_fRepairPoints < 0.0f)
            m_fRepairPoints = 0.0f;
    }
    NotifyViews(1, 0);
}

// FUNCTION: AOA_2_8_0 0x4d8cc0
// ?SaveConfig@CShipSystemManager@@UAEXPAVCSystemConfig@@I@Z
void CShipSystemManager::SaveConfig(CSystemConfig* pcConfig, unsigned int uConfig)
{
    pcConfig->Save(m_cSystems);
    pcConfig->m_uId = uConfig;
    if (m_i98 >= 0)
        pcConfig->m_iGunGroup = m_i98;
}

// FUNCTION: AOA_2_8_0 0x4d8cf0
// ?ApplyConfig@CShipSystemManager@@UAEXPAVCSystemConfig@@I@Z
void CShipSystemManager::ApplyConfig(CSystemConfig* pcConfig, unsigned int uConfig)
{
    pcConfig->Apply(m_cSystems);
    SetCurrentValue(pcConfig->m_iGunGroup);
}

// FUNCTION: AOA_2_8_0 0x4d8ee0
// ?InitConfig@CShipSystemManager@@UAEXPAVCSystemConfig@@I@Z
void CShipSystemManager::InitConfig(CSystemConfig* pcConfig, unsigned int uConfig)
{
    pcConfig->m_uId = uConfig;
}

// the system of the type that best matches the ID and name (both, else either)
// FUNCTION: AOA_2_8_0 0x4d8ef0
// ?FindBest@CShipSystemManager@@QAEPAVCShipSystem@@HKPBD@Z
CShipSystem* CShipSystemManager::FindBest(int iType, DWORD dwId, const char* pcName)
{
    CPtrDNode<CShipSystem>* pcBest = NULL;
    unsigned int uBest = 0;
    for (CPtrDNode<CShipSystem>* pcNode = m_cSystems.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
    {
        CShipSystem* pcSystem = pcNode->m_pcItem;
        if (pcSystem->m_iType != iType)
            continue;
        unsigned int uScore = 0;
        if (pcSystem->m_dwId == dwId)
            uScore = 1;
        const char* pcWant = pcName ? pcName : "";
        if (strcmp(pcSystem->m_cName.Str(), pcWant) == 0)
            uScore++;
        if (uScore > uBest)
        {
            pcBest = pcNode;
            uBest = uScore;
            if (uScore == 2)
                break;
        }
    }
    if (pcBest)
        return pcBest->m_pcItem;
    return NULL;
}

// FUNCTION: AOA_2_8_0 0x4d8fb0
// ?WriteWeaponConfig@CShipSystemManager@@QAEXAAVCDataStream@@@Z
void CShipSystemManager::WriteWeaponConfig(CDataStream& rcStream)
{
    rcStream.Write((uint32)WEAPONCONFIGID);
    rcStream.Write((uint32)WEAPONCONFIGVER);
    if (!m_cGroups.IsUsed(ceSystemGun))
    {
        rcStream.Write((uint32)0);
        return;
    }
    rcStream.Write(m_cGroups[ceSystemGun]->GetCount());
    for (CPtrDNode<CShipSystem>* pcNode = m_cGroups[ceSystemGun]->m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
    {
        CGunSystemData* pcGun = (CGunSystemData*)pcNode->m_pcItem;
        rcStream.Write((uint32)pcGun->m_iType);
        rcStream.Write((uint32)pcGun->m_dwId);
        rcStream.Write(pcGun->m_cName);
        pcGun->SaveConfig(&rcStream);
    }
}

#line 2098
// FUNCTION: AOA_2_8_0 0x4d9310
// ?ReadWeaponConfig@CShipSystemManager@@QAE_NAAVCDataStream@@@Z
bool CShipSystemManager::ReadWeaponConfig(CDataStream& rcStream)
{
    uint32 uID;
    rcStream.Read(uID);
    if (uID != WEAPONCONFIGID)
    {
        rcStream.RewindWrite(sizeof(uID));
        return false;
    }
    uint32 uVer;
    rcStream.Read(uVer);
    uint32 uCount;
    rcStream.Read(uCount);
    if ((uVer & 0xffff) <= 1)
    {
        CStr cName(0x80);
        for (uint32 i = 0; i < uCount; i++)
        {
            cName.Empty();
            rcStream.Read(cName);
            CShipSystem* pcSys = FindByName(cName);
            if (!pcSys)
                return false;
#line 2293
            AOA_ASSERT(pcSys->IsGunSystem());
            if (!((CGunSystemData*)pcSys)->LoadConfig(&rcStream))
                return false;
        }
    }
    else if ((uVer & 0xffff) == 2)
    {
        CStr cName(0x80);
        CGunSystemData cUnknown;        // reads past a gun that is gone
        for (uint32 i = 0; i < uCount; i++)
        {
            cName.Empty();
            uint32 uType;
            rcStream.Read(uType);
            uint32 uId;
            rcStream.Read(uId);
            rcStream.Read(cName);
            CGunSystemData* pcGun = (CGunSystemData*)FindBest(uType, uId, cName);
            if (pcGun)
                pcGun->LoadConfig(&rcStream);
            else
                cUnknown.LoadConfig(&rcStream);
        }
    }
    return true;
}

// (placeholder name) CIndexList::IsUsed in one step; SetCurrentValue has room for HasGun only this way
static inline bool HasGuns(CIndexList<CPtrDataList<CShipSystem> >& rcGroups)
{
    return ceSystemGun < rcGroups.m_cPtrList.m_uCount && rcGroups.GetSlot(ceSystemGun);
}

// FUNCTION: AOA_2_8_0 0x4d9940
// ?SetGunState@CShipSystemManager@@QAEXH_N@Z
void CShipSystemManager::SetGunState(int iGun, bool bOn)
{
    if (HasGuns(m_cGroups))
    {
        for (CPtrDNode<CShipSystem>* pcNode = m_cGroups[ceSystemGun]->m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
        {
            CGunSystemData* pcGuns = (CGunSystemData*)pcNode->m_pcItem;
            if (pcGuns->HasGun(iGun))
                pcGuns->SetGunState(iGun, bOn);
        }
    }
}

// FUNCTION: AOA_2_8_0 0x4d99d0
// ?GetCurrentValue@CShipSystemManager@@QAEHXZ
int CShipSystemManager::GetCurrentValue()
{
    CSystemConfig* pcConfig = GetConfig(m_idCurConfig);
    if (pcConfig)
        return pcConfig->m_iGunGroup;
    return m_i98 < 0 ? 0 : m_i98;
}

// FUNCTION: AOA_2_8_0 0x4d9a10
// ?SetCurrentValue@CShipSystemManager@@QAEXH@Z
void CShipSystemManager::SetCurrentValue(int iGroup)
{
    SetGuns(false);
    m_i98 = iGroup;
    const unsigned int& ruConfig = m_idCurConfig;
    CSystemConfig* pcConfig = GetConfig(ruConfig);
    if (pcConfig)
        pcConfig->m_iGunGroup = iGroup;
    NotifyViews(3, 0);
}

inline void CShipSystem::LinkItem(CGfxItemBase* pcItem)
{
            CLifeLinker* pcOld = FindLink(ceLinkSystemItem);
            if (pcOld)
                Unlink(pcOld, true);
            Link(pcItem, ceLinkSystemItem, true);
            pcItem->SetLinkData(this, ceLinkItemSystem);
}
// FUNCTION: AOA_2_8_0 0x4d9bd0
// ?LinkGfxItems@CShipSystemManager@@QAEXPAVCGfxObj@@@Z
// Link each system to the item of the model that its m_sItem.m_cName names.
void CShipSystemManager::LinkGfxItems(CGfxObj* pcGfx)
{
    for (CPtrDNode<CShipSystem>* pcNode = m_cSystems.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
    {
        CShipSystem* pcSystem = pcNode->m_pcItem;
        if (pcSystem->m_sItem.m_cName.IsEmpty())
            continue;
        CGfxItemBase* pcItem;
        if (pcSystem->m_sItem.m_dwType == 0)
            pcItem = pcGfx->FindItem(CGfxItemBase::ceTypeDummy, pcSystem->m_sItem.m_cName.Str());
        else
            pcItem = pcGfx->FindItem((CGfxItemBase::EType)pcSystem->m_sItem.m_dwType, pcSystem->m_sItem.m_cName.Str());
        if (pcItem)
        {
            pcSystem->LinkItem(pcItem);
            pcSystem->m_sItem.m_cName = pcItem->m_cName;
            pcSystem->m_sItem.m_dwType = pcItem->m_eType;
        }
        else
        {
            g_cLog.Printf("WARNING: [%s] link for sys [%s] NOT FOUND!", pcSystem->m_sItem.m_cName.Str(), pcSystem->m_cName.Str());
        }
    }
}

// FUNCTION: AOA_2_8_0 0x4d9d80
// ?Get@CShipSystemManager@@QAEPAVCShipSystem@@H@Z
CShipSystem* CShipSystemManager::Get(int iGroup)
{
    m_iIterGroup = iGroup;
    if (iGroup == -1)
        m_pcIter = m_cSystems.GetFirstNode();
    else if (m_cGroups.IsUsed(iGroup) == true)
        m_pcIter = m_cGroups[iGroup]->GetFirstNode();
    else
        m_pcIter = NULL;
    CShipSystem* pcSystem = m_pcIter ? m_pcIter->GetItem() : NULL;
    return pcSystem;
}

// FUNCTION: AOA_2_8_0 0x4d9de0
// ?GetNext@CShipSystemManager@@QAEPAVCShipSystem@@XZ
CShipSystem* CShipSystemManager::GetNext()
{
    if (m_pcIter)
        m_pcIter = m_pcIter->GetNext();
    return m_pcIter ? m_pcIter->GetItem() : NULL;
}

// FUNCTION: AOA_2_8_0 0x4d9e10
// ?GetFirstMount@CShipSystemManager@@QAEPAVCShipSystem@@H@Z
CShipSystem* CShipSystemManager::GetFirstMount(int iType)
{
    m_iMountType = iType;
    CShipSystem* pcSystem = Get(ceSystemRackMount);
    while (pcSystem && !((CMountSystemData*)pcSystem)->IsAttachable(iType))
        pcSystem = GetNextMount();
    return pcSystem;
}

// FUNCTION: AOA_2_8_0 0x4d9f00
// ?GetNextMount@CShipSystemManager@@QAEPAVCShipSystem@@XZ
CShipSystem* CShipSystemManager::GetNextMount()
{
    m_iIterGroup = ceSystemRackMount;
    CShipSystem* pcSystem = GetNext();
    while (pcSystem && !((CMountSystemData*)pcSystem)->IsAttachable(m_iMountType))
        pcSystem = GetNext();
    return pcSystem;
}

#line 1857
// FUNCTION: AOA_2_8_0 0x4d9f80
// ?UpdateView@CShipSystemManager@@UAEXPAV?$CLinkedView@VCShipSystemManager@@@@HH@Z
void CShipSystemManager::UpdateView(CLinkedView<CShipSystemManager>* pcGenView, int iWhat, int)
{
#line 2521
    AOA_ASSERT(pcGenView);
    switch (iWhat)
    {
    case 1:
        ((CShipSystemsView*)pcGenView)->OnData(this);
        break;
    case 2:
        ((CShipSystemsView*)pcGenView)->OnItem(this);
        break;
    case 3:
        ((CShipSystemsView*)pcGenView)->OnValue(GetCurrentValue());
        break;
    }
}

// FUNCTION: AOA_2_8_0 0x4da030
// ?DoDamage@CShipSystemManager@@QAEXMM@Z
void CShipSystemManager::DoDamage(float fDamage, float fDetune)
{
    CShipSystem* pcShield = Get(ceSystemShield);
    if (!pcShield)
    {
        g_cLog.Printf("WARNING CShipSystemManager::DoDamage no shield system.. normal?");
        return;
    }
    float fReforce = 1.0f - pcShield->m_fLevel / pcShield->m_fMax * (pcShield->GetEnergy() / 1000.0f);
    if (fReforce < 0.0f)
        fReforce = 0.0f;
    g_cLog.Printf("reforce[%f] Cracking[%.1f] Detune[%.1f]", fReforce, fDamage, fDetune);
    fDamage = fReforce * fDamage;
    fDetune = fReforce * fDetune;
    if (fDetune > pcShield->GetLevel())
        pcShield->SetLevel(0.1f);
    else
        pcShield->SetLevel(pcShield->GetLevel() - fDetune);
    unsigned int uBleed = 0;
    if (pcShield->GetLevel() < fDamage)
        uBleed = (int)(fDamage - pcShield->GetLevel());
    fDetune = fDamage * 2.5f;
    if (pcShield->GetLevel() < fDetune && fDamage != 0.0f)
    {
        uBleed += (unsigned char)g_pcRandom->RandUpTo((int)((fDetune - pcShield->GetLevel()) * 0.05f));
        g_cLog.Printf("Bleed term- %.3f", pcShield->GetLevel() / (fDamage * fDamage * 2.5f * 0.05f));
    }
    g_cLog.Printf("[%.1f crack, %.1f shield] %d bleed", fDamage, pcShield->GetLevel(), uBleed);

    int aiHits[5][5];
    memcpy(aiHits, s_aiHits, sizeof(aiHits));
    for (; uBleed > 0; uBleed--)
    {
        int iRow = s_acHitRows[(unsigned char)(g_pcRandom->Ran1() * 15.0f)];
        if (iRow >= 10)
        {
            g_cLog.Printf("PANIC CShipSystemManager::DoDamage Index was [%d]", iRow);
            continue;
        }
        int iPlace = 0;
        while (aiHits[iRow][iPlace] == 0 && iPlace < 5)
            iPlace++;
        if (iPlace >= 5)
        {
            CShipSystem* pcSystem = GetMain(SMainSystems::ceMainInternalHull);
            if (pcSystem)
                pcSystem->Hit();
        }
        else
        {
            switch (s_aiHitSystems[iRow][iPlace])
            {
            case SMainSystems::ceMainHull:
                g_pcSound->Play(9, 0, 1);
                break;
            case SMainSystems::ceMainMissiles:
            case SMainSystems::ceMainGun:
                g_pcSound->Play(0xc, 0, 1);
                break;
            case SMainSystems::ceMainCommunication:
                g_pcSound->Play(0xb, 0, 1);
                break;
            case SMainSystems::ceMainEngine:
            case SMainSystems::ceMainPowerPlant:
                g_pcSound->Play(0x2d, 0, 1);
                break;
            case SMainSystems::ceMainECM:
            case SMainSystems::ceMainScanner:
                g_pcSound->Play(4, 0, 1);
                break;
            }
            aiHits[iRow][iPlace]--;
            if (s_aiHitSystems[iRow][iPlace] == SMainSystems::ceMainMissiles)
            {
                GetFirstMount(0x5003);
                CMountSystemData* pcMount = (CMountSystemData*)GetFirstMount(0x5003);
                if (pcMount)
                {
                    CMountSlot* pcSlot = pcMount->FindSlot(0x5003);
                    pcSlot->AddCount(0);
                    pcMount->m_bArmed = false;
                }
            }
            else if (s_aiHitSystems[iRow][iPlace] == SMainSystems::ceMainGun)
            {
                int iGuns = GetGroupSize(ceSystemGun);
                if (iGuns)
                    m_psMain->m_apcSystems[s_aiHitSystems[iRow][iPlace]] = GetSystem(ceSystemGun, g_pcRandom->RandRange(0, iGuns - 1));
            }
            CShipSystem* pcSystem = GetMain(s_aiHitSystems[iRow][iPlace]);
            if (pcSystem)
                pcSystem->Hit();
        }
    }
}

// FUNCTION: AOA_2_8_0 0x4da6a0
// ?RecountSystems@CShipSystemManager@@QAEXXZ
void CShipSystemManager::RecountSystems()
{
    for (int i = 0; i < SMainSystems::ceCount; i++)
        m_psMain->m_apcSystems[i] = NULL;
    m_psMain->m_apcSystems[SMainSystems::ceMainHull] = Get(ceSystemHull);
    m_psMain->m_apcSystems[SMainSystems::ceMainECM] = Get(ceSystemECM);
    m_psMain->m_apcSystems[SMainSystems::ceMainScanner] = Get(ceSystemScanner);
    m_psMain->m_apcSystems[SMainSystems::ceMainEngine] = Get(ceSystemEngine);
    m_psMain->m_apcSystems[SMainSystems::ceMainShieldGen] = Get(ceSystemShieldGenerator);
    m_psMain->m_apcSystems[SMainSystems::ceMainPowerPlant] = Get(ceSystemPowerPlant);
    m_psMain->m_apcSystems[SMainSystems::ceMainCommunication] = Get(ceSystemCommunication);
    m_psMain->m_apcSystems[SMainSystems::ceMainInternalHull] = Get(ceSystemInternalHull);
}

// emitted here from headers
// FUNCTION: AOA_2_8_0 0x4c7870
// ??8@YA_NABVCStr@@PBD@Z

// Folded with 0x4f0bc0 in the exe.
bool CShipSystem::IsActive()
{
    return true;
}
