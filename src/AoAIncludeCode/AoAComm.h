// The game's connection base (AoAIncludeCode, ctor 0x486f90, vtable 0x59d180).
// CClientComm derives from it. Class and member names are placeholders.
#ifndef AOACOMM_H
#define AOACOMM_H

#include "../UtilCode/Comm.hpp"
#include "../UtilCode/SockAddr.hpp"
#include "../UtilCode/Mutex.hpp"
#include "../UtilCode/VarArray.hpp"

// Login request sent to a station server (0x19e bytes; built by the login
// dialog, copied by CClientComm::ConnectToStation).
struct SStationLogin
{
    BYTE m_abData[0x19e];
};

class ICommListener;

class CAoAComm : public CComm
{
public:
    virtual void Unknown1();
    virtual void Poll();                                                    // slot 2
    void AddListener(ICommListener* pListener);                             // 0x48d100
    void RemoveListener(ICommListener* pListener);                          // 0x48d240
    void SetTimeout(DWORD dwMs);                                            // 0x4899a0
    int  Connect(SStationLogin* pLogin, CSockAddr* pAddr, int iMode);       // 0x4899d0
    void SetServerHost(const char* pcHost);                                 // 0x4889d0

    CVarArray<void*> m_cUnk338;             // +0x338
    int              m_iState;              // +0x34c connect result (10 = pending)
    CSockAddr        m_cPeer;               // +0x350
    BYTE             m_abUnrecovered0[0xdc];// +0x8b8
    SOCKET           m_hSocket;             // +0x994
    BYTE             m_abUnrecovered1[0xd4];// +0x998
    DWORD            m_dwTimeout;           // +0xa6c tick count
    DWORD            m_dwUnka70;            // +0xa70
    BYTE             m_abUnrecovered2[8];   // +0xa74
    int              m_iGameServer;         // +0xa7c
    BYTE             m_abUnrecovered3[0x18];// +0xa80
    bool             m_bConnecting;         // +0xa98
    BYTE             m_abUnrecovered4[7];   // +0xa99
    class CSquadMgr* m_pSquadMgr;           // +0xaa0
    BYTE             m_abUnrecovered7[0x424];// +0xaa4
    CMutex           m_cMutexEc8;           // +0xec8
    BYTE             m_abUnrecovered5[0x60];// +0xecc
    CVarArray<void*> m_cUnkf2c;             // +0xf2c
    void*            m_pUnkf40;             // +0xf40
    CMutex           m_cMutexF44;           // +0xf44
    CMutex           m_cMutexF48;           // +0xf48
    BYTE             m_abUnrecovered6[8];   // +0xf4c
};

#endif
