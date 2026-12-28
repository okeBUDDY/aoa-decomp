// A table of numbers by name, first seen in 2.9.2 (0x14 bytes; the original's
// file and names are unknown).
#ifndef NAMEDVALUES_HPP
#define NAMEDVALUES_HPP

#include <map>
#include "DataStream.hpp"
#include "Str.hpp"

// by the letters only, not by their case
inline bool operator<(const CStr& rcLeft, const CStr& rcRight) {
  return _stricmp(rcLeft.Str(), rcRight.Str()) < 0;
}

class CNamedValues {
 public:
  typedef std::map<CStr, DWORD> CValueMap;

  virtual ~CNamedValues() {}

  void SetValue(const char* pcName, DWORD dwValue)  // 2.9.2: 0x54E520
  {
    m_cValues[CStr(pcName)] = dwValue;
  }
  // the value with that name, or 0
  DWORD GetValue(const char* pcName) {
    CValueMap::iterator cValue = m_cValues.find(pcName);
    if (cValue == m_cValues.end()) return 0u;
    return cValue->second;
  }
  void Write(CDataStream& rcStream) {
    rcStream.Write((uint32)m_cValues.size());
    for (CValueMap::iterator cValue = m_cValues.begin();
         cValue != m_cValues.end(); cValue++) {
      ((CStr&)cValue->first).Write(rcStream);
      rcStream.Write((uint32)cValue->second);
    }
  }
  void Read(CDataStream& rcStream)  // 2.9.2: 0x54E5D0
  {
    m_cValues.clear();
    uint32 uCount;
    rcStream.Read(uCount);
    CStr cName;
    for (uint32 i = 0u; i < uCount; i++) {
      rcStream.Read(cName);
      uint32 uValue;
      rcStream.Read(uValue);
      m_cValues[cName] = uValue;
    }
  }

  CValueMap m_cValues;  // +0x04
};

#endif
