// Writes DirectX errors to the report log (0x565330; no assert names the file).
#include "../AoAClientCode/StdAfx.h"
#include "../UtilCode/LogFile.hpp"
#include "DxErrorString.hpp"

extern CLogFile g_cReportLog;           // 0x5e41c8

// The file and the line are left out when they are not given.
// FUNCTION: 0x565330
void DxReportError(HRESULT hr, const char* pcMsg, const char* pcFile, int iLine)
{
    if (hr == DD_OK)
        return;
    if (pcFile)
    {
        if (iLine < 0)
            g_cReportLog.Printf("%s Err(%s) (File:%s)", pcMsg, DxErrorString(hr), pcFile);
        else
            g_cReportLog.Printf("%s Err(%s) (File:%s,%d)", pcMsg, DxErrorString(hr), pcFile, iLine);
    }
    else
        g_cReportLog.Printf("%s Err(%s)", pcMsg, DxErrorString(hr));
}
