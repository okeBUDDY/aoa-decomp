// Tunable game parameters (CParams). The table is static; values come from
// built-in defaults overridden by params.aoa (see docs/AUTOLOGIN.md section 4).
#ifndef PARAMS_HPP
#define PARAMS_HPP

#include "TextLengths.hpp"

struct SParamEntry {
  char m_acName[OBJECT_NAME_LEN];  // "~" marks the end of the table
  float m_fValue;
};

class CParams {
 public:
  CParams();                      // 0x4C1F60
  ~CParams();                     // 0x448020 (empty, folded)
  void Init(const char* pcFile);  // 0x4C1F70
  bool GetIndexedLookup(const char* pcName, int* piIndex);      // 0x4C2240
  bool GetValue(const char* pcName, int* piValue);              // 0x4C2100
  bool GetValue(const char* pcName, unsigned int* puValue);     // 0x4C2140
  bool GetValue(const char* pcName, long* plValue);             // 0x4C2180
  bool GetValue(const char* pcName, unsigned short* pusValue);  // 0x4C21C0
  bool GetValue(const char* pcName, float* pfValue);            // 0x4C2200

  bool m_bLoaded;  // +0x00 params.aoa has been read
};

#endif
