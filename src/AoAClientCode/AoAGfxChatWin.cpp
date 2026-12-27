// AoAClientCode\AoAGfxChatWin.cpp: the in-game chat window. Placeholder names
// except where the header says otherwise.
#include "Str.hpp"
#include "WinTypes.hpp"
#include <stdarg.h>
#include "LogFile.hpp"
#include "Timer.hpp"
#include "WinMgr.hpp"
#include "AoAGfxChatWin.hpp"
#include "AoAGame.h"
#include "ChatMsg.h"
#pragma hdrstop
#include "AoA_DispMgr.hpp"
#include "AoA_Notify.hpp"
#include "PlayerLoginInfo.hpp"
#include "Dx7Api.hpp"
#include "GameWndMgr.hpp"
#include "KeyMgr.hpp"
#include "AoAAssert.hpp"
#line 21 "D:\\dv\\aoa\\src\\AoAClientCode\\AoAGfxChatWin.cpp"

inline void CPrivateChatWin::Place(CGameWndMgr* pcMouse)
{
    if (m_rcWin.left == 0 && m_rcWin.top == 0)
        SetScreenPos(pcMouse->GetX(), pcMouse->GetY(), true);
}

extern CTimer* g_pcTime;                // 0x5e350c
void ShowSceneMessage(const char* pcText);  // 0x449cd0

// which cells of a row open a window of their own when double-clicked
enum
{
    CHATROW_DISPOSITION = 4,
    CHATROW_NAME        = 8
};

// the numbers of the table's columns
// GLOBAL: AOA_2_8_0 0x5e2e70
static int s_iSenderField;
// GLOBAL: AOA_2_8_0 0x5e2e74
static int s_iMsgField;
// GLOBAL: AOA_2_8_0 0x5e2e78
static int s_iDispositionField;
// GLOBAL: AOA_2_8_0 0x5e2e7c
static int s_iTeamField;

// SYNTHETIC: AOA_2_8_0 0x422500
// $E
// SYNTHETIC: AOA_2_8_0 0x422550
// $E
// GLOBAL: AOA_2_8_0 0x5e2e80
static CStr s_acImageNames[2] = { "comm0000.tga", "commanm1.tga" };

// FUNCTION: AOA_2_8_0 0x422570
// ??0CGfxChatWin@@QAE@XZ
CGfxChatWin::CGfxChatWin()
{
    m_iUnk9e8 = 0;
    m_bUnk9f0 = false;
    m_bUnk9f1 = true;
    m_bUnk9f2 = true;
    m_cPrivates.SetSimpleCopy(true);
    m_cListeners.SetSimpleCopy(true);
    m_bUnkad8 = true;
    m_bKeepFocus = false;
    m_bFlag30 = false;
    m_bFlag31 = false;
    m_iFirstStep = 0;
    m_iLastStep = 0;
    m_dwStepTime = 0;
    m_bScrollLock = false;
    ClearBackColor();
    SetFont(CStr("Verdana"), 9, 6);
    m_sGroundColor.m_sColor.SetRGB(0x18, 0x1b, 0x26);
    m_cPrivates.SetSimpleCopy(true);
    m_cEdits.SetSize(1);

    m_cTable.SetText("Incoming Message Table");
    AddChild(&m_cTable, true);
    m_cTable.ClearBackColor();
    m_cTable.HideHeader();
    m_cTable.SetDrag(false, false);
    m_cTable.SetUnk5(false, false);
    m_cTable.SetCanFocus(false);
    m_cTable.SetFollowLast(true);
    m_cTable.Show();
    m_cTable.SetNotify(this);

    m_iFixedWidth = 0;
    SGfxTableCol* psColumn = m_cTable.AddColumn(CStr("Name"), -1);
    s_iSenderField = psColumn->lColumn;
    psColumn->m_iWidth = GetFont()->m_iWidth * 15;
    m_iFixedWidth += psColumn->m_iWidth;
    psColumn->m_bHover = true;
    psColumn = m_cTable.AddColumn(CStr("Disposition"), -1);
    s_iDispositionField = psColumn->lColumn;
    psColumn->m_iWidth = GetFont()->m_iWidth + 6;
    m_iFixedWidth += psColumn->m_iWidth;
    psColumn->m_bHidden = true;
    psColumn = m_cTable.AddColumn(CStr("GroupID"), -1);
    psColumn->m_bHover = true;
    s_iTeamField = psColumn->lColumn;
    psColumn->m_iWidth = GetFont()->m_iWidth + 4;
    m_iFixedWidth += psColumn->m_iWidth;
    psColumn = m_cTable.AddColumn(CStr("Messages"), -1);
    s_iMsgField = psColumn->lColumn;

    m_bEditable = true;
    CGfxTxtWin* pcEdit;
    m_cEdits[0] = pcEdit = new CGfxTxtWin(CStr("Commands"));
    AddChild(m_cEdits[0], true);
    pcEdit->m_bDragX = false;
    pcEdit->m_bDragY = false;
    pcEdit->m_bUnk5b2 = false;
    pcEdit->m_bUnk5b3 = false;
    pcEdit->SetPadding(1, 0);
    pcEdit->SetBackColor(SGfxColor(0, 10, 10));
    pcEdit->m_bUnk12c0 = true;
    pcEdit->m_bUnk4b6 = false;
    pcEdit->m_bUnk12c2 = true;
    pcEdit->m_bFollowLast = true;
    pcEdit->m_uMaxRows = 3;
    pcEdit->m_bRedrawOnFocus = false;
    pcEdit->m_bEditable = true;
    pcEdit->SetNotify(this);
    m_iLines = 0;

    m_cImages.SetSize(2);
    int iImages = m_cImages.GetCount();
    for (int i = 0; i < iImages; i++)
        m_cImages[i] = new CDxSurface;

    AddChild(&m_cTable.m_cSlider, false);
    m_cTable.m_cSlider.SetUpSize(5);
    m_cTable.m_cSlider.SetDownSize(5);
    m_cTable.m_cSlider.SetVisibleParts(true, true, true);
    m_cTable.m_cSlider.SetHasHover(true);
    m_sBarColor.m_sColor.SetRGB(0x31, 0x42, 0x67);
    m_sBarDark.m_sColor.SetRGB(0x1f, 0x2a, 0x42);
    m_sBarLight.m_sColor.SetRGB(0x85, 0x85, 0x85);
    m_sBarEdge.m_sColor.SetRGB(0x31, 0x2f, 0x26);
    m_cLog.SetFlags(9);
}

// SYNTHETIC: AOA_2_8_0 0x422c00
// ??_GCGfxChatWin@@UAEPAXI@Z

// FUNCTION: AOA_2_8_0 0x422c20
// ??1CGfxChatWin@@UAE@XZ
CGfxChatWin::~CGfxChatWin()
{
    int iImages = m_cImages.GetCount();
    for (int i = 0; i < iImages; i++)
    {
        if (m_cImages[i])
        {
            delete m_cImages[i];
            m_cImages[i] = NULL;
        }
    }
}

// FUNCTION: AOA_2_8_0 0x422da0
// ?AddListener@CGfxChatWin@@QAEXPAVIChatLineNotify@@@Z
void CGfxChatWin::AddListener(IChatLineNotify* pcListener)
{
    for (unsigned int i = 0; i < m_cListeners.GetCount(); i++)
        if (m_cListeners[i] == pcListener)
            return;
    m_cListeners.Add(pcListener);
}

// FUNCTION: AOA_2_8_0 0x422ed0
// ?ToggleFocus@CGfxChatWin@@UAEXXZ
void CGfxChatWin::ToggleFocus()
{
    for (unsigned int i = 0; i < m_cPrivates.GetCount(); i++)
    {
        if (m_cPrivates[i]->m_bFocused)
        {
            m_cPrivates[i]->Unfocus(true);
            return;
        }
    }
    CGfxWinBase::ToggleFocus();
}

// FUNCTION: AOA_2_8_0 0x422f10
// ?OpenPrivate@CGfxChatWin@@QAEPAVCPrivateChatWin@@PBD_NPAVCTargetFilter@@@Z
CPrivateChatWin* CGfxChatWin::OpenPrivate(const char* pcName, bool bShowList, CTargetFilter* pcTarget)
{
    CPrivateChatWin* pcWin = NULL;
    if (pcTarget)
    {
        for (unsigned int i = 0; i < m_cPrivates.GetCount(); i++)
            if (m_cPrivates[i]->m_cTarget.IsSame(pcTarget, 0xff))
            {
                pcWin = m_cPrivates[i];
                break;
            }
        if (!pcWin)
            pcWin = FindBest(pcTarget, false);
    }
    if (!pcWin)
    {
        // one called so, or one that is not in use
        for (unsigned int i = 0; i < m_cPrivates.GetCount(); i++)
        {
            CPrivateChatWin* pcTest = m_cPrivates[i];
            bool bSame = pcTest->m_cText == pcName;
            if ((!pcTest->IsListShown() && !pcTest->m_bVisible) || bSame)
            {
                pcWin = pcTest;
                if (!bSame)
                    pcWin->Clear();
                break;
            }
        }
        if (!pcWin)
        {
            pcWin = new CPrivateChatWin;
            m_pcWinMgr->Add(pcWin, true);
            m_cPrivates.Add(pcWin);
            pcWin->SetSending(true);
#line 254
            AOA_ASSERT(pcWin);
        }
    }
    pcWin->SetText(pcName);
    pcWin->SetNotify(this);
    if (pcTarget)
        pcWin->m_cTarget = *pcTarget;
    if (bShowList)
        pcWin->ShowList(true);
    pcWin->Show();
    pcWin->BringToFront();
    pcWin->SetKeepFocus(m_bScrollLock);
    return pcWin;
}

// FUNCTION: AOA_2_8_0 0x423240
// ?FindBest@CGfxChatWin@@QAEPAVCPrivateChatWin@@PAVCTargetFilter@@_N@Z
CPrivateChatWin* CGfxChatWin::FindBest(CTargetFilter* pcTarget, bool bVisible)
{
    CPrivateChatWin* pcBest = NULL;
    int iBest = 0;
    for (unsigned int i = 0; i < m_cPrivates.GetCount(); i++)
    {
        int iSame = 0;
        int iNeither = 0;
        CPrivateChatWin* pcWin = m_cPrivates[i];
        if (pcWin->m_bVisible != bVisible)
            continue;
        if (pcTarget->IsUnk4cOn())
        {
            if (pcWin->m_cTarget.HasUnk4c(pcTarget->m_cUnk4c[0]))
                iSame++;
        }
        else if (!pcWin->m_cTarget.IsUnk4cOn())
            iNeither++;
        if (pcTarget->IsIdsOn())
        {
            if (pcWin->m_cTarget.HasId(pcTarget->m_cIds[0]))
                iSame++;
        }
        else if (!pcWin->m_cTarget.IsIdsOn())
            iNeither++;
        if (pcTarget->IsUnk38On())
        {
            if (pcWin->m_cTarget.HasUnk38(pcTarget->m_cUnk38[0]))
                iSame++;
        }
        else if (!pcWin->m_cTarget.IsUnk38On())
            iNeither++;
        if (pcTarget->IsNamesOn())
        {
            if (pcWin->m_cTarget.HasName(pcTarget->m_cNames[0].Str()))
                iSame++;
        }
        else if (!pcWin->m_cTarget.IsNamesOn())
            iNeither++;
        if (iSame)
        {
            int iTotal = iNeither + iSame;
            if (!pcBest || iTotal > iBest)
            {
                pcBest = pcWin;
                iBest = iTotal;
            }
        }
    }
    return pcBest;
}

// FUNCTION: AOA_2_8_0 0x423390
// ?SendText@CGfxChatWin@@QAEXPAUSChatMsg@@PBD@Z
void CGfxChatWin::SendText(SChatMsg* psMsg, const char* pcText)
{
    SChatLine sLine;
    if (g_pcWorld->ProcessUserCommand(pcText, psMsg))
    {
        FillLine(&sLine, psMsg, pcText, true);
        if (psMsg->m_cTarget.IsFlag10On())
            AddLine(&sLine, pcText);
        else
            AddLine(&sLine, pcText + psMsg->m_iUnk60);
    }
    else
    {
        sLine.m_cName.Set("-(Error)");
        sLine.m_sColor.SetRGB(0xc3, 0xb9, 0x14);
        if (psMsg->m_cTarget.IsFlag20On())
            AddLine(&sLine, "-Invalid message-");
        else if (psMsg->m_cTarget.IsUnk4cOn())
            AddLine(&sLine, "-Unrecognized player name-");
        else if (psMsg->m_cTarget.IsFlag10On())
            AddLine(&sLine, "-Invalid command-");
        else if (psMsg->m_cTarget.IsUnk38On())
            AddLine(&sLine, "-No players of matching disposition(s)-");
        else if (psMsg->m_cTarget.IsNamesOn())
            AddLine(&sLine, "-Unrecognized squad name-");
        else
        {
            CStr cError;
            cError.Format("-%s-", psMsg->m_cUnk78.Str());
            AddLine(&sLine, cError.m_pcStr);
        }
    }
    for (unsigned int i = 0; i < m_cListeners.GetCount(); i++)
        m_cListeners[i]->OnChatLine(&sLine, pcText);
}

// FUNCTION: AOA_2_8_0 0x4235c0
// ??1SChatLine@@QAE@XZ

// FUNCTION: AOA_2_8_0 0x423620
// ?Receive@CGfxChatWin@@QAEXKPAUSChatMsg@@PBD@Z
void CGfxChatWin::Receive(DWORD dwFrom, SChatMsg* psMsg, const char* pcText)
{
    SChatLine sLine;
    sLine.m_dwFrom = dwFrom;
    FillLine(&sLine, psMsg, pcText, false);
    AddLine(&sLine, pcText);
    for (unsigned int i = 0; i < m_cListeners.GetCount(); i++)
        m_cListeners[i]->OnChatLine(&sLine, pcText);

    CPrivateChatWin* pcWin = FindBest(&psMsg->m_cTarget, true);
    if (psMsg->m_cTarget.IsFlag40On())
    {
        if (!IsVisible())
            ShowSceneMessage("NOTIFY: System Message (Comm Win)");
    }
    else
    {
        // the sender of a line in no window, or in another than the last, is
        // the one that ReplyToLast answers
        bool bElsewhere = true;
        if (pcWin)
        {
            if (pcWin->GetText() == m_cLastWin && pcWin->IsVisible())
                bElsewhere = false;
            pcWin->AddLine(&sLine, pcText);
        }
        if (bElsewhere && !psMsg->m_cTarget.IsFlag20On())
        {
            CGameSelf* pcSelf = g_pcWorld->FindPlayer(dwFrom);
            if (pcSelf)
                m_cLastSender = pcSelf->m_szName;
        }
    }
}

// FUNCTION: AOA_2_8_0 0x423820
// ?FillLine@CGfxChatWin@@QAEXPAUSChatLine@@PAUSChatMsg@@PBD_N@Z
void CGfxChatWin::FillLine(SChatLine* psRet, SChatMsg* psMsg, const char* pcText, bool bSent)
{
#line 470
    AOA_ASSERT(psRet);
    psRet->m_dwMode = 0;
    CGameSelf* pcSelf = g_pcWorld->FindPlayer(psRet->m_dwFrom);
    DWORD dwFrom = psRet->m_dwFrom;
    if (pcSelf)
        psRet->m_dwMode = pcSelf->m_iWindowMode;
    psRet->m_sColor.SetRGB(0x63, 0x7d, 0xe7);
    if (psMsg->m_cTarget.IsFlag20On())
    {
        if (dwFrom && psRet->m_dwMode)
            psRet->m_sColor = g_cDispMgr.m_cInfos[psRet->m_dwMode].m_asColors[0].m_sColor;
        else
            psRet->m_cName.Set("-");
    }
    else if (psMsg->m_cTarget.IsFlag10On())
    {
        psRet->m_sColor.SetRGB(0x8e, 0xe9, 0x96);
        if (!dwFrom)
            psRet->m_cName.Set("-(Command)");
    }
    else if (psMsg->m_cTarget.HasConditions(2))
    {
        if (!dwFrom)
            psRet->m_cName.Set("-(Group)");
        psRet->m_cMode.Set("G");
    }
    else if (psMsg->m_cTarget.IsFlag80On())
    {
        psRet->m_sColor.Set(0xf5, 0x85, 0, 0xff);
        psRet->m_cName.Format("-S(%s)", psMsg->m_cTarget.m_cUnk04.Str());
    }
    else if (psMsg->m_cTarget.IsUnk38On())
    {
        if (!dwFrom)
        {
            psRet->m_sColor.SetRGB(0x6c, 0x62, 0x88);
            if (psMsg->m_iUnk74 > 1)
            {
                psRet->m_cName.Set("-(");
                for (unsigned int i = 0; i < psMsg->m_cTarget.m_cUnk38.GetCount(); i++)
                    psRet->m_cName += g_cDispMgr.m_cInfos[psMsg->m_cTarget.m_cUnk38[i]].m_acKey[0];
                psRet->m_cName += ')';
            }
            else
                psRet->m_cName.Format("-(%s)", g_cDispMgr.m_cInfos[psMsg->m_cTarget.m_cUnk38[0]].m_cName.Str());
        }
        psRet->m_cMode.Set(g_cDispMgr.m_cInfos[psMsg->m_cTarget.m_cUnk38[0]].m_acKey);
    }
    else if (psMsg->m_cTarget.IsUnk4cOn())
    {
        if (!dwFrom)
        {
            psRet->m_sColor.SetRGB(0x6c, 0x62, 0x88);
            if (psMsg->m_iUnk74 <= 1)
            {
                CGameSelf* pcTo = g_pcWorld->FindSelfByNetId(psMsg->m_cTarget.m_cUnk4c[0]);
                if (pcTo)
                    psRet->m_cName.Format("-(%s)", pcTo->m_szName);
            }
            else
                psRet->m_cName.Format("-(Group)", psMsg->m_cUnk68.Str());
        }
        else
            psRet->m_sColor.SetRGB(0xbf, 0x77, 0xe1);
        if (psRet->m_dwMode)
            psRet->m_cMode.Set(g_cDispMgr.m_cInfos[psRet->m_dwMode].m_acKey);
        else
            psRet->m_cMode.Set("P");
    }
    else if (psMsg->m_cTarget.IsIdsOn())
    {
        if (!dwFrom)
        {
            psRet->m_sColor.SetRGB(0x6c, 0x62, 0x88);
            psRet->m_cName.Format("-(Team %s)", g_pcWorld->GetTeamByTeamTag(psMsg->m_cTarget.m_cIds[0])->m_szName);
        }
        else
            psRet->m_sColor.SetRGB(0xbf, 0x77, 0xe1);
        psRet->m_cMode.Set("T");
    }
    else if (psMsg->m_cTarget.IsNamesOn())
    {
        if (!dwFrom)
        {
            psRet->m_sColor.SetRGB(0x3a, 0x9e, 0x88);
            psRet->m_cName.Format("-(%s)", psMsg->m_cUnk68.Str());
        }
        else
            psRet->m_sColor.SetRGB(0x5b, 0xbf, 0xe1);
        psRet->m_cMode.Set("Q");
    }
    if (psMsg->m_cTarget.IsFlag40On())
    {
        psRet->m_sColor.SetRGB(0x8e, 0xe9, 0x96);
        psRet->m_cName.Set("System");
        psRet->m_cMode.Set("S");
    }
    else if (psRet->m_cName.IsEmpty() && pcSelf)
        psRet->m_cName.Set(pcSelf->m_szName);
}

// FUNCTION: AOA_2_8_0 0x423cc0
// ?OnSend@CGfxChatWin@@UAEXPAVCTargetFilter@@PAVCStr@@@Z
void CGfxChatWin::OnSend(CTargetFilter* pcTarget, CStr* pcText)
{
    SChatMsg sMsg;
    sMsg.m_cTarget = *pcTarget;
    SendText(&sMsg, pcText->Str());
}

// FUNCTION: AOA_2_8_0 0x423e20
// ??1SChatMsg@@QAE@XZ

// FUNCTION: AOA_2_8_0 0x423ef0
// ?OnFocus@CGfxChatWin@@UAEXPAVCPrivateChatWin@@_N@Z
void CGfxChatWin::OnFocus(CPrivateChatWin* pcWin, bool bFocused)
{
    if (pcWin && bFocused && pcWin->m_iUnkac4 != 2)
        m_cLastWin = pcWin->m_cText;
}

// FUNCTION: AOA_2_8_0 0x423f30
// ?AddLine@CGfxChatWin@@QAEXPAUSChatLine@@PBD@Z
void CGfxChatWin::AddLine(SChatLine* psLine, const char* pcText)
{
    m_cLog.Printf("(%s)[%s] %s", psLine->m_cName.Str(), psLine->m_cMode.Str(), pcText);
    SGfxTableCell* psCell = m_cTable.AddRow(0, psLine->m_cName.Str(), psLine->m_dwFrom);
    psCell->m_sColor = psLine->m_sColor;
    int iRow = psCell->lRow;
    DWORD dwFlags = 0;
    if (psLine->m_dwFrom)
        dwFlags = CHATROW_NAME;
    if (!psLine->m_cMode.IsEmpty())
    {
        psCell = m_cTable.SetCell(2, iRow, psLine->m_cMode.Str(), psLine->m_dwMode);
        if (psLine->m_dwMode)
        {
            dwFlags |= CHATROW_DISPOSITION;
            psCell->m_sColor = g_cDispMgr.m_cInfos[psLine->m_dwMode].m_asColors[0].m_sColor;
        }
        else
            psCell->m_sColor = psLine->m_sColor;
    }
    psCell = m_cTable.SetCell(3, iRow, pcText, 0);
    psCell->m_sColor = psLine->m_sColor;
    if (dwFlags)
        m_cTable.SetRowData(iRow, dwFlags);
    m_iLines++;
}

// FUNCTION: AOA_2_8_0 0x424040
// ?OnLine@CGfxChatWin@@UAEXKPAVCStr@@@Z
void CGfxChatWin::OnLine(unsigned long dwTag, CStr* pcText)
{
    // a line of nothing but the same letter is not sent
    const char* pc = pcText->Str();
    char cFirst = *pc;
    bool bSend = false;
    while (*pc)
    {
        if (*pc != cFirst)
        {
            bSend = true;
            break;
        }
        pc++;
    }
    if (!bSend && pcText->m_uLength < 4 && cFirst != ' ')
        bSend = false;
    if (dwTag == m_cEdits[0]->GetTag())
    {
        if (bSend)
        {
            SChatMsg sMsg;
            SendText(&sMsg, pcText->Str());
        }
        if (!m_bScrollLock)
            Unfocus(true);
    }
}

// FUNCTION: AOA_2_8_0 0x424220
// ?OnClick@CGfxChatWin@@UAEXKHHPAVCGameWndMgr@@@Z
void CGfxChatWin::OnClick(unsigned long dwTag, int iColumn, int iRow, CGameWndMgr* pcMouse)
{
    if (dwTag == m_cTable.GetTag() && pcMouse->IsHeld(MOUSE_HELD_DOUBLE) && pcMouse->m_sLeft.m_bPressed)
    {
        DWORD dwFlags = m_cTable.GetRowData(iRow);
        CTargetFilter cTarget;
        CStr cName;
        if (iColumn == 0)
        {
            if (dwFlags & CHATROW_NAME)
            {
                SGfxTableCell* psItem = m_cTable.CellAt(0, iRow);
#line 712
                AOA_ASSERT(psItem);
                cTarget.AddUnk4c(psItem->m_dwData);
                cName = psItem->m_cText;
            }
        }
        else if (iColumn == 2)
        {
            if (dwFlags & CHATROW_DISPOSITION)
            {
                SGfxTableCell* psItem = m_cTable.CellAt(2, iRow);
                DWORD dwMode = psItem->m_dwData;
                if (dwMode)
                {
                    cTarget.AddUnk38(dwMode);
                    cName.Format("Disp-%c", g_cDispMgr.m_cInfos[dwMode].m_acKey[0]);
                }
            }
        }
        if (cTarget.m_dwFlags)
        {
            CPrivateChatWin* pcWin = OpenPrivate(cName.GetBuffer(), false, &cTarget);
            pcWin->m_iUnkac4 = 1;
            if (m_cLastSender == cName)
                m_cLastSender.Empty();
            pcWin->Focus();
            pcWin->Place(pcMouse);
        }
    }
}

// FUNCTION: AOA_2_8_0 0x4244e0
// ?Unknown4@CGfxChatWin@@UAE_NXZ
bool CGfxChatWin::Unknown4()
{
    CDxSurface* pcTop = m_cImages.GetList()[0];
    CDxSurface* pcBottom = m_cImages.GetList()[1];
    int iStep;
    if (m_bFocused)
    {
        DWORD dwTime = g_pcTime->m_dwNow - m_dwFocusAt;
        iStep = dwTime / m_dwStepTime;
    }
    else
    {
        DWORD dwTime = g_pcTime->m_dwNow - m_dwBlurAt;
        iStep = m_iLastStep - dwTime / m_dwStepTime;
    }
    if (iStep > m_iLastStep)
        iStep = m_iLastStep;
    if (iStep < m_iFirstStep)
        iStep = m_iFirstStep;

    m_pcSurface->FillArea(0);
    if (m_bFocused)
    {
        m_cTable.m_cSlider.Show();
        m_cTable.SetBackColor(m_sGroundColor.m_sColor);
        m_pcSurface->Fill((RECT*)&m_rcGround, m_sGroundColor.m_dwPacked);
    }
    else
    {
        m_cTable.m_cSlider.Hide();
        m_cTable.ClearBackColor();
        m_pcSurface->FillArea(0);
    }

    if (pcTop->m_bLocked && iStep >= m_iFirstStep && iStep <= m_iLastStep)
    {
        POINT pt;
        pt.x = 0;
        pt.y = 0;
        pcTop->Blit(m_pcSurface, &pt, &m_rcTopLeft);
        pt.x = m_rcFrame.right - m_rcTopRight.GetRange();
        pt.y = 0;
        pcTop->Blit(m_pcSurface, &pt, &m_rcTopRight);
        m_rcBottomLeft.SetPos(m_rcBottomLeft.left, m_rcBottomLeft.GetHeight() * iStep);
        m_rcBottomRight.SetPos(m_rcBottomRight.left, m_rcBottomRight.GetHeight() * iStep);
        int iHeight = m_rcBottomLeft.GetHeight();
        int iY = m_rcFrame.bottom - iHeight;
        pt.x = 0;
        pt.y = iY;
        pcBottom->Blit(m_pcSurface, &pt, &m_rcBottomLeft);
        pt.x = m_rcFrame.right - m_rcBottomRight.GetRange();
        pt.y = iY;
        pcBottom->Blit(m_pcSurface, &pt, &m_rcBottomRight);

        // the edges between the corners go on with the last pixels of the corners
        int i;
        int iLen = m_rcBottom.top - m_rcTop.bottom - 1;
        int iPos = m_rcTop.bottom + 1;
        for (i = 0; i < 3; i++)
            m_pcSurface->DrawVLine(i, iPos, iLen, m_pcSurface->GetPixel(i, iPos - 1));
        i = m_rcFrame.right - 13;
        int iEnd = i + 13;
        for (; i < iEnd; i++)
            m_pcSurface->DrawVLine(i, iPos, iLen, m_pcSurface->GetPixel(i, iPos - 1));
        iLen = m_rcWin.GetWidth() - pcTop->GetSurfWidth();
        if (iLen > 0)
        {
            for (i = m_rcTop.top + 1; i <= m_rcTop.bottom; i++)
            {
                iPos = m_rcTopLeft.right + 1;
                m_pcSurface->DrawHLine(iPos, i, iLen, m_pcSurface->GetPixel(iPos - 1, i));
            }
            for (i = m_rcBottom.top + 1; i <= m_rcBottom.bottom; i++)
            {
                iPos = m_rcBottomLeft.right + 1;
                m_pcSurface->DrawHLine(iPos, i, iLen, m_pcSurface->GetPixel(iPos - 1, i));
            }
        }
    }

    if (m_bFocused)
    {
        if (iStep >= m_iLastStep)
        {
            m_cEdits[0]->Focus();
            return true;
        }
    }
    else if (iStep <= m_iFirstStep)
        return true;
    return false;
}

bool CGfxChatWin::ClearDirty()
{
    m_bDirty = false;
    return true;
}

// FUNCTION: AOA_2_8_0 0x424890
// ?SetGfxEngine@CGfxChatWin@@UAEXPAX@Z
void CGfxChatWin::SetGfxEngine(void* pcGfxEngine)
{
    if (m_pcGfxEngine)
        return;
    CGfxWinBase::SetGfxEngine(pcGfxEngine);
    if (!g_cLoginInfo.m_cName.IsEmpty())
        m_cLog.RotateLogs("chatlog", g_cLoginInfo.GetName(), 10);
    m_iFirstStep = 0;
    m_iLastStep = 10;
    m_dwStepTime = 24;

    CStr cFile("hud.aoa");
    CDataHdlr cData(cFile.m_pcStr, 0);
    if (!cData.IsValid())
    {
        g_cLog.Printf("ERROR[%s]: unable to locate <%s>", __FILE__, cFile.Str());
        return;
    }
    char* pcData = cData.GetEntry(s_acImageNames[0].Str(), NULL);
    if (!pcData)
    {
        g_cLog.Printf("ERROR[%s]: unable to locate [%s] from [%s]", __FILE__, s_acImageNames[0].Str(), cFile.Str());
        return;
    }
    CDxSurface* pcSurface = m_cImages[0];
    pcSurface->SetName(cFile.m_pcStr);
    bool bLoaded = pcSurface->LoadFile(pcData, true, false);
    delete pcData;
    if (!bLoaded)
    {
        g_cLog.Printf("ERROR[%s]: unable to create comm win frame", __FILE__);
        pcSurface->Free();
        return;
    }
    SetSize(pcSurface->GetSurfWidth(), pcSurface->GetSurfHeight(), true);
    pcSurface->SetTransparencyColor(0, 0, 0);
    m_rcTop.SetPos(0, 0);
    m_rcTop.SetSize(pcSurface->m_dwSurfWidth, 13);
    m_rcTopLeft = m_rcTop;
    m_rcTopLeft.right = 170;
    m_rcTopRight = m_rcTop;
    m_rcTopRight.left = m_rcTopLeft.right + 1;
    m_rcBottom.SetPos(0, 103);
    m_rcBottom.SetSize(pcSurface->GetSurfWidth(), 27);
    m_rcBottomLeft.SetPos(0, 0);
    m_rcBottomLeft.right = m_rcBottomLeft.left + pcSurface->GetSurfWidth() - 1;
    m_rcBottomLeft.bottom = m_rcBottomLeft.top + 26;
    m_rcBottomRight = m_rcBottomLeft;
    m_rcBottomLeft.right = 170;
    m_rcBottomRight.left = m_rcBottomLeft.right + 1;
    m_rcSlider.SetPos(193, 10);
    m_rcSlider.SetSize(5, 95);
    m_rcTable.SetPos(4, 10);
    m_rcTable.SetSize(186, 95);
    m_rcEdit.SetPos(14, 113);
    m_rcEdit.SetSize(174, 11);
    m_rcGround.SetPos(3, 7);
    m_rcGround.SetSize(188, 101);

    pcData = cData.GetEntry(s_acImageNames[1].Str(), NULL);
    if (!pcData)
    {
        g_cLog.Printf("ERROR[%s]: unable to locate [%s] from [%s]", __FILE__, s_acImageNames[1].Str(), cFile.Str());
        return;
    }
    pcSurface = m_cImages.m_pacList[1];
    pcSurface->SetName(s_acImageNames[1].Str());
    bLoaded = pcSurface->LoadFile(pcData, true, false);
    delete pcData;
    pcSurface->SetTransparencyColor(0, 0, 0);
    if (!bLoaded)
    {
        g_cLog.Printf("ERROR[%s]: unable to create comm win frame", __FILE__);
        pcSurface->Free();
        return;
    }
}

// FUNCTION: AOA_2_8_0 0x424f20
// ?Unknown33@CGfxChatWin@@UAEXK@Z
void CGfxChatWin::Unknown33(unsigned long dwArg)
{
    CDxSurface* pcSurface = (CDxSurface*)dwArg;
    CGfxWinBase::Unknown33(dwArg);
    pcSurface->PackColor(&m_sBarColor);
    pcSurface->PackColor(&m_sBarDark);
    pcSurface->PackColor(&m_sBarLight);
    pcSurface->PackColor(&m_sBarEdge);
    pcSurface->PackColor(&m_sGroundColor);
}

// FUNCTION: AOA_2_8_0 0x425260
// ?SetSize@CGfxChatWin@@UAE_NHH_N@Z
bool CGfxChatWin::SetSize(int iWidth, int iHeight, bool bRedraw)
{
    if (m_cImages[0] && m_cImages[0]->m_bLocked)
    {
        if (iWidth < (int)m_cImages[0]->m_dwSurfWidth)
            iWidth = m_cImages[0]->m_dwSurfWidth;
        if (iHeight < (int)m_cImages[0]->m_dwSurfHeight)
            iHeight = m_cImages[0]->m_dwSurfHeight;
    }
    int iOldWidth = m_rcWin.GetWidth();
    int iOldHeight = m_rcWin.GetHeight();
    if (!CGfxWinBase::SetSize(iWidth, iHeight, bRedraw))
        return false;
    if (m_cImages[0]->m_bLocked)
    {
        int iX = m_rcWin.GetWidth() - iOldWidth;
        int iY = m_rcWin.GetHeight() - iOldHeight;
        m_rcTop.right += iX;
        m_rcBottom.right += iX;
        m_rcBottom.Offset(0, iY);
        m_rcSlider.Offset(iX, 0);
        m_rcSlider.bottom += iY;
        m_rcUnka6c.Offset(iX, 0);
        m_rcUnka6c.bottom += iY;
        m_rcTable.right += iX;
        m_rcTable.bottom += iY;
        m_rcEdit.right += iX;
        m_rcEdit.Offset(0, iY);
        m_rcGround.right += iX;
        m_rcGround.bottom += iY;
        CGfxSlider& rcSlider = m_cTable.m_cSlider;
        rcSlider.SetRect((RECT*)&m_rcSlider);
    }
    m_cTable.SetRect((RECT*)&m_rcTable);
    SGfxTableCol* psColumn = m_cTable.GetColumn("Messages");
    int iTextWidth = m_cTable.m_rcClient.GetWidth() - m_iFixedWidth;
    m_cTable.SetColumnWidth(psColumn->lColumn, iTextWidth);
    CGfxTxtWin* pcEdit = m_cEdits[0];
    pcEdit->SetScreenPos(m_rcEdit.left - m_sUnk84.left, m_rcEdit.top - m_sUnk84.top, true);
    pcEdit->SetSize(m_rcEdit.GetWidth(), m_rcEdit.GetHeight(), true);
    pcEdit->SetUnk138(1);
    return true;
}

// FUNCTION: AOA_2_8_0 0x425520
// ?AddChar@CGfxChatWin@@UAEXD@Z
void CGfxChatWin::AddChar(char c)
{
    m_cEdits[0]->AddChar(c);
}

// FUNCTION: AOA_2_8_0 0x425540
// ?SetKeyMgr@CGfxChatWin@@UAE_NPAVCKeyMgr@@@Z
bool CGfxChatWin::SetKeyMgr(CKeyMgr* pcKeyMgr)
{
#line 1039
    AOA_ASSERT(pcKeyMgr);
    bool bRet = false;
    if (pcKeyMgr->m_cTypedChar && m_bFocused && !m_cEdits[0]->m_bFocused)
    {
        m_cEdits[0]->AddChar(pcKeyMgr->m_cTypedChar);
        bRet = true;
    }
    if (pcKeyMgr->m_bUnk1150)
    {
        if ((pcKeyMgr->m_byModifiers & 1) && g_pcWorld->GetSelf()->IsChatEnabled())
        {
            // short cuts for the commands of an administrator
            if (g_pcWorld->GetSelf()->m_pPlayer->m_dwUnk97 == 4)
            {
                const char* pcLast = m_cEdits[0]->GetLastRowText()->GetBuffer();
                bool bEmpty = pcLast ? *pcLast == 0 : true;
                bRet = true;
                switch (pcKeyMgr->m_byLastChar)
                {
                case 'B':
                    Printf("@remotepassword ");
                    break;
                case 'G':
                    Printf("@setgfx ");
                    break;
                case 'R':
                    if (bEmpty)
                        Printf("@resetship ");
                    else
                        Printf("resetship ");
                    break;
                case 'S':
                    if (bEmpty)
                        Printf("@setship ");
                    else
                        Printf("setship ");
                    break;
                case 'P':
                    if (bEmpty)
                        Printf("@setpos ");
                    else
                        Printf("setpos ");
                    break;
                case 'T':
                    Printf("@team");
                    break;
                default:
                    bRet = false;
                    break;
                }
            }
        }
        else if (!pcKeyMgr->m_byModifiers || (pcKeyMgr->m_byModifiers & ~0x40) == 0x10)
        {
            bRet = true;
            switch (pcKeyMgr->m_byLastChar)
            {
            case '\b':
            case '\r':
            case ' ':
                break;
            case 0x1b:
            case 0x91:
                bRet = false;
                break;
            default:
                bRet = !m_cEdits[0]->m_bFocused;
                break;
            }
        }
    }
    bRet |= !pcKeyMgr->m_bUnk1150;
    return CGfxWinBase::SetKeyMgr(pcKeyMgr) | bRet;
}

// FUNCTION: AOA_2_8_0 0x425830
// ?Printf@CGfxChatWin@@UAAXPBDZZ
void CGfxChatWin::Printf(const char* pcFormat, ...)
{
    if (strlen(pcFormat) == 1)
    {
        AddChar(*pcFormat);
        return;
    }
    CStr cText(0x400, CStr::RAW_BUFFER);
    va_list pArgs;
    va_start(pArgs, pcFormat);
    vsprintf(cText.m_pcStr, pcFormat, pArgs);
    va_end(pArgs);
    cText.UpdateLength();
    m_cEdits[0]->Printf(cText.m_pcStr);
}

// FUNCTION: AOA_2_8_0 0x425910
// ?Focus@CGfxChatWin@@UAEXXZ
void CGfxChatWin::Focus()
{
    BringToFront();
    CGfxWinBase::Focus();
}

// FUNCTION: AOA_2_8_0 0x425930
// ?Unfocus@CGfxChatWin@@UAEX_N@Z
void CGfxChatWin::Unfocus(bool bChildOnly)
{
    m_cEdits[0]->Hide();
    CGfxWinBase::Unfocus(bChildOnly);
}

// FUNCTION: AOA_2_8_0 0x425950
// ?ToggleLast@CGfxChatWin@@QAEXXZ
void CGfxChatWin::ToggleLast()
{
    for (unsigned int i = 0; i < m_cPrivates.GetCount(); i++)
    {
        CPrivateChatWin* pcWin = m_cPrivates[i];
        if (pcWin->m_cText == m_cLastWin)
            pcWin->ToggleFocus();
    }
}

// FUNCTION: AOA_2_8_0 0x4259d0
// ?ReplyToLast@CGfxChatWin@@QAEXXZ
void CGfxChatWin::ReplyToLast()
{
    if (!m_cLastSender.IsEmpty() && !(m_cLastSender == "---"))
    {
        CGameSelf* pcSelf = g_pcWorld->FindSelfByName(m_cLastSender, false);
        if (pcSelf)
        {
            CTargetFilter cTarget;
            cTarget.AddUnk4c(pcSelf->m_dwNetId);
            CPrivateChatWin* pcWin = OpenPrivate(m_cLastSender.GetBuffer(), false, &cTarget);
            if (pcWin->m_iUnkac4 == 0)
                pcWin->m_iUnkac4 = 2;
            if (pcWin->m_bFocused)
                pcWin->Unfocus(true);
            else
            {
                pcWin->Focus();
                if (pcWin->m_rcWin.left == 0 && pcWin->m_rcWin.top == 0)
                    pcWin->SetScreenPos(m_rcWin.right + 5, m_rcWin.top, true);
            }
        }
    }
}

// FUNCTION: AOA_2_8_0 0x425ba0
// ??0CStr@@QAE@ABV0@@Z

// FUNCTION: AOA_2_8_0 0x425bd0
// ?Unknown28@CGfxChatWin@@UAEXXZ
void CGfxChatWin::Unknown28()
{
    m_cTable.Unknown28();
    if (m_cTable.m_bScrolled)
        m_bScrolled = true;
}

// FUNCTION: AOA_2_8_0 0x425c00
// ?Unknown29@CGfxChatWin@@UAEXXZ
void CGfxChatWin::Unknown29()
{
    m_cTable.Unknown29();
    if (!m_cTable.m_bScrolled)
        m_bScrolled = false;
}

// FUNCTION: AOA_2_8_0 0x425c30
// ?Unknown30@CGfxChatWin@@UAEXXZ
void CGfxChatWin::Unknown30()
{
    m_cTable.Unknown30();
    if (m_cTable.m_bScrolled)
        m_bScrolled = true;
}

// FUNCTION: AOA_2_8_0 0x425c60
// ?Unknown31@CGfxChatWin@@UAEXXZ
void CGfxChatWin::Unknown31()
{
    m_cTable.Unknown31();
    if (!m_cTable.m_bScrolled)
        m_bScrolled = false;
}

// FUNCTION: AOA_2_8_0 0x425c90
// ?SetScrollLock@CGfxChatWin@@QAEX_N@Z
void CGfxChatWin::SetScrollLock(bool bOn)
{
    m_bScrollLock = bOn;
    int iFocused = -1;
    for (unsigned int i = 0; i < m_cPrivates.GetCount(); i++)
    {
        if (iFocused < 0 && m_cPrivates[i]->m_bFocused)
            iFocused = i;
        m_cPrivates[i]->SetKeepFocus(bOn);
    }
    if (iFocused < 0)
        KeepFocus(m_bScrollLock);
}

// FUNCTION: AOA_2_8_0 0x425d20
// ?ToggleScrollLock@CGfxChatWin@@QAEXXZ
void CGfxChatWin::ToggleScrollLock()
{
    SetScrollLock(!m_bScrollLock);
}

// FUNCTION: AOA_2_8_0 0x425dc0
// ?OnDrawState0@CGfxChatWin@@UAEXKPAVCGfxWinPart@@PAUtagRECT@@@Z
void CGfxChatWin::OnDrawState0(unsigned long dwTag, CGfxWinPart* pcSurface, RECT* prcClient)
{
    int iX = prcClient->left + 2;
    if (dwTag == m_cTable.m_cSlider.m_cThumb.GetTag())
        return;
    if (dwTag == m_cTable.m_cSlider.m_cUp.GetTag())
    {
        int iMid = prcClient->left + 2;
        pcSurface->DrawPixel(iX - 1, prcClient->top + 1, m_sBarDark.m_dwPacked);
        pcSurface->DrawPixel(iX + 1, prcClient->top + 1, m_sBarDark.m_dwPacked);
        pcSurface->DrawPixel(iX, prcClient->top + 1, m_sBarDark.m_dwPacked);
        pcSurface->DrawHLine(iMid - 1, prcClient->top + 2, 3, m_sBarDark.m_dwPacked);
    }
    else if (dwTag == m_cTable.m_cSlider.m_cDown.GetTag())
    {
        int iMid = prcClient->left + 2;
        pcSurface->DrawPixel(iX - 1, prcClient->bottom - 1, m_sBarDark.m_dwPacked);
        pcSurface->DrawPixel(iX + 1, prcClient->bottom - 1, m_sBarDark.m_dwPacked);
        pcSurface->DrawPixel(iX, prcClient->bottom - 1, m_sBarDark.m_dwPacked);
        pcSurface->DrawHLine(iMid - 1, prcClient->bottom - 2, 3, m_sBarDark.m_dwPacked);
    }
}

// FUNCTION: AOA_2_8_0 0x425ed0
// ?OnDrawState2@CGfxChatWin@@UAEXKPAVCGfxWinPart@@PAUtagRECT@@@Z
void CGfxChatWin::OnDrawState2(unsigned long dwTag, CGfxWinPart* pcSurface, RECT* prcClient)
{
    int iX = prcClient->left + 2;
    if (dwTag == m_cTable.m_cSlider.m_cThumb.GetTag())
    {
        int iLen = prcClient->bottom - prcClient->top + 1;
        pcSurface->DrawHLine(iX - 1, prcClient->top, 3, m_sBarEdge.m_dwPacked);
        pcSurface->DrawHLine(iX - 1, prcClient->bottom, 3, m_sBarEdge.m_dwPacked);
        iLen -= 2;
        pcSurface->DrawVLine(iX - 1, prcClient->top + 1, iLen, m_sBarLight.m_dwPacked);
        pcSurface->DrawVLine(iX + 1, prcClient->top + 1, iLen, m_sBarLight.m_dwPacked);
        pcSurface->DrawVLine(iX, prcClient->top + 1, iLen, m_sBarLight.m_dwPacked);
    }
    else if (dwTag == m_cTable.m_cSlider.m_cUp.GetTag())
    {
        int iMid = prcClient->left + 2;
        pcSurface->DrawPixel(iX - 1, prcClient->top + 1, m_sBarColor.m_dwPacked);
        pcSurface->DrawPixel(iX + 1, prcClient->top + 1, m_sBarColor.m_dwPacked);
        pcSurface->DrawPixel(iX, prcClient->top + 1, m_sBarLight.m_dwPacked);
        pcSurface->DrawHLine(iMid - 1, prcClient->top + 2, 3, m_sBarLight.m_dwPacked);
    }
    else if (dwTag == m_cTable.m_cSlider.m_cDown.GetTag())
    {
        int iMid = prcClient->left + 2;
        pcSurface->DrawPixel(iX - 1, prcClient->bottom - 1, m_sBarColor.m_dwPacked);
        pcSurface->DrawPixel(iX + 1, prcClient->bottom - 1, m_sBarColor.m_dwPacked);
        pcSurface->DrawPixel(iX, prcClient->bottom - 1, m_sBarLight.m_dwPacked);
        pcSurface->DrawHLine(iMid - 1, prcClient->bottom - 2, 3, m_sBarLight.m_dwPacked);
    }
}

// FUNCTION: AOA_2_8_0 0x426080
// ?OnDrawState1@CGfxChatWin@@UAEXKPAVCGfxWinPart@@PAUtagRECT@@@Z
void CGfxChatWin::OnDrawState1(unsigned long dwTag, CGfxWinPart* pcSurface, RECT* prcClient)
{
    int iX = prcClient->left + 2;
    if (dwTag == m_cTable.m_cSlider.m_cThumb.GetTag())
    {
        int iLen = prcClient->bottom - prcClient->top + 1;
        pcSurface->DrawHLine(iX - 1, prcClient->top, 3, m_sBarEdge.m_dwPacked);
        pcSurface->DrawHLine(iX - 1, prcClient->bottom, 3, m_sBarEdge.m_dwPacked);
        iLen -= 2;
        pcSurface->DrawVLine(iX - 1, prcClient->top + 1, iLen, m_sBarColor.m_dwPacked);
        pcSurface->DrawVLine(iX + 1, prcClient->top + 1, iLen, m_sBarColor.m_dwPacked);
        pcSurface->DrawVLine(iX, prcClient->top + 1, iLen, m_sBarColor.m_dwPacked);
    }
    else if (dwTag == m_cTable.m_cSlider.m_cUp.GetTag())
    {
        int iMid = prcClient->left + 2;
        pcSurface->DrawPixel(iX - 1, prcClient->top + 1, m_sBarDark.m_dwPacked);
        pcSurface->DrawPixel(iX + 1, prcClient->top + 1, m_sBarDark.m_dwPacked);
        pcSurface->DrawPixel(iX, prcClient->top + 1, m_sBarColor.m_dwPacked);
        pcSurface->DrawHLine(iMid - 1, prcClient->top + 2, 3, m_sBarColor.m_dwPacked);
        pcSurface->DrawHLine(iMid - 2, prcClient->bottom, 5, m_sBarColor.m_dwPacked);
    }
    else if (dwTag == m_cTable.m_cSlider.m_cDown.GetTag())
    {
        int iMid = prcClient->left + 2;
        pcSurface->DrawPixel(iX - 1, prcClient->bottom - 1, m_sBarDark.m_dwPacked);
        pcSurface->DrawPixel(iX + 1, prcClient->bottom - 1, m_sBarDark.m_dwPacked);
        pcSurface->DrawPixel(iX, prcClient->bottom - 1, m_sBarColor.m_dwPacked);
        pcSurface->DrawHLine(iMid - 1, prcClient->bottom - 2, 3, m_sBarColor.m_dwPacked);
        pcSurface->DrawHLine(iMid - 2, prcClient->top, 5, m_sBarColor.m_dwPacked);
    }
}

// TEMPLATE: AOA_2_8_0 0x426270
// ?Remove@?$CVarArray@VCStr@@@@QAEXJJ@Z
// FUNCTION: AOA_2_8_0 0x426380
// ??1CTargetFilter@@QAE@XZ

// FUNCTION: AOA_2_8_0 0x426420
// ?SetUnkad8@CGfxChatWin@@UAEX_N@Z
void CGfxChatWin::SetUnkad8(bool b)
{
    m_bUnkad8 = b;
}

// emitted here from headers
// FUNCTION: AOA_2_8_0 0x465b80
// ?OnClick@IGfxTableNotify@@UAEXKHHPAVCGameWndMgr@@@Z
