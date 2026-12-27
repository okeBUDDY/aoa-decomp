// Named blocks of saved settings (AoA_PrefChange.cpp): a list of data streams
// keyed by name, saved as one block. The class name is a placeholder.
#ifndef AOA_PREFCHANGE_HPP
#define AOA_PREFCHANGE_HPP

#include "DataStream.hpp"
#include "LinkList.hpp"

#define PREFCHANGEDATAID 0x943FC785
#define PREFCHANGEDATAVER 1

class CPrefChange : public CLinkIDList<CDataStream, CStr> {
 public:
  CPrefChange();                      // 0x448B90
  void Write(CDataStream& rcStream);  // 0x448BA0
  // false (and nothing read) if the block is something else
  bool Read(CDataStream& rcStream);  // 0x448F00
  // The stream named rcName, emptied; NULL if there is none and bCreate is
  // false.
  CDataStream* GetStream(const CStr& rcName, bool bCreate);  // 0x4492B0
};

#endif
