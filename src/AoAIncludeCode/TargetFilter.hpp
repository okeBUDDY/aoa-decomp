// Which gunshots, sounds or effects a rule is about: up to four lists of values,
// each optional, and three yes/no conditions (0x4c2520-0x4c2f01). The original's
// names are unknown.
#ifndef TARGETFILTER_HPP
#define TARGETFILTER_HPP

#include "../UtilCode/Str.hpp"
#include "../UtilCode/VarArray.hpp"

// What CTargetFilter::IsSame compares.
enum
{
    FILTER_IDS    = 0x01,
    FILTER_NAMES  = 0x02,
    FILTER_UNK38  = 0x04,
    FILTER_UNK4C  = 0x08,
    FILTER_FLAG10 = 0x10,
    FILTER_FLAG20 = 0x20,
    FILTER_FLAG40 = 0x40
};

class CTargetFilter
{
public:
    CTargetFilter();                                    // 0x4c2520
    void Clear();                                       // 0x4c2590
    void operator=(const CTargetFilter& rcOther);       // 0x4c2600
    bool HasConditions(int iCount);                     // 0x4c26e0
    bool IsSame(const CTargetFilter* pcOther, BYTE byWhat);     // 0x4c2710
    void SetFlag20(bool bOn);                           // 0x4c28e0
    void SetFlag10(bool bOn);                           // 0x4c2900
    void SetFlag40(bool bOn);                           // 0x4c2920
    void SetFlag80(bool bOn);                           // 0x4c2940
    void AddId(DWORD dwId);                             // 0x4c2960
    void AddName(const CStr& rcName);                   // 0x4c2a90
    void AddUnk38(DWORD dwValue);                       // 0x4c2b70
    void AddUnk4c(DWORD dwValue);                       // 0x4c2cb0
    bool HasUnk4c(DWORD dwValue);                       // 0x4c2de0
    bool HasId(DWORD dwId);                             // 0x4c2e20
    bool HasName(const char* pcName);                   // 0x4c2e50
    bool HasUnk38(DWORD dwValue);                       // 0x4c2ed0

    bool IsIdsOn() const { return m_bIds; }
    bool IsNamesOn() const { return m_bNames; }
    bool IsUnk38On() const { return m_bUnk38; }
    bool IsUnk4cOn() const { return m_bUnk4c; }
    bool IsFlag10On() const { return m_bFlag10; }
    bool IsFlag20On() const { return m_bFlag20; }
    bool IsFlag40On() const { return m_bFlag40; }
    bool IsFlag80On() const { return m_bFlag80; }

    union
    {
        DWORD m_dwFlags;                // +0x00
        struct
        {
            DWORD m_bIds    : 1;        // the lists that count
            DWORD m_bNames  : 1;
            DWORD m_bUnk38  : 1;
            DWORD m_bUnk4c  : 1;
            DWORD m_bFlag10 : 1;
            DWORD m_bFlag20 : 1;
            DWORD m_bFlag40 : 1;
            DWORD m_bFlag80 : 1;
        };
    };
    CStr             m_cUnk04;          // +0x04
    CVarArray<DWORD> m_cIds;            // +0x10
    CVarArray<CStr>  m_cNames;          // +0x24
    CVarArray<DWORD> m_cUnk38;          // +0x38
    CVarArray<DWORD> m_cUnk4c;          // +0x4c
};

#endif
