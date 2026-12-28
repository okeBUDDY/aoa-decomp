// Original file name unknown (UtilCode): CSockAddr and CComm. The linker took
// both at once from the library, in front of CMutex, so they were one file.
// clang-format off: tools/check.py reads the row whole
// FLAGS: /ML /W3 /GX /O2 /Ob2 /DWIN32 /DNDEBUG /D_WINDOWS /D_MBCS /DAOA_NO_ASSERT
// clang-format on
#include "Comm.hpp"
#include <stdio.h>
#include <string.h>
#include "Compress.hpp"
#include "LogFile.hpp"
#include "SockAddr.hpp"

// WaitForData puts milliseconds where select takes microseconds
#define MS_PER_SECOND 1000
// what an Ethernet packet can hold; no socket buffer gets less
#define MIN_SOCKET_ROOM 1460
#define CIPHER_KEY_SIZE 256  // read from scrty.bin

#define DUMP_LINE_LEN 100
#define DUMP_LINE_BYTES 20
#if AOA_VERSION >= AOA_2_9_2
#define DUMP_HEAD "from[%s] type[%d] size[%d] body:"  // of a packet
#else
#define DUMP_HEAD "from[%s] type[%d] size[%ld] body:"
#endif

// FUNCTION: AOA_2_8_0 0x56BB70
CSockAddr::CSockAddr() {
  m_iAddrLen = sizeof(sockaddr_in);
  m_cAddr.sin_family = AF_INET;
  m_cAddr.sin_addr.s_addr = htonl(INADDR_ANY);
  m_uSize = 0u;
  memset(m_adwTime, 0, sizeof(m_adwTime));
  memset(m_auSentCount, 0, sizeof(m_auSentCount));
  memset(m_auRecvCount, 0, sizeof(m_auRecvCount));
  memset(m_auSentBytes, 0, sizeof(m_auSentBytes));
  memset(m_auRecvBytes, 0, sizeof(m_auRecvBytes));
  memset(m_abData, 0, sizeof(m_abData));
  m_bNoSend = false;
}

#if AOA_VERSION >= AOA_2_9_2

#define RATE_MS_PER_SECOND 1000.0f

// FUNCTION: AOA_2_9_2 0x529790
// ?GetRate@CSockAddr@@QAEMH@Z
float CSockAddr::GetRate(int iKind) {
  if (iKind >= TRAFFIC_KINDS) return 0.0f;
  unsigned int* puSamples;
  switch (iKind) {
    case TRAFFIC_RECV_PACKETS:
      puSamples = m_auRecvCount;
      break;
    case TRAFFIC_SENT_PACKETS:
      puSamples = m_auSentCount;
      break;
    case TRAFFIC_RECV_BYTES:
      puSamples = m_auRecvBytes;
      break;
    case TRAFFIC_SENT_BYTES:
      puSamples = m_auSentBytes;
      break;
    default:
      return 0.0f;
  }
  float fSum = 0.0f;
  int iCount = 0;
  while (m_adwTime[iCount] != 0u) iCount++;
  iCount--;
  int iUsed = iCount;
  for (int i = iCount; i > 1; i--) {
    float fTime = (float)(m_adwTime[i - 1] - m_adwTime[i]);
    if (fTime != 0.0f)
      fSum += (float)puSamples[i] / fTime;
    else
      iUsed--;
  }
  float fRate = 0.0f;
  if (iUsed >= 0) fRate = fSum / iUsed * RATE_MS_PER_SECOND;
  return fRate;
}
#endif

// FUNCTION: AOA_2_8_0 0x56BBF0
void CSockAddr::NewSample(DWORD dwTime) {
  for (int i = SOCKADDR_SAMPLES - 1; i > 0; i--) {
    m_adwTime[i] = m_adwTime[i - 1];
    m_auSentCount[i] = m_auSentCount[i - 1];
    m_auRecvCount[i] = m_auRecvCount[i - 1];
    m_auSentBytes[i] = m_auSentBytes[i - 1];
    m_auRecvBytes[i] = m_auRecvBytes[i - 1];
  }
  m_adwTime[0] = dwTime;
  m_auSentCount[0] = 0u;
  m_auRecvCount[0] = 0u;
  m_auSentBytes[0] = 0u;
  m_auRecvBytes[0] = 0u;
}

// FUNCTION: AOA_2_8_0 0x56BC50
void CSockAddr::AddRecv(unsigned int uBytes) {
  m_auRecvCount[0]++;
  m_auRecvBytes[0] += uBytes;
}

// FUNCTION: AOA_2_8_0 0x56BC80
void CSockAddr::AddSent(unsigned int uBytes) {
  m_auSentCount[0]++;
  m_auSentBytes[0] += uBytes;
}

// FUNCTION: AOA_2_8_0 0x56BCB0
void CSockAddr::Set(unsigned long ulAddr, unsigned short usPort) {
  m_cAddr.sin_addr.s_addr = ulAddr;
  if (usPort != 0u) m_cAddr.sin_port = htons(usPort);
}

// Starts Winsock and reads the key for the packets from scrty.bin. Without the
// file nothing can be sent.
// FUNCTION: AOA_2_8_0 0x56BCE0
CComm::CComm() {
  WSADATA cWsaData;
  BYTE abKey[CIPHER_KEY_SIZE];

  m_bStarted = false;
  m_ulLocalAddr = 0u;
  m_acLocalHost[0] = '\0';
  m_bUnused = false;
  m_pcCompress = NULL;
  m_pcCipher = NULL;
  m_pbUnusedByte = NULL;

  int iResult = WSAStartup(MAKEWORD(1, 1), &cWsaData);
  if (iResult != 0) return;

  m_pcCompress = new CCompress;
  m_pbUnusedByte = new BYTE;
  m_pcCipher = new CCipher(NULL);

  FILE* pFile = fopen("scrty.bin", "rb");
  if (pFile == NULL) return;
  fread(abKey, sizeof(abKey), 1u, pFile);
  fclose(pFile);
  m_pcCipher->Init(abKey);
  memset(abKey, 0, sizeof(abKey));

  sprintf(m_acLocalHost, "127.0.0.1");
  m_ulLocalAddr = INADDR_LOOPBACK;  // INADDR_LOOPBACK
  m_bStarted = true;
}

// FUNCTION: AOA_2_8_0 0x56BEB0
CComm::~CComm() {
  WSACleanup();
  if (m_pcCompress != NULL) delete m_pcCompress;
  if (m_pbUnusedByte != NULL) delete m_pbUnusedByte;
  if (m_pcCipher != NULL) delete m_pcCipher;
}

// Writes a packet to the log in hex.
// FUNCTION: AOA_2_8_0 0x56BF00
void CComm::DumpPacket(CSockAddr* pcPacket) {
  char szLine[DUMP_LINE_LEN] = {0, 0};
  unsigned int uSize = pcPacket->m_uSize;
  BYTE byType = pcPacket->m_cTrailer.m_byType;
  char* pszFrom = inet_ntoa(pcPacket->m_cAddr.sin_addr);
  sprintf(szLine, DUMP_HEAD, pszFrom, byType, uSize);
  if (pcPacket->m_uSize == 0u) {
    sprintf(szLine + strlen(szLine), "NULL");
    g_cLog.Printf(szLine);
    return;
  }
  for (WORD i = 1u; i < pcPacket->m_uSize; i++) {
    if (i >= PACKET_MAX_DATA) break;
    sprintf(szLine + strlen(szLine), ":%X", pcPacket->m_abData[i - 1u]);
    if (i % DUMP_LINE_BYTES == 0) {
      g_cLog.Printf(szLine);
      szLine[0] = '\0';
    }
  }
  if (szLine[0]) g_cLog.Printf(szLine);
}

// Adds the trailer, packs, encrypts and sends. This spoils the packet, so
// bKeepBody puts back what was in it, for sending it again.
// FUNCTION: AOA_2_8_0 0x56C030
void CComm::SendPacket(SOCKET s, CSockAddr* pcPacket, bool bKeepBody) {
  if (!m_bStarted || pcPacket == NULL || pcPacket->m_bNoSend) return;

  unsigned int uSize = pcPacket->m_uSize;
  if (uSize >= PACKET_MAX_DATA) {
    g_cLog.Printf(
        "PANIC CComm::SendPacket attempted to send a packet of length [%d]",
        uSize);
    DumpPacket(pcPacket);
    return;
  }

  if (bKeepBody) {
    m_uSavedSize = uSize;
    memcpy(m_abSavedBody, pcPacket->m_abData, uSize);
  }

  pcPacket->m_cTrailer.m_wCrc =
      CalcCrc16(pcPacket->m_abData, pcPacket->m_uSize, 0u);
  *(SPacketTrailer*)&pcPacket->m_abData[pcPacket->m_uSize] =
      pcPacket->m_cTrailer;
  pcPacket->m_uSize += sizeof(SPacketTrailer);
  m_pcCompress->CompressInPlace(pcPacket->m_abData, &pcPacket->m_uSize, false,
                                false, true);
  m_pcCipher->Encrypt(pcPacket->m_abData, pcPacket->m_uSize, 0);
  m_uLastSentSize = pcPacket->m_uSize;
  sendto(s, (const char*)pcPacket->m_abData, pcPacket->m_uSize, 0,
         (sockaddr*)&pcPacket->m_cAddr, sizeof(sockaddr_in));

  if (bKeepBody) {
    pcPacket->m_uSize = m_uSavedSize;
    memcpy(pcPacket->m_abData, m_abSavedBody, m_uSavedSize);
  }
}

// FUNCTION: AOA_2_8_0 0x56C170
bool CComm::RecvPacket(SOCKET s, CSockAddr* pcPacket) {
  if (!m_bStarted) return false;

  pcPacket->m_uSize =
      recvfrom(s, (char*)pcPacket->m_abData, PACKET_MAX_DATA, 0,
               (sockaddr*)&pcPacket->m_cAddr, &pcPacket->m_iAddrLen);
  if (pcPacket->m_uSize == SOCKET_ERROR) return false;

  m_uLastRecvSize = pcPacket->m_uSize;
  m_pcCipher->Decrypt(pcPacket->m_abData, pcPacket->m_uSize, 0);
  m_pcCompress->Decompress(pcPacket->m_abData, &pcPacket->m_uSize,
                           PACKET_MAX_DATA);
  pcPacket->m_uSize -= sizeof(SPacketTrailer);
  pcPacket->m_cTrailer =
      *(SPacketTrailer*)&pcPacket->m_abData[pcPacket->m_uSize];
  if (CalcCrc16(pcPacket->m_abData, pcPacket->m_uSize, 0u) !=
      pcPacket->m_cTrailer.m_wCrc)
    return false;
  return true;
}

// FUNCTION: AOA_2_8_0 0x56C220
void CComm::CloseSocket(SOCKET s) {
  if (m_bStarted) closesocket(s);
}

// Nothing calls the next eight and the linker dropped them from 2.8.0 on; build
// 2.7.1 has them at 0x60DFC0 to 0x60E1F5. Four of them don't use the object
// and may have been members too, but with four names more in the class
// COCStoreDlg::OnStorePods of 2.9.2 doesn't match.

void WINAPI SetRoom(SOCKET s, int iBytes, int iOption);

void WINAPI SetSendRoom(SOCKET s, int iBytes) { SetRoom(s, iBytes, SO_SNDBUF); }

void WINAPI SetRecvRoom(SOCKET s, int iBytes) { SetRoom(s, iBytes, SO_RCVBUF); }

// Asks for a buffer of that size, and for half of it as long as that fails.
void WINAPI SetRoom(SOCKET s, int iBytes, int iOption) {
  int iGot = 0;
  while (iBytes > MIN_SOCKET_ROOM) {
    int iResult = setsockopt(s, SOL_SOCKET, iOption, (const char*)&iBytes,
                             sizeof(iBytes));
    if (iResult != SOCKET_ERROR) {
      int iLen = sizeof(iGot);
      getsockopt(s, SOL_SOCKET, iOption, (char*)&iGot, &iLen);
      return;
    }
    int iError = WSAGetLastError();
    if (iError == WSAENOPROTOOPT || iError == WSAEINVAL) return;
    iBytes /= 2;
  }
}

// The size of the packet that waits, 0 for none.
int CComm::PeekData(SOCKET s) {
  if (!m_bStarted) return 0;
  int iSize = recvfrom(s, NULL, PACKET_MAX_DATA, MSG_PEEK, NULL, NULL);
  if (iSize < 0) return 0;
  return iSize;
}

int CComm::Listen(SOCKET s, int iBacklog) { return listen(s, iBacklog); }

SOCKET CComm::Accept(SOCKET s, sockaddr_in* psFrom) {
  sockaddr_in cFrom;
  int iLen = sizeof(cFrom);
  SOCKET sNew = accept(s, (sockaddr*)&cFrom, &iLen);
  if (psFrom != NULL) *psFrom = cFrom;
  return sNew;
}

// The port that the socket was bound to, 0 if there is none.
unsigned short CComm::GetLocalPort(SOCKET s) {
  sockaddr_in cAddr;
  int iLen = sizeof(cAddr);
  memset(&cAddr, 0, sizeof(cAddr));
  if (getsockname(s, (sockaddr*)&cAddr, &iLen) != 0) return 0u;
  return ntohs(cAddr.sin_port);
}

// Waits for data for that many seconds, or for ever with 0.
int WINAPI WaitForData(SOCKET s, int iSeconds) {
  fd_set cRead;
  cRead.fd_count = 1u;
  cRead.fd_array[0] = s;
  if (iSeconds != 0) {
    timeval cTime;
    cTime.tv_sec = 0;
    cTime.tv_usec = iSeconds * MS_PER_SECOND;
    return select(s + 1u, &cRead, NULL, NULL, &cTime);
  }
  return select(s + 1u, &cRead, NULL, NULL, NULL);
}

// FUNCTION: AOA_2_8_0 0x56C240
SOCKET CComm::OpenUdpSocket(unsigned short usPort, bool bBlocking) {
  if (!m_bStarted) return INVALID_SOCKET;

  SOCKET s = socket(AF_INET, SOCK_DGRAM, 0);
  sockaddr_in cAddr;
  cAddr.sin_family = AF_INET;
  cAddr.sin_addr.s_addr = htonl(INADDR_ANY);
  cAddr.sin_port = htons(usPort);
  if (bind(s, (sockaddr*)&cAddr, sizeof(cAddr)) == SOCKET_ERROR) return 0u;

  if (!bBlocking) {
    unsigned long ulNonBlocking = 1u;
    if (ioctlsocket(s, FIONBIO, &ulNonBlocking) != 0) return 0u;
  }
  return s;
}

// FUNCTION: AOA_2_8_0 0x56C2E0
bool CComm::UnusedQuery(int iUnused) { return false; }

#if AOA_VERSION >= AOA_2_9_2
// FUNCTION: AOA_2_9_2 0x529FF0
bool SendAll(SOCKET s, const char* pcData, int iLen) {
  if (pcData == NULL) return false;
  if (iLen <= 0) return true;
  while (iLen != 0) {
    int iSent = send(s, pcData, iLen, 0);
    if (iSent < 0) return false;
    iLen -= iSent;
    pcData += iSent;
  }
  return true;
}
#endif

// SYNTHETIC: AOA_2_8_0 0x56BE50
// ??_GCComm@@UAEPAXI@Z
