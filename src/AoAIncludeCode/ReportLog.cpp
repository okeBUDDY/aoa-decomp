// The "report" log's obj. The original file name is not known; it starts with
// the global below, and the functions after it (from 0x4c3370) are in RemoteXmitHdlr.cpp.
#include "../AoAClientCode/StdAfx.h"
#include "../UtilCode/LogFile.hpp"

// Its static init (ctor call + atexit) and its atexit destructor.
// FUNCTION: 0x4c3340
// FUNCTION: 0x4c3360
CLogFile g_cReportLog;      // 0x5e41c8
