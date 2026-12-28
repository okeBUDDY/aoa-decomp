// A table of values by name, first seen in 2.9.2 (0x14 bytes; the original's
// file and names are unknown). The order of the copies shows that it is a
// template with SetValue and Read behind the class.
#ifndef NAMEDVALUES_HPP
#define NAMEDVALUES_HPP

#include <map>
#include "DataStream.hpp"
#include "Str.hpp"

// by the letters only, not by their case
inline bool operator<(const CStr& rcLeft, const CStr& rcRight) {
  return stricmp(rcLeft.Str(), rcRight.Str()) < 0;
}

template <class T>
class CNamedValues {
 public:
  typedef std::map<CStr, T> CValueMap;

  virtual ~CNamedValues() {}
  // written out: the map's copy function comes one step later that way
  CNamedValues& operator=(const CNamedValues& rcOther) {
    m_cValues = rcOther.m_cValues;
    return *this;
  }

  void SetValue(const char* pcName, T tValue);  // 2.9.2: 0x54E520
  // the value with that name, or 0
  T GetValue(const char* pcName) {
    CValueMap::iterator cValue = m_cValues.find(pcName);
    if (cValue != m_cValues.end()) return cValue->second;
    return 0u;
  }
  void Write(CDataStream& rcStream) {
    rcStream.Write((uint32)m_cValues.size());
    for (CValueMap::iterator cValue = m_cValues.begin();
         cValue != m_cValues.end(); cValue++) {
      ((CStr&)cValue->first).Write(rcStream);
      rcStream.Write((uint32)cValue->second);
    }
  }
  void Read(CDataStream& rcStream);  // 2.9.2: 0x54E5D0

  CValueMap m_cValues;  // +0x04
};

template <class T>
void CNamedValues<T>::SetValue(const char* pcName, T tValue) {
  m_cValues[CStr(pcName)] = tValue;
}

template <class T>
void CNamedValues<T>::Read(CDataStream& rcStream) {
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

#endif
