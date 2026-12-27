#line 2 "D:\\dv\\aoa\\src\\AoAIncludeCode\\KeyInfo.cpp"
// Original: D:\dv\aoa\src\AoAIncludeCode\KeyInfo.cpp
#include <string.h>
#include "KeyInfo.hpp"

// GLOBAL: AOA_2_8_0 0x5d6bd0
int CKeyInfo::s_iNextId = 1;

// FUNCTION: AOA_2_8_0 0x4b9200
// ??0CKeyInfo@@QAE@F@Z
CKeyInfo::CKeyInfo(short sDevice)
{
    memset(&m_sData, 0, sizeof(m_sData));
    m_uDownTime = 0;
    m_sData.sDevice = sDevice;
    m_uMask = 0;
    m_iId = s_iNextId;
    s_iNextId++;
    m_cHats.SetSimpleCopy(true);
    m_cHats.SetSize(4);
    m_cHats.SetBytes();
}

// FUNCTION: AOA_2_8_0 0x4b92c0
// ?IsHatMapped@CKeyInfo@@QAEIJ@Z
unsigned int CKeyInfo::IsHatMapped(long lIndex)
{
    if (lIndex >= (long)m_cHats.m_uCount)
    {
        g_cLog.Printf("Error (CKeyInfo::IsHatMapped) lIndex(%d) >= Max(%d)", lIndex, m_cHats.m_uCount);
        return 0;
    }
    if (lIndex < 0)
    {
        unsigned int uMask = 0;
        for (unsigned int i = 0; i < m_cHats.m_uCount; i++)
            if (m_cHats.m_pacList[i])
                uMask |= 1 << i;
        return uMask;
    }
    if (m_cHats.m_pacList[lIndex])
        return 1 << lIndex;
    return 0;
}

// FUNCTION: AOA_2_8_0 0x4b9330
// ?Compare@CKeyInfo@@QAE_NABV1@E@Z
bool CKeyInfo::Compare(const CKeyInfo& rcOther, unsigned char byFlags)
{
    if ((byFlags & 1) && m_sData.cKey != rcOther.m_sData.cKey)
        return false;
    if ((byFlags & 8) && m_sData.sDevice != rcOther.m_sData.sDevice)
        return false;
    if (byFlags & 2)
    {
        unsigned char byOther = rcOther.m_sData.byMods;
        unsigned char byMine = m_sData.byMods;
        if ((byOther & 6) && (byMine & 6) == 6)
            byMine &= (byOther | 0xf9);
        if (byOther != byMine)
            return false;
    }
    if (byFlags & 4)
    {
        bool bMask = (m_uMask & rcOther.m_uMask) != 0;
        bool bHats = true;
        for (unsigned int i = 0; i < m_cHats.m_uCount; i++)
        {
            if (m_cHats.m_pacList[i] != rcOther.m_cHats.m_pacList[i])
            {
                bHats = false;
                break;
            }
        }
        if (m_uMask != 0 && !bMask)
            return false;
        return bHats | bMask;
    }
    return true;
}

// FUNCTION: AOA_2_8_0 0x4b9400
// ?Matches@CKeyInfo@@QAE_NDEF@Z
bool CKeyInfo::Matches(char cKey, unsigned char byMods, short sDevice)
{
    if (m_sData.cKey == cKey && ModsMatch(byMods, m_sData.byMods) && m_sData.sDevice == sDevice)
        return true;
    return false;
}

// FUNCTION: AOA_2_8_0 0x4b9450
// ?IsId@CKeyInfo@@QAE_NH@Z
bool CKeyInfo::IsId(int iId)
{
    return iId == m_iId;
}

// FUNCTION: AOA_2_8_0 0x4b9470
// ?SetHat@CKeyInfo@@QAEXHE@Z
void CKeyInfo::SetHat(int i, unsigned char byDirs)
{
    m_cHats.m_pacList[i] = byDirs;
}

// FUNCTION: AOA_2_8_0 0x4b9490
// ?GetHat@CKeyInfo@@QAEHH@Z
int CKeyInfo::GetHat(int i)
{
    return m_cHats.m_pacList[i];
}

// FUNCTION: AOA_2_8_0 0x4b94b0
// ?Press@CKeyInfo@@QAEXI@Z
void CKeyInfo::Press(unsigned int iTime)
{
    if (m_uDownTime <= 0)
    {
        m_uDownTime = iTime;
        m_sData.byFlags |= 1;
    }
    m_sData.iHeldTime = iTime - m_uDownTime;
}

// FUNCTION: AOA_2_8_0 0x4b94d0
// ?Release@CKeyInfo@@QAEXI@Z
void CKeyInfo::Release(unsigned int iTime)
{
    if (m_sData.byFlags & 1)
    {
        m_sData.iHeldTime = iTime - m_uDownTime;
        m_uDownTime = 0;
        m_sData.byFlags &= ~1;
        return;
    }
    m_uDownTime = 0;
}

// FUNCTION: AOA_2_8_0 0x4b9500
// ?SetDescription@CKeyInfo@@QAEXABVCStr@@@Z
void CKeyInfo::SetDescription(const CStr& rcText)
{
#line 213
    AOA_ASSERT(rcText.GetLength() < MAXKEYDESCLEN);
    if (m_sData.acDesc != NULL)
    {
        if ((const char*)rcText != NULL)
            strcpy(m_sData.acDesc, rcText);
        else
            m_sData.acDesc[0] = '\0';
    }
}

// FUNCTION: AOA_2_8_0 0x4b9570
// ?Write@CKeyInfo@@QAEXAAVCDataStream@@@Z
void CKeyInfo::Write(CDataStream& rcStream)
{
    rcStream.Write((uint32)(KEYINFO_MAGIC | KEYINFO_VERSION));
    rcStream.WriteData(&m_sData, sizeof(m_sData));
    rcStream.Write(m_uMask);
    rcStream.Write(m_cHats.m_uCount);
    rcStream.WriteData(m_cHats.m_pacList, m_cHats.m_uCount);
}

// FUNCTION: AOA_2_8_0 0x4b97e0
// ?Read@CKeyInfo@@QAEXAAVCDataStream@@@Z
void CKeyInfo::Read(CDataStream& rcStream)
{
    uint32 uHeader;
    rcStream.Read(uHeader);
    if ((uHeader & 0xfffff000) != KEYINFO_MAGIC)
        rcStream.Rewind(sizeof(uHeader));
    rcStream.ReadData(&m_sData, sizeof(m_sData));
    if ((uHeader & 0xfff) >= 1)
        rcStream.Read(m_uMask);
    m_sData.iHeldTime = 0;
    m_uDownTime = 0;
    if ((uHeader & 0xfff) >= 2)
    {
        uint32 uCount;
        rcStream.Read(uCount);
        if (uCount != 0)
        {
            m_cHats.SetSize(uCount);
            rcStream.ReadData(m_cHats.m_pacList, m_cHats.m_uCount);
        }
    }
}

// FUNCTION: AOA_2_8_0 0x4b9ac0
// ?CopyBinding@CKeyInfo@@QAEXABV1@@Z
void CKeyInfo::CopyBinding(const CKeyInfo& rcOther)
{
    if (&rcOther != this)
    {
        m_sData.cKey = rcOther.m_sData.cKey;
        m_sData.byMods = rcOther.m_sData.byMods;
        SetMask(rcOther.GetMask());
        m_cHats = rcOther.m_cHats;
    }
}

// Template instantiations (Remove's copy in the exe comes from another obj via ICF/COMDAT):
// TEMPLATE: AOA_2_8_0 0x4852d0
// ?Remove@?$CVarArray@E@@QAEXJJ@Z
// TEMPLATE: AOA_2_8_0 0x4b9c10
// ?Add@?$CVarArray@E@@QAEIIPBE@Z
