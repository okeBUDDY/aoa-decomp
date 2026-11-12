// Original file name unknown (UtilCode, linked just after CSockAddr).
// FLAGS: /ML /W3 /GX /O2 /Ob2 /DWIN32 /DNDEBUG /D_WINDOWS /D_MBCS /DAOA_NO_ASSERT
#include <stdio.h>
#include <string.h>
#include "Comm.hpp"
#include "Compress.hpp"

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

// FUNCTION: 0x56be50 ??_GCComm@@UAEPAXI@Z
