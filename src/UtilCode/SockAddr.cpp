// Original file name unknown (UtilCode, linked just before the CComm code).
// FLAGS: /ML /W3 /GX /O2 /Ob2 /DWIN32 /DNDEBUG /D_WINDOWS /D_MBCS /DAOA_NO_ASSERT
#include "SockAddr.hpp"

// FUNCTION: 0x56bb70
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

// FUNCTION: 0x56bbf0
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

// FUNCTION: 0x56bc50
void CSockAddr::AddRecv(unsigned int uBytes)
{
    m_auRecvCount[0]++;
    m_auRecvBytes[0] += uBytes;
}

// FUNCTION: 0x56bc80
void CSockAddr::AddSent(unsigned int uBytes)
{
    m_auSentCount[0]++;
    m_auSentBytes[0] += uBytes;
}

// FUNCTION: 0x56bcb0
void CSockAddr::Set(unsigned long ulAddr, unsigned short usPort)
{
    m_cAddr.sin_addr.s_addr = ulAddr;
    if (usPort != 0)
        m_cAddr.sin_port = htons(usPort);
}
