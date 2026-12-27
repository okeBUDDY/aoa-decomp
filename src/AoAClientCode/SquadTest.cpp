// The TESTSQUADS command (0x47d250-0x47d2d9; the original's file is unknown).
#include "Str.hpp"
#include "WinTypes.hpp"
#include "AoAGame.h"
#include "ClientComm.h"
#include "AOAStationDlg.h"
#include "SquadMgr.hpp"
#include "SquadTest.hpp"

// FUNCTION: 0x47d250 ?Run@CTestSquads@@QAEXXZ
void CTestSquads::Run()
{
    g_pcWorld->GetListenerList()->AddListener(this);
    g_pcWorld->GetListenerList()->TreatyAction("Testfrom1", "Testto1", 5);
    g_pcWorld->GetListenerList()->TreatyAction("Testfrom2", "Testto2", 2);
}

// FUNCTION: 0x47d2a0 ?OnTreatyProposed@CTestSquads@@UAEXH_N@Z
void CTestSquads::OnTreatyProposed(int iArg, bool bNotify)
{
    STreaty* psTreaty = ((CVarArray<STreaty>*)iArg)->m_pacList;
    g_cLog.Printf("returned proposed [%s] [%s] type[%d]", psTreaty->m_cOwnSquad.Str(), psTreaty->m_cOtherSquad.Str(),
                  psTreaty->m_iKind);
}
