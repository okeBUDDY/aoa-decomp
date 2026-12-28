// The log that the graphics code writes its reports to. CLogFile (LogFile.hpp)
// has to be known already.
#ifndef GFXREPORTLOG_HPP
#define GFXREPORTLOG_HPP

#if AOA_VERSION >= AOA_2_9_2
// the graphics library of 2.9.2 doesn't know the game's report log
#define GFX_REPORT_LOG g_cLog
#else
extern CLogFile g_cReportLog;  // 0x5E41C8
#define GFX_REPORT_LOG g_cReportLog
#endif

#endif
