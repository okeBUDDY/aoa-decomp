#line 2 "D:\\dv\\aoa\\src\\AoADBaseCode\\AoA_SceneObj.cpp"
// What a kind of ship, missile or pod is, and the configurations of a ship's
// systems (0x4d0010-0x4d2280). __FILE__ is
// D:\dv\aoa\src\AoADBaseCode\AoA_SceneObj.cpp.
#include "Str.hpp"
#include "WinTypes.hpp"
#include "LogFile.hpp"
#include "DataStream.hpp"
#include "GfxItemBase.hpp"
#include "ResMgr.hpp"
#include "Timer.hpp"
#include "AoA_SceneObj.hpp"
#include "GunSystemData.hpp"

extern CResMgr g_cResMgr;           // 0x5e4200

// GLOBAL: AOA_2_8_0 0x5da3e0
static unsigned int s_uNextSerial = 1;

// SYNTHETIC: AOA_2_8_0 0x4d0150
// ??_GCObjectSystems@@UAEPAXI@Z

// FUNCTION: AOA_2_8_0 0x4d0010
// ??0CObjectSystems@@QAE@PBD@Z
CObjectSystems::CObjectSystems(const char* pcName)
{
    m_iObjClass = 0;
    m_uUnk17c = 0;
    m_uUnk178 = 0;
    m_dwUnk180 = 0;
    m_sLimits.Clear();
    m_sUnk124.Clear();
    m_uUnk174 = 0;
    if (pcName)
        m_cTypeName = pcName;
    m_uSerial = s_uNextSerial;
    s_uNextSerial++;
}

// FUNCTION: AOA_2_8_0 0x4d0170
// ??1CObjectSystems@@UAE@XZ
CObjectSystems::~CObjectSystems()
{
    m_iObjClass = 0;
}

// FUNCTION: AOA_2_8_0 0x4d0270
// ?CopyFrom@CObjectSystems@@QAEXPBUSObjTypeRec@@_N@Z
void CObjectSystems::CopyFrom(const SObjTypeRec* psType, bool bSerial)
{
    CObjectSystems* pcSrc = (CObjectSystems*)psType;
    m_cTypeName = pcSrc->m_cTypeName;
    m_iObjClass = pcSrc->m_iObjClass;
    m_sLimits = pcSrc->m_sLimits;
    m_sUnk124 = pcSrc->m_sUnk124;
    m_cId = pcSrc->m_cId;
    m_cNation = pcSrc->m_cNation;
    m_iMaker = pcSrc->m_iMaker;
    m_cUnk14c = pcSrc->m_cUnk14c;
    m_cGfxName = pcSrc->m_cGfxName;
    m_uUnk178 = pcSrc->m_uUnk178;
    m_uUnk17c = pcSrc->m_uUnk17c;
    m_uUnk174 = pcSrc->m_uUnk174;
    m_cTitle = pcSrc->m_cTitle;
    if (bSerial)
        m_uSerial = pcSrc->m_uSerial;
    CShipSystems::CopyFrom(pcSrc, false);
}

// FUNCTION: AOA_2_8_0 0x4d03a0
// ?SetGfxObj@CObjectSystems@@QAEXPAVCGfxObj@@@Z
void CObjectSystems::SetGfxObj(CGfxObj* pcGfx)
{
    if (pcGfx)
        LinkGfxItems((class CGfxObj*)pcGfx);
}

// FUNCTION: AOA_2_8_0 0x4d03c0
// ?Reset@CObjectSystems@@QAEXXZ
void CObjectSystems::Reset()
{
    m_iObjClass = 0;
    m_sLimits.Clear();
    m_sUnk124.Clear();
    m_cId.Free();
    m_cNation.Free();
    m_iMaker = 0;
    m_cUnk14c.Free();
    m_cGfxName.Free();
    RemoveAllSystems();
    m_uUnk174 = 0;
    m_sLimits.m_usMaxSpeed = 900;
    m_sLimits.m_usUnk02 = 300;
    m_sLimits.m_sUnk0e = m_sLimits.m_sUnk0c = 45;
    m_sLimits.m_sUnk0a = m_sLimits.m_sUnk08 = 45;
    m_sLimits.m_sUnk06 = m_sLimits.m_sUnk04 = 45;
    m_sLimits.m_iUnk10 = 100;
}

// FUNCTION: AOA_2_8_0 0x4d04f0
// ?Read@CObjectSystems@@QAEXAAVCDataStream@@@Z
void CObjectSystems::Read(CDataStream& rcStream)
{
    uint32 uID;
    uint32 uVer;
    uint32 uClass;

    rcStream.Read(uID);
#line 414
    AOA_ASSERT(uID == SCENEOBJDATA_ID);
    rcStream.Read(uVer);
    if ((uVer & 0xffff0000) != 0x10000)
    {
        ReadOld(rcStream, uVer);
        return;
    }
    rcStream.Read(uClass);
    m_iObjClass = uClass;
    m_cTypeName.Read(rcStream);
    m_cId.Read(rcStream);
    m_cNation.Read(rcStream);
    m_cUnk14c.Read(rcStream);
    m_cGfxName.Read(rcStream);
    rcStream.Read(m_uUnk17c);
    rcStream.Read(m_uUnk178);
    rcStream.ReadData(&m_sLimits, sizeof(m_sLimits));
    rcStream.ReadData(&m_sUnk124, sizeof(m_sUnk124));
    CShipSystems::Read(rcStream);
    rcStream.Read(m_uUnk174);
    rcStream.Read(m_cTitle);
    uint32 uMaker;
    rcStream.Read(uMaker);
    m_iMaker = uMaker;
    if ((uVer & 0xffff) >= 5)
        rcStream.Read(m_uSerial);
    LoadSystemTypes();
}

// The counterpart of Read, which only SOdbRecord::Write used. The linker dropped both.
void CObjectSystems::Write(CDataStream& rcStream)
{
    rcStream.Write((uint32)SCENEOBJDATA_ID);
    rcStream.Write((uint32)SCENEOBJDATA_VER);
    rcStream.Write((uint32)m_iObjClass);
    rcStream.Write(m_cTypeName);
    rcStream.Write(m_cId);
    rcStream.Write(m_cNation);
    rcStream.Write(m_cUnk14c);
    rcStream.Write(m_cGfxName);
    rcStream.Write(m_uUnk17c);
    rcStream.Write(m_uUnk178);
    rcStream.WriteData(&m_sLimits, sizeof(m_sLimits));
    rcStream.WriteData(&m_sUnk124, sizeof(m_sUnk124));
    CShipSystems::Write(rcStream);
    rcStream.Write(m_uUnk174);
    rcStream.Write(m_cTitle);
    rcStream.Write((uint32)m_iMaker);
    rcStream.Write(m_uSerial);
}

// FUNCTION: AOA_2_8_0 0x4d08e0
// ?ReadOld@CObjectSystems@@QAE_NAAVCDataStream@@I@Z
bool CObjectSystems::ReadOld(CDataStream& rcStream, unsigned int uVer)
{
    if (uVer == 1)
    {
        uint32 uUnused;
        rcStream.Read(uUnused);
        uint32 uClass;
        rcStream.Read(uClass);
        SetObjClass(uClass);
        m_cTypeName.Read(rcStream);
        m_cId.Read(rcStream);
        m_cNation.Read(rcStream);
        CStr cUnused;
        cUnused.Read(rcStream);
        m_cUnk14c.Read(rcStream);
        m_cGfxName.Read(rcStream);
        rcStream.Read(m_uUnk17c);
        rcStream.Read(m_uUnk178);
        SOldFlightLimits sOld;
        rcStream.ReadData(&sOld, sizeof(sOld));
        m_sLimits.m_usMaxSpeed = sOld.m_usMaxSpeed;
        m_sLimits.m_usUnk02 = sOld.m_usUnk02;
        m_sLimits.m_sUnk04 = sOld.m_sUnk04;
        m_sLimits.m_sUnk06 = sOld.m_sUnk06;
        m_sLimits.m_sUnk08 = sOld.m_sUnk08;
        m_sLimits.m_sUnk0a = sOld.m_sUnk0a;
        m_sLimits.m_sUnk0c = sOld.m_sUnk0c;
        m_sLimits.m_sUnk0e = sOld.m_sUnk0e;
        m_sLimits.m_iUnk10 = sOld.m_iUnk14;
        rcStream.ReadData(GetUnk124(), sizeof(m_sUnk124));
        CShipSystems::Read(rcStream);
        return true;
    }
    else if (uVer == 2 || uVer == 3)
    {
        uint32 uUnused;
        rcStream.Read(uUnused);
        uint32 uClass;
        rcStream.Read(uClass);
        SetObjClass(uClass);
        m_cTypeName.Read(rcStream);
        m_cId.Read(rcStream);
        m_cNation.Read(rcStream);
        CStr cUnused;
        cUnused.Read(rcStream);
        m_cUnk14c.Read(rcStream);
        m_cGfxName.Read(rcStream);
        rcStream.Read(m_uUnk17c);
        rcStream.Read(m_uUnk178);
        rcStream.ReadData(GetLimits(), sizeof(m_sLimits));
        rcStream.ReadData(GetUnk124(), sizeof(m_sUnk124));
        CShipSystems::Read(rcStream);
        if (uVer == 3)
            rcStream.Read(m_uUnk174);
    }
    LoadSystemTypes();
    return false;
}

// FUNCTION: AOA_2_8_0 0x4d0ea0
// ?WriteConfig@CObjectSystems@@QAE_NAAVCDataStream@@@Z
bool CObjectSystems::WriteConfig(CDataStream& rcStream)
{
    rcStream.Write(CStr("VESSEL"));
    rcStream.Write(m_cTypeName);
    rcStream.Write(CStr("ID"));
    rcStream.Write(m_cId);
    if (WriteConfigs(rcStream))
    {
        rcStream.WriteString("WEAPONCONFIG");
        WriteWeapons(rcStream);
        // The exe's frame proves an unused CStr behind the two tags, but not where it stood.
        CStr cTag;
        return true;
    }
    return false;
}

// FUNCTION: AOA_2_8_0 0x4d1110
// ?ReadConfig@CObjectSystems@@QAE_NAAVCDataStream@@@Z
bool CObjectSystems::ReadConfig(CDataStream& rcStream)
{
    CStr cTag((unsigned int)0x80);
    cTag.Read(rcStream);
    if (cTag == "VESSEL")
    {
        cTag.Read(rcStream);
        if (!(cTag == m_cTypeName))
            return false;
    }
    cTag.Read(rcStream);
    if (cTag == "ID")
    {
        cTag.Read(rcStream);
        if (!(cTag == m_cId))
            return false;
    }
    ReadConfigs(rcStream);
    cTag = "WEAPONCONFIG";
    const char* pcNext = rcStream.GetReadPtr(0);
    if (cTag == pcNext)
    {
        rcStream.Skip(cTag.GetLength() + 1);
        ReadWeaponConfig(rcStream);
    }
    UpdateGunGroup();
    return true;
}

// FUNCTION: AOA_2_8_0 0x4d1490
// ?LoadSystemTypes@CObjectSystems@@QAEXXZ
void CObjectSystems::LoadSystemTypes()
{
    for (CShipSystem* pcSystem = Get(-1); pcSystem; pcSystem = GetNext())
    {
        if (!pcSystem->m_bA8 && !pcSystem->m_cName.IsEmpty() && pcSystem->m_iType != SHIPSYS_TYPE_MOUNTS)
        {
            CStr cType(pcSystem->m_cName);
            cType.StripFromLast('_');
            CShipSystem* pcType = g_cResMgr.FindSystem(cType);
            if (pcType)
            {
                pcSystem->CopyFrom(pcType, false);
                pcSystem->m_bA8 = false;
            }
        }
    }
}

// FUNCTION: AOA_2_8_0 0x4d1580
// ?CycleMissiles@CObjectSystems@@QAEX_N@Z
void CObjectSystems::CycleMissiles(bool bCycle)
{
    CMountShipSystem* pcMount = (CMountShipSystem*)GetFirstMount(OBJCLASS_MISSILE);
    if (pcMount)
        pcMount->CycleMissileSlot(bCycle);
}

// FUNCTION: AOA_2_8_0 0x4d15a0
// ?HasMissiles@CObjectSystems@@QAE_NXZ
bool CObjectSystems::HasMissiles()
{
    for (CMountShipSystem* pcMount = (CMountShipSystem*)GetFirstMount(OBJCLASS_MISSILE); pcMount;
         pcMount = (CMountShipSystem*)GetNextMount())
    {
        if (pcMount->m_bUnkDD)
        {
            for (CMountSlot* pcSlot = pcMount->FindSlot(OBJCLASS_MISSILE); pcSlot; pcSlot = pcMount->GetNextSlot())
            {
                if (pcSlot->GetCount())
                    return true;
            }
        }
    }
    return false;
}

// FUNCTION: AOA_2_8_0 0x4d1600
// ?ReloadMissile@CObjectSystems@@QAE_NXZ
bool CObjectSystems::ReloadMissile()
{
    for (CMountShipSystem* pcMount = (CMountShipSystem*)GetFirstMount(OBJCLASS_MISSILE); pcMount;
         pcMount = (CMountShipSystem*)GetNextMount())
    {
        if (pcMount->m_bUnkDD)
        {
            for (CMountSlot* pcSlot = pcMount->FindSlot(OBJCLASS_MISSILE); pcSlot; pcSlot = pcMount->GetNextSlot())
            {
                if (pcSlot->m_iLoaded > 0)
                {
                    pcSlot->m_iUnk4c = 1;
                    pcSlot->m_bChanged = true;
                    return true;
                }
            }
        }
    }
    return false;
}

// FUNCTION: AOA_2_8_0 0x4d1670
// ?ReloadMissiles@CObjectSystems@@QAEXXZ
void CObjectSystems::ReloadMissiles()
{
    for (CMountShipSystem* pcMount = (CMountShipSystem*)GetFirstMount(OBJCLASS_MISSILE); pcMount;
         pcMount = (CMountShipSystem*)GetNextMount())
    {
        if (pcMount->m_bUnkDD)
        {
            for (CMountSlot* pcSlot = pcMount->FindSlot(OBJCLASS_MISSILE); pcSlot; pcSlot = pcMount->GetNextSlot())
            {
                if (pcSlot->m_iLoaded > 0)
                {
                    pcSlot->m_iUnk4c = 1;
                    pcSlot->m_bChanged = true;
                }
            }
        }
    }
}

// FUNCTION: AOA_2_8_0 0x4d16d0
// ?HitTest@CObjectSystems@@QAE_NABVCVector@@0MPAVCGfxHitTest@@_N@Z
bool CObjectSystems::HitTest(const CVector& rvStart, const CVector& rvDir, float fMaxDist, CGfxHitTest* pcHits, bool bAlive)
{
    if (pcHits)
        pcHits->m_cHits.RemoveAll();
    bool bHit = false;
    for (CShipSystem* pcSystem = Get(4); pcSystem; pcSystem = GetNext())
    {
        if (bAlive && !(pcSystem->m_fLevel > 0.0f))
            continue;
        CGfxItemBase* pcItem = (CGfxItemBase*)pcSystem->LookUpLink(CGfxItemBase::ceLinkGfxItemBase);
        if (pcItem && (!pcHits || !pcHits->IsSkipped((DWORD)pcItem)))
        {
            if (pcItem->HitTest(rvStart, rvDir, fMaxDist, pcHits))
            {
                bHit = true;
                if (pcHits && pcHits->m_bUnk10)
                    break;
            }
        }
    }
    if (bHit)
    {
        // nearest first
        SGfxHit sHit;
        int i = 0;
        int iCount = pcHits->m_cHits.GetCount();
        while (i < iCount)
        {
            int j;
            for (j = i; j + 1 < iCount; j++)
            {
                if (!(pcHits->m_cHits[j].m_fDist > pcHits->m_cHits[j + 1].m_fDist))
                    break;
            }
            if (j != i)
            {
                sHit = pcHits->m_cHits[j];
                pcHits->m_cHits[j] = pcHits->m_cHits[i];
                pcHits->m_cHits[i] = sHit;
                continue;
            }
            for (j = 0; j < iCount; j++)
            {
                if (pcHits->m_cHits[j].m_fDist > pcHits->m_cHits[i].m_fDist)
                {
                    sHit = pcHits->m_cHits[j];
                    pcHits->m_cHits[j] = pcHits->m_cHits[i];
                    pcHits->m_cHits[i] = sHit;
                    break;
                }
            }
            i++;
        }
        for (int k = 0; k < iCount; k++)
        {
            SGfxHit* psHit = &pcHits->m_cHits[k];
            if (psHit->m_bUnk04)
            {
                psHit->m_vNormal = psHit->m_vLocalNormal;
                psHit->m_pcItem->GetWorldMatrix()->Transform(&psHit->m_vNormal);
                const CVector& rvPos = psHit->m_pcItem->GetPos();
                *(CVector*)&psHit->m_vPos += rvPos;
            }
        }
    }
    return bHit;
}

// SYNTHETIC: AOA_2_8_0 0x4d19a0
// $E
// GLOBAL: AOA_2_8_0 0x5e4268
CTimer g_cTimer;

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
                m_cEntries[i].m_iGrade = (signed char)((CGunShipSystem*)pcSystem)->m_iGrade;
            else
                m_cEntries[i].m_iGrade = 0;
            m_cEntries[i].m_uId = pcSystem->m_dwId;
            m_cEntries[i].m_f1c = pcSystem->GetF80();
            m_cEntries[i].m_f18 = pcSystem->GetF7c();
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
        pcSystem->SetF80(m_cEntries[i].m_f1c);
        pcSystem->SetF7c(m_cEntries[i].m_f18);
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
        rcStream.Write(rsEntry.m_f1c);
        rcStream.Write(rsEntry.m_f18);
    }
    rcStream.Write((uint32)m_iGunGroup);
    rcStream.EndBlock(uBlock);
}

// emitted here from headers
// TEMPLATE: AOA_2_8_0 0x456a40
// ?MakeConfig@?$CMultiConfig@VCSystemConfig@@I@@QAEPAVCSystemConfig@@I@Z
// SYNTHETIC: AOA_2_8_0 0x4d1980
// ??_ECObjectSystems@@WEA@AEPAXI@Z
// SYNTHETIC: AOA_2_8_0 0x4d1990
// ??_ECObjectSystems@@WFI@AEPAXI@Z
