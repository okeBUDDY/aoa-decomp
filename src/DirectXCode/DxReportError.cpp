// The names of the DirectInput errors, and writing DirectX errors to the report log (0x5650d0-0x5653bf; no assert names
// the file).
#include "Str.hpp"
#include "WinTypes.hpp"
#include "LogFile.hpp"
#include "DxErrorString.hpp"
#define DIRECTINPUT_VERSION 0x0700
#include <dinput.h>

extern CLogFile g_cReportLog;           // 0x5e41c8

// FUNCTION: AOA_2_8_0 0x5650d0
// ?GetDIErrorName@@YAPBDJ@Z
const char* GetDIErrorName(HRESULT hr)
{
    switch (hr)
    {
    case DI_BUFFEROVERFLOW:             // also DI_NOEFFECT, DI_NOTATTACHED, DI_PROPNOEFFECT
        return "DI_BUFFEROVERFLOW or DI_NOEFFECT or DI_NOTATTACHED or DI_PROPNOEFFECT";
    case DI_DOWNLOADSKIPPED:            return "DI_DOWNLOADSKIPPED";
    case DI_EFFECTRESTARTED:            return "DI_EFFECTRESTARTED";
    case DI_OK:                         return "DI_OK";
    case DI_POLLEDDEVICE:               return "DI_POLLEDDEVICE";
    case DI_TRUNCATED:                  return "DI_TRUNCATED";
    case DI_TRUNCATEDANDRESTARTED:      return "DI_TRUNCATEDANDRESTARTED";
    case DIERR_ACQUIRED:                return "DIERR_ACQUIRED";
    case DIERR_ALREADYINITIALIZED:      return "DIERR_ALREADYINITIALIZED";
    case DIERR_BADDRIVERVER:            return "DIERR_BADDRIVERVER";
    case DIERR_BETADIRECTINPUTVERSION:  return "DIERR_BETADIRECTINPUTVERSION";
    case DIERR_DEVICEFULL:              return "DIERR_DEVICEFULL";
    case DIERR_DEVICENOTREG:            return "DIERR_DEVICENOTREG";
    case DIERR_EFFECTPLAYING:           return "DIERR_EFFECTPLAYING";
    case DIERR_HASEFFECTS:              return "DIERR_HASEFFECTS";
    case DIERR_GENERIC:                 return "DIERR_GENERIC";
    case DIERR_INCOMPLETEEFFECT:        return "DIERR_INCOMPLETEEFFECT";
    case DIERR_INPUTLOST:               return "DIERR_INPUTLOST";
    case DIERR_INVALIDPARAM:            return "DIERR_INVALIDPARAM";
    case DIERR_MOREDATA:                return "DIERR_MOREDATA";
    case DIERR_NOAGGREGATION:           return "DIERR_NOAGGREGATION";
    case DIERR_NOINTERFACE:             return "DIERR_NOINTERFACE";
    case DIERR_NOTACQUIRED:             return "DIERR_NOTACQUIRED";
    case DIERR_NOTBUFFERED:             return "DIERR_NOTBUFFERED";
    case DIERR_NOTDOWNLOADED:           return "DIERR_NOTDOWNLOADED";
    case DIERR_NOTEXCLUSIVEACQUIRED:    return "DIERR_NOTEXCLUSIVEACQUIRED";
    case DIERR_NOTFOUND:                // also DIERR_OBJECTNOTFOUND
        return "DIERR_NOTFOUND or DIERR_OBJECTNOTFOUND";
    case DIERR_NOTINITIALIZED:          return "DIERR_NOTINITIALIZED";
    case DIERR_OLDDIRECTINPUTVERSION:   return "DIERR_OLDDIRECTINPUTVERSION";
    case DIERR_OTHERAPPHASPRIO:         // also DIERR_READONLY, DIERR_HANDLEEXISTS
        return "DIERR_OTHERAPPHASPRIO or DIERR_READONLY or DIERR_HANDLEEXISTS";
    case DIERR_OUTOFMEMORY:             return "DIERR_OUTOFMEMORY";
    case DIERR_UNSUPPORTED:             return "DIERR_UNSUPPORTED";
    case E_PENDING:                     return "E_PENDING";
    }
    return "Unknown";
}


// The file and the line are left out when they are not given.
// FUNCTION: AOA_2_8_0 0x565330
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
