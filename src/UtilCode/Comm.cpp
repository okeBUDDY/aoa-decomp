// Original file name unknown (UtilCode, linked just after CSockAddr).
// FLAGS: /ML /W3 /GX /O2 /Ob2 /DWIN32 /DNDEBUG /D_WINDOWS /D_MBCS /DAOA_NO_ASSERT
#include <stdio.h>
#include <string.h>
#include "Comm.hpp"
#include "Compress.hpp"
#include "SockAddr.hpp"
#include "LogFile.hpp"

// FUNCTION: 0x56beb0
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

// FUNCTION: 0x56bce0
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

// FUNCTION: 0x56bf00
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

// FUNCTION: 0x56c030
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

// FUNCTION: 0x56c170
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

// FUNCTION: 0x56c220
void CComm::CloseSocket(SOCKET s)
{
    if (m_bStarted)
        closesocket(s);
}

// FUNCTION: 0x56c240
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

// FUNCTION: 0x56c2e0
bool CComm::Unknown0(int iArg)
{
    return false;
}

// FUNCTION: 0x56be50 ??_GCComm@@UAEPAXI@Z
