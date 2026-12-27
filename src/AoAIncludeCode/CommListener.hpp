// What is told of the text packets (type 0x20) that players and the station send
// each other. The comm object keeps a list of these.
#ifndef COMMLISTENER_HPP
#define COMMLISTENER_HPP

class CGamePlayer;
struct SStationText;

class ICommListener
{
public:
    virtual void OnStationText(SStationText* psMsg, CGamePlayer* pcFrom) {}
};

#endif
