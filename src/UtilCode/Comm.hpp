// Winsock wrapper at the root of the network classes (UtilCode). CClientComm
// derives from it through the AoAIncludeCode comm base.
#ifndef COMM_HPP
#define COMM_HPP

#include <windows.h>

class CCompress;
class CSockAddr;

#define CIPHER_KEY_SIZE 256  // every value of a byte once, in some order

// 256-byte key schedule loaded from "scrty.bin" (UtilCode, near the
// compressor).
class CCipher {
 public:
  CCipher(const BYTE* pbKey) { Init(pbKey); }
  void Init(const BYTE* pbKey);  // 0x56D250
  // pbKey: the key to use instead of m_abState, or NULL
  void Encrypt(BYTE* pbData, unsigned int uLen, const BYTE* pbKey);  // 0x56D400
  void Decrypt(BYTE* pbData, unsigned int uLen, const BYTE* pbKey);  // 0x56D4F0
  // with the built-in key g_abCipherKey
  void Encrypt(BYTE* pbData, unsigned int uLen);  // 0x56D5D0
  void Decrypt(BYTE* pbData, unsigned int uLen);  // 0x56D5F0

  BYTE m_abState[CIPHER_KEY_SIZE];
};

extern BYTE g_abCipherKey[CIPHER_KEY_SIZE];  // 0x5E1548

// VTABLE: AOA_2_8_0 0x59FA64
class CComm {
 public:
  CComm();
  virtual bool UnusedQuery(
      int iUnused);  // slot 0, returns false; nothing calls it
  virtual ~CComm();

  void CloseSocket(SOCKET s);
  // Nothing calls the next four, so they are not in the exe.
  int PeekData(SOCKET s);
  int Listen(SOCKET s, int iBacklog);
  SOCKET Accept(SOCKET s, sockaddr_in* psFrom);
  unsigned short GetLocalPort(SOCKET s);
  SOCKET OpenUdpSocket(unsigned short usPort, bool bBlocking);
  void DumpPacket(CSockAddr* pcPacket);
  void SendPacket(SOCKET s, CSockAddr* pcPacket, bool bKeepBody);
  bool RecvPacket(SOCKET s, CSockAddr* pcPacket);

// the same members, in another order
#if AOA_VERSION >= AOA_2_9_2
  char m_acLocalHost[17];       // +0x004 "127.0.0.1"
  bool m_bUnused;               // +0x015
  BYTE m_abPadding[0x102];      // +0x016
  unsigned long m_ulLocalAddr;  // +0x118
  CCompress* m_pcCompress;      // +0x11C
  CCipher* m_pcCipher;          // +0x120
  BYTE* m_pbUnusedByte;         // +0x124 1-byte allocation
  bool m_bStarted;              // +0x128 WSAStartup succeeded
  BYTE m_abSavedBody[0x203];    // +0x129 SendPacket keeps the body here
  unsigned int m_uSavedSize;    // +0x32C
#else
  CCompress* m_pcCompress;      // +0x004
  CCipher* m_pcCipher;          // +0x008
  BYTE* m_pbUnusedByte;         // +0x00C 1-byte allocation
  bool m_bStarted;              // +0x010 WSAStartup succeeded
  BYTE m_abSavedBody[0x203];    // +0x011 SendPacket keeps the body here
  unsigned int m_uSavedSize;    // +0x214
  char m_acLocalHost[17];       // +0x218 "127.0.0.1"
  bool m_bUnused;               // +0x229
  BYTE m_abPadding[0x102];      // +0x22A
  unsigned long m_ulLocalAddr;  // +0x32C
#endif
  unsigned int m_uLastRecvSize;  // +0x330
  unsigned int m_uLastSentSize;  // +0x334
};

#if AOA_VERSION >= AOA_2_9_2
// Sends all of it, in as many calls as it takes.
bool SendAll(SOCKET s, const char* pcData, int iLen);
#endif

#endif
