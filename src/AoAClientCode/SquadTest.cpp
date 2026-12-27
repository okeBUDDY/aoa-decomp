// The TESTSQUADS command (0x47d250-0x47d2d9; the original's file is unknown).
#include "Str.hpp"
#include "WinTypes.hpp"
#include "AoAGame.h"
#include "ClientComm.h"
#include "AOAStationDlg.h"
#include "SquadMgr.hpp"
#include "SquadTest.hpp"

// FUNCTION: AOA_2_8_0 0x47d250
// ?Run@CTestSquads@@QAEXXZ
void CTestSquads::Run()
{
    g_pcWorld->GetSquadMgr()->AddListener(this);
    g_pcWorld->GetSquadMgr()->ProposeTreaty("Testfrom1", "Testto1", 5);
    g_pcWorld->GetSquadMgr()->ProposeTreaty("Testfrom2", "Testto2", 2);
}

// FUNCTION: AOA_2_8_0 0x47d2a0
// ?OnTreatyProposed@CTestSquads@@UAEXPAV?$CVarArray@USTreaty@@@@_N@Z
void CTestSquads::OnTreatyProposed(CVarArray<struct STreaty>* pcList, bool bNotify)
{
    STreaty* psTreaty = pcList->m_pacList;
    g_cLog.Printf("returned proposed [%s] [%s] type[%d]", psTreaty->m_cOwnSquad.Str(), psTreaty->m_cOtherSquad.Str(),
                  psTreaty->m_iKind);
}

// Empty in the original: the first two are folded with 0x565840, the others with 0x4010f0.
void CTestSquads::OnTreatyAccepted(CVarArray<struct STreaty>* pcList, bool bNotify)
{
}

void CTestSquads::OnTreatyCanceled(CVarArray<struct STreaty>* pcList, bool bNotify)
{
}

void CTestSquads::OnTreatiesTo(CVarArray<STreaty>* pcList)
{
}

void CTestSquads::OnTreatiesFrom(CVarArray<STreaty>* pcList)
{
}

void CTestSquads::OnTreatiesWith(CVarArray<STreaty>* pcList)
{
}
