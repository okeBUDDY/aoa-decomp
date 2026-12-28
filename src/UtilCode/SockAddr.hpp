// A peer address plus a ring of per-interval traffic samples (UtilCode).
// CClientComm copies the whole object (0x568 bytes) when it connects to a
// station.
#ifndef SOCKADDR_HPP
#define SOCKADDR_HPP

#include <windows.h>

#define SOCKADDR_SAMPLES 10
#define PACKET_MAX_DATA 0x200

#if AOA_VERSION >= AOA_2_9_2
// what CSockAddr::GetRate works out
#define TRAFFIC_RECV_PACKETS 0
#define TRAFFIC_SENT_PACKETS 1
#define TRAFFIC_RECV_BYTES 2
#define TRAFFIC_SENT_BYTES 3
#define TRAFFIC_KINDS 4
#endif

// Three bytes appended to every packet body before it is compressed.
#pragma pack(push, 1)
struct SPacketTrailer {
  BYTE m_byType;  // +0x0
  WORD m_wCrc;    // +0x1 CRC-16 of the body
};
#pragma pack(pop)

class CSockAddr {
 public:
  CSockAddr();
#if AOA_VERSION >= AOA_2_9_2
  // per second, over all samples; iKind: TRAFFIC_*
  float GetRate(int iKind);
#endif
  void NewSample(DWORD dwTime);
  void AddRecv(unsigned int uBytes);
  void AddSent(unsigned int uBytes);
  void Set(unsigned long ulAddr, unsigned short usPort);
  unsigned short GetPort() { return ntohs(m_cAddr.sin_port); }
  DWORD GetAddr() { return m_cAddr.sin_addr.s_addr; }
  void SetSize(unsigned int uSize) { m_uSize = uSize; }
  void SetType(BYTE byType) { m_cTrailer.m_byType = byType; }
  char* GetHost() { return inet_ntoa(m_cAddr.sin_addr); }

  sockaddr_in m_cAddr;                           // +0x000
  int m_iAddrLen;                                // +0x010 sizeof(sockaddr_in)
  BYTE m_abData[PACKET_MAX_DATA];                // +0x014 packet body
  BYTE m_abPadding[0x280];                       // +0x214
  unsigned int m_uSize;                          // +0x494 body length
  SPacketTrailer m_cTrailer;                     // +0x498
  unsigned int m_auSentCount[SOCKADDR_SAMPLES];  // +0x49C
  unsigned int m_auSentBytes[SOCKADDR_SAMPLES];  // +0x4C4
  unsigned int m_auRecvCount[SOCKADDR_SAMPLES];  // +0x4EC
  unsigned int m_auRecvBytes[SOCKADDR_SAMPLES];  // +0x514
  DWORD m_adwTime[SOCKADDR_SAMPLES];             // +0x53C
  bool m_bNoSend;                                // +0x564 SendPacket skips it
};

#endif
