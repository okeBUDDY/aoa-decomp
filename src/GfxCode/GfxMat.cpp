// Materials (original: D:\dv\aoa\Src\GfxCode\GfxMat.cpp).
#include "../AoAClientCode/StdAfx.h"
#include "../UtilCode/AoAAssert.hpp"
// Not used here: the number of declarations before VarArray.hpp decides the block order in 0x4fda70.
#include "../UtilCode/Random.hpp"      // unused
#include "../AoAIncludeCode/Params.hpp"      // unused
#include "../UtilCode/DataStream.hpp"
#include "GfxMat.hpp"

// Marks and versions of the stored forms (placeholder names).
#define GFXMAT_DATAID         0x8a75da7a
#define GFXMATSTAGE_DATAID    0x7e37da7a
#define GFXMAT_VERSION        0x10003

// FUNCTION: 0x4fc980 ??0CGfxMat@@QAE@PBD@Z
CGfxMat::CGfxMat(const char* pcName)
{
    if (pcName)
        m_cName.Set(pcName);
    m_pcTarget = NULL;
    m_iLocks = 0;
    m_dwChanged = 0;
    m_uUnk2c = 0;
}

// FUNCTION: 0x4fca10 ??1CGfxMat@@QAE@XZ
CGfxMat::~CGfxMat()
{
}

// FUNCTION: 0x4fca90 ?Copy@CGfxMat@@QAEXABV1@@Z
void CGfxMat::Copy(const CGfxMat& rcOther)
{
    m_cName = rcOther.m_cName;
    m_sData = rcOther.m_sData;
    Changed(ceAll);
    m_uUnk2c = rcOther.m_uUnk2c;
    m_cStages = rcOther.m_cStages;
}

// FUNCTION: 0x4fcba0 ?SetStage@CGfxMat@@QAEPAVCGfxMatStage@@PBDJ@Z
CGfxMatStage* CGfxMat::SetStage(const char* pcName, long lStage)
{
    if (lStage < 0)
    {
        unsigned int i;
        for (i = 0; i < m_cStages.m_uCount; i++)
        {
            if (m_cStages.m_pacList[i].IsFree())
            {
                m_cStages.m_pacList[i].m_cName.Set(pcName);
                return &m_cStages.m_pacList[i];
            }
        }
        lStage = i;
    }
#line 64 "D:\\dv\\aoa\\Src\\GfxCode\\GfxMat.cpp"
    AOA_ASSERT(lStage <= 4);
    if (lStage >= (long)m_cStages.m_uCount)
    {
        long lNew = lStage - m_cStages.m_uCount + 1;
        long i = m_cStages.AddNew(lNew);
        long lEnd = i + lNew;
        for (; i < lEnd; i++)
            m_cStages.m_pacList[i].m_iIndex = i;
    }
    CGfxMatStage* pcStage = &m_cStages.m_pacList[lStage];
    pcStage->m_cName.Set(pcName);
    pcStage->m_dwType = 0;
    pcStage->m_uUnk20 = 0;
    return pcStage;
}

// FUNCTION: 0x4fcc90 ?FindStage@CGfxMat@@QAEPAVCGfxMatStage@@K@Z
CGfxMatStage* CGfxMat::FindStage(DWORD dwType)
{
    for (unsigned int i = 0; i < m_cStages.m_uCount; i++)
        if (m_cStages.m_pacList[i].m_dwType == dwType)
            return &m_cStages.m_pacList[i];
    return NULL;
}

// FUNCTION: 0x4fccd0 ?GetStage@CGfxMat@@QAEPAVCGfxMatStage@@I@Z
CGfxMatStage* CGfxMat::GetStage(unsigned int uStage)
{
    if (uStage < m_cStages.m_uCount)
        return &m_cStages.m_pacList[uStage];
    return NULL;
}

// FUNCTION: 0x4fccf0 ?RemoveStages@CGfxMat@@QAEXXZ
void CGfxMat::RemoveStages()
{
    m_cStages.RemoveAll();
}

inline void CGfxMatStage::Write(CDataStream& rcStream)
{
    rcStream.Write((uint32)GFXMATSTAGE_DATAID);
    rcStream.Write((uint32)GFXMAT_VERSION);
    rcStream.Write(m_cName);
    rcStream.Write((uint32)m_dwType);
    rcStream.WriteData(&m_sData, sizeof(m_sData));
    rcStream.Write((uint32)m_iIndex);
    rcStream.WriteData(&m_sTile, sizeof(m_sTile));
    rcStream.Write(m_uUnk20);
}

// FUNCTION: 0x4fcd30 ?Write@CGfxMat@@QAEXAAVCDataStream@@@Z
void CGfxMat::Write(CDataStream& rcStream)
{
    rcStream.Write((uint32)GFXMAT_DATAID);
    rcStream.Write((uint32)GFXMAT_VERSION);
    rcStream.Write(m_cName);
    rcStream.WriteData(&m_sData, sizeof(m_sData));
    rcStream.Write(m_uUnk2c);
    uint32 uStages = m_cStages.m_uCount;
    rcStream.Write(uStages);
    for (uint32 i = 0; i < uStages; i++)
        m_cStages.m_pacList[i].Write(rcStream);
}

// FUNCTION: 0x4fd090 ?Read@CGfxMat@@QAEXAAVCDataStream@@@Z
void CGfxMat::Read(CDataStream& rcStream)
{
    uint32 uTemp;
    rcStream.Read(uTemp);
    if (uTemp != GFXMAT_DATAID)
    {
        rcStream.Rewind(sizeof(uTemp));
        ReadOld(rcStream, 0);
        return;
    }
    uint32 uVersion;
    rcStream.Read(uVersion);
    if ((uVersion & 0xffff0000) != 0x10000)
    {
        ReadOld(rcStream, uVersion);
        return;
    }
    m_cName.Read(rcStream);
    rcStream.ReadData(&m_sData, sizeof(m_sData));
    uVersion &= 0xffff;
    if (uVersion >= 2)
        rcStream.Read(m_uUnk2c);
    if (uVersion >= 3)
    {
        uint32 uStages;
        rcStream.Read(uStages);
        if (uStages)
            m_cStages.SetSize(uStages);
        else
            m_cStages.RemoveAll();
        for (uint32 i = 0; i < uStages; i++)
            m_cStages.m_pacList[i].Read(rcStream);
    }
    Changed(ceAll);
}

// FUNCTION: 0x4fd3d0 ?Changed@CGfxMat@@QAEXK@Z

// FUNCTION: 0x4fd470 ?ReadOld@CGfxMat@@QAE_NAAVCDataStream@@I@Z
bool CGfxMat::ReadOld(CDataStream& rcStream, uint32 uVersion)
{
    if (uVersion != 0)
        return true;
    m_cName.Read(rcStream);
    rcStream.ReadData(&m_sData, sizeof(m_sData));
    uint32 uStages;
    rcStream.Read(uStages);
    for (uint32 i = 0; i < uStages; i++)
    {
        CGfxMatStage cStage(NULL);
        cStage.Read(rcStream);
    }
    Changed(ceAll);
    return true;
}

// FUNCTION: 0x4fd670 ??0CGfxMatStage@@QAE@PBD@Z
CGfxMatStage::CGfxMatStage(const char* pcName)
{
    if (pcName)
        m_cName.Set(pcName);
    m_sData.m_wAmount = 100;
    m_sData.m_dwUnk04 = 0;
    m_sData.m_dwUnk08 = 0;
    m_sData.m_wUnk02 = 0;
    m_iIndex = 0;
    m_dwType = 0;
    m_sTile.m_fScaleX = m_sTile.m_fScaleY = 1.0f;
    m_sTile.m_bUnk14 = false;
    m_sTile.m_fUnk10 = 25.0f;
    m_sTile.m_fUnk08 = 0;
    m_sTile.m_fUnk04 = 0;
    m_uUnk20 = 0;
}

// FUNCTION: 0x4fd700 ??1CGfxMatStage@@QAE@XZ

inline void CGfxMatStage::ReadOld(CDataStream& rcStream, uint32 uVersion)
{
    if (uVersion == 0)
    {
        m_cName.Read(rcStream);
        rcStream.ReadData(&m_sData, sizeof(m_sData));
        m_dwType = 0;
        m_iIndex = 0;
    }
}

// FUNCTION: 0x4fd710 ?Read@CGfxMatStage@@QAEXAAVCDataStream@@@Z
void CGfxMatStage::Read(CDataStream& rcStream)
{
    uint32 uTemp;
    rcStream.Read(uTemp);
    if (uTemp != GFXMATSTAGE_DATAID)
    {
        rcStream.Rewind(sizeof(uTemp));
        ReadOld(rcStream, 0);
        return;
    }
    uint32 uVersion;
    rcStream.Read(uVersion);
    if ((uVersion & 0xffff0000) != 0x10000)
    {
        ReadOld(rcStream, uVersion);
        return;
    }
    m_cName.Read(rcStream);
    rcStream.Read(uTemp);
    m_dwType = uTemp;
    rcStream.ReadData(&m_sData, sizeof(m_sData));
    rcStream.Read(*(uint32*)&m_iIndex);
    uVersion &= 0xffff;
    if (uVersion >= 2)
        rcStream.ReadData(&m_sTile, sizeof(m_sTile));
    if (uVersion >= 3)
        rcStream.Read(m_uUnk20);
}

// FUNCTION: 0x4fda30 ??1?$CVarArray@VCGfxMatStage@@@@QAE@XZ
// FUNCTION: 0x4fda70 ?Remove@?$CVarArray@VCGfxMatStage@@@@QAEXJJ@Z
// FUNCTION: 0x4fdc00 ?Add@?$CVarArray@VCGfxMatStage@@@@QAEIIPBVCGfxMatStage@@@Z
// FUNCTION: 0x4fdec0 ??_FCGfxMatStage@@QAEXXZ
