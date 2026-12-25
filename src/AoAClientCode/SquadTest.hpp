// The TESTSQUADS command's listener (0x47d250-0x47d2d9). Placeholder names.
#ifndef SQUADTEST_HPP
#define SQUADTEST_HPP

#include "AOAStationDlg.h"

class CTestSquads : public IStationBase2
{
public:
    void Run();                                             // 0x47d250
    virtual void OnTreatyProposed(int iArg, bool bNotify);  // 0x47d2a0
};

#endif
