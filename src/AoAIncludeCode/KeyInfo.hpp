// Original: AoAIncludeCode\KeyInfo.hpp (name assumed)
#ifndef KEYINFO_HPP
#define KEYINFO_HPP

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
    unsigned char  byFlags;               // +0x3e  bit0: pressed
    short          sDevice;               // +0x40
    int            iHeldTime;             // +0x44
    int            iUnk48;                // +0x48
};

// Minimal view of the string class passed to SetDescription (data ptr + length).
class CStrRef
{
public:
    operator const char*() const { return m_pcStr; }
    unsigned int GetLength() const { return m_uLength; }
    const char*  m_pcStr;
    unsigned int m_uLength;
};

class CKeyInfo
{
public:
    CKeyInfo(short sDevice);

    unsigned int IsHatMapped(long lIndex);
    bool Compare(const CKeyInfo& rcOther, unsigned char byFlags);
    static bool ModsMatch(unsigned char byWant, unsigned char byHave)
    {
        if ((byWant & 6) && (byHave & 6) == 6)
            byHave &= (byWant | 0xf9);
        return byWant == byHave;
    }
    bool Matches(char cKey, unsigned char byMods, short sDevice);
    bool IsId(int iId);
    int GetId() const { return m_iId; }
    unsigned short GetAction() const { return m_sData.sDevice; }
    void SetHat(int i, bool b);
    int GetHat(int i);
    void Press(unsigned int iTime);
    void Release(unsigned int iTime);
    void SetDescription(const CStrRef& rcText);
    void Write(CDataStream& rcStream);
    void Read(CDataStream& rcStream);
    void operator=(const CKeyInfo& rcOther);

    SKeyData         m_sData;      // +0x00
    unsigned int     m_uMask;      // +0x4c
    CVarArray<bool>  m_cHats;      // +0x50
    int              m_iId;        // +0x64
    unsigned int     m_uDownTime;  // +0x68

    static int s_iNextId;          // 0x5d6bd0
};

#endif
