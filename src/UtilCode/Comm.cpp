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

#define SHUTDOWN_SEND 1  // SD_SEND of winsock2.h

// GUESS: the next six are not in the exe, the linker dropped them. Known from:
// the exe imports listen, accept, getsockname, select and WSAGetLastError, in
// the order in which functions between CloseSocket and OpenUdpSocket named
// them, and by the order of its import table two more of WSOCK32.dll around
// WSAGetLastError. Made up: which two, and the rest.
bool EndSend(SOCKET s) { return shutdown(s, SHUTDOWN_SEND) != SOCKET_ERROR; }

int SetSendRoom(SOCKET s, int iBytes) {
  if (setsockopt(s, SOL_SOCKET, SO_SNDBUF, (const char*)&iBytes,
                 sizeof(iBytes)) == SOCKET_ERROR)
    return WSAGetLastError();
  return 0;
}

bool CComm::Listen(SOCKET s, int iBacklog) {
  return listen(s, iBacklog) != SOCKET_ERROR;
}

SOCKET CComm::Accept(SOCKET s, CSockAddr* pcFrom) {
  return accept(s, (sockaddr*)&pcFrom->m_cAddr, &pcFrom->m_iAddrLen);
}

bool CComm::GetLocalAddr(SOCKET s, CSockAddr* pcAddr) {
  return getsockname(s, (sockaddr*)&pcAddr->m_cAddr, &pcAddr->m_iAddrLen) !=
         SOCKET_ERROR;
}

bool CComm::HasData(SOCKET s) {
  fd_set cRead;
  timeval cNoWait = {0, 0};

  FD_ZERO(&cRead);
  FD_SET(s, &cRead);
  return select(0, &cRead, NULL, NULL, &cNoWait) > 0;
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
