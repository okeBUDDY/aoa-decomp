// Winsock wrapper at the root of the network classes (UtilCode). CClientComm
// derives from it through the AoAIncludeCode comm base. Class and member names
// are placeholders.
#ifndef COMM_HPP
#define COMM_HPP

#include <windows.h>

class CCompress;
class CSockAddr;

// 256-byte key schedule loaded from "scrty.bin" (UtilCode, near the compressor).
class CCipher
{
public:
    CCipher(const BYTE* pbKey) { Init(pbKey); }
    void Init(const BYTE* pbKey);           // 0x56d250
    // pbKey: the key to use instead of m_abState, or NULL
    void Encrypt(BYTE* pbData, unsigned int uLen, const BYTE* pbKey);   // 0x56d400
    void Decrypt(BYTE* pbData, unsigned int uLen, const BYTE* pbKey);   // 0x56d4f0
    // with the built-in key g_abCipherKey
    void Encrypt(BYTE* pbData, unsigned int uLen);   // 0x56d5d0
    void Decrypt(BYTE* pbData, unsigned int uLen);   // 0x56d5f0

    BYTE m_abState[256];
};

extern BYTE g_abCipherKey[256];             // 0x5e1548

// VTABLE: AOA_2_8_0 0x59fa64
class CComm
{
public:
    CComm();
    virtual bool Unknown0(int iArg);        // slot 0, base returns false
    virtual ~CComm();

    void   CloseSocket(SOCKET s);
    // The TCP side. Nothing calls it, so it is not in the exe (placeholder names).
    bool Listen(SOCKET s, int iBacklog);
    SOCKET Accept(SOCKET s, CSockAddr* pcFrom);
    bool GetLocalAddr(SOCKET s, CSockAddr* pcAddr);
    bool HasData(SOCKET s);
    SOCKET OpenUdpSocket(unsigned short usPort, bool bBlocking);
    void   DumpPacket(CSockAddr* pcPacket);
    void   SendPacket(SOCKET s, CSockAddr* pcPacket, bool bKeepBody);
    bool   RecvPacket(SOCKET s, CSockAddr* pcPacket);

    CCompress*    m_pCompress;              // +0x004
    CCipher*      m_pCipher;                // +0x008
    BYTE*         m_pbUnk0c;                // +0x00c 1-byte allocation
    bool          m_bStarted;               // +0x010 WSAStartup succeeded
    BYTE          m_abSavedBody[0x203];     // +0x011 SendPacket keeps the body here
    unsigned int  m_uSavedSize;             // +0x214
    char          m_acLocalHost[17];        // +0x218 "127.0.0.1"
    bool          m_bUnk229;                // +0x229
    BYTE          m_abUnrecovered1[0x102];  // +0x22a
    unsigned long m_ulLocalAddr;            // +0x32c
    unsigned int  m_uLastRecvSize;          // +0x330
    unsigned int  m_uLastSentSize;          // +0x334
};

#endif
