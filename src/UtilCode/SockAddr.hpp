// A peer address plus a ring of per-interval traffic samples (UtilCode).
// The class and member names are placeholders. CClientComm copies the whole
// object (0x568 bytes) when it connects to a station.
#ifndef SOCKADDR_HPP
#define SOCKADDR_HPP

#include <windows.h>

#define SOCKADDR_SAMPLES 10

class CSockAddr
{
public:
    CSockAddr();
    void NewSample(DWORD dwTime);
    void AddRecv(unsigned int uBytes);
    void AddSent(unsigned int uBytes);
    void Set(unsigned long ulAddr, unsigned short usPort);

    sockaddr_in  m_cAddr;                           // +0x000
    int          m_iAddrLen;                        // +0x010 sizeof(sockaddr_in)
    DWORD        m_adwBuf[128];                     // +0x014
    BYTE         m_abUnrecovered[0x280];            // +0x214
    DWORD        m_dwUnk494;                        // +0x494
    DWORD        m_dwUnk498;                        // +0x498
    unsigned int m_auSentCount[SOCKADDR_SAMPLES];   // +0x49c
    unsigned int m_auSentBytes[SOCKADDR_SAMPLES];   // +0x4c4
    unsigned int m_auRecvCount[SOCKADDR_SAMPLES];   // +0x4ec
    unsigned int m_auRecvBytes[SOCKADDR_SAMPLES];   // +0x514
    DWORD        m_adwTime[SOCKADDR_SAMPLES];       // +0x53c
    bool         m_bUnk564;                         // +0x564
};

#endif
