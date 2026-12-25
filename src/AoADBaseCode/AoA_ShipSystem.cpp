// A ship's systems and the list that holds them. __FILE__ is
// Z:\Src\AoADBaseCode\AoA_ShipSystem.cpp (0x4d247e-0x4d9f90). Most of the obj
// is still unwritten.
#define LINKLIST_DEFINE_FIND
#include "../AoAClientCode/StdAfx.h"
// Not used here: the number of declarations before AoA_ShipSystem.hpp decides the order of two reloads in 0x4db6d0.
#include "../UtilCode/XYZ.hpp"      // unused
#include "AoA_ShipSystem.hpp"
#include "GunSystemData.hpp"
#include "../UtilCode/Timer.hpp"
#include "../UtilCode/Random.hpp"
#include "../GfxCode/GfxObj.hpp"
#include "../AoAClientCode/AOAStationDlg.h"

extern CTimer g_cTimer;              // 0x5e4268

extern CRandom* g_pRandom;          // 0x5e34ec

static DWORD s_dwNextSystemId = 1;    // 0x5da444

// FUNCTION: 0x4d2280 ?EndBlock@CDataStream@@QAEII@Z
// (inline in DataStream.hpp)

// NEAR MISS: in the exe +0xa0 and +0xc4..+0xd0 are members with constructors of their own (a
// number that counts up, an item's name with its type 0), which run before the vtables are set.
// FUNCTION: 0x4d2ca0 ??0CShipSystem@@QAE@XZ
// FUNCTION: 0x4d2dc0 ??_GCShipSystem@@UAEPAXI@Z
// FUNCTION: 0x4d2f30 ??1CShipSystem@@UAE@XZ
// FUNCTION: 0x4d2de0 ??1CLifeLinkItem@@UAE@XZ
// FUNCTION: 0x443700 ?Unlink@CLifeLinker@@QAEXPAV1@_N@Z
// FUNCTION: 0x4d4f80 ?Notify@CLifeLinker@@QAEHKKK@Z
// FUNCTION: 0x4c0ae0 ?RemoveAll@?$CPtrDataList@VCClassView@@@@QAEXXZ
// FUNCTION: 0x4d2f00 ??_GCLifeLinkItem@@UAEPAXI@Z
// FUNCTION: 0x4d63e0 ??_GCDamageScaleShipSystem@@UAEPAXI@Z
// FUNCTION: 0x4d6b10 ??_GCShipSystemType7@@UAEPAXI@Z
// FUNCTION: 0x4dae80 ?RebuildIndex@?$CClassLinker@VCShipSystem@@@@QAEXXZ
// FUNCTION: 0x4da850 ??1?$CClassLinker@VCShipSystem@@@@UAE@XZ
// FUNCTION: 0x4b4c60 ?RemoveView@?$CClassLinker@VCShipSystem@@@@UAEXPAVCClassView@@@Z
// FUNCTION: 0x4b4e10 ?GetViewData@?$CClassLinker@VCShipSystem@@@@UAEKH@Z
// FUNCTION: 0x4b5190 ?UpdateView@?$CClassLinker@VCShipSystem@@@@UAEXPAVIGenObjView@@HH@Z
// FUNCTION: 0x4dae20 ??_G?$CClassLinker@VCShipSystem@@@@UAEPAXI@Z
// FUNCTION: 0x4daec0 ?Add@?$CPtrDataList@VCShipSystem@@@@QAEPAV?$CPtrDNode@VCShipSystem@@@@PAVCShipSystem@@ABK_N@Z
// FUNCTION: 0x4d23f0 ?Read@CSystemConfig@@QAEXAAVCDataStream@@@Z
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
        rcStream.Read(psEntry->m_f1c);
        rcStream.Read(psEntry->m_f18);
    }
    rcStream.Read((uint32&)m_iGunGroup);
}

// FUNCTION: 0x4d2760 ?ReadOld@CSystemConfig@@QAEXAAVCDataStream@@I@Z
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
            rcStream.Read(psEntry->m_f1c);
            rcStream.Read(psEntry->m_f18);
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
            rcStream.Read(psEntry->m_f1c);
            rcStream.Read(psEntry->m_f18);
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
            rcStream.Read(psEntry->m_f1c);
            rcStream.Read(psEntry->m_f18);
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
            rcStream.Read(psEntry->m_f1c);
            rcStream.Read(psEntry->m_f18);
        }
        rcStream.Read((uint32&)m_iGunGroup);
    }
}

// FUNCTION: 0x422470 ?IsUsed@?$CIndexList@V?$CPtrDataList@VCShipSystem@@@@@@QAE_NI@Z
// FUNCTION: 0x422490 ?GetNodeAt@?$CPtrDataList@VCShipSystem@@@@QAEPAV?$CPtrDNode@VCShipSystem@@@@I@Z
// FUNCTION: 0x4d1970 ?GetViewCount@?$CClassLinker@VCShipSystem@@@@UAEIXZ
// FUNCTION: 0x4d9d10 ?SetLinkData@CLifeLinker@@QAEXPAV1@K@Z
// FUNCTION: 0x4dacc0 ?MoveBefore@?$CPtrDNode@VCShipSystem@@@@QAEXPAV1@@Z
// FUNCTION: 0x4dae40 ??_G?$CClassLinker@VCShipSystems@@@@UAEPAXI@Z
// FUNCTION: 0x4daa30 ??1?$CClassLinker@VCShipSystems@@@@UAE@XZ
// FUNCTION: 0x4dae60 ??_G?$CMultiConfig@VCSystemConfig@@I@@UAEPAXI@Z
// FUNCTION: 0x4dac10 ??1?$CMultiConfig@VCSystemConfig@@I@@UAE@XZ
// FUNCTION: 0x4db1f0 ?Remove@?$CVarArray@USSystemConfigEntry@@@@QAEXJJ@Z
// FUNCTION: 0x4db330 ?Add@?$CVarArray@USSystemConfigEntry@@@@QAEIIPBUSSystemConfigEntry@@@Z
// FUNCTION: 0x4db560 ??0SSystemConfigEntry@@QAE@XZ
// FUNCTION: 0x4db580 ??1?$CIndexList@V?$CPtrDataList@VCShipSystem@@@@@@QAE@XZ
// FUNCTION: 0x4db6d0 ?MakeAt@?$CIndexList@V?$CPtrDataList@VCShipSystem@@@@@@QAEPAV?$CPtrDataList@VCShipSystem@@@@I@Z
// FUNCTION: 0x4db820 ?DeleteAll@?$CIndexList@V?$CPtrDataList@VCShipSystem@@@@@@QAEXXZ
// FUNCTION: 0x4d8e90 ?HasGun@CGunShipSystem@@QAE_NH@Z
// FUNCTION: 0x4d49f0 ??_GCShipSystems@@UAEPAXI@Z
// FUNCTION: 0x4d9720 ??1CGunShipSystem@@UAE@XZ
CShipSystem::~CShipSystem()
{
}

CShipSystem::CShipSystem()
    : m_dwUnkA0(s_dwNextSystemId++)
{
    Init();
    m_dwId = m_dwUnkA0;
}

// FUNCTION: 0x4d2f20
bool CShipSystem::IsGunSystem()
{
    return m_iType == SHIPSYS_TYPE_GUNS;
}

// FUNCTION: 0x4d30b0
void CShipSystem::CopyFrom(CShipSystem* pcSrc, bool bAll)
{
    m_cName = pcSrc->m_cName;
    m_cAC = pcSrc->m_cAC;
    m_dwB8 = pcSrc->m_dwB8;
    m_dwBC = pcSrc->m_dwBC;
    m_dwC0 = pcSrc->m_dwC0;
    m_bA8 = pcSrc->m_bA8;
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

// the ctors Create inlines call it, so keep it out of line
#pragma auto_inline(off)
// FUNCTION: 0x4d3180
void CShipSystem::Reset()
{
    m_iType = 0x1f;
    m_f8c = 0;
    m_fMax = 0;
    m_fLevel = 0;
    m_f70 = 0;
    m_f84 = 0;
    m_f74 = 0;
    m_f90 = 0;
    m_f78 = 0;
    m_bEnabled = false;
    m_f7c = 0;
    m_f80 = 0;
    m_cAC.Empty();
    m_dwB8 = 0xf;
    m_dwBC = 0;
    m_dwC0 = 0;
    m_bA8 = true;
    m_b95 = false;
    m_b96 = false;
    m_b97 = false;
    m_b98 = false;
    m_b99 = false;
}
#pragma auto_inline(on)

// FUNCTION: 0x4d3210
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

// FUNCTION: 0x4d3220 ?Write@CShipSystem@@UAEXPAVCDataStream@@@Z
// Near miss (inline budget): the original calls BeginBlock (0x4499e0) and the
// last four Write(uint32) (0x451660) out of line; ours inlines them all.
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
    pcStream->Write((uint32)m_bA8);
    pcStream->Write(m_cAC);
    pcStream->Write((uint32)m_dwB8);
    pcStream->Write((uint32)m_dwBC);
    pcStream->Write((uint32)m_dwC0);
    pcStream->Write((uint32)m_dwId);
    pcStream->EndBlock(uMark);
}

// FUNCTION: 0x4d35b0 ?Read@CShipSystem@@UAEXPAVCDataStream@@@Z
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
        if (sProperties.eSystemType == 0xd || sProperties.eSystemType == 0xe || sProperties.eSystemType == 0x11)
            sProperties.eSystemType = SHIPSYS_TYPE_GUNS;
#line 514
        AOA_ASSERT(sProperties.eSystemType != ceDepricated16);
        SetDefinition(&sProperties);
        pcStream->Read(m_sItem.m_cName);
        uint32 uD0;
        pcStream->Read(uD0);
        m_sItem.m_dwType = uD0;
        uint32 uValue;
        pcStream->Read(uValue);
        m_bA8 = uValue != 0;
        pcStream->Read(m_cAC);
        pcStream->Read(uValue);
        m_dwB8 = uValue;
        pcStream->Read((uint32&)m_dwBC);
        pcStream->Read((uint32&)m_dwC0);
    }
    if (uVer >= 2)
        pcStream->Read((uint32&)m_dwId);
}

// FUNCTION: 0x4d39f0 ?ReadOldBlock@CShipSystem@@QAE_NPAVCDataStream@@I@Z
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

// FUNCTION: 0x4d3ca0 ?AddTypeName@CShipSystem@@QAEXAAVCStr@@_N@Z
void CShipSystem::AddTypeName(CStr& rcName, bool bShort)
{
    switch (m_iType)
    {
    case 0x0:
        if (bShort)
            rcName.Format("%sPower", rcName.Str());
        else
            rcName.Format("%sPower Plant", rcName.Str());
        break;
    case 0x1:
        rcName.Format("%sEngine", rcName.Str());
        break;
    case 0x2:
        if (bShort)
            rcName.Format("%sHypDrv", rcName.Str());
        else
            rcName.Format("%sHyper Drive", rcName.Str());
        break;
    case 0x3:
        if (bShort)
            rcName.Format("%sIntFuel", rcName.Str());
        else
            rcName.Format("%sInternal Fuel Tank", rcName.Str());
        break;
    case 0x4:
        rcName.Format("%sShield", rcName.Str());
        break;
    case 0x5:
        if (bShort)
            rcName.Format("%sShlGen", rcName.Str());
        else
            rcName.Format("%sShield Generator", rcName.Str());
        break;
    case 0x6:
        rcName.Format("%sHull", rcName.Str());
        break;
    case 0x15:
        if (bShort)
            rcName.Format("%sI-Hull", rcName.Str());
        else
            rcName.Format("%sInternal Hull", rcName.Str());
        break;
    case 0x7:
        if (bShort)
            rcName.Format("%sECCM", rcName.Str());
        else
            rcName.Format("%sScanner", rcName.Str());
        break;
    case 0x8:
        rcName.Format("%sECM", rcName.Str());
        break;
    case 0x9:
        if (bShort)
            rcName.Format("%sComm", rcName.Str());
        else
            rcName.Format("%sCommunication", rcName.Str());
        break;
    case 0xa:
        rcName.Format("%sCargo", rcName.Str());
        break;
    case 0xb:
        rcName.Format("%sHangar", rcName.Str());
        break;
    case 0xc:
        ((CGunShipSystem*)this)->AddGradeName(rcName);
        break;
    case 0xf:
        rcName.Format("%sMissle", rcName.Str());
        break;
    case 0x12:
        if (bShort)
            rcName.Format("%sExtPod", rcName.Str());
        else
            rcName.Format("%sExternal Pod", rcName.Str());
        break;
    case 0x13:
        if (bShort)
            rcName.Format("%sExtFuel", rcName.Str());
        else
            rcName.Format("%sExternal Fuel Tank", rcName.Str());
        break;
    case 0x14:
        if (bShort)
            rcName.Format("%sRack", rcName.Str());
        else
            rcName.Format("%sRack Mount", rcName.Str());
        break;
    case 0x16:
        if (bShort)
            rcName.Format("%sMisl", rcName.Str());
        else
            rcName.Format("%sMissile Launcher", rcName.Str());
        break;
    case 0x17:
        if (bShort)
            rcName.Format("%sGDrv", rcName.Str());
        else
            rcName.Format("%sGrav Drive", rcName.Str());
        break;
    case 0x18:
        if (bShort)
            rcName.Format("%sIDrv", rcName.Str());
        else
            rcName.Format("%sI Drive", rcName.Str());
        break;
    case 0x19:
        if (bShort)
            rcName.Format("%sEWc", rcName.Str());
        else
            rcName.Format("%sEW Center", rcName.Str());
        break;
    case 0x1a:
        if (bShort)
            rcName.Format("%sBrdg", rcName.Str());
        else
            rcName.Format("%sBridge", rcName.Str());
        break;
    case 0x1b:
        if (bShort)
            rcName.Format("%sFBrdg", rcName.Str());
        else
            rcName.Format("%sFlag Bridge", rcName.Str());
        break;
    case 0x1c:
        if (bShort)
            rcName.Format("%sACon", rcName.Str());
        else
            rcName.Format("%sAux Con", rcName.Str());
        break;
    case 0x1d:
        if (bShort)
            rcName.Format("%sReac", rcName.Str());
        else
            rcName.Format("%sReactor", rcName.Str());
        break;
    case 0x1f:
        rcName.Format("%s.none.", rcName.Str());
        break;
    default:
        rcName.Format("%s.xxx.", rcName.Str());
        break;
    }
}

// FUNCTION: 0x4d4340
void CShipSystem::SetDefinition(const SShipSystemDef* pcDef)
{
    m_fMax = pcDef->m_fMax;
    m_f70 = pcDef->m_f70;
    SetF7c(pcDef->m_f7c);
    m_f80 = pcDef->m_f80;
    m_f74 = pcDef->m_f74;
    m_f78 = pcDef->m_f78;
    m_iType = pcDef->eSystemType;
    m_fLevel = m_fMax;
}

// FUNCTION: 0x4d4380
void CShipSystem::Load(const SShipSystemRec* pcRec)
{
    m_fMax = pcRec->m_fMax;
    m_f70 = pcRec->m_f70;
    SetF7c(pcRec->m_f7c);
    m_f80 = pcRec->m_f80;
    m_f74 = pcRec->m_f74;
    m_f78 = pcRec->m_f78;
    m_iType = pcRec->m_iType;
    m_fLevel = m_fMax;
    if (IsGunSystem())
        ((CGunShipSystem*)this)->LoadGuns((const SGunSystemRec*)pcRec->m_abGuns);
}

// FUNCTION: 0x4d43e0
void CShipSystem::GetDefinition(SShipSystemDef* pcDef)
{
    memset(pcDef, 0, sizeof(SShipSystemDef));
    pcDef->m_fMax = m_fMax;
    pcDef->m_f70 = m_f70;
    pcDef->m_f7c = m_f7c;
    pcDef->m_f80 = m_f80;
    pcDef->m_f74 = m_f74;
    pcDef->m_f78 = m_f78;
    pcDef->eSystemType = m_iType;
}

// FUNCTION: 0x4d4430
void CShipSystem::GetState(SShipSystemState* pcState)
{
    pcState->m_fMax = m_fMax;
    pcState->m_f70 = m_f70;
    pcState->m_f7c = GetF7c();
    pcState->m_f80 = m_f80;
    pcState->m_f74 = m_f74;
    pcState->m_f78 = m_f78;
    pcState->m_f84 = m_f84;
    pcState->m_fLevel = m_fLevel;
    pcState->m_f8c = m_f8c;
    pcState->m_f90 = m_f90;
    pcState->m_bEnabled = m_bEnabled;
}

// FUNCTION: 0x4d4490
void CShipSystem::Drain(float fTime, float* pfUsed, float* pfOut)
{
    if (!m_bEnabled)
    {
        *pfUsed = 0.0f;
        *pfOut = 0.0f;
        return;
    }
    m_f8c = fTime * m_f78;
    *pfUsed = fTime * m_f80;
    *pfOut = 0.0f;
}

// FUNCTION: 0x4d4580 ?Tick@CShipSystem@@UAEXM@Z
void CShipSystem::Tick(float)
{
    NotifyViews(1, 0);
}

// FUNCTION: 0x4d46f0
void CShipSystem::UpdateView(IGenObjView* pcGenView, int iWhat, int)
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
            pcGenView->OnData(&cState);
        }
        break;
    }
}

// FUNCTION: 0x4d47b0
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

// FUNCTION: 0x4d70b0
bool CAbsorbShipSystem::TakeDamage(float* pfPercent, float* pfDamage, float* pfArg3)
{
    if (m_fLevel <= 0.0f)
        return false;
    float fAbsorb = m_fMax * 0.05f;
    if (fAbsorb > *pfDamage)
        fAbsorb = *pfDamage;
    float fOld = m_fLevel;
    m_fLevel -= *pfDamage;
    *pfDamage -= fAbsorb;
    *pfPercent = (fOld - m_fLevel) / fOld * 100.0f;
    return true;
}

// FUNCTION: 0x4d6940
bool CDamageScaleShipSystem::TakeDamage(float* pfPercent, float* pfScale, float* pfDamage)
{
    if (m_fLevel <= 0.0f)
        return false;
    if (*pfDamage > m_fLevel)
    {
        m_fLevel = 0.0f;
        *pfDamage = 0.0f;
        return true;
    }
    m_fLevel -= *pfDamage;
    if (m_fLevel < m_fMax * 0.5f)
        *pfScale *= (1.0f - m_fLevel / m_fMax) + 1.0f;
    return true;
}

// FUNCTION: 0x4d44e0
float CShipSystem::Charge(float fAvail)
{
    if (!m_bEnabled)
        return 0.0f;
    float fRoom = m_f90 - m_f8c;
    float fAmount = fRoom * 0.25f;
    float fMin = m_f70 * 0.2f;
    if (fAmount < fMin)
        fAmount = fMin;
    if (fAmount > fAvail)
        fAmount = fAvail;
    if (fAmount > fRoom)
        fAmount = fRoom;
    m_f84 += fAmount;
    m_f8c += fAmount;
    return fAmount;
}

// FUNCTION: 0x4d69d0
void CRateShipSystem::Drain(float fTime, float* pfUsed, float* pfOut)
{
    if (!m_bEnabled)
        *pfUsed = 0.0f;
    else
    {
        m_f8c = fTime * m_f78;
        *pfUsed = fTime * m_f80;
    }
    *pfOut = 0.0f;
    float fCharge = fTime * m_f70;
    m_f90 = fCharge;
    fTime *= m_f80;
    if (m_f70 <= m_f80)
        m_f8c = fCharge;
    else
    {
        *pfOut = fCharge - fTime;
        m_f8c = fTime;
    }
}

// FUNCTION: 0x4d6a60
// Like CShipSystem::Charge, but what it takes does not add to m_f84.
float CRateShipSystem::Charge(float fAvail)
{
    float fAmount;
    if (!m_bEnabled)
        fAmount = 0.0f;
    else
    {
        float fRoom = m_f90 - m_f8c;
        fAmount = fRoom * 0.25f;
        float fMin = m_f70 * 0.2f;
        if (fAmount < fMin)
            fAmount = fMin;
        if (fAmount > fAvail)
            fAmount = fAvail;
        if (fAmount > fRoom)
            fAmount = fRoom;
        m_f84 += fAmount;
        m_f8c += fAmount;
    }
    m_f84 -= fAmount;
    return fAmount;
}

// FUNCTION: 0x4d70a0
float CShipSystem::Unknown13(float fArg)
{
    return 0.0f;
}

// FUNCTION: 0x4d7080
float CScaledShipSystem::Unknown13(float fArg)
{
    return (m_fLevel / m_fMax) * (fArg * m_f74);
}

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

// FUNCTION: 0x4d4830 ??0CShipSystems@@QAE@XZ
CShipSystems::CShipSystems()
{
    Init();
}

// Near miss: the original keeps the list deletions grouped and addresses m_cSystems by lea.
// FUNCTION: 0x4d4a10 ??1CShipSystems@@UAE@XZ
CShipSystems::~CShipSystems()
{
    if (m_psMain)
    {
        delete m_psMain;
        m_psMain = NULL;
    }
    m_cSystems.RemoveAll();
}

// FUNCTION: 0x4d4d10 ?RemoveAllSystems@CShipSystems@@QAEXXZ
// Drop every system and group, then tell the linked partners (1: cleared).
void CShipSystems::RemoveAllSystems()
{
    m_fLastTick = 0.0f;
    m_cGroups.DeleteAll();
    m_cSystems.RemoveAll();
    m_pcIter = NULL;
    Notify(0, 1, (unsigned long)this);
    RecountSystems();
}

// FUNCTION: 0x4d4e70 ?CopyFrom@CShipSystems@@QAEXPAV1@_N@Z
// Near miss: 15 bytes, eax, ecx and edx rotated in the loop and in the Notify. In the exe pcSrc is a variable of its own, not a temporary:
// any second use of it gives all registers, but none was found that makes no code.
void CShipSystems::CopyFrom(CShipSystems* pcSrc, bool bAppend)
{
    if (!bAppend)
        Clear();
    for (CPtrDNode<CShipSystem>* pcNode = pcSrc->m_cSystems.GetFirstNode(); pcNode; pcNode = pcNode->GetNext())
    {
        CShipSystem* pcSys = pcNode->GetItem();
        CShipSystem* pcNew = AddSystem(CStr(""), pcSys->m_iType);
        pcNew->CopyFrom(pcSys, true);
    }
    Notify(0, 2, (unsigned long)this);
}

// FUNCTION: 0x4d4fe0 ?Read@CShipSystems@@QAEXAAVCDataStream@@@Z
void CShipSystems::Read(CDataStream& rcStream)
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
        if (uType == 0xd || uType == 0xe || uType == 0x11)
            uType = SHIPSYS_TYPE_GUNS;
#line 1260
        AOA_ASSERT(uType != ceDepricated16);
        CShipSystem* pcSystem = AddSystem(CStr(""), uType);
#line 1263
        AOA_ASSERT(pcSystem);
        pcSystem->Read(&rcStream);
        if (pcSystem->IsGunSystem() && ((CGunShipSystem*)pcSystem)->GetGrade() == 0 &&
            m_cGroups.IsUsed(SHIPSYS_TYPE_GUNS))
        {
            m_cGroups[SHIPSYS_TYPE_GUNS]->RemoveAll();
        }
    }
    Notify(0, 2, (unsigned long)this);
}

// FUNCTION: 0x4d5440 ?ReadOld@CShipSystems@@QAE_NAAVCDataStream@@I@Z
bool CShipSystems::ReadOld(CDataStream& rcStream, uint32 uVer)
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
            if (pcSystem->IsGunSystem() && ((CGunShipSystem*)pcSystem)->GetGrade() == 0 &&
                m_cGroups.IsUsed(SHIPSYS_TYPE_GUNS))
            {
                m_cGroups[SHIPSYS_TYPE_GUNS]->RemoveAll();
            }
        }
        return true;
    }
    return false;
}

// FUNCTION: 0x4d5910
void CShipSystems::TickSystems()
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
    fTime *= 0.001f;
    m_fLastTick = fNow;
    float fIdle = 0.0f;
    float fCharged = 0.0f;
    CPtrDNode<CShipSystem>* pcNode;
    for (pcNode = m_cSystems.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
    {
        CShipSystem* pcSys = pcNode->m_pcItem;
        if (pcSys->m_fLevel <= 0.0f)
            pcSys->m_f84 = 0.0f;
        else if (pcSys->m_bEnabled)
        {
            float f = pcSys->Unknown13(fTime);
            if (f != 0.0f)
                fCharged += f;
            else
                fIdle += pcSys->GetF74() * fTime;
        }
    }
    for (pcNode = m_cSystems.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
    {
        CShipSystem* pcSys = pcNode->m_pcItem;
        if (pcSys->m_fLevel != 0.0f && pcSys->m_bEnabled)
        {
            float f = pcSys->Unknown13(fTime);
            if (f != 0.0f)
                fCharged += f;
            else
                fIdle += pcSys->GetF74() * fTime;
        }
    }
    for (pcNode = m_cSystems.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
        pcNode->m_pcItem->Tick(fTime);
    DistributeEnergy(fTime, 1.0f);
}

// FUNCTION: 0x4d5aa0
void CShipSystems::TickPower(float)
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
    fTime *= 0.001f;
    CShipSystem* pcSource = NULL;
    float fSupply = 0.0f;
    float fDrawn = 0.0f;
    m_fLastTick = fNow;
    CPtrDNode<CShipSystem>* pcNode;
    for (pcNode = m_cSystems.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
    {
        CShipSystem* pcSys = pcNode->m_pcItem;
        if (pcSys->m_fLevel <= 0.0f)
            pcSys->m_f84 = 0.0f;
        else if (pcSys->m_bEnabled)
        {
            float f = pcSys->Unknown13(fTime);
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
                fDrawn += fTime * pcSys->m_f80;
                if (fA > 0.0f)
                    fUsed += fA;
                if (fB > 0.0f)
                    fWanted += fB;
            }
        }
    }
    if (!pcSource)
        return;
    pcSource->m_f80 = fDrawn / fTime;
    float fTotal = fUsed;
    pcSource->m_f7c = fUsed / fTime;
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
                    pcSys->m_f84 = 0.0f;
                else if (pcSys->m_bEnabled && pcSys->m_iType != 0)
                {
                    if (pcSys->GetF84() >= pcSys->GetF70())
                        pcSys->m_f84 = pcSys->GetF70();
                    else
                    {
                        if (pcSys->m_f8c < pcSys->m_f90)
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
    pcSource->m_f7c = fTotal / fTime;
    for (pcNode = m_cSystems.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
        pcNode->m_pcItem->Tick(fTime);
    DistributeEnergy(fTime, 1.0f);
}

// FUNCTION: 0x4d8a20
void CShipSystems::DistributeEnergy(float fTime, float fScale)
{
    float fWanting = 0.0f;
    CPtrDNode<CShipSystem>* pcNode;
    for (pcNode = m_cSystems.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
    {
        CShipSystem* pcSys = pcNode->m_pcItem;
        if (pcSys->m_iType == 4)
            continue;
        if ((m_f80 > 0.0f && pcSys->m_b95) || (m_f80 > m_f8c && pcSys->m_b96))
        {
            fWanting += 1.0f;
            pcSys->m_b97 = true;
        }
        else
        {
            pcSys->m_b95 = false;
            pcSys->m_b97 = false;
        }
    }
    if (fWanting > 0.0f)
    {
        fTime = fTime * m_f88 / fWanting * fScale;
        for (pcNode = m_cSystems.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
        {
            CShipSystem* pcSys = pcNode->m_pcItem;
            if (pcSys->m_b97 && m_f80 > 0.0f)
            {
                pcSys->m_fLevel = pcSys->GetLevel() + fTime;
                if (!m_bUnlimited)
                    m_f80 -= fTime;
                if (pcSys->GetLevel() > pcSys->GetMax())
                    pcSys->m_fLevel = pcSys->GetMax();
            }
            pcSys->m_b97 = false;
        }
        if (m_f80 < 0.0f)
            m_f80 = 0.0f;
    }
    NotifyViews(1, 0);
}

// FUNCTION: 0x4d99d0
int CShipSystems::GetCurrentValue()
{
    CSystemConfig* pcConfig = GetConfig(m_idCurConfig);
    if (pcConfig)
        return pcConfig->m_iGunGroup;
    return m_i98 < 0 ? 0 : m_i98;
}

// FUNCTION: 0x4d5db0
CShipSystem* CShipSystems::GetAt(int iIndex)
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

// FUNCTION: 0x4d5de0
CShipSystem* CShipSystems::FindById(DWORD dwId)
{
    for (CPtrDNode<CShipSystem>* pcNode = m_cSystems.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
        if (pcNode->m_pcItem->m_dwId == dwId)
            return pcNode->m_pcItem;
    return NULL;
}

inline unsigned int CShipSystems::CalcGunRange()
{
    unsigned int uSum = 0;
    int iWeight = 0;
    for (CPtrDNode<CShipSystem>* pcNode = m_cGroups[SHIPSYS_TYPE_GUNS]->m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
    {
        CGunShipSystem* pcGuns = (CGunShipSystem*)pcNode->m_pcItem;
        if (pcGuns->IsReady())
        {
            int iGunWeight = ((signed char)pcGuns->m_iGrade >> 2) + 1;
            uSum += pcGuns->m_usRange * iGunWeight;
            iWeight += iGunWeight;
        }
    }
    if (iWeight)
        return m_uGunRange = (uSum + (iWeight >> 1)) / iWeight;
    return m_uGunRange;
}
// FUNCTION: 0x4d8600 ?Update@CShipSystems@@QAEIXZ
unsigned int CShipSystems::Update()
{
    if (!m_cGroups.IsUsed(SHIPSYS_TYPE_GUNS))
        return 0;
    return CalcGunRange();
}

// FUNCTION: 0x4d5e10
// iIndex 0 finds the first gun system with that ID; otherwise the iIndex'th,
// or the last one when there are fewer.
CShipSystem* CShipSystems::FindGunById(DWORD dwId, int iIndex)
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

// FUNCTION: 0x4d84b0
CShipSystem* CShipSystems::FindByName(const char* pcName)
{
    for (CPtrDNode<CShipSystem>* pcNode = m_cSystems.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
        if (pcNode->GetItem()->m_cName == pcName)
            return pcNode->GetItem();
    return NULL;
}

// FUNCTION: 0x4d89e0
CShipSystem* CShipSystems::GetNthUntyped(int iIndex)
{
    for (CPtrDNode<CShipSystem>* pcNode = m_cSystems.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
    {
        CShipSystem* pcSystem = pcNode->m_pcItem;
        if (pcSystem && pcSystem->m_iType == 0 && iIndex-- == 0)
            return pcSystem;
    }
    return NULL;
}

// (placeholder name) CIndexList::IsUsed in one step; SetCurrentValue has room for HasGun only this way
static inline bool HasGuns(CIndexList<CPtrDataList<CShipSystem> >& rcGroups)
{
    return SHIPSYS_TYPE_GUNS < rcGroups.m_cPtrList.m_uCount && rcGroups.GetSlot(SHIPSYS_TYPE_GUNS);
}

// FUNCTION: 0x4d9940 ?SetGunState@CShipSystems@@QAEXH_N@Z
void CShipSystems::SetGunState(int iGun, bool bOn)
{
    if (HasGuns(m_cGroups))
    {
        for (CPtrDNode<CShipSystem>* pcNode = m_cGroups[SHIPSYS_TYPE_GUNS]->m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
        {
            CGunShipSystem* pcGuns = (CGunShipSystem*)pcNode->m_pcItem;
            if (pcGuns->HasGun(iGun))
                pcGuns->SetGunState(iGun, bOn);
        }
    }
}

// FUNCTION: 0x4d9d80
CShipSystem* CShipSystems::Get(int iGroup)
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

// FUNCTION: 0x4d9de0
CShipSystem* CShipSystems::GetNext()
{
    if (m_pcIter)
        m_pcIter = m_pcIter->GetNext();
    return m_pcIter ? m_pcIter->GetItem() : NULL;
}

// Near miss: the original reloads m_cGroups[SHIPSYS_TYPE_GUNS] after the null test
// (the same group-pointer reload as Get and SetGunState).
// FUNCTION: 0x4d5800
CShipSystem* CShipSystems::AddSystemDef(const CStr& rcName, const SShipSystemDef* pcDef)
{
    CShipSystem* pcSystem = AddSystem(rcName, pcDef->eSystemType);
    pcSystem->SetDefinition(pcDef);
    if (pcSystem->IsGunSystem() && ((CGunShipSystem*)pcSystem)->GetGrade() == 0 &&
        m_cGroups.IsUsed(SHIPSYS_TYPE_GUNS))
    {
        m_cGroups[SHIPSYS_TYPE_GUNS]->RemoveAll();
    }
    return pcSystem;
}

// FUNCTION: 0x4d83c0
CShipSystem* CShipSystems::AddSystem(const CStr& rcName, int eType)
{
#line 1881
    AOA_ASSERT(eType < ceSystemLast);
    CShipSystem* pcSystem = CShipSystem::Create(rcName.Str(), eType);
#line 1884
    AOA_ASSERT(pcSystem);
    if (!m_cGroups.IsUsed(eType))
        m_cGroups.MakeAt(eType);
    unsigned long dwKey = pcSystem->m_dwUnkA0;
    m_cGroups[eType]->Add(pcSystem, dwKey, false);
    dwKey = pcSystem->m_dwUnkA0;
    m_cSystems.Add(pcSystem, dwKey, true);
    RecountSystems();
    return pcSystem;
}

// FUNCTION: 0x4d9e10 ?GetFirstMount@CShipSystems@@QAEPAVCShipSystem@@H@Z
CShipSystem* CShipSystems::GetFirstMount(int iType)
{
    m_iMountType = iType;
    CShipSystem* pcSystem = Get(SHIPSYS_TYPE_MOUNTS);
    while (pcSystem && !((CMountShipSystem*)pcSystem)->IsAttachable(iType))
        pcSystem = GetNextMount();
    return pcSystem;
}

// FUNCTION: 0x4d9f00 ?GetNextMount@CShipSystems@@QAEPAVCShipSystem@@XZ
CShipSystem* CShipSystems::GetNextMount()
{
    m_iIterGroup = SHIPSYS_TYPE_MOUNTS;
    CShipSystem* pcSystem = GetNext();
    while (pcSystem && !((CMountShipSystem*)pcSystem)->IsAttachable(m_iMountType))
        pcSystem = GetNext();
    return pcSystem;
}

// Scaled systems take no charge (the body folds with CShipSystem::Unknown13).
float CScaledShipSystem::Charge(float fAvail)
{
    return 0.0f;
}

// Same as CScaledShipSystem; folded by the linker.
float CScaledShipSystem2::Unknown13(float fArg)
{
    return (m_fLevel / m_fMax) * (fArg * m_f74);
}

float CScaledShipSystem2::Charge(float fAvail)
{
    return 0.0f;
}

float CDamageScaleShipSystem::s_fScale;     // 0x5e427c

// The subclasses' deleting dtors call their (compiler-made) dtors, which
// inline ~CShipSystem.
// FUNCTION: 0x4d7130 ??_GCScaledShipSystem@@UAEPAXI@Z
// FUNCTION: 0x4d7150 ??_GCRateShipSystem@@UAEPAXI@Z
// FUNCTION: 0x4d65f0
void CDamageScaleShipSystem::Drain(float fTime, float* pfUsed, float* pfOut)
{
    if (!m_bEnabled)
    {
        *pfUsed = 0.0f;
    }
    else
    {
        m_f8c = fTime * m_f78;
        *pfUsed = fTime * m_f80;
    }
    *pfOut = 0.0f;
    float fStep = fTime * m_f74 * 0.1f;
    float fBase = fTime * m_f84;
    m_f90 = fTime * m_f7c;
    if (m_f90 > fBase)
    {
        if (m_f90 - fBase > fStep)
            m_f90 = fBase + fStep;
    }
    else if (fBase - m_f90 > fStep)
    {
        m_f90 = fBase - fStep * 2;
    }
    m_fD4 = m_f90 - fStep * 2;
    m_f84 = fTime * m_f80;
    m_f8c += m_f84 - fTime * m_f78;
    *pfOut = m_f90 - m_f84;
}

// FUNCTION: 0x4d66e0 ?Tick@CDamageScaleShipSystem@@UAEXM@Z
// Turns the drawn amount into a rate; while it runs over half of m_f70 and
// the level is not full, the level refills by the current scale.
void CDamageScaleShipSystem::Tick(float fTime)
{
    if (m_f84 < m_fD4)
        m_f84 = m_fD4;
    float fRate = m_f84 / fTime;
    m_f84 = fRate;
    if (m_b99)
        m_fLevel = m_fLevel - fTime * 0.1f;
    if (m_f70 * 0.5f < fRate && m_fLevel < m_fMax)
    {
        if (s_fScale == 1.0f)
            m_fLevel += fRate / m_f70 * s_fScale * fTime * 0.1f;
        else if (s_fScale > 1.0f)
            m_fLevel += s_fScale * fTime * 0.1f;
    }
    if (m_fLevel > m_fMax)
        m_fLevel = m_fMax;
    NotifyViews(1, 0);
}

// FUNCTION: 0x4d6d20
void CShipSystemType7::Drain(float fTime, float* pfUsed, float* pfOut)
{
    if (!m_bEnabled)
    {
        *pfUsed = 0.0f;
    }
    else
    {
        m_f8c = fTime * m_f78;
        *pfUsed = fTime * m_f80;
    }
    *pfOut = 0.0f;
    float fStep = fTime * m_f74;
    float fBase = fTime * m_f84;
    float fWant = fTime * m_f7c;
    float fCap = fTime * m_fCap;
    if (fWant > fCap)
        m_f90 = fCap;
    else
        m_f90 = fWant;
    if (m_f90 > fBase && m_f90 - fBase > fStep)
        m_f90 = fBase + fStep;
    m_f84 = fTime * m_f80;
    m_f8c += m_f84 - fTime * m_f78;
    *pfOut = m_f90 - m_f84;
}

// FUNCTION: 0x4d6e20
void CShipSystemType8::Drain(float fTime, float* pfUsed, float* pfOut)
{
    if (!m_bEnabled)
    {
        *pfUsed = 0.0f;
    }
    else
    {
        m_f8c = fTime * m_f78;
        *pfUsed = fTime * m_f80;
    }
    *pfOut = 0.0f;
    float fStep = fTime * m_f74;
    float fBase = fTime * m_f84;
    m_f90 = fTime * m_f7c;
    if (m_f90 > fBase)
    {
        if (m_f90 - fBase > fStep)
            m_f90 = fBase + fStep;
    }
    else if (fBase - m_f90 > fStep)
    {
        m_f90 = fBase - fStep;
    }
    m_f84 = fTime * m_f80;
    m_f8c += m_f84 - fTime * m_f78;
    *pfOut = m_f90 - m_f84;
}

void CShipSystemType7::Tick(float fTime)
{
    m_f84 = m_f84 / fTime;
    NotifyViews(1, 0);
}

// FUNCTION: 0x4d6f00 ?Tick@CShipSystemType8@@UAEXM@Z
void CShipSystemType8::Tick(float fTime)
{
    m_f84 = m_f84 / fTime;
    NotifyViews(1, 0);
}

// FUNCTION: 0x4d7170 ??_GCShipSystemType8@@UAEPAXI@Z
// FUNCTION: 0x4d7190 ??_GCScaledShipSystem2@@UAEPAXI@Z
// FUNCTION: 0x4d71b0 ??_GCAbsorbShipSystem5@@UAEPAXI@Z
// FUNCTION: 0x4d71d0 ??_GCAbsorbShipSystem4@@UAEPAXI@Z
// FUNCTION: 0x4d71f0 ??_GCAbsorbShipSystem3@@UAEPAXI@Z
// FUNCTION: 0x4d7210 ??_GCAbsorbShipSystem2@@UAEPAXI@Z
// FUNCTION: 0x4d7230 ??_GCAbsorbShipSystem@@UAEPAXI@Z
// FUNCTION: 0x4d7250 ??1CScaledShipSystem@@UAE@XZ
// FUNCTION: 0x4d7440 ??1CRateShipSystem@@UAE@XZ
// FUNCTION: 0x4d7630 ??1CShipSystemType8@@UAE@XZ
// FUNCTION: 0x4d7820 ??1CScaledShipSystem2@@UAE@XZ
// FUNCTION: 0x4d7a10 ??1CAbsorbShipSystem5@@UAE@XZ
// FUNCTION: 0x4d7c00 ??1CAbsorbShipSystem4@@UAE@XZ
// FUNCTION: 0x4d7df0 ??1CAbsorbShipSystem3@@UAE@XZ
// FUNCTION: 0x4d7fe0 ??1CAbsorbShipSystem2@@UAE@XZ
// FUNCTION: 0x4d81d0 ??1CAbsorbShipSystem@@UAE@XZ

// FUNCTION: 0x4d5ed0 ?Create@CShipSystem@@SAPAV1@PBDI@Z
// Makes the system for one type and names it. 0xd, 0xe and 0x11 are older gun
// types; ceDepricated16 is fatal.
CShipSystem* CShipSystem::Create(const char* pszName, unsigned int eType)
{
    CShipSystem* pcSystem;
    if (eType == 0xd || eType == 0xe || eType == 0x11)
        eType = SHIPSYS_TYPE_GUNS;
#line 1785
    AOA_ASSERT(eType != ceDepricated16);
    switch (eType)
    {
    case SHIPSYS_TYPE_GUNS:
        pcSystem = new CGunShipSystem;
        break;
    case 4:
        pcSystem = new CDamageScaleShipSystem;
        break;
    case 0:
        pcSystem = new CScaledShipSystem;
        break;
    case 1:
        pcSystem = new CRateShipSystem;
        break;
    case 8:
        pcSystem = new CShipSystemType8;
        break;
    case 7:
        pcSystem = new CShipSystemType7;
        break;
    case 0x14:
        pcSystem = new CShipSystemType20;
        break;
    case 0xf:
        pcSystem = new CShipSystemType15;
        break;
    case 0x1d:
        pcSystem = new CScaledShipSystem2;
        break;
    case 0x1c:
        pcSystem = new CAbsorbShipSystem5;
        break;
    case 0x19:
        pcSystem = new CAbsorbShipSystem4;
        break;
    case 0x1b:
        pcSystem = new CAbsorbShipSystem3;
        break;
    case 0x17:
        pcSystem = new CAbsorbShipSystem2;
        break;
    case 0x18:
        pcSystem = new CAbsorbShipSystem;
        break;
    case 2:
    case 3:
    case 5:
    case 6:
    case 9:
    case 0xa:
    case 0xb:
    case 0x12:
    case 0x13:
    case 0x15:
    case 0x16:
    case 0x1a:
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

// FUNCTION: 0x4d9f80
void CShipSystems::UpdateView(IGenObjView* pcGenView, int iWhat, int)
{
#line 2521
    AOA_ASSERT(pcGenView);
    switch (iWhat)
    {
    case 1:
        pcGenView->OnData(this);
        break;
    case 2:
        pcGenView->OnItem(this);
        break;
    case 3:
        pcGenView->OnValue(GetCurrentValue());
        break;
    }
}

// FUNCTION: 0x4d8530
signed char CShipSystems::GetLevelPercent()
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

// the system of the type that best matches the ID and name (both, else either)
// FUNCTION: 0x4d8ef0 ?FindBest@CShipSystems@@QAEPAVCShipSystem@@HKPBD@Z
CShipSystem* CShipSystems::FindBest(int iType, DWORD dwId, const char* pcName)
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

// Compiled from the headers (inlines, template members and deleting destructors).
// FUNCTION: 0x4d6400 ??1CDamageScaleShipSystem@@UAE@XZ
// FUNCTION: 0x4d6b30 ??1CShipSystemType7@@UAE@XZ

// The deleting destructor as called through the second base class (for CShipSystems also the third).
// FUNCTION: 0x4db950 ??_ECAbsorbShipSystem4@@WEA@AEPAXI@Z
// FUNCTION: 0x4db960 ??_ECRateShipSystem@@WEA@AEPAXI@Z
// FUNCTION: 0x4db970 ??_ECAbsorbShipSystem3@@WEA@AEPAXI@Z
// FUNCTION: 0x4db980 ??_ECShipSystemType7@@WEA@AEPAXI@Z
// FUNCTION: 0x4db990 ??_ECAbsorbShipSystem2@@WEA@AEPAXI@Z
// FUNCTION: 0x4db9a0 ??_ECShipSystemType8@@WEA@AEPAXI@Z
// FUNCTION: 0x4db9b0 ??_ECScaledShipSystem2@@WEA@AEPAXI@Z
// FUNCTION: 0x4db9c0 ??_ECAbsorbShipSystem5@@WEA@AEPAXI@Z
// FUNCTION: 0x4db9d0 ??_ECShipSystem@@WEA@AEPAXI@Z
// FUNCTION: 0x4db9e0 ??_ECShipSystems@@WEA@AEPAXI@Z
// FUNCTION: 0x4db9f0 ??_ECShipSystems@@WFI@AEPAXI@Z
// FUNCTION: 0x4dba00 ??_ECAbsorbShipSystem@@WEA@AEPAXI@Z
// FUNCTION: 0x4dba10 ??_ECScaledShipSystem@@WEA@AEPAXI@Z
// FUNCTION: 0x4dba20 ??_ECDamageScaleShipSystem@@WEA@AEPAXI@Z

// FUNCTION: 0x4d86a0
void CShipSystems::MoveSystem(CShipSystem* pcSystem, int iIndex)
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

// FUNCTION: 0x4d8cc0 ?SaveConfig@CShipSystems@@UAEXPAVCSystemConfig@@I@Z
void CShipSystems::SaveConfig(CSystemConfig* pcConfig, unsigned int uConfig)
{
    pcConfig->Save(m_cSystems);
    pcConfig->m_uId = uConfig;
    if (m_i98 >= 0)
        pcConfig->m_iGunGroup = m_i98;
}

// FUNCTION: 0x4d8cf0 ?ApplyConfig@CShipSystems@@UAEXPAVCSystemConfig@@I@Z
void CShipSystems::ApplyConfig(CSystemConfig* pcConfig, unsigned int uConfig)
{
    pcConfig->Apply(m_cSystems);
    SetCurrentValue(pcConfig->m_iGunGroup);
}

// FUNCTION: 0x4d8ee0 ?InitConfig@CShipSystems@@UAEXPAVCSystemConfig@@I@Z
void CShipSystems::InitConfig(CSystemConfig* pcConfig, unsigned int uConfig)
{
    pcConfig->m_uId = uConfig;
}

// FUNCTION: 0x4d8fb0 ?WriteWeaponConfig@CShipSystems@@QAEXAAVCDataStream@@@Z
void CShipSystems::WriteWeaponConfig(CDataStream& rcStream)
{
    rcStream.Write((uint32)WEAPONCONFIGID);
    rcStream.Write((uint32)WEAPONCONFIGVER);
    if (!m_cGroups.IsUsed(SHIPSYS_TYPE_GUNS))
    {
        rcStream.Write((uint32)0);
        return;
    }
    rcStream.Write(m_cGroups[SHIPSYS_TYPE_GUNS]->GetCount());
    for (CPtrDNode<CShipSystem>* pcNode = m_cGroups[SHIPSYS_TYPE_GUNS]->m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
    {
        CGunShipSystem* pcGun = (CGunShipSystem*)pcNode->m_pcItem;
        rcStream.Write((uint32)pcGun->m_iType);
        rcStream.Write((uint32)pcGun->m_dwId);
        rcStream.Write(pcGun->m_cName);
        pcGun->SaveConfig(&rcStream);
    }
}

// FUNCTION: 0x4d9310 ?ReadWeaponConfig@CShipSystems@@QAE_NAAVCDataStream@@@Z
bool CShipSystems::ReadWeaponConfig(CDataStream& rcStream)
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
            if (!((CGunShipSystem*)pcSys)->LoadConfig(&rcStream))
                return false;
        }
    }
    else if ((uVer & 0xffff) == 2)
    {
        CStr cName(0x80);
        CGunShipSystem cUnknown;        // reads past a gun that is gone
        for (uint32 i = 0; i < uCount; i++)
        {
            cName.Empty();
            uint32 uType;
            rcStream.Read(uType);
            uint32 uId;
            rcStream.Read(uId);
            rcStream.Read(cName);
            CGunShipSystem* pcGun = (CGunShipSystem*)FindBest(uType, uId, cName);
            if (pcGun)
                pcGun->LoadConfig(&rcStream);
            else
                cUnknown.LoadConfig(&rcStream);
        }
    }
    return true;
}

// FUNCTION: 0x4d9a10 ?SetCurrentValue@CShipSystems@@QAEXH@Z
void CShipSystems::SetCurrentValue(int iGroup)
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
// FUNCTION: 0x4d9bd0 ?LinkGfxItems@CShipSystems@@QAEXPAVCGfxObj@@@Z
// Link each system to the item of the model that its m_sItem.m_cName names.
void CShipSystems::LinkGfxItems(CGfxObj* pcGfx)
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

// What a hit inside the ship damages: the row of a random number from 0 to
// 15, then per row the hits each place takes and the place in SMainSystems.
static const signed char s_acHitRows[16] = { 0, 0, 0, 0, 0, 1, 1, 1, 1, 2, 2, 2, 3, 3, 4, 10 };
static const int s_aiHits[5][5] =
{
    { 3, 3, 1, 1, 1 },
    { 1, 3, 1, 1, 1 },
    { 3, 1, 1, 1, 1 },
    { 3, 1, 1, 1, 1 },
    { 1, 1, 2, 1, 1 }
};
static const int s_aiHitSystems[5][5] =
{
    { 0, 0, 1, 6, 2 },
    { 1, 0, 3, 2, 6 },
    { 0, 1, 2, 5, 8 },
    { 0, 2, 6, 0, 3 },
    { 0, 4, 8, 3, 5 }
};

// FUNCTION: 0x4da030 ?DoDamage@CShipSystems@@QAEXMM@Z
void CShipSystems::DoDamage(float fDamage, float fDetune)
{
    CShipSystem* pcShield = Get(4);
    if (!pcShield)
    {
        g_cLog.Printf("WARNING CShipSystemManager::DoDamage no shield system.. normal?");
        return;
    }
    float fReforce = 1.0f - pcShield->m_fLevel / pcShield->m_fMax * (pcShield->GetF84() * 0.001f);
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
        uBleed += (unsigned char)g_pRandom->RandUpTo((int)((fDetune - pcShield->GetLevel()) * 0.05f));
        g_cLog.Printf("Bleed term- %.3f", pcShield->GetLevel() / (fDamage * fDamage * 0.125f));
    }
    g_cLog.Printf("[%.1f crack, %.1f shield] %d bleed", fDamage, pcShield->GetLevel(), uBleed);

    int aiHits[5][5];
    memcpy(aiHits, s_aiHits, sizeof(aiHits));
    for (; uBleed > 0; uBleed--)
    {
        int iRow = s_acHitRows[(unsigned char)(g_pRandom->Ran1() * 15.0f)];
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
            CShipSystem* pcSystem = GetMain(9);
            if (pcSystem)
                pcSystem->Hit();
        }
        else
        {
            switch (s_aiHitSystems[iRow][iPlace])
            {
            case 0:
                g_pSound->Play(9, 0, 1);
                break;
            case 1:
            case 2:
                g_pSound->Play(0xc, 0, 1);
                break;
            case 5:
                g_pSound->Play(0xb, 0, 1);
                break;
            case 6:
            case 8:
                g_pSound->Play(0x2d, 0, 1);
                break;
            case 3:
            case 4:
                g_pSound->Play(4, 0, 1);
                break;
            }
            aiHits[iRow][iPlace]--;
            if (s_aiHitSystems[iRow][iPlace] == SMainSystems::ceMainMissiles)
            {
                GetFirstMount(0x5003);
                CMountShipSystem* pcMount = (CMountShipSystem*)GetFirstMount(0x5003);
                if (pcMount)
                {
                    CMountSlot* pcSlot = pcMount->FindSlot(0x5003);
                    pcSlot->AddCount(0);
                    pcMount->m_bUnkDD = false;
                }
            }
            else if (s_aiHitSystems[iRow][iPlace] == SMainSystems::ceMainGun)
            {
                int iGuns = GetGroupSize(SHIPSYS_TYPE_GUNS);
                if (iGuns)
                    m_psMain->m_apcSystems[s_aiHitSystems[iRow][iPlace]] = GetSystem(SHIPSYS_TYPE_GUNS, g_pRandom->RandRange(0, iGuns - 1));
            }
            CShipSystem* pcSystem = GetMain(s_aiHitSystems[iRow][iPlace]);
            if (pcSystem)
                pcSystem->Hit();
        }
    }
}

// FUNCTION: 0x4da6a0 ?RecountSystems@CShipSystems@@QAEXXZ
void CShipSystems::RecountSystems()
{
    for (int i = 0; i < SMainSystems::ceCount; i++)
        m_psMain->m_apcSystems[i] = NULL;
    m_psMain->m_apcSystems[0] = Get(6);
    m_psMain->m_apcSystems[3] = Get(8);
    m_psMain->m_apcSystems[4] = Get(7);
    m_psMain->m_apcSystems[6] = Get(1);
    m_psMain->m_apcSystems[7] = Get(5);
    m_psMain->m_apcSystems[8] = Get(0);
    m_psMain->m_apcSystems[5] = Get(9);
    m_psMain->m_apcSystems[9] = Get(0x15);
}

// emitted here from headers
// FUNCTION: 0x4c7870 ??8@YA_NABVCStr@@PBD@Z
