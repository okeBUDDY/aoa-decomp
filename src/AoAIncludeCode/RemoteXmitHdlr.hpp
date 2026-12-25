// Writes the report lines that other players' clients send to our report log.
// The class name and the function's are from its log messages.
#ifndef REMOTEXMITHDLR_HPP
#define REMOTEXMITHDLR_HPP

#include "CommListener.hpp"

class CRemoteXmitHdlr : public ICommListener                    // vtable 0x595644
{
public:
    // log text: "CRemoteXmitHdlr::ReceiveRemoteLogData"
    virtual void OnStationText(SStationText* psRemoteData, CGamePlayer* pcLastPacketFrom);   // 0x4c3370
};

#endif
