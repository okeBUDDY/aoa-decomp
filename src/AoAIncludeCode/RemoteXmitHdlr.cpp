// CRemoteXmitHdlr, in the original part of the "report" log's obj (ReportLog.cpp);
// a file of its own here so that the annotations there still name its static init.
#include "Str.hpp"
#include "WinTypes.hpp"
#include "AoAGame.h"
#include "AOAStationDlg.h"
#include "RemoteXmitHdlr.hpp"

extern CLogFile g_cReportLog;       // 0x5e41c8

// FUNCTION: AOA_2_8_0 0x4c3370
// ?ReceiveRemoteLogData@CRemoteXmitHdlr@@UAEXPAUSStationText@@PAVCGamePlayer@@@Z
void CRemoteXmitHdlr::ReceiveRemoteLogData(SStationText* psRemoteData, CGamePlayer* pcLastPacketFrom)
{
    char acName[0x40];
    psRemoteData->m_acText[sizeof(psRemoteData->m_acText) - 1] = '\0';
    if (!pcLastPacketFrom)
    {
        g_cLog.Printf("WARNING CRemoteXmitHdlr::ReceiveRemoteLogData pcLastPacketFrom null");
        return;
    }
    if (!psRemoteData)
    {
        g_cLog.Printf("WARNING CRemoteXmitHdlr::ReceiveRemoteLogData psRemoteData null");
        return;
    }
    strcpy(acName, pcLastPacketFrom->m_szName);
    g_cReportLog.Printf("[%s:%d] %s", acName, pcLastPacketFrom->m_dwId, psRemoteData->m_acText);
}
