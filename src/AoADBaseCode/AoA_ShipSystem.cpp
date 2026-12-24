// A ship's systems and the list that holds them. __FILE__ is
// Z:\Src\AoADBaseCode\AoA_ShipSystem.cpp (0x4d247e-0x4d9f90). Most of the obj
// is still unwritten.
#define LINKLIST_DEFINE_FIND
#include "../AoAClientCode/StdAfx.h"
#include "../UtilCode/LogFile.hpp"
#include "AoA_ShipSystem.hpp"
#include "GunSystemData.hpp"
#include "../UtilCode/Timer.hpp"

extern CTimer g_cTimer;              // 0x5e4268

static DWORD s_dwNextSystemId;    // 0x5da444

// FUNCTION: 0x4d2280 ?EndBlock@CDataStream@@QAEII@Z
// (inline in DataStream.hpp)

// FUNCTION: 0x4d2ca0 ??0CShipSystem@@QAE@XZ
// FUNCTION: 0x4d2dc0 ??_GCShipSystem@@UAEPAXI@Z
// FUNCTION: 0x4d2f30 ??1CShipSystem@@UAE@XZ
// FUNCTION: 0x4d2de0 ??1CLifeLinker@@UAE@XZ
// FUNCTION: 0x443700 ?Unlink@CLifeLinker@@QAEXPAV1@_N@Z
// FUNCTION: 0x4d4f80 ?Notify@CLifeLinker@@QAEHKKK@Z
// FUNCTION: 0x4c0ae0 ?RemoveAll@?$CPtrDList@V?$CPtrDNode@VCClassView@@@@@@QAEXXZ
// FUNCTION: 0x4d2f00 ??_GCLifeLinker@@UAEPAXI@Z
// FUNCTION: 0x4d63e0 ??_GCDamageScaleShipSystem@@UAEPAXI@Z
// FUNCTION: 0x4d6b10 ??_GCShipSystemType7@@UAEPAXI@Z
// FUNCTION: 0x4dae80 ?RebuildIndex@?$CClassLinker@VCShipSystem@@@@QAEXXZ
// FUNCTION: 0x4da850 ??1?$CClassLinker@VCShipSystem@@@@UAE@XZ
// FUNCTION: 0x4b4c60 ?RemoveView@?$CClassLinker@VCShipSystem@@@@UAEXPAVCClassView@@@Z
// FUNCTION: 0x4b4e10 ?GetViewData@?$CClassLinker@VCShipSystem@@@@UAEKH@Z
// FUNCTION: 0x4b5190 ?UpdateView@?$CClassLinker@VCShipSystem@@@@UAEXPAVIGenObjView@@HH@Z
// FUNCTION: 0x4dae20 ??_G?$CClassLinker@VCShipSystem@@@@UAEPAXI@Z
// FUNCTION: 0x4daec0 ?Add@?$CPtrDataList@VCShipSystem@@@@QAEPAV?$CPtrDNode@VCShipSystem@@@@PAVCShipSystem@@ABK_N@Z
CShipSystem::~CShipSystem()
{
}

CShipSystem::CShipSystem()
{
    m_dwUnkA0 = s_dwNextSystemId++;
    Reset();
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
        m_cC4 = pcSrc->m_cC4;
        m_dwUnkD0 = pcSrc->m_dwUnkD0;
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
    SHIPSYSDATAID  = 0x55da7a01,
    SHIPSYSDATAVER = 0x40002
};

// FUNCTION: 0x4d3220 ?Write@CShipSystem@@UAEXPAVCDataStream@@@Z
// Near miss (inline budget): the original calls BeginBlock (0x4499e0) and the
// last four Write(uint32) (0x451660) out of line; ours inlines them all.
void CShipSystem::Write(CDataStream* pcStream)
{
    pcStream->Write((uint32)SHIPSYSDATAID);
    pcStream->Write((uint32)SHIPSYSDATAVER);
    uint32 uMark = pcStream->BeginBlock();
    pcStream->Write(m_cName);
    SShipSystemDef sDef;
    GetDefinition(&sDef);
    pcStream->WriteData(&sDef, sizeof(sDef));
    pcStream->Write(m_cC4);
    pcStream->Write((uint32)m_dwUnkD0);
    pcStream->Write((uint32)m_bA8);
    pcStream->Write(m_cAC);
    pcStream->Write((uint32)m_dwB8);
    pcStream->Write((uint32)m_dwBC);
    pcStream->Write((uint32)m_dwC0);
    pcStream->Write((uint32)m_dwId);
    pcStream->EndBlock(uMark);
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
        pcStream->Read(m_cC4);
        uint32 uD0;
        pcStream->Read(uD0);
        m_dwUnkD0 = uD0;
        return true;
    }
    else if (uVer == 2)
    {
        m_cName.Read(*pcStream);
        BYTE abRec[300];
        pcStream->ReadData(abRec, sizeof(abRec));
        Load((const SShipSystemRec*)abRec);
        pcStream->Read(m_cC4);
        uint32 uD0;
        pcStream->Read(uD0);
        m_dwUnkD0 = uD0;
        return true;
    }
    return false;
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
    m_iType = pcDef->m_iType;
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
    pcDef->m_iType = m_iType;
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

// FUNCTION: 0x4d4d10 ?RemoveAllSystems@CShipSystems@@QAEXXZ
// Drop every system and group, then tell the linked partners (1: cleared).
void CShipSystems::RemoveAllSystems()
{
    m_fLastTick = 0.0f;
    m_cGroups.Reset();
    m_cSystems.RemoveAll();
    m_pcIter = NULL;
    m_cLinker.Notify(0, 1, (unsigned long)this);
    RecountSystems();
}

// FUNCTION: 0x4d4e70 ?CopyFrom@CShipSystems@@QAEXPAV1@_N@Z
// Near miss: the original calls m_cSystems.RemoveAll (0x4c0ae0) and the first
// Notify (0x4d4f80) out of line but inlines the second Notify; ours inlines all
// three. Moving the clear branch into an inline helper did not help.
void CShipSystems::CopyFrom(CShipSystems* pcSrc, bool bAppend)
{
    if (!bAppend)
    {
        m_fLastTick = 0.0f;
        m_cGroups.RemoveAllGroups();
        m_cSystems.RemoveAll();
        m_pcIter = NULL;
        m_cLinker.Notify(0, 1, (unsigned long)this);
        RecountSystems();
    }
    for (CPtrDNode<CShipSystem>* pcNode = pcSrc->m_cSystems.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
    {
        CShipSystem* pcSys = pcNode->m_pcItem;
        CShipSystem* pcNew = AddSystem(CStr(""), pcSys->m_iType);
        pcNew->CopyFrom(pcSys, true);
    }
    m_cLinker.Notify(0, 2, (unsigned long)this);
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
// Near miss: the code is the same but the frame slots of fUsed, fA, fB and
// fDrawn are permuted (orig: fUsed +0x18, fA +0x1c, fB +0x20, fDrawn +0x24).
// No declaration order of the locals changes VC6's slot assignment.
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
        fWanted = 0.0f;
        while (fSupply > 0.0f && fSupply != fWanted)
        {
            fWanted = fSupply;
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
    unsigned long dwId = m_dwCurItemId;
    CPtrDNode<CShipSysItem>* pcNode = m_cItems.FindNodeByID(dwId);
    if (pcNode && pcNode->m_pcItem)
    {
        SShipSysItemValue* pcValue = pcNode->m_pcItem;
        if (pcValue)
            return pcValue->m_iValue;
    }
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

// FUNCTION: 0x4d8600 ?Update@CShipSystems@@QAEIXZ
unsigned int CShipSystems::Update()
{
    if (m_cGroups.GetCount() <= SHIPSYS_TYPE_GUNS || !m_cGroups[SHIPSYS_TYPE_GUNS])
        return 0;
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
        if (pcNode->m_pcItem->m_cName == pcName)
            return pcNode->m_pcItem;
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

// FUNCTION: 0x4d9940 ?SetGunState@CShipSystems@@QAEXH_N@Z
void CShipSystems::SetGunState(int iGun, bool bOn)
{
    if (m_cGroups.GetCount() > SHIPSYS_TYPE_GUNS && m_cGroups[SHIPSYS_TYPE_GUNS])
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
        m_pcIter = m_cSystems.m_pcFirstNode;
    else if ((unsigned int)iGroup < m_cGroups.GetCount() && m_cGroups[iGroup])
        m_pcIter = m_cGroups[iGroup]->m_pcFirstNode;
    else
        m_pcIter = NULL;
    if (m_pcIter)
        return m_pcIter->m_pcItem;
    return NULL;
}

// FUNCTION: 0x4d9de0
CShipSystem* CShipSystems::GetNext()
{
    if (m_pcIter)
        m_pcIter = m_pcIter->m_pcNext;
    return m_pcIter ? m_pcIter->m_pcItem : NULL;
}

// Near miss: the original reloads m_cGroups[SHIPSYS_TYPE_GUNS] after the null test
// (the same group-pointer reload as Get and SetGunState).
// FUNCTION: 0x4d5800
CShipSystem* CShipSystems::AddSystemDef(const CStr& rcName, const SShipSystemDef* pcDef)
{
    CShipSystem* pcSystem = AddSystem(rcName, pcDef->m_iType);
    pcSystem->SetDefinition(pcDef);
    if (pcSystem->IsGunSystem() && ((CGunShipSystem*)pcSystem)->m_iGrade == 0 &&
        m_cGroups.GetCount() > SHIPSYS_TYPE_GUNS && m_cGroups[SHIPSYS_TYPE_GUNS])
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
    m_cGroups.EnsureGroup(eType);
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
    if (pcSystem && !((CMountShipSystem*)pcSystem)->IsAttachable(iType))
        pcSystem = GetNextMount();
    return pcSystem;
}

// Near miss: the original materialises GetNext()'s NULL into eax and copies it to esi
// before the loop test; ours threads the jump past it.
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
    AOA_ASSERT(eType != SHIPSYS_TYPE_DEPRICATED16);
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
        if (cDef.m_iType != 4)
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

// The deleting destructor as called through the second base class.
// FUNCTION: 0x4db950 ??_ECAbsorbShipSystem4@@WEA@AEPAXI@Z
