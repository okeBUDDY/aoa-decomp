// Interface the client comm object calls back when chat text arrives
// (base vtable 0x592a90). Both the lobby chat dialog and CAOAStationDlg
// derive from it. Only slot 1 is known; the others are the empty stubs the
// linker folded at 0x403850, 0x44e7f0, 0x44e7e0 and 0x403870.
#ifndef CHATLISTENER_H
#define CHATLISTENER_H

#include "IDQueue.hpp"

#define OC_NAME_MAX 60

#pragma pack(push, 1)
// What a station request of type 3 carries: a command for the outerchange
// (OCHdlr.hpp). 0xee bytes.
struct SOCRequest
{
    char  m_cType;                      // +0x00 OC_*
    DWORD m_dwPlayerId;                 // +0x01
    int   m_iCredits;                   // +0x05
    char  m_acTo[OC_NAME_MAX];          // +0x09
    int   m_iSquad;                     // +0x45
    int   m_iQuantity;                  // +0x49
    BYTE  m_abUnk4d[0x18];              // +0x4d
    char  m_cStorePage;                 // +0x65
    char  m_acItem[OC_NAME_MAX];        // +0x66
    int   m_iAmount;                    // +0xa2
    int   m_iConfig;                     // +0xa6
    int   m_iMount;                     // +0xaa
    char  m_acConfig[OC_NAME_MAX];      // +0xae
    int   m_iCost;                      // +0xea
};
#pragma pack(pop)

// A request to the station server, sent over its own TCP socket.
struct SStationRequest
{
    SOCKET          m_hSocket;          // +0x00
    unsigned int    m_uReceived;        // +0x04 bytes of the reply so far
    unsigned int    m_uSize;            // +0x08 size of the reply (its first four bytes)
    DWORD           m_dwState;          // +0x0c 0 = file download, 1 = station job
    bool            m_bDone;            // +0x10 the whole reply is here
    char*           m_pcData;           // +0x14 the reply
    char            m_acName[0x3c];     // +0x18
    DWORD           m_dwPlayerId;       // +0x54
    char            m_acPassword[0x40]; // +0x58
    BYTE            m_byType;           // +0x98
    BYTE            m_byPlayerAccess;    // +0x99
    BYTE            m_abUnk9a[0xc];     // +0x9a
    SOCRequest m_cData;            // +0xa6
};

// VTABLE: AOA_2_8_0 0x592a90
class IChatListener
{
public:
    virtual void OnPasswordChanged() {}   // slot 0
    virtual void OnChatText() {}
    virtual void OnHandleList(char (*pacHandles)[0x20]) {}  // slot 2: the account's ten handles
    virtual void StationMessageBox(const char* pcText) {}   // slot 3 (CAOAStationDlg 0x45f120)
    // slot 4: no such handle; offer to create it
    virtual void OnHandleMissing(const char* pcHandle, const char* pcPassword) {}
    // slot 5: empty everywhere; takes 0x19c bytes, the size of a queued request (placeholder name)
    virtual void OnRequestDone(SIDQueueNode<SStationRequest> sNode) {}
    virtual void OnRequestFailed(BYTE byType) {}  // slot 6: a station request got no full answer
    virtual void OnUnknown7(DWORD dwArg) {}       // slot 7: empty everywhere, nothing calls it
};

#endif
