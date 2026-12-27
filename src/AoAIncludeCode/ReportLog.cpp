// The "report" log's obj. The original file name is not known; it starts with
// the global below, and the functions after it (from 0x4C3370) are in
// RemoteXmitHdlr.cpp.
#include "LogFile.hpp"
#include "Str.hpp"
#include "WinTypes.hpp"

// Its static init (ctor call + atexit) and its atexit destructor.
// SYNTHETIC: AOA_2_8_0 0x4C3340
// $E
// SYNTHETIC: AOA_2_8_0 0x4C3360
// $E
// GLOBAL: AOA_2_8_0 0x5E41C8
CLogFile g_cReportLog;
