// Original: AoAIncludeCode\KeyMgr.cpp (ctor 0x4b9d30). Partial layout: only the
// members the matched functions touch are named so far.
#ifndef KEYMGR_HPP
#define KEYMGR_HPP

class CKeyInfo;
template<class D> class CPtrDataList;

class CKeyMgr
{
public:
    CKeyMgr();
    void Restore();
    CKeyInfo* Find(const CKeyInfo& rcKey, int iFlags);
    bool IsDown(int iKey);                          // 0x4bf4e0
    void SetJoyState(const struct SJoyState* psState);   // 0x4ba380

    unsigned char             m_abUnrecovered[0x70];     // +0x00
    CPtrDataList<CKeyInfo>*   m_pcKeys;                  // +0x70
    unsigned char             m_abUnrecovered1[0x1068];  // +0x74
    unsigned char             m_byCapsLock;              // +0x10dc
    unsigned char             m_byScrollLock;            // +0x10dd
    unsigned char             m_byNumLock;               // +0x10de
    unsigned char             m_abUnrecovered2[2];       // +0x10df
    bool                      m_bUnk10e1;                // +0x10e1
    unsigned char             m_abUnrecovered3[0x3f];    // +0x10e2
    bool                      m_bUnk1121;                // +0x1121
    unsigned char             m_abUnrecovered4[0x2e];    // +0x1122
    bool                      m_bUnk1150;                // +0x1150 set: the stick does not turn the chase view
    unsigned char             m_abUnrecovered5[0x27];    // +0x1151
};

#endif
