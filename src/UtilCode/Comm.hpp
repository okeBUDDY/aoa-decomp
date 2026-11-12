// Winsock wrapper at the root of the network classes (UtilCode). CClientComm
// derives from it through the AoAIncludeCode comm base. Class and member names
// are placeholders.
#ifndef COMM_HPP
#define COMM_HPP

#include <windows.h>

class CCompress;

// 256-byte key schedule loaded from "scrty.bin" (UtilCode, near the compressor).
class CCipher
{
public:
    CCipher(const BYTE* pbKey) { Init(pbKey); }
    void Init(const BYTE* pbKey);           // 0x56d250

    BYTE m_abState[256];
};

class CComm
{
public:
    CComm();
    virtual ~CComm();

    void   CloseSocket(SOCKET s);
    SOCKET OpenUdpSocket(unsigned short usPort, bool bBlocking);

    CCompress*    m_pCompress;              // +0x004
    CCipher*      m_pCipher;                // +0x008
    BYTE*         m_pbUnk0c;                // +0x00c 1-byte allocation
    bool          m_bStarted;               // +0x010 WSAStartup succeeded
    BYTE          m_abUnrecovered0[0x207];  // +0x011
    char          m_acLocalHost[17];        // +0x218 "127.0.0.1"
    bool          m_bUnk229;                // +0x229
    BYTE          m_abUnrecovered1[0x102];  // +0x22a
    unsigned long m_ulLocalAddr;            // +0x32c
    BYTE          m_abUnrecovered2[8];      // +0x330
};

#endif
