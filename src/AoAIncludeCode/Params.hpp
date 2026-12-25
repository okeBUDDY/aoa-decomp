// Tunable game parameters (CParams). The table is static; values come from
// built-in defaults overridden by params.aoa (see docs/AUTOLOGIN.md section 4).
#ifndef PARAMS_HPP
#define PARAMS_HPP

struct SParamEntry
{
    char  m_acName[64];     // "~" marks the end of the table
    float m_fValue;
};

class CParams
{
public:
    CParams();                                                  // 0x4c1f60
    ~CParams();                                                 // 0x448020 (empty, folded)
    void Init(const char* pcFile);                              // 0x4c1f70
    bool GetIndexedLookup(const char* pcName, int* piIndex);    // 0x4c2240
    bool GetValue(const char* pcName, int* piValue);            // 0x4c2100
    bool GetValue(const char* pcName, unsigned int* puValue);   // 0x4c2140
    bool GetValue(const char* pcName, long* plValue);           // 0x4c2180
    bool GetValue(const char* pcName, unsigned short* pusValue);// 0x4c21c0
    bool GetValue(const char* pcName, float* pfValue);          // 0x4c2200

    bool m_bLoaded;     // +0x00 params.aoa has been read (placeholder name)

    static SParamEntry s_asParams[];                            // 0x5d75f8
};

#endif
