// The TESTSQUADS command's listener (0x47D250-0x47D2D9). Placeholder names.
#ifndef SQUADTEST_HPP
#define SQUADTEST_HPP

#include "AOAStationDlg.h"

// VTABLE: AOA_2_8_0 0x59DD0C
class CTestSquads : public ISquadListener {
 public:
  void Run();  // 0x47D250
  virtual void OnTreatyProposed(CVarArray<struct STreaty>* pcList,
                                bool bNotify);  // 0x47D2A0
  virtual void OnTreatyAccepted(CVarArray<struct STreaty>* pcList,
                                bool bNotify);  // 0x565840 (folded)
  virtual void OnTreatyCanceled(CVarArray<struct STreaty>* pcList,
                                bool bNotify);  // 0x565840 (folded)
  virtual void OnTreatiesTo(
      CVarArray<struct STreaty>* pcList);  // 0x4010F0 (folded)
  virtual void OnTreatiesFrom(
      CVarArray<struct STreaty>* pcList);  // 0x4010F0 (folded)
  virtual void OnTreatiesWith(
      CVarArray<struct STreaty>* pcList);  // 0x4010F0 (folded)
};

#endif
