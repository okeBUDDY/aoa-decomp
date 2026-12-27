// The TESTSQUADS command's listener (0x47d250-0x47d2d9). Placeholder names.
#ifndef SQUADTEST_HPP
#define SQUADTEST_HPP

#include "AOAStationDlg.h"

// VTABLE: AOA_2_8_0 0x59dd0c
class CTestSquads : public IStationBase2
{
public:
    void Run();                                             // 0x47d250
    virtual void OnTreatyProposed(int iArg, bool bNotify);  // 0x47d2a0
    virtual void OnTreatyAccepted(int iArg, bool bNotify);  // 0x565840 (folded)
    virtual void OnTreatyCanceled(int iArg, bool bNotify);  // 0x565840 (folded)
    virtual void OnTreatiesTo(CVarArray<struct STreaty>* pcList);       // 0x4010f0 (folded)
    virtual void OnTreatiesFrom(CVarArray<struct STreaty>* pcList);     // 0x4010f0 (folded)
    virtual void OnTreatiesWith(CVarArray<struct STreaty>* pcList);     // 0x4010f0 (folded)
};

#endif
