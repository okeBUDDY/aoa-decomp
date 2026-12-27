#line 2 "D:\\dv\\aoa\\src\\AoAClientCode\\CtrlCfgWin.cpp"
// AoAClientCode\CtrlCfgWin.cpp: the window that shows and changes what the keys
// and the joystick do.
#include "Str.hpp"
#include "WinTypes.hpp"
#include "CtrlCfgWin.hpp"
#include "KeyActions.hpp"
#include "AoAScene.h"
#include "DxSurface.hpp"
#include "GameWndMgr.hpp"
#include "AoAAssert.hpp"
#include "PlayerLoginInfo.hpp"

// FUNCTION: AOA_2_8_0 0x461cd0
// ??0CCtrlCfgWin@@QAE@XZ
CCtrlCfgWin::CCtrlCfgWin()
    : CGfxWin(NULL), m_cKeys(NULL), m_cStatus(NULL), m_cBlock(0), m_cRowBtns(true), m_cBtnBlock(0), m_cActions(true)
{
    m_pc3D = NULL;
    m_pcKeyMgr = NULL;
    m_uTextureID = 0;
    m_iTrack = 0;
    m_iThumb = 0;
    m_bShowHint = true;
    m_iGroup = 0;
    m_sTextColor.Set(0x7e, 0xa8, 0xf5);
    m_sListColor.Set(0x80, 0x80, 0x80);
    m_sDimColor = m_sTextColor;
    m_sDimColor.Scale(0.7f);
    m_sOnColor.Set(0x5d, 0x88, 0xce);
    m_sHintColor.Set(0x40, 0x5e, 0x8f);
    m_sOffColor.Set(0x46, 0x46, 0x46);
    m_sWarnColor.Set(0xff, 0, 0);
    m_uRows = 0;
    m_iFrame = 0;
    m_iRowBacks = 0;
    m_cBlock.Setup(1, 1, 0, 1);
    m_cBtnBlock.Setup(1, 1, 0, 1);
    SetCanActivate(true);
    Attach(this);
    m_cKeys.SetName("Key Table");
    AddChild(&m_cKeys, false);
    m_cKeys.MoveTo(100, 100);
    m_cKeys.SetDrawNotify(this);
    m_cKeys.AddListener(this, this);
    m_cStatus.SetName("Status Table");
    AddChild(&m_cStatus, false);
    m_cStatus.SetDrawNotify(this);
    m_cStatus.AddListener(this, this);
    AddChild(&m_cSlider, false);
    m_cSlider.AddListener(this, this);
    m_cKeys.SetSlider(&m_cSlider);
    AddChild(&m_cEdit, false);
    m_cEdit.Show(false);
    m_cEdit.m_bReadOnly = true;
    m_cEdit.AddListener(this, this);
    m_cEdit.m_bHidesUnfocused = true;
    m_cEdit.SetMargins(6, 3, 0, 0);
    CVarArray<SCtrlActionBtn>& rcActions = m_cActions;
    rcActions.SetSize(CTRLACTION_COUNT);
    for (unsigned int i = 0; i < rcActions.GetCount(); i++)
    {
        SCtrlActionBtn* psBtn = &m_cActions[i];
        psBtn->m_pcBtn = new CWinBtn(NULL);
        psBtn->m_pcBtn->SetTag(CTRLBTN_ACTION | i);
        AddChild(psBtn->m_pcBtn, true);
        psBtn->m_pcBtn->AddListener(this, this);
    }
    m_iHintRow = 0;
}

// SYNTHETIC: AOA_2_8_0 0x4622a0
// ??_GCCtrlCfgWin@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x462490
// ??1CCtrlCfgWin@@UAE@XZ
CCtrlCfgWin::~CCtrlCfgWin()
{
}

// FUNCTION: AOA_2_8_0 0x462810
// ?OnWinHover@CCtrlCfgWin@@UAEXPAUSWinRef@@_N@Z
void CCtrlCfgWin::OnWinHover(SWinRef* pcRef, bool bOn)
{
    if ((pcRef->m_dwTag & CTRLBTN_KIND) == CTRLBTN_GROUP)
    {
        int iBtn = pcRef->m_dwTag & 0xffff;
        SCtrlGroupBtn* psBtn = &m_cGroups[iBtn];
        SWinColor sColor;
        if (bOn)
        {
            if (iBtn == m_iGroup)
                return;
            sColor = m_sOnColor;
        }
        else if (iBtn == m_iGroup)
            sColor = m_sHintColor;
        else
            sColor = m_sOffColor;
        m_cText.SetColor(psBtn->m_iLine, &sColor);
    }
    else if ((pcRef->m_dwTag & CTRLBTN_KIND) == CTRLBTN_ACTION)
    {
        SCtrlActionBtn* psBtn = &m_cActions[pcRef->m_dwTag & 0xffff];
        if (bOn)
        {
            m_cBlock.SetColor(psBtn->m_iBlock, &SWinColor(0, 0xff, 0));
            m_cText.SetColor(psBtn->m_iLine, &m_sOnColor);
        }
        else
        {
            m_cBlock.SetColor(psBtn->m_iBlock, &SWinColor(0xff, 0xff, 0xff));
            m_cText.SetColor(psBtn->m_iLine, &m_sOffColor);
        }
    }
    else
    {
        SWinColor sColor;
        if (bOn)
            sColor.Set(0, 0xff, 0);
        else
            sColor.Set(0xff, 0xff, 0xff);
        if (pcRef->m_iId == m_cRowBtns[CTRLROW_DUPLICATE].m_pcBtn->GetId())
        {
            m_cBtnBlock.SetColor(m_cRowBtns[CTRLROW_DUPLICATE].m_iIcon, &sColor);
            m_cBtnBlock.SetColor(m_cRowBtns[CTRLROW_DUPLICATE].m_iBack, &sColor);
            if (bOn)
            {
                m_cStatus.SetCell(m_iHintRow, 0, "Duplicate Action (allowing multiple triggers for same action)", 0, NULL);
                return;
            }
        }
        else if (pcRef->m_iId == m_cRowBtns[CTRLROW_DELETE].m_pcBtn->GetId())
        {
            m_cBtnBlock.SetColor(m_cRowBtns[CTRLROW_DELETE].m_iIcon, &sColor);
            m_cBtnBlock.SetColor(m_cRowBtns[CTRLROW_DELETE].m_iBack, &sColor);
            if (bOn)
            {
                m_cStatus.SetCell(m_iHintRow, 0, "Delete Action (removes the action entry)", 0, NULL);
                return;
            }
        }
        else if (pcRef->m_iId == m_cRowBtns[CTRLROW_UNMAP].m_pcBtn->GetId())
        {
            m_cBtnBlock.SetColor(m_cRowBtns[CTRLROW_UNMAP].m_iIcon, &sColor);
            m_cBtnBlock.SetColor(m_cRowBtns[CTRLROW_UNMAP].m_iBack, &sColor);
            if (bOn)
            {
                m_cStatus.SetCell(m_iHintRow, 0, "Unmap Trigger (removes associated key combination)", 0, NULL);
                return;
            }
            m_cStatus.SetCell(m_iHintRow, 0, "", 0, NULL);
        }
        else if (pcRef->m_iId == m_cRowBtns[CTRLROW_DEFAULT].m_pcBtn->GetId())
        {
            m_cBtnBlock.SetColor(m_cRowBtns[CTRLROW_DEFAULT].m_iIcon, &sColor);
            m_cBtnBlock.SetColor(m_cRowBtns[CTRLROW_DEFAULT].m_iBack, &sColor);
            if (bOn)
            {
                m_cStatus.SetCell(m_iHintRow, 0, "Retore default mapping (game default)", 0, NULL);
                return;
            }
        }
        else
            return;
        m_cStatus.SetCell(m_iHintRow, 0, "", 0, NULL);
    }
}

// FUNCTION: AOA_2_8_0 0x462b20
// ?WinChangedVisibile@CCtrlCfgWin@@UAEXPAUSWinRef@@_N@Z
void CCtrlCfgWin::WinChangedVisibile(SWinRef* pcRef, bool bOn)
{
    if (pcRef->m_iId == GetId())
    {
        if (bOn && m_pcKeyMgr)
            m_pcKeyMgr->ShowGroup(1);
        m_cEdit.Show(false);
    }
    else if (pcRef->m_iId == m_cEdit.GetId() && !bOn)
        m_pcKeyMgr->SetHelpBox(NULL);
}

// FUNCTION: AOA_2_8_0 0x462b80
// ?OnPress@CCtrlCfgWin@@UAEXPAVCWinBtn@@_N1@Z
void CCtrlCfgWin::OnPress(CWinBtn* pcBtn, bool bDown, bool bInside)
{
    if ((pcBtn->GetTag() & CTRLBTN_KIND) == CTRLBTN_GROUP)
    {
        if (!bDown)
            return;
        int iBtn = pcBtn->GetTag() & 0xffff;
        SCtrlGroupBtn* psBtn = &m_cGroups[iBtn];
        if (iBtn == m_iGroup)
            return;
        SRect sLeft, sTop, sRight, sBottom;
        sLeft.SetPosSize(9, 0x55, 76, 6);
        sTop.SetPosSize(9, 0, 64, 6);
        sRight.SetPosSize(0x3c, 10, 6, 24);
        sBottom.SetPosSize(0x42, 10, -6, 24);
        m_cBlock.SetFrameTex(m_cGroups[m_iGroup].m_iBlock, &sLeft, &sTop, &sRight, &sBottom, 128, 128);
        sLeft.SetPosSize(9, 0x4e, 76, 6);
        sTop.SetPosSize(9, 0, 64, 6);
        sRight.SetPosSize(0x35, 10, 6, 24);
        sBottom.SetPosSize(0x3b, 10, -6, 24);
        m_cBlock.SetFrameTex(psBtn->m_iBlock, &sLeft, &sTop, &sRight, &sBottom, 128, 128);
        CWinBtn* pcOld = m_cGroups[m_iGroup].m_pcBtn;
        SRect sRect = pcOld->m_sWindow;
        sRect.top++;
        pcOld->SetRect(&sRect);
        pcOld = psBtn->m_pcBtn;
        sRect = pcOld->m_sWindow;
        sRect.top--;
        pcOld->SetRect(&sRect);
        m_cBlock.BringToFront(psBtn->m_iBlock);
        SWinColor sColor(0x46, 0x46, 0x46);
        for (int i = 0; i < (int)m_cGroups.GetCount(); i++)
        {
            if (i != iBtn)
                m_cText.SetColor(m_cGroups[i].m_iLine, &sColor);
        }
        sColor.Set(0x5d, 0x88, 0xce);
        m_cText.SetColor(psBtn->m_iLine, &sColor);
        m_pcKeyMgr->ShowGroup(psBtn->m_iGroup);
    }
    else if ((pcBtn->GetTag() & CTRLBTN_KIND) == CTRLBTN_ACTION)
    {
        int iBtn = pcBtn->GetTag() & 0xffff;
        SCtrlActionBtn* psBtn = &m_cActions[iBtn];
        if (iBtn == CTRLACTION_SAVE)
        {
            if (bDown)
            {
                m_cStatus.RemoveRows(0);
                g_pcScene->SaveKeymap(0);
                m_cText.SetColor(psBtn->m_iLine, &SWinColor(0, 0xff, 0));
                CStr cText;
                cText.Format("Keymap saved (.\\%s\\%s.kmp)...", g_cLoginInfo.GetName(), g_cLoginInfo.GetName());
                m_cStatus.SetCell(0, 0, cText, 0, &m_sTextColor);
            }
            else
                m_cText.SetColor(psBtn->m_iLine, bInside ? &m_sHintColor : &m_sOffColor);
        }
        else if (iBtn == CTRLACTION_DEFAULTS)
        {
            if (bDown)
            {
                m_cStatus.RemoveRows(0);
                m_pcKeyMgr->RestoreDefaults();
                m_cStatus.SetCell(0, 0, "Default mappings restored", 0, &m_sTextColor);
                m_pcKeyMgr->ShowGroup(m_cGroups[m_iGroup].m_iGroup);
            }
            else
                m_cText.SetColor(psBtn->m_iLine, bInside ? &m_sHintColor : &m_sOffColor);
        }
    }
    else if (bDown)
    {
        if (pcBtn->m_sRef.m_iId == m_cRowBtns[CTRLROW_DUPLICATE].m_pcBtn->GetId())
        {
            DuplicateKey(pcBtn->GetTag());
            m_cBtnBlock.SetColor(m_cRowBtns[CTRLROW_DUPLICATE].m_iIcon, &SWinColor(0xff, 0, 0));
            m_cBtnBlock.SetColor(m_cRowBtns[CTRLROW_DUPLICATE].m_iBack, &SWinColor(0xff, 0, 0));
        }
        else if (pcBtn->m_sRef.m_iId == m_cRowBtns[CTRLROW_DELETE].m_pcBtn->GetId())
        {
            DeleteKey(pcBtn->GetTag());
            m_cBtnBlock.SetColor(m_cRowBtns[CTRLROW_DELETE].m_iIcon, &SWinColor(0xff, 0, 0));
            m_cBtnBlock.SetColor(m_cRowBtns[CTRLROW_DELETE].m_iBack, &SWinColor(0xff, 0, 0));
        }
        else if (pcBtn->m_sRef.m_iId == m_cRowBtns[CTRLROW_UNMAP].m_pcBtn->GetId())
        {
            UnmapKey(pcBtn->GetTag());
            m_cBtnBlock.SetColor(m_cRowBtns[CTRLROW_UNMAP].m_iIcon, &SWinColor(0xff, 0, 0));
            m_cBtnBlock.SetColor(m_cRowBtns[CTRLROW_UNMAP].m_iBack, &SWinColor(0xff, 0, 0));
        }
        else if (pcBtn->m_sRef.m_iId == m_cRowBtns[CTRLROW_DEFAULT].m_pcBtn->GetId())
        {
            RestoreKey(pcBtn->GetTag());
            m_cBtnBlock.SetColor(m_cRowBtns[CTRLROW_DEFAULT].m_iIcon, &SWinColor(0xff, 0, 0));
            m_cBtnBlock.SetColor(m_cRowBtns[CTRLROW_DEFAULT].m_iBack, &SWinColor(0xff, 0, 0));
        }
    }
}

// FUNCTION: AOA_2_8_0 0x4631b0
// ?OnWinSized@CCtrlCfgWin@@UAEXPAUSWinRef@@PAUSRect@@1@Z
void CCtrlCfgWin::OnWinSized(SWinRef* pcRef, SRect* psWindow, SRect* psScreen)
{
    if (pcRef->m_iId == m_cKeys.GetId())
        Layout();
    else if ((pcRef->m_dwTag & CTRLBTN_KIND) == CTRLBTN_GROUP)
    {
        SCtrlGroupBtn* psBtn = &m_cGroups[pcRef->m_dwTag & 0xffff];
        m_cBlock.SetFrame(psBtn->m_iBlock, psScreen, &SWinPoint(6, 6));
        SRect sText;
        sText.SetPosSize(psScreen->left, psScreen->top + 6, psScreen->GetWidth() - 6, 17);
        sText.left += 9;
        sText.top++;
        m_cText.SetRect(psBtn->m_iLine, &sText);
    }
    else if (pcRef->m_iId != m_cEdit.GetId() && pcRef->m_iId == m_cSlider.GetId())
        m_cBlock.SetRect(m_iTrack, psScreen);
}

// FUNCTION: AOA_2_8_0 0x4632a0
// ?OnWinScreenMoved@CCtrlCfgWin@@UAEXPAUSWinRef@@PAUSRect@@@Z
void CCtrlCfgWin::OnWinScreenMoved(SWinRef* pcRef, SRect* psScreen)
{
    if (pcRef->m_iId == m_cKeys.GetId())
        Layout();
    else if (pcRef->m_iId == m_cSlider.GetId())
        m_cBlock.SetRect(m_iTrack, psScreen);
}

// FUNCTION: AOA_2_8_0 0x4632e0
// ?OnSlide@CCtrlCfgWin@@UAEXHHPAUSRect@@@Z
void CCtrlCfgWin::OnSlide(int iId, int iPos, SRect* psThumb)
{
    m_cEdit.Show(false);
    m_cBlock.SetFrame(m_iThumb, psThumb, &SWinPoint(3, 4));
    HideRowButtons();
}

// FUNCTION: AOA_2_8_0 0x463370
// ?OnKey@CCtrlCfgWin@@UAE_NPAVCKeyMgr@@@Z
bool CCtrlCfgWin::OnKey(CKeyMgr* pcKeyMgr)
{
    if (!m_bVisible)
        return false;
    if (CGfxWin::OnKey(pcKeyMgr))
        return true;
    bool bUsed = false;
    if (pcKeyMgr->m_bKeyDown)
    {
        if (m_cEdit.m_bVisible)
        {
            bUsed = true;
            switch (pcKeyMgr->m_byLastChar)
            {
            case '\r':
                OnEnter(m_cEdit.GetId(), &m_cEdit.m_cText);
                break;
            case 0x1b:
                m_cEdit.Show(false);
                break;
            }
        }
        else if (pcKeyMgr->m_byLastChar == 0x1b)
            g_pcScene->SaveKeymap(0);
    }
    return bUsed;
}

// FUNCTION: AOA_2_8_0 0x463420
// ?OnEnter@CCtrlCfgWin@@UAEXHPAVCStr@@@Z
void CCtrlCfgWin::OnEnter(int iId, CStr* pcText)
{
    CKeyInfo cKey(0);
    if (m_pcKeyMgr->TextToKey(pcText, &cKey))
    {
        m_pcKeyMgr->BindKey(m_cEdit.GetTag(), &cKey);
        CVarArray<CKeyInfo*> cSame(true);
        int iSame = m_pcKeyMgr->FindSame(&cKey, 7, &cSame);
        if (iSame > 1)
        {
            m_cStatus.SetCell(0, 0, "...", 0, &m_sTextColor);
            m_cStatus.RemoveRows(1);
            CStr cText;
            cText.Format("Multiple Trigger Asignments (%s):", pcText->Str());
            m_cStatus.SetCell(1, 0, cText, 0, &m_sTextColor);
            for (int i = 0; i < iSame; i++)
                m_cStatus.SetCell(i + 2, 0, cSame[i]->m_sData.acDesc, 0, &m_sListColor);
        }
        else
        {
            int iRow = m_cKeys.FindRow(1, m_cEdit.GetTag());
            SWinTableCell* pcCell = m_cKeys.FindCell(iRow, 0);
            if (pcCell)
            {
                CStr cText;
                cText.Format("Trigger changed (%s) : %s", pcCell->m_cText.Str(), pcText->Str());
                m_cStatus.SetCell(0, 0, cText, 0, &m_sTextColor);
                m_cStatus.SetCell(1, 0, NULL, 0, &m_sDimColor);
            }
        }
        m_cEdit.Show(false);
    }
}

// FUNCTION: AOA_2_8_0 0x4636a0
// ?OnHover@CCtrlCfgWin@@UAEXHHPAUSWinTableCell@@_N@Z
void CCtrlCfgWin::OnHover(int iId, int iRow, SWinTableCell* pcCell, bool bOn)
{
    if (iRow >= 0 && !m_cEdit.m_bVisible)
    {
        int iIndex = pcCell->m_pcRow->m_iIndex;
        if (iId == m_cKeys.GetId())
        {
            PlaceRowButtons(iIndex);
            bool bShow = false;
            for (unsigned int i = 0; i < m_cRowBtns.GetCount(); i++)
            {
                switch (i)
                {
                case CTRLROW_UNMAP:
                case CTRLROW_DEFAULT:
                    bShow = pcCell->m_iCol == 1 && bOn;
                    break;
                case CTRLROW_DELETE:
                    bShow = pcCell->m_iCol == 0 && bOn;
                    break;
                case CTRLROW_DUPLICATE:
                    bShow = pcCell->m_iCol == 0 && bOn;
                    break;
                }
                m_cRowBtns[i].m_pcBtn->Show(bShow);
                if (bShow)
                {
                    m_cRowBtns[i].m_pcBtn->SetTag(iIndex);
                    m_cBtnBlock.Show(m_cRowBtns[i].m_iBack);
                    m_cBtnBlock.Show(m_cRowBtns[i].m_iIcon);
                }
                else
                {
                    m_cBtnBlock.Hide(m_cRowBtns[i].m_iBack);
                    m_cBtnBlock.Hide(m_cRowBtns[i].m_iIcon);
                }
            }
        }
    }
    else if (iRow == -2)
        HideRowButtons();
}

// FUNCTION: AOA_2_8_0 0x463840
// ?OnClick@CCtrlCfgWin@@UAEXHHPAUSWinTableCell@@PAVCGameWndMgr@@@Z
void CCtrlCfgWin::OnClick(int iId, int iRow, SWinTableCell* pcCell, CGameWndMgr* pcMouse)
{
    if (iId == m_cKeys.GetId() && pcCell->m_iCol == 1)
    {
        if (pcMouse->m_sLeft.m_bPressed)
        {
            if (m_cEdit.m_bVisible)
                m_cEdit.OnChar('\r');
            HideRowButtons();
            m_cEdit.Show(true);
            m_cEdit.Clear();
            SRect* psScreenRect = &pcCell->m_sScreen;
#line 613
            AOA_ASSERT(psScreenRect);
            SRect sRect = *psScreenRect;
            sRect.top += 2;
            m_cEdit.SetRect(&sRect);
            m_cEdit.SetTag(pcCell->m_dwData);
            m_pcKeyMgr->SetHelpBox(&m_cEdit);
            if (m_bShowHint)
            {
                m_cStatus.SetCell(0, 0, "Hint: You must hit the <Enter> key to apply a change or <Esc> to discard a change.", 0, &m_sWarnColor);
                m_bShowHint = false;
            }
        }
        else if (pcMouse->m_sRight.m_bPressed)
            m_cEdit.Show(false);
    }
}

// FUNCTION: AOA_2_8_0 0x4639a0
// ?Setup@CCtrlCfgWin@@QAEXPAVCDx3DSurface@@@Z
void CCtrlCfgWin::Setup(CDx3DSurface* pc3D)
{
    m_pc3D = pc3D;
    m_uTextureID = g_pcGfx->GetImageMgr()->Load("ctrlcfg1.tga", 0, 0, 0);
#line 642
    AOA_ASSERT(m_uTextureID);
    m_cText.Setup(g_pcGfx);
    m_cEdit.Setup(g_pcGfx, m_uTextureID, &SRect(0x70, 0x70, 0x7f, 0x7f), &SWinPoint(128, 128));
    m_cEdit.SetColors(&SWinColor(0xff, 0xff, 0xff), &SWinColor(0x80, 0x80, 0x80));

    int iWidth = pc3D->m_pTarget->m_dwSurfWidth;
    int iHeight = pc3D->m_pTarget->m_dwSurfHeight;
    SRect sKeys;
    sKeys.bottom = iWidth * 250 / 1024;
    int iActionWidth = iWidth * 535 / 1024;

    SRect sTopLeft, sBottomLeft, sTopRight, sBottomRight, sTop, sBottom, sLeft, sRight;
    sTopLeft.SetPosSize(0, 0, 8, 8);
    sBottomLeft.SetPosSize(0, 0x4a, 8, 8);
    sTopRight.SetPosSize(8, 0, -8, 8);
    sBottomRight.SetPosSize(8, 0x4a, -8, 8);
    sTop.SetPosSize(9, 0, 64, 8);
    sBottom.SetPosSize(9, 8, 64, -8);
    sLeft.SetPosSize(0, 9, 8, 64);
    sRight.SetPosSize(8, 9, -8, 64);
    m_iFrame = m_cBlock.AddFrame(8, 0);
    m_cBlock.SetFrameTex(m_iFrame, &sTopLeft, &sBottomLeft, &sTopRight, &sBottomRight, &sTop, &sBottom,
        &sLeft, &sRight, 128, 128);

    SRect sRect;
    sKeys.Set(2, 0x5e, iWidth - 0x15, iHeight - sKeys.bottom - 0x56);
    sRect = sKeys;
    m_uRows = (sRect.bottom - 13) / 30;
    sRect.bottom = m_uRows * 30 + 0x68;
    m_cKeys.SetMargins(8, 8, 8, 8);
    m_cKeys.SetRect(&sRect);

    sRect.top = sRect.bottom + 5;
    sRect.bottom = iHeight - (iWidth * 55 >> 10);
    sRect.left += 8;
    sRect.right = sRect.left + (iWidth * 630 >> 10);
    m_cStatus.SetRect(&sRect);
    int iBlock = m_cBlock.AddRects(1, 0);
    m_cBlock.SetRect(iBlock, &sRect);
    m_cBlock.SetColor(iBlock, &SWinColor(0x80, 0x80, 0x80));
    SRect sTex;
    sTex.SetPosSize(13, 0x29, 17, 15);
    m_cBlock.SetTex(iBlock, &sTex, 128, 128);
    m_cStatus.SetMargins(5, 5, 5, 5);
    m_cStatus.SetRowGap(3);
    m_cStatus.AddColumn("Messages", sRect.GetWidth(), 0);
    m_cStatus.SetCell(0, 0, "Hint: Left click over 'Trigger' item to change mapping.", 0, &m_sWarnColor);
    m_iHintRow = m_cStatus.GetLinesInView() - 1;
    m_cStatus.SetCell(m_iHintRow, 0, NULL, 0, &m_sHintColor);

    iBlock = m_cBlock.AddRects(1, 0);
    sRect.left = sRect.right + 10;
    sRect.right = m_cKeys.m_sScreen.right - 8;
    m_cBlock.SetRect(iBlock, &sRect);
    m_cBlock.SetTex(iBlock, &sTex, 128, 128);
    m_cBlock.SetColor(iBlock, &SWinColor(0x5a, 0x5a, 0x5a));

    SRect sMiddle;
    SCtrlActionBtn* psBtn = &m_cActions[CTRLACTION_DEFAULTS];
    psBtn->m_iBlock = m_cBlock.AddFrame(3, 0);
    sMiddle.SetPosSize(0x5c, 0x26, 31, 31);
    sLeft.SetPosSize(0x3c, 0x26, 9, 31);
    sRight.SetPosSize(0x47, 0x26, 9, 31);
    m_cBlock.SetFrameTex(psBtn->m_iBlock, &sMiddle, &sLeft, &sRight, 128, 128);
    psBtn->m_iLine = m_cText.Add("Restore Defaults", 0, 5, NULL, &m_sOffColor);
    SWinPoint sSize;
    sSize.Set(m_cText.GetSize(psBtn->m_iLine)->x, m_cText.GetSize(psBtn->m_iLine)->y);
    int iBtnWidth = sSize.x + 28;
    psBtn->m_iWidth = iBtnWidth;
    // an old variable takes the left edge: a new one would swap the operands of the width sum
    iBlock = m_cKeys.m_sWindow.right - iBtnWidth - 15;
    sRect.SetPosSize(iBlock, m_cKeys.m_sWindow.bottom + 10, iBtnWidth, 31);
    psBtn->m_pcBtn->SetRect(&sRect);
    m_cBlock.SetFrame(psBtn->m_iBlock, &sRect, &SWinPoint(9, 9));
    sRect.left += 14;
    sRect.top += 8;
    m_cText.SetRect(psBtn->m_iLine, &sRect);

    psBtn = &m_cActions[CTRLACTION_SAVE];
    psBtn->m_iBlock = m_cBlock.AddFrame(3, 0);
    m_cBlock.SetFrameTex(psBtn->m_iBlock, &sMiddle, &sLeft, &sRight, 128, 128);
    psBtn->m_iLine = m_cText.Add("Save Changes", 0, 5, NULL, &m_sOffColor);
    sSize.Set(m_cText.GetSize(psBtn->m_iLine)->x, m_cText.GetSize(psBtn->m_iLine)->y);
    iBtnWidth = sSize.x + 28;
    psBtn->m_iWidth = iBtnWidth;
    sRect.SetPosSize(m_cKeys.m_sWindow.right - iBtnWidth - 15, sRect.bottom + 5, iBtnWidth, 31);
    psBtn->m_pcBtn->SetRect(&sRect);
    m_cBlock.SetFrame(psBtn->m_iBlock, &sRect, &SWinPoint(9, 9));
    sRect.left += 14;
    sRect.top += 8;
    m_cText.SetRect(psBtn->m_iLine, &sRect);

    m_iRowBacks = m_cBlock.AddRects(m_uRows * 3, 0);
    m_cSlider.SetPage(m_uRows);
    SRect sTex1, sTex2, sTex3;
    sTex1.SetPosSize(10, 10, 31, 24);
    sTex2.SetPosSize(0x28, 10, -29, 24);
    sTex3.SetPosSize(0x2a, 10, 10, 24);
    int iLeftBack = m_iRowBacks;
    int iMidBack = m_iRowBacks + m_uRows;
    int iRightBack = m_iRowBacks + m_uRows * 2;
    unsigned int i;
    for (i = 0; i < m_uRows; i++)
    {
        m_cBlock.SetTex(iLeftBack + i, &sTex1, 128, 128);
        m_cBlock.SetTex(iMidBack + i, &sTex2, 128, 128);
        m_cBlock.SetTex(iRightBack + i, &sTex3, 128, 128);
    }

    sRect.SetPosSize(iWidth * 38 >> 10, iWidth * 27 >> 10, 100, 24);
    m_cText.Add("Actions", 0, 4, &sRect, &m_sTextColor);
    sRect.top = sRect.bottom;
    sRect.bottom += 16;
    sRect.right = sRect.left + 256;
    m_cText.Add("(description of event triggered by input)", 0, 2, &sRect, &SWinColor(0x40, 0x40, 0x53));
    sRect.SetPosSize((iWidth * 19 >> 10) + m_cKeys.m_sScreen.left + iActionWidth + 13, iWidth * 27 >> 10, 100, 24);
    m_cText.Add("Triggers", 0, 4, &sRect, &m_sTextColor);
    sRect.top = sRect.bottom;
    sRect.bottom += 16;
    sRect.right = sRect.left + 256;
    m_cText.Add("(input combination keys/joystick)", 0, 2, &sRect, &SWinColor(0x40, 0x40, 0x53));

    int iIndent = iWidth * 12 >> 10;
    m_cKeys.AddColumn("Action", iActionWidth, 0);
    m_cKeys.SetColumnIndent(0, iIndent);
    m_cKeys.SetColumnColor(0, &SWinColor(0xbe, 0xc8, 0xb2));
    m_cKeys.AddColumn("Trigger", m_cKeys.m_sInner.right - m_cKeys.m_sInner.left - iActionWidth - 69, 1);
    m_cKeys.SetColumnHover(1, true);
    m_cKeys.SetColumnIndent(1, iIndent);
    m_cKeys.SetColumnColor(1, &SWinColor(0xbc, 0x9f, 0x81));
    m_cKeys.SetRowHeight(24);
    m_cKeys.SetRowGap(6);
    m_cKeys.m_iTextY = 5;

    m_iTrack = m_cBlock.AddRects(1, 0);
    sTex1.SetPosSize(0x25, 0x29, 16, 16);
    m_cBlock.SetTex(m_iTrack, &sTex1, 128, 128);
    m_iThumb = m_cBlock.AddFrame(8, 0);
    sTopLeft.SetPosSize(0x5c, 0, 3, 4);
    sBottomLeft.SetPosSize(0x5c, 0x1b, 3, 4);
    sTopRight.SetPosSize(0x67, 0, 3, 4);
    sBottomRight.SetPosSize(0x67, 0x1b, 3, 4);
    sTop.SetPosSize(0x5f, 0, 8, 4);
    sBottom.SetPosSize(0x5f, 0x1b, 8, 4);
    sLeft.SetPosSize(0x5c, 4, 3, 23);
    sRight.SetPosSize(0x67, 4, 3, 23);
    m_cBlock.SetFrameTex(m_iThumb, &sTopLeft, &sBottomLeft, &sTopRight, &sBottomRight, &sTop, &sBottom,
        &sLeft, &sRight, 128, 128);
    Layout();

    AddGroup("Movement", KEYGROUP_MOVEMENT);
    AddGroup("Weapons", KEYGROUP_WEAPONS);
    AddGroup("Targetting", KEYGROUP_TARGETING);
    AddGroup("Communication", KEYGROUP_COMM);
    AddGroup("Other", KEYGROUP_DISPLAY | KEYGROUP_OTHER);
    m_cBlock.BringToFront(m_cGroups[0].m_iBlock);

    CKeyMgr* pcKeyMgr = g_pcScene->m_pcKeyMgr;
#line 1227
    AOA_ASSERT(pcKeyMgr);
    m_pcKeyMgr = pcKeyMgr;
    pcKeyMgr->AddView(this);
    pcKeyMgr->ShowGroup(1);

    m_cRowBtns.SetSize(CTRLROW_COUNT);
    for (i = 0; i < m_cRowBtns.GetCount(); i++)
    {
        SCtrlRowBtn* psRowBtn = &m_cRowBtns[i];
        psRowBtn->SetRects(m_cBtnBlock.AddRects(2, 0));
        psRowBtn->m_iIndex = i;
        psRowBtn->m_pcBtn = new CWinBtn(NULL);
        AddChild(psRowBtn->m_pcBtn, true);
        psRowBtn->m_pcBtn->AddListener(this, this);
        psRowBtn->m_pcBtn->Show(false);
        sTex.SetPosSize(0x12, 0x70, 22, 15);
        m_cBtnBlock.SetTex(psRowBtn->m_iBack, &sTex, 128, 128);
        sTex.SetPosSize(i * 12 + 0x29, 0x70, 11, 15);
        m_cBtnBlock.SetTex(psRowBtn->m_iIcon, &sTex, 128, 128);
    }
}

// FUNCTION: AOA_2_8_0 0x4648e0
// ?AddGroup@CCtrlCfgWin@@QAEXPBDH@Z
void CCtrlCfgWin::AddGroup(const char* pcText, int iGroup)
{
    int iX = 2;
    for (unsigned int i = 0; i < m_cGroups.GetCount(); i++)
        iX += m_cGroups[i].m_iWidth - 5;
    int iBtn = m_cGroups.Add(1, NULL);
    SCtrlGroupBtn* psBtn = &m_cGroups[iBtn];
    psBtn->m_iGroup = iGroup;
    psBtn->m_iBlock = m_cBlock.AddFrame(4, 0);
    SWinColor sColor(0xd2, 0xb1, 0x8f);
    int iOn = 1;
    int iTexX = 0x35;
    int iTexY = 0x4e;
    if (iBtn > 0)
    {
        iTexX = 0x3c;
        iTexY = 0x55;
        sColor.Set(0x46, 0x46, 0x46);
        iOn = 0;
    }
    SRect sLeft, sTop, sRight, sBottom;
    sLeft.SetPosSize(9, iTexY, 76, 6);
    sTop.SetPosSize(9, 0, 64, 6);
    sRight.SetPosSize(iTexX, 10, 6, 24);
    sBottom.SetPosSize(iTexX + 6, 10, -6, 24);
    m_cBlock.SetFrameTex(psBtn->m_iBlock, &sLeft, &sTop, &sRight, &sBottom, 128, 128);
    int iLine = m_cText.Add(pcText, 0, 0, NULL, &sColor);
    psBtn->m_iLine = iLine;
    SWinPoint* psSize = m_cText.GetSize(iLine);
    psBtn->m_iWidth = 80;
    if (psSize)
        psBtn->m_iWidth = psSize->x + 16;
    SRect sRect;
    m_cKeys.GetInnerScreenRect(&sRect);
    sRect.left += iX;
    sRect.right = sRect.left + psBtn->m_iWidth;
    sRect.bottom = sRect.top - 1;
    sRect.top = sRect.bottom - iOn - 24;
    CWinBtn* pcBtn = new CWinBtn(NULL);
    psBtn->m_pcBtn = pcBtn;
    AddChild(pcBtn, true);
    pcBtn->SetTag(CTRLBTN_GROUP | iBtn);
    pcBtn->AddListener(this, this);
    pcBtn->Show(true);
    pcBtn->SetRect(&sRect);
}

// FUNCTION: AOA_2_8_0 0x464c40
// ?PlaceRowButtons@CCtrlCfgWin@@QAEXH@Z
void CCtrlCfgWin::PlaceRowButtons(int iRow)
{
    SRect* psAction = m_cKeys.GetCellRect(iRow, 0);
    if (!psAction)
        return;
    SRect* psTrigger = m_cKeys.GetCellRect(iRow, 1);
    if (!psTrigger)
        return;
    for (unsigned int i = 0; i < m_cRowBtns.GetCount(); i++)
    {
        SCtrlRowBtn* psBtn = &m_cRowBtns[i];
        int iX;
        switch (i)
        {
        case CTRLROW_UNMAP:
            iX = psTrigger->right - 25;
            break;
        case CTRLROW_DEFAULT:
            iX = psTrigger->right - 50;
            break;
        case CTRLROW_DELETE:
            iX = psAction->right - 35;
            break;
        case CTRLROW_DUPLICATE:
            iX = psAction->right - 60;
            break;
        }
        SRect sRect;
        sRect.left = iX;
        sRect.top = psAction->top + 4;
        sRect.right = sRect.left + 21;
        sRect.bottom = sRect.top + 14;
        psBtn->m_pcBtn->SetRect(&sRect);
        m_cBtnBlock.SetRect(psBtn->m_iBack, &sRect);
        sRect.left += 5;
        sRect.right = sRect.left + 10;
        sRect.bottom = sRect.top + 14;
        m_cBtnBlock.SetRect(psBtn->m_iIcon, &sRect);
    }
}

// FUNCTION: AOA_2_8_0 0x464d80
// ?DuplicateKey@CCtrlCfgWin@@QAEXH@Z
void CCtrlCfgWin::DuplicateKey(int iRow)
{
    unsigned long uAction = m_cKeys.GetCellData(iRow, 0);
#line 967
    AOA_ASSERT(uAction);
    CKeyInfo cKey(0);
    cKey.m_sData.sDevice = uAction;
    CStr* pcDesc = (CStr*)m_cKeys.FindCell(iRow, 0);
#line 972
    AOA_ASSERT(pcDesc);
    cKey.SetDescription(*pcDesc);
    if (!m_pcKeyMgr->AddKey(cKey))
    {
        if (m_pcKeyMgr->Find(cKey, 0xf))
            m_cStatus.SetCell(0, 0, "Unmapped Action already exists.", 0, &m_sTextColor);
        else
            m_cStatus.SetCell(0, 0, "Unable to duplicate action.", 0, &m_sTextColor);
        return;
    }
    m_cStatus.SetCell(0, 0, "Action duplicated.", 0, &m_sTextColor);
    m_cStatus.SetCell(1, 0, NULL, 0, &m_sDimColor);
}

// FUNCTION: AOA_2_8_0 0x464f20
// ?DeleteKey@CCtrlCfgWin@@QAEXH@Z
void CCtrlCfgWin::DeleteKey(int iRow)
{
    unsigned long uAction = m_cKeys.GetCellData(iRow, 0);
#line 998
    AOA_ASSERT(uAction);
    int iKeyId = m_cKeys.GetCellData(iRow, 1);
    CKeyInfo* pcKey = m_pcKeyMgr->FindById(iKeyId);
    if (pcKey)
    {
        if (m_pcKeyMgr->FindSame(pcKey, 8, NULL) > 1)
        {
            CStr* pcDesc = (CStr*)m_cKeys.FindCell(iRow, 0);
#line 1009
            AOA_ASSERT(pcDesc);
            CStr cText;
            cText.Format("Key Deleted (%s)", pcDesc->Str());
            m_pcKeyMgr->RemoveKey(pcKey);
            m_cStatus.SetCell(0, 0, cText, 0, &m_sTextColor);
        }
        else
            m_cStatus.SetCell(0, 0, "Cannot remove only key (at least one Action must exist for each item)", 0, &m_sTextColor);
        m_cStatus.SetCell(1, 0, NULL, 0, &m_sDimColor);
    }
}

// FUNCTION: AOA_2_8_0 0x4650b0
// ?UnmapKey@CCtrlCfgWin@@QAEXH@Z
void CCtrlCfgWin::UnmapKey(int iRow)
{
    unsigned long uAction = m_cKeys.GetCellData(iRow, 0);
#line 1027
    AOA_ASSERT(uAction);
    int iKeyId = m_cKeys.GetCellData(iRow, 1);
    CKeyInfo* pcKey = m_pcKeyMgr->FindById(iKeyId);
    if (pcKey)
    {
        m_pcKeyMgr->UnmapKey(pcKey);
        CStr* pcDesc = (CStr*)m_cKeys.FindCell(iRow, 0);
#line 1037
        AOA_ASSERT(pcDesc);
        CStr cText;
        cText.Format("Action mapping removed (%s)", pcDesc->Str());
        m_cStatus.SetCell(0, 0, cText, 0, &m_sTextColor);
        m_cStatus.SetCell(1, 0, NULL, 0, &m_sDimColor);
    }
}

// FUNCTION: AOA_2_8_0 0x465200
// ?RestoreKey@CCtrlCfgWin@@QAEXH@Z
void CCtrlCfgWin::RestoreKey(int iRow)
{
    unsigned long uAction = m_cKeys.GetCellData(iRow, 0);
#line 1048
    AOA_ASSERT(uAction);
    int iKeyId = m_cKeys.GetCellData(iRow, 1);
    CStr* pcDesc = (CStr*)m_cKeys.FindCell(iRow, 0);
#line 1052
    AOA_ASSERT(pcDesc);
    if (m_pcKeyMgr->BindKey(uAction, iKeyId))
    {
        CStr cText;
        cText.Format("Default keymap restored (%s)", pcDesc->Str());
        m_cStatus.SetCell(0, 0, cText, 0, &m_sTextColor);
    }
    else
    {
        CStr cText;
        cText.Format("Unable to restore keymap (%s)", pcDesc->Str());
        m_cStatus.SetCell(0, 0, cText, 0, &m_sTextColor);
    }
}

// FUNCTION: AOA_2_8_0 0x4653a0
// ?Layout@CCtrlCfgWin@@QAEXXZ
void CCtrlCfgWin::Layout()
{
    SRect sRow, sTrigger, sButtons;
    SRect sScreen = m_cKeys.m_sScreen;
    m_cBlock.SetFrame(m_iFrame, &sScreen, &SWinPoint(8, 8));
    SWinTableCol* pcCol = m_cKeys.GetColumn(0, false);
    if (pcCol)
    {
        (RECT&)sRow = (RECT&)sScreen;
        sRow.left += 8;
        sRow.SetWidth(pcCol->m_iWidth - 12);
        sRow.top += 8;
        sRow.SetHeight(25);
        int iBack1 = m_iRowBacks;
        int iBack2 = m_iRowBacks + m_uRows;
        int iBack3 = m_iRowBacks + m_uRows * 2;
        for (unsigned int i = 0; i < m_uRows; i++)
        {
            sTrigger = sRow;
            sButtons = sRow;
            sTrigger.left = sRow.right + 10;
            sTrigger.right = sScreen.right - 68;
            sButtons.left = sTrigger.right + 1;
            sButtons.right = sScreen.right - 8;
            m_cBlock.SetRect(iBack1 + i, &sRow);
            m_cBlock.SetRect(iBack2 + i, &sTrigger);
            m_cBlock.SetRect(iBack3 + i, &sButtons);
            sRow.top += 30;
            sRow.bottom += 30;
        }
        m_cSlider.MoveTo(sScreen.right + 1, sScreen.top + 8);
        m_cSlider.SetSize(17, sScreen.bottom - sScreen.top - 15);
    }
}

// FUNCTION: AOA_2_8_0 0x465560
// ?UpdateTables@CCtrlCfgWin@@QAEXPAUSView@CDx7Api@@@Z
void CCtrlCfgWin::UpdateTables(CDx7Api::SView* pView)
{
    m_cKeys.Update();
    m_cStatus.Update();
}

// FUNCTION: AOA_2_8_0 0x465590
// ?OnDrawCell@CCtrlCfgWin@@UAEXHPAUSWinTableDraw@@@Z
void CCtrlCfgWin::OnDrawCell(int iId, SWinTableDraw* psDraw)
{
    if (iId == m_cKeys.GetId())
    {
        unsigned long dwId = (psDraw->m_iLine << 16) | psDraw->m_iCol | CTRLTEXT_KEY;
        int iLine = m_cText.FindId(dwId);
        if (psDraw->m_uDirty & TABLE_DIRTY_TEXT)
        {
            m_cEdit.Show(false);
            m_cText.Remove(iLine);
            m_cText.Add(psDraw->m_pcCell->m_cText.Str(), dwId, 5, &psDraw->m_sScreen, psDraw->m_psColor);
        }
        else
        {
            if (psDraw->m_uDirty & TABLE_DIRTY_MOVED)
                m_cText.SetRect(iLine, &psDraw->m_sScreen);
            if ((psDraw->m_uDirty & TABLE_DIRTY_COLOR) && psDraw->m_psColor)
                m_cText.SetColor(iLine, psDraw->m_psColor);
        }
    }
    else if (iId == m_cStatus.GetId())
    {
        unsigned long dwId = psDraw->m_iLine | CTRLBTN_GROUP;
        int iLine = m_cText.FindId(dwId);
        if (psDraw->m_uDirty & TABLE_DIRTY_TEXT)
        {
            m_cText.Remove(iLine);
            m_cText.Add(psDraw->m_pcCell->m_cText.Str(), dwId, 5, &psDraw->m_sScreen, psDraw->m_psColor);
        }
        else
        {
            if (psDraw->m_uDirty & TABLE_DIRTY_MOVED)
                m_cText.SetRect(iLine, &psDraw->m_sScreen);
            if ((psDraw->m_uDirty & TABLE_DIRTY_COLOR) && psDraw->m_psColor)
                m_cText.SetColor(iLine, psDraw->m_psColor);
        }
    }
}

void CCtrlCfgWin::OnDrawn(int iId, int iLines)
{
}

// FUNCTION: AOA_2_8_0 0x465710
// ?OnLinesChanged@CCtrlCfgWin@@UAEXHHH@Z
void CCtrlCfgWin::OnLinesChanged(int iId, int iLines, int iOldLines)
{
    if (iLines >= iOldLines)
        return;
    if (iId == m_cKeys.GetId())
    {
        for (int i = iLines; i < iOldLines; i++)
        {
            unsigned long dwId = (i << 16) | CTRLTEXT_KEY;
            m_cText.RemoveId(dwId);
            m_cText.RemoveId(dwId | 1);
        }
    }
    else if (iId == m_cStatus.GetId())
    {
        for (int i = iLines; i < iOldLines; i++)
            m_cText.RemoveId(i | CTRLBTN_GROUP);
    }
}

// FUNCTION: AOA_2_8_0 0x465790
// ?OnKeyAdded@CCtrlCfgWin@@UAEXPAVCKeyInfo@@H@Z
void CCtrlCfgWin::OnKeyAdded(CKeyInfo* pcKey, int iArg)
{
    int iRow = m_cKeys.FindRow(0, pcKey->GetAction());
    if (iRow >= 0)
        iRow = m_cKeys.InsertRow(iRow + 1, pcKey->m_sData.acDesc, pcKey->GetAction(), NULL);
    else
        iRow = m_cKeys.AddRow(pcKey->m_sData.acDesc, pcKey->GetAction(), NULL);
    CStr cText;
    m_pcKeyMgr->DescribeHeldKeys(&cText, pcKey);
    m_cKeys.SetCell(iRow, 1, cText, pcKey->GetId(), NULL);
    m_cSlider.Grow(1);
}

// FUNCTION: AOA_2_8_0 0x465880
// ?OnKeyRemoved@CCtrlCfgWin@@UAEXPAVCKeyInfo@@@Z
void CCtrlCfgWin::OnKeyRemoved(CKeyInfo* pcKey)
{
    int iRow = m_cKeys.FindRow(1, pcKey->GetId());
    if (iRow >= 0)
    {
        m_cKeys.RemoveRow(iRow);
        m_cSlider.Grow(-1);
        HideRowButtons();
    }
}

// FUNCTION: AOA_2_8_0 0x465900
// ?OnKeyChanged@CCtrlCfgWin@@UAEXPAVCKeyInfo@@H@Z
void CCtrlCfgWin::OnKeyChanged(CKeyInfo* pcKey, int iArg)
{
    int iRow = m_cKeys.FindRow(1, pcKey->GetId());
    if (iRow >= 0)
    {
        CStr cText;
        m_pcKeyMgr->DescribeHeldKeys(&cText, pcKey);
        m_cKeys.SetCell(iRow, 1, cText.Str(), pcKey->GetId(), NULL);
        m_cStatus.RemoveRows(1);
    }
}

// FUNCTION: AOA_2_8_0 0x4659c0
// ?OnGroup@CCtrlCfgWin@@UAEXH@Z
void CCtrlCfgWin::OnGroup(int iGroup)
{
    for (unsigned int i = 0; i < m_cGroups.GetCount(); i++)
    {
        if (m_cGroups[i].m_iGroup == iGroup)
        {
            m_iGroup = i;
            break;
        }
    }
    m_cSlider.SetRange(0, 0);
    m_cKeys.RemoveRows(0);
}

// FUNCTION: AOA_2_8_0 0x465a10
// ?Draw@CCtrlCfgWin@@QAEXPAUIDirect3DDevice7@@_N@Z
void CCtrlCfgWin::Draw(IDirect3DDevice7* piDevice, bool bScene)
{
    if (!m_bVisible)
        return;
    CDxStageStates* pcStages = &m_pc3D->m_cStageStates;
    CDxRenderStates* pcStates = &g_pcGfx->m_c3DSurface.m_cRenderStates;
    g_pcGfx->GetImageMgr()->UnbindAll();
    pcStages->Set(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
    pcStages->Set(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
    pcStages->Set(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
    pcStages->Set(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
    pcStages->Set(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
    pcStages->Set(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
    pcStages->Set(0, D3DTSS_MINFILTER, D3DTFN_POINT);
    pcStages->Set(0, D3DTSS_MAGFILTER, D3DTFG_POINT);
    pcStates->Set(D3DRENDERSTATE_ALPHABLENDENABLE, TRUE);
    pcStates->Set(D3DRENDERSTATE_SRCBLEND, D3DBLEND_SRCALPHA);
    pcStates->Set(D3DRENDERSTATE_DESTBLEND, D3DBLEND_INVSRCALPHA);
    pcStates->Set(D3DRENDERSTATE_ZENABLE, FALSE);
    g_pcGfx->GetImageMgr()->SetCurrentTexture(m_uTextureID, 0, 0);
    if (bScene)
        piDevice->BeginScene();
    m_cBlock.Draw(piDevice);
    m_cText.Draw(piDevice);
    g_pcGfx->GetImageMgr()->SetCurrentTexture(m_uTextureID, 0, 0);
    m_cEdit.Draw(piDevice);
    g_pcGfx->GetImageMgr()->SetCurrentTexture(m_uTextureID, 0, 0);
    m_cBtnBlock.Draw(piDevice);
    if (bScene)
        piDevice->EndScene();
}

// TEMPLATE: AOA_2_8_0 0x465b90
// ?Add@?$CVarArray@USCtrlRowBtn@@@@QAEIIPBUSCtrlRowBtn@@@Z
// TEMPLATE: AOA_2_8_0 0x465d00
// ?Remove@?$CVarArray@USCtrlActionBtn@@@@QAEXJJ@Z
// TEMPLATE: AOA_2_8_0 0x465df0
// ?Add@?$CVarArray@USCtrlActionBtn@@@@QAEIIPBUSCtrlActionBtn@@@Z

// emitted here from headers
// TEMPLATE: AOA_2_8_0 0x443260
// ?Remove@?$CVarArray@USCtrlRowBtn@@@@QAEXJJ@Z
// SYNTHETIC: AOA_2_8_0 0x465f60
// ??_ECCtrlCfgWin@@WBBI@AEPAXI@Z
