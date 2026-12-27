// Original file name unknown (UtilCode): CSockAddr and CComm. The linker took both at
// once from the library, in front of CMutex, so they were one file.
// FLAGS: /ML /W3 /GX /O2 /Ob2 /DWIN32 /DNDEBUG /D_WINDOWS /D_MBCS /DAOA_NO_ASSERT
#include <stdio.h>
#include <string.h>
#include "Comm.hpp"
#include "Compress.hpp"
#include "SockAddr.hpp"
#include "LogFile.hpp"

// FUNCTION: AOA_2_8_0 0x56bb70
CSockAddr::CSockAddr()
{
    m_iAddrLen = sizeof(sockaddr_in);
    m_cAddr.sin_family = AF_INET;
    m_cAddr.sin_addr.s_addr = htonl(INADDR_ANY);
    m_uSize = 0;
    memset(m_adwTime, 0, sizeof(m_adwTime));
    memset(m_auSentCount, 0, sizeof(m_auSentCount));
    memset(m_auRecvCount, 0, sizeof(m_auRecvCount));
    memset(m_auSentBytes, 0, sizeof(m_auSentBytes));
    memset(m_auRecvBytes, 0, sizeof(m_auRecvBytes));
    memset(m_abData, 0, sizeof(m_abData));
    m_bNoSend = false;
}

// FUNCTION: AOA_2_8_0 0x56bbf0
void CSockAddr::NewSample(DWORD dwTime)
{
    for (int i = SOCKADDR_SAMPLES - 1; i > 0; i--)
    {
        m_adwTime[i] = m_adwTime[i - 1];
        m_auSentCount[i] = m_auSentCount[i - 1];
        m_auRecvCount[i] = m_auRecvCount[i - 1];
        m_auSentBytes[i] = m_auSentBytes[i - 1];
        m_auRecvBytes[i] = m_auRecvBytes[i - 1];
    }
    m_adwTime[0] = dwTime;
    m_auSentCount[0] = 0;
    m_auRecvCount[0] = 0;
    m_auSentBytes[0] = 0;
    m_auRecvBytes[0] = 0;
}

// FUNCTION: AOA_2_8_0 0x56bc50
void CSockAddr::AddRecv(unsigned int uBytes)
{
    m_auRecvCount[0]++;
    m_auRecvBytes[0] += uBytes;
}

// FUNCTION: AOA_2_8_0 0x56bc80
void CSockAddr::AddSent(unsigned int uBytes)
{
    m_auSentCount[0]++;
    m_auSentBytes[0] += uBytes;
}

// FUNCTION: AOA_2_8_0 0x56bcb0
void CSockAddr::Set(unsigned long ulAddr, unsigned short usPort)
{
    m_cAddr.sin_addr.s_addr = ulAddr;
    if (usPort != 0)
        m_cAddr.sin_port = htons(usPort);
}

// FUNCTION: AOA_2_8_0 0x56bce0
CComm::CComm()
{
    WSADATA cWsaData;
    BYTE    abKey[256];

    m_bStarted = false;
    m_ulLocalAddr = 0;
    m_acLocalHost[0] = '\0';
    m_bUnk229 = false;
    m_pCompress = NULL;
    m_pCipher = NULL;
    m_pbUnk0c = NULL;

    int iResult = WSAStartup(MAKEWORD(1, 1), &cWsaData);
    if (iResult != 0)
        return;

    m_pCompress = new CCompress;
    m_pbUnk0c = new BYTE;
    m_pCipher = new CCipher(NULL);

    FILE* pFile = fopen("scrty.bin", "rb");
    if (pFile == NULL)
        return;
    fread(abKey, sizeof(abKey), 1, pFile);
    fclose(pFile);
    m_pCipher->Init(abKey);
    memset(abKey, 0, sizeof(abKey));

    sprintf(m_acLocalHost, "127.0.0.1");
    m_ulLocalAddr = 0x7f000001;     // INADDR_LOOPBACK
    m_bStarted = true;
}

// FUNCTION: AOA_2_8_0 0x56beb0
CComm::~CComm()
{
    WSACleanup();
    if (m_pCompress != NULL)
        delete m_pCompress;
    if (m_pbUnk0c != NULL)
        delete m_pbUnk0c;
    if (m_pCipher != NULL)
        delete m_pCipher;
}

// FUNCTION: AOA_2_8_0 0x56bf00
void CComm::DumpPacket(CSockAddr* pcPacket)
{
    char szLine[100] = {0, 0};
    unsigned int uSize = pcPacket->m_uSize;
    BYTE byType = pcPacket->m_cTrailer.m_byType;
    char* pszFrom = inet_ntoa(pcPacket->m_cAddr.sin_addr);
    sprintf(szLine, "from[%s] type[%d] size[%ld] body:", pszFrom, byType, uSize);
    if (pcPacket->m_uSize == 0)
    {
        sprintf(szLine + strlen(szLine), "NULL");
        g_cLog.Printf(szLine);
        return;
    }
    for (WORD i = 1; i < pcPacket->m_uSize; i++)
    {
        if (i >= PACKET_MAX_DATA)
            break;
        sprintf(szLine + strlen(szLine), ":%X", pcPacket->m_abData[i - 1]);
        if (i % 20 == 0)
        {
            g_cLog.Printf(szLine);
            szLine[0] = '\0';
        }
    }
    if (szLine[0])
        g_cLog.Printf(szLine);
}

// FUNCTION: AOA_2_8_0 0x56c030
void CComm::SendPacket(SOCKET s, CSockAddr* pcPacket, bool bKeepBody)
{
    if (!m_bStarted || pcPacket == NULL || pcPacket->m_bNoSend)
        return;

    unsigned int uSize = pcPacket->m_uSize;
    if (uSize >= PACKET_MAX_DATA)
    {
        g_cLog.Printf("PANIC CComm::SendPacket attempted to send a packet of length [%d]",
                      uSize);
        DumpPacket(pcPacket);
        return;
    }

    if (bKeepBody)
    {
        m_uSavedSize = uSize;
        memcpy(m_abSavedBody, pcPacket->m_abData, uSize);
    }

    pcPacket->m_cTrailer.m_wCrc = CalcCrc16(pcPacket->m_abData, pcPacket->m_uSize, 0);
    *(SPacketTrailer*)&pcPacket->m_abData[pcPacket->m_uSize] = pcPacket->m_cTrailer;
    pcPacket->m_uSize += sizeof(SPacketTrailer);
    m_pCompress->CompressInPlace(pcPacket->m_abData, &pcPacket->m_uSize, false, false, true);
    m_pCipher->Encrypt(pcPacket->m_abData, pcPacket->m_uSize, 0);
    m_uLastSentSize = pcPacket->m_uSize;
    sendto(s, (const char*)pcPacket->m_abData, pcPacket->m_uSize, 0,
           (sockaddr*)&pcPacket->m_cAddr, sizeof(sockaddr_in));

    if (bKeepBody)
    {
        pcPacket->m_uSize = m_uSavedSize;
        memcpy(pcPacket->m_abData, m_abSavedBody, m_uSavedSize);
    }
}

// FUNCTION: AOA_2_8_0 0x56c170
bool CComm::RecvPacket(SOCKET s, CSockAddr* pcPacket)
{
    if (!m_bStarted)
        return false;

    pcPacket->m_uSize = recvfrom(s, (char*)pcPacket->m_abData, PACKET_MAX_DATA, 0,
                                 (sockaddr*)&pcPacket->m_cAddr, &pcPacket->m_iAddrLen);
    if (pcPacket->m_uSize == SOCKET_ERROR)
        return false;

    m_uLastRecvSize = pcPacket->m_uSize;
    m_pCipher->Decrypt(pcPacket->m_abData, pcPacket->m_uSize, 0);
    m_pCompress->Decompress(pcPacket->m_abData, &pcPacket->m_uSize, PACKET_MAX_DATA);
    pcPacket->m_uSize -= sizeof(SPacketTrailer);
    pcPacket->m_cTrailer = *(SPacketTrailer*)&pcPacket->m_abData[pcPacket->m_uSize];
    if (CalcCrc16(pcPacket->m_abData, pcPacket->m_uSize, 0) != pcPacket->m_cTrailer.m_wCrc)
        return false;
    return true;
}

// FUNCTION: AOA_2_8_0 0x56c220
void CComm::CloseSocket(SOCKET s)
{
    if (m_bStarted)
        closesocket(s);
}

// The next four are guesses. The exe imports listen, accept, getsockname, select and
// WSAGetLastError in the order in which functions between CloseSocket and
// OpenUdpSocket named them; nothing calls these functions and the linker dropped them.
bool CComm::Listen(SOCKET s, int iBacklog)
{
    if (listen(s, iBacklog) == SOCKET_ERROR)
        return WSAGetLastError() == WSAEISCONN;
    return true;
}

SOCKET CComm::Accept(SOCKET s, CSockAddr* pcFrom)
{
    return accept(s, (sockaddr*)&pcFrom->m_cAddr, &pcFrom->m_iAddrLen);
}

bool CComm::GetLocalAddr(SOCKET s, CSockAddr* pcAddr)
{
    return getsockname(s, (sockaddr*)&pcAddr->m_cAddr, &pcAddr->m_iAddrLen) != SOCKET_ERROR;
}

bool CComm::HasData(SOCKET s)
{
    fd_set  cRead;
    timeval cNoWait = { 0, 0 };

    FD_ZERO(&cRead);
    FD_SET(s, &cRead);
    return select(0, &cRead, NULL, NULL, &cNoWait) > 0;
}

// FUNCTION: AOA_2_8_0 0x56c240
SOCKET CComm::OpenUdpSocket(unsigned short usPort, bool bBlocking)
{
    if (!m_bStarted)
        return INVALID_SOCKET;

    SOCKET s = socket(AF_INET, SOCK_DGRAM, 0);
    sockaddr_in cAddr;
    cAddr.sin_family = AF_INET;
    cAddr.sin_addr.s_addr = htonl(INADDR_ANY);
    cAddr.sin_port = htons(usPort);
    if (bind(s, (sockaddr*)&cAddr, sizeof(cAddr)) == SOCKET_ERROR)
        return 0;

    if (!bBlocking)
    {
        unsigned long ulNonBlocking = 1;
        if (ioctlsocket(s, FIONBIO, &ulNonBlocking) != 0)
            return 0;
    }
    return s;
}

// FUNCTION: AOA_2_8_0 0x56c2e0
bool CComm::Unknown0(int iArg)
{
    return false;
}

// SYNTHETIC: AOA_2_8_0 0x56be50
// ??_GCComm@@UAEPAXI@Z
