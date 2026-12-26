// The user list of the flight view (original: D:\dv\aoa\src\AoAClientCode\
// UserListDx.cpp, 0x47d6e0-0x483414).
#include "StdAfx.h"
// Not used here: the number of declarations decides the order of reloads in 0x4849e0.
#include "../UtilCode/Random.hpp"      // unused
#define LINKLIST_DEFINE_FIND
#include "../UtilCode/LogFile.hpp"
#include "../UtilCode/DataStream.hpp"
#include "UserListDx.hpp"
#include "../GfxCode/WinMgr.hpp"
#include "AoAGfxChatWin.hpp"
#include "AoAGame.h"
#include "../AoAIncludeCode/AoA_DispMgr.hpp"
#include "../AoAIncludeCode/PlayerLoginInfo.hpp"
#include "../GfxCode/GameWndMgr.hpp"
#include "../AoAIncludeCode/aoa_sound.hpp"

void ShowSceneMessage(const char* pcText);      // 0x449cd0 (AoA_Scene.cpp)

// FUNCTION: 0x47d6e0 ??0SUserEntry@@QAE@XZ
SUserEntry::SUserEntry() : m_cChanged(true), m_cRects(true), m_cSegments(true)
{
    m_cTexts.SetSize(USERCOL_COUNT);
    m_cChanged.SetSize(USERCOL_COUNT);
    m_cChanged.Fill(1);
    m_cRects.SetSize(USERCOL_COUNT);
    m_cRects.Fill(0);
    m_cSegments.SetSize(USERCOL_COUNT);
    m_cSegments.Fill(0);
    m_iLine = -1;
    m_iSegment = -1;
}

// Near miss: the exe reads pPlayer again once, where the ways behind the comparison meet; ours does it on each of them.
// FUNCTION: 0x47d820 ?Update@SUserEntry@@QAE_NI@Z
bool SUserEntry::Update(unsigned int uColumn)
{
    if (!m_pcShip)
        return false;
    bool bChanged = false;
    CStr cText;
    CGamePlayer* pPlayer;
    if (m_pcShip->Unknown3())
        pPlayer = ((CGameSelf*)m_pcShip)->m_pPlayer;
    else
        pPlayer = NULL;
    for (unsigned int i = 0; i <= USERCOL_SCORE; i++)
    {
        const char* pcText;
        switch (i)
        {
        case USERCOL_NAME:
            pcText = m_pcShip->m_szName;
            break;
        case USERCOL_KILLS:
            if (pPlayer)
            {
                cText.Format("%d/%d", pPlayer->m_iKills, pPlayer->m_iDeaths);
                pcText = cText.m_pcStr;
            }
            else
                pcText = NULL;
            break;
        case USERCOL_SCORE:
            if (pPlayer)
            {
                cText.Format("%d", pPlayer->m_lScore);
                pcText = cText.m_pcStr;
            }
            else
                pcText = NULL;
            break;
        case USERCOL_DISPOSITION:
            cText = g_cDispMgr.m_cInfos[m_pcShip->GetWindowMode()].m_acKey;
            pcText = cText.m_pcStr;
            break;
        case USERCOL_TEAM:
            if (m_pcShip->m_pTeam)
            {
                pcText = m_pcShip->m_pTeam->m_szName;
                break;
            }
            cText = "---";
            pcText = cText.m_pcStr;
            break;
        case USERCOL_PING:
            cText.Format("%d", m_pcShip->GetPingTime());
            pcText = cText.m_pcStr;
            break;
        case USERCOL_FPS:
            cText.Format("%d", m_pcShip->GetFps());
            pcText = cText.m_pcStr;
            break;
        case USERCOL_SHIELDS:
            cText.Format("%d", m_pcShip->GetShields());
            pcText = cText.m_pcStr;
            break;
        case USERCOL_SQUAD:
            pcText = m_pcShip->m_cSquadName.Str();
            break;
        default:
            pcText = NULL;
            break;
        }
        if (pcText)
        {
            CStr& rcText = m_cTexts[i];
            if (strcmp(rcText.Str(), pcText) != 0)
            {
                rcText.Set(pcText);
                m_cChanged[i] = true;
                if (i == uColumn)
                    bChanged = true;
            }
        }
    }
    return bChanged;
}

// FUNCTION: 0x47da90 ??0CUserPanel@@QAE@XZ

// FUNCTION: 0x47dad0 ??0CUserListDx@@QAE@XZ
CUserListDx::CUserListDx() : CGfxWin(NULL)
{
    SetName("DxUserListWin");
    m_bDetails = false;
    m_pc3D = NULL;
    m_pcChatWin = NULL;
    m_uSourceSurfaceID = 0;
    m_sCorner.Set(16, 16);
    m_iBorder = 4;
    m_iMarginRight = 0;
    m_iMarginBottom = 0;
    m_cFrameParts.SetSimpleCopy(true);
    m_cBody.SetSimpleCopy(true);
    m_iTopLine = 0;
    m_uSortColumn = USERCOL_TEAM;
    m_iLineHeight = 10;
    m_iSliderEnd = 6;
    m_iSliderMiddle = 8;
    m_lBodyHeight = 0;
    m_iHeaderHeight = 0;
    m_iTrackTop = 17;
    m_iTrackBottom = 5;
    m_iTrackLength = 0;
    m_iSliderLength = 0;
    m_cBackground.Setup(true, true, false, 1);
    m_cPanelList.Setup(true, true, false, 1);
    m_cBackFrame.Setup(true, true, false, 0);
    m_iBackFrame = -1;
    m_sColumns.Set(128, 16);
    m_iColumnsLeft = m_iBorder + 3;
    m_iHoverSeg = -1;
    m_bShowFps = false;
    m_bShowShields = false;
}

// FUNCTION: 0x47de20 ??_GCUserListDx@@UAEPAXI@Z
// FUNCTION: 0x47de40 ??1CUserListDx@@UAE@XZ
CUserListDx::~CUserListDx()
{
}

// The members are read through a pointer of their own (the exe's operand order shows a second variable).
// FUNCTION: 0x47e040 ?Setup@CUserListDx@@QAEXXZ
void CUserListDx::Setup()
{
    CUserListDx* pcThis = this;
    pcThis->m_cBackground.Empty();
    pcThis->m_cPanelList.Empty();
    pcThis->m_iBackFrame = pcThis->m_cBackFrame.AddFrame(true);
    pcThis->m_cBackFrame.SetColor(pcThis->m_iBackFrame, 8, 0x94181b26);

    // the corners and sides of the frame, the same below it for the columns
    pcThis->m_cFrameParts.SetSize(11);
    int iBorder;
    unsigned int i;
    for (i = 0; i < 11; i++)
    {
        SUserFramePart* psPart = &pcThis->m_cFrameParts[i];
        switch (i)
        {
        case 0:
            psPart->m_sTex.SetPosSize(100, 19, pcThis->m_sCorner.m_iWidth, pcThis->m_sCorner.m_iHeight);
            break;
        case 1:
            psPart->m_sTex.SetPosSize(127 - m_sCorner.m_iWidth, 19, m_sCorner.m_iWidth, m_sCorner.m_iHeight);
            break;
        case 2:
        case 9:
            psPart->m_sTex.SetPosSize(127 - pcThis->m_sCorner.m_iWidth, 73 - pcThis->m_sCorner.m_iHeight, pcThis->m_sCorner.m_iWidth, pcThis->m_sCorner.m_iHeight);
            break;
        case 3:
        case 8:
            psPart->m_sTex.SetPosSize(100, 73 - pcThis->m_sCorner.m_iHeight, pcThis->m_sCorner.m_iWidth, pcThis->m_sCorner.m_iHeight);
            break;
        case 4:
            psPart->m_sTex.SetPosSize(100, 27, pcThis->m_iBorder, 38);
            break;
        case 6:
            psPart->m_sTex.SetPosSize(127 - pcThis->m_iBorder, 27, pcThis->m_iBorder, 38);
            break;
        case 5:
            psPart->m_sTex.SetPosSize(108, 19, 11, m_iBorder);
            break;
        case 7:
        case 10:
            iBorder = m_iBorder;
            psPart->m_sTex.SetPosSize(108, 73 - iBorder, 11, iBorder);
            break;
        }
        psPart->m_iVertex = pcThis->m_cBackground.Enable(true);
        pcThis->m_cBackground.SetTexRect(psPart->m_iVertex, 0, &psPart->m_sTex, USERLIST_TEX_SIZE, USERLIST_TEX_SIZE);
    }
    pcThis->m_cBackground.SetAllColors(SGfxColor(0xff, 0xff, 0xff));
    Attach(this);

    // the headers
    pcThis->m_cPanels.SetSize(USERPANEL_COUNT);
    int iX = pcThis->m_iBorder;
    int iTexY = 0;
    CUserPanel* pcPanel;
    for (i = 0; i <= USERCOL_SCORE; i++)
    {
        pcPanel = &pcThis->m_cPanels[i];
        pcPanel->SetName("HdrBtn");
        pcPanel->SetTag(USERTAG_HEADER | i);
        AddChild(pcPanel, false);
        switch (i)
        {
        case USERCOL_NAME:
            pcPanel->m_sTex.SetPosSize(0, iTexY, 87, 17);
            break;
        case USERCOL_SCORE:
            pcPanel->m_sTex.SetPosSize(0, 18, 44, 17);
            break;
        case USERCOL_DISPOSITION:
            pcPanel->m_sTex.SetPosSize(0, iTexY, 21, 17);
            break;
        case USERCOL_TEAM:
            pcPanel->m_sTex.SetPosSize(0, iTexY, 28, 17);
            break;
        case USERCOL_PING:
            pcPanel->m_sTex.SetPosSize(0, iTexY, 27, 17);
            break;
        case USERCOL_FPS:
            pcPanel->m_sTex.SetPosSize(0, iTexY, 20, 17);
            break;
        case USERCOL_SHIELDS:
            pcPanel->m_sTex.SetPosSize(0, iTexY, 27, 17);
            break;
        case USERCOL_SQUAD:
            pcPanel->m_sTex.SetPosSize(0, iTexY, 64, 17);
            break;
        case USERCOL_KILLS:
            pcPanel->m_sTex.SetPosSize(0, 144, 51, 17);
            break;
        }
        iTexY += 18;
        pcPanel->m_sQuad.m_iVertex = pcThis->m_cPanelList.Enable(true);
        pcThis->m_cPanelList.SetColor(pcPanel->m_sQuad.m_iVertex, 4, 0xffffffff);
        SRect& rsTex = pcPanel->m_sTex;
        pcThis->m_cPanelList.SetTexRect(pcPanel->m_sQuad.m_iVertex, 0, &rsTex, USERLIST_TEX_SIZE, USERLIST_TEX_SIZE);
        pcPanel->Attach(this);
        pcPanel->AddListener(this, NULL);
        pcPanel->MoveTo(iX, 0);
        pcPanel->SetSize(rsTex.GetWidth(), rsTex.GetHeight());
        pcPanel->Show(true);
        iX += rsTex.GetWidth();
        SUserColumn* psColumn = AddColumn(i);
        psColumn->m_iWidth = pcPanel->m_sWindow.GetWidth();
    }
    pcThis->m_iHeaderHeight = pcThis->m_cPanels[0].m_sWindow.GetHeight();
    int iWidth = iX + pcThis->m_iMarginRight + pcThis->m_iBorder;

    pcPanel = &pcThis->m_cPanels[USERPANEL_CLOSE];
    pcPanel->SetTag(USERTAG_CLOSE | USERPANEL_CLOSE);
    pcPanel->SetName("CLoseBtn");
    AddChild(pcPanel, false);
    pcPanel->BringToTop();
    {
        SRect& rsTex = pcPanel->m_sTex;
        rsTex.SetPosSize(0, 179, 19, 15);
        pcPanel->m_sQuad.m_iVertex = pcThis->m_cPanelList.Enable(true);
        pcThis->m_cPanelList.SetTexRect(pcPanel->m_sQuad.m_iVertex, 0, &rsTex, USERLIST_TEX_SIZE, USERLIST_TEX_SIZE);
        pcThis->m_cPanelList.SetColor(pcPanel->m_sQuad.m_iVertex, 4, 0xffffffff);
        pcPanel->Attach(this);
        pcPanel->AddListener(this, NULL);
        pcPanel->MoveTo(0, 18);
        pcPanel->SetSize(rsTex.GetWidth(), rsTex.GetHeight());
    }
    pcPanel->Show(true);
    pcPanel->m_bFadeOut = TRUE;
    pcPanel->m_sQuad.m_dwFadeStart = 0;
    pcPanel->m_bFading = true;

    pcPanel = &pcThis->m_cPanels[USERPANEL_SIZEBAR];
    pcPanel->SetTag(USERTAG_SIZEBAR | USERPANEL_SIZEBAR);
    AddChild(pcPanel, false);
    pcPanel->m_sTex.SetPosSize(0, 163, 23, 15);
    pcPanel->m_sQuad.m_iVertex = pcThis->m_cPanelList.Enable(true);
    pcThis->m_cPanelList.SetTexRect(pcPanel->m_sQuad.m_iVertex, 0, &SRect(106, 19, 119, 22), USERLIST_TEX_SIZE, USERLIST_TEX_SIZE);
    pcThis->m_cPanelList.SetColor(pcPanel->m_sQuad.m_iVertex, 4, 0xff7da0e7);
    pcPanel->SetDrag(false, true);
    pcPanel->Attach(this);
    pcPanel->AddListener(this, NULL);
    pcPanel->SetGrabCursor(true);
    pcPanel->MoveTo(0, 0);
    pcPanel->SetSize(100, 8);
    pcPanel->Show(true);

    pcPanel = &pcThis->m_cPanels[USERPANEL_SLIDER];
    pcPanel->SetTag(USERTAG_SLIDER | USERPANEL_SLIDER);
    pcPanel->SetName("VSlider");
    AddChild(pcPanel, false);
    pcPanel->SetDrag(false, true);
    pcPanel->m_sTex.SetPosSize(34, 163, 5, 20);
    pcPanel->m_sQuad.m_iVertex = pcThis->m_cPanelList.Enable(true);
    pcThis->m_cPanelList.Enable(true);
    pcThis->m_cPanelList.Enable(true);
    pcThis->m_cPanelList.SetColor(pcPanel->m_sQuad.m_iVertex, 12, 0xffffffff);
    pcPanel->Attach(this);
    pcPanel->AddListener(this, NULL);
    pcPanel->SetGrabCursor(true);
    pcThis->m_iSliderMiddle = pcPanel->m_sTex.GetHeight() - (pcThis->m_iSliderEnd << 1);
    pcPanel->MoveTo(0, 0);
    pcPanel->SetSize(pcPanel->m_sTex.GetWidth(), pcPanel->m_sTex.GetHeight());
    pcPanel->Show(true);

    pcPanel = &pcThis->m_cHoverCell;
    pcPanel->SetTag(USERTAG_CELL);
    AddChild(pcPanel, false);
    pcPanel->SetDrag(false, false);
    pcPanel->m_sTex.SetPosSize(0, 0, 10, 10);
    pcPanel->Attach(this);
    pcPanel->AddListener(this, NULL);
    pcPanel->SetCanFocus(false);
    pcPanel->MoveTo(0, 0);
    pcPanel->SetSize(pcPanel->m_sTex.GetWidth(), pcPanel->m_sTex.GetHeight());
    pcPanel->Show(false);

    // the buttons that show and hide the columns
    iX = 5;
    for (i = USERPANEL_FIRST_COLUMN; i <= USERPANEL_LAST_COLUMN; i++)
    {
        int iButton = 16;
        switch (i)
        {
        case 11:
            iButton = 16;
            break;
        case 12:
            iButton = 14;
            break;
        case 13:
            iButton = 12;
            break;
        case 14:
            iButton = 16;
            break;
        case 15:
            iButton = 14;
            break;
        case 16:
            iButton = 17;
            break;
        case 17:
            iButton = 17;
            break;
        case 18:
            iButton = 13;
            break;
        }
        pcPanel = &pcThis->m_cPanels.m_pacList[i];
        pcPanel->SetTag(USERTAG_COLUMN | i);
        AddChild(pcPanel, false);
        pcPanel->m_sQuad.m_iVertex = pcThis->m_cPanelList.Enable(true);
        SRect& rsTex = pcPanel->m_sTex;
        rsTex.SetPosSize(iX, 195, iButton, 13);
        pcThis->m_cPanelList.SetColor(pcPanel->m_sQuad.m_iVertex, 4, 0xffffffff);
        pcThis->m_cPanelList.SetTexRect(pcPanel->m_sQuad.m_iVertex, 0, &rsTex, USERLIST_TEX_SIZE, USERLIST_TEX_SIZE);
        iX += iButton;
        pcPanel->Attach(this);
        pcPanel->AddListener(this, NULL);
        pcPanel->SetSize(iButton, 13);
        pcPanel->m_bFadeOut = TRUE;
        pcPanel->m_sQuad.m_dwFadeStart = 0;
        pcPanel->m_bFading = true;
    }

    pcThis->m_cBars.SetSize(3);
    for (i = 0; i < pcThis->m_cBars.GetCount(); i++)
    {
        CGfxWin* pcBar = &pcThis->m_cBars.m_pacList[i];
        AddChild(pcBar, false);
        pcBar->SetDrag(false, false);
        pcBar->SetUnk5b(false, false);
        pcBar->SetCanFocus(false);
        pcBar->SetCanHover(true);
        pcBar->SetTag(USERTAG_HOVER | i);
        pcBar->Attach(this);
        pcBar->m_bHoverAlone = false;
        pcBar->Show(true);
    }

    int iHeight = pcThis->m_iMarginBottom + pcThis->m_iHeaderHeight + pcThis->m_iBorder;
    SetSize(iWidth, iHeight + pcThis->m_iLineHeight * 10);
    if (!pcThis->m_bDetails)
    {
        ShowColumn(USERCOL_SHIELDS, false);
        ShowColumn(USERCOL_FPS, false);
        pcThis->m_cPanels[USERPANEL_SLIDER + USERCOL_SHIELDS].Show(false);
        pcThis->m_cPanels[USERPANEL_SLIDER + USERCOL_FPS].Show(false);
    }
    SetMinSize(0, iHeight + pcThis->m_iLineHeight * 3);
    SetMaxSize(pcThis->m_sWindow.GetWidth(), USERLIST_TEX_SIZE / pcThis->m_iLineHeight * pcThis->m_iLineHeight + iHeight);
    SRect sLimits;
    sLimits.SetPosSize(0, pcThis->m_sMinSize.cy, 1, pcThis->m_sMaxSize.cy - pcThis->m_sMinSize.cy + pcThis->m_cPanels[USERPANEL_SIZEBAR].m_sWindow.GetHeight());
    pcThis->m_cPanels[USERPANEL_SIZEBAR].SetLimits(false, true, &sLimits);
    pcThis->m_cPanels[USERPANEL_SIZEBAR].Show(false);
}

// FUNCTION: 0x47ed10 ?Write@CUserListDx@@UAEXPAVCDataStream@@@Z
void CUserListDx::Write(CDataStream* pcStream)
{
    CGfxWin::Write(pcStream);
    pcStream->Write((uint32)0x10002);
    pcStream->Write((uint32)(USERCOL_COUNT - 1));
    for (unsigned int i = 1; i < USERCOL_COUNT; i++)
    {
        pcStream->Write((uint32)i);
        pcStream->Write((uint32)m_cPanels[i].m_bVisible);
    }
    pcStream->Write((uint32)m_sWindow.GetHeight());
}

// FUNCTION: 0x47efb0 ?Read@CUserListDx@@UAE_NPAVCDataStream@@_N@Z
bool CUserListDx::Read(CDataStream* pcStream, bool bSize)
{
    if (!CGfxWin::Read(pcStream, false))
        return false;
    uint32 uVersion;
    pcStream->Read(uVersion);
    if ((uVersion & 0xffff0000) != 0x10000)
    {
#line 0x22c "D:\\dv\\aoa\\src\\AoAClientCode\\UserListDx.cpp"
        AOA_ASSERT(false);
    }
    uint32 uCount;
    pcStream->Read(uCount);
    for (unsigned int i = 0; i < uCount; i++)
    {
        uint32 uColumn, uShown;
        pcStream->Read(uColumn);
        pcStream->Read(uShown);
        if (uColumn == USERCOL_FPS)
            m_bShowFps = uShown != 0;
        else if (uColumn == USERCOL_SHIELDS)
            m_bShowShields = uShown != 0;
        ShowColumn(uColumn, uShown != 0);
    }
    if ((uVersion & 0xffff) >= 2)
    {
        uint32 uHeight;
        pcStream->Read(uHeight);
        SetSize(m_sWindow.GetWidth(), uHeight);
    }
    return true;
}

// The cell that is lit up.
static CLinkIDNode<SUserEntry, unsigned int>* s_pcHoverNode = NULL;     // 0x5e3924
static unsigned int s_uHoverColumn = USERCOL_COUNT;                     // 0x5cd0cc

// FUNCTION: 0x47f2c0 ?OnMouse@CUserListDx@@UAEPAVCGfxWin@@PAVCGameWndMgr@@@Z
CGfxWin* CUserListDx::OnMouse(CGameWndMgr* pcMouse)
{
    CGfxWin* pcWin = CGfxWin::OnMouse(pcMouse);
    if (pcWin == this && pcMouse->IsHeld(MOUSE_HELD_DOUBLE) && pcMouse->m_sLeft.m_bPressed)
    {
        // opens a chat with the player, disposition or team
        CLinkIDNode<SUserEntry, unsigned int>* pcNode = NULL;
        unsigned int uColumn;
        if (GetCell(pcMouse->GetX(), pcMouse->GetY(), &pcNode, &uColumn, NULL) && m_pcChatWin && pcNode)
        {
            SUserEntry* psEntry = pcNode->m_pcItem;
            CPrivateChatWin* pcChat = NULL;
            if (uColumn == USERCOL_NAME)
            {
                pcChat = m_pcChatWin->OpenPrivate(psEntry->m_cTexts[USERCOL_NAME], true, NULL);
                pcChat->m_cTarget.AddUnk4c(psEntry->m_pcShip->m_dwNetId);
            }
            else if (uColumn == USERCOL_DISPOSITION)
            {
                CStr cName;
                int iDisp = psEntry->m_pcShip->m_iWindowMode;
                cName.Format("Disp-%c", g_cDispMgr.m_cInfos.m_pacList[iDisp].m_acKey[0]);
                pcChat = m_pcChatWin->OpenPrivate(cName.m_pcStr, true, NULL);
                pcChat->m_cTarget.AddUnk38(iDisp);
            }
            else if (uColumn == USERCOL_TEAM)
            {
                if (psEntry->m_pcShip->m_pTeam)
                {
                    CStr cName;
                    cName.Format("Team %s", psEntry->m_cTexts[USERCOL_TEAM].Str());
                    pcChat = m_pcChatWin->OpenPrivate(cName.m_pcStr, true, NULL);
                    pcChat->m_cTarget.AddId(psEntry->m_pcShip->GetTeam()->m_dwTag);
                }
            }
            if (pcChat)
            {
                pcChat->Focus();
                if (pcChat->m_rcWin.left == 0 && pcChat->m_rcWin.top == 0)
                {
                    int iX = m_sScreen.left;
                    int iY = m_sScreen.top - ((SRect&)pcChat->m_rcWin).GetHeight() - 2;
                    int iMax = (int)m_pc3D->m_pTarget->m_dwSurfHeight;
                    if (iY < iMax / 3)
                    {
                        if (m_sScreen.bottom + 20 < iMax - iMax / 3)
                            iY = m_sScreen.bottom + 20;
                    }
                    pcChat->SetScreenPos(iX, iY, true);
                }
            }
        }
    }
    else if (HitTest(pcMouse->GetX(), pcMouse->GetY()))
    {
        if (pcMouse->m_bWheelMoved)
            m_cPanels[USERPANEL_SLIDER].Drag(0, pcMouse->m_iWheel * (m_iSliderLength / -3));
        CLinkIDNode<SUserEntry, unsigned int>* pcNode = NULL;
        unsigned int uColumn;
        SRect sCell;
        if (GetCell(pcMouse->GetX(), pcMouse->GetY(), &pcNode, &uColumn, &sCell)
            && (uColumn == USERCOL_NAME || uColumn == USERCOL_DISPOSITION || uColumn == USERCOL_TEAM))
        {
            if (s_pcHoverNode != pcNode || s_uHoverColumn != uColumn)
            {
                CUserPanel* pcPanel = &m_cHoverCell;
                pcPanel->m_sTex = pcNode->m_pcItem->m_cRects[uColumn];
                m_iHoverSeg = pcNode->m_pcItem->m_cSegments[uColumn];
                pcPanel->SetRect(&sCell);
                pcPanel->Show(true);
                SBodySeg* psSeg = &m_cBody[m_iHoverSeg];
                int iVertices = psSeg->m_iVertices;
                psSeg->m_cList.SetTexRect(iVertices, 0, &pcPanel->m_sTex, USERLIST_TEX_SIZE, USERLIST_TEX_SIZE);
                psSeg->m_cList.SetColor(iVertices, 4, 0xff7fc5ed);
                s_pcHoverNode = pcNode;
                s_uHoverColumn = uColumn;
            }
        }
        else
        {
            s_uHoverColumn = USERCOL_COUNT;
            m_cHoverCell.Show(false);
        }
    }
    else
        m_cHoverCell.Show(false);
    return pcWin;
}

// FUNCTION: 0x47f6a0 ?ShowDetails@CUserListDx@@QAEX_N@Z
void CUserListDx::ShowDetails(bool bOn)
{
    if (m_bDetails != bOn)
    {
        CUserPanel* pacPanels = m_cPanels.GetList();
        if (bOn)
            SetMaxSize(m_sMaxSize.cx + pacPanels[USERCOL_SHIELDS].m_sWindow.GetWidth()
                       + pacPanels[USERCOL_FPS].m_sWindow.GetWidth(), m_sMaxSize.cy);
    }
    m_bDetails = bOn;
    if (bOn)
    {
        m_cPanels[USERPANEL_SLIDER + USERCOL_SHIELDS].Show(true);
        m_cPanels[USERPANEL_SLIDER + USERCOL_FPS].Show(true);
        ShowColumn(USERCOL_SHIELDS, m_bShowShields);
        ShowColumn(USERCOL_FPS, m_bShowFps);
    }
}

// FUNCTION: 0x47f750 ?Update@CUserListDx@@QAEXK@Z
void CUserListDx::Update(DWORD dwNow)
{
    if (m_cPanels[USERPANEL_CLOSE].m_bFading)
        FadeClose(dwNow);
    if (m_cPanels[USERPANEL_FIRST_COLUMN].m_bFading)
        FadeColumns(dwNow);
}

// FUNCTION: 0x47f790 ?AddPlayer@CUserListDx@@QAEXPAVCGameShip@@_N@Z
void CUserListDx::AddPlayer(CGameShip* pShip, bool bIsSelf)
{
    if (!pShip)
        return;
    if (m_cEntries.Find(pShip->m_dwNetId))
    {
        g_cLog.Printf("Warning (CUserListDx::AddPlayer) duplicate attempt on name(%s) tag(0x%.8x) bIsSelf(%d)",
                      pShip->m_szName, pShip->m_dwNetId, bIsSelf);
        return;
    }
    g_cLog.Printf("Debug (CUserListDx::AddPlayer) name(%s) tag(0x%.8x) bIsSelf(%d)",
                  pShip->m_szName, pShip->m_dwNetId, bIsSelf);
    CLinkIDNode<SUserEntry, unsigned int>* pcNode = m_cEntries.AddNode();
    pcNode->SetNodeID(pShip->m_dwNetId);
    SUserEntry* psEntry = pcNode->m_pcItem;
    psEntry->m_pcShip = pShip;
    psEntry->m_bIsSelf = bIsSelf;
    psEntry->Update(0);
    if (bIsSelf)
    {
        if (m_cEntries.m_pcFirstNode != pcNode)
            pcNode->MoveBefore(m_cEntries.m_pcFirstNode);
    }
    Sort(m_uSortColumn, GetColumn(m_uSortColumn)->m_bAscending);
    UpdateSlider();
    DrawTexts();
}

// FUNCTION: 0x47fa00 ?RemovePlayer@CUserListDx@@QAEXPAVCGameShip@@@Z
void CUserListDx::RemovePlayer(CGameShip* pShip)
{
    if (!pShip)
        return;
    g_cLog.Printf("Debug (CUserListDx::RemovePlayer) name(%s) tag(0x%.8x)", pShip->m_szName, pShip->m_dwNetId);
    CLinkIDNode<SUserEntry, unsigned int>* pcNode = m_cEntries.Find(pShip->m_dwNetId);
    if (!pcNode)
        return;
    SUserEntry* psEntry = pcNode->m_pcItem;
    if (psEntry->m_iLine >= 0)
    {
        g_cLog.Printf("Debug (RemovePlayer) player entry in texture should be cleared...");
        if (g_pDx7Api && g_pDx7Api->IsActive())
        {
            CDxImageMgr* pcImageMgr = g_pDx7Api->m_pImageMgr;
            if (psEntry->m_iLine >= m_iTopLine)
            {
                int iLast = m_cEntries.m_uNodeCount - m_iTopLine - 1;
                if (iLast >= 0)
                {
                    long lSeg = iLast / (USERLIST_SEG_SIZE / m_iLineHeight);
                    if (lSeg < m_cBody.GetCount())
                    {
                        CDxSurface* pcTextTexture = pcImageMgr->GetTextureSurface(m_cBody[lSeg].m_dwTexture, NULL);
#line 0x33e "D:\\dv\\aoa\\src\\AoAClientCode\\UserListDx.cpp"
                        AOA_ASSERT(pcTextTexture);
                        SRect sLine;
                        sLine.SetPosSize(0, m_iLineHeight * iLast, USERLIST_TEX_SIZE, m_iLineHeight);
                        g_pDx7Api->m_pTextMgr->ClearTextSurface(pcTextTexture, (RECT*)&sLine);
                        sLine.Offset(0, USERLIST_SEG_SIZE);
                        g_pDx7Api->m_pTextMgr->ClearTextSurface(pcTextTexture, (RECT*)&sLine);
                    }
                    else
                        g_cLog.Printf("WARNING CUserListDx::RemovePlayer %ld out of range %d", lSeg, m_cBody.GetCount());
                }
            }
        }
    }
    pcNode->DeleteNode();
    UpdateSlider();
    DrawTexts();
}

// FUNCTION: 0x47fbe0 ?Refresh@CUserListDx@@QAEXPAVCGameShip@@@Z
void CUserListDx::Refresh(CGameShip* pShip)
{
    if (!pShip)
        return;
    CLinkIDNode<SUserEntry, unsigned int>* pcNode = m_cEntries.Find(pShip->m_dwNetId);
    if (!pcNode)
        return;
    SUserEntry* psEntry = pcNode->GetItem();
    if (psEntry->Update(m_uSortColumn))
        Sort(m_uSortColumn, GetColumn(m_uSortColumn)->m_bAscending);
    DrawTexts();
}

// compares two texts, upper and lower case being the same
static inline int CompareNoCase(const CStr& rcLeft, const CStr& rcRight)
{
    return _stricmp(rcLeft.Str(), rcRight.Str());
}

// The player's own line stays the first.
// FUNCTION: 0x47fc70 ?Sort@CUserListDx@@AAEXI_N@Z
void CUserListDx::Sort(unsigned int uColumn, bool bAscending)
{
    CLinkIDNode<SUserEntry, unsigned int>* pcFirst = m_cEntries.m_pcFirstNode;
    m_uSortColumn = uColumn;
    if (!pcFirst)
        return;
    CLinkIDNode<SUserEntry, unsigned int>* pcStart;
    if (!pcFirst->m_pcNext)
        return;
    pcStart = pcFirst->m_pcNext;
    if (uColumn == USERCOL_TEAM || uColumn == USERCOL_DISPOSITION)
    {
        // those with the same team or disposition follow it
        CStr& rcText = pcFirst->m_pcItem->m_cTexts[uColumn];
        CLinkIDNode<SUserEntry, unsigned int>* pcLast = pcFirst;
        CLinkIDNode<SUserEntry, unsigned int>* pcScan = pcStart;
        while (pcScan)
        {
            CLinkIDNode<SUserEntry, unsigned int>* pcNode = pcScan;
            pcScan = pcScan->m_pcNext;
            if (pcNode->m_pcItem->m_cTexts[uColumn] == rcText)
            {
                pcNode->MoveAfter(pcLast);
                pcLast = pcNode;
            }
        }
        CLinkIDNode<SUserEntry, unsigned int>* pcAfter = pcLast ? pcLast->m_pcNext : NULL;
        pcStart = pcAfter;
    }
    if (!pcStart)
        return;
    CLinkIDNode<SUserEntry, unsigned int>* pcNext = pcStart->m_pcNext;
    if (bAscending)
    {
        while (pcNext)
        {
            CLinkIDNode<SUserEntry, unsigned int>* pcPos = pcNext;
            while (pcPos != pcStart)
            {
                if (CompareNoCase(pcNext->m_pcItem->m_cTexts[uColumn], pcPos->m_pcPrev->m_pcItem->m_cTexts[uColumn]) >= 0)
                    break;
                pcPos = pcPos->m_pcPrev;
            }
            CLinkIDNode<SUserEntry, unsigned int>* pcNode = pcNext;
            pcNext = pcNext->m_pcNext;
            if (pcPos != pcNode)
                pcNode->MoveBefore(pcPos);
        }
    }
    else
    {
        while (pcNext)
        {
            CLinkIDNode<SUserEntry, unsigned int>* pcPos = pcNext;
            while (pcPos != pcStart)
            {
                if (CompareNoCase(pcNext->m_pcItem->m_cTexts[uColumn], pcPos->m_pcPrev->m_pcItem->m_cTexts[uColumn]) <= 0)
                    break;
                pcPos = pcPos->m_pcPrev;
            }
            CLinkIDNode<SUserEntry, unsigned int>* pcNode = pcNext;
            pcNext = pcNext->m_pcNext;
            if (pcPos != pcNode)
                pcNode->MoveBefore(pcPos);
        }
    }
    DrawTexts();
}

// FUNCTION: 0x480130 ?AddColumn@CUserListDx@@AAEPAUSUserColumn@@I@Z
SUserColumn* CUserListDx::AddColumn(unsigned int uId)
{
    CLinkIDNode<SUserColumn, unsigned int>* pcNode = m_cColumns.AddNode();
    pcNode->SetNodeID(uId);
    SUserColumn* psColumn = pcNode->m_pcItem;
    psColumn->m_uId = uId;
    if (uId == USERCOL_DISPOSITION)     // a line of its own colour each
        psColumn->lFVFSegCount = USERLIST_TEX_SIZE / (m_iLineHeight * 2);
    else
        psColumn->lFVFSegCount = 1;
    psColumn->m_cVertices.SetSimpleCopy(true);
    psColumn->m_cVertices.SetSize(m_cBody.GetCount());
    for (unsigned int i = 0; i < m_cBody.GetCount(); i++)
    {
        psColumn->m_cVertices[i] = m_cBody[i].m_cList.Enable(true);
        for (int j = 0; j < psColumn->lFVFSegCount - 1; j++)
            m_cBody[i].m_cList.Enable(true);
    }
    psColumn->m_bAscending = true;
    psColumn->m_bShown = true;
    return psColumn;
}

// FUNCTION: 0x480220 ?AddTableBodySeg@CUserListDx@@AAEHXZ
int CUserListDx::AddTableBodySeg()
{
    const int iTexWidth = USERLIST_TEX_SIZE, iTexHeight = USERLIST_TEX_SIZE;
    if (!g_pDx7Api || !g_pDx7Api->IsActive())
        return -1;
    for (unsigned int i = 0; i < m_cBody.GetCount(); i++)
    {
        if (!m_cBody[i].m_bShown)
        {
            m_cBody[i].m_bShown = true;
            g_cLog.Printf("Debug (CUserListDx::AddTableBodySeg) reusing hidden segment(%d)", i);
            return i;
        }
    }
    CDxImageMgr* pcImageMgr = g_pDx7Api->m_pImageMgr;
    CDxTextMgr* pcTextMgr = g_pDx7Api->m_pTextMgr;
    DWORD dwSurface = pcTextMgr->m_cFonts[2].m_dwSurface;
    CDxSurface* pcCompatibleSurface = pcImageMgr->GetSurface(dwSurface, NULL);
#line 0x413 "D:\\dv\\aoa\\src\\AoAClientCode\\UserListDx.cpp"
    AOA_ASSERT(pcCompatibleSurface);
    LPDIRECTDRAWSURFACE7 piSurface = pcCompatibleSurface->GetSurface(-1).piDxSurface;
    SDxTexFrame* pcTex = pcImageMgr->AllocCompatibleTexture(iTexWidth, iTexHeight,
        piSurface);
#line 0x416 "D:\\dv\\aoa\\src\\AoAClientCode\\UserListDx.cpp"
    AOA_ASSERT(pcTex);
    pcTex->Alloc(iTexWidth, iTexHeight, 0);
    CDxSurface* pcTextTexture = pcTex->m_pcSurface;
#line 0x41a "D:\\dv\\aoa\\src\\AoAClientCode\\UserListDx.cpp"
    AOA_ASSERT(pcTextTexture);
    g_pDx7Api->m_pTextMgr->ClearTextSurface(pcTextTexture, (RECT*)&pcTextTexture->m_rcArea);
    g_cLog.Printf("Debug (CUserListDx::AddTableBodySeg) compatible text surface ID(%d) uTextureID(%d)",
                  dwSurface, pcTex->m_dwHandle);

    long lIndex = m_cBody.AddNew(1);
    SBodySeg* psSeg = &m_cBody[lIndex];
    psSeg->m_dwTexture = pcTex->m_dwHandle;
    psSeg->m_cList.Setup(true, true, false, 1);
    psSeg->m_iVertices = 0;
    psSeg->m_bShown = true;
    CLinkIDNode<SUserColumn, unsigned int>* pcNode;
    for (pcNode = m_cColumns.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
    {
        SUserColumn* psColumn = pcNode->m_pcItem;
        long lListIndex = psColumn->m_cVertices.Add(1, NULL);
#line 0x42b "D:\\dv\\aoa\\src\\AoAClientCode\\UserListDx.cpp"
        AOA_ASSERT(lListIndex == lIndex);
        psSeg->m_cList.Enable(true);
        int iCount = psColumn->lFVFSegCount;
        for (int j = 0; j < iCount - 1; j++)
            psSeg->m_cList.Enable(true);
        if (psColumn->m_bShown)
        {
            psColumn->m_cVertices[lIndex] = psSeg->m_iVertices;
            psSeg->m_iVertices += iCount * 4;
        }
    }
    // the hidden ones come behind them
    int iVertex = psSeg->m_iVertices;
    for (pcNode = m_cColumns.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
    {
        SUserColumn* psColumn = pcNode->m_pcItem;
        if (!psColumn->m_bShown)
        {
            int iCount = psColumn->lFVFSegCount * 4;
            psColumn->m_cVertices[lIndex] = iVertex;
            iVertex += iCount;
        }
    }
    // and one for the cell under the cursor
    int uCell = psSeg->m_cList.Enable(true);
    SRect sRect(0, 0, 100, 100);
    psSeg->m_cList.SetPosition(uCell, &sRect, 0, 1.0f);
    psSeg->m_cList.SetColor(uCell, 4, 0xffffffff);
    sRect.Set(0, 0, 99, 99);
    psSeg->m_cList.SetTexRect(uCell, 0, &sRect, iTexWidth, iTexHeight);
    return lIndex;
}

// FUNCTION: 0x480630 ?ShowColumn@CUserListDx@@AAEXH_N@Z
void CUserListDx::ShowColumn(int iColumn, bool bOn)
{
    if (iColumn <= 0 || iColumn > 8)
        return;
    CUserPanel* pcPanel = &m_cPanels[iColumn];
    if (pcPanel->m_bVisible == bOn)
        return;
    if (!bOn)
    {
        if (m_sWindow.GetWidth() - pcPanel->m_sWindow.GetWidth() < m_iColumnsLeft + m_sColumns.m_iWidth + m_iMarginRight + m_iBorder + 6)
        {
            ShowSceneMessage("Unable to reduce User List size (size restriction).");
            return;
        }
        if (!SetSize(m_sWindow.GetWidth() - pcPanel->m_sWindow.GetWidth(), m_sWindow.GetHeight()))
        {
            ShowSceneMessage("Unable to reduce User List size (size restriction).");
            return;
        }
        pcPanel->Show(false);
        int iX = pcPanel->m_sWindow.left;
        unsigned int i;
        for (i = iColumn + 1; i < USERCOL_COUNT; i++)
        {
            CUserPanel* pcNext = &m_cPanels[i];
            if (pcNext->m_bVisible)
            {
                pcNext->MoveTo(iX, pcNext->m_sWindow.top);
                iX += pcNext->m_sWindow.GetWidth();
            }
        }
        // its vertices go behind the others
        SUserColumn* psColumn = m_cColumns.FindNode(iColumn)->m_pcItem;
        for (i = 0; i < m_cBody.GetCount(); i++)
        {
            SBodySeg* psSeg = &m_cBody[i];
            int iFrom = psColumn->m_cVertices[i];
            int iCount = psColumn->lFVFSegCount * 4;
            psColumn->m_cVertices[i] = psSeg->m_cList.MoveVertices(iFrom, psSeg->m_cList.GetVertexCount() - iCount, iCount, false);
            for (CLinkIDNode<SUserColumn, unsigned int>* pcNode = m_cColumns.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
            {
                SUserColumn* psOther = pcNode->m_pcItem;
                if (psOther->m_uId != iColumn)
                {
                    int iOther = psOther->m_cVertices[i];
                    if ((int)iOther >= iFrom)
                        psOther->m_cVertices[i] = iOther - iCount;
                }
            }
            m_cBody[i].m_iVertices += psColumn->lFVFSegCount * -4;
        }
        pcPanel = &m_cPanels[iColumn + USERPANEL_SLIDER];
        SRect sTex;
        sTex = pcPanel->m_sTex;
        sTex.Offset(0, 17);
        SetPanelTex(pcPanel, sTex);
        psColumn->m_bShown = false;
        Layout();
    }
    else
    {
        if (!m_bDetails && (iColumn == USERCOL_SHIELDS || iColumn == USERCOL_FPS))
            return;
        if (!SetSize(m_sWindow.GetWidth() + pcPanel->m_sWindow.GetWidth(), m_sWindow.GetHeight()))
        {
            ShowSceneMessage("Unable to increase User List size (too close to edge).");
            return;
        }
        int iX = 0;
        int i;
        for (i = 0; i < iColumn; i++)
            if (m_cPanels[i].m_bVisible)
                iX = m_cPanels[i].m_sWindow.right + 1;
        pcPanel->Show(bOn);
        for (i = iColumn; i < USERCOL_COUNT; i++)
        {
            CUserPanel* pcNext = &m_cPanels[i];
            if (pcNext->m_bVisible)
            {
                pcNext->MoveTo(iX, pcNext->m_sWindow.top);
                iX += pcNext->m_sWindow.GetWidth();
            }
        }
        SUserColumn* psColumn = m_cColumns.FindNode(iColumn)->m_pcItem;
        for (i = 0; i < (int)m_cBody.GetCount(); i++)
        {
            SBodySeg* psSeg = &m_cBody[i];
            int iFrom = psColumn->m_cVertices[i];
            int iCount = psColumn->lFVFSegCount * 4;
            psColumn->m_cVertices[i] = psSeg->m_cList.MoveVertices(iFrom, 0, iCount, false);
            for (CLinkIDNode<SUserColumn, unsigned int>* pcNode = m_cColumns.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
            {
                SUserColumn* psOther = pcNode->m_pcItem;
                if (psOther->m_uId != iColumn)
                {
                    int iOther = psOther->m_cVertices[i];
                    if ((int)iOther >= (int)psColumn->m_cVertices[i] && (int)iOther < iFrom)
                        psOther->m_cVertices[i] = iOther + iCount;
                }
            }
            m_cBody[i].m_iVertices += psColumn->lFVFSegCount * 4;
        }
        pcPanel = &m_cPanels[iColumn + USERPANEL_SLIDER];
        m_cPanelList.SetTexRect(pcPanel->m_sQuad.m_iVertex, 0, &pcPanel->m_sTex, USERLIST_TEX_SIZE, USERLIST_TEX_SIZE);
        psColumn->m_bShown = true;
        Layout();
    }
}

// FUNCTION: 0x480b50 ?SetSurface@CUserListDx@@QAEXPAVCDx3DSurface@@@Z
void CUserListDx::SetSurface(CDx3DSurface* pc3D)
{
    m_pc3D = pc3D;
    CDxImageMgr* pcImageMgr = g_pDx7Api->m_pImageMgr;
    g_cLog.Printf("CUserListDx : creating frame texture.");
    m_cTexture.SetFormat(32, 8);
    SDxFrameUse* psBlock = pcImageMgr->AddTex(&m_cTexture, USERLIST_TEX_SIZE, USERLIST_TEX_SIZE, 32, true);
#line 0x4f7 "D:\\dv\\aoa\\src\\AoAClientCode\\UserListDx.cpp"
    AOA_ASSERT(psBlock);
    CDxSurface* pcTexture = m_cTexture.GetFrame(0)->m_pcSurface;
#line 0x4f9 "D:\\dv\\aoa\\src\\AoAClientCode\\UserListDx.cpp"
    AOA_ASSERT(pcTexture);
    g_cLog.Printf("CUserListDx : loading source image.");
    LPDIRECTDRAWSURFACE7 piSurface = pcTexture->GetSurface(-1).piDxSurface;
    m_uSourceSurfaceID = pcImageMgr->LoadSurface("newuserlist.tga", false, piSurface);
#line 0x4fc "D:\\dv\\aoa\\src\\AoAClientCode\\UserListDx.cpp"
    AOA_ASSERT(m_uSourceSurfaceID);

    float fTexWidth = ((SRect*)m_cTexture.GetTextureRect(0))->GetWidth();
    float fTexHeight = ((SRect*)m_cTexture.GetTextureRect(0))->GetHeight();
    m_cTexture.GetFrameRect(0);
    m_cTexture.GetFrameRect(0);

    // the slider: two ends and a middle that is stretched
    CUserPanel* pcPanel = &m_cPanels[USERPANEL_SLIDER];
    SRect sTex;
    sTex.left = pcPanel->m_sTex.left;
    sTex.top = pcPanel->m_sTex.top;
    sTex.right = pcPanel->m_sTex.right;
    sTex.SetHeight(m_iSliderEnd);
    m_cPanelList.SetTexRect(pcPanel->m_sQuad.m_iVertex, 0, &sTex, fTexWidth, fTexHeight);
    sTex.Offset(0, m_iSliderEnd);
    sTex.SetHeight(m_iSliderMiddle);
    m_cPanelList.SetTexRect(pcPanel->m_sQuad.m_iVertex + 4, 0, &sTex, fTexWidth, fTexHeight);
    sTex.Offset(0, m_iSliderMiddle);
    sTex.SetHeight(m_iSliderEnd);
    m_cPanelList.SetTexRect(pcPanel->m_sQuad.m_iVertex + 8, 0, &sTex, fTexWidth, fTexHeight);

    AdjustBodySize();

    // places for the columns, all lines of one column below each other
    DWORD dwTexture = m_cBody[0].m_dwTexture;
    CDxSurface* pcTextTexture = pcImageMgr->GetTextureSurface(dwTexture, NULL);
#line 0x51b "D:\\dv\\aoa\\src\\AoAClientCode\\UserListDx.cpp"
    AOA_ASSERT(pcTextTexture);
    float fWidth = (int)pcTextTexture->m_dwSurfWidth;
    float fHeight = (int)pcTextTexture->m_dwSurfHeight;
    int iX = 0;
    int iY = 0;
    for (unsigned int i = 0; i <= USERCOL_SCORE; i++)
    {
        SUserColumn* psColumn = m_cColumns.GetItem(i);
        if (iX + psColumn->m_iWidth >= (int)fWidth)
        {
            iX = 0;
            iY += (int)fHeight / 2;
        }
        int iWidth = psColumn->m_iWidth;
        psColumn->m_sTex.SetPosSize(iX, iY, iWidth, (int)(fHeight / 2));
        iX += psColumn->m_iWidth;
    }
    Layout();
    Restore();
}

// FUNCTION: 0x480eb0 ?Restore@CUserListDx@@QAEXXZ
void CUserListDx::Restore()
{
    CDxImageMgr* pcImageMgr = g_pDx7Api->m_pImageMgr;
    CDxSurface* pcTexture = m_cTexture.GetFrame(0)->m_pcSurface;
#line 0x53d "D:\\dv\\aoa\\src\\AoAClientCode\\UserListDx.cpp"
    AOA_ASSERT(pcTexture);
    CDxSurface* pcSource = pcImageMgr->GetSurface(m_uSourceSurfaceID, NULL);
#line 0x540 "D:\\dv\\aoa\\src\\AoAClientCode\\UserListDx.cpp"
    AOA_ASSERT(pcSource);
    POINT ptDest = { 0, 0 };
    pcSource->Blit(pcTexture, &ptDest, NULL);
    for (unsigned int i = 0; i < m_cBody.GetCount(); i++)
    {
        CDxSurface* pcTextTexture = pcImageMgr->GetTextureSurface(m_cBody[i].m_dwTexture, NULL);
#line 0x547 "D:\\dv\\aoa\\src\\AoAClientCode\\UserListDx.cpp"
        AOA_ASSERT(pcTextTexture);
        g_pDx7Api->m_pTextMgr->ClearTextSurface(pcTextTexture, (RECT*)&pcTextTexture->m_rcArea);
    }
    for (CLinkIDNode<SUserEntry, unsigned int>* pcNode = m_cEntries.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
        pcNode->m_pcItem->m_iLine = -1;
    DrawTexts();
}

// FUNCTION: 0x481000 ?Layout@CUserListDx@@AAEXXZ
void CUserListDx::Layout()
{
    const int iTexWidth = USERLIST_TEX_SIZE, iTexHeight = USERLIST_TEX_SIZE;
    const int iSegHeight = USERLIST_SEG_SIZE;
    const int iCorners = 4;
    const float fZ = 1.0f;
    const DWORD dwNameColor = 0xff3c7ace;
    const DWORD dwTextColor = 0xff796c59;
    const DWORD dwHiddenColor = 0;
    if (m_cBody.GetCount() == 0)
        return;
    int iTop = m_iHeaderHeight;
    int iLeft = m_lBodyHeight;
    int iHeight = 0;
    for (unsigned int i = 0; i < m_cBody.GetCount(); i++)
    {
        SBodySeg* psSeg = &m_cBody[i];
        if (!psSeg->m_bShown)
            continue;
        int iX = m_iBorder + m_sScreen.left;
        for (CLinkIDNode<SUserColumn, unsigned int>* pcNode = m_cColumns.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
        {
            SUserColumn* psColumn = pcNode->m_pcItem;
            if (!psColumn->m_bShown)
                continue;
#line 0x575 "D:\\dv\\aoa\\src\\AoAClientCode\\UserListDx.cpp"
            AOA_ASSERT(psColumn->lFVFSegCount);
            iHeight = iLeft;
            if (iHeight > iSegHeight)
                iHeight = iSegHeight;
            iHeight = iHeight / m_iLineHeight * m_iLineHeight;
            int iUsed = (psColumn->lFVFSegCount * iHeight + iSegHeight - 1) / iSegHeight;
            if (iUsed <= 0)
            {
                psSeg->m_bShown = false;
                return;
            }
            int iPart = iHeight / iUsed;
            SRect sTex;
            sTex = psColumn->m_sTex;
            sTex.SetHeight(iPart);
            SRect sPos;
            sPos.SetPosSize(iX, m_sScreen.top + iTop, psColumn->m_iWidth, iPart);
            int iVertex = psColumn->m_cVertices[i];
            int j;
            for (j = 0; j < iUsed; j++)
            {
                psSeg->m_cList.SetPosition(iVertex, &sPos, 0, fZ);
                if (psColumn->m_uId == USERCOL_NAME)
                    psSeg->m_cList.SetColor(iVertex, iCorners, dwNameColor);
                else if (psColumn->m_uId != USERCOL_DISPOSITION)
                    psSeg->m_cList.SetColor(iVertex, iCorners, dwTextColor);
                psSeg->m_cList.SetTexRect(iVertex, 0, &sTex, iTexWidth, iTexHeight);
                iVertex += iCorners;
                sPos.Offset(0, iPart);
                sTex.Offset(0, iPart);
            }
            for (j = iUsed; j < psColumn->lFVFSegCount; j++)
            {
                psSeg->m_cList.SetPosition(iVertex, &sPos, 0, fZ);
                if (psColumn->m_uId == USERCOL_DISPOSITION)
                    psSeg->m_cList.SetColor(iVertex, iCorners, dwHiddenColor);
                iVertex += iCorners;
                sPos.Offset(0, iPart);
            }
            iX += psColumn->m_iWidth;
        }
        iTop += iHeight;
        iLeft -= iHeight;
        if (iLeft <= 0)
            return;
    }
}

// FUNCTION: 0x4812e0 ?AdjustBodySize@CUserListDx@@AAEXXZ
void CUserListDx::AdjustBodySize()
{
    int iTableHeight = (m_sWindow.GetHeight() - m_iHeaderHeight - m_iMarginBottom - m_iBorder) / m_iLineHeight * m_iLineHeight;
    int iShown = 0;
    for (unsigned int u = 0; u < m_cBody.GetCount(); u++)
        if (m_cBody[u].m_bShown)
            iShown++;
    int iTextures = (iTableHeight + USERLIST_SEG_SIZE - 1) / USERLIST_SEG_SIZE;
    int iCreate = iTextures - iShown;
    if (iTableHeight == m_lBodyHeight && iCreate == 0)
        return;
    m_lBodyHeight = iTableHeight;
    g_cLog.Printf("Debug (CUserlistDx::AdjustBodySize) TextureCount(%d) TableHeight(%d) CreateCount(%d)",
                  iTextures, iTableHeight, iCreate);
    int i;
    if (iCreate > 0)
    {
        for (i = 0; i < iCreate; i++)
            AddTableBodySeg();
        Layout();
    }
    if (iCreate < 0)
    {
        iCreate = -iCreate;
        for (i = m_cBody.GetCount() - 1; i >= 0 && iCreate; i--, iCreate--)
            m_cBody[i].m_bShown = false;
    }
}

// FUNCTION: 0x4813d0 ?DrawTexts@CUserListDx@@AAEXXZ
void CUserListDx::DrawTexts()
{
    CUserListDx* pcThis = this;
    if (!pcThis->m_pc3D)
        return;
    CDxImageMgr* pcImageMgr = g_pDx7Api->m_pImageMgr;
    unsigned int uTopLine = pcThis->m_iTopLine;
    if (uTopLine >= pcThis->m_cEntries.m_uNodeCount)
        return;
    CLinkIDNode<SUserEntry, unsigned int>* pcNode = pcThis->m_cEntries.GetNodeAt(uTopLine);
    int iSegLines = USERLIST_SEG_SIZE / pcThis->m_iLineHeight;
    int iLeft = pcThis->m_lBodyHeight / pcThis->m_iLineHeight;
    for (unsigned int i = 0; i < pcThis->m_cBody.GetCount(); i++)
    {
        SBodySeg& rsSeg = pcThis->m_cBody[i];
        if (!rsSeg.m_bShown)
            continue;
        CDxSurface* pcTextTexture = pcImageMgr->GetTextureSurface(rsSeg.m_dwTexture, NULL);
#line 0x5f5 "D:\\dv\\aoa\\src\\AoAClientCode\\UserListDx.cpp"
        AOA_ASSERT(pcTextTexture);
        int iLines = iLeft;
        if (iLines > iSegLines)
            iLines = iSegLines;
        for (int j = 0; pcNode && j < iLines; pcNode = pcNode->m_pcNext)
            DrawEntry(i, pcTextTexture, pcNode->m_pcItem, j++);
        iLeft -= iLines;
    }
}

// FUNCTION: 0x481550 ?ClearHidden@CUserListDx@@AAEXXZ
void CUserListDx::ClearHidden()
{
    int i = 0;
    CLinkIDNode<SUserEntry, unsigned int>* pcNode;
    for (pcNode = m_cEntries.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
    {
        if (i >= m_iTopLine)
            break;
        pcNode->m_pcItem->m_iLine = -1;
        i++;
    }
    int iVisible = m_lBodyHeight / m_iLineHeight;
    unsigned int uEnd = m_iTopLine + iVisible;
    if (uEnd < m_cEntries.m_uNodeCount)
    {
        pcNode = m_cEntries.GetNodeAt(uEnd);
        while (pcNode)
        {
            pcNode->m_pcItem->m_iLine = -1;
            pcNode = pcNode->m_pcNext;
        }
    }
    SUserColumn* psColumn = m_cColumns.GetItem(USERCOL_DISPOSITION);
#line 0x61c "D:\\dv\\aoa\\src\\AoAClientCode\\UserListDx.cpp"
    AOA_ASSERT(psColumn);
    int iSegLines = USERLIST_SEG_SIZE / m_iLineHeight;
    unsigned int uSegment = iVisible / iSegLines;
    int iLine = iVisible - uSegment * iSegLines;
    if (uSegment < m_cBody.GetCount())
        m_cBody[uSegment].m_cList.SetColor(psColumn->m_cVertices[uSegment] + iLine * 4, (psColumn->lFVFSegCount - iLine) * 4, 0);
}

// FUNCTION: 0x4816a0 ?DrawEntry@CUserListDx@@AAEXIPAVCDxSurface@@PAUSUserEntry@@H@Z
void CUserListDx::DrawEntry(unsigned int uSegment, CDxSurface* pcTexture, SUserEntry* psEntry, int iLine)
{
    CDxTextMgr* pcTextMgr = g_pDx7Api->m_pTextMgr;
    SRect sCell;
    bool bMoved = psEntry->m_iLine != iLine;
    for (CLinkIDNode<SUserColumn, unsigned int>* pcNode = m_cColumns.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
    {
        SUserColumn* psColumn = pcNode->m_pcItem;
        if (bMoved || psEntry->m_cChanged[psColumn->m_uId])
        {
            sCell = psColumn->m_sTex;
            if (iLine)
                sCell.Offset(0, m_iLineHeight * iLine);
            sCell.SetHeight(m_iLineHeight);
            psEntry->m_cRects[psColumn->m_uId] = sCell;
            psEntry->m_cSegments[psColumn->m_uId] = uSegment;
            sCell.left += 5;
            if (psColumn->m_uId == USERCOL_DISPOSITION)
            {
                DWORD dwColor = g_cDispMgr.m_cInfos[psEntry->m_pcShip->m_iWindowMode].m_asColors[0].m_sColor.GetARGB();
                m_cBody[uSegment].m_cList.SetColor(psColumn->m_cVertices[uSegment] + iLine * 4, 4, dwColor);
            }
            if (psColumn->m_uId >= USERCOL_DISPOSITION && psColumn->m_uId <= USERCOL_SHIELDS)
                pcTextMgr->DrawString(&psEntry->m_cTexts[psColumn->m_uId], pcTexture, (RECT*)&sCell, 3, 1);
            else
                pcTextMgr->DrawString(&psEntry->m_cTexts[psColumn->m_uId], pcTexture, (RECT*)&sCell, 2, 1);
        }
    }
    psEntry->m_iSegment = uSegment;
    psEntry->m_iLine = iLine;
    psEntry->m_cChanged.Fill(0);
}

// FUNCTION: 0x481860 ?GetCell@CUserListDx@@AAE_NHHPAPAV?$CLinkIDNode@USUserEntry@@I@@PAIPAUSRect@@@Z
bool CUserListDx::GetCell(int iX, int iY, CLinkIDNode<SUserEntry, unsigned int>** ppcNode, unsigned int* puColumn, SRect* psCell)
{
    int iTop = m_iHeaderHeight;
    SRect sBody = m_sScreen;
    sBody.left += m_iBorder;
    sBody.top += iTop;
    sBody.SetHeight(m_lBodyHeight / m_iLineHeight * m_iLineHeight);
    sBody.right -= m_iMarginRight + m_iBorder;
    if (iY < sBody.top || iY > sBody.bottom || iX < sBody.left || iX > sBody.right)
        return false;
    bool bFound = false;
    int iLine = (iY - sBody.top) / m_iLineHeight;
    for (unsigned int i = 0; i < USERCOL_COUNT; i++)
    {
        CUserPanel* pcPanel = &m_cPanels[i];
        if (pcPanel->m_bVisible && iX >= pcPanel->m_sScreen.left && iX <= pcPanel->m_sScreen.right)
        {
            *puColumn = i;
            if (psCell)
            {
                psCell->left = pcPanel->m_sWindow.left;
                psCell->right = pcPanel->m_sWindow.right;
            }
            bFound = true;
            unsigned int uLine = m_iTopLine + iLine;
            if (uLine < m_cEntries.m_uNodeCount)
            {
                *ppcNode = m_cEntries.GetNodeAt(uLine);
                if (psCell)
                {
                    psCell->top = iTop + m_iLineHeight * iLine;
                    psCell->SetHeight(m_iLineHeight);
                }
            }
            else
                bFound = false;
            break;
        }
    }
    return bFound;
}

// FUNCTION: 0x4819f0 ?LayoutBars@CUserListDx@@AAEXPAUSRect@@@Z
void CUserListDx::LayoutBars(SRect* psWindow)
{
    if (m_cBars.GetCount() == 0)
        return;
    CGfxWin* pcBar = &m_cBars[0];
    pcBar->MoveTo(m_iColumnsLeft + m_sColumns.m_iWidth, psWindow->bottom - psWindow->top - 9);
    pcBar->SetSize(psWindow->right - m_iColumnsLeft - psWindow->left - m_sColumns.m_iWidth + 1, 20);
    pcBar = &m_cBars[1];
    pcBar->MoveTo(m_sWindow.right - m_sWindow.left - 14, -15);
    pcBar->SetSize(30, 30);
    pcBar = &m_cBars[2];
    pcBar->MoveTo(m_iColumnsLeft, m_sWindow.bottom - m_iMarginBottom - m_sWindow.top - 9);
    pcBar->SetSize(m_sColumns.m_iWidth, 35);
}

// FUNCTION: 0x481ad0 ?LayoutFrame@CUserListDx@@AAEXPAUSRect@@@Z
void CUserListDx::LayoutFrame(SRect* psScreen)
{
    m_cBackFrame.SetFramePosition(m_iBackFrame, (RECT*)psScreen, 6.0f, 0, 1.0f);
    int iWidth = psScreen->GetWidth() - m_iMarginRight;
    int iHeight = psScreen->GetHeight() - m_iMarginBottom;
#line 0x6be "D:\\dv\\aoa\\src\\AoAClientCode\\UserListDx.cpp"
    AOA_ASSERT(m_lBodyHeight);
    SRect sCorner;
    sCorner.SetPosSize(psScreen->left, psScreen->top, m_sCorner.m_iWidth, m_sCorner.m_iHeight);
    int iRight = iWidth - sCorner.GetWidth();
    int iBottom = iHeight - sCorner.GetHeight();
    m_cBackground.SetPosition(m_cFrameParts[0].m_iVertex, &sCorner, 0, 1.0f);
    {
        SRect sRect;
        sRect = sCorner;
        sRect.Offset(iRight, 0);
        SetPartPosition(m_cFrameParts[1].m_iVertex, sRect);
    }
    {
        SRect sRect;
        sRect = sCorner;
        sRect.Offset(iRight, iBottom);
        SetPartPosition(m_cFrameParts[2].m_iVertex, sRect);
    }
    {
        SRect sRect;
        sRect = sCorner;
        sRect.Offset(0, iBottom);
        SetPartPosition(m_cFrameParts[3].m_iVertex, sRect);
    }
    SRect sSide;
    sSide.SetPosSize(psScreen->left, psScreen->top + sCorner.GetHeight(), m_iBorder, iBottom - sCorner.GetHeight());
    m_cBackground.SetPosition(m_cFrameParts[4].m_iVertex, &sSide, 0, 1.0f);
    int iMove = iWidth - m_iBorder;
    {
        SRect sRect;
        sRect = sSide;
        sRect.Offset(iMove, 0);
        SetPartPosition(m_cFrameParts[6].m_iVertex, sRect);
    }
    sSide.SetPosSize(psScreen->left + sCorner.GetWidth(), psScreen->top, iWidth - (sCorner.GetWidth() << 1), m_iBorder);
    m_cBackground.SetPosition(m_cFrameParts[5].m_iVertex, &sSide, 0, 1.0f);
    iMove = iHeight - m_iBorder;
    {
        SRect sRect;
        sRect = sSide;
        sRect.Offset(0, iMove);
        SetPartPosition(m_cFrameParts[7].m_iVertex, sRect);
    }
    Layout();
}

// FUNCTION: 0x481df0 ?LayoutSlider@CUserListDx@@AAEXPAUSRect@@@Z
void CUserListDx::LayoutSlider(SRect* psScreen)
{
    SRect sPart = *psScreen;
    CUserPanel* pcPanel = &m_cPanels[USERPANEL_SLIDER];
    sPart.SetHeight(m_iSliderEnd);
    m_cPanelList.SetPosition(pcPanel->m_sQuad.m_iVertex, &sPart, 0, 1.0f);
    int iMiddle = psScreen->GetHeight() - (m_iSliderEnd << 1);
    sPart.Offset(0, m_iSliderEnd);
    sPart.SetHeight(iMiddle);
    m_cPanelList.SetPosition(pcPanel->m_sQuad.m_iVertex + 4, &sPart, 0, 1.0f);
    sPart.Offset(0, iMiddle);
    sPart.SetHeight(m_iSliderEnd);
    m_cPanelList.SetPosition(pcPanel->m_sQuad.m_iVertex + 8, &sPart, 0, 1.0f);
}

// FUNCTION: 0x481ee0 ?FadeColumns@CUserListDx@@AAEXK@Z
void CUserListDx::FadeColumns(DWORD dwNow)
{
    CUserPanel* pcFirst = &m_cPanels[USERPANEL_FIRST_COLUMN];
    unsigned int uElapsed = pcFirst->m_sQuad.m_dwFadeStart ? dwNow - pcFirst->m_sQuad.m_dwFadeStart : 0;
    if (uElapsed > 200)
        uElapsed = 200;
    SRect* psScreen = &m_sScreen;
    int iX = m_iColumnsLeft + 5;
    int iTop = m_sWindow.bottom - m_iMarginBottom - m_sWindow.top + 1;
    unsigned int uHeight = pcFirst->m_sWindow.GetHeight();
    int iButtonTop = iTop - uHeight;
    iTop -= m_sColumns.m_iHeight;
    unsigned int i;
    if (!pcFirst->m_bFadeOut)
    {
        unsigned int uDown = uHeight * uElapsed / 200;
        iTop += m_sColumns.m_iHeight * uElapsed / 200;
        unsigned int uAlpha = uElapsed * 255 / 200;
        for (i = USERPANEL_FIRST_COLUMN; i <= USERPANEL_LAST_COLUMN; i++)
        {
            if (!m_bDetails && (i == USERPANEL_SLIDER + USERCOL_SHIELDS || i == USERPANEL_SLIDER + USERCOL_FPS))
                continue;
            CUserPanel* pcPanel = &m_cPanels[i];
            if (pcFirst->m_bFading)
            {
                if (uElapsed == 0)
                    pcPanel->Show(true);
                m_cPanelList.SetColor(pcPanel->m_sQuad.m_iVertex, 4, uAlpha << 24 | 0xffffff);
            }
            pcPanel->MoveTo(iX, uDown + iButtonTop);
            iX += pcPanel->m_sWindow.GetWidth();
        }
        m_cBackground.SetColor(m_cFrameParts[8].m_iVertex, 12, uAlpha << 24 | 0xffffff);
    }
    else
    {
        unsigned int uDown = uHeight * (200 - uElapsed) / 200;
        iTop += m_sColumns.m_iHeight * (200 - uElapsed) / 200;
        unsigned int uAlpha = (200 * 255 - uElapsed * 255) / 200;
        for (i = USERPANEL_FIRST_COLUMN; i <= USERPANEL_LAST_COLUMN; i++)
        {
            if (!m_bDetails && (i == USERPANEL_SLIDER + USERCOL_SHIELDS || i == USERPANEL_SLIDER + USERCOL_FPS))
                continue;
            CUserPanel* pcPanel = &m_cPanels[i];
            if (pcFirst->m_bFading)
            {
                if (uElapsed == 200)
                    pcPanel->Show(false);
                m_cPanelList.SetColor(pcPanel->m_sQuad.m_iVertex, 4, uAlpha << 24 | 0xffffff);
            }
            pcFirst->MoveTo(iX, uDown + iButtonTop);
            iX += pcPanel->m_sWindow.GetWidth();
        }
        m_cBackground.SetColor(m_cFrameParts[8].m_iVertex, 12, uAlpha << 24 | 0xffffff);
    }

    // the frame below the window
    SRect sCorner, sRect, sMiddle;
    sCorner.SetPosSize(psScreen->left + m_iColumnsLeft, psScreen->top + iTop, m_sCorner.m_iWidth, m_sCorner.m_iHeight);
    sMiddle.SetPosSize(sCorner.left + m_sCorner.m_iWidth, sCorner.bottom - m_iBorder + 1, m_sColumns.m_iWidth - m_sCorner.m_iWidth * 2, m_iBorder);
    int iMove = m_sColumns.m_iWidth - sCorner.GetWidth();
    m_cBackground.SetPosition(m_cFrameParts[8].m_iVertex, &sCorner, 0, 1.0f);
    sRect = sCorner;
    sRect.Offset(iMove, 0);
    SetPartPosition(m_cFrameParts[9].m_iVertex, sRect);
    m_cBackground.SetPosition(m_cFrameParts[10].m_iVertex, &sMiddle, 0, 1.0f);
    if (pcFirst->m_sQuad.m_dwFadeStart == 0)
        pcFirst->m_sQuad.m_dwFadeStart = dwNow;
    if (uElapsed == 200)
        pcFirst->m_bFading = false;
}

// FUNCTION: 0x482300 ?FadeClose@CUserListDx@@AAEXK@Z
void CUserListDx::FadeClose(DWORD dwNow)
{
    CUserPanel* pcPanel = &m_cPanels[USERPANEL_CLOSE];
    unsigned int uElapsed = pcPanel->m_sQuad.m_dwFadeStart ? dwNow - pcPanel->m_sQuad.m_dwFadeStart : 0;
    if (uElapsed > 200)
        uElapsed = 200;
    DWORD dwColor = pcPanel->m_bHover ? 0xff00ff : 0xffffff;
    if (!pcPanel->m_bFadeOut)
    {
        if (pcPanel->m_bFading)
        {
            if (uElapsed == 0)
                pcPanel->Show(true);
            m_cPanelList.SetColor(pcPanel->m_sQuad.m_iVertex, 4, (uElapsed * 255 / 200) << 24 | dwColor);
        }
    }
    else if (pcPanel->m_bFading)
    {
        if (uElapsed == 200)
            pcPanel->Show(false);
        m_cPanelList.SetColor(pcPanel->m_sQuad.m_iVertex, 4, ((200 * 255 - uElapsed * 255) / 200) << 24 | dwColor);
    }
    if (pcPanel->m_sQuad.m_dwFadeStart == 0)
        pcPanel->m_sQuad.m_dwFadeStart = dwNow;
    if (uElapsed == 200)
        pcPanel->m_bFading = false;
}

// FUNCTION: 0x4823f0 ?UpdateSlider@CUserListDx@@AAEXXZ
void CUserListDx::UpdateSlider()
{
    int iTotal = m_iLineHeight * m_cEntries.m_uNodeCount;
    int iView = m_lBodyHeight;
    if (iTotal < iView)
        iTotal = iView;
    if (iTotal == 0)
        return;
    CUserPanel* pcSlider = &m_cPanels[USERPANEL_SLIDER];
    m_iSliderLength = m_iTrackLength * iView / iTotal;
    if (m_iSliderLength < 20)
        m_iSliderLength = 20;
    int iFree = m_iTrackLength - m_iSliderLength;
    if (iFree < 0)
        iFree = 0;
    int iLines = m_cEntries.GetCount() - iView / m_iLineHeight - 1;
    int iPos;
    if (iLines < 0 || iLines == 0)
        iPos = 0;
    else
        iPos = m_iTopLine * iFree / iLines;
    pcSlider->SetSize(pcSlider->m_sWindow.GetWidth(), m_iSliderLength);
    pcSlider->MoveTo(m_sWindow.right - m_iMarginRight - pcSlider->m_sWindow.right - m_sWindow.left + pcSlider->m_sWindow.left,
                     m_iTrackTop + iPos);
}

// FUNCTION: 0x4824e0 ?ScrollTo@CUserListDx@@AAEXPAUSRect@@@Z
void CUserListDx::ScrollTo(SRect* psSlider)
{
    int iVisible = m_lBodyHeight / m_iLineHeight;
    int iRange = (m_cEntries.m_uNodeCount - iVisible) * m_iLineHeight;
    if (iRange < 0)
        iRange = 0;
    int iSpan = psSlider->top + (m_iTrackLength - psSlider->bottom) - 1;
    int iTop;
    if (iSpan > 0)
        iTop = (psSlider->top - m_iTrackTop) * iRange / (m_iLineHeight * iSpan);
    else
        iTop = 0;
    if (m_iTopLine != iTop)
    {
        m_iTopLine = iTop;
        int i = 0;
        for (CLinkIDNode<SUserEntry, unsigned int>* pcNode = m_cEntries.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext, i++)
        {
            if (i < m_iTopLine || i >= m_iTopLine + iVisible)
                pcNode->m_pcItem->m_iLine = -1;
        }
        DrawTexts();
    }
    ClearHidden();
}

// FUNCTION: 0x482590 ?OnWinScreenMoved@CUserListDx@@UAEXPAUSWinRef@@PAUSRect@@@Z
void CUserListDx::OnWinScreenMoved(SWinRef* pcRef, SRect* psScreen)
{
    DWORD dwKind = pcRef->m_dwTag & USERTAG_KIND;
    unsigned int uIndex = pcRef->m_dwTag & USERTAG_INDEX;
    if (pcRef->m_iId == GetId())
    {
        LayoutFrame(psScreen);
        FadeColumns(0);
        FadeClose(0);
    }
    else if (dwKind == USERTAG_HOVER)
    {
    }
    else if (dwKind == USERTAG_SLIDER)
        LayoutSlider(psScreen);
    else if (dwKind == USERTAG_COLUMN || dwKind == USERTAG_HEADER || dwKind == USERTAG_CLOSE)
        m_cPanelList.SetPosition(m_cPanels[uIndex].m_sQuad.m_iVertex, psScreen, 0, 1.0f);
    else if (dwKind == USERTAG_SIZEBAR)
    {
        CUserPanel* pcPanel = &m_cPanels[uIndex];
        m_cPanelList.SetPosition(pcPanel->m_sQuad.m_iVertex, psScreen, 0, 1.0f);
        int iHeight = psScreen->GetHeight();
        m_cPanelList.SetVertexRHW(pcPanel->m_sQuad.m_iVertex + 2, (float)(psScreen->right - iHeight), (float)psScreen->bottom, 0, 1.0f);
        m_cPanelList.SetVertexRHW(pcPanel->m_sQuad.m_iVertex + 3, (float)(psScreen->left + iHeight), (float)psScreen->bottom, 0, 1.0f);
    }
    else if (dwKind == USERTAG_CELL)
    {
        if (m_iHoverSeg >= 0)
        {
            SBodySeg* psSeg = &m_cBody[m_iHoverSeg];
            psSeg->m_cList.SetPosition(psSeg->m_iVertices, psScreen, 0, 1.0f);
        }
    }
}

// FUNCTION: 0x482760 ?OnWinMoved@CUserListDx@@UAEXPAUSWinRef@@PAUSRect@@@Z
void CUserListDx::OnWinMoved(SWinRef* pcRef, SRect* psWindow)
{
    if ((pcRef->m_dwTag & USERTAG_KIND) == USERTAG_SLIDER)
        ScrollTo(psWindow);
}

// FUNCTION: 0x482790 ?OnWinSized@CUserListDx@@UAEXPAUSWinRef@@PAUSRect@@1@Z
void CUserListDx::OnWinSized(SWinRef* pcRef, SRect* psWindow, SRect* psScreen)
{
    DWORD dwKind = pcRef->m_dwTag & USERTAG_KIND;
    unsigned int uIndex = pcRef->m_dwTag & USERTAG_INDEX;
    if (pcRef->m_iId == GetId())
    {
        AdjustBodySize();
        LayoutFrame(psScreen);
        m_cPanels[USERPANEL_CLOSE].MoveTo(m_sWindow.GetWidth() - m_cPanels[USERPANEL_CLOSE].m_sWindow.GetWidth() - m_iMarginRight + 10, -8);
        FadeClose(0);
        FadeColumns(0);
        m_iTrackLength = m_sWindow.bottom - m_iTrackBottom - m_iMarginBottom - m_sWindow.top - m_iTrackTop + 1;
        CUserPanel* pcPanel = &m_cPanels[USERPANEL_SLIDER];
        int iWidth = pcPanel->m_sWindow.GetWidth();
        SRect sLimits(0, 0, 0, 0);
        sLimits.SetPosSize(m_sWindow.GetWidth() - iWidth - m_iMarginRight, m_iTrackTop, iWidth, m_iTrackLength);
        pcPanel->SetLimits(false, true, &sLimits);
        UpdateSlider();
        LayoutBars(psWindow);
        m_cPanels[USERPANEL_SIZEBAR].SetSize(m_sWindow.GetWidth(), m_cPanels[USERPANEL_SIZEBAR].m_sWindow.GetHeight());
        m_cPanels[USERPANEL_SIZEBAR].MoveTo(0, psWindow->GetHeight());
    }
    else if (dwKind == USERTAG_HOVER)
    {
    }
    else if (dwKind == USERTAG_SLIDER)
        LayoutSlider(psScreen);
    else if (dwKind == USERTAG_COLUMN || dwKind == USERTAG_HEADER)
        m_cPanelList.SetPosition(m_cPanels[uIndex].m_sQuad.m_iVertex, psScreen, 0, 1.0f);
    else if (dwKind == USERTAG_CLOSE)
        m_cPanelList.SetPosition(m_cPanels[uIndex].m_sQuad.m_iVertex, psScreen, 0, 1.0f);
    else if (dwKind == USERTAG_SIZEBAR)
    {
        CUserPanel* pcPanel = &m_cPanels[uIndex];
        m_cPanelList.SetPosition(pcPanel->m_sQuad.m_iVertex, psScreen, 0, 1.0f);
        int iHeight = psScreen->GetHeight();
        m_cPanelList.SetVertexRHW(pcPanel->m_sQuad.m_iVertex + 2, (float)(psScreen->right - iHeight), (float)psScreen->bottom, 0, 1.0f);
        m_cPanelList.SetVertexRHW(pcPanel->m_sQuad.m_iVertex + 3, (float)(psScreen->left + iHeight), (float)psScreen->bottom, 0, 1.0f);
    }
    else if (dwKind == USERTAG_CELL)
    {
        if (m_iHoverSeg >= 0)
        {
            SBodySeg* psSeg = &m_cBody[m_iHoverSeg];
            psSeg->m_cList.SetPosition(psSeg->m_iVertices, psScreen, 0, 1.0f);
        }
    }
}

// FUNCTION: 0x482aa0 ?OnWinHover@CUserListDx@@UAEXPAUSWinRef@@_N@Z
void CUserListDx::OnWinHover(SWinRef* pcRef, bool bOn)
{
    unsigned int uIndex = pcRef->m_dwTag & USERTAG_INDEX;
    DWORD dwKind = pcRef->m_dwTag & USERTAG_KIND;
    if (dwKind == USERTAG_HOVER)
    {
        if (uIndex == 0)
        {
            if (!m_cPanels[USERPANEL_SIZEBAR].m_bFocused)
                m_cPanels[USERPANEL_SIZEBAR].Show(bOn);
        }
        else if (uIndex == 1)
        {
            CUserPanel* pcPanel = &m_cPanels[USERPANEL_CLOSE];
            pcPanel->m_bFadeOut = !bOn;
            pcPanel->m_sQuad.m_dwFadeStart = 0;
            pcPanel->m_bFading = true;
        }
        else if (uIndex == 2)
        {
            CUserPanel* pcPanel = &m_cPanels[USERPANEL_FIRST_COLUMN];
            pcPanel->m_bFadeOut = !bOn;
            pcPanel->m_sQuad.m_dwFadeStart = 0;
            pcPanel->m_bFading = true;
        }
    }
    else if (dwKind == USERTAG_SLIDER)
    {
        CUserPanel* pacPanels = m_cPanels.GetList();
        SRect sTex = pacPanels[USERPANEL_SLIDER].m_sTex;
        int iMove = pacPanels[USERPANEL_SLIDER].m_bHover ? 11 : 0;
        if (iMove)
        {
            sTex.left += iMove;
            sTex.right += iMove;
        }
        sTex.SetHeight(m_iSliderEnd);
        m_cPanelList.SetTexRect(pacPanels[USERPANEL_SLIDER].m_sQuad.m_iVertex, 0, &sTex, USERLIST_TEX_SIZE, USERLIST_TEX_SIZE);
        sTex.Offset(0, m_iSliderEnd);
        sTex.SetHeight(m_iSliderMiddle);
        m_cPanelList.SetTexRect(pacPanels[USERPANEL_SLIDER].m_sQuad.m_iVertex + 4, 0, &sTex, USERLIST_TEX_SIZE, USERLIST_TEX_SIZE);
        sTex.Offset(0, m_iSliderMiddle);
        sTex.SetHeight(m_iSliderEnd);
        m_cPanelList.SetTexRect(pacPanels[USERPANEL_SLIDER].m_sQuad.m_iVertex + 8, 0, &sTex, USERLIST_TEX_SIZE, USERLIST_TEX_SIZE);
    }
    else if (dwKind == USERTAG_COLUMN)
    {
        CUserPanel* pcPanel = &m_cPanels[uIndex];
        if (bOn)
            m_cPanelList.SetColor(pcPanel->m_sQuad.m_iVertex, 4, 0xffff00ff);
        else
            m_cPanelList.SetColor(pcPanel->m_sQuad.m_iVertex, 4, 0xffffffff);
    }
    else if (dwKind == USERTAG_HEADER || dwKind == USERTAG_CLOSE)
    {
        CUserPanel* pcPanel = &m_cPanels[uIndex];
        if (bOn)
            m_cPanelList.SetColor(pcPanel->m_sQuad.m_iVertex, 4, 0xffff00ff);
        else
            m_cPanelList.SetColor(pcPanel->m_sQuad.m_iVertex, 4, 0xffffffff);
    }
    else if (dwKind == USERTAG_SIZEBAR)
    {
        CUserPanel* pcPanel = &m_cPanels[uIndex];
        if (bOn)
            m_cPanelList.SetColor(pcPanel->m_sQuad.m_iVertex, 4, 0xff7da0ff);
        else
            m_cPanelList.SetColor(pcPanel->m_sQuad.m_iVertex, 4, 0xaa7da0ff);
    }
}

// Shown panels come first in the vertex list.
// FUNCTION: 0x482d20 ?OnWinShown@CUserListDx@@UAEXPAUSWinRef@@_N@Z
void CUserListDx::OnWinShown(SWinRef* pcRef, bool bOn)
{
    unsigned int uIndex = pcRef->m_dwTag & USERTAG_INDEX;
    DWORD dwKind = pcRef->m_dwTag & USERTAG_KIND;
    if (dwKind == USERTAG_COLUMN || dwKind == USERTAG_CLOSE || dwKind == USERTAG_HEADER || dwKind == USERTAG_SIZEBAR)
    {
        CUserPanel* pcPanel = &m_cPanels[uIndex];
        if (bOn)
        {
            int iTo = 0;
            unsigned int i;
            for (i = 0; i < uIndex; i++)
            {
                if (m_cPanels[i].m_bVisible)
                {
                    iTo += 4;
                    if (i == USERPANEL_SLIDER)
                        iTo += 8;
                }
            }
            int iFrom = pcPanel->m_sQuad.m_iVertex;
            pcPanel->m_sQuad.m_iVertex = m_cPanelList.MoveVertices(iFrom, iTo, 4, false);
            for (i = 0; i < USERPANEL_COUNT; i++)
            {
                if (i != uIndex)
                {
                    int& riVertex = m_cPanels[i].m_sQuad.m_iVertex;
                    if (riVertex >= pcPanel->m_sQuad.m_iVertex && riVertex < iFrom)
                        riVertex += 4;
                }
            }
            if (dwKind == USERTAG_COLUMN && (uIndex == USERPANEL_SLIDER + USERCOL_SHIELDS || uIndex == USERPANEL_SLIDER + USERCOL_FPS))
                m_sColumns.m_iWidth += pcPanel->m_sWindow.GetWidth();
        }
        else
        {
            int iFrom = pcPanel->m_sQuad.m_iVertex;
            pcPanel->m_sQuad.m_iVertex = m_cPanelList.MoveVertices(iFrom, m_cPanelList.GetVertexCount() - 4, 4, false);
            for (unsigned int i = 0; i < USERPANEL_COUNT; i++)
            {
                if (i != uIndex)
                {
                    int& riVertex = m_cPanels[i].m_sQuad.m_iVertex;
                    if (riVertex >= iFrom)
                        riVertex -= 4;
                }
            }
            if (dwKind == USERTAG_COLUMN && (uIndex == USERPANEL_SLIDER + USERCOL_SHIELDS || uIndex == USERPANEL_SLIDER + USERCOL_FPS))
                m_sColumns.m_iWidth -= pcPanel->m_sWindow.GetWidth();
        }
        if (dwKind == USERTAG_COLUMN)
            LayoutBars(&m_sWindow);
    }
}

// FUNCTION: 0x482f20 ?OnPress@CUserListDx@@UAEXPAVCWinBtn@@_N1@Z
void CUserListDx::OnPress(CWinBtn* pcBtn, bool bDown, bool bInside)
{
    if (bDown)
    {
        DWORD dwKind = pcBtn->GetTag() & USERTAG_KIND;
        if (dwKind == USERTAG_HEADER)
        {
            unsigned int uColumn = pcBtn->GetTag() & USERTAG_INDEX;
            SUserColumn* psColumn = FindColumn(uColumn);
            psColumn->m_bAscending = !psColumn->m_bAscending;
            Sort(uColumn, psColumn->m_bAscending);
        }
        else if (dwKind == USERTAG_COLUMN)
        {
            int iColumn = (pcBtn->GetTag() & USERTAG_INDEX) - USERPANEL_SLIDER;
            ShowColumn(iColumn, !m_cPanels[iColumn].m_bVisible);
        }
    }
    else
    {
        DWORD dwKind = pcBtn->GetTag() & USERTAG_KIND;
        if (dwKind == USERTAG_SIZEBAR)
        {
            g_cLog.Printf("SizeBarMoved (%d)", pcBtn->m_sWindow.top);
            int iHeight = pcBtn->m_sWindow.top;
            if (m_sWindow.GetHeight() != iHeight)
            {
                if (iHeight != m_sWindow.GetHeight())
                {
                    g_cLog.Printf("Resizing window (%d)", iHeight);
                    SetSize(m_sWindow.GetWidth(), iHeight);
                }
                if (!m_cBars[0].m_bHover)
                    m_cPanels[USERPANEL_SIZEBAR].Show(false);
                ClearHidden();
                if (g_pDx7Api && g_pDx7Api->IsActive())
                {
                    // the lines that aren't used any more
                    int iSegLines = USERLIST_SEG_SIZE / m_iLineHeight;
                    int iSegment = (int)m_cEntries.m_uNodeCount / iSegLines;
                    int iUsed = (int)m_cEntries.m_uNodeCount % iSegLines;
                    g_cLog.Printf("Debug (ResizingDisplay) clearing offscreen texture space. lStartSeg(%d) lUsedRowCount(%d) lVisRowPerSeg(%d) SegCount(%d)",
                                  iSegment, iUsed, iSegLines, m_cBody.GetCount());
                    CDxImageMgr* pcImageMgr = g_pDx7Api->m_pImageMgr;
                    if (iSegment < (int)m_cBody.GetCount())
                    {
                        CDxSurface* pcTextTexture = pcImageMgr->GetTextureSurface(m_cBody[iSegment].m_dwTexture, NULL);
#line 0x925 "D:\\dv\\aoa\\src\\AoAClientCode\\UserListDx.cpp"
                        AOA_ASSERT(pcTextTexture);
                        SRect sRect;
                        sRect.SetPosSize(0, m_iLineHeight * iUsed, USERLIST_TEX_SIZE, (iSegLines - iUsed) * m_iLineHeight);
                        g_pDx7Api->m_pTextMgr->ClearTextSurface(pcTextTexture, (RECT*)&sRect);
                        sRect.Offset(0, USERLIST_SEG_SIZE);
                        g_pDx7Api->m_pTextMgr->ClearTextSurface(pcTextTexture, (RECT*)&sRect);
                    }
                    for (unsigned int i = iSegment + 1; i < m_cBody.GetCount(); i++)
                    {
                        CDxSurface* pcTextTexture = pcImageMgr->GetTextureSurface(m_cBody[i].m_dwTexture, NULL);
#line 0x931 "D:\\dv\\aoa\\src\\AoAClientCode\\UserListDx.cpp"
                        AOA_ASSERT(pcTextTexture);
                        g_pDx7Api->m_pTextMgr->ClearTextSurface(pcTextTexture, (RECT*)&pcTextTexture->m_rcArea);
                    }
                }
                DrawTexts();
            }
        }
        else if (dwKind == USERTAG_CLOSE)
        {
            if (bInside)
                Show(false);
        }
    }
}

// FUNCTION: 0x483280 ?Draw@CUserListDx@@QAEXPAUIDirect3DDevice7@@@Z
void CUserListDx::Draw(IDirect3DDevice7* piDevice)
{
    if (!m_bVisible)
        return;
    CDxRenderStates* pcStates = &g_pDx7Api->m_c3DSurface.m_cRenderStates;
    CDxStageStates* pcStages = &m_pc3D->m_cStageStates;
    pcStates->Set(D3DRENDERSTATE_SRCBLEND, D3DBLEND_SRCALPHA);
    pcStates->Set(D3DRENDERSTATE_DESTBLEND, D3DBLEND_INVSRCALPHA);
    pcStates->Set(D3DRENDERSTATE_ZENABLE, FALSE);
    pcStates->Set(D3DRENDERSTATE_ALPHABLENDENABLE, TRUE);
    pcStages->Set(0, D3DTSS_COLOROP, D3DTOP_SELECTARG2);
    pcStages->Set(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
    pcStages->Set(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG2);
    pcStages->Set(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
    m_cBackFrame.Draw(piDevice, -1);
    pcStages->Set(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
    pcStages->Set(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
    pcStages->Set(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
    pcStages->Set(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
    pcStages->Set(0, D3DTSS_MINFILTER, D3DTFN_POINT);
    pcStages->Set(0, D3DTSS_MAGFILTER, D3DTFG_POINT);
    for (unsigned int i = 0; i < m_cBody.GetCount(); i++)
    {
        SBodySeg* psSeg = &m_cBody[i];
        if (psSeg->m_bShown)
        {
            g_pDx7Api->m_pImageMgr->SetTexture(psSeg->m_dwTexture, 0, 0);
            int iVertices = psSeg->m_iVertices;
            if (m_cHoverCell.m_bVisible && m_iHoverSeg == i)
                iVertices += 4;
            psSeg->m_cList.DrawCount(piDevice, iVertices, (iVertices >> 2) * 6, 0);
        }
    }
    m_cTexture.Select(0);
    m_cBackground.Draw(piDevice, 0);
    int iVertices = 0;
    for (unsigned int j = 0; j < USERPANEL_COUNT; j++)
    {
        if (m_cPanels[j].m_bVisible)
        {
            iVertices += 4;
            if (j == USERPANEL_SLIDER)
                iVertices += 8;
        }
    }
    m_cPanelList.DrawCount(piDevice, iVertices, (iVertices >> 2) * 6, 0);
    pcStates->Set(D3DRENDERSTATE_ALPHABLENDENABLE, FALSE);
    pcStates->Set(D3DRENDERSTATE_ZENABLE, TRUE);
}

// The list code for the types above.
// FUNCTION: 0x483470 ??1?$CVarArray@USBodySeg@CUserListDx@@@@QAE@XZ
// FUNCTION: 0x4834b0 ?AddNode@?$CLinkIDList@USUserEntry@@I@@QAEPAV?$CLinkIDNode@USUserEntry@@I@@XZ
// FUNCTION: 0x483610 ??1?$CVarArray@USUserColumn@@@@QAE@XZ
// FUNCTION: 0x483650 ?AddNode@?$CLinkIDList@USUserColumn@@I@@QAEPAV?$CLinkIDNode@USUserColumn@@I@@XZ
// FUNCTION: 0x4837e0 ?MoveBefore@?$CLinkIDNode@USUserEntry@@I@@QAEXPAV1@@Z
// FUNCTION: 0x483940 ??_G?$CLinkIDNode@USUserEntry@@I@@UAEPAXI@Z
// FUNCTION: 0x483a70 ??_G?$CLinkIDNode@USUserColumn@@I@@UAEPAXI@Z
// Near miss: the exe calls Remove for the second list too and expands the deletion of the texts further.
// FUNCTION: 0x483ba0 ??1SUserEntry@@QAE@XZ
// FUNCTION: 0x483c50 ??1SUserColumn@@QAE@XZ
// FUNCTION: 0x483c80 ?Add@?$CVarArray@USBodySeg@CUserListDx@@@@QAEIIPBUSBodySeg@CUserListDx@@@Z
// FUNCTION: 0x483ed0 ?Remove@?$CVarArray@VCUserPanel@@@@QAEXJJ@Z
// Near miss: the two xors that copy the flags in the second loop; two more numbered expressions behind the first loop
// would turn them (all bytes match then), the wording that has them is not found.
// FUNCTION: 0x484160 ?Add@?$CVarArray@VCUserPanel@@@@QAEIIPBVCUserPanel@@@Z
// FUNCTION: 0x484580 ?Remove@?$CVarArray@VCGfxWin@@@@QAEXJJ@Z
// FUNCTION: 0x4849e0 ?Add@?$CVarArray@VCGfxWin@@@@QAEIIPBVCGfxWin@@@Z
// FUNCTION: 0x484e80 ?Remove@?$CVarArray@USUserFramePart@@@@QAEXJJ@Z
// FUNCTION: 0x484f80 ?Add@?$CVarArray@USUserFramePart@@@@QAEIIPBUSUserFramePart@@@Z
// FUNCTION: 0x485120 ?Remove@?$CVarArray@USUserColumn@@@@QAEXJJ@Z
// FUNCTION: 0x4852d0 ?Remove@?$CVarArray@_N@@QAEXJJ@Z
// FUNCTION: 0x485390 ?Remove@?$CVarArray@USRect@@@@QAEXJJ@Z
// FUNCTION: 0x485480 ?Add@?$CVarArray@USRect@@@@QAEIIPBUSRect@@@Z
// FUNCTION: 0x485600 ??_ESBodySeg@CUserListDx@@QAEPAXI@Z
// FUNCTION: 0x485660 ??0SBodySeg@CUserListDx@@QAE@XZ
// FUNCTION: 0x485670 ??1SBodySeg@CUserListDx@@QAE@XZ
// FUNCTION: 0x485700 ??_ECUserPanel@@UAEPAXI@Z
// FUNCTION: 0x485760 ??_ECGfxWin@@UAEPAXI@Z
// FUNCTION: 0x47ddb0 ??1CUserPanel@@UAE@XZ
// FUNCTION: 0x4857c0 ??_FCGfxWin@@QAEXXZ
