// FLAGS: /MD /W3 /GX /O2 /Ob2 /DWIN32 /DNDEBUG /D_WINDOWS /D_AFXDLL /D_MBCS
// /Ob2: only it merges the inlined ctor of s_cPosEvents and its atexit call into one static-init function (0x4379b0), and no other function here changes.
// AoA_Client_Comm.cpp: CClientComm, the client's connection to the servers.
#include "StdAfx.h"
#include <stddef.h>
#include <process.h>
#include <io.h>
#include "AoAClient.h"
#include "ClientComm.h"
#include "OCHdlr.hpp"
#include "AOAStationDlg.h"
#include "AoAGame.h"
#include "AoAScene.h"
#include "../AoAIncludeCode/AoA_Notify.hpp"
#include "../UtilCode/AoAAssert.hpp"
#include "../UtilCode/Timer.hpp"
#include "../UtilCode/Str.hpp"
#include "ChatListener.h"
#include "../AoAIncludeCode/PlayerLoginInfo.hpp"
#include "../AoAIncludeCode/AoA_Gunshot.hpp"
#include "../AoADBaseCode/GunSystemData.hpp"

extern CTimer* g_pTimer;                            // 0x5e350c
extern CStr g_cPassword;                            // 0x5e3880

// Layout checks.
typedef char CheckServerEntry[sizeof(SServerEntry) == 0x574 ? 1 : -1];
typedef char CheckGameServer[sizeof(SGameServer) == 0x80 ? 1 : -1];
typedef char CheckAoAComm[sizeof(CAoAComm) == 0xf54 ? 1 : -1];
typedef char CheckClientComm[sizeof(CClientComm) == 0x12c0 ? 1 : -1];

CClientComm* CClientComm::s_pThis;

// FUNCTION: 0x436160 ??1SArenaInfo@@QAE@XZ
SArenaInfo::~SArenaInfo()
{
}

// FUNCTION: 0x432af0
CClientComm::CClientComm()
{
    s_pThis = this;
    m_bUnk1131 = true;
    m_bToStation = true;
    m_bUnkfd4 = true;
    m_bUnk120c = true;
    m_dwUnkfc0 = 0;
    m_pUnk1124 = NULL;
    m_pUnk1120 = NULL;
    m_pServers = NULL;
    m_pStationLogin = NULL;
    m_pUnkf88 = NULL;
    m_pUnkf5c = NULL;
    m_pUnkf8c = NULL;
    m_pGameServers = NULL;
    m_dwUnk11c0 = 0;
    m_dwUnk11c8 = 1000;
    m_dwUnk11cc = 7000;
    m_pUnkfa4 = NULL;
    m_pcOCHdlr = NULL;
    m_acUnk11d4[0] = '\0';
    m_bUnk120d = false;
    m_bUnk120e = false;
    m_usStationPort = 0;
    m_dwUnkfcc = 0;
    m_dwUnkfd0 = 0;
}

#define SAFE_DELETE(p) { if ((p) != NULL) { delete (p); (p) = NULL; } }

// FUNCTION: 0x432c30 ??_GCClientComm@@UAEPAXI@Z

// The station request queue's inline destructor differs: the original copies
// the head into a second register before deleting it (near-miss).
// FUNCTION: 0x432c50
CClientComm::~CClientComm()
{
    s_pThis = NULL;
    m_bUnk120c = false;
    while (m_pUnkfa4 != NULL)
    {
        SClientCommRec* pNext = m_pUnkfa4->m_pNext;
        delete m_pUnkfa4;
        m_pUnkfa4 = pNext;
    }
    SAFE_DELETE(m_pServers);
    SAFE_DELETE(m_pcPeerAddr);
    SAFE_DELETE(m_pStationLogin);
    SAFE_DELETE(m_pUnkf88);
    SAFE_DELETE(m_pUnkf5c);
    SAFE_DELETE(m_pUnkf8c);
    SAFE_DELETE(m_pUnk1124);
    SAFE_DELETE(m_pUnk1120);
    SAFE_DELETE(m_pGameServers);
    SAFE_DELETE(m_pcOCHdlr);
}

// Thread that sends 0x488070 every four seconds while the comm is running.
// FUNCTION: 0x432e70
void __cdecl CClientComm::PingThread(void* pArg)
{
    CClientComm* pThis = s_pThis;
    if (pThis == NULL)
    {
        _endthread();
        return;
    }

    bool* pbRunning = &pThis->m_bUnk120d;
    *pbRunning = true;
    g_cLog.Printf("what is 6x7?");
    while (s_pThis != NULL && pThis->m_bUnk120c)
    {
        Sleep(10);
        if (g_pTimer == NULL)
            break;
        if (s_pThis == NULL)
        {
            _endthread();
            return;
        }
        if (g_pTimer->m_dwNow > pThis->m_dwLastPing + 4000)
        {
            pThis->Unknown488070(0, 1);
            pThis->m_dwLastPing = g_pTimer->m_dwNow;
        }
    }
    if (s_pThis != NULL)
        *pbRunning = false;
    _endthread();
}

// FUNCTION: 0x4333d0
void CClientComm::RequestTreatiesTo(const char* pcName)
{
    Send(pcName, NULL, 8, NULL);
}

// FUNCTION: 0x4333f0
void CClientComm::RequestTreatiesFrom(const char* pcName)
{
    Send(pcName, NULL, 9, NULL);
}

// FUNCTION: 0x433410
void CClientComm::RequestTreatiesWith(const char* pcName)
{
    Send(pcName, NULL, 10, NULL);
}

// FUNCTION: 0x433430
void CClientComm::SetSquad(DWORD dwSquad)
{
    char acBuf[16];
    if (dwSquad != 0)
    {
        sprintf(acBuf, "%d", dwSquad);
        Send(acBuf, NULL, 12, NULL);
    }
}

// FUNCTION: 0x4338f0
void CClientComm::GetRecvProgress(DWORD* pdwTotal, DWORD* pdwDone, DWORD* pdwRate,
                                  DWORD* pdwA, DWORD* pdwB)
{
    DWORD dwSecs = (g_pTimer->Now() - m_dwRecvStart) / 1000;
    if (dwSecs != 0)
        *pdwRate = (g_pTimer->m_dwNow - m_dwRecvStart) / 1000 == 0 ? 0 : m_dwRecvDone / dwSecs;
    else
        *pdwRate = 0;

    *pdwTotal = m_dwRecvTotal;
    *pdwDone = m_dwRecvDone;
    if (*pdwDone > *pdwTotal)
        *pdwDone = *pdwTotal;
    *pdwA = m_dwUnkfc0;
    *pdwB = m_dwUnkfc4;
    if (*pdwB > *pdwA)
        *pdwB = *pdwA;
}

// FUNCTION: 0x4339a0
void CClientComm::GetUnkFcc(DWORD* pdwA, DWORD* pdwB)
{
    *pdwA = m_dwUnkfcc;
    *pdwB = m_dwUnkfd0;
}

// FUNCTION: 0x4339c0
char* CClientComm::GetUnk10ee()
{
    strcpy(m_acUnk10ee, m_acUnk10d6);
    for (unsigned int i = 0; i < strlen(m_acUnk10ee); i++)
    {
        if (m_acUnk10ee[i] == '$')
            m_acUnk10ee[i] = ' ';
    }
    return m_acUnk10ee;
}

// FUNCTION: 0x433a30
void CClientComm::SetRecvFileState(int iState)
{
    g_cLog.Printf("recv file state being set to [%d]", iState);
    m_iRecvFileState = iState;
}

// FUNCTION: 0x433a60
void CClientComm::SendCommand3(const SStationReqData* pcData)
{
    Send(NULL, NULL, 3, pcData);
}

// FUNCTION: 0x433a80
void CClientComm::SetUnkf64(const char* pcStr)
{
    strcpy(m_acUnkf64, pcStr);
}

// FUNCTION: 0x433ab0
void CClientComm::SetServerAddr(const char* pcHost, int iId)
{
    SServerEntry* pEntry = FindServer(iId);
    if (pEntry != NULL)
        pEntry->m_cAddr.m_cAddr.sin_addr.s_addr = inet_addr(pcHost);
}

// FUNCTION: 0x433af0
int CClientComm::SetLoginServer(const char* pcHost, unsigned short usPort)
{
    if (m_pServers != NULL)
        delete m_pServers;
    m_pServers = new SServerEntry;
    m_pServers->m_pNext = NULL;
    m_pServers->m_iId = 1;
    CSockAddr* pAddr = &m_pServers->m_cAddr;
    pAddr->Set(inet_addr(pcHost), usPort);
    return m_pServers->m_iId;
}

// FUNCTION: 0x433bd0
int CClientComm::ConnectToStation(SStationLogin* pLogin, int iId, char cMode)
{
    SServerEntry* pEntry;
    for (pEntry = m_pServers; pEntry != NULL; pEntry = pEntry->m_pNext)
    {
        if (pEntry->m_iId == iId)
            break;
    }

    SOCKET hSocket = OpenUdpSocket(0, false);
    CloseSocket(m_hSocket);
    m_hSocket = hSocket;
    if (pEntry == NULL)
        return 3;

    CGameNet* pNet = g_pGame->m_acSelf[0].m_pNet;
    pNet->m_cServer = pEntry->m_cAddr;
    g_cLog.Printf("CClientComm::ConnectToStation [%s]", inet_ntoa(pNet->m_cServer.m_cAddr.sin_addr));

    if (m_pStationLogin != NULL)
    {
        delete m_pStationLogin;
        m_pStationLogin = NULL;
    }
    m_pStationLogin = new SStationLogin;
    *m_pStationLogin = *pLogin;

    SetTimeout(6000);
    m_cMode = cMode;
    m_bConnecting = true;
    m_bToStation = true;
    m_iState = 10;
    m_iState = Connect(m_pStationLogin, &pNet->m_cServer, cMode);
    g_cLog.Printf("CClientComm::ConnectToStation reports[%d]", m_iState);
    return m_iState;
}

// FUNCTION: 0x433d00
int CClientComm::RequestGameserverConnect(int iServer)
{
    m_iGameServer = iServer;
    m_acUnk11d4[0] = '\0';
    CGameNet* pNet = g_pGame->m_acSelf[0].m_pNet;
    pNet->m_cServer.Set(inet_addr(m_pGameServers[iServer].m_acHost),
                        m_pGameServers[iServer].m_usPort);
    g_cLog.Printf("CClientComm::RequestGameserverConnect %d", iServer);
    m_bConnecting = true;
    m_bToStation = false;
    m_iGameServer = iServer;
    m_dwUnka70 = 0;
    m_dwTimeout = g_pTimer->m_dwNow + 10000;
    m_cMode = 0;
    Connect(m_pStationLogin, &g_pGame->m_acSelf[0].m_pNet->m_cServer, 0);
    return 10;
}

// FUNCTION: 0x433dc0
int CClientComm::GetState(char* pcA, char* pcB, char* pcC)
{
    if (pcA != NULL)
        *pcA = m_cUnkf61;
    if (pcB != NULL)
        *pcB = m_cUnkf62;
    if (pcC != NULL)
        *pcC = m_cUnkf62;
    return m_iState;
}

// FUNCTION: 0x433e00
void CClientComm::SendInfo(const char* pcText, unsigned int uLen, DWORD dwArg)
{
    if (g_pGame == NULL)
        return;
    CGameSelf* pcSelf = g_pGame->GetSelf();
    if (!pcSelf->IsChatEnabled())
    {
        g_cLog.Printf("WARNING ::SendReportLogData attempted but server not connected");
        return;
    }
    if (uLen > sizeof(SReportLogMsg))
    {
        g_cLog.Printf("WARNING ::SendReportLogData Out of Range uData[%d]", uLen);
        return;
    }
    memset(pcSelf->m_pNet->m_cServer.m_abData, 0, sizeof(SReportLogMsg));
    SReportLogMsg* pcMsg = (SReportLogMsg*)pcSelf->m_pNet->m_cServer.m_abData;
    pcMsg->m_dwArg = dwArg;
    pcMsg->m_wLen = (WORD)uLen;
    memcpy(pcMsg->m_acText, pcText, uLen);
    CSockAddr* pcPacket = &pcSelf->m_pNet->m_cServer;
    pcPacket->m_uSize = uLen + 6;
    pcPacket->m_cTrailer.m_byType = PACKET_REPORT_LOG;
    SendToPeer(pcPacket, 0);
}

// FUNCTION: 0x434d20
bool CClientComm::IsPlayerKnown(DWORD dwId, DWORD* pdwId)
{
    if (m_pSquadMgr == NULL)
    {
        g_cLog.Printf("WARNING CClientComm::IsPlayerKnown m_pcNotify null");
        return false;
    }
    SNotifyKey cKey;
    bool bKnown = m_pSquadMgr->FindPlayer(&cKey, dwId);
    if (pdwId != NULL)
        *pdwId = !bKnown ? 0 : cKey.GetId();
    return bKnown;
}

// FUNCTION: 0x434de0
BYTE CClientComm::GetWhoSentServer(CSockAddr* pcFrom)
{
    m_bySender = 0;
    m_pcSender = m_pcDefaultSender;
    if (m_pcPeerAddr != NULL &&
        pcFrom->m_cAddr.sin_addr.s_addr == m_pcPeerAddr->m_cAddr.sin_addr.s_addr &&
        pcFrom->GetPort() == m_pcPeerAddr->GetPort())
    {
        m_bySender = 0;
        return 0;
    }

    CGameNet* pcNet = g_pGame->GetSelf()->m_pNet;
    if (pcNet->m_cServer.m_cAddr.sin_addr.s_addr == pcFrom->m_cAddr.sin_addr.s_addr &&
        pcNet->m_cServer.GetPort() == pcFrom->GetPort())
    {
        if (g_pGame->GetSelf()->IsChatEnabled())
        {
            m_pcSender = g_pGame->GetSelf();
            return m_bySender;
        }
        g_pGame->GetSelf()->m_bLostServer = true;
        g_cLog.Printf("CAOAComm::GetWhoSentServer Back from the dead");
        g_pScene->Unknown454d50();
    }

    if (pcFrom->m_cTrailer.m_byType < 0x1e)
    {
        m_bySender = 0;
        return 0;
    }
    m_bySender = 0xff;
    return 0xff;
}

// FUNCTION: 0x433ed0
void CClientComm::Send(const char* pcName, const char* pcPassword, BYTE byType,
                       const SStationReqData* pcData)
{
    if (m_pcPeerAddr != NULL)
    {
        SStationRequest cReq;
        memset(&cReq, 0, sizeof(cReq));
        if (pcName != NULL)
            strcpy(cReq.m_acName, pcName);
        if (pcPassword != NULL)
            strcpy(cReq.m_acPassword, pcPassword);
        cReq.m_byType = byType;
        cReq.m_dwPlayerId = g_pGame->GetSelf()->m_pPlayer->m_dwId;
        if (pcData != NULL)
            cReq.m_cData = *pcData;
        cReq.m_byType = byType;
        cReq.m_byPlayerUnk97 = g_pGame->GetSelf()->m_pPlayer->m_byUnk97;
        if (pcName != NULL)
            strcpy(cReq.m_acName, pcName);
        if (pcPassword != NULL)
            strcpy(cReq.m_acPassword, pcPassword);
        cReq.m_dwState = 1;
        cReq.m_hSocket = socket(AF_INET, SOCK_STREAM, 0);
        WSAAsyncSelect(cReq.m_hSocket, g_hMainWnd, WM_STATION_SOCKET,
                       FD_READ | FD_CONNECT | FD_CLOSE);

        sockaddr_in cAddr;
        cAddr.sin_family = AF_INET;
        cAddr.sin_port = htons(m_usStationPort);
        cAddr.sin_addr = m_pcPeerAddr->m_cAddr.sin_addr;
        connect(cReq.m_hSocket, (sockaddr*)&cAddr, sizeof(cAddr));
        m_cStationReqs.Add(&cReq);
    }
}

// FUNCTION: 0x4352a0
void CClientComm::ReceiveYouDie()
{
    // The message body is one byte: the index of the own ship that gets the kill.
    g_cLog.Printf("ordered to croak; [%d] gets credit", m_cPeer.m_abData[0]);
    CGameSelf* pcSelf = g_pGame->GetSelf();
    if (pcSelf->m_pcSystems == NULL)
    {
        g_cLog.Printf("PANIC -- CClientComm::ReceiveYouDie GetSceneObject NULL");
        return;
    }
    if (m_cPeer.m_abData[0] != 0)
        pcSelf->SetAttacker(g_pGame->m_acSelf[m_cPeer.m_abData[0]].m_dwNetId);
    else
        pcSelf->SetAttacker(0);
    CShipSystem* pcShields = pcSelf->m_pcSystems->Get(4);
    CShipSystem* pcHull = pcSelf->m_pcSystems->Get(0x15);
    if (pcHull == NULL)
    {
        g_cLog.Printf("PANIC -- CClientComm::ReceiveYouDie No internal hull");
        return;
    }
    if (pcShields == NULL)
    {
        g_cLog.Printf("PANIC -- CClientComm::ReceiveYouDie No shields");
        return;
    }
    pcShields->m_fLevel = 0.01f;
    pcHull->m_fLevel = 0.01f;
}

// FUNCTION: 0x435380 ??_GSServerEntry@@QAEPAXI@Z

// The base's inline virtuals; the kept copies come from this obj's vtable
// (emitted by the constructor above).
// FUNCTION: 0x435280 ?Unknown10@CAoAComm@@UAEHHH@Z
// FUNCTION: 0x435290 ?Unknown16@CAoAComm@@UAE_NH@Z

// FUNCTION: 0x436a60
void CClientComm::ReceiveMotdCount()
{
    m_pcMsgQueue->m_dwTotal = *(DWORD*)m_cPeer.m_abData;
}

// FUNCTION: 0x436a70
void CClientComm::ReceiveMotdMessage()
{
    CStr cText(((SMotdMessage*)m_cPeer.m_abData)->m_acText);
    m_pcMsgQueue->SetMessageHasArrived(cText);
}

// FUNCTION: 0x436b00
void CClientComm::ReceiveEnterPrivMode()
{
    m_cPeer.m_abData[0x40] = 0;     // end the 0x40-character name
    g_pGame->ProcessEnterPrivMode((SEnterPrivMode*)m_cPeer.m_abData);
}

// FUNCTION: 0x436d20
void CClientComm::ReceiveSquadMgrActive()
{
    g_cAOAStationDlg.SetSquadMgrActive(m_cPeer.m_abData[0] != 0);
}

// FUNCTION: 0x436d40
void CClientComm::ReceiveShipListMsg()
{
    g_pGame->m_pShips->Fn49a690(m_cPeer.m_abData);
}

// FUNCTION: 0x438420
void CClientComm::ReceiveSquad()
{
    SetSquad(*(DWORD*)m_cPeer.m_abData);
}

// FUNCTION: 0x4389f0
void CClientComm::SendRequest5()
{
    Send(NULL, NULL, 5, NULL);
}

// FUNCTION: 0x436b20
void CClientComm::ReceiveUnk436b20()
{
    char* pcMsg = (char*)m_cPeer.m_abData;
    _unlink("notify_state.dat");
    _unlink("execchk.bin");
    g_pScene->Fn455230(pcMsg, pcMsg + 0x40, pcMsg + 0x80);
}

// FUNCTION: 0x435c10
void CClientComm::ReceiveNameList()
{
    char** ppcNames = new char*[NAME_LIST_MAX];
    for (int i = 0; i < NAME_LIST_MAX; i++)
        ppcNames[i] = new char[NAME_LIST_LEN];
    SNameList* pMsg = (SNameList*)m_cPeer.m_abData;
    for (i = 0; i < pMsg->m_byCount; i++)
        strcpy(ppcNames[i], pMsg->m_aacNames[i]);
    m_pUnkf8c->SetNames(ppcNames, pMsg->m_byCount);
    for (i = 0; i < NAME_LIST_MAX; i++)
        delete ppcNames[i];
    delete ppcNames;
}

// FUNCTION: 0x436f10
void CClientComm::ReceivePlayerInfo()
{
    SStationLogin* pLogin = &((SLoginPlayerMsg*)m_cPeer.m_abData)->m_sLogin;
    g_pGame->m_acSelf[0].m_bPlayerInfoSet = false;
    g_pGame->m_acSelf[0].SetPlayerInfo((CGamePlayer*)pLogin);
    g_pGame->m_acSelf[0].m_bPlayerInfoSet = true;
    strcpy(g_pGame->m_pPrefs->m_acLastLogin, pLogin->m_acName);
    g_pGame->FreeResources();
    if (m_pStationLogin != NULL)
    {
        delete m_pStationLogin;
        m_pStationLogin = NULL;
    }
    m_pStationLogin = new SStationLogin;
    *m_pStationLogin = *pLogin;
    g_cLoginInfo.m_cName.Set(pLogin->m_acName);
}

// FUNCTION: 0x436dd0
void CClientComm::ReceiveShipFlag()
{
    SShipFlagMsg* pMsg = (SShipFlagMsg*)m_cPeer.m_abData;
    CGameShip* pcShip = g_pGame->FindShipByNetId(pMsg->m_dwNetId);
    if (pcShip != &g_pGame->m_acSelf[0])
        pcShip->Fn49f1a0(pMsg->m_byFlag != 0);
}

// FUNCTION: 0x435740
void CClientComm::ReceiveDisableObject()
{
    SDisableObject* pMsg = (SDisableObject*)m_cPeer.m_abData;
    if (pMsg->m_usId > DISABLE_OBJECT_MAX_ID)
    {
        g_cLog.Printf("WARNING ::ReceiveDisableObject Object too high [%d]", pMsg->m_usId);
        return;
    }
    CGameShip* pcObj = g_pGame->GetShip(pMsg->m_usId);
    if (pcObj == NULL)
    {
        g_cLog.Printf("PANIC -- CClientComm::ReceiveDisableObject O null [%d]", pMsg->m_usId);
        return;
    }
    if (!pcObj->m_bUnk223)
    {
        g_cLog.Printf("WARNING ::ReceiveDisableObject Dormant non-active [%d]", pMsg->m_usId);
        return;
    }
    if (pMsg->m_lMillis < 0)
        pcObj->m_iUnk1c0 = -1;
    else
        pcObj->m_iUnk1c0 = pMsg->m_lMillis;

    CStr cText;
    switch (pcObj->m_iUnk1c0)
    {
    case -1:
        cText.Format("%s enabled", pcObj->m_szName);
        break;
    case 0:
        cText.Format("%s disabled", pcObj->m_szName);
        break;
    default:
        cText.Format("%s disabled for %d seconds", pcObj->m_szName, pcObj->m_iUnk1c0 / 1000);
        break;
    }
    ShowSceneMessage(cText.m_pcStr);
}

// FUNCTION: 0x4353c0
void CClientComm::ReceiveWYSIWIGDamage()
{
    SWysiwygDamage* pMsg = (SWysiwygDamage*)m_cPeer.m_abData;
    CGameSelf* pcShooter = &g_pcWorld->m_acSelf[pMsg->m_byShooter];
    CHitLog* pcLog = g_pcWorld->m_pcHitTakenLog;
    for (DWORD i = 0; i < pcLog->m_dwCount; i++)
    {
        if (pcLog->m_acGuns[i] == (char)pMsg->m_byGun &&
            g_pcWorld->FindSelfByNetId(pcLog->m_adwNetIds[i]) == pcShooter)
            return;
    }
    for (DWORD j = 0; j < pMsg->m_byHits; j++)
    {
        if (g_pSound->IsAudible(6, &g_pcWorld->GetSelf()->m_sState, &pcShooter->m_sState))
            g_pSound->Play(6, 0, 1);
        g_pcGunshots->ShakeShip(g_pcWorld->GetSelf());
        if (pcShooter->m_pcSystems != NULL)
        {
            CShipSystem* pcSys = pcShooter->m_pcSystems->FindById(pMsg->m_byGun);
            if (pcSys != NULL)
            {
                if (pcSys->IsGunSystem())
                {
                    CGunShipSystem* pcGun = (CGunShipSystem*)pcSys;
                    g_pcGunshots->DoHit(pcShooter, g_pcWorld->GetSelf(), pcGun->m_usDamage, pcGun->GetDamageScale());
                }
                else
                    g_cLog.Printf("WARNING CClientComm::ReceiveWYSIWIGDamage Sys not gun [%d]", pMsg->m_byGun);
            }
            else
                g_cLog.Printf("WARNING CClientComm::ReceiveWYSIWIGDamage Sys null [%d]", pMsg->m_byGun);
        }
        else
            g_cLog.Printf("WARNING CClientComm::ReceiveWYSIWIGDamage S null");
    }
}

// FUNCTION: 0x435ce0
void CClientComm::ReceiveTargetWindow()
{
    STargetWindow* pMsg = (STargetWindow*)m_cPeer.m_abData;
    if (pMsg->m_cWindow != -1)
        g_pGame->m_pcArena->m_cWindow = pMsg->m_cWindow;
    char cWindow = g_pGame->m_pcArena->m_cWindow + pMsg->m_cStep;
    if (cWindow < 0)
        cWindow = g_pGame->m_pcArena->m_ucEntries - 1;
    else if (cWindow >= (char)g_pGame->m_pcArena->m_ucEntries)
        cWindow = 0;
    if (pMsg->m_cStep != 0)
        g_pGame->m_pcArena->StepWindow(pMsg->m_cStep > 0);
    g_pGame->m_pcArena->SetWindowTarget(cWindow, pMsg->m_dwTargetId);
    CGameSelf* pcOwner = g_pcWorld->FindSelfByNetId(pMsg->m_dwOwnerId);
    if (pcOwner != NULL)
    {
        char acText[128];
        sprintf(acText, "%s's target now in window %d", pcOwner->m_szName, cWindow + 1);
        ShowSceneMessage(acText);
    }
    if (pMsg->m_cMode != -1)
    {
        CGameShip* pcShip = g_pGame->FindShipByNetId(pMsg->m_dwTargetId);
        if (pcShip != NULL)
            pcShip->SetWindowMode(pMsg->m_cMode);
    }
}

// FUNCTION: 0x4358f0
// near-miss: logic matches; the original spills the self count byte in the
// FindSelfByNetId loop (ebx holds 0 for the CStr), VC6 here keeps it in edx.
void CClientComm::ReceiveObjectToTeam()
{
    g_pGame->ObjectToTeam((SObjectTeam*)m_cPeer.m_abData);
    if (g_pcWorld->GetSelf()->m_dwNetId == ((SObjectTeam*)m_cPeer.m_abData)->m_dwObjectId)
    {
        // the team's owner (wingleader) arrives in the request's third word
        g_pcWorld->GetSelf()->m_pTeam->m_pcOwner = g_pcWorld->FindSelfByNetId(((SObjectTeam*)m_cPeer.m_abData)->m_dwUnk08);
        CStr cText;
        cText.Format("You have joined team %s", g_pcWorld->GetSelf()->m_pTeam->m_szName);
        cText.AppendFormat("Wingleader: %s", g_pcWorld->GetSelf()->m_pTeam->m_pcOwner->m_szName);
        ShowSceneMessage(cText.Str());
    }
}

// FUNCTION: 0x435a40
// near-miss: logic matches; the original keeps this in esi and g_pGame in edi,
// VC6 swaps them here (permuter found nothing better).
void CClientComm::ReceiveEmitSound()
{
    SEmitSound* pMsg = (SEmitSound*)m_cPeer.m_abData;
    CGameShip* pcObj = g_pGame->FindShipByNetId(pMsg->m_dwNetId);
    if (pcObj == g_pcWorld->GetSelf())
        return;
    if (pcObj == NULL)
        pcObj = g_pcWorld->GetSelf();
    else if (!pcObj->m_bUnk223)
    {
        g_cLog.Printf("WARNING CClientCommReceiveEmitSound trying to emit from non-active [0x%08X][%s]",
                      pMsg->m_dwNetId, pcObj->m_szName);
        return;
    }
    if (pMsg->m_usSound > EMIT_SOUND_MAX)
    {
        g_cLog.Printf("WARNING CClientCommReceiveEmitSound trying to play invalid sound [%d]", pMsg->m_usSound);
        return;
    }
    if (g_pSound->IsAudible(10, &g_pcWorld->GetSelf()->m_sState, &pcObj->m_sState))
        g_pSound->Play(pMsg->m_usSound, 0, 1);
}

// FUNCTION: 0x436fd0
void CClientComm::ReceiveUnk436fd0()
{
    strcpy(m_acUnk11d4, (char*)m_cPeer.m_abData);
    Unknown489d10(0, 2);
    g_pScene->Fn450db0();
    m_bUnk11f9 = true;
}

// FUNCTION: 0x436c40
void CClientComm::ReceiveSquadList()
{
    SSquadList* pMsg = (SSquadList*)m_cPeer.m_abData;
    CGameSelf* pcSelf = g_pGame->FindSelfById(pMsg->m_dwPlayerId);
    if (pcSelf != NULL)
    {
        pcSelf->SetSquadList(pMsg->m_adwSquads, pMsg->m_iCount);
        if (pcSelf == &g_pGame->m_acSelf[0])
            g_pGame->GetListenerList()->OnOwnSquadList();
    }
    else
    {
        g_cLog.Printf("WARNING CClientComm::ReceiveSquadList non-existant player [0x%08x]",
                      pMsg->m_dwPlayerId);
    }
}

// FUNCTION: 0x436cb0
void CClientComm::ReceiveSquadMessage()
{
    SSquadMessage* pMsg = (SSquadMessage*)m_cPeer.m_abData;
    g_pGame->GetListenerList()->AddMessage(pMsg);
    if (pMsg->m_bShowNow)
    {
        m_bUnk120e = true;
        g_cAOAStationDlg.StationMessageBox(pMsg->m_acText);
    }
    if (pMsg->m_bNotify && !m_bUnk120e)
    {
        m_bUnk120e = true;
        g_cAOAStationDlg.StationMessageBox("New squad messages, please select \"Squads\" to view them");
    }
}

// FUNCTION: 0x436d60
void CClientComm::ReceiveChangePassword()
{
    SChangePasswordReply* pMsg = (SChangePasswordReply*)m_cPeer.m_abData;
    m_bPasswordChanged = pMsg->m_bOk != 0;
    if (pMsg->m_bOk)
    {
        g_cPassword.Set(pMsg->m_acPassword);
        g_pScene->OnConnected();
    }
    for (unsigned int i = 0; i < m_cChatListeners.m_uCount; i++)
        m_cChatListeners.m_pacList[i]->OnPasswordChanged();
}

// FUNCTION: 0x438930 ?SwitchHandle@CClientComm@@QAEXPBD@Z
void CClientComm::SwitchHandle(const char* pcHandle)
{
    if (m_pcPeerAddr == NULL)
    {
        g_cLog.Printf("CClientComm::SendSwitchToAlias station packet NULL");
        return;
    }
    if (pcHandle == NULL)
    {
        g_cLog.Printf("CClientComm::SendSwitchToAlias null szAlias");
        return;
    }
    SSwitchToAlias* pMsg = (SSwitchToAlias*)m_pcPeerAddr->m_abData;
    memset(pMsg, 0, sizeof(SSwitchToAlias));
    strcpy(pMsg->m_acHandle, pcHandle);
    pMsg->m_dwRecord = g_pGame->m_acSelf[0].m_pPlayer->m_dwUnk2e;
    m_pcPeerAddr->m_uSize = sizeof(SSwitchToAlias);
    m_pcPeerAddr->m_cTrailer.m_byType = PACKET_SWITCH_TO_ALIAS;
    SendToPeer2(m_pcPeerAddr, 0, 1);
}

// STreaty's implicit dtor (two CStr dtors), emitted here for the treaty lists
// FUNCTION: 0x436320 ??1STreaty@@QAE@XZ

// FUNCTION: 0x4361f0 ?ReceiveTreatiesTo@CClientComm@@QAEXPAUSTreatyRec@@I@Z
void CClientComm::ReceiveTreatiesTo(STreatyRec* pacRecs, unsigned int uCount)
{
    CVarArray<STreaty> cList;
    STreaty cTreaty;
    for (unsigned int i = 0; i < uCount; i++)
    {
        cTreaty.m_cOwnSquad = pacRecs[i].m_acOwnSquad;
        cTreaty.m_cOtherSquad = pacRecs[i].m_acOtherSquad;
        cTreaty.m_iKind = pacRecs[i].m_cKind;
        cList.Add(cTreaty);
    }
    g_pGame->GetListenerList()->SetTreatiesTo(&cList);
}

// FUNCTION: 0x436380 ?ReceiveTreatiesFrom@CClientComm@@QAEXPAUSTreatyRec@@I@Z
void CClientComm::ReceiveTreatiesFrom(STreatyRec* pacRecs, unsigned int uCount)
{
    CVarArray<STreaty> cList;
    STreaty cTreaty;
    for (unsigned int i = 0; i < uCount; i++)
    {
        cTreaty.m_cOwnSquad = pacRecs[i].m_acOwnSquad;
        cTreaty.m_cOtherSquad = pacRecs[i].m_acOtherSquad;
        cTreaty.m_iKind = pacRecs[i].m_cKind;
        cList.Add(cTreaty);
    }
    g_pGame->GetListenerList()->SetTreatiesFrom(&cList);
}

// FUNCTION: 0x4364b0 ?ReceiveTreatiesWith@CClientComm@@QAEXPAUSTreatyRec@@I@Z
void CClientComm::ReceiveTreatiesWith(STreatyRec* pacRecs, unsigned int uCount)
{
    CVarArray<STreaty> cList;
    STreaty cTreaty;
    for (unsigned int i = 0; i < uCount; i++)
    {
        cTreaty.m_cOwnSquad = pacRecs[i].m_acOwnSquad;
        cTreaty.m_cOtherSquad = pacRecs[i].m_acOtherSquad;
        cTreaty.m_iKind = pacRecs[i].m_cKind;
        cList.Add(cTreaty);
    }
    g_pGame->GetListenerList()->SetTreatiesWith(&cList);
}

// Scratch list of 16-byte position events that ReceivePositionUpdate 0x437a00
// fills (count, capacity, buffer).
struct SPosEvent
{
    DWORD m_adwData[4];
};

class CPosEventList
{
public:
    CPosEventList()
    {
        m_pacEvents = NULL;
        m_uCount = 0;
        m_uMax = 10;
        m_pacEvents = new SPosEvent[m_uMax];
    }
    ~CPosEventList()
    {
        delete [] m_pacEvents;
    }

    unsigned int m_uCount;      // +0x00
    unsigned int m_uMax;        // +0x04
    SPosEvent*   m_pacEvents;   // +0x08
};

// The static init (ctor inlined + atexit) and its atexit destructor.
// FUNCTION: 0x4379b0
// FUNCTION: 0x4379f0
static CPosEventList s_cPosEvents;   // 0x5e2e98

// Out-of-line copies of inline and template code that the linker kept
// from this obj (or from an earlier obj with the same code):
// FUNCTION: 0x439940 ??1?$CVarArray@USTreaty@@@@QAE@XZ

// Compiled from headers in this file:
// FUNCTION: 0x439e90 ?Add@?$CVarArray@USTreaty@@@@QAEIIPBUSTreaty@@@Z
// FUNCTION: 0x4cbbd0 ??0STreaty@@QAE@XZ
