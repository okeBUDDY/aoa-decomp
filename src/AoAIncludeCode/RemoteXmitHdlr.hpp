// Writes the report lines that other players' clients send to our report log.
// The class name and the function's are from its log messages. The comm object
// keeps a list of these and tells each of the text packets (type 0x20) that
// players and the station send; the station dialog is one of them too.
#ifndef REMOTEXMITHDLR_HPP
#define REMOTEXMITHDLR_HPP

class CGamePlayer;
struct SStationText;

// VTABLE: AOA_2_8_0 0x595644
class CRemoteXmitHdlr
{
public:
    // log text: "CRemoteXmitHdlr::ReceiveRemoteLogData"
    virtual void OnStationText(SStationText* psRemoteData, CGamePlayer* pcLastPacketFrom);   // 0x4c3370
};

#endif
