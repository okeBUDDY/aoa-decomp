// Original: AoAIncludeCode\KeyInfo.hpp (name assumed)
#ifndef KEYINFO_HPP
#define KEYINFO_HPP

#include "../UtilCode/Str.hpp"
#include "../UtilCode/VarArray.hpp"
#include "../UtilCode/DataStream.hpp"

#define KEYINFO_MAGIC   0x61438000
#define KEYINFO_VERSION 2

#define MAXKEYDESCLEN 60

// Persisted block: CKeyInfo writes/reads exactly sizeof(SKeyData) bytes.
struct SKeyData
{
    char           acDesc[MAXKEYDESCLEN]; // +0x00
    char           cKey;                  // +0x3c
    unsigned char  byMods;                // +0x3d
    unsigned char  byFlags;               // +0x3e  bit0: pressed, bit1: repeats while the stick is held
    short          sDevice;               // +0x40
    int            iHeldTime;             // +0x44
    int            iUnk48;                // +0x48
};

class CKeyInfo
{
public:
    CKeyInfo(short sDevice = 0);

    unsigned int IsHatMapped(long lIndex);
    bool Compare(const CKeyInfo& rcOther, unsigned char byFlags);
    static bool ModsMatch(unsigned char byWant, unsigned char byHave)
    {
        if (byWant & 6)
        {
            if ((byHave & 6) == 6)
                byHave &= (byWant | 0xf9);
            return byWant == byHave;
        }
        return byWant == byHave;
    }
    bool Matches(char cKey, unsigned char byMods, short sDevice);
    bool IsId(int iId);
    unsigned char GetChar() const { return m_sData.cKey; }
    void SetChar(unsigned char c) { m_sData.cKey = c; }
    void SetMods(unsigned char byMods) { m_sData.byMods = byMods; }
    int GetId() const { return m_iId; }
    unsigned short GetAction() const { return m_sData.sDevice; }
    void SetHat(int i, unsigned char byDirs);     // the directions as bits: 1 up, 4 right, 0x10 down, 0x40 left
    int GetHat(int i);
    void Press(unsigned int iTime);
    void Release(unsigned int iTime);
    void SetDescription(const CStr& rcText);
    void Write(CDataStream& rcStream);
    void Read(CDataStream& rcStream);
    // take the key and modifiers of rcOther (placeholder name)
    void CopyBinding(const CKeyInfo& rcOther);      // 0x4b9ac0
    // everything but the number (0x4be910)
    CKeyInfo& operator=(const CKeyInfo& rcOther)
    {
        m_sData = rcOther.m_sData;
        m_sData.iHeldTime = 0;
        m_uDownTime = 0;
        SetMask(rcOther.GetMask());
        m_cHats = rcOther.m_cHats;
        return *this;
    }
    // no key at all (placeholder name)
    void Unmap()
    {
        m_sData.cKey = 0;
        m_sData.byMods = 0;
        m_uMask = 0;
        for (unsigned int i = 0; i < 4; i++)
            SetHat(i, 0);
    }
    void SetRepeats(bool bOn)
    {
        if (bOn)
            m_sData.byFlags |= 2;
        else
            m_sData.byFlags &= ~2;
    }
    unsigned int GetMask() const { return m_uMask; }
    void SetMask(unsigned int uMask) { m_uMask = uMask; }
    int GetHeldTime() const { return m_sData.iHeldTime; }
    bool IsDown() const { return (m_sData.byFlags & 1) != 0; }

    SKeyData         m_sData;      // +0x00
    unsigned int     m_uMask;      // +0x4c
    CVarArray<unsigned char> m_cHats;  // +0x50 the directions of each hat switch
    int              m_iId;        // +0x64
    unsigned int     m_uDownTime;  // +0x68

    static int s_iNextId;          // 0x5d6bd0
};

#endif
